// SPDX-License-Identifier: GPL-3.0-or-later
//
// v0.1.141: the MCP SQL reads (run_sql, run_query, list_tables,
// describe_table, and export_query_results' query) run off the GUI thread.
// Socket clients talk to the REAL MainWindow's bridge while a QTimer measures
// how long the event loop goes without turning. Also: a disconnect or the
// editor-side timeout interrupts the query and sends nothing; requests at once
// answer independently; closing the window mid-query neither hangs nor
// crashes, and a statement no engine can stop does not hold up the exit.
// Lite engines only: a temp CSV, :memory: SQLite and a temp .db file, under a
// temp HOME.

#include "mainwindow.h"
#include "config.h"
#include "dbconnections.h"
#include "mcp_bridge.h"
#include "mcp_sql_jobs.h"

#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QFrame>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLocalSocket>
#include <QPushButton>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QThread>
#include <QTimer>

#include <cstdio>
#include <cstdlib>
#include <functional>

static int g_pass = 0, g_fail = 0;
#define EXPECT(label, cond)                                                                        \
    do {                                                                                           \
        if (cond) {                                                                                \
            ++g_pass;                                                                              \
            std::printf("  [PASS] %s\n", qPrintable(QString(label)));                              \
        } else {                                                                                   \
            ++g_fail;                                                                              \
            std::printf("  [FAIL] %s\n", qPrintable(QString(label)));                              \
        }                                                                                          \
        std::fflush(stdout);                                                                       \
    } while (0)

namespace {
MainWindow *g_mw = nullptr;
int g_id = 1000;

void pump(int ms) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        QApplication::processEvents(QEventLoop::AllEvents, 10);
        QThread::msleep(2);
    }
}

QJsonObject readObj(QLocalSocket *s, int timeoutMs = 20000) {
    QElapsedTimer t;
    t.start();
    while (!s->canReadLine() && t.elapsed() < timeoutMs)
        pump(2);
    if (!s->canReadLine())
        return QJsonObject{{"timeout", true}};
    return QJsonDocument::fromJson(s->readLine().trimmed()).object();
}

int send(QLocalSocket *s, const QString &verb, const QJsonObject &args) {
    const int id = ++g_id;
    s->write(QJsonDocument(QJsonObject{{"id", id}, {"verb", verb}, {"args", args}})
                 .toJson(QJsonDocument::Compact) +
             '\n');
    s->flush();
    return id;
}

QJsonObject call(QLocalSocket *s, const QString &verb, const QJsonObject &args = {}) {
    send(s, verb, args);
    return readObj(s);
}

bool waitUntil(const std::function<bool()> &cond, int timeoutMs) {
    QElapsedTimer t;
    t.start();
    while (!cond() && t.elapsed() < timeoutMs)
        pump(5);
    return cond();
}

bool ok(const QJsonObject &r) {
    return r.value(QLatin1String("ok")).toBool();
}
int idOf(const QJsonObject &r) {
    return r.value(QLatin1String("id")).toInt(-1);
}
QString errOf(const QJsonObject &r) {
    return r.value(QLatin1String("error")).toString();
}
QJsonObject res(const QJsonObject &r) {
    return r.value(QLatin1String("result")).toObject();
}
QString cell(const QJsonObject &r, int row = 0, int col = 0) {
    return res(r).value("rows").toArray().at(row).toArray().at(col).toString();
}

QLocalSocket *connectClient() {
    auto *s = new QLocalSocket;
    s->connectToServer(McpBridge::defaultServerName());
    QElapsedTimer t;
    t.start();
    while (s->state() != QLocalSocket::ConnectedState && t.elapsed() < 5000)
        pump(5);
    readObj(s, 5000); // greeting
    return s;
}

QFrame *liveCard(int timeoutMs = 5000) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < timeoutMs) {
        for (QFrame *c : g_mw->findChildren<QFrame *>(QStringLiteral("mcpApprovalCard")))
            if (c->isVisible())
                return c;
        pump(10);
    }
    return nullptr;
}

QJsonObject callCard(QLocalSocket *s, const QString &verb, const QJsonObject &args) {
    send(s, verb, args);
    QFrame *card = liveCard();
    if (!card)
        return QJsonObject{{"no_card", true}, {"early", readObj(s, 300)}};
    card->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"))->click();
    return readObj(s, 70000);
}

// How long the GUI event loop went without turning while a request ran.
struct LoopWatch {
    QTimer timer;
    QElapsedTimer clock;
    qint64 last = 0;
    qint64 maxGap = 0;
    int ticks = 0;
    LoopWatch() {
        timer.setInterval(5);
        QObject::connect(&timer, &QTimer::timeout, [this]() {
            const qint64 now = clock.elapsed();
            maxGap = qMax(maxGap, now - last);
            last = now;
            ++ticks;
        });
    }
    void start() {
        clock.start();
        last = 0;
        maxGap = 0;
        ticks = 0;
        timer.start();
    }
    qint64 stop() {
        timer.stop();
        maxGap = qMax(maxGap, clock.elapsed() - last);
        return clock.elapsed();
    }
};

// Sends one request and waits for its reply while the loop is watched.
QJsonObject watchedCall(QLocalSocket *s, const QString &verb, const QJsonObject &args, LoopWatch &w,
                        qint64 *totalMs) {
    w.start();
    const QJsonObject r = call(s, verb, args);
    *totalMs = w.stop();
    return r;
}

// A recursive CTE that counts to n: read-only, one statement, CPU-bound in
// SQLite. n is chosen from a measured rate so the query runs ~targetMs.
const char kForever[] = "WITH RECURSIVE c(x) AS (SELECT 1 UNION ALL SELECT x + 1 FROM c) "
                        "SELECT count(*) FROM c";
QString countTo(qint64 n) {
    return QStringLiteral("WITH RECURSIVE c(x) AS (SELECT 1 UNION ALL SELECT x + 1 FROM c "
                          "WHERE x < %1) SELECT count(*) FROM c")
        .arg(n);
}
qint64 rowsFor(int targetMs) {
    QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("calib"));
    db.setDatabaseName(QStringLiteral(":memory:"));
    db.open();
    qint64 rate = 0;
    {
        QSqlQuery q(db);
        QElapsedTimer t;
        t.start();
        q.exec(countTo(300000));
        q.next();
        rate = 300000 * 1000 / qMax<qint64>(1, t.elapsed());
    }
    db.close();
    db = QSqlDatabase();
    QSqlDatabase::removeDatabase(QStringLiteral("calib"));
    return qBound<qint64>(200000, rate * targetMs / 1000, 2000000000);
}

// Whether a started statement on Qt's SQLite driver can be interrupted here.
// DbConnections::bindSqliteInterrupt reaches sqlite3_interrupt only where the
// driver's SQLite exports it (a system libsqlite3, as on Linux). The plugins
// of Qt's own Windows build and of Homebrew's qt@5 carry their own copy of
// SQLite, which does not export it (on macOS the lookup then reaches the
// system's copy, which is not the driver's, and refuses it): there a started
// statement runs to its end.
bool sqliteInterruptible() {
    bool bound = false;
    {
        QSqlDatabase db =
            QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("probe"));
        db.setDatabaseName(QStringLiteral(":memory:"));
        DbConnections::QueryInterruptToken token;
        if (db.open() && DbConnections::bindSqliteInterrupt(QStringLiteral("probe"), &token)) {
            bound = true;
            token.unbind();
        }
        db.close();
    }
    QSqlDatabase::removeDatabase(QStringLiteral("probe"));
    return bound;
}

bool writeCsv(const QString &path, qint64 bytes, qint64 *rowsOut) {
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate))
        return false;
    f.write("id,name,amount,day\n");
    qint64 rows = 0;
    QByteArray chunk;
    while (f.size() < bytes) {
        chunk.clear();
        for (int i = 0; i < 4096; ++i, ++rows)
            chunk += QByteArray::number(rows) + ",name" + QByteArray::number(rows % 997) + "," +
                     QByteArray::number(rows % 1000) + ".25,2024-01-" +
                     QByteArray::number(10 + rows % 18) + "\n";
        f.write(chunk);
    }
    *rowsOut = rows;
    return true;
}
} // namespace

int main(int argc, char *argv[]) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    QTemporaryDir home;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", (home.path() + "/.config").toUtf8());
    qputenv("XDG_DATA_HOME", (home.path() + "/.local/share").toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", home.path().toUtf8());
    qputenv("USERPROFILE", home.path().toUtf8());
#endif
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QStandardPaths::setTestModeEnabled(true);
    QApplication app(argc, argv);
    std::printf("=== test_mcp_sql_async ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [SKIP] QSQLITE driver not available\n");
        return 0;
    }

    QDir().mkpath(Config::appConfigDir());
    {
        QFile cfg(Config::appConfigDir() + "/config.json");
        cfg.open(QIODevice::WriteOnly | QIODevice::Truncate);
        cfg.write("{\"showWelcomeOnStartup\": false, \"autoSaveIntervalSec\": 300}\n");
    }
    QTemporaryDir work;
    const QString ws = QFileInfo(work.path()).canonicalFilePath() + "/ws";
    QDir().mkpath(ws);

    // Fixtures, all before the window exists: a 20 MB CSV in the workspace
    // and a saved SQLite connection with a small table.
    qint64 csvRows = 0;
    const QString csv = ws + "/big.csv";
    EXPECT("fixture: a 20 MB CSV",
           writeCsv(csv, 20 * 1024 * 1024, &csvRows) && QFileInfo(csv).size() >= 20 * 1024 * 1024);
    const QString dbFile = work.path() + "/scratch.db";
    {
        QSqlDatabase db =
            QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("fx"));
        db.setDatabaseName(dbFile);
        db.open();
        QSqlQuery q(db);
        q.exec(QStringLiteral("CREATE TABLE t (id INTEGER PRIMARY KEY, name TEXT)"));
        q.exec(QStringLiteral("INSERT INTO t VALUES (1, 'one'), (2, 'two'), (3, 'three')"));
        db.close();
    }
    QSqlDatabase::removeDatabase(QStringLiteral("fx"));
    DbConnections::Record rec;
    rec.name = QStringLiteral("scratch");
    rec.driver = QStringLiteral("QSQLITE");
    rec.database = dbFile;
    EXPECT("fixture: a saved SQLite connection", DbConnections::saveAll({rec}));

    const qint64 slowN = rowsFor(1500);
    std::printf("  calibrated: counting to %lld takes ~1.5 s here\n",
                static_cast<long long>(slowN));
    // S3, S4 and S8 stop a running query. Where the driver cannot interrupt a
    // started statement, they stop a finite one and check what the user gets
    // instead: no reply for it, the bridge answering, the worker ending with
    // the statement (CHANGELOG, Known limits).
    const bool canInterrupt = sqliteInterruptible();
    if (!canInterrupt)
        std::printf("  [SKIP] S3/S4/S8 interrupting a started statement: this Qt's SQLite driver "
                    "does not export sqlite3_interrupt; they check the fallback instead\n");
#ifdef Q_OS_LINUX
    {
        // A driver on the system libsqlite3 (the distributions' Qt, which the
        // Linux builds use) can: a broken lookup must not pass as the fallback.
        QFile maps(QStringLiteral("/proc/self/maps"));
        const bool systemSqlite =
            maps.open(QIODevice::ReadOnly) && maps.readAll().contains("/libsqlite3.so");
        EXPECT("a driver on the system libsqlite3 can interrupt a statement",
               !systemSqlite || canInterrupt);
    }
#endif
    const QString stopSql = canInterrupt ? QString::fromLatin1(kForever) : countTo(slowN);
    const int stopWaitMs = canInterrupt ? 3000 : 20000;

    g_mw = new MainWindow();
    g_mw->resize(1000, 700);
    g_mw->show();
    g_mw->runStartupNow();
    pump(100);

    QLocalSocket *s = connectClient();
    EXPECT("connected to the window's MCP bridge", s->state() == QLocalSocket::ConnectedState);
    if (s->state() != QLocalSocket::ConnectedState)
        return 1;
    QJsonObject r = callCard(s, "set_workspace_folder", {{"path", ws}});
    EXPECT("workspace folder set", ok(r));
    pump(300);

    // ── S1: the event loop turns while a slow query runs ──
    LoopWatch w;
    qint64 total = 0;
    r = watchedCall(s, "run_sql", {{"sql", countTo(slowN)}}, w, &total);
    std::printf("  run_sql slow query: %lld ms, loop ticks %d, longest stall %lld ms\n",
                static_cast<long long>(total), w.ticks, static_cast<long long>(w.maxGap));
    EXPECT("S1 run_sql answers the slow query correctly",
           ok(r) && cell(r) == QString::number(slowN));
    EXPECT(QStringLiteral("S1 vacuity: the query ran long enough to matter (%1 ms)").arg(total),
           total >= 500);
    EXPECT(QStringLiteral(
               "S1 the GUI loop kept turning during run_sql (%1 ticks, longest stall %2 ms)")
               .arg(w.ticks)
               .arg(w.maxGap),
           w.ticks >= 40 && w.maxGap < 250);
    const bool blocking = w.maxGap >= total / 2;

    r = watchedCall(s, "run_query", {{"connection_name", "scratch"}, {"sql", countTo(slowN)}}, w,
                    &total);
    EXPECT(QStringLiteral(
               "S1 run_query on a saved connection: correct, loop turned (%1 ms, stall %2 ms)")
               .arg(total)
               .arg(w.maxGap),
           ok(r) && cell(r) == QString::number(slowN) && w.ticks >= 40 && w.maxGap < 250);

    // ── S2: a 20 MB CSV through run_sql (load + query) ──
    r = watchedCall(s, "run_sql",
                    {{"sql", "SELECT count(*), sum(amount) FROM data"}, {"csv_path", csv}}, w,
                    &total);
    std::printf("  run_sql on a %lld-byte CSV: %lld ms in all, longest GUI stall %lld ms\n",
                static_cast<long long>(QFileInfo(csv).size()), static_cast<long long>(total),
                static_cast<long long>(w.maxGap));
    EXPECT(QStringLiteral("S2 the 20 MB CSV answers (rows loaded %1, truncated %2)")
               .arg(cell(r))
               .arg(res(r).value("truncated").toBool()),
           ok(r) && cell(r).toLongLong() == qMin<qint64>(csvRows, 250000));
    EXPECT(QStringLiteral("S2 the GUI loop kept turning during the CSV load (stall %1 ms of %2 ms)")
               .arg(w.maxGap)
               .arg(total),
           w.maxGap < 100 && w.maxGap < total / 2);

    if (blocking) {
        std::printf("  the SQL verbs block the GUI thread: the remaining sections would wedge "
                    "the loop, stopping here\n");
        delete s;
        delete g_mw;
        std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
        return 1;
    }
    // A worker an interrupt did not reach would outlive the test's statics.
    auto bailIfStuck = [&](const char *where) {
        if (waitUntil([] { return McpSqlJobs::activeCount() == 0; }, 5000))
            return;
        std::printf("  %s: a query is still running; ending here\n", where);
        std::printf("\n%d passed, %d failed\n", g_pass, g_fail + 1);
        std::fflush(stdout);
        std::_Exit(1);
    };
    auto running = [] { return McpSqlJobs::activeCount() == 1; };

    // ── S3: the client disconnects mid-query: the query stops ──
    {
        QLocalSocket *c = connectClient();
        send(c, "run_sql", {{"sql", stopSql}});
        const bool started = waitUntil(running, 3000);
        pump(300); // the statement is stepping now
        EXPECT("S3 vacuity: a long query runs on a worker", started && running());
        QElapsedTimer t;
        t.start();
        c->abort();
        delete c;
        const bool stopped =
            waitUntil([] { return McpSqlJobs::activeCount() == 0; }, stopWaitMs);
        const qint64 ms = t.elapsed();
        if (canInterrupt)
            EXPECT(QStringLiteral("S3 the disconnect interrupted the endless query (%1 ms)").arg(ms),
                   stopped && ms < 2000);
        else
            EXPECT(QStringLiteral("S3 after the disconnect the statement ran to its end and its "
                                  "worker is free (%1 ms)")
                       .arg(ms),
                   stopped);
        bailIfStuck("S3");
        r = call(s, "app_info");
        EXPECT("S3 the bridge goes on answering", ok(r));
    }

    // ── S4: the editor-side timeout: the query stops, nothing is sent ──
    {
        auto *bridge = g_mw->findChild<McpBridge *>();
        EXPECT("S4 fixture: the window's bridge", bridge != nullptr);
        if (bridge)
            bridge->setSqlTimeoutMs(400);
        const int id = send(s, "run_sql", {{"sql", stopSql}});
        const bool started = waitUntil(running, 3000);
        const bool stopped =
            waitUntil([] { return McpSqlJobs::activeCount() == 0; }, stopWaitMs);
        pump(300);
        EXPECT(canInterrupt ? "S4 the timeout interrupted the endless query"
                            : "S4 after the timeout the statement ran to its end, its worker free",
               started && stopped);
        EXPECT("S4 ...and sent nothing for it", !s->canReadLine());
        bailIfStuck("S4");
        const int next = send(s, "app_info", {});
        r = readObj(s);
        EXPECT(QStringLiteral("S4 the next reply on that connection is its own (id %1, not %2)")
                   .arg(idOf(r))
                   .arg(id),
               ok(r) && idOf(r) == next);
        if (bridge)
            bridge->setSqlTimeoutMs(60000);
    }

    // ── S5: requests at once answer independently ──
    {
        QLocalSocket *b = connectClient();
        const int idA = send(s, "run_sql", {{"sql", countTo(slowN)}});
        const int idB =
            send(b, "run_query",
                 {{"connection_name", "scratch"}, {"sql", "SELECT name FROM t WHERE id = 2"}});
        const QJsonObject rb = readObj(b, 10000);
        const bool aStillRunning = !s->canReadLine();
        const QJsonObject ra = readObj(s, 20000);
        EXPECT("S5 a quick request on another client answers while a slow one runs",
               ok(rb) && idOf(rb) == idB && cell(rb) == "two" && aStillRunning);
        EXPECT("S5 the slow one then answers with its own result",
               ok(ra) && idOf(ra) == idA && cell(ra) == QString::number(slowN));

        // One client, two requests in a row: each reply carries its own id.
        const int idSlow = send(s, "run_sql", {{"sql", countTo(slowN / 2)}});
        const int idQuick = send(s, "run_sql", {{"sql", "SELECT 6 * 7"}});
        const QJsonObject first = readObj(s, 10000);
        const QJsonObject second = readObj(s, 20000);
        EXPECT("S5 one client: the quick reply first, then the slow one, ids matched",
               idOf(first) == idQuick && cell(first) == "42" && idOf(second) == idSlow &&
                   cell(second) == QString::number(slowN / 2));

        // The same CSV and the same saved connection from two clients at once.
        const int c1 =
            send(s, "run_sql",
                 {{"sql", "SELECT count(*) FROM data WHERE amount < 100"}, {"csv_path", csv}});
        const int c2 = send(b, "run_sql", {{"sql", "SELECT max(id) FROM data"}, {"csv_path", csv}});
        const int q1 =
            send(s, "run_query", {{"connection_name", "scratch"}, {"sql", countTo(slowN / 4)}});
        const int q2 = send(b, "run_query",
                            {{"connection_name", "scratch"}, {"sql", "SELECT count(*) FROM t"}});
        QHash<int, QJsonObject> got;
        QElapsedTimer t;
        t.start();
        while (got.size() < 4 && t.elapsed() < 30000) {
            pump(5);
            for (QLocalSocket *x : {s, b})
                while (x->canReadLine()) {
                    const QJsonObject o = QJsonDocument::fromJson(x->readLine().trimmed()).object();
                    got.insert(idOf(o), o);
                }
        }
        EXPECT(QStringLiteral("S5 four requests at once, two per source: all answered (%1)")
                   .arg(got.size()),
               got.size() == 4);
        EXPECT("S5 ...each with its own result",
               cell(got.value(c1)) == "25000" && cell(got.value(c2)) == "249999" &&
                   cell(got.value(q1)) == QString::number(slowN / 4) && cell(got.value(q2)) == "3");
        delete b;
    }

    // ── S6: the other SQL verbs through the same path ──
    {
        r = call(s, "list_tables", {{"connection_name", "scratch"}});
        EXPECT("S6 list_tables", ok(r) && res(r).value("tables").toArray() == QJsonArray{"t"});
        r = call(s, "describe_table", {{"connection_name", "scratch"}, {"table", "t"}});
        EXPECT("S6 describe_table", ok(r) &&
                                        res(r).value("primary_key").toArray() == QJsonArray{"id"} &&
                                        res(r).value("columns").toArray().size() == 2);
        r = call(s, "list_tables", {{"connection_name", "nope"}});
        EXPECT("S6 an unknown connection: the same refusal text",
               !ok(r) && errOf(r) == "no connection named: nope");
        r = call(s, "run_query", {{"connection_name", "scratch"}, {"sql", "DELETE FROM t"}});
        EXPECT("S6 a write is refused by the gate, nothing runs",
               !ok(r) && errOf(r).startsWith("query rejected: "));
        r = call(s, "run_sql", {{"sql", "SELECT 1"}, {"csv_path", work.path() + "/outside.csv"}});
        EXPECT("S6 a csv_path outside the workspace: the same refusal text",
               !ok(r) && errOf(r) == "csv_path is not an allowed file");
        const QString out = work.path() + "/export.csv";
        r = callCard(s, "export_query_results",
                     {{"connection_name", "scratch"},
                      {"sql", "SELECT id, name FROM t ORDER BY id"},
                      {"path", out},
                      {"format", "csv"}});
        QFile f(out);
        const QByteArray bytes = f.open(QIODevice::ReadOnly) ? f.readAll() : QByteArray();
        EXPECT("S6 export_query_results after Approve writes the rows",
               ok(r) && res(r).value("rows").toInt() == 3 && bytes.contains("2,two"));
    }

    // ── S7: a statement no engine can interrupt does not hold up the exit ──
    {
        QObject ctx;
        bool answered = false;
        QString answer;
        McpSqlJobs::start(
            &ctx, QStringLiteral("run_query"),
            [](DbConnections::QueryInterruptToken *, QString *) {
                QThread::msleep(1500); // a driver call that ignores the interrupt
                return QJsonObject();
            },
            [&](const QJsonObject &, const QString &e) {
                answered = true;
                answer = e;
            });
        const bool started = waitUntil(running, 3000);
        QElapsedTimer t;
        t.start();
        const bool drained = McpSqlJobs::shutdown(&ctx, 300);
        const qint64 ms = t.elapsed();
        EXPECT(QStringLiteral("S7 the bounded wait gives up after %1 ms and says so").arg(ms),
               started && !drained && ms < 1000 && McpSqlJobs::leftRunning());
        EXPECT(QStringLiteral("S7 the request is answered as cancelled (\"%1\")").arg(answer),
               answered && answer == "run_query cancelled: Notepatra is closing");
        EXPECT("S7 the pool empties when the statement ends",
               waitUntil([] { return !McpSqlJobs::leftRunning(); }, 5000));
    }

    // ── S8: closing the window mid-query ──
    {
        QLocalSocket *c = connectClient();
        const int id = send(c, "run_sql", {{"sql", stopSql}});
        const bool started = waitUntil(running, 3000);
        pump(200);
        QElapsedTimer t;
        t.start();
        delete g_mw;
        g_mw = nullptr;
        const qint64 ms = t.elapsed();
        EXPECT(
            QStringLiteral("S8 the window closed in %1 ms with a long query running").arg(ms),
            started && ms < 3000);
        EXPECT(canInterrupt ? "S8 the query was interrupted, nothing is left running"
                            : "S8 the statement ran to its end, nothing is left running",
               waitUntil([] { return McpSqlJobs::activeCount() == 0; },
                         canInterrupt ? 2000 : stopWaitMs) &&
                   !McpSqlJobs::leftRunning());
        const QJsonObject rc = readObj(c, 2000);
        EXPECT(QStringLiteral("S8 the client is told it was cancelled (\"%1\")").arg(errOf(rc)),
               idOf(rc) == id && errOf(rc) == "run_sql cancelled: Notepatra is closing");
        delete c;
        bailIfStuck("S8");
    }

    delete s;
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
