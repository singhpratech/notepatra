#include "src/duckdb_client.h"

#include <QFile>
#include <QTemporaryFile>
#include <QString>
#include <cstdio>
#include <cstdlib>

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

    std::printf("test_duckdb: all assertions passed\n");
    return 0;
}
