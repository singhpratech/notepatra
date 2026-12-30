// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_preview_persist — the Preview pane's open/closed state and splitter
// sizes survive a relaunch: MainWindow #1 opens the pane and sizes it, closes;
// Config is re-read from disk; MainWindow #2 restores both after it is shown.

#include "mainwindow.h"
#include "config.h"
#include "editor.h"
#include "preview_pane.h"

#include <QAction>
#include <QApplication>
#include <QSplitter>
#include <QTemporaryDir>
#include <QTest>
#include <QMouseEvent>
#include <QSplitterHandle>
#include <QTabWidget>
#include <QFile>

#include <cstdio>

static int g_passed = 0;
static int g_failed = 0;

#define EXPECT_TRUE(label, cond) \
    do { \
        if (cond) { ++g_passed; std::printf("  [PASS] %s\n", label); } \
        else { ++g_failed; std::printf("  [FAIL] %s\n", label); } \
        std::fflush(stdout); \
    } while (0)

struct Window {
    MainWindow *mw = nullptr;
    PreviewPane *pane = nullptr;
    QAction *act = nullptr;
    QSplitter *split = nullptr;
};

static Window launch() {
    Window w;
    w.mw = new MainWindow;
    w.mw->resize(1400, 900);
    w.mw->show();
    w.mw->runStartupNow();
    QTest::qWait(150);
    w.pane = w.mw->findChild<PreviewPane *>();
    w.act = w.mw->findChild<QAction *>(QStringLiteral("actPreviewPane"));
    w.split = w.pane ? qobject_cast<QSplitter *>(w.pane->parentWidget()) : nullptr;
    return w;
}

static void quit(Window &w) {
    w.mw->close();
    delete w.mw;
    w.mw = nullptr;
    QApplication::processEvents();
    // Prove the next window reads the state from disk, not from memory.
    Config &cfg = Config::instance();
    cfg.previewPaneVisible = false;
    cfg.previewPaneSizes.clear();
    cfg.load();
}

static double share(QSplitter *s) {
    const QList<int> sz = s ? s->sizes() : QList<int>();
    if (sz.size() != 2 || sz.at(0) + sz.at(1) <= 0) return -1;
    return double(sz.at(1)) / double(sz.at(0) + sz.at(1));
}

int main(int argc, char *argv[]) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QTemporaryDir cfgDir;
    qputenv("XDG_CONFIG_HOME", cfgDir.path().toUtf8());
    qputenv("XDG_DATA_HOME", cfgDir.path().toUtf8());
#ifdef Q_OS_WIN
    // Config::appConfigDir() reads APPDATA on Windows; without this every test shares one config.
    qputenv("APPDATA",     cfgDir.path().toUtf8());
    qputenv("USERPROFILE", cfgDir.path().toUtf8());
#endif
    qputenv("HOME", cfgDir.path().toUtf8());
    QApplication app(argc, argv);
    std::printf("=== test_preview_persist ===\n");

    Window w1 = launch();
    if (!w1.pane || !w1.act || !w1.split) {
        std::printf("  [FAIL] pane / action / splitter not found\n");
        return 1;
    }
    EXPECT_TRUE("1: fresh config -> pane hidden", !w1.pane->isVisible());
    w1.act->trigger();
    QTest::qWait(50);
    const int total = w1.split->width();
    w1.split->setSizes({total * 70 / 100, total - total * 70 / 100});
    QTest::qWait(50);
    const double wanted = share(w1.split);
    std::printf("     #1 sizes share=%.3f\n", wanted);
    EXPECT_TRUE("1: pane open at ~30%", w1.pane->isVisible() && wanted > 0.25 && wanted < 0.35);
    quit(w1);
    EXPECT_TRUE("1: state written to disk", Config::instance().previewPaneVisible &&
                                                Config::instance().previewPaneSizes.size() == 2);

    Window w2 = launch();
    const double got = share(w2.split);
    std::printf("     #2 sizes share=%.3f\n", got);
    EXPECT_TRUE("2: pane restored visible, action checked", w2.pane && w2.pane->isVisible() && w2.act->isChecked());
    EXPECT_TRUE("2: splitter sizes restored within 5%", got > 0 && qAbs(got - wanted) <= 0.05);
    w2.act->trigger();
    QTest::qWait(30);
    quit(w2);

    Window w3 = launch();
    EXPECT_TRUE("3: closed pane stays closed", w3.pane && !w3.pane->isVisible() && !w3.act->isChecked());
    quit(w3);

    // 4: wide tabs open behind the file (Diagram, the SQL formatter) don't
    // hold the divider: every open tab's minimum width used to count, so
    // Preview couldn't be widened for reading.
    {
        Window w = launch();
        QTemporaryDir docs;
        const QString md = docs.path() + "/notes.md";
        {
            QFile f(md);
            if (f.open(QIODevice::WriteOnly)) f.write("# Notes\n\nSomething to read.\n");
        }
        w.mw->openFile(md);
        QTest::qWait(80);
        auto *tabs = qobject_cast<QTabWidget *>(w.split->widget(0));
        Editor *file = nullptr;
        for (int i = 0; tabs && i < tabs->count() && !file; ++i) file = qobject_cast<Editor *>(tabs->widget(i));
        EXPECT_TRUE("4: the file is open in a tab", tabs && file);
        if (!tabs || !file) return 1;
        w.act->trigger();
        QTest::qWait(80);
        QWidget *wide = nullptr;
        for (const char *id : {"Diagram", "SQLFormatter"}) {
            for (QAction *a : w.mw->findChildren<QAction *>())
                if (a->property("npFeatureAction").toString() == QLatin1String(id)) a->trigger();
            QTest::qWait(80);
            if (!wide) wide = tabs->currentWidget();
        }
        const int total = w.split->width();
        EXPECT_TRUE("4: Diagram's tab needs more than half the width (the checks below mean something)",
                    wide && wide != file && wide->minimumSizeHint().width() > total / 2);
        tabs->setCurrentWidget(file);
        QTest::qWait(60);
        auto drag = [](QSplitterHandle *h, int dx) {
            const QPoint a(h->width() / 2, h->height() / 2), b = a + QPoint(dx, 0);
            QMouseEvent press(QEvent::MouseButtonPress, a, h->mapToGlobal(a), Qt::LeftButton,
                              Qt::LeftButton, Qt::NoModifier);
            QApplication::sendEvent(h, &press);
            QMouseEvent move(QEvent::MouseMove, b, h->mapToGlobal(b), Qt::NoButton, Qt::LeftButton,
                             Qt::NoModifier);
            QApplication::sendEvent(h, &move);
            QMouseEvent release(QEvent::MouseButtonRelease, b, h->mapToGlobal(b), Qt::LeftButton,
                                Qt::NoButton, Qt::NoModifier);
            QApplication::sendEvent(h, &release);
            QTest::qWait(40);
        };
        drag(w.split->handle(1), total / 5 - w.split->sizes().value(0));
        const QList<int> chosen = w.split->sizes();
        std::printf("     #4 total=%d after the drag: editor %d, Preview %d\n", total, chosen.value(0),
                    chosen.value(1));
        EXPECT_TRUE("4: dragged left, the divider goes there: Preview gets three quarters",
                    chosen.size() == 2 && chosen.at(0) <= total / 4);
        tabs->setCurrentWidget(wide);
        QTest::qWait(60);
        EXPECT_TRUE("4: Diagram on show gets the room it needs (the divider moves right)",
                    w.split->sizes().value(0) > chosen.value(0) + 100);
        tabs->setCurrentWidget(file);
        QTest::qWait(60);
        const QList<int> back = w.split->sizes();
        std::printf("     #4 back on the file: editor %d, Preview %d\n", back.value(0), back.value(1));
        EXPECT_TRUE("4: back on the file, Preview is as wide as it was",
                    back.size() == 2 && qAbs(back.at(1) - chosen.value(1)) <= 2);
        quit(w);
    }

    std::printf("\n=== %d passed, %d failed ===\n", g_passed, g_failed);
    return g_failed == 0 ? 0 : 1;
}
