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

}  // namespace NpText

#endif
