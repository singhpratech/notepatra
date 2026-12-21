// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_TEXT_FIELD_H
#define NOTEPATRA_TEXT_FIELD_H

// Alt+X and the Emoji & Symbols picker act on what has focus: the current
// editor, or a plain text field of the main window (the AI prompt, a search box).

#include "unicode_hex.h"

#include <QString>

class QWidget;

namespace NpTextField {

// A writable QLineEdit with normal echo (never a password), or a writable QPlainTextEdit.
bool isPlainField(const QWidget *w);

// What Alt+X and the picker act on: `editor` when it has focus, the focused
// plain field, null for any other text input (password, read-only, another
// editor view), and `editor` again when focus is in no text input at all.
QWidget *target(QWidget *focus, QWidget *editor);

// Insert at the field's cursor, replacing its selection.
void insert(QWidget *field, const QString &text);

// Alt+X in a plain field. Returns an error message, or empty on success.
QString toggleUnicode(QWidget *field, NpUnicodeHex::Known known = nullptr);

}  // namespace NpTextField

#endif
