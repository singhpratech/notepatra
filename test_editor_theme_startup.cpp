// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_editor_theme_startup — a file opened at startup (command line, session)
// or with File > New is drawn in the theme's colours, whatever the theme
// setting: Light, Dark, Monokai, or System resolving to any of them.
//
// The bug: tabs created after the window got Config::theme verbatim, so
// "System" reached Editor::applyTheme, which fell back to Dark paper while
// the lexer palette, not knowing "System", painted Light's black text.
// Compare panes read the raw setting too and stayed light under System.
//
// Colours are read back from Scintilla (BGR COLORREFs) and compared with
// what the palette paints for the resolved theme.

#include "aipanel.h"
#include "compare.h"
#include "config.h"
#include "editor.h"
#include "lexer_plaintext.h"
#include "mainwindow.h"
#include "npp_palette.h"
#include "fonts.h"
#include "hexeditor.h"
#include "projectsearch.h"
#include "searchresults.h"
#include "themes.h"
#include "welcome.h"

#include <QAction>
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QKeySequence>
#include <QPlainTextEdit>
#include <QTemporaryDir>
#include <QTimer>
#include <Qsci/qsciscintilla.h>

#include <cstdio>

static int g_pass = 0, g_fail = 0;
static void check(const QString &what, bool ok) {
    if (ok) ++g_pass; else ++g_fail;
    std::printf("  [%s] %s\n", ok ? "PASS" : "FAIL", qPrintable(what));
}

static QColor fromBgr(long v) {
    return QColor(int(v & 0xFF), int((v >> 8) & 0xFF), int((v >> 16) & 0xFF));
}
static QColor styleFore(QsciScintilla *s, int style) {
    return fromBgr(s->SendScintilla(QsciScintilla::SCI_STYLEGETFORE, style));
}
static QColor styleBack(QsciScintilla *s, int style) {
    return fromBgr(s->SendScintilla(QsciScintilla::SCI_STYLEGETBACK, style));
}
static bool darkColour(const QColor &c) { return c.lightnessF() < 0.4; }

// Mean lightness of what the widget paints (0 black .. 1 white).
static double meanLightness(QWidget *w) {
    if (w->width() < 200 || w->height() < 150) w->resize(640, 420);
    const QImage img = w->grab().toImage();
    double sum = 0;
    int n = 0;
    for (int y = 0; y < img.height(); y += 7)
        for (int x = 0; x < img.width(); x += 7, ++n) sum += QColor(img.pixel(x, y)).lightnessF();
    return n ? sum / n : -1;
}

int main(int argc, char *argv[]) {
    QTemporaryDir home;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", home.path().toUtf8());
    qputenv("XDG_DATA_HOME", home.path().toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", home.path().toUtf8());
    qputenv("LOCALAPPDATA", home.path().toUtf8());
    qputenv("USERPROFILE", home.path().toUtf8());
#endif
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("NOTEPATRA_NO_UPDATE_CHECK", "1");
    QApplication app(argc, argv);
    setvbuf(stdout, nullptr, _IONBF, 0);
    QTimer::singleShot(150000, []() {
        std::printf("WATCHDOG: test_editor_theme_startup wedged\n");
        std::_Exit(3);
    });
    std::printf("=== test_editor_theme_startup ===\n");

    const QString txt = QDir(home.path()).filePath("notes.txt");
    {
        QFile f(txt);
        f.open(QIODevice::WriteOnly);
        f.write("seed kaam\n");
    }

    struct Case { const char *setting; const char *os; };
    // "os" is what the desktop reports for System (NOTEPATRA_THEME pins it).
    const Case cases[] = {
        {"System", "Dark"}, {"System", "Light"}, {"System", "Monokai"},
        {"Dark", "Light"},  {"Light", "Dark"},   {"Monokai", "Light"},
    };
    for (const Case &c : cases) {
        qputenv("NOTEPATRA_THEME", c.os);
        Config::instance().theme = QString::fromLatin1(c.setting);
        const Theme want = resolveTheme(Config::instance().theme);
        const QString label = QStringLiteral("%1 (desktop %2)").arg(c.setting, c.os);
        std::printf("-- theme %s --\n", qPrintable(label));

        // What a correctly themed Plain Text editor holds for style 0.
        LexerPlainText ref;
        ref.setDefaultPaper(want.editorBg);
        ref.setDefaultColor(want.editorFg);
        applyNotepadPlusPalette(&ref, notepatraCodeFont(), want.name);
        const QColor refFore = ref.color(0);
        const QColor refBack = ref.paper(0);

        MainWindow mw(true);
        mw.show();
        QApplication::processEvents();
        mw.openFile(txt);  // what main() does for a file named on the command line
        QApplication::processEvents();
        Editor *ed = mw.currentEditor();
        check(label + ": the .txt opened in a tab", ed && ed->filePath() == QFileInfo(txt).absoluteFilePath());
        if (ed) {
            const QColor fore = styleFore(ed, 0), back = styleBack(ed, 0);
            check(QStringLiteral("%1: opened file text %2 on %3, want %4 on %5")
                      .arg(label, fore.name(), back.name(), refFore.name(), refBack.name()),
                  fore == refFore && back == refBack);
            check(label + ": default style paper is the theme's",
                  styleBack(ed, QsciScintillaBase::STYLE_DEFAULT) == want.editorBg);
        }

        for (QAction *a : mw.findChildren<QAction *>())
            if (a->shortcut() == QKeySequence(QKeySequence::New)) { a->trigger(); break; }
        QApplication::processEvents();
        Editor *ne = mw.currentEditor();
        if (ne && ne != ed) {
            ne->setLanguage(QStringLiteral("Plain Text"));
            const QColor fore = styleFore(ne, 0), back = styleBack(ne, 0);
            check(QStringLiteral("%1: File > New text %2 on %3").arg(label, fore.name(), back.name()),
                  fore == refFore && back == refBack);
        } else {
            check(label + ": File > New opened a tab", false);
        }

        CompareWidget cw;
        cw.compare(QStringLiteral("seed kaam\n"), QStringLiteral("a.txt"),
                   QStringLiteral("seed kaam!\n"), QStringLiteral("b.txt"));
        QApplication::processEvents();
        const bool wantDark = darkColour(want.editorBg);
        int panes = 0;
        bool themed = true;
        QStringList seen;
        for (QsciScintilla *s : cw.findChildren<QsciScintilla *>()) {
            ++panes;
            const QColor fore = styleFore(s, 0), back = styleBack(s, 0);
            seen << fore.name() + QStringLiteral(" on ") + back.name();
            if (darkColour(back) != wantDark || darkColour(fore) == wantDark) themed = false;
        }
        check(QStringLiteral("%1: Compare panes follow the theme (%2)").arg(label, seen.join(", ")),
              panes >= 2 && themed);

        // Panels with their own palettes: dark theme, mostly dark pixels.
        WelcomeWidget welcome;
        ProjectSearch search;
        HexEditorDialog hex(txt);
        // The AI panel is measured by its message box, which it styles itself.
        QWidget *aiInput = nullptr;
        if (auto *ai = mw.findChild<AIPanel *>())
            for (QPlainTextEdit *e : ai->findChildren<QPlainTextEdit *>())
                if (!aiInput && !e->placeholderText().isEmpty()) aiInput = e;
        struct Panel { const char *name; QWidget *w; } panels[] = {
            {"AI panel", aiInput},
            {"Welcome", &welcome},
            {"Search Results", mw.searchResults()},
            {"Project Search", &search},
            {"Hex Editor", &hex},
        };
        for (const Panel &p : panels) {
            const double l = p.w ? meanLightness(p.w) : -1;
            check(QStringLiteral("%1: %2 is %3 (mean lightness %4)")
                      .arg(label, QLatin1String(p.name), wantDark ? "dark" : "light")
                      .arg(l, 0, 'f', 2),
                  l >= 0 && (wantDark ? l < 0.4 : l > 0.6));
        }
    }

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
