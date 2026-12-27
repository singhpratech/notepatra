// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_i18n — the UI translation infrastructure (v0.1.139).
//
//  - availableLanguages() lists exactly the bundled catalogues: one per
//    translations/notepatra_*.ts, found through the :/i18n/ resource, each
//    with a QLocale-derived native and English name;
//  - install() for every bundled code loads that catalogue (the seeded
//    Preferences strings come back translated) and a qtbase catalogue for
//    Qt's own texts (standard buttons): Qt's, or for Hindi, which Qt 5.15
//    does not translate, Notepatra's translations/qt/qtbase_hi.ts; a message
//    the catalogue does not hold stays English;
//  - under Hindi, real QDialogButtonBox / QMessageBox buttons, the line-edit
//    context menu and the Qt file dialog are in Hindi, with shortcut names
//    (Ctrl+Z) left in English; under English they are English again;
//  - an empty, English or unknown code installs nothing and returns "en";
//  - Preferences > General starts with the Language group, offers English
//    plus every bundled language, and saves the item's userData code;
//  - a Preferences dialog built after install("ja") is in Japanese,
//    including Qt's own Cancel button.
// Config writes go to a throwaway HOME / XDG_CONFIG_HOME / APPDATA.

#include <QAbstractButton>
#include <QAbstractSpinBox>
#include <QApplication>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFontDatabase>
#include <QGroupBox>
#include <QLabel>
#include <QLayout>
#include <QLineEdit>
#include <QMenu>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QSet>
#include <QStyle>
#include <QStyleOptionGroupBox>
#include <QTabBar>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QtTest>

#include <memory>

#include "config.h"
#include "fonts.h"
#include "preferences.h"
#include "ui_language.h"

namespace {

// The strings seeded in translations/*.ts for the Language group, and Qt's
// own "Cancel" from the vendored qtbase catalogue.
struct Seeded {
    const char *title, *language, *label, *typing, *qtCancel;
};
const QHash<QString, Seeded> &seeded() {
    static const QHash<QString, Seeded> s = {
        {QStringLiteral("zh_CN"), {"首选项", "语言", "界面语言：", "输入语言：", "取消"}},
        {QStringLiteral("ja"), {"環境設定", "言語", "インターフェイス言語:",
                                "音訳入力の言語:", "キャンセル"}},
        {QStringLiteral("ko"), {"환경 설정", "언어", "인터페이스 언어:",
                                "음역 입력 언어:", "취소"}},
        // Qt 5.15 ships no Hindi qtbase catalogue; Notepatra's own
        // translations/qt/qtbase_hi.ts covers Qt's buttons.
        {QStringLiteral("hi"), {"प्रेफ़रेंसेज़", "भाषा", "इंटरफ़ेस भाषा:",
                                "टाइपिंग भाषा:", "रद्द करें"}},
        {QStringLiteral("fr"), {"Préférences", "Langue", "Langue de l'interface\u00a0:",
                                "Langue de saisie\u00a0:", "Annuler"}},
        {QStringLiteral("es"), {"Preferencias", "Idioma", "Idioma de la interfaz:",
                                "Idioma de escritura:", "Cancelar"}},
        {QStringLiteral("de"), {"Einstellungen", "Sprache", "Sprache der Benutzeroberfläche:",
                                "Eingabesprache:", "Abbrechen"}},
        {QStringLiteral("pt_BR"), {"Preferências", "Idioma", "Idioma da interface:",
                                   "Idioma de digitação:", "Cancelar"}},
        {QStringLiteral("ru"), {"Параметры", "Язык", "Язык интерфейса:",
                                "Язык ввода:", "Отмена"}},
    };
    return s;
}

// No real font loaded: Qt's offscreen plugin on Windows reads fonts only from
// QT_QPA_FONTDIR or Qt's lib/fonts, never C:\Windows\Fonts, so on a CI runner
// it has none and every glyph is an empty box one em wide (Linux lists only
// generic names then).
bool noRealFonts() {
    for (const QString &f : QFontDatabase().families())
        if (!notepatraIsGenericFamily(f)) return false;
    return true;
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
                QCOMPARE(tr8("PreferencesDialog", "Typing language:"), QString::fromUtf8(s.typing));
            }
            // Whatever the catalogue does not hold stays English: a message it
            // has no entry for, and a translated message asked for in a context
            // it does not have. (Which entries are translated changes with
            // every catalogue update; this fallback does not.)
            const QString unknown = QStringLiteral("test_i18n: a message no catalogue holds");
            QCOMPARE(tr8("PreferencesDialog", "test_i18n: a message no catalogue holds"), unknown);
            QCOMPARE(tr8("TestI18nNoSuchContext", "Language"), QStringLiteral("Language"));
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
                                    QStringLiteral("hi"), QStringLiteral("fr"), QStringLiteral("es"),
                                    QStringLiteral("de"), QStringLiteral("pt_BR"), QStringLiteral("ru")}) {
            QVERIFY2(QFile::exists(QStringLiteral(":/i18n/qtbase_%1.qm").arg(code)), qPrintable(code));
            QCOMPARE(UiLanguage::install(*qApp, code), code);
            QCOMPARE(tr8("QPlatformTheme", "Cancel"), QString::fromUtf8(seeded()[code].qtCancel));
        }
        // Every bundled UI language has Qt's texts too (a qtbase catalogue),
        // and qtbase_hi is not a UI language of its own.
        for (const UiLanguage::Language &l : UiLanguage::availableLanguages())
            QVERIFY2(QFile::exists(QStringLiteral(":/i18n/qtbase_%1.qm").arg(l.code)), qPrintable(l.code));
    }

    // A live switch puts a shortcut's key names into the new language, in
    // both forms Qt shows: "Ctrl+Shift+Space" and macOS's "⇧⌘Space".
    void liveSwitchKeyNames() {
        const QString cmdShift = QStringLiteral("\u21E7\u2318");
        UiLanguage::install(*qApp, UiLanguage::englishCode());
        const QString space = tr8("QShortcut", "Space");
        const QString ctrl = tr8("QShortcut", "Ctrl"), shift = tr8("QShortcut", "Shift");
        QCOMPARE(UiLanguage::install(*qApp, QStringLiteral("zh_CN")), QStringLiteral("zh_CN"));
        const QString zhSpace = tr8("QShortcut", "Space");
        QVERIFY(zhSpace != space);  // the check below would prove nothing
        QString now;
        QVERIFY(UiLanguage::retranslatedKeys(ctrl + "+" + shift + "+" + space, &now));
        QCOMPARE(now, tr8("QShortcut", "Ctrl") + "+" + tr8("QShortcut", "Shift") + "+" + zhSpace);
        now.clear();
        QVERIFY(UiLanguage::retranslatedKeys(cmdShift + space, &now));
        QCOMPARE(now, cmdShift + zhSpace);
        // Not key sequences: left alone.
        for (const QString &shown : {space, cmdShift, QString(cmdShift + "Q"),
                                     QString(cmdShift + "Space bar")})
            QVERIFY2(!UiLanguage::retranslatedKeys(shown, &now), qPrintable(shown));
        // And back again.
        QCOMPARE(UiLanguage::install(*qApp, UiLanguage::englishCode()), QStringLiteral("en"));
        QVERIFY(UiLanguage::retranslatedKeys(cmdShift + zhSpace, &now));
        QCOMPARE(now, cmdShift + space);
    }

    // The widgets a Hindi user sees, built after install("hi"): Qt creates
    // their texts, so they come from qtbase_hi.qm, not from Notepatra's code.
    void hindiQtWidgets() {
        QCOMPARE(UiLanguage::install(*qApp, QStringLiteral("hi")), QStringLiteral("hi"));
        {
            QDialogButtonBox box(QDialogButtonBox::Ok | QDialogButtonBox::Cancel | QDialogButtonBox::Yes |
                                 QDialogButtonBox::No | QDialogButtonBox::Save | QDialogButtonBox::Close |
                                 QDialogButtonBox::Apply | QDialogButtonBox::Discard);
            QCOMPARE(box.button(QDialogButtonBox::Ok)->text(), QStringLiteral("ठीक है"));
            QCOMPARE(box.button(QDialogButtonBox::Cancel)->text(), QStringLiteral("रद्द करें"));
            QCOMPARE(box.button(QDialogButtonBox::Yes)->text(), QStringLiteral("हाँ (&Y)"));
            QCOMPARE(box.button(QDialogButtonBox::No)->text(), QStringLiteral("नहीं (&N)"));
            QCOMPARE(box.button(QDialogButtonBox::Save)->text(), QStringLiteral("संचित करें"));
            QCOMPARE(box.button(QDialogButtonBox::Close)->text(), QStringLiteral("बंद करें"));
            QCOMPARE(box.button(QDialogButtonBox::Apply)->text(), QStringLiteral("लागू करें"));
            QCOMPARE(box.button(QDialogButtonBox::Discard)->text(), QStringLiteral("मिटाएँ"));
        }
        // Any QMessageBox can crash Qt's offscreen plugin on Windows (a CI
        // artifact; the buttons are the same QDialogButtonBox as above).
#if defined(Q_OS_WIN)
        if (QGuiApplication::platformName().compare(QLatin1String("offscreen"), Qt::CaseInsensitive) == 0) {
            qInfo("[SKIP] QMessageBox section: offscreen platform on Windows");
        } else
#endif
        {
            QMessageBox mb(QMessageBox::Question, QStringLiteral("t"), QStringLiteral("q"),
                           QMessageBox::Yes | QMessageBox::No);
            QCOMPARE(mb.button(QMessageBox::Yes)->text(), QStringLiteral("हाँ (&Y)"));
            QCOMPARE(mb.button(QMessageBox::No)->text(), QStringLiteral("नहीं (&N)"));
        }
        {
            // The context menu of every QLineEdit (the Find box among them):
            // the words are Hindi, the shortcut after the tab stays "Ctrl+Z",
            // not a translated modifier name. On macOS Qt writes the native
            // key symbols instead (QKeySequence::NativeText: Command + Z),
            // which no catalogue translates.
#ifdef Q_OS_MACOS
            const QString undoKey = QString(QChar(0x2318)) + QLatin1Char('Z');
#else
            const QString undoKey = QStringLiteral("Ctrl+Z");
#endif
            QLineEdit edit(QStringLiteral("text"));
            std::unique_ptr<QMenu> menu(edit.createStandardContextMenu());
            QStringList texts;
            for (QAction *a : menu->actions())
                if (!a->isSeparator()) texts << a->text();
            QVERIFY2(texts.size() >= 7, qPrintable(texts.join(QLatin1Char('|'))));
            QVERIFY2(texts.at(0).startsWith(QStringLiteral("पूर्ववत करें (&U)")), qPrintable(texts.at(0)));
            if (texts.at(0).contains(QLatin1Char('\t')))
                QCOMPARE(texts.at(0).section(QLatin1Char('\t'), 1), undoKey);
            bool selectAll = false;
            for (const QString &t : texts) {
                QVERIFY2(!t.section(QLatin1Char('\t'), 0, 0).contains(QRegularExpression(QStringLiteral("[A-Za-z]{2}"))),
                         qPrintable(t));
                selectAll = selectAll || t.startsWith(QStringLiteral("सभी चुनें"));
            }
            QVERIFY(selectAll);
        }
        {
            QFileDialog fd;
            fd.setOption(QFileDialog::DontUseNativeDialog);
            auto *lookIn = fd.findChild<QLabel *>(QStringLiteral("lookInLabel"));
            QVERIFY(lookIn);
            QCOMPARE(lookIn->text(), QStringLiteral("यहाँ देखें:"));
        }
        // English again: Qt's own English texts.
        QCOMPARE(UiLanguage::install(*qApp, UiLanguage::englishCode()), QStringLiteral("en"));
        QDialogButtonBox box(QDialogButtonBox::Ok | QDialogButtonBox::Cancel | QDialogButtonBox::Yes |
                             QDialogButtonBox::No);
        QCOMPARE(box.button(QDialogButtonBox::Ok)->text(), QStringLiteral("OK"));
        QCOMPARE(box.button(QDialogButtonBox::Cancel)->text(), QStringLiteral("Cancel"));
        QCOMPARE(box.button(QDialogButtonBox::Yes)->text(), QStringLiteral("&Yes"));
        QCOMPARE(box.button(QDialogButtonBox::No)->text(), QStringLiteral("&No"));
    }

    void preferencesLanguageGroup() {
        // The stored choice, with no NOTEPATRA_UI_LANGUAGE override (i18n-suite sets one).
        const QByteArray env = qgetenv("NOTEPATRA_UI_LANGUAGE");
        qunsetenv("NOTEPATRA_UI_LANGUAGE");
        struct Restore {
            QByteArray v;
            ~Restore() { if (!v.isEmpty()) qputenv("NOTEPATRA_UI_LANGUAGE", v); }
        } restore{env};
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
        // The language applies at once (OK / Apply): no "next start" note.
        bool noteFound = false;
        for (QLabel *l : group->findChildren<QLabel *>())
            noteFound = noteFound || l->text().contains(QLatin1String("next time Notepatra starts"));
        QVERIFY(!noteFound);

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

    // NOTEPATRA_UI_LANGUAGE runs the app in a language the config does not
    // name: Preferences shows that language, and OK without touching the
    // combo leaves the stored choice alone.
    void preferencesShowsEnvironmentLanguage() {
        const QByteArray env = qgetenv("NOTEPATRA_UI_LANGUAGE");
        qputenv("NOTEPATRA_UI_LANGUAGE", "hi");
        struct Restore {
            QByteArray v;
            ~Restore() {
                if (v.isEmpty()) qunsetenv("NOTEPATRA_UI_LANGUAGE");
                else qputenv("NOTEPATRA_UI_LANGUAGE", v);
                UiLanguage::install(*qApp, UiLanguage::startupCode(QString()));
            }
        } restore{env};
        Config::instance().uiLanguage = QStringLiteral("en");  // a fresh config's value
        Config::instance().save();
        QCOMPARE(UiLanguage::install(*qApp, UiLanguage::startupCode(Config::instance().uiLanguage)),
                 QStringLiteral("hi"));
        {
            PreferencesDialog dlg;
            auto *combo = dlg.findChild<QComboBox *>(QStringLiteral("uiLanguageCombo"));
            QVERIFY(combo);
            QCOMPARE(combo->currentData().toString(), QStringLiteral("hi"));
            auto *numerals = dlg.findChild<QWidget *>(QStringLiteral("uiNumeralsRow"));
            QVERIFY(numerals);
            QVERIFY(!numerals->isHidden());
            dlg.findChild<QDialogButtonBox *>()->button(QDialogButtonBox::Ok)->click();
            QCOMPARE(Config::instance().uiLanguage, QStringLiteral("en"));
            Config::instance().load();
            QCOMPARE(Config::instance().uiLanguage, QStringLiteral("en"));
        }
        {
            PreferencesDialog dlg;
            auto *combo = dlg.findChild<QComboBox *>(QStringLiteral("uiLanguageCombo"));
            combo->setCurrentIndex(combo->findData(QStringLiteral("ja")));
            dlg.findChild<QDialogButtonBox *>()->button(QDialogButtonBox::Ok)->click();
            Config::instance().load();
            QCOMPARE(Config::instance().uiLanguage, QStringLiteral("ja"));
        }
    }

    // Every Preferences tab is in view in every language, at the dialog's
    // own (minimum) size: no scroll arrows hiding the last tabs.
    void preferencesTabsAllInView() {
        QStringList codes{UiLanguage::englishCode()};
        for (const UiLanguage::Language &l : UiLanguage::availableLanguages()) codes << l.code;
        for (const QString &code : codes) {
            UiLanguage::install(*qApp, code);
            PreferencesDialog dlg;
            dlg.resize(dlg.minimumSize());
            dlg.show();
            QApplication::processEvents();
            auto *tabs = dlg.findChild<QTabWidget *>();
            QVERIFY(tabs);
            QTabBar *bar = tabs->tabBar();
            QVERIFY(bar->count() >= 7);
            const QRect last = bar->tabRect(bar->count() - 1);
            QVERIFY2(!last.isEmpty() && last.right() < bar->width() && last.left() >= 0,
                     qPrintable(QStringLiteral("%1: tab \"%2\" at %3..%4, bar %5 px")
                                    .arg(code, bar->tabText(bar->count() - 1))
                                    .arg(last.left()).arg(last.right()).arg(bar->width())));
            QVERIFY2(bar->tabRect(0).left() >= 0, qPrintable(code));
        }
    }

    // Every group box title fits the rect the style draws it in, in every
    // language: text past that rect is clipped ("Barra de herramientas" lost
    // its last letter). Default font, and Noto Sans when installed.
    void preferencesGroupTitlesFit() {
        // Text widths are meaningless without a font: every glyph is a box.
        if (noRealFonts())
            QSKIP("no fonts in this platform plugin: group title widths not checked");
        // initStyleOption is protected: reached through a member pointer, so a
        // plain QGroupBox is never cast to a type it is not.
        struct Box : QGroupBox {
            using QGroupBox::initStyleOption;
        };
        const auto initOption = &Box::initStyleOption;
        QStringList codes{UiLanguage::englishCode()};
        for (const UiLanguage::Language &l : UiLanguage::availableLanguages()) codes << l.code;
        QVERIFY(codes.contains(QStringLiteral("es")) && codes.contains(QStringLiteral("pt_BR")));
        const QFont appFont = QApplication::font();
        QList<QFont> fonts{appFont};
        if (QFontDatabase().families().contains(QStringLiteral("Noto Sans")))
            fonts << QFont(QStringLiteral("Noto Sans"), appFont.pointSize());
        QStringList clipped;
        for (const QFont &font : fonts) {
            QApplication::setFont(font);
            qInfo("group titles in %s", qPrintable(QFontInfo(font).family()));
            for (const QString &code : codes) {
                UiLanguage::install(*qApp, code);
                PreferencesDialog dlg;
                dlg.resize(dlg.minimumSize());
                dlg.show();
                QApplication::processEvents();
                int titled = 0;
                for (QGroupBox *g : dlg.findChildren<QGroupBox *>()) {
                    if (g->title().isEmpty()) continue;
                    ++titled;
                    QStyleOptionGroupBox opt;
                    (g->*initOption)(&opt);
                    const QRect label = g->style()->subControlRect(QStyle::CC_GroupBox, &opt,
                                                                   QStyle::SC_GroupBoxLabel, g);
                    QString shown = g->title();
                    shown.remove(QLatin1Char('&'));
                    const int need = opt.fontMetrics.horizontalAdvance(shown);
                    if (label.width() < need || label.right() >= g->width())
                        clipped << QStringLiteral("%1, %2: \"%3\" needs %4 px, drawn in %5 px (box %6 px)")
                                       .arg(code, QFontInfo(font).family(), shown)
                                       .arg(need).arg(label.width()).arg(g->width());
                }
                QVERIFY2(titled >= 10, qPrintable(code));
            }
        }
        QApplication::setFont(appFont);
        QVERIFY2(clipped.isEmpty(), qPrintable(clipped.join(QLatin1Char('\n'))));
    }

    // At the dialog's own (minimum) size, in every language, no page is
    // crushed: every control gets the height it asks for, and a wrapped note
    // the height its text needs at the width it is given. A taller General
    // page once squeezed the Language combos to half height, because the
    // dialog's minimum left out what the wrapped notes need.
    void preferencesPagesNotSqueezed() {
        if (noRealFonts())
            QSKIP("no fonts in this platform plugin: text heights not checked");
        QStringList codes{UiLanguage::englishCode()};
        for (const UiLanguage::Language &l : UiLanguage::availableLanguages()) codes << l.code;
        QStringList squeezed;
        int controls = 0, notes = 0;
        for (const QString &code : codes) {
            UiLanguage::install(*qApp, code);
            PreferencesDialog dlg;
            // Events handled before the dialog is shown (its layout requests)
            // leave the minimum alone: the pages have no real width yet.
            const QSize built = dlg.minimumSize();
            QApplication::processEvents();
            QVERIFY2(dlg.minimumSize() == built,
                     qPrintable(QStringLiteral("%1: minimum %2x%3 before showing, %4x%5 built")
                                    .arg(code).arg(dlg.minimumWidth()).arg(dlg.minimumHeight())
                                    .arg(built.width()).arg(built.height())));
            dlg.resize(dlg.minimumSize());
            dlg.show();
            QApplication::processEvents();
            auto *tabs = dlg.findChild<QTabWidget *>();
            QVERIFY(tabs);
            qInfo("%s: dialog %dx%d", qPrintable(code), dlg.width(), dlg.height());
            for (int i = 0; i < tabs->count(); ++i) {
                tabs->setCurrentIndex(i);
                QApplication::processEvents();
                QWidget *page = tabs->widget(i);
                const int hfw = page->heightForWidth(page->width());
                if (hfw > page->height())
                    squeezed << QStringLiteral("%1, tab \"%2\": the page is %3 px, needs %4")
                                    .arg(code, tabs->tabText(i))
                                    .arg(page->height()).arg(hfw);
                for (QWidget *w : tabs->widget(i)->findChildren<QWidget *>()) {
                    if (!w->isVisible()) continue;
                    // A spin box's or combo box's own line edit is sized by its owner.
                    QWidget *owner = w->parentWidget();
                    if (qobject_cast<QAbstractSpinBox *>(owner) || qobject_cast<QComboBox *>(owner))
                        continue;
                    int need = -1;
                    auto *label = qobject_cast<QLabel *>(w);
                    if (label && label->wordWrap() && !label->text().isEmpty()) {
                        need = label->heightForWidth(label->width());
                        ++notes;
                    } else if (qobject_cast<QComboBox *>(w) || qobject_cast<QAbstractButton *>(w)
                               || qobject_cast<QAbstractSpinBox *>(w)
                               || qobject_cast<QLineEdit *>(w)) {
                        need = w->minimumSizeHint().height();
                        ++controls;
                    }
                    if (need > 0 && w->height() < need)
                        squeezed << QStringLiteral("%1, tab \"%2\": %3 \"%4\" is %5 px, needs %6")
                                        .arg(code, tabs->tabText(i),
                                             QString::fromLatin1(w->metaObject()->className()),
                                             (label ? label->text()
                                                    : w->property("text").toString()).left(40))
                                        .arg(w->height()).arg(need);
                }
            }
        }
        // Vacuity guard: the walk reached the pages' controls and notes.
        QVERIFY2(controls > 100 && notes >= 2 * codes.size(),
                 qPrintable(QStringLiteral("%1 controls, %2 notes").arg(controls).arg(notes)));
        QVERIFY2(squeezed.isEmpty(), qPrintable(squeezed.join(QLatin1Char('\n'))));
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
