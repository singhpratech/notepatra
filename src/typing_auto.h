// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_TYPING_AUTO_H
#define NOTEPATRA_TYPING_AUTO_H

#include <QLineEdit>
#include <QPlainTextEdit>
#include <QString>
#include <QTextEdit>

// "Turn on typing automatically in text" (Config::typingAuto): phonetic typing
// is on by itself where people write prose, and off where they write code,
// numbers, paths or secrets. Header-only so Preferences links without
// MainWindow. The interface language is read when asked, never cached.

// Stored -1 (never changed): on for a Hindi interface, off otherwise.
inline bool npTypingAutoDefault(const QString &uiLanguage) {
    return uiLanguage.section(QLatin1Char('_'), 0, 0).section(QLatin1Char('-'), 0, 0) ==
           QLatin1String("hi");
}

inline bool npTypingAutoOn(int stored, const QString &uiLanguage) {
    return stored < 0 ? npTypingAutoDefault(uiLanguage) : stored != 0;
}

// A document language people write prose in: plain text (also a new untitled
// tab) and Markdown. Every programming or data language is off (CSV too).
inline bool npTypingAutoLanguage(const QString &language) {
    return language.isEmpty() || language == QLatin1String("Plain Text") ||
           language == QLatin1String("Markdown");
}

// A text field that takes words: not read-only, not a password, no validator
// or input mask, and no input-method hint for digits, numbers, phone numbers,
// e-mail addresses, URLs, Latin only or sensitive data.
inline bool npTypingAutoField(const QWidget *w) {
    constexpr Qt::InputMethodHints notWords =
        Qt::ImhHiddenText | Qt::ImhSensitiveData | Qt::ImhDigitsOnly | Qt::ImhFormattedNumbersOnly |
        Qt::ImhDialableCharactersOnly | Qt::ImhEmailCharactersOnly | Qt::ImhUrlCharactersOnly |
        Qt::ImhLatinOnly | Qt::ImhPreferNumbers;
    if (!w || (w->inputMethodHints() & notWords)) return false;
    if (auto *le = qobject_cast<const QLineEdit *>(w))
        return !le->isReadOnly() && le->echoMode() == QLineEdit::Normal && !le->validator() &&
               le->inputMask().isEmpty();
    if (auto *pe = qobject_cast<const QPlainTextEdit *>(w)) return !pe->isReadOnly();
    if (auto *te = qobject_cast<const QTextEdit *>(w)) return !te->isReadOnly();
    return false;
}

#endif
