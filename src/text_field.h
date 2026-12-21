// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_TEXT_FIELD_H
#define NOTEPATRA_TEXT_FIELD_H

// Alt+X and the Emoji & Symbols picker act on what has focus: the current
// editor, or a plain text field of the main window (the AI prompt, a search box).

#include "unicode_hex.h"

#include <QString>

class QWidget;

namespace NpTextField {

// A QLineEdit with normal echo (never a password) or a QPlainTextEdit, read-only or not.
bool isField(const QWidget *w);
// The same, and writable.
bool isPlainField(const QWidget *w);

// What Alt+X and the picker act on: `editor` when it has focus; the focused
// field (an editable combo box gives its line edit); `editor` when focus is
// in nothing or in a widget that takes no text (a list, tab bar, button);
// null for any other input (password, combo box, spin box, another editor view).
QWidget *target(QWidget *focus, QWidget *editor);

// Insert at the field's cursor, replacing its selection, only if the whole
// text fits (max length, validator). Returns false when nothing was inserted.
bool insert(QWidget *field, const QString &text);

// Alt+X in a plain field. Returns an error message, or empty on success.
QString toggleUnicode(QWidget *field, NpUnicodeHex::Known known = nullptr);

}  // namespace NpTextField

#endif
