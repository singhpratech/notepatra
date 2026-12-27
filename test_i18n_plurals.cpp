// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_i18n_plurals — the singular/plural string pairs that became one %n
// message (v0.1.139) still render exactly the old English (except the
// hit/file summaries marked "Intended English changes" below, which now
// read "1 hit in 1 file" where the old text said "1 hits" or "hit(s)").
//
// Each case below holds the OLD expression (two strings chosen by the count,
// as the code had it) and the NEW one (one tr("... %n ...", nullptr, n)
// message), and compares them under English for counts 0, 1, 2 and 5 (both
// counts for the two-count messages, signed deltas where the code has them).
// English plural forms come from notepatra_en.qm, which UiLanguage::install
// puts under every language: without it the new text would read "1 file(s)"
// and every case fails. The source check makes sure each new message is the
// one in the code and the old pair is gone, so the table cannot drift from
// src/ unnoticed.

#include "ui_language.h"

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QProcess>
#include <QStringList>
#include <QTemporaryDir>
#include <QtTest>

#include <cstdlib>
#include <functional>

namespace {

QString t(const char *ctx, const char *src, int n, const char *disambiguation = nullptr) {
    return QCoreApplication::translate(ctx, src, disambiguation, n);
}
QString t(const char *ctx, const char *src) { return QCoreApplication::translate(ctx, src); }
QString pick(int n, const char *one, const char *many) {
    return QString::fromUtf8(n == 1 ? one : many);
}

const QList<int> kCounts{0, 1, 2, 5};
const QList<int> kDeltas{1, 2, 5, -1, -2, -5};

struct Case {
    const char *name;
    const char *file;               // src/... that must hold the new message
    QStringList present;            // literal fragments of the new code
    QStringList absent;             // literal fragments of the old pair
    std::function<QStringList()> oldText, newText;
};

QString readSource(const char *rel) {
    QFile f(QStringLiteral(NOTEPATRA_SOURCE_DIR "/") + QLatin1String(rel));
    if (!f.open(QIODevice::ReadOnly)) return QString();
    return QString::fromUtf8(f.readAll());
}

QList<Case> cases() {
    QList<Case> out;
    auto overCounts = [](std::function<QString(int)> f) {
        return [f]() { QStringList r; for (int n : kCounts) r << f(n); return r; };
    };
    auto overGrid = [](std::function<QString(int, int)> f) {
        return [f]() {
            QStringList r;
            for (int a : kCounts) for (int b : kCounts) r << f(a, b);
            return r;
        };
    };

    out << Case{"aipanel models", "src/aipanel.cpp",
                {"Ollama: %n model(s) detected · using %1"}, {"Ollama: %1 models detected"},
                overCounts([](int n) {
                    return pick(n, "Ollama: %1 model detected · using %2",
                                "Ollama: %1 models detected · using %2").arg(n).arg("llama3:8b");
                }),
                overCounts([](int n) {
                    return t("AIPanel", "Ollama: %n model(s) detected · using %1", n).arg("llama3:8b");
                })};
    out << Case{"aipanel redacted", "src/aipanel.cpp",
                {"⚠ Redacted %n credential(s) from outgoing prompt"}, {"⚠ Redacted %1 credentials"},
                overCounts([](int n) {
                    return pick(n, "⚠ Redacted %1 credential from outgoing prompt — rotate any real secrets",
                                "⚠ Redacted %1 credentials from outgoing prompt — rotate any real secrets").arg(n);
                }),
                overCounts([](int n) {
                    return t("AIPanel", "⚠ Redacted %n credential(s) from outgoing prompt — rotate any real secrets", n);
                })};
    out << Case{"aipanel connections", "src/aipanel.cpp",
                {"  <b>%n conn(s)</b>"}, {"  <b>%1 conns</b>"},
                overCounts([](int n) {
                    return pick(n, "<img src=':/icons/database.svg' width='13' height='13' style='vertical-align:middle;'>  <b>%1 conn</b>",
                                "<img src=':/icons/database.svg' width='13' height='13' style='vertical-align:middle;'>  <b>%1 conns</b>").arg(n);
                }),
                overCounts([](int n) {
                    return t("AIPanel", "<img src=':/icons/database.svg' width='13' height='13' style='vertical-align:middle;'>  <b>%n conn(s)</b>", n);
                })};
    out << Case{"dbconnections delete all", "src/dbconnections.cpp",
                {"You are about to delete <b>all %n</b> saved database "}, {"\"connections. The saved-connections"},
                overCounts([](int n) {
                    return pick(n, "You are about to delete <b>all %1</b> saved database connection. The saved-connections file will be wiped.",
                                "You are about to delete <b>all %1</b> saved database connections. The saved-connections file will be wiped.").arg(n);
                }),
                overCounts([](int n) {
                    return t("DbConnectionsDialog", "You are about to delete <b>all %n</b> saved database connection(s). The saved-connections file will be wiped.", n);
                })};
    out << Case{"dbconnections remove", "src/dbconnections.cpp",
                {"You are about to remove <b>%n</b> saved database "}, {"\"connections (was %2, now %3)"},
                overCounts([](int n) {
                    return pick(n, "You are about to remove <b>%1</b> saved database connection (was %2, now %3). The change writes immediately to disk.",
                                "You are about to remove <b>%1</b> saved database connections (was %2, now %3). The change writes immediately to disk.")
                        .arg(n).arg(n + 4).arg(4);
                }),
                overCounts([](int n) {
                    return t("DbConnectionsDialog", "You are about to remove <b>%n</b> saved database connection(s) (was %1, now %2). The change writes immediately to disk.", n)
                        .arg(n + 4).arg(4);
                })};
    out << Case{"diagram parsed clean", "src/diagram/diagram_editor.cpp",
                {"%1 · %2 · parsed clean", "%n node(s)", "%n edge(s)"}, {"%1 nodes · %2 edges"},
                overGrid([](int nodes, int edges) {
                    const char *f = nodes == 1 ? (edges == 1 ? "%1 node · %2 edge · parsed clean" : "%1 node · %2 edges · parsed clean")
                                               : (edges == 1 ? "%1 nodes · %2 edge · parsed clean" : "%1 nodes · %2 edges · parsed clean");
                    return QString::fromUtf8(f).arg(nodes).arg(edges);
                }),
                overGrid([](int nodes, int edges) {
                    return t("DiagramEditor", "%1 · %2 · parsed clean")
                        .arg(t("DiagramEditor", "%n node(s)", nodes), t("DiagramEditor", "%n edge(s)", edges));
                })};
    out << Case{"diagram parse error", "src/diagram/diagram_editor.cpp",
                {"%1 · (%n node(s))"}, {"%1 · (%2 nodes)"},
                overCounts([](int n) {
                    return pick(n, "%1 · (%2 node)", "%1 · (%2 nodes)").arg("line 3: unknown shape 'blob'").arg(n);
                }),
                overCounts([](int n) {
                    return t("DiagramEditor", "%1 · (%n node(s))", n).arg("line 3: unknown shape 'blob'");
                })};
    out << Case{"find/replace all", "src/findreplace.cpp",
                {"Replace All: %n occurrence(s) replaced"}, {"Replace All: %1 occurrences replaced"},
                overCounts([](int n) {
                    return pick(n, "Replace All: %1 occurrence replaced", "Replace All: %1 occurrences replaced").arg(n);
                }),
                overCounts([](int n) { return t("FindReplaceDialog", "Replace All: %n occurrence(s) replaced", n); })};
    struct Fmt { const char *one, *many, *now; };
    for (const Fmt &f : {Fmt{"%1%2 comma", "%1%2 commas", "%n comma(s)"},
                         Fmt{"%1%2 brace", "%1%2 braces", "%n brace(s)"},
                         Fmt{"%1%2 bracket", "%1%2 brackets", "%n bracket(s)"},
                         Fmt{"%1%2 quote", "%1%2 quotes", "%n quote(s)"},
                         Fmt{"%1%2 colon", "%1%2 colons", "%n colon(s)"}}) {
        out << Case{f.now, "src/fmtpanel.cpp", {QStringLiteral("tr(\"") + QString::fromUtf8(f.now)},
                    {QString::fromUtf8(f.many)},
                    [f]() {
                        QStringList r;
                        for (int d : kDeltas) {
                            const QString sign = d > 0 ? "+" : "−";
                            r << pick(qAbs(d), f.one, f.many).arg(sign).arg(qAbs(d));
                        }
                        return r;
                    },
                    [f]() {
                        QStringList r;
                        for (int d : kDeltas)
                            r << QString(d > 0 ? "+" : "−") + t("FormatterPanel", f.now, qAbs(d));
                        return r;
                    }};
    }
    out << Case{"fmtpanel single quotes", "src/fmtpanel.cpp",
                {"+%n single quote(s)"}, {"+%1 single quotes"},
                overCounts([](int n) { return pick(n, "+%1 single quote", "+%1 single quotes").arg(n); }),
                overCounts([](int n) { return t("FormatterPanel", "+%n single quote(s)", n); })};
    out << Case{"inline edit lines", "src/inlineedit.cpp",
                {"%1 · %n line(s)"}, {"%1 · %2 lines"},
                overCounts([](int n) { return pick(n, "%1 · %2 line", "%1 · %2 lines").arg("Python").arg(n); }),
                overCounts([](int n) { return t("InlineEditDialog", "%1 · %n line(s)", n).arg("Python"); })};
    // Intended English changes (v0.1.139): these used to read "1 hits in 1
    // file" / "1 hit(s) in 2 file(s)"; each count is now its own %n message
    // inside a "%1 in %2" wrapper, so the expected text is the corrected
    // English: "1 hit in 1 file", "2 hits in 1 file", "1 hit in 2 files".
    auto counted = [](int n, const char *one, const char *many) {
        return QString::fromUtf8(n == 1 ? one : many).arg(n);
    };
    out << Case{"project search summary", "src/projectsearch.cpp",
                {"\"%1 in %2\"", "%n hit(s)", "%n file(s)"}, {"%1 hits in %n file(s)", "%1 hits in %2 files"},
                overGrid([counted](int hits, int files) {
                    if (hits == 0) return QString("no hits");
                    return counted(hits, "%1 hit", "%1 hits") + " in " + counted(files, "%1 file", "%1 files");
                }),
                overGrid([](int hits, int files) {
                    if (hits == 0) return t("ProjectSearch", "no hits");
                    return t("ProjectSearch", "%1 in %2", 0, "search hit summary: %1 = N hit(s), %2 = M file(s)")
                        .arg(t("ProjectSearch", "%n hit(s)", hits), t("ProjectSearch", "%n file(s)", files));
                })};
    // Project Search totals and the all-open apply_edit card: every count is
    // its own %n message, so "1 match across 1 file", never "1 matches".
    auto psM = [](int n) { return t("ProjectSearch", "%n match(es)", n); };
    auto psF = [](int n) { return t("ProjectSearch", "%n file(s)", n); };
    out << Case{"project search done", "src/projectsearch.cpp",
                {"\"✓ %1 across %n file(s) · scanned %2, %3 lines in %4.\"", "\"%n match(es)\""},
                {"✓ %1 matches across", "scanned %2 files"},
                overGrid([counted](int m, int f) {
                    return "✓ " + counted(m, "%1 match", "%1 matches") + " across "
                           + counted(f, "%1 file", "%1 files") + " · scanned "
                           + counted(m, "%1 file", "%1 files") + ", 400 lines in 0.2 s.";
                }),
                overGrid([psM, psF](int m, int f) {
                    return t("ProjectSearch", "✓ %1 across %n file(s) · scanned %2, %3 lines in %4.", f)
                        .arg(psM(m), psF(m), "400", "0.2 s");
                })};
    out << Case{"project search stopped", "src/projectsearch.cpp",
                {"\"⏸ Stopped at user request — showing %1 across \""}, {"showing %1 matches across"},
                overGrid([counted](int m, int f) {
                    return "⏸ Stopped at user request — showing " + counted(m, "%1 match", "%1 matches")
                           + " across " + counted(f, "%1 file", "%1 files")
                           + " · 400 lines scanned · 0.2 s. Search again to see more results.";
                }),
                overGrid([psM](int m, int f) {
                    return t("ProjectSearch", "⏸ Stopped at user request — showing %1 across %n file(s) · "
                                              "%2 lines scanned · %3. Search again to see more results.", f)
                        .arg(psM(m), "400", "0.2 s");
                })};
    out << Case{"project search none", "src/projectsearch.cpp",
                {"\"No matches — scanned %n file(s), %1 lines in %2.\""}, {"No matches — scanned %1 files"},
                overCounts([counted](int f) {
                    return "No matches — scanned " + counted(f, "%1 file", "%1 files") + ", 400 lines in 0.2 s.";
                }),
                overCounts([](int f) {
                    return t("ProjectSearch", "No matches — scanned %n file(s), %1 lines in %2.", f).arg("400", "0.2 s");
                })};
    out << Case{"project search checkpoint", "src/projectsearch.cpp",
                {"\"<b>Found %1 across %n file(s).</b>\""}, {"Found %1 matches across %n file(s)"},
                overGrid([counted](int m, int f) {
                    return "<b>Found " + counted(m, "%1 match", "%1 matches") + " across "
                           + counted(f, "%1 file", "%1 files") + ".</b>";
                }),
                overGrid([psM](int m, int f) {
                    return t("ProjectSearch", "<b>Found %1 across %n file(s).</b>", f).arg(psM(m));
                })};
    out << Case{"project search notification", "src/projectsearch.cpp",
                {"\"No matches · scanned %n file(s) in %1.\"", "\"Stopped at your request · kept %1 across \"",
                 "\"Found %1 across %n file(s) in %2.\""},
                {"No matches · scanned %1 files", "kept %1 matches across", "Found %1 matches across %2 files"},
                overGrid([counted](int m, int f) {
                    return QStringList{"No matches · scanned " + counted(f, "%1 file", "%1 files") + " in 0.2 s.",
                                       "Stopped at your request · kept " + counted(m, "%1 match", "%1 matches")
                                           + " across " + counted(f, "%1 file", "%1 files") + " · 0.2 s.",
                                       "Found " + counted(m, "%1 match", "%1 matches") + " across "
                                           + counted(f, "%1 file", "%1 files") + " in 0.2 s."}
                        .join('\n');
                }),
                overGrid([psM](int m, int f) {
                    return QStringList{t("ProjectSearch", "No matches · scanned %n file(s) in %1.", f).arg("0.2 s"),
                                       t("ProjectSearch", "Stopped at your request · kept %1 across %n file(s) · %2.", f)
                                           .arg(psM(m), "0.2 s"),
                                       t("ProjectSearch", "Found %1 across %n file(s) in %2.", f).arg(psM(m), "0.2 s")}
                        .join('\n');
                })};
    out << Case{"mcp apply_edit all open", "src/mcp_bridge.cpp",
                {"\"apply_edit in %1: %2 (%n match(es) in total)\"", "\"%n open tab(s)\""},
                {"apply_edit in %1 open tab(s)"},
                overGrid([counted](int tabs, int m) {
                    return "apply_edit in " + counted(tabs, "%1 open tab", "%1 open tabs")
                           + ": replace every literal match of 'a' with 'b' ("
                           + counted(m, "%1 match", "%1 matches") + " in total)";
                }),
                overGrid([](int tabs, int m) {
                    return t("McpBridge", "apply_edit in %1: %2 (%n match(es) in total)", m)
                        .arg(t("McpBridge", "%n open tab(s)", tabs),
                             "replace every literal match of 'a' with 'b'");
                })};
    out << Case{"find in files summary", "src/findreplace.cpp",
                {"Find in Files: %1 in %2", "%n hit(s)", "%n file(s)"}, {"Find in Files: %1 hit(s) in %2 file(s)"},
                overGrid([counted](int hits, int files) {
                    return "Find in Files: " + counted(hits, "%1 hit", "%1 hits") + " in "
                           + counted(files, "%1 file", "%1 files");
                }),
                overGrid([](int hits, int files) {
                    return t("FindReplaceDialog", "Find in Files: %1 in %2", 0, "%1 = N hit(s), %2 = M file(s)")
                        .arg(t("FindReplaceDialog", "%n hit(s)", hits), t("FindReplaceDialog", "%n file(s)", files));
                })};
    out << Case{"find all in opened summary", "src/findreplace.cpp",
                {"Find All in All Opened: %1 in %2"}, {"Find All in All Opened: %1 hit(s) in %2 file(s)"},
                overGrid([counted](int hits, int files) {
                    return "Find All in All Opened: " + counted(hits, "%1 hit", "%1 hits") + " in "
                           + counted(files, "%1 file", "%1 files");
                }),
                overGrid([](int hits, int files) {
                    return t("FindReplaceDialog", "Find All in All Opened: %1 in %2", 0, "%1 = N hit(s), %2 = M file(s)")
                        .arg(t("FindReplaceDialog", "%n hit(s)", hits), t("FindReplaceDialog", "%n file(s)", files));
                })};
    out << Case{"replace all in opened summary", "src/findreplace.cpp",
                {"Replace All in Opened: %1 across %2", "%n occurrence(s)"},
                {"Replace All in Opened: %1 occurrence(s) across %2 file(s)"},
                overGrid([counted](int hits, int files) {
                    return "Replace All in Opened: " + counted(hits, "%1 occurrence", "%1 occurrences") + " across "
                           + counted(files, "%1 file", "%1 files");
                }),
                overGrid([](int hits, int files) {
                    return t("FindReplaceDialog", "Replace All in Opened: %1 across %2", 0,
                             "%1 = N occurrence(s), %2 = M file(s)")
                        .arg(t("FindReplaceDialog", "%n occurrence(s)", hits), t("FindReplaceDialog", "%n file(s)", files));
                })};
    out << Case{"find all in document summary", "src/findreplace.cpp",
                {"Find All in Current Document: %n hit(s)"}, {"Find All in Current Document: %1 hit(s)"},
                overCounts([counted](int n) { return "Find All in Current Document: " + counted(n, "%1 hit", "%1 hits"); }),
                overCounts([](int n) { return t("FindReplaceDialog", "Find All in Current Document: %n hit(s)", n); })};
    out << Case{"rest undefined variables", "src/restclient.cpp",
                {"Not sent: undefined variable(s) %1"}, {"Not sent: undefined variables %1"},
                []() {
                    QStringList r;
                    for (int n : {1, 2, 3}) {
                        QStringList names;
                        for (int i = 0; i < n; ++i) names << QStringLiteral("{{v%1}}").arg(i);
                        r << (n == 1 ? QString("Not sent: undefined variable %1").arg(names.first())
                                     : QString("Not sent: undefined variables %1").arg(names.join(", ")));
                    }
                    return r;
                },
                []() {
                    QStringList r;
                    for (int n : {1, 2, 3}) {
                        QStringList names;
                        for (int i = 0; i < n; ++i) names << QStringLiteral("{{v%1}}").arg(i);
                        r << t("RestClient", "Not sent: undefined variable(s) %1", n).arg(names.join(", "));
                    }
                    return r;
                }};
    out << Case{"search results summary", "src/searchresults.cpp",
                {"\"%1 in %2\"", "%n hit(s)", "%n file(s)"}, {"%1 hit in %2 files", "%1 hits in %2 file\""},
                overGrid([](int hits, int files) {
                    if (hits == 0) return QString("no hits");
                    const char *f = hits == 1 && files == 1 ? "%1 hit in %2 file"
                                  : hits == 1               ? "%1 hit in %2 files"
                                  : files == 1              ? "%1 hits in %2 file"
                                                            : "%1 hits in %2 files";
                    return QString(f).arg(hits).arg(files);
                }),
                overGrid([](int hits, int files) {
                    if (hits == 0) return t("SearchResultsPanel", "no hits");
                    return t("SearchResultsPanel", "%1 in %2", 0, "search hit summary: %1 = N hit(s), %2 = M file(s)")
                        .arg(t("SearchResultsPanel", "%n hit(s)", hits), t("SearchResultsPanel", "%n file(s)", files));
                })};
    out << Case{"search results file row", "src/searchresults.cpp",
                {"  %1 (%n hit(s))"}, {"  %1 (%2 hits)"},
                overCounts([](int n) { return pick(n, "  %1 (%2 hit)", "  %1 (%2 hits)").arg("src/main.cpp").arg(n); }),
                overCounts([](int n) { return t("SearchResultsPanel", "  %1 (%n hit(s))", n).arg("src/main.cpp"); })};
    out << Case{"sql formatter fixed", "src/sqlfmtpanel.cpp",
                {"Fixed in %1 s with %2 char(s) changed"}, {"Fixed in %1 s with %2 chars changed"},
                []() {
                    QStringList r;
                    for (int d : {0, 1, -1, 2, -5, 12}) {
                        r << pick(std::abs(d), "Fixed in %1 s with %2 char changed", "Fixed in %1 s with %2 chars changed")
                                 .arg(0.4, 0, 'f', 1).arg(d >= 0 ? QString("+%1").arg(d) : QString::number(d));
                    }
                    return r;
                },
                []() {
                    QStringList r;
                    for (int d : {0, 1, -1, 2, -5, 12}) {
                        r << t("SqlFmtPanel", "Fixed in %1 s with %2 char(s) changed", std::abs(d))
                                 .arg(0.4, 0, 'f', 1).arg(d >= 0 ? QString("+%1").arg(d) : QString::number(d));
                    }
                    return r;
                }};
    // v0.1.141 Git tool. The rewrite dialog shows this engine message when
    // the commits are on a server: one commit read "1 of these commits are".
    out << Case{"git rewrite pushed", "src/git_engine_undo.cpp",
                {"%n of these commits are already on the server."}, {},
                overCounts([](int n) {
                    return pick(n, "%1 of these commits is already on the server.",
                                "%1 of these commits are already on the server.")
                        .arg(n);
                }),
                overCounts([](int n) {
                    return t("GitEngine",
                             "%n of these commits are already on the server. Rewriting them "
                             "changes history that others may have. Use Revert instead, or "
                             "confirm to rewrite (you'll need to push with force-with-lease "
                             "afterwards).",
                             n)
                        .section(QLatin1Char('.'), 0, 0) + QLatin1Char('.');
                })};
    // The Office compare counted through a trn() helper lupdate never saw, so
    // these could not be translated and English read "1 cell(s) changed".
    out << Case{"git office cells", "src/git_office_diff.cpp",
                {"tr(\"%n cell(s) changed\", nullptr, n)"}, {"trn("},
                overCounts([](int n) {
                    return pick(n, "%1 cell changed", "%1 cells changed").arg(n);
                }),
                overCounts([](int n) { return t("GitOfficeDiff", "%n cell(s) changed", n); })};
    out << Case{"git tool files changed", "src/gittool.cpp",
                {"%n file(s) changed since the last version."}, {},
                overCounts([](int n) {
                    return pick(n, "%1 file changed since the last version.",
                                "%1 files changed since the last version.")
                        .arg(n);
                }),
                overCounts([](int n) {
                    return t("GitToolWidget", "%n file(s) changed since the last version.", n);
                })};
    return out;
}

}  // namespace

class TestI18nPlurals : public QObject {
    Q_OBJECT
private slots:
    void initTestCase() {
        QCOMPARE(UiLanguage::install(*qApp, QStringLiteral("en")), QStringLiteral("en"));
        QVERIFY2(QFile::exists(QStringLiteral(":/i18n/notepatra_en.qm")),
                 "notepatra_en.qm (English plural forms) is not in the resource");
    }

    void englishMatchesTheOldPair_data() {
        QTest::addColumn<int>("index");
        const QList<Case> all = cases();
        for (int i = 0; i < all.size(); ++i) QTest::newRow(all.at(i).name) << i;
    }
    void englishMatchesTheOldPair() {
        QFETCH(int, index);
        const Case c = cases().at(index);
        const QStringList before = c.oldText(), after = c.newText();
        QCOMPARE(after.size(), before.size());
        for (int i = 0; i < before.size(); ++i) QCOMPARE(after.at(i), before.at(i));
    }

    void codeHasTheNewMessageOnly_data() { englishMatchesTheOldPair_data(); }
    void codeHasTheNewMessageOnly() {
        QFETCH(int, index);
        const Case c = cases().at(index);
        const QString src = readSource(c.file);
        QVERIFY2(!src.isEmpty(), c.file);
        for (const QString &p : c.present)
            QVERIFY2(src.contains(p), qPrintable(QStringLiteral("%1 lacks %2").arg(c.file, p)));
        for (const QString &a : c.absent)
            QVERIFY2(!src.contains(a), qPrintable(QStringLiteral("%1 still has %2").arg(c.file, a)));
    }

    // Under another language the English plural catalogue is the fallback
    // for a %n message that language has not translated. The real catalogues
    // may translate every message, so the language here is made up: a
    // catalogue "zz" compiled now with lrelease, holding one plain message and
    // one %n message, and loaded by UiLanguage::install through
    // NOTEPATRA_I18N_DIR like any catalogue that is not compiled in.
    void englishFormsAreTheFallback() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString ts = dir.filePath(QStringLiteral("notepatra_zz.ts"));
        const QString qm = dir.filePath(QStringLiteral("notepatra_zz.qm"));
        {
            QFile f(ts);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write(R"(<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="en" sourcelanguage="en">
<context>
    <name>FindReplaceDialog</name>
    <message>
        <source>Find</source>
        <translation>ZZ-find</translation>
    </message>
    <message numerus="yes">
        <source>%n hit(s)</source>
        <translation><numerusform>ZZ %n hit</numerusform><numerusform>ZZ %n hits</numerusform></translation>
    </message>
</context>
</TS>
)");
        }
        QProcess lrelease;
        lrelease.start(QStringLiteral(NOTEPATRA_LRELEASE), {QStringLiteral("-silent"), ts, QStringLiteral("-qm"), qm});
        QVERIFY2(lrelease.waitForFinished(30000), NOTEPATRA_LRELEASE);
        QVERIFY2(lrelease.exitCode() == 0 && QFile::exists(qm), lrelease.readAllStandardError().constData());
        QVERIFY(!QFile::exists(QStringLiteral(":/i18n/notepatra_zz.qm")));

        const QByteArray oldDir = qgetenv("NOTEPATRA_I18N_DIR");
        qputenv("NOTEPATRA_I18N_DIR", QDir::toNativeSeparators(dir.path()).toUtf8());
        const QString got = UiLanguage::install(*qApp, QStringLiteral("zz"));
        qputenv("NOTEPATRA_I18N_DIR", oldDir);
        QCOMPARE(got, QStringLiteral("zz"));
        // The made-up catalogue is in effect, ahead of the English forms...
        QCOMPARE(t("FindReplaceDialog", "Find"), QStringLiteral("ZZ-find"));
        QCOMPARE(t("FindReplaceDialog", "%n hit(s)", 5), QStringLiteral("ZZ 5 hits"));
        // ...and a %n message it does not hold gets the English forms, not "(s)".
        for (int n : kCounts)
            QCOMPARE(t("FindReplaceDialog", "Replace All: %n occurrence(s) replaced", n),
                     pick(n, "Replace All: %1 occurrence replaced", "Replace All: %1 occurrences replaced").arg(n));
        QCOMPARE(UiLanguage::install(*qApp, QStringLiteral("en")), QStringLiteral("en"));
    }
};

int main(int argc, char **argv) {
    QTemporaryDir home;
    const QByteArray h = home.path().toUtf8();
    qputenv("HOME", h);
    qputenv("USERPROFILE", h);
    qputenv("APPDATA", h);
    qputenv("XDG_CONFIG_HOME", h);
    qunsetenv("NOTEPATRA_UI_LANGUAGE");
    QCoreApplication app(argc, argv);
    TestI18nPlurals t;
    return QTest::qExec(&t, argc, argv);
}

#include "test_i18n_plurals.moc"
