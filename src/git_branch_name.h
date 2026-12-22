// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef GIT_BRANCH_NAME_H
#define GIT_BRANCH_NAME_H

#include <QChar>
#include <QString>
#include <QStringList>
#include <QVector>

// Branch names an MCP client may create or switch to, checked before an
// approval card is shown (git check-ref-format --branch is the outer limit).
//
// ASCII: exactly the long-standing allow-list [A-Za-z0-9._/+-] with git's
// structural rules (no leading '-', '/' or '.', no "..", "//", "/.", no
// trailing '/', '.' or ".lock", not "HEAD"). So no space, control, shell
// metacharacter, '@', or any of git's forbidden ~^:?*[\.
//
// Beyond ASCII: letters, digits and marks of any script ("फ़ीचर/नया-काम",
// "修正/バグ", "исправление/вход"), with guards against names that look like
// a different name on the approval card:
//  - no Default_Ignorable code point (drawn as nothing);
//  - a '/'-part never starts with a combining mark or a joiner;
//  - ZWJ/ZWNJ only between two letters/marks of a script that uses them
//    for shaping (Indic, Arabic, Syriac, Mongolian, ...), never Latin;
//  - within one run of letters (a "word": split at digits, '-', '_', '.',
//    '/', '+'), letters from at most one of Latin, Cyrillic, Greek and
//    Armenian, whose look-alikes pass for each other ("mаin" with a
//    Cyrillic а). Separate words may differ: "bugfix/добавить-auth".
namespace GitBranchName {

// Default_Ignorable_Code_Point (Unicode DerivedCoreProperties.txt).
inline bool isDefaultIgnorable(uint u) {
    return u == 0x00AD || u == 0x034F || u == 0x061C || (u >= 0x115F && u <= 0x1160) ||
           (u >= 0x17B4 && u <= 0x17B5) || (u >= 0x180B && u <= 0x180F) ||
           (u >= 0x200B && u <= 0x200F) || (u >= 0x202A && u <= 0x202E) ||
           (u >= 0x2060 && u <= 0x206F) || u == 0x3164 || (u >= 0xFE00 && u <= 0xFE0F) ||
           u == 0xFEFF || u == 0xFFA0 || (u >= 0xFFF0 && u <= 0xFFF8) ||
           (u >= 0x1BCA0 && u <= 0x1BCA3) || (u >= 0x1D173 && u <= 0x1D17A) ||
           (u >= 0xE0000 && u <= 0xE0FFF);
}

inline bool isLetter(uint u) {
    switch (QChar::category(u)) {
    case QChar::Letter_Uppercase:
    case QChar::Letter_Lowercase:
    case QChar::Letter_Titlecase:
    case QChar::Letter_Modifier:
    case QChar::Letter_Other:
        return true;
    default:
        return false;
    }
}

inline bool isMark(uint u) {
    const QChar::Category c = QChar::category(u);
    return c == QChar::Mark_NonSpacing || c == QChar::Mark_SpacingCombining ||
           c == QChar::Mark_Enclosing;
}

inline bool isJoiner(uint u) { return u == 0x200C || u == 0x200D; }

// Scripts in which ZWJ/ZWNJ change how letters join or form conjuncts.
inline bool isJoiningScript(QChar::Script s) {
    switch (s) {
    case QChar::Script_Arabic:
    case QChar::Script_Syriac:
    case QChar::Script_Thaana:
    case QChar::Script_Nko:
    case QChar::Script_Mandaic:
    case QChar::Script_Mongolian:
    case QChar::Script_PhagsPa:
    case QChar::Script_Devanagari:
    case QChar::Script_Bengali:
    case QChar::Script_Gurmukhi:
    case QChar::Script_Gujarati:
    case QChar::Script_Oriya:
    case QChar::Script_Tamil:
    case QChar::Script_Telugu:
    case QChar::Script_Kannada:
    case QChar::Script_Malayalam:
    case QChar::Script_Sinhala:
    case QChar::Script_Tibetan:
    case QChar::Script_Myanmar:
    case QChar::Script_Khmer:
    case QChar::Script_Balinese:
    case QChar::Script_Javanese:
        return true;
    default:
        return false;
    }
}

// Latin / Cyrillic / Greek / Armenian bit of a letter, 0 for other scripts.
inline int confusableScriptBit(uint u) {
    switch (QChar::script(u)) {
    case QChar::Script_Latin: return 1;
    case QChar::Script_Cyrillic: return 2;
    case QChar::Script_Greek: return 4;
    case QChar::Script_Armenian: return 8;
    default: return 0;
    }
}

inline bool nonAsciiCharOk(uint u) {
    if (isJoiner(u)) return true;  // placement checked by the caller
    if (isDefaultIgnorable(u)) return false;
    switch (QChar::category(u)) {
    case QChar::Number_DecimalDigit:
    case QChar::Number_Letter:
    case QChar::Number_Other:
        return true;
    default:
        return isLetter(u) || isMark(u);
    }
}

inline bool isValid(const QString &n) {
    if (n.isEmpty() || n.size() > 200) return false;
    QVector<uint> cps;
    cps.reserve(n.size());
    for (int i = 0; i < n.size(); ++i) {
        uint u = n.at(i).unicode();
        if (QChar::isHighSurrogate(u)) {
            if (i + 1 >= n.size() || !n.at(i + 1).isLowSurrogate()) return false;
            u = QChar::surrogateToUcs4(n.at(i), n.at(i + 1));
            ++i;
        } else if (QChar::isLowSurrogate(u)) {
            return false;
        }
        if (u < 0x80) {
            const bool ok = (u >= 'a' && u <= 'z') || (u >= 'A' && u <= 'Z') ||
                            (u >= '0' && u <= '9') || u == '.' || u == '_' || u == '/' ||
                            u == '+' || u == '-';
            if (!ok) return false;
        } else if (!nonAsciiCharOk(u)) {
            return false;
        }
        cps.append(u);
    }
    if (n.startsWith(QLatin1Char('-')) || n.startsWith(QLatin1Char('/')) ||
        n.endsWith(QLatin1Char('/')) || n.endsWith(QLatin1Char('.')) ||
        n.endsWith(QLatin1String(".lock")) || n.contains(QLatin1String("..")) ||
        n.contains(QLatin1String("//")) || n.contains(QLatin1String("/.")) ||
        n.startsWith(QLatin1Char('.')) || n == QLatin1String("HEAD"))
        return false;

    // Script of the letter a mark or joiner leans on (walking back over
    // marks, whose own script is often Inherited).
    auto baseScriptBefore = [&](int k) -> QChar::Script {
        for (int j = k; j >= 0; --j) {
            if (isLetter(cps.at(j))) return QChar::script(cps.at(j));
            if (!isMark(cps.at(j))) break;
        }
        return QChar::Script_Unknown;
    };
    int wordScripts = 0;  // confusable-script bits of the current run of letters
    for (int k = 0; k < cps.size(); ++k) {
        const uint u = cps.at(k);
        const bool partStart = k == 0 || cps.at(k - 1) == '/';
        if (partStart && (isMark(u) || isJoiner(u))) return false;
        if (isJoiner(u)) {
            if (k + 1 >= cps.size()) return false;
            const uint next = cps.at(k + 1);
            if (!isLetter(next) && !isMark(next)) return false;
            const QChar::Script before = baseScriptBefore(k - 1);
            const QChar::Script after =
                isLetter(next) ? QChar::script(next) : baseScriptBefore(k - 1);
            if (!isJoiningScript(before) || !isJoiningScript(after)) return false;
            continue;  // a joiner does not end the word
        }
        if (isLetter(u)) {
            wordScripts |= confusableScriptBit(u);
            if ((wordScripts & (wordScripts - 1)) != 0) return false;
        } else if (!isMark(u)) {
            wordScripts = 0;  // digit, '-', '_', '.', '/', '+': a new word starts
        }
    }
    return true;
}

// For the approval card: a name with any non-ASCII code point also shows
// every one as U+XXXX, so look-alike letters cannot pass for each other.
// "U+0915 U+094D ..." (empty for an ASCII name); the card adds the label.
inline QString codePointList(const QString &n) {
    bool ascii = true;
    for (const QChar c : n)
        if (c.unicode() >= 0x80) ascii = false;
    if (ascii) return QString();
    QStringList parts;
    const QVector<uint> cps = n.toUcs4();
    for (int k = 0; k < cps.size() && k < 80; ++k)
        parts << QStringLiteral("U+%1").arg(cps.at(k), 4, 16, QLatin1Char('0')).toUpper();
    if (cps.size() > 80) parts << QStringLiteral("…");
    return parts.join(QLatin1Char(' '));
}

}  // namespace GitBranchName

#endif
