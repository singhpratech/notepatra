// The test suite never runs the startup update check.
//
// MainWindow's ctor schedules checkForUpdates(silent) 3 s after construction.
// Tests that build a real MainWindow and live past 3 s used to contact
// GitHub, and on a branch older than the newest release a modal "A new
// version of Notepatra is available" box failed or hung them.
//   §1 NpUpdateCheck::startupCheckWanted decision table.
//   §2 Guard (under ctest): this process has NOTEPATRA_NO_UPDATE_CHECK=1, and
//      `ctest --show-only=json-v1` shows it on EVERY registered test.
//   §3 Real MainWindow with the variable set: no check starts in 3.6 s and
//      updates/lastCheck is not written.
//   §4 Variable cleared, same setup: the check starts within ~4 s (proves §3
//      waited long enough). Dry-run seam: it never reaches the network.
// Fully offline.

#include "mainwindow.h"
#include "update_check_policy.h"

#include <QApplication>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMessageBox>
#include <QProcess>
#include <QSettings>
#include <QTemporaryDir>

#include <cstdio>
#include <functional>

static int g_pass = 0, g_fail = 0;
#define EXPECT(label, cond)                                                                        \
    do {                                                                                           \
        if (cond) {                                                                                \
            ++g_pass;                                                                              \
            std::printf("  [PASS] %s\n", label);                                                   \
        } else {                                                                                   \
            ++g_fail;                                                                              \
            std::printf("  [FAIL] %s\n", label);                                                   \
        }                                                                                          \
        fflush(stdout);                                                                            \
    } while (0)

static void pumpUntil(int maxMs, const std::function<bool()> &done) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < maxMs && !(done && done()))
        QApplication::processEvents(QEventLoop::AllEvents, 10);
}

static int visibleMessageBoxCount() {
    int n = 0;
    for (QWidget *w : QApplication::topLevelWidgets())
        if (auto *mb = qobject_cast<QMessageBox *>(w))
            if (mb->isVisible())
                ++n;
    return n;
}

static void sectionDecisionTable() {
    std::printf("Section 1 - decision table\n");
    const QDateTime now = QDateTime::currentDateTime();
    const QDateTime never;
    const QDateTime hourAgo = now.addSecs(-3600);
    const QDateTime dayAndHourAgo = now.addSecs(-25 * 3600);
    struct Row {
        const char *label;
        bool setting;
        QDateTime last;
        QByteArray env;
        bool want;
    };
    const Row rows[] = {
        {"setting off, never checked, env unset -> no", false, never, QByteArray(), false},
        {"setting on, checked 1 h ago, env unset -> no", true, hourAgo, QByteArray(), false},
        {"setting on, checked 25 h ago, env unset -> yes", true, dayAndHourAgo, QByteArray(), true},
        {"setting on, never checked, env unset -> yes", true, never, QByteArray(), true},
        {"setting on, never checked, env \"\" -> yes", true, never, QByteArray(""), true},
        {"setting on, never checked, env \"0\" -> yes", true, never, QByteArray("0"), true},
        {"setting on, never checked, env \"1\" -> no", true, never, QByteArray("1"), false},
        {"setting on, never checked, env \"yes\" -> no", true, never, QByteArray("yes"), false},
        {"setting on, checked 25 h ago, env \"1\" -> no", true, dayAndHourAgo, QByteArray("1"),
         false},
        {"setting off, never checked, env \"0\" -> no", false, never, QByteArray("0"), false},
    };
    for (const Row &r : rows)
        EXPECT(r.label, NpUpdateCheck::startupCheckWanted(r.setting, r.last, now, r.env) == r.want);
}

// argv: <ctest> <build dir> <config>, passed only by the ctest registration.
static void sectionCtestGuard(int argc, char *argv[]) {
    std::printf("Section 2 - every registered test has %s=1\n", NpUpdateCheck::kDisableEnvVar);
    if (argc < 3) {
        std::printf("  [SKIP] not run by ctest (no ctest path / build dir arguments)\n");
        return;
    }
    EXPECT("this test runs with NOTEPATRA_NO_UPDATE_CHECK=1",
           qgetenv(NpUpdateCheck::kDisableEnvVar) == "1");

    QStringList args{"--show-only=json-v1"};
    if (argc >= 4 && argv[3][0] != '\0')
        args << "-C" << QString::fromLocal8Bit(argv[3]);
    QProcess ctest;
    ctest.setWorkingDirectory(QString::fromLocal8Bit(argv[2]));
    ctest.start(QString::fromLocal8Bit(argv[1]), args);
    const bool finished = ctest.waitForFinished(60000);
    EXPECT("ctest --show-only=json-v1 ran", finished && ctest.exitCode() == 0);
    if (!finished) {
        ctest.kill();
        ctest.waitForFinished(5000);
        return;
    }
    const QJsonArray tests =
        QJsonDocument::fromJson(ctest.readAllStandardOutput()).object().value("tests").toArray();
    QStringList missing;
    bool sawSelf = false;
    for (const QJsonValue &tv : tests) {
        const QJsonObject t = tv.toObject();
        const QString name = t.value("name").toString();
        if (name == QLatin1String("test_startup_update_check"))
            sawSelf = true;
        bool has = false;
        for (const QJsonValue &pv : t.value("properties").toArray()) {
            const QJsonObject p = pv.toObject();
            if (p.value("name").toString() != QLatin1String("ENVIRONMENT"))
                continue;
            const QJsonValue v = p.value("value");
            const QJsonArray vals = v.isArray() ? v.toArray() : QJsonArray{v};
            for (const QJsonValue &e : vals)
                if (e.toString() == QLatin1String("NOTEPATRA_NO_UPDATE_CHECK=1"))
                    has = true;
        }
        if (!has)
            missing << name;
    }
    std::printf("  %d registered tests inspected\n", int(tests.size()));
    EXPECT("listing includes this test (not vacuous)", sawSelf && tests.size() > 1);
    if (!missing.isEmpty())
        std::printf("  missing on: %s\n", qPrintable(missing.join(", ")));
    EXPECT("no registered test lacks NOTEPATRA_NO_UPDATE_CHECK=1", missing.isEmpty());
}

int main(int argc, char *argv[]) {
    QTemporaryDir cfg;
    qputenv("XDG_CONFIG_HOME", cfg.path().toUtf8());
    qputenv("XDG_DATA_HOME", cfg.path().toUtf8());
#ifdef Q_OS_MAC
    qputenv("HOME", cfg.path().toUtf8());
#endif
#ifdef Q_OS_WIN
    qputenv("APPDATA", cfg.path().toUtf8());
    qputenv("USERPROFILE", cfg.path().toUtf8());
#endif
    qputenv("QT_QPA_PLATFORM", "offscreen");

    QApplication app(argc, argv);
    std::printf("=== test_startup_update_check ===\n\n");
    fflush(stdout);

    sectionDecisionTable();
    sectionCtestGuard(argc, argv);

    // QSettings("Notepatra", "Notepatra") is the registry on Windows and may
    // not follow HOME on macOS: snapshot the two keys this test changes and
    // put them back at the end.
    const QStringList keys{"updates/checkOnStartup", "updates/lastCheck"};
    QMap<QString, QVariant> saved;
    {
        QSettings s("Notepatra", "Notepatra");
        for (const QString &k : keys) {
            if (s.contains(k))
                saved.insert(k, s.value(k));
            s.remove(k); // checkOnStartup at its default, never checked
        }
    }
    auto lastCheckWritten = []() {
        QSettings s("Notepatra", "Notepatra");
        return s.contains("updates/lastCheck");
    };

    std::printf("Section 3 - variable set: no startup check\n");
    {
        qputenv(NpUpdateCheck::kDisableEnvVar, "1");
        MainWindow mw;
        mw.setUpdateCheckDryRunForTest(true); // even a regression stays offline
        mw.show();
        pumpUntil(3600, nullptr);
        EXPECT("no update check started in 3.6 s", mw.updateChecksStartedForTest() == 0);
        EXPECT("updates/lastCheck not written", !lastCheckWritten());
        EXPECT("no message box", visibleMessageBoxCount() == 0);
    }

    std::printf("Section 4 - variable cleared: the startup check does start\n");
    {
        qunsetenv(NpUpdateCheck::kDisableEnvVar);
        {
            QSettings s("Notepatra", "Notepatra");
            s.remove("updates/lastCheck");
        }
        MainWindow mw;
        mw.setUpdateCheckDryRunForTest(true);
        mw.show();
        QElapsedTimer t;
        t.start();
        pumpUntil(4500, [&mw]() { return mw.updateChecksStartedForTest() > 0; });
        std::printf("  first check after %lld ms\n", static_cast<long long>(t.elapsed()));
        pumpUntil(200, nullptr);
        EXPECT("exactly one update check started within 4.5 s",
               mw.updateChecksStartedForTest() == 1);
        EXPECT("updates/lastCheck written after the check", lastCheckWritten());
        EXPECT("no message box", visibleMessageBoxCount() == 0);
    }

    {
        QSettings s("Notepatra", "Notepatra");
        for (const QString &k : keys) {
            if (saved.contains(k))
                s.setValue(k, saved.value(k));
            else
                s.remove(k);
        }
    }

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
