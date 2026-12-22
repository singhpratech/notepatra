// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_unicode_names — name scanners and Hindi vowel signs (combining marks).
//
// QChar::isLetterOrNumber() is false for a matra, virama or nukta, so a
// scanner built on it alone cut "नाम" after "न". NpText::isNameChar adds
// marks; for ASCII it must be exactly isLetterOrNumber(). The AI panel's
// @-mention token is checked here too: "की@x" (a word ending in a vowel sign)
// is not a mention, the same as "ki@x".
// NpText::decodeText: files read for display decode as UTF-8 (or by their
// BOM), not with the system code page, checked with the locale codec forced
// to windows-1252 the way a Windows machine has it.
// Truncation helpers: a cut never splits a surrogate pair, a letter from its
// vowel sign, or a conjunct (never ends on a bare virama); ASCII cuts are
// exactly where they were.

#include "ai_mention.h"
#include "unicode_text.h"

#include <QCoreApplication>
#include <QTextCodec>
#include <cstdio>

static int g_pass = 0, g_fail = 0;
static void check(const char *what, bool ok) {
    if (ok) { ++g_pass; std::printf("  [PASS] %s\n", what); }
    else    { ++g_fail; std::printf("  [FAIL] %s\n", what); }
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);

    bool asciiSame = true;
    for (int u = 0; u < 128; ++u)
        asciiSame = asciiSame && NpText::isNameChar(QChar(u)) == QChar(u).isLetterOrNumber();
    check("ASCII: isNameChar == isLetterOrNumber for every code point", asciiSame);
    bool word = true;
    // A named copy: remove() returns a reference into the temporary, which a
    // range-for would read after it is freed.
    const QString words = QString::fromUtf8("नाम क्षत्रिय ज़मीन हिंदी माँ दुःख").remove(' ');
    for (const QChar c : words)
        word = word && NpText::isNameChar(c);
    check("every code point of Hindi words is a name char", word);
    check("ZWJ / ZWNJ are joiners", NpText::isJoiner(QChar(0x200D)) && NpText::isJoiner(QChar(0x200C)));
    check("space / danda / punctuation are not name chars",
          !NpText::isNameChar(QChar(' ')) && !NpText::isNameChar(QChar(0x0964)) &&
          !NpText::isNameChar(QChar('@')) && !NpText::isNameChar(QChar('-')));

    auto tok = [](const char *s) {
        const QString b = QString::fromUtf8(s);
        return aiMentionTokenAt(b, b.size());
    };
    check("mention: '@src' at start", tok("@src") == "src");
    check("mention: after a space", tok("see @src/ma") == "src/ma");
    check("mention: user@host is not a mention", tok("user@host").isNull());
    check("mention: after a Hindi vowel sign is not a mention", tok("की@host").isNull());
    check("mention: after a virama is not a mention", tok("क्@host").isNull());
    check("mention: after a Hindi word + space is a mention",
          tok("देखो @फ़ाइल") == QString::fromUtf8("फ़ाइल"));
    check("mention: Hindi token chars kept", tok("@नाम") == QString::fromUtf8("नाम"));
    check("mention: whitespace ends the search", tok("@a b").isNull());
    check("mention: '@' right at the caret is an empty, non-null token",
          !tok("x @").isNull() && tok("x @").isEmpty());

    // decodeText with a Windows-style ANSI locale.
    QTextCodec *const oldLocale = QTextCodec::codecForLocale();
    QTextCodec::setCodecForLocale(QTextCodec::codecForName("windows-1252"));
    const QString hindi = QString::fromUtf8("नमस्ते दुनिया\nक्षत्रिय\n");
    check("decodeText: UTF-8 Hindi under a 1252 locale", NpText::decodeText(hindi.toUtf8()) == hindi);
    check("decodeText: UTF-8 BOM stripped",
          NpText::decodeText(QByteArray("\xEF\xBB\xBF") + hindi.toUtf8()) == hindi);
    QByteArray le("\xFF\xFE");
    for (const QChar c : hindi) { le.append(char(c.unicode() & 0xFF)); le.append(char(c.unicode() >> 8)); }
    check("decodeText: UTF-16LE with BOM", NpText::decodeText(le) == hindi);
    QByteArray be("\xFE\xFF");
    for (const QChar c : hindi) { be.append(char(c.unicode() >> 8)); be.append(char(c.unicode() & 0xFF)); }
    check("decodeText: UTF-16BE with BOM", NpText::decodeText(be) == hindi);
    check("decodeText: an ANSI (1252) file still reads through the code page",
          NpText::decodeText(QByteArray("caf\xE9 \x80")) == QString::fromUtf8("café €"));
    check("decodeText: a UTF-8 file cut mid-character falls back, never drops bytes",
          NpText::decodeText(hindi.toUtf8().left(4)).size() == 4);
    check("decodeText: empty", NpText::decodeText(QByteArray()).isEmpty());
    check("decodeText: ASCII", NpText::decodeText("plain\r\n") == "plain\r\n");
    QTextCodec::setCodecForLocale(oldLocale);

    // ── truncation ──
    auto safeEnd = [](const QString &t) {
        if (t.isEmpty()) return true;
        const QChar last = t.at(t.size() - 1);
        return !last.isHighSurrogate() && last.combiningClass() != 9 && !NpText::isJoiner(last);
    };
    auto nextIsNotMark = [](const QString &whole, int cut) {
        return cut >= whole.size() || !whole.at(cut).isMark();
    };
    const QString hi = QString::fromUtf8("क्षत्रिय श्रम कर्म। हिंदी 😀👍🏽 क्\u200Dष");
    bool allSafe = true, monotone = true;
    int prev = 0;
    for (int pos = 0; pos <= hi.size(); ++pos) {
        const int c = NpText::graphemeCut(hi, pos);
        allSafe = allSafe && c <= pos && safeEnd(hi.left(c)) && nextIsNotMark(hi, c);
        monotone = monotone && c >= prev;
        prev = c;
    }
    check("graphemeCut: every position gives a safe, earlier-or-equal cut", allSafe);
    check("graphemeCut: cuts never go backwards as pos grows", monotone);
    check("graphemeCut: inside क्ष goes back before the conjunct",
          NpText::graphemeCut(QString::fromUtf8("अक्ष"), 3) == 1);
    check("graphemeCut: right after the virama goes back too",
          NpText::graphemeCut(QString::fromUtf8("अक्ष"), 3) == NpText::graphemeCut(QString::fromUtf8("अक्ष"), 2));
    bool ascii = true;
    const QString a = "hello world, plain ASCII text";
    for (int pos = 0; pos <= a.size(); ++pos) ascii = ascii && NpText::graphemeCut(a, pos) == pos;
    check("graphemeCut: ASCII cut exactly at pos", ascii);
    check("elide: short text unchanged", NpText::elide("abc", 60) == "abc");
    check("elide: ASCII keeps 59 chars + …", NpText::elide(QString(70, 'x'), 60) == QString(59, 'x') + QChar(0x2026));
    const QString el = NpText::elide(QString::fromUtf8("नमस्ते क्षत्रिय"), 9);
    check("elide: Hindi ends at a cluster + …", el.endsWith(QChar(0x2026)) && el.size() <= 9 &&
                                                   safeEnd(el.chopped(1)));
    const QByteArray u8 = hi.toUtf8();
    bool bytesSafe = true;
    for (int n = 0; n <= u8.size() + 2; ++n) {
        const QByteArray b = NpText::utf8PrefixAtGrapheme(u8, n);
        const QString t = QString::fromUtf8(b);
        bytesSafe = bytesSafe && b.size() <= n && u8.startsWith(b) &&
                    !t.contains(QChar(QChar::ReplacementCharacter)) && safeEnd(t) &&
                    nextIsNotMark(hi, t.size());
    }
    check("utf8PrefixAtGrapheme: every byte cap gives a clean prefix", bytesSafe);
    check("utf8PrefixAtGrapheme: ASCII exact", NpText::utf8PrefixAtGrapheme("abcdef", 4) == "abcd");
    check("utf8PrefixAtGrapheme: invalid bytes fall back to a byte cut",
          NpText::utf8PrefixAtGrapheme(QByteArray("ab\xff\xfe" "cd"), 3) == QByteArray("ab\xff"));
    bool cut = false;
    QByteArray utf16("\xFF\xFE");
    for (const QChar c : QString::fromUtf8("नमस्ते")) { utf16.append(char(c.unicode() & 0xFF)); utf16.append(char(c.unicode() >> 8)); }
    check("decodeCapped: a UTF-16 attachment decodes (no mojibake)",
          NpText::decodeCapped(utf16, 1000, &cut) == QString::fromUtf8("नमस्ते") && !cut);
    const QString capped = NpText::decodeCapped(QString::fromUtf8("नमस्ते").toUtf8(), 8, &cut);
    // न म स्ते: 8 bytes end inside स, and स्ते is one conjunct cluster.
    check("decodeCapped: cut on a cluster, flagged", cut && capped == QString::fromUtf8("नम"));

    // ── column units: UTF-16 <-> QScintilla code-point index ──
    const QString em = QString::fromUtf8("😀😀x");
    check("cp->utf16: after two emoji is 4", NpText::codePointIndexToUtf16(em, 2) == 4);
    check("utf16->cp: column 4 is index 2", NpText::utf16ToCodePointIndex(em, 4) == 2);
    check("utf16->cp: inside an emoji goes to its start", NpText::utf16ToCodePointIndex(em, 1) == 0 &&
                                                              NpText::utf16ToCodePointIndex(em, 3) == 1);
    check("utf16->cp: clamped to the line", NpText::utf16ToCodePointIndex(em, 99) == 3 &&
                                                NpText::utf16ToCodePointIndex(em, -3) == 0);
    const QString hiLine = QString::fromUtf8("नमस्ते x");
    bool same = true;
    for (int i = 0; i <= hiLine.size(); ++i)
        same = same && NpText::utf16ToCodePointIndex(hiLine, i) == i &&
               NpText::codePointIndexToUtf16(hiLine, i) == i;
    check("Hindi (BMP) and ASCII: both units are equal", same);
    bool round = true;
    const QString mixed = QString::fromUtf8("a😀बि👍🏽c");
    for (int cp = 0; cp <= mixed.toUcs4().size(); ++cp)
        round = round && NpText::utf16ToCodePointIndex(mixed, NpText::codePointIndexToUtf16(mixed, cp)) == cp;
    check("cp -> utf16 -> cp round-trips", round);

    // Bytes that are not UTF-8: a run of continuation bytes is cut where
    // asked, not walked back to the start (which returned nothing).
    check("utf8PrefixAtGrapheme: 1000 x 0x80, cap 500 -> 500 bytes",
          NpText::utf8PrefixAtGrapheme(QByteArray(1000, char(0x80)), 500).size() == 500);
    check("utf8PrefixAtGrapheme: Latin-1 degree run, cap 7 -> 7 bytes",
          NpText::utf8PrefixAtGrapheme(QByteArray("t=") + QByteArray(40, char(0xB0)), 7) ==
              QByteArray("t=") + QByteArray(5, char(0xB0)));
    check("utf8PrefixAtGrapheme: a real 4-byte character is still not split",
          NpText::utf8PrefixAtGrapheme(QString::fromUtf8("ab😀cd").toUtf8(), 4) == "ab");

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
