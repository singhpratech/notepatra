// Regression test: the built-in terminal and non-ASCII output.
//
// 1. A read can end inside a UTF-8 character or inside an ANSI escape
//    sequence. Each chunk used to be decoded on its own, so a Hindi letter
//    split across two reads became U+FFFD and a split colour code was
//    dropped or printed. TerminalStreamDecoder (src/terminal_stream.h) keeps
//    both across reads; the widget section drives a real shell that sleeps
//    between the two halves so the split happens in the running app.
// 2. The command line's hint shows whole or moves to the tooltip, decided at
//    the width the terminal is shown at, never one it had while hidden.

#include "terminal.h"
#include <QTextDocument>
#include "terminal_cd.h"
#include "terminal_stream.h"

#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QLineEdit>
#include <QTemporaryDir>
#include <QTextEdit>
#include <cstdio>

static int g_fail = 0;
static int g_pass = 0;
#define CHECK(cond, msg)                                                                           \
    do {                                                                                           \
        if (cond) {                                                                                \
            ++g_pass;                                                                              \
        } else {                                                                                   \
            ++g_fail;                                                                              \
            std::fprintf(stderr, "FAIL: %s (line %d)\n", msg, __LINE__);                           \
        }                                                                                          \
    } while (0)

static const QString kHindi = QString::fromUtf8("नमस्ते दुनिया हिन्दी");
static const QChar kRepl(QChar::ReplacementCharacter);

static void testDecoderSplitsEveryByte() {
    const QByteArray bytes = ("\x1b[31m" + kHindi + "\x1b[0m\n").toUtf8();
    for (int cut = 0; cut <= bytes.size(); ++cut) {
        TerminalStreamDecoder d;
        QString out = d.feed(bytes.left(cut));
        out += d.feed(bytes.mid(cut));
        out += d.finish();
        CHECK(out == QString::fromUtf8(bytes),
              qPrintable(QString("decoder round-trips the stream cut at byte %1").arg(cut)));
    }
    // Byte by byte.
    TerminalStreamDecoder d;
    QString out;
    for (char c : bytes) out += d.feed(QByteArray(1, c));
    out += d.finish();
    CHECK(out == QString::fromUtf8(bytes), "decoder round-trips one byte per read");
}

static void testDecoderHoldsOnlyWhatItMust() {
    TerminalStreamDecoder d;
    CHECK(d.feed("plain ascii\n") == "plain ascii\n", "ASCII passes straight through");
    CHECK(d.feed("a\x1b") == "a", "a trailing ESC is held");
    CHECK(d.feed("[1") == "", "ESC [ digits without a final letter is held");
    CHECK(d.feed("mB") == "\x1b[1mB", "held escape is released with its final letter");
    // A complete escape at the end is not held.
    CHECK(d.feed("x\x1b[0m") == "x\x1b[0m", "a complete escape is not held");
    // A CSI ends with any byte 0x40-0x7E, not only a letter: ESC[2~ (a
    // key / bracketed-paste code) is complete, so what follows is not held.
    CHECK(d.feed("\x1b[2~123\n") == "\x1b[2~123\n", "ESC[2~ is complete; following text is emitted at once");
    CHECK(d.feed("\x1b[200~x") == "\x1b[200~x", "ESC[200~ is complete");
    CHECK(d.feed("y\x1b[1;2") == "y", "parameters without a final byte are still held");
    CHECK(d.feed("@z") == "\x1b[1;2@z", "'@' is a final byte");
    CHECK(d.feed("\x1b[1\n") == "\x1b[1\n", "a newline inside parameters is not a CSI being cut");
    // ESC followed by something other than '[' is not held.
    CHECK(d.feed("\x1b]0;t") == "\x1b]0;t", "non-CSI escape is not held");
    // A runaway ESC [ with no final letter is let through after 64 chars.
    const QByteArray runaway = "\x1b[" + QByteArray(80, '1');
    CHECK(!d.feed(runaway).isEmpty(), "a runaway escape is not held forever");
    // A character cut at the very end of the stream becomes U+FFFD once.
    TerminalStreamDecoder e;
    const QByteArray ha = QString::fromUtf8("ह").toUtf8();
    CHECK(e.feed(ha.left(2)) == "", "first two bytes of a three-byte letter wait");
    const QString tail = e.finish();
    CHECK(tail == QString(kRepl), "an unfinished character at end of stream is one U+FFFD");
    // finish() resets: the next command starts clean.
    CHECK(e.feed(ha) == QString::fromUtf8("ह"), "decoder is reusable after finish()");
    // Invalid input still decodes to U+FFFD, not silently dropped.
    TerminalStreamDecoder f;
    QString bad = f.feed(QByteArray("\xff" "ok", 3)) + f.finish();
    CHECK(bad == QString(kRepl) + "ok", "invalid byte becomes U+FFFD");
}

#ifndef Q_OS_WIN
// The terminal's own lines in the running UI language, as plain text.
static const char kExitLine[] = "<br><span style='color:#808080;'>[exit %1]</span><br>";
static const char kNoDirLine[] = "<span style='color:#F44747;'>cd: %1: No such directory</span>";
// The text before (or after) where its %1 goes: "[exit ", ": No such directory".
static QString shownText(const char *source, bool after = false) {
    QTextDocument doc;
    doc.setHtml(QCoreApplication::translate("TerminalWidget", source).arg(QChar(0xE000)));
    const QString t = doc.toPlainText().trimmed();
    const int at = t.indexOf(QChar(0xE000));
    return after ? t.mid(at + 1) : t.left(at);
}

static bool waitForExit(QTextEdit *out, int ms) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        QApplication::processEvents(QEventLoop::AllEvents, 50);
        if (out->toPlainText().contains(shownText(kExitLine))) return true;
    }
    return false;
}

static void testWidgetSplitReads() {
    TerminalWidget term;
    auto *out = term.findChild<QTextEdit *>();
    CHECK(out != nullptr, "terminal has an output view");
    if (!out) return;

    // Each printf is a separate write; the sleep makes the app see two reads.
    // \340\244 \271 = U+0939 (ह) split after its second byte. \033[3 + 1m =
    // a red SGR split inside its parameters.
    term.runCommand("printf 'A\\340\\244'; sleep 0.4; printf '\\271B\\n'; "
                    "printf '\\033[3'; sleep 0.4; printf '1mRED\\033[0m done\\n'");
    CHECK(waitForExit(out, 15000), "command finished");
    const QString text = out->toPlainText();
    CHECK(text.contains(QString::fromUtf8("AहB")), "a letter split across reads is intact");
    CHECK(!text.contains(kRepl), "no U+FFFD in the output");
    // The echoed command line contains the escape too, so look at whole lines.
    const QStringList lines = text.split('\n');
    CHECK(lines.contains(QString::fromUtf8("AहB")), "the split letter's line is exact");
    CHECK(lines.contains("RED done"), "a split escape leaves exactly the text after it");
    CHECK(out->toHtml().contains("#f14c4c", Qt::CaseInsensitive),
          "the split colour code is applied");
    if (g_fail) std::fprintf(stderr, "output was: %s\n", qPrintable(text));
}

// A CSI ends at its final byte (0x40-0x7E), not at the next letter: the
// text after ESC[2~ or ESC[1@ is shown, not swallowed.
static void testWidgetNonLetterCsiFinal() {
    TerminalWidget term;
    auto *out = term.findChild<QTextEdit *>();
    if (!out) return;
    term.runCommand("printf 'x\\033[2~123\\nabc\\n'; printf 'y\\033[1@456\\n'; "
                    "printf '\\033[1\\nkeep\\n'");
    CHECK(waitForExit(out, 15000), "CSI command finished");
    const QStringList lines = out->toPlainText().split('\n');
    CHECK(lines.contains("x123"), "ESC[2~: the digits after it are shown");
    CHECK(lines.contains("abc"), "ESC[2~: the next line is whole");
    CHECK(lines.contains("y456"), "ESC[1@: the text after it is shown");
    CHECK(lines.contains("keep"), "a broken CSI (newline in params) does not eat the next line");
    if (g_fail) std::fprintf(stderr, "output was: %s\n", qPrintable(out->toPlainText()));
}
#endif

// The terminal runs `cd` itself, so it must strip the quoting a shell would.
static void testCdTargetUnquoting() {
    const QString hi = QString::fromUtf8("नया फ़ोल्डर");
    CHECK(terminalCdTarget(QString::fromUtf8("\"नया फ़ोल्डर\""), true) == hi, "cd \"...\" (sh)");
    CHECK(terminalCdTarget(QString::fromUtf8("'नया फ़ोल्डर'"), true) == hi, "cd '...' (sh)");
    CHECK(terminalCdTarget(QString::fromUtf8("नया\\ फ़ोल्डर"), true) == hi, "cd a\\ b (sh)");
    CHECK(terminalCdTarget(QString::fromUtf8("\"a\\\"b\""), true) == "a\"b", "escaped quote inside \"...\"");
    CHECK(terminalCdTarget("'a\\b'", true) == "a\\b", "backslash literal inside '...'");
    CHECK(terminalCdTarget("plain/dir", true) == "plain/dir", "ASCII path unchanged");
    CHECK(terminalCdTarget(QString::fromUtf8("दस्तावेज़/रिपोर्ट"), true) ==
              QString::fromUtf8("दस्तावेज़/रिपोर्ट"), "unquoted Hindi path unchanged");
    CHECK(terminalCdTarget("\"C:\\Users\\a b\"", false) == "C:\\Users\\a b",
          "Windows: quotes removed, backslashes kept");
    CHECK(terminalCdTarget("C:\\x\\y", false) == "C:\\x\\y", "Windows: plain path unchanged");
}

static void testWidgetCdIntoQuotedFolder() {
    QTemporaryDir tmp;
    const QString hi = QString::fromUtf8("नया फ़ोल्डर");
    QDir(tmp.path()).mkpath(hi + "/" + QString::fromUtf8("भीतर"));
    QDir(tmp.path()).mkpath("plain dir");
    TerminalWidget term;
    auto *out = term.findChild<QTextEdit *>();
    if (!out) return;
    const QString hiPath = QDir(tmp.path() + "/" + hi).canonicalPath();
    auto cdLands = [&](const QString &cmd, const QString &want) {
        term.setWorkingDirectory(tmp.path());
        out->clear();
        term.runCommand(cmd);
        const QString text = out->toPlainText();
        return !text.contains("No such directory") && text.split('\n').contains(want);
    };
    CHECK(cdLands(QString::fromUtf8("cd \"नया फ़ोल्डर\""), hiPath), "cd \"<Hindi folder>\" enters it");
#ifndef Q_OS_WIN
    CHECK(cdLands(QString::fromUtf8("cd 'नया फ़ोल्डर'"), hiPath), "cd '<Hindi folder>' enters it");
    CHECK(cdLands(QString::fromUtf8("cd नया\\ फ़ोल्डर"), hiPath), "cd <Hindi>\\ <folder> enters it");
    CHECK(cdLands(QString::fromUtf8("cd \"नया फ़ोल्डर\"/भीतर"),
                  QDir(hiPath + QString::fromUtf8("/भीतर")).canonicalPath()),
          "cd \"<Hindi>\"/<sub> enters the subfolder");
#endif
    CHECK(cdLands("cd \"plain dir\"", QDir(tmp.path() + "/plain dir").canonicalPath()),
          "cd \"plain dir\" (ASCII) enters it");
#ifndef Q_OS_WIN
    term.setWorkingDirectory(tmp.path());
    out->clear();
    term.runCommand(QString::fromUtf8("cd \"नहीं है\""));
    CHECK(out->toPlainText().contains(shownText(kNoDirLine, true)),
          "a missing folder is still an error");
#endif
}

static void settle() {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < 150)
        QApplication::processEvents(QEventLoop::AllEvents, 10);
}

static void testHintFitsTheShownWidth() {
    TerminalWidget term;
    term.setWorkingDirectory(QDir::rootPath());
    auto *in = term.findChild<QLineEdit *>();
    CHECK(in, "the terminal has a command line");
    if (!in) return;
    if (in->fontMetrics().horizontalAdvance(QLatin1Char('x')) <= 0) {
        std::printf("  (no font metrics here: hint placement not checked)\n");
        return;
    }
    auto inBox = [&]() { return !in->placeholderText().isEmpty() && in->toolTip().isEmpty(); };
    auto inTip = [&]() { return in->placeholderText().isEmpty() && !in->toolTip().isEmpty(); };
    term.resize(1200, 300);
    term.show();
    settle();
    CHECK(inBox(), "wide: the hint is in the command line");
    term.resize(240, 300);
    settle();
    CHECK(inTip(), "narrow: the hint moves to the tooltip");
    term.hide();
    settle();
    CHECK(inBox(), "hidden: the hint waits in the command line, whatever width it last had");
    term.show();
    settle();
    CHECK(inTip(), "shown again at the same narrow width: back in the tooltip");
    term.hide();
    term.resize(1200, 300);
    term.show();
    settle();
    CHECK(inBox(), "widened while hidden: in the command line once shown");
    term.hide();
    term.resize(240, 300);
    term.show();
    settle();
    CHECK(inTip(), "narrowed while hidden: in the tooltip once shown");
}

int main(int argc, char **argv) {
    // The terminal runs $SHELL; pin it so the test does not depend on the
    // developer's login shell.
    qputenv("SHELL", "/bin/sh");
    QApplication app(argc, argv);

    testDecoderSplitsEveryByte();
    testDecoderHoldsOnlyWhatItMust();
    testCdTargetUnquoting();
    testWidgetCdIntoQuotedFolder();
    testHintFitsTheShownWidth();
#ifndef Q_OS_WIN
    testWidgetSplitReads();
    testWidgetNonLetterCsiFinal();
#endif

    std::printf("test_terminal_unicode: %d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
