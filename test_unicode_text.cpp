// SPDX-License-Identifier: GPL-3.0-or-later
//
// Unicode text handling: Hindi (Devanagari), CJK and accented Latin text must
// survive every search, replace, save and analysis path the way ASCII does.
//
// Each section pins one defect that shipped. The tests drive the real dialog
// buttons and a real MainWindow where the bug lived in the dialog, because the
// Rust engine alone already handled most of these inputs correctly.

#include "findreplace.h"
#include "numerals.h"
#include "mainwindow.h"
#include "editor.h"
#include "scintilla_keys.h"
#ifndef NOTEPATRA_SOURCE_DIR
#define NOTEPATRA_SOURCE_DIR ""
#endif
#include "rustbridge.h"
#include "searchresults.h"
#include "functionlist.h"
#include "compare.h"
#include "fonts.h"
#include "save_report.h"
#include "theme_detect.h"
#include "config.h"

#include <QApplication>
#include <QRegularExpression>
#include <QGuiApplication>
#include <QScreen>
#include <QCheckBox>
#include <QComboBox>
#include <QDir>
#include <QFile>
#include <QFrame>
#include <QLabel>
#include <QProcess>
#include <QMenu>
#include <QMenuBar>
#include <QPushButton>
#include <QRadioButton>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTreeWidget>
#include "text_search.h"
#include <QElapsedTimer>
#include "preview_pane.h"
#include "terminal.h"
#include <QTextBrowser>
#include <QPlainTextEdit>
#include <QTextEdit>
#include <QTextBlock>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QThread>
#include <QInputMethodEvent>
#include <QFontDatabase>
#include <atomic>
#include <functional>
#include <QGlyphRun>
#include <QRawFont>
#include <QTextLayout>
#include <QTextCodec>

#include <algorithm>
#include <cstdio>
#include <functional>
#include <limits>

static int g_pass = 0, g_fail = 0;
#define EXPECT(label, cond)                                                                        \
    do {                                                                                           \
        if (cond) {                                                                                \
            ++g_pass;                                                                              \
            std::printf("  [PASS] %s\n", label);                                                   \
        } else {                                                                                   \
            ++g_fail;                                                                              \
            std::printf("  [FAIL] %s\n", label);                                                   \
        }                                                                                          \
    } while (0)

static QString u(const char *s) { return QString::fromUtf8(s); }

// No real font loaded: Qt's offscreen plugin on Windows reads fonts only from
// QT_QPA_FONTDIR or Qt's lib/fonts, never C:\Windows\Fonts, so on a CI runner
// it has none and every glyph is an empty box (Linux lists only generic names
// then). Font family checks cannot hold there; they still run wherever a font
// is installed.
static bool noRealFonts() {
    for (const QString &f : QFontDatabase().families())
        if (!notepatraIsGenericFamily(f)) return false;
    return true;
}

// FindReplaceDialog's status lines in the running UI language.
static QString FR(const char *source, int n = -1, const char *comment = nullptr) {
    return QCoreApplication::translate("FindReplaceDialog", source, comment, n);
}
static QString countText(int n, const QString &needle) {
    return npDisplayTemplate(FR("Count: %n match(es) for \"%1\"", n)).arg(needle);
}
static QString replacedText(int n) {
    return npDisplayTemplate(FR("Replace All: %n occurrence(s) replaced", n));
}
static QString fifText(int hits, int files) {
    return FR("Find in Files: %1 in %2", -1, "%1 = N hit(s), %2 = M file(s)")
        .arg(npDisplayTemplate(FR("%n hit(s)", hits)), npDisplayTemplate(FR("%n file(s)", files)));
}
static bool reachedEnd(const QString &status, const QString &needle) {
    return status == FR("Reached end of document — \"%1\" not found further").arg(needle) ||
           status == FR("Reached start of document — \"%1\" not found further").arg(needle) ||
           status == FR("Reached end of document — press Find Next again to wrap to top") ||
           status == FR("Reached start of document — press Find Previous again to wrap to bottom");
}

// FindReplaceDialog's sources (with their '&') for the labels the checks name.
static const char *const kDialogSources[] = {
    "Match &whole word only", "Whole word", "Coun&t", "Replace &All", "Find All", "Find &Next",
    "Find Pre&vious", "Regular &expression", "Regex", "&Replace", "Normal", "No&rmal", "Mark All",
    "Match &case", "Match case"};

// `text` (English, no '&') and the same label in the running UI language.
static QStringList shownAs(const QString &text) {
    QStringList out{text};
    for (const char *src : kDialogSources)
        if (QString::fromUtf8(src).remove(QLatin1Char('&')) == text)
            out << QCoreApplication::translate("FindReplaceDialog", src).remove(QLatin1Char('&'));
    return out;
}

// A missing widget is a failed check and a stand-in, never a crash.
template <typename W> static W *found(W *w, const QString &what) {
    if (w) return w;
    EXPECT(qPrintable(QStringLiteral("the dialog has \"%1\"").arg(what)), false);
    return new W;
}

static QPushButton *buttonNamed(QWidget *root, const QString &text) {
    const QStringList names = shownAs(text);
    for (QPushButton *b : root->findChildren<QPushButton *>())
        if (names.contains(b->text().remove(QLatin1Char('&')))) return b;
    return found<QPushButton>(nullptr, text);
}

static QCheckBox *checkNamed(QWidget *root, const QString &text) {
    const QStringList names = shownAs(text);
    for (QCheckBox *b : root->findChildren<QCheckBox *>())
        if (names.contains(b->text().remove(QLatin1Char('&')))) return b;
    return found<QCheckBox>(nullptr, text);
}

static QRadioButton *radioNamed(QWidget *root, const QString &prefix) {
    const QStringList names = shownAs(prefix);
    for (QRadioButton *b : root->findChildren<QRadioButton *>())
        for (const QString &n : names)
            if (b->text().remove(QLatin1Char('&')).startsWith(n)) return b;
    return found<QRadioButton>(nullptr, prefix);
}

// The dialog's bottom status line: the word-wrapped label inside the sunken frame.
static QString dialogStatus(QDialog *dlg) {
    for (QLabel *l : dlg->findChildren<QLabel *>()) {
        auto *f = qobject_cast<QFrame *>(l->parentWidget());
        if (f && f->frameShape() == QFrame::StyledPanel && l->wordWrap()) return l->text();
    }
    return QString();
}

static void writeFile(const QString &path, const QByteArray &bytes) {
    QFile f(path);
    f.open(QIODevice::WriteOnly);
    f.write(bytes);
    f.close();
}

// Find All in Find in Files, run with Windows-1252 as the system code page, as
// on a Western-European Windows PC. Qt 5 reads a bare QTextStream in the system
// code page, so there no UTF-8 Hindi or CJK file ever matched; the UTF-8 code
// page of Linux and macOS hid it.
static void findAllInFiles(QWidget *fifTab) {
    QTextCodec *const was = QTextCodec::codecForLocale();
    QTextCodec *const cp1252 = QTextCodec::codecForName("Windows-1252");
    if (cp1252) QTextCodec::setCodecForLocale(cp1252);
    else EXPECT("Windows-1252 codec available (setup)", false);
    buttonNamed(fifTab, "Find All")->click();
    QTextCodec::setCodecForLocale(was);
}

struct FindUi {
    QWidget *findTab = nullptr, *replTab = nullptr, *fifTab = nullptr;
    QComboBox *findInput = nullptr, *replFind = nullptr, *replWith = nullptr;
    QComboBox *fifFind = nullptr, *fifDir = nullptr, *fifFilter = nullptr;
};

static FindUi findUi(FindReplaceDialog &dlg) {
    FindUi ui;
    auto *tabs = dlg.findChild<QTabWidget *>();
    ui.findTab = tabs->widget(0);
    ui.replTab = tabs->widget(1);
    ui.fifTab = tabs->widget(2);
    ui.findInput = ui.findTab->findChildren<QComboBox *>().value(0);
    auto rc = ui.replTab->findChildren<QComboBox *>();
    ui.replFind = rc.value(0);
    ui.replWith = rc.value(1);
    auto fc = ui.fifTab->findChildren<QComboBox *>();
    ui.fifFind = fc.value(0);
    ui.fifDir = fc.value(1);
    ui.fifFilter = fc.value(2);
    return ui;
}

// ── Fix 2: whole-word search with non-ASCII needles ──────────────────────────
// wholeWordWrap() escaped the needle with QRegularExpression::escape, which
// backslash-escapes every non-ASCII character. The Rust regex engine rejects
// "\क" as an unknown escape, so Count / Replace All / Find in Files reported 0.
static void testWholeWordNonAscii(MainWindow &mw, Editor *ed, const QString &dir) {
    std::printf("-- whole word, non-ASCII needles\n");
    FindReplaceDialog dlg(&mw);
    dlg.showFind();
    QApplication::processEvents();
    FindUi ui = findUi(dlg);

    const QString doc = u("कर्म करो। कर्मचारी कर्म\n文件 文件夹 (文件)\ncafé cafés Café\n");
    ed->setText(doc);

    checkNamed(ui.findTab, "Match whole word only")->setChecked(true);
    QPushButton *count = buttonNamed(ui.findTab, "Count");
    struct Case { const char *needle; int expected; };
    for (Case c : {Case{"कर्म", 2}, Case{"文件", 2}, Case{"café", 2}}) {
        ui.findInput->setCurrentText(u(c.needle));
        count->click();
        const QString want = countText(c.expected, u(c.needle));
        const QString label = QString("whole-word Count of %1 = %2 (got: %3)")
                                  .arg(u(c.needle)).arg(c.expected).arg(dialogStatus(&dlg));
        EXPECT(label.toUtf8().constData(), dialogStatus(&dlg).startsWith(want));
    }
    // ASCII unchanged.
    ed->setText("cat concat cat.\n");
    ui.findInput->setCurrentText("cat");
    count->click();
    EXPECT("whole-word Count of ASCII 'cat' = 2",
           dialogStatus(&dlg).startsWith(countText(2, ui.findInput->currentText())));
    // A literal with regex metacharacters is still literal.
    ed->setText("a+b a+bc a+b\n");
    ui.findInput->setCurrentText("a+b");
    count->click();
    EXPECT("whole-word Count of 'a+b' = 2", dialogStatus(&dlg).startsWith(countText(2, ui.findInput->currentText())));
    checkNamed(ui.findTab, "Match whole word only")->setChecked(false);

    // Replace All, whole word.
    ed->setText(doc);
    dlg.showReplace();
    checkNamed(ui.replTab, "Match whole word only")->setChecked(true);
    ui.replFind->setCurrentText(u("कर्म"));
    ui.replWith->setCurrentText(u("धर्म"));
    buttonNamed(ui.replTab, "Replace All")->click();
    EXPECT("whole-word Replace All on Hindi reports 2",
           dialogStatus(&dlg).startsWith(replacedText(2)));
    EXPECT("whole-word Replace All on Hindi rewrote only whole words",
           ed->text().startsWith(u("धर्म करो। कर्मचारी धर्म\n")));
    ui.replFind->setCurrentText(u("café"));
    ui.replWith->setCurrentText(u("bistro"));
    buttonNamed(ui.replTab, "Replace All")->click();
    EXPECT("whole-word Replace All on café", ed->text().endsWith(u("bistro cafés bistro\n")));
    checkNamed(ui.replTab, "Match whole word only")->setChecked(false);

    // Find in Files, whole word.
    writeFile(dir + "/fif.txt", doc.toUtf8());
    dlg.showFindInFiles();
    ui.fifFind->setCurrentText(u("文件"));
    ui.fifDir->setCurrentText(QDir::toNativeSeparators(dir));
    ui.fifFilter->setCurrentText("fif.txt");
    checkNamed(ui.fifTab, "Whole word")->setChecked(true);
    findAllInFiles(ui.fifTab);
    EXPECT("whole-word Find in Files on CJK finds 2 hits",
           dialogStatus(&dlg).startsWith(fifText(2, 1)));
    ui.fifFind->setCurrentText(u("कर्म"));
    findAllInFiles(ui.fifTab);
    EXPECT("whole-word Find in Files on Hindi finds 2 hits",
           dialogStatus(&dlg).startsWith(fifText(2, 1)));
    checkNamed(ui.fifTab, "Whole word")->setChecked(false);

    // The escape helper itself: metacharacters escaped, text untouched.
    EXPECT("regexEscape leaves Hindi untouched", RustCore::regexEscape(u("कर्म")) == u("कर्म"));
    EXPECT("regexEscape escapes metacharacters",
           RustCore::regexEscape(u("a.b(c)")) == u("a\\.b\\(c\\)"));
    dlg.close();
}

// ── Fix 3: regex Find Next / Replace on non-ASCII text ───────────────────────
// Find Next and single Replace used QScintilla's byte-based regex engine while
// Count used Rust: `[०-९]+` selected a wrong character, and Replace wrote into
// the middle of a Devanagari letter (पृष्ठ -> #ृष्ठ).
static QPair<long, long> selection(Editor *ed) {
    return {long(ed->SendScintilla(QsciScintilla::SCI_GETSELECTIONSTART)),
            long(ed->SendScintilla(QsciScintilla::SCI_GETSELECTIONEND))};
}

static void testRegexFindNextAgreesWithCount(MainWindow &mw, Editor *ed) {
    std::printf("-- regex Find Next / Replace agree with Count\n");
    FindReplaceDialog dlg(&mw);
    dlg.showFind();
    QApplication::processEvents();
    FindUi ui = findUi(dlg);
    radioNamed(ui.findTab, "Regular expression")->setChecked(true);
    QPushButton *next = buttonNamed(ui.findTab, "Find Next");
    QPushButton *prev = buttonNamed(ui.findTab, "Find Previous");

    const QString doc = u("पृष्ठ १२ और ३४५\nPage 12 and 345\n");
    ed->setText(doc);
    ed->setCursorPosition(0, 0);
    ui.findInput->setCurrentText(u("[०-९]+"));
    buttonNamed(ui.findTab, "Count")->click();
    EXPECT("Count of [०-९]+ = 2", dialogStatus(&dlg).startsWith(countText(2, ui.findInput->currentText())));
    const auto spans = RustCore::findAll(doc, u("[०-९]+"), true, false, false);
    EXPECT("engine reports 2 spans", spans.size() == 2);
    if (spans.size() == 2) {
        next->click();
        EXPECT("Find Next selects exactly the first Count span",
               selection(ed) == qMakePair(long(spans[0].start),
                                          long(spans[0].start + spans[0].length)));
        EXPECT("first match text is १२", ed->selectedText() == u("१२"));
        next->click();
        EXPECT("Find Next selects exactly the second Count span",
               selection(ed) == qMakePair(long(spans[1].start),
                                          long(spans[1].start + spans[1].length)));
        EXPECT("second match text is ३४५", ed->selectedText() == u("३४५"));
        prev->click();
        EXPECT("Find Previous goes back to the first span", ed->selectedText() == u("१२"));
    }

    // English regex behaviour (on English text; Rust's \d is Unicode-aware, so
    // in a mixed document it also matches Devanagari digits, as Count does).
    ed->setText("Title 7\nPage 12 and 345\n");
    ed->setCursorPosition(0, 0);
    ui.findInput->setCurrentText("\\d+");
    next->click();
    EXPECT("English \\d+ Find Next selects 7", ed->selectedText() == "7");
    next->click();
    EXPECT("English \\d+ Find Next selects 12", ed->selectedText() == "12");
    next->click();
    EXPECT("English \\d+ Find Next selects 345", ed->selectedText() == "345");
    ed->setCursorPosition(0, 0);
    ui.findInput->setCurrentText("^Page");
    next->click();
    EXPECT("^ anchors at a line start in Find Next", ed->selectedText() == "Page");
    buttonNamed(ui.findTab, "Count")->click();
    EXPECT("Count agrees: ^Page = 1", dialogStatus(&dlg).startsWith(countText(1, ui.findInput->currentText())));
    ui.findInput->setCurrentText("[0-9]+$");
    buttonNamed(ui.findTab, "Count")->click();
    EXPECT("Count: [0-9]+$ matches at each line end",
           dialogStatus(&dlg).startsWith(countText(2, ui.findInput->currentText())));
    ed->setText("a 1\r\nb 22\r\n");
    buttonNamed(ui.findTab, "Count")->click();
    EXPECT("Count: $ matches before CRLF", dialogStatus(&dlg).startsWith(countText(2, ui.findInput->currentText())));

    // Replace (single) with regex on Hindi.
    dlg.showReplace();
    radioNamed(ui.replTab, "Regex")->setChecked(true);
    QPushButton *replace = buttonNamed(ui.replTab, "Replace");
    ed->setText(doc);
    ed->setCursorPosition(0, 0);
    ui.replFind->setCurrentText(u("[०-९]+"));
    ui.replWith->setCurrentText("#");
    replace->click();   // selects the first match
    replace->click();   // replaces it, selects the next
    EXPECT("single regex Replace on Hindi does not corrupt letters",
           ed->text().startsWith(u("पृष्ठ # और ३४५\n")));
    EXPECT("next Hindi match is selected after Replace", ed->selectedText() == u("३४५"));
    ed->undo();
    EXPECT("one undo restores the replaced match", ed->text() == doc);

    // Capture groups expand like Replace All.
    ed->setText("Page 12 and 345\n");
    ed->setCursorPosition(0, 0);
    ui.replFind->setCurrentText("(\\d+)");
    ui.replWith->setCurrentText("<$1>");
    replace->click();
    replace->click();
    EXPECT("single regex Replace expands $1", ed->text() == "Page <12> and 345\n");
    buttonNamed(ui.replTab, "Replace All")->click();
    EXPECT("Replace All agrees", ed->text() == "Page <<12>> and <345>\n");
    radioNamed(ui.replTab, "Normal")->setChecked(true);
    radioNamed(ui.findTab, "Normal")->setChecked(true);
    dlg.close();
}

// ── Fix 5: no silent '?' when a legacy encoding cannot hold the text ─────────
// Encoding > Convert to ANSI / ISO-8859-1 then Save wrote every Hindi letter
// as '?' without a word. Convert and Save now refuse and say why; the check is
// a plain function so it is testable without a message box.
static QByteArray readAll(const QString &path) {
    QFile f(path);
    f.open(QIODevice::ReadOnly);
    return f.readAll();
}

static void testLegacyEncodingRefusesLoss(const QString &dir) {
    std::printf("-- legacy encodings refuse unencodable text\n");
    Editor ed;
    ed.setText(u("café\nकर्म\n"));
    QString problem;
    EXPECT("Convert to ANSI refuses Hindi text",
           !ed.convertEncoding("ANSI (Windows-1252)", &problem));
    EXPECT(QString("refusal names the first character and line (%1)").arg(problem)
               .toUtf8().constData(),
           problem.contains("U+0915") && problem.contains("line 2"));
    EXPECT("encoding unchanged after refusal", ed.encoding() == "UTF-8");
    problem.clear();
    EXPECT("Convert to ISO-8859-1 refuses Hindi text", !ed.convertEncoding("ISO-8859-1", &problem));
    EXPECT("ISO-8859-1 refusal has a message", !problem.isEmpty());

    ed.setText(u("café naïve\n"));
    EXPECT("Convert to ANSI accepts Latin text", ed.convertEncoding("ANSI (Windows-1252)"));
    EXPECT("encoding switched", ed.encoding() == "ANSI (Windows-1252)");

    // Save in a legacy encoding with text it cannot hold: refused, file kept.
    const QString path = dir + "/legacy.txt";
    writeFile(path, "original\n");
    ed.setText(u("café कर्म 😀\n"));
    EXPECT("Save in ANSI with Hindi text is refused", !ed.saveFile(path));
    EXPECT("refused Save explains why", ed.lastSaveError().contains("U+0915"));
    EXPECT("refused Save left the file untouched", readAll(path) == "original\n");
    EXPECT("unencodable count includes the emoji",
           Editor::unencodableReport("ANSI (Windows-1252)", u("😀")).contains("U+1F600"));
    // Every character that cannot be written is listed whole: a flag with
    // both regional indicators, an emoji with its skin tone or VS16.
    const QString many = Editor::unencodableReport(
        "ANSI (Windows-1252)", u("ok 😀 🇮🇳 👍🏽 ❤️ न 😀\n"));
    EXPECT(QString("report counts whole characters (%1)").arg(many).toUtf8().constData(),
           many.contains("cannot store 6 character(s)"));
    for (const char *want : {"\"😀\" (U+1F600)", "\"🇮🇳\" (U+1F1EE U+1F1F3)",
                             "\"👍🏽\" (U+1F44D U+1F3FD)", "\"❤️\" (U+2764 U+FE0F)",
                             "\"न\" (U+0928)"})
        EXPECT(QString("report lists %1").arg(u(want)).toUtf8().constData(),
               many.contains(u(want)));
    EXPECT("a repeated character is listed once", many.count(u("😀")) == 1);
    // Save as UTF-8 instead: what the refusal box offers.
    EXPECT("Save as UTF-8 instead writes the file", ed.saveAsUtf8Instead(path));
    EXPECT("encoding is now UTF-8", ed.encoding() == "UTF-8");
    EXPECT("file holds the UTF-8 text", readAll(path) == u("café कर्म 😀\n").toUtf8());

    // Encodable text still saves, byte-exact.
    ed.setText(u("café €5\n"));
    ed.convertEncoding("ANSI (Windows-1252)");
    EXPECT("Save in ANSI with Latin text works", ed.saveFile(path));
    EXPECT("ANSI bytes are cp1252", readAll(path) == QByteArray("caf\xE9 \x80" "5\n"));
    EXPECT("€ is not ISO-8859-1",
           !Editor::unencodableReport("ISO-8859-1", u("€")).isEmpty());
    EXPECT("UTF-8 never refuses", Editor::unencodableReport("UTF-8", u("कर्म 😀")).isEmpty());
    EXPECT("UTF-16 never refuses",
           Editor::unencodableReport("UTF-16 LE BOM", u("कर्म 😀")).isEmpty());
}

// ── Fix 6: UTF-16 byte-order mark written once ────────────────────────────────
// Qt's UTF-16LE/BE codecs add their own BOM, so saving a "UTF-16 LE BOM" file
// wrote FF FE FF FE, and a no-BOM "UTF-16 LE" file gained a BOM.
static QByteArray utf16(const QString &s, bool le) {
    QByteArray out;
    for (QChar c : s) {
        const char lo = char(c.unicode() & 0xFF), hi = char(c.unicode() >> 8);
        out.append(le ? lo : hi);
        out.append(le ? hi : lo);
    }
    return out;
}

static void testUtf16BomOnce(const QString &dir) {
    std::printf("-- UTF-16 BOM written exactly once\n");
    const QString text = u("A कर्म 😀\nz");
    struct Case { const char *enc; QByteArray bom; bool le; };
    for (const Case &c : {Case{"UTF-16 LE BOM", QByteArray("\xFF\xFE", 2), true},
                          Case{"UTF-16 BE BOM", QByteArray("\xFE\xFF", 2), false},
                          Case{"UTF-16 LE", QByteArray(), true},
                          Case{"UTF-16 BE", QByteArray(), false}}) {
        const QString path = dir + "/u16-" + QString(c.enc).replace(' ', '_') + ".txt";
        Editor ed;
        ed.setText(text);
        ed.setEncoding(c.enc);
        const bool saved = ed.saveFile(path);
        const QByteArray want = c.bom + utf16(text, c.le);
        const QByteArray got = readAll(path);
        EXPECT((QString("%1: saved").arg(c.enc)).toUtf8().constData(), saved);
        EXPECT((QString("%1: exact bytes (got %2 bytes, want %3)")
                    .arg(c.enc).arg(got.size()).arg(want.size())).toUtf8().constData(),
               got == want);
        // Reload needs the BOM: BOM-less UTF-16 is sniffed only for
        // ASCII-dominant text, which this sample is not.
        if (c.bom.isEmpty()) continue;
        Editor back;
        back.loadFile(path);
        EXPECT((QString("%1: reload round-trips the text").arg(c.enc)).toUtf8().constData(),
               back.text() == text);
        EXPECT((QString("%1: reload keeps the label").arg(c.enc)).toUtf8().constData(),
               back.encoding() == c.enc);
    }
}

// ── Fix 8: Qt-side regexes understand Hindi words ────────────────────────────
// Without UseUnicodePropertiesOption Qt's \w and \b are ASCII-only, and even
// with it older PCRE2 leaves combining marks out of \w: Python `def नमस्ते`
// was not listed, and Find in Files listed no line for a whole-word Hindi hit.
static int listedLines(MainWindow &mw) {
    auto *tree = mw.searchResults()->findChild<QTreeWidget *>();
    if (!tree || tree->topLevelItemCount() == 0) return -1;
    QTreeWidgetItem *session = tree->topLevelItem(0);
    int n = 0;
    for (int i = 0; i < session->childCount(); ++i) n += session->child(i)->childCount();
    return n;
}

static void testQtRegexUnicode(MainWindow &mw, const QString &dir) {
    std::printf("-- Qt regexes: Hindi identifiers and whole words\n");
    auto names = [](const QString &text, const QString &lang) {
        QStringList out;
        for (const auto &sym : FunctionList::parseSymbols(text, lang)) out << sym.name;
        return out;
    };
    const QStringList py = names(u("class छात्र:\n    def नमस्ते(self):\n        pass\n"
                                   "def total_price(x):\n    pass\n"),
                                 "Python");
    EXPECT("Python class छात्र listed", py.contains(u("छात्र")));
    EXPECT("Python def नमस्ते listed whole (virama, vowel sign)", py.contains(u("नमस्ते")));
    EXPECT("Python ASCII def still listed", py.contains("total_price"));
    const QStringList js = names(u("function गणना(a) {\n}\nfunction add(a, b) {\n}\n"),
                                 "JavaScript");
    EXPECT("JS function गणना listed", js.contains(u("गणना")));
    EXPECT("JS ASCII function still listed", js.contains("add"));
    const QStringList cpp = names(u("int जोड़(int a, int b) {\n}\nvoid run() {\n}\n"), "C++");
    EXPECT("C++ function जोड़ listed with its nukta", cpp.contains(u("जोड़")));
    EXPECT("C++ ASCII function still listed", cpp.contains("run"));

    // Find in Files lists the matching LINES with Qt's engine.
    writeFile(dir + "/fif8.txt", u("कर्म करो\nकर्मचारी\nकर्मों का फल\nplain\n").toUtf8());
    FindReplaceDialog dlg(&mw);
    dlg.showFindInFiles();
    FindUi ui = findUi(dlg);
    ui.fifFind->setCurrentText(u("कर्म"));
    ui.fifDir->setCurrentText(QDir::toNativeSeparators(dir));
    ui.fifFilter->setCurrentText("fif8.txt");
    checkNamed(ui.fifTab, "Whole word")->setChecked(true);
    findAllInFiles(ui.fifTab);
    EXPECT("whole-word Find in Files lists exactly the 1 matching line",
           listedLines(mw) == 1);
    checkNamed(ui.fifTab, "Whole word")->setChecked(false);
    checkNamed(ui.fifTab, "Regex")->setChecked(true);
    ui.fifFind->setCurrentText(u("^\\w+$"));
    findAllInFiles(ui.fifTab);
    EXPECT("regex ^\\w+$ lists the one-word Hindi line and the ASCII line",
           listedLines(mw) == 2);
    checkNamed(ui.fifTab, "Regex")->setChecked(false);
    dlg.close();
}

// ── Fix 12: Compare highlights whole Hindi words ─────────────────────────────
// tokenizeLine() split words at every combining mark (isLetterOrNumber is
// false for ि, ्, ं), so पंक्ति vs पंक्ती highlighted only the vowel signs.
static QPair<long, long> indicatorRun(QsciScintilla *ed, int indic) {
    const long len = ed->SendScintilla(QsciScintilla::SCI_GETLENGTH);
    for (long pos = 0; pos < len; ++pos) {
        if (ed->SendScintilla(QsciScintilla::SCI_INDICATORVALUEAT, indic, pos)) {
            const long end = ed->SendScintilla(QsciScintilla::SCI_INDICATOREND, indic, pos);
            return {pos, end};
        }
    }
    return {-1, -1};
}

static void testCompareWholeWords() {
    std::printf("-- Compare: word highlight covers whole Hindi words\n");
    CompareWidget cw;
    cw.compare(u("पंक्ति एक\nsame\n"), "a.txt", u("पंक्ती एक\nsame\n"), "b.txt");
    QApplication::processEvents();
    QsciScintilla *left = nullptr, *right = nullptr;
    for (QsciScintilla *s : cw.findChildren<QsciScintilla *>()) {
        if (s->text().startsWith(u("पंक्ति"))) left = s;
        if (s->text().startsWith(u("पंक्ती"))) right = s;
    }
    EXPECT("both compare panes found", left && right);
    if (!left || !right) return;
    const long word = u("पंक्ति").toUtf8().size();
    EXPECT("left highlight is the whole word पंक्ति", indicatorRun(left, 10) == qMakePair(0L, word));
    EXPECT("right highlight is the whole word पंक्ती",
           indicatorRun(right, 11) == qMakePair(0L, long(u("पंक्ती").toUtf8().size())));
    // ASCII unchanged: only the changed word.
    cw.compare("alpha beta gamma\n", "a.txt", "alpha BETA gamma\n", "b.txt");
    QApplication::processEvents();
    for (QsciScintilla *s : cw.findChildren<QsciScintilla *>()) {
        if (s->text().startsWith("alpha beta")) left = s;
    }
    EXPECT("ASCII highlight is just 'beta'", indicatorRun(left, 10) == qMakePair(6L, 10L));

    // E5: emoji are whole tokens: 🇮🇳 vs 🇮🇸 share a regional indicator and a
    // high surrogate, and the old per-unit tokens highlighted half a flag.
    struct Pair { const char *a, *b; };
    for (const Pair &p : {Pair{"🇮🇳", "🇮🇸"}, Pair{"👍🏽", "👍🏿"}, Pair{"👨‍👩‍👧", "👨‍👩‍👦"},
                          Pair{"😀", "😁"}}) {
        const QString a = u(p.a), b = u(p.b);
        cw.compare("x " + a + " y\n", "a.txt", "x " + b + " y\n", "b.txt");
        QApplication::processEvents();
        for (QsciScintilla *s : cw.findChildren<QsciScintilla *>()) {
            if (s->text().startsWith("x " + a)) left = s;
            if (s->text().startsWith("x " + b)) right = s;
        }
        const auto runL = indicatorRun(left, 10), runR = indicatorRun(right, 11);
        EXPECT(QString("Compare highlights the whole %1 (got %2-%3)").arg(a).arg(runL.first)
                   .arg(runL.second).toUtf8().constData(),
               runL == qMakePair(2L, 2L + a.toUtf8().size()));
        EXPECT(QString("Compare highlights the whole %1 (got %2-%3)").arg(b).arg(runR.first)
                   .arg(runR.second).toUtf8().constData(),
               runR == qMakePair(2L, 2L + b.toUtf8().size()));
    }
}

// ── Fix 13: code font falls back to a Devanagari font that shapes ────────────
// With FreeFont installed, Qt fell back from the monospace code font to
// FreeMono for Devanagari, which draws no conjuncts. QScintilla passes only a
// family name, so the fallback is registered as a family substitution.
static QStringList glyphFamilies(const QFont &f, const QString &text) {
    QTextLayout layout(text, f);
    layout.beginLayout();
    layout.createLine();
    layout.endLayout();
    QStringList fams;
    for (const QGlyphRun &run : layout.glyphRuns())
        if (!run.glyphIndexes().isEmpty()) fams << run.rawFont().familyName();
    return fams;
}

static void testCodeFontDevanagariFallback() {
    std::printf("-- code font: Devanagari fallback registered\n");
    const QFont code = notepatraCodeFont();
    const QStringList subs = QFont::substitutes(code.family());
    if (noRealFonts()) {
        // Fallbacks are registered only for an installed code family.
        std::printf("  [SKIP] no fonts in this platform plugin: substitution checks skipped\n");
    } else {
        EXPECT("code family has Noto Sans Devanagari substitution",
               subs.contains("Noto Sans Devanagari", Qt::CaseInsensitive));
        EXPECT("code family has Nirmala UI substitution (Windows)",
               subs.contains("Nirmala UI", Qt::CaseInsensitive));
        EXPECT("code family has Kohinoor Devanagari substitution (macOS)",
               subs.contains("Kohinoor Devanagari", Qt::CaseInsensitive));
        EXPECT("code family has Mangal substitution (older Windows)",
               subs.contains("Mangal", Qt::CaseInsensitive));
    }
    if (QFontDatabase().families().contains("Noto Sans Devanagari")) {
        const QStringList fams = glyphFamilies(code, u("हिन्दी कर्म"));
        const QString shown = fams.join(",");
        EXPECT(QString("Devanagari drawn with Noto Sans Devanagari (runs: %1)")
                   .arg(shown).toUtf8().constData(),
               fams.contains("Noto Sans Devanagari") && !fams.contains("FreeMono"));
        // Compare first families: a family string may carry the
        // substitution list ("DejaVu Sans Mono,noto sans devanagari,...").
        auto first = [](const QString &f) { return f.section(QLatin1Char(','), 0, 0).trimmed(); };
        const QString asciiRun = glyphFamilies(code, "abc").value(0);
        const QString codeFamily = QFontInfo(code).family();
        EXPECT(QString("ASCII still drawn with the code family (%1, code font %2)")
                   .arg(asciiRun, codeFamily).toUtf8().constData(),
               !asciiRun.isEmpty() &&
                   first(asciiRun).compare(first(codeFamily), Qt::CaseInsensitive) == 0);
    } else {
        std::printf("  [SKIP] Noto Sans Devanagari not installed; render check skipped\n");
    }
    // Optional visual proof: NOTEPATRA_TEST_SHOT_DIR=<dir> saves the editor.
    const QString shotDir = qEnvironmentVariable("NOTEPATRA_TEST_SHOT_DIR");
    if (!shotDir.isEmpty()) {
        Editor ed;
        ed.resize(700, 160);
        ed.setText(u("हिन्दी कर्म क्षत्रिय सृष्टि  | code: int x = 42;\nपंक्ति: ४ 4   स्तंभ: २२ 22\n"));
        ed.show();
        QApplication::processEvents();
        ed.grab().save(shotDir + "/editor_devanagari.png");
        std::printf("  saved %s/editor_devanagari.png\n", shotDir.toUtf8().constData());
    }
}

// ── F1: multi-code-point text in ONE key event / IME commit ──────────────────
// QScintilla 2.14.1 aborts with "UTF32FromUTF8: attempted write beyond end"
// when one QKeyEvent carries more than one code point (Hindi InScript
// ligature keys send "क्ष"; emoji keyboards send flags, ZWJ sequences,
// skin tones, keycaps and VS16 sequences as one event).
static const char *kMultiCp[] = {
    "क्ष", "कर्म", "😀", "🇮🇳", "👨‍👩‍👧", "👍🏽", "1️⃣", "❤️", "é", "ab",
    // A supplementary-plane first character was silently dropped (not
    // isPrint()), and so were format characters.
    "𝒜", "\u200C", "\u200B", "\uFEFF",
    "✌🏽", "©️", "⛹️‍♀️", "क्\u200D", "e\u0301", "🏳️‍🌈",
    // A control character after the first one aborted too (test_monkey).
    "é\t", "क्ष\tx", "😀\x1b", "\u200C\t",
};

static void testMultiCodePointInput() {
    std::printf("-- one key event / IME commit with several code points\n");
    {
        Editor ed;
        ed.show();
        ed.setText("xyz\n");
        ed.SendScintilla(QsciScintilla::SCI_SETSEL, 0, 3);
        QKeyEvent ev(QEvent::KeyPress, 0, Qt::NoModifier, u("🇮🇳"));
        QApplication::sendEvent(&ed, &ev);
        EXPECT("emoji key replaces the selection", ed.text() == u("🇮🇳\n"));
        ed.setText("abcd\n");
        ed.setCursorPosition(0, 1);
        ed.setOverwriteMode(true);
        QKeyEvent ov(QEvent::KeyPress, 0, Qt::NoModifier, u("क्ष"));
        QApplication::sendEvent(&ed, &ov);
        EXPECT("overtype replaces one char per code point", ed.text() == u("aक्ष\n"));
        ed.setOverwriteMode(false);
        ed.setText("abc\n");
        QKeyEvent ctrlA(QEvent::KeyPress, Qt::Key_A, Qt::ControlModifier, "\x01");
        QApplication::sendEvent(&ed, &ctrlA);
        EXPECT("Ctrl+A still selects all", ed.selectedText() == "abc\n");
    }
    for (const char *raw : kMultiCp) {
        const QString t = u(raw);
        for (int viaIme = 0; viaIme < 2; ++viaIme) {
            Editor ed;
            ed.show();
            ed.setText("ab\n");
            ed.setCursorPosition(0, 1);
            ed.setFocus();
            if (viaIme) {
                QInputMethodEvent ime;
                ime.setCommitString(t);
                QApplication::sendEvent(&ed, &ime);
            } else {
                QKeyEvent ev(QEvent::KeyPress, 0, Qt::NoModifier, t);
                QApplication::sendEvent(&ed, &ev);
            }
            const QString want = "a" + t + "b\n";
            const QString how = viaIme ? "IME commit" : "key event";
            EXPECT(QString("%1 %2: inserted exactly once").arg(how, t).toUtf8().constData(),
                   ed.text() == want);
            const long caret = ed.SendScintilla(QsciScintilla::SCI_GETCURRENTPOS);
            EXPECT(QString("%1 %2: caret after the text").arg(how, t).toUtf8().constData(),
                   caret == 1 + t.toUtf8().size());
            ed.undo();
            EXPECT(QString("%1 %2: one undo removes it").arg(how, t).toUtf8().constData(),
                   ed.text() == "ab\n");
        }
    }
}

// ── F1c: read-only, and the plain QsciScintilla views (test_monkey found both) ──
static void testMultiCodePointElsewhere() {
    std::printf("-- several code points: read-only, and plain Scintilla views\n");
    for (const char *raw : {"क्ष", "é\t", "🇮🇳"}) {
        const QString t = u(raw);
        Editor ro;
        ro.show();
        ro.setText("ab\n");
        ro.setReadOnly(true);
        QKeyEvent ev(QEvent::KeyPress, 0, Qt::NoModifier, t);
        QApplication::sendEvent(&ro, &ev);
        EXPECT(QString("read-only Editor, %1: no crash, unchanged").arg(t).toUtf8().constData(),
               ro.text() == "ab\n");
        for (int readOnly = 0; readOnly < 2; ++readOnly) {
            QsciScintilla plain;
            NpScintillaKeys::install(&plain);
            plain.show();
            plain.setText("ab\n");
            plain.setCursorPosition(0, 1);
            plain.setReadOnly(readOnly);
            QKeyEvent key(QEvent::KeyPress, 0, Qt::NoModifier, t);
            QApplication::sendEvent(&plain, &key);
            const QString want = readOnly ? QString("ab\n") : "a" + t + "b\n";
            EXPECT(QString("plain view%1, %2: typed once, no crash")
                       .arg(readOnly ? " (read-only)" : "", t).toUtf8().constData(),
                   plain.text() == want);
        }
    }
    // Every plain QsciScintilla the app makes gets the key filter.
    QDir src(QStringLiteral(NOTEPATRA_SOURCE_DIR "/src"));
    int views = 0;
    QStringList missing;
    for (const QString &name : src.entryList({"*.cpp"}, QDir::Files)) {
        QFile f(src.filePath(name));
        if (!f.open(QIODevice::ReadOnly)) continue;
        const QStringList lines = QString::fromUtf8(f.readAll()).split('\n');
        static const QRegularExpression made(R"((\w+)\s*=\s*new QsciScintilla\b)");
        for (int i = 0; i < lines.size(); ++i) {
            const QRegularExpressionMatch m = made.match(lines[i]);
            if (!m.hasMatch()) continue;
            ++views;
            const QString call = "NpScintillaKeys::install(" + m.captured(1) + ")";
            bool found = false;
            for (int j = i; j < qMin(int(lines.size()), i + 4) && !found; ++j)
                found = lines[j].contains(call);
            if (!found) missing << QString("%1:%2").arg(name).arg(i + 1);
        }
    }
    EXPECT(QString("the scan sees the app's plain views (%1)").arg(views).toUtf8().constData(),
           views >= 4);
    EXPECT(QString("each one installs NpScintillaKeys (missing: %1)").arg(missing.join(", "))
               .toUtf8().constData(),
           missing.isEmpty());
}

// ── A: completion lists Hindi / CJK words ────────────────────────────────────
// QScintilla's word scan is byte-based: non-ASCII words never completed.
static void typeText(Editor &ed, const QString &t) {
    for (int i = 0; i < t.size(); ++i) {
        const int len = t.at(i).isHighSurrogate() ? 2 : 1;
        QKeyEvent ev(QEvent::KeyPress, 0, Qt::NoModifier, t.mid(i, len));
        QApplication::sendEvent(&ed, &ev);
        i += len - 1;
    }
    QApplication::processEvents();
}

static void testUnicodeCompletion() {
    std::printf("-- completion: Hindi / CJK words\n");
    struct Case { const char *doc, *typed, *want; };
    for (const Case &c : {Case{"प्रकृति प्रकाश\n", "प्रक", "प्रकाश"},
                          Case{"文件夹 文件名\n", "文件", "文件名"},
                          Case{"conventional convert\n", "con", "conventional"},
                          Case{"café cafétéria\n", "café", "cafétéria"}}) {
        Editor ed;
        ed.show();
        ed.setFocus();
        ed.setAutoCompletionSource(QsciScintilla::AcsDocument);
        ed.setAutoCompletionThreshold(1);
        ed.setText(u(c.doc));
        ed.SendScintilla(QsciScintilla::SCI_DOCUMENTEND);
        typeText(ed, u(c.typed));
        const bool active = ed.SendScintilla(QsciScintilla::SCI_AUTOCACTIVE) != 0;
        EXPECT(QString("typing %1 opens a completion list").arg(u(c.typed)).toUtf8().constData(),
               active);
        if (!active) continue;
        ed.SendScintilla(QsciScintilla::SCI_AUTOCCOMPLETE);
        const QString last = ed.text(ed.lines() - 1);
        EXPECT(QString("accepting completes to %1 (got %2)").arg(u(c.want), last)
                   .toUtf8().constData(),
               last == u(c.want));
    }
}

// ── A2: a completion list with no screen under the word crashed (test_monkey) ──
static void testCompletionOffScreen() {
    std::printf("-- completion: the word on no screen\n");
    QRect screens;
    for (QScreen *s : QGuiApplication::screens()) screens |= s->geometry();
    for (const char *typed : {"con", "प्रक"}) {
        Editor ed;
        ed.resize(500, 200);
        ed.setAutoCompletionSource(QsciScintilla::AcsAll);
        ed.setAutoCompletionThreshold(1);
        ed.setText(u("conventional convert प्रकृति प्रकाश\n"));
        ed.move(screens.topLeft() + QPoint(20, 20));
        ed.show();
        ed.setFocus();
        QApplication::processEvents();
        ed.SendScintilla(QsciScintilla::SCI_DOCUMENTEND);
        typeText(ed, u(typed));
        EXPECT(QString("on a screen, typing %1 opens a list").arg(u(typed)).toUtf8().constData(),
               ed.SendScintilla(QsciScintilla::SCI_AUTOCACTIVE) != 0);
        ed.SendScintilla(QsciScintilla::SCI_AUTOCCANCEL);
        ed.setText(u("conventional convert प्रकृति प्रकाश\n"));
        ed.move(screens.bottomRight() + QPoint(3000, 3000));
        QApplication::processEvents();
        ed.SendScintilla(QsciScintilla::SCI_DOCUMENTEND);
        typeText(ed, u(typed));
        ed.autoCompleteFromAll();
        ed.autoCompleteFromDocument();
        ed.autoCompleteFromAPIs();
        EXPECT(QString("off every screen, %1 typed and completed: no crash, no list")
                   .arg(u(typed)).toUtf8().constData(),
               ed.SendScintilla(QsciScintilla::SCI_AUTOCACTIVE) == 0 &&
                   ed.text().endsWith(u("\n") + u(typed)));
    }
}

// Review L5: the list follows edits (words are collected again after a
// change), and typing costs what it costs with completion off: a 10 MB
// single line once paid a copy of the line (and of the whole document for
// a non-ASCII word) on every key.
static void testCompletionFollowsEditsAndIsCheap() {
    std::printf("-- completion: follows edits, cheap per key\n");
    {
        Editor ed;
        ed.show();
        ed.setFocus();
        ed.setAutoCompletionSource(QsciScintilla::AcsDocument);
        ed.setAutoCompletionThreshold(1);
        ed.setText(u("प्रकाश\n"));
        ed.SendScintilla(QsciScintilla::SCI_DOCUMENTEND);
        typeText(ed, u("प्र"));
        EXPECT("first list opens", ed.SendScintilla(QsciScintilla::SCI_AUTOCACTIVE) != 0);
        ed.SendScintilla(QsciScintilla::SCI_AUTOCCANCEL);
        ed.setText(u("प्रकृति\n"));
        ed.SendScintilla(QsciScintilla::SCI_DOCUMENTEND);
        typeText(ed, u("प्र"));
        bool ok = ed.SendScintilla(QsciScintilla::SCI_AUTOCACTIVE) != 0;
        if (ok) {
            ed.SendScintilla(QsciScintilla::SCI_AUTOCCOMPLETE);
            ok = ed.text(ed.lines() - 1) == u("प्रकृति");
        }
        EXPECT("after the text changes, the list offers the new word, not the old one", ok);
    }
}

// Re-review: in a big Hindi document the word list was collected again on
// every key (70-97 ms a key on 8 MB). Words are now counted once and kept
// up to date edit by edit. Checked with counters, which do not depend on the
// machine's speed: no full count while typing, a bounded number of bytes
// read per key; and the counts after many kinds of edit equal a fresh count.
static QString hindiDocument(int bytes) {
    const QStringList words = {u("नमस्ते"), u("प्रकाश"), u("किताब"), u("विद्यालय"),
                               u("समाचार"), u("café"), u("文件"), "lorem", "ipsum"};
    QString text;
    quint32 seed = 7;
    int n = 0;
    while (text.size() * 2 < bytes) {
        seed = seed * 1103515245u + 12345u;
        text += words.at(int((seed >> 16) % words.size()));
        // Some words occur once, so the list has many entries.
        if ((seed >> 8) % 5 == 0) text += QString::number(n++);
        text += ((seed >> 4) % 9 == 0) ? "\n" : " ";
    }
    return text;
}

static void key(Editor &ed, int k, Qt::KeyboardModifiers m);

static QMap<QString, int> freshCounts(const QString &text) {
    Editor fresh;
    fresh.setAutoCompletionSource(QsciScintilla::AcsDocument);
    fresh.setText(text + u(" नम"));
    fresh.SendScintilla(QsciScintilla::SCI_DOCUMENTEND);
    fresh.showUnicodeWordCompletion(false);
    QMap<QString, int> counts = fresh.completionWords();
    if (--counts[u("नम")] <= 0) counts.remove(u("नम"));
    return counts;
}

static void testCompletionCountsFollowEdits() {
    std::printf("-- completion: word counts follow every kind of edit\n");
    Editor ed;
    ed.show();
    ed.setFocus();
    ed.setAutoCompletionSource(QsciScintilla::AcsDocument);
    ed.setAutoCompletionThreshold(1);
    ed.setText(hindiDocument(4000));
    ed.SendScintilla(QsciScintilla::SCI_DOCUMENTEND);
    typeText(ed, u(" नम"));  // the first list counts the words
    ed.SendScintilla(QsciScintilla::SCI_AUTOCCANCEL);
    EXPECT("the first list counts the document once", ed.completionStats().rebuilds == 1);
    auto agrees = [&](const char *what) {
        const QMap<QString, int> want = freshCounts(ed.text());
        const QMap<QString, int> got = ed.completionWords();
        EXPECT(QString("after %1 the counts equal a fresh count (%2 words)")
                   .arg(what).arg(got.size()).toUtf8().constData(),
               got == want);
    };
    agrees("typing");
    // In the middle of a word, joining two words, splitting one.
    // Positions in characters (Scintilla's are bytes).
    auto at = [&](long chars) {
        return ed.SendScintilla(QsciScintilla::SCI_POSITIONRELATIVE, 0L, chars);
    };
    ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, at(10));
    typeText(ed, u("क्ष x "));
    agrees("typing inside a word");
    for (int i = 0; i < 7; ++i) key(ed, Qt::Key_Backspace, Qt::NoModifier);
    agrees("backspace across words");
    for (int i = 0; i < 4; ++i) key(ed, Qt::Key_Delete, Qt::NoModifier);
    agrees("delete forward");
    ed.SendScintilla(QsciScintilla::SCI_SETSEL, at(30), at(200));
    ed.replaceSelectedText(u("नया शब्द"));
    agrees("replacing a selection");
    ed.undo();
    agrees("undo");
    ed.redo();
    agrees("redo");
    ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, 0L);
    ed.insert(u("आरंभ "));
    agrees("inserting at the start");
    ed.SendScintilla(QsciScintilla::SCI_DOCUMENTEND);
    typeText(ed, u(" अंत"));
    ed.SendScintilla(QsciScintilla::SCI_AUTOCCANCEL);
    agrees("typing at the end");
    EXPECT("small edits never count the document again", ed.completionStats().rebuilds == 1);
    // A large edit drops the counts; the next list counts again.
    ed.setText(hindiDocument(200000));
    EXPECT("a large edit drops the counts", ed.completionWords().isEmpty());
    ed.SendScintilla(QsciScintilla::SCI_DOCUMENTEND);
    typeText(ed, u(" नम"));
    ed.SendScintilla(QsciScintilla::SCI_AUTOCCANCEL);
    EXPECT("the next list counts again", ed.completionStats().rebuilds == 2);
    agrees("a large edit");
}

static void testCompletionCostPerKey() {
    std::printf("-- completion: cost per key in an 8 MB Hindi document\n");
    Editor ed;
    ed.show();
    ed.setFocus();
    ed.setAutoCompletionSource(QsciScintilla::AcsDocument);
    ed.setAutoCompletionThreshold(1);
    ed.setText(hindiDocument(8 * 1024 * 1024));
    ed.SendScintilla(QsciScintilla::SCI_DOCUMENTEND);
    typeText(ed, u("\nनम"));
    ed.SendScintilla(QsciScintilla::SCI_AUTOCCANCEL);
    typeText(ed, " ");
    EXPECT("the first list counts the document once", ed.completionStats().rebuilds == 1);

    struct Run { const char *name; QString keys; };
    for (const Run &r : {Run{"ASCII", "lorem ipsum dolor "}, Run{"Hindi", u("नमस्ते प्रकाश ")}}) {
        const Editor::CompletionStats before = ed.completionStats();
        qint64 worst = 0;
        for (const QChar c : r.keys) {
            const qint64 b0 = ed.completionStats().bytesRead;
            typeText(ed, QString(c));
            worst = std::max(worst, ed.completionStats().bytesRead - b0);
            if (ed.SendScintilla(QsciScintilla::SCI_AUTOCACTIVE))
                ed.SendScintilla(QsciScintilla::SCI_AUTOCCANCEL);
        }
        EXPECT(QString("typing %1: the words are never counted again").arg(r.name)
                   .toUtf8().constData(),
               ed.completionStats().rebuilds == before.rebuilds);
        EXPECT(QString("typing %1: at most 256 bytes read per key (most: %2)")
                   .arg(r.name).arg(worst).toUtf8().constData(),
               worst > 0 && worst <= 256);
    }

    // The check that runs on every key, at a caret after an ASCII word.
    typeText(ed, "lorem");
    if (ed.SendScintilla(QsciScintilla::SCI_AUTOCACTIVE))
        ed.SendScintilla(QsciScintilla::SCI_AUTOCCANCEL);
    const qint64 read0 = ed.completionStats().bytesRead;
    QElapsedTimer t;
    t.start();
    for (int i = 0; i < 1000; ++i) ed.showUnicodeWordCompletion(true);
    const double perCall = double(t.nsecsElapsed()) / 1e6 / 1000;
    const qint64 perCallBytes = (ed.completionStats().bytesRead - read0) / 1000;
    EXPECT(QString("each call reads the word before the caret (%1 bytes)").arg(perCallBytes)
               .toUtf8().constData(),
           perCallBytes > 0 && perCallBytes <= 64);
    EXPECT(QString("after an ASCII word the check costs %1 ms a call (under 0.5)")
               .arg(perCall, 0, 'f', 4).toUtf8().constData(),
           perCall < 0.5);
    ed.setModified(false);
}

// ── B: canonically equivalent text finds itself ──────────────────────────────
// फ़ typed as U+095E and as फ + nukta (U+092B U+093C) look the same; so do é
// and e + U+0301, and two marks in either order. Find treated them as
// different text. E4: no match may start or end inside an emoji cluster.
static void testCanonicalSearch(MainWindow &mw, Editor *ed, const QString &dir) {
    std::printf("-- canonically equivalent search, emoji clusters\n");
    FindReplaceDialog dlg(&mw);
    dlg.showFind();
    QApplication::processEvents();
    FindUi ui = findUi(dlg);
    QPushButton *count = buttonNamed(ui.findTab, "Count");
    auto countOf = [&](const QString &needle) {
        ui.findInput->setCurrentText(needle);
        count->click();
        return dialogStatus(&dlg);
    };

    const QString composed = u("\u095Eाइल");             // फ़ाइल, one code point फ़
    const QString decomposed = u("\u092B\u093Cाइल");     // फ + nukta
    const QString doc = composed + " " + decomposed + u(" café cafe\u0301 q\u0323\u0307 q\u0307\u0323\n");
    ed->setText(doc);
    for (const QString &needle : {composed, decomposed}) {
        const QString got = countOf(needle);
        EXPECT(QString("Count finds both spellings of फ़ाइल (needle %1 cps; got %2)")
                   .arg(needle.size()).arg(got).toUtf8().constData(),
               got.startsWith(countText(2, needle)));
    }
    EXPECT("Count: é composed finds e + U+0301 too",
           countOf(u("café")).startsWith(countText(2, u("café"))));
    EXPECT("Count: marks in either order match",
           countOf(u("q\u0307\u0323")).startsWith(countText(2, u("q\u0307\u0323"))));
    EXPECT("Count: a bare base letter does not match inside a composed char",
           countOf(u("\u092B")).startsWith(countText(1, u("\u092B"))));
    EXPECT("Count: case-insensitive still works", countOf(u("CAFÉ")).startsWith(countText(2, u("CAFÉ"))));

    // Find Next selects the original bytes of each spelling.
    ui.findInput->setCurrentText(composed);
    ed->setCursorPosition(0, 0);
    buttonNamed(ui.findTab, "Find Next")->click();
    EXPECT("Find Next selects the composed spelling", ed->selectedText() == composed);
    buttonNamed(ui.findTab, "Find Next")->click();
    EXPECT("Find Next selects the decomposed spelling", ed->selectedText() == decomposed);

    // Mark paints both.
    dlg.showMark();
    QApplication::processEvents();
    auto *markTab = dlg.findChild<QTabWidget *>()->currentWidget();
    markTab->findChildren<QComboBox *>().value(0)->setCurrentText(composed);
    buttonNamed(markTab, "Mark All")->click();
    const long second = doc.left(doc.indexOf(decomposed)).toUtf8().size();
    EXPECT("Mark paints the decomposed spelling",
           ed->SendScintilla(QsciScintilla::SCI_INDICATORVALUEAT, 8, second) != 0);

    // Single Replace, then Replace All.
    dlg.showReplace();
    ui.replFind->setCurrentText(decomposed);
    ui.replWith->setCurrentText("FILE");
    ed->setText(doc);
    ed->setCursorPosition(0, 0);
    QPushButton *repl = buttonNamed(ui.replTab, "Replace");
    repl->click();  // selects the first match
    repl->click();  // replaces it
    EXPECT("single Replace rewrites the composed spelling",
           ed->text().startsWith(QString("FILE ") + decomposed));
    ed->setText(doc);
    buttonNamed(ui.replTab, "Replace All")->click();
    EXPECT("Replace All rewrites both spellings",
           ed->text() == u("FILE FILE café cafe\u0301 q\u0323\u0307 q\u0307\u0323\n"));
    EXPECT("Replace All reports 2", dialogStatus(&dlg).startsWith(replacedText(2)));
    ui.replFind->setCurrentText("$x");
    ui.replWith->setCurrentText("$1");
    ed->setText("a $x b\n");
    buttonNamed(ui.replTab, "Replace All")->click();
    EXPECT("literal Replace All keeps a dollar replacement literal", ed->text() == "a $1 b\n");

    // Emoji clusters are never split.
    ed->setText(u("🇮🇳🇮🇳 👨‍👩‍👧 a 😀 b 😀x\n"));
    dlg.showFind();
    EXPECT("🇳🇮 is not found inside 🇮🇳🇮🇳", countOf(u("🇳🇮")).startsWith(countText(0, u("🇳🇮"))));
    EXPECT("🇮🇳 is found twice", countOf(u("🇮🇳")).startsWith(countText(2, u("🇮🇳"))));
    EXPECT("👩 is not found inside a ZWJ family", countOf(u("👩")).startsWith(countText(0, u("👩"))));
    EXPECT("😀 found twice", countOf(u("😀")).startsWith(countText(2, u("😀"))));
    checkNamed(ui.findTab, "Match whole word only")->setChecked(true);
    // Scintilla's rule: an emoji is punctuation, so 😀 ends a run before
    // the letter x and both count as whole words (as in Notepad++).
    EXPECT("whole-word 😀 follows Scintilla's word ends",
           countOf(u("😀")).startsWith(countText(2, u("😀"))));
    ed->setText(u("a😀😀 😀\n"));
    EXPECT("whole-word 😀 is not found inside a run of emoji",
           countOf(u("😀")).startsWith(countText(1, u("😀"))));
    ed->setText(u("🇮🇳🇮🇳 👨‍👩‍👧 a 😀 b 😀x\n"));
    checkNamed(ui.findTab, "Match whole word only")->setChecked(false);
    dlg.showReplace();
    ui.replFind->setCurrentText(u("🇮"));
    ui.replWith->setCurrentText("X");
    buttonNamed(ui.replTab, "Replace All")->click();
    EXPECT("Replace All of 🇮 alone does not split flags",
           ed->text() == u("🇮🇳🇮🇳 👨‍👩‍👧 a 😀 b 😀x\n"));

    // Find in Files.
    writeFile(dir + "/nukta.txt", doc.toUtf8());
    dlg.showFindInFiles();
    ui.fifFind->setCurrentText(composed);
    ui.fifDir->setCurrentText(QDir::toNativeSeparators(dir));
    ui.fifFilter->setCurrentText("nukta.txt");
    findAllInFiles(ui.fifTab);
    EXPECT("Find in Files finds both spellings",
           dialogStatus(&dlg).startsWith(fifText(2, 1)));

    // Edit > Normalize Unicode (NFC), one undo step.
    ed->setText(u("cafe\u0301 q\u0307\u0323\n"));
    EXPECT("normalizeToNfc changes decomposed text", ed->normalizeToNfc());
    EXPECT("text is NFC", ed->text() == u("café q\u0323\u0307\n"));
    EXPECT("already-NFC text reports no change", !ed->normalizeToNfc());
    ed->undo();
    EXPECT("one undo restores the original", ed->text() == u("cafe\u0301 q\u0307\u0323\n"));

    // Pure-ASCII and plain Hindi text take the fast path: pin the cost.
    QString big;
    big.reserve(8 * 1024 * 1024);
    while (big.size() < 8 * 1024 * 1024) big += "the quick brown fox jumps over the lazy dog\n";
    QElapsedTimer t;
    t.start();
    const int n = TextSearch::findLiteral(big, "lazy", false, false).size();
    const qint64 asciiMs = t.elapsed();
    EXPECT(QString("8 MB ASCII literal search is fast (%1 ms)").arg(asciiMs).toUtf8().constData(),
           n > 0 && asciiMs < 3000);
    QString hindi;
    hindi.reserve(4 * 1024 * 1024);
    while (hindi.size() < 4 * 1024 * 1024) hindi += u("नमस्ते दुनिया फ़ाइल क्षत्रिय\n");
    t.restart();
    const int h = TextSearch::findLiteral(hindi, u("\u092B\u093Cाइल"), false, false).size();
    const qint64 hindiMs = t.elapsed();
    EXPECT(QString("4M-char Hindi canonical search is bounded (%1 ms)").arg(hindiMs)
               .toUtf8().constData(),
           h > 0 && hindiMs < 6000);
}

// ── C/D/E3: caret, Delete, Backspace, Ctrl+arrows, double-click ──────────────
static void key(Editor &ed, int k, Qt::KeyboardModifiers m = Qt::NoModifier) {
    QKeyEvent ev(QEvent::KeyPress, k, m);
    QApplication::sendEvent(&ed, &ev);
}

static void doubleClickAt(Editor &ed, long pos) {
    // A press soon after the previous double-click is a triple click
    // (line selection): let the interval pass first.
    QThread::msleep(QApplication::doubleClickInterval() + 50);
    const int x = int(ed.SendScintilla(QsciScintilla::SCI_POINTXFROMPOSITION, 0UL, pos)) + 2;
    const int y = int(ed.SendScintilla(QsciScintilla::SCI_POINTYFROMPOSITION, 0UL, pos)) +
                  int(ed.SendScintilla(QsciScintilla::SCI_TEXTHEIGHT, 0UL)) / 2;
    QWidget *vp = ed.viewport();
    const QPoint pt(x, y);
    for (QEvent::Type t : {QEvent::MouseButtonPress, QEvent::MouseButtonRelease,
                           QEvent::MouseButtonDblClick, QEvent::MouseButtonRelease}) {
        QMouseEvent me(t, pt, vp->mapToGlobal(pt), Qt::LeftButton,
                       t == QEvent::MouseButtonRelease ? Qt::NoButton : Qt::LeftButton,
                       Qt::NoModifier);
        QApplication::sendEvent(vp, &me);
    }
}

static void testGraphemeCaret() {
    std::printf("-- caret, Delete and Backspace over grapheme clusters\n");
    Editor ed;
    ed.resize(800, 300);
    ed.show();
    ed.setFocus();
    QApplication::processEvents();
    auto pos = [&]() { return long(ed.SendScintilla(QsciScintilla::SCI_GETCURRENTPOS)); };
    struct Case { const char *cluster; bool emoji; };
    const Case cases[] = {
        {"क्ष", false}, {"कि", false}, {"कृ", false}, {"फ\u093C", false}, {"स्त्री", false},
        {"😀", true}, {"🇮🇳", true}, {"👨‍👩‍👧", true}, {"👍🏽", true}, {"1️⃣", true},
        {"❤️", true}, {"🏳️‍🌈", true}, {"🏴󠁧󠁢󠁳󠁣󠁴󠁿", true},
    };
    for (const Case &c : cases) {
        const QString x = u(c.cluster);
        const long len = x.toUtf8().size();
        const QString doc = "a" + x + "b\n";
        auto label = [&](const char *what) {
            return QString("%1 %2").arg(what, x).toUtf8();
        };
        ed.setText(doc);
        ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, 1L);
        key(ed, Qt::Key_Right);
        EXPECT(label("Right steps over").constData(), pos() == 1 + len);
        key(ed, Qt::Key_Left);
        EXPECT(label("Left steps back over").constData(), pos() == 1);
        key(ed, Qt::Key_Right, Qt::ShiftModifier);
        EXPECT(label("Shift+Right selects whole").constData(), ed.selectedText() == x);
        key(ed, Qt::Key_Left, Qt::ShiftModifier);
        EXPECT(label("Shift+Left shrinks back").constData(), !ed.hasSelectedText() && pos() == 1);
        ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, 1 + len);
        key(ed, Qt::Key_Left, Qt::ShiftModifier);
        EXPECT(label("Shift+Left selects whole").constData(), ed.selectedText() == x);
        ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, 1L);
        key(ed, Qt::Key_Delete);
        EXPECT(label("Delete removes whole").constData(), ed.text() == "ab\n");
        ed.undo();
        EXPECT(label("one undo restores after Delete").constData(), ed.text() == doc);
        ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, 1 + len);
        key(ed, Qt::Key_Backspace);
        if (c.emoji) {
            EXPECT(label("Backspace removes whole emoji").constData(), ed.text() == "ab\n");
            ed.undo();
            EXPECT(label("one undo restores after Backspace").constData(), ed.text() == doc);
        } else {
            // Indic: one code point, so a vowel sign or half form can be retyped.
            QString want = x;
            want.chop(1);
            EXPECT(label("Backspace removes one code point of").constData(),
                   ed.text() == "a" + want + "b\n");
            ed.undo();
        }
        // Caret parked inside a cluster (e.g. by the mouse) still steps out.
        if (x.size() > 2 && !x.at(0).isHighSurrogate()) {
            ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, 1L + x.left(1).toUtf8().size());
            key(ed, Qt::Key_Right);
            EXPECT(label("Right from inside moves to the end of").constData(), pos() == 1 + len);
        }
    }
    // ASCII and precomposed Latin: Scintilla's own steps.
    ed.setText("abc é\n");
    ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, 0L);
    key(ed, Qt::Key_Right);
    EXPECT("ASCII Right steps one byte", pos() == 1);
    ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, 4L);
    key(ed, Qt::Key_Right);
    EXPECT("é Right steps one character", pos() == 6);
    key(ed, Qt::Key_Backspace);
    EXPECT("é Backspace removes it", ed.text() == "abc \n");
    // Right at a line end still crosses the line.
    ed.setText(u("क्ष\nx\n"));
    ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, 9L);
    key(ed, Qt::Key_Right);
    EXPECT("Right at line end goes to the next line", pos() == 10);

    std::printf("-- Ctrl+arrows and double-click with joiners and emoji\n");
#ifdef Q_OS_MACOS
    // QScintilla's macOS keys: Option+Left/Right step words (Cmd, Qt's Ctrl,
    // goes to the line's ends), and Option+Right stops at the END of a word.
    const Qt::KeyboardModifiers wordMod = Qt::AltModifier;
    const long gap = 0;
#else
    const Qt::KeyboardModifiers wordMod = Qt::ControlModifier;
    const long gap = 1;  // Ctrl+Right stops after the space, at the next word
#endif
    const QString word = u("क्\u200Cषणिक");  // क्‌षणिक with ZWNJ
    ed.setText(word + " next\n");
    const long wordLen = word.toUtf8().size();
    ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, 0L);
    key(ed, Qt::Key_Right, wordMod);
    EXPECT(QString("Ctrl+Right steps over the whole ZWNJ word (at %1, want %2)")
               .arg(pos()).arg(wordLen + gap).toUtf8().constData(),
           pos() == wordLen + gap);
    ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, wordLen);
    key(ed, Qt::Key_Left, wordMod);
    EXPECT(QString("Ctrl+Left steps back over the whole ZWNJ word (at %1)").arg(pos())
               .toUtf8().constData(),
           pos() == 0);
    ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, 0L);
    key(ed, Qt::Key_Right, wordMod | Qt::ShiftModifier);
    EXPECT("Ctrl+Shift+Right selects the whole ZWNJ word",
           ed.selectedText() == word + QString(" ").left(int(gap)));
    const QString zwjWord = u("क्\u200Dष");
    ed.setText(u("x ") + zwjWord + u(" y\n"));
    ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, 2L);
    key(ed, Qt::Key_Right, wordMod);
    EXPECT("Ctrl+Right steps over the whole ZWJ word", pos() == 2 + zwjWord.toUtf8().size() + gap);
    ed.setText("alpha beta\n");
    ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, 0L);
    key(ed, Qt::Key_Right, wordMod);
    EXPECT("ASCII Ctrl+Right unchanged", pos() == 5 + gap);

    ed.setText(word + " next\n");
    doubleClickAt(ed, u("क्\u200C").toUtf8().size() + 3);  // on ण
    EXPECT(QString("double-click selects the whole ZWNJ word (got %1)").arg(ed.selectedText())
               .toUtf8().constData(),
           ed.selectedText() == word);
    ed.setText("alpha beta\n");
    doubleClickAt(ed, 7);
    EXPECT("ASCII double-click unchanged", ed.selectedText() == "beta");
    for (const char *emo : {"🇮🇳", "👨‍👩‍👧", "❤️", "1️⃣", "🏳️‍🌈", "🏴󠁧󠁢󠁳󠁣󠁴󠁿", "👍🏽"}) {
        const QString e = u(emo);
        ed.setText("x " + e + e + " y\n");
        doubleClickAt(ed, 2);
        EXPECT(QString("double-click selects one whole %1 (got %2)").arg(e, ed.selectedText())
                   .toUtf8().constData(),
               ed.selectedText() == e);
    }
}

// ── F4 / E2: monospace widgets and colour emoji ──────────────────────────────
// Widgets outside the editor asked Qt for "monospace" (or the system fixed
// font), whose Devanagari fallback on Linux was FreeMono: no conjuncts. And
// no family had a colour-emoji fallback, so flags drew as two letters.
static void waitMs(int ms) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) QApplication::processEvents(QEventLoop::AllEvents, 20);
}

static void testWidgetFontFallbacks(const QString &dir) {
    std::printf("-- monospace widgets and colour emoji fallbacks\n");
    const QString hindi = u("हिन्दी कर्म क्षत्रिय");
    const QString emoji = u("🇮🇳👨‍👩‍👧👍🏽");
    const QString colorEmoji = notepatraInstalledColorEmojiFamily();
    const bool haveDeva = QFontDatabase().families().contains("Noto Sans Devanagari");
    const QString mono = notepatraMonoFamily();
    for (const QString &fam : {mono, QFontDatabase::systemFont(QFontDatabase::FixedFont).family(),
                               notepatraDefaultUiFamily(), notepatraResolvedCodeFamily()}) {
        if (!notepatraFamilyInstalled(fam)) continue;
        const QStringList subs = QFont::substitutes(fam);
        EXPECT(QString("%1 has Devanagari fallbacks").arg(fam).toUtf8().constData(),
               subs.contains("Noto Sans Devanagari", Qt::CaseInsensitive) &&
                   subs.contains("Nirmala UI", Qt::CaseInsensitive));
        if (!colorEmoji.isEmpty())
            EXPECT(QString("%1 has the colour emoji fallback").arg(fam).toUtf8().constData(),
                   subs.contains(colorEmoji, Qt::CaseInsensitive));
    }
    auto drawsWith = [&](const char *what, const QFont &f) {
        if (haveDeva) {
            const QStringList fams = glyphFamilies(f, hindi);
            EXPECT(QString("%1: Hindi drawn with Noto Sans Devanagari (%2)")
                       .arg(what, fams.join(",")).toUtf8().constData(),
                   fams.contains("Noto Sans Devanagari", Qt::CaseInsensitive) &&
                       !fams.contains("FreeMono", Qt::CaseInsensitive));
        }
        if (!colorEmoji.isEmpty()) {
            const QStringList fams = glyphFamilies(f, emoji);
            bool allColor = !fams.isEmpty();
            for (const QString &fam : fams)
                allColor = allColor && fam.compare(colorEmoji, Qt::CaseInsensitive) == 0;
            EXPECT(QString("%1: emoji drawn with %2 (%3)").arg(what, colorEmoji, fams.join(","))
                       .toUtf8().constData(),
                   allColor);
        }
    };
    drawsWith("code font", notepatraCodeFont());
    drawsWith("UI font", notepatraUiFont());
    drawsWith("widget mono font", notepatraMonoFont(10));

    // Review M6: generic and missing names get no fallbacks. Qt tries a
    // missing family's substitutes in its place, so "monospace" had become
    // Noto Sans Devanagari, a proportional font.
    for (const char *generic : {"monospace", "Monospace", "Sans Serif", "sans-serif",
                                "serif", "No Such Family 7731"}) {
        notepatraEnsureScriptFallbacks(generic);
        const QStringList subs = QFont::substitutes(generic);
        bool ours = false;
        for (const QString &f : notepatraDevanagariFamilies() + notepatraColorEmojiFamilies())
            ours = ours || subs.contains(f, Qt::CaseInsensitive);
        EXPECT(QString("%1 gets no Devanagari or emoji substitutes (%2)")
                   .arg(generic, subs.join(",")).toUtf8().constData(),
               !ours);
    }
    if (noRealFonts()) {
        std::printf("  [SKIP] no fonts in this platform plugin: fixed-pitch checks skipped\n");
    } else {
        const QFontInfo generic(QFont("monospace", 10));
        EXPECT(QString("\"monospace\" is still fixed pitch (%1)").arg(generic.family())
                   .toUtf8().constData(),
               generic.fixedPitch());
#ifdef Q_OS_MACOS
        // Qt reads CoreText here, not fontconfig (a Homebrew fc-match answers
        // for a library Qt does not use): "monospace" is the code family.
        EXPECT(QString("\"monospace\" resolves to the code family %1 (got %2)")
                   .arg(notepatraDefaultCodeFamily(), generic.family()).toUtf8().constData(),
               generic.family().compare(notepatraDefaultCodeFamily(), Qt::CaseInsensitive) == 0);
#else
        // The family fontconfig itself picks, where fc-match is installed.
        QProcess fc;
        fc.start("fc-match", {"-f", "%{family}", "monospace"});
        if (fc.waitForFinished(5000) && fc.exitCode() == 0) {
            const QString want =
                QString::fromUtf8(fc.readAllStandardOutput()).section(',', 0, 0).trimmed();
            EXPECT(QString("\"monospace\" resolves to fontconfig's %1 (got %2)")
                       .arg(want, generic.family()).toUtf8().constData(),
                   generic.family().compare(want, Qt::CaseInsensitive) == 0);
        }
#endif
        const QFontInfo widgetMono(notepatraMonoFont(10));
        EXPECT(QString("the widget mono font is fixed pitch (%1)").arg(widgetMono.family())
                   .toUtf8().constData(),
               widgetMono.fixedPitch());
        // The style sheet the Noter pop-out timer uses: real family first.
        QLabel timer("12:34");
        timer.setStyleSheet(QString("QLabel { font-family: '%1', monospace; }").arg(mono));
        timer.ensurePolished();
        EXPECT(QString("a '%1', monospace style sheet is fixed pitch (%2)")
                   .arg(mono, QFontInfo(timer.font()).family()).toUtf8().constData(),
               QFontInfo(timer.font()).fixedPitch());
        drawsWith("'mono', monospace style sheet", timer.font());
    }

    const QString shotDir = qEnvironmentVariable("NOTEPATRA_TEST_SHOT_DIR");
    const QString sample = hindi + "  " + emoji + u("  ❤️ 1️⃣ 🏳️‍🌈  code = 42;");

    // Markdown preview: the code block's font.
    Editor md;
    md.setLanguage("Markdown");
    md.setText(u("# शीर्षक 🇮🇳\n\nपाठ और `कोड 👍🏽`\n\n```\n") + sample + "\n```\n");
    PreviewPane pp;
    pp.resize(700, 300);
    pp.setSource(&md);
    pp.show();
    waitMs(800);
    QTextBrowser *browser = pp.findChild<QTextBrowser *>();
    QString codeFamily;
    if (browser) {
        for (QTextBlock b = browser->document()->begin(); b.isValid(); b = b.next())
            if (b.text().contains(u("कर्म")))
                for (auto it = b.begin(); !it.atEnd(); ++it)
                    if (it.fragment().text().contains(u("कर्म"))) {
                        const QTextCharFormat cf = it.fragment().charFormat();
                        codeFamily = cf.fontFamilies().toStringList().value(0, cf.fontFamily());
                        drawsWith("Markdown preview code", cf.font());
                    }
    }
    EXPECT(QString("Markdown preview code uses %1 (got %2)").arg(mono, codeFamily)
               .toUtf8().constData(),
           codeFamily == mono);

    // (Tahni shows text diffs in Compare, checked above.)

    // Terminal output.
    TerminalWidget term;
    QTextEdit *out = term.findChild<QTextEdit *>();
    EXPECT("terminal output found", out != nullptr);
    if (out) drawsWith("terminal", out->font());

    if (!shotDir.isEmpty()) {
        pp.grab().save(shotDir + "/preview_markdown.png");
        if (out) {
            out->setPlainText(u("$ echo ") + sample + "\n" + sample + "\n");
            term.resize(700, 160);
            term.show();
            waitMs(200);
            term.grab().save(shotDir + "/terminal.png");
        }
        for (const char *theme : {"Light", "Dark", "Monokai"}) {
            Editor ed;
            ed.resize(700, 110);
            ed.applyTheme(theme);
            ed.setText(sample + u("\nपंक्ति: ४ 4   स्तंभ: २२ 22  👨‍👩‍👧 👍🏽 ✌🏽 ©️ ⛹️‍♀️\n"));
            ed.show();
            waitMs(200);
            ed.grab().save(QString("%1/editor_emoji_%2.png").arg(shotDir, theme));
        }
        std::printf("  saved preview, terminal and editor shots in %s\n",
                    shotDir.toUtf8().constData());
    }
    Q_UNUSED(dir);
}

// ── E7: input-method queries use UTF-16 positions into the line ─────────────
static void testInputMethodQuery() {
    std::printf("-- inputMethodQuery: UTF-16 positions, no stray NUL\n");
    Editor ed;
    ed.show();
    ed.setText(u("first\n😀😀ab cd\nlast"));
    const long lineStart = 6;
    ed.SendScintilla(QsciScintilla::SCI_SETSEL, lineStart, lineStart + u("😀😀ab").toUtf8().size());
    QWidget &w = ed;
    const QString surround = w.inputMethodQuery(Qt::ImSurroundingText).toString();
    EXPECT(QString("surrounding text is the caret's line (got %1 units)").arg(surround.size())
               .toUtf8().constData(),
           surround == u("😀😀ab cd"));
    EXPECT("no stray U+0000", !surround.contains(QChar(0)));
    EXPECT(QString("cursor position is UTF-16 (got %1)")
               .arg(w.inputMethodQuery(Qt::ImCursorPosition).toInt()).toUtf8().constData(),
           w.inputMethodQuery(Qt::ImCursorPosition).toInt() == 6);
    EXPECT("anchor position is UTF-16", w.inputMethodQuery(Qt::ImAnchorPosition).toInt() == 0);
    EXPECT("current selection has no NUL",
           w.inputMethodQuery(Qt::ImCurrentSelection).toString() == u("😀😀ab"));
    EXPECT("text before cursor", w.inputMethodQuery(Qt::ImTextBeforeCursor).toString() == u("😀😀ab"));
    EXPECT("text after cursor", w.inputMethodQuery(Qt::ImTextAfterCursor).toString() == u(" cd"));
    // An IME replacing the two characters before the caret (relative to the
    // cursor position it read) now replaces "ab", not part of an emoji.
    ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, lineStart + u("😀😀ab").toUtf8().size());
    QInputMethodEvent ime;
    ime.setCommitString(u("xy"), -2, 2);
    QApplication::sendEvent(&ed, &ime);
    EXPECT(QString("IME replacement of 2 chars before the caret (got %1)").arg(ed.text(1))
               .toUtf8().constData(),
           ed.text(1) == u("😀😀xy cd\n"));
    ed.undo();
    EXPECT("one undo restores the IME replacement", ed.text(1) == u("😀😀ab cd\n"));
    // Deleting the emoji before "ab" (2 UTF-16 units, 4 bytes).
    ed.SendScintilla(QsciScintilla::SCI_GOTOPOS, lineStart + 8L);
    QInputMethodEvent del;
    del.setCommitString(QString(), -2, 2);
    QApplication::sendEvent(&ed, &del);
    EXPECT(QString("IME deletion of one emoji before the caret (got %1)").arg(ed.text(1))
               .toUtf8().constData(),
           ed.text(1) == u("😀ab cd\n"));
}

// ── E8: BOM-less UTF-16 round-trips; a leading U+FEFF survives a save ────────
static void testUtf16NoBomRoundTrip(const QString &dir) {
    std::printf("-- BOM-less UTF-16 and a leading U+FEFF\n");
    const QString text = u("A😀B🇮🇳C❤️D👍🏽E नमस्ते दुनिया\nline two\n");
    for (int be = 0; be < 2; ++be) {
        QByteArray raw;
        for (const QChar c : text) {
            const ushort v = c.unicode();
            if (be) { raw.append(char(v >> 8)); raw.append(char(v & 0xFF)); }
            else { raw.append(char(v & 0xFF)); raw.append(char(v >> 8)); }
        }
        const QString path = dir + (be ? "/nobom_be.txt" : "/nobom_le.txt");
        writeFile(path, raw);
        Editor ed;
        EXPECT(be ? "BOM-less UTF-16 BE opens" : "BOM-less UTF-16 LE opens", ed.loadFile(path));
        const QString want = be ? "UTF-16 BE" : "UTF-16 LE";
        EXPECT(QString("labelled %1 (got %2)").arg(want, ed.encoding()).toUtf8().constData(),
               ed.encoding() == want);
        EXPECT("text decoded", ed.text() == text);
        EXPECT("saves", ed.saveFile(path));
        EXPECT(QString("%1 file is byte-identical after save (no BOM added)").arg(want)
                   .toUtf8().constData(),
               readAll(path) == raw);
    }
    const QString path = dir + "/zwnbsp.txt";
    writeFile(path, "seed\n");
    Editor ed;
    ed.loadFile(path);
    ed.SendScintilla(QsciScintilla::SCI_SETTEXT, uintptr_t(0), "\xEF\xBB\xBF" "abc\n");
    EXPECT("UTF-8 document starting with U+FEFF saves", ed.saveFile(path));
    EXPECT("the leading U+FEFF is kept", readAll(path) == QByteArray("\xEF\xBB\xBF" "abc\n"));
}

// ── Review H1: stray NUL bytes in 8-bit/UTF-8 text never open as UTF-16 ──────
static void testStrayNulRoundTrip(const QString &dir) {
    std::printf("-- text with stray NUL bytes saves byte-identical\n");
    QByteArray csv = "id,name,amount\n";
    for (int i = 0; i < 60; ++i) {
        csv += QByteArray::number(i) + ",Asha Kumar," + QByteArray::number(i * 17) + "\n";
        if (i == 30) csv += '\0';
    }
    QByteArray hindi;
    for (int i = 0; i < 10; ++i)
        hindi += u("नमस्ते दुनिया").toUtf8() + '\0' + u(" हिन्दी पाठ\n").toUtf8();
    const struct { const char *name; QByteArray bytes; const char *enc; } cases[] = {
        {"ASCII + one NUL",
         QByteArray("hello world this is plain text\0 more text here\nsecond line, ok\n", 63),
         "UTF-8"},
        {"odd-length file with NULs",
         QByteArray("ab\0cd\nline two\0 x\nline three\0 and more text!\n", 45), "UTF-8"},
        {"CSV with one NUL", csv, "UTF-8"},
        {"UTF-8 Hindi with NULs", hindi, "UTF-8"},
        {"cp1252 with NULs", QByteArray("caf\xe9" " cr\xe8" "me\0 br\xfb" "l\xe9" "es\n", 20).repeated(20),
         "windows-1252"},
    };
    for (const auto &c : cases) {
        const QString path = dir + "/straynul.txt";
        writeFile(path, c.bytes);
        Editor ed;
        ed.loadFile(path);
        EXPECT(QString("%1: opens as %2 (got %3)").arg(c.name, c.enc, ed.encoding())
                   .toUtf8().constData(),
               ed.encoding() == QLatin1String(c.enc));
        ed.saveFile(path);
        EXPECT(QString("%1: unedited save is byte-identical (%2 -> %3 bytes)")
                   .arg(c.name).arg(c.bytes.size()).arg(readAll(path).size())
                   .toUtf8().constData(),
               readAll(path) == c.bytes);
    }
}

// ── Review M4: search cost stays at the old engines' cost ────────────────────
// Each timing is compared with a baseline measured in the same run: Count
// and Replace All against the Rust whole-document calls the dialog used
// before, Find Next against QScintilla's own findFirst. A 45 MB file once
// took 176 ms (whole word) and 592 ms (one é in the file) per Find Next,
// against 13-16 ms for QScintilla.
// Load-proof: the two are run in turns, the order swapped every round, and
// the best (least disturbed) run of each is compared. A busy machine slows
// both about alike; the regressions this guards against cost 3-40 times the
// baseline (measured by reintroducing them), far past the 1.6 allowed.
static constexpr double kSearchRatio = 1.6;
static constexpr int kSearchRounds = 7;
static void testSearchPerf(MainWindow &mw, Editor *ed) {
    std::printf("-- search cost against the old engines\n");
    QByteArray doc;
    doc.reserve(16 * 1024 * 1024);
    for (int i = 0; i < 200000; ++i) {
        doc += "line " + QByteArray::number(i) + " the quick brown fox jumps over needle" +
               QByteArray::number(i % 10) + " dog\n";
        if (i == 100000) doc += u("café — and one é in the middle\n").toUtf8();
    }
    doc += "zebra 42 at the end\n";
    const QString text = QString::fromUtf8(doc);
    FindReplaceDialog dlg(&mw);
    dlg.showFind();
    QApplication::processEvents();
    FindUi ui = findUi(dlg);
    QPushButton *count = buttonNamed(ui.findTab, "Count");
    QPushButton *next = buttonNamed(ui.findTab, "Find Next");
    QElapsedTimer t;
    auto best = [&](const std::function<void()> &prep, const std::function<void()> &fn) {
        qint64 b = std::numeric_limits<qint64>::max();
        for (int i = 0; i < 5; ++i) {
            prep();
            t.start();
            fn();
            b = std::min(b, t.nsecsElapsed());
        }
        return double(b) / 1e6;
    };
    // Best of `rounds` runs of `base` and of `ours`, in turns (order swapped
    // each round), `prep` before every run. Returns {base ms, ours ms}.
    auto bestOfBoth = [&](const std::function<void()> &prep, const std::function<void()> &baseFn,
                          const std::function<void()> &oursFn) {
        qint64 b = std::numeric_limits<qint64>::max(), o = b;
        for (int i = 0; i < kSearchRounds; ++i) {
            for (int k = 0; k < 2; ++k) {
                const bool isBase = (k == 0) == (i % 2 == 0);
                prep();
                t.start();
                (isBase ? baseFn : oursFn)();
                qint64 &slot = isBase ? b : o;
                slot = std::min(slot, t.nsecsElapsed());
            }
        }
        return std::make_pair(double(b) / 1e6, double(o) / 1e6);
    };
    auto check = [&](const char *what, double ours, double base) {
        const bool ok = ours <= base * kSearchRatio;
        EXPECT(QString("%1: %2 ms vs %3 ms before (ratio %4)")
                   .arg(what).arg(ours, 0, 'f', 1).arg(base, 0, 'f', 1)
                   .arg(ours / base, 0, 'f', 2).toUtf8().constData(),
               ok);
    };
    ed->setText(text);
    auto mode = [&](bool regex, bool ww, const QString &needle) {
        radioNamed(ui.findTab, regex ? "Regular expression" : "Normal")->setChecked(true);
        checkNamed(ui.findTab, "Match whole word only")->setChecked(ww);
        ui.findInput->setCurrentText(needle);
    };
    const auto none = [] {};
    // Count, against countMatches over the whole text (whole word was a \b regex).
    struct CountCase { const char *name; bool regex, ww; QString needle, basePattern; bool baseRegex; };
    const CountCase counts[] = {
        {"Count, plain", false, false, "needle5", "needle5", false},
        {"Count, whole word", false, true, "needle5", "\\bneedle5\\b", true},
        {"Count, regex", true, false, "needle5\\d*", "needle5\\d*", true},
    };
    for (const CountCase &c : counts) {
        mode(c.regex, c.ww, c.needle);
        // The dialog's own cost (status line layout) is the same before and
        // after: measured as a Count on a one-line document.
        ed->setText("needle5 dog\n");
        const double dialogCost = best(none, [&] { count->click(); });
        ed->setText(text);
        const auto [engine, ours] = bestOfBoth(
            none, [&] { RustCore::countMatches(ed->text(), c.basePattern, c.baseRegex, false); },
            [&] { count->click(); });
        const double base = dialogCost + engine;
        EXPECT(QString("%1 counts 20000 (%2)").arg(c.name, dialogStatus(&dlg)).toUtf8().constData(),
               dialogStatus(&dlg).startsWith(countText(20000, ui.findInput->currentText())));
        check(c.name, ours, base);
    }
    // Find Next to the last line, against QScintilla's findFirst from the top.
    struct NextCase { const char *name; bool regex, ww; QString needle; };
    const NextCase nexts[] = {
        {"Find Next, whole word", false, true, "zebra"},
        {"Find Next, regex", true, false, "zebra \\d+"},
        {"Find Next, non-ASCII", false, false, u("zébra")},
    };
    const long last = long(doc.lastIndexOf("zebra"));
    for (const NextCase &c : nexts) {
        mode(c.regex, c.ww, c.needle);
        const auto toTop = [&] { ed->SendScintilla(QsciScintilla::SCI_GOTOPOS, 0L); };
        const QString baseNeedle = c.needle.contains(QChar(0xE9)) ? QString("zebrx") : c.needle;
        ed->setText("x\n");
        const double dialogCost = best(none, [&] { next->click(); });
        ed->setText(text);
        const auto [engine, ours] = bestOfBoth(
            toTop, [&] { ed->findFirst(baseNeedle, c.regex, false, c.ww, false, true); },
            [&] { next->click(); });
        const double base = dialogCost + engine;
        if (!c.needle.contains(QChar(0xE9)))
            EXPECT(QString("%1 selects the last line").arg(c.name).toUtf8().constData(),
                   ed->SendScintilla(QsciScintilla::SCI_GETSELECTIONSTART) == last);
        check(c.name, ours, base);
    }
    // Replace All, against countMatches + replaceAll + replaceSelectedText.
    dlg.showReplace();
    QApplication::processEvents();
    radioNamed(ui.replTab, "Normal")->setChecked(true);
    checkNamed(ui.replTab, "Match whole word only")->setChecked(false);
    ui.replFind->setCurrentText("needle5");
    ui.replWith->setCurrentText("NEEDLE");
    const auto reset = [&] { ed->setText(text); };
    QPushButton *replaceAll = buttonNamed(ui.replTab, "Replace All");
    const auto [base, ours] = bestOfBoth(
        reset,
        [&] {
            RustCore::countMatches(ed->text(), "needle5", false, false);
            const QString r = RustCore::replaceAll(ed->text(), "needle5", "NEEDLE", false, false);
            ed->selectAll();
            ed->replaceSelectedText(r);
        },
        [&] { replaceAll->click(); });
    EXPECT("Replace All replaced every match", !ed->text().contains("needle5"));
    check("Replace All", ours, base);
    ed->setText(QString());
}

// ── Review B10a: whole word = Scintilla's rule, as Find Next always was ──────
// For ASCII text every whole-word Find Next and Count must be what
// QScintilla's own findFirst(wholeWord) finds, with the editor's word
// characters (a lexer may add '#', '$', '-').
static void testWholeWordMatchesScintilla(MainWindow &mw, Editor *ed) {
    std::printf("-- whole word matches QScintilla's\n");
    FindReplaceDialog dlg(&mw);
    dlg.showFind();
    QApplication::processEvents();
    FindUi ui = findUi(dlg);
    radioNamed(ui.findTab, "Normal")->setChecked(true);
    checkNamed(ui.findTab, "Match whole word only")->setChecked(true);
    checkNamed(ui.findTab, "Match case")->setChecked(true);
    QPushButton *next = buttonNamed(ui.findTab, "Find Next");
    QPushButton *count = buttonNamed(ui.findTab, "Count");
    const char *docs[] = {
        "x;y x; x;", "foo_bar foo-bar foo", "-x a-x -x", "a.b a.b.c (a.b) a.bc .a.b",
        "#include <x> #include a#include", "$var $var2 a$var ($var)", "foo  foo\tfoo\nfoo\r\nfoo",
        "foo(foo)foo foo--foo ..foo.. foo;foo;;foo", "a+b a+b+c +b ++b b+", "foo123 123foo 123 1234",
        "x", "x;;x;", "if(a==b) a==b ==b a===b", "end.", "  spaced  out  ",
    };
    const char *needles[] = {"x;", "foo", "-x", "a.b", ".", "#include", "$var", ";", "+b",
                             "a+b", "123", "o", "foo;", "==", "a==b", "x", "end.", "out", "b+"};
    const QByteArray wordSets[] = {
        QByteArray(),
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_#",
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_$@%&",
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-",
    };
    int compared = 0, mismatches = 0;
    for (const QByteArray &wc : wordSets) {
        if (wc.isEmpty())
            ed->SendScintilla(QsciScintilla::SCI_SETCHARSDEFAULT);
        else
            ed->SendScintilla(QsciScintilla::SCI_SETWORDCHARS, uintptr_t(0), wc.constData());
        for (const char *doc : docs) {
            for (const char *needle : needles) {
                ed->setText(QString::fromUtf8(doc));
                QStringList want, got;
                ed->SendScintilla(QsciScintilla::SCI_GOTOPOS, 0L);
                while (ed->findFirst(needle, false, true, true, false, true)) {
                    const QString sel = QString("%1-%2")
                        .arg(ed->SendScintilla(QsciScintilla::SCI_GETSELECTIONSTART))
                        .arg(ed->SendScintilla(QsciScintilla::SCI_GETSELECTIONEND));
                    if (want.contains(sel)) break;
                    want << sel;
                }
                ui.findInput->setCurrentText(needle);
                ed->SendScintilla(QsciScintilla::SCI_GOTOPOS, 0L);
                for (int i = 0; i < 20; ++i) {
                    next->click();
                    if (reachedEnd(dialogStatus(&dlg), needle)) break;
                    got << QString("%1-%2")
                        .arg(ed->SendScintilla(QsciScintilla::SCI_GETSELECTIONSTART))
                        .arg(ed->SendScintilla(QsciScintilla::SCI_GETSELECTIONEND));
                }
                count->click();
                const bool countOk =
                    dialogStatus(&dlg).startsWith(countText(int(want.size()), needle));
                ++compared;
                if (want != got || !countOk) {
                    ++mismatches;
                    if (mismatches <= 12)
                        std::printf("    wc=%s doc=\"%s\" needle=\"%s\": scintilla [%s] ours [%s] %s\n",
                                    wc.isEmpty() ? "default" : wc.right(4).constData(), doc, needle,
                                    want.join(' ').toUtf8().constData(),
                                    got.join(' ').toUtf8().constData(),
                                    dialogStatus(&dlg).toUtf8().constData());
                }
            }
        }
    }
    ed->SendScintilla(QsciScintilla::SCI_SETCHARSDEFAULT);
    checkNamed(ui.findTab, "Match whole word only")->setChecked(false);
    checkNamed(ui.findTab, "Match case")->setChecked(false);
    EXPECT(QString("whole-word Find Next and Count equal QScintilla's in %1 of %2 cases")
               .arg(compared - mismatches).arg(compared).toUtf8().constData(),
           mismatches == 0 && compared > 200);
}

// With the "System" theme, every Find/Replace status line asks npPalette(),
// which used to probe the OS each time: a gsettings process (~40 ms) per
// Find Next on Linux, `defaults` (up to 800 ms) on macOS. The preference is
// now probed once and again only on events that can follow an OS switch.
static int g_themeProbes = 0;
static QString g_fakeSystemTheme = "Light";
static QString fakeThemeProbe() {
    ++g_themeProbes;
    return g_fakeSystemTheme;
}

static void testSystemThemeNotProbedPerClick(MainWindow &mw, Editor *ed) {
    std::printf("-- System theme: no OS probe per Find Next\n");
    SystemThemeCache &cache = systemThemeCache();
    QString (*const realProbe)() = cache.probe;
    cache.probe = fakeThemeProbe;
    const QString savedTheme = Config::instance().theme;
    Config::instance().theme = "System";
    refreshSystemTheme();
    EXPECT("choosing System probes the OS once", g_themeProbes == 1);

    ed->setText("needle a needle b needle c\n");
    FindReplaceDialog dlg(&mw);
    dlg.showFind();
    QApplication::processEvents();
    FindUi ui = findUi(dlg);
    radioNamed(ui.findTab, "Normal")->setChecked(true);
    ui.findInput->setCurrentText("needle");
    QPushButton *next = buttonNamed(ui.findTab, "Find Next");
    const int before = g_themeProbes;
    QElapsedTimer t;
    t.start();
    for (int i = 0; i < 100; ++i) next->click();
    const double ms = double(t.nsecsElapsed()) / 1e6 / 100;
    EXPECT(QString("100 Find Next clicks probe the OS %1 times (want 0; %2 ms a click)")
               .arg(g_themeProbes - before).arg(ms, 0, 'f', 2).toUtf8().constData(),
           g_themeProbes == before &&
               dialogStatus(&dlg) == FR("Found: \"%1\"").arg(ui.findInput->currentText()));

    // An OS switch Qt reports is still followed: probed again, re-applied.
    g_fakeSystemTheme = "Dark";
    QEvent themeChange(QEvent::ThemeChange);
    QApplication::sendEvent(&mw, &themeChange);
    QApplication::processEvents();
    // The editor's default style background (a BGR COLORREF), dark or not.
    auto paperIsDark = [&] {
        const long bgr = ed->SendScintilla(QsciScintilla::SCI_STYLEGETBACK, 32UL);
        const int r = bgr & 0xFF, g = (bgr >> 8) & 0xFF, b = (bgr >> 16) & 0xFF;
        return 0.299 * r + 0.587 * g + 0.114 * b < 128;
    };
    EXPECT(QString("a theme change event probes again (%1) and follows the switch to Dark "
                   "(dark %2, editor dark %3)")
               .arg(g_themeProbes - before).arg(npIsDarkTheme()).arg(paperIsDark())
               .toUtf8().constData(),
           g_themeProbes == before + 1 && npIsDarkTheme() && paperIsDark());
    g_fakeSystemTheme = "Light";
    QApplication::sendEvent(&mw, &themeChange);
    QApplication::processEvents();
    EXPECT("and back to Light", !npIsDarkTheme() && !paperIsDark());

    Config::instance().theme = savedTheme;
    cache.probe = realProbe;
    ed->setText(QString());
}

// Window activation re-probes the OS preference, and the probe starts
// gsettings (up to 2 x 500 ms) or `defaults` (up to 800 ms): run on the GUI
// thread, every click into the window froze it that long. It now runs on a
// worker, and the answer is applied when it arrives, if it changed.
static std::atomic<int> g_slowProbes{0};
static std::atomic<bool> g_slowProbeDark{true};  // the worker's answer
static QString slowFakeThemeProbe() {
    ++g_slowProbes;
    QThread::msleep(500);
    return g_slowProbeDark ? "Dark" : "Light";
}

static void testSystemThemeProbeOffGuiThread(MainWindow &mw, Editor *ed) {
    std::printf("-- System theme: activation never blocks on the OS probe\n");
    SystemThemeCache &cache = systemThemeCache();
    QString (*const realProbe)() = cache.probe;
    const QString savedTheme = Config::instance().theme;
    Config::instance().theme = "System";
    auto paperIsDark = [&] {
        const long bgr = ed->SendScintilla(QsciScintilla::SCI_STYLEGETBACK, 32UL);
        const int r = bgr & 0xFF, g = (bgr >> 8) & 0xFF, b = (bgr >> 16) & 0xFF;
        return 0.299 * r + 0.587 * g + 0.114 * b < 128;
    };
    auto pump = [](int ms, const std::function<bool()> &done) {
        QElapsedTimer t;
        t.start();
        while (t.elapsed() < ms && !(done && done())) {
            QApplication::processEvents(QEventLoop::AllEvents, 20);
            QThread::msleep(5);
        }
    };
    // Active, Light, and the 3 s activation throttle run out.
    cache.probe = fakeThemeProbe;
    g_fakeSystemTheme = "Light";
    mw.show();
    mw.activateWindow();
    QApplication::setActiveWindow(&mw);
    QEvent themeChange(QEvent::ThemeChange);
    QApplication::sendEvent(&mw, &themeChange);
    pump(3200, nullptr);
    EXPECT("the window is active (else activation is not tested)",
           mw.isActiveWindow() && !paperIsDark());

    cache.probe = slowFakeThemeProbe;
    g_slowProbeDark = true;
    const int before = g_slowProbes;
    QEvent activation(QEvent::ActivationChange);
    QElapsedTimer t;
    t.start();
    QApplication::sendEvent(&mw, &activation);
    const double ms = double(t.nsecsElapsed()) / 1e6;
    // Typically 0.1 ms; a probe run here costs its 500 ms (once 621 ms). The
    // bound leaves room for a busy machine delaying this thread.
    EXPECT(QString("activation returns in %1 ms with a 500 ms probe (want < 100)")
               .arg(ms, 0, 'f', 1).toUtf8().constData(),
           ms < 100 && !paperIsDark());
    pump(3000, [&] { return paperIsDark(); });
    EXPECT(QString("the probe ran once on a worker (%1) and its Dark was applied (dark %2, "
                   "editor dark %3)")
               .arg(g_slowProbes - before).arg(npIsDarkTheme()).arg(paperIsDark())
               .toUtf8().constData(),
           g_slowProbes == before + 1 && npIsDarkTheme() && paperIsDark());

    // A worker started before a ThemeChange finishes after it: its answer
    // is older than the one the ThemeChange applied, and is dropped.
    pump(3200, nullptr);  // the activation throttle again
    g_slowProbeDark = false;  // the worker will say Light, after 500 ms
    QApplication::sendEvent(&mw, &activation);
    cache.probe = fakeThemeProbe;
    g_fakeSystemTheme = "Dark";  // the OS, asked now, says Dark
    QApplication::sendEvent(&mw, &themeChange);
    const int slowBefore = g_slowProbes;
    pump(1500, nullptr);
    EXPECT(QString("a worker answer older than a ThemeChange is dropped (cache %1, editor "
                   "dark %2, worker ran %3)")
               .arg(systemThemeCache().value).arg(paperIsDark()).arg(g_slowProbes - before)
               .toUtf8().constData(),
           systemThemeCache().value == "Dark" && npIsDarkTheme() && paperIsDark()
               && g_slowProbes == before + 2 && slowBefore >= before + 1);

    cache.probe = fakeThemeProbe;
    g_fakeSystemTheme = "Light";
    QApplication::sendEvent(&mw, &themeChange);
    QApplication::processEvents();
    Config::instance().theme = savedTheme;
    cache.probe = realProbe;
}

// ── Review B10b: regex replacement takes \1 as well as $1 ───────────────────
static void testRegexReplacementSyntax(MainWindow &mw, Editor *ed) {
    std::printf("-- regex replacement: \\1 and $1\n");
    FindReplaceDialog dlg(&mw);
    dlg.showReplace();
    QApplication::processEvents();
    FindUi ui = findUi(dlg);
    radioNamed(ui.replTab, "Regex")->setChecked(true);
    checkNamed(ui.replTab, "Match whole word only")->setChecked(false);
    struct Case { const char *find, *repl, *doc, *want; };
    const Case cases[] = {
        {"(\\w+) (\\w+)", "\\2 \\1", "foo bar\nbaz qux\n", "bar foo\nqux baz\n"},
        {"(\\w+) (\\w+)", "$2 $1", "foo bar\n", "bar foo\n"},
        {"(\\w+) (\\w+)", "${2}-${1}", "foo bar\n", "bar-foo\n"},
        {"(\\w+) (\\w+)", "$1a", "foo bar\n", "fooa\n"},
        {"(\\w+) (\\w+)", "[\\0]", "foo bar\n", "[foo bar]\n"},
        {"(?<first>\\w+) (\\w+)", "${first}!", "foo bar\n", "foo!\n"},
        {"(\\w+)", "\\\\\\1", "ab\n", "\\ab\n"},
        {"(\\w+)", "$$\\1 \\$", "ab\n", "$ab $\n"},
        {"(\\w+) (\\w+)", "\\1\\n\\2\\t!", "foo bar\n", "foo\nbar\t!\n"},
        {"(\\d+)", "\\1\\1", "a1 b22\n", "a11 b2222\n"},
        {"(\\w+)", "\\q", "ab\n", "\\q\n"},
    };
    for (const Case &c : cases) {
        ed->setText(c.doc);
        ui.replFind->setCurrentText(c.find);
        ui.replWith->setCurrentText(c.repl);
        buttonNamed(ui.replTab, "Replace All")->click();
        EXPECT(QString("Replace All %1 -> %2 gives %3 (got %4)")
                   .arg(c.find, c.repl, QString(c.want).replace('\n', "\\n"),
                        ed->text().replace('\n', "\\n")).toUtf8().constData(),
               ed->text() == QString::fromUtf8(c.want));
    }
    // A single Replace expands the same way.
    ed->setText("foo bar\nbaz qux\n");
    ed->SendScintilla(QsciScintilla::SCI_GOTOPOS, 0L);
    ui.replFind->setCurrentText("(\\w+) (\\w+)");
    ui.replWith->setCurrentText("\\2 \\1");
    QPushButton *repl = buttonNamed(ui.replTab, "Replace");
    for (int i = 0; i < 3; ++i) repl->click();  // select, replace, replace
    EXPECT(QString("single Replace with \\2 \\1 (got %1)").arg(ed->text().replace('\n', "\\n"))
               .toUtf8().constData(),
           ed->text() == "bar foo\nqux baz\n");
    radioNamed(ui.replTab, "Normal")->setChecked(true);
}

// ── Review L8: no two Edit menu entries share an Alt letter ─────────────────
// "Normalize Unicode (NF&C)" took C from &Copy, so Alt+E, C did one of them
// at random; Line Opera&tions shared T with Cu&t, and four submenus had
// pairs of their own.
static QChar mnemonicOf(const QString &text) {
    for (int i = 0; i + 1 < text.size(); ++i) {
        if (text.at(i) != QLatin1Char('&')) continue;
        if (text.at(i + 1) == QLatin1Char('&')) { ++i; continue; }
        return text.at(i + 1).toLower();
    }
    return QChar();
}

static int menuClashes(QMenu *menu, const QString &path) {
    int clashes = 0;
    QHash<QChar, QString> used;
    for (QAction *a : menu->actions()) {
        if (a->isSeparator() || !a->isVisible()) continue;
        const QChar m = mnemonicOf(a->text());
        if (!m.isNull()) {
            if (used.contains(m)) {
                std::printf("    %s: '%s' and '%s' share Alt+%s\n", path.toUtf8().constData(),
                            used.value(m).toUtf8().constData(), a->text().toUtf8().constData(),
                            QString(m).toUtf8().constData());
                ++clashes;
            } else {
                used.insert(m, a->text());
            }
        }
        if (a->menu()) clashes += menuClashes(a->menu(), path + " > " + a->text().remove('&'));
    }
    return clashes;
}

static void testEditMenuMnemonics(MainWindow &mw) {
    std::printf("-- Edit menu: one entry per Alt letter\n");
    QMenu *edit = nullptr;
    for (QAction *a : mw.menuBar()->actions())
        if (a->text() == QCoreApplication::translate("MainWindow", "&Edit")) edit = a->menu();
    EXPECT("the Edit menu exists", edit != nullptr);
    if (!edit) return;
    QAction *normalize = nullptr;
    for (QAction *a : edit->actions())
        if (a->text() == QCoreApplication::translate("MainWindow", "Normali&ze Unicode (NFC)"))
            normalize = a;
    EXPECT("Normalize Unicode (NFC) is in the Edit menu", normalize != nullptr);
    EXPECT("Normalize Unicode has an Alt letter",
           normalize && !mnemonicOf(normalize->text()).isNull());
    EXPECT("no two entries in the Edit menu or its submenus share an Alt letter",
           menuClashes(edit, "Edit") == 0);
}

// ── Review L9: every save path reports an encoding refusal ──────────────────
// Close, Save All, Rename and MCP saves called saveFile() without the UTF-8
// offer, so a refusal showed "Could not write to" (or nothing at all).
static void testSaveRefusalReporting(const QString &dir) {
    std::printf("-- refused saves: one report for every path\n");
    const QString path = dir + "/ansi-refusal.txt";
    writeFile(path, "caf\xe9\n");
    Editor ed;
    ed.loadFile(path);
    EXPECT(QString("opens as windows-1252 (%1)").arg(ed.encoding()).toUtf8().constData(),
           ed.encoding() == "windows-1252");
    ed.append(u("नमस्ते\n"));
    const bool saved = ed.saveFile();
    const QString why = ed.lastSaveError();
    EXPECT("a document windows-1252 cannot hold is refused", !saved);
    EXPECT("the refusal counts as an encoding refusal", SaveReport::isEncodingRefusal(why));
    EXPECT(QString("it names the encoding (%1)").arg(why).toUtf8().constData(),
           why.startsWith("windows-1252 cannot store"));
    const QString wire = SaveReport::wireError(path, why);
    EXPECT(QString("MCP error names the file and the encoding (%1)").arg(wire).toUtf8().constData(),
           wire == QString("could not save %1: %2").arg(QDir::toNativeSeparators(path), why));
    EXPECT("a write failure is not an encoding refusal", !SaveReport::isEncodingRefusal(QString()));
    // Re-review F3: what follows a save, decided without a dialog.
    using SaveReport::Next;
    EXPECT("saved: done", SaveReport::afterSave(true, QString()) == Next::Done);
    EXPECT("refused for the encoding: offer UTF-8",
           SaveReport::afterSave(false, why) == Next::OfferUtf8);
    EXPECT("write failure: report it", SaveReport::afterSave(false, QString()) ==
                                           Next::ReportWriteError);
    EXPECT("UTF-8 accepted and written: done", SaveReport::afterUtf8Offer(true, true) == Next::Done);
    EXPECT("UTF-8 declined: nothing more to say",
           SaveReport::afterUtf8Offer(false, false) == Next::Done);
    EXPECT("UTF-8 accepted but the write failed: report it",
           SaveReport::afterUtf8Offer(true, false) == Next::ReportWriteError);
    EXPECT("write failure text names the path and the consequence",
           SaveReport::writeFailedText(path, "Close cancelled.") ==
               QCoreApplication::translate("MainWindow", "Could not write to:\n\n%1")
                       .arg(QDir::toNativeSeparators(path)) +
                   "\n\nClose cancelled.");
    ed.setModified(false);
}

// ── Review L11: a second BOM is text and survives open + save ───────────────
static void testDoubleBomRoundTrip(const QString &dir) {
    std::printf("-- a file with two UTF-8 BOMs\n");
    const QByteArray bom("\xEF\xBB\xBF");
    for (const QByteArray &body : {bom + bom + QByteArray("abc\n"), bom + bom + bom + QByteArray("x"),
                                   bom + QByteArray("\xEF\xBB\xBF") + u("नमस्ते\n").toUtf8()}) {
        const QString path = dir + "/two-boms.txt";
        writeFile(path, body);
        Editor ed;
        ed.loadFile(path);
        const QString t = ed.text();
        const int lead = int(std::count(body.begin(), body.begin() + 9, '\xEF')) - 1;
        EXPECT(QString("opens as UTF-8 BOM (%1)").arg(ed.encoding()).toUtf8().constData(),
               ed.encoding() == "UTF-8 BOM");
        ed.setModified(true);
        ed.saveFile();
        QFile f(path);
        f.open(QIODevice::ReadOnly);
        const QByteArray after = f.readAll();
        EXPECT(QString("%1 leading U+FEFF kept: save is byte-identical (%2 -> %3 bytes)")
                   .arg(lead).arg(body.size()).arg(after.size()).toUtf8().constData(),
               after == body);
        Q_UNUSED(t);
    }
}

// ── Re-review F1: a regex that can match empty counts once per match ────────
// An empty match right after a match is not one of its own (Rust find_iter,
// and so main's Count and Replace All). The span search reported it, so `.*`
// counted twice per line, Replace All doubled the replacement, and the
// mismatch sent Replace All down a per-match path that compiled the regex
// once per match: 3.7 s instead of 0.13 s on 11 MB.
static void testEmptyRegexMatches(MainWindow &mw, Editor *ed) {
    std::printf("-- regexes that can match empty\n");
    FindReplaceDialog dlg(&mw);
    dlg.showReplace();
    QApplication::processEvents();
    FindUi ui = findUi(dlg);
    radioNamed(ui.replTab, "Regex")->setChecked(true);
    checkNamed(ui.replTab, "Match whole word only")->setChecked(false);
    QPushButton *replaceAll = buttonNamed(ui.replTab, "Replace All");
    struct Case { const char *find, *repl, *doc, *want; };
    const Case cases[] = {
        {".*", "X", "ab\ncd\n", "X\nX\nX"},
        {"[ \t]*$", "", "a  \nb\t\nc\n", "a\nb\nc\n"},
        {"o*", "0", "foo bar\n", "0f0 0b0a0r0\n0"},
        {"x?", "-", "axb", "-a-b-"},
    };
    for (const Case &c : cases) {
        ed->setText(QString::fromUtf8(c.doc));
        ui.replFind->setCurrentText(c.find);
        ui.replWith->setCurrentText(c.repl);
        const QString want = RustCore::replaceAll(QString::fromUtf8(c.doc),
                                                  QString("(?mR)") + c.find, c.repl, true, false);
        replaceAll->click();
        EXPECT(QString("Replace All %1 -> \"%2\" gives %3 (got %4, engine %5)")
                   .arg(c.find, c.repl, QString(c.want).replace('\n', "\\n"),
                        ed->text().replace('\n', "\\n"), QString(want).replace('\n', "\\n"))
                   .toUtf8().constData(),
               ed->text() == QString::fromUtf8(c.want) && ed->text() == want);
    }
    // Count agrees with the engine.
    dlg.showFind();
    QApplication::processEvents();
    radioNamed(ui.findTab, "Regular expression")->setChecked(true);
    checkNamed(ui.findTab, "Match whole word only")->setChecked(false);
    ed->setText("ab\ncd\n");
    ui.findInput->setCurrentText(".*");
    buttonNamed(ui.findTab, "Count")->click();
    EXPECT(QString(".* counts 3 on ab\\ncd\\n (%1)").arg(dialogStatus(&dlg)).toUtf8().constData(),
           dialogStatus(&dlg).startsWith(countText(3, ui.findInput->currentText())));

    // Cost on a large file, against what Replace All did before (count the
    // matches, replace in the text, set it) plus the dialog's own cost and
    // the spans Count finds (findAll, which drops matches that split an
    // emoji: work the old Replace All did not do). Trailing-whitespace
    // cleanup takes the one-pass path; `.` over a text with flags drops the
    // matches that split a flag, so it takes the span-by-span path (once
    // 80 s for `o*` on 11 MB: a regex compiled per span).
    dlg.showReplace();
    QApplication::processEvents();
    QByteArray big;
    for (int i = 0; i < 60000; ++i)
        big += "line " + QByteArray::number(i) + " with trailing space   \n";
    QByteArray flags;
    for (int i = 0; i < 20000; ++i) flags += u("ab 🇮🇳 cd\n").toUtf8();
    struct Big { const char *name; QByteArray doc; QString find, repl; };
    const Big bigs[] = {{"trailing whitespace", big, "[ \\t]*$", ""},
                        {"dot over flags", flags, ".", "x"}};
    for (const Big &b : bigs) {
        const QString text = QString::fromUtf8(b.doc);
        ui.replFind->setCurrentText(b.find);
        ui.replWith->setCurrentText(b.repl);
        qint64 base = std::numeric_limits<qint64>::max(), ours = base, dialog = base;
        qint64 spans = base;
        TextSearch::Query q;
        q.pattern = b.find;
        q.regex = true;
        QElapsedTimer t;
        // Best of 5 rounds, the old and new Replace All in turns (order
        // swapped each round), so load from other processes hits both.
        const auto oldWay = [&] {
            ed->setText(text);
            t.start();
            const QString pat = "(?mR)" + b.find;
            if (RustCore::countMatches(ed->text(), pat, true, false) > 0) {
                const QString r = RustCore::replaceAll(ed->text(), pat, b.repl, true, false);
                ed->selectAll();
                ed->replaceSelectedText(r);
            }
            base = std::min(base, t.nsecsElapsed());
        };
        const auto newWay = [&] {
            ed->setText(text);
            t.start();
            replaceAll->click();
            ours = std::min(ours, t.nsecsElapsed());
        };
        for (int i = 0; i < 5; ++i) {
            t.start();
            TextSearch::findAll(b.doc.constData(), b.doc.size(), q);
            spans = std::min(spans, t.nsecsElapsed());
            ed->setText("x\n");
            t.start();
            replaceAll->click();
            dialog = std::min(dialog, t.nsecsElapsed());
            if (i % 2 == 0) {
                oldWay();
                newWay();
            } else {
                newWay();
                oldWay();
            }
        }
        base += dialog;
        EXPECT(QString("Replace All, %1: %2 ms vs %3 ms as before + %4 ms for the spans "
                       "(ratio %5)")
                   .arg(b.name).arg(ours / 1e6, 0, 'f', 1).arg(base / 1e6, 0, 'f', 1)
                   .arg(spans / 1e6, 0, 'f', 1)
                   .arg(double(ours) / double(base + spans), 0, 'f', 2).toUtf8().constData(),
               // Under load up to 1.5; a regex compiled per span was 65.
               ours <= (base + spans) * 3);
    }
    ed->setText(QString());
    radioNamed(ui.replTab, "Normal")->setChecked(true);
}

int main(int argc, char *argv[]) {
    QTemporaryDir cfg;
    // HOME too: macOS keeps settings, recent files and sessions under
    // ~/Library, which the XDG variables do not move.
    qputenv("HOME", cfg.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", cfg.path().toUtf8());
    qputenv("XDG_DATA_HOME", cfg.path().toUtf8());
    qputenv("XDG_CACHE_HOME", cfg.path().toUtf8());
#ifdef Q_OS_WIN
    // Config::appConfigDir() reads APPDATA on Windows; without this every test shares one config.
    qputenv("APPDATA", cfg.path().toUtf8());
    qputenv("USERPROFILE", cfg.path().toUtf8());
#endif
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM")) qputenv("QT_QPA_PLATFORM", "offscreen");
    setvbuf(stdout, nullptr, _IONBF, 0);

    qputenv("NOTEPATRA_NO_UPDATE_CHECK", "1");
    QApplication app(argc, argv);
    // Settings, sessions and recent files go to the throwaway folder.
    const QString appCfg = QDir::cleanPath(QDir::fromNativeSeparators(Config::appConfigDirPath()));
    EXPECT(QString("the app config dir is in the test's own folder (%1)").arg(appCfg).toUtf8().constData(),
           appCfg.startsWith(QDir::cleanPath(cfg.path()) + QLatin1Char('/')));
#ifndef Q_OS_WIN
    // Not on Windows: Qt 5 takes the home folder from the user's profile
    // (GetUserProfileDirectory on the process token), never from HOME or
    // USERPROFILE, so no test can move it there; APPDATA above moves the config.
    EXPECT(QString("the test runs in its own home (%1)").arg(QDir::homePath()).toUtf8().constData(),
           QDir(QDir::homePath()).canonicalPath() == QDir(cfg.path()).canonicalPath());
#endif

    QTemporaryDir wd;
    const QString path = wd.path() + "/sample.txt";
    writeFile(path, "seed\n");

    MainWindow mw;
    mw.show();
    mw.openFile(path);
    QApplication::processEvents();
    Editor *ed = mw.currentEditor();
    EXPECT("editor tab is open", ed != nullptr);
    if (!ed) return 1;

    testWholeWordNonAscii(mw, ed, wd.path());
    testRegexFindNextAgreesWithCount(mw, ed);
    testLegacyEncodingRefusesLoss(wd.path());
    testUtf16BomOnce(wd.path());
    testQtRegexUnicode(mw, wd.path());
    testCompareWholeWords();
    testCodeFontDevanagariFallback();
    testMultiCodePointInput();
    testMultiCodePointElsewhere();
    testUnicodeCompletion();
    testCompletionOffScreen();
    testCompletionFollowsEditsAndIsCheap();
    testCanonicalSearch(mw, ed, wd.path());
    testGraphemeCaret();
    testWidgetFontFallbacks(wd.path());
    testInputMethodQuery();
    testUtf16NoBomRoundTrip(wd.path());
    testStrayNulRoundTrip(wd.path());
    testSearchPerf(mw, ed);
    testWholeWordMatchesScintilla(mw, ed);
    testSystemThemeNotProbedPerClick(mw, ed);
    testSystemThemeProbeOffGuiThread(mw, ed);
    testRegexReplacementSyntax(mw, ed);
    testEmptyRegexMatches(mw, ed);
    testEditMenuMnemonics(mw);
    testSaveRefusalReporting(wd.path());
    testDoubleBomRoundTrip(wd.path());
    testCompletionCountsFollowEdits();
    testCompletionCostPerKey();

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
