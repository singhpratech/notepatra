// SPDX-License-Identifier: GPL-3.0-or-later
//
// User-perceived characters (grapheme clusters), the unit the caret, Delete,
// double-click, search spans and the Compare highlighter must never split.
//
// Qt 5's QTextBoundaryFinder cannot be used for this: once a string holds an
// Indic letter, every UTF-16 unit after it reads as a boundary (Qt 5.15.13:
// "क 🇮🇳" splits between the surrogates of each regional indicator). So the
// rules are applied here, after UAX #29 extended grapheme clusters:
//
//   * CR LF stays together; other controls stand alone (GB3-GB5);
//   * marks (Mn, Mc, Me), ZWJ, ZWNJ, variation selectors, emoji skin-tone
//     modifiers and tag characters extend the cluster (GB9, GB9a);
//   * an Indic consonant + virama (+ joiner) + consonant is one cluster: क्ष,
//     ज्ञ, क्‍ष (GB9c, Unicode 15.1);
//   * a pictograph + ZWJ + pictograph is one cluster: 👨‍👩‍👧, 🏳️‍🌈 (GB11);
//   * regional indicators pair up into flags: 🇮🇳🇮🇳 is two clusters (GB12/13).
//
// Hangul jamo sequences and Prepend characters are not joined (precomposed
// Hangul syllables are single code points and need nothing).
#ifndef NOTEPATRA_GRAPHEME_H
#define NOTEPATRA_GRAPHEME_H

#include <QChar>
#include <QString>

namespace Grapheme {

inline uint codePointAt(const QString &s, int i, int *units) {
    const QChar h = s.at(i);
    if (h.isHighSurrogate() && i + 1 < s.size() && s.at(i + 1).isLowSurrogate()) {
        *units = 2;
        return QChar::surrogateToUcs4(h, s.at(i + 1));
    }
    *units = 1;
    return h.unicode();
}

inline bool isRegionalIndicator(uint cp) { return cp >= 0x1F1E6 && cp <= 0x1F1FF; }

inline bool isExtend(uint cp) {
    return QChar::isMark(cp) || cp == 0x200C || cp == 0x200D ||
           (cp >= 0xFE00 && cp <= 0xFE0F) || (cp >= 0x1F3FB && cp <= 0x1F3FF) ||
           (cp >= 0xE0020 && cp <= 0xE007F) || (cp >= 0xE0100 && cp <= 0xE01EF);
}

// Extended_Pictographic, approximated by the blocks that hold it.
inline bool isPictographic(uint cp) {
    return (cp >= 0x1F000 && cp <= 0x1FAFF && !isRegionalIndicator(cp) &&
            !(cp >= 0x1F3FB && cp <= 0x1F3FF)) ||
           (cp >= 0x2600 && cp <= 0x27BF) || (cp >= 0x2300 && cp <= 0x23FF) ||
           (cp >= 0x2B00 && cp <= 0x2BFF) || (cp >= 0x2190 && cp <= 0x21FF) ||
           (cp >= 0x25A0 && cp <= 0x25FF) || (cp >= 0x2934 && cp <= 0x2935) ||
           cp == 0x00A9 || cp == 0x00AE || cp == 0x203C || cp == 0x2049 || cp == 0x2122 ||
           cp == 0x2139 || cp == 0x3030 || cp == 0x303D || cp == 0x3297 || cp == 0x3299;
}

// InCB=Linker viramas (Devanagari, Bengali, Gujarati, Oriya, Telugu,
// Malayalam) and the block each one links consonants in.
inline bool isLinker(uint cp, uint *block) {
    switch (cp) {
    case 0x094D: case 0x09CD: case 0x0ACD: case 0x0B4D: case 0x0C4D: case 0x0D4D:
        *block = cp & ~0x7Fu;
        return true;
    default:
        return false;
    }
}

inline bool isConsonantIn(uint cp, uint block) {
    return (cp & ~0x7Fu) == block && QChar::isLetter(cp) && !QChar::isMark(cp) &&
           !((cp & 0x7F) >= 0x04 && (cp & 0x7F) <= 0x14);  // independent vowels
}

inline bool isControl(uint cp) {
    return cp < 0x20 || (cp >= 0x7F && cp < 0xA0) || cp == 0x2028 || cp == 0x2029;
}

// End (exclusive, UTF-16 index) of the cluster that starts at `pos`, which
// must be a cluster boundary.
inline int clusterEnd(const QString &s, int pos) {
    const int n = s.size();
    if (pos >= n) return n;
    int units = 0;
    const uint first = codePointAt(s, pos, &units);
    int i = pos + units;
    if (first == '\r') return (i < n && s.at(i) == QLatin1Char('\n')) ? i + 1 : i;
    if (isControl(first)) return i;
    bool pictographic = isPictographic(first);
    bool pairedRi = !isRegionalIndicator(first);  // true once a flag is complete
    uint linkBlock = 0;
    bool linked = false;   // a linker since the last consonant
    bool afterZwj = false;
    uint consonantBlock = 0xFFFFFFFF;
    {
        uint blk = first & ~0x7Fu;
        if (isConsonantIn(first, blk)) consonantBlock = blk;
    }
    while (i < n) {
        const uint cp = codePointAt(s, i, &units);
        if (isExtend(cp)) {
            uint blk = 0;
            if (isLinker(cp, &blk) && blk == consonantBlock) { linked = true; linkBlock = blk; }
            afterZwj = cp == 0x200D;
            if (cp == 0x200C) linked = false;  // ZWNJ: explicit half form, no conjunct
            i += units;
            continue;
        }
        if (!pairedRi && isRegionalIndicator(cp) && i == pos + 2) {
            pairedRi = true;
            i += units;
            continue;
        }
        if (afterZwj && pictographic && isPictographic(cp)) {
            afterZwj = false;
            i += units;
            continue;
        }
        if (linked && isConsonantIn(cp, linkBlock)) {
            linked = false;
            afterZwj = false;
            i += units;
            continue;
        }
        break;
    }
    return i;
}

// Nearest cluster boundary at or before `pos`. A boundary always precedes a
// printable ASCII character and follows a line feed, so the walk starts at
// one of those (bounded, for pathological runs of marks).
inline int clusterStartAtOrBefore(const QString &s, int pos) {
    if (pos <= 0) return 0;
    if (pos >= s.size()) pos = s.size();
    int a = pos;
    for (int steps = 0; a > 0 && steps < 4096; ++steps) {
        if (a < s.size() && s.at(a).unicode() >= 0x20 && s.at(a).unicode() < 0x7F) break;
        if (s.at(a - 1) == QLatin1Char('\n')) break;
        --a;
    }
    int b = a;
    while (true) {
        const int e = clusterEnd(s, b);
        if (e > pos || e == b) return b;
        if (e == pos) return pos;
        b = e;
    }
}

inline bool isBoundary(const QString &s, int pos) {
    if (pos <= 0 || pos >= s.size()) return true;
    return clusterStartAtOrBefore(s, pos) == pos;
}

// Boundary after `pos` / before `pos` (pos itself excluded).
inline int nextBoundary(const QString &s, int pos) {
    if (pos >= s.size()) return s.size();
    return clusterEnd(s, clusterStartAtOrBefore(s, pos));
}

inline int previousBoundary(const QString &s, int pos) {
    if (pos <= 0) return 0;
    return clusterStartAtOrBefore(s, pos - 1);
}

// An emoji cluster: pictograph, flag (regional-indicator pair or tag
// sequence), keycap, or anything carrying VS16 or a skin-tone modifier.
inline bool isEmojiCluster(const QString &s, int start, int end) {
    for (int i = start, units = 0; i < end; i += units) {
        const uint cp = codePointAt(s, i, &units);
        if (isPictographic(cp) || isRegionalIndicator(cp) || cp == 0xFE0F || cp == 0x20E3 ||
            (cp >= 0x1F3FB && cp <= 0x1F3FF) || (cp >= 0xE0020 && cp <= 0xE007F))
            return true;
    }
    return false;
}

} // namespace Grapheme

#endif
