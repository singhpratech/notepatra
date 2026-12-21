// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef SQL_IDENT_H
#define SQL_IDENT_H

#include <QString>

// The one way SQL text is built from a name that came out of a database or a
// file (a table, schema or column name): always quoted, the quote character
// doubled inside, one part at a time. Header-only so every target that builds
// SQL (the app, the DuckDB wrapper alone in test_duckdb) uses the same code.
namespace SqlIdent {

// Standard SQL quoting: "name", with " written as "". DuckDB, SQLite,
// PostgreSQL and most ODBC sources read it.
inline QString quote(const QString &name) {
    QString out = name;
    out.replace(QLatin1Char('"'), QLatin1String("\"\""));
    return QLatin1Char('"') + out + QLatin1Char('"');
}

// Quoted for the connection's engine (a DbConnections::Record driver name):
// MySQL `name` (` doubled), everything else "name". An ODBC connection can
// reach any engine, so it gets the standard double quotes, which PostgreSQL,
// Oracle and SQL Server (with its default QUOTED_IDENTIFIER ON) all read.
inline QString quoteFor(const QString &name, const QString &driver) {
    if (driver == QLatin1String("QMYSQL")) {
        QString out = name;
        out.replace(QLatin1Char('`'), QLatin1String("``"));
        return QLatin1Char('`') + out + QLatin1Char('`');
    }
    return quote(name);
}

// schema.name with each part quoted; no schema part when `schema` is empty.
inline QString qualifiedFor(const QString &schema, const QString &name, const QString &driver) {
    return schema.isEmpty() ? quoteFor(name, driver)
                            : quoteFor(schema, driver) + QLatin1Char('.') + quoteFor(name, driver);
}

} // namespace SqlIdent

#endif
