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
#include <QSet>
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

// ── F2: Indian digit grouping (lakh / crore) ────────────────────────────────
static void testIndianGrouping(const QTemporaryDir &dir) {
    std::printf("== Indian grouping 1,23,456 ==\n");
    const QString p = writeFile(dir, "inr.csv", u(
        "item,amount,rupees,hindi,mixed,western,paisa\n"
        "a,\"1,23,456\",\"₹1,23,456\",\"१,२३,४५६\",\"1,23,456\",\"1,234,567\",\"₹12,34,567.50\"\n"
        "b,\"12,34,56,789\",\"₹500\",\"१२,३४५\",\"123,456\",\"12,345\",\"₹1,000.25\"\n"
        "c,\"45,000\",\"₹10,00,000\",\"९९\",\"7\",\"999\",\"₹99.75\"\n").toUtf8());
    const QStringList r = run(p, {
        "SELECT typeof(amount), typeof(rupees), typeof(hindi), typeof(mixed), typeof(western),"
        " typeof(paisa) FROM csv LIMIT 1",
        "SELECT SUM(amount), SUM(rupees), SUM(hindi), SUM(western) FROM csv",
        "SELECT paisa FROM csv WHERE item = 'a'",
        "SELECT mixed FROM csv WHERE item = 'b'",
    });
    check("Indian-grouped columns are numeric; a mixed-style column stays text",
          r.value(0) == "integer|integer|integer|text|integer|real", r.value(0));
    check("sums read lakh/crore grouping",
          r.value(1) == "123625245|1123956|135900|1247911", r.value(1));
    check("₹12,34,567.50 reads as 1234567.5", r.value(2) == "1234567.5", r.value(2));
    check("a mixed-style column keeps its text", r.value(3) == "123,456", r.value(3));
}

// ── E6: emoji column names stay distinct and readable ───────────────────────
static void testEmojiColumnNames(const QTemporaryDir &dir) {
    std::printf("== emoji column names ==\n");
    const QString p = writeFile(dir, "emoji.csv", u(
        "😀,🙂,👍🏽,Sales 📈,👨‍👩‍👧,❤️,क्‌षेत्र,😀score\n1,2,3,4,5,6,7,8\n").toUtf8());
    const QStringList r = run(p, {
        "SELECT group_concat(name, ',') FROM pragma_table_info('csv')",
        "SELECT \"u1F600\" + \"u1F642\" FROM csv",
    });
    check("emoji names are code points, not underscores",
          r.value(0) == u("u1F600,u1F642,u1F44D_u1F3FD,Sales_u1F4C8,u1F468_u1F469_u1F467,u2764,"
                          "क्‌षेत्र,u1F600_score"),
          r.value(0));
    check("😀 and 🙂 are separate, queryable columns", r.value(1) == "3", r.value(1));
}

// ── Review L7: only emoji get a code point; other symbols stay '_' ──────────
// The rule the app used before emoji names, kept here to compare against.
static QString oldSanitize(const QString &raw) {
    QString out;
    for (QChar c : raw) out += (c.isLetterOrNumber() || c == '_') ? c : QChar('_');
    if (out.isEmpty()) return QStringLiteral("col");
    if (out[0].isDigit()) out = QStringLiteral("col_") + out;
    return out;
}

static void testSymbolColumnNames(const QTemporaryDir &dir) {
    std::printf("== symbol column names as before ==\n");
    const QStringList names = {u("Price (€)"), u("Customer’s name"), u("Temp °C"), u("Amount £"),
                               u("Notes—x"), u("Rate ‰"), u("Size ≤ 5"), u("¿Qué?"),
                               u("Total → net"), u("α·β"), u("x²"), u("“quoted”"),
                               u("Item • list"), u("Price ¥ ₹ $")};
    QString header, row;
    for (const QString &n : names) {
        header += (header.isEmpty() ? "" : ",") + QString("\"%1\"").arg(n);
        row += row.isEmpty() ? "1" : ",1";
    }
    const QString p = writeFile(dir, "symbols.csv", (header + "\n" + row + "\n").toUtf8());
    const QStringList got =
        one(p, "SELECT group_concat(name, '|') FROM pragma_table_info('csv')").split('|');
    QStringList want;
    QSet<QString> used;
    for (const QString &n : names) {
        QString w = oldSanitize(n), base = w;
        for (int k = 2; used.contains(w.toLower()); ++k) w = QString("%1_%2").arg(base).arg(k);
        used.insert(w.toLower());
        want << w;
    }
    for (int i = 0; i < names.size(); ++i)
        check(QString("%1 is named %2 as before").arg(names[i], want[i]).toUtf8().constData(),
              got.value(i) == want[i], got.value(i));
    // Hindi letters and marks kept, emoji readable, no two names alike.
    const QString p2 = writeFile(dir, "mixed.csv", u(
        "नाम (₹),😀 €,€ 😀,🇮🇳 total,#️⃣,© note,Ⓜ x\n1,2,3,4,5,6,7\n").toUtf8());
    const QString cols = one(p2, "SELECT group_concat(name, '|') FROM pragma_table_info('csv')");
    check("Hindi kept, emoji as code points, symbols as _",
          cols == u("नाम____|u1F600__|__u1F600|u1F1EE_u1F1F3_total|_u20E3|uA9_note|u24C2_x"),
          cols);
    QSet<QString> distinct;
    for (const QString &c : cols.split('|')) distinct.insert(c.toLower());
    check("no two column names collide", distinct.size() == cols.split('|').size(), cols);
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    setvbuf(stdout, nullptr, _IONBF, 0);
    QTemporaryDir dir;
    testHindiColumns(dir);
    testAsciiUnchanged(dir);
    testIndianGrouping(dir);
    testEmojiColumnNames(dir);
    testSymbolColumnNames(dir);
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
