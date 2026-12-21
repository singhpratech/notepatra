#include "src/duckdb_client.h"

#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QMutex>
#include <QTemporaryDir>
#include <QTemporaryFile>
#include <QString>
#include <QThread>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#ifdef Q_OS_UNIX
#include <unistd.h>
#endif

// A failure ends the process at once: threads a section started may still
// use its locals, so nothing is destroyed on the way out.
#define EXPECT(cond) \
    do { if (!(cond)) { \
        std::fprintf(stderr, "FAIL: %s line %d: %s\n", __FILE__, __LINE__, #cond); \
        std::fflush(nullptr); \
        std::_Exit(1); \
    } } while (0)

// Polls `cond` until it holds or `ms` pass (a watchdog for the waits below).
template <typename F>
static bool waitFor(F cond, int ms = 10000) {
    QElapsedTimer t;
    t.start();
    while (!cond()) {
        if (t.elapsed() > ms) return false;
        QThread::msleep(5);
    }
    return true;
}

int main() {
    if (!DuckDb::Client::available()) {
        std::printf("test_duckdb: SKIP — built without DuckDB support\n");
        return 0;
    }
    // "~" paths below must never reach the real home folder.
    QTemporaryDir isolatedHome;
    EXPECT(isolatedHome.isValid());
    qputenv("HOME", isolatedHome.path().toUtf8());
    qputenv("USERPROFILE", isolatedHome.path().toUtf8());

    // ── In-memory open + simple query ───────────────────────────────────
    {
        DuckDb::Client c;
        QString err;
        EXPECT(c.open(":memory:", &err));
        EXPECT(c.isOpen());

        DuckDb::ResultSet rs = c.exec("SELECT 1 AS a, 'hello' AS b");
        EXPECT(rs.errorMessage.isEmpty());
        EXPECT(rs.columns.size() == 2);
        EXPECT(rs.columns[0] == "a");
        EXPECT(rs.columns[1] == "b");
        EXPECT(rs.rows.size() == 1);
        EXPECT(rs.rows[0].values[0] == "1");
        EXPECT(rs.rows[0].values[1] == "hello");
    }

    // ── CSV register + select ───────────────────────────────────────────
    {
        QTemporaryFile csv;
        EXPECT(csv.open());
        const char *csvBody =
            "name,age,email\n"
            "alice,30,alice@example.com\n"
            "bob,25,bob@example.com\n"
            "carol,40,carol@example.com\n";
        csv.write(csvBody);
        csv.close();

        DuckDb::Client c;
        EXPECT(c.open(":memory:"));
        QString err;
        EXPECT(c.registerCsv(csv.fileName(), "people", &err));
        DuckDb::ResultSet rs = c.exec("SELECT name FROM people ORDER BY age DESC");
        EXPECT(rs.errorMessage.isEmpty());
        EXPECT(rs.rows.size() == 3);
        EXPECT(rs.rows[0].values[0] == "carol");
        EXPECT(rs.rows[1].values[0] == "alice");
        EXPECT(rs.rows[2].values[0] == "bob");
    }

    // ── Schema introspection ────────────────────────────────────────────
    {
        DuckDb::Client c;
        EXPECT(c.open(":memory:"));
        c.exec("CREATE TABLE customers (id INTEGER PRIMARY KEY, name VARCHAR, signed_up TIMESTAMP)");
        c.exec("CREATE TABLE orders (id INTEGER, customer_id INTEGER, total DECIMAL(10,2))");

        QString err;
        auto tables = c.listTables(&err);
        EXPECT(err.isEmpty());
        bool sawCustomers = false, sawOrders = false;
        for (const auto &t : tables) {
            if (t.name == "customers") sawCustomers = true;
            if (t.name == "orders")    sawOrders    = true;
        }
        EXPECT(sawCustomers);
        EXPECT(sawOrders);

        auto cols = c.describeTable("main", "customers", &err);
        EXPECT(err.isEmpty());
        EXPECT(cols.size() == 3);
        EXPECT(cols[0].name == "id");
        EXPECT(cols[1].name == "name");
        EXPECT(cols[2].name == "signed_up");
        EXPECT(cols[0].dataType == "INTEGER");
        EXPECT(!cols[0].nullable && cols[1].nullable);

        // An empty catalog means the default one, not any: a table of the
        // same name in another attached database is not mixed in.
        EXPECT(c.exec("ATTACH ':memory:' AS other").errorMessage.isEmpty());
        EXPECT(c.exec("CREATE TABLE other.main.customers (z INTEGER)").errorMessage.isEmpty());
        cols = c.describeTable("main", "customers", &err);
        EXPECT(err.isEmpty() && cols.size() == 3 && cols[0].name == "id");
        cols = c.describeTable("main", "customers", &err, "other");
        EXPECT(err.isEmpty() && cols.size() == 1 && cols[0].name == "z");

        // Every table's columns in one statement, matched back by catalog,
        // schema and name, parallel to the list it was given.
        tables = c.listTables(&err);
        EXPECT(err.isEmpty() && tables.size() == 3);
        const quint64 before = DuckDb::Client::statementsRun();
        const auto all = c.describeTables(tables, &err);
        EXPECT(DuckDb::Client::statementsRun() - before == 1);
        EXPECT(err.isEmpty() && all.size() == tables.size());
        for (int i = 0; i < tables.size(); ++i) {
            const auto &t = tables[i];
            std::printf("test_duckdb: %s.%s.%s: %d columns\n", qPrintable(t.catalog), qPrintable(t.schema),
                        qPrintable(t.name), int(all[i].size()));
            if (t.catalog == "other") EXPECT(t.name == "customers" && all[i].size() == 1 && all[i][0].name == "z");
            else if (t.name == "customers")
                EXPECT(all[i].size() == 3 && all[i][2].name == "signed_up" && !all[i][0].nullable);
            else EXPECT(t.name == "orders" && all[i].size() == 3 && all[i][2].dataType == "DECIMAL(10,2)");
        }
        EXPECT(c.describeTables({}, &err).isEmpty() && err.isEmpty());
    }

    // ── The app's own statements run one statement at a time ────────────
    {
        DuckDb::Client c;
        EXPECT(c.open(":memory:"));
        // A second statement is refused, and nothing of the text runs.
        const DuckDb::ResultSet two =
            c.execOne(QStringLiteral("SELECT 1; CREATE TABLE second_one(i INTEGER)"));
        std::printf("test_duckdb: two statements through execOne: '%s'\n", qPrintable(two.errorMessage));
        EXPECT(!two.errorMessage.isEmpty());
        EXPECT(two.rows.isEmpty());
        const DuckDb::ResultSet after = c.exec(
            QStringLiteral("SELECT count(*) FROM information_schema.tables WHERE table_name = 'second_one'"));
        EXPECT(after.errorMessage.isEmpty() && after.rows.size() == 1 && after.rows[0].values[0] == "0");
        // One statement (a trailing ';' is still one) runs, values bound.
        const DuckDb::ResultSet one = c.execOne(QStringLiteral("SELECT $1 || '!';"), {QStringLiteral("a'; b")});
        EXPECT(one.errorMessage.isEmpty() && one.rows.size() == 1 && one.rows[0].values[0] == "a'; b!");
        EXPECT(!c.execOne(QString()).errorMessage.isEmpty());

        // A table and a column whose names hold quotes, semicolons and
        // comment markers: listed and described by their own names, and
        // nothing they spell runs.
        const QString oddName = QStringLiteral("x\"; CREATE TABLE ran(i INTEGER); --'[`]");
        const QString oddCol = QStringLiteral("c\"ol; DROP TABLE t --");
        QString create = QStringLiteral("CREATE TABLE \"%1\"(\"%2\" INTEGER, v VARCHAR)");
        create = create.arg(QString(oddName).replace("\"", "\"\""), QString(oddCol).replace("\"", "\"\""));
        EXPECT(c.exec(create).errorMessage.isEmpty());
        QString err;
        bool listed = false;
        for (const auto &t : c.listTables(&err)) {
            if (t.name != oddName) continue;
            listed = true;
            EXPECT(t.schema == "main");
            const auto cols = c.describeTable(t.schema, t.name, &err, t.catalog);
            EXPECT(err.isEmpty());
            EXPECT(cols.size() == 2 && cols[0].name == oddCol && cols[1].name == "v");
        }
        EXPECT(err.isEmpty() && listed);
        const DuckDb::ResultSet ran = c.exec(
            QStringLiteral("SELECT count(*) FROM information_schema.tables WHERE table_name = 'ran'"));
        EXPECT(ran.errorMessage.isEmpty() && ran.rows.size() == 1 && ran.rows[0].values[0] == "0");
    }

    // ── Streaming row-by-row ────────────────────────────────────────────
    {
        DuckDb::Client c;
        EXPECT(c.open(":memory:"));
        c.exec("CREATE TABLE numbers AS SELECT * FROM generate_series(1, 100) AS s(n)");

        int rowsSeen = 0;
        QString err;
        auto cols = c.execStreaming("SELECT n FROM numbers ORDER BY n",
            [&rowsSeen](const QStringList &, const QStringList &values) {
                if (values.size() != 1) return false;
                bool ok = false;
                int n = values[0].toInt(&ok);
                if (!ok || n != rowsSeen + 1) return false;
                ++rowsSeen;
                return true;  // keep going
            }, &err);
        EXPECT(err.isEmpty());
        EXPECT(cols.size() == 1);
        EXPECT(rowsSeen == 100);
    }

    // ── Streaming with early-exit ──────────────────────────────────────
    {
        DuckDb::Client c;
        EXPECT(c.open(":memory:"));
        int rowsSeen = 0;
        c.execStreaming("SELECT n FROM generate_series(1, 1000) AS s(n)",
            [&rowsSeen](const QStringList &, const QStringList &) {
                ++rowsSeen;
                return rowsSeen < 5;  // stop after 5 rows
            });
        EXPECT(rowsSeen == 5);
    }

    // ── Query error path — ensure errorMessage is populated, not crashed
    {
        DuckDb::Client c;
        EXPECT(c.open(":memory:"));
        DuckDb::ResultSet rs = c.exec("SELECT * FROM table_that_doesnt_exist");
        EXPECT(!rs.errorMessage.isEmpty());
    }

    // ── Open / close / re-open cycle (RAII, no leak) ────────────────────
    {
        DuckDb::Client c;
        for (int i = 0; i < 5; ++i) {
            EXPECT(c.open(":memory:"));
            EXPECT(c.isOpen());
            c.close();
            EXPECT(!c.isOpen());
        }
    }

    // ── One writer per database file in this process ─────────────────────
    // Two read-write instances of one file in a process overwrite each
    // other's checkpoints, and a read-only instance open next to a writer
    // reads pages the writer has since rewritten. So a file is open either
    // read-write once, or read-only any number of times; in-memory
    // databases are exempt.
    {
        QTemporaryDir dir;
        EXPECT(dir.isValid());
        const QString path = dir.path() + "/gate.duckdb";
        using Use = DuckDb::Client::Use;
        using Failure = DuckDb::Client::OpenFailure;
        {
            DuckDb::Client w;
            EXPECT(w.open(path, nullptr, false, Use{QStringLiteral("the SQL notebook"), {}}));
            EXPECT(w.exec("CREATE TABLE t(v INTEGER); INSERT INTO t VALUES (1)").errorMessage.isEmpty());
            // A second writer that cannot wait is refused, with who holds it.
            DuckDb::Client w2;
            QString err;
            EXPECT(!w2.open(path, &err));
            EXPECT(w2.lastOpenFailure() == Failure::InUse);
            EXPECT(err.contains("in use by the SQL notebook"));
            // So is a reader.
            DuckDb::Client r;
            EXPECT(!r.open(path, &err, true));
            EXPECT(r.lastOpenFailure() == Failure::InUse);
#ifndef Q_OS_WIN
            // The same file under another name (a symbolic link) is the same file.
            EXPECT(QFile::link(path, dir.path() + "/link.duckdb"));
            DuckDb::Client viaLink;
            EXPECT(!viaLink.open(dir.path() + "/link.duckdb", &err));
            EXPECT(viaLink.lastOpenFailure() == Failure::InUse);
#endif
            // In-memory databases are exempt.
            DuckDb::Client m1, m2;
            EXPECT(m1.open(":memory:") && m2.open(":memory:"));
        }
        {
            // Readers share the file; a writer then waits for them.
            DuckDb::Client r1, r2, w;
            QString err;
            EXPECT(r1.open(path, &err, true));
            EXPECT(r2.open(path, &err, true));
            EXPECT(r1.exec("SELECT v FROM t").rows.size() == 1);
            EXPECT(!w.open(path, &err));
            EXPECT(w.lastOpenFailure() == Failure::InUse);
        }
        {
            // A writer that may wait gets the file when it is released.
            auto holder = new DuckDb::Client;
            EXPECT(holder->open(path));
            DuckDb::Client waiter;
            std::atomic<bool> opened{false};
            QElapsedTimer t;
            t.start();
            QThread *th = QThread::create([&]() {
                opened = waiter.open(path, nullptr, false, Use{QStringLiteral("a change"), []() { return false; }});
            });
            th->start();
            QThread::msleep(300);
            EXPECT(!opened.load());  // still waiting
            delete holder;           // closes and releases the file
            EXPECT(th->wait(10000));
            delete th;
            EXPECT(opened.load() && t.elapsed() >= 250);
            EXPECT(waiter.exec("INSERT INTO t VALUES (2)").errorMessage.isEmpty());
        }
        {
            // A wait can be cancelled: nothing is opened.
            DuckDb::Client holder;
            EXPECT(holder.open(path));
            DuckDb::Client waiter;
            std::atomic<bool> stop{false};
            Failure failure = Failure::None;
            QString err;
            QThread *th = QThread::create([&]() {
                waiter.open(path, &err, false, Use{QString(), [&stop]() { return stop.load(); }});
                failure = waiter.lastOpenFailure();
            });
            th->start();
            QThread::msleep(150);
            stop = true;
            EXPECT(th->wait(10000));
            delete th;
            EXPECT(failure == Failure::Cancelled && !waiter.isOpen());
            EXPECT(err.contains("nothing was run"));
        }
        {
            // Both changes landed.
            DuckDb::Client c;
            EXPECT(c.open(path, nullptr, true));
            DuckDb::ResultSet rs = c.exec("SELECT count(*) FROM t");
            EXPECT(rs.rows.size() == 1 && rs.rows[0].values[0] == "2");
        }
    }

    // ── One file, any name: ~, hard links, a link to a file not created yet ──
    {
        QTemporaryDir dir;
        EXPECT(dir.isValid());
        using Failure = DuckDb::Client::OpenFailure;
        // "~" is expanded as DuckDB expands it, and DuckDB opens what the
        // gate keyed.
        // DuckDB reads HOME, or USERPROFILE on Windows: set both.
        const QByteArray oldHome = qgetenv("HOME");
        const QByteArray oldProfile = qgetenv("USERPROFILE");
        qputenv("HOME", dir.path().toUtf8());
        qputenv("USERPROFILE", dir.path().toUtf8());
        {
            DuckDb::Client viaTilde;
            QString err;
            EXPECT(viaTilde.open("~/tilde.duckdb", &err));
            EXPECT(viaTilde.exec("CREATE TABLE t(v INTEGER)").errorMessage.isEmpty());
            EXPECT(QFileInfo::exists(dir.path() + "/tilde.duckdb"));
            DuckDb::Client viaAbs;
            EXPECT(!viaAbs.open(dir.path() + "/tilde.duckdb", &err));
            EXPECT(viaAbs.lastOpenFailure() == Failure::InUse);
            std::printf("  ~ and its absolute path: one file (%s)\n", qPrintable(err));
        }
        {
            DuckDb::Client viaAbs, viaTilde;
            QString err;
            EXPECT(viaAbs.open(dir.path() + "/tilde.duckdb", &err));
            EXPECT(!viaTilde.open("~/tilde.duckdb", &err));
            EXPECT(viaTilde.lastOpenFailure() == Failure::InUse);
        }
        qputenv("HOME", oldHome);
        qputenv("USERPROFILE", oldProfile);
#ifdef Q_OS_UNIX
        // A hard link is the same file.
        const QString path = dir.path() + "/hard.duckdb";
        {
            DuckDb::Client c;
            EXPECT(c.open(path));
            EXPECT(c.exec("CREATE TABLE t(v INTEGER)").errorMessage.isEmpty());
        }
        const QString hard = dir.path() + "/hard_link.duckdb";
        EXPECT(::link(path.toUtf8().constData(), hard.toUtf8().constData()) == 0);
        {
            DuckDb::Client a, b;
            QString err;
            EXPECT(a.open(path, &err));
            EXPECT(!b.open(hard, &err));
            EXPECT(b.lastOpenFailure() == Failure::InUse);
            std::printf("  hard link: one file (%s)\n", qPrintable(err));
        }
        // A symbolic link whose target does not exist yet: opening the link
        // creates the target, and the target's own name is the same file,
        // both while it is open and when the link is opened second.
        const QString target = dir.path() + "/target.duckdb";
        const QString sl = dir.path() + "/dangling.duckdb";
        EXPECT(QFile::link(target, sl));
        {
            DuckDb::Client viaLink, viaTarget;
            QString err;
            EXPECT(viaLink.open(sl, &err));
            EXPECT(QFileInfo::exists(target));
            EXPECT(!viaTarget.open(target, &err));
            EXPECT(viaTarget.lastOpenFailure() == Failure::InUse);
            std::printf("  dangling link: one file (%s)\n", qPrintable(err));
        }
        const QString target2 = dir.path() + "/target2.duckdb";
        const QString sl2 = dir.path() + "/dangling2.duckdb";
        EXPECT(QFile::link(target2, sl2));
        {
            DuckDb::Client viaTarget, viaLink;
            QString err;
            EXPECT(viaTarget.open(target2, &err));
            EXPECT(!viaLink.open(sl2, &err));
            EXPECT(viaLink.lastOpenFailure() == Failure::InUse);
        }
#endif
    }

    // ── A writer that waits holds new readers back ──────────────────────
    {
        QTemporaryDir dir;
        EXPECT(dir.isValid());
        const QString path = dir.path() + "/fair.duckdb";
        using Use = DuckDb::Client::Use;
        {
            DuckDb::Client c;
            EXPECT(c.open(path));
            EXPECT(c.exec("CREATE TABLE t(v INTEGER)").errorMessage.isEmpty());
        }
        auto *r1 = new DuckDb::Client;
        EXPECT(r1->open(path, nullptr, true, Use{QStringLiteral("the SQL notebook"), {}, {}}));
        DuckDb::Client writer, r2;
        std::atomic<bool> writerOpen{false}, r2Open{false}, writerDone{false};
        std::atomic<int> order{0};
        int writerOrder = 0, r2Order = 0;
        QString toldHolder;
        QMutex toldMx;
        std::atomic<bool> r2Waiting{false};
        QThread *wt = QThread::create([&]() {
            Use u{QStringLiteral("a change"), [&]() { return false; },
                  [&](const QString &h, const QString &) { QMutexLocker lk(&toldMx); if (!h.isEmpty()) toldHolder = h; }};
            writerOpen = writer.open(path, nullptr, false, u);
            writerOrder = ++order;
            QThread::msleep(300);  // the change runs
            writer.close();
            writerDone = true;
        });
        wt->start();
        // The writer has started to wait: it was told who holds the file.
        EXPECT(waitFor([&]() { QMutexLocker lk(&toldMx); return !toldHolder.isEmpty(); }));
        EXPECT(!writerOpen.load());  // waits for r1
        {
            QMutexLocker lk(&toldMx);
            // told who holds the file
            EXPECT(toldHolder == QStringLiteral("the database file, which the SQL notebook is using"));
        }
        // A reader that cannot wait is refused while the writer waits.
        DuckDb::Client r3;
        QString err;
        EXPECT(!r3.open(path, &err, true));
        std::printf("  reader while a writer waits: %s\n", qPrintable(err));
        // A reader that may wait goes after the writer.
        QThread *rt = QThread::create([&]() {
            r2Open = r2.open(path, nullptr, true, Use{QStringLiteral("a query"), [&]() { return false; },
                                                      [&](const QString &h, const QString &) { if (!h.isEmpty()) r2Waiting = true; }});
            r2Order = ++order;
        });
        rt->start();
        EXPECT(waitFor([&]() { return r2Waiting.load(); }));  // the reader waits, behind the writer
        EXPECT(!r2Open.load());
        delete r1;  // the first reader finishes: the writer goes first
        EXPECT(wt->wait(10000) && rt->wait(10000));
        delete wt;
        delete rt;
        EXPECT(writerOpen.load() && r2Open.load() && writerDone.load());
        EXPECT(writerOrder == 1 && r2Order == 2);
    }

    // ── The process-wide DuckDB lock ───────────────────────────────────────
    // Every open takes it shared; an instance that runs statements nothing
    // vetted (the SQL notebook with writes allowed) takes it exclusive, so
    // no other instance is open while it is, whatever it ATTACHes.
    {
        QTemporaryDir dir;
        EXPECT(dir.isValid());
        using Use = DuckDb::Client::Use;
        using Failure = DuckDb::Client::OpenFailure;
        const QString path = dir.path() + "/lock.duckdb";
        const Use notebook{QStringLiteral("the SQL notebook"), {}, {}, /*exclusive=*/true};
        {
            // An exclusive opener that cannot wait is refused while any
            // instance is open, in memory too, and told who has DuckDB open.
            DuckDb::Client mem;
            EXPECT(mem.open(":memory:", nullptr, false, Use{QStringLiteral("a query from the AI assistant"), {}, {}}));
            DuckDb::Client nb;
            QString err;
            EXPECT(!nb.open(":memory:", &err, false, notebook));
            EXPECT(nb.lastOpenFailure() == Failure::InUse);
            EXPECT(err.contains("in use by a query from the AI assistant"));
            std::printf("  exclusive while another instance is open: %s\n", qPrintable(err));
        }
        {
            // Held exclusive: an opener that cannot wait is refused, named.
            DuckDb::Client nb;
            EXPECT(nb.open(":memory:", nullptr, false, notebook));
            DuckDb::Client other;
            QString err;
            EXPECT(!other.open(path, &err));
            EXPECT(other.lastOpenFailure() == Failure::InUse);
            // The app-wide lock is named as DuckDB, running.
            EXPECT(err.contains("DuckDB is in use by the SQL notebook") && err.contains("which is running")
                   && !err.contains("database file"));
            DuckDb::Client mem;
            EXPECT(!mem.open(":memory:", &err));
            std::printf("  shared while the notebook holds it: %s\n", qPrintable(err));
            // One that waits is told the same.
            DuckDb::Client w;
            QString told;
            QMutex toldMx;
            std::atomic<bool> stopW{false};
            QThread *wt = QThread::create([&]() {
                w.open(":memory:", nullptr, false,
                       Use{QStringLiteral("a query"), [&]() { return stopW.load(); },
                           [&](const QString &h, const QString &) { QMutexLocker lk(&toldMx); if (!h.isEmpty()) told = h; }});
            });
            wt->start();
            EXPECT(waitFor([&]() { QMutexLocker lk(&toldMx); return !told.isEmpty(); }));
            stopW = true;
            EXPECT(wt->wait(10000));
            delete wt;
            QMutexLocker lk(&toldMx);
            std::printf("  told while the notebook holds it: %s\n", qPrintable(told));
            EXPECT(told == QStringLiteral("DuckDB, which the SQL notebook is using to run statements with writes allowed"));
        }
        {
            // An exclusive opener waits for the instances open now, holds
            // new ones back meanwhile (one that cannot wait is refused, one
            // that can goes after it), and its cancel wakes them.
            auto *r1 = new DuckDb::Client;
            EXPECT(r1->open(":memory:", nullptr, false, Use{QStringLiteral("the database tree"), {}, {}}));
            DuckDb::Client nb, r2;
            std::atomic<bool> nbWaiting{false}, nbOpen{false}, r2Waiting{false}, r2Open{false};
            std::atomic<int> order{0};
            int nbOrder = 0, r2Order = 0;
            QString told;
            QMutex toldMx;
            QThread *nt = QThread::create([&]() {
                Use u = notebook;
                u.cancelled = []() { return false; };
                u.waiting = [&](const QString &h, const QString &) {
                    QMutexLocker lk(&toldMx);
                    if (!h.isEmpty()) { told = h; nbWaiting = true; }
                };
                nbOpen = nb.open(":memory:", nullptr, false, u);
                nbOrder = ++order;
                QThread::msleep(100);
                nb.close();
            });
            nt->start();
            EXPECT(waitFor([&]() { return nbWaiting.load(); }));
            EXPECT(!nbOpen.load());
            {
                QMutexLocker lk(&toldMx);
                EXPECT(told == QStringLiteral("DuckDB, which the database tree is using"));
            }
            DuckDb::Client r3;
            QString err;
            EXPECT(!r3.open(":memory:", &err));  // held back behind the waiting notebook
            // Named as DuckDB, and as waiting to run, not running.
            std::printf("  shared while the notebook waits: %s\n", qPrintable(err));
            EXPECT(err.contains("DuckDB is reserved by the SQL notebook") && err.contains("is waiting to run")
                   && !err.contains("which is running") && !err.contains("database file"));
            QString r2Told;
            QThread *rt = QThread::create([&]() {
                r2Open = r2.open(path, nullptr, false, Use{QStringLiteral("a change"), []() { return false; },
                                                          [&](const QString &h, const QString &) {
                                                              QMutexLocker lk(&toldMx);
                                                              if (!h.isEmpty()) { r2Told = h; r2Waiting = true; }
                                                          }});
                r2Order = ++order;
            });
            rt->start();
            EXPECT(waitFor([&]() { return r2Waiting.load(); }));
            EXPECT(!r2Open.load());
            {
                QMutexLocker lk(&toldMx);
                std::printf("  told while the notebook waits: %s\n", qPrintable(r2Told));
                EXPECT(r2Told == QStringLiteral("DuckDB, which the SQL notebook is waiting to use for "
                                                "statements with writes allowed"));
            }
            delete r1;  // the last instance closes: the notebook goes first
            EXPECT(nt->wait(10000) && rt->wait(10000));
            delete nt;
            delete rt;
            EXPECT(nbOpen.load() && r2Open.load() && nbOrder == 1 && r2Order == 2);
            r2.close();
        }
        {
            // A waiting exclusive opener that is cancelled lets the openers
            // it held back go at once, while the instance it waited for is
            // still open.
            DuckDb::Client r1;
            EXPECT(r1.open(":memory:"));
            DuckDb::Client nb, r2;
            std::atomic<bool> stop{false}, nbWaiting{false}, r2Waiting{false}, r2Open{false};
            Failure nbFailure = Failure::None;
            QString nbErr;
            QThread *nt = QThread::create([&]() {
                Use u = notebook;
                u.cancelled = [&]() { return stop.load(); };
                u.waiting = [&](const QString &h, const QString &) { if (!h.isEmpty()) nbWaiting = true; };
                nb.open(":memory:", &nbErr, false, u);
                nbFailure = nb.lastOpenFailure();
            });
            nt->start();
            EXPECT(waitFor([&]() { return nbWaiting.load(); }));
            QThread *rt = QThread::create([&]() {
                r2Open = r2.open(":memory:", nullptr, false, Use{QStringLiteral("a query"), []() { return false; },
                                                                [&](const QString &h, const QString &) { if (!h.isEmpty()) r2Waiting = true; }});
            });
            rt->start();
            EXPECT(waitFor([&]() { return r2Waiting.load(); }));
            stop = true;
            EXPECT(nt->wait(10000) && rt->wait(10000));
            delete nt;
            delete rt;
            EXPECT(nbFailure == Failure::Cancelled && nbErr.contains("nothing was run"));
            EXPECT(r2Open.load() && r1.isOpen());
        }
    }

    // ── Statements the notebook runs with writes allowed never meet another
    // instance of the file they ATTACH, however they name it ─────────────────
    // Each cell only reads the file it attaches (no test writes across
    // files; what it read goes to a table in its own in-memory database): it
    // must wait until the holder is done, and then see every row the holder
    // wrote.
    {
        using Use = DuckDb::Client::Use;
        struct Case { const char *label; const char *sql; };
        const Case cases[] = {
            {"a -- comment ended by a bare CR",
             "SELECT 1; -- x\rATTACH '%F' AS h; CREATE TABLE seen AS SELECT string_agg(v::VARCHAR, ',' ORDER BY v) AS s FROM h.t"},
            {"a duckdb: prefix",
             "ATTACH 'duckdb:%F' AS h; CREATE TABLE seen AS SELECT string_agg(v::VARCHAR, ',' ORDER BY v) AS s FROM h.t"},
            {"an alias named read_only",
             "ATTACH '%F' AS read_only; CREATE TABLE seen AS SELECT string_agg(v::VARCHAR, ',' ORDER BY v) AS s FROM read_only.t"},
            {"READ_ONLY 'false'",
             "ATTACH '%F' AS h (READ_ONLY 'false'); CREATE TABLE seen AS SELECT string_agg(v::VARCHAR, ',' ORDER BY v) AS s FROM h.t"},
            // DuckDB 1.1 itself refuses ATTACH inside an import ("statement
            // type mismatch"); it still waits, and loses nothing.
            {"IMPORT DATABASE whose load.sql ATTACHes it", "IMPORT DATABASE '%D/exp'"},
        };
        for (const Case &c : cases) {
            QTemporaryDir dir;
            EXPECT(dir.isValid());
            const QString path = dir.path() + "/f.duckdb";
            {
                DuckDb::Client seed;
                EXPECT(seed.open(path));
                EXPECT(seed.exec("CREATE TABLE t(v INTEGER); INSERT INTO t VALUES (1)").errorMessage.isEmpty());
            }
            EXPECT(QDir(dir.path()).mkpath("exp"));
            {
                QFile sch(dir.path() + "/exp/schema.sql");
                EXPECT(sch.open(QIODevice::WriteOnly));
                QFile load(dir.path() + "/exp/load.sql");
                EXPECT(load.open(QIODevice::WriteOnly));
                load.write(QStringLiteral("ATTACH '%1' AS h;\nSELECT count(*) FROM h.t;\n").arg(path).toUtf8());
            }
            QString sql = QString::fromUtf8(c.sql);
            sql.replace("%F", path).replace("%D", dir.path());
            // A writer elsewhere in the app holds the file and goes on writing.
            auto *holder = new DuckDb::Client;
            EXPECT(holder->open(path, nullptr, false, Use{QStringLiteral("an approved change"), {}, {}}));
            EXPECT(holder->exec("INSERT INTO t VALUES (2)").errorMessage.isEmpty());
            DuckDb::Client nb;
            std::atomic<bool> nbWaiting{false}, nbOpen{false}, nbRan{false};
            QString nbErr, nbSaw;
            QThread *nt = QThread::create([&]() {
                Use u{QStringLiteral("the SQL notebook"), []() { return false; },
                      [&](const QString &h, const QString &) { if (!h.isEmpty()) nbWaiting = true; }, /*exclusive=*/true};
                nbOpen = nb.open(":memory:", nullptr, false, u);
                if (!nbOpen) return;
                nbErr = nb.exec(sql).errorMessage;
                // What the cell read, kept in the notebook's own in-memory
                // database (a multi-statement exec returns one result only).
                const DuckDb::ResultSet seen = nb.exec("SELECT s FROM seen");
                nbSaw = seen.rows.isEmpty() ? QString() : seen.rows[0].values.value(0);
                nbRan = true;
                nb.close();  // what it attached closes with it
            });
            nt->start();
            // It cannot run while the holder is open.
            EXPECT(waitFor([&]() { return nbWaiting.load() || nbRan.load(); }));
            const bool waited = nbWaiting.load() && !nbRan.load();
            EXPECT(holder->exec("INSERT INTO t VALUES (3)").errorMessage.isEmpty());
            EXPECT(holder->exec("CHECKPOINT").errorMessage.isEmpty());
            delete holder;  // done: the notebook runs now
            EXPECT(nt->wait(30000));
            delete nt;
            DuckDb::Client check;
            EXPECT(check.open(path, nullptr, true));
            const DuckDb::ResultSet rs = check.exec("SELECT string_agg(v::VARCHAR, ',' ORDER BY v) FROM t");
            const QString rows = rs.rows.isEmpty() ? QString() : rs.rows[0].values[0];
            std::printf("  %s: waited=%d, notebook error='%s', notebook saw %s, rows %s\n", c.label, int(waited),
                        qPrintable(nbErr.left(80)), qPrintable(nbSaw), qPrintable(rows));
            EXPECT(waited);
            const bool imports = sql.startsWith(QLatin1String("IMPORT"));
            EXPECT(nbOpen.load() && (nbErr.isEmpty() || imports));
            // It ran after the holder was done: it saw every row the holder
            // wrote, and none was lost.
            EXPECT(imports || nbSaw == QStringLiteral("1,2,3"));
            EXPECT(rows == QStringLiteral("1,2,3"));
        }
    }

    // ── Names that only look like ATTACH are not refused ──────────────────
    {
        QTemporaryDir dir;
        EXPECT(dir.isValid());
        using Use = DuckDb::Client::Use;
        const Use notebook{QStringLiteral("the SQL notebook"), {}, {}, true};
        {
            DuckDb::Client nb;
            EXPECT(nb.open(":memory:", nullptr, false, notebook));
            EXPECT(nb.exec("CREATE TABLE attachments(id INTEGER); INSERT INTO attachments VALUES (7)")
                       .errorMessage.isEmpty());
            EXPECT(nb.exec(QStringLiteral("EXPORT DATABASE '%1/Attachments'").arg(dir.path()))
                       .errorMessage.isEmpty());
        }
        DuckDb::Client nb;
        EXPECT(nb.open(":memory:", nullptr, false, notebook));
        const DuckDb::ResultSet imp = nb.exec(QStringLiteral("IMPORT DATABASE '%1/Attachments'").arg(dir.path()));
        std::printf("  IMPORT DATABASE of a folder named Attachments: '%s'\n", qPrintable(imp.errorMessage));
        EXPECT(imp.errorMessage.isEmpty());
        const DuckDb::ResultSet rs = nb.exec("SELECT id FROM attachments");
        EXPECT(rs.rows.size() == 1 && rs.rows[0].values[0] == "7");
    }

    // ── "duckdb:<path>" is the file <path> ────────────────────────────────
    {
        QTemporaryDir dir;
        EXPECT(dir.isValid());
        using Failure = DuckDb::Client::OpenFailure;
        const QString path = dir.path() + "/prefixed.duckdb";
        EXPECT(DuckDb::Client::localPath("DuckDB:" + path) == path);
        EXPECT(DuckDb::Client::localPath("duckdb:" + path) == path);
        DuckDb::Client viaPrefix;
        QString err;
        EXPECT(viaPrefix.open("duckdb:" + path, &err));
        EXPECT(viaPrefix.exec("CREATE TABLE t(v INTEGER)").errorMessage.isEmpty());
        EXPECT(QFileInfo::exists(path));
        DuckDb::Client plain;
        EXPECT(!plain.open(path, &err));
        EXPECT(plain.lastOpenFailure() == Failure::InUse);
        DuckDb::Client upper;
        EXPECT(!upper.open("DUCKDB:" + path, &err));
        EXPECT(upper.lastOpenFailure() == Failure::InUse);
    }

    std::printf("test_duckdb: all assertions passed\n");
    return 0;
}
