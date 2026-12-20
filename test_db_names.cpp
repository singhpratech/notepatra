// SPDX-License-Identifier: GPL-3.0-or-later
//
// Names read from a database, in the database tree, on every flavor (no
// DuckDB needed, so Lite builds and runs it on all four CI platforms):
//
//   1. SQLite: tables and columns whose names hold quotes, semicolons,
//      brackets, backticks and comment markers are listed with their own
//      names, columns and key; nothing they spell runs.
//   2. The tree's "Copy SELECT" / "Sample 10 rows" snippets quote each part
//      for the engine: double quotes (quote doubled) for DuckDB, SQLite,
//      PostgreSQL and ODBC, backticks (doubled) for MySQL.
//   3. The "Send schema to AI" text quotes the names the same way and keeps
//      every name and type on its line: control characters and line
//      separators become one space, so a name or a type (a multi-line ENUM,
//      say) cannot start a line of its own.
//
// The DuckDB half (table, schema and column names in a DuckDB file, the
// one-query introspection, the lockdown of the tree's DuckDB instance) is in
// test_db_query_runner, which only a Full tree builds.

#include "dbconnections.h"
#include "dbtree.h"
#include "sql_ident.h"

#include <QCoreApplication>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QString>
#include <QStringList>
#include <QTemporaryDir>

#include <cstdio>

static int g_pass = 0, g_fail = 0;
static void check(const char *label, bool ok) {
    if (ok) { ++g_pass; std::printf("  [PASS] %s\n", label); }
    else    { ++g_fail; std::printf("  [FAIL] %s\n", label); }
    std::fflush(stdout);
}

// A printable form of a string for the log: control characters as \xNN.
static QString shown(const QString &s) {
    QString o;
    for (const QChar ch : s) {
        if (ch.unicode() < 0x20 || (ch.unicode() >= 0x7f && ch.unicode() < 0xa0) || ch.unicode() == 0x2028
            || ch.unicode() == 0x2029)
            o += QStringLiteral("\\x%1").arg(ch.unicode(), 2, 16, QLatin1Char('0'));
        else
            o += ch;
    }
    return o;
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    setvbuf(stdout, nullptr, _IONBF, 0);
    // Nothing here should touch the user's config; keep it off the real one
    // if anything does (QStandardPaths reads these on each platform).
    QTemporaryDir home;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", (home.path() + "/.config").toUtf8());
    qputenv("XDG_DATA_HOME", (home.path() + "/.local/share").toUtf8());
    qputenv("APPDATA", (home.path() + "/AppData").toUtf8());
    qputenv("LOCALAPPDATA", (home.path() + "/AppData/Local").toUtf8());
    qputenv("USERPROFILE", home.path().toUtf8());

    // ── 1. SQLite names are read as names ────────────────────────────────
    std::printf("== [1] SQLite: names with quotes, semicolons and comment markers are read as names ==\n");
    {
        QTemporaryDir dir;
        check("temp dir created", dir.isValid());
        const QString path = dir.path() + QStringLiteral("/names.sqlite");
        const QString odd = QStringLiteral("a'b\"c; CREATE TABLE ran1(i INTEGER); --[d]`e`");
        const QString oddCol = QStringLiteral("k'); CREATE TABLE ran2(i INTEGER); --\"");
        {
            QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("names-setup"));
            db.setDatabaseName(path);
            check("vacuity: SQLite file opens", db.open());
            QSqlQuery q(db);
            check("vacuity: keep created", q.exec(QStringLiteral("CREATE TABLE keep(v INTEGER)")));
            check("vacuity: the table with the odd names is created",
                  q.exec(QStringLiteral("CREATE TABLE %1(%2 INTEGER PRIMARY KEY, w TEXT)")
                             .arg(SqlIdent::quote(odd), SqlIdent::quote(oddCol))));
            q.finish();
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
        QStringList names;
        for (const auto &t : tables) {
            names << t.name;
            if (t.name == odd) found = &t;
            if (t.name == QStringLiteral("keep")) keep = true;
        }
        std::printf("      [info] SQLite tree: %d tables (%s), error '%s'\n", int(tables.size()),
                    qPrintable(names.join(QStringLiteral(" | "))), qPrintable(err));
        check("the odd name is shown as it is", err.isEmpty() && found);
        check("its columns and key are read by their own names",
              found && found->keysKnown && found->columns.size() == 2 && found->columns[0].name == oddCol
                  && found->columns[0].primaryKey && found->columns[1].name == QStringLiteral("w"));
        check("nothing else ran: keep and the odd table, no other", keep && tables.size() == 2);
    }

    // ── 2. Snippets quote each part for the engine ───────────────────────
    std::printf("== [2] the tree's SELECT snippets quote each part for the engine ==\n");
    {
        struct Case { const char *driver; const char *schema; const char *name; int limit; const char *want; };
        const Case cases[] = {
            {"DUCKDB", "main", "a\"b; x", 10, "SELECT * FROM \"main\".\"a\"\"b; x\" LIMIT 10"},
            {"QSQLITE", "main", "t'1", 0, "SELECT * FROM \"main\".\"t'1\""},
            {"QPSQL", "public", "My Table", 10, "SELECT * FROM \"public\".\"My Table\" LIMIT 10"},
            {"QMYSQL", "db", "a`b", 0, "SELECT * FROM `db`.`a``b`"},
            {"QMYSQL", "", "a\"b", 0, "SELECT * FROM `a\"b`"},
            // ODBC can be SQL Server, PostgreSQL, Oracle, ...: standard quotes.
            {"QODBC", "dbo", "a]b\"c", 0, "SELECT * FROM \"dbo\".\"a]b\"\"c\""},
            {"QODBC", "", "[x]", 5, "SELECT * FROM \"[x]\" LIMIT 5"},
        };
        for (const Case &c : cases) {
            const QString got = DbSchema::selectSnippet(QString::fromUtf8(c.driver), QString::fromUtf8(c.schema),
                                                        QString::fromUtf8(c.name), c.limit);
            check(qPrintable(QStringLiteral("%1: %2").arg(QString::fromUtf8(c.driver), got)),
                  got == QString::fromUtf8(c.want));
        }
    }

    // ── 3. The AI schema text ────────────────────────────────────────────
    std::printf("== [3] the AI schema text quotes names and keeps each on its line ==\n");
    {
        check("names quoted for the engine",
              DbSchema::schemaText(QStringLiteral("c"), QStringLiteral("QPSQL"), QStringLiteral("public"),
                                   QStringLiteral("T"), {{QStringLiteral("x\"y"), QStringLiteral("int")}})
                  == QStringLiteral("Database connection: c\nTable: \"public\".\"T\"\nColumns: \"x\"\"y\" int\n"));
        check("ODBC names in standard quotes",
              DbSchema::schemaText(QStringLiteral("c"), QStringLiteral("QODBC"), QStringLiteral("dbo"),
                                   QStringLiteral("T"), {{QStringLiteral("a]b"), QStringLiteral("int")}})
                  == QStringLiteral("Database connection: c\nTable: \"dbo\".\"T\"\nColumns: \"a]b\" int\n"));

        // The connection name is the user's, but it is on one line too.
        const QString named = DbSchema::schemaText(
            QStringLiteral("sales\nTable: other") + QChar(0x2029) + QStringLiteral("db"),
            QStringLiteral("QSQLITE"), QString(), QStringLiteral("t"), {{QStringLiteral("a"), QStringLiteral("INT")}});
        check(qPrintable(QStringLiteral("the connection name is on one line (%1)").arg(shown(named))),
              named == QStringLiteral("Database connection: sales Table: other db\nTable: \"t\"\n"
                                      "Columns: \"a\" INT\n"));

        // A multi-line ENUM type, a column name with CR LF and a tab, a
        // table name with a NEL (C1 control) and a Unicode line separator.
        const QString text = DbSchema::schemaText(
            QStringLiteral("c"), QStringLiteral("DUCKDB"), QStringLiteral("main"),
            QStringLiteral("t") + QChar(0x85) + QStringLiteral("Table: evil") + QChar(0x2028) + QStringLiteral("x"),
            {{QStringLiteral("status"), QStringLiteral("ENUM('ok', 'a\"b\nTable: evil')")},
             {QStringLiteral("n\r\n\tColumns: x"), QStringLiteral("INTEGER")}});
        std::printf("      [info] text: %s\n", qPrintable(shown(text)));
        const QStringList lines = text.split(QLatin1Char('\n'));
        check("exactly three lines", lines.size() == 4 && lines[3].isEmpty());
        check("each line is the one it should be",
              lines.size() == 4 && lines[0] == QStringLiteral("Database connection: c")
                  && lines[1].startsWith(QStringLiteral("Table: ")) && lines[2].startsWith(QStringLiteral("Columns: ")));
        check("the table name is on one line, each break one space",
              lines.size() == 4 && lines[1] == QStringLiteral("Table: \"main\".\"t Table: evil x\""));
        check("the ENUM type and the column name are on one line, each run of breaks one space",
              lines.size() == 4
                  && lines[2] == QStringLiteral("Columns: \"status\" ENUM('ok', 'a\"b Table: evil'), "
                                                "\"n Columns: x\" INTEGER"));
        bool noControl = true;
        for (const QChar ch : text)
            if (ch != QLatin1Char('\n') && (ch.category() == QChar::Other_Control || ch.unicode() == 0x2028))
                noControl = false;
        check("no control character but the three line ends", noControl);

        // End to end on SQLite: a table and a column whose names hold line
        // breaks reach the schema text on one line each.
        QTemporaryDir dir;
        const QString path = dir.path() + QStringLiteral("/lines.sqlite");
        const QString tname = QStringLiteral("t\nTable: evil");
        const QString cname = QStringLiteral("c\r\nColumns: evil");
        {
            QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("lines-setup"));
            db.setDatabaseName(path);
            check("vacuity: SQLite file opens", db.open());
            QSqlQuery q(db);
            check("vacuity: the table is created",
                  q.exec(QStringLiteral("CREATE TABLE %1(%2 TEXT)").arg(SqlIdent::quote(tname), SqlIdent::quote(cname))));
            q.finish();
            db.close();
        }
        QSqlDatabase::removeDatabase(QStringLiteral("lines-setup"));
        DbConnections::Record rec;
        rec.name = QStringLiteral("lines");
        rec.driver = QStringLiteral("QSQLITE");
        rec.database = path;
        QString err;
        const auto tables = DbSchema::introspect(rec, &err);
        check("vacuity: the table is read with its column", err.isEmpty() && tables.size() == 1
                  && tables[0].name == tname && tables[0].columns.size() == 1
                  && tables[0].columns[0].name == cname);
        if (tables.size() == 1) {
            QVector<QPair<QString, QString>> cols;
            for (const auto &col : tables[0].columns) cols.append(qMakePair(col.name, col.type));
            const QString t = DbSchema::schemaText(rec.name, rec.driver, tables[0].schema, tables[0].name, cols);
            std::printf("      [info] text: %s\n", qPrintable(shown(t)));
            check("SQLite names reach the schema text on one line each",
                  t == QStringLiteral("Database connection: lines\nTable: \"main\".\"t Table: evil\"\n"
                                      "Columns: \"c Columns: evil\" TEXT\n"));
        }
    }

    std::printf("\n=== Summary: %d passed, %d failed ===\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
