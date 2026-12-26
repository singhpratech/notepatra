// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_git_refresh_locks: Notepatra's own git refreshes never take
// .git/index.lock.
//
// A plain `git status` rewrites the index when file times changed (it
// refreshes the index as a side effect), and for that it takes
// .git/index.lock. A git the user runs in a terminal at that same moment (a
// commit, the next step of a rebase) then fails: "Unable to create
// '.../index.lock': File exists". Tahni (its engine) refreshes when the tab
// shows and when the git folder changes, the AI git tools and the MCP git
// context run status too; each must leave the index file alone
// (GIT_OPTIONAL_LOCKS=0).
//
// A control first shows the setup really makes a plain status write the
// index, so "unchanged" means something.

#include "src/ai_tools.h"
#include "src/git_tools.h"
#include "src/git_write.h"
#include "src/git_engine.h"

#include <QApplication>
#include <QDateTime>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QStandardPaths>
#include <QTemporaryDir>

#include <cstdio>
#include <functional>

static int g_pass = 0, g_fail = 0;
static void check(const QString &what, bool ok, const QString &detail = QString()) {
    if (ok)
        ++g_pass;
    else
        ++g_fail;
    std::printf("  [%s] %s\n", ok ? "PASS" : "FAIL", qPrintable(what));
    if (!ok && !detail.isEmpty())
        std::printf("         %s\n", qPrintable(detail));
}

static bool waitFor(const std::function<bool()> &cond, int ms) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        if (cond())
            return true;
        QApplication::processEvents(QEventLoop::AllEvents, 30);
    }
    return cond();
}

static QString g_git;

static bool git(const QString &dir, const QStringList &args) {
    QProcess p;
    p.setWorkingDirectory(dir);
    p.start(g_git, args);
    return p.waitForFinished(30000) && p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
}

static void put(const QString &path, const QByteArray &bytes) {
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile f(path);
    f.open(QIODevice::WriteOnly | QIODevice::Truncate);
    f.write(bytes);
}

static QByteArray slurp(const QString &path) {
    QFile f(path);
    return f.open(QIODevice::ReadOnly) ? f.readAll() : QByteArray();
}

static const QStringList kFiles{"a.txt", "b.txt", "d/c.txt"};

// The same bytes, a newer time: the index's stat data no longer matches.
static void touchAll(const QString &repo, int secs) {
    for (const QString &f : kFiles) {
        const QString p = repo + "/" + f;
        const QByteArray b = slurp(p);
        QFile::remove(p);
        put(p, b);
        QFile h(p);
        if (h.open(QIODevice::ReadWrite))
            h.setFileTime(QDateTime::currentDateTime().addSecs(secs),
                          QFileDevice::FileModificationTime);
    }
}

struct IndexStamp {
    QByteArray bytes;
    qint64 mtime = 0;
    bool operator==(const IndexStamp &o) const {
        return bytes == o.bytes && mtime == o.mtime;
    }
};

static IndexStamp stamp(const QString &repo) {
    const QString p = repo + "/.git/index";
    return {slurp(p), QFileInfo(p).lastModified().toMSecsSinceEpoch()};
}

int main(int argc, char *argv[]) {
    QTemporaryDir home;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", (home.path() + "/.config").toUtf8());
    qputenv("QT_QPA_PLATFORM", "offscreen");
    const QString cfg = home.path() + "/gitconfig";
    put(cfg, "[user]\n\tname = Lock Test\n\temail = lock@example.invalid\n"
             "[init]\n\tdefaultBranch = main\n[core]\n\tautocrlf = false\n");
    qputenv("GIT_CONFIG_GLOBAL", cfg.toUtf8());
    qputenv("GIT_CONFIG_NOSYSTEM", "1");
    qunsetenv("GIT_OPTIONAL_LOCKS");
    qunsetenv("GIT_DIR");
    qunsetenv("GIT_WORK_TREE");
    qunsetenv("GIT_INDEX_FILE");
    QApplication app(argc, argv);
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    std::printf("=== test_git_refresh_locks ===\n");
    g_git = QStandardPaths::findExecutable("git");
    if (g_git.isEmpty()) {
        std::printf("SKIP test_git_refresh_locks: git is not installed\n");
        return 0;
    }
    QTemporaryDir tmp;
    const QString repo = QDir(tmp.path()).filePath("repo");
    QDir().mkpath(repo);
    git(repo, {"init", "-q"});
    for (const QString &f : kFiles)
        put(repo + "/" + f, f.toUtf8() + " content\n");
    git(repo, {"add", "-A"});
    git(repo, {"commit", "-q", "-m", "one"});
    put(repo + "/a.txt", "a changed\n"); // something to show
    int secs = 10;

    // Control: a plain status does write the index here.
    touchAll(repo, secs += 10);
    {
        const IndexStamp before = stamp(repo);
        git(repo, {"status", "--porcelain"});
        check("control: a plain git status rewrites the index after the file times change",
              !(stamp(repo) == before));
    }

    // Tahni: its engine opens the repository, reads the status and refreshes
    // the refs, as on showing the tab and after a change in the git folder.
    {
        touchAll(repo, secs += 10);
        IndexStamp before = stamp(repo);
        GitEngine eng(repo);
        bool opened = false, openOk = false;
        eng.whenOpen([&](bool ok, const QString &) {
            opened = true;
            openOk = ok;
        });
        waitFor([&] { return opened; }, 20000);
        check("Tahni: the engine opens the repository", openOk, eng.openError());
        bool got = false;
        GitStatus st;
        eng.status([&](const GitStatus &s) {
            st = s;
            got = true;
        });
        waitFor([&] { return got; }, 20000);
        check("Tahni: the status answers", got && st.ok);
        eng.refresh();
        waitFor([&] { return false; }, 300);
        waitFor([&] { return eng.pendingJobs() == 0; }, 20000);
        check("Tahni: opening, the status and a refresh leave the index alone",
              stamp(repo) == before);
        touchAll(repo, secs += 10);
        before = stamp(repo);
        got = false;
        eng.status([&](const GitStatus &) { got = true; });
        waitFor([&] { return got; }, 20000);
        eng.refresh();
        waitFor([&] { return false; }, 300);
        waitFor([&] { return eng.pendingJobs() == 0; }, 20000);
        check("Tahni: its refresh after a file change leaves the index alone",
              stamp(repo) == before);
    }

    // The MCP git context (GitWrite::context runs status).
    {
        touchAll(repo, secs += 10);
        const IndexStamp before = stamp(repo);
        QString err;
        const QJsonObject ctx = GitWrite::context(repo, &err);
        check("MCP git context: answers", err.isEmpty() && !ctx.isEmpty(), err);
        check("MCP git context: leaves the index alone", stamp(repo) == before);
    }

    // The AI assistant's git_status tool.
    {
        touchAll(repo, secs += 10);
        const IndexStamp before = stamp(repo);
        AiTools::ToolCall call;
        call.id = "t1";
        call.name = "git_status";
        const AiTools::ToolResult r = GitTools::executeGitStatus(call, repo);
        check("AI git_status: leaves the index alone", stamp(repo) == before);
        Q_UNUSED(r);
    }

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
