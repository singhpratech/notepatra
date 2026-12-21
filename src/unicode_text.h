// SPDX-License-Identifier: GPL-3.0-or-later
//
// What counts as part of a word, for every script.
//
// QChar::isLetterOrNumber() is false for combining marks, so a Devanagari
// word like नाम (न + ा + म) splits at its vowel sign, and कर्म at its virama.
// Joiners (ZWNJ U+200C, ZWJ U+200D) also sit inside Indic words. PCRE's \w,
// even with UseUnicodePropertiesOption, leaves marks out before PCRE2 10.43,
// so Qt regex patterns that capture or bound words use identClass() below.
#ifndef NOTEPATRA_UNICODE_TEXT_H
#define NOTEPATRA_UNICODE_TEXT_H

#include <QChar>
#include <QRegularExpression>
#include <QString>

namespace UnicodeText {

inline bool isJoiner(QChar c) { return c.unicode() == 0x200C || c.unicode() == 0x200D; }

inline bool isWordChar(QChar c) {
    return c.isLetterOrNumber() || c.isMark() || c == QLatin1Char('_') || isJoiner(c);
}

// A PCRE character class for one word character (use with
// QRegularExpression::UseUnicodePropertiesOption).
inline QString identClass() {
    return QStringLiteral("[\\w\\p{M}\\x{200C}\\x{200D}]");
}

// `inner` as a whole word: not preceded or followed by a word character.
// Widen `inner` first if it is a user regex (wrapping adds its own classes).
inline QString wholeWordPattern(const QString &inner) {
    const QString w = identClass();
    return QStringLiteral("(?<!%1)(?:%2)(?!%1)").arg(w, inner);
}

// Rewrite a PCRE pattern so its word escapes cover every script: \w and \W
// gain combining marks and joiners, \b and \B become boundaries over that
// set. Escaped text (\\w, \Q...\E) and POSIX classes are left alone; \W and
// \b inside a [...] class are left as written.
inline QString widenWordEscapes(const QString &p) {
    const QString w = QStringLiteral("\\w\\p{M}\\x{200C}\\x{200D}");
    const QString cls = QLatin1Char('[') + w + QLatin1Char(']');
    QString out;
    out.reserve(p.size() + 16);
    bool inClass = false, inQuote = false;
    for (int i = 0; i < p.size(); ++i) {
        const QChar c = p.at(i);
        if (inQuote) {
            if (c == QLatin1Char('\\') && i + 1 < p.size() && p.at(i + 1) == QLatin1Char('E')) {
                out += QLatin1String("\\E");
                ++i;
                inQuote = false;
            } else {
                out += c;
            }
            continue;
        }
        if (c == QLatin1Char('\\') && i + 1 < p.size()) {
            const QChar n = p.at(++i);
            if (n == QLatin1Char('Q')) {
                inQuote = true;
                out += QLatin1String("\\Q");
            } else if (n == QLatin1Char('w')) {
                out += inClass ? w : cls;
            } else if (!inClass && n == QLatin1Char('W')) {
                out += QLatin1String("[^") + w + QLatin1Char(']');
            } else if (!inClass && n == QLatin1Char('b')) {
                out += QStringLiteral("(?:(?<=%1)(?!%1)|(?<!%1)(?=%1))").arg(cls);
            } else if (!inClass && n == QLatin1Char('B')) {
                out += QStringLiteral("(?:(?<=%1)(?=%1)|(?<!%1)(?!%1))").arg(cls);
            } else {
                out += c;
                out += n;
            }
            continue;
        }
        if (!inClass && c == QLatin1Char('[')) {
            inClass = true;
            out += c;
            if (i + 1 < p.size() && p.at(i + 1) == QLatin1Char('^')) out += p.at(++i);
            if (i + 1 < p.size() && p.at(i + 1) == QLatin1Char(']')) out += p.at(++i);
            continue;
        }
        if (inClass && c == QLatin1Char('[') && i + 1 < p.size() && p.at(i + 1) == QLatin1Char(':')) {
            const int end = p.indexOf(QLatin1String(":]"), i + 2);
            if (end > 0) {
                out += p.mid(i, end + 2 - i);
                i = end + 1;
                continue;
            }
        }
        if (inClass && c == QLatin1Char(']')) inClass = false;
        out += c;
    }
    return out;
}

// A Qt regex whose \w, \d, \b and case folding follow Unicode, with its word
// escapes widened by widenWordEscapes().
inline QRegularExpression unicodeRegex(const QString &pattern,
                                       QRegularExpression::PatternOptions extra = {}) {
    return QRegularExpression(widenWordEscapes(pattern),
                              extra | QRegularExpression::UseUnicodePropertiesOption);
}

} // namespace UnicodeText

#endif
