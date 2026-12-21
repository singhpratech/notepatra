// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_gitpanel_teardown — deleting the Git panel while a git command runs
// returns promptly, shows no error box and does not crash.
//
// A `git` wrapper first on PATH passes every command to the real git except
// `status`, which sleeps, so the panel's status refresh is still running when
// the panel is deleted. Before the fix the killed run's finished handler ran
// on the half-destroyed panel and opened a "Git status" error box.

#include "src/gitpanel.h"

#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QMessageBox>
#include <QProcess>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTimer>
#include <cstdio>
#include <functional>

static int g_pass = 0, g_fail = 0;
static void check(const char *what, bool ok) {
    if (ok) ++g_pass; else ++g_fail;
    std::printf("  [%s] %s\n", ok ? "PASS" : "FAIL", what);
}

static bool waitFor(const std::function<bool()> &cond, int ms) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        if (cond()) return true;
        QApplication::processEvents(QEventLoop::AllEvents, 30);
    }
    return cond();
}

static bool runningGit(GitPanel *panel) {
    for (QProcess *p : panel->findChildren<QProcess *>())
        if (p->state() == QProcess::Running) return true;
    return false;
}

int main(int argc, char *argv[]) {
    QTemporaryDir home;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", home.path().toUtf8());
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    setvbuf(stdout, nullptr, _IONBF, 0);
    std::printf("=== test_gitpanel_teardown ===\n");

#ifdef Q_OS_WIN
    std::printf("  [SKIP] the git wrapper is a shell script\n");
    return 0;
#else
    const QString realGit = QStandardPaths::findExecutable("git");
    if (realGit.isEmpty() || !QFile::exists("/bin/sh")) {
        std::printf("  [SKIP] git or /bin/sh not found\n");
        return 0;
    }
    // A wedge here is the bug itself (a modal box on a dying panel).
    QTimer::singleShot(60000, []() {
        std::printf("WATCHDOG: deleting the panel wedged\n");
        std::_Exit(3);
    });

    QTemporaryDir repo, bin;
    {
        QProcess p;
        p.setWorkingDirectory(repo.path());
        p.start(realGit, {"init", "-q"});
        if (!p.waitForFinished(15000) || p.exitCode() != 0) {
            std::printf("  git init failed\n");
            return 1;
        }
    }
    const QString wrapper = QDir(bin.path()).filePath("git");
    {
        QFile f(wrapper);
        f.open(QIODevice::WriteOnly);
        f.write(QStringLiteral("#!/bin/sh\n"
                               "for a in \"$@\"; do [ \"$a\" = status ] && exec sleep 30; done\n"
                               "exec '%1' \"$@\"\n").arg(realGit).toUtf8());
        f.close();
        f.setPermissions(f.permissions() | QFileDevice::ExeOwner);
    }
    qputenv("PATH", (bin.path() + ":" + qEnvironmentVariable("PATH")).toUtf8());

    auto *panel = new GitPanel;
    panel->show();
    panel->refresh(repo.path());
    check("the status refresh is running when the panel is deleted",
          waitFor([panel] { return runningGit(panel); }, 5000));

    // An error box opened during the delete is noted and closed, so the old
    // code fails here instead of waiting on the box.
    bool box = false;
    QTimer boxWatch;
    QObject::connect(&boxWatch, &QTimer::timeout, [&box]() {
        for (QWidget *w : QApplication::topLevelWidgets())
            if (auto *m = qobject_cast<QMessageBox *>(w); m && m->isVisible()) {
                box = true;
                m->reject();
            }
    });
    boxWatch.start(50);
    QElapsedTimer t;
    t.start();
    delete panel;
    const qint64 ms = t.elapsed();
    std::printf("  delete took %lld ms\n", static_cast<long long>(ms));
    check("deleting the panel returns within 5 s", ms < 5000);
    waitFor([] { return false; }, 300);
    check("no error box appears", !box);

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
#endif
}
