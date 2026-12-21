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
//   6. Names read from a DuckDB file (table, schema, column) with quotes,
//      semicolons and comment markers are listed and described as they are;
//      nothing they spell runs.
//   7. The tree's DuckDB introspection runs the same few statements for 150
//      or 1500 tables (one query for all columns, not one per table).
//   8. The tree's DuckDB instance for a file has external access and
//      extension auto-install / auto-load off from the open.
//   9. On DuckDB, a classified read, a sandboxed read and an approved write
//      run only what DuckDB's own parser reads as one statement; text the
//      engines read differently (comment line breaks, backticks, Unicode
//      spaces, dollar-quote tags, NUL) runs nothing. The notebook's own batch with writes allowed
//      still runs every statement.
//  10. The database tree reads a DuckDB file next to another reader; a
//      notebook cell with writes allowed that ATTACHes a file another part of
//      the app holds is refused as in use, naming the holder; a table listing
//      of a held file says it is in use.
//  11. The notebook with writes allowed waits for every other DuckDB use (and
//      says for whom), then runs its whole batch without losing a row; Stop
//      while it waits runs nothing; an approved (vetted) write and a plain read
//      cell share DuckDB; a "duckdb:<path>" record is that file.
//  12. A notebook cell with writes allowed that holds a second statement (the
//      shapes of 9, or a PIVOT DuckDB counts as two) takes DuckDB alone and
//      runs nothing while another instance is open.
//  13. A notebook write cell waiting on an AI read names the AI assistant,
//      never itself, while it waits and when stopped.
//   (The SQLite half and the per-engine snippet / AI schema text checks are
//   in test_db_names, which every flavor builds.)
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

    // ── 6. Names read from a DuckDB file are data, never SQL ────────────────
    // Names with quotes, semicolons and comment markers, as a table name, a
    // schema name and a column name. If the tree put any of them into SQL text
    // unquoted (or quoted without doubling the quote), the statement after the
    // ';' would run against the same file and leave a table named ran<N>
    // there; the test asserts none exists and each name is listed, with its
    // own columns.
    std::printf("== [6] table, schema and column names from a DuckDB file are data, never SQL ==\n");
    {
        QTemporaryDir dir;
        check("temp dir created", dir.isValid());
        const QString path = dir.path() + QStringLiteral("/names.duckdb");
        const QString name1 = QStringLiteral("x; CREATE TABLE ran1(i INTEGER); --");
        const QString name2 = QStringLiteral("x\"; CREATE TABLE ran2(i INTEGER); --");
        const QString schema3 = QStringLiteral("main.x; CREATE TABLE ran3(i INTEGER); --");
        const QString col = QStringLiteral("c\"; CREATE TABLE ran4(i INTEGER); --");
        {
            DuckDb::Client c;
            check("vacuity: the file opens", c.open(path));
            // `x` exists, so an unquoted "DESCRIBE main.x; ..." would succeed
            // and go on to the next statement. schema3 also holds a table
            // with name1's name and other columns: each must get its own.
            const auto made = c.exec(
                QStringLiteral("CREATE TABLE x(i INTEGER); "
                               "CREATE TABLE %1(%2 INTEGER, v VARCHAR); "
                               "CREATE TABLE %3(w DOUBLE); "
                               "CREATE SCHEMA %4; CREATE TABLE %4.%1(k BIGINT, %2 DATE, z VARCHAR)")
                    .arg(SqlIdent::quote(name1), SqlIdent::quote(col), SqlIdent::quote(name2),
                         SqlIdent::quote(schema3)),
                0);
            check(qPrintable(QStringLiteral("vacuity: the tables exist (%1)").arg(made.errorMessage)),
                  made.errorMessage.isEmpty());
        }
        DbConnections::Record rec;
        rec.name = QStringLiteral("names");
        rec.driver = QStringLiteral("DUCKDB");
        rec.database = path;
        QString err;
        const auto tables = DbSchema::introspect(rec, &err);
        auto find = [&](const QString &schema, const QString &name) -> const DbSchema::Table * {
            for (const auto &t : tables)
                if (t.schema == schema && t.name == name) return &t;
            return nullptr;
        };
        std::printf("      [info] tree of the file: %d tables, error '%s'\n", int(tables.size()), qPrintable(err));
        const DbSchema::Table *t1 = find(QStringLiteral("main"), name1);
        const DbSchema::Table *t2 = find(QStringLiteral("main"), name2);
        const DbSchema::Table *t3 = find(schema3, name1);
        check("every table is listed by its own names, nothing else", err.isEmpty() && tables.size() == 4
                  && find(QStringLiteral("main"), QStringLiteral("x")) && t1 && t2 && t3);
        check("main table: its own columns, by their own names",
              t1 && t1->columns.size() == 2 && t1->columns[0].name == col
                  && t1->columns[0].type == QStringLiteral("INTEGER") && t1->columns[1].name == QStringLiteral("v"));
        check("the same name in the other schema: that table's columns",
              t3 && t3->columns.size() == 3 && t3->columns[0].name == QStringLiteral("k")
                  && t3->columns[1].name == col && t3->columns[1].type == QStringLiteral("DATE"));
        check("second name: its one column", t2 && t2->columns.size() == 1 && t2->columns[0].name == QStringLiteral("w"));
        DuckDb::Client c;
        c.open(path, nullptr, true);
        const auto rs = c.exec(QStringLiteral(
            "SELECT count(*) FROM information_schema.tables WHERE table_name LIKE 'ran%'"));
        check(qPrintable(QStringLiteral("nothing a name spells ran (tables named ran*: %1)")
                             .arg(rs.rows.isEmpty() ? rs.errorMessage : rs.rows[0].values.value(0))),
              rs.errorMessage.isEmpty() && rs.rows.size() == 1 && rs.rows[0].values.value(0) == QStringLiteral("0"));
    }

    // ── 7. The tree reads every table's columns with one query ──────────────
    // DuckDB rebuilds information_schema.columns on each query, so one query
    // per table made a file with thousands of tables take tens of seconds on
    // the GUI thread. Pinned by the number of statements, not by a clock.
    std::printf("== [7] the tree's DuckDB introspection costs the same statements for 150 or 1500 tables ==\n");
    {
        QTemporaryDir dir;
        check("temp dir created", dir.isValid());
        auto statementsFor = [&](int n, qint64 *ms, int *cols) {
            const QString path = dir.path() + QStringLiteral("/many%1.duckdb").arg(n);
            {
                DuckDb::Client c;
                c.open(path);
                QString sql = QStringLiteral("BEGIN;");
                for (int i = 0; i < n; ++i)
                    sql += QStringLiteral("CREATE TABLE t%1(a INTEGER, b VARCHAR, c DOUBLE);").arg(i);
                sql += QStringLiteral("COMMIT;");
                const auto rs = c.exec(sql, 0);
                if (!rs.errorMessage.isEmpty()) std::printf("      [info] setup: %s\n", qPrintable(rs.errorMessage));
            }
            DbConnections::Record rec;
            rec.name = QStringLiteral("many");
            rec.driver = QStringLiteral("DUCKDB");
            rec.database = path;
            QString err;
            QElapsedTimer t;
            t.start();
            const quint64 before = DuckDb::Client::statementsRun();
            const auto tables = DbSchema::introspect(rec, &err);
            const quint64 used = DuckDb::Client::statementsRun() - before;
            *ms = t.elapsed();
            *cols = 0;
            for (const auto &tb : tables) *cols += tb.columns.size();
            if (!err.isEmpty() || tables.size() != n) *cols = -1;
            return used;
        };
        qint64 msSmall = 0, msLarge = 0;
        int colsSmall = 0, colsLarge = 0;
        const quint64 small = statementsFor(150, &msSmall, &colsSmall);
        const quint64 large = statementsFor(1500, &msLarge, &colsLarge);
        std::printf("      [info] 150 tables: %llu statements, %lld ms; 1500 tables: %llu statements, %lld ms\n",
                    (unsigned long long)small, (long long)msSmall, (unsigned long long)large, (long long)msLarge);
        check("vacuity: every column of every table was read", colsSmall == 150 * 3 && colsLarge == 1500 * 3);
        check("the statement count does not grow with the number of tables", small == large);
        check("a few statements in all (list tables, read columns)", large >= 2 && large <= 4);
    }

    // ── 8. The tree's DuckDB instance for a file is locked down from the open ─
    // The file holds a view over a CSV file next to it. The tree lists the
    // view with its stored columns, but the same instance refuses to read that
    // CSV (directly or through the view), to ATTACH another file, and has
    // extension auto-install and auto-load off.
    std::printf("== [8] the tree opens a DuckDB file with external access and extension loading off ==\n");
    {
        QTemporaryDir dir;
        check("temp dir created", dir.isValid());
        const QString path = dir.path() + QStringLiteral("/stored-view.duckdb");
        const QString csv = dir.path() + QStringLiteral("/outside.csv");
        {
            QFile f(csv);
            check("vacuity: the CSV is written", f.open(QIODevice::WriteOnly) && f.write("a,b\n1,x\n") > 0);
        }
        auto sqlString = [](const QString &s) { return QString(s).replace(QLatin1Char('\''), QStringLiteral("''")); };
        {
            DuckDb::Client c;
            check("vacuity: the file opens", c.open(path));
            const auto made = c.exec(QStringLiteral("CREATE VIEW outside AS SELECT * FROM read_csv_auto('%1')")
                                         .arg(sqlString(csv)), 0);
            check(qPrintable(QStringLiteral("vacuity: the view is stored (%1)").arg(made.errorMessage)),
                  made.errorMessage.isEmpty());
            const auto read = c.exec(QStringLiteral("SELECT count(*) FROM outside"));
            check("vacuity: an unlocked instance reads the CSV through the view",
                  read.errorMessage.isEmpty() && read.rows.size() == 1 && read.rows[0].values.value(0) == "1");
        }
        DbConnections::Record rec;
        rec.name = QStringLiteral("stored-view");
        rec.driver = QStringLiteral("DUCKDB");
        rec.database = path;
        QString err;
        const auto tables = DbSchema::introspect(rec, &err);
        check(qPrintable(QStringLiteral("the view is listed with its stored columns (error '%1')").arg(err)),
              err.isEmpty() && tables.size() == 1 && tables[0].name == QStringLiteral("outside")
                  && tables[0].columns.size() == 2 && tables[0].columns[0].name == QStringLiteral("a")
                  && tables[0].columns[1].name == QStringLiteral("b"));

        DuckDb::Client c;
        QString openErr;
        check(qPrintable(QStringLiteral("the tree's instance opens (%1)").arg(openErr)),
              DbSchema::openDuckDbForIntrospection(rec, c, &openErr));
        const auto direct = c.exec(QStringLiteral("SELECT count(*) FROM read_csv_auto('%1')").arg(sqlString(csv)));
        std::printf("      [info] direct read: '%s'\n", qPrintable(direct.errorMessage));
        check("it refuses to read a file directly", !direct.errorMessage.isEmpty() && direct.rows.isEmpty());
        const auto viaView = c.exec(QStringLiteral("SELECT count(*) FROM outside"));
        check("it refuses to read the file through the stored view",
              !viaView.errorMessage.isEmpty() && viaView.rows.isEmpty());
        const QString other = dir.path() + QStringLiteral("/other.duckdb");
        const auto attach = c.exec(QStringLiteral("ATTACH '%1' AS other").arg(sqlString(other)));
        std::printf("      [info] ATTACH: '%s'\n", qPrintable(attach.errorMessage));
        check("it refuses to ATTACH another file", !attach.errorMessage.isEmpty() && !QFile::exists(other));
        const auto settings = c.exec(QStringLiteral(
            "SELECT current_setting('enable_external_access')::VARCHAR, "
            "current_setting('autoinstall_known_extensions')::VARCHAR, "
            "current_setting('autoload_known_extensions')::VARCHAR"));
        check("external access, extension auto-install and auto-load are off",
              settings.errorMessage.isEmpty() && settings.rows.size() == 1
                  && settings.rows[0].values == QStringList({"false", "false", "false"}));

        // A CSV record reads its one file to register the view, then the same
        // instance is locked down: the view is listed, nothing else is read.
        DbConnections::Record csvRec;
        csvRec.name = QStringLiteral("csv");
        csvRec.driver = QStringLiteral("DUCKDB");
        csvRec.database = csv;
        const auto csvTables = DbSchema::introspect(csvRec, &err);
        check(qPrintable(QStringLiteral("a CSV record still lists its view and columns (error '%1')").arg(err)),
              err.isEmpty() && csvTables.size() == 1 && csvTables[0].name == QStringLiteral("data")
                  && csvTables[0].columns.size() == 2 && csvTables[0].columns[1].name == QStringLiteral("b"));
        DuckDb::Client cc;
        check("the CSV record's instance opens", DbSchema::openDuckDbForIntrospection(csvRec, cc, &openErr));
        const auto csvDirect = cc.exec(QStringLiteral("SELECT count(*) FROM read_csv_auto('%1')").arg(sqlString(csv)));
        check("after registering, it refuses to read a file", !csvDirect.errorMessage.isEmpty());
    }

    // ── 9. Vetted SQL runs on DuckDB only as one statement ──────────────────
    // Text the classifier could read as one statement while DuckDB reads two:
    // a comment holding a line break engines disagree on, a backtick, a
    // Unicode space before a dollar quote, a dollar-quote tag with a non-ASCII
    // character, a NUL. Each is refused by
    // the classifier, and on DuckDB a vetted string also runs only if DuckDB's
    // own parser reads exactly one statement. The second statement would
    // leave a marker: a column named `ran` in a read's result, a table named
    // ran<N> in the written file.
    std::printf("== [9] a read, an approved write and a notebook cell run no second statement ==\n");
    {
        QTemporaryDir dir;
        check("temp dir created", dir.isValid());
        const QString A = dir.path() + QStringLiteral("/a.duckdb");
        {
            DuckDb::Client c;
            c.open(A);
            c.execOne(QStringLiteral("CREATE TABLE x(v INTEGER)"));
            c.execOne(QStringLiteral("INSERT INTO x VALUES (5)"));
            c.execOne(QStringLiteral("CREATE TABLE p(k VARCHAR, v INTEGER)"));
            c.execOne(QStringLiteral("INSERT INTO p VALUES ('a', 1), ('b', 2)"));
        }
        // Unit: execSingle refuses anything but one statement, and a NUL.
        {
            DuckDb::Client c;
            c.open(QStringLiteral(":memory:"));
            const auto two = c.execSingle(QStringLiteral("SELECT 1; CREATE TABLE q(a INT)"), 100);
            const auto seen = c.execOne(QStringLiteral(
                "SELECT count(*) FROM information_schema.tables WHERE table_name = 'q'"));
            check(qPrintable(QStringLiteral("execSingle refuses two statements and runs neither (%1)").arg(two.errorMessage)),
                  !two.errorMessage.isEmpty() && !seen.rows.isEmpty() && seen.rows[0].values.value(0) == QStringLiteral("0"));
            const auto nul = c.execSingle(QStringLiteral("SELECT 1") + QChar(0) + QStringLiteral("; CREATE TABLE q(a INT)"), 100);
            check("execSingle refuses a NUL", !nul.errorMessage.isEmpty());
            const auto one = c.execSingle(QStringLiteral("SELECT 42 AS a -- note\r\n"), 100);
            check("execSingle runs one read", one.errorMessage.isEmpty() && one.rows.size() == 1
                                                  && one.rows[0].values.value(0) == QStringLiteral("42"));
            const auto prag = c.execSingle(QStringLiteral("PRAGMA version"), 100);
            check("execSingle runs a statement that is not wrapped", prag.errorMessage.isEmpty() && prag.rows.size() == 1);
            const auto ddl = c.execSingle(QStringLiteral("CREATE TABLE z(a INT)"), 100);
            check("execSingle runs one write", ddl.errorMessage.isEmpty());
        }

        struct Shape { QString name; QString read; QString write; };
        QVector<Shape> shapes;
        const struct { const char *name; QString ch; } breaks[] = {
            {"FF", QStringLiteral("\f")}, {"VT", QStringLiteral("\v")}, {"NEL", QString(QChar(0x85))},
            {"U+2028", QString(QChar(0x2028))}, {"U+2029", QString(QChar(0x2029))},
            {"CR", QStringLiteral("\r")}, {"NUL", QString(QChar(0))}};
        int n = 0;
        auto marker = [&n]() { return QStringLiteral("CREATE TABLE ran%1(i INTEGER)").arg(++n); };
        for (const auto &b : breaks)
            shapes.append({QString::fromLatin1(b.name),
                           QStringLiteral("SELECT 1 --") + b.ch + QStringLiteral("'\n; SELECT 2 AS ran"),
                           QStringLiteral("INSERT INTO x VALUES (1) --") + b.ch + QStringLiteral("'\n; ") + marker()});
        shapes.append({QStringLiteral("backtick"), QStringLiteral("SELECT 1 `; SELECT 2 AS ran"),
                       QStringLiteral("INSERT INTO x VALUES (1) `; ") + marker()});
        const QString usp = QString(QChar(0x3000));   // a space to DuckDB, a name character to Postgres
        shapes.append({QStringLiteral("Unicode space"),
                       QStringLiteral("SELECT") + usp + QStringLiteral("$a$-- 1$a$; SELECT 2 AS ran"),
                       QStringLiteral("INSERT INTO x VALUES (length(") + usp
                           + QStringLiteral("$a$-- 1$a$)); ") + marker()});
        const QString tag = QStringLiteral("$") + QChar(0x2211) + QStringLiteral("$");
        shapes.append({QStringLiteral("dollar tag"),
                       QStringLiteral("SELECT %1 ' %1; SELECT 2 AS ran; --'").arg(tag),
                       QStringLiteral("INSERT INTO x VALUES (length(%1 ' %1)); %2; --'").arg(tag, marker())});

        DbConnections::Record mem;   // a read on DuckDB's scratch database
        mem.name = QStringLiteral("mem");
        mem.driver = QStringLiteral("DUCKDB");
        mem.database = QStringLiteral(":memory:");
        DbConnections::Record file = mem;
        file.name = QStringLiteral("a");
        file.database = A;
        auto xRows = [&]() {
            DuckDb::Client c;
            if (!c.open(A, nullptr, true)) return QStringLiteral("(no open)");
            const auto rs = c.execOne(QStringLiteral("SELECT string_agg(v::VARCHAR, ',' ORDER BY v) FROM x"));
            return rs.rows.isEmpty() ? rs.errorMessage : rs.rows[0].values.value(0);
        };
        for (const Shape &s : shapes) {
            // The SQL notebook with Allow writes off: a classified read.
            const auto off = DbConnections::runQuery(mem, s.read, 100, false);
            check(qPrintable(QStringLiteral("%1: a read (notebook, Allow writes off) is refused (%2)")
                                 .arg(s.name, off.error.left(80))),
                  !off.ok && !off.columns.contains(QStringLiteral("ran")));
            // The AI assistant's query_sql and MCP run_sql: sandboxed reads.
            DbConnections::Record sand = mem;
            sand.sandboxFilesystem = true;
            const auto sd = DbConnections::runQuery(sand, s.read, 100, false);
            check(qPrintable(QStringLiteral("%1: a sandboxed read (AI, MCP) is refused (%2)").arg(s.name, sd.error.left(80))),
                  !sd.ok && !sd.columns.contains(QStringLiteral("ran")));
            // An approved write: the approval gate, then the engine.
            const auto gate = DbConnections::classifyApprovedWrite(s.write, QStringLiteral("DUCKDB"));
            check(qPrintable(QStringLiteral("%1: the approval gate refuses the write").arg(s.name)),
                  gate.hardFail || !gate.singleStatement);
            DbConnections::Record approved = file;
            approved.sandboxFilesystem = true;   // as aiSqlRecord sets it
            const QString before = xRows();
            const auto wr = DbConnections::runQuery(approved, s.write, 100, true);
            check(qPrintable(QStringLiteral("%1: an approved write runs none of it, rows unchanged (%2)")
                                 .arg(s.name, wr.error.left(80))),
                  !wr.ok && xRows() == before);
            // The same write marked vetted, as the AI assistant's and MCP's
            // approved changes run it (DuckDB shared): still one statement only.
            approved.writeVetted = true;
            const auto vw = DbConnections::runQuery(approved, s.write, 100, true);
            check(qPrintable(QStringLiteral("%1: a vetted approved write runs none of it, rows unchanged (%2)")
                                 .arg(s.name, vw.error.left(80))),
                  !vw.ok && xRows() == before);
            // A vetted record that also carries the notebook's batch flag
            // still runs one statement only.
            approved.unvettedBatch = true;
            const auto vb = DbConnections::runQuery(approved, s.write, 100, true);
            check(qPrintable(QStringLiteral("%1: writeVetted wins over the batch flag, rows unchanged (%2)")
                                 .arg(s.name, vb.error.left(80))),
                  !vb.ok && xRows() == before);
        }
        {
            DuckDb::Client c;
            c.open(A, nullptr, true);
            const auto rs = c.execOne(QStringLiteral(
                "SELECT count(*) FROM information_schema.tables WHERE table_name LIKE 'ran%'"));
            check(qPrintable(QStringLiteral("no marker table in the file (%1)")
                                 .arg(rs.rows.isEmpty() ? rs.errorMessage : rs.rows[0].values.value(0))),
                  rs.rows.size() == 1 && rs.rows[0].values.value(0) == QStringLiteral("0"));
        }
        check(qPrintable(QStringLiteral("the file still holds only its own row (%1)").arg(xRows())),
              xRows() == QStringLiteral("5"));

        // Ordinary SQL still runs: comments with CRLF, an approved write with a
        // comment, and the notebook's own batch with Allow writes on.
        const auto okRead = DbConnections::runQuery(
            file, QStringLiteral("-- count\r\nSELECT count(*) FROM x -- done\r\n"), 100, false);
        check(qPrintable(QStringLiteral("a read with CRLF comments runs (%1)").arg(okRead.error)),
              okRead.ok && okRead.rows.size() == 1);
        DbConnections::Record approved = file;
        approved.sandboxFilesystem = true;
        const QString okWriteSql = QStringLiteral("INSERT INTO x VALUES (7) -- why\n");
        const auto okGate = DbConnections::classifyApprovedWrite(okWriteSql, QStringLiteral("DUCKDB"));
        const auto okWrite = DbConnections::runQuery(approved, okWriteSql, 100, true);
        check(qPrintable(QStringLiteral("an approved write with a comment passes the gate and runs (%1)").arg(okWrite.error)),
              okGate.singleStatement && okGate.mutation && !okGate.hardFail && okWrite.ok);
        auto countOf = [&](const char *values) {
            DuckDb::Client c;
            if (!c.open(A, nullptr, true)) return -1;
            const auto rs = c.execOne(QStringLiteral("SELECT count(*) FROM x WHERE v IN (%1)")
                                          .arg(QString::fromLatin1(values)));
            return rs.rows.isEmpty() ? -1 : rs.rows[0].values.value(0).toInt();
        };
        // DuckDB's parser expands a PIVOT with no value list into two
        // statements: refused, and the message says how to write it.
        const auto dyn = DbConnections::runQuery(file, QStringLiteral("PIVOT p ON k USING sum(v)"), 100, false);
        check(qPrintable(QStringLiteral("a PIVOT without a value list is refused with advice (%1)").arg(dyn.error)),
              !dyn.ok && dyn.error.contains(QStringLiteral("list the values with IN (...)")));
        const auto wider = DbConnections::runQuery(file, QStringLiteral("PIVOT_WIDER p ON k USING sum(v)"), 100, false);
        check(qPrintable(QStringLiteral("PIVOT_WIDER without a value list gets the same advice (%1)").arg(wider.error)),
              !wider.ok && wider.error.contains(QStringLiteral("list the values with IN (...)")));
        const auto listed = DbConnections::runQuery(
            file, QStringLiteral("PIVOT p ON k IN ('a', 'b') USING sum(v)"), 100, false);
        check(qPrintable(QStringLiteral("a PIVOT with IN (...) runs (%1)").arg(listed.error)),
              listed.ok && listed.rows.size() == 1 && listed.columns.contains(QStringLiteral("a")));

        DbConnections::Record nb = file;
        nb.unvettedBatch = true;   // the notebook with Allow writes on
        const auto batch = DbConnections::runQuery(
            nb, QStringLiteral("INSERT INTO x VALUES (8); INSERT INTO x VALUES (9)"), 100, true);
        check(qPrintable(QStringLiteral("a notebook batch with Allow writes on runs every statement (%1)").arg(xRows())),
              batch.ok && countOf("8, 9") == 2);
        DbConnections::Record notBatch = file;
        const auto two = DbConnections::runQuery(
            notBatch, QStringLiteral("INSERT INTO x VALUES (10); INSERT INTO x VALUES (11)"), 100, true);
        check(qPrintable(QStringLiteral("an approved write of two statements runs neither (%1)").arg(xRows())),
              !two.ok && countOf("10, 11") == 0);
    }

    // ── 10. One writer per file, for the tree and the notebook ─────────────
    std::printf("== [10] the DB tree reads next to a reader; the notebook's ATTACH takes the gate ==\n");
    {
        QTemporaryDir dir;
        check("temp dir created", dir.isValid());
        const QString path = dir.path() + QStringLiteral("/tree.duckdb");
        {
            DuckDb::Client c;
            c.open(path);
            c.execOne(QStringLiteral("CREATE TABLE t(v INTEGER)"));
            c.execOne(QStringLiteral("INSERT INTO t VALUES (1)"));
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
            // change holds: refused as in use, naming the holder, nothing run.
            DuckDb::Client holder;
            check("vacuity: a change holds the file",
                  holder.open(path, nullptr, false,
                              DuckDb::Client::Use{QStringLiteral("an approved change from the AI assistant"), {}, {}}));
            DbConnections::Record mem = memRecord();
            mem.usedBy = QStringLiteral("the SQL notebook");
            mem.unvettedBatch = true;   // the notebook with Allow writes on
            const auto qr = DbConnections::runQuery(
                mem, QStringLiteral("ATTACH '%1' AS x (READ_ONLY); SELECT count(*) FROM x.t").arg(path), 100, true);
            std::printf("      [info] notebook ATTACH: ok=%d kind=%s error '%s'\n", qr.ok, qPrintable(qr.errorKind),
                        qPrintable(qr.error));
            check("the notebook's ATTACH of a held file is refused as in use",
                  !qr.ok && qr.errorKind == QStringLiteral("file_in_use")
                      && qr.error.contains(QStringLiteral("an approved change from the AI assistant")));
            // Without writes allowed (the AI and MCP paths), ATTACH stays refused.
            const auto ro = DbConnections::runQuery(mem, QStringLiteral("ATTACH '%1' AS x (READ_ONLY)").arg(path), 100, false);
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
            const auto rs = c.execOne(QStringLiteral("SELECT count(*) FROM t"));
            check("nothing was lost or added", !rs.rows.isEmpty() && rs.rows[0].values[0] == QStringLiteral("1"));
        }
    }

    // ── 11. The notebook with writes allowed runs alone; vetted writes share ─
    std::printf("== [11] the notebook's write batch waits for every other DuckDB use; vetted writes do not ==\n");
    {
        QTemporaryDir dir;
        check("temp dir created", dir.isValid());
        const QString path = dir.path() + QStringLiteral("/nb.duckdb");
        {
            DuckDb::Client c;
            c.open(path);
            c.execOne(QStringLiteral("CREATE TABLE t(v INTEGER)"));
            c.execOne(QStringLiteral("INSERT INTO t VALUES (1)"));
        }
        auto rowsOf = [&]() {
            DuckDb::Client c;
            if (!c.open(path, nullptr, true)) return QStringLiteral("(busy)");
            const auto rs = c.execOne(QStringLiteral("SELECT string_agg(v::VARCHAR, ',' ORDER BY v) FROM t"));
            return rs.rows.isEmpty() ? QString() : rs.rows[0].values[0];
        };
        auto tablesNamed = [&](const QString &like) {
            DuckDb::Client c;
            if (!c.open(path, nullptr, true)) return -1;
            const auto rs = c.execOne(
                QStringLiteral("SELECT count(*) FROM information_schema.tables WHERE table_name LIKE $1"), {like});
            return rs.rows.isEmpty() ? -1 : rs.rows[0].values[0].toInt();
        };
        DbConnections::Record nbRec;   // the notebook, Allow writes on, on the file itself
        nbRec.name = QStringLiteral("nb");
        nbRec.driver = QStringLiteral("DUCKDB");
        nbRec.database = path;
        nbRec.usedBy = QStringLiteral("the SQL notebook");
        nbRec.unvettedBatch = true;
        {
            // The notebook (allowMutation, not vetted, with a token) waits for
            // a change that holds the file, then runs its whole batch; no row
            // is lost.
            auto *holder = new DuckDb::Client;
            check("vacuity: a change holds the file",
                  holder->open(path, nullptr, false, DuckDb::Client::Use{QStringLiteral("an approved change"), {}, {}}));
            auto token = std::make_shared<DbConnections::QueryInterruptToken>();
            std::atomic<bool> done{false};
            DbConnections::QueryResult qr;
            std::thread nt([&]() {
                qr = DbConnections::runQuery(
                    nbRec, QStringLiteral("INSERT INTO t VALUES (100); CREATE TABLE ran_batch(i INTEGER)"), 100, true,
                    token.get());
                done = true;
            });
            QElapsedTimer t;
            t.start();
            while (token->waitingFor().isEmpty() && !done && t.elapsed() < 10000)
                std::this_thread::sleep_for(std::chrono::milliseconds(5));
            const QString holderSeen = token->waitingFor();
            check(qPrintable(QStringLiteral("the notebook waits, told who uses DuckDB ('%1')").arg(holderSeen)),
                  !done && holderSeen == QStringLiteral("DuckDB, which an approved change is using"));
            holder->execOne(QStringLiteral("INSERT INTO t VALUES (2)"));
            delete holder;
            nt.join();
            std::printf("      [info] notebook after the wait: ok=%d error '%s'\n", qr.ok, qPrintable(qr.error));
            check("the notebook's batch ran once the change was done", qr.ok);
            check(qPrintable(QStringLiteral("no row was lost (%1)").arg(rowsOf())), rowsOf() == QStringLiteral("1,2,100"));
            check("the batch's second statement ran too", tablesNamed(QStringLiteral("ran_batch")) == 1);
        }
        {
            // Stopped while it waits: nothing runs.
            DuckDb::Client holder;
            holder.open(path, nullptr, true, DuckDb::Client::Use{QStringLiteral("the database tree"), {}, {}});
            auto token = std::make_shared<DbConnections::QueryInterruptToken>();
            DbConnections::QueryResult qr;
            std::thread nt([&]() {
                qr = DbConnections::runQuery(
                    nbRec, QStringLiteral("INSERT INTO t VALUES (7); CREATE TABLE ran_stopped(i INTEGER)"), 100, true,
                    token.get());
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
              rowsOf() == QStringLiteral("1,2,100") && tablesNamed(QStringLiteral("ran_stopped")) == 0);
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
            // The same write from the notebook (not vetted), with no token to
            // wait with: refused, named.
            const auto nb = DbConnections::runQuery(nbRec, QStringLiteral("INSERT INTO t VALUES (4)"), 100, true);
            check(qPrintable(QStringLiteral("an unvetted write that cannot wait is refused (%1: %2)").arg(nb.errorKind, nb.error)),
                  !nb.ok && nb.errorKind == QStringLiteral("file_in_use") && nb.error.contains(QStringLiteral("in use by a query")));
            // A pure read with writes allowed runs as it would without them:
            // DuckDB shared, so next to the other instance; still read-only.
            const auto rd = DbConnections::runQuery(nbRec, QStringLiteral("SELECT count(*) FROM t"), 100, true);
            check(qPrintable(QStringLiteral("a read cell with writes allowed shares DuckDB ('%1')").arg(rd.error)),
                  rd.ok && !rd.rows.isEmpty());
            const auto rdWrite = DbConnections::runQuery(
                nbRec, QStringLiteral("SELECT count(*) FROM t; INSERT INTO t VALUES (5)"), 100, true);
            check(qPrintable(QStringLiteral("a batch with a write still takes DuckDB alone (%1)").arg(rdWrite.errorKind)),
                  !rdWrite.ok && rdWrite.errorKind == QStringLiteral("file_in_use"));
            // A read cell with writes allowed on a file not created yet
            // creates it, as before, and still shares DuckDB.
            DbConnections::Record fresh = nbRec;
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
                  ok.ok && !ok.rows.isEmpty() && ok.rows[0].value(0) == QStringLiteral("4"));
        }
    }

    // ── 12. A notebook cell with writes allowed shares DuckDB only as one read ─
    // A cell with Allow writes on that holds a second statement, in any of the
    // shapes of [9], or that DuckDB's own parser counts as two statements while
    // the classifier reads one (a PIVOT without a value list), is the user's
    // own batch: it takes DuckDB alone. While another instance is open it is
    // refused (no token to wait with), and nothing of it runs. A plain read
    // cell shares DuckDB.
    std::printf("== [12] a notebook cell with Allow writes that holds a second statement takes DuckDB alone ==\n");
    {
        QTemporaryDir dir;
        check("temp dir created", dir.isValid());
        const QString A = dir.path() + QStringLiteral("/alone.duckdb");
        {
            DuckDb::Client c;
            c.open(A);
            c.execOne(QStringLiteral("CREATE TABLE x(v INTEGER)"));
            c.execOne(QStringLiteral("INSERT INTO x VALUES (5)"));
            c.execOne(QStringLiteral("CREATE TABLE p(k VARCHAR, v INTEGER)"));
            c.execOne(QStringLiteral("INSERT INTO p VALUES ('a', 1), ('b', 2)"));
        }
        // Unit: DuckDB's own statement count, without a database.
        check("statementCount: one", DuckDb::Client::statementCount(QStringLiteral("SELECT 1 -- c\r\n")) == 1);
        check("statementCount: two", DuckDb::Client::statementCount(QStringLiteral("SELECT 1; SELECT 2")) == 2);
        check("statementCount: a parse error is 0", DuckDb::Client::statementCount(QStringLiteral("SELEC 1")) == 0);
        const QString pivot = QStringLiteral("PIVOT p ON k USING sum(v)");
        const DbConnections::SqlVerdict pv = classifySql(pivot, false, false, QStringLiteral("DUCKDB"));
        check(qPrintable(QStringLiteral("vacuity: the classifier reads a PIVOT as one read, DuckDB as %1 statements")
                             .arg(DuckDb::Client::statementCount(pivot))),
              pv.singleStatement && pv.readOnly && DuckDb::Client::statementCount(pivot) == 2);

        QStringList cells, names;
        const struct { const char *name; QString ch; } breaks[] = {
            {"FF", QStringLiteral("\f")}, {"VT", QStringLiteral("\v")}, {"NEL", QString(QChar(0x85))},
            {"U+2028", QString(QChar(0x2028))}, {"U+2029", QString(QChar(0x2029))},
            {"CR", QStringLiteral("\r")}, {"NUL", QString(QChar(0))}};
        int n = 0;
        auto marker = [&n]() { return QStringLiteral("CREATE TABLE ran%1(i INTEGER)").arg(++n); };
        for (const auto &b : breaks) {
            cells << QStringLiteral("SELECT 1 --") + b.ch + QStringLiteral("'\n; ") + marker();
            names << QString::fromLatin1(b.name);
        }
        cells << QStringLiteral("SELECT 1 `; ") + marker();
        names << QStringLiteral("backtick");
        cells << QStringLiteral("SELECT") + QString(QChar(0x3000)) + QStringLiteral("$a$-- 1$a$; ") + marker();
        names << QStringLiteral("Unicode space");
        const QString tag = QStringLiteral("$") + QChar(0x2211) + QStringLiteral("$");
        cells << QStringLiteral("SELECT %1 ' %1; %2; --'").arg(tag, marker());
        names << QStringLiteral("dollar tag");
        cells << QStringLiteral("SELECT count(*) FROM x; ") + marker();
        names << QStringLiteral("plain second statement");
        cells << pivot;
        names << QStringLiteral("PIVOT without a value list");

        DbConnections::Record nb;
        nb.name = QStringLiteral("alone");
        nb.driver = QStringLiteral("DUCKDB");
        nb.database = A;
        nb.usedBy = QStringLiteral("the SQL notebook");
        nb.unvettedBatch = true;
        {
            DuckDb::Client other;   // another part of the app, DuckDB shared
            check("vacuity: another instance is open",
                  other.open(QStringLiteral(":memory:"), nullptr, false,
                             DuckDb::Client::Use{QStringLiteral("a query from the AI assistant"), {}, {}}));
            for (int i = 0; i < cells.size(); ++i) {
                const auto on = DbConnections::runQuery(nb, cells[i], 100, true);
                check(qPrintable(QStringLiteral("%1: a notebook cell with Allow writes takes DuckDB alone (%2: %3)")
                                     .arg(names[i], on.errorKind, on.error.left(80))),
                      !on.ok && on.errorKind == QStringLiteral("file_in_use")
                          && on.error.contains(QStringLiteral("a query from the AI assistant")));
            }
            const auto rd = DbConnections::runQuery(nb, QStringLiteral("SELECT count(*) FROM x"), 100, true);
            check(qPrintable(QStringLiteral("a plain read cell with Allow writes shares DuckDB (%1)").arg(rd.error)),
                  rd.ok && rd.rows.size() == 1 && rd.rows[0].value(0) == QStringLiteral("1"));
        }
        {
            DuckDb::Client c;
            c.open(A, nullptr, true);
            const auto rs = c.execOne(QStringLiteral(
                "SELECT count(*) FROM information_schema.tables WHERE table_name LIKE 'ran%'"));
            check(qPrintable(QStringLiteral("no marker table in the file (%1)")
                                 .arg(rs.rows.isEmpty() ? rs.errorMessage : rs.rows[0].values.value(0))),
                  rs.rows.size() == 1 && rs.rows[0].values.value(0) == QStringLiteral("0"));
        }
        // Alone, the user's batch runs as written (a PIVOT without a value
        // list included: the notebook with Allow writes runs every statement).
        const auto alone = DbConnections::runQuery(nb, pivot, 100, true);
        check(qPrintable(QStringLiteral("alone, a PIVOT cell with Allow writes runs (%1)").arg(alone.error)),
              alone.ok && alone.columns.contains(QStringLiteral("a")));
    }

    // ── 13. A waiting writer names who holds DuckDB, never itself ──────────
    std::printf("== [13] a notebook write cell waiting on an AI read names the AI assistant ==\n");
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
        DbConnections::Record nb = memRecord();
        nb.name = QStringLiteral("nb");
        nb.usedBy = QStringLiteral("the SQL notebook");
        nb.unvettedBatch = true;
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

    std::printf("\n=== Summary: %d passed, %d failed ===\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
