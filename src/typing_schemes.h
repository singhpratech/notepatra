// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_TYPING_SCHEMES_H
#define NOTEPATRA_TYPING_SCHEMES_H

#include <QString>
#include <QVector>

#include <algorithm>

// The phonetic typing languages the engine offers, in menu order: Indian
// languages, then Korean, Japanese, Chinese, then the European accent
// schemes, then anything else in the engine's order. Filled once by
// MainWindow (tests may fill it first); header-only so Preferences links
// without the engine.
struct TypingScheme {
    QString id;      // the engine's scheme id, stored in Config::typingScheme
    QString name;    // English name ("Hindi")
    QString native;  // name in its own script ("हिन्दी")
    QString script;
    QString kind;
    bool nativeDigits = false;  // types ० to ९ when the numerals setting is native
    QString wordChars;          // signs the scheme reads inside a word (".n", "e'")
};

namespace NpTypingDetail {
inline QVector<TypingScheme> &store() {
    static QVector<TypingScheme> s;
    return s;
}

inline int rank(const QString &id) {
    static const char *const kOrder[] = {"hi", "mr", "bn", "ta", "te", "gu", "pa", "kn", "ml",
                                         "ko", "ja", "zh", "fr", "es", "de", "pt"};
    const QString lang = id.section(QLatin1Char('-'), 0, 0).section(QLatin1Char('_'), 0, 0);
    for (int i = 0; i < int(sizeof(kOrder) / sizeof(kOrder[0])); ++i)
        if (lang == QLatin1String(kOrder[i])) return i;
    return 100;
}
}  // namespace NpTypingDetail

inline void npSetTypingSchemes(QVector<TypingScheme> list) {
    std::stable_sort(list.begin(), list.end(), [](const TypingScheme &a, const TypingScheme &b) {
        return NpTypingDetail::rank(a.id) < NpTypingDetail::rank(b.id);
    });
    NpTypingDetail::store() = list;
}

inline const QVector<TypingScheme> &npTypingSchemes() { return NpTypingDetail::store(); }

// The scheme with `id`, else the first one (an empty scheme when none).
inline TypingScheme npTypingScheme(const QString &id) {
    for (const TypingScheme &s : npTypingSchemes())
        if (s.id == id) return s;
    return npTypingSchemes().isEmpty() ? TypingScheme() : npTypingSchemes().first();
}

// "हिन्दी (Hindi)"; just the name when both are the same.
inline QString npTypingSchemeLabel(const TypingScheme &s) {
    if (s.native.isEmpty() || s.native == s.name) return s.name;
    return s.native + QStringLiteral(" (") + s.name + QLatin1Char(')');
}

#endif
