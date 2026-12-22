// SPDX-License-Identifier: GPL-3.0-or-later

#include "duckdb_client.h"
#include "sql_ident.h"

#include <QCoreApplication>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QMap>
#include <QMutex>
#include <QVector>
#include <QRegularExpression>
#include <QWaitCondition>

#include <atomic>
#include <map>
#include <tuple>

#ifdef Q_OS_UNIX
#include <sys/stat.h>
#endif

#ifdef NOTEPATRA_HAVE_DUCKDB
#include <duckdb.h>
#endif

namespace DuckDb {

namespace {
std::atomic<quint64> g_statementsRun{0};
}  // namespace

quint64 Client::statementsRun() { return g_statementsRun.load(); }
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

// The one place a database name becomes the file opened. In ATTACH,
// DuckDB reads a leading "duckdb:" as the kind of database, so ATTACH
// 'duckdb:/x.duckdb' attaches /x.duckdb; DuckDB's own open does not (it
// looks for an extension named "duckdb" and fails). The app reads the name
// as ATTACH does: the prefix is dropped here, then "~" is expanded, and the
// result is both what the gate knows and what DuckDB opens.
QString Client::shownWho(const QString &who) {
    return QCoreApplication::translate("DuckDb", who.toUtf8().constData());
}

QString Client::localPath(const QString &path) {
    static const QLatin1String prefix("duckdb:");
    return expandHome(path.startsWith(prefix, Qt::CaseInsensitive) ? path.mid(prefix.size()) : path);
}

#ifdef NOTEPATRA_HAVE_DUCKDB

// ── DuckDB in this process: who may open what (see Client::open) ─────────
namespace {
// One mutex for both levels; lock order is always the process-wide lock
// first, then the file's gate.
QMutex g_fileMx;
QWaitCondition g_fileFreed;

// The process-wide DuckDB lock. Every instance holds it, shared, from
// open() to close(); one that runs statements nothing has vetted (the SQL
// notebook with writes allowed: Use::exclusive) holds it alone, so a file
// those statements ATTACH, under whatever name, meets no other instance. An
// exclusive opener that waits holds new shared openers back.
struct GlobalUse {
    QMap<QString, int> shared;  // who -> instances open shared
    bool exclusive = false;
    QString exclusiveWho;
    QStringList waitingExclusive;  // exclusive openers waiting, oldest first
};
GlobalUse g_global;

// What an opener held back by the process-wide lock waits for, as told to
// Use::waiting: who has DuckDB, and whether it runs or only waits to. An
// exclusive opener (`exclusive`) waits for the instances open, then for the
// exclusive openers queued before it; `self` is its own entry in that queue
// when it has one, and is never named as what it waits for.
// `shown`: in the user's language, for display (see Client::shownWho);
// otherwise English, for messages that reach the model or an MCP client.
QString globalWaitPhrase(bool exclusive, const QString &self, bool selfQueued, bool shown) {
    auto say = [shown](const char *en, const QString &who) {
        return shown ? QCoreApplication::translate("DuckDb", en).arg(Client::shownWho(who))
                     : QString::fromLatin1(en).arg(who);
    };
    if (g_global.exclusive)
        return say(QT_TRANSLATE_NOOP("DuckDb", "DuckDB, which %1 is using to run statements with "
                                               "writes allowed"),
                   g_global.exclusiveWho);
    QStringList others = g_global.waitingExclusive;
    if (selfQueued) others.removeOne(self);
    const QString using_ = g_global.shared.isEmpty()
        ? QString()
        : say(QT_TRANSLATE_NOOP("DuckDb", "DuckDB, which %1 is using"), g_global.shared.firstKey());
    if (exclusive && !using_.isEmpty()) return using_;
    if (!others.isEmpty())
        return say(QT_TRANSLATE_NOOP("DuckDb", "DuckDB, which %1 is waiting to use for statements "
                                               "with writes allowed"),
                   others.first());
    return using_;
}

// Why an opener that cannot wait is refused by the process-wide lock.
QString globalRefusal(bool exclusive) {
    if (g_global.exclusive)
        return QStringLiteral("DuckDB is in use by %1 in Notepatra, which is running statements "
                              "with writes allowed; try again when it has finished.")
            .arg(g_global.exclusiveWho);
    if (!g_global.waitingExclusive.isEmpty())
        return QStringLiteral("DuckDB is reserved by %1 in Notepatra, which is waiting to run "
                              "statements with writes allowed (they run when nothing else in the "
                              "app uses DuckDB); try again when it has run.")
            .arg(g_global.waitingExclusive.first());
    const QString who = g_global.shared.isEmpty() ? QStringLiteral("another query") : g_global.shared.firstKey();
    return exclusive ? QStringLiteral("DuckDB is in use by %1 in Notepatra; statements with writes "
                                      "allowed run only when nothing else in the app uses DuckDB. "
                                      "Try again when it has finished.").arg(who)
                     : QStringLiteral("DuckDB is in use by %1 in Notepatra; try again when it has "
                                      "finished.").arg(who);
}

Client::OpenFailure acquireGlobal(bool exclusive, const Client::Use &use, QString *outError) {
    const QString who = use.who.isEmpty() ? QString::fromLatin1(QT_TRANSLATE_NOOP("DuckDb", "another query")) : use.who;
    QMutexLocker lk(&g_fileMx);
    bool counted = false;  // this exclusive opener is in waitingExclusive
    QString told;          // the holder `use.waiting` was last told of
    for (;;) {
        // An exclusive opener waits for every instance to close; a shared
        // one for the exclusive holder, and behind any exclusive waiter.
        const bool free = exclusive
            ? !g_global.exclusive && g_global.shared.isEmpty()
                  && (g_global.waitingExclusive.isEmpty() || (counted && g_global.waitingExclusive.first() == who))
            : !g_global.exclusive && g_global.waitingExclusive.isEmpty();
        if (free) {
            if (counted) g_global.waitingExclusive.removeOne(who);
            if (exclusive) {
                g_global.exclusive = true;
                g_global.exclusiveWho = who;
            } else {
                ++g_global.shared[who];
            }
            if (!told.isEmpty() && use.waiting) use.waiting(QString(), QString());
            return Client::OpenFailure::None;
        }
        const QString holder = globalWaitPhrase(exclusive, who, counted, false);
        auto leave = [&]() {
            if (counted) g_global.waitingExclusive.removeOne(who);
            if (!told.isEmpty() && use.waiting) use.waiting(QString(), QString());
            g_fileFreed.wakeAll();  // a shared opener held back by this one may go now
        };
        if (!use.cancelled) {
            if (outError) *outError = globalRefusal(exclusive);
            leave();
            return Client::OpenFailure::InUse;
        }
        if (use.cancelled()) {
            if (outError)
                *outError = QStringLiteral("Stopped while waiting for %1; nothing was run.").arg(holder);
            leave();
            return Client::OpenFailure::Cancelled;
        }
        if (exclusive && !counted) {
            g_global.waitingExclusive.append(who);
            counted = true;
        }
        if (use.waiting && holder != told) {
            told = holder;
            use.waiting(holder, globalWaitPhrase(exclusive, who, counted, true));
        }
        g_fileFreed.wait(&g_fileMx, 50);
    }
}

void releaseGlobal(bool exclusive, const QString &who) {
    QMutexLocker lk(&g_fileMx);
    if (exclusive) {
        g_global.exclusive = false;
        g_global.exclusiveWho.clear();
    } else {
        auto it = g_global.shared.find(who);
        if (it != g_global.shared.end() && --it.value() <= 0) g_global.shared.erase(it);
    }
    g_fileFreed.wakeAll();
}

// ── One writer per database file ─────────────────────────────────────────
struct FileUse {
    int readers = 0;
    bool writer = false;
    int waitingWriters = 0;  // writers waiting for the readers to finish
    QString writerWho, readerWho, waitingWho;
    bool unused() const { return readers <= 0 && !writer && waitingWriters <= 0; }
};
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

// What an opener held back by a file's gate waits for (see globalWaitPhrase).
QString fileWaitPhrase(const FileUse &u, bool shown) {
    const char *en = u.writer || u.readers > 0
        ? QT_TRANSLATE_NOOP("DuckDb", "the database file, which %1 is using")
        : QT_TRANSLATE_NOOP("DuckDb", "the database file, which %1 is waiting to write to");
    return shown ? QCoreApplication::translate("DuckDb", en).arg(Client::shownWho(holderOf(u)))
                 : QString::fromLatin1(en).arg(holderOf(u));
}

// Takes the file for one instance, or says why not. *outKey: the key held.
Client::OpenFailure acquireFile(const QString &path, bool readOnly, const Client::Use &use,
                                QString *outKey, QString *outError) {
    const QString who = use.who.isEmpty() ? QString::fromLatin1(QT_TRANSLATE_NOOP("DuckDb", "another query")) : use.who;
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
            if (!told.isEmpty() && use.waiting) use.waiting(QString(), QString());
            *outKey = key;
            return Client::OpenFailure::None;
        }
        const QString holder = fileWaitPhrase(u, false);
        const bool holderRuns = u.writer || u.readers > 0;
        auto leave = [&]() {
            if (counted) --u.waitingWriters;
            if (u.unused()) g_fileUses.remove(key);
            if (!told.isEmpty() && use.waiting) use.waiting(QString(), QString());
            g_fileFreed.wakeAll();  // a reader held back by this writer may go now
        };
        if (!use.cancelled) {
            if (outError)
                *outError = holderRuns
                    ? QStringLiteral("The database file %1 is in use by %2 in Notepatra; "
                                     "try again when it has finished.")
                          .arg(QFileInfo(path).fileName(), holderOf(u))
                    : QStringLiteral("%2 in Notepatra is waiting to write to the database file "
                                     "%1; try again when it has finished.")
                          .arg(QFileInfo(path).fileName(), holderOf(u));
            leave();
            return Client::OpenFailure::InUse;
        }
        if (use.cancelled()) {
            if (outError)
                *outError = QStringLiteral("Stopped while waiting for %1; nothing was run.").arg(holder);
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
            use.waiting(holder, fileWaitPhrase(u, true));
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
    // The process-wide lock: 0 not held, 1 shared, 2 exclusive.
    int globalHeld = 0;
    QString who;  // Use::who of the open
    OpenFailure lastFailure = OpenFailure::None;

    ~Impl() { closeAll(); }

    // Closing the connection and the database closes whatever it ATTACHed;
    // only then are the file's gate and the process-wide lock let go.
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
        if (globalHeld) {
            releaseGlobal(globalHeld == 2, who);
            globalHeld = 0;
        }
    }

    bool isOpen() const {
        return database != nullptr && connection.load() != nullptr;
    }
};

Client::Client() : m_impl(new Impl) {}
Client::~Client() { delete m_impl; }

bool Client::available() { return true; }

Client::OpenFailure Client::lastOpenFailure() const { return m_impl->lastFailure; }

bool Client::open(const QString &path, QString *outError, bool readOnly,
                  bool noExternalAccess) {
    return open(path, outError, readOnly, Use(), noExternalAccess);
}

bool Client::open(const QString &path, QString *outError, bool readOnly, const Use &use,
                  bool noExternalAccess) {
    close();
    // DuckDB gets the path the gate knows: "duckdb:" dropped and "~"
    // expanded here, as ATTACH would read them (see localPath).
    const QString local = localPath(path);
    const bool inMemory = local.isEmpty() || local == QLatin1String(":memory:");
    const QByteArray pathUtf8 = local.toUtf8();
    const char *cpath = inMemory ? nullptr : pathUtf8.constData();

    m_impl->lastFailure = OpenFailure::None;
    m_impl->who = use.who.isEmpty() ? QString::fromLatin1(QT_TRANSLATE_NOOP("DuckDb", "another query")) : use.who;
    // The process-wide lock first, then the file's gate.
    const OpenFailure g = acquireGlobal(use.exclusive, use, outError);
    if (g != OpenFailure::None) {
        m_impl->lastFailure = g;
        return false;
    }
    m_impl->globalHeld = use.exclusive ? 2 : 1;  // released by close(), on every path out
    if (!inMemory) {
        QString key;
        const OpenFailure f = acquireFile(local, readOnly, use, &key, outError);
        if (f != OpenFailure::None) {
            m_impl->closeAll();
            m_impl->lastFailure = f;
            return false;
        }
        m_impl->heldKey = key;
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
    const bool forceReadOnly = readOnly && !inMemory;
    if (forceReadOnly || noExternalAccess) {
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
        struct Setting { const char *key; const char *value; };
        QVector<Setting> settings;
        if (forceReadOnly) settings.append(Setting{"access_mode", "READ_ONLY"});
        // Set before the open, so the engine starts locked down: no step of
        // opening or reading the file can touch another file, the network or
        // the extension repository.
        if (noExternalAccess) {
            settings.append(Setting{"enable_external_access", "false"});
            settings.append(Setting{"autoinstall_known_extensions", "false"});
            settings.append(Setting{"autoload_known_extensions", "false"});
        }
        for (const Setting &kv : settings) {
            if (duckdb_set_config(config, kv.key, kv.value) == DuckDBError) {
                if (outError) *outError = QStringLiteral("could not set %1").arg(QString::fromLatin1(kv.key));
                duckdb_destroy_config(&config);
                return false;
            }
        }
        char *openErr = nullptr;
        const duckdb_state st =
            duckdb_open_ext(cpath, &m_impl->database, config, &openErr);
        duckdb_destroy_config(&config);
        if (st == DuckDBError) {
            if (outError)
                *outError = openErr ? QString::fromUtf8(openErr)
                                    : forceReadOnly ? QStringLiteral("duckdb_open (read-only) failed")
                                                    : QStringLiteral("duckdb_open failed");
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
ResultSet Client::execCapped(const QString &querySql, int rowCap, bool single) {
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
        // path rather than surfacing a spurious syntax error. Vetted SQL
        // falls back to execOne, which runs exactly one statement or none:
        // execRaw would run every statement DuckDB reads in the text.
        duckdb_destroy_prepare(&prep);
        return single ? execOne(querySql, QStringList(), rowCap) : execRaw(querySql, rowCap);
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
    g_statementsRun.fetch_add(1);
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

    QString trimmed = sql.trimmed();
    while (trimmed.endsWith(QLatin1Char(';'))) {
        trimmed.chop(1);
        trimmed = trimmed.trimmed();
    }
    if (rowCap > 0 && isWrappableQuery(trimmed))
        return execCapped(trimmed, rowCap, /*single=*/false);
    return execRaw(sql, rowCap);
}

ResultSet Client::execSingle(const QString &sql, int rowCap) {
    ResultSet rs;
    if (!isOpen()) {
        rs.errorMessage = "not connected";
        return rs;
    }
    struct FlagReset {
        std::atomic<bool> *f;
        ~FlagReset() { f->store(false); }
    } flagReset{&m_impl->interruptRequested};
    // DuckDB is given a C string: at a NUL it would parse less than was vetted.
    if (sql.contains(QChar(0))) {
        rs.errorMessage = QStringLiteral("refused: the statement contains a NUL character; "
                                         "nothing was run");
        return rs;
    }
    // DuckDB's own parser decides; anything but one statement runs nothing.
    duckdb_extracted_statements extracted = nullptr;
    const idx_t count = duckdb_extract_statements(m_impl->connection.load(),
                                                  sql.toUtf8().constData(), &extracted);
    if (count != 1) {
        const char *why = count == 0 ? duckdb_extract_statements_error(extracted) : nullptr;
        rs.errorMessage = why && *why
            ? QString::fromUtf8(why)
            : QStringLiteral("refused: DuckDB reads this as %1 statements, but only one "
                             "statement can run here; nothing was run")
                  .arg(qulonglong(count));
        // DuckDB's parser expands a PIVOT with no value list into two statements.
        static const QRegularExpression pivotWord(QStringLiteral("\\bPIVOT(_WIDER)?\\b"),
                                                  QRegularExpression::CaseInsensitiveOption);
        if (count > 1 && sql.contains(pivotWord))
            rs.errorMessage += QStringLiteral(". DuckDB counts a PIVOT without a value list as "
                                              "two statements; list the values with IN (...).");
        duckdb_destroy_extracted(&extracted);
        return rs;
    }
    duckdb_destroy_extracted(&extracted);
    QString trimmed = sql.trimmed();
    while (trimmed.endsWith(QLatin1Char(';'))) {
        trimmed.chop(1);
        trimmed = trimmed.trimmed();
    }
    if (rowCap > 0 && isWrappableQuery(trimmed)) {
        g_statementsRun.fetch_add(1);
        return execCapped(trimmed, rowCap, /*single=*/true);
    }
    return execOne(sql, QStringList(), rowCap);
}

int Client::statementCount(const QString &sql, QString *parseError) {
    // A throwaway in-memory instance that only parses: one thread, no file
    // or network access, no extension loading.
    duckdb_config config = nullptr;
    if (duckdb_create_config(&config) == DuckDBError) {
        duckdb_destroy_config(&config);
        return -1;
    }
    duckdb_set_config(config, "threads", "1");
    duckdb_set_config(config, "enable_external_access", "false");
    duckdb_set_config(config, "autoinstall_known_extensions", "false");
    duckdb_set_config(config, "autoload_known_extensions", "false");
    duckdb_database db = nullptr;
    char *openErr = nullptr;
    const duckdb_state st = duckdb_open_ext(nullptr, &db, config, &openErr);
    duckdb_destroy_config(&config);
    if (openErr) duckdb_free(openErr);
    if (st == DuckDBError) return -1;
    duckdb_connection con = nullptr;
    if (duckdb_connect(db, &con) == DuckDBError) {
        duckdb_close(&db);
        return -1;
    }
    duckdb_extracted_statements extracted = nullptr;
    const idx_t count = duckdb_extract_statements(con, sql.toUtf8().constData(), &extracted);
    if (count == 0 && parseError) {
        const char *why = duckdb_extract_statements_error(extracted);
        *parseError = why ? QString::fromUtf8(why) : QString();
    }
    duckdb_destroy_extracted(&extracted);
    duckdb_disconnect(&con);
    duckdb_close(&db);
    return int(qMin<idx_t>(count, 1000000));
}

QStringList Client::execStreaming(const QString &sql,
                                  const RowCallback &cb,
                                  QString *outError) {
    QStringList columns;
    g_statementsRun.fetch_add(1);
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

ResultSet Client::execOne(const QString &sql, const QStringList &params, int rowCap) {
    ResultSet rs;
    g_statementsRun.fetch_add(1);
    if (!isOpen()) {
        rs.errorMessage = "not connected";
        return rs;
    }
    struct FlagReset {
        std::atomic<bool> *f;
        ~FlagReset() { f->store(false); }
    } flagReset{&m_impl->interruptRequested};
    duckdb_connection con = m_impl->connection.load();
    // DuckDB's own parser splits the text; anything but one statement is
    // refused before any of it runs.
    duckdb_extracted_statements extracted = nullptr;
    const idx_t count = duckdb_extract_statements(con, sql.toUtf8().constData(), &extracted);
    if (count != 1) {
        const char *why = count == 0 ? duckdb_extract_statements_error(extracted) : nullptr;
        rs.errorMessage = why && *why
            ? QString::fromUtf8(why)
            : QStringLiteral("refused: an internal statement must be exactly one SQL statement "
                             "(found %1); nothing was run").arg(qulonglong(count));
        duckdb_destroy_extracted(&extracted);
        return rs;
    }
    duckdb_prepared_statement prep = nullptr;
    const bool prepared =
        duckdb_prepare_extracted_statement(con, extracted, 0, &prep) != DuckDBError;
    duckdb_destroy_extracted(&extracted);
    if (!prepared) {
        rs.errorMessage = QString::fromUtf8(duckdb_prepare_error(prep));
        if (rs.errorMessage.isEmpty()) rs.errorMessage = QStringLiteral("prepare failed");
        duckdb_destroy_prepare(&prep);
        return rs;
    }
    for (int i = 0; i < params.size(); ++i) {
        const QByteArray v = params.at(i).toUtf8();
        if (duckdb_bind_varchar_length(prep, idx_t(i) + 1, v.constData(), idx_t(v.size()))
                == DuckDBError) {
            rs.errorMessage = QStringLiteral("could not bind parameter %1").arg(i + 1);
            duckdb_destroy_prepare(&prep);
            return rs;
        }
    }
    duckdb_result result;
    if (duckdb_execute_prepared(prep, &result) == DuckDBError) {
        rs.cancelled = m_impl->interruptRequested.load();
        rs.errorMessage = QString::fromUtf8(duckdb_result_error(&result));
        if (rs.errorMessage.isEmpty())
            rs.errorMessage = rs.cancelled ? QStringLiteral("query cancelled")
                                           : QStringLiteral("query failed");
        duckdb_destroy_result(&result);
        duckdb_destroy_prepare(&prep);
        return rs;
    }
    fillResultSet(&result, rs, rowCap);
    duckdb_destroy_result(&result);
    duckdb_destroy_prepare(&prep);
    return rs;
}

QVector<Client::TableInfo> Client::listTables(QString *outError) {
    QVector<TableInfo> out;
    // information_schema.tables works across attached databases too.
    const QString sql =
        "SELECT table_catalog, table_schema, table_name, table_type "
        "FROM information_schema.tables "
        "WHERE table_schema NOT IN ('information_schema','pg_catalog') "
        "ORDER BY table_schema, table_name";
    ResultSet rs = execOne(sql);
    if (!rs.errorMessage.isEmpty()) {
        if (outError) *outError = rs.errorMessage;
        return out;
    }
    out.reserve(rs.rows.size());
    for (const Row &r : rs.rows) {
        if (r.values.size() < 4) continue;
        TableInfo t;
        t.catalog = r.values[0];
        t.schema = r.values[1];
        t.name   = r.values[2];
        t.kind   = r.values[3];
        out.append(t);
    }
    return out;
}

QVector<Client::ColumnInfo> Client::describeTable(const QString &schema, const QString &name,
                                                  QString *outError, const QString &catalog) {
    QVector<ColumnInfo> out;
    // The catalog, not DESCRIBE: the names are bound as values, so no table
    // name ever becomes SQL text (DuckDB 1.1's DESCRIBE also fails to parse
    // some properly quoted names).
    QString sql = QStringLiteral(
        "SELECT column_name, data_type, is_nullable FROM information_schema.columns "
        "WHERE table_name = $1");
    QStringList params{name};
    if (!schema.isEmpty()) {
        params << schema;
        sql += QStringLiteral(" AND table_schema = $%1").arg(params.size());
    }
    if (!catalog.isEmpty()) {
        params << catalog;
        sql += QStringLiteral(" AND table_catalog = $%1").arg(params.size());
    } else {
        sql += QStringLiteral(" AND table_catalog = current_database()");
    }
    sql += QStringLiteral(" ORDER BY ordinal_position");
    ResultSet rs = execOne(sql, params);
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

QVector<QVector<Client::ColumnInfo>> Client::describeTables(const QVector<TableInfo> &tables,
                                                            QString *outError) {
    QVector<QVector<ColumnInfo>> out(tables.size());
    QStringList catalogs;
    for (const TableInfo &t : tables)
        if (!catalogs.contains(t.catalog)) catalogs << t.catalog;
    if (catalogs.isEmpty()) return out;
    // The catalogs are bound as values, one placeholder each.
    QStringList placeholders;
    for (int i = 1; i <= catalogs.size(); ++i) placeholders << QStringLiteral("$%1").arg(i);
    const QString sql = QStringLiteral(
        "SELECT table_catalog, table_schema, table_name, column_name, data_type, is_nullable "
        "FROM information_schema.columns WHERE table_catalog IN (%1) "
        "ORDER BY 1, 2, 3, ordinal_position").arg(placeholders.join(QStringLiteral(", ")));
    const ResultSet rs = execOne(sql, catalogs);
    if (!rs.errorMessage.isEmpty()) {
        if (outError) *outError = rs.errorMessage;
        return out;
    }
    // Grouped by the three names as separate values: no joined string key
    // that two different tables could share.
    using Key = std::tuple<QString, QString, QString>;
    std::map<Key, int> index;
    for (int i = 0; i < tables.size(); ++i)
        index.emplace(Key(tables[i].catalog, tables[i].schema, tables[i].name), i);
    for (const Row &r : rs.rows) {
        if (r.values.size() < 6) continue;
        const auto it = index.find(Key(r.values[0], r.values[1], r.values[2]));
        if (it == index.end()) continue;
        ColumnInfo c;
        c.name     = r.values[3];
        c.dataType = r.values[4];
        c.nullable = r.values[5].compare(QStringLiteral("YES"), Qt::CaseInsensitive) == 0;
        out[it->second].append(c);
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
    for (const QString &sql : {QStringLiteral("INSTALL %1").arg(safe), QStringLiteral("LOAD %1").arg(safe)}) {
        const ResultSet rs = execOne(sql);
        if (!rs.errorMessage.isEmpty()) {
            if (outError) *outError = rs.errorMessage;
            return false;
        }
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
        ResultSet rs = execOne(s);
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
        .arg(SqlIdent::quote(name), reader, escapedPath);
}

bool Client::registerCsv(const QString &csvPath,
                         const QString &tableName,
                         QString *outError,
                         bool materialize) {
    const QString name = deriveTableName(csvPath, tableName);
    QString p = csvPath;
    p.replace(QChar('\''), QStringLiteral("''"));
    ResultSet rs = execOne(ingestSql(name, "read_csv_auto", p, materialize));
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
    ResultSet rs = execOne(ingestSql(name, "read_parquet", p, materialize));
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
    ResultSet rs = execOne(ingestSql(name, "read_json_auto", p, materialize));
    if (!rs.errorMessage.isEmpty()) {
        if (outError) *outError = rs.errorMessage;
        return false;
    }
    return true;
}

bool Client::disableExternalAccess(QString *outError) {
    // One-way engine lockdown: after this, DuckDB refuses every local-file /
    // network access (replacement scan, read_*/glob table functions, COPY,
    // ATTACH).
    ResultSet rs = execOne(QStringLiteral("SET enable_external_access=false"));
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

bool Client::open(const QString &, QString *outError, bool, bool) {
    if (outError) *outError = kStubError;
    return false;
}
bool Client::open(const QString &, QString *outError, bool, const Use &, bool) {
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
ResultSet Client::execSingle(const QString &, int) {
    ResultSet rs; rs.errorMessage = kStubError; return rs;
}
int Client::statementCount(const QString &, QString *parseError) {
    if (parseError) *parseError = kStubError;
    return -1;
}
ResultSet Client::execCapped(const QString &, int, bool) {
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
QVector<Client::ColumnInfo> Client::describeTable(const QString &, const QString &, QString *outError,
                                                  const QString &) {
    if (outError) *outError = kStubError;
    return {};
}
ResultSet Client::execOne(const QString &, const QStringList &, int) {
    ResultSet rs; rs.errorMessage = kStubError; return rs;
}
QVector<QVector<Client::ColumnInfo>> Client::describeTables(const QVector<TableInfo> &tables,
                                                            QString *outError) {
    if (outError) *outError = kStubError;
    return QVector<QVector<ColumnInfo>>(tables.size());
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
