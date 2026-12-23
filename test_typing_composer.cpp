// SPDX-License-Identifier: GPL-3.0-or-later
//
// Phonetic typing (TypingComposer) in a real MainWindow, with a test
// converter in place of the engine: the toggle and its status indicator, the
// popup, every key rule, undo per word, macros, overtype, code files
// (comments and strings only), shortcuts while composing, OS input methods,
// theme colours and the on-at-quit restore.

#include "mainwindow.h"
#include "config.h"
#include "editor.h"
#include "aipanel.h"
#include "findreplace.h"
#include "preferences.h"
#include "typing_composer.h"
#include "typing_schemes.h"
#include "ui_language.h"
#include "lexerutils.h"
#include "mcp_bridge.h"
#include "tabmanager.h"
#include "fonts.h"

#include <QAction>
#include <QApplication>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QRadioButton>
#include <QTimer>
#include <QDir>
#include <QDirIterator>
#include <QRegularExpression>
#include <QPointer>
#include <QElapsedTimer>
#include <QFrame>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLocalSocket>
#include <QMessageBox>
#include <QFile>
#include <QFontDatabase>
#include <QScreen>
#include <QFileInfo>
#include <QHash>
#include <QImage>
#include <QInputMethodEvent>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QTextEdit>
#include <QMenu>
#include <QMenuBar>
#include <QTemporaryDir>
#include <QTest>

#include <Qsci/qscilexer.h>
#include <Qsci/qsciscintillabase.h>

#include <cstdio>
#include <cstdlib>
#include <functional>

// Qt's offscreen plugin on Windows reads fonts only from QT_QPA_FONTDIR (or Qt's lib/fonts),
// not C:\Windows\Fonts: on a CI runner it has no font at all, and every glyph is an empty
// box one em wide. (On Linux the same plugin then lists only generic names.)
static bool noRealFonts() {
    for (const QString &f : QFontDatabase().families())
        if (!notepatraIsGenericFamily(f)) return false;
    return true;
}

static int g_pass = 0, g_fail = 0;
#define EXPECT(label, cond)                                                                        \
    do {                                                                                           \
        if (cond) {                                                                                \
            ++g_pass;                                                                              \
            std::printf("  [PASS] %s\n", QByteArray(label).constData());                           \
        } else {                                                                                   \
            ++g_fail;                                                                              \
            std::printf("  [FAIL] %s\n", QByteArray(label).constData());                           \
        }                                                                                          \
    } while (0)

static QString u(const char *s) { return QString::fromUtf8(s); }

static QByteArray shown(const char *what, const QString &s) {
    QString out = s;
    out.replace(QLatin1Char('\n'), QStringLiteral("\\n"));
    return (QString::fromUtf8(what) + QStringLiteral(" \"") + out + QLatin1Char('"')).toUtf8();
}

// ── Test converter ───────────────────────────────────────────────────────
// "hi": a few whole words with alternatives, otherwise one Devanagari letter
// per Latin letter; digits native on request; '.' is a danda. "fr": postfix
// accents. "ascii": everything unchanged.
static int g_convertCalls = 0;

static QString hiLetters(const QString &run) {
    static const QHash<QChar, QString> letters = {
        {'k', u("क")}, {'a', u("ा")}, {'m', u("म")}, {'i', u("ि")}, {'y', u("य")},
        {'h', u("ह")}, {'n', u("न")}, {'s', u("स")}, {'t', u("त")}, {'e', u("े")},
        {'x', u("क्ष")}};
    QString out;
    for (QChar c : run) out += letters.value(c.toLower(), QString(c));
    return out;
}

static QStringList testConvert(const QString &scheme, const QString &in, bool nativeDigits) {
    ++g_convertCalls;
    if (scheme == QLatin1String("ascii")) return {in};
    if (scheme == QLatin1String("fr")) {
        QString out = in;
        out.replace(QStringLiteral("e'"), u("é"));
        return {out};
    }
    static const QHash<QString, QStringList> words = {
        {"kaam", {u("काम"), u("कम"), u("कामा")}},
        {"kiya", {u("किया")}},
        {"hai", {u("है"), u("हैं")}},
        {"namaste", {u("नमस्ते")}},
    };
    if (words.contains(in)) return words.value(in);
    QString out, run;
    auto flush = [&]() {
        out += words.contains(run) ? words.value(run).first() : hiLetters(run);
        run.clear();
    };
    for (QChar c : in) {
        if (c.isLetter()) {
            run += c;
            continue;
        }
        flush();
        if (c.isDigit())
            out += nativeDigits ? QString(QChar(0x0966 + c.digitValue())) : QString(c);
        else if (c == QLatin1Char('.'))
            out += u("।");
        else
            out += c;
    }
    flush();
    return {out};
}

// ── Helpers ──────────────────────────────────────────────────────────────
static void settle() {
    for (int i = 0; i < 3; ++i) QApplication::processEvents();
}

// A menu action by object name, or by its MainWindow source text as shown in
// the UI language. Missing: a FAIL and an inert action, never a crash.
static QAction *actionNamed(QMenu *menu, const QString &name, const QString &shown) {
    for (QAction *a : menu->actions()) {
        if (a->objectName() == name || a->text() == shown) return a;
        if (a->menu())
            if (QAction *found = actionNamed(a->menu(), name, shown)) return found;
    }
    return nullptr;
}

static QAction *actionNamed(MainWindow &mw, const char *name) {
    const QString shown = QCoreApplication::translate("MainWindow", name);
    for (QAction *top : mw.menuBar()->actions())
        if (top->menu())
            if (QAction *a = actionNamed(top->menu(), QString::fromUtf8(name), shown)) return a;
    std::printf("  [FAIL] menu action \"%s\" not found\n", name);
    ++g_fail;
    static QAction inert;
    return &inert;
}

static Editor *freshTab(MainWindow &mw) {
    actionNamed(mw, "&New")->trigger();
    QApplication::setActiveWindow(&mw);
    Editor *ed = mw.currentEditor();
    if (!ed) {
        std::printf("  [FAIL] New opened no editor tab; stopping\n");
        std::printf("\n%d passed, %d failed\n", g_pass, g_fail + 1);
        std::exit(1);
    }
    ed->setFocus();
    settle();
    return ed;
}

static void type(QWidget *w, const QString &text) { QTest::keyClicks(w, text); }
static void key(QWidget *w, Qt::Key k, Qt::KeyboardModifiers m = Qt::NoModifier) {
    QTest::keyClick(w, k, m);
}
static void toggleKey(QWidget *w) { key(w, Qt::Key_Space, Qt::ControlModifier | Qt::ShiftModifier); }

static QLabel *indicator(MainWindow &mw) { return mw.findChild<QLabel *>(QStringLiteral("statusTyping")); }

static void useScheme(MainWindow &mw, const QString &id) {
    Config::instance().typingScheme = id;
    auto *menu = mw.findChild<QMenu *>(QStringLiteral("menuPhoneticTyping"));
    for (QAction *a : menu->actions())
        if (a->data().toString() == id) a->trigger();
    settle();
}

// ── Checks ───────────────────────────────────────────────────────────────
static void testOffByDefault(MainWindow &mw) {
    std::printf("-- off by default\n");
    EXPECT("no composer until typing is first turned on", mw.typingComposer() == nullptr);
    EXPECT("typing is off", !mw.typingEnabled());
    EXPECT("the status indicator is hidden", indicator(mw) && !indicator(mw)->isVisible());
    Editor *ed = freshTab(mw);
    type(ed, "kaam ");
    EXPECT(shown("keys type Latin while off", ed->text()), ed->text() == "kaam ");
}

static void testToggle(MainWindow &mw) {
    std::printf("-- Ctrl+Shift+Space toggles\n");
    Editor *ed = freshTab(mw);
    toggleKey(ed);
    settle();
    EXPECT("Ctrl+Shift+Space turns typing on", mw.typingEnabled());
    EXPECT("the composer exists and filters this editor",
           mw.typingComposer() && mw.typingComposer()->isAttached(ed));
    if (!mw.typingComposer()) return;
    mw.typingComposer()->setConverter(&testConvert);
    EXPECT(shown("the status indicator names the language", indicator(mw)->text()),
           indicator(mw)->isVisible() && indicator(mw)->text().contains(u("हिन्दी")));
    QAction *act = mw.findChild<QAction *>(QStringLiteral("actionPhoneticTyping"));
    EXPECT("the menu action is checked", act && act->isChecked());
    toggleKey(ed);
    settle();
    EXPECT("pressing it again turns typing off", !mw.typingEnabled());
    EXPECT("the indicator hides again", !indicator(mw)->isVisible());
    type(ed, "kaam");
    EXPECT(shown("while off, keys pass through untouched", ed->text()), ed->text() == "kaam");
    toggleKey(ed);
    settle();
    EXPECT("and on again", mw.typingEnabled());
}

static void testKeyRules(MainWindow &mw) {
    std::printf("-- composing: Space, Enter, Esc, arrows, Backspace, punctuation\n");
    TypingComposer *tc = mw.typingComposer();
    Editor *ed = freshTab(mw);
    EXPECT("a new tab is filtered too", tc->isAttached(ed));
    type(ed, "kaam");
    EXPECT("the letters are held, not typed", ed->text().isEmpty());
    EXPECT(shown("the buffer holds them", tc->buffer()), tc->buffer() == "kaam");
    EXPECT("the popup shows at the caret", tc->popup() && tc->popup()->isVisible());
    EXPECT(shown("candidate 1 is the best conversion", tc->candidates().value(0)),
           tc->candidates().value(0) == u("काम") && tc->candidates().size() == 3);
    key(ed, Qt::Key_Space);
    EXPECT(shown("Space commits candidate 1 and the space", ed->text()), ed->text() == u("काम "));
    EXPECT("the popup hides", !tc->popup()->isVisible() && !tc->isComposing());

    type(ed, "kiya");
    key(ed, Qt::Key_Return);
    EXPECT(shown("Enter commits without a new line", ed->text()), ed->text() == u("काम किया"));
    key(ed, Qt::Key_Return);
    EXPECT(shown("Enter with nothing pending is a new line", ed->text()),
           ed->text() == u("काम किया\n"));

    type(ed, "hai");
    key(ed, Qt::Key_Escape);
    EXPECT(shown("Esc commits the Latin letters", ed->text()), ed->text() == u("काम किया\nhai"));

    type(ed, " kaam");
    key(ed, Qt::Key_Down);
    EXPECT("Down selects candidate 2", tc->selectedIndex() == 1);
    key(ed, Qt::Key_Down);
    key(ed, Qt::Key_Up);
    key(ed, Qt::Key_Space);
    EXPECT(shown("Space commits the selected one", ed->text()), ed->text().endsWith(u(" कम ")));

    Editor *ed2 = freshTab(mw);
    type(ed2, "kaamx");
    key(ed2, Qt::Key_Backspace);
    EXPECT(shown("Backspace edits the buffer", tc->buffer()), tc->buffer() == "kaam");
    key(ed2, Qt::Key_Space);
    EXPECT(shown("the edited word commits", ed2->text()), ed2->text() == u("काम "));
    key(ed2, Qt::Key_Backspace);
    EXPECT(shown("Backspace with nothing pending deletes", ed2->text()), ed2->text() == u("काम"));
    type(ed2, "ka");
    key(ed2, Qt::Key_Backspace);
    key(ed2, Qt::Key_Backspace);
    EXPECT("emptying the buffer ends the composition",
           !tc->isComposing() && !tc->popup()->isVisible() && ed2->text() == u("काम"));
    type(ed2, " kaam,");
    EXPECT(shown("a comma commits the word and itself", ed2->text()), ed2->text() == u("काम काम,"));
    type(ed2, " kaam. ");
    EXPECT(shown("a sign the scheme converts joins the word (danda)", ed2->text()),
           ed2->text() == u("काम काम, काम। "));
    type(ed2, "(");
    EXPECT(shown("a sign the scheme keeps passes straight through", ed2->text()),
           ed2->text().endsWith(u("। (")) && !tc->isComposing());
}

// Opens Settings > Preferences, lets `edit` change it, then presses OK.
static void viaPreferences(MainWindow &mw, const std::function<void(QDialog *)> &edit) {
    bool ran = false;
    QTimer::singleShot(0, [&]() {
        for (QWidget *w : QApplication::topLevelWidgets()) {
            auto *dlg = qobject_cast<PreferencesDialog *>(w);
            if (!dlg || !dlg->isVisible()) continue;
            ran = true;
            edit(dlg);
            dlg->findChild<QDialogButtonBox *>()->button(QDialogButtonBox::Ok)->click();
        }
    });
    actionNamed(mw, "&Preferences...")->trigger();
    QApplication::setActiveWindow(&mw);
    settle();
    EXPECT("the Preferences dialog opened", ran);
}

static void testDigits(MainWindow &mw) {
    std::printf("-- digits follow the numerals setting\n");
    TypingComposer *tc = mw.typingComposer();
    Editor *ed = freshTab(mw);
    EXPECT("Hindi with native numerals types native digits", tc->nativeDigits());
    type(ed, "kaam2 ");
    EXPECT(shown("a digit inside a word", ed->text()), ed->text() == u("काम२ "));
    type(ed, "42 ");
    EXPECT(shown("a number alone", ed->text()), ed->text() == u("काम२ ४२ "));
    viaPreferences(mw, [](QDialog *dlg) {
        auto *combo = dlg->findChild<QComboBox *>(QStringLiteral("typingLanguageCombo"));
        EXPECT("Preferences lists the typing languages, Hindi first",
               combo && combo->count() == 3 && combo->itemData(0).toString() == "hi");
        EXPECT(shown("as native name (English name)", combo ? combo->itemText(0) : QString()),
               combo && combo->itemText(0) == u("हिन्दी (Hindi)"));
        EXPECT("it shows the current language", combo && combo->currentData().toString() == "hi");
        auto *row = dlg->findChild<QWidget *>(QStringLiteral("uiNumeralsRow"));
        EXPECT("the numbers choice shows for Hindi typing in the English UI", row && !row->isHidden());
        dlg->findChild<QRadioButton *>(QStringLiteral("uiNumeralsLatin"))->setChecked(true);
    });
    settle();
    ed->setFocus();
    EXPECT("English numerals: no native digits", !tc->nativeDigits());
    type(ed, "7");
    EXPECT(shown("a digit passes straight through", ed->text()),
           ed->text() == u("काम२ ४२ 7") && !tc->isComposing());
    type(ed, " kaam3 ");
    EXPECT(shown("and ends a word", ed->text()), ed->text() == u("काम२ ४२ 7 काम3 "));
    viaPreferences(mw, [](QDialog *dlg) {
        dlg->findChild<QRadioButton *>(QStringLiteral("uiNumeralsNative"))->setChecked(true);
        auto *combo = dlg->findChild<QComboBox *>(QStringLiteral("typingLanguageCombo"));
        combo->setCurrentIndex(combo->findData(QStringLiteral("fr")));
        auto *row = dlg->findChild<QWidget *>(QStringLiteral("uiNumeralsRow"));
        EXPECT("the numbers choice hides for French typing", row && row->isHidden());
    });
    EXPECT("the typing language comes from Preferences", tc->scheme() == "fr");
    EXPECT("and is stored", Config::instance().typingScheme == "fr");
    useScheme(mw, "hi");
    EXPECT("native digits again", tc->nativeDigits());
    // Never picked: Preferences shows the interface language's own, and OK stores nothing.
    Config::instance().typingScheme.clear();
    const QString uiDefault = npTypingSchemeFor(QString(), UiLanguage::inEffect()).id;
    viaPreferences(mw, [&uiDefault](QDialog *dlg) {
        auto *combo = dlg->findChild<QComboBox *>(QStringLiteral("typingLanguageCombo"));
        EXPECT(shown("unpicked: Preferences shows the interface language's",
                     combo ? combo->currentData().toString() : QString()),
               combo && combo->currentData().toString() == uiDefault);
    });
    EXPECT("OK without a pick stores no typing language", Config::instance().typingScheme.isEmpty());
    useScheme(mw, "hi");
    ed->setModified(false);
}

static void testMouse(MainWindow &mw) {
    std::printf("-- mouse: pick a candidate, click elsewhere\n");
    TypingComposer *tc = mw.typingComposer();
    Editor *ed = freshTab(mw);
    type(ed, "kaam");
    const QRect third = tc->candidateRect(2);
    EXPECT("candidate 3 has a row", third.isValid());
    QTest::mouseClick(tc->popup(), Qt::LeftButton, Qt::NoModifier, third.center());
    EXPECT(shown("a click on a row commits that candidate", ed->text()), ed->text() == u("कामा"));
    EXPECT("nothing is left pending", !tc->isComposing() && !tc->popup()->isVisible());
    type(ed, " hai");
    QTest::mouseClick(ed->viewport(), Qt::LeftButton, Qt::NoModifier, QPoint(2, 2));
    EXPECT(shown("a click in the text commits the pending word", ed->text()),
           ed->text() == u("कामा है") && !tc->isComposing());
}

static void testUndo(MainWindow &mw) {
    std::printf("-- undo: one step per committed word\n");
    Editor *ed = freshTab(mw);
    type(ed, "kaam kiya ");
    EXPECT(shown("two words", ed->text()), ed->text() == u("काम किया "));
    ed->undo();
    EXPECT(shown("undo removes the last word and its space", ed->text()), ed->text() == u("काम "));
    ed->undo();
    EXPECT(shown("undo again removes the first", ed->text()), ed->text().isEmpty());
    ed->redo();
    ed->redo();
    EXPECT(shown("redo restores both", ed->text()), ed->text() == u("काम किया "));
}

static void testMacro(MainWindow &mw) {
    std::printf("-- macros record the committed text\n");
    Editor *ed = freshTab(mw);
    actionNamed(mw, "actMacroStart")->trigger();
    type(ed, "kaam kiya ");
    actionNamed(mw, "actMacroStop")->trigger();
    actionNamed(mw, "actMacroPlay")->trigger();
    settle();
    EXPECT(shown("playback types the Hindi words again", ed->text()),
           ed->text() == u("काम किया काम किया "));
}

static void testOvertype(MainWindow &mw) {
    std::printf("-- overtype\n");
    Editor *ed = freshTab(mw);
    ed->setText("abcdefgh");
    ed->setCursorPosition(0, 0);
    key(ed, Qt::Key_Insert);
    type(ed, "kaam ");
    // काम is three code points and the space a fourth: four characters replaced.
    EXPECT(shown("each committed code point overwrites one character", ed->text()),
           ed->text() == u("काम efgh"));
    ed->undo();
    EXPECT(shown("one undo restores the overwritten text", ed->text()), ed->text() == "abcdefgh");
    key(ed, Qt::Key_Insert);
}

static void testCodeFile(MainWindow &mw, const QString &dir) {
    std::printf("-- code files: comments and strings only\n");
    TypingComposer *tc = mw.typingComposer();
    const QString path = dir + "/sample.py";
    QFile f(path);
    f.open(QIODevice::WriteOnly);
    f.write("x = 1  # \ny = \"\"\nz = \n");
    f.close();
    mw.openFile(path);
    QApplication::setActiveWindow(&mw);
    settle();
    Editor *ed = mw.currentEditor();
    ed->setFocus();
    EXPECT("the file has a lexer", ed->lexer() != nullptr);
    ed->setCursorPosition(0, 9);
    type(ed, "kaam ");
    EXPECT(shown("in a comment the word is converted", ed->text().section('\n', 0, 0)),
           ed->text().section('\n', 0, 0) == u("x = 1  # काम "));
    ed->setCursorPosition(1, 5);
    type(ed, "kaam");
    EXPECT("inside a string a composition starts", tc->isComposing());
    key(ed, Qt::Key_Return);
    EXPECT(shown("and commits into the string", ed->text().section('\n', 1, 1)),
           ed->text().section('\n', 1, 1) == u("y = \"काम\""));
    ed->setCursorPosition(2, 4);
    type(ed, "kaam");
    EXPECT("in code no composition starts", !tc->isComposing());
    EXPECT(shown("and the keys type Latin", ed->text().section('\n', 2, 2)),
           ed->text().section('\n', 2, 2) == "z = kaam");
    ed->setCursorPosition(1, 0);
#ifdef Q_OS_MACOS
    key(ed, Qt::Key_Right, Qt::ControlModifier);  // Cmd+Right: End only scrolls on macOS
#else
    key(ed, Qt::Key_End);
#endif
    type(ed, "kaam");
    EXPECT(shown("after the closing quote is code again", ed->text().section('\n', 1, 1)),
           !tc->isComposing() && ed->text().section('\n', 1, 1) == u("y = \"काम\"kaam"));
    ed->setModified(false);
}

static void testShortcutsWhileComposing(MainWindow &mw, const QString &dir) {
    std::printf("-- shortcuts commit the pending word first\n");
    TypingComposer *tc = mw.typingComposer();
    const QString path = dir + "/notes.txt";
    QFile f(path);
    f.open(QIODevice::WriteOnly);
    f.close();
    mw.openFile(path);
    QApplication::setActiveWindow(&mw);
    settle();
    Editor *ed = mw.currentEditor();
    ed->setFocus();
    type(ed, "kaam");
    key(ed, Qt::Key_S, Qt::ControlModifier);
    settle();
    f.open(QIODevice::ReadOnly);
    const QString disk = QString::fromUtf8(f.readAll());
    f.close();
    EXPECT(shown("Ctrl+S saves the committed word", disk), disk == u("काम"));
    EXPECT("nothing is left pending", !tc->isComposing());

    type(ed, " kiya");
    key(ed, Qt::Key_F, Qt::ControlModifier);
    settle();
    auto *fd = mw.findChild<FindReplaceDialog *>();
    EXPECT("Ctrl+F still opens Find", fd && fd->isVisible());
    EXPECT(shown("after committing the word", ed->text()), ed->text() == u("काम किया"));
    if (fd) fd->hide();
    QApplication::setActiveWindow(&mw);
    ed->setFocus();
    settle();

    type(ed, " hai");
    toggleKey(ed);
    settle();
    EXPECT("the toggle key turns typing off", !mw.typingEnabled());
    EXPECT(shown("after committing the word", ed->text()), ed->text() == u("काम किया है"));
    toggleKey(ed);
    settle();
    EXPECT("and on again", mw.typingEnabled());
    ed->setModified(false);
}

static void testInputMethod(MainWindow &mw) {
    std::printf("-- OS input methods bypass the composer\n");
    TypingComposer *tc = mw.typingComposer();
    Editor *ed = freshTab(mw);
    {
        QInputMethodEvent pre(u("न"), {});
        QApplication::sendEvent(ed, &pre);
        QInputMethodEvent commit;
        commit.setCommitString(u("नमस्ते"));
        QApplication::sendEvent(ed, &commit);
    }
    settle();
    EXPECT(shown("an IME commit lands as sent", ed->text()), ed->text() == u("नमस्ते"));
    EXPECT("and starts no composition", !tc->isComposing());
    type(ed, " hai");
    {
        QInputMethodEvent commit;
        commit.setCommitString(u("!"));
        QApplication::sendEvent(ed, &commit);
    }
    settle();
    EXPECT(shown("an IME commit while composing commits the word first", ed->text()),
           ed->text() == u("नमस्ते है!"));
}

static void testOtherSchemes(MainWindow &mw) {
    std::printf("-- other schemes: postfix accents, ASCII passthrough\n");
    TypingComposer *tc = mw.typingComposer();
    useScheme(mw, "fr");
    EXPECT("the composer follows the language menu", tc->scheme() == "fr");
    EXPECT(shown("the indicator follows too", indicator(mw)->text()),
           indicator(mw)->text().contains(u("Français")));
    Editor *ed = freshTab(mw);
    type(ed, "cafe' l'eau ");
    EXPECT(shown("e' becomes é, l' stays", ed->text()), ed->text() == u("café l'eau "));
    useScheme(mw, "ascii");
    Editor *ed2 = freshTab(mw);
    type(ed2, "plain words. ");
    EXPECT(shown("an unchanged conversion types the same text", ed2->text()),
           ed2->text() == "plain words. ");
    useScheme(mw, "hi");
}

static QColor pixel(QWidget *w, int x, int y) { return w->grab().toImage().pixelColor(x, y); }

static void testThemes(MainWindow &mw) {
    std::printf("-- the popup follows the editor's theme\n");
    TypingComposer *tc = mw.typingComposer();
    for (const char *theme : {"themeLight", "themeDark", "themeMonokai"}) {
        if (auto *a = mw.findChild<QAction *>(QString::fromLatin1(theme))) a->trigger();
        settle();
        Editor *ed = freshTab(mw);
        type(ed, "kaam");
        settle();
        const long back = ed->SendScintilla(QsciScintillaBase::SCI_STYLEGETBACK, 32L);
        const QColor paper(int(back & 0xFF), int((back >> 8) & 0xFF), int((back >> 16) & 0xFF));
        // A spot in the last candidate row, right of its text: plain background.
        QWidget *pop = tc->popup();
        const QColor got = pixel(pop, pop->width() - 6, pop->height() * 2 / 3);
        EXPECT(QByteArray(theme) + ": popup background " + got.name().toUtf8() + " is the editor paper " +
                   paper.name().toUtf8(),
               qAbs(got.red() - paper.red()) < 8 && qAbs(got.green() - paper.green()) < 8 &&
                   qAbs(got.blue() - paper.blue()) < 8);
        // The second candidate's text must stand out from the paper.
        const QImage img = pop->grab().toImage();
        const QRect row = tc->candidateRect(1).intersected(img.rect());
        qreal far = 0;
        for (int y = row.top(); y <= row.bottom(); ++y)
            for (int x = row.left(); x <= row.right(); ++x)
                far = qMax(far, qAbs(img.pixelColor(x, y).lightnessF() - got.lightnessF()));
        // No font (Qt offscreen on Windows): text draws nothing, so no contrast to measure.
        EXPECT(QByteArray(theme) + ": candidate text contrasts with the paper (" +
                   QByteArray::number(far, 'f', 2) + (noRealFonts() ? ", no fonts: not measured" : "") + ")",
               !row.isEmpty() && (far > 0.45 || noRealFonts()));
        key(ed, Qt::Key_Escape);
        ed->setModified(false);
    }
    if (auto *a = mw.findChild<QAction *>(QStringLiteral("themeLight"))) a->trigger();
    settle();
}

static void testPopupNoFocus(MainWindow &mw) {
    std::printf("-- the popup never takes focus\n");
    TypingComposer *tc = mw.typingComposer();
    Editor *ed = freshTab(mw);
    type(ed, "kaam");
    QWidget *pop = tc->popup();
    EXPECT("a tool-tip window", pop->windowFlags().testFlag(Qt::ToolTip));
    EXPECT("that does not accept focus", pop->windowFlags().testFlag(Qt::WindowDoesNotAcceptFocus) &&
                                             pop->focusPolicy() == Qt::NoFocus);
    EXPECT("the editor keeps focus", QApplication::focusWidget() == ed);
    const QRect caret(ed->viewport()->mapToGlobal(QPoint(0, 0)), ed->viewport()->size());
    const QRect pg = pop->geometry();
    // Wider than the room right of the caret: moved left, its right edge on the screen's.
    const QRect avail = pop->screen()->availableGeometry();
    const bool heldLeft = pg.right() >= avail.right() - 4 &&
                          caret.contains(QPoint(caret.left(), pg.top()));
    EXPECT(QByteArray("it sits over the editor, below the caret line (popup ") +
               QByteArray::number(pg.x()) + "," + QByteArray::number(pg.y()) + " " +
               QByteArray::number(pg.width()) + "x" + QByteArray::number(pg.height()) + ", editor " +
               QByteArray::number(caret.x()) + "," + QByteArray::number(caret.y()) + " " +
               QByteArray::number(caret.width()) + "x" + QByteArray::number(caret.height()) + ")",
           (caret.contains(pg.topLeft()) || heldLeft) && pg.top() > caret.top());
    key(ed, Qt::Key_Escape);
}

// Text changed by code while a word is pending (clear, setText, undo, an
// insert): the word is dropped with its popup, and the next one starts fresh.
static void testChangedElsewhere(MainWindow &mw) {
    std::printf("-- a pending word ends when code changes the field\n");
    TypingComposer *tc = mw.typingComposer();
    struct Step {
        const char *name;
        std::function<void()> change;
        std::function<QString()> text;
    };
    auto run = [&](QWidget *keysTo, const Step &st) {
        keysTo->setFocus();
        type(keysTo, "kaam");
        const bool composing = tc->isComposing() && tc->popup() && tc->popup()->isVisible();
        st.change();
        const QString after = st.text();
        EXPECT(QByteArray(st.name) + ": composing (setup)", composing);
        EXPECT(QByteArray(st.name) + ": the word and its popup are gone",
               !tc->isComposing() && !tc->popup()->isVisible());
        type(keysTo, "namaste ");
        EXPECT(shown((QByteArray(st.name) + ": the next word starts fresh").constData(), st.text()),
               st.text() == after + u("नमस्ते "));
    };

    QLineEdit le;
    tc->attach(&le);
    le.show();
    QApplication::setActiveWindow(&le);
    // Clearing an empty field changes nothing: the word stays pending.
    le.setFocus();
    type(&le, "kaam");
    le.clear();
    EXPECT("clearing an empty field keeps the word", tc->isComposing());
    key(&le, Qt::Key_Return);
    EXPECT(shown("which lands as usual", le.text()), le.text() == u("काम"));
    run(&le, {"line edit clear()", [&] { le.clear(); }, [&] { return le.text(); }});
    run(&le, {"line edit setText()", [&] { le.setText("abc "); }, [&] { return le.text(); }});
    run(&le, {"line edit undo()", [&] { le.undo(); }, [&] { return le.text(); }});

    QComboBox combo;
    combo.setEditable(true);
    combo.addItems({"one", "two"});
    tc->attach(combo.lineEdit());
    combo.show();
    QApplication::setActiveWindow(&combo);
    combo.clearEditText();
    run(&combo, {"combo setEditText()", [&] { combo.setEditText("x "); }, [&] { return combo.currentText(); }});
    run(&combo, {"combo setCurrentIndex()", [&] { combo.setCurrentIndex(1); },
                 [&] { return combo.currentText(); }});

    QPlainTextEdit pe;
    tc->attach(&pe);
    pe.show();
    QApplication::setActiveWindow(&pe);
    pe.setPlainText("seed ");
    pe.moveCursor(QTextCursor::End);
    run(&pe, {"plain text edit clear()", [&] { pe.clear(); }, [&] { return pe.toPlainText(); }});
    run(&pe, {"plain text edit setPlainText()", [&] { pe.setPlainText("p "); pe.moveCursor(QTextCursor::End); },
              [&] { return pe.toPlainText(); }});

    QTextEdit te;
    tc->attach(&te);
    te.show();
    QApplication::setActiveWindow(&te);
    run(&te, {"text edit setPlainText()", [&] { te.setPlainText("t "); te.moveCursor(QTextCursor::End); },
              [&] { return te.toPlainText(); }});

    QApplication::setActiveWindow(&mw);
    Editor *ed = freshTab(mw);
    run(ed, {"editor setText()", [&] { ed->setText("e "); ed->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND); },
             [&] { return ed->text(); }});
    run(ed, {"editor insert by code", [&] { ed->insertAt("I", 0, 0); }, [&] { return ed->text(); }});
    run(ed, {"editor undo()", [&] { ed->undo(); }, [&] { return ed->text(); }});
    ed->setModified(false);
}

static void testTextFields(MainWindow &mw) {
    std::printf("-- text fields: Find, Go To, the AI prompt, a password field\n");
    TypingComposer *tc = mw.typingComposer();
    Editor *ed = freshTab(mw);
    ed->setText(u("one\nकाम two\n"));
    ed->setCursorPosition(0, 0);
    key(ed, Qt::Key_F, Qt::ControlModifier);
    settle();
    auto *fd = mw.findChild<FindReplaceDialog *>();
    QWidget *field = fd ? fd->findInput()->lineEdit() : nullptr;
    EXPECT("the Find field is filtered", field && tc->isAttached(field));
    if (!field) return;
    QApplication::setActiveWindow(fd);
    fd->findInput()->setCurrentText(QString());
    field->setFocus();
    // Keys go where the platform sends them: the combo is its line edit's focus proxy.
    QWidget *fw = QApplication::focusWidget();
    EXPECT("the focus widget is the Find combo", fw == fd->findInput());
    type(fw, "kaam");
    EXPECT("typing in the Find field composes", tc->isComposing() && tc->target() == field);
    EXPECT("the field holds nothing yet", fd->findInput()->currentText().isEmpty());
    key(fw, Qt::Key_Return);
    EXPECT(shown("Enter puts the word in the field", fd->findInput()->currentText()),
           fd->findInput()->currentText() == u("काम"));
    EXPECT("and does not search yet", !ed->hasSelectedText());
    key(fw, Qt::Key_Return);
    EXPECT(shown("the next Enter finds it", ed->selectedText()), ed->selectedText() == u("काम"));
    toggleKey(fw);
    settle();
    EXPECT("the toggle key works inside the Find dialog", !mw.typingEnabled());
    type(fw, "x");
    EXPECT("off: the field takes Latin keys", fd->findInput()->currentText() == u("कामx"));
    toggleKey(fw);
    settle();
    EXPECT("and turns it back on", mw.typingEnabled());
    // Every combo field of the dialog, keys through its focus widget.
    const struct { void (FindReplaceDialog::*show)(); int field; const char *name; } pages[] = {
        {&FindReplaceDialog::showReplace, 1, "Replace: find"},
        {&FindReplaceDialog::showReplace, 2, "Replace: with"},
        {&FindReplaceDialog::showFindInFiles, 3, "Find in Files"},
        {&FindReplaceDialog::showMark, 4, "Mark"},
    };
    for (const auto &pg : pages) {
        (fd->*pg.show)();
        QApplication::setActiveWindow(fd);
        settle();
        auto *le = qobject_cast<QLineEdit *>(fd->typingFields().value(pg.field));
        if (!le) {
            EXPECT(QByteArray(pg.name) + " field exists", false);
            continue;
        }
        le->clear();
        le->setFocus();
        QWidget *to = QApplication::focusWidget();
        type(to, "kaam ");
        EXPECT(shown((QByteArray(pg.name) + ": keys to the focus widget compose").constData(), le->text()),
               le->text() == u("काम "));
    }
    fd->showFind();
    QApplication::setActiveWindow(fd);
    settle();

    fd->showGoto();
    settle();
    QLineEdit *go = nullptr;
    for (QWidget *w : fd->typingFields())
        if (auto *le = qobject_cast<QLineEdit *>(w))
            if (le->placeholderText() == QCoreApplication::translate(
                                             "FindReplaceDialog", "Enter line number or byte offset..."))
                go = le;
    EXPECT("the Go To field is filtered", go && tc->isAttached(go));
    if (go) {
        go->clear();
        go->setFocus();
        type(go, "2");
        key(go, Qt::Key_Return);
        EXPECT(shown("a line number is typed in Hindi digits", go->text()), go->text() == u("२"));
        key(go, Qt::Key_Return);
        settle();
        int line = -1, col = -1;
        ed->getCursorPosition(&line, &col);
        EXPECT("Go To reads them: the caret is on line 2", line == 1);
    }
    fd->hide();
    QApplication::setActiveWindow(&mw);
    settle();

    QPlainTextEdit *prompt = nullptr;
    for (QPlainTextEdit *p : mw.findChildren<QPlainTextEdit *>())
        if (tc->isAttached(p)) prompt = p;
    EXPECT("the AI prompt box is filtered", prompt != nullptr);
    if (prompt) {
        // The box is enabled only while a model answers: set both states here.
        const bool wasEnabled = prompt->isEnabled();
        prompt->setEnabled(false);
        type(prompt, "kaam");
        EXPECT("a disabled box never composes", !tc->isComposing());
        prompt->setEnabled(true);
        prompt->setFocus();
        prompt->setPlainText("hello ");
        prompt->moveCursor(QTextCursor::End);
        type(prompt, "kaam");
        EXPECT("an enabled box composes", tc->isComposing() && tc->target() == prompt);
        prompt->clear();  // as Send does
        EXPECT("clearing the box ends the pending word", !tc->isComposing() && !tc->popup()->isVisible());
        type(prompt, "namaste kaam");
        key(prompt, Qt::Key_Return);
        EXPECT(shown("words commit into the prompt; Enter does not send", prompt->toPlainText()),
               prompt->toPlainText() == u("नमस्ते काम"));
        prompt->clear();
        prompt->setEnabled(wasEnabled);
    }

    QLineEdit secret;
    secret.setEchoMode(QLineEdit::Password);
    tc->attach(&secret);
    secret.show();
    type(&secret, "kaam");
    EXPECT("a password field never composes", !tc->isComposing() && secret.text() == "kaam");
    QLineEdit plain;
    tc->attach(&plain);
    plain.show();
    type(&plain, "kaam kiya");
    tc->commitPending();
    EXPECT(shown("a plain line edit composes too", plain.text()), plain.text() == u("काम किया"));
    QApplication::setActiveWindow(&mw);
    ed->setModified(false);
}

static QString readFile(const QString &path) {
    QFile f(path);
    f.open(QIODevice::ReadOnly);
    return QString::fromUtf8(f.readAll());
}

static Editor *openWith(MainWindow &mw, const QString &path, const QByteArray &bytes) {
    QFile f(path);
    f.open(QIODevice::WriteOnly | QIODevice::Truncate);
    f.write(bytes);
    f.close();
    mw.openFile(path);
    QApplication::setActiveWindow(&mw);
    settle();
    Editor *ed = mw.currentEditor();
    ed->setFocus();
    return ed;
}

// Where a composition may start in code files (caret placed, then a letter typed).
static void testCodeBoundaries(MainWindow &mw, const QString &dir) {
    std::printf("-- code files: where a word may start\n");
    TypingComposer *tc = mw.typingComposer();
    const struct {
        const char *file, *text;
        int line, col;
        bool composes;
        const char *what;
    } cases[] = {
        {"a.py", "x = 1 #", 0, 7, true, "right after # at the end of the file"},
        {"b.py", "y = \"abc", 0, 8, true, "an open string at the end of the file"},
        {"c.py", "y = \"abc\"", 0, 9, false, "after a closing quote at the end of the file"},
        {"c2.py", "y = \"abc\"\n", 0, 9, false, "after a closing quote at a line end"},
        {"c3.py", "y = 'abc'", 0, 9, false, "after a closing single quote at the end of the file"},
        {"f.html", "<a href=\"x\" title=\"\">t</a>\n", 0, 19, true, "an HTML attribute value"},
        {"f2.html", "<a href=\"x\" >t</a>\n", 0, 12, false, "inside a tag, after an attribute"},
        {"f3.html", "<p>hello </p>\n", 0, 9, true, "HTML text between tags"},
        {"t.xml", "<a>text </a>\n", 0, 8, true, "XML text between tags"},
        {"g.sh", "echo `ls `\n", 0, 9, false, "shell backticks"},
        {"g2.sh", "echo $(ls )\n", 0, 9, false, "shell $( )"},
        {"g3.sh", "echo \"hi \" # note \n", 0, 9, true, "a shell string"},
        {"l.rb", "x = `ls `\n", 0, 7, false, "Ruby backticks"},
        {"m.pl", "my $x = `ls `;\n", 0, 11, false, "Perl backticks"},
        {"n.tex", "\\section{Intro} text\n", 0, 20, true, "TeX text"},
        {"n2.tex", "\\sec\n", 0, 4, false, "a TeX command"},
        {"h.cpp", "int x; // c\n", 0, 11, true, "a C++ line comment"},
        {"h2.cpp", "int x = 'a';\n", 0, 11, false, "after a C++ char literal"},
        {"i.sql", "SELECT 'x' FROM t -- c\n", 0, 22, true, "an SQL comment"},
        {"i2.sql", "SELECT  FROM t\n", 0, 7, false, "an SQL keyword position"},
        {"o.json", "{\"k\": \"v\"}\n", 0, 8, true, "a JSON string value"},
        {"u.css", "/* c */ a { color: red; }\n", 0, 5, true, "a CSS comment"},
        {"v.bat", "REM comment \n", 0, 12, true, "a Batch REM line"},
        {"w.ps1", "# c\n", 0, 3, true, "a PowerShell comment"},
        {"q.go", "s := `raw `\n", 0, 9, true, "a Go raw string"},
        {"j.j2", "<p>{% for item in items %}</p>\n", 0, 10, false, "a Jinja {% %} tag"},
        {"j2.twig", "<p>{{ na }}</p>\n", 0, 8, false, "a Twig {{ }} expression"},
        {"j3.j2", "<p>{% if x %}hello </p>\n", 0, 19, true, "Jinja text after a closed tag"},
        {"k.sql", "SELECT \"col\" FROM t\n", 0, 11, false, "an SQL double-quoted identifier"},
        {"k2.sql", "SELECT 'text ' FROM t\n", 0, 13, true, "an SQL single-quoted string"},
        {"n3.tex", "% comment \n", 0, 10, true, "a TeX % comment"},
        {"q2.go", "s := `raw`\nx := 1\n", 0, 10, false, "after a Go raw string"},
    };
    for (const auto &c : cases) {
        Editor *ed = openWith(mw, dir + "/" + c.file, c.text);
        ed->setCursorPosition(c.line, c.col);
        settle();
        const long pos = ed->SendScintilla(QsciScintillaBase::SCI_GETCURRENTPOS);
        const QString before = ed->lexer() && pos > 0 ? ed->lexer()->description(int(ed->SendScintilla(
                                                            QsciScintillaBase::SCI_GETSTYLEAT, pos - 1)))
                                                      : QString();
        type(ed, "k");
        const bool composing = tc->isComposing();
        key(ed, Qt::Key_Escape);
        EXPECT(QByteArray(c.file) + ": " + c.what + (c.composes ? " composes" : " does not compose") +
                   " (style before: " + before.toUtf8() + ")",
               composing == c.composes);
        ed->setModified(false);
    }
}

// Every style of every language: exactly these compose (reviewed by hand).
static const char *const kComposingStyles[] = {
#include "test_typing_composer_styles.inc"
};

static void testStyleTable(MainWindow &mw) {
    std::printf("-- the styles that compose, for every language\n");
    // A top-level menu, or under Format in the compact menu bar (macOS).
    QMenu *langMenu = nullptr;
    const QString langTitle = QCoreApplication::translate("MainWindow", "&Language");
    for (QAction *top : mw.menuBar()->actions()) {
        if (!top->menu()) continue;
        if (top->text() == langTitle) langMenu = top->menu();
        for (QAction *sub : top->menu()->actions())
            if (!langMenu && sub->menu() && sub->text() == langTitle) langMenu = sub->menu();
    }
    QStringList langs;
    if (langMenu) {
        for (QAction *a : langMenu->actions()) {
            if (a->isSeparator()) continue;
            if (a->menu()) {
                if (a->text() == QCoreApplication::translate("MainWindow", "More Languages"))
                    for (QAction *m : a->menu()->actions()) langs << m->text();
                continue;
            }
            if (a->text() != QLatin1String("Normal Text")) langs << a->text();
        }
    }
    EXPECT("the Language menu lists languages", langs.size() > 60);
    QStringList want;
    for (const char *line : kComposingStyles) want << QString::fromUtf8(line);
    QStringList got;
    for (const QString &l : langs) {
        QsciLexer *lexer = createLexerForLanguage(l, nullptr);
        if (!lexer) continue;
        QStringList styles;
        for (int st = 0; st < 256; ++st)
            if (TypingComposer::composesInStyle(lexer, st)) styles << lexer->description(st);
        got << l + QStringLiteral(": ") + styles.join(QStringLiteral(" | "));
        delete lexer;
    }
    for (const QString &g : got)
        if (!want.contains(g)) std::printf("    got:  \"%s\",\n", g.toUtf8().constData());
    for (const QString &w : want)
        if (!got.contains(w)) std::printf("    want: \"%s\",\n", w.toUtf8().constData());
    got.sort();
    want.sort();
    EXPECT("composing styles match the reviewed table", got == want);
}

// A pending word is never lost to a save, a close, a replace or a lock.
static void testPendingWordSafety(MainWindow &mw, const QString &dir) {
    std::printf("-- a pending word lands before saves, closes, replaces and locks\n");
    TypingComposer *tc = mw.typingComposer();
    const QString path = dir + "/safe.txt";
    Editor *ed = openWith(mw, path, "seed ");
    ed->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    type(ed, "kaam");
    actionNamed(mw, "&Save")->trigger();  // a menu click or the toolbar: no focus change
    settle();
    EXPECT(shown("File > Save writes the pending word", readFile(path)), readFile(path) == u("seed काम"));

    type(ed, "hai");  // no space first: the tab stays unmodified, only the word is pending
    EXPECT("an unmodified tab with a pending word", !ed->isModified() && tc->isComposing());
    bool reloadAsked = false;
    QTimer watch;
    QObject::connect(&watch, &QTimer::timeout, [&reloadAsked]() {
        for (QWidget *w : QApplication::topLevelWidgets())
            if (auto *box = qobject_cast<QMessageBox *>(w); box && box->isVisible()) {
                reloadAsked = true;
                box->reject();
            }
    });
    watch.start(50);
    actionNamed(mw, "Save All")->trigger();
    QTest::qWait(800);  // the file watcher reports the write
    watch.stop();
    EXPECT(shown("Save All too", readFile(path)), readFile(path) == u("seed कामहै"));
    EXPECT("and does not offer to reload its own write", !reloadAsked);

#ifndef Q_OS_WIN  // a QMessageBox crashes offscreen Windows
    // An unmodified tab with a pending word: closing it asks.
    type(ed, "kiya");
    EXPECT("the tab looks unmodified while composing", !ed->isModified() && tc->isComposing());
    bool asked = false;
    QTimer::singleShot(0, [&asked]() {
        for (QWidget *w : QApplication::topLevelWidgets())
            if (auto *box = qobject_cast<QMessageBox *>(w); box && box->isVisible()) {
                asked = true;
                box->reject();
            }
    });
    const int tabs = mw.findChild<TabManager *>()->count();
    QPointer<Editor> alive(ed);
    actionNamed(mw, "&Close")->trigger();
    settle();
    EXPECT("closing the tab asks first", asked);
    EXPECT("and keeps the tab", alive && mw.findChild<TabManager *>()->count() == tabs);
    if (!alive) return;
    EXPECT(shown("with the word", ed->text()), ed->text() == u("seed कामहैकिया"));
    QApplication::setActiveWindow(&mw);
    ed->setFocus();
    settle();
#endif

#ifndef Q_OS_WIN  // the keep/reload prompt is a QMessageBox
    // An AI agent rewrites the file of a clean tab with a pending word: no silent reload.
    {
        const QString agentPath = dir + "/agent.txt";
        Editor *ae = openWith(mw, agentPath, "disk one ");
        ae->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
        type(ae, "kaam");
        QFile af(agentPath);
        af.open(QIODevice::WriteOnly | QIODevice::Truncate);
        af.write("agent wrote this ");
        af.close();
        bool prompted = false;
        QTimer closer;
        QObject::connect(&closer, &QTimer::timeout, [&prompted]() {
            for (QWidget *w : QApplication::topLevelWidgets())
                if (auto *box = qobject_cast<QMessageBox *>(w); box && box->isVisible()) {
                    prompted = true;
                    box->button(QMessageBox::No) ? box->button(QMessageBox::No)->click() : box->reject();
                }
        });
        closer.start(50);
        emit mw.findChild<AIPanel *>()->fileWrittenByAgent(QFileInfo(agentPath).absoluteFilePath(), false);
        QTest::qWait(500);
        closer.stop();
        EXPECT(shown("an agent write keeps the pending word", ae->text()), ae->text() == u("disk one काम"));
        EXPECT("and asks keep or reload", prompted);
        ae->setModified(false);
        QApplication::setActiveWindow(&mw);
        ed->setFocus();
        settle();
    }
#endif

    // Replacing the text (reload, a tool): the word goes in first, at its place.
    ed->setText(QStringLiteral("seed "));
    ed->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    type(ed, "kaam");
    QStringList inserts;
    auto spy = QObject::connect(ed, &QsciScintillaBase::SCN_MODIFIED,
                                [&inserts](int, int type, const char *text, int length, int, int, int, int, int, int) {
                                    if ((type & QsciScintillaBase::SC_MOD_INSERTTEXT) && text)
                                        inserts << QString::fromUtf8(text, length);
                                });
    ed->setText(QStringLiteral("replaced"));
    QObject::disconnect(spy);
    EXPECT("nothing is pending after a replace", !tc->isComposing());
    EXPECT(shown("the word went in before the new text", inserts.join('|')),
           inserts.size() >= 2 && inserts.mid(0, inserts.size() - 1).join(QString()) == u("काम") &&
               inserts.last() == "replaced");

    // Locking: the word lands before the lock.
    ed->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    type(ed, " hai");
    ed->setReadOnly(true);
    EXPECT(shown("read-only: the word lands first", ed->text()), ed->text() == u("replaced है") && !tc->isComposing());
    ed->setReadOnly(false);
    // Locked behind the editor's back: the word still lands, the lock stays.
    type(ed, " kiya");
    ed->SendScintilla(QsciScintillaBase::SCI_SETREADONLY, 1L);
    key(ed, Qt::Key_Space);
    EXPECT(shown("a word typed before a raw lock is not dropped", ed->text()), ed->text() == u("replaced है किया"));
    EXPECT("and the editor stays read-only", ed->isReadOnly());
    ed->setReadOnly(false);
    ed->setModified(false);
}

// MCP verbs that move or change a buffer land the pending word first.
static void testMcpCommitsFirst(MainWindow &mw, const QString &dir) {
    std::printf("-- MCP: the pending word lands before a tool acts\n");
    TypingComposer *tc = mw.typingComposer();
    QLocalSocket sock;
    sock.connectToServer(McpBridge::defaultServerName());
    QElapsedTimer t;
    t.start();
    while (sock.state() != QLocalSocket::ConnectedState && t.elapsed() < 5000) QTest::qWait(10);
    EXPECT("connected to the window's MCP bridge", sock.state() == QLocalSocket::ConnectedState);
    if (sock.state() != QLocalSocket::ConnectedState) return;
    int id = 0;
    auto readObj = [&sock]() {
        QElapsedTimer w;
        w.start();
        while (!sock.canReadLine() && w.elapsed() < 8000) QTest::qWait(5);
        return QJsonDocument::fromJson(sock.readLine().trimmed()).object();
    };
    auto send = [&](const QString &verb, const QJsonObject &args) {
        sock.write(QJsonDocument(QJsonObject{{"id", ++id}, {"verb", verb}, {"args", args}}).toJson(QJsonDocument::Compact) + '\n');
        sock.flush();
    };
    readObj();  // greeting
    auto visibleCard = [&mw]() -> QFrame * {
        QElapsedTimer w;
        w.start();
        while (w.elapsed() < 5000) {
            for (QFrame *c : mw.findChildren<QFrame *>(QStringLiteral("mcpApprovalCard")))
                if (c->isVisible()) return c;
            QTest::qWait(10);
        }
        return nullptr;
    };
    auto approve = [](QFrame *card) {
        if (card) card->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"))->click();
        return card != nullptr;
    };
    auto approveCard = [&]() { return approve(visibleCard()); };

    const QString path = dir + "/mcp.txt";
    Editor *ed = openWith(mw, path, "seed ");
    const int index = mw.findChild<TabManager *>()->currentIndex();
    ed->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    type(ed, "kaam");
    send("goto_line", {{"line", 1}, {"tab_index", index}});
    readObj();
    EXPECT(shown("goto_line: the word landed where it was typed", ed->text()),
           ed->text() == u("seed काम") && !tc->isComposing());

    ed->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    type(ed, " hai");
    send("insert_text", {{"text", "X"}, {"tab_index", index}, {"line", 1}, {"col", 1}});
    EXPECT("insert_text shows its card", approveCard());
    readObj();
    EXPECT(shown("insert_text: the word first, then the tool's text", ed->text()), ed->text() == u("Xseed काम है"));

    // apply_edit looks for the word while it is still pending: it lands before the search.
    ed->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    type(ed, " kaam");
    send("apply_edit", {{"find", u("काम")}, {"replace", "KAAM"}, {"all", true}, {"tab_index", index}});
    EXPECT("apply_edit finds the pending word and shows its card", approveCard());
    const QJsonObject edit = readObj();
    EXPECT(shown("apply_edit replaced both words", ed->text()), ed->text() == u("Xseed KAAM है KAAM"));
    Q_UNUSED(edit);

    ed->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    type(ed, " kiya");
    send("save_tab", {{"tab_index", index}});
    EXPECT("save_tab shows its card", approveCard());
    readObj();
    EXPECT(shown("save_tab: the file has the word", readFile(path)), readFile(path) == u("Xseed KAAM है KAAM किया"));

    // A word typed while the card is up lands before the approved write runs.
    send("insert_text", {{"text", "Y"}, {"tab_index", index}, {"line", 1}, {"col", 1}});
    QFrame *card = visibleCard();
    ed->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    type(ed, " kaam");
    EXPECT("insert_text approved with a word typed under its card", approve(card));
    readObj();
    EXPECT(shown("insert_text: the word typed under the card is in", ed->text()),
           ed->text() == u("YXseed KAAM है KAAM किया काम") && !tc->isComposing());
    send("save_tab", {{"tab_index", index}});
    card = visibleCard();
    type(ed, " hai");
    EXPECT("save_tab approved with a word typed under its card", approve(card));
    readObj();
    EXPECT(shown("save_tab: the word typed under the card is saved", readFile(path)),
           readFile(path) == u("YXseed KAAM है KAAM किया काम है"));
    QApplication::setActiveWindow(&mw);
    ed->setModified(false);
}

// German, French, Spanish quotes with the real engine.
static void testQuotes(MainWindow &mw, const QString &dir) {
    std::printf("-- the real engine: quotes stay quotes, accents still work\n");
    const struct { const char *scheme, *keys, *want; } cases[] = {
        {"de", "Er sagte \"zu\" und \"Hallo\" ", "Er sagte \"zu\" und \"Hallo\" "},
        {"de", "zu\" ", "zu\" "},
        {"de", "fu\"r ", "für "},
        {"fr", "il dit \"merci\" ", "il dit \"merci\" "},
        {"fr", "e'te' ", "été "},
        {"es", "'hola' ", "'hola' "},
        {"es", "esta' ", "está "},
        {"pt", "'ola' ", "'ola' "},
        {"de", "Er sagte \"sehr scho\"n\" ", "Er sagte \"sehr schön\" "},
        {"de", "der Mu\"ller ", "der Müller "},
        {"fr", "il dit \"un cafe'\" ", "il dit \"un café\" "},
        {"fr", "\"e'te'\" ", "\"été\" "},
        {"fr", "l'e'te' aujourd'hui don't ", "l'été aujourd'hui don't "},
        {"fr", "'cafe'' ", "'café' "},
        {"es", "'hola' don't \"esta'\" ", "'hola' don't \"está\" "},
        {"es", "\"muy bien esta'\" ", "\"muy bien está\" "},
        {"pt", "\"minha ma~e\" ", "\"minha mãe\" "},
    };
    for (const auto &c : cases) {
        useScheme(mw, c.scheme);
        Editor *ed = freshTab(mw);
        type(ed, QString::fromUtf8(c.keys));
        EXPECT(shown((QByteArray(c.scheme) + ": " + c.keys).constData(), ed->text()), ed->text() == u(c.want));
        ed->setModified(false);
    }
    // A string in code, closed by the quote that ends the word.
    useScheme(mw, "fr");
    Editor *py = openWith(mw, dir + "/s.py", "s = \"");
    py->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    type(py, QStringLiteral("le cafe'\""));
    mw.typingComposer()->commitPending();
    EXPECT(shown("fr: a Python string s = \"le cafe'\"", py->text()), py->text() == u("s = \"le café\""));
    py->setModified(false);
}

// The quote and TeX checks read at most 4000 bytes before the caret, never the whole line.
static void testTextBeforeCaret() {
    std::printf("-- the text before the caret: short lines whole, long lines capped\n");
    QsciScintilla sci;
    sci.setUtf8(true);
    sci.setText(QStringLiteral("ab\ncd ef"));
    sci.SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    EXPECT("a short line comes back whole", TypingComposer::editorTextBeforeCaret(&sci) == QStringLiteral("cd ef"));
    QString line(3999, QLatin1Char('a'));
    for (int i = 0; i < 10; ++i) line += u("क");
    sci.setText(line);
    sci.SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    const QString capped = TypingComposer::editorTextBeforeCaret(&sci);
    EXPECT(shown("a long line is cut on a whole character", capped.right(3)),
           !capped.contains(QChar::ReplacementCharacter) && capped.endsWith(u("ककक")) &&
               capped.toUtf8().size() <= 4000);
    sci.setText(QString(20 * 1024 * 1024, QLatin1Char('a')) + QStringLiteral(" \"x"));
    sci.SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    TypingComposer::editorTextBeforeCaret(&sci);
    QElapsedTimer t;
    t.start();
    QString last;
    for (int i = 0; i < 20; ++i) last = TypingComposer::editorTextBeforeCaret(&sci);
    const qint64 ms = t.elapsed();
    EXPECT(QByteArray("20 reads on a 20 MB line take under 20 ms (") + QByteArray::number(ms) + " ms)",
           ms < 20 && last.endsWith(QStringLiteral(" \"x")));

    // SendScintilla returns a long: 32 bits on Windows, so a pointer read through it is cut
    // in half and the read crashes there (it works on Linux and macOS). Pointer messages go
    // through SendScintillaPtrResult, or the bytes are copied (SCI_GETTEXTRANGE).
    const QRegularExpression ptrMsg(QStringLiteral(
        R"(\bSendScintilla\s*\(\s*(?:\w+::)?SCI_(?:GETRANGEPOINTER|GETCHARACTERPOINTER|GETDOCPOINTER|)"
        R"(GETDIRECTPOINTER|GETDIRECTFUNCTION|GETDIRECTSTATUSFUNCTION|CREATEDOCUMENT|CREATELOADER)\b)"));
    QStringList offenders;
    int scanned = 0;
    const QString srcDir = QStringLiteral(NOTEPATRA_SOURCE_DIR "/src");
    QDirIterator it(srcDir, {QStringLiteral("*.cpp"), QStringLiteral("*.h")}, QDir::Files,
                    QDirIterator::Subdirectories);
    while (it.hasNext()) {
        QFile f(it.next());
        if (!f.open(QIODevice::ReadOnly)) continue;
        ++scanned;
        const QStringList lines = QString::fromUtf8(f.readAll()).split(QLatin1Char('\n'));
        for (int i = 0; i < lines.size(); ++i) {
            const QString code = lines.at(i).section(QStringLiteral("//"), 0, 0);
            if (ptrMsg.match(code).hasMatch())
                offenders << QDir(srcDir).relativeFilePath(f.fileName()) + QLatin1Char(':') +
                                 QString::number(i + 1);
        }
    }
    EXPECT(QByteArray("no pointer is read through SendScintilla's long result (") +
               QByteArray::number(scanned) + " files; " + offenders.join(QLatin1Char(' ')).toUtf8() + ")",
           scanned > 100 && offenders.isEmpty());
}

// The interface language applies at once: no "next start" note, and the
// typing language sits right under the interface language.
static void testPreferencesLayout(MainWindow &mw) {
    std::printf("-- Preferences: no restart note; typing language under the interface language\n");
    bool checked = false;
    QTimer::singleShot(0, [&checked]() {
        for (QWidget *w : QApplication::topLevelWidgets()) {
            auto *dlg = qobject_cast<PreferencesDialog *>(w);
            if (!dlg) continue;
            auto *ui = dlg->findChild<QComboBox *>(QStringLiteral("uiLanguageCombo"));
            auto *typing = dlg->findChild<QWidget *>(QStringLiteral("typingLanguageRow"));
            bool note = false;
            for (QLabel *l : dlg->findChildren<QLabel *>())
                note = note || l->text().contains(QLatin1String("next time Notepatra starts"));
            if (ui && typing)
                checked = !note && ui->mapTo(dlg, QPoint()).y() < typing->mapTo(dlg, QPoint()).y();
            dlg->reject();
        }
    });
    actionNamed(mw, "&Preferences...")->trigger();
    settle();
    EXPECT("no restart note, and the typing language follows the interface language", checked);
    QApplication::setActiveWindow(&mw);
}


// Russian translit with the real engine (rust-core/src/translit/russian.rs).
static void testRussian(MainWindow &mw) {
    std::printf("-- the real engine: Russian translit\n");
    // The interface language picks its own typing language when none was chosen.
    const char *const defaults[][2] = {{"ru", "ru"},    {"ru_RU", "ru"},       {"en", "hi"},
                                       {"", "hi"},      {"hi", "hi"},          {"fr", "fr"},
                                       {"es", "es"},    {"de", "de"},          {"pt_BR", "pt"},
                                       {"ja", "ja-kana"}, {"ko", "ko-rr"},     {"zh_CN", "zh-pinyin"}};
    for (const auto &d : defaults) {
        const QString got = npDefaultTypingSchemeId(QLatin1String(d[0]));
        EXPECT(shown((QByteArray("default typing language for UI '") + d[0] + "' is " + d[1]).constData(), got),
               got == QLatin1String(d[1]));
    }
    EXPECT("unpicked + Russian interface types Russian",
           npTypingSchemeFor(QString(), QStringLiteral("ru")).id == QLatin1String("ru"));
    const TypingScheme ru = npTypingScheme(QStringLiteral("ru"));
    EXPECT(shown("the engine lists Russian by its own name", npTypingSchemeLabel(ru)),
           ru.id == QLatin1String("ru") && npTypingSchemeLabel(ru) == u("русский (Russian)"));
    QString comboText;
    viaPreferences(mw, [&comboText](QDialog *dlg) {
        auto *combo = dlg->findChild<QComboBox *>(QStringLiteral("typingLanguageCombo"));
        const int i = combo ? combo->findData(QStringLiteral("ru")) : -1;
        if (i >= 0) comboText = combo->itemText(i);
    });
    EXPECT(shown("Preferences > Typing language lists it", comboText), comboText == u("русский (Russian)"));

    useScheme(mw, "ru");
    EXPECT("the composer follows the language menu", mw.typingComposer()->scheme() == "ru");
    EXPECT(shown("the status bar shows русский", indicator(mw) ? indicator(mw)->text() : QString()),
           indicator(mw) && indicator(mw)->text().contains(u("русский")));
    const struct { const char *keys, *want; } cases[] = {
        // Every letter, lower case, then upper case.
        {"a b v g d e yo zh z i j k l m n o p r s t u f h c ch sh shh y e' yu ya ",
         "а б в г д е ё ж з и й к л м н о п р с т у ф х ц ч ш щ ы э ю я "},
        {"A B V G D E Yo Zh Z I J K L M N O P R S T U F H C Ch Sh Shh Y E' Yu Ya ",
         "А Б В Г Д Е Ё Ж З И Й К Л М Н О П Р С Т У Ф Х Ц Ч Ш Щ Ы Э Ю Я "},
        {"YO ZH CH SH SHH YU YA ", "Ё Ж Ч Ш Щ Ю Я "},
        // The multi-letter spellings.
        {"zh ch sh shh shch sch kh ts ya yu yo ye ja ju jo je ", "ж ч ш щ щ щ х ц я ю ё е я ю ё е "},
        // Soft and hard signs; in capitals they are capitals.
        {"mat' den' druz'ya ", "мать день друзья "},
        {"ob#ekt pod''ezd ob#yasnenie ", "объект подъезд объяснение "},
        {"MAT' OB#EKT ", "МАТЬ ОБЪЕКТ "},
        // Words, a sentence, digits and punctuation.
        {"spasibo zhurnal shhuka schuka shchi ", "спасибо журнал щука щука щи "},
        {"privet, mir ", "привет, мир "},
        {"Privet, mir! Kak dela? Spasibo, khorosho. ", "Привет, мир! Как дела? Спасибо, хорошо. "},
        {"moj novyj zhurnal (2024) ", "мой новый журнал (2024) "},
        {"novye detskij uchitsya otsyuda tsvet tsar' ", "новые детский учится отсюда цвет царь "},
        {"e'to poe't ", "это поэт "},
        {"obyasnenie ", "обяснение "},
    };
    for (const auto &c : cases) {
        Editor *ed = freshTab(mw);
        type(ed, QString::fromUtf8(c.keys));
        EXPECT(shown((QByteArray("ru: ") + c.keys).constData(), ed->text()), ed->text() == u(c.want));
        ed->setModified(false);
    }
    // The ambiguous word: the popup offers ь, ъ and ы spellings after the rule reading.
    Editor *ed = freshTab(mw);
    type(ed, "obyasnenie");
    const QStringList cands = mw.typingComposer()->candidates();
    EXPECT(shown("obyasnenie: обяснение, обьяснение, объяснение offered", cands.join(QLatin1Char('|'))),
           cands.size() >= 3 && cands.at(0) == u("обяснение") && cands.at(1) == u("обьяснение") &&
               cands.at(2) == u("объяснение"));
    key(ed, Qt::Key_Down);
    key(ed, Qt::Key_Down);
    type(ed, " ");
    EXPECT(shown("Down twice + Space picks объяснение", ed->text()), ed->text() == u("объяснение "));
    ed->setModified(false);
    useScheme(mw, "hi");
}

int main(int argc, char *argv[]) {
    QTemporaryDir cfg;
    qputenv("HOME", cfg.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", cfg.path().toUtf8());
    qputenv("XDG_DATA_HOME", cfg.path().toUtf8());
    qputenv("XDG_CACHE_HOME", cfg.path().toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", cfg.path().toUtf8());
    qputenv("USERPROFILE", cfg.path().toUtf8());
#endif
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM")) qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("NOTEPATRA_NO_UPDATE_CHECK", "1");
    setvbuf(stdout, nullptr, _IONBF, 0);
    QApplication app(argc, argv);

    npSetTypingSchemes({
        {"fr", "French", u("Français"), "Latn", "accents", false},
        {"ascii", "ASCII", "ASCII", "Latn", "test", false},
        {"hi", "Hindi", u("हिन्दी"), "Deva", "indic", true},
    });
    EXPECT("Hindi is listed first", npTypingSchemes().first().id == "hi");

    // Never a real model: the AI panel's server is a closed local port.
    Config::instance().aiBaseUrl = QStringLiteral("http://127.0.0.1:9");
    // Hindi in every UI language (unset, French and others would start with their own).
    Config::instance().typingScheme = QStringLiteral("hi");
    // Manual on/off in every UI language: a Hindi interface would otherwise
    // turn typing on by itself in text (test_typing_auto covers that).
    Config::instance().typingAuto = 0;
    QTemporaryDir wd;
    {
        MainWindow mw;
        mw.show();
        QApplication::setActiveWindow(&mw);
        settle();

        testTextBeforeCaret();
        testOffByDefault(mw);
        testToggle(mw);
        if (!mw.typingComposer()) return 1;
        testKeyRules(mw);
        testDigits(mw);
        testMouse(mw);
        testUndo(mw);
        testMacro(mw);
        testOvertype(mw);
        testCodeFile(mw, wd.path());
        testCodeBoundaries(mw, wd.path());
        testStyleTable(mw);
        testPendingWordSafety(mw, wd.path());
        testMcpCommitsFirst(mw, wd.path());
        testPreferencesLayout(mw);
        testShortcutsWhileComposing(mw, wd.path());
        testInputMethod(mw);
        testOtherSchemes(mw);
        testThemes(mw);
        testPopupNoFocus(mw);
        testTextFields(mw);
        testChangedElsewhere(mw);

        std::printf("-- on at quit is remembered\n");
        EXPECT("typing is on before closing", mw.typingEnabled());
        Editor *last = freshTab(mw);
        type(last, "namaste");
        EXPECT("a word is pending at quit", mw.typingComposer()->isComposing());
        mw.close();
        EXPECT("the session written at close holds it",
               readFile(Config::appConfigDir() + "/session.json").contains(u("नमस्ते")));
        EXPECT("closing records it", Config::instance().typingOn);
    }
    {
        MainWindow mw2;
        mw2.show();
        settle();
        EXPECT("the next start turns typing back on", mw2.typingEnabled());
        MainWindow standalone(true);
        standalone.show();
        settle();
        EXPECT("the toggle is per window", !standalone.typingEnabled());
#ifndef Q_OS_WIN  // a QMessageBox crashes offscreen Windows
        {
            // A window without a session asks about a tab whose only change is a pending word.
            standalone.setTypingEnabled(true);
            Editor *se = freshTab(standalone);
            type(se, "kaam");
            bool asked = false;
            QTimer::singleShot(0, [&asked]() {
                for (QWidget *w : QApplication::topLevelWidgets())
                    if (auto *box = qobject_cast<QMessageBox *>(w); box && box->isVisible()) {
                        asked = true;
                        box->reject();
                    }
            });
            standalone.close();
            settle();
            EXPECT("closing a window without a session asks about the pending word", asked);
            se->setModified(false);
            standalone.setTypingEnabled(false);
        }
#endif
        mw2.setTypingEnabled(false);
        mw2.close();
        EXPECT("off at quit is recorded", !Config::instance().typingOn);
        standalone.close();
    }
    {
        MainWindow mw3;
        mw3.show();
        settle();
        EXPECT("so the next start stays off", !mw3.typingEnabled() && mw3.typingComposer() == nullptr);
        mw3.close();
    }

    {
        // End to end: the schemes and conversions come from the Rust engine.
        std::printf("-- the real engine: kaam + Space\n");
        npSetTypingSchemes({});
        Config::instance().typingScheme = QStringLiteral("hi");
        Config::instance().uiNumerals = QStringLiteral("native");
        MainWindow mw4;
        mw4.show();
        QApplication::setActiveWindow(&mw4);
        settle();
        EXPECT("the engine lists Hindi first", !npTypingSchemes().isEmpty() &&
                                                   npTypingSchemes().first().id == "hi");
        Editor *ed = freshTab(mw4);
        toggleKey(ed);
        settle();
        EXPECT("typing turns on", mw4.typingEnabled());
        type(ed, "kaam ");
        EXPECT(shown("kaam + Space types काम", ed->text()), ed->text() == u("काम "));
        type(ed, "kya 2 ");
        EXPECT(shown("kya and a Hindi digit", ed->text()), ed->text() == u("काम क्या २ "));
        testQuotes(mw4, wd.path());
        testRussian(mw4);
        const struct { const char *scheme, *keys, *want; } words[] = {
            {"hi", "raam| ", "राम। "},     {"hi", "raam|| ", "राम॥ "},
            {"hi", "kaam, jal ", "काम, जल "},
            {"fr", "e'te' ", "été "},      {"ko-2set", "gksrnrdj ", "한국어 "},
            {"ko-rr", "hangugeo ", "한국어 "}, {"ja-kana", "arigatou ", "ありがとう "},
            {"zh-pinyin", "zhong1guo2 ", "zhōngguó "}, {"ru", "privet, mir ", "привет, мир "},
        };
        for (const auto &w : words) {
            QAction *pick = nullptr;
            if (auto *menu = mw4.findChild<QMenu *>(QStringLiteral("menuPhoneticTyping")))
                for (QAction *a : menu->actions())
                    if (a->data().toString() == QLatin1String(w.scheme)) pick = a;
            EXPECT(QByteArray("the menu lists ") + w.scheme, pick);
            if (!pick) continue;
            pick->trigger();
            settle();
            Editor *e = freshTab(mw4);
            type(e, w.keys);
            EXPECT(shown((QByteArray(w.scheme) + ": " + w.keys).constData(), e->text()), e->text() == u(w.want));
            e->setModified(false);
        }
        // Longer than the engine takes: no candidates, so the Latin goes in as typed.
        Editor *e = freshTab(mw4);
        const QByteArray longWord = QByteArray(300, 'k');
        type(e, (longWord + " ").constData());
        EXPECT("a 300-letter word stays Latin", e->text() == QString::fromLatin1(longWord + " "));
        e->setModified(false);
        ed->setModified(false);
        mw4.setTypingEnabled(false);
        mw4.close();
    }

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
