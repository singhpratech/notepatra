// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

// Typed text QScintilla's key path cannot take. It inserts e->text() only
// when text[0].isPrint(), and hands the whole string to Scintilla as ONE
// character. So:
//   * more than one code point in one event (Hindi InScript ligature keys
//     "क्ष", emoji flags, ZWJ sequences, skin tones, keycaps, emoji + VS16)
//     throws std::runtime_error "UTF32FromUTF8: attempted write beyond end"
//     in QScintilla 2.14.1 and the app aborts;
//   * a supplementary-plane character (😀, 𝒜) starts with a surrogate,
//     which is not isPrint(), so it was silently dropped;
//   * format characters (ZWNJ, ZWJ, ZWSP, U+FEFF) are not isPrint() either,
//     and ZWNJ is a real key on Hindi and Persian layouts.
// Such text goes through QScintilla's input-method commit path, which adds
// one code point at a time through the same typing code (selection
// replacement, overtype, multiple carets, autocomplete triggers), as one
// undo step. Shortcuts (Ctrl/Alt/Meta) and control keys are untouched.
// Shared by Editor and, through install(), the app's plain QsciScintilla views.

#include <QApplication>
#include <QInputMethodEvent>
#include <QKeyEvent>
#include <Qsci/qsciscintilla.h>

namespace NpScintillaKeys {

inline bool needsCommitPath(const QString &text) {
    if (text.isEmpty()) return false;
    // Only a leading control character is a control key ("é\t" aborted too).
    const ushort first = text.at(0).unicode();
    if (first < 0x20 || first == 0x7F) return false;
    return text.size() > 1 || !text.at(0).isPrint();
}

// True when `e` was such text and has been typed (or, read-only, dropped).
inline bool typeAsCommit(QsciScintilla *sci, QKeyEvent *e) {
    const Qt::KeyboardModifiers cmd = Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier;
    if ((e->modifiers() & cmd) || !needsCommitPath(e->text())) return false;
    if (!sci->isReadOnly()) {
        QInputMethodEvent commit;
        commit.setCommitString(e->text());
        sci->beginUndoAction();
        QApplication::sendEvent(sci, &commit);
        sci->endUndoAction();
    }
    e->accept();
    return true;
}

class KeyFilter : public QObject {
public:
    using QObject::QObject;
    bool eventFilter(QObject *obj, QEvent *ev) override {
        if (ev->type() != QEvent::KeyPress) return false;
        auto *sci = qobject_cast<QsciScintilla *>(obj);
        return sci && typeAsCommit(sci, static_cast<QKeyEvent *>(ev));
    }
};

inline void install(QsciScintilla *sci) { sci->installEventFilter(new KeyFilter(sci)); }

}  // namespace NpScintillaKeys
