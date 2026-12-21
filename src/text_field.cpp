// SPDX-License-Identifier: GPL-3.0-or-later

#include "text_field.h"

#include "editor.h"

#include <Qsci/qsciscintillabase.h>

#include <QAbstractSpinBox>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPointer>
#include <QTextBlock>
#include <QTextCursor>
#include <QTextEdit>

namespace NpTextField {

bool isPlainField(const QWidget *w) {
    if (!w || !w->isEnabled()) return false;
    if (auto *le = qobject_cast<const QLineEdit *>(w))
        return le->echoMode() == QLineEdit::Normal && !le->isReadOnly();
    if (auto *pe = qobject_cast<const QPlainTextEdit *>(w)) return !pe->isReadOnly();
    return false;
}

static bool isTextInput(const QWidget *w) {
    return qobject_cast<const QLineEdit *>(w) || qobject_cast<const QPlainTextEdit *>(w) ||
           qobject_cast<const QTextEdit *>(w) || qobject_cast<const QAbstractSpinBox *>(w) ||
           qobject_cast<const QsciScintillaBase *>(w);
}

QWidget *target(QWidget *focus, QWidget *editor) {
    if (editor && focus && (focus == editor || editor->isAncestorOf(focus))) return editor;
    if (isPlainField(focus)) return focus;
    if (focus && (isTextInput(focus) || isTextInput(focus->parentWidget()))) return nullptr;
    return editor;
}

void insert(QWidget *field, const QString &text) {
    if (auto *le = qobject_cast<QLineEdit *>(field)) le->insert(text);
    else if (auto *pe = qobject_cast<QPlainTextEdit *>(field)) pe->insertPlainText(text);
}

QString toggleUnicode(QWidget *field, NpUnicodeHex::Known known) {
    using namespace NpUnicodeHex;
    // The field, line and cursor the last Alt+X left, and the character it made.
    struct Memory {
        QPointer<QWidget> field;
        QString line, made;
        int pos = -1;
        bool selected = false;
    };
    static Memory mem;

    auto *le = qobject_cast<QLineEdit *>(field);
    auto *pe = qobject_cast<QPlainTextEdit *>(field);
    if (!isPlainField(field)) return QString();
    QString line;
    int base = 0, cursor = 0, selStart = -1, selEnd = -1;
    if (le) {
        line = le->text();
        cursor = le->cursorPosition();
        if (le->hasSelectedText()) {
            selStart = le->selectionStart();
            selEnd = selStart + le->selectedText().size();
        }
    } else {
        const QTextCursor tc = pe->textCursor();
        const QTextBlock block = tc.block();
        line = block.text();
        base = block.position();
        cursor = tc.position() - base;
        if (tc.hasSelection()) {
            selStart = tc.selectionStart() - base;
            selEnd = tc.selectionEnd() - base;
            if (selStart < 0 || selEnd > line.size()) {  // more than one line
                Result r;
                return Editor::unicodeToggleMessage(r, true);
            }
        }
    }
    const bool same = mem.field == field && mem.line == line && mem.pos == cursor && !mem.made.isEmpty();
    Result r;
    int from = 0, to = 0;
    if (selStart >= 0) {
        const QString sel = line.mid(selStart, selEnd - selStart);
        r = same && mem.selected && sel == mem.made ? charToHex(sel) : convertSelection(sel, known);
        from = selStart;
        to = selEnd;
    } else {
        const QString before = line.left(cursor).right(32);
        r = toggle(before, same && !mem.selected && before.endsWith(mem.made), known);
        from = cursor - r.remove;
        to = cursor;
    }
    if (r.error != Error::None) return Editor::unicodeToggleMessage(r, selStart >= 0);

    const int len = r.insert.size();
    if (le) {
        le->setSelection(from, to - from);
        le->insert(r.insert);
        if (selStart >= 0) le->setSelection(from, len);
        else le->setCursorPosition(from + len);
        line = le->text();
        cursor = le->cursorPosition();
    } else {
        QTextCursor tc = pe->textCursor();
        tc.beginEditBlock();
        tc.setPosition(base + from);
        tc.setPosition(base + to, QTextCursor::KeepAnchor);
        tc.insertText(r.insert);
        tc.endEditBlock();
        if (selStart >= 0) {
            tc.setPosition(base + from);
            tc.setPosition(base + from + len, QTextCursor::KeepAnchor);
        }
        pe->setTextCursor(tc);
        line = tc.block().text();
        cursor = tc.position() - base;
    }
    const bool madeChar = r.insert.toUcs4().size() == 1 && !r.insert.startsWith(QLatin1String("U+"));
    mem.field = field;
    mem.line = line;
    mem.pos = cursor;
    mem.selected = selStart >= 0;
    mem.made = madeChar ? r.insert : QString();
    return QString();
}

}  // namespace NpTextField
