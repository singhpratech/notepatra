// SPDX-License-Identifier: GPL-3.0-or-later
//
// NpTextCommit::commit (src/text_commit.h): text typed into an editor through
// the keyboard path, one event per grapheme cluster, one undo step.

#include "editor.h"
#include "text_commit.h"

#include <QApplication>
#include <QElapsedTimer>
#include <QTemporaryDir>

#include <Qsci/qscimacro.h>
#include <Qsci/qsciscintilla.h>

#include <cstdio>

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

static QByteArray shown(const QString &what, const QString &s) {
    QString out = s;
    out.replace(QLatin1Char('\n'), QStringLiteral("\\n"));
    return (what + QStringLiteral(" \"") + out + QLatin1Char('"')).toUtf8();
}

using NpTextCommit::Path;

// Counts key presses and input-method commits, and whether they came from commit().
class EventSpy : public QObject {
public:
    int keys = 0, ime = 0, outside = 0;
    bool eventFilter(QObject *, QEvent *e) override {
        if (e->type() == QEvent::KeyPress) {
            ++keys;
            if (!NpTextCommit::inProgress()) ++outside;
        } else if (e->type() == QEvent::InputMethod) {
            ++ime;
            if (!NpTextCommit::inProgress()) ++outside;
        }
        return false;
    }
};

// A widget that drops every key and input-method event.
class DeafEditor : public QsciScintilla {
protected:
    void keyPressEvent(QKeyEvent *e) override { e->accept(); }
    void inputMethodEvent(QInputMethodEvent *e) override { e->accept(); }
};

static void testEditorPath() {
    std::printf("-- Editor: key events per cluster, one undo step\n");
    Editor ed;
    EventSpy spy;
    ed.installEventFilter(&spy);
    const QString word = u("नमस्ते दुनिया");
    const Path p = NpTextCommit::commit(&ed, word);
    EXPECT(shown("the text arrives", ed.text()), ed.text() == word);
    EXPECT("it went through key events", p == Path::KeyEvents);
    // न म स्ते (स्ते is one cluster: स + ् + त + े) space द ु... : 1-cp clusters are keys.
    EXPECT(QByteArray("one-code-point clusters are key presses (") + QByteArray::number(spy.keys) + ")",
           spy.keys > 0);
    EXPECT(QByteArray("longer clusters are input-method commits (") + QByteArray::number(spy.ime) + ")",
           spy.ime > 0);
    EXPECT("every event was flagged as a commit", spy.outside == 0);
    EXPECT("inProgress() is false afterwards", !NpTextCommit::inProgress());
    NpTextCommit::commit(&ed, u(" काम"));
    ed.undo();
    EXPECT(shown("undo removes the last commit only", ed.text()), ed.text() == word);
    ed.undo();
    EXPECT(shown("a second undo removes the first", ed.text()), ed.text().isEmpty());
    ed.redo();
    EXPECT(shown("redo restores a commit whole", ed.text()), ed.text() == word);
}

static void testAscii() {
    std::printf("-- Editor: ASCII, newline and tab\n");
    Editor ed;
    ed.setText("    abc");
    ed.setCursorPosition(0, 7);
    NpTextCommit::commit(&ed, QStringLiteral("\nx"));
    EXPECT(shown("a newline auto-indents like Enter", ed.text()), ed.text() == "    abc\n    x");
    Editor ed2;
    NpTextCommit::commit(&ed2, QStringLiteral("a(b)\"c\" 1;"));
    EXPECT(shown("ASCII punctuation is typed as is", ed2.text()), ed2.text() == "a(b)\"c\" 1;");
}

static void testOvertype() {
    std::printf("-- Editor: overtype\n");
    Editor ed;
    ed.setText("abcdef");
    ed.setCursorPosition(0, 0);
    ed.setOverwriteMode(true);
    NpTextCommit::commit(&ed, QStringLiteral("XY"));
    EXPECT(shown("ASCII overwrites one character per key", ed.text()), ed.text() == "XYcdef");
    // काम is three code points (क ा म), two clusters; each code point
    // overwrites one character, as typing it with an OS input method does.
    NpTextCommit::commit(&ed, u("काम"));
    EXPECT(shown("Hindi overwrites one character per code point", ed.text()),
           ed.text() == u("XYकामf"));
    ed.undo();
    EXPECT(shown("undo puts the overwritten text back", ed.text()), ed.text() == "XYcdef");
}

static void testMultiCaret() {
    std::printf("-- Editor: every caret, rectangular selection\n");
    Editor ed;
    ed.setText("aa\nbb\n");
    ed.SendScintilla(QsciScintillaBase::SCI_SETSELECTION, 2L, 2L);
    ed.SendScintilla(QsciScintillaBase::SCI_ADDSELECTION, 5L, 5L);
    NpTextCommit::commit(&ed, u("कि"));
    EXPECT(shown("a cluster reaches every caret", ed.text()), ed.text() == u("aaकि\nbbकि\n"));
    NpTextCommit::commit(&ed, u("x"));
    EXPECT(shown("a key reaches every caret", ed.text()), ed.text() == u("aaकिx\nbbकिx\n"));
    Editor ed2;
    ed2.setText("aa\nbb\n");
    ed2.SendScintilla(QsciScintillaBase::SCI_SETRECTANGULARSELECTIONANCHOR, 0L);
    ed2.SendScintilla(QsciScintillaBase::SCI_SETRECTANGULARSELECTIONCARET, 3L);
    NpTextCommit::commit(&ed2, u("म"));
    EXPECT(shown("a rectangular selection gets it on each line", ed2.text()),
           ed2.text() == u("मaa\nमbb\n"));
}

static void testMacro() {
    std::printf("-- Editor: macro recording\n");
    Editor ed;
    QsciMacro macro(&ed);
    macro.startRecording();
    NpTextCommit::commit(&ed, u("नमस्ते 👍🏽 ok"));
    macro.endRecording();
    ed.setCursorPosition(0, int(ed.text().toUtf8().size()));
    ed.SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    macro.play();
    EXPECT(shown("playback types the commit again", ed.text()),
           ed.text() == u("नमस्ते 👍🏽 okनमस्ते 👍🏽 ok"));
}

static void testReadOnlyAndEmpty() {
    std::printf("-- read-only and empty\n");
    Editor ed;
    ed.setText("keep");
    ed.setReadOnly(true);
    EXPECT("a read-only editor takes nothing",
           NpTextCommit::commit(&ed, u("x")) == Path::None && ed.text() == "keep");
    ed.setReadOnly(false);
    EXPECT("empty text does nothing", NpTextCommit::commit(&ed, QString()) == Path::None);
    EXPECT("a null editor does nothing", NpTextCommit::commit(nullptr, u("x")) == Path::None);
}

static void testFallback() {
    std::printf("-- a widget that ignores keys: SCI_REPLACESEL\n");
    DeafEditor ed;
    const Path p = NpTextCommit::commit(&ed, u("काम a😀"));
    EXPECT(shown("the text still arrives", ed.text()), ed.text() == u("काम a😀"));
    EXPECT("the fallback path is reported", p == Path::ReplaceSel);
    ed.undo();
    EXPECT(shown("and it is one undo step", ed.text()), ed.text().isEmpty());
}

static void testPlainQScintilla() {
    std::printf("-- plain QsciScintilla (no Editor fixes)\n");
    QsciScintilla sci;
    sci.SendScintilla(QsciScintillaBase::SCI_SETCODEPAGE, 65001L);
    const Path p = NpTextCommit::commit(&sci, u("👍🏽 क्ष é"));
    EXPECT(shown("multi-code-point clusters do not abort", sci.text()), sci.text() == u("👍🏽 क्ष é"));
    EXPECT("and use the event path", p == Path::KeyEvents);
}

// Long text (a paste, a long entry) goes in with one insert: linear, still one undo step.
static void testLongText() {
    std::printf("-- long text: one insert\n");
    Editor ed;
    ed.setText(QStringLiteral("ab"));
    ed.SendScintilla(QsciScintillaBase::SCI_GOTOPOS, 1L);
    QString text;
    for (int i = 0; i < 2000; ++i) text += (i % 3 == 0) ? u("क") : QStringLiteral("x");
    QElapsedTimer t;
    t.start();
    const Path path = NpTextCommit::commit(&ed, text);
    const qint64 ms = t.elapsed();
    EXPECT("2,000 characters take the one-insert path", path == Path::Insert);
    EXPECT(QByteArray("2,000 characters in under 50 ms (") + QByteArray::number(ms) + " ms)", ms < 50);
    EXPECT("inserted at the caret", ed.text() == QStringLiteral("a") + text + QStringLiteral("b"));
    ed.undo();
    EXPECT(shown(QStringLiteral("one undo step"), ed.text()), ed.text() == QStringLiteral("ab"));

    // Overtype replaces as many characters as were typed, up to the line end.
    ed.setText(QStringLiteral("0123456789\nnext"));
    ed.SendScintilla(QsciScintillaBase::SCI_GOTOPOS, 2L);
    ed.setOverwriteMode(true);
    NpTextCommit::commit(&ed, QString(70, QLatin1Char('y')));
    EXPECT(shown(QStringLiteral("overtype stops at the line end"), ed.text()),
           ed.text() == QStringLiteral("01") + QString(70, QLatin1Char('y')) + QStringLiteral("\nnext"));
    ed.setOverwriteMode(false);

    // Line endings follow the document.
    ed.setText(QString());
    ed.setEolMode(QsciScintilla::EolWindows);
    NpTextCommit::commit(&ed, QString(40, QLatin1Char('a')) + QStringLiteral("\n") + QString(40, QLatin1Char('b')));
    EXPECT("a newline becomes the document's CRLF", ed.text().contains(QStringLiteral("a\r\nb")));
    ed.setEolMode(QsciScintilla::EolUnix);

    // A macro records it.
    ed.setText(QString());
    QsciMacro macro(&ed);
    macro.startRecording();
    NpTextCommit::commit(&ed, QString(100, QLatin1Char('m')));
    macro.endRecording();
    ed.setText(QString());
    macro.play();
    EXPECT("a macro plays it back", ed.text() == QString(100, QLatin1Char('m')));

    // Short text keeps the key path (auto-indent and the rest).
    ed.setText(QString());
    EXPECT("short text still types key by key", NpTextCommit::commit(&ed, QStringLiteral("abc")) == Path::KeyEvents);
}

int main(int argc, char *argv[]) {
    QTemporaryDir cfg;
    qputenv("HOME", cfg.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", cfg.path().toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", cfg.path().toUtf8());
    qputenv("USERPROFILE", cfg.path().toUtf8());
#endif
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM")) qputenv("QT_QPA_PLATFORM", "offscreen");
    setvbuf(stdout, nullptr, _IONBF, 0);
    QApplication app(argc, argv);

    testEditorPath();
    testAscii();
    testOvertype();
    testMultiCaret();
    testMacro();
    testReadOnlyAndEmpty();
    testFallback();
    testPlainQScintilla();
    testLongText();

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
