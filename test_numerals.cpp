// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_numerals — v0.1.139 Numbers setting (src/numerals.h). With the Hindi
// UI and Numbers = Devanagari, the numbers the app itself reports show as
// ०-९; everything else keeps ASCII digits (owner decision: never mix digit
// systems on one screen, and never change data).
//
//   N1  the helper: digit mapping, placeholders kept, the startup rule
//       (Hindi + native only) for every bundled language.
//   N2  status bar: Devanagari text under hi+native while the label
//       properties keep plain values; ASCII under hi+latin and under every
//       other language, each installed for real and passed through the rule.
//   N3  Find dialog: the Count message and Find All in Current (dialog line,
//       Search Results header and file row) under hi+native; the query's own
//       digits are not touched.
//   N4  Preferences: the Numbers choice is shown only while Hindi is
//       selected, defaults to Devanagari, and saves "native"/"latin".
//   N5  negative: the document, the line-number margin and an MCP get_status
//       reply stay ASCII under hi+native.
//   N6  View > Summary: line and length counts in Devanagari, the file path
//       keeps its digits (not on Windows: a message box offscreen crashes).
//   N7  big and clear: each native digit run in a status label is drawn in a
//       font whose digits reach at least 0.9x the Latin digit height of the
//       label's font (metrics of the font named in the label's own text, and
//       the rendered ink); the status bar keeps its height and no label is
//       clipped; tree rows get the run-painting delegate; plain text when
//       native digits are off.
//   N8  result rows: Search Results match rows (line number) and Project
//       Search rows (line:col, match=N%) show Devanagari, the line's own
//       text keeps its digits; Copy, the search history file, the tooltip
//       and the navigation roles stay ASCII; history restored under
//       hi+native shows Devanagari again, under hi+latin ASCII.
//   N9  the macro play count (a temporary status message) is drawn with big
//       digits in a rich-text label, not QStatusBar's plain text; a later
//       message clears it; plain showMessage when native digits are off.
//   N10 Devanagari words in the run-painted places: in a Search Results and a
//       Project Search row (their own fonts, 4x size), a run of Devanagari
//       letters reaches 0.9x the height Noto pairs with the Latin x-height of
//       the same row, on the same baseline, inside the row; the same for a
//       word run in a rich-text label in each label font the app renders
//       that way.
//
// Real MainWindow, offscreen, isolated HOME/XDG (+APPDATA/USERPROFILE on
// Windows), no network, no model. Windows offscreen: the one message box
// (N6) is skipped there.

#include "config.h"
#include "editor.h"
#include "findreplace.h"
#include "mainwindow.h"
#include "mcp_bridge.h"
#include "numerals.h"
#include "numerals_render.h"
#include "fonts.h"
#include "preferences.h"
#include "projectsearch.h"
#include "searchresults.h"
#include "statusbar.h"
#include "tabmanager.h"
#include "ui_language.h"

#include <QApplication>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLocalSocket>
#include <QPushButton>
#include <QRadioButton>
#include <QStandardPaths>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QThread>
#include <QTimer>
#include <QImage>
#include <QPainter>
#include <QRegularExpression>
#include <QTextDocumentFragment>
#include <QTreeWidget>
#include <QMessageBox>
#include <QAction>
#include <QClipboard>
#include <QInputDialog>
#include <QKeyEvent>
#include <QMenu>
#include <QStatusBar>

#include <Qsci/qsciscintilla.h>

#include <cstdio>
#include <functional>

static int g_pass = 0, g_fail = 0;
#define EXPECT(label, cond) \
    do { if (cond) { ++g_pass; std::printf("  [PASS] %s\n", label); } \
         else      { ++g_fail; std::printf("  [FAIL] %s\n", label); } \
         std::fflush(stdout); } while (0)

namespace {

void pump(int ms) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        QApplication::processEvents(QEventLoop::AllEvents, 10);
        QThread::msleep(2);
    }
}

bool hasAsciiDigit(const QString &s) {
    for (QChar c : s)
        if (c.unicode() >= '0' && c.unicode() <= '9') return true;
    return false;
}
bool hasDevanagariDigit(const QString &s) {
    for (QChar c : s)
        if (c.unicode() >= 0x0966 && c.unicode() <= 0x096F) return true;
    return false;
}

// What a label shows: its rich text (native digits drawn big) as plain text.
QString shown(const QString &text) {
    return Qt::mightBeRichText(text) ? QTextDocumentFragment::fromHtml(text).toPlainText() : text;
}

QLabel *statusLabel(QWidget *root, const char *name) {
    return root->findChild<QLabel *>(QString::fromLatin1(name));
}

// The startup rule main.cpp applies, on the language install() really put in
// effect.
QString applyLanguage(const QString &code, const QString &numerals) {
    const QString inEffect = UiLanguage::install(*qApp, code);
    npSetNativeDigits(npNativeDigitsWanted(inEffect, numerals));
    return inEffect;
}

// Fills every number of a status bar with known values.
void fillStatus(NppStatusBar *sb) {
    sb->updatePosition(12, 34, 567);
    sb->updateSelection(8, 2);
    sb->updateLines(56);
    sb->updateLength(1234);
    sb->updateWords(78);
    sb->updateChangeHistory(3, 4);
}

QString statusText(NppStatusBar *sb) {
    return shown(statusLabel(sb, "statusPos")->text()) + QLatin1Char('|') +
           shown(statusLabel(sb, "statusSize")->text()) + QLatin1Char('|') +
           shown(statusLabel(sb, "statusChanges")->text());
}

void testHelper() {
    std::printf("N1: helper\n");
    npSetNativeDigits(false);
    EXPECT("inactive: digits unchanged", npDisplayDigits(QStringLiteral("0123456789")) == "0123456789");
    EXPECT("inactive: number unchanged", npDisplayNumber(-42) == "-42");
    npSetNativeDigits(true);
    EXPECT("active: 0-9 -> U+0966-U+096F",
           npDisplayDigits(QStringLiteral("0123456789")) == QString::fromUtf8("०१२३४५६७८९"));
    EXPECT("active: sign and separators kept",
           npDisplayDigits(QStringLiteral("-1,234.50 12:34:07")) == QString::fromUtf8("-१,२३४.५० १२:३४:०७"));
    EXPECT("active: npDisplayNumber", npDisplayNumber(1907) == QString::fromUtf8("१९०७"));
    EXPECT("active: template keeps %1 / %L2 / %12 placeholders",
           npDisplayTemplate(QStringLiteral("  %1 (5 hits) %L2 %12 50% (0%)")) ==
               QString::fromUtf8("  %1 (५ hits) %L2 %12 ५०% (०%)"));
    EXPECT("active: template .arg() still fills the placeholder",
           npDisplayTemplate(QStringLiteral("0 hits for \"%1\"")).arg(QStringLiteral("x9")) ==
               QString::fromUtf8("० hits for \"x9\""));
    npSetNativeDigits(false);

    EXPECT("rule: hi + native", npNativeDigitsWanted(QStringLiteral("hi"), npNumeralsNative()));
    EXPECT("rule: hi + unset means the default, native", npNativeDigitsWanted(QStringLiteral("hi"), QString()));
    EXPECT("rule: hi + latin", !npNativeDigitsWanted(QStringLiteral("hi"), npNumeralsLatin()));
    EXPECT("rule: en + native", !npNativeDigitsWanted(QStringLiteral("en"), npNumeralsNative()));
    bool othersAscii = true;
    int languages = 0;
    for (const UiLanguage::Language &l : UiLanguage::availableLanguages()) {
        ++languages;
        if (l.code != QLatin1String("hi") && npNativeDigitsWanted(l.code, npNumeralsNative()))
            othersAscii = false;
    }
    EXPECT("bundled languages listed (vacuity guard)", languages >= 4);
    EXPECT("rule: no bundled language but hi gets native digits", othersAscii);
}

void testStatusBar(MainWindow *mw, const QString &dir) {
    std::printf("N2: status bar\n");
    EXPECT("Hindi catalogue installs (setup)", applyLanguage(QStringLiteral("hi"), npNumeralsNative()) == "hi");
    EXPECT("hi + native: active", npNativeDigitsActive());
    {
        NppStatusBar sb;
        fillStatus(&sb);
        const QString text = statusText(&sb);
        std::printf("     hi+native: %s\n", qPrintable(text));
        EXPECT("hi + native: status numbers are Devanagari", hasDevanagariDigit(text));
        EXPECT("hi + native: no ASCII digit in the status bar", !hasAsciiDigit(text));
        EXPECT("hi + native: line 12 shown as १२", text.contains(QString::fromUtf8("१२")));
        EXPECT("hi + native: length 1234 shown as १२३४", text.contains(QString::fromUtf8("१२३४")));
        QLabel *pos = statusLabel(&sb, "statusPos");
        QLabel *size = statusLabel(&sb, "statusSize");
        QLabel *changes = statusLabel(&sb, "statusChanges");
        EXPECT("properties keep plain values: line/col/pos",
               pos->property("npLine").toInt() == 12 && pos->property("npCol").toInt() == 34 &&
                   pos->property("npPos").toInt() == 567);
        EXPECT("properties keep plain values: selection",
               pos->property("npSelChars").toInt() == 8 && pos->property("npSelLines").toInt() == 2);
        EXPECT("properties keep plain values: length/lines",
               size->property("npLength").toInt() == 1234 && size->property("npLines").toInt() == 56);
        EXPECT("properties keep ASCII: words", size->property("npWords").toString() == QLatin1String("78"));
        EXPECT("properties keep plain values: change history",
               changes->property("npModified").toInt() == 3 && changes->property("npSaved").toInt() == 4);
        bool propsAscii = true;
        for (QLabel *l : {pos, size, changes})
            for (const QByteArray &name : l->dynamicPropertyNames())
                if (hasDevanagariDigit(l->property(name.constData()).toString())) propsAscii = false;
        EXPECT("no label property holds a Devanagari digit", propsAscii);
    }

    // The window's own status bar, driven by a real editor.
    auto *tm = mw->findChild<TabManager *>();
    auto *sbw = mw->findChild<NppStatusBar *>();
    EXPECT("window has a status bar and tabs (setup)", tm && sbw);
    if (tm && sbw) {
        {
            QFile f(dir + "/status.txt");
            f.open(QIODevice::WriteOnly);
            f.write("one\ntwo\nthree 123\n");
        }
        mw->openFile(dir + "/status.txt");
        pump(100);
        Editor *e = tm->currentEditor();
        EXPECT("editor open (setup)", e != nullptr);
        if (e) {
            e->setCursorPosition(2, 3);
            pump(400);
        }
        const QString text = shown(statusLabel(sbw, "statusPos")->text()) +
                             shown(statusLabel(sbw, "statusSize")->text());
        std::printf("     window, hi+native: %s\n", qPrintable(text));
        EXPECT("window status bar: Devanagari", hasDevanagariDigit(text) && !hasAsciiDigit(text));
        EXPECT("window status bar: line 3 is ३",
               statusLabel(sbw, "statusPos")->property("npLine").toInt() == 3 &&
                   text.contains(QString::fromUtf8("३")));
    }

    EXPECT("hi + latin: Hindi still installed",
           applyLanguage(QStringLiteral("hi"), npNumeralsLatin()) == QLatin1String("hi"));
    EXPECT("hi + latin: inactive", !npNativeDigitsActive());
    {
        NppStatusBar sb;
        fillStatus(&sb);
        const QString text = statusText(&sb);
        EXPECT("hi + latin: ASCII digits", hasAsciiDigit(text) && !hasDevanagariDigit(text));
    }

    QStringList codes{UiLanguage::englishCode()};
    for (const UiLanguage::Language &l : UiLanguage::availableLanguages())
        if (l.code != QLatin1String("hi")) codes << l.code;
    bool allAscii = true;
    int installed = 0;
    for (const QString &code : codes) {
        if (applyLanguage(code, npNumeralsNative()) == code) ++installed;
        NppStatusBar sb;
        fillStatus(&sb);
        const QString text = statusText(&sb);
        if (npNativeDigitsActive() || hasDevanagariDigit(text) || !hasAsciiDigit(text)) {
            std::printf("     %s: %s\n", qPrintable(code), qPrintable(text));
            allAscii = false;
        }
    }
    EXPECT("other languages installed for real (vacuity guard)", installed == codes.size());
    EXPECT("every other language (Numbers = native): ASCII status bar", allAscii);
    applyLanguage(QStringLiteral("en"), npNumeralsNative());
}

void testFindCount(MainWindow *mw, const QString &dir) {
    std::printf("N3: Find dialog counts\n");
    const QString path = dir + "/count7.txt";
    {
        QFile f(path);
        f.open(QIODevice::WriteOnly);
        f.write("ab9 x\nab9 y\nab9 z\n");
    }
    mw->openFile(path);
    pump(100);
    applyLanguage(QStringLiteral("hi"), npNumeralsNative());
    FindReplaceDialog dlg(mw);
    dlg.showFind();
    pump(50);
    QLabel *status = nullptr;
    for (QLabel *l : dlg.findChildren<QLabel *>())
        if (l->font().italic()) { status = l; break; }
    auto *tabs = dlg.findChild<QTabWidget *>();
    QPushButton *countBtn = nullptr, *findAllBtn = nullptr;
    if (tabs) {
        for (QPushButton *b : tabs->widget(0)->findChildren<QPushButton *>()) {
            if (b->text() == QCoreApplication::translate("FindReplaceDialog", "Coun&t")) countBtn = b;
            if (b->text() == QCoreApplication::translate("FindReplaceDialog", "Find All in Current")) findAllBtn = b;
        }
    }
    EXPECT("dialog status line and buttons found (setup)", status && countBtn && findAllBtn);
    if (!status || !countBtn || !findAllBtn) return;
    dlg.findInput()->setCurrentText(QStringLiteral("ab9"));

    countBtn->click();
    pump(50);
    std::printf("     count: %s\n", qPrintable(shown(status->text())));
    EXPECT("Count: 3 shown as ३", shown(status->text()).contains(QString::fromUtf8("३")));
    EXPECT("Count: the query keeps its ASCII digit", shown(status->text()).contains(QLatin1String("ab9")));

    findAllBtn->click();
    pump(100);
    std::printf("     find all: %s\n", qPrintable(shown(status->text())));
    EXPECT("Find All in Current: count is ३", shown(status->text()).contains(QString::fromUtf8("३")) &&
                                                  !hasAsciiDigit(shown(status->text())));
    QTreeWidget *tree = mw->searchResults() ? mw->searchResults()->findChild<QTreeWidget *>() : nullptr;
    EXPECT("Search Results tree (setup)", tree && tree->topLevelItemCount() > 0);
    if (tree && tree->topLevelItemCount() > 0) {
        QTreeWidgetItem *session = tree->topLevelItem(0);
        std::printf("     session: %s\n", qPrintable(session->text(0)));
        EXPECT("Search Results header: counts and time in Devanagari",
               hasDevanagariDigit(session->text(0)));
        EXPECT("Search Results header: the query keeps its ASCII digit",
               session->text(0).contains(QLatin1String("ab9")));
        QTreeWidgetItem *file = session->childCount() ? session->child(0) : nullptr;
        if (file) std::printf("     file row: %s\n", qPrintable(file->text(0)));
        EXPECT("Search Results file row: hit count ३, file name keeps its 7",
               file && file->text(0).contains(QString::fromUtf8("३")) &&
                   file->text(0).contains(QLatin1String("count7")));
        QTreeWidgetItem *row = file && file->childCount() ? file->child(0) : nullptr;
        EXPECT("Search Results match row: line number data stays an int",
               row && row->data(0, Qt::UserRole).toInt() == 1);
    }
    dlg.close();
    applyLanguage(QStringLiteral("en"), npNumeralsNative());
}

void testPreferences() {
    std::printf("N4: Preferences Numbers choice\n");
    Config &cfg = Config::instance();
    cfg.uiLanguage = QStringLiteral("en");
    cfg.uiNumerals = npNumeralsNative();
    // The typing language has no digits of its own here (Hindi typing shows the row too).
    cfg.typingScheme = QStringLiteral("fr");
    PreferencesDialog dlg;
    auto *combo = dlg.findChild<QComboBox *>(QStringLiteral("uiLanguageCombo"));
    auto *row = dlg.findChild<QWidget *>(QStringLiteral("uiNumeralsRow"));
    auto *native = dlg.findChild<QRadioButton *>(QStringLiteral("uiNumeralsNative"));
    auto *latin = dlg.findChild<QRadioButton *>(QStringLiteral("uiNumeralsLatin"));
    auto *box = dlg.findChild<QDialogButtonBox *>();
    EXPECT("combo, row, radios and buttons (setup)", combo && row && native && latin && box);
    if (!combo || !row || !native || !latin || !box) return;
    dlg.show();
    pump(20);
    EXPECT("English selected: Numbers hidden", !row->isVisible());
    if (auto *typing = dlg.findChild<QComboBox *>(QStringLiteral("typingLanguageCombo"));
        typing && typing->findData(QStringLiteral("hi")) >= 0) {
        const int before = typing->currentIndex();
        typing->setCurrentIndex(typing->findData(QStringLiteral("hi")));
        pump(20);
        EXPECT("English UI with Hindi typing: Numbers shown (they set the typed digits)",
               row->isVisible());
        typing->setCurrentIndex(before);
        pump(20);
    }
    EXPECT("labels as specified",
           native->text() == QString::fromUtf8("Devanagari (१२३)") && latin->text() == QLatin1String("English (123)"));
    combo->setCurrentIndex(combo->findData(QStringLiteral("hi")));
    pump(20);
    EXPECT("Hindi selected: Numbers shown", row->isVisible());
    EXPECT("default is Devanagari", native->isChecked() && !latin->isChecked());
    combo->setCurrentIndex(combo->findData(QStringLiteral("ja")));
    pump(20);
    EXPECT("Japanese selected: Numbers hidden", !row->isVisible());
    combo->setCurrentIndex(combo->findData(QStringLiteral("hi")));
    latin->setChecked(true);
    box->button(QDialogButtonBox::Apply)->click();
    EXPECT("saves latin", cfg.uiNumerals == npNumeralsLatin() && cfg.uiLanguage == QLatin1String("hi"));
    cfg.load();
    EXPECT("latin persisted in config.json", cfg.uiNumerals == npNumeralsLatin());
    native->setChecked(true);
    box->button(QDialogButtonBox::Apply)->click();
    cfg.load();
    EXPECT("native persisted in config.json", cfg.uiNumerals == npNumeralsNative());
    cfg.uiNumerals = npNumeralsLatin();
    PreferencesDialog dlg3;
    auto *latin3 = dlg3.findChild<QRadioButton *>(QStringLiteral("uiNumeralsLatin"));
    EXPECT("a stored latin choice is shown", latin3 && latin3->isChecked());
    dlg.close();
    cfg.uiLanguage = QStringLiteral("en");
    cfg.uiNumerals = npNumeralsNative();
    cfg.typingScheme = QStringLiteral("hi");
    cfg.save();
}

void testStaysAscii(MainWindow *mw, const QString &dir) {
    std::printf("N5: document, margin and MCP stay ASCII\n");
    applyLanguage(QStringLiteral("hi"), npNumeralsNative());
    EXPECT("hi + native active (setup)", npNativeDigitsActive());
    const QString path = dir + "/data2024.txt";
    {
        QFile f(path);
        f.open(QIODevice::WriteOnly);
        f.write("id,value\n1,250\n2,300\n");
    }
    mw->openFile(path);
    pump(100);
    auto *tm = mw->findChild<TabManager *>();
    Editor *e = tm ? tm->currentEditor() : nullptr;
    EXPECT("editor open (setup)", e != nullptr);
    if (!e) return;
    e->setCursorPosition(1, 2);
    pump(300);
    auto *sbw = mw->findChild<NppStatusBar *>();
    EXPECT("status bar is Devanagari (probe works)",
           sbw && hasDevanagariDigit(shown(statusLabel(sbw, "statusPos")->text())));
    EXPECT("document text unchanged, ASCII", e->text() == QLatin1String("id,value\n1,250\n2,300\n"));
    EXPECT("line-number margin is Scintilla's own number margin",
           e->SendScintilla(QsciScintilla::SCI_GETMARGINTYPEN, 0UL) == QsciScintilla::SC_MARGIN_NUMBER);
    EXPECT("no margin text set on any line",
           e->SendScintilla(QsciScintilla::SCI_MARGINGETTEXT, 0UL, static_cast<long>(0)) == 0 &&
               e->SendScintilla(QsciScintilla::SCI_MARGINGETTEXT, 1UL, static_cast<long>(0)) == 0);

    QLocalSocket sock;
    sock.connectToServer(McpBridge::defaultServerName());
    QElapsedTimer t;
    t.start();
    while (sock.state() != QLocalSocket::ConnectedState && t.elapsed() < 5000) pump(10);
    EXPECT("connected to the window's MCP bridge", sock.state() == QLocalSocket::ConnectedState);
    if (sock.state() != QLocalSocket::ConnectedState) return;
    auto readLine = [&sock]() {
        QElapsedTimer w;
        w.start();
        while (!sock.canReadLine() && w.elapsed() < 8000) pump(5);
        return sock.canReadLine() ? sock.readLine() : QByteArray();
    };
    readLine();  // greeting
    sock.write("{\"id\":1,\"verb\":\"get_status\",\"args\":{}}\n");
    sock.flush();
    const QByteArray raw = readLine();
    const QJsonObject res = QJsonDocument::fromJson(raw.trimmed()).object().value("result").toObject();
    std::printf("     get_status: %s", raw.constData());
    EXPECT("get_status answered (vacuity guard)", !res.isEmpty());
    EXPECT("get_status: no Devanagari digit on the wire", !hasDevanagariDigit(QString::fromUtf8(raw)));
    EXPECT("get_status: cursor_line is the number 2", res.value("cursor_line").isDouble() &&
                                                          res.value("cursor_line").toInt() == 2);
    EXPECT("get_status: path keeps its ASCII digits", res.value("path").toString().contains("data2024"));
    EXPECT("get_status: version keeps ASCII digits",
           res.value("version").toString() == QLatin1String(NOTEPATRA_VERSION));
    sock.disconnectFromServer();
    applyLanguage(QStringLiteral("en"), npNumeralsNative());
}

void testSummary(MainWindow *mw, const QString &dir) {
    std::printf("N6: View > Summary\n");
#ifdef Q_OS_WIN
    Q_UNUSED(mw);
    Q_UNUSED(dir);
    std::printf("     skipped on Windows (offscreen message box)\n");
#else
    applyLanguage(QStringLiteral("hi"), npNumeralsNative());
    const QString path = dir + "/summary42.txt";
    {
        QFile f(path);
        f.open(QIODevice::WriteOnly);
        f.write("a\nbb\nccc\n");
    }
    mw->openFile(path);
    pump(100);
    // By name: the window's menus keep the language they were built in.
    auto *summary = mw->findChild<QAction *>(QStringLiteral("actSummary"));
    EXPECT("Summary action found (setup)", summary != nullptr);
    if (!summary) return;
    QString text;
    QTimer closer;
    QObject::connect(&closer, &QTimer::timeout, [&text]() {
        if (auto *box = qobject_cast<QMessageBox *>(QApplication::activeModalWidget())) {
            text = shown(box->text());
            box->accept();
        }
    });
    closer.start(50);
    summary->trigger();
    closer.stop();
    std::printf("     %s\n", qPrintable(QString(text).replace('\n', QLatin1String(" | "))));
    EXPECT("Summary shown (vacuity guard)", !text.isEmpty());
    EXPECT("Summary: 4 lines shown as ४", text.contains(QString::fromUtf8("४")));
    EXPECT("Summary: length 9 shown as ९", text.contains(QString::fromUtf8("९")));
    EXPECT("Summary: the path keeps its ASCII digits", text.contains(QLatin1String("summary42.txt")));
    applyLanguage(QStringLiteral("en"), npNumeralsNative());
#endif
}

// No real font loaded: Qt's offscreen plugin on Windows reads fonts only from
// QT_QPA_FONTDIR or Qt's lib/fonts, never C:\Windows\Fonts, so on a CI runner
// it has none and every glyph is an empty box that draws no ink (Linux lists
// only generic names then). Rendered-ink checks run wherever a font exists.
bool noRealFonts() {
    for (const QString &f : QFontDatabase().families())
        if (!notepatraIsGenericFamily(f)) return false;
    return true;
}

// Ink rows of a widget rendered offscreen: first and last row with a dark
// pixel. -1 when nothing is drawn.
QPair<int, int> inkRows(QWidget *w) {
    QImage img(w->size(), QImage::Format_ARGB32);
    img.fill(Qt::white);
    w->render(&img);
    int top = -1, bottom = -1;
    for (int y = 0; y < img.height(); ++y)
        for (int x = 0; x < img.width(); ++x)
            if (qGray(img.pixel(x, y)) < 128) {
                if (top < 0) top = y;
                bottom = y;
                break;
            }
    return {top, bottom};
}

void testBigDigits(MainWindow *mw) {
    std::printf("N7: native digits big and clear\n");
    applyLanguage(QStringLiteral("hi"), npNumeralsNative());
    std::printf("     digit family: '%s'\n", qPrintable(npDigitFamily()));
    NppStatusBar sb;
    sb.resize(1100, sb.height());
    sb.applyColors(QStringLiteral("#ffffff"), QStringLiteral("#000000"), QStringLiteral("#888888"));
    sb.show();
    pump(20);
    const int barHeight = sb.height();
    fillStatus(&sb);
    pump(20);
    QLabel *size = statusLabel(&sb, "statusSize");
    QLabel *pos = statusLabel(&sb, "statusPos");
    const QString html = size->text();
    // The font the label's own text gives its digit runs.
    static const QRegularExpression spanRe(
        QStringLiteral("<span style=\"font-family:'([^']*)'; font-size:([0-9.]+)pt;\">([^<]*)</span>"));
    // Hindi labels get word spans too; take the first span holding digits.
    QRegularExpressionMatch m;
    for (auto it = spanRe.globalMatch(html); it.hasNext();) {
        const QRegularExpressionMatch c = it.next();
        if (hasDevanagariDigit(c.captured(3))) { m = c; break; }
    }
    EXPECT("status label: digit runs carry their own font", m.hasMatch() && hasDevanagariDigit(m.captured(3)));
    if (m.hasMatch()) {
        QFont digit(size->font());
        digit.setFamily(m.captured(1));
        digit.setPointSizeF(m.captured(2).toDouble());
        const qreal latin = npAboveBaseline(size->font(), QStringLiteral("0123456789"));
        const qreal native = npAboveBaseline(digit, QString::fromUtf8("१२३४५६७८९"));
        std::printf("     label font %s %.1fpt: Latin digits %.2f px, native run (%s %.2fpt) %.2f px\n",
                    qPrintable(QFontInfo(size->font()).family()), size->font().pointSizeF(), latin,
                    qPrintable(QFontInfo(digit).family()), digit.pointSizeF(), native);
        EXPECT("status label: native digit height >= 0.9x Latin digit height (metrics)",
               latin > 0 && native >= 0.9 * latin);
        // The same two fonts at 4x: offscreen hinting rounds every digit of
        // a 9pt font to one pixel height; the design proportions show large
        // (the plain fallback draws Devanagari digits at ~0.83x).
        QFont bigLabel(size->font()), bigDigit(digit);
        bigLabel.setPointSizeF(size->font().pointSizeF() * 4);
        bigDigit.setPointSizeF(digit.pointSizeF() * 4);
        const qreal latin4 = npAboveBaseline(bigLabel, QStringLiteral("0123456789"));
        const qreal native4 = npAboveBaseline(bigDigit, QString::fromUtf8("१२३४५६७८९"));
        std::printf("     same fonts at 4x: Latin %.2f px, native run %.2f px\n", latin4, native4);
        EXPECT("status label fonts at 4x: native digit height >= 0.9x Latin (metrics)",
               latin4 > 0 && native4 >= 0.9 * latin4);
    }
    for (const QFont &f : {QApplication::font("QMessageBox"), QApplication::font("QTreeWidget"),
                           QFont(QApplication::font()).resolve(QFont())}) {
        const qreal latin = npAboveBaseline(f, QStringLiteral("0123456789"));
        const qreal native = npAboveBaseline(npDigitFont(f), QString::fromUtf8("१२३४५६७८९"));
        if (!(native >= 0.9 * latin)) {
            std::printf("     %s: %.2f vs %.2f\n", qPrintable(f.toString()), native, latin);
            EXPECT("message box / tree / app font: native digits >= 0.9x Latin", false);
        }
    }

    // Rendered: the same label font, digits only, native vs Latin.
    QLabel latinLabel, nativeLabel;
    latinLabel.setFont(size->font());
    nativeLabel.setFont(size->font());
    latinLabel.setText(QStringLiteral("124578"));
    npSetDigitText(&nativeLabel, npDisplayDigits(QStringLiteral("124578")));
    latinLabel.resize(200, 40);
    nativeLabel.resize(200, 40);
    const QPair<int, int> li = inkRows(&latinLabel), ni = inkRows(&nativeLabel);
    const int lh = li.second - li.first + 1, nh = ni.second - ni.first + 1;
    std::printf("     rendered ink: Latin 124578 %d px, native १२४५७८ %d px\n", lh, nh);
    const bool fonts = !noRealFonts();
    if (!fonts) {
        std::printf("  [SKIP] rendered: digits draw no ink: no fonts in this platform plugin "
                    "(ink ratio checks skipped)\n");
    } else {
        EXPECT("rendered: Latin and native digits draw ink (a font is loaded)",
               li.first >= 0 && ni.first >= 0);
        EXPECT("rendered: native digit ink >= 0.9x Latin digit ink",
               li.first >= 0 && ni.first >= 0 && nh >= 0.9 * lh);
    }

    // The same at 4x the label's size: offscreen hinting rounds every digit
    // of a 9pt font to the same pixel height, the design proportions show at
    // a large size (the plain fallback draws Devanagari digits at ~0.83x).
    {
        QFont big(size->font());
        big.setPointSizeF(size->font().pointSizeF() * 4);
        const qreal latin = npAboveBaseline(big, QStringLiteral("0123456789"));
        const qreal native = npAboveBaseline(npDigitFont(big), QString::fromUtf8("१२३४५६७८९"));
        std::printf("     4x: Latin digits %.2f px, native run %.2f px\n", latin, native);
        EXPECT("npDigitFont at 4x: native digit height >= 0.9x Latin (metrics)", latin > 0 && native >= 0.9 * latin);
        QLabel bigLatin, bigNative;
        bigLatin.setFont(big);
        bigNative.setFont(big);
        bigLatin.setText(QStringLiteral("124578"));
        npSetDigitText(&bigNative, npDisplayDigits(QStringLiteral("124578")));
        bigLatin.resize(600, 120);
        bigNative.resize(600, 120);
        const QPair<int, int> bl = inkRows(&bigLatin), bn = inkRows(&bigNative);
        const int blh = bl.second - bl.first + 1, bnh = bn.second - bn.first + 1;
        std::printf("     4x rendered ink: Latin %d px, native %d px\n", blh, bnh);
        if (fonts)
            EXPECT("4x rendered: native digit ink >= 0.9x Latin digit ink",
                   bl.first >= 0 && bn.first >= 0 && bnh >= 0.9 * blh);
        else
            std::printf("  [SKIP] 4x rendered: no fonts in this platform plugin\n");
    }

    // Layout: no height jump, nothing clipped.
    EXPECT("status bar keeps its height", sb.height() == barHeight);
    bool fits = true;
    for (QLabel *l : {size, pos, statusLabel(&sb, "statusChanges")})
        if (l->isVisible() && l->sizeHint().height() > sb.height()) {
            fits = false;
            std::printf("     %s: hint %d > bar %d\n", qPrintable(l->objectName()), l->sizeHint().height(), sb.height());
        }
    EXPECT("no status label needs more height than the bar", fits);

    // Tree rows: the run-painting delegate, rows tall enough for the digits.
    QTreeWidget *tree = mw->searchResults() ? mw->searchResults()->findChild<QTreeWidget *>() : nullptr;
    EXPECT("Search Results tree paints digit runs (delegate)",
           tree && dynamic_cast<NpDigitRunDelegate *>(tree->itemDelegate()));
    if (tree && tree->topLevelItemCount() > 0 && hasDevanagariDigit(tree->topLevelItem(0)->text(0))) {
        const QModelIndex idx = tree->model()->index(0, 0);
        QStyleOptionViewItem opt;
        opt.initFrom(tree->viewport());
        opt.font = tree->topLevelItem(0)->font(0);
        const QSize hint = tree->itemDelegate()->sizeHint(opt, idx);
        EXPECT("Search Results header row tall enough for the digit font",
               hint.height() >= QFontMetrics(npDigitFont(opt.font)).height());
        QImage img(tree->viewport()->size(), QImage::Format_ARGB32);
        tree->viewport()->render(&img);  // paints through the delegate without crashing
        EXPECT("tree row painted (smoke)", !img.isNull());
    }

    applyLanguage(QStringLiteral("en"), npNumeralsNative());
    fillStatus(&sb);
    EXPECT("native digits off: status labels stay plain text",
           !Qt::mightBeRichText(size->text()) && !Qt::mightBeRichText(pos->text()) &&
               size->text().contains(QLatin1String("1234")));
    QLabel plain;
    npSetDigitText(&plain, QStringLiteral("<b>5</b> & 6"));
    EXPECT("native digits off: text passed through unchanged", plain.text() == QLatin1String("<b>5</b> & 6"));
    applyLanguage(QStringLiteral("hi"), npNumeralsNative());
    EXPECT("native digits on: other text escaped, not interpreted",
           shown(npRichDigits(QString::fromUtf8("<b>५</b> & ६"), QFont())) == QString::fromUtf8("<b>५</b> & ६"));
    EXPECT("native digits on: already-rich text keeps its tags",
           shown(npRichDigits(QString::fromUtf8("<b>५</b>"), QFont(), true)) == QString::fromUtf8("५"));
    applyLanguage(QStringLiteral("en"), npNumeralsNative());
}

// Devanagari digits back to ASCII: what the row would read with Numbers =
// English.
QString toAscii(QString s) {
    for (QChar &c : s)
        if (c.unicode() >= 0x0966 && c.unicode() <= 0x096F) c = QChar(ushort('0' + (c.unicode() - 0x0966)));
    return s;
}

// Right-click a tree row and pick the action whose text is actionText, the
// way a user does (the panel's own context menu). Returns the clipboard.
QString copyViaMenu(QTreeWidget *tree, QTreeWidgetItem *item, const QString &actionText) {
    QApplication::clipboard()->setText(QStringLiteral("(nothing copied)"));
    tree->scrollToItem(item);
    pump(30);
    const QPoint pos = tree->visualItemRect(item).center();
    QTimer picker;
    QObject::connect(&picker, &QTimer::timeout, [&]() {
        auto *menu = qobject_cast<QMenu *>(QApplication::activePopupWidget());
        if (!menu) return;
        for (QAction *a : menu->actions()) {
            if (a->text() != actionText) continue;
            menu->setActiveAction(a);
            QKeyEvent enter(QEvent::KeyPress, Qt::Key_Return, Qt::NoModifier);
            QCoreApplication::sendEvent(menu, &enter);
            return;
        }
        menu->close();
    });
    picker.start(30);
    emit tree->customContextMenuRequested(pos);
    picker.stop();
    pump(20);
    return QApplication::clipboard()->text();
}

QTreeWidgetItem *findRow(QTreeWidget *tree, const std::function<bool(QTreeWidgetItem *)> &want) {
    std::function<QTreeWidgetItem *(QTreeWidgetItem *)> walk = [&](QTreeWidgetItem *it) -> QTreeWidgetItem * {
        if (want(it)) return it;
        for (int i = 0; i < it->childCount(); ++i)
            if (QTreeWidgetItem *hit = walk(it->child(i))) return hit;
        return nullptr;
    };
    for (int i = 0; i < tree->topLevelItemCount(); ++i)
        if (QTreeWidgetItem *hit = walk(tree->topLevelItem(i))) return hit;
    return nullptr;
}

void testResultRows(MainWindow *mw, const QString &dir) {
    std::printf("N8: result rows\n");
    applyLanguage(QStringLiteral("hi"), npNumeralsNative());
    const QString path = dir + "/rows5.txt";
    {
        QFile f(path);
        f.open(QIODevice::WriteOnly);
        f.write("x12 = 34\nplain\nagain x12\n");
    }
    mw->openFile(path);
    pump(100);
    {
        FindReplaceDialog dlg(mw);
        dlg.showFind();
        pump(50);
        QPushButton *findAllBtn = nullptr;
        if (auto *tabs = dlg.findChild<QTabWidget *>())
            for (QPushButton *b : tabs->widget(0)->findChildren<QPushButton *>())
                if (b->text() == QCoreApplication::translate("FindReplaceDialog", "Find All in Current")) findAllBtn = b;
        EXPECT("Find All in Current button (setup)", findAllBtn != nullptr);
        if (!findAllBtn) return;
        dlg.findInput()->setCurrentText(QStringLiteral("x12"));
        findAllBtn->click();
        pump(100);
        dlg.close();
    }
    SearchResultsPanel *panel = mw->searchResults();
    QTreeWidget *tree = panel ? panel->findChild<QTreeWidget *>() : nullptr;
    const auto isRow = [](int line) {
        return [line](QTreeWidgetItem *it) {
            return it->data(0, Qt::UserRole).toInt() == line &&
                   it->data(0, Qt::UserRole + 1).toString().endsWith(QLatin1String("rows5.txt"));
        };
    };
    QTreeWidgetItem *row = tree ? findRow(tree, isRow(1)) : nullptr;
    EXPECT("Search Results: match row for line 1 (setup)", row != nullptr);
    if (row) {
        const QString text = row->text(0), ascii = SearchResultsPanel::asciiText(row);
        std::printf("     row:   %s\n     ascii: %s\n", qPrintable(text), qPrintable(ascii));
        EXPECT("Search Results row: line number 1 shown as १", text.contains(QString::fromUtf8("१:")));
        EXPECT("Search Results row: the line's own digits stay ASCII", text.contains(QLatin1String("x12 = 34")));
        EXPECT("Search Results row: ASCII spelling kept for Copy and history",
               !hasDevanagariDigit(ascii) && ascii == toAscii(text) && ascii.contains(QLatin1String("1:")));
        EXPECT("Search Results row: navigation roles stay plain",
               row->data(0, Qt::UserRole).toInt() == 1 && !hasDevanagariDigit(row->data(0, Qt::UserRole + 1).toString()));
        QTreeWidgetItem *session = row->parent() ? row->parent()->parent() : nullptr;
        EXPECT("Search Results header: Devanagari on screen, ASCII spelling kept",
               session && hasDevanagariDigit(session->text(0)) && !hasDevanagariDigit(SearchResultsPanel::asciiText(session)) &&
                   SearchResultsPanel::asciiText(session).contains(QLatin1String("x12")));
        EXPECT("Search Results file row: Devanagari on screen, ASCII spelling kept",
               row->parent() && hasDevanagariDigit(row->parent()->text(0)) &&
                   !hasDevanagariDigit(SearchResultsPanel::asciiText(row->parent())) &&
                   SearchResultsPanel::asciiText(row->parent()).contains(QLatin1String("rows5")));
        const QString copied = copyViaMenu(tree, row, QCoreApplication::translate("SearchResultsPanel", "&Copy"));
        std::printf("     copied: %s\n", qPrintable(copied));
        EXPECT("Search Results Copy: the ASCII row text", copied == ascii);
    }

    // The history file (saved one second after the search) holds ASCII.
    pump(1400);
    const QString historyPath =
        QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation) + "/search-history.json";
    QFile hf(historyPath);
    const bool opened = hf.open(QIODevice::ReadOnly);
    const QString history = QString::fromUtf8(hf.readAll());
    hf.close();
    EXPECT("search history saved (setup)", opened && history.contains(QLatin1String("x12 = 34")));
    EXPECT("search history: no Devanagari digit saved", !hasDevanagariDigit(history));
    EXPECT("search history: digit positions saved", history.contains(QLatin1String("\"digits\"")));

    // Restored from that file: the screen follows the setting again.
    {
        SearchResultsPanel restored;
        QTreeWidget *rt = restored.findChild<QTreeWidget *>();
        QTreeWidgetItem *r = rt ? findRow(rt, isRow(1)) : nullptr;
        if (r) std::printf("     restored hi+native: %s\n", qPrintable(r->text(0)));
        EXPECT("restored (hi+native): line number shown as १, the line's digits ASCII",
               r && r->text(0).contains(QString::fromUtf8("१:")) && r->text(0).contains(QLatin1String("x12 = 34")) &&
                   !hasDevanagariDigit(SearchResultsPanel::asciiText(r)));
        QTreeWidgetItem *rs = r && r->parent() ? r->parent()->parent() : nullptr;
        EXPECT("restored (hi+native): header digits Devanagari", rs && hasDevanagariDigit(rs->text(0)));
    }
    npSetNativeDigits(false);
    {
        SearchResultsPanel restored;
        QTreeWidget *rt = restored.findChild<QTreeWidget *>();
        QTreeWidgetItem *r = rt ? findRow(rt, isRow(1)) : nullptr;
        EXPECT("restored (Numbers = English): ASCII row",
               r && !hasDevanagariDigit(r->text(0)) && r->text(0) == SearchResultsPanel::asciiText(r));
    }
    applyLanguage(QStringLiteral("hi"), npNumeralsNative());

    // Project Search.
    QTemporaryDir folder;
    {
        QFile f(folder.path() + "/p.txt");
        f.open(QIODevice::WriteOnly);
        f.write("alpha\nbeta x12 = 34\n");
    }
    ProjectSearch ps;
    ps.resize(900, 600);
    ps.show();
    ps.setFolder(folder.path());
    ps.setQuery(QStringLiteral("x12"));
    ps.triggerSearchForTesting();
    QTreeWidget *pt = nullptr;
    for (QTreeWidget *t : ps.findChildren<QTreeWidget *>()) pt = t;
    EXPECT("Project Search tree paints digit runs (delegate)",
           pt && dynamic_cast<NpDigitRunDelegate *>(pt->itemDelegate()));
    QTreeWidgetItem *prow = nullptr;
    QElapsedTimer waited;
    waited.start();
    while (pt && !prow && waited.elapsed() < 15000) {
        pump(50);
        prow = findRow(pt, [](QTreeWidgetItem *it) { return it->data(0, Qt::UserRole + 2).toInt() > 0; });
    }
    pump(300);  // let the search finish
    EXPECT("Project Search: match row (setup)", prow != nullptr);
    if (prow) {
        const QString text = prow->text(0);
        const QString ascii = prow->data(0, ProjectSearch::AsciiTextRole).toString();
        std::printf("     row:   %s\n     ascii: %s\n", qPrintable(text), qPrintable(ascii));
        EXPECT("Project Search row: line:col 2:6 shown as २:६", text.contains(QString::fromUtf8("२:६")));
        EXPECT("Project Search row: match=100% shown as १००", text.contains(QString::fromUtf8("१००")));
        EXPECT("Project Search row: the line's own digits stay ASCII", text.contains(QLatin1String("x12 = 34")));
        EXPECT("Project Search row: ASCII spelling kept",
               !ascii.isEmpty() && !hasDevanagariDigit(ascii) && ascii == toAscii(text) &&
                   ascii.contains(QLatin1String("2:6")) && ascii.contains(QLatin1String("100")));
        EXPECT("Project Search row: tooltip stays ASCII",
               !hasDevanagariDigit(prow->toolTip(0)) && prow->toolTip(0).contains(QLatin1String(":2:6")));
        EXPECT("Project Search row: navigation roles stay plain",
               prow->data(0, Qt::UserRole + 1).toInt() == 2 && prow->data(0, Qt::UserRole + 2).toInt() == 6 &&
                   prow->data(0, Qt::UserRole + 5).toInt() == 100);
        const QString line = copyViaMenu(pt, prow, QCoreApplication::translate("ProjectSearch", "Copy match line text"));
        std::printf("     copied: %s\n", qPrintable(line));
        EXPECT("Project Search Copy match line text: ASCII", line == ascii.trimmed());
        const QString loc = copyViaMenu(pt, prow, QCoreApplication::translate("ProjectSearch", "Copy location (path:line:col)"));
        EXPECT("Project Search Copy location: ASCII path:2:6", loc.endsWith(QLatin1String("p.txt:2:6")));
    }
    ps.close();
    applyLanguage(QStringLiteral("en"), npNumeralsNative());
}

void testMacroMessage(MainWindow *mw, const QString &dir) {
    std::printf("N9: macro play count message\n");
    const QString path = dir + "/macro.txt";
    {
        QFile f(path);
        f.open(QIODevice::WriteOnly);
        f.write("m\n");
    }
    mw->openFile(path);
    pump(100);
    auto *tm = mw->findChild<TabManager *>();
    Editor *e = tm ? tm->currentEditor() : nullptr;
    // By name: the menus keep the language they were built in.
    auto *start = mw->findChild<QAction *>(QStringLiteral("actMacroStart"));
    auto *stop = mw->findChild<QAction *>(QStringLiteral("actMacroStop"));
    auto *multi = mw->findChild<QAction *>(QStringLiteral("actMacroRunMulti"));
    auto *play = mw->findChild<QAction *>(QStringLiteral("actMacroPlay"));
    EXPECT("macro actions and editor (setup)", e && start && stop && multi && play);
    if (!e || !start || !stop || !multi || !play) return;
    start->trigger();
    e->replaceSelectedText(QStringLiteral("z"));
    stop->trigger();

    const auto runThreeTimes = [&]() {
        bool answered = false;
        QTimer answer;
        QObject::connect(&answer, &QTimer::timeout, [&]() {
            if (auto *d = qobject_cast<QInputDialog *>(QApplication::activeModalWidget())) {
                d->setIntValue(3);
                d->accept();
                answered = true;
            }
        });
        answer.start(30);
        multi->trigger();
        answer.stop();
        pump(30);
        return answered;
    };

    applyLanguage(QStringLiteral("hi"), npNumeralsNative());
    EXPECT("Run Multiple Times answered (setup)", runThreeTimes());
    QStatusBar *bar = mw->statusBar();
    auto *label = bar->findChild<QLabel *>(QStringLiteral("npDigitStatusMessage"));
    const QString text = label ? shown(label->text()) : QString();
    std::printf("     hi+native: label '%s', plain message '%s'\n", qPrintable(text), qPrintable(bar->currentMessage()));
    EXPECT("hi + native: count drawn in the rich-text label, not as a plain message",
           label && !label->isHidden() && bar->currentMessage().isEmpty());
    EXPECT("hi + native: count shown as ३, no ASCII digit",
           text.contains(QString::fromUtf8("३")) && !hasAsciiDigit(text));
    EXPECT("hi + native: digit run carries the big digit font",
           label && label->text().contains(QStringLiteral("font-family:'%1'").arg(npDigitFont(label->font()).family())));
    play->trigger();
    pump(20);
    EXPECT("a later plain message clears the label",
           label && label->text().isEmpty() && label->isHidden() && !bar->currentMessage().isEmpty());

    applyLanguage(QStringLiteral("hi"), npNumeralsLatin());
    EXPECT("Run Multiple Times answered, Numbers = English (setup)", runThreeTimes());
    std::printf("     hi+latin: plain message '%s'\n", qPrintable(bar->currentMessage()));
    EXPECT("Numbers = English: plain status message with ASCII 3",
           bar->currentMessage().contains(QLatin1Char('3')) && !hasDevanagariDigit(bar->currentMessage()) &&
               (!label || label->isHidden()));
    applyLanguage(QStringLiteral("en"), npNumeralsNative());
}

// Ink of one row painted by the tree's delegate, split at the widest blank
// column gap into its left and right text: {top, bottom} of each, in image
// rows. {-1,-1} when a side has no ink.
struct SplitInk { int lTop = -1, lBottom = -1, rTop = -1, rBottom = -1, rowTop = 0, rowBottom = 0; };
SplitInk splitInk(QTreeWidget *tree, QTreeWidgetItem *item) {
    SplitInk out;
    QImage img(tree->viewport()->size(), QImage::Format_ARGB32);
    img.fill(Qt::white);
    tree->viewport()->render(&img);
    const QRect row = tree->visualItemRect(item);
    out.rowTop = row.top();
    out.rowBottom = row.bottom();
    QVector<bool> col(img.width(), false);
    for (int x = 0; x < img.width(); ++x)
        for (int y = qMax(0, row.top()); y <= qMin(img.height() - 1, row.bottom()); ++y)
            if (qGray(img.pixel(x, y)) < 128) { col[x] = true; break; }
    int first = -1, last = -1;
    for (int x = 0; x < col.size(); ++x)
        if (col[x]) { if (first < 0) first = x; last = x; }
    if (first < 0) return out;
    int gapStart = -1, gapLen = 0;
    for (int x = first, run = 0; x <= last; ++x) {
        if (!col[x]) { ++run; if (run > gapLen) { gapLen = run; gapStart = x - run + 1; } }
        else run = 0;
    }
    const int split = gapStart < 0 ? last + 1 : gapStart;
    for (int y = qMax(0, row.top()); y <= qMin(img.height() - 1, row.bottom()); ++y)
        for (int x = first; x <= last; ++x)
            if (qGray(img.pixel(x, y)) < 128) {
                if (x < split) { if (out.lTop < 0) out.lTop = y; out.lBottom = y; }
                else { if (out.rTop < 0) out.rTop = y; out.rBottom = y; }
            }
    return out;
}

// One row "xxxx    कमनपल" in a tree with `font` at 4x and the run-painting
// delegate; checks the Devanagari run against the x-height reference.
void checkWordRow(const char *what, const QFont &rowFont) {
    QTreeWidget tree;
    QFont big(rowFont);
    big.setPointSizeF(rowFont.pointSizeF() * 4);
    tree.setFont(big);
    tree.setItemDelegate(new NpDigitRunDelegate(&tree));
    tree.setHeaderHidden(true);
    tree.setUniformRowHeights(true);
    tree.resize(900, 300);
    auto *item = new QTreeWidgetItem(&tree, {QStringLiteral("xxxx    ") + npHeadlineSample()});
    tree.show();
    pump(30);
    const SplitInk ink = splitInk(&tree, item);
    const int xh = ink.lBottom - ink.lTop + 1, dh = ink.rBottom - ink.rTop + 1;
    const qreal ref = kNpHeadlineToXHeight * xh;
    std::printf("     %s (%s %.0fpt at 4x): x-height %d px, Devanagari run %d px (ref %.1f), "
                "bottoms %d/%d, row %d..%d, ink top %d\n",
                what, qPrintable(QFontInfo(big).family()), big.pointSizeF(), xh, dh, ref,
                ink.lBottom, ink.rBottom, ink.rowTop, ink.rowBottom, ink.rTop);
    EXPECT((QByteArray(what) + ": both runs drawn (vacuity guard)").constData(), ink.lTop >= 0 && ink.rTop >= 0);
    EXPECT((QByteArray(what) + ": Devanagari words >= 0.9x the x-height reference").constData(),
           ink.rTop >= 0 && dh >= 0.9 * ref);
    EXPECT((QByteArray(what) + ": same baseline").constData(), qAbs(ink.lBottom - ink.rBottom) <= 3);
    EXPECT((QByteArray(what) + ": inside the row, not clipped").constData(),
           ink.rTop > ink.rowTop && ink.rBottom < ink.rowBottom);
}

void testDevanagariWords(MainWindow *mw) {
    std::printf("N10: Devanagari words in run-painted rows and labels\n");
    if (npDigitFamily().isEmpty()) {
        std::printf("     skipped: no Devanagari font installed\n");
        return;
    }
    QTreeWidget *srTree = mw->searchResults() ? mw->searchResults()->findChild<QTreeWidget *>() : nullptr;
    EXPECT("Search Results tree (setup)", srTree != nullptr);
    if (srTree) checkWordRow("Search Results row", srTree->font());
    {
        ProjectSearch ps;
        QTreeWidget *pt = nullptr;
        for (QTreeWidget *t : ps.findChildren<QTreeWidget *>()) pt = t;
        EXPECT("Project Search tree (setup)", pt != nullptr);
        if (pt) checkWordRow("Project Search row", pt->font());
    }
    EXPECT("tree font: Devanagari runs use the Devanagari family; a words-only row grows to fit", [&]() {
        QTreeWidget tree;
        tree.setFont(srTree ? srTree->font() : QApplication::font());
        tree.setItemDelegate(new NpDigitRunDelegate(&tree));
        new QTreeWidgetItem(&tree, {QStringLiteral("xxxx")});
        new QTreeWidgetItem(&tree, {QString::fromUtf8("पंक्ति")});
        QStyleOptionViewItem opt;
        opt.initFrom(tree.viewport());
        opt.font = tree.font();
        const int hp = tree.itemDelegate()->sizeHint(opt, tree.model()->index(0, 0)).height();
        const int hw = tree.itemDelegate()->sizeHint(opt, tree.model()->index(1, 0)).height();
        const int need = QFontMetrics(npDevanagariFont(tree.font())).height();
        std::printf("     row heights: plain %d, Devanagari words %d, Devanagari font %s %d\n", hp, hw,
                    qPrintable(QFontInfo(npDevanagariFont(tree.font())).family()), need);
        return QFontInfo(npDevanagariFont(tree.font())).family() == npDigitFamily() &&
               QFontInfo(npDigitFont(tree.font())).family() == npDigitFamily() && hw >= need && hw >= hp;
    }());

    // Rich-text labels: the word runs carry the Devanagari font too.
    applyLanguage(QStringLiteral("hi"), npNumeralsNative());
    NppStatusBar sb;
    fillStatus(&sb);
    QLabel *size = statusLabel(&sb, "statusSize");
    const QString wordsHtml = npRichDigits(QString::fromUtf8("लंबाई : १२"), size->font());
    const QFont deva = npDevanagariFont(size->font());
    EXPECT("rich label: the word run carries the Devanagari font",
           wordsHtml.contains(QStringLiteral("font-family:'%1'; font-size:%2pt;\">%3</span>")
                                  .arg(deva.family())
                                  .arg(deva.pointSizeF(), 0, 'f', 2)
                                  .arg(QString::fromUtf8("लंबाई"))));
    // Each label font the app renders as rich text, at 4x, rendered.
    FindReplaceDialog dlg(mw);
    QLabel *findStatus = nullptr;
    for (QLabel *l : dlg.findChildren<QLabel *>())
        if (l->font().italic()) { findStatus = l; break; }
    ProjectSearch ps;
    QLabel *psStatus = nullptr;
    for (QLabel *l : ps.findChildren<QLabel *>())
        if (l->wordWrap()) psStatus = l;
    const QList<QPair<const char *, QFont>> labelFonts = {
        {"status bar label", size->font()},
        {"Find dialog status line", findStatus ? findStatus->font() : QFont()},
        {"Project Search status line", psStatus ? psStatus->font() : QFont()},
        {"message box", QApplication::font("QMessageBox")}};
    for (const auto &lf : labelFonts) {
        QFont big(lf.second);
        big.setPointSizeF(lf.second.pointSizeF() * 4);
        QLabel latin, words;
        latin.setFont(big);
        words.setFont(big);
        latin.setText(QStringLiteral("xxxx"));
        words.setText(npRichDigits(npHeadlineSample() + QString::fromUtf8(" १"), big));
        latin.resize(900, 200);
        words.resize(900, 200);
        // The word run alone: draw the label without its digit.
        words.setText(words.text().replace(QString::fromUtf8("१"), QString()));
        const QPair<int, int> li = inkRows(&latin), wi = inkRows(&words);
        const int xh = li.second - li.first + 1, dh = wi.second - wi.first + 1;
        const QFont plainFallback = big;
        const qreal fallback = npAboveBaseline(plainFallback, npHeadlineSample());
        std::printf("     %s (%s %.0fpt at 4x): x-height %d px, words %d px (plain fallback %.1f px, ref %.1f)\n",
                    lf.first, qPrintable(QFontInfo(big).family()), big.pointSizeF(), xh, dh, fallback,
                    kNpHeadlineToXHeight * xh);
        EXPECT((QByteArray(lf.first) + ": Devanagari words >= 0.9x the x-height reference").constData(),
               li.first >= 0 && wi.first >= 0 && dh >= 0.9 * kNpHeadlineToXHeight * xh);
    }
    applyLanguage(QStringLiteral("en"), npNumeralsNative());
}

}  // namespace

int main(int argc, char *argv[]) {
    QTemporaryDir home;
    if (!home.isValid()) return 2;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", (home.path() + "/.config").toUtf8());
    qputenv("XDG_DATA_HOME", (home.path() + "/.local/share").toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", (home.path() + "/AppData/Roaming").toUtf8());
    qputenv("LOCALAPPDATA", (home.path() + "/AppData/Local").toUtf8());
    qputenv("USERPROFILE", home.path().toUtf8());
#endif
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QStandardPaths::setTestModeEnabled(true);
    QApplication app(argc, argv);
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    std::printf("=== test_numerals ===\n");

    QDir().mkpath(Config::appConfigDir());
    {
        QFile f(Config::appConfigDir() + QStringLiteral("/config.json"));
        f.open(QIODevice::WriteOnly);
        f.write("{\"showWelcomeOnStartup\": false, \"autoSaveIntervalSec\": 300}\n");
    }
    Config::instance().load();
    QTemporaryDir work;

    testHelper();
    auto *mw = new MainWindow();
    mw->resize(1000, 650);
    mw->show();
    mw->runStartupNow();
    pump(100);
    testStatusBar(mw, work.path());
    testFindCount(mw, work.path());
    testPreferences();
    testStaysAscii(mw, work.path());
    testSummary(mw, work.path());
    testBigDigits(mw);
    testResultRows(mw, work.path());
    testMacroMessage(mw, work.path());
    testDevanagariWords(mw);

    std::printf("\n=== %d passed · %d failed ===\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
