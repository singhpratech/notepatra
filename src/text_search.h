// SPDX-License-Identifier: GPL-3.0-or-later
//
// Plain-text and regex search over the editor's own UTF-8 bytes.
//
// Every result is a UTF-8 byte range into the ORIGINAL text, the only
// coordinates the editor and Scintilla understand. The search runs on those
// bytes directly (Scintilla's buffer, no QString copy of the document), so a
// 45 MB file costs what the Rust search costs, and Find Next looks only from
// the caret onwards (or back from it), as Scintilla's own Find Next does.
//
// Canonical equivalence: फ़ can be stored as U+095E or as फ + ़ (U+092B
// U+093C); é as U+00E9 or as e + U+0301; two combining marks can be stored
// in either order. For a needle with non-ASCII text, both sides are taken to
// NFD (canonical decomposition + mark reordering) before searching, and every
// match is mapped back to the original bytes. U+0958-U+095F are composition
// exclusions, so NFD (not NFC) is the form both sides meet in. Only the
// stretches that change are rewritten; text with nothing to decompose is
// searched as it is. An ASCII needle can only ever match ASCII bytes, which
// NFD never changes, so it is searched in the original text directly.
//
// Whole word follows Scintilla's rule, as Find Next always did: a match
// counts when it starts where a run of word or punctuation characters
// starts and ends where such a run ends. So `x;` is a whole word in `x;y`
// and `-x` in `a-x`, as in Notepad++. Word characters are the editor's own
// (a lexer may add `#`, `-`, `$`) for ASCII, and for the rest letters,
// digits and marks, plus ZWNJ/ZWJ, which Scintilla counts as spaces and so
// split Hindi words at every half form.
//
// No match may start or end inside an emoji cluster: 🇳🇮 is not found in
// 🇮🇳🇮🇳, and replacing 🇮 never splits a flag or a ZWJ family.
#ifndef NOTEPATRA_TEXT_SEARCH_H
#define NOTEPATRA_TEXT_SEARCH_H

#include "rustbridge.h"
#include "unicode_text.h"
#include "grapheme.h"

#include <QByteArray>
#include <QString>
#include <QVector>
#include <algorithm>
#include <cstring>
#include <limits>

namespace TextSearch {

using Match = RustCore::Match;

inline int utf8Len(uint cp) { return cp < 0x80 ? 1 : cp < 0x800 ? 2 : cp < 0x10000 ? 3 : 4; }

inline bool isAscii(const QString &s) {
    for (const QChar c : s)
        if (c.unicode() >= 0x80) return false;
    return true;
}

// ── UTF-8 ────────────────────────────────────────────────────────────────────

// The code point starting at byte `pos` (a character boundary), its length
// in `*n`. Malformed bytes read as U+FFFD, one byte long.
inline uint decodeAt(const char *d, qint64 len, qint64 pos, int *n) {
    const auto b = [&](qint64 i) { return uchar(d[i]); };
    const uint c = b(pos);
    *n = 1;
    if (c < 0x80) return c;
    const int need = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : -1;
    if (need < 0 || pos + need >= len) return 0xFFFD;
    uint cp = c & (0x3F >> need);
    for (int k = 1; k <= need; ++k) {
        const uint t = b(pos + k);
        if ((t & 0xC0) != 0x80) return 0xFFFD;
        cp = (cp << 6) | (t & 0x3F);
    }
    *n = need + 1;
    return cp;
}

// The code point that ends at byte `pos`.
inline uint decodeBefore(const char *d, qint64 len, qint64 pos, int *n) {
    qint64 s = pos - 1;
    for (int k = 0; k < 3 && s > 0 && (uchar(d[s]) & 0xC0) == 0x80; ++k) --s;
    const uint cp = decodeAt(d, len, s, n);
    if (s + *n != pos) { *n = 1; return 0xFFFD; }
    return cp;
}

// The editor's word characters among ASCII (Scintilla's SCI_GETWORDCHARS);
// empty means Scintilla's default, letters, digits and '_'.
struct WordChars {
    bool ascii[128] = {};
    WordChars() {
        for (int c = 0; c < 128; ++c)
            ascii[c] = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') ||
                       (c >= 'A' && c <= 'Z') || c == '_';
    }
    explicit WordChars(const QByteArray &chars) {
        if (chars.isEmpty()) { *this = WordChars(); return; }
        for (const char ch : chars)
            if (uchar(ch) < 128) ascii[uchar(ch)] = true;
    }
};

// Scintilla's character classes for word boundaries.
enum class CharClass { Space, NewLine, Word, Punctuation };

inline CharClass classOf(uint cp, const WordChars &wc) {
    if (cp < 0x80) {
        if (cp == '\r' || cp == '\n') return CharClass::NewLine;
        if (cp < 0x20 || cp == ' ') return CharClass::Space;
        return wc.ascii[cp] ? CharClass::Word : CharClass::Punctuation;
    }
    if (cp == 0x200C || cp == 0x200D) return CharClass::Word;
    switch (QChar::category(cp)) {
    case QChar::Letter_Uppercase: case QChar::Letter_Lowercase: case QChar::Letter_Titlecase:
    case QChar::Letter_Modifier: case QChar::Letter_Other:
    case QChar::Number_DecimalDigit: case QChar::Number_Letter: case QChar::Number_Other:
    case QChar::Mark_NonSpacing: case QChar::Mark_SpacingCombining: case QChar::Mark_Enclosing:
        return CharClass::Word;
    case QChar::Separator_Line: case QChar::Separator_Paragraph:
        return CharClass::NewLine;
    case QChar::Separator_Space: case QChar::Other_Control: case QChar::Other_Format:
    case QChar::Other_Surrogate: case QChar::Other_PrivateUse: case QChar::Other_NotAssigned:
        return CharClass::Space;
    default:
        return CharClass::Punctuation;
    }
}

inline CharClass classBefore(const char *d, qint64 len, qint64 pos, const WordChars &wc) {
    int n = 0;
    return classOf(decodeBefore(d, len, pos, &n), wc);
}
inline CharClass classAt(const char *d, qint64 len, qint64 pos, const WordChars &wc) {
    int n = 0;
    return classOf(decodeAt(d, len, pos, &n), wc);
}

// Scintilla's Document::IsWordStartAt / IsWordEndAt.
inline bool isWordStartAt(const char *d, qint64 len, qint64 pos, const WordChars &wc) {
    if (pos >= len) return false;
    if (pos <= 0) return true;
    const CharClass at = classAt(d, len, pos, wc);
    return (at == CharClass::Word || at == CharClass::Punctuation) &&
           at != classBefore(d, len, pos, wc);
}
inline bool isWordEndAt(const char *d, qint64 len, qint64 pos, const WordChars &wc) {
    if (pos <= 0) return false;
    if (pos >= len) return true;
    const CharClass before = classBefore(d, len, pos, wc);
    return (before == CharClass::Word || before == CharClass::Punctuation) &&
           before != classAt(d, len, pos, wc);
}

// True when byte `pos` falls strictly inside an emoji cluster, so a match
// starting or ending there would split a flag or a ZWJ sequence. Decided on
// the few hundred bytes around `pos`.
inline bool splitsEmojiAt(const char *d, qint64 len, qint64 pos) {
    if (pos <= 0 || pos >= len) return false;
    if (uchar(d[pos - 1]) < 0x80 && uchar(d[pos]) < 0x80) return false;
    constexpr qint64 kSpan = 256;
    qint64 ws = std::max<qint64>(0, pos - kSpan);
    while (ws > 0 && (uchar(d[ws]) & 0xC0) == 0x80) --ws;
    qint64 we = (std::min)(len, pos + kSpan);
    while (we < len && (uchar(d[we]) & 0xC0) == 0x80) ++we;
    const QString window = QString::fromUtf8(d + ws, int(we - ws));
    const int idx = QString::fromUtf8(d + ws, int(pos - ws)).size();
    if (idx <= 0 || idx >= window.size()) return false;
    const int start = Grapheme::clusterStartAtOrBefore(window, idx);
    if (start == idx) return false;
    return Grapheme::isEmojiCluster(window, start, Grapheme::clusterEnd(window, start));
}

// ── Canonical equivalence (NFD) on UTF-8 ─────────────────────────────────────

// A stretch of the original text whose NFD differs from it (byte offsets).
struct Changed {
    qint64 nfdStart, nfdEnd, origStart, origEnd;
};

struct Canonical {
    bool unchanged = true;     // NFD == the original: search the original
    QByteArray nfd;            // NFD bytes (only when !unchanged)
    QVector<Changed> changed;  // sorted by position
};

// NFD of `d[0, len)`. A cluster is a code point plus the non-starters
// (combining class != 0) after it; only clusters that decompose or need
// their marks reordered are rewritten. Nothing is copied until the first one.
inline Canonical canonicalize(const char *d, qint64 len) {
    Canonical c;
    qint64 i = 0, nfdBytes = 0;
    while (i < len) {
        // ASCII never decomposes; it is a cluster of its own unless a
        // combining mark follows. Runs of it are skipped eight bytes at a
        // time, up to the character before the next non-ASCII byte.
        if (uchar(d[i]) < 0x80) {
            qint64 k = i + 1;
            while (k + 8 <= len) {
                quint64 w;
                std::memcpy(&w, d + k, 8);
                if (w & 0x8080808080808080ULL) break;
                k += 8;
            }
            while (k < len && uchar(d[k]) < 0x80) ++k;
            const qint64 runEnd = k < len ? k - 1 : k;  // keep a possible starter
            if (runEnd > i) {
                if (!c.unchanged) c.nfd.append(d + i, int(runEnd - i));
                nfdBytes += runEnd - i;
                i = runEnd;
                continue;
            }
        }
        int n = 0;
        const uint first = decodeAt(d, len, i, &n);
        qint64 j = i + n;
        bool special = first >= 0x80 && QChar::decompositionTag(first) == QChar::Canonical;
        int marks = 0, lastCcc = 0;
        bool reorder = false;
        while (j < len && uchar(d[j]) >= 0x80) {
            const uint cp = decodeAt(d, len, j, &n);
            const int ccc = QChar::combiningClass(cp);
            if (ccc == 0) break;
            if (++marks > 1 && ccc < lastCcc) reorder = true;
            lastCcc = ccc;
            if (QChar::decompositionTag(cp) == QChar::Canonical) special = true;
            j += n;
        }
        if (special || reorder) {
            if (c.unchanged) {
                c.unchanged = false;
                c.nfd.reserve(int(std::min<qint64>(len + len / 8 + 16, 0x7FFFFFF0)));
                c.nfd.append(d, int(i));
            }
            const QByteArray piece =
                QString::fromUtf8(d + i, int(j - i)).normalized(QString::NormalizationForm_D).toUtf8();
            c.changed.append({nfdBytes, nfdBytes + piece.size(), i, j});
            c.nfd += piece;
            nfdBytes += piece.size();
        } else {
            if (!c.unchanged) c.nfd.append(d + i, int(j - i));
            nfdBytes += j - i;
        }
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

// ── Search ───────────────────────────────────────────────────────────────────

struct Query {
    QString pattern;  // regex: the pattern to run; literal: the needle
    bool regex = false;
    bool caseSensitive = false;
    bool wholeWord = false;  // literal only (a regex carries its own \b)
    WordChars wordChars;     // the editor's, for whole word
};

// The Rust search over raw bytes (searched in place; bytes that are not
// UTF-8 match nothing): matches starting in [from, to), at most `limit`.
inline QVector<Match> rawFind(const char *d, qint64 len, const QByteArray &pattern8, bool regex,
                              bool cs, qint64 from, qint64 to, qint64 limit) {
    return RustCore::findFrom(d, len, pattern8, regex, cs, from, to, limit);
}

// Whether a raw match is one the dialog reports.
inline bool keep(const char *d, qint64 len, const Match &m, const Query &q) {
    const qint64 s = qint64(m.start), e = qint64(m.start + m.length);
    if (q.wholeWord && !(s < e && isWordStartAt(d, len, s, q.wordChars) &&
                         isWordEndAt(d, len, e, q.wordChars)))
        return false;
    return !splitsEmojiAt(d, len, s) && !splitsEmojiAt(d, len, e);
}

inline bool usesCanonical(const Query &q) { return !q.regex && !isAscii(q.pattern); }

// Literal matches of a non-ASCII needle in the region [a, b) of the text
// (taken out to whole clusters), canonical equivalence applied, unfiltered.
inline QVector<Match> canonicalSpans(const char *d, qint64 len, const Query &q, qint64 a,
                                     qint64 b) {
    // Region edges on starters, so no cluster is cut in two.
    auto isStarterAt = [&](qint64 p) {
        if (p <= 0 || p >= len) return true;
        if ((uchar(d[p]) & 0xC0) == 0x80) return false;
        if (uchar(d[p]) < 0x80) return true;
        int n = 0;
        return QChar::combiningClass(decodeAt(d, len, p, &n)) == 0;
    };
    while (a > 0 && !isStarterAt(a)) --a;
    while (b < len && !isStarterAt(b)) ++b;
    const QByteArray needle =
        q.pattern.normalized(QString::NormalizationForm_D).toUtf8();
    const Canonical c = canonicalize(d + a, b - a);
    QVector<Match> out;
    if (c.unchanged) {
        for (const Match &m : rawFind(d + a, b - a, needle, false, q.caseSensitive, 0, b - a,
                                      (std::numeric_limits<qint64>::max)()))
            out.append({size_t(qint64(m.start) + a), m.length});
        return out;
    }
    for (const Match &m : rawFind(c.nfd.constData(), c.nfd.size(), needle, false,
                                  q.caseSensitive, 0, c.nfd.size(),
                                  (std::numeric_limits<qint64>::max)())) {
        qint64 s = 0, e = 0;
        if (!mapBack(c.changed, qint64(m.start), &s)) continue;
        if (!mapBack(c.changed, qint64(m.start + m.length), &e)) continue;
        out.append({size_t(s + a), size_t(e - s)});
    }
    return out;
}

// Every match in `d[0, len)`, filtered, in order.
// `dropped`, when given, receives how many engine matches were left out
// (whole word, emoji splits): 0 means the spans are exactly the engine's.
inline QVector<Match> findAll(const char *d, qint64 len, const Query &q, int *dropped = nullptr) {
    QVector<Match> raw;
    if (q.pattern.isEmpty()) return raw;
    if (usesCanonical(q)) {
        raw = canonicalSpans(d, len, q, 0, len);
    } else {
        raw = rawFind(d, len, q.pattern.toUtf8(), q.regex, q.caseSensitive, 0, len,
                      (std::numeric_limits<qint64>::max)());
    }
    QVector<Match> out;
    out.reserve(raw.size());
    for (const Match &m : raw)
        if (keep(d, len, m, q)) out.append(m);
    if (dropped) *dropped = raw.size() - out.size();
    return out;
}

// The next match after the selection [selStart, selEnd) (forward), or the
// last one before it (backward), searching only as far as needed.
inline bool findNext(const char *d, qint64 len, const Query &q, qint64 selStart, qint64 selEnd,
                     bool forward, Match *hit) {
    if (q.pattern.isEmpty()) return false;
    const auto acceptForward = [&](const Match &m) {
        const qint64 a = qint64(m.start);
        return a > selEnd || (a == selEnd && m.length > 0);
    };
    const auto acceptBackward = [&](const Match &m) {
        const qint64 a = qint64(m.start), b = a + qint64(m.length);
        return b <= selStart && !(m.length == 0 && a == selStart);
    };
    const bool canonical = usesCanonical(q);
    const QByteArray pattern8 = q.pattern.toUtf8();
    // The longest original span a canonical match can have (NFD only grows).
    const qint64 margin = canonical ? qint64(pattern8.size()) * 3 + 64 : 0;
    if (forward) {
        if (!canonical) {
            qint64 from = selEnd, skipEmptyAt = -1;
            while (from <= len) {
                const auto raw =
                    rawFind(d, len, pattern8, q.regex, q.caseSensitive, from, len, 64);
                for (const Match &m : raw) {
                    // A batch starts afresh: an empty match where the last
                    // batch's final match ended is not one (as in Count).
                    if (m.length == 0 && qint64(m.start) == skipEmptyAt) continue;
                    if (acceptForward(m) && keep(d, len, m, q)) { *hit = m; return true; }
                }
                if (raw.size() < 64) return false;
                const Match &last = raw.last();
                skipEmptyAt = last.length > 0 ? qint64(last.start + last.length) : -1;
                from = qint64(last.start + last.length) + (last.length == 0 ? 1 : 0);
            }
            return false;
        }
        qint64 a = selEnd, window = 64 * 1024;
        while (a < len) {
            const qint64 b = (std::min)(len, a + window);
            for (const Match &m : canonicalSpans(d, len, q, a, b)) {
                if (b < len && qint64(m.start) >= b - margin) break;
                if (acceptForward(m) && keep(d, len, m, q)) { *hit = m; return true; }
            }
            if (b >= len) return false;
            a = (std::max)(a + 1, b - margin);
            window *= 2;
        }
        return false;
    }
    qint64 window = 64 * 1024;
    while (true) {
        const qint64 a = std::max<qint64>(0, selStart - window);
        QVector<Match> raw;
        if (canonical) {
            raw = canonicalSpans(d, len, q, a, selStart);
        } else {
            raw = rawFind(d, len, pattern8, q.regex, q.caseSensitive, a, selStart,
                          (std::numeric_limits<qint64>::max)());
        }
        for (auto it = raw.crbegin(); it != raw.crend(); ++it)
            if (acceptBackward(*it) && keep(d, len, *it, q)) { *hit = *it; return true; }
        if (a == 0) return false;
        window *= 2;
    }
}

// ── QString conveniences (files on disk, file names, tests) ─────────────────

// A span with its UTF-16 position in the text it came from.
struct Span16 {
    int start, length;
};

// Literal search in a QString: canonical equivalence, optional case
// folding, optional whole word. Spans are UTF-8 byte ranges into `text`;
// `out16`, when given, receives their UTF-16 positions.
inline QVector<Match> findLiteral(const QString &text, const QString &needle,
                                  bool caseSensitive, bool wholeWord,
                                  QVector<Span16> *out16 = nullptr) {
    if (needle.isEmpty()) return {};
    const QByteArray t = text.toUtf8();
    Query q;
    q.pattern = needle;
    q.caseSensitive = caseSensitive;
    q.wholeWord = wholeWord;
    const QVector<Match> spans = findAll(t.constData(), t.size(), q);
    if (out16) {
        qint64 byte = 0;
        int idx = 0;
        auto advanceTo = [&](qint64 target) {
            while (byte < target && idx < text.size()) {
                const QChar c = text.at(idx);
                if (c.isHighSurrogate() && idx + 1 < text.size() &&
                    text.at(idx + 1).isLowSurrogate()) {
                    byte += 4;
                    idx += 2;
                } else {
                    byte += utf8Len(c.unicode());
                    idx += 1;
                }
            }
            return idx;
        };
        for (const Match &m : spans) {
            const int s = advanceTo(qint64(m.start));
            const int e = advanceTo(qint64(m.start + m.length));
            out16->append({s, e - s});
        }
    }
    return spans;
}

// The bytes `d[0, len)` with every span replaced by `replacement`.
inline QByteArray spliceAll(const char *d, qint64 len, const QVector<Match> &spans,
                            const QByteArray &replacement) {
    QByteArray out;
    out.reserve(int(std::min<qint64>(len + qint64(spans.size()) * (replacement.size() + 1),
                                     0x7FFFFFF0)));
    qint64 at = 0;
    for (const Match &m : spans) {
        out.append(d + at, int(qint64(m.start) - at));
        out.append(replacement);
        at = qint64(m.start + m.length);
    }
    out.append(d + at, int(len - at));
    return out;
}

// `text` with every span replaced by `replacement` (taken literally).
inline QString spliceAll(const QString &text, const QVector<Match> &spans,
                         const QString &replacement) {
    if (spans.isEmpty()) return text;
    const QByteArray src = text.toUtf8();
    return QString::fromUtf8(spliceAll(src.constData(), src.size(), spans, replacement.toUtf8()));
}

} // namespace TextSearch

#endif
