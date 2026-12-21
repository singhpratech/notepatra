// SPDX-License-Identifier: GPL-3.0-or-later
//
// CSV analyst with Hindi data: column names keep their vowel signs and
// viramas (नाम was loaded as न_म, so SELECT "नाम" silently returned the
// literal string), and Devanagari digits (१२०) are numbers. ASCII data must
// be typed exactly as before.

#include "csvanalyst.h"

#include <QCoreApplication>
#include <QFile>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QStringList>
#include <QTemporaryDir>
#include <QVariant>

#include <cstdio>

static int g_pass = 0, g_fail = 0;

static void check(const char *what, bool ok, const QString &detail = QString()) {
    if (ok) { std::printf("  [PASS] %s\n", what); ++g_pass; }
    else {
        std::printf("  [FAIL] %s  %s\n", what, detail.toUtf8().constData());
        ++g_fail;
    }
}

static QString writeFile(const QTemporaryDir &dir, const QString &name, const QByteArray &body) {
    const QString path = dir.filePath(name);
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly)) return QString();
    f.write(body);
    return path;
}

// Loads `path`, runs each SQL and returns the first row (columns joined by '|').
// A failed load / query yields "ERROR: ...".
static QStringList run(const QString &path, const QStringList &sqls) {
    QStringList out;
    QString cname, err;
    bool truncated = false;
    if (!CsvAnalyst::loadIntoSqlite(path, 250000, &cname, &truncated, &err)) {
        for (int i = 0; i < sqls.size(); ++i) out << QStringLiteral("ERROR: load: ") + err;
        return out;
    }
    {
        QSqlDatabase db = QSqlDatabase::database(cname);
        for (const QString &sql : sqls) {
            QSqlQuery q(db);
            if (!q.exec(sql)) { out << QStringLiteral("ERROR: ") + q.lastError().text(); continue; }
            if (!q.next()) { out << QStringLiteral("(no rows)"); continue; }
            QStringList cols;
            for (int i = 0; i < q.record().count(); ++i) cols << q.value(i).toString();
            out << cols.join(QLatin1Char('|'));
        }
    }
    QSqlDatabase::removeDatabase(cname);
    return out;
}

static QString one(const QString &path, const QString &sql) { return run(path, {sql}).value(0); }

static QString u(const char *s) { return QString::fromUtf8(s); }

// ── Fix 10: Hindi column names and Devanagari digits ─────────────────────────
static void testHindiColumns(const QTemporaryDir &dir) {
    std::printf("== Hindi headers and Devanagari digits ==\n");
    const QString p = writeFile(dir, "hi.csv",
        u("नाम,उम्र,शहर,क्ष‌ेत्र\nराम,२५,दिल्ली,उत्तर\nसीता,३०,पटना,पूर्व\nगीता,१२०,मुंबई,पश्चिम\n").toUtf8());
    const QStringList r = run(p, {
        u("SELECT \"नाम\" FROM csv WHERE \"शहर\" = 'पटना'"),
        u("SELECT name FROM pragma_table_info('csv') ORDER BY cid LIMIT 1"),
        u("SELECT SUM(\"उम्र\"), typeof(\"उम्र\") FROM csv"),
        u("SELECT \"नाम\" FROM csv ORDER BY \"उम्र\" DESC LIMIT 1"),
        u("SELECT name FROM pragma_table_info('csv') WHERE cid = 3"),
    });
    check("SELECT \"नाम\" returns the column value", r.value(0) == u("सीता"), r.value(0));
    check("column name keeps its vowel sign", r.value(1) == u("नाम"), r.value(1));
    check("Devanagari digits sum as numbers", r.value(2) == "175|integer", r.value(2));
    check("ORDER BY a Devanagari-digit column is numeric", r.value(3) == u("गीता"), r.value(3));
    check("ZWNJ kept inside a column name", r.value(4) == u("क्ष‌ेत्र"), r.value(4));
}

// ASCII typing must not move.
static void testAsciiUnchanged(const QTemporaryDir &dir) {
    std::printf("== ASCII typing unchanged ==\n");
    const QString p = writeFile(dir, "ascii.csv",
        "id,price,code,flag,when,label\n"
        "1,1.5,007,true,2026-01-05,a-b\n"
        "2,2.25,012,false,2026-02-06,c d\n");
    const QStringList r = run(p, {
        "SELECT typeof(id), typeof(price), typeof(code), typeof(flag), typeof(\"when\"), typeof(label) FROM csv LIMIT 1",
        "SELECT name FROM pragma_table_info('csv') ORDER BY cid",
    });
    check("ASCII column types", r.value(0) == "integer|real|integer|text|text|text", r.value(0));
    const QString p2 = writeFile(dir, "names.csv", "Unit Price,a-b,9lives\n1,2,3\n");
    const QStringList cols = run(p2, {"SELECT group_concat(name, ',') FROM pragma_table_info('csv')"});
    check("ASCII names sanitized as before", cols.value(0) == "Unit_Price,a_b,col_9lives", cols.value(0));
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    setvbuf(stdout, nullptr, _IONBF, 0);
    QTemporaryDir dir;
    testHindiColumns(dir);
    testAsciiUnchanged(dir);
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
