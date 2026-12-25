// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_FONTS_H
#define NOTEPATRA_FONTS_H

#include <QFont>
#include <QFontDatabase>
#include <QGuiApplication>
#include <QHash>
#include <QPointer>
#include <QStringList>

#include "config.h"

// The installed font families, read from QFontDatabase once and again only
// after the font database changes (Qt signals fonts the app registers or
// removes, such as a font pack). Every file opened asked for the whole list
// again: a fresh QFontDatabase, about 1 ms each, half a second for a
// 100-tab session.
#define NOTEPATRA_FONT_FAMILY_CACHE 1
struct NpInstalledFamilies {
    QStringList families;
    QHash<QString, QString> byFoldedName;  // case-folded name -> first family so named
    bool loaded = false;
    int reads = 0;  // QFontDatabase reads so far (tests)
};

inline NpInstalledFamilies &notepatraFontFamilyCache() {
    static NpInstalledFamilies cache;
    return cache;
}

// Forget the list; the next lookup reads it again.
inline void notepatraFontFamiliesChanged() { notepatraFontFamilyCache().loaded = false; }

inline const NpInstalledFamilies &notepatraInstalledFamilies() {
    NpInstalledFamilies &c = notepatraFontFamilyCache();
    static QPointer<QGuiApplication> watched;
    if (qGuiApp && watched != qGuiApp) {
        watched = qGuiApp;
        c.loaded = false;
        QObject::connect(qGuiApp, &QGuiApplication::fontDatabaseChanged, qGuiApp,
                         []() { notepatraFontFamiliesChanged(); });
    }
    if (!c.loaded) {
        c.families = QFontDatabase().families();
        c.byFoldedName.clear();
        for (const QString &f : qAsConst(c.families)) {
            const QString key = f.toCaseFolded();
            if (!c.byFoldedName.contains(key)) c.byFoldedName.insert(key, f);
        }
        c.loaded = true;
        ++c.reads;
    }
    return c;
}

// The installed family named `name` (any case), as the font database spells
// it; empty when none is.
inline QString notepatraInstalledFamily(const QString &name) {
    return notepatraInstalledFamilies().byFoldedName.value(name.toCaseFolded());
}

inline QString notepatraFirstAvailableFamily(const QStringList &candidates) {
    for (const QString &candidate : candidates) {
        const QString family = notepatraInstalledFamily(candidate);
        if (!family.isEmpty()) return family;
    }
    return QString();
}

inline QString notepatraDefaultUiFamily() {
    const QString family = notepatraFirstAvailableFamily({
        "Inter",
        "SF Pro Text",
        "Segoe UI",
        "Noto Sans",
        "Cantarell",
        "Ubuntu",
        "DejaVu Sans",
        "Arial"
    });
    return family.isEmpty() ? QStringLiteral("Sans Serif") : family;
}

inline QString notepatraDefaultCodeFamily() {
    // v0.1.42 — broadened the curated monospace chain. The picker walks
    // this list top-down and uses the first one installed on the user's
    // system. To override, set Config::fontFamily in
    // ~/.config/notepatra/config.json (UI font picker arrives in v0.1.43).
    //
    // Order: hand-tuned. Modern proportional-ligature designer fonts
    // first (Geist / Berkeley / MonoLisa / Commit Mono / JetBrains /
    // Cascadia / Monaspace / IBM Plex), then platform-native classics
    // (SF Mono / Menlo / Consolas), then the always-available Linux
    // distro defaults (DejaVu / Liberation / Noto Sans Mono / Cousine).
    const QString family = notepatraFirstAvailableFamily({
        "Geist Mono",          // Vercel, 2024 — modern, very readable
        "Berkeley Mono",       // Berkeley Graphics — premium, popular w/ devs
        "MonoLisa",            // monolisa.dev — paid but very common
        "Commit Mono",         // commitmono.com — free, neutral, modern
        "JetBrains Mono",      // JetBrains — bundled with their IDEs
        "Cascadia Code",       // Microsoft — Windows Terminal default
        "IBM Plex Mono",       // IBM — well-tested across platforms
        "Monaspace Neon",      // GitHub Next — texture-healing variants
        "Monaspace Krypton",
        "Input Mono",          // input.djr.com
        "Fira Code",           // Mozilla, ligatures
        "SF Mono",             // Apple system mono (macOS)
        "Menlo",               // macOS classic
        "Consolas",            // Windows classic
        "DejaVu Sans Mono",    // Linux/Debian default
        "Liberation Mono",     // Red Hat / Fedora default
        "Noto Sans Mono",      // Google fallback
        "Cousine"              // Chromebook / Croscoreboard default
    });
    return family.isEmpty() ? QStringLiteral("Monospace") : family;
}

inline QString notepatraResolvedCodeFamily() {
    const QString configured = Config::instance().fontFamily.trimmed();
    if (!configured.isEmpty() && configured.compare("Consolas", Qt::CaseInsensitive) != 0)
        return configured;
    return notepatraDefaultCodeFamily();
}

inline void notepatraInstallFontFallbacks();  // below

inline QFont notepatraUiFont(int pointSize = -1, int weight = QFont::Normal) {
    notepatraInstallFontFallbacks();
    QFont font(notepatraDefaultUiFamily(), pointSize > 0 ? pointSize : 10, weight);
    font.setStyleStrategy(QFont::PreferAntialias);
    return font;
}

// v0.1.55 — UI font WITH the emoji fallback chain baked in via
// QFont::setFamilies(). Use this for any QLabel / QPushButton / etc. that
// will display emoji glyphs (🌐 💡 🔀 🔎 🤖 etc.). The plain
// notepatraUiFont() above only sets a single family, so on Linux where
// the chosen family (DejaVu Sans, Cantarell, Inter, …) has no emoji
// glyphs, those codepoints render as tofu □. setFamilies() lets Qt's
// text shaper try each family in order until one has the glyph — same
// pattern as CSS `font-family: A, B, C` for QSS-rendered text. Qt5.13+
// supports setFamilies; for older Qt the call is a no-op fallback to
// setFamily(first). The chain mirrors NOTEPATRA_EMOJI_FALLBACK above.
inline QFont notepatraUiFontWithEmoji(int pointSize = -1,
                                      int weight = QFont::Normal) {
    QFont font(notepatraDefaultUiFamily(), pointSize > 0 ? pointSize : 10, weight);
    font.setStyleStrategy(QFont::PreferAntialias);
    QStringList families;
    families << notepatraDefaultUiFamily()
             << "Inter" << "Segoe UI" << "SF Pro Text" << "Noto Sans"
             << "Cantarell" << "Ubuntu" << "DejaVu Sans"
             // Emoji fallbacks — Qt walks these in order for any
             // codepoint the primary family doesn't have.
             << "Apple Color Emoji" << "Segoe UI Emoji"
             << "Noto Color Emoji" << "Twemoji Mozilla"
             << "Twitter Color Emoji" << "Symbola";
    font.setFamilies(families);
    return font;
}

// Fonts that shape Devanagari (conjuncts, vowel-sign reordering), per
// platform: Linux/Android, Windows 8+, older Windows, macOS.
inline QStringList notepatraDevanagariFamilies() {
    return {"Noto Sans Devanagari", "Nirmala UI", "Mangal", "Kohinoor Devanagari",
            "Devanagari Sangam MN", "Lohit Devanagari"};
}

// Colour emoji fonts, per platform. Only the first installed one is used as
// a fallback: a monochrome emoji font found first by Qt's own fallback drew
// flags as two letters and ZWJ families as separate people.
inline QStringList notepatraColorEmojiFamilies() {
    return {"Noto Color Emoji", "Apple Color Emoji", "Segoe UI Emoji", "Twemoji Mozilla"};
}

inline QString notepatraInstalledColorEmojiFamily() {
    static const QString family = notepatraFirstAvailableFamily(notepatraColorEmojiFamilies());
    return family;
}

// Generic names stand for a family chosen elsewhere (fontconfig, the
// platform); Qt on Linux even lists some of them as families.
inline bool notepatraIsGenericFamily(const QString &family) {
    static const QStringList generic = {"monospace", "mono", "sans serif", "sans-serif", "sans",
                                        "serif", "system-ui", "cursive", "fantasy", "emoji",
                                        "math", "fangsong", "ui-monospace", "ui-sans-serif",
                                        "ui-serif"};
    return generic.contains(family.trimmed(), Qt::CaseInsensitive);
}

// A real family installed on this system (not a generic name).
inline bool notepatraFamilyInstalled(const QString &family) {
    if (notepatraIsGenericFamily(family)) return false;
    return !notepatraInstalledFamily(family).isEmpty();
}

// Register script fallbacks for an installed family: Devanagari families,
// then the installed colour emoji font. Monospace fonts carry no Devanagari, and Qt's
// own fallback on Linux picked FreeMono, which draws every letter
// separately: no conjuncts, vowel signs in the wrong place. QScintilla hands
// Qt only a family NAME, so QFont::setFamilies() cannot reach it;
// substitutions are per family name and are what Qt consults when the
// family lacks a glyph. Idempotent and cheap after the first call.
//
// Never for a family that is not installed, generic names included
// ("monospace", "Sans Serif"): Qt tries a missing family's substitutes IN
// ITS PLACE, so "monospace" became Noto Sans Devanagari, a proportional
// font, everywhere a style sheet asked for monospace text.
inline void notepatraEnsureScriptFallbacks(const QString &family) {
    if (family.isEmpty() || !notepatraFamilyInstalled(family)) return;
    const QStringList have = QFont::substitutes(family);
    QStringList add;
    for (const QString &f : notepatraDevanagariFamilies())
        if (!have.contains(f, Qt::CaseInsensitive)) add << f;
    const QString emoji = notepatraInstalledColorEmojiFamily();
    if (!emoji.isEmpty() && !have.contains(emoji, Qt::CaseInsensitive)) add << emoji;
    if (!add.isEmpty()) QFont::insertSubstitutions(family, add);
}

// The same fallbacks for the default families other widgets use (the system
// fixed and UI fonts when they are real families), so Hindi and emoji render
// wherever text is drawn. Monospace text in style sheets and HTML names
// notepatraMonoFamily() first, as generic names get no fallbacks. Once per run.
inline void notepatraInstallFontFallbacks() {
    static bool done = false;
    if (done) return;
    done = true;
    for (const QString &f : {QFontDatabase::systemFont(QFontDatabase::FixedFont).family(),
                             QFontDatabase::systemFont(QFontDatabase::GeneralFont).family(),
                             notepatraDefaultUiFamily(), notepatraDefaultCodeFamily()})
        notepatraEnsureScriptFallbacks(f);
#ifdef Q_OS_MACOS
    // Qt's CoreText font database has no "monospace" (on Linux fontconfig
    // makes it an alias), so a style sheet's closing `monospace` drew in the
    // proportional system font. Qt tries a missing family's substitutes in
    // its place: the code family.
    const QString code = notepatraDefaultCodeFamily();
    if (notepatraFamilyInstalled(code) && QFont::substitutes(QStringLiteral("monospace")).isEmpty())
        QFont::insertSubstitution(QStringLiteral("monospace"), code);
#endif
}

// A concrete monospace family for widgets outside the editor (diff views,
// logs, Markdown code, terminals), with the fallbacks above. Unlike
// notepatraCodeFont() it does not read the config, so light test targets
// that compile a single widget can use it.
inline QString notepatraMonoFamily() {
    notepatraInstallFontFallbacks();
    const QString family = notepatraDefaultCodeFamily();
    notepatraEnsureScriptFallbacks(family);
    return family;
}

inline QFont notepatraMonoFont(int pointSize = 10) {
    QFont font(notepatraMonoFamily(), pointSize);
    font.setFixedPitch(true);
    font.setStyleHint(QFont::Monospace, QFont::PreferAntialias);
    return font;
}

inline QFont notepatraCodeFont(int pointSize = -1, int weight = QFont::Normal) {
    const int resolvedPointSize = pointSize > 0 ? pointSize : qMax(10, Config::instance().fontSize);
    const QString family = notepatraResolvedCodeFamily();
    notepatraInstallFontFallbacks();
    notepatraEnsureScriptFallbacks(family);
    QFont font(family, resolvedPointSize, weight);
    font.setFixedPitch(true);
    font.setStyleHint(QFont::Monospace, QFont::PreferAntialias);
    font.setStyleStrategy(QFont::PreferAntialias);
    return font;
}

// Emoji fallback chain — listed AFTER the text fonts so Qt's HarfBuzz
// text shaper only consults them for codepoints the primary font lacks
// (e.g. SMP-plane emoji like 👋 U+1F44B). Order: macOS → Windows →
// Linux/Android color → Linux monochrome (Symbola) → Twemoji 3rd-party.
//
// v0.1.33 added this after a user reported Linux AI Assistant responses
// showing tofu □ for emoji while Windows rendered them fine — Windows'
// "Segoe UI" family natively chains to "Segoe UI Emoji"; Linux text fonts
// (Noto Sans, DejaVu, Inter, etc.) don't ship emoji glyphs so the chain
// must be explicit.
#define NOTEPATRA_EMOJI_FALLBACK \
    "\"Apple Color Emoji\", \"Segoe UI Emoji\", \"Noto Color Emoji\", " \
    "\"Twemoji Mozilla\", \"Twitter Color Emoji\", \"Symbola\""

#define NOTEPATRA_DEVANAGARI_FALLBACK \
    "\"Noto Sans Devanagari\", \"Nirmala UI\", \"Mangal\", \"Kohinoor Devanagari\", " \
    "\"Devanagari Sangam MN\", \"Lohit Devanagari\""

inline QString notepatraUiCssFamily() {
    return "\"Inter\", \"Segoe UI\", \"SF Pro Text\", \"Noto Sans\", \"Cantarell\", "
           "\"Ubuntu\", \"DejaVu Sans\", " NOTEPATRA_DEVANAGARI_FALLBACK ", "
           NOTEPATRA_EMOJI_FALLBACK ", sans-serif";
}

inline QString notepatraCodeCssFamily() {
    return "\"Geist Mono\", \"Berkeley Mono\", \"MonoLisa\", \"Commit Mono\", "
           "\"JetBrains Mono\", \"Cascadia Code\", \"IBM Plex Mono\", "
           "\"Monaspace Neon\", \"Fira Code\", \"SF Mono\", \"Menlo\", "
           "\"Consolas\", \"DejaVu Sans Mono\", \"Liberation Mono\", "
           "\"Noto Sans Mono\", \"Cousine\", " NOTEPATRA_DEVANAGARI_FALLBACK ", "
           NOTEPATRA_EMOJI_FALLBACK ", monospace";
}

#endif
