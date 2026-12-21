// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_UNICODE_HEX_H
#define NOTEPATRA_UNICODE_HEX_H

// Alt+X as in Word: hex digits before the caret ("1F525", "U+1F525") become
// that character; a character before the caret becomes its "U+XXXX" form.

#include <QChar>
#include <QString>
#include <QStringList>
#include <QVector>

namespace NpUnicodeHex {

enum class Error { None, Nothing, Surrogate, NonCharacter, OutOfRange, Null, Control, Unassigned };

// Says a code point is assigned when Qt's Unicode tables (13.0 in Qt 5.15) are older.
using Known = bool (*)(uint cp);

// Text a code point may be inserted as.
inline Error checkCodePoint(uint cp, Known known = nullptr) {
    if (cp > 0x10FFFF) return Error::OutOfRange;
    if (cp == 0) return Error::Null;
    // "and" + Alt+X must not turn the d into a carriage return; tab stays allowed.
    if ((cp < 0x20 && cp != 0x09) || (cp >= 0x7F && cp <= 0x9F)) return Error::Control;
    if (cp >= 0xD800 && cp <= 0xDFFF) return Error::Surrogate;
    if ((cp >= 0xFDD0 && cp <= 0xFDEF) || (cp & 0xFFFE) == 0xFFFE) return Error::NonCharacter;
    if (QChar::category(cp) == QChar::Other_NotAssigned && !(known && known(cp)))
        return Error::Unassigned;
    return Error::None;
}

inline QString label(uint cp) {
    return QStringLiteral("U+%1").arg(cp, 4, 16, QLatin1Char('0')).toUpper();
}

// "U+1F44B U+1F3FD" for every code point of `text`.
inline QString labels(const QString &text) {
    QStringList out;
    for (uint cp : text.toUcs4()) out << label(cp);
    return out.join(QLatin1Char(' '));
}

inline bool isHexDigit(QChar c) {
    const ushort u = c.unicode();
    return (u >= '0' && u <= '9') || (u >= 'a' && u <= 'f') || (u >= 'A' && u <= 'F');
}

struct Result {
    int remove = 0;  // UTF-16 units before the caret to replace
    QString insert;
    uint codePoint = 0;
    Error error = Error::Nothing;
};

// The last code point of `before` as its U+ label.
inline Result charToHex(const QString &before) {
    Result r;
    if (before.isEmpty()) return r;
    int n = 1;
    if (before.size() >= 2 && before.at(before.size() - 1).isLowSurrogate() &&
        before.at(before.size() - 2).isHighSurrogate())
        n = 2;
    r.codePoint = before.right(n).toUcs4().value(0);
    r.remove = n;
    r.insert = label(r.codePoint);
    r.error = Error::None;
    return r;
}

// One Alt+X on the text before the caret. `toHex` forces the character to
// code direction (the previous Alt+X just made that character).
inline Result toggle(const QString &before, bool toHex = false, Known known = nullptr) {
    if (toHex) return charToHex(before);
    int i = before.size();
    while (i > 0 && isHexDigit(before.at(i - 1))) --i;
    int digits = before.size() - i;
    // "U+" counts only at the start of a word: "menu+41" is "menu+" and 41.
    const bool prefixed = digits > 0 && i >= 2 && before.at(i - 1) == QLatin1Char('+') &&
                          (before.at(i - 2) == QLatin1Char('U') ||
                           before.at(i - 2) == QLatin1Char('u')) &&
                          (i < 3 || !(before.at(i - 3).isLetterOrNumber() ||
                                      before.at(i - 3) == QLatin1Char('_')));
    if (digits == 0) return charToHex(before);
    Result r;
    if (prefixed) {
        if (digits > 6) {
            r.error = Error::OutOfRange;
            return r;
        }
        const uint cp = before.right(digits).toUInt(nullptr, 16);
        r.codePoint = cp;
        r.error = checkCodePoint(cp, known);
        if (r.error != Error::None) return r;
        r.remove = digits + 2;
        r.insert = QString::fromUcs4(&cp, 1);
        return r;
    }
    // A bare run: its last six, five or four digits, the longest that is a
    // character ("data1F525" is data + U+1F525, "data2603" is data + U+2603).
    // Private use counts only for the whole run; a refusal names the shortest try.
    for (int n = qMin(digits, 6); n >= qMin(digits, 4); --n) {
        const uint cp = before.right(n).toUInt(nullptr, 16);
        const Error e = checkCodePoint(cp, known);
        const bool privateUse = (cp >= 0xE000 && cp <= 0xF8FF) || cp >= 0xF0000;
        if (e == Error::None && n < digits && privateUse) continue;
        r.codePoint = cp;
        r.error = e;
        if (e == Error::None) {
            r.remove = n;
            r.insert = QString::fromUcs4(&cp, 1);
            return r;
        }
    }
    return r;
}

// A whole selection: hex (with or without U+) to its character, or a
// single code point to its label.
inline Result convertSelection(const QString &sel, Known known = nullptr) {
    Result r;
    QString hex = sel.trimmed();
    if (hex.startsWith(QLatin1String("U+"), Qt::CaseInsensitive)) hex = hex.mid(2);
    bool allHex = !hex.isEmpty() && hex.size() <= 6;
    for (QChar c : hex) allHex = allHex && isHexDigit(c);
    if (allHex) {
        const uint cp = hex.toUInt(nullptr, 16);
        r.codePoint = cp;
        r.error = checkCodePoint(cp, known);
        if (r.error == Error::None) {
            r.remove = sel.size();
            r.insert = QString::fromUcs4(&cp, 1);
        }
        return r;
    }
    if (sel.toUcs4().size() == 1) {
        r = charToHex(sel);
        return r;
    }
    return r;  // Error::Nothing
}

}  // namespace NpUnicodeHex

#endif
