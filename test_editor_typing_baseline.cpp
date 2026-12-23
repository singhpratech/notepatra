// SPDX-License-Identifier: GPL-3.0-or-later
//
// Typing in a real MainWindow editor, driven with QTest key events: ASCII,
// Backspace/Delete, overtype, auto-indent, brackets, autocomplete, undo
// grouping, macros, Ctrl shortcuts, multi-caret and rectangular typing,
// multi-code-point key text and input-method commits. Pins today's
// behaviour so a change to the typing path shows up here.

#include "mainwindow.h"
#include "config.h"
#include "editor.h"
#include "findreplace.h"
#include "typing_composer.h"
#include "typing_schemes.h"

#include <QAction>
#include <QApplication>
#include <QDir>
#include <QFile>
#include <QInputMethodEvent>
#include <QKeyEvent>
#include <QMenu>
#include <QMenuBar>
#include <QTemporaryDir>
#include <QTest>

#include <Qsci/qsciscintillabase.h>

#include <cstdio>
#include <cstdlib>
#include <functional>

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

// What the checks see of the run they are in.
struct Run {
    QString name;
    // Ends a pending composition, if the run has one (no-op otherwise).
    std::function<void()> flush = [] {};
    // Checks whose result depends on letters reaching the document one by one.
    bool lettersImmediate = true;
};

static QByteArray lbl(const Run &r, const QString &what) { return (r.name + ": " + what).toUtf8(); }

static QString shown(const QString &s) {
    QString out = s;
    out.replace(QLatin1Char('\n'), QStringLiteral("\\n"));
    return QLatin1Char('"') + out + QLatin1Char('"');
}

static void settle() {
    for (int i = 0; i < 3; ++i) QApplication::processEvents();
}

static QAction *actionNamed(MainWindow &mw, const char *name);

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

static void type(Editor *ed, const QString &text) { QTest::keyClicks(ed, text); }

static void key(Editor *ed, Qt::Key k, Qt::KeyboardModifiers m = Qt::NoModifier) {
    QTest::keyClick(ed, k, m);
}

// The caret to the line start. QScintilla's macOS keys: Home scrolls to the
// top and leaves the caret; Cmd+Left (Qt's Ctrl+Left there) is line start.
static void lineStart(Editor *ed) {
#ifdef Q_OS_MACOS
    key(ed, Qt::Key_Left, Qt::ControlModifier);
#else
    key(ed, Qt::Key_Home);
#endif
}

static void sendText(Editor *ed, const QString &text) {
    QKeyEvent press(QEvent::KeyPress, 0, Qt::NoModifier, text);
    QApplication::sendEvent(ed, &press);
    QKeyEvent release(QEvent::KeyRelease, 0, Qt::NoModifier, text);
    QApplication::sendEvent(ed, &release);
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

static void testAsciiEditing(MainWindow &mw, const Run &r) {
    std::printf("-- %s: ASCII typing, Backspace, Delete\n", qPrintable(r.name));
    Editor *ed = freshTab(mw);
    type(ed, "hello world");
    r.flush();
    EXPECT(lbl(r, "ASCII text arrives as typed " + shown(ed->text())), ed->text() == "hello world");
    key(ed, Qt::Key_Backspace);
    EXPECT(lbl(r, "Backspace removes one character " + shown(ed->text())),
           ed->text() == "hello worl");
    lineStart(ed);
    key(ed, Qt::Key_Delete);
    EXPECT(lbl(r, "Delete removes the next character " + shown(ed->text())),
           ed->text() == "ello worl");
    type(ed, "J");
    r.flush();
    EXPECT(lbl(r, "typing at line start inserts " + shown(ed->text())), ed->text() == "Jello worl");
}

static void testOvertype(MainWindow &mw, const Run &r) {
    std::printf("-- %s: overtype (Insert key)\n", qPrintable(r.name));
    Editor *ed = freshTab(mw);
    ed->setText("abcdef");
    ed->setCursorPosition(0, 0);
    key(ed, Qt::Key_Insert);
    EXPECT(lbl(r, "Insert switches to overtype"), ed->overwriteMode());
    type(ed, "XY");
    r.flush();
    EXPECT(lbl(r, "overtype replaces one character per key " + shown(ed->text())),
           ed->text() == "XYcdef");
    key(ed, Qt::Key_Insert);
    EXPECT(lbl(r, "Insert switches back to insert mode"), !ed->overwriteMode());
    type(ed, "Z");
    r.flush();
    EXPECT(lbl(r, "insert mode inserts again " + shown(ed->text())), ed->text() == "XYZcdef");
}

static void testAutoIndentAndBrackets(MainWindow &mw, const Run &r) {
    std::printf("-- %s: auto-indent and brackets\n", qPrintable(r.name));
    Editor *ed = freshTab(mw);
    ed->setText("    abc");
    ed->setCursorPosition(0, 7);
    key(ed, Qt::Key_Return);
    type(ed, "d");
    r.flush();
    EXPECT(lbl(r, "Enter keeps the indent of the line above " + shown(ed->text())),
           ed->text() == "    abc\n    d");
    // No auto-close: a bracket or quote is inserted alone.
    Editor *ed2 = freshTab(mw);
    type(ed2, "(");
    type(ed2, "\"");
    type(ed2, "[");
    r.flush();
    EXPECT(lbl(r, "brackets and quotes are not auto-closed " + shown(ed2->text())),
           ed2->text() == "(\"[");
}

static void testAutocomplete(MainWindow &mw, const Run &r) {
    if (!r.lettersImmediate) return;
    std::printf("-- %s: autocomplete popup\n", qPrintable(r.name));
    Editor *ed = freshTab(mw);
    ed->setText("alphabet\n");
    ed->setCursorPosition(1, 0);
    type(ed, "alp");
    settle();
    EXPECT(lbl(r, "the completion list opens after three letters"),
           ed->SendScintilla(QsciScintillaBase::SCI_AUTOCACTIVE) != 0);
    key(ed, Qt::Key_Return);
    settle();
    EXPECT(lbl(r, "Enter accepts the completion " + shown(ed->text())),
           ed->text() == "alphabet\nalphabet");
}

static void testUndoGrouping(MainWindow &mw, const Run &r) {
    if (!r.lettersImmediate) return;
    std::printf("-- %s: undo / redo of typed words\n", qPrintable(r.name));
    Editor *ed = freshTab(mw);
    type(ed, "one two");
    ed->undo();
    // Scintilla merges uninterrupted typing into one undo step.
    EXPECT(lbl(r, "one undo removes the uninterrupted typing " + shown(ed->text())),
           ed->text().isEmpty());
    ed->redo();
    EXPECT(lbl(r, "redo brings it back " + shown(ed->text())), ed->text() == "one two");
    lineStart(ed);
    type(ed, "!");
    EXPECT(lbl(r, "typing at another place " + shown(ed->text())), ed->text() == "!one two");
    ed->undo();
    EXPECT(lbl(r, "typing at another place is an undo step of its own " + shown(ed->text())),
           ed->text() == "one two");
}

static void testMacro(MainWindow &mw, const Run &r) {
    std::printf("-- %s: macro record and playback\n", qPrintable(r.name));
    QAction *start = actionNamed(mw, "actMacroStart");
    QAction *stop = actionNamed(mw, "actMacroStop");
    QAction *play = actionNamed(mw, "actMacroPlay");
    EXPECT(lbl(r, "the macro actions exist"), start && stop && play);
    if (!start || !stop || !play) return;
    Editor *ed = freshTab(mw);
    start->trigger();
    type(ed, "ab1 ");
    r.flush();
    stop->trigger();
    EXPECT(lbl(r, "recording leaves the typed text " + shown(ed->text())), ed->text() == "ab1 ");
    play->trigger();
    settle();
    EXPECT(lbl(r, "playback types it again " + shown(ed->text())), ed->text() == "ab1 ab1 ");
}

static void testShortcuts(MainWindow &mw, const Run &r, const QString &dir) {
    std::printf("-- %s: Ctrl shortcuts still fire\n", qPrintable(r.name));
    const QString path = dir + "/" + QString(r.name).replace(QLatin1Char(' '), QLatin1Char('-')) + "-save.txt";
    {
        QFile f(path);
        f.open(QIODevice::WriteOnly);
        f.write("seed");
    }
    mw.openFile(path);
    QApplication::setActiveWindow(&mw);
    settle();
    Editor *ed = mw.currentEditor();
    EXPECT(lbl(r, "the temp file is open"), ed && ed->filePath() == QFileInfo(path).absoluteFilePath());
    if (!ed) return;
    ed->setFocus();
    ed->setCursorPosition(0, 4);
    type(ed, "abc");
    key(ed, Qt::Key_S, Qt::ControlModifier);
    settle();
    QFile f(path);
    f.open(QIODevice::ReadOnly);
    const QByteArray disk = f.readAll();
    EXPECT(lbl(r, "Ctrl+S writes the typed word to disk (" + QString::fromUtf8(disk) + ")"),
           disk == "seedabc");
    EXPECT(lbl(r, "the tab is no longer modified"), !ed->isModified());

    auto *fd = mw.findChild<FindReplaceDialog *>();
    if (fd) fd->hide();
    key(ed, Qt::Key_F, Qt::ControlModifier);
    settle();
    fd = mw.findChild<FindReplaceDialog *>();
    EXPECT(lbl(r, "Ctrl+F opens Find"), fd && fd->isVisible());
    if (fd) fd->hide();
    settle();
}

static void testMultiCaret(MainWindow &mw, const Run &r) {
    std::printf("-- %s: multi-caret and rectangular typing\n", qPrintable(r.name));
    Editor *ed = freshTab(mw);
    ed->setText("aa\nbb\n");
    ed->SendScintilla(QsciScintillaBase::SCI_SETSELECTION, 2L, 2L);
    ed->SendScintilla(QsciScintillaBase::SCI_ADDSELECTION, 5L, 5L);
    type(ed, "x");
    r.flush();
    EXPECT(lbl(r, "typing reaches every caret " + shown(ed->text())), ed->text() == "aax\nbbx\n");

    Editor *ed2 = freshTab(mw);
    ed2->setText("aa\nbb\n");
    ed2->SendScintilla(QsciScintillaBase::SCI_SETRECTANGULARSELECTIONANCHOR, 0L);
    ed2->SendScintilla(QsciScintillaBase::SCI_SETRECTANGULARSELECTIONCARET, 3L);
    type(ed2, "z");
    r.flush();
    EXPECT(lbl(r, "typing into a rectangular selection fills each line " + shown(ed2->text())),
           ed2->text() == "zaa\nzbb\n");
}

static void testMultiCodePointKeys(MainWindow &mw, const Run &r) {
    std::printf("-- %s: Hindi and emoji as one key event's text\n", qPrintable(r.name));
    Editor *ed = freshTab(mw);
    sendText(ed, u("क्ष"));
    EXPECT(lbl(r, "a conjunct key arrives whole " + shown(ed->text())), ed->text() == u("क्ष"));
    sendText(ed, u("👍🏽"));
    EXPECT(lbl(r, "an emoji with a skin tone arrives whole " + shown(ed->text())),
           ed->text() == u("क्ष👍🏽"));
    sendText(ed, u("🇮🇳"));
    EXPECT(lbl(r, "a flag arrives whole"), ed->text() == u("क्ष👍🏽🇮🇳"));
    ed->undo();
    EXPECT(lbl(r, "undo removes the flag as one step " + shown(ed->text())),
           ed->text() == u("क्ष👍🏽"));
    sendText(ed, u("é"));
    EXPECT(lbl(r, "a single accented key is typed"), ed->text() == u("क्ष👍🏽é"));
}

static void testInputMethod(MainWindow &mw, const Run &r) {
    std::printf("-- %s: OS input method passthrough\n", qPrintable(r.name));
    Editor *ed = freshTab(mw);
    {
        QInputMethodEvent pre(u("नम"), {});
        QApplication::sendEvent(ed, &pre);
    }
    settle();
    {
        QInputMethodEvent commit;
        commit.setCommitString(u("नमस्ते"));
        QApplication::sendEvent(ed, &commit);
    }
    settle();
    EXPECT(lbl(r, "an IME commit lands as sent " + shown(ed->text())), ed->text() == u("नमस्ते"));
    type(ed, " ok");
    r.flush();
    EXPECT(lbl(r, "keys after the commit still type " + shown(ed->text())),
           ed->text() == u("नमस्ते ok"));
}

static void runAll(MainWindow &mw, const Run &r, const QString &dir) {
    testAsciiEditing(mw, r);
    testOvertype(mw, r);
    testAutoIndentAndBrackets(mw, r);
    testAutocomplete(mw, r);
    testUndoGrouping(mw, r);
    testMacro(mw, r);
    testShortcuts(mw, r, dir);
    testMultiCaret(mw, r);
    testMultiCodePointKeys(mw, r);
    testInputMethod(mw, r);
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

    npSetTypingSchemes({{"ascii", "ASCII", "ASCII", "Latn", "test", false}});
    // Physical keys type Latin in every UI language: a Hindi interface would
    // otherwise turn phonetic typing on by itself in text (test_typing_auto).
    Config::instance().typingAuto = 0;
    QTemporaryDir wd;
    MainWindow mw;
    mw.show();
    QApplication::setActiveWindow(&mw);
    settle();

    Run plain;
    plain.name = QStringLiteral("plain");
    runAll(mw, plain, wd.path());

    // The On-Screen Keyboard open in click mode leaves typing as it was.
    QAction *keyboard = actionNamed(mw, "actionOnScreenKeyboard");
    EXPECT("Tools > On-Screen Keyboard exists", keyboard != nullptr);
    if (keyboard) {
        keyboard->trigger();
        settle();
        EXPECT("the On-Screen Keyboard is open", keyboard->isChecked());
        Run withKeyboard;
        withKeyboard.name = QStringLiteral("keyboard open");
        runAll(mw, withKeyboard, wd.path());
        keyboard->trigger();
        settle();
    }

    // Phonetic typing installed (first turned on), then off again.
    mw.setTypingEnabled(true);
    mw.setTypingEnabled(false);
    TypingComposer *tc = mw.typingComposer();
    EXPECT("the composer exists after the first switch-on", tc != nullptr);
    if (!tc) return 1;
    EXPECT("and filters the current editor", tc->isAttached(mw.currentEditor()));
    Run off;
    off.name = QStringLiteral("composer off");
    runAll(mw, off, wd.path());

    // On, with a scheme that leaves every letter as typed: the same text
    // arrives, a word at a time.
    mw.setTypingEnabled(true);
    tc->setConverter([](const QString &, const QString &in, bool) { return QStringList{in}; });
    Run on;
    on.name = QStringLiteral("composer on");
    on.flush = [tc] { tc->commitPending(); };
    on.lettersImmediate = false;
    runAll(mw, on, wd.path());
    EXPECT("the composer saw the typing", tc->isEnabled());

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
