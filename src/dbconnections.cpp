// SPDX-License-Identifier: GPL-3.0-or-later

#include "dbconnections.h"
#include "atomic_write.h"
#include "config.h"
#ifdef NOTEPATRA_HAVE_DUCKDB
#include "duckdb_client.h"
#endif

#include <QDebug>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFileDialog>
#include <QRegularExpression>
#include <QSaveFile>
#include <QSet>
#include <QVector>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QStandardPaths>
#include <QUuid>
#include <QListWidget>
#include <QLineEdit>
#include <QSpinBox>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QDialogButtonBox>

#include <algorithm>

namespace DbConnections {

QString configPath() {
    // v0.1.96 — platform-conventional config dir.
    return Config::appConfigDir() + QStringLiteral("/db-connections.json");
}

// ── Password obfuscation ────────────────────────────────────────────────
// XOR-with-fixed-key + base64. NOT real encryption — purpose is to keep
// the plaintext password from sitting in a JSON file that anyone with
// `cat` can read. A determined attacker with the source can decode it
// trivially. Documented in CHANGELOG / release notes.
//
// Symmetric: obfuscatePassword("hello") -> "VW...="
//            obfuscatePassword("VW...=") -> "hello"
// We auto-detect direction: if the input is valid base64 AND decoding
// produces valid UTF-8 after XOR, treat it as obfuscated. Otherwise
// treat it as plaintext that needs to be obfuscated.

static QByteArray xorBytes(const QByteArray &in) {
    static const QByteArray kKey = QByteArrayLiteral(
        "notepatra-v1-pwd-obfuscation-key-not-encryption");
    QByteArray out;
    out.resize(in.size());
    for (int i = 0; i < in.size(); ++i) {
        out[i] = in[i] ^ kKey[i % kKey.size()];
    }
    return out;
}

static bool tryDeobfuscate(const QString &maybe, QString *out) {
    // Quick reject: base64 only contains A-Z a-z 0-9 + / = and is at least
    // length 4. (Empty string round-trips to empty regardless.)
    if (maybe.isEmpty()) { if (out) *out = QString(); return true; }
    if (maybe.length() < 4 || (maybe.length() % 4) != 0) return false;
    for (QChar c : maybe) {
        const ushort u = c.unicode();
        const bool ok = (u >= 'A' && u <= 'Z') || (u >= 'a' && u <= 'z') ||
                        (u >= '0' && u <= '9') || u == '+' || u == '/' || u == '=';
        if (!ok) return false;
    }
    QByteArray decoded = QByteArray::fromBase64(maybe.toUtf8(),
                                                QByteArray::AbortOnBase64DecodingErrors);
    if (decoded.isEmpty()) return false;
    QByteArray xored = xorBytes(decoded);
    // Validate UTF-8 — QString::fromUtf8 is lenient (replaces invalid bytes
    // with U+FFFD), so we round-trip and require byte-equality.
    QString candidate = QString::fromUtf8(xored);
    if (candidate.toUtf8() != xored) return false;
    if (out) *out = candidate;
    return true;
}

QString obfuscatePassword(const QString &plainOrObfuscated) {
    if (plainOrObfuscated.isEmpty()) return QString();
    QString deob;
    if (tryDeobfuscate(plainOrObfuscated, &deob)) {
        // Looked like obfuscated input; return the plaintext.
        return deob;
    }
    // Treat as plaintext; produce the obfuscated form.
    QByteArray xored = xorBytes(plainOrObfuscated.toUtf8());
    return QString::fromLatin1(xored.toBase64());
}

// ── Record ──────────────────────────────────────────────────────────────

QJsonObject Record::toJson() const {
    QJsonObject o;
    o["name"] = name;
    o["driver"] = driver;
    o["host"] = host;
    o["port"] = port;
    o["database"] = database;
    o["username"] = username;
    o["password"] = obfuscatePassword(password);  // obscure at rest
    o["options"] = options;
    return o;
}

Record Record::fromJson(const QJsonObject &o) {
    Record r;
    r.name = o.value("name").toString();
    r.driver = o.value("driver").toString("QSQLITE");
    r.host = o.value("host").toString();
    r.port = o.value("port").toInt(0);
    r.database = o.value("database").toString();
    r.username = o.value("username").toString();
    r.password = obfuscatePassword(o.value("password").toString());  // de-obscure
    r.options = o.value("options").toString();
    return r;
}

// ── Persistence ─────────────────────────────────────────────────────────

QVector<Record> loadAll() {
    QVector<Record> out;
    const QString path = configPath();
    Config::restrictToOwner(path);  // tighten a file written by an older build
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return out;
    const QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
    if (!doc.isArray()) return out;
    for (const auto &v : doc.array()) {
        if (!v.isObject()) continue;
        out.append(Record::fromJson(v.toObject()));
    }
    return out;
}

bool saveAll(const QVector<Record> &records) {
    QString path = configPath();
    QDir().mkpath(QFileInfo(path).path());
    QJsonArray arr;
    for (const auto &r : records) arr.append(r.toJson());
    // QSaveFile writes a temp file and renames it over the target on commit, so
    // a failed write never loses the old copy. Owner-only on Unix: the file
    // holds hosts, user names and (only XOR-obfuscated) passwords.
    // No direct-write fallback: it would truncate the file before writing.
    QSaveFile f(path);
    if (!f.open(QIODevice::WriteOnly)) {
        qWarning("Notepatra: connections not saved: cannot write %s: %s",
                 qPrintable(QDir::toNativeSeparators(path)), qPrintable(f.errorString()));
        return false;
    }
#ifndef Q_OS_WIN
    f.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner);
#endif
    const QByteArray bytes = QJsonDocument(arr).toJson(QJsonDocument::Indented);
    if (f.write(bytes) != bytes.size()) {
        f.cancelWriting();
        qWarning("Notepatra: connections not saved: short write to %s",
                 qPrintable(QDir::toNativeSeparators(path)));
        return false;
    }
    if (!f.commit()) {
        qWarning("Notepatra: connections not saved: cannot replace %s: %s",
                 qPrintable(QDir::toNativeSeparators(path)), qPrintable(f.errorString()));
        return false;
    }
    NpAtomic::syncDirectoryOf(path);
    return true;
}

bool findByName(const QString &name, Record *out) {
    if (!out) return false;
    const auto all = loadAll();
    for (const auto &r : all) {
        if (r.name == name) { *out = r; return true; }
    }
    return false;
}

QStringList availableDrivers() {
    QStringList ds = QSqlDatabase::drivers();
#ifdef NOTEPATRA_HAVE_DUCKDB
    if (DuckDb::Client::available() && !ds.contains("DUCKDB"))
        ds.append("DUCKDB");
#endif
    return ds;
}

bool driverNeedsNetwork(const QString &driver) {
    return driver != QStringLiteral("QSQLITE")
        && driver != QStringLiteral("DUCKDB");
}

// ── Open + query ────────────────────────────────────────────────────────

// Apply a session-level read-only guard after connecting. Only PostgreSQL
// and MySQL/MariaDB expose a session read-only knob; SQLite and SQL Server
// (QODBC) do not, so on those the SQL classifier is the sole enforcement
// layer (see the gate in runQuery). Returns false + a reason string if the
// SET fails; the caller keeps the connection open (a plain SELECT is still
// fine) but surfaces the warning.
static bool applySessionReadOnly(QSqlDatabase &db, const QString &driver,
                                 QString *outReason) {
    QString stmt;
    if (driver == QStringLiteral("QPSQL")) {
        stmt = QStringLiteral("SET default_transaction_read_only = on");
    } else if (driver == QStringLiteral("QMYSQL")) {
        // Sets the default for subsequent transactions; with autocommit on,
        // each statement is its own transaction and inherits this.
        stmt = QStringLiteral("SET SESSION TRANSACTION READ ONLY");
    } else {
        // QSQLITE / QODBC (SQL Server) / anything else: no session read-only.
        // The single-statement classifier is the enforcement layer there.
        return true;
    }
    QSqlQuery q(db);
    if (!q.exec(stmt)) {
        const QString reason = QStringLiteral(
            "Could not enforce a read-only session on %1: %2. "
            "Falling back to statement-level checks only.")
                .arg(driver, q.lastError().text());
        qWarning().noquote() << "[dbconnections]" << reason;
        if (outReason) *outReason = reason;
        return false;
    }
    return true;
}

// ODBC brace-quoting: a value with ';', '{' or '}' becomes {value} with '}'
// doubled. Values without those characters are left exactly as they were, so
// no connection that worked before changes (a driver that keeps braces
// literally would otherwise see "{master}").
static QString odbcValue(const QString &v) {
    if (!v.contains(QLatin1Char(';')) && !v.contains(QLatin1Char('{'))
        && !v.contains(QLatin1Char('}')))
        return v;
    QString q = v;
    q.replace(QLatin1Char('}'), QStringLiteral("}}"));
    return QLatin1Char('{') + q + QLatin1Char('}');
}

QString odbcConnectionString(const Record &r, QString *outError) {
    auto hasControl = [](const QString &s) {
        for (const QChar c : s)
            if (c.unicode() < 0x20 || c.unicode() == 0x7F) return true;
        return false;
    };
    const struct { const char *field; const QString &value; } named[] = {
        {"host", r.host}, {"database", r.database}, {"username", r.username}};
    for (const auto &f : named) {
        if (hasControl(f.value)) {
            if (outError) *outError = QStringLiteral(
                "The %1 field contains a control character; edit the connection.")
                .arg(QLatin1String(f.field));
            return QString();
        }
    }
    if (r.password.contains(QChar(0))) {
        if (outError) *outError = QStringLiteral(
            "The password contains a NUL character; edit the connection.");
        return QString();
    }
    QString conn = r.options.trimmed();
    // Ensure terminating semicolon so we can append more keywords.
    if (!conn.isEmpty() && !conn.endsWith(';')) conn += ';';
    // Server is host plus comma-port (the SQL Server / ODBC convention,
    // distinct from the colon-port that PostgreSQL etc. use).
    const QString server = (r.port > 0)
        ? QString("%1,%2").arg(r.host).arg(r.port)
        : r.host;
    if (!server.isEmpty())     conn += QString("SERVER=%1;").arg(odbcValue(server));
    if (!r.database.isEmpty()) conn += QString("DATABASE=%1;").arg(odbcValue(r.database));
    if (!r.username.isEmpty()) conn += QString("UID=%1;").arg(odbcValue(r.username));
    if (!r.password.isEmpty()) conn += QString("PWD=%1;").arg(odbcValue(r.password));
    return conn;
}

bool open(const Record &r, QString *outConnectionName, QString *outError,
          bool readOnly, QString *outReadOnlyWarning) {
    if (!QSqlDatabase::drivers().contains(r.driver)) {
        if (outError) *outError = QStringLiteral(
            "Qt SQL driver '%1' is not available on this system. "
            "Install the appropriate Qt SQL plugin and restart Notepatra.")
                .arg(r.driver);
        return false;
    }
    QString odbcConn;
    if (r.driver == QStringLiteral("QODBC")) {
        QString connErr;
        odbcConn = odbcConnectionString(r, &connErr);
        if (!connErr.isEmpty()) {
            if (outError) *outError = connErr;
            return false;
        }
    }
    const QString cname = QStringLiteral("notepatra-%1-%2")
        .arg(r.name, QUuid::createUuid().toString(QUuid::Id128));
    QSqlDatabase db = QSqlDatabase::addDatabase(r.driver, cname);
    if (r.driver == QStringLiteral("QSQLITE")) {
        db.setDatabaseName(r.database);
        QString opts = r.options.trimmed();
        if (readOnly)  // engine-level guard: SQLite has no session read-only knob
            opts += (opts.isEmpty() ? QString() : QStringLiteral(";"))
                  + QStringLiteral("QSQLITE_OPEN_READONLY");
        if (!opts.isEmpty()) db.setConnectOptions(opts);
    } else if (r.driver == QStringLiteral("QODBC")) {
        // v0.1.70 — QODBC fix. Qt's QODBC driver treats setDatabaseName as
        // either a DSN name (single token) OR a full DSN-less ODBC
        // connection string. setHostName/setPort/setUserName/setPassword
        // alone do NOT compose into a valid connection string for QODBC —
        // they're only used by drivers like QPSQL/QMYSQL that speak the
        // wire protocol natively. And setConnectOptions for QODBC takes
        // Qt-specific options (SQL_ATTR_LOGIN_TIMEOUT etc.), NOT raw ODBC
        // keywords like DRIVER={...} — those have to be inside the
        // connection string itself.
        //
        // Symptom before this fix: error "[unixODBC][Driver Manager]Data
        // source name not found and no default driver specified" because
        // Qt passed just "master" (the database name) as the DSN to
        // SQLDriverConnect, and unixODBC couldn't find a DSN with that
        // name in odbcinst.ini.
        //
        // Fix: assemble the FULL connection string from all fields and
        // pass it via setDatabaseName. The Options field can supply the
        // DRIVER={...} (or other keywords); if it does, we splice the
        // host/port/database/uid/pwd around it. If Options is empty we
        // fall back to a minimal SERVER=host,port;DATABASE=db construct.
        db.setDatabaseName(odbcConn);
    } else {
        db.setHostName(r.host);
        if (r.port > 0) db.setPort(r.port);
        db.setDatabaseName(r.database);
        db.setUserName(r.username);
        db.setPassword(r.password);
        if (!r.options.isEmpty()) db.setConnectOptions(r.options);
    }
    if (!db.open()) {
        if (outError) *outError = db.lastError().text();
        QSqlDatabase::removeDatabase(cname);
        return false;
    }
    if (readOnly) {
        // Best-effort defense-in-depth: a failed SET is warned about, not
        // fatal — the classifier still gates every non-mutation query.
        applySessionReadOnly(db, r.driver, outReadOnlyWarning);
    }
    if (outConnectionName) *outConnectionName = cname;
    return true;
}

// ── SQL classifier ───────────────────────────────────────────────────────
// A proper tokenizing classifier that replaces the old leading-keyword
// prefix allowlist. The prefix check let through every confirmed bypass:
//   WITH t AS (DELETE FROM x RETURNING *) SELECT * FROM t
//   EXPLAIN ANALYZE DELETE ...          (ANALYZE executes the statement)
//   SELECT * INTO backup FROM x         (creates a table)
//   SELECT 1; DROP TABLE x              (statement stacking)
//   PRAGMA journal_mode=WAL             (writable on SQLite)
// The classifier strips comments + string/identifier literals, tokenizes,
// enforces a single statement, and scans every token (so DML embedded in a
// CTE or wrapped in EXPLAIN is caught).

// One engine family's string / comment syntax (classifySql lexes under each).
struct LexMode {
    bool backslashSingle = false;  // MySQL / legacy Postgres: '\' escapes in '...'
    bool backslashDouble = false;  // MySQL (no ANSI_QUOTES): "..." is a string with escapes
    bool backslashE = false;     // Postgres/DuckDB: '\' escapes only inside E'...'
    bool dollarQuotes = false;   // Postgres/DuckDB: $tag$ ... $tag$ strings
    bool mysqlComments = false;  // '#' comments, /*! */ is code
    bool mysqlDashRule = false;  // MySQL: '--' starts a comment only before an ASCII
                                 // space or control character
    bool brackets = false;       // T-SQL: [identifier]
    bool nestedComments = false; // Postgres / DuckDB / SQL Server / ANSI: /* */ nests
    bool backticks = true;       // `name` (MySQL, SQLite); to DuckDB / Postgres /
                                 // SQL Server a backtick is not a quote
    bool breakEndsComment = false;  // the other reading: an ambiguous break ends a
                                    // line comment (only for the mutation verdict)
    bool unicodeSpaces = false;  // DuckDB: Unicode spaces outside quotes and comments
                                 // are read as plain spaces before lexing
};

// Lexing findings that make a statement unsafe whatever its tokens say.
struct LexFlags {
    bool nestedComment = false;  // a block comment's body contains '/*'
    bool unicodeQuote = false;   // Postgres U&"..." / U&'...' (escapes rewrite names)
    bool lineBreakInComment = false;  // a line comment holds a break engines read differently
};

static bool isWordChar(QChar c) { return c.isLetterOrNumber() || c == QLatin1Char('_'); }

// A Postgres / DuckDB identifier or dollar-quote tag character: their lexers
// work on bytes and take every byte of a non-ASCII character as a letter.
static bool isPgIdentChar(QChar c) {
    const ushort u = c.unicode();
    return u >= 0x80 || (u >= 'a' && u <= 'z') || (u >= 'A' && u <= 'Z')
        || (u >= '0' && u <= '9') || u == '_';
}

// The Unicode spaces DuckDB turns into plain spaces before it lexes (outside
// quotes and comments). Postgres reads the same characters as identifier
// characters, so "x<U+3000>$a$" is one identifier there and a name followed by
// a dollar-quoted string in DuckDB.
static bool isDuckDbUnicodeSpace(QChar c) {
    const ushort u = c.unicode();
    return u == 0xA0 || (u >= 0x2000 && u <= 0x200B) || u == 0x202F || u == 0x205F
        || u == 0x2060 || u == 0x3000 || u == 0xFEFF;
}

// File extensions DuckDB (and its extensions) open as a table by name.
static const QSet<QString> &dataFileExtensions() {
    static const QSet<QString> k = {
        "CSV", "TSV", "TBL", "TAB", "TXT", "DAT", "PSV", "PARQUET", "JSON", "JSONL",
        "NDJSON", "GEOJSON", "XLSX", "XLS", "GZ", "GZIP", "ZST", "ZSTD", "BZ2", "XZ",
        "LZ4", "SNAPPY", "ZIP", "ARROW", "FEATHER", "IPC", "AVRO", "ORC", "DB",
        "DUCKDB", "DDB", "SQLITE", "SQLITE3", "BLOB"};
    return k;
}

// A quoted name DuckDB would resolve as a file (replacement scan) in table position:
// a path, a URL, a glob, or a name ending in a data-file extension.
static bool looksLikeFilePath(const QString &name) {
    if (name.contains(QLatin1Char('/')) || name.contains(QLatin1Char('\\'))
        || name.contains(QLatin1Char('*')) || name.contains(QLatin1Char('?'))
        || name.contains(QLatin1Char('[')) || name.contains(QLatin1Char('{')))
        return true;
    const QString t = name.trimmed();
    const int dot = t.lastIndexOf(QLatin1Char('.'));
    return dot >= 0 && dataFileExtensions().contains(t.mid(dot + 1).toUpper());
}

// Quoted identifier placeholder; QID_<name> keeps "read_text"('...') visible,
// QIDPATH marks a name that reads as a file path (table position checks it).
static QString quotedIdToken(const QString &name) {
    if (name.isEmpty()) return QStringLiteral(" qid ");
    if (looksLikeFilePath(name)) return QStringLiteral(" qidpath ");
    for (const QChar c : name)
        if (!isWordChar(c)) return QStringLiteral(" qid ");
    return QStringLiteral(" qid_") + name + QLatin1Char(' ');
}

// U&"..." / U&'...' (Postgres): the quote at i follows a standalone U&.
static bool unicodePrefixBefore(const QString &sql, int i) {
    return i >= 2 && sql[i - 1] == QLatin1Char('&')
        && (sql[i - 2] == QLatin1Char('U') || sql[i - 2] == QLatin1Char('u'))
        && (i < 3 || !isWordChar(sql[i - 3]));
}

// A line comment ends only at LF here. Engines disagree on the other line
// breaks: SQLite and MySQL end a comment only at LF, Postgres and DuckDB at CR
// too, other lexers at VT, FF, NEL or U+2028/9, and a driver that passes the
// text as a C string stops at NUL. Text after such a character is a comment
// to one engine and code to another, so a line comment holding one (a CR
// directly before LF excepted) makes the statement refused.
static bool isAmbiguousLineBreak(const QString &s, int i) {
    const ushort u = s[i].unicode();
    if (u == '\r') return i + 1 >= s.size() || s[i + 1] != QLatin1Char('\n');
    return u == 0 || u == 0x0B || u == 0x0C || u == 0x85 || u == 0x2028 || u == 0x2029;
}

// Skip a line comment starting at i; returns the index of its LF (or the end).
static int skipLineComment(const QString &sql, int i, const LexMode &m, LexFlags &fl) {
    const int n = sql.size();
    while (i < n && sql[i] != QLatin1Char('\n')) {
        if (isAmbiguousLineBreak(sql, i)) {
            if (m.breakEndsComment) break;
            fl.lineBreakInComment = true;
        }
        ++i;
    }
    return i;
}

// Replace comments with a space and string / quoted-identifier literals with
// neutral placeholders, so keywords appearing inside them can never be
// mistaken for SQL verbs. Structural characters (';', parens) are preserved.
static QString stripSqlNoise(const QString &sql, const LexMode &m = LexMode(),
                             LexFlags *flags = nullptr) {
    LexFlags localFlags;
    LexFlags &fl = flags ? *flags : localFlags;
    QString out;
    out.reserve(sql.size());
    const int n = sql.size();
    int i = 0;
    bool inExecComment = false;  // inside a MySQL /*! ... */ executable comment
    while (i < n) {
        const QChar c = sql[i];
        // MySQL starts a '--' comment only before an ASCII space or control
        // character (its lexer tests bytes); anything else is two minus signs.
        if (c == QLatin1Char('-') && i + 1 < n && sql[i + 1] == QLatin1Char('-')
            && (!m.mysqlDashRule || i + 2 >= n || sql[i + 2].unicode() <= 0x20
                || sql[i + 2].unicode() == 0x7F)) {
            i = skipLineComment(sql, i, m, fl);
            out += QLatin1Char(' ');
            continue;
        }
        if (m.mysqlComments && c == QLatin1Char('#')) {
            i = skipLineComment(sql, i, m, fl);
            out += QLatin1Char(' ');
            continue;
        }
        if (inExecComment && c == QLatin1Char('*') && i + 1 < n && sql[i + 1] == QLatin1Char('/')) {
            inExecComment = false;
            i += 2;
            out += QLatin1Char(' ');
            continue;
        }
        if (c == QLatin1Char('/') && i + 1 < n && sql[i + 1] == QLatin1Char('*')) {
            if (inExecComment) fl.nestedComment = true;  // /*! ... /* ... */ ... */
            if (m.mysqlComments && !inExecComment) {
                int j = i + 2;
                if (j < n && sql[j] == QLatin1Char('M')) ++j;  // MariaDB /*M! */
                if (j < n && sql[j] == QLatin1Char('!')) {
                    ++j;
                    while (j < n && sql[j].isDigit()) ++j;     // optional version
                    inExecComment = true;
                    i = j;
                    out += QLatin1Char(' ');
                    continue;
                }
            }
            // Postgres, DuckDB, SQL Server and ANSI SQL nest /* */; MySQL and
            // SQLite close at the first */. The same text is then different
            // code per engine (SELECT 1 /* /* */ -- */ ; DELETE ...), so any
            // '/*' inside a comment body is flagged and the statement refused.
            // Scanning is left to right like the engines' lexers: an opener
            // that overlaps the closer (/*/*/) still counts as nested.
            i += 2;
            int depth = 1;
            while (i < n && depth > 0) {
                if (sql[i] == QLatin1Char('/') && i + 1 < n && sql[i + 1] == QLatin1Char('*')) {
                    fl.nestedComment = true;
                    if (m.nestedComments) { ++depth; i += 2; continue; }
                    ++i;  // non-nesting: the '*' may still be the start of */
                    continue;
                }
                if (sql[i] == QLatin1Char('*') && i + 1 < n && sql[i + 1] == QLatin1Char('/')) {
                    --depth;
                    i += 2;
                    continue;
                }
                ++i;
            }
            out += QLatin1Char(' ');
            continue;
        }
        if (c == QLatin1Char('\'')) {              // single-quoted string
            if (unicodePrefixBefore(sql, i)) fl.unicodeQuote = true;
            // Postgres and DuckDB read every non-ASCII character, and a '$'
            // that continues a name, as part of a name, so an E right after
            // one is not a string prefix. Read from `out` like the dollar-quote
            // check: after a closed quote or comment, or a lone '$', the E is
            // a prefix.
            bool nameBeforeE = false;
            if (out.size() >= 2 && out.back() == sql[i - 1]) {
                int k = out.size() - 2;
                if (out[k] == QLatin1Char('$')) {
                    while (k >= 0 && out[k] == QLatin1Char('$')) --k;
                    nameBeforeE = k >= 0 && isPgIdentChar(out[k]);
                } else {
                    nameBeforeE = isPgIdentChar(out[k]);
                }
            }
            const bool ePrefix = m.backslashE && i > 0
                && (sql[i - 1] == QLatin1Char('E') || sql[i - 1] == QLatin1Char('e'))
                && !nameBeforeE;
            const bool bs = m.backslashSingle || ePrefix;
            ++i;
            while (i < n) {
                if (bs && sql[i] == QLatin1Char('\\')) { i += 2; continue; }
                if (sql[i] == QLatin1Char('\'')) {
                    if (i + 1 < n && sql[i + 1] == QLatin1Char('\'')) { i += 2; continue; }
                    ++i;
                    break;
                }
                ++i;
            }
            out += QStringLiteral(" ' ");          // no word chars; breaks adjacency
            continue;
        }
        if (c == QLatin1Char('"')) {               // double-quoted identifier
            if (unicodePrefixBefore(sql, i)) fl.unicodeQuote = true;
            const int from = ++i;
            int to = n;
            while (i < n) {
                if (m.backslashDouble && sql[i] == QLatin1Char('\\')) { i += 2; continue; }
                if (sql[i] == QLatin1Char('"')) {
                    if (i + 1 < n && sql[i + 1] == QLatin1Char('"')) { i += 2; continue; }
                    to = i++;
                    break;
                }
                ++i;
            }
            QString name = sql.mid(from, qMin(to, n) - from);
            name.replace(QStringLiteral("\"\""), QStringLiteral("\""));  // un-double
            out += quotedIdToken(name);
            continue;
        }
        if (m.backticks && c == QLatin1Char('`')) {  // backtick identifier, `` escapes
            const int from = ++i;
            while (i < n) {
                if (sql[i] == QLatin1Char('`')) {
                    if (i + 1 < n && sql[i + 1] == QLatin1Char('`')) { i += 2; continue; }
                    break;
                }
                ++i;
            }
            QString name = sql.mid(from, i - from);
            name.replace(QStringLiteral("``"), QStringLiteral("`"));
            if (i < n) ++i;
            out += quotedIdToken(name);
            continue;
        }
        if (m.brackets && c == QLatin1Char('[')) {  // T-SQL [identifier], ']]' escapes
            const int from = ++i;
            while (i < n) {
                if (sql[i] == QLatin1Char(']')) {
                    if (i + 1 < n && sql[i + 1] == QLatin1Char(']')) { i += 2; continue; }
                    break;
                }
                ++i;
            }
            QString name = sql.mid(from, i - from);
            name.replace(QStringLiteral("]]"), QStringLiteral("]"));
            if (i < n) ++i;
            out += quotedIdToken(name);
            continue;
        }
        // A '$' right after an identifier character (or another '$') continues
        // that identifier; otherwise $tag$ opens a string. Tags follow the
        // engines' byte rules: ASCII letters, digits (not first), '_', and any
        // non-ASCII character. What came before is read from `out`, so a '$'
        // right after a quoted string or comment can open a new one.
        if (m.unicodeSpaces && isDuckDbUnicodeSpace(c)) {
            out += QLatin1Char(' ');
            ++i;
            continue;
        }
        if (m.dollarQuotes && c == QLatin1Char('$')
            && (out.isEmpty() || !(isPgIdentChar(out.back()) || out.back() == QLatin1Char('$')))) {
            int j = i + 1;
            while (j < n && isPgIdentChar(sql[j])) ++j;
            const ushort first = j > i + 1 ? sql[i + 1].unicode() : 0;
            if (j < n && sql[j] == QLatin1Char('$') && !(first >= '0' && first <= '9')) {
                const QString tag = sql.mid(i, j - i + 1);   // "$tag$" or "$$"
                const int close = sql.indexOf(tag, j + 1);
                i = (close < 0) ? n : close + tag.size();
                out += QStringLiteral(" ' ");      // a string, like '...'
                continue;
            }
        }
        out += c;
        ++i;
    }
    return out;
}

static QStringList splitStatements(const QString &stripped) {
    QStringList out;
    for (const QString &piece : stripped.split(QLatin1Char(';'))) {
        const QString t = piece.trimmed();
        if (!t.isEmpty()) out.append(t);
    }
    return out;
}

static QStringList wordTokens(const QString &s) {
    QStringList toks;
    QString cur;
    for (const QChar c : s) {
        if (c.isLetterOrNumber() || c == QLatin1Char('_')) {
            cur += c;
        } else if (!cur.isEmpty()) {
            toks.append(cur.toUpper());
            cur.clear();
        }
    }
    if (!cur.isEmpty()) toks.append(cur.toUpper());
    return toks;
}

// A structural token carries the positional context the flat token list throws
// away. It lets the classifier tell a leading VERB from an identifier that
// merely collides with a keyword (SELECT comment FROM posts) and a called
// function from a bare column reference (writefile(...) vs a column "writefile").
struct StructToken {
    QString text;        // uppercased word
    bool verbSlot;       // VERB position: statement start, immediately after
                         // '(' (a CTE/subquery body), right after
                         // EXPLAIN / ANALYZE, or the OUTER-query leading token
                         // of a leading-CTE (WITH …) statement.
    bool callsFunction;  // the next significant char is '(' — a function call
    bool afterDot = false;  // qualified name part (t.drop) — never a statement verb
    bool afterAs = false;   // alias right after AS
    bool callArg = false;   // first token inside a function call's parens: f(x
    QChar next;             // next significant char after the word (null at end)
    bool exprParen = false; // first token after a '(' in EXPRESSION position:
                            // after SELECT / WHERE / AND / OR / ON / HAVING /
                            // CASE / WHEN / THEN / ELSE / NOT / DISTINCT, an
                            // operator, or a select-list ','
};

// A token after an expression-position '(' that is directly followed by one of
// these is an operand, never a statement verb: no verb is followed by ')', ','
// or an operator (Access-style DELETE * is why '*' is not here).
static bool exprOperandFollows(QChar c) {
    return c == QLatin1Char(')') || c == QLatin1Char(',') || c == QLatin1Char('=')
        || c == QLatin1Char('<') || c == QLatin1Char('>') || c == QLatin1Char('+')
        || c == QLatin1Char('-') || c == QLatin1Char('/') || c == QLatin1Char('%')
        || c == QLatin1Char('|') || c == QLatin1Char('&') || c == QLatin1Char('^')
        || c == QLatin1Char('!');
}

// Words that, right before '(', open a subquery/statement body, not a call.
static const QSet<QString> &parenBodyKeywords() {
    static const QSet<QString> k = {
        "AS", "IN", "EXISTS", "ANY", "ALL", "SOME", "FROM", "JOIN", "LATERAL",
        "ARRAY", "UNION", "INTERSECT", "EXCEPT", "MINUS", "SELECT", "WHERE", "ON",
        "AND", "OR", "NOT", "MATERIALIZED", "EXPLAIN", "ANALYZE", "VALUES", "WITH",
        "RECURSIVE", "USING", "HAVING", "QUALIFY", "THEN", "ELSE", "WHEN", "CASE",
        "BY", "IS", "LIKE", "ILIKE", "BETWEEN", "RETURN", "RETURNS", "RETURNING",
        "TABLE", "INTO", "DISTINCT", "APPLY", "ONLY", "TO", "SET", "DO", "BEGIN",
        "PIVOT", "UNPIVOT", "LIMIT", "OFFSET", "TOP", "ESCAPE", "ROW", "DEFAULT"
    };
    return k;
}

// Keyword-named scalar functions (REPLACE/INSERT/TRUNCATE) that can be called as f(REPLACE(...)).
static bool keywordUsedAsArgument(const QVector<StructToken> &stoks, int idx) {
    const StructToken &tk = stoks[idx];
    if (!tk.callArg || tk.next.isNull()) return false;
    if (tk.next == QLatin1Char('('))
        return tk.text == QStringLiteral("REPLACE") || tk.text == QStringLiteral("INSERT")
            || tk.text == QStringLiteral("TRUNCATE");
    // An operand is followed by an operator or an expression keyword (CAST(start AS ..));
    // a statement verb is followed by a name, a string or a non-expression keyword.
    if (isWordChar(tk.next)) {
        static const QSet<QString> exprWords = {
            "AS", "IS", "NOT", "IN", "BETWEEN", "LIKE", "ILIKE", "COLLATE", "ORDER"};
        return idx + 1 < stoks.size() && exprWords.contains(stoks[idx + 1].text);
    }
    return tk.next != QLatin1Char('\'');
}

// Tokenize an already-noise-stripped statement, tracking structural context.
static QVector<StructToken> structTokens(const QString &stmt) {
    QVector<StructToken> out;
    const int n = stmt.size();
    int i = 0;
    bool atStart = true;         // no word emitted yet
    bool afterOpenParen = false; // last significant char was '('
    bool afterCallParen = false; // ... and that '(' followed a called function name
    QString prevWord;            // immediately preceding word (cleared when any
                                 // non-word significant char intervenes)
    // ── Paren-depth + CTE tracking (F5b) ──────────────────────────────────
    // A leading-CTE statement hides its OUTER verb after the WITH-list's
    // closing ')': in `WITH c AS (SELECT 1) DELETE FROM t` the DELETE sits in
    // no other verb slot, so without this it classifies read-only and executes
    // with NO approval card. We open a verb slot for the first significant
    // token at depth 0 that follows a CTE body's ')' and is not a ',' (which
    // would begin another CTE).
    int parenDepth = 0;
    bool inWith = false;            // statement begins with WITH
    bool topLevelBodyIsCte = false; // the current depth-1 group is a CTE body —
                                    // its '(' opened right after AS / [NOT]
                                    // MATERIALIZED at depth 0, NOT the optional
                                    // name(collist) parens (whose '(' follows
                                    // the CTE NAME, not AS)
    bool pendingOuterStart = false; // a CTE body just closed; the next non-','
                                    // word is the outer query's leading token
    // Expression-position '(' tracking (SELECT (comment) FROM t).
    static const QSet<QString> exprBefore = {"SELECT", "WHERE", "AND", "OR", "NOT",
                                             "ON", "HAVING", "CASE", "WHEN", "THEN",
                                             "ELSE", "DISTINCT"};
    static const QSet<QString> clauseWords = {"SELECT", "FROM", "JOIN", "WHERE", "GROUP",
                                              "ORDER", "BY", "HAVING", "VALUES", "SET",
                                              "RETURNING", "ON", "USING", "LIMIT", "WINDOW",
                                              "QUALIFY", "INTO", "WITH", "UNION", "EXCEPT",
                                              "INTERSECT", "OFFSET"};
    QVector<QString> clause{QString()};  // last clause keyword per paren depth
    QChar prevSym;                       // last significant non-word char (null after a word)
    bool afterExprParen = false;         // the last '(' was in expression position
    while (i < n) {
        const QChar c = stmt[i];
        if (c.isSpace()) { ++i; continue; }
        if (c.isLetterOrNumber() || c == QLatin1Char('_')) {
            int j = i;
            while (j < n && (stmt[j].isLetterOrNumber() || stmt[j] == QLatin1Char('_'))) ++j;
            const QString up = stmt.mid(i, j - i).toUpper();
            const bool verb = atStart || afterOpenParen
                           || prevWord == QStringLiteral("EXPLAIN")
                           || prevWord == QStringLiteral("ANALYZE")
                           || pendingOuterStart;
            int k = j;
            while (k < n && stmt[k].isSpace()) ++k;
            const bool call = (k < n && stmt[k] == QLatin1Char('('));
            int b = i - 1;
            while (b >= 0 && stmt[b].isSpace()) --b;
            out.append({up, verb, call, b >= 0 && stmt[b] == QLatin1Char('.'),
                        prevWord == QStringLiteral("AS"), afterOpenParen && afterCallParen,
                        k < n ? stmt[k] : QChar(), afterOpenParen && afterExprParen});
            if (clauseWords.contains(up)) clause.last() = up;
            prevSym = QChar();
            if (atStart && up == QStringLiteral("WITH")) inWith = true;
            pendingOuterStart = false;  // consumed by the outer-query token
            prevWord = up;
            afterOpenParen = false;
            atStart = false;
            i = j;
            continue;
        }
        // Structural (non-word) character. Track paren depth so a CTE body's
        // top-level ')' is distinguishable from a nested one, and open the
        // outer-query verb slot right after it.
        if (c == QLatin1Char('(')) {
            // The CTE body is the paren group after AS (or [NOT] MATERIALIZED)
            // at depth 0 — the optional name(collist) parens open after the CTE
            // NAME instead, so they must NOT be treated as the body.
            if (inWith && parenDepth == 0
                && (prevWord == QStringLiteral("AS")
                    || prevWord == QStringLiteral("MATERIALIZED"))) {
                topLevelBodyIsCte = true;
            }
            ++parenDepth;
            afterOpenParen = true;
            afterCallParen = !prevWord.isEmpty() && !parenBodyKeywords().contains(prevWord);
            afterExprParen = prevWord.isEmpty()
                ? (prevSym == QLatin1Char(',')
                       ? (clause.last() == QLatin1String("SELECT")
                          || clause.last() == QLatin1String("BY"))
                       : (!prevSym.isNull()
                          && QStringLiteral("=<>+-*/%|&^!").contains(prevSym)))
                : exprBefore.contains(prevWord);
            clause.append(QString());
            prevSym = c;
            pendingOuterStart = false;  // a parenthesized outer query gets its
                                        // verb slot from afterOpenParen instead
            prevWord.clear();
            ++i;
            continue;
        }
        if (c == QLatin1Char(')')) {
            if (parenDepth > 0) --parenDepth;
            if (parenDepth == 0 && topLevelBodyIsCte) {
                pendingOuterStart = true;   // outer query begins after this ')'
                topLevelBodyIsCte = false;
            }
            if (clause.size() > 1) clause.removeLast();
            prevSym = c;
            afterOpenParen = false;
            prevWord.clear();
            ++i;
            continue;
        }
        prevSym = c;
        if (c == QLatin1Char(',') && parenDepth == 0) {
            pendingOuterStart = false;      // a depth-0 ',' begins another CTE
            afterOpenParen = false;
            prevWord.clear();
            ++i;
            continue;
        }
        // Any other structural char breaks EXPLAIN/ANALYZE adjacency.
        afterOpenParen = false;
        prevWord.clear();
        ++i;
    }
    return out;
}

// Side-effecting / pass-through FUNCTION names (F2). These carry no forbidden
// VERB token, and a wrapper like OPENQUERY(srv,'DELETE ...') hides its DML in a
// string literal that stripSqlNoise blanks — so a bare-name scan is the only
// way to catch them. Matched only when called (name immediately followed by
// '('); as a plain column reference the same word is an innocent read.
static const QSet<QString> &sideEffectFunctions() {
    static const QSet<QString> k = {
        "OPENQUERY", "OPENROWSET", "OPENDATASOURCE",
        "LOAD_EXTENSION", "WRITEFILE", "READFILE", "EDIT", "FTS3_TOKENIZER",
        "SETVAL", "NEXTVAL", "DBLINK_EXEC", "DBLINK",
        "PG_READ_FILE", "PG_READ_BINARY_FILE", "LO_IMPORT", "LO_EXPORT",
        "XP_CMDSHELL",
        // Postgres admin / signalling functions that mutate server state or
        // kill sessions — call-form only (a column named e.g. "query" stays a
        // read).
        "PG_TERMINATE_BACKEND", "PG_CANCEL_BACKEND", "PG_STAT_RESET",
        "PG_LOGICAL_EMIT_MESSAGE", "PG_RELOAD_CONF",
        "PG_SWITCH_WAL", "PG_SWITCH_XLOG", "PG_CREATE_RESTORE_POINT", "PG_ROTATE_LOGFILE",
        "PG_PROMOTE", "PG_WAL_REPLAY_PAUSE", "PG_WAL_REPLAY_RESUME",
        "PG_BACKUP_START", "PG_BACKUP_STOP", "PG_START_BACKUP", "PG_STOP_BACKUP",
        "PG_LOGICAL_SLOT_GET_CHANGES", "PG_LOGICAL_SLOT_GET_BINARY_CHANGES",
        "PG_IMPORT_SYSTEM_COLLATIONS", "PG_NOTIFY", "SET_CONFIG",
        // Postgres large objects and adminpack file writes.
        "LO_UNLINK", "LO_FROM_BYTEA", "LO_PUT", "LO_CREATE", "LO_CREAT", "LOWRITE",
        "LO_TRUNCATE", "LO_TRUNCATE64",
        "PG_FILE_WRITE", "PG_FILE_UNLINK", "PG_FILE_RENAME", "PG_FILE_SYNC",
        // Postgres functions that run a query given as a string (or drain a cursor).
        "QUERY_TO_XML", "QUERY_TO_XMLSCHEMA", "QUERY_TO_XML_AND_XMLSCHEMA",
        "CURSOR_TO_XML", "CURSOR_TO_XMLSCHEMA",
        // MySQL: stalls, locks.
        "SLEEP", "BENCHMARK", "GET_LOCK", "RELEASE_LOCK", "RELEASE_ALL_LOCKS",
        "MASTER_POS_WAIT", "SOURCE_POS_WAIT", "WAIT_FOR_EXECUTED_GTID_SET",
        "WAIT_UNTIL_SQL_THREAD_AFTER_GTIDS",
        // DuckDB pass-through table functions: query('…') / query_table('…')
        // execute an arbitrary nested statement (a DML smuggling vector).
        "QUERY", "QUERY_TABLE"
    };
    return k;
}

// Whole families matched by prefix: dblink_*, pg_advisory_*, pg_sleep*, ...
static bool isSideEffectFunction(const QString &fn) {
    if (sideEffectFunctions().contains(fn)) return true;
    static const char *const prefixes[] = {
        "DBLINK_", "PG_ADVISORY_", "PG_TRY_ADVISORY_", "PG_SLEEP", "PG_STAT_RESET",
        "PG_REPLICATION_ORIGIN_"};
    for (const char *p : prefixes)
        if (fn.startsWith(QLatin1String(p))) return true;
    // pg_create_physical/logical_replication_slot, pg_drop_/pg_copy_*_replication_slot,
    // pg_replication_slot_advance.
    return fn.startsWith(QLatin1String("PG_")) && fn.contains(QLatin1String("REPLICATION_SLOT"))
        && fn != QLatin1String("PG_GET_REPLICATION_SLOTS");
}

// Filesystem-READING functions across engines (DuckDB, MySQL, Postgres).
// These are read-only by SQL semantics, so the read-only classifier passes
// them — but on the MCP path (run_sql AND the phase-2 run_query verb, which
// reaches saved MySQL/Postgres/DuckDB connections with no in-panel approval)
// that makes any of them an arbitrary server-side-file-read primitive
// (SELECT read_text('…') / SELECT LOAD_FILE('/etc/passwd') /
// SELECT pg_read_server_files, pg_stat_file('…')). Rejected ONLY when
// restrictFilesystem is true (the MCP path), matched call-form only (name
// immediately followed by '(') so a column/string named the same stays safe.
// Legit ingestion (Client::registerCsv) builds its view in TRUSTED code that
// never calls classifySql, so this denylist never touches ingestion.
static const QSet<QString> &fileReadingFunctions() {
    static const QSet<QString> k = {
        // DuckDB
        "READ_CSV", "READ_CSV_AUTO", "READ_TEXT", "READ_TEXT_AUTO",
        "READ_BLOB", "READ_PARQUET", "READ_JSON", "READ_JSON_AUTO",
        "READ_JSON_OBJECTS", "READ_NDJSON", "GLOB", "SNIFF_CSV",
        "PARQUET_METADATA", "PARQUET_SCHEMA", "PARQUET_FILE_METADATA",
        "PARQUET_KV_METADATA", "PARQUET_SCAN", "PARQUET_BLOOM_PROBE",
        "READ_JSON_OBJECTS_AUTO", "READ_NDJSON_AUTO", "READ_NDJSON_OBJECTS",
        "READ_XLSX", "ST_READ", "SQLITE_SCAN", "ICEBERG_SCAN", "DELTA_SCAN",
        // MySQL — reads a server-side file with FILE privilege.
        "LOAD_FILE",
        // Postgres — server-side file/dir read + metadata leakage.
        "PG_READ_SERVER_FILES", "PG_LS_DIR", "PG_STAT_FILE",
        "PG_LS_LOGDIR", "PG_LS_WALDIR", "PG_LS_TMPDIR", "PG_LS_ARCHIVE_STATUSDIR"
    };
    return k;
}

// Data-modifying / side-effecting keywords. If any appears as a token in a
// (comment/literal-stripped) statement it is not read-only — this is what
// catches DML embedded in a CTE or behind EXPLAIN.
static const QSet<QString> &forbiddenKeywords() {
    static const QSet<QString> k = {
        "INSERT", "UPDATE", "DELETE", "MERGE", "UPSERT", "TRUNCATE",
        "CREATE", "DROP", "ALTER", "RENAME", "REPLACE", "RETURNING",
        "GRANT", "REVOKE", "COMMENT",
        "ATTACH", "DETACH", "COPY", "EXPORT", "IMPORT",
        "INSTALL", "LOAD", "SET", "RESET", "CALL",
        "VACUUM", "CHECKPOINT", "REINDEX", "CLUSTER", "ANALYZE",
        "BEGIN", "START", "COMMIT", "ROLLBACK", "SAVEPOINT",
        "LOCK", "UNLOCK", "PREPARE", "DEALLOCATE", "EXECUTE", "USE"
    };
    return k;
}

// Statement-leading verbs that introduce a read-only query.
static const QSet<QString> &readBaseKeywords() {
    static const QSet<QString> k = {
        "SELECT", "WITH", "EXPLAIN", "SHOW", "DESCRIBE", "DESC",
        "PRAGMA", "TABLE", "VALUES", "FROM", "SUMMARIZE",
        "PIVOT", "UNPIVOT", "PIVOT_WIDER", "PIVOT_LONGER"  // DuckDB statement forms
    };
    return k;
}

// Verbs whose statement is unambiguously a mutation (drives the isMutation
// verdict used by the human-approval gate).
static const QSet<QString> &mutationBaseKeywords() {
    static const QSet<QString> k = {
        "INSERT", "UPDATE", "DELETE", "MERGE", "UPSERT", "TRUNCATE",
        "CREATE", "DROP", "ALTER", "RENAME", "REPLACE",
        "GRANT", "REVOKE", "COMMENT",
        "ATTACH", "DETACH", "COPY", "EXPORT", "IMPORT",
        "INSTALL", "LOAD", "SET", "RESET", "CALL",
        "VACUUM", "CHECKPOINT", "REINDEX", "CLUSTER"
    };
    return k;
}

// PRAGMA allow-set, split so the parens-assignment bypass (F4) can't slip a
// write past. (a) Introspection pragmas legitimately take a paren argument that
// names an object — the argument is a read, e.g. PRAGMA table_info(users).
static const QSet<QString> &introspectionPragmas() {
    static const QSet<QString> k = {
        "TABLE_INFO", "TABLE_LIST", "INDEX_LIST", "INDEX_INFO", "INDEX_XINFO",
        "FOREIGN_KEY_LIST", "STORAGE_INFO", "DATABASE_LIST", "COLLATION_LIST",
        "FUNCTION_LIST", "MODULE_LIST", "PRAGMA_LIST", "COMPILE_OPTIONS",
        // DuckDB read-only introspection pragmas (may take an optional arg).
        "DATABASE_SIZE", "SHOW_TABLES", "SHOW_TABLES_EXPANDED", "VERSION",
        "COLLATIONS", "SETTINGS", "PLATFORM", "DATABASE_PAGE_COUNT"
    };
    return k;
}

// (b) Bare-value settable pragmas. In pure-read form (no argument) they report
// current state and are allowed. Any argument at all — PRAGMA x = v (assignment
// form) OR PRAGMA x(v) / PRAGMA x v (the SQLite parens/space form that carries
// no '=') — is a persistent write and is rejected + tagged as a mutation so it
// routes to the human approval gate.
static const QSet<QString> &settablePragmas() {
    static const QSet<QString> k = {
        "USER_VERSION", "SCHEMA_VERSION", "APPLICATION_ID",
        "JOURNAL_MODE", "SYNCHRONOUS"
    };
    return k;
}

// State-changing T-SQL verbs; all reserved, so a bare one can only begin a statement.
static const QSet<QString> &tsqlBatchKeywords() {
    static const QSet<QString> k = {
        "INSERT", "UPDATE", "DELETE", "MERGE", "TRUNCATE", "CREATE", "DROP",
        "ALTER", "GRANT", "REVOKE", "DENY", "EXEC", "EXECUTE", "SET", "USE",
        "BEGIN", "COMMIT", "ROLLBACK", "SAVE", "BACKUP", "RESTORE", "BULK",
        "DBCC", "KILL", "SHUTDOWN", "RECONFIGURE", "WAITFOR", "CHECKPOINT",
        "SETUSER", "REVERT", "UPDATETEXT", "WRITETEXT", "ENABLE", "DISABLE",
        // Cursors, control flow, keys and Service Broker (all reserved or
        // statement-only words).
        "DECLARE", "OPEN", "CLOSE", "DEALLOCATE", "WHILE", "GOTO", "RAISERROR",
        "RECEIVE"
    };
    return k;
}

// T-SQL statement words that are only statements before a specific next word
// (CASE ... END and a column named get / move / send stay reads).
static bool tsqlConditionalBatchKeyword(const QString &word, const QString &next) {
    if (next == QLatin1String("CONVERSATION"))
        return word == QLatin1String("END") || word == QLatin1String("GET")
            || word == QLatin1String("MOVE");
    return word == QLatin1String("SEND") && next == QLatin1String("ON");
}

// Procedures that run commands or dynamic SQL; flagged in a T-SQL batch even
// qualified (master..xp_cmdshell) or without EXEC.
static const QSet<QString> &tsqlDangerousProcedures() {
    static const QSet<QString> k = {
        "XP_CMDSHELL", "XP_REGWRITE", "XP_REGDELETEKEY", "XP_REGDELETEVALUE",
        "XP_DIRTREE", "XP_FILEEXIST", "XP_SUBDIRS",
        "SP_EXECUTESQL", "SP_EXECUTE", "SP_PREPEXEC", "SP_CONFIGURE", "SP_OACREATE",
        "SP_OAMETHOD", "SP_ADDEXTENDEDPROC", "SP_ADDLINKEDSERVER", "SP_ADDSRVROLEMEMBER",
        "SP_ADDLOGIN", "SP_PASSWORD", "SP_SEND_DBMAIL", "SP_START_JOB", "SP_RENAME"};
    return k;
}

// ── T-SQL write grammar (approved writes on a driver that runs batches) ──
// SQL Server runs `UPDATE t SET a = 1 DROP TABLE users` as two statements, so
// the strict batch scan treats every state-changing keyword as the start of
// another statement. For a write the user approves, that refused the
// statement's OWN keywords too (UPDATE ... SET, MERGE ... THEN INSERT). This
// recognizer matches one ordinary write and names the keyword tokens that are
// that statement's grammar; every other batch keyword is still a second
// statement. A form it cannot match gets no allowances (over-refusal, never a
// slipped statement). It runs on one stripped, bracket-lexed statement.
struct GrammarTok {
    QString text;     // uppercased word, or the single structural character
    bool word = false;
    int depth = 0;    // paren depth ('(' and its ')' carry the outer depth)
    int wordIdx = -1; // index among the words (the structTokens order)
};

static QVector<GrammarTok> grammarTokens(const QString &stmt) {
    QVector<GrammarTok> out;
    const int n = stmt.size();
    int depth = 0, words = 0;
    for (int i = 0; i < n;) {
        const QChar c = stmt[i];
        if (c.isSpace()) { ++i; continue; }
        if (isWordChar(c)) {
            int j = i;
            while (j < n && isWordChar(stmt[j])) ++j;
            out.append({stmt.mid(i, j - i).toUpper(), true, depth, words++});
            i = j;
            continue;
        }
        if (c == QLatin1Char(')') && depth > 0) --depth;
        out.append({QString(c), false, depth, -1});
        if (c == QLatin1Char('(')) ++depth;
        ++i;
    }
    return out;
}

struct TsqlWriteGrammar {
    QSet<int> allowed;        // word indices: batch keywords that are this statement's grammar
    QVector<bool> qualified;  // per word: a part of a dotted name (t.col, db..t)
    QVector<int> depth;       // per word: paren depth
    QVector<bool> inOption;   // per word: directly inside an OPTION ( ... ) clause
    QString secondStatement;  // the first other word that starts another statement
    bool writeForm = false;   // an INSERT / UPDATE / DELETE / MERGE / DDL form was matched
    // SQL Server lexing facts the strict READ scan uses as well:
    QString gluedKeyword;     // a statement keyword glued to a number's tail (1DROP)
    bool odbcCall = false;    // an ODBC {call ...} / {?= call ...} escape (run as EXEC)
};

static TsqlWriteGrammar tsqlWriteGrammar(const QString &stmt) {
    TsqlWriteGrammar g;
    const QVector<GrammarTok> T = grammarTokens(stmt);
    const int n = T.size();
    auto W = [&](int i, const char *w) { return i >= 0 && i < n && T[i].word && T[i].text == QLatin1String(w); };
    auto S = [&](int i, char c) { return i >= 0 && i < n && !T[i].word && T[i].text == QLatin1Char(c); };

    // A word after '.' is a name part only when the '.' follows a name (or
    // another '.'): `1. DROP TABLE x` is the number 1. and then a statement.
    QVector<bool> optionParens;  // open parens: was each one OPTION's?
    for (int k = 0; k < n; ++k) {
        if (!T[k].word) {
            if (S(k, '(')) optionParens.append(k > 0 && T[k - 1].word && T[k - 1].text == QLatin1String("OPTION"));
            else if (S(k, ')') && !optionParens.isEmpty()) optionParens.removeLast();
            continue;
        }
        g.qualified.append(S(k - 1, '.') && k >= 2
                           && (S(k - 2, '.') || (T[k - 2].word && !T[k - 2].text[0].isDigit())));
        g.depth.append(T[k].depth);
        g.inOption.append(!optionParens.isEmpty() && optionParens.last());
    }

    auto skipGroup = [&](int i) {  // T[i] is '(': the index after its ')', or -1
        if (!S(i, '(')) return -1;
        for (int j = i + 1; j < n; ++j)
            if (S(j, ')') && T[j].depth == T[i].depth) return j + 1;
        return -1;
    };
    auto skipName = [&](int i) {  // [@|#|##]name[.part[..part]]: the index after it, or -1
        for (int s = 0; s < 2 && (S(i, '@') || S(i, '#')); ++s) ++i;
        if (i >= n || !T[i].word) return -1;
        ++i;
        while (S(i, '.')) {
            while (S(i, '.')) ++i;
            if (i < n && T[i].word) ++i;
        }
        return i;
    };
    auto skipTop = [&](int i) {  // TOP (n) [PERCENT]
        if (!W(i, "TOP")) return i;
        i = skipGroup(i + 1);
        if (i >= 0 && W(i, "PERCENT")) ++i;
        return i;
    };
    auto skipCtes = [&](int i) {  // name [(cols)] AS (body) [, ...]: the index after, or -1
        for (;;) {
            if (i >= n || !T[i].word || T[i].text == QLatin1String("XMLNAMESPACES")) return -1;
            ++i;
            if (S(i, '(')) i = skipGroup(i);
            if (i < 0 || !W(i, "AS")) return -1;
            i = skipGroup(i + 1);
            if (i < 0) return -1;
            if (!S(i, ',')) return i;
            ++i;
        }
    };

    QSet<int> selectSlots;     // token indices of the depth-0 SELECTs that are this statement's query
    bool selectSource = false; // the statement's data comes from a query (UNION SELECT allowed)
    bool merge = false, tableDdl = false;
    auto allow = [&](int i) { g.allowed.insert(T[i].wordIdx); };

    // The form: [WITH ctes] verb ..., matched far enough to place each slot.
    bool matched = false;
    int v = 0;
    if (W(0, "WITH")) v = skipCtes(1);
    if (v >= 0 && v < n && T[v].word) {
        const QString verb = T[v].text;
        const bool cte = v > 0;
        int i = v + 1;
        if (verb == QLatin1String("SELECT")) {  // SELECT ... INTO (one statement)
            selectSlots.insert(v);
            selectSource = true;
            matched = true;
        } else if (verb == QLatin1String("INSERT")) {
            i = skipTop(i);
            if (i >= 0 && W(i, "INTO")) ++i;
            if (i >= 0) i = skipName(i);
            if (i >= 0 && W(i, "WITH") && S(i + 1, '(')) i = skipGroup(i + 1);
            if (i >= 0 && S(i, '(')) {  // the column list, never a query
                i = (W(i + 1, "SELECT") || W(i + 1, "WITH") || W(i + 1, "VALUES")) ? -1
                                                                                   : skipGroup(i);
            }
            if (i >= 0 && W(i, "OUTPUT")) {
                while (i < n && !(T[i].word && T[i].depth == 0
                                  && (T[i].text == QLatin1String("VALUES")
                                      || T[i].text == QLatin1String("SELECT")
                                      || T[i].text == QLatin1String("DEFAULT")
                                      || T[i].text == QLatin1String("EXEC")
                                      || T[i].text == QLatin1String("EXECUTE"))))
                    ++i;
            }
            if (W(i, "SELECT")) {
                selectSlots.insert(i);
                selectSource = true;
                matched = true;
            } else if (W(i, "VALUES") || (W(i, "DEFAULT") && W(i + 1, "VALUES"))) {
                matched = true;
            }  // INSERT ... EXEC (and anything else) stays unmatched
        } else if (verb == QLatin1String("UPDATE")) {
            i = skipTop(i);
            if (i >= 0 && !W(i, "STATISTICS")) i = skipName(i);
            else i = -1;
            if (i >= 0 && W(i, "WITH") && S(i + 1, '(')) i = skipGroup(i + 1);
            if (i >= 0 && W(i, "SET")) {
                allow(i);
                matched = true;
            }
        } else if (verb == QLatin1String("DELETE")) {
            matched = true;
        } else if (verb == QLatin1String("MERGE")) {
            merge = matched = true;
        } else if (!cte && verb == QLatin1String("CREATE")) {
            if (W(i, "OR") && W(i + 1, "ALTER") && W(i + 2, "VIEW")) {
                allow(i + 1);
                i += 2;
            }
            while (W(i, "UNIQUE") || W(i, "CLUSTERED") || W(i, "NONCLUSTERED")
                   || W(i, "COLUMNSTORE"))
                ++i;
            if (W(i, "TABLE")) {
                tableDdl = matched = true;
            } else if (W(i, "INDEX")) {
                matched = true;
            } else if (W(i, "VIEW")) {
                // VIEW name [(cols)] [WITH attr, ...] AS [WITH ctes] SELECT
                i = skipName(i + 1);
                if (i >= 0 && S(i, '(')) i = skipGroup(i);
                if (i >= 0 && W(i, "WITH")) {
                    ++i;
                    while (i < n && !W(i, "AS") && (T[i].word || S(i, ','))) ++i;
                }
                if (i >= 0 && W(i, "AS")) {
                    ++i;
                    if (W(i, "WITH")) i = skipCtes(i + 1);
                    if (W(i, "SELECT")) {
                        selectSlots.insert(i);
                        selectSource = true;
                        matched = true;
                    }
                }
            }
        } else if (!cte && verb == QLatin1String("ALTER") && W(i, "TABLE")) {
            tableDdl = matched = true;
            i = skipName(i + 1);
            // The one action keyword right after the table name.
            if (W(i, "ALTER") && W(i + 1, "COLUMN"))
                allow(i);
            else if (W(i, "DROP") && (W(i + 1, "COLUMN") || W(i + 1, "CONSTRAINT")))
                allow(i);
        } else if (!cte && verb == QLatin1String("DROP")
                   && (W(i, "TABLE") || W(i, "INDEX") || W(i, "VIEW"))) {
            matched = true;
        } else if (!cte && verb == QLatin1String("TRUNCATE") && W(i, "TABLE")) {
            matched = true;
        }
        if (matched && verb != QLatin1String("SELECT")) {
            allow(v);
            g.writeForm = true;
        }
    }
    if (!matched) {
        g.allowed.clear();
        selectSlots.clear();
        selectSource = merge = tableDdl = false;
    }

    // One pass for the slots inside the statement and for words that can only
    // begin another statement.
    auto second = [&g](const QString &w) { if (g.secondStatement.isEmpty()) g.secondStatement = w; };
    int caseDepth = 0;
    int pendingWhen = 0;  // 1: WHEN MATCHED / NOT MATCHED BY SOURCE, 2: WHEN NOT MATCHED [BY TARGET]
    QSet<int> referenceDepths;
    int firstSelect = selectSlots.isEmpty() ? n : *std::min_element(selectSlots.begin(), selectSlots.end());
    for (int k = 0; k < n; ++k) {
        const GrammarTok &t = T[k];
        if (!t.word) {
            // ODBC escape {call proc} / {?= call proc}: the driver runs it as EXEC.
            if (t.text == QLatin1String("{")) {
                int m = k + 1;
                while (S(m, '?') || S(m, '=')) ++m;
                if (W(m, "CALL")) {
                    g.odbcCall = true;
                    second(QStringLiteral("{call}"));
                }
            }
            // A parenthesised query after a finished operand (`SET a = 1 (SELECT ...)`)
            // is a statement of its own; a subquery follows an operator or a keyword.
            if (t.text == QLatin1String("(") && t.depth == 0 && k > 0
                && (W(k + 1, "SELECT") || W(k + 1, "WITH"))) {
                static const QSet<QString> before = {
                    "IN", "EXISTS", "ANY", "ALL", "SOME", "FROM", "JOIN", "APPLY", "USING",
                    "UNION", "EXCEPT", "INTERSECT", "AND", "OR", "NOT", "WHEN", "THEN", "ELSE",
                    "CASE", "ON", "WHERE", "HAVING", "AS", "BETWEEN", "LIKE", "TOP", "RETURN",
                    "BY", "IS", "SELECT", "SET", "VALUES"};
                const GrammarTok &p = T[k - 1];
                const bool ok = p.word ? (!p.text[0].isDigit() && before.contains(p.text))
                                       : QStringLiteral("=<>+-*/%,(&|^!~").contains(p.text);
                if (!ok) second(QStringLiteral("(SELECT"));
            }
            continue;
        }
        if (g.qualified.value(t.wordIdx)) continue;
        const QString &w = t.text;
        // SQL Server names never start with a digit, so it ends a number where
        // a letter begins: `1DROP TABLE x` is 1 then DROP, `0xUPDATE` is 0x
        // then UPDATE. Any statement word at the end of a digit-led word counts,
        // and of the word after a number's '.' (`1.EDROP` is the float 1.E, DROP).
        const bool numberTail = S(k - 1, '.') && k >= 2 && T[k - 2].word
                                && T[k - 2].text[0].isDigit();
        if (w[0].isDigit() || numberTail) {
            const QString next = (k + 1 < n && T[k + 1].word) ? T[k + 1].text : QString();
            for (int c = 1; c < w.size(); ++c) {
                if (!w[c].isLetter()) continue;
                const QString tail = w.mid(c);
                if (tsqlBatchKeywords().contains(tail) || tsqlDangerousProcedures().contains(tail)
                    || tsqlConditionalBatchKeyword(tail, next)) {
                    if (g.gluedKeyword.isEmpty())
                        g.gluedKeyword = tsqlConditionalBatchKeyword(tail, next)
                                             ? tail + QLatin1Char(' ') + next : tail;
                    second(tail);
                    break;
                }
                if (tail == QLatin1String("SELECT") || tail == QLatin1String("IF")
                    || tail == QLatin1String("GO") || tail == QLatin1String("PRINT")
                    || tail == QLatin1String("THROW") || tail == QLatin1String("RETURN")
                    || tail == QLatin1String("WITH")) {
                    second(tail);
                    break;
                }
            }
            if (w[0].isDigit()) continue;  // a number; a number's tail word may still be a keyword
        }
        if (w == QLatin1String("REFERENCES")) referenceDepths.insert(t.depth);
        // Referential actions: REFERENCES u (id) ON DELETE CASCADE | NO ACTION | SET NULL,
        // at the depth of the REFERENCES clause they end.
        if (tableDdl && referenceDepths.contains(t.depth) && W(k - 1, "ON")
            && (w == QLatin1String("DELETE") || w == QLatin1String("UPDATE"))) {
            if (W(k + 1, "CASCADE") || (W(k + 1, "NO") && W(k + 2, "ACTION"))) {
                allow(k);
            } else if (W(k + 1, "SET") && (W(k + 2, "NULL") || W(k + 2, "DEFAULT"))) {
                allow(k);
                allow(k + 1);
            }
        }
        if (merge && t.depth == 0) {
            if (w == QLatin1String("CASE")) {
                ++caseDepth;
            } else if (w == QLatin1String("END")) {
                if (caseDepth > 0) --caseDepth;
            } else if (w == QLatin1String("WHEN") && caseDepth == 0) {
                if (W(k + 1, "MATCHED"))
                    pendingWhen = 1;
                else if (W(k + 1, "NOT") && W(k + 2, "MATCHED"))
                    pendingWhen = (W(k + 3, "BY") && W(k + 4, "SOURCE")) ? 1 : 2;
                else
                    pendingWhen = 0;
            } else if (w == QLatin1String("THEN") && caseDepth == 0 && pendingWhen) {
                // Each WHEN clause has exactly one action.
                if (pendingWhen == 1 && W(k + 1, "UPDATE") && W(k + 2, "SET")) {
                    allow(k + 1);
                    allow(k + 2);
                } else if (pendingWhen == 1 && W(k + 1, "DELETE")) {
                    allow(k + 1);
                } else if (pendingWhen == 2 && W(k + 1, "INSERT")) {
                    allow(k + 1);
                }
                pendingWhen = 0;
            }
        }
        if (w == QLatin1String("SELECT")) {
            if (t.depth > 0 || selectSlots.contains(k)) continue;
            const bool setOp = selectSource && k > firstSelect
                && (W(k - 1, "UNION") || W(k - 1, "EXCEPT") || W(k - 1, "INTERSECT")
                    || (W(k - 1, "ALL") && W(k - 2, "UNION")));
            if (!setOp) second(w);
        } else if (w == QLatin1String("INTO")) {
            if (t.depth > 0) second(QStringLiteral("SELECT ... INTO"));  // never inside parentheses
        } else if (w == QLatin1String("IF")) {
            // Only DROP TABLE|INDEX|VIEW IF EXISTS and ALTER TABLE ... DROP COLUMN|CONSTRAINT IF EXISTS.
            const bool dropIf = W(k + 1, "EXISTS") && k >= 2 && T[k - 2].word
                && T[k - 2].text == QLatin1String("DROP") && g.allowed.contains(T[k - 2].wordIdx)
                && (W(k - 1, "TABLE") || W(k - 1, "INDEX") || W(k - 1, "VIEW")
                    || W(k - 1, "COLUMN") || W(k - 1, "CONSTRAINT"));
            if (!dropIf) second(w);
        } else if (w == QLatin1String("GO")) {
            if (t.depth == 0 && !S(k + 1, '=')) second(w);
        } else if (w == QLatin1String("PRINT") || w == QLatin1String("THROW")
                   || w == QLatin1String("RETURN") || w == QLatin1String("BREAK")
                   || w == QLatin1String("CONTINUE") || w == QLatin1String("READTEXT")) {
            second(w);
        } else if (w == QLatin1String("ADD")
                   && (W(k + 1, "SIGNATURE") || W(k + 1, "COUNTERSIGNATURE")
                       || W(k + 1, "SENSITIVITY"))) {
            second(w + QLatin1Char(' ') + T[k + 1].text);
        }
    }
    return g;
}

// How a table reference can make DuckDB read a file (replacement scan).
enum class FileTableRef { None, String, QuotedPath, DottedFile };

// DuckDB reads these as a file scan in table position: a string
// (FROM 'path-or-url', JOIN 'x', DESCRIBE TABLE 'x'), a quoted name that looks
// like a path (FROM "/abs/x.csv"), or a dotted name ending in a data-file
// extension (FROM data.csv, "data"."csv": DuckDB joins the parts into a path).
static FileTableRef fileUsedAsTable(const QString &stmt) {
    // Words after which the next token is a table reference.
    static const QSet<QString> lead = {"FROM", "JOIN", ",", "(", "ONLY", "TABLE", "SHOW",
                                       "PIVOT", "UNPIVOT", "PIVOT_WIDER", "PIVOT_LONGER",
                                       "SUMMARIZE", "DESCRIBE", "DESC"};
    static const QSet<QString> enders = {
        "WHERE", "GROUP", "ORDER", "HAVING", "LIMIT", "QUALIFY", "WINDOW",
        "UNION", "EXCEPT", "INTERSECT", "SELECT", "ON", "USING", "OFFSET",
        "FETCH", "RETURNING", "SET", "VALUES"};
    // DuckDB statements that take a table ref first (PIVOT 'x.csv' ON ...).
    static const QSet<QString> tableFirst = {
        "PIVOT", "UNPIVOT", "PIVOT_WIDER", "PIVOT_LONGER", "SUMMARIZE", "DESCRIBE"};
    // ... and words that do so only as a statement start (ORDER BY a DESC, 'x' and
    // a column named show stay reads): DESC x, SHOW x, TABLE x, DESCRIBE TABLE x.
    static const QSet<QString> leadingOnly = {"DESC", "SHOW", "TABLE"};
    static const QSet<QString> tableAfter = {"DESCRIBE", "DESC", "SHOW", "SUMMARIZE"};
    QVector<bool> inFrom{false};
    QVector<bool> valuesRows{false};  // inside FROM VALUES (..), (..) before its alias
    QString prev, prev2;  // previous two significant tokens at any depth
    const int n = stmt.size();
    auto readWord = [&](int at, int *end) {
        int j = at;
        while (j < n && isWordChar(stmt[j])) ++j;
        *end = j;
        return stmt.mid(at, j - at).toUpper();
    };
    for (int i = 0; i < n;) {
        const QChar c = stmt[i];
        if (c.isSpace()) { ++i; continue; }
        if (isWordChar(c)) {
            int j;
            const QString w = readWord(i, &j);
            if (inFrom.last() && lead.contains(prev)) {
                // The table name, with any .part continuation.
                bool path = (w == QLatin1String("QIDPATH"));
                QString last = w;
                int parts = 1;
                int k = j;
                for (;;) {
                    while (k < n && stmt[k].isSpace()) ++k;
                    if (k >= n || stmt[k] != QLatin1Char('.')) break;
                    ++k;
                    while (k < n && stmt[k].isSpace()) ++k;
                    int e;
                    const QString part = readWord(k, &e);
                    if (part.isEmpty()) break;
                    if (part == QLatin1String("QIDPATH")) path = true;
                    last = part;
                    ++parts;
                    k = e;
                }
                if (path) return FileTableRef::QuotedPath;
                if (last.startsWith(QLatin1String("QID_"))) last = last.mid(4);
                if (parts > 1 && dataFileExtensions().contains(last))
                    return FileTableRef::DottedFile;
            }
            const bool statementStart = prev.isEmpty() || prev == QLatin1String("(")
                || (w == QLatin1String("TABLE") && tableAfter.contains(prev));
            valuesRows.last() = false;  // a word after the rows is the alias: list over
            if (w == QLatin1String("VALUES") && inFrom.last()) {
                // FROM VALUES (1) v, data.csv: the table list goes on after the rows.
                valuesRows.last() = true;
            } else if (w == QLatin1String("FROM") || w == QLatin1String("JOIN")
                       || tableFirst.contains(w) || (leadingOnly.contains(w) && statementStart)) {
                inFrom.last() = true;
            } else if (enders.contains(w)) {
                inFrom.last() = false;
            }
            prev2 = prev; prev = w; i = j;
            continue;
        }
        if (c == QLatin1Char('(')) {
            // A '(' in table position opens a subquery or a joined-table group:
            // FROM ('x.csv' CROSS JOIN t) scans the file too. A VALUES row is not.
            const bool row = valuesRows.last()
                && (prev == QLatin1String(",") || prev == QLatin1String("VALUES"));
            inFrom.append(inFrom.last() && lead.contains(prev) && !row);
            valuesRows.append(false);
        } else if (c == QLatin1Char(')') && inFrom.size() > 1) {
            inFrom.removeLast();
            valuesRows.removeLast();
        } else if (c == QLatin1Char('\'') && inFrom.last()) {
            static const QSet<QString> prefix = {"E", "N", "X", "B", "U"};
            if (lead.contains(prev) || (prefix.contains(prev) && lead.contains(prev2)))
                return FileTableRef::String;
        }
        prev2 = prev; prev = QString(c); ++i;
    }
    return FileTableRef::None;
}

// Option words EXPLAIN / DESCRIBE take before the explained statement, bare
// (Postgres ANALYZE VERBOSE, MySQL EXTENDED / PARTITIONS / FORMAT=JSON, SQLite
// QUERY PLAN) or in a Postgres / DuckDB option list (ANALYZE, BUFFERS, FORMAT JSON).
static const QSet<QString> &explainOptionWords() {
    static const QSet<QString> k = {
        "ANALYZE", "ANALYSE", "VERBOSE", "COSTS", "SETTINGS", "GENERIC_PLAN", "BUFFERS",
        "SERIALIZE", "WAL", "TIMING", "SUMMARY", "MEMORY", "FORMAT", "TRUE", "FALSE",
        "ON", "OFF", "NONE", "TEXT", "BINARY", "XML", "JSON", "YAML", "HTML", "GRAPHVIZ",
        "TREE", "TRADITIONAL"};
    return k;
}

// Where the explained statement begins in a stripped EXPLAIN / DESCRIBE / DESC
// statement, after the verb and its options. A parenthesised group counts as an
// option list only if it holds nothing but option words, numbers and ',' '=' or
// strings; anything else (EXPLAIN (DELETE ...)) is where the body starts.
static int explainBodyStart(const QString &stmt) {
    const int n = stmt.size();
    int i = 0;
    auto skipSpace = [&] { while (i < n && stmt[i].isSpace()) ++i; };
    auto wordEnd = [&](int at) { while (at < n && isWordChar(stmt[at])) ++at; return at; };
    while (i < n && !isWordChar(stmt[i])) ++i;  // (EXPLAIN ...)
    i = wordEnd(i);  // the verb itself: the body is always strictly shorter
    for (;;) {
        skipSpace();
        if (i >= n) return n;
        if (stmt[i] == QLatin1Char('(')) {
            int j = i + 1;
            bool options = true;
            while (j < n && stmt[j] != QLatin1Char(')')) {
                if (isWordChar(stmt[j])) {
                    const int e = wordEnd(j);
                    QString w = stmt.mid(j, e - j).toUpper();
                    if (w.startsWith(QLatin1String("QID_"))) w = w.mid(4);  // ("analyze")
                    bool digits = true;
                    for (const QChar d : w) digits = digits && d.isDigit();
                    if (!digits && !explainOptionWords().contains(w)) { options = false; break; }
                    j = e;
                    continue;
                }
                const QChar ch = stmt[j];
                if (!(ch.isSpace() || ch == QLatin1Char(',') || ch == QLatin1Char('\'')
                      || ch == QLatin1Char('='))) { options = false; break; }
                ++j;
            }
            if (!options || j >= n) return i;
            i = j + 1;
            continue;
        }
        if (!isWordChar(stmt[i])) return i;
        const int e = wordEnd(i);
        const QString w = stmt.mid(i, e - i).toUpper();
        if (w == QLatin1String("ANALYZE") || w == QLatin1String("ANALYSE")
            || w == QLatin1String("VERBOSE") || w == QLatin1String("EXTENDED")
            || w == QLatin1String("PARTITIONS")) {
            i = e;
            continue;
        }
        if (w == QLatin1String("QUERY")) {  // SQLite EXPLAIN QUERY PLAN
            int k = e;
            while (k < n && stmt[k].isSpace()) ++k;
            const int pe = wordEnd(k);
            if (stmt.mid(k, pe - k).toUpper() != QLatin1String("PLAN")) return i;
            i = pe;
            continue;
        }
        if (w == QLatin1String("FORMAT")) {  // MySQL FORMAT = JSON | TREE | TRADITIONAL
            i = e;
            skipSpace();
            if (i < n && stmt[i] == QLatin1Char('=')) ++i;
            skipSpace();
            if (i < n && stmt[i] == QLatin1Char('\'')) ++i;
            else i = wordEnd(i);
            continue;
        }
        return i;
    }
}

// MySQL EXPLAIN / DESCRIBE tbl [col | 'pattern'] and DuckDB DESCRIBE tbl: only
// (dotted) names and an optional string, with no statement keyword among them.
static bool isObjectNameOnly(const QString &body, const QStringList &words) {
    if (words.size() > 4) return false;
    for (const QChar c : body)
        if (!(isWordChar(c) || c.isSpace() || c == QLatin1Char('.') || c == QLatin1Char('\'')))
            return false;
    static const QSet<QString> extra = {"DO", "FOR", "INTO", "HANDLER", "CONNECTION",
                                        "ANALYZE", "ANALYSE", "QUERY", "PLAN", "FORMAT"};
    for (const QString &w : words)
        if (forbiddenKeywords().contains(w) || mutationBaseKeywords().contains(w)
            || tsqlBatchKeywords().contains(w) || readBaseKeywords().contains(w)
            || extra.contains(w))
            return false;
    return true;
}

// Classify one already-stripped statement. Sets *mutation / *readOnly and, on
// rejection, *why.
static void classifyOneStatement(const QString &stmt, bool *mutation,
                                 bool *readOnly, QString *why,
                                 bool restrictFilesystem = false,
                                 bool strictBatch = false, int explainDepth = 0,
                                 bool *hard = nullptr, bool writeGrammar = false) {
    // Marks a refusal that approval must never override (v0.1.133).
    auto hardStop = [hard]() { if (hard) *hard = true; };
    const QStringList toks = wordTokens(stmt);
    const QVector<StructToken> stoks = structTokens(stmt);
    *mutation = false;
    *readOnly = false;
    if (toks.isEmpty()) { if (why) *why = QStringLiteral("empty statement"); return; }

    const QString base = toks.first();
    const bool hasReturning = toks.contains(QStringLiteral("RETURNING"));
    bool hasInto = toks.contains(QStringLiteral("INTO"));
    if (hasInto && (base == QStringLiteral("UNPIVOT") || base == QStringLiteral("PIVOT_LONGER"))) {
        // DuckDB UNPIVOT ... INTO NAME k VALUE v names output columns, not a table.
        hasInto = false;
        for (int t = 0; t < toks.size(); ++t)
            if (toks[t] == QStringLiteral("INTO") && toks.value(t + 1) != QStringLiteral("NAME"))
                hasInto = true;
    }
    // SELECT ... INTO creates a table; distinguish from INSERT/IMPORT INTO.
    const bool selectInto = hasInto && base != QStringLiteral("INSERT")
                          && base != QStringLiteral("IMPORT")
                          && base != QStringLiteral("REPLACE");

    *mutation = mutationBaseKeywords().contains(base) || hasReturning || selectInto;

    // Every hard-fail check below scans the WHOLE statement and nothing in this
    // block returns: a soft finding (a lock clause, NEXT VALUE FOR) once returned
    // early and hid a later EXEC xp_cmdshell / dblink_exec / pg_read_file from the
    // approval path. The first hard reason wins the message; any hard reason wins
    // over any soft one, whatever the token order.
    QString hardWhy, softWhy;
    auto noteHard = [&hardWhy](const QString &r) { if (hardWhy.isEmpty()) hardWhy = r; };
    auto noteSoft = [&softWhy](const QString &r) { if (softWhy.isEmpty()) softWhy = r; };
    if (restrictFilesystem) {
        switch (fileUsedAsTable(stmt)) {
        case FileTableRef::String:
            noteHard(QStringLiteral(
                "a quoted string used as a table name is read as a file or URL and is not allowed"));
            break;
        case FileTableRef::QuotedPath:
            noteHard(QStringLiteral(
                "a quoted table name that looks like a file path, URL or glob is read as a "
                "file and is not allowed"));
            break;
        case FileTableRef::DottedFile:
            noteHard(QStringLiteral(
                "a table name ending in a data-file extension (like data.csv) is read as a "
                "file and is not allowed"));
            break;
        case FileTableRef::None:
            break;
        }
    }

    // F2 — side-effecting / pass-through FUNCTION names and the T-SQL
    // NEXT VALUE FOR sequence-consumption keyword sequence. A bare function name
    // carries no forbidden verb, and OPENQUERY(srv,'DELETE ...') hides its DML
    // inside a string literal that stripSqlNoise blanks. Detected here (even
    // under a SELECT base) so they route to the human approval gate: not
    // read-only AND flagged as a mutation.
    for (int idx = 0; idx < stoks.size(); ++idx) {
        const StructToken &tk = stoks[idx];
        // "read_text"(...) / `load_file`(...) — a quoted name is still a call.
        const QString fn = tk.text.startsWith(QLatin1String("QID_")) ? tk.text.mid(4) : tk.text;
        if (tk.callsFunction && isSideEffectFunction(fn)) {
            *mutation = true;
            noteHard(QStringLiteral(
                "call to the side-effecting function '%1' requires approval")
                .arg(fn));
            continue;
        }
        // MCP run_sql path only: DuckDB filesystem-reading functions are a
        // read-only SQL construct the classifier would otherwise pass, but
        // they leak arbitrary files. Reject call-form use; a column/string
        // literal of the same name (callsFunction==false) stays safe.
        if (restrictFilesystem && tk.callsFunction
            && fileReadingFunctions().contains(fn)) {
            noteHard(QStringLiteral(
                "filesystem-reading function '%1' is not allowed").arg(fn));
            continue;
        }
        if (tk.text == QStringLiteral("NEXT") && idx + 2 < stoks.size()
            && stoks[idx + 1].text == QStringLiteral("VALUE")
            && stoks[idx + 2].text == QStringLiteral("FOR")) {
            *mutation = true;
            noteSoft(QStringLiteral(
                "NEXT VALUE FOR advances a sequence (a state change)"));
            continue;
        }
        // Locking reads hold row / table locks: FOR UPDATE, FOR SHARE,
        // FOR NO KEY UPDATE, FOR KEY SHARE, LOCK IN SHARE MODE, and the T-SQL
        // lock hints. PIVOT (... FOR update IN (...)) names a column instead.
        auto word = [&](int k) {
            return k < stoks.size() ? stoks[k].text : QString();
        };
        QString lockClause;
        if (tk.text == QLatin1String("FOR") && !tk.afterDot) {
            const QString w1 = word(idx + 1), w2 = word(idx + 2), w3 = word(idx + 3);
            if ((w1 == QLatin1String("UPDATE") || w1 == QLatin1String("SHARE"))
                && w2 != QLatin1String("IN"))
                lockClause = QStringLiteral("FOR ") + w1;
            else if (w1 == QLatin1String("NO") && w2 == QLatin1String("KEY")
                     && w3 == QLatin1String("UPDATE"))
                lockClause = QStringLiteral("FOR NO KEY UPDATE");
            else if (w1 == QLatin1String("KEY") && w2 == QLatin1String("SHARE"))
                lockClause = QStringLiteral("FOR KEY SHARE");
        } else if (tk.text == QLatin1String("LOCK") && !tk.afterDot
                   && word(idx + 1) == QLatin1String("IN") && word(idx + 2) == QLatin1String("SHARE")
                   && word(idx + 3) == QLatin1String("MODE")) {
            lockClause = QStringLiteral("LOCK IN SHARE MODE");
        } else if (!tk.afterDot && !tk.afterAs && !tk.callsFunction) {
            static const QSet<QString> lockHints = {"UPDLOCK", "XLOCK", "TABLOCK", "TABLOCKX",
                                                    "HOLDLOCK"};
            if (lockHints.contains(tk.text)) lockClause = tk.text;
        }
        if (!lockClause.isEmpty()) {
            *mutation = true;
            noteSoft(QStringLiteral(
                "row-locking clause '%1' takes locks and requires approval").arg(lockClause));
        }
    }

    // SQL Server runs `SELECT 1 DROP TABLE x` as two statements (no ';' needed).
    if (strictBatch) {
        // An approved write (writeGrammar): the statement's own keywords in
        // their grammatical slots are not another statement (tsqlWriteGrammar).
        // Name parts follow a name's '.', never a number's (`1. DROP ...`), and
        // an alias gets no pass: a keyword-named alias needs brackets anyway.
        // Both modes use its SQL Server lexing facts: a number ends where a
        // letter begins (`1DROP`, `2.DELETE` are a number and a statement), an
        // ODBC {call} runs a procedure, and USE HINT is only a hint inside
        // OPTION ( ... ). These only ever add refusals to the read scan.
        TsqlWriteGrammar grammar = tsqlWriteGrammar(stmt);
        if (grammar.qualified.size() != stoks.size()) {
            grammar = TsqlWriteGrammar();
            grammar.qualified = QVector<bool>(stoks.size(), false);
            grammar.depth = QVector<int>(stoks.size(), 0);
            grammar.inOption = QVector<bool>(stoks.size(), false);
            grammar.secondStatement = QStringLiteral("(unparsed)");
            grammar.gluedKeyword = QStringLiteral("(unparsed)");
        }
        if (!grammar.gluedKeyword.isEmpty()) {
            *mutation = true;
            noteHard(QStringLiteral(
                "T-SQL statement keyword '%1' starts another statement "
                "(this driver runs batches without ';')").arg(grammar.gluedKeyword));
        }
        if (grammar.odbcCall) {
            *mutation = true;
            noteHard(QStringLiteral(
                "an ODBC {call} escape runs a procedure (this driver runs it as EXEC)"));
        }
        if (writeGrammar) {
            if (grammar.writeForm) *mutation = true;
            if (!grammar.secondStatement.isEmpty()) {
                *mutation = true;
                noteHard(QStringLiteral(
                    "T-SQL statement keyword '%1' starts another statement "
                    "(this driver runs batches without ';')").arg(grammar.secondStatement));
            }
        }
        for (int idx = 0; idx < stoks.size(); ++idx) {
            const StructToken &tk = stoks[idx];
            const QString next = (idx + 1 < stoks.size()) ? stoks[idx + 1].text : QString();
            // A name part follows a name's '.', never a number's (`2.DELETE`).
            const bool afterDot = grammar.qualified[idx] && (writeGrammar || tk.afterDot);
            const bool afterAs = writeGrammar ? false : tk.afterAs;
            // Even qualified or bracketed: master..xp_cmdshell, [master]..[xp_cmdshell].
            const QString proc = tk.text.startsWith(QLatin1String("QID_")) ? tk.text.mid(4)
                                                                           : tk.text;
            if (tsqlDangerousProcedures().contains(proc)) {
                *mutation = true;
                noteHard(QStringLiteral(
                    "T-SQL procedure '%1' runs commands or dynamic SQL").arg(proc));
                continue;
            }
            if (!afterDot && !afterAs && tsqlConditionalBatchKeyword(tk.text, next)) {
                *mutation = true;
                noteHard(QStringLiteral(
                    "T-SQL statement keyword '%1 %2' starts another statement "
                    "(this driver runs batches without ';')").arg(tk.text, next));
                continue;
            }
            if (afterDot || afterAs || !tsqlBatchKeywords().contains(tk.text)) continue;
            if (writeGrammar && grammar.allowed.contains(idx)) continue;  // this write's own keyword
            if (tk.text == QStringLiteral("MERGE")
                && (next == QStringLiteral("JOIN") || next == QStringLiteral("UNION")))
                continue;  // INNER MERGE JOIN / OPTION (MERGE JOIN|UNION)
            if (tk.text == QStringLiteral("USE") && next == QStringLiteral("HINT")
                && stoks[idx + 1].callsFunction && grammar.inOption[idx])
                continue;  // OPTION (..., USE HINT (...)); anywhere else USE switches database
            if ((tk.text == QStringLiteral("ENABLE") || tk.text == QStringLiteral("DISABLE"))
                && next != QStringLiteral("TRIGGER"))
                continue;
            *mutation = true;
            noteHard(QStringLiteral(
                "T-SQL statement keyword '%1' starts another statement "
                "(this driver runs batches without ';')").arg(tk.text));
        }
    }

    if (!hardWhy.isEmpty()) {
        if (why) *why = hardWhy;
        hardStop();
        return;
    }
    if (!softWhy.isEmpty()) {
        if (why) *why = softWhy;
        return;
    }

    if (!readBaseKeywords().contains(base)) {
        if (why) *why = QStringLiteral("'%1' is not a read-only statement").arg(base);
        return;
    }

    if (base == QLatin1String("EXPLAIN") || base == QLatin1String("DESCRIBE")
        || base == QLatin1String("DESC")) {
        // EXPLAIN ANALYZE / ANALYSE / (ANALYZE) / ("analyze") RUNS the wrapped
        // statement, and MySQL's DESCRIBE / DESC are EXPLAIN synonyms. Rather than
        // chase option spellings, skip the options and require the explained
        // statement to be read-only by these same rules (EXPLAIN ANALYZE SELECT
        // stays allowed; EXPLAIN of any write is refused, ANALYZE or not).
        if (explainDepth >= 4) {  // EXPLAIN EXPLAIN ... : bounded recursion
            if (why) *why = QStringLiteral("%1 is nested too deeply").arg(base);
            return;
        }
        const QString body = stmt.mid(explainBodyStart(stmt)).trimmed();
        const QStringList btoks = wordTokens(body);
        if (btoks.isEmpty()) { *readOnly = true; return; }  // DuckDB DESCRIBE: all tables
        bool innerMut = false, innerRo = false;
        QString innerWhy;
        classifyOneStatement(body, &innerMut, &innerRo, &innerWhy, restrictFilesystem,
                             strictBatch, explainDepth + 1, hard);
        const QString inner = btoks.first();
        if (readBaseKeywords().contains(inner)) {
            if (innerRo) { *readOnly = true; return; }
        } else if (isObjectNameOnly(body, btoks)) {
            *readOnly = true;  // MySQL EXPLAIN tbl [col], DuckDB DESCRIBE tbl
            return;
        }
        *mutation = *mutation || innerMut;
        if (why) *why = QStringLiteral("%1 wraps a statement that is not read-only (%2)")
                            .arg(base, innerWhy);
        return;
    }

    if (base == QStringLiteral("PRAGMA")) {
        const QString pname = toks.value(1);
        // (a) Introspection pragma: a paren argument names an object and is a
        // read. Assignment form is still nonsense on these → reject.
        if (introspectionPragmas().contains(pname)) {
            if (stmt.contains(QLatin1Char('='))) {
                if (why) *why = QStringLiteral("assignment-form PRAGMA is not allowed");
                return;
            }
            *readOnly = true;
            return;
        }
        // (b) Settable pragma: allowed ONLY as a pure read (no argument at all).
        // ANY argument — '=' assignment, '(' parens form, or a bare value token
        // after the name (PRAGMA user_version 5) — is a persistent write. This
        // closes the PRAGMA user_version(9999) parens-assignment bypass (F4).
        if (settablePragmas().contains(pname)) {
            const bool hasParen = stmt.contains(QLatin1Char('('));
            const bool hasEq    = stmt.contains(QLatin1Char('='));
            const bool hasValueToken = toks.size() > 2;  // token after the name
            if (hasParen || hasEq || hasValueToken) {
                *mutation = true;
                if (why) *why = QStringLiteral(
                    "settable PRAGMA %1 with an argument is a write").arg(pname);
                return;
            }
            *readOnly = true;
            return;
        }
        if (why) *why = QStringLiteral(
            "PRAGMA %1 is not in the read-only allowlist").arg(pname);
        return;
    }

    // F5 — a DML/DDL/side-effect keyword disqualifies a read ONLY in VERB
    // position: the statement start, a CTE/subquery body right after '(', or
    // immediately after EXPLAIN/ANALYZE. As a select-list item, alias, or a
    // name after FROM/JOIN/WHERE it is an innocent identifier that happens to
    // collide with a keyword (SELECT comment FROM posts). Scan verb slots only.
    for (int idx = 0; idx < stoks.size(); ++idx) {
        const StructToken &tk = stoks[idx];
        if (tk.verbSlot && forbiddenKeywords().contains(tk.text)
            && !keywordUsedAsArgument(stoks, idx)
            && !(tk.exprParen && exprOperandFollows(tk.next))) {
            // A mutation verb in a verb slot — notably the OUTER verb of a
            // leading-CTE statement (WITH c AS (SELECT 1) DELETE FROM t) — is a
            // genuine write. Surface it to the human-approval gate (isMutation),
            // not just the read gate, so it never runs silently.
            if (mutationBaseKeywords().contains(tk.text)) *mutation = true;
            if (why) *why = QStringLiteral(
                "statement contains the write/side-effect keyword '%1' "
                "in verb position").arg(tk.text);
            return;
        }
    }
    if (selectInto) {
        if (why) *why = QStringLiteral("SELECT ... INTO creates a table");
        return;
    }
    if (hasReturning) {
        if (why) *why = QStringLiteral("RETURNING implies a data modification");
        return;
    }
    *readOnly = true;
}

// A UTF-16 surrogate without its pair: converting the text to UTF-8 for the
// driver replaces it, so the database would read different text.
static bool hasLoneSurrogate(const QString &s) {
    for (int i = 0; i < s.size(); ++i) {
        const QChar c = s[i];
        if (c.isHighSurrogate() && i + 1 < s.size() && s[i + 1].isLowSurrogate()) {
            ++i;
            continue;
        }
        if (c.isSurrogate()) return true;
    }
    return false;
}

// Classify under one lexing mode.
static SqlVerdict classifyLexed(const QString &sql, const LexMode &mode,
                                bool restrictFilesystem, bool strictBatch,
                                bool writeGrammar = false) {
    SqlVerdict v;
    LexFlags flags;
    const QStringList stmts = splitStatements(stripSqlNoise(sql, mode, &flags));
    const bool loneSurrogate = hasLoneSurrogate(sql);
    // Text that is all comment is empty, unless the comment itself is refused
    // below (an engine may read part of it as a statement).
    if (stmts.isEmpty() && !flags.nestedComment && !flags.lineBreakInComment
        && !flags.unicodeQuote && !sql.contains(QChar(0)) && !loneSurrogate) {
        v.reason = QStringLiteral("empty query");
        return v;
    }
    v.singleStatement = (stmts.size() == 1);
    v.statementCount = stmts.size();

    bool anyMutation = false;
    bool allReadOnly = true;
    QString firstReason;
    for (const QString &st : stmts) {
        bool mut = false, ro = false, hard = false;
        QString why;
        classifyOneStatement(st, &mut, &ro, &why, restrictFilesystem, strictBatch, 0, &hard,
                             writeGrammar);
        if (hard && !v.hardFail) {
            v.hardFail = true;
            v.hardReason = why;
        }
        if (mut) anyMutation = true;
        if (!ro) {
            allReadOnly = false;
            if (firstReason.isEmpty()) firstReason = why;
        }
    }

    v.mutation = anyMutation;
    v.readOnly = v.singleStatement && allReadOnly;
    // Engine-ambiguous lexing: refuse outright, whatever the tokens above said
    // (the mutation verdict from this mode's reading is kept for the approval card).
    if (flags.nestedComment) {
        v.readOnly = false;
        v.reason = QStringLiteral(
            "a block comment containing '/*' is not allowed: nested comments are read "
            "differently by different databases and can hide a statement");
        v.hardFail = true;
        v.hardReason = v.reason;
        return v;
    }
    if (flags.lineBreakInComment) {
        // Refused either way; the mutation verdict (the approval card, the
        // notebook's warning) also counts what an engine that ends the
        // comment at the break would run.
        LexMode other = mode;
        other.breakEndsComment = true;
        v.mutation = v.mutation
            || classifyLexed(sql, other, restrictFilesystem, strictBatch, writeGrammar).mutation;
        v.readOnly = false;
        v.reason = QStringLiteral(
            "a comment contains a line-break character (a lone carriage return, vertical "
            "tab, form feed, NEL, U+2028, U+2029 or NUL) that databases read differently, "
            "so text after it could run as a statement; retype the comment on lines that "
            "end normally");
        v.hardFail = true;
        v.hardReason = v.reason;
        return v;
    }
    if (sql.contains(QChar(0))) {
        v.readOnly = false;
        v.reason = QStringLiteral(
            "the query contains a NUL character: some databases stop reading at it and "
            "would run different text from what was checked; remove it");
        v.hardFail = true;
        v.hardReason = v.reason;
        return v;
    }
    if (loneSurrogate) {
        v.readOnly = false;
        v.reason = QStringLiteral(
            "the query contains an invalid character (half of a UTF-16 surrogate pair) "
            "that is changed when the text is sent to the database; remove it");
        v.hardFail = true;
        v.hardReason = v.reason;
        return v;
    }
    if (flags.unicodeQuote) {
        v.readOnly = false;
        v.reason = QStringLiteral(
            "Unicode-escaped U&\"...\" / U&'...' names and strings are not allowed "
            "(escapes can spell a blocked function name)");
        v.hardFail = true;
        v.hardReason = v.reason;
        return v;
    }
    if (!v.readOnly) {
        v.reason = !v.singleStatement
            ? QStringLiteral("multiple statements are not allowed "
                             "(possible statement stacking)")
            : (firstReason.isEmpty()
                   ? QStringLiteral("not a read-only query")
                   : firstReason);
    }
    return v;
}

// Std, [brackets], SQLite, Postgres, DuckDB, legacy PG, MySQL x3: every
// engine family's lexing.
static const QVector<LexMode> &allLexModes() {
    static const QVector<LexMode> modes = [] {
        LexMode std_, brk, sqlite, pg, pgOld, my, myAnsi, myNoBs;
        std_.nestedComments = brk.nestedComments = pg.nestedComments = pgOld.nestedComments = true;
        brk.backticks = pg.backticks = pgOld.backticks = false;
        brk.brackets = true;
        pg.backslashE = pg.dollarQuotes = true;
        pgOld.backslashSingle = pgOld.dollarQuotes = true;
        my.backslashSingle = my.backslashDouble = my.mysqlComments = true;
        myAnsi.backslashSingle = myAnsi.mysqlComments = true;
        myNoBs.mysqlComments = true;
        my.mysqlDashRule = myAnsi.mysqlDashRule = myNoBs.mysqlDashRule = true;
        // SQLite reads both [name] and `name` as names, and closes /* at the
        // first */ (a '/*' inside a comment is refused in every mode anyway).
        sqlite.brackets = true;
        LexMode duck = pg;  // Postgres lexing after DuckDB's Unicode-space pass
        duck.unicodeSpaces = true;
        return QVector<LexMode>{std_, brk, sqlite, pg, duck, pgOld, my, myAnsi, myNoBs};
    }();
    return modes;
}

// DuckDB, SQLite and PostgreSQL always start a comment at '--'; only MySQL /
// MariaDB require a space after it. A driver that may reach MySQL (QMYSQL,
// QMARIADB, ODBC, an unknown or empty driver) keeps that reading too.
static bool driverMayBeMySql(const QString &driver) {
    return !(driver.compare(QStringLiteral("DUCKDB"), Qt::CaseInsensitive) == 0
             || driver == QStringLiteral("QSQLITE") || driver == QStringLiteral("QPSQL"));
}

// The lexing modes for a driver: without the MySQL '--' reading when the
// engine cannot be MySQL.
static const QVector<LexMode> &lexModesFor(bool mysqlPossible) {
    static const QVector<LexMode> noMySqlDash = [] {
        QVector<LexMode> m = allLexModes();
        for (LexMode &x : m) x.mysqlDashRule = false;
        return m;
    }();
    return mysqlPossible ? allLexModes() : noMySqlDash;
}

// A '--' that MySQL does not read as a comment start (not followed by an
// ASCII space or control character), outside any check of quoting.
static bool hasMySqlOnlyDash(const QString &sql) {
    for (int i = 0; i + 1 < sql.size(); ++i) {
        if (sql[i] == QLatin1Char('-') && sql[i + 1] == QLatin1Char('-')
            && i + 2 < sql.size() && sql[i + 2].unicode() > 0x20 && sql[i + 2].unicode() != 0x7F)
            return true;
    }
    return false;
}

// A backtick outside strings and comments, as an engine that does not quote
// names with backticks reads the text.
static bool hasBareBacktick(const QString &sql) {
    LexMode m;
    m.nestedComments = true;
    m.backticks = false;
    m.brackets = true;
    return stripSqlNoise(sql, m).contains(QLatin1Char('`'));
}

// `writeGrammar` (approved writes only): with strictBatch, a batch keyword in
// its slot of one recognized write (tsqlWriteGrammar) is not another statement.
static SqlVerdict classifySqlImpl(const QString &sql, bool restrictFilesystem, bool strictBatch,
                                  bool writeGrammar, bool mysqlPossible) {
    // Read-only only if every lexing mode agrees.
    SqlVerdict out;
    out.singleStatement = true;
    out.readOnly = true;
    for (const LexMode &m : lexModesFor(mysqlPossible)) {
        // The batch-keyword scan models SQL Server's own (bracket-aware) lexing.
        const bool strict = strictBatch && m.brackets;
        const SqlVerdict v = classifyLexed(sql, m, restrictFilesystem, strict,
                                           strict && writeGrammar);
        out.mutation = out.mutation || v.mutation;
        out.singleStatement = out.singleStatement && v.singleStatement;
        out.statementCount = qMax(out.statementCount, v.statementCount);
        if (v.hardFail && !out.hardFail) {
            out.hardFail = true;
            out.hardReason = v.hardReason;
        }
        if (!v.readOnly && out.readOnly) {
            out.readOnly = false;
            out.reason = v.reason;  // first (standard-first) rejection wins
        }
    }
    // A hard refusal is the decisive one: report it, not a softer reason another
    // lexing mode found first (a lock hint before an EXEC in a T-SQL batch).
    if (out.hardFail) out.reason = out.hardReason;
    // A file-reader rejection returns early; keep the full mutation verdict.
    if (restrictFilesystem && !out.mutation)
        out.mutation = classifySqlImpl(sql, false, strictBatch, writeGrammar, mysqlPossible).mutation;
    return out;
}

static const QString &mySqlDashReason() {
    static const QString r = QStringLiteral(
        "to MySQL, '--' starts a comment only when a plain space follows it, so the "
        "rest of that line would be read as SQL; retype the space after '--'");
    return r;
}

static const QString &odbcBacktickReason() {
    static const QString r = QStringLiteral(
        "on an ODBC connection backticks are not read as name quotes; use double quotes");
    return r;
}

SqlVerdict classifySql(const QString &sql, bool restrictFilesystem, bool strictBatch,
                       const QString &driver) {
    const bool mysqlPossible = driverMayBeMySql(driver);
    SqlVerdict v = classifySqlImpl(sql, restrictFilesystem, strictBatch,
                                   /*writeGrammar=*/false, mysqlPossible);
    if (v.singleStatement && v.readOnly) return v;
    // Say plainly when one engine's reading is what refused the text.
    if (mysqlPossible && hasMySqlOnlyDash(sql)) {
        const SqlVerdict alt = classifySqlImpl(sql, restrictFilesystem, strictBatch, false, false);
        if (alt.singleStatement && alt.readOnly) {
            v.reason = mySqlDashReason();
            if (v.hardFail) v.hardReason = v.reason;
            return v;
        }
    }
    if (strictBatch && hasBareBacktick(sql)) {
        v.reason = odbcBacktickReason() + QStringLiteral(" (") + v.reason + QLatin1Char(')');
        if (v.hardFail) v.hardReason = v.reason;
    }
    return v;
}

bool driverRunsUnterminatedBatches(const QString &driver) {
    return driver == QStringLiteral("QODBC") || driver == QStringLiteral("QODBC3");
}

static SqlVerdict classifyApprovedWriteImpl(const QString &sql, const QString &driver,
                                            bool mysqlPossible);

SqlVerdict classifyApprovedWrite(const QString &sql, const QString &driver) {
    const bool mysqlPossible = driverMayBeMySql(driver);
    SqlVerdict v = classifyApprovedWriteImpl(sql, driver, mysqlPossible);
    if (!v.hardFail && v.singleStatement) return v;
    // Refused: say plainly when one engine's reading is the cause. These are
    // refusals no approval overrides, like the reasons they replace.
    QString why;
    if (mysqlPossible && hasMySqlOnlyDash(sql)) {
        const SqlVerdict alt = classifyApprovedWriteImpl(sql, driver, false);
        if (!alt.hardFail && alt.singleStatement) why = mySqlDashReason();
    }
    if (why.isEmpty() && driverRunsUnterminatedBatches(driver) && hasBareBacktick(sql)) {
        const QString was = v.hardFail ? v.hardReason
                                       : QStringLiteral("more than one statement");
        why = odbcBacktickReason() + QStringLiteral(" (") + was + QLatin1Char(')');
    }
    if (!why.isEmpty()) {
        v.hardFail = true;
        v.hardReason = why;
        v.reason = why;
    }
    return v;
}

static SqlVerdict classifyApprovedWriteImpl(const QString &sql, const QString &driver,
                                            bool mysqlPossible) {
    // On a driver that runs whole batches, one ordinary write keeps its own
    // keywords (UPDATE ... SET, MERGE ... THEN INSERT); any other statement
    // keyword is still a second statement and a hard refusal.
    const bool batches = driverRunsUnterminatedBatches(driver);
    SqlVerdict v = classifySqlImpl(sql, /*restrictFilesystem=*/true, batches,
                                   /*writeGrammar=*/batches, mysqlPossible);
    if (v.hardFail) return v;
    // Statement forms that escape the database: files, network, code, session.
    static const QSet<QString> escapeBases = {
        "ATTACH", "DETACH", "COPY", "EXPORT", "IMPORT", "INSTALL", "LOAD", "CALL",
        "EXEC", "EXECUTE", "PREPARE", "DEALLOCATE", "SET", "RESET", "USE", "PRAGMA",
        "BEGIN", "START", "COMMIT", "ROLLBACK", "SAVEPOINT", "RELEASE", "LOCK", "UNLOCK",
        "DO", "HANDLER", "SHUTDOWN", "KILL"};
    static const QSet<QString> createdCode = {
        "FUNCTION", "PROCEDURE", "EXTENSION", "SECRET", "SERVER", "FOREIGN", "LANGUAGE",
        "TRIGGER", "EVENT", "RULE", "MACRO", "AGGREGATE", "OPERATOR", "CAST",
        "TRANSFORM", "SUBSCRIPTION", "PUBLICATION", "USER", "ROLE", "LOGIN"};
    auto refuse = [&v](const QString &why) {
        v.hardFail = true;
        v.hardReason = why;
        return v;
    };
    auto escapes = [](const QString &t) {
        return QStringLiteral("'%1' reads or writes files, reaches the network, runs "
                              "code or changes session state").arg(t);
    };
    // Scan the text as every engine family lexes it: MySQL runs /*! ... */ as
    // code, so a standard-only reading missed /*!LOAD DATA LOCAL INFILE ...*/.
    for (const LexMode &m : lexModesFor(mysqlPossible)) {
        const QString stripped = stripSqlNoise(sql, m);
        const QStringList toks = wordTokens(stripped);
        // The statement's verb, and the verb an EXPLAIN / DESCRIBE wraps (EXPLAIN
        // ANALYZE runs it, so EXPLAIN ANALYZE EXECUTE escapes like EXECUTE).
        QString body = stripped;
        for (int depth = 0; depth < 8; ++depth) {
            const QStringList bt = wordTokens(body);
            if (bt.isEmpty()) break;
            if (escapeBases.contains(bt.first())) return refuse(escapes(bt.first()));
            if (bt.first() != QLatin1String("EXPLAIN") && bt.first() != QLatin1String("DESCRIBE")
                && bt.first() != QLatin1String("DESC"))
                break;
            body = body.mid(explainBodyStart(body));
        }
        for (int i = 0; i < toks.size(); ++i) {
            const QString &t = toks[i];
            if (t == QLatin1String("OUTFILE") || t == QLatin1String("DUMPFILE")
                || t == QLatin1String("INFILE"))
                return refuse(escapes(t));
            if (t == QLatin1String("ALTER") && toks.value(i + 1) == QLatin1String("SYSTEM"))
                return refuse(QStringLiteral("'ALTER SYSTEM' changes the server configuration"));
            if (t == QLatin1String("CREATE") || t == QLatin1String("ALTER") ||
                t == QLatin1String("DROP")) {
                static const QSet<QString> modifiers = {
                    "OR", "REPLACE", "TEMP", "TEMPORARY", "TRUSTED", "PROCEDURAL",
                    "CONSTRAINT", "PERSISTENT", "GLOBAL", "LOCAL", "DEFINER"};
                int k = i + 1;
                while (k < toks.size() && modifiers.contains(toks[k])) ++k;
                if (k < toks.size() && createdCode.contains(toks[k]))
                    return refuse(QStringLiteral("'%1 %2' manages code, accounts or external "
                                                 "access").arg(t, toks[k]));
            }
        }
    }
    return v;
}

bool isReadOnlyQuery(const QString &sql) {
    const SqlVerdict v = classifySql(sql);
    return v.singleStatement && v.readOnly;
}

bool isMutation(const QString &sql) {
    return classifySql(sql).mutation;
}

QStringList listTables(const Record &r, bool *outOk, QString *outErrorKind) {
    if (outOk) *outOk = false;
    if (outErrorKind) outErrorKind->clear();
    QStringList tables;

    // Per-driver introspection query. Each one filters to user tables only —
    // system catalogues (sys.* on MSSQL, pg_catalog on Postgres, mysql/perf
    // schemas on MySQL, sqlite_* on SQLite) are excluded so the model isn't
    // overwhelmed with hundreds of irrelevant names.
    QString sql;
    if (r.driver == QStringLiteral("QSQLITE")) {
        sql = QStringLiteral(
            "SELECT name FROM sqlite_master WHERE type='table' "
            "AND name NOT LIKE 'sqlite_%' ORDER BY name");
    } else if (r.driver == QStringLiteral("QPSQL")) {
        sql = QStringLiteral(
            "SELECT table_name FROM information_schema.tables "
            "WHERE table_schema NOT IN ('pg_catalog','information_schema') "
            "ORDER BY table_name");
    } else if (r.driver == QStringLiteral("QMYSQL")) {
        sql = QStringLiteral(
            "SELECT table_name FROM information_schema.tables "
            "WHERE table_schema NOT IN ('mysql','information_schema',"
            "'performance_schema','sys') AND table_schema = DATABASE() "
            "ORDER BY table_name");
    } else if (r.driver == QStringLiteral("QODBC")) {
        // SQL Server-flavoured. sys.tables only lists user tables in the
        // current DB (which the connection string's DATABASE= selects).
        sql = QStringLiteral(
            "SELECT name FROM sys.tables ORDER BY name");
    } else if (r.driver.compare(QStringLiteral("DUCKDB"), Qt::CaseInsensitive) == 0) {
        // DuckDB routes through runQuery's native path below. Exclude the
        // system catalogues so only user tables/views surface.
        sql = QStringLiteral(
            "SELECT table_name FROM information_schema.tables "
            "WHERE table_schema NOT IN ('information_schema','pg_catalog') "
            "ORDER BY table_name");
    } else {
        return tables;  // unknown driver — caller reports the failure.
    }

    Record lr = r;
    if (lr.usedBy.isEmpty()) lr.usedBy = QString::fromLatin1(QT_TRANSLATE_NOOP("DuckDb", "a table listing"));
    QueryResult q = runQuery(lr, sql, 500, /*allowMutation=*/false);
    if (!q.ok) {
        if (outErrorKind) *outErrorKind = q.errorKind;
        return tables;
    }
    for (const auto &row : q.rows) {
        if (!row.isEmpty()) tables.append(row.first());
    }
    if (outOk) *outOk = true;
    return tables;
}

#ifdef NOTEPATRA_HAVE_DUCKDB
// v0.1.55 — DuckDB driver path. Routes through the native libduckdb wrapper
// instead of QSqlDatabase. Lets users connect to:
//   * .duckdb files (driver=DUCKDB, database=/path/file.duckdb)
//   * in-memory DBs  (driver=DUCKDB, database=:memory:)
//   * CSV files       (driver=DUCKDB, database=/path/file.csv)
//   * Parquet         (driver=DUCKDB, database=/path/file.parquet)
//   * JSON            (driver=DUCKDB, database=/path/file.json)
//   * S3              (driver=DUCKDB, database=s3://bucket/key,
//                      options=region;access_key_id;secret;session_token)
bool openDuckDbForRecord(const Record &r, bool allowMutation,
                         DuckDb::Client &client,
                         QString *outErr, QString *outErrKind,
                         QueryInterruptToken *token) {
    auto fail = [&](const QString &e, const QString &kind) {
        if (outErr) *outErr = e;
        if (outErrKind) *outErrKind = kind;
        return false;
    };
    if (!DuckDb::Client::available()) {
        return fail(QStringLiteral(
            "DuckDB support not compiled in (rebuild with NOTEPATRA_USE_DUCKDB=ON)"),
            QStringLiteral("no_connection"));
    }
    const QString dbField = r.database.trimmed();
    QString openPath = QStringLiteral(":memory:");
    QString registerCsv, registerParquet, registerJson;
    const bool isS3 = dbField.startsWith("s3://", Qt::CaseInsensitive);
    const bool isRemote = isS3 || dbField.startsWith("http://", Qt::CaseInsensitive)
                       || dbField.startsWith("https://", Qt::CaseInsensitive);
    // Only an actual on-disk DuckDB *database file* is opened READ_ONLY (and
    // only when not mutating). The :memory: scratch DB used to hold CSV /
    // Parquet / JSON views must stay writable for ingestion.
    bool openReadOnly = false;
    if (dbField.isEmpty() || dbField == QStringLiteral(":memory:")) {
        openPath = QStringLiteral(":memory:");
    } else if (dbField.endsWith(".duckdb", Qt::CaseInsensitive)
               || dbField.endsWith(".db", Qt::CaseInsensitive)) {
        openPath = dbField;
        openReadOnly = !allowMutation;
    } else if (dbField.endsWith(".csv", Qt::CaseInsensitive)) {
        registerCsv = dbField;
    } else if (dbField.endsWith(".parquet", Qt::CaseInsensitive)) {
        registerParquet = dbField;
    } else if (dbField.endsWith(".json", Qt::CaseInsensitive)
               || dbField.endsWith(".ndjson", Qt::CaseInsensitive)) {
        registerJson = dbField;
    }  // else: leave as :memory: and let user reference via SQL

    // v0.1.119 — MCP filesystem sandbox. When set, ingest by MATERIALIZING the
    // source into a real in-memory table (read the file exactly once) so that,
    // after the engine-level lockdown below, the untrusted query can still
    // `SELECT * FROM data` but can no longer reach the disk. A VIEW would
    // re-scan the file on query and fail once external access is off.
    const bool sandbox = r.sandboxFilesystem;

    QString openErr;
    DuckDb::Client::Use use;
    use.who = r.usedBy;
    // Statements nothing vetted may ATTACH any database file: no other
    // DuckDB instance is open while they run.
    use.exclusive = allowMutation && !r.writeVetted;
    if (token) {
        use.cancelled = [token]() { return token->interruptRequested(); };
        use.waiting = [token](const QString &holder, const QString &shown) {
            token->setWaitingFor(holder, shown);
        };
    }
    if (!client.open(openPath, &openErr, openReadOnly, use)) {
        const DuckDb::Client::OpenFailure why = client.lastOpenFailure();
        return fail(openErr, why == DuckDb::Client::OpenFailure::InUse ? QStringLiteral("file_in_use")
                             : why == DuckDb::Client::OpenFailure::Cancelled ? QStringLiteral("not_started")
                                                                              : QStringLiteral("open_failed"));
    }
    if (!registerCsv.isEmpty()
        && !client.registerCsv(registerCsv, "data", &openErr, sandbox))
        return fail(openErr, QStringLiteral("open_failed"));
    if (!registerParquet.isEmpty()
        && !client.registerParquet(registerParquet, "data", &openErr, sandbox))
        return fail(openErr, QStringLiteral("open_failed"));
    if (!registerJson.isEmpty()
        && !client.registerJson(registerJson, "data", &openErr, sandbox))
        return fail(openErr, QStringLiteral("open_failed"));
    if (isS3) {
        // r.options encodes: region;access_key_id;secret;session_token
        const QStringList parts = r.options.split(QLatin1Char(';'));
        if (!client.configureS3(parts.value(0), parts.value(1),
                                parts.value(2), parts.value(3), &openErr))
            return fail(openErr, QStringLiteral("open_failed"));
    }
    // Lock down the engine LAST — after every legitimate ingestion has read its
    // file. This is the authoritative control that closes the MCP run_sql
    // arbitrary-file-read hole (replacement scan + quoted read_text/read_csv_auto
    // /read_blob/glob), independent of the SQL string classifier.
    if (sandbox && isRemote) {
        // Remote targets need httpfs: disable only the local disk, then lock settings.
        if (!isS3) client.installAndLoad(QStringLiteral("httpfs"));  // best effort
        for (const QString &stmt : {QStringLiteral("SET disabled_filesystems='LocalFileSystem'"),
                                    QStringLiteral("SET lock_configuration=true")}) {
            const DuckDb::ResultSet rs = client.execOne(stmt);
            if (!rs.errorMessage.isEmpty())
                return fail(rs.errorMessage, QStringLiteral("open_failed"));
        }
    } else if (sandbox && !client.disableExternalAccess(&openErr)) {
        return fail(openErr, QStringLiteral("open_failed"));
    }
    return true;
}
#endif  // NOTEPATRA_HAVE_DUCKDB

// ── QueryInterruptToken ──────────────────────────────────────────────────
// The mutex serializes bind/unbind (worker thread) against requestInterrupt
// (controller thread), so requestInterrupt can never invoke a callback closed
// over a Client that runQuery has already torn down: unbind() clears m_interrupt
// under the same lock before the stack Client is destroyed. duckdb_interrupt
// itself is documented thread-safe, so invoking the callback (which calls it on
// a live bound connection) from another thread is OK.
void QueryInterruptToken::requestInterrupt() {
    m_flag.store(true);
    QMutexLocker lk(&m_mx);
    if (m_interrupt) m_interrupt();
}
bool QueryInterruptToken::interruptible() {
    QMutexLocker lk(&m_mx);
    return bool(m_interrupt);
}
void QueryInterruptToken::bind(std::function<void()> interruptFn) {
    QMutexLocker lk(&m_mx);
    m_interrupt = std::move(interruptFn);
}
void QueryInterruptToken::unbind() {
    QMutexLocker lk(&m_mx);
    m_interrupt = nullptr;
}
void QueryInterruptToken::setWaitingFor(const QString &holder, const QString &shown) {
    QMutexLocker lk(&m_mx);
    m_waitingFor = holder;
    m_waitingForShown = shown;
}
QString QueryInterruptToken::waitingFor() {
    QMutexLocker lk(&m_mx);
    return m_waitingFor;
}
QString QueryInterruptToken::waitingForShown() {
    QMutexLocker lk(&m_mx);
    return m_waitingForShown;
}
bool QueryInterruptToken::tryStart() {
    QMutexLocker lk(&m_mx);
    if (m_flag.load()) return false;
    m_started.store(true);
    return true;
}
bool QueryInterruptToken::cancelIfNotStarted() {
    QMutexLocker lk(&m_mx);
    if (m_started.load()) return false;
    m_flag.store(true);
    return true;
}

QueryResult runQuery(const Record &r,
                     const QString &sql,
                     int maxRows,
                     bool allowMutation,
                     QueryInterruptToken *token) {
    QueryResult out;
    // DuckDB, writes allowed but not vetted (the SQL notebook): a statement
    // the read classifier accepts as a pure read shares DuckDB, as it would
    // without "Allow writes", so only statements that are not vetted reads
    // take DuckDB to themselves. It opens read-only, as without "Allow
    // writes", unless its database file does not exist yet: with "Allow
    // writes" the open creates it, as before, still sharing DuckDB.
    if (allowMutation && !r.writeVetted
        && r.driver.compare(QStringLiteral("DUCKDB"), Qt::CaseInsensitive) == 0) {
        const SqlVerdict read = classifySql(sql, r.sandboxFilesystem,
                                            driverRunsUnterminatedBatches(r.driver), r.driver);
        bool sharedRead = read.singleStatement && read.readOnly;
#ifdef NOTEPATRA_HAVE_DUCKDB
        // A vetted read is also one statement to DuckDB's own parser; a cell
        // it reads as several is not a vetted read and takes DuckDB alone.
        if (sharedRead && DuckDb::Client::statementCount(sql) != 1) sharedRead = false;
#endif
        if (sharedRead) {
#ifdef NOTEPATRA_HAVE_DUCKDB
            const QString field = r.database.trimmed();
            const bool fileDb = field.endsWith(QStringLiteral(".duckdb"), Qt::CaseInsensitive)
                                || field.endsWith(QStringLiteral(".db"), Qt::CaseInsensitive);
            if (fileDb && !QFileInfo::exists(DuckDb::Client::localPath(field))) {
                Record vetted = r;
                vetted.writeVetted = true;
                return runQuery(vetted, sql, maxRows, true, token);
            }
#endif
            allowMutation = false;
        }
    }
    // Authoritative read-only gate: the tokenizing classifier (single
    // statement, no CTE-embedded DML, no EXPLAIN-wrapped DML, no SELECT
    // INTO, no stacking, restricted PRAGMA). allowMutation=true bypasses it
    // only after the ai_tools human-approval gate has cleared the write.
    const SqlVerdict v = allowMutation ? SqlVerdict()
        : classifySql(sql, r.sandboxFilesystem, driverRunsUnterminatedBatches(r.driver), r.driver);
    if (!allowMutation && !(v.singleStatement && v.readOnly)) {
        out.error = QStringLiteral(
            "Only read-only, single-statement queries are allowed by default "
            "(%1).")
            .arg(v.reason);  // shared by the notebook, MCP and the AI; callers add their own guidance
        out.errorKind = QStringLiteral("non_select");
        return out;
    }

    if (r.driver.compare(QStringLiteral("DUCKDB"), Qt::CaseInsensitive) == 0) {
#ifndef NOTEPATRA_HAVE_DUCKDB
        out.error = "DuckDB support not compiled in (rebuild with NOTEPATRA_USE_DUCKDB=ON)";
        out.errorKind = QStringLiteral("no_connection");
        return out;
#else
        DuckDb::Client client;
        QString derr, dkind;
        if (!openDuckDbForRecord(r, allowMutation, client, &derr, &dkind, token)) {
            out.error = derr;
            out.errorKind = dkind;
            return out;
        }
        const int cap = qMax(1, qMin(maxRows, 50000));
        // Interrupted before the statement started: it does not run.
        if (token && token->interruptRequested()) {
            out.error = QStringLiteral("Stopped before it started; nothing was run.");
            out.errorKind = QStringLiteral("not_started");
            return out;
        }
        // F1 — make this exec() interruptible from the controller thread. Bind
        // the live client to the token right before exec and unbind right after
        // (no early return in between), so a Stop/timeout on another thread
        // reaches duckdb_interrupt. Honor an interrupt that was requested between
        // the check above and the bind — exec() no longer clears a pending
        // interrupt at its top.
        if (token) {
            token->bind([&client]() { client.requestInterrupt(); });
            if (!token->tryStart()) {  // interrupted before it started
                token->unbind();
                out.error = QStringLiteral("Stopped before it started; nothing was run.");
                out.errorKind = QStringLiteral("not_started");
                return out;
            }
        }
        // Vetted SQL (a classified read, an approved write) runs only as the
        // one statement DuckDB's own parser reads in it, never through the
        // multi-statement path. Only a notebook cell with writes allowed
        // (unvettedBatch), which nothing vetted, may run several, and only
        // when it is not marked writeVetted; it then holds DuckDB alone
        // (openDuckDbForRecord opens it exclusive).
        const bool vetted = !(allowMutation && r.unvettedBatch && !r.writeVetted);
        DuckDb::ResultSet rs = vetted ? client.execSingle(sql, cap) : client.exec(sql, cap);
        if (token) token->unbind();
        if (!rs.errorMessage.isEmpty()) {
            out.error = rs.errorMessage;
            out.errorKind = rs.cancelled ? QStringLiteral("cancelled")
                                         : QStringLiteral("exec_failed");
            return out;
        }
        out.columns = rs.columns;
        out.rowsReturned = rs.rows.size();
        out.truncated = rs.truncated;
        out.rows.reserve(rs.rows.size());
        for (const DuckDb::Row &row : rs.rows) {
            QVector<QString> r2;
            r2.reserve(row.values.size());
            for (const QString &v : row.values) r2.append(v);
            out.rows.append(r2);
            out.nulls.append(row.nulls);
        }
        out.ok = true;
        return out;
#endif
    }

    QString cname, openErr, roWarn;
    // Read-only session guard on the server when this isn't an approved
    // mutation. On SQL Server / SQLite (no session read-only) the classifier
    // above is the only layer — documented on applySessionReadOnly.
    if (!open(r, &cname, &openErr, /*readOnly=*/!allowMutation, &roWarn)) {
        out.error = openErr;
        out.errorKind = QStringLiteral("open_failed");
        return out;
    }
    if (!roWarn.isEmpty()) out.warning = roWarn;
    // Interrupted before the statement started: it does not run (a running
    // Qt SQL statement cannot be interrupted).
    if (token && token->interruptRequested()) {
        QSqlDatabase::removeDatabase(cname);
        out.error = QStringLiteral("Stopped before it started; nothing was run.");
        out.errorKind = QStringLiteral("not_started");
        return out;
    }

    {
        QSqlDatabase db = QSqlDatabase::database(cname);
        QSqlQuery q(db);
        // Bound before tryStart, so an interrupt between the two still lands.
        const bool sqliteBound = r.interruptSqlite
            && r.driver == QStringLiteral("QSQLITE") && bindSqliteInterrupt(cname, token);
        if (token && !token->tryStart()) {  // interrupted before it started
            if (sqliteBound) token->unbind();
            q = QSqlQuery();
            db = QSqlDatabase();
            QSqlDatabase::removeDatabase(cname);
            out.error = QStringLiteral("Stopped before it started; nothing was run.");
            out.errorKind = QStringLiteral("not_started");
            return out;
        }
        if (!q.exec(sql)) {
            out.error = q.lastError().text();
            out.errorKind = sqliteBound && token->interruptRequested()
                ? QStringLiteral("cancelled") : QStringLiteral("exec_failed");
        } else {
            const QSqlRecord rec = q.record();
            const int cols = rec.count();
            for (int i = 0; i < cols; ++i) out.columns.append(rec.fieldName(i));
            const int cap = qMax(1, qMin(maxRows, 50000));
            while (q.next()) {
                if (out.rowsReturned >= cap) {
                    out.truncated = true;
                    break;
                }
                QVector<QString> row;
                QVector<bool> nullRow;
                row.reserve(cols);
                nullRow.reserve(cols);
                for (int i = 0; i < cols; ++i) {
                    QVariant v = q.value(i);
                    row.append(v.isNull() ? QString() : v.toString());
                    nullRow.append(v.isNull());
                }
                out.rows.append(row);
                out.nulls.append(nullRow);
                ++out.rowsReturned;
            }
            // Interrupted between rows: next() just stopped, so the rows are not the result.
            if (sqliteBound && token->interruptRequested()) {
                out.rows.clear();
                out.nulls.clear();
                out.rowsReturned = 0;
                out.error = QStringLiteral("interrupted");
                out.errorKind = QStringLiteral("cancelled");
            }
            if (!q.isSelect()) out.rowsAffected = q.numRowsAffected();
            out.ok = (out.errorKind.isEmpty());
        }
        if (sqliteBound) token->unbind();
    }
    QSqlDatabase::removeDatabase(cname);
    return out;
}

} // namespace DbConnections

// ─── DbConnectionsDialog ───────────────────────────────────────────────────

DbConnectionsDialog::DbConnectionsDialog(QWidget *parent)
    : QDialog(parent) {
    setWindowTitle(tr("Database Connections"));
    resize(720, 460);

    m_records = DbConnections::loadAll();
    m_originalCount = m_records.size();  // v0.1.70 — remembered for the delete-confirm gate

    auto *root = new QHBoxLayout(this);

    // ─── Left: list + new/delete ─
    auto *leftCol = new QVBoxLayout();
    m_list = new QListWidget;
    m_list->setMinimumWidth(220);
    leftCol->addWidget(m_list);
    auto *leftBtns = new QHBoxLayout();
    m_newBtn = new QPushButton(tr("+ New"));
    m_deleteBtn = new QPushButton(tr("Delete"));
    leftBtns->addWidget(m_newBtn);
    leftBtns->addWidget(m_deleteBtn);
    leftCol->addLayout(leftBtns);
    root->addLayout(leftCol);

    // ─── Right: form ─
    auto *form = new QFormLayout();

    // v0.1.66 — Preset dropdown above all the fields. Picking a preset
    // populates driver / port / placeholder options with sane templates,
    // so users don't have to know that SQL Server lives behind QODBC
    // with a "DRIVER={...}" connection string, or that PostgreSQL's
    // default port is 5432. They can still edit anything afterwards.
    m_preset = new QComboBox;
    m_preset->addItems({
        tr("(custom — pick a driver below)"),
        tr("SQL Server (localhost, ODBC)"),
        tr("SQL Server (Notepatra local Docker, port 14330)"),
        tr("SQL Server Express (named instance, ODBC)"),
        tr("Azure SQL Database (ODBC)"),
        tr("PostgreSQL (localhost)"),
        tr("MySQL / MariaDB (localhost)"),
        tr("SQLite (file on disk)"),
        tr("DuckDB (file or :memory:)"),
    });

    m_name = new QLineEdit;
    m_driver = new QComboBox;
    m_driver->addItems({"QSQLITE", "QPSQL", "QMYSQL", "QODBC", "DUCKDB"});
    m_host = new QLineEdit;
    m_port = new QSpinBox;
    m_port->setRange(0, 65535);
    m_port->setValue(0);
    m_port->setSpecialValueText(tr("default"));
    auto *dbRow = new QHBoxLayout;
    m_database = new QLineEdit;
    m_browseDb = new QPushButton(tr("Browse..."));
    dbRow->addWidget(m_database);
    dbRow->addWidget(m_browseDb);
    m_username = new QLineEdit;
    m_password = new QLineEdit;
    m_password->setEchoMode(QLineEdit::Password);
    m_options = new QLineEdit;

    form->addRow(tr("Preset:"), m_preset);
    form->addRow(tr("Name:"), m_name);
    form->addRow(tr("Driver:"), m_driver);
    form->addRow(tr("Host:"), m_host);
    form->addRow(tr("Port:"), m_port);
    auto *dbWrap = new QWidget;
    dbWrap->setLayout(dbRow);
    form->addRow(tr("Database:"), dbWrap);
    form->addRow(tr("Username:"), m_username);
    form->addRow(tr("Password:"), m_password);
    form->addRow(tr("Options:"), m_options);

    // v0.1.66 — driver availability + install hint, refreshed on every
    // driver change. Lives just under the form so the user sees actionable
    // guidance ("Install msodbcsql18 — see…") instead of generic "plugin
    // not available" text.
    m_driverHint = new QLabel;
    m_driverHint->setWordWrap(true);
    m_driverHint->setOpenExternalLinks(true);
    m_driverHint->setTextFormat(Qt::RichText);
    m_driverHint->setStyleSheet("color: #888; font-size: 11px;");
    form->addRow(QString(), m_driverHint);

    auto *rightCol = new QVBoxLayout();
    rightCol->addLayout(form);

    auto *rightBtns = new QHBoxLayout();
    m_saveBtn = new QPushButton(tr("Save Changes"));
    m_testBtn = new QPushButton(tr("Test"));
    rightBtns->addWidget(m_saveBtn);
    rightBtns->addWidget(m_testBtn);
    rightBtns->addStretch();
    rightCol->addLayout(rightBtns);

    m_status = new QLabel;
    m_status->setWordWrap(true);
    m_status->setStyleSheet("color: #888; font-style: italic;");
    rightCol->addWidget(m_status);

    auto *box = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    rightCol->addWidget(box);

    root->addLayout(rightCol, 1);

    // v0.1.66 — high-level availability summary stays on the status row
    // below the action buttons; per-driver install detail lives on the
    // form's driverHint label (filled by refreshDriverHint()).
    const QStringList have = DbConnections::availableDrivers();
    QStringList missing;
    for (const QString &d : {"QSQLITE", "QPSQL", "QMYSQL", "QODBC", "DUCKDB"}) {
        if (!have.contains(d)) missing.append(d);
    }
    if (!missing.isEmpty()) {
        m_status->setText(tr("Drivers not installed on this system: %1.")
                              .arg(missing.join(", ")));
    } else {
        m_status->setText(tr("All drivers available."));
    }

    refreshList();

    connect(m_list, &QListWidget::currentRowChanged,
            this, &DbConnectionsDialog::onSelectionChanged);
    connect(m_newBtn, &QPushButton::clicked, this, &DbConnectionsDialog::onNew);
    connect(m_deleteBtn, &QPushButton::clicked, this, &DbConnectionsDialog::onDelete);
    connect(m_saveBtn, &QPushButton::clicked, this, &DbConnectionsDialog::onSave);
    connect(m_testBtn, &QPushButton::clicked, this, &DbConnectionsDialog::onTest);
    connect(box, &QDialogButtonBox::accepted, this, &DbConnectionsDialog::onAccept);
    connect(box, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(m_driver, &QComboBox::currentTextChanged,
            this, &DbConnectionsDialog::onDriverChanged);
    connect(m_preset, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &DbConnectionsDialog::onPresetChanged);
    connect(m_browseDb, &QPushButton::clicked, this, [this]() {
        // Filter set varies per driver: SQLite shows .db files; DuckDB
        // accepts a wider mix (its own files + CSV/Parquet/JSON sources).
        const QString drv = m_driver->currentText();
        QString filter;
        if (drv == QStringLiteral("DUCKDB")) {
            filter = tr("All sources (*.duckdb *.db *.csv *.parquet *.json);;"
                       "DuckDB files (*.duckdb *.db);;"
                       "CSV (*.csv);;"
                       "Parquet (*.parquet);;"
                       "JSON (*.json *.ndjson);;"
                       "All files (*)");
        } else {
            filter = tr("SQLite databases (*.db *.sqlite *.sqlite3);;All files (*)");
        }
        const QString f = QFileDialog::getOpenFileName(
            this, tr("Select database file"), QString(), filter);
        if (!f.isEmpty()) m_database->setText(f);
    });
}

void DbConnectionsDialog::refreshList(int selectIndex) {
    m_list->clear();
    for (const auto &r : m_records) {
        QString label = r.name.isEmpty() ? tr("(unnamed)") : r.name;
        label += QStringLiteral("    [%1]").arg(r.driver);
        m_list->addItem(label);
    }
    if (selectIndex < 0 && !m_records.isEmpty()) selectIndex = 0;
    if (selectIndex >= 0 && selectIndex < m_records.size()) {
        m_list->setCurrentRow(selectIndex);
    } else {
        // No selection — clear form
        formFromRecord(DbConnections::Record{});
    }
}

void DbConnectionsDialog::onSelectionChanged() {
    int row = m_list->currentRow();
    if (row < 0 || row >= m_records.size()) return;
    formFromRecord(m_records[row]);
}

void DbConnectionsDialog::onNew() {
    DbConnections::Record r;
    //: Default name of a newly added database connection; %1 is its number.
    r.name = tr("New connection %1").arg(m_records.size() + 1);
    r.driver = QStringLiteral("QSQLITE");
    m_records.append(r);
    refreshList(m_records.size() - 1);
}

void DbConnectionsDialog::onDelete() {
    int row = m_list->currentRow();
    if (row < 0 || row >= m_records.size()) return;
    if (QMessageBox::question(this, tr("Delete connection?"),
            tr("Delete '%1'? This cannot be undone.").arg(m_records[row].name))
        != QMessageBox::Yes) return;
    m_records.remove(row);
    refreshList(qMin(row, m_records.size() - 1));
}

void DbConnectionsDialog::onSave() {
    int row = m_list->currentRow();
    if (row < 0 || row >= m_records.size()) return;
    m_records[row] = formToRecord();
    refreshList(row);
    m_status->setText(tr("Saved changes (not yet written to disk — click OK to commit)."));
}

void DbConnectionsDialog::onTest() {
    DbConnections::Record r = formToRecord();
    QString cname, err;
    if (DbConnections::open(r, &cname, &err)) {
        QSqlDatabase::removeDatabase(cname);
        m_status->setText(tr("✓ Connected successfully."));
        m_status->setStyleSheet("color: #2c8c2c; font-weight: 600;");
    } else {
        m_status->setText(tr("✗ %1").arg(err));
        m_status->setStyleSheet("color: #c0392b; font-weight: 600;");
    }
}

void DbConnectionsDialog::onAccept() {
    // If there's an active editing row whose changes haven't been "saved",
    // grab them so the user doesn't lose work.
    int row = m_list->currentRow();
    if (row >= 0 && row < m_records.size()) {
        m_records[row] = formToRecord();
    }

    // v0.1.70 — confirm destructive saves. If the user has deleted
    // connections (current count < original) — including the "delete
    // everything" case — show an explicit warning. This was the source
    // of silent data loss: open dialog with N connections, click Delete
    // a few times to clean up, click OK without realising the empty
    // list overwrites the file. Cancel keeps the dialog open so the
    // user can recover (add the connection back, or click Cancel to
    // abort entirely).
    if (m_records.size() < m_originalCount) {
        const int deleted = m_originalCount - m_records.size();
        // One %n sentence each, so every language gets its own plural forms
        // (notepatra_en.ts keeps the English text exactly as before).
        const QString detail = m_records.isEmpty()
            ? tr("You are about to delete <b>all %n</b> saved database "
                 "connection(s). The saved-connections file will be wiped.",
                 nullptr, int(m_originalCount))
            //: %n = connections removed, %1 = count before, %2 = count after
            : tr("You are about to remove <b>%n</b> saved database "
                 "connection(s) (was %1, now %2). The change writes "
                 "immediately to disk.", nullptr, int(deleted))
                  .arg(m_originalCount)
                  .arg(m_records.size());
        const auto reply = QMessageBox::warning(this,
            tr("Confirm deletion"),
            detail + "<br><br>" +
                tr("<b>This cannot be undone.</b> Continue?"),
            QMessageBox::Yes | QMessageBox::Cancel,
            QMessageBox::Cancel);
        if (reply != QMessageBox::Yes) {
            // Don't save, don't close. User can hit Cancel again to
            // abort entirely or undo their deletes manually.
            return;
        }
    }

    if (DbConnections::saveAll(m_records)) {
        accept();
    } else {
        QMessageBox::critical(this, tr("Save failed"),
            tr("Could not write %1").arg(DbConnections::configPath()));
    }
}

// v0.1.66 — per-driver default port. Returns 0 ("default") for SQLite /
// DuckDB which don't open TCP sockets. Used by onDriverChanged to populate
// the port field whenever the user picks a driver and the port is still
// at its zero default — saves the user from looking up that QODBC + SQL
// Server wants 1433, QPSQL wants 5432, QMYSQL wants 3306.
static int defaultPortForDriver(const QString &drv) {
    if (drv == QLatin1String("QODBC"))  return 1433; // SQL Server — most common QODBC use
    if (drv == QLatin1String("QPSQL"))  return 5432;
    if (drv == QLatin1String("QMYSQL")) return 3306;
    return 0; // QSQLITE / DUCKDB — file-based
}

void DbConnectionsDialog::onDriverChanged(const QString &drv) {
    setNetworkFieldsEnabled(DbConnections::driverNeedsNetwork(drv));
    if (drv == QStringLiteral("QSQLITE")) {
        m_browseDb->setVisible(true);
        m_database->setPlaceholderText(tr("/path/to/your.db"));
        m_options->setPlaceholderText(
            tr("Optional: QSQLITE_OPEN_URI=1, QSQLITE_BUSY_TIMEOUT=5000, etc."));
        m_host->setPlaceholderText(QString());
        m_username->setPlaceholderText(QString());
    } else if (drv == QStringLiteral("DUCKDB")) {
        // v0.1.55 — DuckDB path uses the Database field as a multi-mode
        // source: DuckDB file, in-memory, CSV, Parquet, JSON, or S3.
        m_browseDb->setVisible(true);
        m_database->setPlaceholderText(tr(
            ":memory:    or    /path/to/file.duckdb    or    /path/to/file.csv    "
            "or    /path/to/file.parquet    or    s3://bucket/key"));
        m_options->setPlaceholderText(tr(
            "S3 only: region;access_key_id;secret;session_token  "
            "(leave empty for non-S3)"));
        m_host->setPlaceholderText(QString());
        m_username->setPlaceholderText(QString());
    } else if (drv == QStringLiteral("QODBC")) {
        // SQL Server is the dominant QODBC use case. Surface the canonical
        // connection-string template + a hint about Windows Auth so users
        // don't have to memorise the `DRIVER={...}` incantation.
        m_browseDb->setVisible(false);
        m_database->setPlaceholderText(tr("e.g. master, NotepatraTest, tempdb"));
        m_host->setPlaceholderText(tr("127.0.0.1   (or SERVER\\INSTANCE for named instances)"));
        m_username->setPlaceholderText(tr("sa   (leave empty for Windows Auth)"));
        m_options->setPlaceholderText(tr(
            "DRIVER={ODBC Driver 18 for SQL Server};Encrypt=no   "
            "(add Trusted_Connection=yes for Windows Auth)"));
    } else if (drv == QStringLiteral("QPSQL")) {
        m_browseDb->setVisible(false);
        m_database->setPlaceholderText(tr("e.g. postgres, myapp_dev"));
        m_host->setPlaceholderText(tr("127.0.0.1"));
        m_username->setPlaceholderText(tr("postgres"));
        m_options->setPlaceholderText(tr(
            "Optional: sslmode=disable;connect_timeout=10  "
            "(use sslmode=require for production / managed PG)"));
    } else if (drv == QStringLiteral("QMYSQL")) {
        m_browseDb->setVisible(false);
        m_database->setPlaceholderText(tr("e.g. mysql, myapp_dev"));
        m_host->setPlaceholderText(tr("127.0.0.1"));
        m_username->setPlaceholderText(tr("root"));
        m_options->setPlaceholderText(tr(
            "Optional: SSL_CA=/path/to/ca.pem;MYSQL_OPT_CONNECT_TIMEOUT=10"));
    } else {
        m_browseDb->setVisible(false);
        m_database->setPlaceholderText(QString());
        m_options->setPlaceholderText(QString());
        m_host->setPlaceholderText(QString());
        m_username->setPlaceholderText(QString());
    }

    // Auto-fill the port ONLY if the user hasn't customised it (still at
    // the zero "default" value). Don't clobber an explicit non-zero port.
    const int dport = defaultPortForDriver(drv);
    if (m_port->isEnabled() && m_port->value() == 0 && dport > 0) {
        m_port->setValue(dport);
    }

    refreshDriverHint();
}

// v0.1.66 — preset applies a template + flips the driver. The "(custom)"
// entry (idx 0) is a no-op so users can return to free-form editing.
void DbConnectionsDialog::onPresetChanged(int idx) {
    if (idx <= 0) return; // (custom) — leave the form alone

    // Block signal recursion: setting m_driver below fires onDriverChanged,
    // which in turn calls refreshDriverHint(). We want that — but we don't
    // want onPresetChanged to fire again from a programmatic m_preset edit.
    QSignalBlocker bp(m_preset);

    switch (idx) {
    case 1: // SQL Server (localhost, ODBC) — generic 1433
        m_driver->setCurrentText("QODBC");
        m_host->setText("127.0.0.1");
        m_port->setValue(1433);
        m_database->setText("master");
        m_username->setText("sa");
        m_password->setText("");  // user types their own SA password
        m_options->setText("DRIVER={ODBC Driver 18 for SQL Server};Encrypt=no");
        break;
    case 2: // SQL Server — Notepatra local Docker harness on port 14330
        // Matches the bundled docker/sql-server-local.yml topology: port
        // 14330 (not 1433) so this harness coexists with any other local
        // SQL Server already on the default port. Pre-fills everything
        // EXCEPT the password — embedding a secret in a shipping preset
        // is a security smell, and v0.1.70 explicitly avoids it. The
        // password lives in docker/sql-server-local.yml's
        // MSSQL_SA_PASSWORD line; the user copies it once after they
        // spin up the harness. Pre-reqs: libqt5sql5-odbc +
        // msodbcsql18 on the host (see the in-dialog driver hint).
        m_driver->setCurrentText("QODBC");
        m_host->setText("127.0.0.1");
        m_port->setValue(14330);
        m_database->setText("NotepatraTest");
        m_username->setText("sa");
        m_password->setText("");
        m_password->setPlaceholderText(
            tr("paste from MSSQL_SA_PASSWORD in docker/sql-server-local.yml"));
        m_options->setText("DRIVER={ODBC Driver 18 for SQL Server};Encrypt=no");
        break;
    case 3: // SQL Server Express (named instance, ODBC)
        m_driver->setCurrentText("QODBC");
        m_host->setText("localhost\\SQLEXPRESS");
        m_port->setValue(0);  // Named instances use Browser service, not 1433
        m_database->setText("master");
        m_username->setText("");
        m_options->setText("DRIVER={ODBC Driver 18 for SQL Server};Trusted_Connection=yes;Encrypt=no");
        break;
    case 4: // Azure SQL Database (ODBC)
        m_driver->setCurrentText("QODBC");
        m_host->setText("yourserver.database.windows.net");
        m_port->setValue(1433);
        m_database->setText("");
        m_username->setText("admin@yourserver");
        m_options->setText(
            "DRIVER={ODBC Driver 18 for SQL Server};Encrypt=yes;TrustServerCertificate=no;Connection Timeout=30");
        break;
    case 5: // PostgreSQL (localhost)
        m_driver->setCurrentText("QPSQL");
        m_host->setText("127.0.0.1");
        m_port->setValue(5432);
        m_database->setText("postgres");
        m_username->setText("postgres");
        m_options->setText("connect_timeout=10");
        break;
    case 6: // MySQL / MariaDB (localhost)
        m_driver->setCurrentText("QMYSQL");
        m_host->setText("127.0.0.1");
        m_port->setValue(3306);
        m_database->setText("mysql");
        m_username->setText("root");
        m_options->setText("MYSQL_OPT_CONNECT_TIMEOUT=10");
        break;
    case 7: // SQLite (file on disk)
        m_driver->setCurrentText("QSQLITE");
        m_host->setText("");
        m_port->setValue(0);
        m_database->setText("");
        m_database->setFocus();  // user picks the path next
        m_username->setText("");
        m_options->setText("");
        break;
    case 8: // DuckDB (file or :memory:)
        m_driver->setCurrentText("DUCKDB");
        m_host->setText("");
        m_port->setValue(0);
        m_database->setText(":memory:");
        m_username->setText("");
        m_options->setText("");
        break;
    default:
        break;
    }

    refreshDriverHint();
}

// v0.1.66 — fills m_driverHint with driver-specific install / usage
// guidance. Two cases:
//   (1) the Qt SQL plugin for the selected driver is missing → emit a
//       per-OS install command that actually works (apt / brew / etc.).
//   (2) the plugin is present → emit a short usage note (e.g. "Use
//       127.0.0.1\\SQLEXPRESS for SQL Server Express named instances").
void DbConnectionsDialog::refreshDriverHint() {
    if (!m_driverHint) return;

    const QString drv = m_driver->currentText();
    const QStringList have = DbConnections::availableDrivers();
    const bool installed = have.contains(drv);

    if (!installed) {
        // Driver plugin missing — show actionable install commands.
        QString cmd;
        if (drv == QLatin1String("QODBC")) {
            cmd = tr(
                "<b>SQL Server / ODBC driver is missing.</b><br>"
                "<b>Linux (Debian/Ubuntu):</b> install Qt's ODBC plugin <i>and</i> "
                "Microsoft's ODBC driver:<br>"
                "<code>sudo apt-get install libqt5sql5-odbc unixodbc-dev</code><br>"
                "<code>curl https://packages.microsoft.com/keys/microsoft.asc | sudo gpg --dearmor -o /usr/share/keyrings/microsoft-prod.gpg</code><br>"
                "<code>sudo ACCEPT_EULA=Y apt-get install msodbcsql18</code><br>"
                "<b>macOS:</b> <code>brew tap microsoft/mssql-release &amp;&amp; HOMEBREW_ACCEPT_EULA=Y brew install msodbcsql18 unixodbc</code><br>"
                "<b>Windows:</b> already bundled with Qt — restart Notepatra.");
        } else if (drv == QLatin1String("QPSQL")) {
            cmd = tr(
                "<b>PostgreSQL driver is missing.</b><br>"
                "<b>Linux:</b> <code>sudo apt-get install libqt5sql5-psql</code><br>"
                "<b>macOS:</b> already bundled with <code>brew install qt@5</code><br>"
                "<b>Windows:</b> already bundled with Qt — restart Notepatra.");
        } else if (drv == QLatin1String("QMYSQL")) {
            cmd = tr(
                "<b>MySQL driver is missing.</b><br>"
                "<b>Linux:</b> <code>sudo apt-get install libqt5sql5-mysql</code><br>"
                "<b>macOS:</b> already bundled with <code>brew install qt@5</code><br>"
                "<b>Windows:</b> already bundled with Qt — restart Notepatra.");
        } else if (drv == QLatin1String("DUCKDB")) {
            cmd = tr("<b>DuckDB isn't in this Lite build.</b> Download the <b>Full</b> "
                  "release — Linux, macOS and Windows Full all bundle the DuckDB "
                  "v1.1.3 engine next to the binary. (Developers can also build the "
                  "Full flavor from source with <code>-DNOTEPATRA_FULL=ON</code>.)");
        } else {
            cmd = tr("<b>%1 plugin is not available on this system.</b>").arg(drv);
        }
        m_driverHint->setText(cmd);
        m_driverHint->setStyleSheet("color: #b8860b; font-size: 11px;");
        return;
    }

    // Driver present — show usage hint (helps users avoid first-try blunders).
    QString hint;
    if (drv == QLatin1String("QODBC")) {
        hint = tr(
            "<b>Tip:</b> for a local SQL Server, run "
            "<code>bash scripts/sql-server-local-setup.sh</code> "
            "to spin up a Docker container + seed a sample DB. "
            "Named instances (<code>SERVER\\SQLEXPRESS</code>) use the SQL Browser "
            "service — leave Port at <i>default</i>. "
            "Windows Auth: clear Username + add <code>Trusted_Connection=yes</code> in Options.");
    } else if (drv == QLatin1String("QPSQL")) {
        hint = tr(
            "<b>Tip:</b> for managed Postgres (RDS, Cloud SQL, Neon), add "
            "<code>sslmode=require</code> in Options. For Unix-socket connections, "
            "leave Host empty and put the socket dir in Options as "
            "<code>host=/var/run/postgresql</code>.");
    } else if (drv == QLatin1String("QMYSQL")) {
        hint = tr(
            "<b>Tip:</b> for TLS-required servers (RDS, PlanetScale), add "
            "<code>SSL_CA=/path/to/ca.pem</code> in Options. "
            "For Unix sockets, set Host to an empty string and add "
            "<code>UNIX_SOCKET=/var/run/mysqld/mysqld.sock</code> in Options.");
    } else if (drv == QLatin1String("QSQLITE")) {
        hint = tr(
            "<b>Tip:</b> SQLite is file-based — no host / port / credentials. "
            "Use <b>Browse…</b> to pick the .db file. The file is created if it "
            "doesn't exist on first connect.");
    } else if (drv == QLatin1String("DUCKDB")) {
        hint = tr(
            "<b>Tip:</b> the Database field accepts <code>:memory:</code>, a .duckdb file, "
            "or a path to CSV / Parquet / JSON / S3 — DuckDB reads them all directly. "
            "For S3 sources, fill Options with "
            "<code>region;access_key_id;secret;session_token</code>.");
    }
    m_driverHint->setText(hint);
    m_driverHint->setStyleSheet("color: #2c8c2c; font-size: 11px;");
}

void DbConnectionsDialog::setNetworkFieldsEnabled(bool on) {
    m_host->setEnabled(on);
    m_port->setEnabled(on);
    m_username->setEnabled(on);
    m_password->setEnabled(on);
    m_options->setEnabled(on);
}

void DbConnectionsDialog::formFromRecord(const DbConnections::Record &r) {
    m_name->setText(r.name);
    int driverIdx = m_driver->findText(r.driver);
    m_driver->setCurrentIndex(driverIdx >= 0 ? driverIdx : 0);
    m_host->setText(r.host);
    m_port->setValue(r.port);
    m_database->setText(r.database);
    m_username->setText(r.username);
    m_password->setText(r.password);
    m_options->setText(r.options);
    setNetworkFieldsEnabled(DbConnections::driverNeedsNetwork(m_driver->currentText()));
    m_browseDb->setVisible(m_driver->currentText() == "QSQLITE");
}

DbConnections::Record DbConnectionsDialog::formToRecord() const {
    DbConnections::Record r;
    r.name = m_name->text().trimmed();
    r.driver = m_driver->currentText();
    r.host = m_host->text().trimmed();
    r.port = m_port->value();
    r.database = m_database->text().trimmed();
    r.username = m_username->text();
    r.password = m_password->text();
    r.options = m_options->text();
    return r;
}

// ── sqlite3_interrupt for Qt's SQLite driver (v0.1.141) ─────────────────
// Last in the file: windows.h macros must not reach the code above.
#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#else
#include <dlfcn.h>
#endif
#include <QSqlDriver>

namespace {

using SqliteInterruptFn = void (*)(void *);
using SqliteSourceIdFn = const char *(*)();
using SqliteSoftLimitFn = long long (*)(long long);

struct SqliteSyms {
    SqliteInterruptFn interrupt = nullptr;
    SqliteSourceIdFn sourceId = nullptr;
    SqliteSoftLimitFn softHeapLimit = nullptr;
};

// sqlite3_interrupt as the driver plugin itself resolves it, and two more
// functions of the same library to tell whether it is the driver's SQLite.
SqliteSyms findSqliteSyms(const QSqlDriver *drv) {
    SqliteSyms s;
    const void *inPlugin = drv->metaObject();
#ifdef Q_OS_WIN
    HMODULE mod = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            static_cast<LPCWSTR>(inPlugin), &mod))
        return s;
    s.interrupt = reinterpret_cast<SqliteInterruptFn>(
        reinterpret_cast<void *>(GetProcAddress(mod, "sqlite3_interrupt")));
    s.sourceId = reinterpret_cast<SqliteSourceIdFn>(
        reinterpret_cast<void *>(GetProcAddress(mod, "sqlite3_sourceid")));
    s.softHeapLimit = reinterpret_cast<SqliteSoftLimitFn>(
        reinterpret_cast<void *>(GetProcAddress(mod, "sqlite3_soft_heap_limit64")));
#else
    Dl_info info{};
    if (!dladdr(inPlugin, &info) || !info.dli_fname) return s;
    void *lib = dlopen(info.dli_fname, RTLD_LAZY | RTLD_NOLOAD);
    if (!lib) return s;
    // Searches the plugin and its dependencies (on macOS all of them, so a
    // plugin with its own hidden SQLite finds the system's, via Foundation).
    s.interrupt = reinterpret_cast<SqliteInterruptFn>(dlsym(lib, "sqlite3_interrupt"));
    s.sourceId = reinterpret_cast<SqliteSourceIdFn>(dlsym(lib, "sqlite3_sourceid"));
    s.softHeapLimit = reinterpret_cast<SqliteSoftLimitFn>(dlsym(lib, "sqlite3_soft_heap_limit64"));
    dlclose(lib); // only drops the reference NOLOAD took
#endif
    return s;
}

// Whether those are the SQLite the driver runs, the same copy and not only the
// same build: another copy's interrupt on this handle does nothing at best,
// and its struct can be laid out differently. A setting made through the
// driver (the soft heap limit, advisory) shows in the same copy only.
bool driversOwnSqlite(const QSqlDatabase &db, const SqliteSyms &s) {
    if (!s.interrupt || !s.sourceId || !s.softHeapLimit)
        return false;
    QSqlQuery q(db);
    if (!q.exec(QStringLiteral("SELECT sqlite_source_id()")) || !q.next() ||
        q.value(0).toString() != QString::fromLatin1(s.sourceId()))
        return false;
    if (!q.exec(QStringLiteral("PRAGMA soft_heap_limit")) || !q.next())
        return false;
    const qint64 was = q.value(0).toLongLong();
    const qint64 mark = (was > 0 ? was : (qint64(1) << 50)) + 7919; // far above any use
    const bool same = q.exec(QStringLiteral("PRAGMA soft_heap_limit = %1").arg(mark)) &&
                      s.softHeapLimit(-1) == mark;
    q.exec(QStringLiteral("PRAGMA soft_heap_limit = %1").arg(was));
    return same;
}

} // namespace

bool DbConnections::bindSqliteInterrupt(const QString &connectionName, QueryInterruptToken *token) {
    if (!token) return false;
    const QSqlDatabase db = QSqlDatabase::database(connectionName, /*open=*/false);
    const QSqlDriver *drv = db.driver();
    if (!db.isOpen() || !drv || qstrcmp(drv->metaObject()->className(), "QSQLiteDriver") != 0)
        return false;
    const QVariant h = drv->handle();
    if (!h.isValid() || qstrcmp(h.typeName(), "sqlite3*") != 0) return false;
    void *handle = *static_cast<void *const *>(h.constData());
    static QMutex lookup;
    static bool looked = false;
    static SqliteInterruptFn found = nullptr;
    SqliteInterruptFn fn;
    {
        QMutexLocker lk(&lookup);
        if (!looked) {
            const SqliteSyms syms = findSqliteSyms(drv);
            found = driversOwnSqlite(db, syms) ? syms.interrupt : nullptr;
            looked = true;
        }
        fn = found;
    }
    if (!fn || !handle) return false;
    // sqlite3_interrupt is safe from another thread while the connection is
    // open; the token's lock keeps it from running after unbind().
    token->bind([fn, handle]() { fn(handle); });
    return true;
}
