// SPDX-License-Identifier: GPL-3.0-or-later

#include "duckdb_client.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QMutex>
#include <QRegularExpression>
#include <QWaitCondition>

#include <atomic>

#ifdef Q_OS_UNIX
#include <sys/stat.h>
#endif

#ifdef NOTEPATRA_HAVE_DUCKDB
#include <duckdb.h>
#endif

namespace DuckDb {

// DuckDB's FileSystem::ExpandPath: a leading '~' becomes the home folder
// (HOME; USERPROFILE on Windows) followed by the rest of the path as is.
QString Client::expandHome(const QString &path) {
    if (!path.startsWith(QLatin1Char('~'))) return path;
#ifdef Q_OS_WIN
    const QString home = qEnvironmentVariable("USERPROFILE");
#else
    const QString home = qEnvironmentVariable("HOME");
#endif
    return home + path.mid(1);
}

#ifdef NOTEPATRA_HAVE_DUCKDB

// ── One writer per database file in this process (see Client::open) ──────
namespace {
struct FileUse {
    int readers = 0;
    bool writer = false;
    int waitingWriters = 0;  // writers waiting for the readers to finish
    QString writerWho, readerWho, waitingWho;
    bool unused() const { return readers <= 0 && !writer && waitingWriters <= 0; }
};
QMutex g_fileMx;
QWaitCondition g_fileFreed;
QHash<QString, FileUse> g_fileUses;

#ifdef Q_OS_UNIX
// "i:<device>:<inode>" of an existing file (links followed); empty otherwise.
QString inodeKey(const QString &absPath) {
    struct stat st;
    if (::stat(QFile::encodeName(absPath).constData(), &st) != 0) return QString();
    return QStringLiteral("i:%1:%2").arg(qulonglong(st.st_dev)).arg(qulonglong(st.st_ino));
}
#endif

// The gate's name for the file `path` (already ~-expanded) opens. Unix: an
// existing file by device and inode, so every name of it (hard links,
// symbolic links, "." and ".." paths) is one key. A file not created yet by
// the path it will be created at: a dangling symbolic link is followed to
// its target, the folder made canonical ("p:<path>"). Windows: the
// canonical path, case-folded.
QString rawFileKey(const QString &path) {
    const QString abs = QFileInfo(path).absoluteFilePath();
#ifdef Q_OS_UNIX
    const QString inode = inodeKey(abs);
    if (!inode.isEmpty()) return inode;
#endif
    QString target = abs;
    for (int hop = 0; hop < 40; ++hop) {
        const QFileInfo t(target);
        if (!t.isSymLink()) break;
        const QString next = t.symLinkTarget();
        if (next.isEmpty() || next == target) break;
        target = next;
    }
    const QFileInfo fi(target);
    QString key = fi.canonicalFilePath();  // empty when the file does not exist yet
    if (key.isEmpty()) {
        const QString dir = QFileInfo(fi.absolutePath()).canonicalFilePath();
        key = (dir.isEmpty() ? fi.absolutePath() : dir) + QLatin1Char('/') + fi.fileName();
    }
#if defined(Q_OS_WIN) || defined(Q_OS_MACOS)
    key = key.toLower();  // case-insensitive file systems
#endif
    return QStringLiteral("p:") + key;
}

// The key under g_fileMx: a file created since another instance took it by
// the path it was to be created at has that instance's key.
QString fileKeyLocked(const QString &path) {
    const QString key = rawFileKey(path);
#ifdef Q_OS_UNIX
    if (key.startsWith(QLatin1String("i:"))) {
        for (auto it = g_fileUses.constBegin(); it != g_fileUses.constEnd(); ++it)
            if (it.key().startsWith(QLatin1String("p:")) && inodeKey(it.key().mid(2)) == key)
                return it.key();
    }
#endif
    return key;
}

QString holderOf(const FileUse &u) {
    return u.writer ? u.writerWho : u.readers > 0 ? u.readerWho : u.waitingWho;
}

// Takes the file for one instance, or says why not. *outKey: the key held.
Client::OpenFailure acquireFile(const QString &path, bool readOnly, const Client::Use &use,
                                QString *outKey, QString *outError) {
    const QString who = use.who.isEmpty() ? QStringLiteral("another query") : use.who;
    QMutexLocker lk(&g_fileMx);
    bool counted = false;  // this writer is counted in waitingWriters
    QString told;          // the holder `use.waiting` was last told of
    QString key;
    for (;;) {
        if (!counted) key = fileKeyLocked(path);  // a counted writer keeps its entry
        FileUse &u = g_fileUses[key];
        // A reader waits behind a writer that waits; that writer's own
        // count is not in its way.
        const int othersWaiting = u.waitingWriters - (counted ? 1 : 0);
        if (readOnly ? (!u.writer && othersWaiting <= 0) : (!u.writer && u.readers == 0)) {
            if (counted) --u.waitingWriters;
            if (readOnly) {
                ++u.readers;
                u.readerWho = who;
            } else {
                u.writer = true;
                u.writerWho = who;
            }
            if (!told.isEmpty() && use.waiting) use.waiting(QString());
            *outKey = key;
            return Client::OpenFailure::None;
        }
        const QString holder = holderOf(u);
        auto leave = [&]() {
            if (counted) --u.waitingWriters;
            if (u.unused()) g_fileUses.remove(key);
            if (!told.isEmpty() && use.waiting) use.waiting(QString());
            g_fileFreed.wakeAll();  // a reader held back by this writer may go now
        };
        if (!use.cancelled) {
            if (outError)
                *outError = QStringLiteral("The database file %1 is in use by %2 in Notepatra; "
                                           "try again when it has finished.")
                                .arg(QFileInfo(path).fileName(), holder);
            leave();
            return Client::OpenFailure::InUse;
        }
        if (use.cancelled()) {
            if (outError)
                *outError = QStringLiteral("Stopped while waiting for the database file %1, "
                                           "which %2 was using; nothing was run.")
                                .arg(QFileInfo(path).fileName(), holder);
            leave();
            return Client::OpenFailure::Cancelled;
        }
        if (!readOnly && !counted) {
            ++u.waitingWriters;
            u.waitingWho = who;
            counted = true;
        }
        if (use.waiting && holder != told) {
            told = holder;
            use.waiting(holder);
        }
        g_fileFreed.wait(&g_fileMx, 50);
    }
}

void releaseFile(const QString &key, bool readOnly) {
    QMutexLocker lk(&g_fileMx);
    auto it = g_fileUses.find(key);
    if (it == g_fileUses.end()) return;
    if (readOnly) --it->readers;
    else it->writer = false;
    if (it->unused()) g_fileUses.erase(it);
    g_fileFreed.wakeAll();
}
}  // namespace

// Internal pimpl — RAII handles for the DuckDB C API. Each member is
// destroyed (in reverse construction order) by close() / ~Impl(), which
// makes leaks structurally impossible: any path out of this object —
// normal return, exception, panic — runs the destructor.
struct Client::Impl {
    duckdb_database database     = nullptr;
    // F1 sub-bug — the connection handle is READ by requestInterrupt()
    // (controller thread, for duckdb_interrupt) while it is WRITTEN by open() /
    // close() on the worker thread. std::atomic makes that cross-thread pointer
    // access well-defined (lock-free on every real platform).
    std::atomic<duckdb_connection> connection{nullptr};
    // Set from requestInterrupt() (possibly on another thread); read by the
    // pending-task loop in exec(). std::atomic so the cross-thread read/write
    // is well-defined.
    std::atomic<bool> interruptRequested{false};
    // The database file this instance holds (empty: none, or in memory).
    QString heldKey;
    bool heldReadOnly = false;
    // Files ATTACHed through this instance: key -> read-only. Held until
    // the instance closes (DuckDB closes them with it).
    QHash<QString, bool> attachedKeys;
    QString who;  // Use::who of the open, for files it ATTACHes
    OpenFailure lastFailure = OpenFailure::None;

    ~Impl() { closeAll(); }

    void closeAll() {
        duckdb_connection c = connection.load();
        if (c) {
            duckdb_disconnect(&c);
            connection.store(nullptr);
        }
        if (database) {
            duckdb_close(&database);  // a writer checkpoints here
            database = nullptr;
        }
        if (!heldKey.isEmpty()) {
            releaseFile(heldKey, heldReadOnly);
            heldKey.clear();
        }
        for (auto it = attachedKeys.constBegin(); it != attachedKeys.constEnd(); ++it)
            releaseFile(it.key(), it.value());
        attachedKeys.clear();
    }

    bool isOpen() const {
        return database != nullptr && connection.load() != nullptr;
    }
};

Client::Client() : m_impl(new Impl) {}
Client::~Client() { delete m_impl; }

bool Client::available() { return true; }

Client::OpenFailure Client::lastOpenFailure() const { return m_impl->lastFailure; }

bool Client::open(const QString &path, QString *outError, bool readOnly, const Use &use) {
    close();
    const bool inMemory = path.isEmpty() || path == ":memory:";
    // DuckDB gets the path the gate knows: "~" expanded here, as DuckDB
    // would expand it.
    const QByteArray pathUtf8 = expandHome(path).toUtf8();
    const char *cpath = inMemory ? nullptr : pathUtf8.constData();

    m_impl->lastFailure = OpenFailure::None;
    m_impl->who = use.who;
    if (!inMemory) {
        QString key;
        const OpenFailure f = acquireFile(QString::fromUtf8(pathUtf8), readOnly, use, &key, outError);
        if (f != OpenFailure::None) {
            m_impl->lastFailure = f;
            return false;
        }
        m_impl->heldKey = key;  // released by close(), on every path out
        m_impl->heldReadOnly = readOnly;
    }
    // Any failure below releases the file again.
    struct Release {
        Impl *impl;
        bool armed = true;
        ~Release() {
            if (!armed) return;
            impl->lastFailure = OpenFailure::Other;
            impl->closeAll();
        }
    } release{m_impl};

    // read_only is meaningful only for an on-disk database file. An in-memory
    // database is the writable scratch space used to ingest CSV/Parquet/JSON
    // as views for analysis, so we never force it read-only even when the
    // caller asks — there is nothing persistent to protect and ingestion
    // needs the writes.
    if (readOnly && !inMemory) {
        duckdb_config config = nullptr;
        if (duckdb_create_config(&config) == DuckDBError) {
            if (outError) *outError = "duckdb_create_config failed";
            duckdb_destroy_config(&config);
            return false;
        }
        // access_mode=READ_ONLY makes the engine itself reject every write —
        // the authoritative enforcement layer, independent of the SQL
        // classifier. Opening a not-yet-existing file read-only fails, which
        // is the correct behaviour (we never want to create a user DB here).
        duckdb_set_config(config, "access_mode", "READ_ONLY");
        char *openErr = nullptr;
        const duckdb_state st =
            duckdb_open_ext(cpath, &m_impl->database, config, &openErr);
        duckdb_destroy_config(&config);
        if (st == DuckDBError) {
            if (outError)
                *outError = openErr ? QString::fromUtf8(openErr)
                                    : QStringLiteral("duckdb_open (read-only) failed");
            if (openErr) duckdb_free(openErr);
            m_impl->database = nullptr;
            return false;
        }
        if (openErr) duckdb_free(openErr);
    } else if (duckdb_open(cpath, &m_impl->database) == DuckDBError) {
        if (outError) *outError = "duckdb_open failed";
        m_impl->database = nullptr;
        return false;
    }

    duckdb_connection conn = nullptr;
    if (duckdb_connect(m_impl->database, &conn) == DuckDBError) {
        if (outError) *outError = "duckdb_connect failed";
        duckdb_close(&m_impl->database);
        m_impl->database = nullptr;
        m_impl->connection.store(nullptr);
        return false;
    }
    m_impl->connection.store(conn);
    release.armed = false;
    return true;
}

void Client::close() { m_impl->closeAll(); }

bool Client::isOpen() const { return m_impl->isOpen(); }

void Client::requestInterrupt() {
    m_impl->interruptRequested.store(true);
    // duckdb_interrupt is safe to call from any thread; it flags the
    // connection's active query so the executor unwinds at its next check.
    duckdb_connection c = m_impl->connection.load();
    if (c) duckdb_interrupt(c);
}

// Copy a materialized duckdb_result into a ResultSet, capping at `rowCap`
// rows (0 = unbounded). Universal stringification via duckdb_value_varchar
// handles every type uniformly. When the result was produced by the LIMIT
// rowCap+1 wrap in execCapped(), `total` is rowCap+1 for a truncated query,
// which sets truncated=true without exposing the extra row.
static void fillResultSet(duckdb_result *result, ResultSet &rs, int rowCap) {
    const idx_t cols = duckdb_column_count(result);
    rs.columns.reserve(static_cast<int>(cols));
    for (idx_t c = 0; c < cols; ++c) {
        rs.columns.append(QString::fromUtf8(duckdb_column_name(result, c)));
    }
    const idx_t total = duckdb_row_count(result);
    const idx_t cap = (rowCap > 0)
                        ? std::min<idx_t>(total, static_cast<idx_t>(rowCap))
                        : total;
    rs.totalRows = static_cast<int>(cap);
    rs.truncated = (cap < total);
    rs.rows.reserve(static_cast<int>(cap));
    for (idx_t r = 0; r < cap; ++r) {
        Row row;
        row.values.reserve(static_cast<int>(cols));
        row.nulls.reserve(static_cast<int>(cols));
        for (idx_t c = 0; c < cols; ++c) {
            char *valStr = duckdb_value_varchar(result, c, r);
            row.nulls.append(valStr == nullptr);
            if (valStr) {
                row.values.append(QString::fromUtf8(valStr));
                duckdb_free(valStr);
            } else {
                row.values.append(QStringLiteral("NULL"));
            }
        }
        rs.rows.append(std::move(row));
    }
}

// Leading-keyword test for statements that can be safely wrapped in a
// `SELECT * FROM ( <sql> ) LIMIT n` subquery. Only plain queries qualify;
// DESCRIBE / PRAGMA / SHOW / DDL cannot appear inside a subquery.
static bool isWrappableQuery(const QString &trimmedSql) {
    static const QRegularExpression re(
        QStringLiteral("^\\s*(SELECT|WITH|TABLE|VALUES|FROM)\\b"),
        QRegularExpression::CaseInsensitiveOption);
    return re.match(trimmedSql).hasMatch();
}

// Direct path: single duckdb_query call + post-fetch cap. Used for
// non-wrappable / unbounded statements (introspection, DDL on the writable
// scratch DB, multi-statement internal helpers). Still abortable because
// requestInterrupt() calls duckdb_interrupt on the connection, which unwinds
// a running duckdb_query.
ResultSet Client::execRaw(const QString &sql, int rowCap) {
    ResultSet rs;
    duckdb_result result;
    if (duckdb_query(m_impl->connection.load(), sql.toUtf8().constData(), &result)
            == DuckDBError) {
        rs.cancelled = m_impl->interruptRequested.load();
        rs.errorMessage = QString::fromUtf8(duckdb_result_error(&result));
        if (rs.errorMessage.isEmpty())
            rs.errorMessage = rs.cancelled ? QStringLiteral("query cancelled")
                                           : QStringLiteral("query failed");
        duckdb_destroy_result(&result);
        return rs;
    }
    fillResultSet(&result, rs, rowCap);
    duckdb_destroy_result(&result);
    return rs;
}

// Capped path for plain queries. Wraps the query in a LIMIT rowCap+1
// subquery so DuckDB never materializes more than rowCap+1 rows (a
// top-level LIMIT short-circuits the pipeline — a cross-join can't OOM),
// and drives execution through the pending-task API so requestInterrupt()
// can abort it between tasks.
ResultSet Client::execCapped(const QString &querySql, int rowCap) {
    ResultSet rs;
    const QString effective =
        QStringLiteral("SELECT * FROM (\n%1\n) AS _np_capped LIMIT %2")
            .arg(querySql)
            .arg(static_cast<qulonglong>(rowCap) + 1);

    duckdb_prepared_statement prep = nullptr;
    if (duckdb_prepare(m_impl->connection.load(), effective.toUtf8().constData(),
                       &prep) == DuckDBError) {
        // Our wrappability heuristic can be wrong (e.g. a statement that
        // isn't valid inside a subquery); fall back to the direct capped
        // path rather than surfacing a spurious syntax error.
        duckdb_destroy_prepare(&prep);
        return execRaw(querySql, rowCap);
    }

    duckdb_pending_result pending = nullptr;
    if (duckdb_pending_prepared(prep, &pending) == DuckDBError) {
        rs.errorMessage = QString::fromUtf8(duckdb_pending_error(pending));
        if (rs.errorMessage.isEmpty()) rs.errorMessage = QStringLiteral("execution failed");
        duckdb_destroy_pending(&pending);
        duckdb_destroy_prepare(&prep);
        return rs;
    }

    for (;;) {
        const duckdb_pending_state st = duckdb_pending_execute_task(pending);
        if (st == DUCKDB_PENDING_RESULT_READY) break;
        if (st == DUCKDB_PENDING_ERROR) {
            rs.cancelled = m_impl->interruptRequested.load();
            rs.errorMessage = QString::fromUtf8(duckdb_pending_error(pending));
            if (rs.errorMessage.isEmpty())
                rs.errorMessage = rs.cancelled ? QStringLiteral("query cancelled")
                                               : QStringLiteral("query failed");
            duckdb_destroy_pending(&pending);
            duckdb_destroy_prepare(&prep);
            return rs;
        }
        if (m_impl->interruptRequested.load())
            duckdb_interrupt(m_impl->connection.load());  // unwind; next task → ERROR
    }

    duckdb_result result;
    const duckdb_state ok = duckdb_execute_pending(pending, &result);
    duckdb_destroy_pending(&pending);
    duckdb_destroy_prepare(&prep);
    if (ok == DuckDBError) {
        rs.cancelled = m_impl->interruptRequested.load();
        rs.errorMessage = QString::fromUtf8(duckdb_result_error(&result));
        if (rs.errorMessage.isEmpty())
            rs.errorMessage = rs.cancelled ? QStringLiteral("query cancelled")
                                           : QStringLiteral("query failed");
        duckdb_destroy_result(&result);
        return rs;
    }
    fillResultSet(&result, rs, rowCap);
    duckdb_destroy_result(&result);
    return rs;
}

ResultSet Client::exec(const QString &sql, int rowCap) {
    ResultSet rs;
    if (!isOpen()) {
        rs.errorMessage = "not connected";
        return rs;
    }
    // F1 sub-bug — do NOT unconditionally clear interruptRequested here: a
    // requestInterrupt() that arrived just before this exec (an "early cancel",
    // e.g. Stop pressed the instant the query dispatched) would be erased,
    // letting the query run to completion. Instead the flag is cleared at the
    // END of exec (RAII), so a stale flag from a prior cancelled exec on a
    // REUSED client is gone before we start, while an early cancel for THIS run
    // survives to be honored by the pending-task loop.
    struct FlagReset {
        std::atomic<bool> *f;
        ~FlagReset() { f->store(false); }
    } flagReset{&m_impl->interruptRequested};

    // Only a batch that names ATTACH or IMPORT can open another database
    // file (a keyword cannot be spelt otherwise); the rest runs as is.
    if (sql.contains(QLatin1String("attach"), Qt::CaseInsensitive)
        || sql.contains(QLatin1String("import"), Qt::CaseInsensitive))
        return execAttachChecked(sql, rowCap);
    return execUnchecked(sql, rowCap);
}

ResultSet Client::execUnchecked(const QString &sql, int rowCap) {
    QString trimmed = sql.trimmed();
    while (trimmed.endsWith(QLatin1Char(';'))) {
        trimmed.chop(1);
        trimmed = trimmed.trimmed();
    }
    if (rowCap > 0 && isWrappableQuery(trimmed))
        return execCapped(trimmed, rowCap);
    return execRaw(sql, rowCap);
}

// ── Files a batch ATTACHes ───────────────────────────────────────────────
namespace {
struct SqlTok {
    enum Kind { Word, Str, Quoted, Punct } kind;
    QString text;  // a string's value (quotes and escapes resolved)
};

// The statements of `sql` as tokens, read as DuckDB's parser reads them:
// '...' with '' escapes, E'...' with backslash escapes (\n \t \r and a
// quoted character; numeric forms such as \x41 are read literally, and the
// check after the batch catches a name read differently), "..." identifiers,
// $tag$...$tag$ strings, -- comments and nested /* */ comments; ';' ends a
// statement. Numbers and operators are single-character tokens: only words
// and strings matter here.
QVector<QVector<SqlTok>> sqlStatements(const QString &sql) {
    QVector<QVector<SqlTok>> out;
    QVector<SqlTok> cur;
    const int n = sql.size();
    int i = 0;
    while (i < n) {
        const QChar c = sql.at(i);
        if (c.isSpace()) {
            ++i;
        } else if (c == QLatin1Char('-') && i + 1 < n && sql.at(i + 1) == QLatin1Char('-')) {
            while (i < n && sql.at(i) != QLatin1Char('\n')) ++i;
        } else if (c == QLatin1Char('/') && i + 1 < n && sql.at(i + 1) == QLatin1Char('*')) {
            int depth = 0;
            while (i < n) {
                if (sql.at(i) == QLatin1Char('/') && i + 1 < n && sql.at(i + 1) == QLatin1Char('*')) {
                    ++depth;
                    i += 2;
                } else if (sql.at(i) == QLatin1Char('*') && i + 1 < n && sql.at(i + 1) == QLatin1Char('/')) {
                    i += 2;
                    if (--depth == 0) break;
                } else {
                    ++i;
                }
            }
        } else if (c == QLatin1Char(';')) {
            if (!cur.isEmpty()) out.append(cur);
            cur.clear();
            ++i;
        } else if (c == QLatin1Char('\'')
                   || ((c == QLatin1Char('E') || c == QLatin1Char('e')) && i + 1 < n
                       && sql.at(i + 1) == QLatin1Char('\''))) {
            const bool backslash = c != QLatin1Char('\'');
            i += backslash ? 2 : 1;
            QString v;
            while (i < n) {
                const QChar d = sql.at(i);
                if (backslash && d == QLatin1Char('\\') && i + 1 < n) {
                    const QChar e = sql.at(i + 1);
                    v += e == QLatin1Char('n') ? QChar('\n') : e == QLatin1Char('t') ? QChar('\t')
                       : e == QLatin1Char('r') ? QChar('\r') : e;
                    i += 2;
                } else if (d == QLatin1Char('\'')) {
                    if (i + 1 < n && sql.at(i + 1) == QLatin1Char('\'')) {
                        v += d;
                        i += 2;
                    } else {
                        ++i;
                        break;
                    }
                } else {
                    v += d;
                    ++i;
                }
            }
            cur.append(SqlTok{SqlTok::Str, v});
        } else if (c == QLatin1Char('"')) {
            ++i;
            QString v;
            while (i < n) {
                if (sql.at(i) == QLatin1Char('"')) {
                    if (i + 1 < n && sql.at(i + 1) == QLatin1Char('"')) {
                        v += QLatin1Char('"');
                        i += 2;
                        continue;
                    }
                    ++i;
                    break;
                }
                v += sql.at(i++);
            }
            cur.append(SqlTok{SqlTok::Quoted, v});
        } else if (c == QLatin1Char('$')) {
            int j = i + 1;
            while (j < n && (sql.at(j).isLetterOrNumber() || sql.at(j) == QLatin1Char('_'))) ++j;
            if (j < n && sql.at(j) == QLatin1Char('$') && !(j > i + 1 && sql.at(i + 1).isDigit())) {
                const QString tag = sql.mid(i, j - i + 1);
                const int end = sql.indexOf(tag, j + 1);
                cur.append(SqlTok{SqlTok::Str, sql.mid(j + 1, (end < 0 ? n : end) - j - 1)});
                i = end < 0 ? n : end + tag.size();
            } else {
                cur.append(SqlTok{SqlTok::Punct, QStringLiteral("$")});
                ++i;
            }
        } else if (c.isLetter() || c == QLatin1Char('_')) {
            int j = i;
            while (j < n && (sql.at(j).isLetterOrNumber() || sql.at(j) == QLatin1Char('_')
                             || sql.at(j) == QLatin1Char('$')))
                ++j;
            cur.append(SqlTok{SqlTok::Word, sql.mid(i, j - i)});
            i = j;
        } else {
            cur.append(SqlTok{SqlTok::Punct, QString(c)});
            ++i;
        }
    }
    if (!cur.isEmpty()) out.append(cur);
    return out;
}

bool isWord(const QVector<SqlTok> &st, int k, const char *w) {
    return k < st.size() && st.at(k).kind == SqlTok::Word
           && st.at(k).text.compare(QLatin1String(w), Qt::CaseInsensitive) == 0;
}

// A database "path" that is no file: in memory, or a URL / scheme
// ("md:", "s3://…"). A Windows drive letter ("C:") is a file.
bool notAFile(const QString &path) {
    if (path.isEmpty() || path.startsWith(QLatin1String(":memory:"))) return true;
    static const QRegularExpression scheme(QStringLiteral("^[A-Za-z][A-Za-z0-9+.-]+:"));
    return scheme.match(path).hasMatch();
}

struct AttachSpec {
    QString path;
    bool readOnly = false;
};

const char *kAttachNeedsName =
    "ATTACH needs the database file as a quoted name, for example "
    "ATTACH '/path/file.duckdb' AS x, so Notepatra can check that nothing else in the "
    "app has that file open. Nothing was run.";

// The DuckDB files the statements ATTACH, or why the batch cannot run.
bool scanAttaches(const QString &sql, QVector<AttachSpec> *out, QString *why) {
    for (const QVector<SqlTok> &st : sqlStatements(sql)) {
        if (isWord(st, 0, "ATTACH")) {
            int k = 1;
            if (isWord(st, k, "OR") && isWord(st, k + 1, "REPLACE")) k += 2;
            if (isWord(st, k, "DATABASE")) ++k;
            if (isWord(st, k, "IF") && isWord(st, k + 1, "NOT") && isWord(st, k + 2, "EXISTS")) k += 3;
            if (k >= st.size() || st.at(k).kind != SqlTok::Str) {
                *why = QString::fromLatin1(kAttachNeedsName);
                return false;
            }
            AttachSpec a;
            a.path = st.at(k).text;
            QString type;
            for (int m = k + 1; m < st.size(); ++m) {
                if (isWord(st, m, "READ_ONLY") || isWord(st, m, "READONLY"))
                    a.readOnly = !(isWord(st, m + 1, "false")
                                   || (m + 1 < st.size() && st.at(m + 1).text == QLatin1String("0")));
                if (isWord(st, m, "TYPE") && m + 1 < st.size()) type = st.at(m + 1).text.toLower();
            }
            // Another engine's file or a server (sqlite, postgres, mysql) is
            // not a DuckDB file of this gate.
            if ((type.isEmpty() || type == QLatin1String("duckdb")) && !notAFile(a.path))
                out->append(a);
            continue;
        }
        // IMPORT DATABASE runs the statements of its folder's schema.sql and
        // load.sql: refused when they ATTACH a file.
        QString folder;
        bool imports = false;
        if (isWord(st, 0, "IMPORT") && isWord(st, 1, "DATABASE")) {
            imports = true;
            if (st.size() > 2 && st.at(2).kind == SqlTok::Str) folder = st.at(2).text;
        } else if (isWord(st, 0, "PRAGMA") && isWord(st, 1, "import_database")) {
            imports = true;
            for (int m = 2; m < st.size() && folder.isEmpty(); ++m)
                if (st.at(m).kind == SqlTok::Str) folder = st.at(m).text;
        }
        if (!imports) continue;
        if (folder.isEmpty()) {
            *why = QStringLiteral("IMPORT DATABASE needs its folder as a quoted name, so Notepatra "
                                  "can check what it runs. Nothing was run.");
            return false;
        }
        const QDir dir(Client::expandHome(folder));
        for (const char *name : {"schema.sql", "load.sql"}) {
            QFile f(dir.filePath(QLatin1String(name)));
            if (f.open(QIODevice::ReadOnly)
                && QString::fromUtf8(f.readAll()).contains(QLatin1String("attach"), Qt::CaseInsensitive)) {
                *why = QStringLiteral("IMPORT DATABASE was not run: %1 in that folder attaches a "
                                      "database file, which the notebook only allows in an ATTACH "
                                      "statement of its own. Nothing was run.")
                           .arg(QLatin1String(name));
                return false;
            }
        }
    }
    return true;
}

// The key of `path` now (under the gate's lock).
QString currentFileKey(const QString &path) {
    QMutexLocker lk(&g_fileMx);
    return fileKeyLocked(path);
}
}  // namespace

ResultSet Client::execAttachChecked(const QString &sql, int rowCap) {
    ResultSet rs;
    QVector<AttachSpec> attaches;
    QString why;
    if (!scanAttaches(sql, &attaches, &why)) {
        rs.errorMessage = why;
        return rs;
    }
    // Take each file before anything runs; none is waited for (this
    // instance already holds its own file: waiting here could deadlock).
    QVector<QPair<QString, bool>> taken;
    for (const AttachSpec &a : attaches) {
        const QString path = expandHome(a.path);
        const QString key = currentFileKey(path);
        if (key == m_impl->heldKey || m_impl->attachedKeys.contains(key)) continue;  // DuckDB's own check
        QString held, err;
        const Use use{m_impl->who, {}, {}};
        if (acquireFile(path, a.readOnly, use, &held, &err) != OpenFailure::None) {
            for (const auto &t : taken) {
                m_impl->attachedKeys.remove(t.first);
                releaseFile(t.first, t.second);
            }
            rs.errorMessage = err + QStringLiteral(" Nothing was run.");
            rs.fileInUse = true;
            return rs;
        }
        taken.append(qMakePair(held, a.readOnly));
        m_impl->attachedKeys.insert(held, a.readOnly);
    }
    rs = execUnchecked(sql, rowCap);

    // Every DuckDB file attached now must be one this instance holds (a
    // reader slot only for a read-only database); one the scan did not see
    // is detached at once.
    const ResultSet dbs = execRaw(QStringLiteral(
        "SELECT database_name, path, readonly FROM duckdb_databases() "
        "WHERE NOT internal AND type = 'duckdb' AND path IS NOT NULL"), 0);
    QStringList unchecked;
    for (const Row &r : dbs.rows) {
        if (r.values.size() < 3 || notAFile(r.values.at(1))) continue;
        const QString key = currentFileKey(expandHome(r.values.at(1)));
        const bool readOnlyDb = r.values.at(2).compare(QLatin1String("true"), Qt::CaseInsensitive) == 0;
        const auto it = m_impl->attachedKeys.constFind(key);
        if (key == m_impl->heldKey || (it != m_impl->attachedKeys.constEnd() && (!it.value() || readOnlyDb)))
            continue;
        QString name = r.values.at(0);
        execRaw(QStringLiteral("DETACH \"%1\"").arg(name.replace(QLatin1Char('"'), QStringLiteral("\"\""))), 0);
        unchecked << QFileInfo(r.values.at(1)).fileName();
    }
    if (!unchecked.isEmpty()) {
        ResultSet bad;
        bad.errorMessage = QStringLiteral(
            "The statements attached %1, which Notepatra could not check against other parts of "
            "the app using the file; it was detached again. Write the file name in ATTACH as a "
            "plain quoted string, such as '/path/file.duckdb'.").arg(unchecked.join(QStringLiteral(", ")));
        return bad;
    }
    return rs;
}

QStringList Client::execStreaming(const QString &sql,
                                  const RowCallback &cb,
                                  QString *outError) {
    QStringList columns;
    if (!isOpen()) {
        if (outError) *outError = "not connected";
        return columns;
    }

    duckdb_result result;
    if (duckdb_query(m_impl->connection.load(), sql.toUtf8().constData(), &result)
            == DuckDBError) {
        if (outError) *outError = QString::fromUtf8(duckdb_result_error(&result));
        duckdb_destroy_result(&result);
        return columns;
    }

    const idx_t cols = duckdb_column_count(&result);
    columns.reserve(static_cast<int>(cols));
    for (idx_t c = 0; c < cols; ++c) {
        columns.append(QString::fromUtf8(duckdb_column_name(&result, c)));
    }

    const idx_t total = duckdb_row_count(&result);
    for (idx_t r = 0; r < total; ++r) {
        QStringList values;
        values.reserve(static_cast<int>(cols));
        for (idx_t c = 0; c < cols; ++c) {
            char *valStr = duckdb_value_varchar(&result, c, r);
            if (valStr) {
                values.append(QString::fromUtf8(valStr));
                duckdb_free(valStr);
            } else {
                values.append(QStringLiteral("NULL"));
            }
        }
        if (!cb(columns, values)) break;  // caller asked us to stop
    }

    duckdb_destroy_result(&result);
    return columns;
}

QVector<Client::TableInfo> Client::listTables(QString *outError) {
    QVector<TableInfo> out;
    // information_schema.tables works across attached databases too.
    const QString sql =
        "SELECT table_schema, table_name, table_type "
        "FROM information_schema.tables "
        "WHERE table_schema NOT IN ('information_schema','pg_catalog') "
        "ORDER BY table_schema, table_name";
    ResultSet rs = exec(sql, 0);
    if (!rs.errorMessage.isEmpty()) {
        if (outError) *outError = rs.errorMessage;
        return out;
    }
    out.reserve(rs.rows.size());
    for (const Row &r : rs.rows) {
        if (r.values.size() < 3) continue;
        TableInfo t;
        t.schema = r.values[0];
        t.name   = r.values[1];
        t.kind   = r.values[2];
        out.append(t);
    }
    return out;
}

QVector<Client::ColumnInfo> Client::describeTable(const QString &qualifiedName,
                                                  QString *outError) {
    QVector<ColumnInfo> out;
    // DESCRIBE accepts a qualified name; the result has columns
    // (column_name, column_type, null, key, default, extra).
    const QString sql = "DESCRIBE " + qualifiedName;
    ResultSet rs = exec(sql, 0);
    if (!rs.errorMessage.isEmpty()) {
        if (outError) *outError = rs.errorMessage;
        return out;
    }
    out.reserve(rs.rows.size());
    for (const Row &r : rs.rows) {
        if (r.values.size() < 3) continue;
        ColumnInfo c;
        c.name     = r.values[0];
        c.dataType = r.values[1];
        c.nullable = r.values[2].compare(QStringLiteral("YES"), Qt::CaseInsensitive) == 0;
        out.append(c);
    }
    return out;
}

bool Client::installAndLoad(const QString &name, QString *outError) {
    // INSTALL is a no-op if already installed. LOAD must run on every
    // connection — extensions aren't sticky across reconnects.
    const QString safe = name.trimmed();
    if (safe.isEmpty() || safe.contains(QRegularExpression("[^A-Za-z0-9_-]"))) {
        if (outError) *outError = "invalid extension name";
        return false;
    }
    const QString sql = QString("INSTALL %1; LOAD %1;").arg(safe);
    ResultSet rs = exec(sql, 0);
    if (!rs.errorMessage.isEmpty()) {
        if (outError) *outError = rs.errorMessage;
        return false;
    }
    return true;
}

bool Client::configureS3(const QString &region,
                         const QString &accessKeyId,
                         const QString &secretAccessKey,
                         const QString &sessionToken,
                         QString *outError) {
    if (!installAndLoad("httpfs", outError)) return false;

    auto sqlEscape = [](const QString &s) -> QString {
        QString e = s;
        e.replace(QChar('\''), QStringLiteral("''"));
        return e;
    };

    QStringList stmts;
    if (!region.isEmpty())
        stmts << QString("SET s3_region='%1';").arg(sqlEscape(region));
    if (accessKeyId.isEmpty()) {
        // Anonymous access — clear any previously-set creds for this session.
        stmts << "SET s3_access_key_id='';"
              << "SET s3_secret_access_key='';"
              << "SET s3_session_token='';";
    } else {
        stmts << QString("SET s3_access_key_id='%1';").arg(sqlEscape(accessKeyId))
              << QString("SET s3_secret_access_key='%1';").arg(sqlEscape(secretAccessKey));
        if (!sessionToken.isEmpty())
            stmts << QString("SET s3_session_token='%1';").arg(sqlEscape(sessionToken));
    }
    for (const QString &s : stmts) {
        ResultSet rs = exec(s, 0);
        if (!rs.errorMessage.isEmpty()) {
            if (outError) *outError = rs.errorMessage;
            return false;
        }
    }
    return true;
}

static QString deriveTableName(const QString &filePath, const QString &explicitName) {
    if (!explicitName.isEmpty()) return explicitName;
    QFileInfo fi(filePath);
    QString base = fi.completeBaseName();  // strip extension
    // Sanitize for SQL identifier — replace anything non-alnum/underscore with _.
    base.replace(QRegularExpression("[^A-Za-z0-9_]"), "_");
    if (base.isEmpty() || base[0].isDigit()) base.prepend('_');
    return base;
}

// Build the ingestion DDL for a file-backed table function. `materialize`
// selects CREATE TABLE AS (reads the file exactly once — required by the MCP
// sandbox so the source survives the subsequent enable_external_access
// lockdown) vs the default CREATE VIEW (lazy re-scan — the desktop behaviour).
static QString ingestSql(const QString &name, const QString &reader,
                         const QString &escapedPath, bool materialize) {
    return QString(materialize
                       ? "CREATE OR REPLACE TABLE %1 AS SELECT * FROM %2('%3');"
                       : "CREATE OR REPLACE VIEW %1 AS SELECT * FROM %2('%3');")
        .arg(name, reader, escapedPath);
}

bool Client::registerCsv(const QString &csvPath,
                         const QString &tableName,
                         QString *outError,
                         bool materialize) {
    const QString name = deriveTableName(csvPath, tableName);
    QString p = csvPath;
    p.replace(QChar('\''), QStringLiteral("''"));
    ResultSet rs = exec(ingestSql(name, "read_csv_auto", p, materialize), 0);
    if (!rs.errorMessage.isEmpty()) {
        if (outError) *outError = rs.errorMessage;
        return false;
    }
    return true;
}

bool Client::registerParquet(const QString &parquetPath,
                             const QString &tableName,
                             QString *outError,
                             bool materialize) {
    const QString name = deriveTableName(parquetPath, tableName);
    QString p = parquetPath;
    p.replace(QChar('\''), QStringLiteral("''"));
    ResultSet rs = exec(ingestSql(name, "read_parquet", p, materialize), 0);
    if (!rs.errorMessage.isEmpty()) {
        if (outError) *outError = rs.errorMessage;
        return false;
    }
    return true;
}

bool Client::registerJson(const QString &jsonPath,
                          const QString &tableName,
                          QString *outError,
                          bool materialize) {
    const QString name = deriveTableName(jsonPath, tableName);
    QString p = jsonPath;
    p.replace(QChar('\''), QStringLiteral("''"));
    ResultSet rs = exec(ingestSql(name, "read_json_auto", p, materialize), 0);
    if (!rs.errorMessage.isEmpty()) {
        if (outError) *outError = rs.errorMessage;
        return false;
    }
    return true;
}

bool Client::disableExternalAccess(QString *outError) {
    // One-way engine lockdown: after this, DuckDB refuses every local-file /
    // network access (replacement scan, read_*/glob table functions, COPY,
    // ATTACH). SET is non-wrappable so exec() routes it through execRaw.
    ResultSet rs = exec(QStringLiteral("SET enable_external_access=false"), 0);
    if (!rs.errorMessage.isEmpty()) {
        if (outError) *outError = rs.errorMessage;
        return false;
    }
    return true;
}

#else  // NOTEPATRA_HAVE_DUCKDB

// Stub implementation when Notepatra was built without DuckDB. Every
// method returns a clear error string explaining the missing feature so
// the user can see exactly what to do (rebuild with NOTEPATRA_USE_DUCKDB
// or install libduckdb).
struct Client::Impl { bool dummy = false; };

Client::Client() : m_impl(new Impl) {}
Client::~Client() { delete m_impl; }

bool Client::available() { return false; }

static const char *kStubError =
    "DuckDB support not compiled in (rebuild with NOTEPATRA_USE_DUCKDB=ON "
    "and a vendored libduckdb in vendor/duckdb/)";

bool Client::open(const QString &, QString *outError, bool, const Use &) {
    if (outError) *outError = kStubError;
    return false;
}
Client::OpenFailure Client::lastOpenFailure() const { return OpenFailure::Other; }
void Client::close() {}
bool Client::isOpen() const { return false; }
void Client::requestInterrupt() {}
ResultSet Client::exec(const QString &, int) {
    ResultSet rs; rs.errorMessage = kStubError; return rs;
}
ResultSet Client::execCapped(const QString &, int) {
    ResultSet rs; rs.errorMessage = kStubError; return rs;
}
ResultSet Client::execRaw(const QString &, int) {
    ResultSet rs; rs.errorMessage = kStubError; return rs;
}
QStringList Client::execStreaming(const QString &, const RowCallback &, QString *outError) {
    if (outError) *outError = kStubError;
    return {};
}
QVector<Client::TableInfo> Client::listTables(QString *outError) {
    if (outError) *outError = kStubError;
    return {};
}
QVector<Client::ColumnInfo> Client::describeTable(const QString &, QString *outError) {
    if (outError) *outError = kStubError;
    return {};
}
bool Client::installAndLoad(const QString &, QString *outError) {
    if (outError) *outError = kStubError;
    return false;
}
bool Client::configureS3(const QString &, const QString &, const QString &,
                         const QString &, QString *outError) {
    if (outError) *outError = kStubError;
    return false;
}
bool Client::registerCsv(const QString &, const QString &, QString *outError, bool) {
    if (outError) *outError = kStubError; return false;
}
bool Client::registerParquet(const QString &, const QString &, QString *outError, bool) {
    if (outError) *outError = kStubError; return false;
}
bool Client::registerJson(const QString &, const QString &, QString *outError, bool) {
    if (outError) *outError = kStubError; return false;
}
bool Client::disableExternalAccess(QString *outError) {
    if (outError) *outError = kStubError; return false;
}

#endif

}  // namespace DuckDb
