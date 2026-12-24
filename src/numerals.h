// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NUMERALS_H
#define NUMERALS_H

#include <QChar>
#include <QString>
#include <QVector>

// Digits for numbers the app itself reports in its UI (owner decision,
// v0.1.139: never mix digit systems on one screen).
//
// With the Hindi interface and Preferences > General > Numbers set to
// Devanagari (the default for Hindi), the status bar, find/search counts,
// Search Results and Project Search rows (line numbers, line:col, match=N%)
// and View > Summary show ० to ९ (U+0966 to U+096F). Everything else keeps
// ASCII digits: document text, the line-number margin, data grids and charts,
// input fields, shortcuts, version numbers, sizes users copy, what Copy and
// the search history file get from a result row, MCP/AI/wire text, logs and
// files.
//
// Set at startup (main.cpp, from the UI language actually installed and
// Config::uiNumerals) and again when Preferences changes either, at once,
// like the language (UiRetranslate::switchTo; the texts showing numbers are
// rebuilt on QEvent::LanguageChange). Header-only so every test target that
// compiles a file using it links without listing another source.
//
// Apply these where a number is formatted for display, never to a whole
// translated sentence (it may carry a file name, a query or a path whose
// digits are not ours to change). Code that reads values back must keep
// them as numbers or ASCII (label properties), never parse displayed text.

// Config values of Config::uiNumerals.
inline QString npNumeralsNative() { return QStringLiteral("native"); }
inline QString npNumeralsLatin() { return QStringLiteral("latin"); }

// Whether a UI language has native digits the app can show. Only Hindi for
// now (owner-approved); the Preferences choice is offered for these only.
inline bool npLanguageHasNativeDigits(const QString &uiLanguage) {
    return uiLanguage == QLatin1String("hi");
}

// The rule main.cpp applies: native digits only for a language that has them
// and a setting that is not "latin" (empty or unknown means the default,
// native).
inline bool npNativeDigitsWanted(const QString &uiLanguage, const QString &numerals) {
    return npLanguageHasNativeDigits(uiLanguage) && numerals != npNumeralsLatin();
}

namespace NpNumeralsDetail {
inline bool &activeFlag() {
    static bool active = false;
    return active;
}
}  // namespace NpNumeralsDetail

inline void npSetNativeDigits(bool on) { NpNumeralsDetail::activeFlag() = on; }
inline bool npNativeDigitsActive() { return NpNumeralsDetail::activeFlag(); }

// Unconditional forms of the two mappers below, for code that builds the
// ASCII and the Devanagari spelling of one row side by side (npDigitTwin).
inline QString npToNativeDigits(const QString &text) {
    QString out = text;
    for (QChar &c : out) {
        const ushort u = c.unicode();
        if (u >= '0' && u <= '9') c = QChar(ushort(0x0966 + (u - '0')));
    }
    return out;
}

// ASCII 0-9 -> Devanagari ०-९ when active; any other character unchanged.
// For text that is entirely a formatted number (or a number with its own
// separators, "1,234", "2.50", "12:34:07"); not for translated sentences.
inline QString npDisplayDigits(const QString &text) {
    return npNativeDigitsActive() ? npToNativeDigits(text) : text;
}

inline QString npDisplayNumber(qint64 n) { return npDisplayDigits(QString::number(n)); }

inline QString npToNativeTemplate(const QString &text) {
    QString out = text;
    bool inPlaceholder = false;
    for (QChar &c : out) {
        const ushort u = c.unicode();
        const bool digit = u >= '0' && u <= '9';
        if (digit && !inPlaceholder) c = QChar(ushort(0x0966 + (u - '0')));
        if (u == '%') inPlaceholder = true;
        else if (u == 'L' && inPlaceholder) continue;  // %L1
        else if (!digit) inPlaceholder = false;
    }
    return out;
}

// For a translated template before any .arg(): the digits that belong to
// the template become native, the numbers of %1..%99 (and %L1) placeholders
// still waiting for .arg() are kept. Two uses:
//   npDisplayTemplate(tr("%n hit(s)", nullptr, n))   the count Qt put in for %n
//   npDisplayTemplate(tr("0 hits for \"%1\"")).arg(query)   a literal digit
// Never after .arg(): the arguments may carry digits that are not ours.
inline QString npDisplayTemplate(const QString &text) {
    return npNativeDigitsActive() ? npToNativeTemplate(text) : text;
}

// A row whose text is copied or saved (Search Results, Project Search) keeps
// two spellings: the ASCII text, which is what Copy and the history file get,
// and the positions of the app's own digits in it (line numbers, counts,
// times). The screen shows the ASCII text with only those positions mapped,
// so a query, a file name or the document's own digits are never touched.
// Build the ASCII and the forced-Devanagari spelling from the same template
// and the same user text; mapping is one UTF-16 unit for one, so the two are
// the same length and differ exactly at the app's digits.
struct NpDigitTwin {
    QString ascii;
    QVector<int> positions;

    QString shown() const {
        if (!npNativeDigitsActive() || positions.isEmpty()) return ascii;
        QString out = ascii;
        for (int i : positions)
            if (i >= 0 && i < out.size()) out[i] = npToNativeDigits(QString(out[i])).at(0);
        return out;
    }
};

inline NpDigitTwin npDigitTwin(const QString &ascii, const QString &native) {
    NpDigitTwin t{ascii, {}};
    if (ascii.size() != native.size()) return t;
    for (int i = 0; i < ascii.size(); ++i)
        if (ascii.at(i) != native.at(i)) t.positions.append(i);
    return t;
}

#endif
