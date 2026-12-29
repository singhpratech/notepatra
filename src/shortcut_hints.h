// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef SHORTCUT_HINTS_H
#define SHORTCUT_HINTS_H

// Platform shortcut SSOT (Qt maps "Ctrl" to Cmd on macOS) + NativeText hints.

#include <QCoreApplication>
#include <QKeySequence>
#include <QList>
#include <QString>
#include <QStringList>

namespace Shortcuts {

// Cmd+Q must stay Quit on macOS, so the AI toggle keeps only Ctrl+Shift+A.
inline QList<QKeySequence> aiAssistant() {
#ifdef Q_OS_MACOS
    return {QKeySequence(QStringLiteral("Ctrl+Shift+A"))};
#else
    return {QKeySequence(QStringLiteral("Ctrl+Q")), QKeySequence(QStringLiteral("Ctrl+Shift+A"))};
#endif
}

inline QKeySequence quit() {
#ifdef Q_OS_MACOS
    return QKeySequence(QKeySequence::Quit);
#else
    return QKeySequence(QStringLiteral("Alt+F4"));
#endif
}

// Cmd+H is the system Hide on macOS; Qt has no mac Replace binding.
inline QKeySequence replace() {
#ifdef Q_OS_MACOS
    for (const QKeySequence &k : QKeySequence::keyBindings(QKeySequence::Replace))
        if (k != QKeySequence(QStringLiteral("Ctrl+H"))) return k;
    return QKeySequence(QStringLiteral("Ctrl+Alt+F"));
#else
    return QKeySequence(QStringLiteral("Ctrl+H"));
#endif
}

inline QKeySequence fullScreen() {
#ifdef Q_OS_MACOS
    return QKeySequence(QKeySequence::FullScreen);
#else
    return QKeySequence(QStringLiteral("F11"));
#endif
}

// Cmd+` cycles windows on macOS; Control+` matches VS Code's mac terminal key.
inline QKeySequence terminal() {
#ifdef Q_OS_MACOS
    return QKeySequence(QStringLiteral("Meta+`"));
#else
    return QKeySequence(QStringLiteral("Ctrl+`"));
#endif
}

// Send Request in a .http/.rest file. Qt maps Ctrl to Cmd on macOS, so the
// keys there are Cmd+Option+R; hints show it through nativeText().
inline QKeySequence sendHttpRequest() {
    return QKeySequence(QStringLiteral("Ctrl+Alt+R"));
}

// Tools > On-Screen Keyboard (Cmd+Option+K on macOS).
inline QKeySequence onScreenKeyboard() {
    return QKeySequence(QStringLiteral("Ctrl+Alt+K"));
}

// Tools > Git, the Git tool tab (Cmd+Option+G on macOS).
inline QKeySequence gitTool() {
    return QKeySequence(QStringLiteral("Ctrl+Alt+G"));
}

// Tahni's Focus (the task gets the whole tab). On macOS Ctrl+Alt+F is
// Replace (Cmd+Option+F), and Qt runs neither of two shortcuts that share a
// key in one window, so the Mac adds Shift: Cmd+Option+Shift+F.
inline QKeySequence gitFocus() {
#ifdef Q_OS_MACOS
    return QKeySequence(QStringLiteral("Ctrl+Alt+Shift+F"));
#else
    return QKeySequence(QStringLiteral("Ctrl+Alt+F"));
#endif
}

// Phonetic typing on/off (Cmd+Shift+Space on macOS).
inline QKeySequence phoneticTyping() {
    return QKeySequence(QStringLiteral("Ctrl+Shift+Space"));
}

// Edit > Insert > Toggle Unicode Code (Word's Alt+X). Option+X types a
// character on macOS keyboards, so there it is Cmd+Option+X.
inline QKeySequence unicodeToggle() {
#ifdef Q_OS_MACOS
    return QKeySequence(QStringLiteral("Ctrl+Alt+X"));
#else
    return QKeySequence(QStringLiteral("Alt+X"));
#endif
}

// Edit > Insert > Emoji & Symbols. Not Ctrl+; (Fcitx5 clipboard, older IBus emoji).
inline QKeySequence emojiPicker() {
    return QKeySequence(QStringLiteral("Ctrl+Shift+;"));
}

inline QString nativeText(const QKeySequence &k) {
    return k.toString(QKeySequence::NativeText);
}

inline QString hint(const QList<QKeySequence> &keys) {
    QString out;
    for (const QKeySequence &k : keys)
        out = out.isEmpty() ? nativeText(k)
                            //: Two keyboard shortcuts that do the same thing, e.g. "Ctrl+Q or Ctrl+Shift+A".
                            : QCoreApplication::translate("Shortcuts", "%1 or %2").arg(out, nativeText(k));
    return out;
}

inline QString aiAssistantHint() { return hint(aiAssistant()); }
inline QString aiAssistantPrimary() { return nativeText(aiAssistant().first()); }

} // namespace Shortcuts

#endif // SHORTCUT_HINTS_H
