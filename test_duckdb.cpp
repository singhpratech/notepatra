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

#define EXPECT(cond) \
    do { if (!(cond)) { \
        std::fprintf(stderr, "FAIL: %s line %d: %s\n", __FILE__, __LINE__, #cond); \
        std::exit(1); \
    } } while (0)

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

        auto cols = c.describeTable("customers", &err);
        EXPECT(err.isEmpty());
        EXPECT(cols.size() == 3);
        EXPECT(cols[0].name == "id");
        EXPECT(cols[1].name == "name");
        EXPECT(cols[2].name == "signed_up");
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
        const QByteArray oldHome = qgetenv("HOME");
        qputenv("HOME", dir.path().toUtf8());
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
        QThread *wt = QThread::create([&]() {
            Use u{QStringLiteral("a change"), [&]() { return false; },
                  [&](const QString &h) { QMutexLocker lk(&toldMx); if (!h.isEmpty()) toldHolder = h; }};
            writerOpen = writer.open(path, nullptr, false, u);
            writerOrder = ++order;
            QThread::msleep(300);  // the change runs
            writer.close();
            writerDone = true;
        });
        wt->start();
        QThread::msleep(200);
        EXPECT(!writerOpen.load());  // waits for r1
        {
            QMutexLocker lk(&toldMx);
            EXPECT(toldHolder == QStringLiteral("the SQL notebook"));  // told who holds the file
        }
        // A reader that cannot wait is refused while the writer waits.
        DuckDb::Client r3;
        QString err;
        EXPECT(!r3.open(path, &err, true));
        std::printf("  reader while a writer waits: %s\n", qPrintable(err));
        // A reader that may wait goes after the writer.
        QThread *rt = QThread::create([&]() {
            r2Open = r2.open(path, nullptr, true, Use{QStringLiteral("a query"), [&]() { return false; }, {}});
            r2Order = ++order;
        });
        rt->start();
        QThread::msleep(200);
        EXPECT(!r2Open.load());
        delete r1;  // the first reader finishes: the writer goes first
        EXPECT(wt->wait(10000) && rt->wait(10000));
        delete wt;
        delete rt;
        EXPECT(writerOpen.load() && r2Open.load() && writerDone.load());
        EXPECT(writerOrder == 1 && r2Order == 2);
    }

    // ── ATTACH takes the attached file through the gate ─────────────────
    {
        QTemporaryDir dir;
        EXPECT(dir.isValid());
        using Use = DuckDb::Client::Use;
        const QString path = dir.path() + "/att.duckdb";
        {
            DuckDb::Client c;
            EXPECT(c.open(path));
            EXPECT(c.exec("CREATE TABLE t(v INTEGER); INSERT INTO t VALUES (1)").errorMessage.isEmpty());
        }
        auto count = [&]() {
            DuckDb::Client c;
            EXPECT(c.open(path, nullptr, true));
            const DuckDb::ResultSet rs = c.exec("SELECT count(*) FROM t");
            return rs.rows.isEmpty() ? QString() : rs.rows[0].values[0];
        };
        {
            // Held by a writer: the notebook's ATTACH is refused, nothing runs.
            DuckDb::Client holder;
            EXPECT(holder.open(path, nullptr, false, Use{QStringLiteral("an approved change"), {}, {}}));
            DuckDb::Client nb;
            EXPECT(nb.open(":memory:", nullptr, false, Use{QStringLiteral("the SQL notebook"), {}, {}}));
            const DuckDb::ResultSet rs =
                nb.exec(QStringLiteral("CREATE TABLE before_it(x INT); ATTACH '%1' AS x; "
                                       "INSERT INTO x.t VALUES (2);").arg(path));
            std::printf("  ATTACH of a held file: %s\n", qPrintable(rs.errorMessage));
            EXPECT(!rs.errorMessage.isEmpty() && rs.fileInUse);
            EXPECT(rs.errorMessage.contains("in use by an approved change"));
            EXPECT(!nb.exec("SELECT * FROM before_it").errorMessage.isEmpty());  // nothing ran
            EXPECT(holder.exec("INSERT INTO t VALUES (3)").errorMessage.isEmpty());
        }
        EXPECT(count() == "2");
        {
            // Free: it attaches, and holds the file while attached.
            DuckDb::Client nb;
            EXPECT(nb.open(":memory:"));
            const DuckDb::ResultSet rs =
                nb.exec(QStringLiteral("ATTACH '%1' AS x; INSERT INTO x.t VALUES (4)").arg(path));
            EXPECT(rs.errorMessage.isEmpty());
            DuckDb::Client other;
            QString err;
            EXPECT(!other.open(path, &err, true));
            EXPECT(err.contains("in use"));
        }
        EXPECT(count() == "3");
        {
            // READ_ONLY takes a reader slot: other readers go on.
            DuckDb::Client reader;
            EXPECT(reader.open(path, nullptr, true));
            DuckDb::Client nb;
            EXPECT(nb.open(":memory:"));
            EXPECT(nb.exec(QStringLiteral("ATTACH '%1' AS x (READ_ONLY); SELECT count(*) FROM x.t").arg(path))
                       .errorMessage.isEmpty());
            DuckDb::Client w;
            EXPECT(!w.open(path));
        }
        {
            // The file named any other way than a quoted string: refused.
            DuckDb::Client nb;
            EXPECT(nb.open(":memory:"));
            const DuckDb::ResultSet rs = nb.exec("ATTACH ('a' || '.duckdb') AS y");
            EXPECT(rs.errorMessage.contains("quoted name"));
            // ATTACH in a comment or a string is no ATTACH.
            EXPECT(nb.exec("SELECT 'ATTACH x' AS a /* attach */ -- attach").errorMessage.isEmpty());
        }
        {
            // A database DuckDB attached under a name the scan resolved
            // differently is detached again and reported.
            DuckDb::Client holder;
            EXPECT(holder.open(path));
            DuckDb::Client nb;
            EXPECT(nb.open(":memory:"));
            // E'\x61' is "a" to DuckDB; the scan reads it as "x61".
            const DuckDb::ResultSet rs = nb.exec(
                QStringLiteral("ATTACH E'%1/\\x61tt.duckdb' AS h").arg(dir.path()));
            std::printf("  an ATTACH name the scan read differently: %s\n", qPrintable(rs.errorMessage));
            EXPECT(!rs.errorMessage.isEmpty());
            const DuckDb::ResultSet dbs =
                nb.exec("SELECT count(*) FROM duckdb_databases() WHERE database_name = 'h'");
            EXPECT(!dbs.rows.isEmpty() && dbs.rows[0].values[0] == "0");
        }
        {
            // IMPORT DATABASE whose statements ATTACH a file: refused.
            EXPECT(QDir(dir.path()).mkpath("exp"));
            QFile s(dir.path() + "/exp/schema.sql");
            EXPECT(s.open(QIODevice::WriteOnly));
            s.write(QStringLiteral("ATTACH '%1' AS z;\n").arg(path).toUtf8());
            s.close();
            QFile l(dir.path() + "/exp/load.sql");
            EXPECT(l.open(QIODevice::WriteOnly));
            l.close();
            DuckDb::Client nb;
            EXPECT(nb.open(":memory:"));
            const DuckDb::ResultSet rs = nb.exec(QStringLiteral("IMPORT DATABASE '%1/exp'").arg(dir.path()));
            EXPECT(rs.errorMessage.contains("IMPORT DATABASE was not run"));
        }
    }

    std::printf("test_duckdb: all assertions passed\n");
    return 0;
}
