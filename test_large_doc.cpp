// SPDX-License-Identifier: GPL-3.0-or-later
//
// Big documents in one editor (v0.1.141): opening and typing stay fast and
// memory stays near the file size, whatever the settings say.
//
// Before: a 30 MB CSV took 34 s to open with word wrap on (every line was
// laid out during setText), the 50 MB "large file" gate ran only after that,
// Zoom/Preferences turned wrap and word completion back on for big tabs, the
// lexer styled a whole file right after loading it, QScintilla's word
// completion read the whole document on every key, and loading kept about
// nine times the file size in memory at once.
//
// Fixtures are written at runtime just over each limit in large_doc.h.

#include "editor.h"
#include "config.h"
#include "large_doc.h"
#include "rustbridge.h"
#include "test_sanitizer.h"

#include <QApplication>
#include <QClipboard>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QPushButton>
#include <QTemporaryDir>
#include <QTest>

#include <Qsci/qscilexer.h>
#include <Qsci/qsciscintilla.h>

#include <algorithm>
#include <cstdio>
#include <vector>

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
        std::fflush(stdout);                                                                       \
    } while (0)

static QByteArray num(double v) { return QByteArray::number(v, 'f', 1); }

static QTemporaryDir *g_dir = nullptr;
static constexpr qint64 MiB = NpLargeDoc::kMiB;

// A CSV of about `bytes` bytes, written in pieces (the test's own memory
// must not grow with the fixture).
static QString writeCsv(const QString &name, qint64 bytes, const char *eol = "\n") {
    const QString path = g_dir->filePath(name);
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return QString();
    QByteArray chunk;
    qint64 row = 0, written = 0;
    while (written < bytes) {
        chunk.clear();
        while (chunk.size() < 256 * 1024) {
            chunk += QByteArray::number(row) + ",lorem ipsum dolor,sit amet," +
                     QByteArray::number(row * 7 % 1000) + ",consectetur adipiscing" + eol;
            ++row;
        }
        f.write(chunk);
        written += chunk.size();
    }
    return path;
}

static QString writeCode(const QString &name, qint64 bytes) {
    const QString path = g_dir->filePath(name);
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return QString();
    qint64 written = 0, n = 0;
    while (written < bytes) {
        const QByteArray fn = "int function_" + QByteArray::number(n++) +
                              "(int a, int b) {\n    // add them\n    return a + b * 2;\n}\n\n";
        f.write(fn);
        written += fn.size();
    }
    return path;
}

static void setCfg(bool on) {
    auto &cfg = Config::instance();
    cfg.wordWrap = on;
    cfg.autoComplete = on;
    cfg.autoCompleteThreshold = 3;
    cfg.showIndentGuides = on;
    cfg.showEdge = on;
    cfg.edgeColumn = 80;
}

static long sci(Editor &e, unsigned int msg, unsigned long w = 0, long l = 0) {
    return e.SendScintilla(msg, w, l);
}

// QScintilla's own word completion (AcsAll / AcsDocument) reads the whole
// document on every key; the editor's bounded completion may stay on.
static bool noWholeDocumentScan(Editor &e) {
    return e.autoCompletionSource() != QsciScintilla::AcsAll &&
           e.autoCompletionSource() != QsciScintilla::AcsDocument;
}

// Heavy features are all off, the caret is at the top.
static void expectLargeState(Editor &e, const QByteArray &what) {
    EXPECT(what + ": word wrap off", e.wrapMode() == QsciScintilla::WrapNone);
    EXPECT(what + ": no whole-document word scan", noWholeDocumentScan(e));
    EXPECT(what + ": indent guides off", !e.indentationGuides());
    EXPECT(what + ": edge line off", e.edgeMode() == QsciScintilla::EdgeNone);
    EXPECT(what + ": brace matching off", e.braceMatching() == QsciScintilla::NoBraceMatch);
    EXPECT(what + ": no lexer", e.lexer() == nullptr);
}

static void testStateAfterLoad() {
    std::printf("-- large file: heavy features off after open, Zoom and Preferences\n");
    setCfg(true);
    const QString big = writeCsv("big.csv", NpLargeDoc::kLargeDocBytes + MiB);
    Editor e;
    e.resize(900, 600);
    e.show();
    QString err;
    EXPECT("the file opens", e.loadFile(big, &err));
    expectLargeState(e, "after open");
    EXPECT("caret at the start", sci(e, QsciScintillaBase::SCI_GETCURRENTPOS) == 0);
    EXPECT("scrolled to the top", sci(e, QsciScintillaBase::SCI_GETFIRSTVISIBLELINE) == 0);
    EXPECT("not modified", !e.isModified());
    EXPECT("undo is empty", !e.isUndoAvailable());
    EXPECT("whole file is there",
           sci(e, QsciScintillaBase::SCI_GETLENGTH) == QFileInfo(big).size());

    e.applyConfig();  // Preferences OK / applyConfigEverywhere
    expectLargeState(e, "after applyConfig");
    e.zoomInPersistent();
    expectLargeState(e, "after zoom in");
    e.zoomResetPersistent();
    e.applyTheme(QStringLiteral("Dark"));
    expectLargeState(e, "after a theme change");
    e.setText(QStringLiteral("small now"));
    EXPECT("a small text turns wrap back on", e.wrapMode() == QsciScintilla::WrapWord);
    EXPECT("and word completion", e.autoCompletionSource() == QsciScintilla::AcsAll);
    QFile::remove(big);
}

static void testMiddleSizes() {
    std::printf("-- medium files: lexer kept, wrap and word completion off\n");
    setCfg(true);
    const QString mid = writeCode("mid.cpp", NpLargeDoc::kWrapMaxBytes + MiB);
    Editor e;
    e.resize(900, 600);
    e.show();
    EXPECT("medium file opens", e.loadFile(mid));
    EXPECT("medium: C++ lexer", e.lexer() && QByteArray(e.lexer()->language()) == "C++");
    EXPECT("medium: wrap off", e.wrapMode() == QsciScintilla::WrapNone);
    EXPECT("medium: no whole-document word scan", noWholeDocumentScan(e));
    EXPECT("medium: brace matching on", e.braceMatching() != QsciScintilla::NoBraceMatch);
    EXPECT("medium: indent guides as configured", e.indentationGuides());
    e.applyConfig();
    EXPECT("medium after applyConfig: wrap still off", e.wrapMode() == QsciScintilla::WrapNone);
    EXPECT("medium after applyConfig: still no whole-document word scan", noWholeDocumentScan(e));

    const QString small = writeCode("small.cpp", MiB / 2);
    Editor s;
    EXPECT("small file opens", s.loadFile(small));
    EXPECT("small: wrap as configured", s.wrapMode() == QsciScintilla::WrapWord);
    EXPECT("small: word completion as configured",
           s.autoCompletionSource() == QsciScintilla::AcsAll);
    QFile::remove(mid);
    QFile::remove(small);
}

static void testSetTextPath() {
    std::printf("-- setText (session restore, MCP new tab) of a large text\n");
    setCfg(true);
    Editor e;
    e.resize(900, 600);
    e.show();
    const QString line = QStringLiteral("abc,def,ghi,jkl,mno,pqr\n");
    QString big;
    big.reserve(int(NpLargeDoc::kLargeDocBytes + MiB));
    while (big.size() < NpLargeDoc::kLargeDocBytes + MiB) big += line;
    e.setText(big);
    expectLargeState(e, "after setText");
    EXPECT("setText: caret at the start", sci(e, QsciScintillaBase::SCI_GETCURRENTPOS) == 0);
    EXPECT("setText: text arrives whole", e.length() == big.size());
    EXPECT("setText: undo is empty", !e.isUndoAvailable());
    // A big paste into a small document re-checks the limits.
    Editor p;
    p.setText(QStringLiteral("x"));
    EXPECT("small untitled: wrap on", p.wrapMode() == QsciScintilla::WrapWord);
    p.SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    p.insert(big);
    EXPECT("after a large paste: wrap off", p.wrapMode() == QsciScintilla::WrapNone);
    EXPECT("after a large paste: no whole-document word scan", noWholeDocumentScan(p));
    // Replacing text already in a buffer (an MCP merge resolution does this)
    // is an edit as before: the change-history margin marks its lines. Only
    // a fresh buffer takes the bulk path, which starts with no history.
    Editor m;
    m.setText(QStringLiteral("before\n"));
    QString wide;
    while (wide.size() < 200 * 1024) wide += QString(400, QLatin1Char('w')) + QLatin1Char('\n');
    m.setText(wide);
    EXPECT("replacing a buffer with 200 KB: text arrives whole", m.text() == wide);
    EXPECT("replacing a buffer with 200 KB: its lines are marked changed",
           m.modifiedLineCount() > 0);
    Editor f;
    f.setText(wide);
    EXPECT("a fresh buffer with 200 KB: no change history", f.modifiedLineCount() == 0);
}

// Counts setLexer calls (QsciScintilla::setLexer is virtual) and the text
// length each one found: a lexer set on loaded text styles all of it.
class CountingEditor : public Editor {
public:
    int lexerSets = 0;
    long lengthAtSet = -1;
    void setLexer(QsciLexer *lexer) override {
        ++lexerSets;
        lengthAtSet = long(SendScintilla(SCI_GETLENGTH));
        Editor::setLexer(lexer);
    }
};

static void testLexerOnce() {
    std::printf("-- the lexer is set once, before the text, and styles lazily\n");
    setCfg(false);
    const QString code = writeCode("code5.cpp", 5 * MiB);
    CountingEditor e;
    e.lexerSets = 0;
    QElapsedTimer t;
    t.start();
    EXPECT("5 MB C++ file opens", e.loadFile(code));
    const qint64 ms = t.elapsed();
    std::printf("     open took %lld ms, setLexer x%d\n", (long long)ms, e.lexerSets);
    EXPECT("setLexer ran at most once (" + QByteArray::number(e.lexerSets) + ")", e.lexerSets <= 1);
    EXPECT("the lexer was set on the empty document, before the text (length then " +
               QByteArray::number(qint64(e.lengthAtSet)) + ")",
           e.lengthAtSet == 0);
    EXPECT("C++ lexer set", e.lexer() && QByteArray(e.lexer()->language()) == "C++");
    const long styled = sci(e, QsciScintillaBase::SCI_GETENDSTYLED);
    EXPECT("nothing styled before it is shown (end styled " + QByteArray::number(qint64(styled)) + ")",
           styled < 64 * 1024);
    QFile::remove(code);
}

static void testWrapRatio() {
    std::printf("-- opening with word wrap on costs about the same as off\n");
    const QString big = writeCsv("ratio.csv", NpLargeDoc::kLargeDocBytes + MiB);
    auto openCost = [&](bool wrap) {
        setCfg(false);
        Config::instance().wordWrap = wrap;
        Editor e;
        e.resize(900, 600);
        e.show();
        QApplication::processEvents();
        QElapsedTimer t;
        t.start();
        e.loadFile(big);
        QApplication::processEvents();
        e.SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);  // Ctrl+End
        QApplication::processEvents();
        return qMax<qint64>(1, t.elapsed());
    };
    openCost(false);  // warm the page cache
    const qint64 off = openCost(false);
    const qint64 on = openCost(true);
    std::printf("     wrap off %lld ms, wrap on %lld ms\n", (long long)off, (long long)on);
    EXPECT("wrap on / wrap off < 3 (" + num(double(on) / off) + ")", on < 3 * off);
    QFile::remove(big);
}

static double medianMs(std::vector<double> v) {
    std::sort(v.begin(), v.end());
    return v.empty() ? 0 : v[v.size() / 2];
}

static std::vector<double> typeKeys(Editor &e, const QString &keys) {
    std::vector<double> ms;
    for (const QChar c : keys) {
        QElapsedTimer t;
        t.start();
        QTest::keyClick(&e, c.toLatin1());
        QApplication::processEvents();
        ms.push_back(t.nsecsElapsed() / 1e6);
    }
    return ms;
}

static void testTypingCost() {
    std::printf("-- typing does not read the whole document per key\n");
    setCfg(true);  // word completion on, threshold 3
    const QString five = writeCsv("five.csv", 5 * MiB);
    {
        Editor e;
        e.resize(900, 600);
        e.show();
        e.loadFile(five);
        EXPECT("5 MB: QScintilla's whole-document completion is off", noWholeDocumentScan(e));
        e.SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
        e.setFocus();
        const qint64 before = e.completionStats().bytesRead;
        typeKeys(e, QStringLiteral("lorem ipsum dolor si"));
        const qint64 read = e.completionStats().bytesRead - before;
        EXPECT("20 keys at the end of 5 MB read " + QByteArray::number(read) + " bytes (< 64 KB)",
               read < 64 * 1024);
        // Explicit Ctrl+Space completion is size-gated too.
        QElapsedTimer t;
        t.start();
        e.autoCompleteFromAll();
        EXPECT("Ctrl+Space on 5 MB returns at once (" + QByteArray::number(t.elapsed()) + " ms)",
               t.elapsed() < 30);
        e.SendScintilla(QsciScintillaBase::SCI_AUTOCCANCEL);
    }
    // Near the start of a 17 MB document a key costs what it costs in a
    // small one (whole-document work per key would show here).
    const QString big = writeCsv("type17.csv", NpLargeDoc::kLargeDocBytes + MiB);
    const QString small = writeCsv("type100k.csv", 100 * 1024);
    auto perKey = [&](const QString &path) {
        Editor e;
        e.resize(900, 600);
        e.show();
        e.loadFile(path);
        e.setFocus();
        typeKeys(e, QStringLiteral("warm"));
        return medianMs(typeKeys(e, QStringLiteral("lorem ipsum dolor sit amet consectetur adipis")));
    };
    const double s = perKey(small), b = perKey(big);
    std::printf("     median per key: 100 KB %.2f ms, 17 MB %.2f ms\n", s, b);
    EXPECT("17 MB per key (" + num(b) + " ms) <= max(3 x 100 KB, 8 ms)", b <= qMax(3 * s, 8.0));
    QFile::remove(five);
    QFile::remove(big);
    QFile::remove(small);
}

static QByteArray fileBytes(const QString &path) {
    QFile f(path);
    return f.open(QIODevice::ReadOnly) ? f.readAll() : QByteArray();
}

static bool writeBytes(const QString &path, const QByteArray &b) {
    QFile f(path);
    return f.open(QIODevice::WriteOnly | QIODevice::Truncate) && f.write(b) == b.size();
}

static qint64 longestDisplayLine(Editor &e) {
    qint64 best = 0;
    const int lines = e.lines();
    for (int i = 0; i < lines; ++i) best = qMax<qint64>(best, sci(e, QsciScintillaBase::SCI_LINELENGTH, i));
    return best;
}

static bool bannerShown(Editor &e) {
    auto *b = e.findChild<QWidget *>(QStringLiteral("longLineBanner"));
    return b && b->isVisibleTo(&e);
}

static bool formatButtonShown(Editor &e) {
    auto *b = e.findChild<QPushButton *>(QStringLiteral("longLineFormatJson"));
    return b && b->isVisibleTo(&e) && bannerShown(e);
}

static void testLongLineView() {
    std::printf("-- a file with a very long line opens as a read-only view in pieces\n");
    setCfg(false);
    // One line of JSON (strings with commas and escaped quotes), CRLF at the end.
    QByteArray json = "[";
    for (int i = 0; json.size() < 6 * MiB; ++i)
        json += QByteArray(i ? "," : "") + "{\"id\":" + QByteArray::number(i) +
                ",\"city\":\"Phoenix, AZ\",\"note\":\"a \\\"quoted, [string]\\\" here\",\"v\":0." +
                QByteArray::number(i % 1000) + "}";
    json += "]\r\n";
    const QString jsonPath = g_dir->filePath("one-line.json");
    EXPECT("6 MB one-line JSON written", writeBytes(jsonPath, json));
    {
        Editor e;
        e.resize(900, 600);
        e.show();
        QApplication::processEvents();
        QElapsedTimer t;
        t.start();
        e.loadFile(jsonPath);
        e.viewport()->repaint();
        const qint64 openMs = t.elapsed();
        std::printf("     open + first paint %lld ms, longest line %lld bytes\n", (long long)openMs,
                    (long long)e.longestLine());
        EXPECT("the core reports the longest line", e.longestLine() == json.size() - 2);
        EXPECT("long-line view on", e.isLongLineView());
        EXPECT("read-only", e.isReadOnly());
        EXPECT("not modified", !e.isModified());
        EXPECT("banner shown", bannerShown(e));
        EXPECT("Format JSON offered", formatButtonShown(e));
        const qint64 longest = longestDisplayLine(e);
        EXPECT("shown lines are short (" + QByteArray::number(longest) + " bytes)",
               longest <= 4 * NpLargeDoc::kLongLinePieceBytes + 4);
        EXPECT("open + first paint < 1500 ms (" + QByteArray::number(openMs) + ")", openMs < 1500);
        t.restart();
        sci(e, QsciScintillaBase::SCI_DOCUMENTEND);
        e.viewport()->repaint();
        sci(e, QsciScintillaBase::SCI_PAGEUP);
        e.viewport()->repaint();
        EXPECT("Ctrl+End, Page Up < 1000 ms (" + QByteArray::number(t.elapsed()) + ")",
               t.elapsed() < 1000);
        // The cuts fall outside strings: the view is still the same JSON.
        const int len = int(sci(e, QsciScintillaBase::SCI_GETLENGTH));
        QByteArray shown = e.bytes(0, len);
        shown.truncate(len);
        EXPECT("the view parses as JSON (no cut inside a string)",
               !QJsonDocument::fromJson(shown).isNull());
        EXPECT("documentBytes() is the file without the cuts", e.documentBytes() == json);
        // Copy across a cut gives the file's own text.
        const int cut = shown.indexOf('\n');
        EXPECT("there is a cut", cut > 0 && cut < len - 2);
        if (cut > 0) {
            e.SendScintilla(QsciScintillaBase::SCI_SETSEL, (unsigned long)(cut - 20), long(cut + 20));
            QApplication::clipboard()->clear();
            e.copy();
            const QByteArray want = json.mid(cut - 20, 39);
            EXPECT("copy() across a cut leaves the cut out",
                   QApplication::clipboard()->text().toUtf8() == want);
            QApplication::clipboard()->clear();
            e.setFocus();
            QTest::keyClick(&e, Qt::Key_C, Qt::ControlModifier);
            EXPECT("Ctrl+C across a cut leaves the cut out",
                   QApplication::clipboard()->text().toUtf8() == want);
        }
        // Save writes the file's bytes.
        const QString copyPath = g_dir->filePath("one-line-saved.json");
        EXPECT("Save As works", e.saveFile(copyPath));
        EXPECT("saved bytes are the file's, byte for byte", fileBytes(copyPath) == json);
        QFile::remove(copyPath);
        // Edit anyway: the text whole and editable.
        e.editLongLineAnyway();
        EXPECT("Edit anyway: view off", !e.isLongLineView());
        EXPECT("Edit anyway: editable", !e.isReadOnly());
        EXPECT("Edit anyway: input methods on again (Hindi, CJK typing)",
               e.testAttribute(Qt::WA_InputMethodEnabled));
        EXPECT("Edit anyway: banner gone", !bannerShown(e));
        EXPECT("Edit anyway: the text is the file's", e.documentBytes() == json);
        EXPECT("Edit anyway: not modified", !e.isModified());
    }
    {
        Editor e;
        e.resize(900, 600);
        e.show();
        e.loadFile(jsonPath);
        bool done = false, ok = false;
        QObject::connect(&e, &Editor::formatJsonFinished, [&](bool r) {
            done = true;
            ok = r;
        });
        e.formatLongLineJson();
        EXPECT("Format JSON runs in the background (the call returns at once)",
               e.isFormattingJson() || done);
        QElapsedTimer t;
        t.start();
        while (!done && t.elapsed() < 60000) {
            QApplication::processEvents(QEventLoop::AllEvents, 50);
            QTest::qWait(10);
        }
        EXPECT("Format JSON finished and succeeded", done && ok);
        EXPECT("formatted: view off, editable", !e.isLongLineView() && !e.isReadOnly());
        EXPECT("formatted: an unsaved change", e.isModified());
        EXPECT("formatted: banner gone", !bannerShown(e));
        // The file's CRLF line ends are kept.
        EXPECT("formatted: pretty-printed with CRLF (" + e.documentBytes(0, 10).toPercentEncoding() +
                   ")",
               e.documentBytes(0, 10) == QByteArray("[\r\n    {\r\n"));
        EXPECT("formatted: short lines", longestDisplayLine(e) < 200);
        EXPECT("formatted: the file itself is unchanged", fileBytes(jsonPath) == json);
    }
    QFile::remove(jsonPath);

    // No separators at all: Devanagari and base64-like text in one line.
    QByteArray blob;
    const QByteArray namaste = "\xe0\xa4\xa8\xe0\xa4\xae\xe0\xa4\xb8\xe0\xa5\x8d\xe0\xa4\xa4\xe0\xa5\x87";
    while (blob.size() < 3 * MiB) blob += namaste + "QUJDREVGR0hJSktM";
    blob += "\n";
    const QString blobPath = g_dir->filePath("blob.txt");
    writeBytes(blobPath, blob);
    {
        Editor e;
        e.resize(900, 600);
        e.show();
        e.loadFile(blobPath);
        EXPECT("separator-free line: view on", e.isLongLineView());
        EXPECT("not JSON: no Format JSON button", bannerShown(e) && !formatButtonShown(e));
        const int len = int(sci(e, QsciScintillaBase::SCI_GETLENGTH));
        QByteArray shown = e.bytes(0, len);
        shown.truncate(len);
        EXPECT("no cut inside a UTF-8 sequence", QString::fromUtf8(shown).toUtf8() == shown);
        EXPECT("shown lines are short", longestDisplayLine(e) <= 4 * NpLargeDoc::kLongLinePieceBytes + 4);
        const QString copyPath = g_dir->filePath("blob-saved.txt");
        EXPECT("saved bytes are the file's", e.saveFile(copyPath) && fileBytes(copyPath) == blob);
        QFile::remove(copyPath);
        // A small text replaces the view (MCP, session restore): editable again.
        e.setText(QStringLiteral("short\n"));
        EXPECT("new text ends the view", !e.isLongLineView() && !e.isReadOnly() && !bannerShown(e));
    }
    QFile::remove(blobPath);

    // Just under the limit: a normal tab.
    const QString under = g_dir->filePath("under.json");
    writeBytes(under, "[" + QByteArray(int(NpLargeDoc::kLongLineBytes - 16), '1') + "]\n");
    {
        Editor e;
        e.loadFile(under);
        EXPECT("a line just under the limit: normal tab", !e.isLongLineView() && !e.isReadOnly());
    }
    QFile::remove(under);
}

static void testEncodingsRoundTrip() {
    std::printf("-- bytes survive open + save exactly (BOM, CRLF, UTF-16, Latin-1)\n");
    setCfg(true);
    struct Case { const char *name; QByteArray bytes; };
    QByteArray latin1;
    for (int i = 0; i < 2000; ++i) latin1 += "caf\xe9 cr\xe8me br\xfbl\xe9" "e\r\n";
    QByteArray utf16;
    utf16 += "\xff\xfe";
    for (const QChar c : QStringLiteral("Hindi \u0928\u092e\u0938\u094d\u0924\u0947 line\r\n").repeated(300)) {
        utf16 += char(c.unicode() & 0xff);
        utf16 += char(c.unicode() >> 8);
    }
    QByteArray bigBom = "\xef\xbb\xbf";
    while (bigBom.size() < NpLargeDoc::kLargeDocBytes + MiB)
        bigBom += "\xe0\xa4\xa8\xe0\xa4\xae\xe0\xa4\xb8\xe0\xa5\x8d,value,123\r\n";
    QByteArray zwnbsp = "\xef\xbb\xbf\xef\xbb\xbftext after a U+FEFF that is not a BOM\n";
    QByteArray withNul = QByteArray("abc\0def\nnul inside\n", 19);
    const std::vector<Case> cases = {
        {"utf8-crlf.txt", QByteArray("one\r\ntwo\r\nthree\r\n").repeated(1000)},
        {"latin1.txt", latin1},
        {"utf16le.txt", utf16},
        {"big-bom-crlf.csv", bigBom},
        {"two-boms.txt", zwnbsp},
        {"nul.txt", withNul},
    };
    for (const Case &c : cases) {
        const QString path = g_dir->filePath(QString::fromLatin1(c.name));
        {
            QFile f(path);
            f.open(QIODevice::WriteOnly | QIODevice::Truncate);
            f.write(c.bytes);
        }
        Editor e;
        EXPECT(QByteArray(c.name) + " opens", e.loadFile(path));
        const QString out = path + QStringLiteral(".out");
        EXPECT(QByteArray(c.name) + " saves", e.saveFile(out));
        QFile f(out);
        f.open(QIODevice::ReadOnly);
        const QByteArray back = f.readAll();
        EXPECT(QByteArray(c.name) + " round-trips byte for byte (" + QByteArray::number(back.size()) +
                   " of " + QByteArray::number(c.bytes.size()) + ")",
               back == c.bytes);
        QFile::remove(path);
        QFile::remove(out);
    }
}

#ifdef Q_OS_LINUX
static long statusKb(const char *key) {
    QFile f(QStringLiteral("/proc/self/status"));
    if (!f.open(QIODevice::ReadOnly)) return -1;
    for (const QByteArray &l : f.readAll().split('\n'))
        if (l.startsWith(key)) return l.mid(int(qstrlen(key))).trimmed().split(' ').value(0).toLong();
    return -1;
}

// Peak memory while opening, as a multiple of the file size. Runs first,
// in a quiet process.
static void testPeakMemory() {
    std::printf("-- opening a large file needs about 3x its size at the peak\n");
#ifdef NP_UNDER_ASAN
    std::printf("     not measured: AddressSanitizer's own memory is in every figure\n");
    return;
#endif
    setCfg(true);
    const QString big = writeCsv("mem.csv", 64 * MiB);
    const double size = QFileInfo(big).size() / 1024.0;
    Editor e;
    e.resize(900, 600);
    e.show();
    QApplication::processEvents();
    {
        QFile cr(QStringLiteral("/proc/self/clear_refs"));
        if (cr.open(QIODevice::WriteOnly)) cr.write("5");  // reset the peak to now
    }
    const long rss0 = statusKb("VmRSS:");
    e.loadFile(big);
    QApplication::processEvents();
    const long hwm = statusKb("VmHWM:");
    const double peak = (hwm - rss0) / size;
    const double kept = (statusKb("VmRSS:") - rss0) / size;
    std::printf("     peak %.2fx, kept %.2fx of %.0f MB\n", peak, kept, size / 1024);
    EXPECT("peak while opening < 3.5x the file (" + num(peak) + "x)", peak < 3.5);
    EXPECT("memory kept after opening < 2.5x the file (" + num(kept) + "x)", kept < 2.5);
    EXPECT("the warning's estimate covers the measured peak",
           NpLargeDoc::loadPeakBytes(qint64(size * 1024)) >= qint64((hwm - rss0) * 1024.0));
    QFile::remove(big);
}
#endif

int main(int argc, char *argv[]) {
    QTemporaryDir cfg;
    qputenv("HOME", cfg.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", cfg.path().toUtf8());
    qputenv("XDG_DOCUMENTS_DIR", cfg.path().toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", cfg.path().toUtf8());
    qputenv("USERPROFILE", cfg.path().toUtf8());
#endif
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM")) qputenv("QT_QPA_PLATFORM", "offscreen");
    setvbuf(stdout, nullptr, _IONBF, 0);
    QApplication app(argc, argv);
    QTemporaryDir dir;
    g_dir = &dir;

#ifdef Q_OS_LINUX
    testPeakMemory();
#endif
    testStateAfterLoad();
    testMiddleSizes();
    testSetTextPath();
    testLexerOnce();
    testWrapRatio();
    testTypingCost();
    testEncodingsRoundTrip();
    testLongLineView();

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
