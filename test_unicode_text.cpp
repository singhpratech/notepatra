// SPDX-License-Identifier: GPL-3.0-or-later
//
// Unicode text handling: Hindi (Devanagari), CJK and accented Latin text must
// survive every search, replace, save and analysis path the way ASCII does.
//
// Each section pins one defect that shipped. The tests drive the real dialog
// buttons and a real MainWindow where the bug lived in the dialog, because the
// Rust engine alone already handled most of these inputs correctly.

#include "findreplace.h"
#include "mainwindow.h"
#include "editor.h"
#include "rustbridge.h"
#include "searchresults.h"

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDir>
#include <QFile>
#include <QFrame>
#include <QLabel>
#include <QPushButton>
#include <QRadioButton>
#include <QTabWidget>
#include <QTemporaryDir>

#include <cstdio>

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

static QPushButton *buttonNamed(QWidget *root, const QString &text) {
    for (QPushButton *b : root->findChildren<QPushButton *>())
        if (b->text().remove(QLatin1Char('&')) == text) return b;
    return nullptr;
}

static QCheckBox *checkNamed(QWidget *root, const QString &text) {
    for (QCheckBox *b : root->findChildren<QCheckBox *>())
        if (b->text().remove(QLatin1Char('&')) == text) return b;
    return nullptr;
}

static QRadioButton *radioNamed(QWidget *root, const QString &prefix) {
    for (QRadioButton *b : root->findChildren<QRadioButton *>())
        if (b->text().remove(QLatin1Char('&')).startsWith(prefix)) return b;
    return nullptr;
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
        const QString want = QString("Count: %1 match(es)").arg(c.expected);
        const QString label = QString("whole-word Count of %1 = %2 (got: %3)")
                                  .arg(u(c.needle)).arg(c.expected).arg(dialogStatus(&dlg));
        EXPECT(label.toUtf8().constData(), dialogStatus(&dlg).startsWith(want));
    }
    // ASCII unchanged.
    ed->setText("cat concat cat.\n");
    ui.findInput->setCurrentText("cat");
    count->click();
    EXPECT("whole-word Count of ASCII 'cat' = 2",
           dialogStatus(&dlg).startsWith("Count: 2 match(es)"));
    // A literal with regex metacharacters is still literal.
    ed->setText("a+b a+bc a+b\n");
    ui.findInput->setCurrentText("a+b");
    count->click();
    EXPECT("whole-word Count of 'a+b' = 2", dialogStatus(&dlg).startsWith("Count: 2 match(es)"));
    checkNamed(ui.findTab, "Match whole word only")->setChecked(false);

    // Replace All, whole word.
    ed->setText(doc);
    dlg.showReplace();
    checkNamed(ui.replTab, "Match whole word only")->setChecked(true);
    ui.replFind->setCurrentText(u("कर्म"));
    ui.replWith->setCurrentText(u("धर्म"));
    buttonNamed(ui.replTab, "Replace All")->click();
    EXPECT("whole-word Replace All on Hindi reports 2",
           dialogStatus(&dlg).startsWith("Replace All: 2 occurrences replaced"));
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
    buttonNamed(ui.fifTab, "Find All")->click();
    EXPECT("whole-word Find in Files on CJK finds 2 hits",
           dialogStatus(&dlg).startsWith("Find in Files: 2 hit(s) in 1 file(s)"));
    ui.fifFind->setCurrentText(u("कर्म"));
    buttonNamed(ui.fifTab, "Find All")->click();
    EXPECT("whole-word Find in Files on Hindi finds 2 hits",
           dialogStatus(&dlg).startsWith("Find in Files: 2 hit(s) in 1 file(s)"));
    checkNamed(ui.fifTab, "Whole word")->setChecked(false);

    // The escape helper itself: metacharacters escaped, text untouched.
    EXPECT("regexEscape leaves Hindi untouched", RustCore::regexEscape(u("कर्म")) == u("कर्म"));
    EXPECT("regexEscape escapes metacharacters",
           RustCore::regexEscape(u("a.b(c)")) == u("a\\.b\\(c\\)"));
    dlg.close();
}

int main(int argc, char *argv[]) {
    QTemporaryDir cfg;
    qputenv("XDG_CONFIG_HOME", cfg.path().toUtf8());
    qputenv("XDG_DATA_HOME", cfg.path().toUtf8());
    qputenv("XDG_CACHE_HOME", cfg.path().toUtf8());
#ifdef Q_OS_WIN
    // Config::appConfigDir() reads APPDATA on Windows; without this every test shares one config.
    qputenv("APPDATA", cfg.path().toUtf8());
    qputenv("USERPROFILE", cfg.path().toUtf8());
#endif
    qputenv("QT_QPA_PLATFORM", "offscreen");
    setvbuf(stdout, nullptr, _IONBF, 0);

    QApplication app(argc, argv);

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

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
