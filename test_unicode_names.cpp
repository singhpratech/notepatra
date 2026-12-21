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
    for (const QChar c : QString::fromUtf8("नाम क्षत्रिय ज़मीन हिंदी माँ दुःख").remove(' '))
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

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
