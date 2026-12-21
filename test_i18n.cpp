// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_i18n — the UI translation infrastructure (v0.1.139).
//
//  - availableLanguages() lists exactly the bundled catalogues: one per
//    translations/notepatra_*.ts, found through the :/i18n/ resource, each
//    with a QLocale-derived native and English name;
//  - install() for every bundled code loads that catalogue (the seeded
//    Preferences strings come back translated) and, for every language but
//    Hindi, Qt's own qtbase catalogue (standard buttons);
//  - an empty, English or unknown code installs nothing and returns "en";
//  - Preferences > General starts with the Language group, offers English
//    plus every bundled language, and saves the item's userData code;
//  - a Preferences dialog built after install("ja") is in Japanese,
//    including Qt's own Cancel button.
// Config writes go to a throwaway HOME / XDG_CONFIG_HOME / APPDATA.

#include <QApplication>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QFile>
#include <QGroupBox>
#include <QLabel>
#include <QLayout>
#include <QPushButton>
#include <QSet>
#include <QTemporaryDir>
#include <QtTest>

#include "config.h"
#include "preferences.h"
#include "ui_language.h"

namespace {

// The strings seeded in translations/*.ts for the Language group, and Qt's
// own "Cancel" from the vendored qtbase catalogue.
struct Seeded {
    const char *title, *language, *label, *note, *qtCancel;
};
const QHash<QString, Seeded> &seeded() {
    static const QHash<QString, Seeded> s = {
        {QStringLiteral("zh_CN"), {"首选项", "语言", "界面语言：", "下次启动 Notepatra 时生效。", "取消"}},
        {QStringLiteral("ja"), {"環境設定", "言語", "インターフェイス言語:",
                                "Notepatra の次回起動時に反映されます。", "キャンセル"}},
        {QStringLiteral("ko"), {"환경 설정", "언어", "인터페이스 언어:",
                                "Notepatra를 다음에 시작할 때 적용됩니다.", "취소"}},
        // Qt 5.15 ships no Hindi qtbase catalogue: Qt's buttons stay English.
        {QStringLiteral("hi"), {"प्रेफ़रेंसेज़", "भाषा", "इंटरफ़ेस की भाषा:",
                                "Notepatra के अगली बार शुरू होने पर लागू होगा।", "Cancel"}},
        {QStringLiteral("fr"), {"Préférences", "Langue", "Langue de l’interface :",
                                "Prend effet au prochain démarrage de Notepatra.", "Annuler"}},
        {QStringLiteral("es"), {"Preferencias", "Idioma", "Idioma de la interfaz:",
                                "Se aplicará la próxima vez que se inicie Notepatra.", "Cancelar"}},
        {QStringLiteral("de"), {"Einstellungen", "Sprache", "Sprache der Benutzeroberfläche:",
                                "Wird beim nächsten Start von Notepatra wirksam.", "Abbrechen"}},
        {QStringLiteral("pt_BR"), {"Preferências", "Idioma", "Idioma da interface:",
                                   "Entra em vigor na próxima vez que o Notepatra for iniciado.", "Cancelar"}},
        {QStringLiteral("ru"), {"Параметры", "Язык", "Язык интерфейса:",
                                "Вступит в силу при следующем запуске Notepatra.", "Отмена"}},
    };
    return s;
}

QString tr8(const char *ctx, const char *text) { return QCoreApplication::translate(ctx, text); }

QStringList tsCodes() {
    QStringList codes;
    const QDir dir(QStringLiteral(NOTEPATRA_SOURCE_DIR "/translations"));
    for (const QString &f : dir.entryList({QStringLiteral("notepatra_*.ts")}, QDir::Files))
        codes << f.mid(10, f.size() - 13);
    codes.removeAll(QStringLiteral("en"));  // English plural forms only, not a language
    codes.sort();
    return codes;
}

}  // namespace

class TestI18n : public QObject {
    Q_OBJECT
private slots:
    void cleanup() { UiLanguage::install(*qApp, UiLanguage::englishCode()); }

    void languagesComeFromTheResource() {
        const QStringList expected = tsCodes();
        QVERIFY2(!expected.isEmpty(), "no translations/notepatra_*.ts found");
        const QList<UiLanguage::Language> langs = UiLanguage::availableLanguages();
        QStringList got;
        for (const UiLanguage::Language &l : langs) {
            got << l.code;
            QVERIFY2(!l.nativeName.isEmpty(), qPrintable(l.code));
            QVERIFY2(!l.englishName.isEmpty(), qPrintable(l.code));
            QVERIFY(QFile::exists(QStringLiteral(":/i18n/notepatra_%1.qm").arg(l.code)));
        }
        QStringList sorted = got;
        sorted.sort();
        QCOMPARE(sorted, expected);
        QVERIFY(!got.contains(QStringLiteral("en")));
        // Display names and order as in the approved Preferences layout,
        // derived from QLocale (es overridden: CLDR says "español de España").
        QStringList names;
        for (const UiLanguage::Language &l : langs) names << UiLanguage::displayName(l);
        QCOMPARE(names.mid(0, 9), QStringList({QStringLiteral("简体中文 (Chinese)"),
                                     QStringLiteral("日本語 (Japanese)"),
                                     QStringLiteral("한국어 (Korean)"),
                                     QStringLiteral("हिन्दी (Hindi)"),
                                     QStringLiteral("français (French)"),
                                     QStringLiteral("español (Spanish)"),
                                     QStringLiteral("Deutsch (German)"),
                                     QStringLiteral("português (Brasil) (Portuguese)"),
                                     QStringLiteral("русский (Russian)")}));
    }

    void installEachLanguage() {
        for (const UiLanguage::Language &l : UiLanguage::availableLanguages()) {
            QCOMPARE(UiLanguage::install(*qApp, l.code), l.code);
            const QString lang = tr8("PreferencesDialog", "Language");
            QVERIFY2(lang != QLatin1String("Language"), qPrintable(l.code));
            if (seeded().contains(l.code)) {
                const Seeded &s = seeded()[l.code];
                QCOMPARE(lang, QString::fromUtf8(s.language));
                QCOMPARE(tr8("PreferencesDialog", "Preferences"), QString::fromUtf8(s.title));
                QCOMPARE(tr8("PreferencesDialog", "Interface language:"), QString::fromUtf8(s.label));
                QCOMPARE(tr8("PreferencesDialog", "Takes effect the next time Notepatra starts."),
                         QString::fromUtf8(s.note));
            }
            // Unfinished entries are not shipped (lrelease -nounfinished).
            QCOMPARE(tr8("PreferencesDialog", "Toolbar"), QStringLiteral("Toolbar"));
        }
    }

    void unknownCodeFallsBackToEnglish() {
        QCOMPARE(UiLanguage::install(*qApp, QStringLiteral("ja")), QStringLiteral("ja"));
        QVERIFY(tr8("PreferencesDialog", "Language") != QLatin1String("Language"));
        for (const QString &code : {QStringLiteral("it"), QStringLiteral(""), QStringLiteral("en"),
                                    QStringLiteral("xx_YY"), QStringLiteral("../ja")}) {
            QCOMPARE(UiLanguage::install(*qApp, code), QStringLiteral("en"));
            // The earlier translator is gone: nothing is translated.
            QCOMPARE(tr8("PreferencesDialog", "Language"), QStringLiteral("Language"));
            QCOMPARE(tr8("QPlatformTheme", "Cancel"), QStringLiteral("Cancel"));
        }
    }

    void qtStandardButtonsAreTranslated() {
        for (const QString &code : {QStringLiteral("zh_CN"), QStringLiteral("ja"), QStringLiteral("ko"),
                                    QStringLiteral("fr"), QStringLiteral("es"), QStringLiteral("de"),
                                    QStringLiteral("pt_BR"), QStringLiteral("ru")}) {
            QVERIFY2(QFile::exists(QStringLiteral(":/i18n/qtbase_%1.qm").arg(code)), qPrintable(code));
            QCOMPARE(UiLanguage::install(*qApp, code), code);
            QCOMPARE(tr8("QPlatformTheme", "Cancel"), QString::fromUtf8(seeded()[code].qtCancel));
        }
        QVERIFY(!QFile::exists(QStringLiteral(":/i18n/qtbase_hi.qm")));
        QCOMPARE(UiLanguage::install(*qApp, QStringLiteral("hi")), QStringLiteral("hi"));
        QCOMPARE(tr8("QPlatformTheme", "Cancel"), QStringLiteral("Cancel"));
    }

    void preferencesLanguageGroup() {
        Config::instance().uiLanguage = QStringLiteral("ko");
        PreferencesDialog dlg;
        auto *combo = dlg.findChild<QComboBox *>(QStringLiteral("uiLanguageCombo"));
        QVERIFY(combo);
        // The Language group is the first group of the General tab, above Toolbar.
        auto *group = qobject_cast<QGroupBox *>(combo->parentWidget());
        QVERIFY(group);
        QCOMPARE(group->title(), QStringLiteral("Language"));
        QLayout *general = group->parentWidget()->layout();
        QCOMPARE(general->itemAt(0)->widget(), group);
        auto *next = qobject_cast<QGroupBox *>(general->itemAt(1)->widget());
        QVERIFY(next);
        QCOMPARE(next->title(), QStringLiteral("Toolbar"));
        bool noteFound = false;
        for (QLabel *l : group->findChildren<QLabel *>())
            noteFound = noteFound || l->text() == QLatin1String("Takes effect the next time Notepatra starts.");
        QVERIFY(noteFound);

        const QList<UiLanguage::Language> langs = UiLanguage::availableLanguages();
        QCOMPARE(combo->count(), langs.size() + 1);
        QCOMPARE(combo->itemText(0), QStringLiteral("English"));
        QCOMPARE(combo->itemData(0).toString(), QStringLiteral("en"));
        for (int i = 0; i < langs.size(); ++i) {
            QCOMPARE(combo->itemData(i + 1).toString(), langs.at(i).code);
            QCOMPARE(combo->itemText(i + 1), UiLanguage::displayName(langs.at(i)));
        }
        QCOMPARE(combo->currentData().toString(), QStringLiteral("ko"));

        // Saving reads the userData code, never the item text.
        const int ja = combo->findData(QStringLiteral("ja"));
        QVERIFY(ja > 0);
        combo->setItemText(ja, QStringLiteral("not a language code"));
        combo->setCurrentIndex(ja);
        auto *box = dlg.findChild<QDialogButtonBox *>();
        QVERIFY(box);
        box->button(QDialogButtonBox::Ok)->click();
        QCOMPARE(Config::instance().uiLanguage, QStringLiteral("ja"));
        Config::instance().load();
        QCOMPARE(Config::instance().uiLanguage, QStringLiteral("ja"));

        combo->setCurrentIndex(0);
        box->button(QDialogButtonBox::Apply)->click();
        QCOMPARE(Config::instance().uiLanguage, QStringLiteral("en"));

        // A stored code that is not bundled shows (and would save) English.
        Config::instance().uiLanguage = QStringLiteral("it");
        PreferencesDialog dlg2;
        QCOMPARE(dlg2.findChild<QComboBox *>(QStringLiteral("uiLanguageCombo"))->currentIndex(), 0);
    }

    void preferencesInJapanese() {
        QCOMPARE(UiLanguage::install(*qApp, QStringLiteral("ja")), QStringLiteral("ja"));
        PreferencesDialog dlg;
        const Seeded &s = seeded()[QStringLiteral("ja")];
        QCOMPARE(dlg.windowTitle(), QString::fromUtf8(s.title));
        auto *combo = dlg.findChild<QComboBox *>(QStringLiteral("uiLanguageCombo"));
        QVERIFY(combo);
        QCOMPARE(qobject_cast<QGroupBox *>(combo->parentWidget())->title(), QString::fromUtf8(s.language));
        // Language names are never translated: each is in its own script.
        QCOMPARE(combo->itemText(0), QStringLiteral("English"));
        QCOMPARE(combo->itemText(combo->findData(QStringLiteral("ja"))), QStringLiteral("日本語 (Japanese)"));
        auto *box = dlg.findChild<QDialogButtonBox *>();
        QCOMPARE(box->button(QDialogButtonBox::Cancel)->text(), QString::fromUtf8(s.qtCancel));
    }
};

int main(int argc, char **argv) {
    // Isolate every config location before Config::instance() first runs.
    QTemporaryDir home;
    if (!home.isValid()) return 2;
    const QByteArray h = QDir::toNativeSeparators(home.path()).toUtf8();
    qputenv("HOME", h);
    qputenv("USERPROFILE", h);
    qputenv("XDG_CONFIG_HOME", h + "/.config");
    qputenv("APPDATA", h + "/AppData/Roaming");
    QApplication app(argc, argv);
    TestI18n t;
    return QTest::qExec(&t, argc, argv);
}

#include "test_i18n.moc"
