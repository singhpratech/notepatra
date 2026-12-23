// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_preferences_base_url — Preferences > AI "Base URL" (v0.1.140).
//
//  - isHomeNetworkHost: the wider rule the Preferences http:// check uses
//    (single-label names, <name>.home.arpa, <name>.ts.net on top of the
//    private ranges), with look-alikes, userinfo tricks, numeric labels and
//    public IPv6 refused; the strict isPrivateNetworkHost (cloud-free gates,
//    font pack) does NOT take those names;
//  - checkAiBaseUrl: an empty or unchanged value is accepted unchecked, a
//    changed one is Invalid / InsecureHttp / ConfirmNonVendor / Accept; the
//    cloud-free build's rule (PrivateOnly) refuses home names over http;
//  - the non-vendor question says plainly when the key would go over http;
//  - the dialog: a stored http:// public Base URL no longer blocks OK/Apply
//    (the language change is saved, no message box opens) and shows a note
//    under the field; typing a NEW one is still refused (Linux only: any
//    QMessageBox crashes the offscreen platform on Windows).
// A watchdog closes any message box that opens and records it, so the old
// behaviour fails fast instead of hanging. Config writes go to a throwaway
// HOME / XDG_CONFIG_HOME / APPDATA.

#include <QApplication>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QTemporaryDir>
#include <QTimer>
#include <QUrl>
#include <QtTest>

#include "config.h"
#include "network_policy.h"
#include "preferences.h"

using NotepatraNetworkPolicy::AiBaseUrlVerdict;
using NotepatraNetworkPolicy::AiHttpHosts;
using NotepatraNetworkPolicy::aiHttpHostsForBuild;
using NotepatraNetworkPolicy::checkAiBaseUrl;
using NotepatraNetworkPolicy::isHomeNetworkHost;
using NotepatraNetworkPolicy::isPrivateNetworkHost;

Q_DECLARE_METATYPE(AiBaseUrlVerdict)

namespace {

const QString kPublicHttp = QStringLiteral("http://203.0.113.5:11434/v1");

// Closes every message box that opens while it runs and remembers its title.
struct ModalWatchdog {
    QStringList seen;
    QStringList texts;
    QTimer timer;
    ModalWatchdog() {
        timer.setInterval(20);
        QObject::connect(&timer, &QTimer::timeout, [this] {
            for (QWidget *w : QApplication::topLevelWidgets()) {
                auto *box = qobject_cast<QMessageBox *>(w);
                if (!box || !box->isVisible()) continue;
                seen << box->windowTitle();
                texts << box->text();
                box->done(QMessageBox::No);
            }
        });
        timer.start();
    }
};

// The Base URL field: the plain (not password) line edit next to the note.
QLineEdit *baseUrlField(QLabel *note) {
    for (QLineEdit *e : note->parentWidget()->findChildren<QLineEdit *>())
        if (e->echoMode() == QLineEdit::Normal) return e;
    return nullptr;
}

}  // namespace

class TestPreferencesBaseUrl : public QObject {
    Q_OBJECT

private slots:
    void homeHosts_data() {
        QTest::addColumn<QString>("host");
        QTest::addColumn<bool>("home");
        // Home-network names.
        QTest::newRow("single label") << "gaming-pc" << true;
        QTest::newRow("windows name") << "DESKTOP-AB12CD" << true;
        QTest::newRow("underscore") << "my_box" << true;
        QTest::newRow("home.arpa") << "nas.home.arpa" << true;
        QTest::newRow("home.arpa upper, trailing dot") << "NAS.Home.ARPA." << true;
        QTest::newRow("home.arpa deep") << "a.b.home.arpa" << true;
        QTest::newRow("ts.net") << "gaming-pc.tail1234.ts.net" << true;
        QTest::newRow("ts.net upper") << "GAMING-PC.TAIL1234.TS.NET" << true;
        QTest::newRow("ts.net trailing dot") << "gaming-pc.tail1234.ts.net." << true;
        // The strict private set still counts.
        QTest::newRow("localhost") << "localhost" << true;
        QTest::newRow("192.168") << "192.168.1.20" << true;
        QTest::newRow("tailnet ip") << "100.101.102.103" << true;
        QTest::newRow("ipv6 loopback bracketed") << "[::1]" << true;
        QTest::newRow("ipv6 ula bracketed") << "[fd12:3456::1]" << true;
        QTest::newRow(".lan") << "box.lan" << true;
        // Refused.
        QTest::newRow("single label, trailing dot") << "gaming-pc." << false;  // absolute: public DNS
        QTest::newRow("tld-like, trailing dot") << "ai." << false;
        QTest::newRow("upper, trailing dot") << "DESKTOP-AB12CD." << false;
        QTest::newRow("empty") << "" << false;
        QTest::newRow("dot only") << "." << false;
        QTest::newRow("two dots") << ".." << false;
        QTest::newRow("ts.net alone") << "ts.net" << false;
        QTest::newRow(".ts.net") << ".ts.net" << false;
        QTest::newRow("home.arpa alone") << "home.arpa" << false;
        QTest::newRow(".home.arpa") << ".home.arpa" << false;
        QTest::newRow("arpa alone") << "arpa" << true;  // a single label: resolves no differently
        QTest::newRow("ts.net look-alike") << "evil.ts.net.attacker.com" << false;
        QTest::newRow("home.arpa look-alike") << "x.home.arpa.attacker.com" << false;
        QTest::newRow("suffix without dot") << "evilts.net" << false;
        QTest::newRow("suffix glued") << "xhome.arpa" << false;
        QTest::newRow("empty label") << "a..ts.net" << false;
        QTest::newRow("leading dot single") << ".gaming-pc" << false;
        QTest::newRow("two trailing dots") << "gaming-pc.." << false;
        QTest::newRow("public name") << "example.com" << false;
        QTest::newRow("public ip") << "203.0.113.5" << false;
        QTest::newRow("public ipv6") << "2001:db8::1" << false;
        QTest::newRow("public ipv6 bracketed") << "[2001:db8::1]" << false;
        QTest::newRow("bracketed name") << "[gaming-pc]" << false;
        QTest::newRow("decimal ipv4") << "3405803781" << false;
        QTest::newRow("hex ipv4") << "0xCB007105" << false;
        QTest::newRow("octal-ish") << "0377" << false;
        QTest::newRow("userinfo in host") << "gaming-pc@evil.com" << false;
        QTest::newRow("port in host") << "gaming-pc:80" << false;
        QTest::newRow("space") << "gaming pc" << false;
        QTest::newRow("slash") << "gaming-pc/x" << false;
    }
    void homeHosts() {
        QFETCH(QString, host);
        QFETCH(bool, home);
        QCOMPARE(isHomeNetworkHost(host), home);
    }

    // The cloud-free gates use the strict rule; these names stay public there.
    void strictRuleUnchanged() {
        for (const char *h : {"gaming-pc", "DESKTOP-AB12CD", "nas.home.arpa",
                              "gaming-pc.tail1234.ts.net", "arpa"})
            QVERIFY2(!isPrivateNetworkHost(QString::fromLatin1(h)), h);
        QVERIFY(!isPrivateNetworkHost(QUrl(QStringLiteral("http://gaming-pc:11434"))));
        QVERIFY(isPrivateNetworkHost(QUrl(QStringLiteral("http://192.168.1.2:11434"))));
    }

    void homeUrls() {
        QVERIFY(isHomeNetworkHost(QUrl(QStringLiteral("http://gaming-pc:11434/v1"))));
        QVERIFY(isHomeNetworkHost(QUrl(QStringLiteral("http://NAS.home.arpa/v1"))));
        QVERIFY(isHomeNetworkHost(QUrl(QStringLiteral("http://[::1]:8080"))));
        // The host is what counts, never the userinfo.
        QVERIFY(!isHomeNetworkHost(QUrl(QStringLiteral("http://gaming-pc@evil.com/"))));
        QVERIFY(!isHomeNetworkHost(QUrl(QStringLiteral("http://gaming-pc:pw@203.0.113.5/"))));
        QVERIFY(!isHomeNetworkHost(QUrl(QStringLiteral("http://evil.ts.net.attacker.com/"))));
        QVERIFY(!isHomeNetworkHost(QUrl(QStringLiteral("http://[2001:db8::1]:11434/"))));
        QVERIFY(!isHomeNetworkHost(QUrl(QStringLiteral("http:///v1"))));
        QVERIFY(!isHomeNetworkHost(QUrl(QStringLiteral("http://ai./v1"))));
        QVERIFY(!isHomeNetworkHost(QUrl::fromUserInput(QStringLiteral("http://ai./v1"))));
        QVERIFY(isHomeNetworkHost(QUrl(QStringLiteral("http://nas.home.arpa./v1"))));
    }

    void verdicts_data() {
        QTest::addColumn<QString>("proposed");
        QTest::addColumn<QString>("stored");
        QTest::addColumn<AiBaseUrlVerdict>("verdict");
        const QString none;
        QTest::newRow("empty") << "" << none << AiBaseUrlVerdict::Accept;
        QTest::newRow("blank") << "   " << kPublicHttp << AiBaseUrlVerdict::Accept;
        QTest::newRow("unchanged insecure") << kPublicHttp << kPublicHttp << AiBaseUrlVerdict::Accept;
        QTest::newRow("unchanged, spaces") << "  " + kPublicHttp + " " << kPublicHttp + " "
                                           << AiBaseUrlVerdict::Accept;
        QTest::newRow("unchanged invalid") << "not a url ::" << "not a url ::"
                                           << AiBaseUrlVerdict::Accept;
        QTest::newRow("new insecure") << kPublicHttp << none << AiBaseUrlVerdict::InsecureHttp;
        QTest::newRow("changed insecure") << "http://203.0.113.6/v1" << kPublicHttp
                                          << AiBaseUrlVerdict::InsecureHttp;
        QTest::newRow("insecure name") << "http://example.com/v1" << none
                                       << AiBaseUrlVerdict::InsecureHttp;
        QTest::newRow("userinfo trick") << "http://gaming-pc@evil.com/" << none
                                        << AiBaseUrlVerdict::InsecureHttp;
        QTest::newRow("ts.net look-alike") << "http://evil.ts.net.attacker.com/" << none
                                           << AiBaseUrlVerdict::InsecureHttp;
        QTest::newRow("decimal ip") << "http://3405803781/" << none
                                    << AiBaseUrlVerdict::InsecureHttp;
        QTest::newRow("absolute single label") << "http://ai./v1" << none
                                               << AiBaseUrlVerdict::InsecureHttp;
        QTest::newRow("invalid scheme") << "ftp://example.com" << none << AiBaseUrlVerdict::Invalid;
        QTest::newRow("no host") << "http://" << none << AiBaseUrlVerdict::Invalid;
        QTest::newRow("private http") << "http://192.168.1.20:11434" << none
                                      << AiBaseUrlVerdict::Accept;
        QTest::newRow("localhost http") << "http://localhost:8080/v1" << none
                                        << AiBaseUrlVerdict::Accept;
        // Plain http is fine to a home name, but the key goes there after a Yes.
        QTest::newRow("home name http") << "http://gaming-pc:11434" << none
                                        << AiBaseUrlVerdict::ConfirmNonVendor;
        QTest::newRow("home.arpa http") << "http://nas.home.arpa/v1" << none
                                        << AiBaseUrlVerdict::ConfirmNonVendor;
        QTest::newRow("ts.net http") << "http://pc.tail1234.ts.net:11434" << none
                                     << AiBaseUrlVerdict::ConfirmNonVendor;
        QTest::newRow("vendor") << "https://api.openai.com/v1" << none << AiBaseUrlVerdict::Accept;
        QTest::newRow("vendor look-alike") << "https://api.openai.com.evil.com/v1" << none
                                           << AiBaseUrlVerdict::ConfirmNonVendor;
        QTest::newRow("https non-vendor") << "https://example.com/v1" << none
                                          << AiBaseUrlVerdict::ConfirmNonVendor;
    }
    void verdicts() {
        QFETCH(QString, proposed);
        QFETCH(QString, stored);
        QFETCH(AiBaseUrlVerdict, verdict);
        QCOMPARE(int(checkAiBaseUrl(proposed, stored, AiHttpHosts::Home)), int(verdict));
    }

    // The cloud-free build: its gates take only private hosts, so plain http
    // to a home name is refused here too, never saved to be refused later.
    void verdictsCloudFree_data() {
        QTest::addColumn<QString>("proposed");
        QTest::addColumn<AiBaseUrlVerdict>("verdict");
        QTest::newRow("home name http") << "http://gaming-pc:11434" << AiBaseUrlVerdict::InsecureHttp;
        QTest::newRow("home.arpa http") << "http://nas.home.arpa/v1" << AiBaseUrlVerdict::InsecureHttp;
        QTest::newRow("ts.net http") << "http://pc.tail1234.ts.net:11434" << AiBaseUrlVerdict::InsecureHttp;
        QTest::newRow("public http") << kPublicHttp << AiBaseUrlVerdict::InsecureHttp;
        QTest::newRow("private http") << "http://192.168.1.20:11434" << AiBaseUrlVerdict::Accept;
        QTest::newRow("localhost http") << "http://localhost:8080/v1" << AiBaseUrlVerdict::Accept;
        QTest::newRow(".lan http") << "http://box.lan:11434" << AiBaseUrlVerdict::Accept;
        QTest::newRow("unchanged") << "" << AiBaseUrlVerdict::Accept;
    }
    void verdictsCloudFree() {
        QFETCH(QString, proposed);
        QFETCH(AiBaseUrlVerdict, verdict);
        QCOMPARE(int(checkAiBaseUrl(proposed, QString(), AiHttpHosts::PrivateOnly)), int(verdict));
    }

    // Preferences asks with the rule of the build it is in.
    void buildRule() {
#ifdef NOTEPATRA_NO_CLOUD
        const AiHttpHosts want = AiHttpHosts::PrivateOnly;
#else
        const AiHttpHosts want = AiHttpHosts::Home;
#endif
        QCOMPARE(int(aiHttpHostsForBuild()), int(want));
        for (const char *u : {"http://gaming-pc:11434", "http://192.168.1.20", "https://example.com/v1",
                              "http://203.0.113.5/v1", "http://ai./v1"}) {
            const QString url = QString::fromLatin1(u);
            QCOMPARE(int(checkAiBaseUrl(url, QString())), int(checkAiBaseUrl(url, QString(), want)));
        }
    }

    // The question before a non-vendor Base URL: plain http gets one more
    // sentence, saying the key and prompts would travel unencrypted.
    void nonVendorQuestion() {
        const QString http = PreferencesDialog::nonVendorBaseUrlQuestion(QStringLiteral(" http://gaming-pc:11434 "));
        const QString https = PreferencesDialog::nonVendorBaseUrlQuestion(QStringLiteral("https://example.com/v1"));
        QVERIFY2(http.contains(QLatin1String("plain http://")) && http.contains(QLatin1String("unencrypted")),
                 qPrintable(http));
        QVERIFY2(http.contains(QLatin1String("gaming-pc")), qPrintable(http));
        QVERIFY2(!https.contains(QLatin1String("unencrypted")) && !https.contains(QLatin1String("http://")),
                 qPrintable(https));
        QVERIFY2(https.contains(QLatin1String("example.com")), qPrintable(https));
        // The rest of the question is the same.
        QVERIFY(http.endsWith(https.section(QLatin1String("example.com"), 1)));
    }

    // The reported bug: a stored http:// public Base URL made OK/Apply refuse
    // to save anything, so a new interface language was silently dropped.
    void storedInsecureUrlDoesNotBlockSave() {
        auto &cfg = Config::instance();
        cfg.uiLanguage = QStringLiteral("en");
        cfg.aiBaseUrl = kPublicHttp;
        cfg.save();

        ModalWatchdog watchdog;
        PreferencesDialog dlg;
        auto *combo = dlg.findChild<QComboBox *>(QStringLiteral("uiLanguageCombo"));
        QVERIFY(combo);
        const int ja = combo->findData(QStringLiteral("ja"));
        QVERIFY2(ja > 0, "no Japanese catalogue bundled");
        auto *note = dlg.findChild<QLabel *>(QStringLiteral("insecureBaseUrlNote"));
        QVERIFY(note);
        QVERIFY2(!note->isHidden(), "the stored insecure Base URL is not pointed out");
        combo->setCurrentIndex(ja);

        auto *box = dlg.findChild<QDialogButtonBox *>();
        QVERIFY(box);
        box->button(QDialogButtonBox::Apply)->click();
        QApplication::processEvents();
        QVERIFY2(watchdog.seen.isEmpty(),
                 qPrintable(QStringLiteral("a message box opened: ") + watchdog.seen.join(", ")));
        QCOMPARE(cfg.uiLanguage, QStringLiteral("ja"));
        QCOMPARE(cfg.aiBaseUrl, kPublicHttp);  // kept as it was
        cfg.load();
        QCOMPARE(cfg.uiLanguage, QStringLiteral("ja"));

        // OK too, and the note follows the field.
        combo->setCurrentIndex(0);
        box->button(QDialogButtonBox::Ok)->click();
        QApplication::processEvents();
        QVERIFY2(watchdog.seen.isEmpty(), qPrintable(watchdog.seen.join(", ")));
        cfg.load();
        QCOMPARE(cfg.uiLanguage, QStringLiteral("en"));
        auto *url = baseUrlField(note);
        QVERIFY(url);
        QCOMPARE(url->text(), kPublicHttp);
        url->setText(QStringLiteral("https://api.openai.com/v1"));
        QVERIFY(note->isHidden());
        url->setText(QStringLiteral("http://example.com/v1"));
        QVERIFY(!note->isHidden());
    }

    void newInsecureUrlStillRefused() {
#ifndef Q_OS_LINUX
        QSKIP("opens a QMessageBox: the offscreen platform crashes on it outside Linux; "
              "the verdict itself is covered by verdicts()");
#else
        auto &cfg = Config::instance();
        cfg.uiLanguage = QStringLiteral("en");
        cfg.aiBaseUrl.clear();
        cfg.save();

        ModalWatchdog watchdog;
        PreferencesDialog dlg;
        auto *note = dlg.findChild<QLabel *>(QStringLiteral("insecureBaseUrlNote"));
        QVERIFY(note);
        QVERIFY(note->isHidden());
        auto *url = baseUrlField(note);
        QVERIFY(url);
        url->setText(kPublicHttp);
        auto *combo = dlg.findChild<QComboBox *>(QStringLiteral("uiLanguageCombo"));
        combo->setCurrentIndex(combo->findData(QStringLiteral("ja")));
        dlg.findChild<QDialogButtonBox *>()->button(QDialogButtonBox::Apply)->click();
        QApplication::processEvents();
        QCOMPARE(watchdog.seen, QStringList{QStringLiteral("Insecure Base URL")});
        QVERIFY(cfg.aiBaseUrl.isEmpty());
        QCOMPARE(cfg.uiLanguage, QStringLiteral("en"));  // nothing saved
        cfg.load();
        QVERIFY(cfg.aiBaseUrl.isEmpty());

        // A changed home-name URL is asked about once; No keeps the old value.
        url->setText(QStringLiteral("http://gaming-pc:11434"));
        dlg.findChild<QDialogButtonBox *>()->button(QDialogButtonBox::Apply)->click();
        QApplication::processEvents();
        QCOMPARE(watchdog.seen.size(), 2);
        QCOMPARE(watchdog.seen.last(), QStringLiteral("Non-vendor Base URL"));
        QVERIFY2(watchdog.texts.last().contains(QLatin1String("unencrypted")),
                 qPrintable(watchdog.texts.last()));
        QVERIFY(cfg.aiBaseUrl.isEmpty());
#endif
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
    qunsetenv("NOTEPATRA_UI_LANGUAGE");
    QApplication app(argc, argv);
    TestPreferencesBaseUrl t;
    return QTest::qExec(&t, argc, argv);
}

#include "test_preferences_base_url.moc"
