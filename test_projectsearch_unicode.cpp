// SPDX-License-Identifier: GPL-3.0-or-later
//
// Project Search over non-ASCII and non-UTF-8 files: every hit must carry the
// right line and column, whatever the file's encoding or BOM, and whole-word /
// regex searches must understand Hindi word characters.

#include "src/projectsearch.h"
#include "src/unicode_text.h"

#include <QCoreApplication>
#include <QDir>
#include <QEventLoop>
#include <QFile>
#include <QTemporaryDir>
#include <QScopedPointer>
#include <QTextCodec>
#include <QTimer>

#include <cstdio>

static int g_pass = 0, g_fail = 0;
static void check(const char *what, bool ok, const QString &detail = {}) {
    if (ok) {
        std::printf("  [PASS] %s\n", what);
        ++g_pass;
    } else {
        std::printf("  [FAIL] %s%s%s\n", what, detail.isEmpty() ? "" : " — ",
                    detail.toUtf8().constData());
        ++g_fail;
    }
}

static QString u(const char *s) { return QString::fromUtf8(s); }

static void writeBytes(const QString &path, const QByteArray &bytes) {
    QFile f(path);
    f.open(QIODevice::WriteOnly);
    f.write(bytes);
}

static QVector<ProjectSearchMatch> run(const QString &folder, const QString &query,
                                       bool regex = false, bool wholeWord = false,
                                       bool caseSensitive = true) {
    ProjectSearchWorker worker;
    QVector<ProjectSearchMatch> hits;
    QObject::connect(&worker, &ProjectSearchWorker::matchesFound, &worker,
                     [&](const QVector<ProjectSearchMatch> &m) { hits += m; });
    QEventLoop loop;
    QObject::connect(&worker, &ProjectSearchWorker::finishedSearch, &worker,
                     [&](int, int, qint64, qint64) { loop.quit(); }, Qt::QueuedConnection);
    QObject::connect(&worker, &ProjectSearchWorker::errorOccurred, &worker,
                     [&](const QString &) { loop.quit(); }, Qt::QueuedConnection);
    ProjectSearchWorker::Params p;
    p.folder = folder;
    p.query = query;
    p.searchNames = false;
    p.caseSensitive = caseSensitive;
    p.wholeWord = wholeWord;
    p.regex = regex;
    QMetaObject::invokeMethod(&worker, [&]() { worker.search(p); }, Qt::QueuedConnection);
    QTimer::singleShot(30000, &loop, &QEventLoop::quit);
    loop.exec();
    std::sort(hits.begin(), hits.end(), [](const ProjectSearchMatch &a, const ProjectSearchMatch &b) {
        return a.filePath != b.filePath ? a.filePath < b.filePath
               : a.lineNumber != b.lineNumber ? a.lineNumber < b.lineNumber
                                               : a.matchStart < b.matchStart;
    });
    return hits;
}

static QString describe(const QVector<ProjectSearchMatch> &hits) {
    QStringList out;
    for (const auto &h : hits)
        out << QString("%1:%2:%3+%4").arg(QFileInfo(h.filePath).fileName()).arg(h.lineNumber)
                   .arg(h.matchStart).arg(h.matchLength);
    return out.join(", ");
}

static bool hitIs(const ProjectSearchMatch &h, int line, int col, int len, const QString &text) {
    return h.lineNumber == line && h.matchStart == col && h.matchLength == len &&
           h.lineContent.mid(h.matchStart, h.matchLength) == text;
}

// ── Fix 7: UTF-8 BOM files ───────────────────────────────────────────────────
// The fast path decoded the file without its BOM but applied the resulting
// byte offsets to the raw bytes, so every column (and, near line ends, the
// line) was off by the 3 BOM bytes.
static void testUtf8Bom() {
    std::printf("-- UTF-8 BOM file: line and column\n");
    QTemporaryDir dir;
    writeBytes(dir.path() + "/bom.txt",
               QByteArray("\xEF\xBB\xBF") + u("नमस्ते hello\nab hello\nकर्म\n").toUtf8());
    auto hits = run(dir.path(), "hello");
    check("two hits in the BOM file", hits.size() == 2, describe(hits));
    if (hits.size() == 2) {
        check("line 1 hit at column 7", hitIs(hits[0], 1, 7, 5, "hello"), describe(hits));
        check("line 2 hit at column 3", hitIs(hits[1], 2, 3, 5, "hello"), describe(hits));
    }
    hits = run(dir.path(), u("कर्म"));
    check("Hindi hit on line 3 column 0",
          hits.size() == 1 && hitIs(hits[0], 3, 0, 4, u("कर्म")), describe(hits));
}

// ── Fix 8: whole word and regex over Hindi text ──────────────────────────────
static void testUnicodeRegex() {
    std::printf("-- whole word and \\w over Hindi\n");
    QTemporaryDir dir;
    writeBytes(dir.path() + "/hi.txt",
               u("कर्म करो\nकर्मचारी आए\nकर्मों का फल\nfoo foobar\n").toUtf8());
    auto hits = run(dir.path(), u("कर्म"), false, /*wholeWord*/ true);
    check("whole-word कर्म: one hit, line 1",
          hits.size() == 1 && hitIs(hits[0], 1, 0, 4, u("कर्म")), describe(hits));
    hits = run(dir.path(), "foo", false, true);
    check("whole-word ASCII foo: one hit", hits.size() == 1 && hitIs(hits[0], 4, 0, 3, "foo"),
          describe(hits));
    hits = run(dir.path(), u("^\\w+"), /*regex*/ true);
    check("regex ^\\w+ takes whole Hindi words", hits.size() == 4 &&
          hitIs(hits[0], 1, 0, 4, u("कर्म")) && hitIs(hits[1], 2, 0, 8, u("कर्मचारी")) &&
          hitIs(hits[2], 3, 0, 6, u("कर्मों")) && hitIs(hits[3], 4, 0, 3, "foo"),
          describe(hits));
}

static void testWidenWordEscapes() {
    std::printf("-- widenWordEscapes keeps user regexes valid\n");
    struct Case { const char *pat; const char *subject; bool match; const char *cap; };
    const Case cases[] = {
        {"\\w+", "नमस्ते", true, "नमस्ते"},
        {"[\\w-]+", "क्ष-त्र x", true, "क्ष-त्र"},
        {"\\\\w", "a\\w", true, "\\w"},
        {"\\Qa\\w\\E", "a\\w", true, "a\\w"},
        {"[[:alpha:]]+", "abc", true, "abc"},
        {"\\bकर्म\\b", "कर्मों कर्म", true, "कर्म"},
        {"\\W+", "क्ष, x", true, ", "},
        {"x\\B.", "xy", true, "xy"},
        {"[^\\w]", "कि!", true, "!"},
    };
    for (const Case &c : cases) {
        const QRegularExpression re = UnicodeText::unicodeRegex(u(c.pat));
        const auto m = re.match(u(c.subject));
        const QString what = QString("%1 on %2").arg(u(c.pat), u(c.subject));
        check(what.toUtf8().constData(),
              re.isValid() && m.hasMatch() == c.match && m.captured(0) == u(c.cap),
              re.isValid() ? m.captured(0) : re.errorString());
    }
}

// ── Fix 9: UTF-16 files are text, not binary ─────────────────────────────────
// looksBinary() saw the NUL bytes of UTF-16 and skipped the file; the search
// then read every file as UTF-8 anyway.
static void testUtf16Files() {
    std::printf("-- UTF-16 files are searched\n");
    QTemporaryDir dir;
    const QString text = u("नमस्ते hello\nab कर्म hello\n");
    QTextCodec *le = QTextCodec::codecForName("UTF-16LE");
    QTextCodec *be = QTextCodec::codecForName("UTF-16BE");
    QScopedPointer<QTextEncoder> leEnc(le->makeEncoder(QTextCodec::IgnoreHeader));
    QScopedPointer<QTextEncoder> beEnc(be->makeEncoder(QTextCodec::IgnoreHeader));
    writeBytes(dir.path() + "/le.txt", QByteArray("\xFF\xFE", 2) + leEnc->fromUnicode(text));
    writeBytes(dir.path() + "/be.txt", QByteArray("\xFE\xFF", 2) + beEnc->fromUnicode(text));
    auto hits = run(dir.path(), "hello");
    check("literal: 2 hits in each UTF-16 file", hits.size() == 4, describe(hits));
    if (hits.size() == 4) {
        check("UTF-16 BE line 1 col 7", hitIs(hits[0], 1, 7, 5, "hello"), describe(hits));
        check("UTF-16 BE line 2 col 8", hitIs(hits[1], 2, 8, 5, "hello"), describe(hits));
        check("UTF-16 LE line 1 col 7", hitIs(hits[2], 1, 7, 5, "hello"), describe(hits));
        check("UTF-16 LE line 2 col 8", hitIs(hits[3], 2, 8, 5, "hello"), describe(hits));
    }
    hits = run(dir.path(), u("कर्म"));
    check("Hindi literal found in both UTF-16 files", hits.size() == 2 &&
          hitIs(hits[0], 2, 3, 4, u("कर्म")) && hitIs(hits[1], 2, 3, 4, u("कर्म")),
          describe(hits));
    hits = run(dir.path(), u("क\\S+"), /*regex*/ true);
    check("regex finds the Hindi word in both UTF-16 files", hits.size() == 2 &&
          hitIs(hits[0], 2, 3, 4, u("कर्म")) && hitIs(hits[1], 2, 3, 4, u("कर्म")),
          describe(hits));
    // A real binary file with NULs is still skipped.
    writeBytes(dir.path() + "/bin.dat", QByteArray("\x00\x01hello\x00\x02", 10));
    hits = run(dir.path(), "hello");
    check("binary file still skipped", hits.size() == 4, describe(hits));
}

// Canonically equivalent spellings and emoji clusters (Project Search uses
// the same TextSearch rules as the Find dialog).
static void testCanonicalAndEmoji() {
    std::printf("-- canonical equivalence and emoji clusters\n");
    QTemporaryDir dir;
    writeBytes(dir.path() + "/n.txt",
               u("\u095Eाइल x \u092B\u093Cाइल\n🇮🇳🇮🇳 a 😀 b 😀x\n").toUtf8());
    auto hits = run(dir.path(), u("\u095Eाइल"));
    check("composed फ़ाइल finds both spellings", hits.size() == 2, describe(hits));
    if (hits.size() == 2) {
        check("first hit column/length", hitIs(hits[0], 1, 0, 4, u("\u095Eाइल")), describe(hits));
        check("second hit column/length", hitIs(hits[1], 1, 7, 5, u("\u092B\u093Cाइल")),
              describe(hits));
    }
    hits = run(dir.path(), u("\u092B\u093Cाइल"));
    check("decomposed needle finds both spellings", hits.size() == 2, describe(hits));
    hits = run(dir.path(), u("🇳🇮"));
    check("🇳🇮 not found inside 🇮🇳🇮🇳", hits.isEmpty(), describe(hits));
    // Whole word is Scintilla's rule, as in the Find dialog: an emoji is
    // punctuation, so it ends its run before the letter x.
    hits = run(dir.path(), u("😀"), false, true);
    check("whole-word emoji follows Scintilla's word ends",
          hits.size() == 2 && hitIs(hits[0], 2, 11, 2, u("😀")) &&
              hitIs(hits[1], 2, 16, 2, u("😀")),
          describe(hits));
    writeBytes(dir.path() + "/n.txt", u("a😀😀 😀\n").toUtf8());
    hits = run(dir.path(), u("😀"), false, true);
    check("whole-word emoji is not found inside a run of emoji",
          hits.size() == 1 && hitIs(hits[0], 1, 6, 2, u("😀")), describe(hits));
}

int main(int argc, char **argv) {
    qputenv("QT_QPA_PLATFORM", "offscreen");
    setvbuf(stdout, nullptr, _IONBF, 0);
    QCoreApplication app(argc, argv);
    testUtf8Bom();
    testUnicodeRegex();
    testWidenWordEscapes();
    testUtf16Files();
    testCanonicalAndEmoji();
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
