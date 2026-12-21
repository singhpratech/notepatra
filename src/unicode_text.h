// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef UNICODE_TEXT_H
#define UNICODE_TEXT_H

// Small text helpers for scripts where one visible character is several code
// points, such as Hindi: a consonant plus a vowel sign (matra), a virama that
// joins two consonants, or a nukta. QChar::isLetterOrNumber() is false for
// those signs (they are marks), so a name scanner built on it alone cuts
// "नाम" after "न".

#include <QByteArray>
#include <QChar>
#include <QString>
#include <QTextBoundaryFinder>
#include <QTextCodec>

namespace NpText {

// ZERO WIDTH NON-JOINER / JOINER: written inside Indic words to pick a glyph
// form ("क्‍ष"), so they belong to the word they sit in.
inline bool isJoiner(QChar c) {
    return c.unicode() == 0x200C || c.unicode() == 0x200D;
}

// A letter, a digit, or a mark that belongs to the letter before it (matra,
// virama, nukta, anusvara, chandrabindu, any combining accent). For ASCII
// this is exactly QChar::isLetterOrNumber().
inline bool isNameChar(QChar c) {
    return c.isLetterOrNumber() || c.isMark();
}

// The text of a file read for display (compare, diff, macro): a BOM picks
// UTF-8 / UTF-16 / UTF-32, otherwise UTF-8 when the bytes are valid UTF-8,
// otherwise the system code page (an old ANSI file on Windows). A bare
// QTextStream used the system code page for everything, which on Windows
// turned every Hindi file into question marks.
inline QString decodeText(const QByteArray &bytes) {
    if (QTextCodec *bom = QTextCodec::codecForUtfText(bytes, nullptr))
        return bom->toUnicode(bytes);
    QTextCodec::ConverterState state;
    const QString s = QTextCodec::codecForName("UTF-8")->toUnicode(bytes.constData(),
                                                                    bytes.size(), &state);
    if (state.invalidChars == 0 && state.remainingChars == 0) return s;
    return QTextCodec::codecForLocale()->toUnicode(bytes);
}

// ── Cutting text to a size ─────────────────────────────────────────────
// A cut must not split what the reader sees as one character: a surrogate
// pair, a letter and its vowel sign, or a conjunct ("क्ष" is क + virama +
// ष). Qt 5's grapheme rules predate Unicode 15.1's conjunct rule, so a cut
// right after a virama (or a ZWJ/ZWNJ) is moved back to before the whole
// conjunct as well.

// The largest position <= pos in `s` where a cut is safe.
inline int graphemeCut(const QString &s, int pos) {
    if (pos >= s.size()) return s.size();
    if (pos <= 0) return 0;
    // Boundaries are local: look at a window around the cut, not at a
    // whole multi-megabyte buffer.
    const int from = qMax(0, pos - 64);
    const QString win = s.mid(from, qMin(s.size(), pos + 64) - from);
    // Qt 5's finder also reports a boundary between the two halves of a
    // surrogate pair, so that case is checked by hand.
    QTextBoundaryFinder bf(QTextBoundaryFinder::Grapheme, win);
    int p = pos - from;
    while (p > 0) {
        bf.setPosition(p);
        if (!bf.isAtBoundary()) {
            p = qMax(0, bf.toPreviousBoundary());
            continue;
        }
        if (p < win.size() && win.at(p).isLowSurrogate() && win.at(p - 1).isHighSurrogate()) {
            --p;
            continue;
        }
        if (win.at(p - 1).combiningClass() == 9 || isJoiner(win.at(p - 1))) {
            --p;
            continue;
        }
        break;
    }
    return from + p;
}

// At most maxChars UTF-16 units of `s`, cut at a safe position.
inline QString truncateAtGrapheme(const QString &s, int maxChars) {
    return s.size() <= maxChars ? s : s.left(graphemeCut(s, maxChars));
}

// Display text: at most maxChars, ending in "…" when something was cut.
inline QString elide(const QString &s, int maxChars) {
    if (s.size() <= maxChars) return s;
    return s.left(graphemeCut(s, qMax(0, maxChars - 1))) + QChar(0x2026);
}

// At most maxBytes of UTF-8 `utf8`, cut at a safe position: never inside
// a multi-byte character, never inside a cluster or conjunct. Bytes that are
// not valid UTF-8 near the cut fall back to a character-start cut.
inline QByteArray utf8PrefixAtGrapheme(const QByteArray &utf8, int maxBytes) {
    if (utf8.size() <= maxBytes) return utf8;
    if (maxBytes <= 0) return QByteArray();
    auto isCont = [&](int i) { return (uchar(utf8.at(i)) & 0xC0) == 0x80; };
    // A UTF-8 character has at most 3 continuation bytes, so never walk
    // further than that: a run of them is not UTF-8 (Latin-1 "°°°", binary)
    // and gets a plain byte cut, not a walk back to the start.
    int cut = maxBytes;
    for (int k = 0; k < 3 && cut > 0 && isCont(cut); ++k) --cut;
    if (cut > 0 && isCont(cut)) return utf8.left(maxBytes);
    int from = qMax(0, cut - 256);
    for (int k = 0; k < 3 && from < cut && isCont(from); ++k) ++from;
    int end = qMin(utf8.size(), cut + 64);
    for (int k = 0; k < 3 && end < utf8.size() && isCont(end); ++k) ++end;
    QTextCodec *const codec = QTextCodec::codecForName("UTF-8");
    QTextCodec::ConverterState state(QTextCodec::IgnoreHeader);
    const QString win = codec->toUnicode(utf8.constData() + from, end - from, &state);
    if (state.invalidChars != 0 || state.remainingChars != 0) return utf8.left(cut);
    QTextCodec::ConverterState headState(QTextCodec::IgnoreHeader);
    const int headChars = codec->toUnicode(utf8.constData() + from, cut - from, &headState).size();
    const int c = graphemeCut(win, headChars);
    return utf8.left(from + win.left(c).toUtf8().size());
}

// File bytes as text for a size-limited consumer (an AI attachment):
// decoded like decodeText(), then cut to at most capBytes of UTF-8 at a
// safe position. *truncated says whether anything was cut.
inline QString decodeCapped(const QByteArray &bytes, int capBytes, bool *truncated) {
    const QString text = decodeText(bytes);
    const QByteArray u8 = text.toUtf8();
    if (truncated) *truncated = u8.size() > capBytes;
    if (u8.size() <= capBytes) return text;
    return QString::fromUtf8(utf8PrefixAtGrapheme(u8, capBytes));
}

// ── Columns ─────────────────────────────────────────────────────────────
// MCP columns count UTF-16 code units (the LSP default, and what find_in_tab
// always reported); QScintilla's line "index" counts code points. On a line
// with an emoji the two differ, and mixing them put inserts in the wrong
// place. These convert within one line's text.

// QScintilla index (code points) -> 0-based UTF-16 column.
inline int codePointIndexToUtf16(const QString &line, int index) {
    int u = 0;
    for (int cp = 0; cp < index && u < line.size(); ++cp)
        u += (line.at(u).isHighSurrogate() && u + 1 < line.size() &&
              line.at(u + 1).isLowSurrogate()) ? 2 : 1;
    return u;
}

// 0-based UTF-16 column -> QScintilla index (code points). Clamped to the
// line; a column between the two halves of a surrogate pair moves back to
// the start of that character.
inline int utf16ToCodePointIndex(const QString &line, int col) {
    col = qBound(0, col, line.size());
    int cp = 0;
    for (int u = 0; u < col; ++cp) {
        const int w = (line.at(u).isHighSurrogate() && u + 1 < line.size() &&
                       line.at(u + 1).isLowSurrogate()) ? 2 : 1;
        if (u + w > col) break;
        u += w;
    }
    return cp;
}

// A text file read for display, the way the old QTextStream-on-a-Text-mode
// device read it: decoded as decodeText() does, then every '\r' removed
// (QTextStream's text mode dropped them all, after decoding). Open the file
// WITHOUT QIODevice::Text: a Text-mode read strips 0x0D BYTES before
// decoding, which shreds UTF-16 (U+090D is 0D 09 in UTF-16LE).
inline QString decodeTextFile(const QByteArray &bytes) {
    QString s = decodeText(bytes);
    s.remove(QLatin1Char('\r'));
    return s;
}

}  // namespace NpText

#endif
