// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_toolbar_icons_hidpi — the Built-in Tools toolbar is whole at every
// display scale.
//
// The test runs itself once per scale (1, 1.25, 1.5, 2; QT_SCALE_FACTOR, set
// before the application starts, with the app's own high-DPI attributes)
// and checks, for every toolbar button of a real MainWindow:
//   * its icon is the whole icon at the screen's density: the pixmap the
//     button paints is 32 logical px at the screen's device size, its four
//     rounded corners are clear and the middle of each edge is painted.
//     (The icon was once drawn at scale², so at 2x only its top-left
//     quarter fitted and every icon looked cut off.)
//   * its label fits the button.
//
// Offscreen, isolated HOME/XDG (+APPDATA/USERPROFILE on Windows), no network.

#include "config.h"
#include "mainwindow.h"

#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QImage>
#include <QPixmap>
#include <QProcess>
#include <QProcessEnvironment>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTimer>
#include <QToolBar>
#include <QToolButton>
#include <QWindow>

#include <cstdio>
#include <cstring>

static int g_pass = 0, g_fail = 0;
static void check(const QString &label, bool ok) {
    std::printf("  [%s] %s\n", ok ? "PASS" : "FAIL", qPrintable(label));
    ok ? ++g_pass : ++g_fail;
}

static void pump(int ms) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) QApplication::processEvents(QEventLoop::AllEvents, 10);
}

// Alpha of the icon at a point given in its 32-px logical coordinates.
static int alphaAt(const QImage &img, qreal scale, qreal x, qreal y) {
    const int px = qBound(0, int(x * scale), img.width() - 1);
    const int py = qBound(0, int(y * scale), img.height() - 1);
    return qAlpha(img.pixel(px, py));
}

static int runChild(int argc, char **argv) {
    const qreal scale = qEnvironmentVariable("QT_SCALE_FACTOR", "1").toDouble();
#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
    QGuiApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);
#endif
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling, true);
    QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps, true);
    QStandardPaths::setTestModeEnabled(true);
    QApplication app(argc, argv);
    // The screen's ratio: the scale times the platform's own DPI factor
    // (offscreen reports 100 dpi, so 2x is a ratio of 2.08).
    const qreal ratio = qApp->devicePixelRatio();
    std::printf("-- scale %.2f (device pixel ratio %.4f)\n", scale, ratio);
    check(QStringLiteral("the app runs scaled (ratio %1 for scale %2)").arg(ratio).arg(scale),
          ratio >= scale - 0.01);

    QDir().mkpath(Config::appConfigDir());
    {
        QFile f(Config::appConfigDir() + QStringLiteral("/config.json"));
        if (f.open(QIODevice::WriteOnly)) f.write("{\"showWelcomeOnStartup\": false}\n");
    }
    Config::instance().load();
    auto *mw = new MainWindow();
    mw->resize(1600, 700);
    mw->show();
    pump(300);

    const QToolBar *bar = mw->findChild<QToolBar *>(QStringLiteral("featureShortcutBar"));
    check("the Built-in Tools toolbar exists", bar != nullptr);
    const QList<QToolButton *> buttons = mw->findChildren<QToolButton *>(QStringLiteral("featureShortcutButton"));
    check(QStringLiteral("it has its buttons (%1)").arg(buttons.size()), buttons.size() >= 10);
    QStringList cut, wrongSize, textCut;
    for (QToolButton *b : buttons) {
        const QSize logical = b->iconSize();
        const QPixmap pm = b->icon().pixmap(b->window()->windowHandle(), logical);
        const QImage img = pm.toImage().convertToFormat(QImage::Format_ARGB32);
        const qreal s = pm.devicePixelRatio();
        const int expected = int(logical.width() * ratio + 0.5);
        if (qAbs(img.width() - expected) > 1 || qAbs(s - ratio) > 0.01)
            wrongSize << QStringLiteral("%1 %2px@%3").arg(b->text()).arg(img.width()).arg(s);
        // The icon is a rounded square from 1 to 31 with an 8-px radius.
        const bool cornersClear = alphaAt(img, s, 1.2, 1.2) < 60 && alphaAt(img, s, 30.8, 1.2) < 60
                                  && alphaAt(img, s, 1.2, 30.8) < 60 && alphaAt(img, s, 30.8, 30.8) < 60;
        const bool edgesPainted = alphaAt(img, s, 16, 2.6) > 200 && alphaAt(img, s, 16, 29.4) > 200
                                  && alphaAt(img, s, 2.6, 16) > 200 && alphaAt(img, s, 29.4, 16) > 200;
        if (!cornersClear || !edgesPainted) cut << b->text();
        if (b->fontMetrics().horizontalAdvance(b->text()) > b->contentsRect().width()
            || b->height() < b->sizeHint().height())
            textCut << b->text();
    }
    check(QStringLiteral("every icon is drawn at the screen's density (wrong: %1)").arg(wrongSize.join(", ")),
          wrongSize.isEmpty());
    check(QStringLiteral("every icon is whole: corners clear, edges painted (cut: %1)").arg(cut.join(", ")),
          cut.isEmpty());
    check(QStringLiteral("every label fits its button (cut: %1)").arg(textCut.join(", ")), textCut.isEmpty());
    delete mw;
    std::printf("=== scale %.2f: %d passed, %d failed ===\n", scale, g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}

int main(int argc, char *argv[]) {
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    if (argc >= 2 && std::strcmp(argv[1], "--child") == 0) return runChild(argc, argv);

    QCoreApplication app(argc, argv);
    QTemporaryDir home;
    if (!home.isValid()) return 2;
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert(QStringLiteral("HOME"), home.path());
    env.insert(QStringLiteral("XDG_CONFIG_HOME"), home.path() + QStringLiteral("/.config"));
    env.insert(QStringLiteral("XDG_DATA_HOME"), home.path() + QStringLiteral("/.local/share"));
#ifdef Q_OS_WIN
    env.insert(QStringLiteral("APPDATA"), home.path() + QStringLiteral("/AppData/Roaming"));
    env.insert(QStringLiteral("LOCALAPPDATA"), home.path() + QStringLiteral("/AppData/Local"));
    env.insert(QStringLiteral("USERPROFILE"), home.path());
#endif
    env.insert(QStringLiteral("QT_QPA_PLATFORM"), QStringLiteral("offscreen"));
    env.insert(QStringLiteral("NOTEPATRA_NO_UPDATE_CHECK"), QStringLiteral("1"));
    env.remove(QStringLiteral("QT_SCREEN_SCALE_FACTORS"));
    env.remove(QStringLiteral("QT_AUTO_SCREEN_SCALE_FACTOR"));
    std::printf("=== test_toolbar_icons_hidpi ===\n");
    int failed = 0;
    for (const char *scale : {"1", "1.25", "1.5", "2"}) {
        QProcess child;
        QProcessEnvironment e = env;
        e.insert(QStringLiteral("QT_SCALE_FACTOR"), QString::fromLatin1(scale));
        child.setProcessEnvironment(e);
        child.setProcessChannelMode(QProcess::ForwardedChannels);
        child.start(QCoreApplication::applicationFilePath(), {QStringLiteral("--child")});
        const bool ended = child.waitForFinished(120000);
        const bool ok = ended && child.exitStatus() == QProcess::NormalExit && child.exitCode() == 0;
        if (!ended) child.kill();
        std::printf("  [%s] scale %s\n", ok ? "PASS" : "FAIL", scale);
        failed += ok ? 0 : 1;
    }
    std::printf("\n=== Summary: %d scale(s) failed ===\n", failed);
    return failed == 0 ? 0 : 1;
}
