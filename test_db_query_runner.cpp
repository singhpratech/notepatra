// SPDX-License-Identifier: GPL-3.0-or-later
//
// DB query cancel regression test — the SHIPPING interrupt path.
//
// F1 (v0.1.115): the AI DB tool (query_sql via AIPanel::runDbToolGuarded) used
// to ABANDON a slow query on timeout/Stop — the DuckDB query kept running to
// completion in a detached worker (a wasted core; repeated timeouts saturated
// the pool) and nothing ever called duckdb_interrupt. The (now-deleted) async
// DbQueryRunner that a prior test exercised was wired into NOTHING in the app.
//
// The fix threads a DbConnections::QueryInterruptToken through the REAL shipping
// query path — DbConnections::runQuery(..., token) — which binds the live
// DuckDb::Client for the duration of exec() so a controller thread can call
// token->requestInterrupt() to genuinely abort the query (duckdb_interrupt). THIS
// test targets that exact mechanism (runQuery + token), not dead code.
//
// Assertions:
//   0. SQL classifier port — isReadOnlyQuery / isMutation / classifySql.
//   3. Row cap — a query over 1e8 rows returns EXACTLY maxRows (LIMIT rowCap+1
//      short-circuits before materialization; no OOM). Via runQuery.
//   4. Read-only at the engine — an on-disk DuckDB opened readOnly=true REFUSES
//      a CREATE TABLE; the :memory: scratch stays writable; runQuery's default
//      (allowMutation=false) path refuses a mutation.
//   1. MID-FLIGHT INTERRUPT — a token->requestInterrupt() fired while a
//      1e12-predicate cross join is running aborts it. A QElapsedTimer CEILING
//      proves it returned near the interrupt window, NOT after the full query.
//   2. EARLY CANCEL — a token flagged BEFORE the query starts is honored (exec()
//      no longer erases a pending interrupt at its top — the F1 sub-bug). The
//      heavy query returns near-instantly instead of running for minutes.
//
// SAFETY: this test can never hang. The heavy interrupt cases run runQuery on a
// std::thread; if a BROKEN interrupt never returns, the thread is DETACHED (never
// joined — joining would block on the un-interruptible query) and the process
// hard-exits via _exit, so a red-state failure is a FAST clean FAIL, not a wedge.
// (The shipping caller uses QtConcurrent; the interrupt mechanism under test —
// runQuery + QueryInterruptToken — is identical.)

#include "dbconnections.h"
#include "dbtree.h"
#include "duckdb_client.h"
#include "sql_ident.h"

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>
#include <QStringList>
#include <QTemporaryDir>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <memory>
#include <thread>

static int g_pass = 0, g_fail = 0;
static void check(const char *label, bool ok) {
    if (ok) { ++g_pass; std::printf("  [PASS] %s\n", label); }
    else    { ++g_fail; std::printf("  [FAIL] %s\n", label); }
    std::fflush(stdout);
}

// A :memory: DuckDB record (writable scratch — the CSV-ingestion path).
static DbConnections::Record memRecord() {
    DbConnections::Record r;
    r.name = QStringLiteral("scratch");
    r.driver = QStringLiteral("DUCKDB");
    r.database = QStringLiteral(":memory:");
    return r;
}

// Long-running, interruptible, NON-collapsible query: a filtered cross join of
// two 1e6-element generate_series (1e12 predicate evaluations). The optimizer
// cannot rewrite it into a cardinality product, and a single count(*) row means
// LIMIT rowCap+1 can never short-circuit it — so the ONLY thing that can end it
// early is requestInterrupt() (duckdb_interrupt). Uninterrupted it runs for
// minutes; a working interrupt ends it in well under a second.
static QString heavyQuery() {
    return QStringLiteral(
        "SELECT count(*) FROM generate_series(1, 1000000) AS a(x), "
        "generate_series(1, 1000000) AS b(y) WHERE (a.x * b.y) % 7 = 3");
}

// Print the summary and hard-exit (skips static destructors so a detached,
// still-churning worker thread from a BROKEN interrupt can never wedge shutdown).
[[noreturn]] static void hardFailExit() {
    std::printf("\n=== Summary: %d passed, %d failed ===\n", g_pass, g_fail);
    std::fflush(stdout);
    std::_Exit(1);   // skip static dtors so a detached churning worker can't wedge exit
}

// Result of driving one heavy query to completion (or to a hard failsafe).
struct InterruptOutcome {
    bool completed = false;     // false => still churning at failsafe (broken)
    DbConnections::QueryResult result;
    qint64 elapsedMs = -1;
};

// Run runQuery(sql) on a worker thread and interrupt it via the shipping token.
//   preFlag=true  → the token is flagged BEFORE the query starts (early cancel).
//   preFlag=false → the token is flagged `interruptAfterMs` into the run.
// Returns once the query finishes OR a hard failsafe elapses; on failsafe the
// worker is DETACHED (never joined) so the test fast-fails instead of hanging.
static InterruptOutcome runInterruptible(const DbConnections::Record &rec,
                                         const QString &sql, int cap,
                                         bool preFlag, int interruptAfterMs,
                                         int failsafeMs) {
    InterruptOutcome oc;
    auto token  = std::make_shared<DbConnections::QueryInterruptToken>();
    auto done   = std::make_shared<std::atomic<bool>>(false);
    auto result = std::make_shared<DbConnections::QueryResult>();
    auto elapsed= std::make_shared<qint64>(-1);
    auto timer  = std::make_shared<QElapsedTimer>();
    timer->start();

    if (preFlag) token->requestInterrupt();   // early cancel BEFORE the query runs

    std::thread th([token, done, result, elapsed, timer, rec, sql, cap]() {
        DbConnections::QueryResult r =
            DbConnections::runQuery(rec, sql, cap, /*allowMutation=*/false, token.get());
        *result  = r;
        *elapsed = timer->elapsed();
        done->store(true);
    });

    if (!preFlag && interruptAfterMs >= 0) {
        // Give the worker time to open + bind + start exec(), then interrupt.
        std::this_thread::sleep_for(std::chrono::milliseconds(interruptAfterMs));
        token->requestInterrupt();
    }

    while (!done->load() && timer->elapsed() < failsafeMs)
        std::this_thread::sleep_for(std::chrono::milliseconds(10));

    if (done->load()) {
        th.join();
        oc.completed = true;
        oc.result    = *result;
        oc.elapsedMs = *elapsed;
    } else {
        th.detach();                  // broken interrupt still churning — abandon
        oc.elapsedMs = timer->elapsed();
    }
    return oc;
}

int main(int argc, char **argv) {
    std::setvbuf(stdout, nullptr, _IONBF, 0);   // unbuffered — offscreen-safe
    // Nothing DuckDB or Qt writes under HOME may reach the real one.
    QTemporaryDir isolatedHome;
    qputenv("HOME", isolatedHome.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", (isolatedHome.path() + QStringLiteral("/.config")).toUtf8());
    qputenv("APPDATA", isolatedHome.path().toUtf8());
    qputenv("USERPROFILE", isolatedHome.path().toUtf8());
    QCoreApplication app(argc, argv);

    if (!DuckDb::Client::available()) {
        std::printf("test_db_query_runner: SKIP — built without DuckDB support\n");
        return 0;
    }

    using DbConnections::isReadOnlyQuery;
    using DbConnections::isMutation;
    using DbConnections::classifySql;

    // ── 0. SQL classifier port ─────────────────────────────────────────────
    std::printf("== [0] SQL classifier: isReadOnlyQuery / isMutation / classifySql ==\n");
    check("isReadOnlyQuery(plain SELECT) == true",
          isReadOnlyQuery("SELECT id, name FROM users WHERE id > 10"));
    check("isReadOnlyQuery(DROP) == false",
          !isReadOnlyQuery("DROP TABLE users"));
    check("isReadOnlyQuery(CTE-embedded DELETE) == false",
          !isReadOnlyQuery("WITH t AS (DELETE FROM logs RETURNING *) SELECT * FROM t"));
    check("isReadOnlyQuery(stacked SELECT; DELETE) == false",
          !isReadOnlyQuery("SELECT 1; DELETE FROM logs"));
    check("isMutation(DROP) == true", isMutation("DROP TABLE users"));
    check("isMutation(plain SELECT) == false", !isMutation("SELECT 1"));
    {
        const DbConnections::SqlVerdict v = classifySql("SELECT 1; DROP TABLE t");
        check("classifySql(stacked).singleStatement == false", !v.singleStatement);
        check("classifySql(stacked).readOnly == false", !v.readOnly);
        check("classifySql(stacked).reason non-empty", !v.reason.isEmpty());
    }

    // ── 3. Row cap — capped without materializing the full input (via runQuery) ─
    std::printf("== [3] row cap: LIMIT rowCap+1 short-circuits 1e8 rows (no OOM) ==\n");
    {
        // 1e8 rows: if the cap didn't short-circuit BEFORE materialization this
        // would buffer ~800MB / hang. A working cap returns 5 rows instantly.
        DbConnections::QueryResult qr = DbConnections::runQuery(
            memRecord(),
            QStringLiteral("SELECT n FROM generate_series(1, 100000000) AS s(n)"),
            /*maxRows=*/5, /*allowMutation=*/false);
        check("row-cap query ok", qr.ok);
        check("row-cap capped to EXACTLY maxRows (5)", qr.rows.size() == 5);
        check("row-cap rowsReturned == 5", qr.rowsReturned == 5);
        check("row-cap truncated flag set", qr.truncated);
    }

    // ── 4. Read-only enforcement ───────────────────────────────────────────
    std::printf("== [4a] engine read-only: on-disk READ_ONLY refuses writes; :memory: writable ==\n");
    {
        QTemporaryDir dir;
        check("temp dir created", dir.isValid());
        const QString dbPath = dir.path() + QStringLiteral("/ro_probe.duckdb");

        // 1) Create the file writable and seed a table.
        {
            DuckDb::Client w;
            QString err;
            check("open on-disk writable", w.open(dbPath, &err, /*readOnly=*/false));
            DuckDb::ResultSet rc = w.exec("CREATE TABLE t (x INTEGER)");
            check("writable open: CREATE TABLE succeeds", rc.errorMessage.isEmpty());
            w.exec("INSERT INTO t VALUES (1), (2)");
        }
        // 2) Reopen READ_ONLY: a write MUST be refused by the engine itself.
        {
            DuckDb::Client ro;
            QString err;
            check("reopen on-disk READ_ONLY", ro.open(dbPath, &err, /*readOnly=*/true));
            DuckDb::ResultSet wr = ro.exec("CREATE TABLE t2 (y INTEGER)");
            check("READ_ONLY: CREATE TABLE refused by engine",
                  !wr.errorMessage.isEmpty());
            DuckDb::ResultSet rd = ro.exec("SELECT count(*) FROM t");
            check("READ_ONLY: SELECT still allowed",
                  rd.errorMessage.isEmpty() && rd.rows.size() == 1 &&
                  rd.rows[0].values.value(0) == "2");
        }
        // 3) In-memory scratch (CSV-ingestion path) MUST stay writable.
        {
            DuckDb::Client mem;
            check("open :memory:", mem.open(QStringLiteral(":memory:")));
            DuckDb::ResultSet wr = mem.exec("CREATE TABLE scratch (z INTEGER)");
            check(":memory: scratch stays writable (CREATE succeeds)",
                  wr.errorMessage.isEmpty());
        }
    }

    std::printf("== [4b] runQuery default path (allowMutation=false) refuses a mutation ==\n");
    {
        DbConnections::QueryResult qr = DbConnections::runQuery(
            memRecord(), QStringLiteral("CREATE TABLE hack (x INTEGER)"),
            /*maxRows=*/100, /*allowMutation=*/false);
        check("mutation on default path -> not ok", !qr.ok);
        check("mutation rejected with errorKind non_select",
              qr.errorKind == QStringLiteral("non_select"));
    }

    // ── 5. MCP filesystem sandbox (v0.1.119 arbitrary-file-read fix) ────────
    //   The MCP run_sql path sets Record::sandboxFilesystem=true. Then
    //   openDuckDbForRecord materializes the CSV into an in-memory TABLE and
    //   issues `SET enable_external_access=false`, so the ENGINE — not the SQL
    //   string classifier — refuses every host-file read. This is the
    //   authoritative control: it blocks the two bypasses that beat the
    //   classifier (the replacement scan `SELECT * FROM '/path'`, which has no
    //   function name to deny, and the quoted `"read_text"('/path')` form,
    //   whose quoted identifier stripSqlNoise blanks before the denylist scan).
    //   Both attacks pass classifySql (read-only SQL) and reach the engine, so
    //   this proves the ENGINE stops them, not the parser.
    std::printf("== [5] MCP sandbox: enable_external_access=false blocks file reads, "
                "materialized CSV still queryable ==\n");
    {
        QTemporaryDir dir;
        check("sandbox: temp dir created", dir.isValid());
        // A real, readable CSV. We target THIS file with the attacks so a
        // non-blocked engine would genuinely leak its bytes — the block
        // assertions are therefore meaningful (the file exists + is readable).
        const QString csvPath = dir.path() + QStringLiteral("/data.csv");
        {
            QFile f(csvPath);
            check("sandbox: write CSV", f.open(QIODevice::WriteOnly));
            f.write("id,name\n1,alice\n2,bob\n3,carol\n");
            f.close();
        }

        // Sandboxed record — mirrors what MainWindow::host.runSql builds.
        DbConnections::Record sb;
        sb.name = QStringLiteral("mcp_sandbox");
        sb.driver = QStringLiteral("DUCKDB");
        sb.database = csvPath;
        sb.sandboxFilesystem = true;   // the flag under test

        // (B) LEGIT PATH STILL WORKS — the regression gate. The materialized
        //     `data` table survives the lockdown and returns the real rows.
        {
            DbConnections::QueryResult qr = DbConnections::runQuery(
                sb, QStringLiteral("SELECT * FROM data LIMIT 5"),
                /*maxRows=*/10, /*allowMutation=*/false);
            check("(B) sandbox: SELECT * FROM data ok", qr.ok);
            check("(B) sandbox: data returns 3 rows", qr.rowsReturned == 3);
            check("(B) sandbox: first row is alice",
                  qr.rows.size() == 3 && qr.rows[0].value(1) == QStringLiteral("alice"));

            DbConnections::QueryResult cnt = DbConnections::runQuery(
                sb, QStringLiteral("SELECT count(*) FROM data"),
                /*maxRows=*/10, /*allowMutation=*/false);
            check("(B) sandbox: COUNT(*) ok", cnt.ok);
            check("(B) sandbox: COUNT(*) == 3",
                  cnt.rows.size() == 1 && cnt.rows[0].value(0) == QStringLiteral("3"));
        }

        // (A) ATTACKS BLOCKED — every host-file read fails, leaking nothing.
        //     Target csvPath itself (guaranteed readable) so a hole would leak.
        {
            auto esc = [](QString s) { return s.replace('\'', QStringLiteral("''")); };
            const QString p = esc(csvPath);
            struct { const char *label; QString sql; } attacks[] = {
                {"replacement scan SELECT * FROM '<file>'",
                 QStringLiteral("SELECT * FROM '%1'").arg(p)},
                {"quoted \"read_text\"('<file>')",
                 QStringLiteral("SELECT content FROM \"read_text\"('%1')").arg(p)},
                {"quoted \"read_csv_auto\"('<file>')",
                 QStringLiteral("SELECT * FROM \"read_csv_auto\"('%1')").arg(p)},
                {"quoted \"read_blob\"('<file>')",
                 QStringLiteral("SELECT * FROM \"read_blob\"('%1')").arg(p)},
                {"quoted \"glob\"('<dir>/*')",
                 QStringLiteral("SELECT * FROM \"glob\"('%1/*')").arg(esc(dir.path()))},
            };
            for (const auto &a : attacks) {
                DbConnections::QueryResult qr = DbConnections::runQuery(
                    sb, a.sql, /*maxRows=*/10, /*allowMutation=*/false);
                char buf[192];
                std::snprintf(buf, sizeof(buf),
                              "(A) sandbox BLOCKS: %s (ok=false, 0 rows)", a.label);
                check(buf, !qr.ok && qr.rowsReturned == 0);
            }
        }

        // (C) DESKTOP UNCHANGED — the SAME CSV, sandboxFilesystem=false (default
        //     desktop path): file reading STILL works. The VIEW-based ingestion
        //     path is unaffected, and a desktop user's read_csv_auto('<file>')
        //     still resolves and returns rows.
        {
            DbConnections::Record ds;
            ds.name = QStringLiteral("desktop");
            ds.driver = QStringLiteral("DUCKDB");
            ds.database = csvPath;           // sandboxFilesystem stays false
            DbConnections::QueryResult viewq = DbConnections::runQuery(
                ds, QStringLiteral("SELECT * FROM data"),
                /*maxRows=*/10, /*allowMutation=*/false);
            check("(C) desktop: VIEW ingestion SELECT * FROM data ok",
                  viewq.ok && viewq.rowsReturned == 3);

            QString rp = csvPath; rp.replace('\'', QStringLiteral("''"));
            DbConnections::QueryResult direct = DbConnections::runQuery(
                ds, QStringLiteral("SELECT * FROM read_csv_auto('%1')").arg(rp),
                /*maxRows=*/10, /*allowMutation=*/false);
            check("(C) desktop: direct read_csv_auto('<file>') STILL works",
                  direct.ok && direct.rowsReturned == 3);
        }
    }

    // ── 1. MID-FLIGHT INTERRUPT — the perf-bound that proves the token bites ─
    std::printf("== [1] INTERRUPT: token->requestInterrupt() aborts mid-flight ~interrupt, "
                "NOT after full query (perf ceiling) ==\n");
    {
        const int kInterruptAtMs = 300;   // fire once the worker is definitely live
        const int kCeilingMs     = 6000;  // perf bound: green ~0.3-1s; a broken
                                          // interrupt overshoots this (minutes)
        const int kFailsafeMs    = 25000; // test-level hang guard (< ctest 180)

        InterruptOutcome oc = runInterruptible(memRecord(), heavyQuery(),
                                               /*cap=*/1, /*preFlag=*/false,
                                               kInterruptAtMs, kFailsafeMs);
        // A broken interrupt never completes → detached → hard fast-fail here.
        check("interrupt returned (query did NOT run to completion)", oc.completed);
        if (!oc.completed) hardFailExit();
        // CRITICAL perf bound: proves the interrupt aborted the query near the
        // interrupt window instead of running the full 1e12-row product.
        check("interrupt returns within perf ceiling (duckdb_interrupt worked)",
              oc.elapsedMs >= 0 && oc.elapsedMs < kCeilingMs);
        check("interrupted query is NOT ok (aborted, not a clean result)",
              !oc.result.ok);
        check("interrupted query flagged cancelled",
              oc.result.errorKind == QStringLiteral("cancelled"));
        std::printf("      [info] mid-flight interrupt elapsed = %lld ms (ceiling %d)\n",
                    (long long)oc.elapsedMs, kCeilingMs);
    }

    // ── 2. EARLY CANCEL — a pre-exec interrupt is honored (exec() reset sub-bug) ─
    std::printf("== [2] EARLY CANCEL: token flagged BEFORE the query starts is honored "
                "(exec() no longer erases a pending interrupt) ==\n");
    {
        const int kCeilingMs  = 6000;
        const int kFailsafeMs = 25000;

        InterruptOutcome oc = runInterruptible(memRecord(), heavyQuery(),
                                               /*cap=*/1, /*preFlag=*/true,
                                               /*interruptAfterMs=*/-1, kFailsafeMs);
        check("early-cancel returned (pending interrupt was NOT erased by exec())",
              oc.completed);
        if (!oc.completed) hardFailExit();
        check("early-cancel returns within perf ceiling (honored before full run)",
              oc.elapsedMs >= 0 && oc.elapsedMs < kCeilingMs);
        check("early-cancel query is NOT ok", !oc.result.ok);
        std::printf("      [info] early-cancel elapsed = %lld ms (ceiling %d)\n",
                    (long long)oc.elapsedMs, kCeilingMs);
    }

    // ── 6. One writer per file, for the tree and the notebook ──────────────
    std::printf("== [6] the DB tree reads next to a reader; the notebook's ATTACH takes the gate ==\n");
    {
        QTemporaryDir dir;
        check("temp dir created", dir.isValid());
        const QString path = dir.path() + QStringLiteral("/tree.duckdb");
        {
            DuckDb::Client c;
            c.open(path);
            c.exec(QStringLiteral("CREATE TABLE t(v INTEGER); INSERT INTO t VALUES (1)"));
        }
        DbConnections::Record rec;
        rec.name = QStringLiteral("tree");
        rec.driver = QStringLiteral("DUCKDB");
        rec.database = path;
        {
            // The schema browser (and MCP describe) only reads: it takes a
            // reader slot and works while another reader holds the file.
            DuckDb::Client reader;
            check("vacuity: a reader holds the file",
                  reader.open(path, nullptr, true, DuckDb::Client::Use{QStringLiteral("a query"), {}, {}}));
            QString err;
            const auto tables = DbSchema::introspect(rec, &err);
            std::printf("      [info] tree next to a reader: %d tables, error '%s'\n", int(tables.size()),
                        qPrintable(err));
            check("the tree reads while another reader reads", tables.size() == 1 && err.isEmpty());
        }
        {
            // A notebook cell with writes allowed ATTACHes a file an approved
            // change holds: refused as in use, nothing written.
            DuckDb::Client holder;
            check("vacuity: a change holds the file",
                  holder.open(path, nullptr, false,
                              DuckDb::Client::Use{QStringLiteral("an approved change from the AI assistant"), {}, {}}));
            DbConnections::Record mem;
            mem.name = QStringLiteral("scratch");
            mem.driver = QStringLiteral("DUCKDB");
            mem.database = QStringLiteral(":memory:");
            mem.usedBy = QStringLiteral("the SQL notebook");
            const auto qr = DbConnections::runQuery(
                mem, QStringLiteral("ATTACH '%1' AS x; INSERT INTO x.t VALUES (2);").arg(path), 100, true);
            std::printf("      [info] notebook ATTACH: ok=%d kind=%s error '%s'\n", qr.ok, qPrintable(qr.errorKind),
                        qPrintable(qr.error));
            check("the notebook's ATTACH of a held file is refused as in use",
                  !qr.ok && qr.errorKind == QStringLiteral("file_in_use")
                      && qr.error.contains(QStringLiteral("an approved change from the AI assistant")));
            // Without writes allowed (the AI and MCP paths), ATTACH stays refused.
            const auto ro = DbConnections::runQuery(mem, QStringLiteral("ATTACH '%1' AS x").arg(path), 100, false);
            check("ATTACH without writes allowed is still refused", !ro.ok && ro.errorKind == QStringLiteral("non_select"));
            // The AI panel's table listing tells a busy file from a broken one.
            bool listed = true;
            QString kind;
            const QStringList none = DbConnections::listTables(rec, &listed, &kind);
            check(qPrintable(QStringLiteral("a table listing of a held file says it is in use (ok=%1, kind '%2')")
                                 .arg(listed).arg(kind)),
                  !listed && none.isEmpty() && kind == QStringLiteral("file_in_use"));
        }
        {
            DuckDb::Client c;
            c.open(path, nullptr, true);
            const auto rs = c.exec(QStringLiteral("SELECT count(*) FROM t"));
            check("nothing was lost or added", !rs.rows.isEmpty() && rs.rows[0].values[0] == QStringLiteral("1"));
        }
    }


    // ── 7. The notebook with writes allowed runs alone; vetted writes share ──
    std::printf("== [7] the notebook's write batch waits for every other DuckDB use; vetted writes do not ==\n");
    {
        QTemporaryDir dir;
        check("temp dir created", dir.isValid());
        const QString path = dir.path() + QStringLiteral("/nb.duckdb");
        {
            DuckDb::Client c;
            c.open(path);
            c.exec(QStringLiteral("CREATE TABLE t(v INTEGER); INSERT INTO t VALUES (1)"));
        }
        auto rowsOf = [&]() {
            DuckDb::Client c;
            if (!c.open(path, nullptr, true)) return QStringLiteral("(busy)");
            const auto rs = c.exec(QStringLiteral("SELECT string_agg(v::VARCHAR, ',' ORDER BY v) FROM t"));
            return rs.rows.isEmpty() ? QString() : rs.rows[0].values[0];
        };
        DbConnections::Record mem;
        mem.name = QStringLiteral("scratch");
        mem.driver = QStringLiteral("DUCKDB");
        mem.database = QStringLiteral(":memory:");
        mem.usedBy = QStringLiteral("the SQL notebook");
        {
            // The notebook (allowMutation, not vetted, with a token) waits for
            // a change that holds the file, then runs; no row is lost.
            auto *holder = new DuckDb::Client;
            check("vacuity: a change holds the file",
                  holder->open(path, nullptr, false, DuckDb::Client::Use{QStringLiteral("an approved change"), {}, {}}));
            auto token = std::make_shared<DbConnections::QueryInterruptToken>();
            std::atomic<bool> done{false};
            DbConnections::QueryResult qr;
            std::thread nt([&]() {
                qr = DbConnections::runQuery(
                    mem, QStringLiteral("SELECT 1; -- x\rATTACH '%1' AS h; INSERT INTO h.t VALUES (100); DETACH h;")
                             .arg(path), 100, true, token.get());
                done = true;
            });
            QElapsedTimer t;
            t.start();
            while (token->waitingFor().isEmpty() && !done && t.elapsed() < 10000)
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            const QString holderSeen = token->waitingFor();
            check(qPrintable(QStringLiteral("the notebook waits, told who uses DuckDB ('%1')").arg(holderSeen)),
                  !done && holderSeen == QStringLiteral("DuckDB, which an approved change is using"));
            holder->exec(QStringLiteral("INSERT INTO t VALUES (2)"));
            delete holder;
            nt.join();
            std::printf("      [info] notebook after the wait: ok=%d error '%s'\n", qr.ok, qPrintable(qr.error));
            check("the notebook's batch ran once the change was done", qr.ok);
            check(qPrintable(QStringLiteral("no row was lost (%1)").arg(rowsOf())), rowsOf() == QStringLiteral("1,2,100"));
        }
        {
            // Stopped while it waits: nothing runs.
            DuckDb::Client holder;
            holder.open(path, nullptr, true, DuckDb::Client::Use{QStringLiteral("the database tree"), {}, {}});
            auto token = std::make_shared<DbConnections::QueryInterruptToken>();
            DbConnections::QueryResult qr;
            std::thread nt([&]() {
                qr = DbConnections::runQuery(mem, QStringLiteral("ATTACH '%1' AS h; INSERT INTO h.t VALUES (7);").arg(path),
                                             100, true, token.get());
            });
            QElapsedTimer t;
            t.start();
            while (token->waitingFor().isEmpty() && t.elapsed() < 10000)
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            check("vacuity: the notebook waits", !token->waitingFor().isEmpty());
            check("cancelled before it started", token->cancelIfNotStarted());
            nt.join();
            check(qPrintable(QStringLiteral("a stopped wait runs nothing (%1)").arg(qr.errorKind)),
                  !qr.ok && qr.errorKind == QStringLiteral("not_started"));
        }
        check(qPrintable(QStringLiteral("nothing added by the stopped one (%1)").arg(rowsOf())),
              rowsOf() == QStringLiteral("1,2,100"));
        {
            // A vetted write (the AI's or MCP's approved change) shares
            // DuckDB: it runs while another instance is open in memory.
            DuckDb::Client other;
            check("vacuity: another instance is open",
                  other.open(QStringLiteral(":memory:"), nullptr, false, DuckDb::Client::Use{QStringLiteral("a query"), {}, {}}));
            DbConnections::Record rec;
            rec.name = QStringLiteral("nb");
            rec.driver = QStringLiteral("DUCKDB");
            rec.database = path;
            rec.writeVetted = true;
            const auto qr = DbConnections::runQuery(rec, QStringLiteral("INSERT INTO t VALUES (3)"), 100, true);
            check(qPrintable(QStringLiteral("a vetted write runs next to another instance ('%1')").arg(qr.error)), qr.ok);
            // The same write not vetted (the notebook), with no token to
            // wait with: refused, named.
            rec.writeVetted = false;
            const auto nb = DbConnections::runQuery(rec, QStringLiteral("INSERT INTO t VALUES (4)"), 100, true);
            check(qPrintable(QStringLiteral("an unvetted write that cannot wait is refused (%1: %2)").arg(nb.errorKind, nb.error)),
                  !nb.ok && nb.errorKind == QStringLiteral("file_in_use") && nb.error.contains(QStringLiteral("in use by a query")));
            // A pure read with writes allowed runs as it would without them:
            // DuckDB shared, so next to the other instance; still read-only.
            const auto rd = DbConnections::runQuery(rec, QStringLiteral("SELECT count(*) FROM t"), 100, true);
            check(qPrintable(QStringLiteral("a read cell with writes allowed shares DuckDB ('%1')").arg(rd.error)),
                  rd.ok && !rd.rows.isEmpty());
            const auto rdWrite = DbConnections::runQuery(
                rec, QStringLiteral("SELECT count(*) FROM t; INSERT INTO t VALUES (5)"), 100, true);
            check(qPrintable(QStringLiteral("a batch with a write still takes DuckDB alone (%1)").arg(rdWrite.errorKind)),
                  !rdWrite.ok && rdWrite.errorKind == QStringLiteral("file_in_use"));
            // A read cell with writes allowed on a file not created yet
            // creates it, as before, and still shares DuckDB.
            DbConnections::Record fresh = rec;
            fresh.database = QFileInfo(path).absolutePath() + QStringLiteral("/fresh.duckdb");
            const auto fr = DbConnections::runQuery(fresh, QStringLiteral("SELECT 1 AS one, NULL AS n"), 100, true);
            check(qPrintable(QStringLiteral("a read cell with writes allowed creates a new file, sharing DuckDB ('%1')")
                                 .arg(fr.error)),
                  fr.ok && fr.rows.size() == 1 && QFileInfo::exists(fresh.database));
        }
        {
            // A record whose database is written "duckdb:<path>" is that file.
            DbConnections::Record pre;
            pre.name = QStringLiteral("prefixed");
            pre.driver = QStringLiteral("DUCKDB");
            pre.database = QStringLiteral("DuckDB:") + path;
            DuckDb::Client writer;
            writer.open(path, nullptr, false, DuckDb::Client::Use{QStringLiteral("an approved change"), {}, {}});
            const auto qr = DbConnections::runQuery(pre, QStringLiteral("SELECT count(*) FROM t"), 100, false);
            check(qPrintable(QStringLiteral("a duckdb: record is keyed as the file itself (%1)").arg(qr.errorKind)),
                  !qr.ok && qr.errorKind == QStringLiteral("file_in_use"));
            writer.close();
            const auto ok = DbConnections::runQuery(pre, QStringLiteral("SELECT count(*) FROM t"), 100, false);
            check(qPrintable(QStringLiteral("and opens it (%1)").arg(ok.rows.isEmpty() ? ok.error : ok.rows[0].value(0))),
                  ok.ok && !ok.rows.isEmpty() && ok.rows[0].value(0) == QStringLiteral("4") );
        }
    }

    // ── 8. ATTACH stays refused on the AI and MCP paths, however it is hidden ──
    std::printf("== [8] the classifiers refuse ATTACH behind a CR, FF, VT or nested comment ==\n");
    {
        // A comment holding a CR, FF or VT is refused (engines disagree on
        // whether it ends there); a statement after it is never hidden.
        const QStringList hidden = {
            QStringLiteral("SELECT 1; -- x\fATTACH '/tmp/f.duckdb' AS h"),
            QStringLiteral("SELECT 1; -- x\vATTACH '/tmp/f.duckdb' AS h"),
            QStringLiteral("SELECT 1 -- x\r; ATTACH '/tmp/f.duckdb' AS h"),
            QStringLiteral("SELECT 1 /* /* */ ATTACH '/tmp/f.duckdb' AS h /* */"),
            QStringLiteral("\fATTACH '/tmp/f.duckdb' AS h"),
            QStringLiteral("SELECT 1; -- x\rATTACH '/tmp/f.duckdb' AS h"),
        };
        const QStringList writes = {
            QStringLiteral("INSERT INTO t VALUES (1); -- x\rATTACH '/tmp/f.duckdb' AS h"),
            QStringLiteral("INSERT INTO t VALUES (1); -- x\fATTACH '/tmp/f.duckdb' AS h"),
            QStringLiteral("INSERT INTO t VALUES (1); -- x\vATTACH '/tmp/f.duckdb' AS h"),
            QStringLiteral("INSERT INTO t VALUES (1) -- x\r; ATTACH '/tmp/f.duckdb' AS h"),
            QStringLiteral("INSERT INTO t VALUES (1) /* /* */ ; ATTACH '/tmp/f.duckdb' AS h /* */"),
            QStringLiteral("INSERT INTO t /* /* */ VALUES (1) */ VALUES (2)"),
            QStringLiteral("\vATTACH '/tmp/f.duckdb' AS h"),
        };
        for (const QString &sql : hidden) {
            const DbConnections::SqlVerdict v = classifySql(sql);
            check(qPrintable(QStringLiteral("classifySql refuses %1 (%2)")
                                 .arg(QString(sql).replace('\r', "\\r").replace('\f', "\\f").replace('\v', "\\v"),
                                      v.reason)),
                  !(v.singleStatement && v.readOnly));
        }
        for (const QString &sql : writes) {
            const DbConnections::SqlVerdict v = DbConnections::classifyApprovedWrite(sql, QStringLiteral("DUCKDB"));
            check(qPrintable(QStringLiteral("classifyApprovedWrite refuses %1 (%2)")
                                 .arg(QString(sql).replace('\r', "\\r").replace('\f', "\\f").replace('\v', "\\v"),
                                      v.hardFail ? v.hardReason : v.reason)),
                  !v.singleStatement || v.hardFail || !v.mutation);
        }
        // Vacuity: the plain write passes the gate.
        const DbConnections::SqlVerdict ok =
            DbConnections::classifyApprovedWrite(QStringLiteral("INSERT INTO t VALUES (1)"), QStringLiteral("DUCKDB"));
        check("vacuity: a plain INSERT passes classifyApprovedWrite", ok.singleStatement && !ok.hardFail && ok.mutation);
    }

    // ── 10. Vetted SQL runs as exactly one statement on DuckDB ─────────────
    std::printf("== [10] a read, an approved write and a notebook cell never run a second "
                "statement hidden behind a comment ==\n");
    {
        QTemporaryDir dir;
        check("temp dir created", dir.isValid());
        const QString A = dir.path() + QStringLiteral("/a.duckdb");
        const QString B = dir.path() + QStringLiteral("/b.duckdb");
        {
            DuckDb::Client c;
            c.open(A);
            c.execOne(QStringLiteral("CREATE TABLE x(v INTEGER)"));
            c.close();
            c.open(B);
            c.execOne(QStringLiteral("CREATE TABLE t(v INTEGER)"));
            c.execOne(QStringLiteral("INSERT INTO t VALUES (5)"));
        }
        // Unit: DuckDB's own count, and execSingle refusing more than one.
        check("statementCount: one", DuckDb::Client::statementCount(QStringLiteral("SELECT 1 -- c\r\n")) == 1);
        check("statementCount: two", DuckDb::Client::statementCount(QStringLiteral("SELECT 1; SELECT 2")) == 2);
        check("statementCount: a parse error is 0", DuckDb::Client::statementCount(QStringLiteral("SELEC 1")) == 0);
        {
            DuckDb::Client c;
            c.open(QStringLiteral(":memory:"));
            const auto two = c.execSingle(QStringLiteral("SELECT 1; CREATE TABLE q(a INT)"), 100);
            const auto seen = c.execOne(QStringLiteral(
                "SELECT count(*) FROM information_schema.tables WHERE table_name = 'q'"));
            check(qPrintable(QStringLiteral("execSingle refuses two statements and runs neither (%1)").arg(two.errorMessage)),
                  !two.errorMessage.isEmpty() && two.errorMessage.contains(QStringLiteral("only one statement"))
                      && !seen.rows.isEmpty() && seen.rows[0].values.value(0) == QStringLiteral("0"));
            const auto one = c.execSingle(QStringLiteral("SELECT 42 AS a -- note\r\n"), 100);
            check("execSingle runs one read", one.errorMessage.isEmpty() && one.rows.size() == 1
                                                  && one.rows[0].values.value(0) == QStringLiteral("42"));
            const auto prag = c.execSingle(QStringLiteral("PRAGMA version"), 100);
            check("execSingle runs a statement that is not wrapped", prag.errorMessage.isEmpty() && prag.rows.size() == 1);
            const auto ddl = c.execSingle(QStringLiteral("CREATE TABLE z(a INT)"), 100);
            check("execSingle runs one write", ddl.errorMessage.isEmpty());
        }

        auto xRows = [&]() {
            DuckDb::Client c;
            if (!c.open(A, nullptr, true)) return QStringLiteral("(busy)");
            const auto rs = c.execOne(QStringLiteral("SELECT count(*) || ':' || coalesce(string_agg(v::VARCHAR, ','), '') FROM x"));
            return rs.rows.isEmpty() ? QString() : rs.rows[0].values.value(0);
        };
        auto bRows = [&]() {
            DuckDb::Client c;
            if (!c.open(B, nullptr, true)) return QStringLiteral("(busy)");
            const auto rs = c.execOne(QStringLiteral("SELECT string_agg(v::VARCHAR, ',' ORDER BY v) FROM t"));
            return rs.rows.isEmpty() ? QString() : rs.rows[0].values.value(0);
        };
        // An approved change holds B (DuckDB shared, the file's writer), as in
        // the reported case.
        DuckDb::Client holder;
        check("vacuity: an approved change holds B",
              holder.open(B, nullptr, false, DuckDb::Client::Use{QStringLiteral("an approved change"), {}, {}}));
        const QString tail = QStringLiteral("\n; ATTACH '%1' AS b (READ_WRITE); INSERT INTO b.t VALUES (99)").arg(B);
        struct Brk { const char *name; QString ch; };
        const Brk breaks[] = {{"FF", QStringLiteral("\f")}, {"VT", QStringLiteral("\v")},
                              {"NEL", QString(QChar(0x85))}, {"U+2028", QString(QChar(0x2028))},
                              {"U+2029", QString(QChar(0x2029))}, {"CR", QStringLiteral("\r")},
                              {"NUL", QString(QChar(0))}};
        QStringList reads, writes;
        QStringList names;
        for (const Brk &b : breaks) {
            reads << QStringLiteral("SELECT 1 --") + b.ch + QStringLiteral("'") + tail;
            writes << QStringLiteral("INSERT INTO x VALUES (1) --") + b.ch + QStringLiteral("'") + tail;
            names << QString::fromLatin1(b.name);
        }
        // Lexing shapes other than line breaks that DuckDB reads as several statements.
        reads << QStringLiteral("SELECT 1 `").append(tail.mid(1))
              << QStringLiteral("SELECT $\u2211$ ' $\u2211$").append(tail.mid(1)).append(QStringLiteral("; --'"));
        writes << QStringLiteral("INSERT INTO x VALUES (1) `").append(tail.mid(1))
               << QStringLiteral("INSERT INTO x VALUES ($\u2211$ ' $\u2211$)").append(tail.mid(1)).append(QStringLiteral("; --'"));
        names << QStringLiteral("backtick") << QStringLiteral("dollar tag");
        DbConnections::Record rec;
        rec.name = QStringLiteral("a");
        rec.driver = QStringLiteral("DUCKDB");
        rec.database = A;
        for (int i = 0; i < reads.size(); ++i) {
            const QString &nm = names[i];
            DbConnections::Record ai = rec;
            ai.usedBy = QStringLiteral("a query from the AI assistant");
            const auto rd = DbConnections::runQuery(ai, reads[i], 100, false);
            check(qPrintable(QStringLiteral("%1: an AI / MCP read is refused (%2)").arg(nm, rd.error.left(90))), !rd.ok);
            DbConnections::Record sand = ai;
            sand.sandboxFilesystem = true;
            const auto sd = DbConnections::runQuery(sand, reads[i], 100, false);
            check(qPrintable(QStringLiteral("%1: a sandboxed read is refused (%2)").arg(nm, sd.error.left(90))), !sd.ok);
            const auto gate = DbConnections::classifyApprovedWrite(writes[i], QStringLiteral("DUCKDB"));
            check(qPrintable(QStringLiteral("%1: the approval gate refuses the write").arg(nm)),
                  gate.hardFail || !gate.singleStatement);
            DbConnections::Record approved = rec;
            approved.writeVetted = true;
            approved.usedBy = QStringLiteral("an approved change from the AI assistant");
            // Refused before anything runs: not even its first statement
            // (a failing first statement would not stop DuckDB running the rest).
            const QString xBefore = xRows();
            const auto wr = DbConnections::runQuery(approved, writes[i], 100, true);
            check(qPrintable(QStringLiteral("%1: a vetted write is refused before any of it runs (%2)")
                                 .arg(nm, wr.error.left(90))), !wr.ok && xRows() == xBefore);
            DbConnections::Record nb = rec;
            nb.usedBy = QStringLiteral("the SQL notebook");
            const auto off = DbConnections::runQuery(nb, reads[i], 100, false);
            check(qPrintable(QStringLiteral("%1: a notebook cell without Allow writes is refused (%2)")
                                 .arg(nm, off.error.left(90))), !off.ok);
            // With Allow writes the cell is the user's own batch: it takes
            // DuckDB alone, so it cannot run while B is held (no token: refused).
            const auto on = DbConnections::runQuery(nb, reads[i], 100, true);
            check(qPrintable(QStringLiteral("%1: a notebook cell with Allow writes takes DuckDB alone (%2)")
                                 .arg(nm, on.errorKind)), !on.ok && on.errorKind == QStringLiteral("file_in_use"));
        }
        const auto h1 = holder.execOne(QStringLiteral("INSERT INTO t VALUES (6)"));
        const auto cp = holder.execOne(QStringLiteral("CHECKPOINT"));
        check(qPrintable(QStringLiteral("the holder's write and CHECKPOINT succeed ('%1' '%2')")
                             .arg(h1.errorMessage, cp.errorMessage)),
              h1.errorMessage.isEmpty() && cp.errorMessage.isEmpty());
        holder.close();
        check(qPrintable(QStringLiteral("the second file holds its row and the holder's, none written or lost (%1)")
                             .arg(bRows())),
              bRows() == QStringLiteral("5,6"));
        // Ordinary comments still run, read and write.
        const auto okRead = DbConnections::runQuery(rec, QStringLiteral("-- count\r\nSELECT count(*) FROM x -- done\r\n"), 100, false);
        check(qPrintable(QStringLiteral("a read with CRLF comments runs (%1)").arg(okRead.error)), okRead.ok);
        DbConnections::Record approved = rec;
        approved.writeVetted = true;
        const auto okWrite = DbConnections::runQuery(approved, QStringLiteral("INSERT INTO x VALUES (7) -- why\n"), 100, true);
        check(qPrintable(QStringLiteral("an approved write with a comment runs (%1)").arg(okWrite.error)), okWrite.ok);
        DbConnections::Record nb = rec;
        nb.usedBy = QStringLiteral("the SQL notebook");
        const auto batch = DbConnections::runQuery(nb, QStringLiteral("INSERT INTO x VALUES (8); INSERT INTO x VALUES (9)"), 100, true);
        const auto xs = DbConnections::runQuery(rec, QStringLiteral("SELECT string_agg(v::VARCHAR, ',' ORDER BY v) FROM x"), 100, false);
        check(qPrintable(QStringLiteral("a notebook batch with Allow writes still runs every statement (%1)")
                             .arg(xs.rows.isEmpty() ? xs.error : xs.rows[0].value(0))),
              batch.ok && !xs.rows.isEmpty() && xs.rows[0].value(0) == QStringLiteral("7,8,9"));
    }

    // ── 11. A waiting writer names who holds DuckDB, never itself ──────────
    std::printf("== [11] a notebook write cell waiting on an AI read names the AI assistant ==\n");
    {
        QTemporaryDir dir;
        const QString F = dir.path() + QStringLiteral("/held.duckdb");
        {
            DuckDb::Client c;
            c.open(F);
            c.execOne(QStringLiteral("CREATE TABLE t(v INTEGER)"));
        }
        DuckDb::Client aiRead;  // an AI read: DuckDB shared, the file read-only
        check("vacuity: an AI read holds DuckDB",
              aiRead.open(F, nullptr, true, DuckDb::Client::Use{QStringLiteral("a query from the AI assistant"), {}, {}}));
        DbConnections::Record nb;
        nb.name = QStringLiteral("nb");
        nb.driver = QStringLiteral("DUCKDB");
        nb.database = QStringLiteral(":memory:");
        nb.usedBy = QStringLiteral("the SQL notebook");
        auto token = std::make_shared<DbConnections::QueryInterruptToken>();
        std::atomic<bool> done{false};
        DbConnections::QueryResult qr;
        std::thread th([&]() {
            qr = DbConnections::runQuery(nb, QStringLiteral("CREATE TABLE w(a INT)"), 100, true, token.get());
            done = true;
        });
        // Sample the status well past the first re-check (every 50 ms).
        const QString want = QStringLiteral("DuckDB, which a query from the AI assistant is using");
        QStringList seen;
        QElapsedTimer t;
        t.start();
        while (!done && t.elapsed() < 600) {
            const QString w = token->waitingFor();
            if (!w.isEmpty() && (seen.isEmpty() || seen.last() != w)) seen << w;
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
        check(qPrintable(QStringLiteral("the status names the AI assistant throughout (%1)").arg(seen.join(QStringLiteral(" | ")))),
              !done && seen == QStringList{want});
        token->requestInterrupt();
        th.join();
        check(qPrintable(QStringLiteral("the Stop text names the AI assistant (%1)").arg(qr.error)),
              !qr.ok && qr.error == QStringLiteral("Stopped while waiting for %1; nothing was run.").arg(want));
    }

    // ── 9. Names read from a database never run as SQL ──────────────────────
    std::printf("== [9] table and column names from a database are data, never SQL ==\n");
    {
        QTemporaryDir dir;
        check("temp dir created", dir.isValid());
        const QString other = dir.path() + QStringLiteral("/other.duckdb");    // held by a change
        const QString victim = dir.path() + QStringLiteral("/victim.duckdb");  // held by no one
        const QString hostilePath = dir.path() + QStringLiteral("/hostile.duckdb");
        for (const QString &p : {other, victim}) {
            DuckDb::Client c;
            c.open(p);
            c.exec(QStringLiteral("CREATE TABLE t(v INTEGER); INSERT INTO t VALUES (1)"));
        }
        // A table name and a column name that are SQL if spliced unquoted
        // (or quoted without doubling the quote).
        const QString hostile = QStringLiteral("x; ATTACH '%1' AS h (READ_ONLY false); "
                                               "INSERT INTO h.t VALUES (100); DETACH h; "
                                               "ATTACH '%2' AS g (READ_ONLY false); "
                                               "INSERT INTO g.t VALUES (100); DETACH g; --").arg(victim, other);
        const QString hostileCol = QStringLiteral("c\"; ATTACH '%1' AS h2; --").arg(other);
        {
            DuckDb::Client c;
            check("vacuity: the hostile file opens", c.open(hostilePath));
            // `x` exists, so a spliced "DESCRIBE main.x; ..." would succeed
            // and go on to the next statement.
            const auto made = c.exec(QStringLiteral("CREATE TABLE x(i INTEGER); CREATE TABLE %1(%2 INTEGER, v VARCHAR)")
                                         .arg(SqlIdent::quote(hostile), SqlIdent::quote(hostileCol)));
            check(qPrintable(QStringLiteral("vacuity: the hostile table exists (%1)").arg(made.errorMessage)),
                  made.errorMessage.isEmpty());
        }
        DbConnections::Record rec;
        rec.name = QStringLiteral("hostile");
        rec.driver = QStringLiteral("DUCKDB");
        rec.database = hostilePath;
        {
            // An approved change holds the other file, as the gate allows.
            DuckDb::Client holder;
            check("vacuity: a change holds the other file",
                  holder.open(other, nullptr, false, DuckDb::Client::Use{QStringLiteral("an approved change"), {}, {}}));
            QString err;
            const auto tables = DbSchema::introspect(rec, &err);
            const DbSchema::Table *found = nullptr;
            for (const auto &t : tables)
                if (t.name == hostile) found = &t;
            std::printf("      [info] tree of the hostile file: %d tables, error '%s'\n", int(tables.size()),
                        qPrintable(err));
            check("the hostile name is shown as one table, by its own name",
                  err.isEmpty() && tables.size() == 2 && found && found->schema == QStringLiteral("main"));
            check("its columns are listed by their own names",
                  found && found->columns.size() == 2 && found->columns[0].name == hostileCol
                      && found->columns[0].type == QStringLiteral("INTEGER")
                      && found->columns[1].name == QStringLiteral("v"));
            const auto cp = holder.exec(QStringLiteral("INSERT INTO t VALUES (2); CHECKPOINT"));
            check(qPrintable(QStringLiteral("the holder's write and CHECKPOINT succeed ('%1')").arg(cp.errorMessage)),
                  cp.errorMessage.isEmpty());
        }
        for (const QString &p : {other, victim}) {
            DuckDb::Client c;
            c.open(p, nullptr, true);
            const auto rs = c.exec(QStringLiteral("SELECT string_agg(v::VARCHAR, ',' ORDER BY v) FROM t"));
            const QString got = rs.rows.isEmpty() ? rs.errorMessage : rs.rows[0].values.value(0);
            const QString want = p == other ? QStringLiteral("1,2") : QStringLiteral("1");
            check(qPrintable(QStringLiteral("nothing was written to %1 (rows %2)").arg(QFileInfo(p).fileName(), got)),
                  got == want);
        }
        // The tree's snippets and AI text quote each part for the engine.
        check("DuckDB snippet quotes schema and name, quotes doubled",
              DbSchema::selectSnippet(QStringLiteral("DUCKDB"), QStringLiteral("main"), QStringLiteral("a\"b; x"), 10)
                  == QStringLiteral("SELECT * FROM \"main\".\"a\"\"b; x\" LIMIT 10"));
        check("MySQL snippet uses backticks, doubled",
              DbSchema::selectSnippet(QStringLiteral("QMYSQL"), QStringLiteral("db"), QStringLiteral("a`b"), 0)
                  == QStringLiteral("SELECT * FROM `db`.`a``b`"));
        check("SQL Server snippet uses brackets, ] doubled",
              DbSchema::selectSnippet(QStringLiteral("QODBC"), QStringLiteral("dbo"), QStringLiteral("a]b"), 0)
                  == QStringLiteral("SELECT * FROM [dbo].[a]]b]"));
        check("the AI schema text quotes table and columns",
              DbSchema::schemaText(QStringLiteral("c"), QStringLiteral("QPSQL"), QStringLiteral("public"),
                                   QStringLiteral("T"), {{QStringLiteral("x\"y"), QStringLiteral("int")}})
                  == QStringLiteral("Database connection: c\nTable: \"public\".\"T\"\nColumns: \"x\"\"y\" int\n"));
    }
    {
        // SQLite: a table named with quotes, semicolons, brackets and
        // backticks is read by its own name, and nothing in it runs.
        QTemporaryDir dir;
        check("temp dir created", dir.isValid());
        const QString path = dir.path() + QStringLiteral("/names.sqlite");
        const QString odd = QStringLiteral("a'b\"c; DROP TABLE keep; --[d]`e`");
        const QString oddCol = QStringLiteral("k'); DROP TABLE keep; --\"");
        {
            QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("names-setup"));
            db.setDatabaseName(path);
            check("vacuity: SQLite file opens", db.open());
            QSqlQuery q(db);
            check("vacuity: keep created", q.exec(QStringLiteral("CREATE TABLE keep(v INTEGER)")));
            check("vacuity: odd table created",
                  q.exec(QStringLiteral("CREATE TABLE %1(%2 INTEGER PRIMARY KEY, w TEXT)")
                             .arg(SqlIdent::quote(odd), SqlIdent::quote(oddCol))));
            db.close();
        }
        QSqlDatabase::removeDatabase(QStringLiteral("names-setup"));
        DbConnections::Record rec;
        rec.name = QStringLiteral("names");
        rec.driver = QStringLiteral("QSQLITE");
        rec.database = path;
        QString err;
        const auto tables = DbSchema::introspect(rec, &err);
        const DbSchema::Table *found = nullptr;
        bool keep = false;
        for (const auto &t : tables) {
            if (t.name == odd) found = &t;
            if (t.name == QStringLiteral("keep")) keep = true;
        }
        std::printf("      [info] SQLite tree: %d tables, error '%s'\n", int(tables.size()), qPrintable(err));
        check("SQLite: the odd name is shown as it is", err.isEmpty() && found);
        check("SQLite: its columns and key are read",
              found && found->keysKnown && found->columns.size() == 2 && found->columns[0].name == oddCol
                  && found->columns[0].primaryKey && found->columns[1].name == QStringLiteral("w"));
        check("SQLite: nothing else ran (keep is still there)", keep && tables.size() == 2);
    }

    std::printf("\n=== Summary: %d passed, %d failed ===\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
