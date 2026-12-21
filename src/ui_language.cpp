// SPDX-License-Identifier: GPL-3.0-or-later

#include "ui_language.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QLocale>
#include <QPointer>
#include <QRegularExpression>
#include <QTranslator>

#include <algorithm>
#include <cstdio>

namespace {

const QString kResourceDir = QStringLiteral(":/i18n/");
const QString kAppPrefix = QStringLiteral("notepatra_");
const QString kQtPrefix = QStringLiteral("qtbase_");
const QString kSuffix = QStringLiteral(".qm");

// Display order of the Language combo (the owner-approved Preferences
// layout). Only an ordering hint: what is offered comes from the resource
// listing, and a bundled code missing here is appended after these.
const QStringList kDisplayOrder = {
    QStringLiteral("zh_CN"), QStringLiteral("ja"), QStringLiteral("ko"), QStringLiteral("hi"),
    QStringLiteral("fr"),    QStringLiteral("es"), QStringLiteral("de"), QStringLiteral("pt_BR"),
    QStringLiteral("ru")};

QList<QPointer<QTranslator>> &installed() {
    static QList<QPointer<QTranslator>> list;
    return list;
}

void removeInstalled(QCoreApplication &app) {
    for (const QPointer<QTranslator> &t : installed()) {
        if (!t) continue;
        app.removeTranslator(t);
        delete t.data();
    }
    installed().clear();
}

bool loadAndInstall(QCoreApplication &app, const QString &file) {
    if (!QFileInfo::exists(file)) return false;
    auto *t = new QTranslator(&app);
    if (!t->load(file) || t->isEmpty()) {
        delete t;
        return false;
    }
    app.installTranslator(t);
    installed().append(t);
    return true;
}

// The resource first; then NOTEPATRA_I18N_DIR (catalogues not compiled in:
// the pseudo-locale, or test binaries that do not embed the resource).
QString findCatalogue(const QString &prefix, const QString &code) {
    const QString name = prefix + code + kSuffix;
    if (QFileInfo::exists(kResourceDir + name)) return kResourceDir + name;
    const QString dir = qEnvironmentVariable("NOTEPATRA_I18N_DIR");
    if (!dir.isEmpty() && QFileInfo::exists(QDir(dir).filePath(name))) return QDir(dir).filePath(name);
    return QString();
}

bool validCode(const QString &code) {
    static const QRegularExpression re(QStringLiteral("^[a-z]{2,3}(_[A-Z]{2})?$"));
    return re.match(code).hasMatch();
}

// NOTEPATRA_UI_LANGUAGE=<code> installs that language as soon as the
// QCoreApplication exists, in the app and in every test binary that links
// this file, so the whole ctest suite can run translated without touching
// a test (scripts/i18n-suite.sh). One stderr line says it happened.
void installFromEnvironment() {
    const QString wanted = qEnvironmentVariable("NOTEPATRA_UI_LANGUAGE");
    auto *app = QCoreApplication::instance();
    if (wanted.isEmpty() || !app) return;
    const QString got = UiLanguage::install(*app, wanted);
    std::fprintf(stderr, "notepatra-i18n: NOTEPATRA_UI_LANGUAGE=%s -> %s installed in %s\n",
                 qPrintable(wanted), qPrintable(got),
                 qPrintable(QFileInfo(QCoreApplication::applicationFilePath()).fileName()));
}

}  // namespace

Q_COREAPP_STARTUP_FUNCTION(installFromEnvironment)

namespace UiLanguage {

QString englishCode() { return QStringLiteral("en"); }

QString startupCode(const QString &configured) {
    const QString env = qEnvironmentVariable("NOTEPATRA_UI_LANGUAGE");
    return env.isEmpty() ? configured : env;
}

QList<Language> availableLanguages() {
    QList<Language> out;
    const QStringList files = QDir(kResourceDir).entryList(
        {kAppPrefix + QStringLiteral("*") + kSuffix}, QDir::Files, QDir::Name);
    for (const QString &f : files) {
        const QString code = f.mid(kAppPrefix.size(), f.size() - kAppPrefix.size() - kSuffix.size());
        if (!validCode(code) || code == englishCode()) continue;
        const QLocale locale(code);
        QString native = locale.nativeLanguageName();
        // CLDR names plain "es" after Spain ("español de España"); the catalogue
        // is generic Spanish, so it is listed as "español".
        if (code == QLatin1String("es")) native = QStringLiteral("español");
        // A regional code whose language name does not say the region
        // ("português" for pt_BR) gets the region's own name: "português
        // (Brasil)". Chinese names its variants by script instead (简体中文).
        if (code.contains(QLatin1Char('_')) && locale.language() != QLocale::Chinese &&
            QLocale(code.section(QLatin1Char('_'), 0, 0)).nativeLanguageName() == native)
            native = QStringLiteral("%1 (%2)").arg(native, locale.nativeCountryName());
        out.append({code, native, QLocale::languageToString(locale.language())});
    }
    std::stable_sort(out.begin(), out.end(), [](const Language &a, const Language &b) {
        const int ia = kDisplayOrder.indexOf(a.code), ib = kDisplayOrder.indexOf(b.code);
        const int ka = ia < 0 ? kDisplayOrder.size() : ia, kb = ib < 0 ? kDisplayOrder.size() : ib;
        return ka != kb ? ka < kb : a.code < b.code;
    });
    return out;
}

QString displayName(const Language &language) {
    if (language.nativeName.isEmpty()) return language.englishName;
    if (language.englishName.isEmpty() || language.englishName == language.nativeName)
        return language.nativeName;
    return QStringLiteral("%1 (%2)").arg(language.nativeName, language.englishName);
}

static QString &inEffectCode() {
    static QString code;
    return code;
}

static QString installCode(QCoreApplication &app, const QString &code) {
    removeInstalled(app);
    // English plurals: notepatra_en.qm holds only the %n messages ("%n
    // file(s)" -> "1 file" / "5 files"). It is always installed first, so it
    // is also the fallback for a %n message another language has not
    // translated yet; any catalogue installed after it is searched first.
    const QString english = findCatalogue(kAppPrefix, englishCode());
    if (!english.isEmpty()) loadAndInstall(app, english);
    QString wanted = code.trimmed();
    wanted.replace(QLatin1Char('-'), QLatin1Char('_'));
    if (wanted.isEmpty() || wanted == englishCode() || !validCode(wanted)) return englishCode();
    const QString catalogue = findCatalogue(kAppPrefix, wanted);
    if (catalogue.isEmpty() || !loadAndInstall(app, catalogue)) return englishCode();
    // Qt's own strings (standard buttons, file dialogs, context menus):
    // Qt's vendored qtbase_<code>.qm, or for Hindi, which Qt 5.15 does not
    // translate, Notepatra's own (translations/qt/qtbase_hi.ts). A language
    // without one shows Qt's texts in English.
    const QString qt = findCatalogue(kQtPrefix, wanted);
    if (!qt.isEmpty()) loadAndInstall(app, qt);
    return wanted;
}

QString install(QCoreApplication &app, const QString &code) {
    inEffectCode() = installCode(app, code);
    return inEffectCode();
}

QString inEffect() { return inEffectCode(); }

}  // namespace UiLanguage
