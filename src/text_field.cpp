// SPDX-License-Identifier: GPL-3.0-or-later

#include "text_field.h"

#include "editor.h"

#include <Qsci/qsciscintillabase.h>

#include <QAbstractButton>
#include <QAbstractItemView>
#include <QAbstractSpinBox>
#include <QAbstractSlider>
#include <QComboBox>
#include <QCoreApplication>
#include <QLineEdit>
#include <QMenuBar>
#include <QPlainTextEdit>
#include <QPointer>
#include <QTextBlock>
#include <QTextCursor>
#include <QTabBar>
#include <QTextEdit>
#include <QToolBar>
#include <QValidator>

namespace NpTextField {

bool isField(const QWidget *w) {
    if (!w || !w->isEnabled()) return false;
    if (auto *le = qobject_cast<const QLineEdit *>(w)) return le->echoMode() == QLineEdit::Normal;
    return qobject_cast<const QPlainTextEdit *>(w) != nullptr;
}

bool isPlainField(const QWidget *w) {
    if (!isField(w)) return false;
    if (auto *le = qobject_cast<const QLineEdit *>(w)) return !le->isReadOnly();
    return !static_cast<const QPlainTextEdit *>(w)->isReadOnly();
}

// Widgets that take no typed text: focus there still means the editor.
static bool takesNoText(const QWidget *w) {
    return qobject_cast<const QAbstractItemView *>(w) || qobject_cast<const QTabBar *>(w) ||
           qobject_cast<const QAbstractButton *>(w) || qobject_cast<const QAbstractSlider *>(w) ||
           qobject_cast<const QMenuBar *>(w) || qobject_cast<const QToolBar *>(w);
}

// Anything else that takes keys or input-method text (a combo box, spin box,
// another editor view) is somewhere the user is typing too.
static bool takesText(const QWidget *w) {
    if (!w) return false;
    if (qobject_cast<const QLineEdit *>(w) || qobject_cast<const QTextEdit *>(w) ||
        qobject_cast<const QsciScintillaBase *>(w) ||
        qobject_cast<const QAbstractSpinBox *>(w) || qobject_cast<const QComboBox *>(w) ||
        w->testAttribute(Qt::WA_InputMethodEnabled))
        return true;
    return w->findChild<QLineEdit *>(QString(), Qt::FindDirectChildrenOnly) != nullptr;
}

QWidget *target(QWidget *focus, QWidget *editor) {
    if (editor && focus && (focus == editor || editor->isAncestorOf(focus))) return editor;
    // An editable combo box keeps focus itself; its line edit takes the text.
    if (auto *combo = qobject_cast<QComboBox *>(focus))
        if (combo->isEditable() && combo->lineEdit()) focus = combo->lineEdit();
    if (isField(focus)) return focus;
    if (!focus || takesNoText(focus)) return editor;
    if (takesText(focus) || takesText(focus->parentWidget())) return nullptr;
    return editor;
}

// The line edit's text with [from, to) replaced by `text`, if its max length,
// validator and mask allow it.
static bool fits(const QLineEdit *le, int from, int to, const QString &text) {
    if (!le->inputMask().isEmpty()) return false;
    QString next = le->text();
    next.replace(from, to - from, text);
    if (next.size() > le->maxLength()) return false;
    if (const QValidator *v = le->validator()) {
        int pos = from + text.size();
        if (v->validate(next, pos) == QValidator::Invalid) return false;
    }
    return true;
}

bool insert(QWidget *field, const QString &text) {
    if (!isPlainField(field)) return false;
    if (auto *le = qobject_cast<QLineEdit *>(field)) {
        const int from = le->hasSelectedText() ? le->selectionStart() : le->cursorPosition();
        const int to = le->hasSelectedText() ? from + le->selectedText().size() : from;
        if (!fits(le, from, to, text)) return false;
        le->insert(text);
        return true;
    }
    static_cast<QPlainTextEdit *>(field)->insertPlainText(text);
    return true;
}

// Edits made to a field so far (undo and redo count), for Alt+X's memory.
static int edits(QWidget *field) {
    if (!field->property("npEditsWatched").toBool()) {
        field->setProperty("npEditsWatched", true);
        auto bump = [field]() { field->setProperty("npEdits", field->property("npEdits").toInt() + 1); };
        if (auto *le = qobject_cast<QLineEdit *>(field))
            QObject::connect(le, &QLineEdit::textChanged, field, bump);
        else if (auto *pe = qobject_cast<QPlainTextEdit *>(field))
            QObject::connect(pe, &QPlainTextEdit::textChanged, field, bump);
    }
    return field->property("npEdits").toInt();
}

QString toggleUnicode(QWidget *field, NpUnicodeHex::Known known) {
    using namespace NpUnicodeHex;
    // The field, edit count and cursor the last Alt+X left, and the character it made.
    struct Memory {
        QPointer<QWidget> field;
        QString made;
        int edits = -1, pos = -1;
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
    const bool same = mem.field == field && mem.edits == edits(field) && mem.pos == cursor &&
                      !mem.made.isEmpty();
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
    if (le && !fits(le, from, to, r.insert))
        return QCoreApplication::translate("NpTextField", "The result does not fit in this field.");

    const int len = r.insert.size();
    if (le) {
        le->setSelection(from, to - from);
        le->insert(r.insert);
        if (selStart >= 0) le->setSelection(from, len);
        else le->setCursorPosition(from + len);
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
        cursor = tc.position() - base;
    }
    const bool madeChar = r.insert.toUcs4().size() == 1 && !r.insert.startsWith(QLatin1String("U+"));
    mem.field = field;
    mem.edits = edits(field);
    mem.pos = cursor;
    mem.selected = selStart >= 0;
    mem.made = madeChar ? r.insert : QString();
    return QString();
}

}  // namespace NpTextField
