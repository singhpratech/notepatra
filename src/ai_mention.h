// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef AI_MENTION_H
#define AI_MENTION_H

#include "unicode_text.h"

#include <QString>

// The `@…` file-mention token that ends at `pos` in `block` (without the
// leading `@`), or a null QString when the caret is not inside one. A token
// starts at an `@` that begins the line or follows a character that is not
// part of a word (so "user@host" is not a mention), and holds no whitespace.
// A vowel sign or other combining mark is part of the word before it:
// "की@x" is no more a mention than "ki@x".
inline QString aiMentionTokenAt(const QString &block, int pos) {
    for (int i = pos - 1; i >= 0; --i) {
        const QChar c = block.at(i);
        if (c == QLatin1Char('@')) {
            if (i == 0) return block.mid(i + 1, pos - i - 1);
            const QChar prev = block.at(i - 1);
            if (!NpText::isNameChar(prev) && !NpText::isJoiner(prev) &&
                prev != QLatin1Char('_'))
                return block.mid(i + 1, pos - i - 1);
            return QString();
        }
        if (c.isSpace()) return QString();
    }
    return QString();
}

#endif
