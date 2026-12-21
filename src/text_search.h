// SPDX-License-Identifier: GPL-3.0-or-later
//
// Plain-text search that treats canonically equivalent text as equal.
//
// फ़ can be stored as U+095E or as फ + ़ (U+092B U+093C); é as U+00E9 or as
// e + U+0301; two combining marks can be stored in either order. A user sees
// the same text and expects Find to treat it the same. Both sides are taken
// to NFD (canonical decomposition + mark reordering) before searching, and
// every match is mapped back to a byte range in the ORIGINAL text, the only
// coordinates the editor and Scintilla understand. U+0958-U+095F are
// composition exclusions, so NFD (not NFC) is the form both sides meet in.
//
// Pure-ASCII text and text with nothing to decompose or reorder skip the
// normalization entirely (no copy, no mapping): the result is exactly the
// engine's own.
//
// Whole word: a match counts when neither neighbour is a word character
// (letters, digits, combining marks, joiners, '_'). Unlike \b this works for
// needles that start or end with punctuation or emoji.
//
// No match may start or end inside an emoji cluster: 🇳🇮 is not found in
// 🇮🇳🇮🇳, and replacing 🇮 never splits a flag or a ZWJ family.
#ifndef NOTEPATRA_TEXT_SEARCH_H
#define NOTEPATRA_TEXT_SEARCH_H

#include "rustbridge.h"
#include "unicode_text.h"
#include "grapheme.h"

#include <QString>
#include <QVector>
#include <algorithm>

namespace TextSearch {

using Match = RustCore::Match;

inline int utf8Len(uint cp) { return cp < 0x80 ? 1 : cp < 0x800 ? 2 : cp < 0x10000 ? 3 : 4; }

inline uint codePointAt(const QString &s, int i, int *units) {
    const QChar h = s.at(i);
    if (h.isHighSurrogate() && i + 1 < s.size() && s.at(i + 1).isLowSurrogate()) {
        *units = 2;
        return QChar::surrogateToUcs4(h, s.at(i + 1));
    }
    *units = 1;
    return h.unicode();
}

inline bool isAscii(const QString &s) {
    for (const QChar c : s)
        if (c.unicode() >= 0x80) return false;
    return true;
}

// A stretch of the original text whose NFD differs from it.
struct Changed {
    qint64 nfdStart, nfdEnd, origStart, origEnd;
};

struct Canonical {
    QString nfd;               // text in NFD (== original when `changed` is empty)
    QVector<Changed> changed;  // sorted by position
};

// NFD of `text`, with the stretches that changed recorded for mapping back.
// A cluster is a code point plus the non-starters (combining class != 0)
// after it; only clusters that decompose or need their marks reordered are
// normalized, so the common case appends text unchanged.
inline Canonical canonicalize(const QString &text) {
    Canonical c;
    const int n = text.size();
    c.nfd.reserve(n + 16);
    qint64 orig = 0, nfdBytes = 0;
    int i = 0;
    while (i < n) {
        int units = 0;
        const uint first = codePointAt(text, i, &units);
        int j = i + units;
        qint64 clusterBytes = utf8Len(first);
        bool special = QChar::decompositionTag(first) == QChar::Canonical;
        int marks = 0;
        int lastCcc = 0;
        bool reorder = false;
        while (j < n) {
            const uint cp = codePointAt(text, j, &units);
            const int ccc = QChar::combiningClass(cp);
            if (ccc == 0) break;
            if (++marks > 1 && ccc < lastCcc) reorder = true;
            lastCcc = ccc;
            if (QChar::decompositionTag(cp) == QChar::Canonical) special = true;
            clusterBytes += utf8Len(cp);
            j += units;
        }
        if (special || reorder) {
            const QString piece = text.mid(i, j - i).normalized(QString::NormalizationForm_D);
            qint64 pieceBytes = 0;
            for (int k = 0; k < piece.size();) {
                pieceBytes += utf8Len(codePointAt(piece, k, &units));
                k += units;
            }
            c.changed.append({nfdBytes, nfdBytes + pieceBytes, orig, orig + clusterBytes});
            c.nfd += piece;
            nfdBytes += pieceBytes;
        } else {
            c.nfd.append(text.constData() + i, j - i);
            nfdBytes += clusterBytes;
        }
        orig += clusterBytes;
        i = j;
    }
    return c;
}

// Map an NFD byte position to the original; false when it falls inside a
// changed stretch (a match that would start or end inside a character).
inline bool mapBack(const QVector<Changed> &changed, qint64 p, qint64 *out) {
    auto it = std::upper_bound(changed.begin(), changed.end(), p,
                               [](qint64 v, const Changed &c) { return v < c.nfdStart; });
    if (it == changed.begin()) { *out = p; return true; }
    const Changed &c = *(it - 1);
    if (p == c.nfdStart) { *out = c.origStart; return true; }
    if (p < c.nfdEnd) return false;
    *out = p - (c.nfdEnd - c.origEnd);
    return true;
}

// True when UTF-16 index `idx` falls strictly inside an emoji cluster, so a
// match starting or ending there would split a flag or a ZWJ sequence.
inline bool splitsEmojiCluster(const QString &text, int idx) {
    if (idx <= 0 || idx >= text.size()) return false;
    if (text.at(idx - 1).unicode() < 0x80 && text.at(idx).unicode() < 0x80) return false;
    const int start = Grapheme::clusterStartAtOrBefore(text, idx);
    if (start == idx) return false;
    return Grapheme::isEmojiCluster(text, start, Grapheme::clusterEnd(text, start));
}

// Word characters for whole-word checks: letters, digits, marks, joiners,
// '_' (UnicodeText::isWordChar), extended to supplementary-plane letters.
inline bool wordCharBefore(const QString &t, int at) {
    if (at <= 0) return false;
    const QChar c = t.at(at - 1);
    if (c.isLowSurrogate() && at >= 2 && t.at(at - 2).isHighSurrogate()) {
        const uint cp = QChar::surrogateToUcs4(t.at(at - 2), c);
        return QChar::isLetterOrNumber(cp) || QChar::isMark(cp);
    }
    return UnicodeText::isWordChar(c);
}
inline bool wordCharAt(const QString &t, int at) {
    if (at >= t.size()) return false;
    int units = 0;
    const uint cp = codePointAt(t, at, &units);
    return units == 2 ? (QChar::isLetterOrNumber(cp) || QChar::isMark(cp))
                      : UnicodeText::isWordChar(t.at(at));
}

// A span with its UTF-16 position in the text it came from.
struct Span16 {
    int start, length;
};

// Drop spans that would split an emoji cluster, and (whole word) spans with
// a word character on either side. Spans must be sorted and not overlap,
// as every search here returns them. `out16`, when given, receives the
// kept spans' UTF-16 positions.
inline QVector<Match> filterSpans(const QString &text, const QVector<Match> &spans,
                                  bool wholeWord, QVector<Span16> *out16 = nullptr) {
    QVector<Match> out;
    if (spans.isEmpty()) return out;
    qint64 byte = 0;
    int idx = 0, units = 0;
    auto advanceTo = [&](qint64 target) {
        while (byte < target && idx < text.size()) {
            byte += utf8Len(codePointAt(text, idx, &units));
            idx += units;
        }
        return idx;
    };
    const bool ascii = isAscii(text);
    for (const Match &m : spans) {
        const int s = advanceTo(qint64(m.start));
        const int e = advanceTo(qint64(m.start + m.length));
        if (wholeWord && (wordCharBefore(text, s) || wordCharAt(text, e))) continue;
        if (!ascii && (splitsEmojiCluster(text, s) || splitsEmojiCluster(text, e))) continue;
        out.append(m);
        if (out16) out16->append({s, e - s});
    }
    return out;
}

// Literal search: canonical equivalence, optional case folding, optional
// whole word. Spans are UTF-8 byte ranges into `text`.
inline QVector<Match> findLiteral(const QString &text, const QString &needle,
                                  bool caseSensitive, bool wholeWord,
                                  QVector<Span16> *out16 = nullptr) {
    if (needle.isEmpty()) return {};
    QVector<Match> spans;
    if (isAscii(text) && isAscii(needle)) {
        spans = RustCore::findAll(text, needle, false, caseSensitive, false);
    } else {
        const Canonical c = canonicalize(text);
        const QString nfdNeedle = needle.normalized(QString::NormalizationForm_D);
        if (c.changed.isEmpty() && nfdNeedle == needle) {
            spans = RustCore::findAll(text, needle, false, caseSensitive, false);
        } else {
            for (const Match &m : RustCore::findAll(c.nfd, nfdNeedle, false, caseSensitive,
                                                    false)) {
                qint64 a = 0, b = 0;
                if (!mapBack(c.changed, qint64(m.start), &a)) continue;
                if (!mapBack(c.changed, qint64(m.start + m.length), &b)) continue;
                spans.append({size_t(a), size_t(b - a)});
            }
        }
    }
    return filterSpans(text, spans, wholeWord, out16);
}

// `text` with every span replaced by `replacement` (taken literally).
inline QString spliceAll(const QString &text, const QVector<Match> &spans,
                         const QString &replacement) {
    if (spans.isEmpty()) return text;
    const QByteArray src = text.toUtf8();
    const QByteArray rep = replacement.toUtf8();
    QByteArray out;
    out.reserve(src.size() + spans.size() * (rep.size() + 1));
    qint64 at = 0;
    for (const Match &m : spans) {
        out.append(src.constData() + at, int(qint64(m.start) - at));
        out.append(rep);
        at = qint64(m.start + m.length);
    }
    out.append(src.constData() + at, int(src.size() - at));
    return QString::fromUtf8(out);
}

} // namespace TextSearch

#endif
