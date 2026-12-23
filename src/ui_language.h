// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef UI_LANGUAGE_H
#define UI_LANGUAGE_H

#include <QList>
#include <QString>

class QCoreApplication;

// Interface language. The translations are compiled into the binary under
// :/i18n/ (notepatra_<code>.qm from translations/*.ts, plus qtbase_<code>.qm
// for Qt's standard buttons and dialogs: Qt's own, or Notepatra's
// translations/qt/qtbase_hi.ts for Hindi). English is the source language
// and needs no catalogue.
//
// Only UI text changes: nothing here touches QLocale::setDefault, so number
// and date parsing (CSV, SQL, JSON) behaves the same in every language.
//
// Environment (testing, screenshots, support):
//   NOTEPATRA_UI_LANGUAGE=<code>  overrides the saved setting, and installs
//       the language as soon as any QCoreApplication exists (also in test
//       binaries linking this file), printing one "notepatra-i18n:" line
//       to stderr; scripts/i18n-suite.sh runs the ctest suite that way.
//   NOTEPATRA_I18N_DIR=<dir>  a folder searched after :/i18n/ for
//       notepatra_<code>.qm / qtbase_<code>.qm (the pseudo-locale, tests
//       that do not embed the resource).
namespace UiLanguage {

struct Language {
    QString code;         // "zh_CN", "ja", ... (as in notepatra_<code>.qm)
    QString nativeName;   // from QLocale(code), e.g. "日本語", "português (Brasil)"
    QString englishName;  // QLocale::languageToString(...), e.g. "Japanese"
};

// The source language; also the fallback for a missing or unknown code.
QString englishCode();

// The code to use at startup: NOTEPATRA_UI_LANGUAGE when set, else the
// configured one.
QString startupCode(const QString &configured);

// Every bundled translation, found by listing :/i18n/notepatra_*.qm.
// English is not in the list (it has no catalogue).
QList<Language> availableLanguages();

// "日本語 (Japanese)": native name, then the English name in parentheses.
// A regional code whose native language name does not show the region gets
// the region's native name too: "português (Brasil) (Portuguese)".
QString displayName(const Language &language);

// Loads notepatra_<code>.qm and, when bundled, qtbase_<code>.qm, replacing
// any translators an earlier call installed. notepatra_en.qm (English
// plural forms of the %n messages, not a language of its own) is installed
// first in every case. Returns the code in effect: the requested one, or
// englishCode() when the code is empty, English, unknown, or its catalogue
// fails to load.
QString install(QCoreApplication &app, const QString &code);

// The code the last install() put in effect; "" before the first call.
QString inEffect();

// Switching live (ui_retranslate.h walks the widgets with these). install()
// answers every tr() through one translator that hands out the same QString
// for a message each time, so a string on screen that shares that data is
// known to be that message.
//
// The language in effect before the last install() that changed it.
QString previous();
// When `shown` is a string tr() returned in this process (the same data,
// not only the same text), the same message in the language now in effect.
bool retranslated(const QString &shown, QString *now);
// When `shown` reads as a template translated in previous() with its %1..%99
// filled in (tr("Tab Width: %1").arg(4)), the same template in the language
// now in effect with the same arguments. Only templates of the classes in
// `contexts` (tr() contexts, innermost first) that have words of their own;
// none when two of them match with different results.
bool retranslatedTemplate(const QString &shown, const QStringList &contexts, QString *now);
// When `shown` is a key sequence as QKeySequence::NativeText wrote it in
// previous() ("Strg+Umschalt+S"), the same keys in the language now in
// effect ("Ctrl+Shift+S"). Also applied to the arguments of a template.
bool retranslatedKeys(const QString &shown, QString *now);

}  // namespace UiLanguage

#endif
