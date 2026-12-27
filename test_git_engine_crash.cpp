// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_git_engine_crash: the Git tool engine stopped half-way.
//
// For commit, merge, cherry-pick, history rewrite, stash push and pop,
// push (to a local bare server) and undo, a hook or a filter holds git at a
// known point ("the gate": it writes a mark file and waits to be released).
// Then one of:
//   git-killed   SIGKILL to the engine's git child; Notepatra keeps running;
//   app-killed   the whole app process (a child copy of this test running
//                the engine) is killed; git finishes on its own;
//   both-killed  the app and its git child are killed (a power cut).
// After a restart (a new engine on the repository):
//   * git fsck --full is clean;
//   * a lock file git left behind is reported in plain words and never
//     deleted by Notepatra;
//   * what was interrupted is in the activity log (an app kill), nothing is
//     left "running", a torn last log line is tolerated;
//   * the operation can be aborted, or undone, or there is nothing to do;
//   * no content that was in the working tree or the index is lost.
//
// POSIX only (hooks via sh, pgrep, kill): elsewhere it prints SKIP lines.

#include "src/git_engine.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QSet>
#include <QStandardPaths>
#include <QTemporaryDir>

#include <cstdio>
#include <functional>
#include <memory>

static int g_pass = 0, g_fail = 0;

static void check(const QString &what, bool ok, const QString &detail = QString()) {
    if (ok) {
        ++g_pass;
        std::printf("  [PASS] %s\n", qPrintable(what));
        return;
    }
    ++g_fail;
    std::printf("  [FAIL] %s\n", qPrintable(what));
    if (!detail.isEmpty())
        std::printf("         %s\n", qPrintable(detail.left(3000)));
    std::fflush(stdout);
}

static bool waitFor(const std::function<bool()> &cond, int ms = 60000) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        if (cond())
            return true;
        QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
    }
    return cond();
}

struct Sh {
    bool ok = false;
    QString out, err;
};

static Sh run(const QString &dir, const QString &prog, const QStringList &args) {
    QProcess p;
    p.setWorkingDirectory(dir);
    p.start(prog, args);
    Sh s;
    if (!p.waitForStarted(10000))
        return s;
    p.closeWriteChannel();
    p.waitForFinished(120000);
    s.out = QString::fromUtf8(p.readAllStandardOutput()).trimmed();
    s.err = QString::fromUtf8(p.readAllStandardError()).trimmed();
    s.ok = p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
    return s;
}

static Sh git(const QString &dir, const QStringList &args) {
    return run(dir, "git", QStringList{"-c", "core.quotePath=false"} + args);
}

static void put(const QString &path, const QByteArray &bytes) {
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile f(path);
    f.open(QIODevice::WriteOnly | QIODevice::Truncate);
    f.write(bytes);
}

static QString blobId(const QByteArray &bytes) {
    QCryptographicHash h(QCryptographicHash::Sha1);
    h.addData("blob " + QByteArray::number(bytes.size()));
    h.addData(QByteArray(1, '\0'));
    h.addData(bytes);
    return QString::fromLatin1(h.result().toHex());
}

// Blobs in the working tree (raw bytes) and the index, without .git.
static QSet<QString> blobsNow(const QString &repo) {
    QSet<QString> out;
    std::function<void(const QString &)> walk = [&](const QString &d) {
        for (const QFileInfo &fi :
             QDir(d).entryInfoList(QDir::AllEntries | QDir::Hidden | QDir::NoDotAndDotDot)) {
            if (fi.fileName() == ".git")
                continue;
            if (fi.isDir() && !fi.isSymLink()) {
                walk(fi.absoluteFilePath());
                continue;
            }
            QFile f(fi.absoluteFilePath());
            if (f.open(QIODevice::ReadOnly))
                out.insert(blobId(f.readAll()));
        }
    };
    walk(repo);
    for (const QString &l : git(repo, {"ls-files", "-s"}).out.split('\n', Qt::SkipEmptyParts))
        out.insert(l.section(' ', 1, 1));
    return out;
}

// Everything still recoverable: working tree, index, every ref (the undo
// refs too), reflogs and stash entries.
static QSet<QString> recoverable(const QString &repo) {
    QSet<QString> out = blobsNow(repo);
    for (const QString &l :
         git(repo, {"rev-list", "--objects", "--all", "--reflog"}).out.split('\n', Qt::SkipEmptyParts))
        out.insert(l.section(' ', 0, 0));
    return out;
}

static GitOutcome runAndWait(const std::function<void(GitEngine::Done)> &start) {
    auto done = std::make_shared<bool>(false);
    auto out = std::make_shared<GitOutcome>();
    start([done, out](const GitOutcome &o) {
        *out = o;
        *done = true;
    });
    if (!waitFor([done] { return *done; }, 180000)) {
        GitOutcome t;
        t.errorKind = "test_timeout";
        t.message = "TEST TIMEOUT (engine never answered)";
        return t;
    }
    return *out;
}

static QString describe(const GitOutcome &o) {
    return QString("ok=%1 kind=%2 msg=%3").arg(o.ok).arg(o.errorKind, o.message.left(400));
}

static bool openEngine(GitEngine &e) {
    bool done = false, ok = false;
    e.whenOpen([&](bool o, const QString &) {
        done = true;
        ok = o;
    });
    waitFor([&] { return done; });
    return ok;
}

static void settle(GitEngine &e) {
    bool done = false;
    e.status([&](const GitStatus &) { done = true; });
    waitFor([&] { return done; });
}

// ── The actions, shared by the in-process and the child runs ───────────

// Starts `action`; for "undo" a merge runs first and the gate is armed
// (by creating `arm`) only before the undo.
static void startAction(GitEngine &e, const QString &action, const QString &arm,
                        GitEngine::Done done) {
    const GitSource src = GitSource::Button;
    if (action == "commit") {
        e.commit("gated commit", false, src, done);
    } else if (action == "merge") {
        e.merge("other", false, src, done);
    } else if (action == "cherry_pick") {
        const QString oid = git(e.root(), {"rev-parse", "other"}).out;
        e.cherryPick(oid, src, done);
    } else if (action == "rewrite") {
        const QStringList oids =
            git(e.root(), {"rev-list", "--reverse", "--max-count=2", "HEAD"}).out.split('\n');
        QVector<GitRewriteStep> steps(2);
        steps[0].oid = oids.value(1); // swapped
        steps[1].oid = oids.value(0);
        e.rewrite(steps, true, src, done); // main is on the server
    } else if (action == "stash_push") {
        e.stashPush(QString(), false, src, done);
    } else if (action == "stash_pop") {
        e.stashPop(0, src, done);
    } else if (action == "push") {
        e.push("origin", "main", false, src, done);
    } else if (action == "undo") {
        e.merge("other", false, src, [&e, arm, done, src](const GitOutcome &m) {
            if (!m.ok) {
                done(m);
                return;
            }
            put(arm, "armed\n");
            e.undo(m.entryId, QString(), true, src, done);
        });
    } else {
        GitOutcome o;
        o.message = "unknown action " + action;
        done(o);
    }
}

static int childMain(const QString &repo, const QString &action, const QString &arm) {
    GitEngine e(repo);
    if (!openEngine(e))
        return 3;
    const GitOutcome o =
        runAndWait([&](GitEngine::Done d) { startAction(e, action, arm, d); });
    std::printf("child finished: %s\n", qPrintable(describe(o)));
    return 0;
}

// ── Process helpers (POSIX) ─────────────────────────────────────────────

static QStringList childrenOf(qint64 pid) {
    return run(QDir::currentPath(), "pgrep", {"-P", QString::number(pid)})
        .out.split('\n', Qt::SkipEmptyParts);
}

// Every process below pid (git runs git: stash runs reset, push runs
// receive-pack).
static QStringList descendants(qint64 pid) {
    QStringList out;
    for (const QString &c : childrenOf(pid))
        out << c << descendants(c.toLongLong());
    return out;
}

static bool alive(const QString &pid) {
    return run(QDir::currentPath(), "kill", {"-0", pid}).ok;
}

static void killHard(const QStringList &pids) {
    if (!pids.isEmpty())
        run(QDir::currentPath(), "kill", QStringList{"-9"} + pids);
}

// ── Scenarios ──────────────────────────────────────────────────────────

struct Scene {
    QString dir, repo, server, gate, arm, mark, release;
};

// main has a.dat (filtered through the gate) and f.txt; `other` changes
// a.dat; a stash with an a.dat change; a bare server with main pushed.
static Scene makeScene(const QString &base, const QString &name, const QString &action,
                       const QString &point) {
    Scene s;
    s.dir = base + "/" + name;
    QDir(s.dir).removeRecursively();
    QDir().mkpath(s.dir);
    s.repo = s.dir + "/repo";
    s.server = s.dir + "/server.git";
    s.gate = s.dir + "/gate.sh";
    s.arm = s.dir + "/armed";
    s.mark = s.dir + "/mark";
    s.release = s.dir + "/release";
    put(s.gate, QString("#!/bin/sh\n"
                        "if [ -e '%1' ]; then\n"
                        "  echo \"$$ $PPID\" > '%2.tmp' && mv '%2.tmp' '%2'\n"
                        "  while [ ! -e '%3' ]; do sleep 0.05; done\n"
                        "fi\n"
                        "if [ \"$1\" = filter ]; then exec cat; fi\n"
                        "exit 0\n")
                    .arg(s.arm, s.mark, s.release)
                    .toUtf8());
    QFile::setPermissions(s.gate, QFile::permissions(s.gate) | QFile::ExeOwner | QFile::ExeUser);
    git(s.dir, {"init", "-q", "--bare", s.server});
    git(s.dir, {"init", "-q", s.repo});
    const QString r = s.repo;
    git(r, {"config", "filter.gate.smudge", "'" + s.gate + "' filter"});
    git(r, {"config", "filter.gate.clean", "cat"});
    put(r + "/.gitattributes", "*.dat filter=gate\n");
    put(r + "/a.dat", "a base\n");
    put(r + "/f.txt", "f base\n");
    git(r, {"add", "-A"});
    git(r, {"commit", "-q", "-m", "base"});
    git(r, {"checkout", "-q", "-b", "other"});
    put(r + "/a.dat", "a from other\n");
    git(r, {"commit", "-q", "-am", "other changes a"});
    git(r, {"checkout", "-q", "main"});
    put(r + "/f.txt", "f on main\n");
    git(r, {"commit", "-q", "-am", "main changes f"});
    if (action != "undo") { // the undo is of a clean merge
        put(r + "/a.dat", "a on main\n");
        git(r, {"commit", "-q", "-am", "main changes a"});
    }
    git(r, {"remote", "add", "origin", s.server});
    git(r, {"push", "-q", "-u", "origin", "main"});
    // Work for the action.
    if (action == "commit") {
        put(r + "/f.txt", "f staged for the commit\n");
        git(r, {"add", "f.txt"});
        put(r + "/f.txt", "f staged for the commit\nand more on disk\n");
    } else if (action == "stash_push") {
        put(r + "/a.dat", "a changed, to be stashed\n");
        put(r + "/f.txt", "f changed, to be stashed\n");
    } else if (action == "stash_pop") {
        put(r + "/a.dat", "a in the stash\n");
        git(r, {"stash", "push", "-q"});
    } else if (action == "push") {
        put(r + "/f.txt", "f to push\n");
        git(r, {"commit", "-q", "-am", "to push"});
    } else {
        put(r + "/notes.txt", "untracked work\n");
    }
    // Where the gate sits.
    const QString hooks = r + "/.git/hooks/";
    auto hook = [&](const QString &dir, const QString &n) {
        put(dir + n, QString("#!/bin/sh\nexec '%1'\n").arg(s.gate).toUtf8());
        QFile::setPermissions(dir + n, QFile::permissions(dir + n) | QFile::ExeOwner |
                                           QFile::ExeUser);
    };
    if (point == "pre-commit" || point == "post-commit" || point == "pre-push")
        hook(hooks, point);
    else if (point == "pre-receive")
        hook(s.server + "/hooks/", point);
    return s;
}

// fsck's commit-graph and multi-pack-index checks run as child gits given
// the object folder by path; under a non-ASCII path in a linked worktree on
// macOS they die finding it. The tests never write either file.
static const QStringList kFsck{"-c", "core.commitGraph=false", "-c", "core.multiPackIndex=false",
                               "fsck"};

static void scenario(const QString &base, const QString &self, const QString &action,
                     const QString &point, const QString &mode, bool tornLog) {
    const QString name = QString("%1 at %2, %3").arg(action, point, mode);
    std::printf("== %s ==\n", qPrintable(name));
    const Scene s = makeScene(base, QString(name).replace(' ', '_').remove(','), action, point);
    const QSet<QString> before = blobsNow(s.repo);
    const QString gitDir = s.repo + "/.git";
    if (action != "undo")
        put(s.arm, "armed\n");

    GitOutcome inProcess;
    bool marked = false;
    if (mode == "git-killed") {
        GitEngine e(s.repo);
        openEngine(e);
        auto fin = std::make_shared<bool>(false);
        startAction(e, action, s.arm, [fin, &inProcess](const GitOutcome &o) {
            inProcess = o;
            *fin = true;
        });
        marked = waitFor([&] { return QFileInfo::exists(s.mark); });
        // The engine's own git: a child of this process. What it started
        // runs on until the gate opens.
        const QStringList tree = descendants(QCoreApplication::applicationPid());
        killHard(childrenOf(QCoreApplication::applicationPid()));
        put(s.release, "go\n");
        waitFor([fin] { return *fin; }, 120000);
        waitFor([&] {
            for (const QString &p : tree)
                if (alive(p))
                    return false;
            return true;
        });
        check(name + ": the engine reports the failure in words",
              *fin && !inProcess.ok && !inProcess.message.trimmed().isEmpty(),
              describe(inProcess));
        settle(e);
    } else {
        QProcess child;
        child.setProcessChannelMode(QProcess::ForwardedErrorChannel);
        child.start(self, {"--child", s.repo, action, s.arm});
        child.waitForStarted(10000);
        marked = waitFor([&] { return QFileInfo::exists(s.mark); });
        const QStringList gits = descendants(child.processId());
        child.kill();
        child.waitForFinished(10000);
        if (mode == "both-killed")
            killHard(gits);
        put(s.release, "go\n");
        waitFor([&] {
            for (const QString &p : gits)
                if (alive(p))
                    return false;
            return true;
        });
    }
    check(name + ": git reached the gate (test premise)", marked);

    if (tornLog) {
        QFile log(gitDir + "/notepatra/activity.jsonl");
        if (log.open(QIODevice::Append))
            log.write("{\"id\":\"torn"); // a write cut short, no newline
    }
    // ── Restart ──
    const Sh fsck = git(s.repo, kFsck + QStringList{"--full", "--no-progress", "--no-dangling"});
    check(name + ": git fsck --full is clean",
          fsck.ok && !fsck.err.contains("error") && !fsck.err.contains("missing"),
          fsck.out + "\n" + fsck.err);
    const bool lockLeft = QFileInfo::exists(gitDir + "/index.lock");
    GitEngine e(s.repo);
    check(name + ": the engine opens again", openEngine(e), e.openError());
    // A copy: the log grows (and moves) with every action below.
    std::unique_ptr<GitActivityEntry> interrupted;
    for (const GitActivityEntry &en : e.activity().entries())
        if (en.action == "interrupted")
            interrupted.reset(new GitActivityEntry(en));
    if (mode == "git-killed")
        check(name + ": no interrupted entry (the app saw the failure itself)", !interrupted);
    else
        check(name + ": the activity log says what was interrupted",
              interrupted && interrupted->title.contains("Interrupted") &&
                  !interrupted->explanation.isEmpty(),
              interrupted ? interrupted->title + " / " + interrupted->explanation : "no entry");
    const QStringList running =
        QDir(gitDir + "/notepatra/running").entryList(QDir::Files | QDir::Hidden);
    check(name + ": nothing is left marked as running", running.isEmpty(), running.join(", "));
    if (lockLeft) {
        put(s.repo + "/f.txt", "an edit after the restart\n");
        const GitOutcome st = runAndWait([&](GitEngine::Done d) { e.stage({"f.txt"}, GitSource::Button, d); });
        check(name + ": a left-over index.lock is reported in words, not deleted",
              !st.ok && st.errorKind == GitErrorKind::InProgress &&
                  st.message.contains("index.lock") && QFileInfo::exists(gitDir + "/index.lock"),
              describe(st));
        if (interrupted)
            check(name + ": the interrupted entry mentions the lock file",
                  interrupted->explanation.contains("index.lock"), interrupted->explanation);
        QFile::remove(gitDir + "/index.lock"); // what the user is told to do
    }
    // ── Go on: abort what is in progress, or undo what was interrupted ──
    QString recovered;
    bool state = false;
    e.status([&](const GitStatus &st) {
        recovered = st.state;
        state = true;
    });
    waitFor([&] { return state; });
    if (!recovered.isEmpty()) {
        const GitOutcome ab = runAndWait([&](GitEngine::Done d) { e.abortOperation(GitSource::Button, d); });
        check(name + ": the " + recovered + " left in progress can be aborted", ab.ok, describe(ab));
    } else if (interrupted && interrupted->canUndo()) {
        const QString id = interrupted->id;
        const GitOutcome u = runAndWait([&](GitEngine::Done d) { e.undo(id, QString(), true, GitSource::Button, d); });
        check(name + ": the interrupted action can be undone, or refuses in words",
              u.ok || (!u.message.trimmed().isEmpty() && u.errorKind == GitErrorKind::Refused),
              describe(u));
    }
    settle(e);
    const Sh fsck2 = git(s.repo, kFsck + QStringList{"--full", "--no-progress", "--no-dangling"});
    check(name + ": still clean after going on", fsck2.ok && git(s.repo, {"status"}).ok,
          fsck2.err);
    QStringList lost;
    const QSet<QString> now = recoverable(s.repo);
    for (const QString &b : before)
        if (!now.contains(b))
            lost << b.left(10);
    check(name + ": no content from before the action is lost", lost.isEmpty(), lost.join(", "));
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    const QStringList args = app.arguments();
    if (args.size() >= 5 && args.at(1) == "--child")
        return childMain(args.at(2), args.at(3), args.at(4));
#ifdef Q_OS_WIN
    std::printf("SKIP test_git_engine_crash: needs POSIX sh hooks, pgrep and kill\n");
    return 0;
#else
    for (const char *tool : {"sh", "pgrep", "kill", "git"})
        if (QStandardPaths::findExecutable(QLatin1String(tool)).isEmpty()) {
            std::printf("SKIP test_git_engine_crash: %s is not installed\n", tool);
            return 0;
        }
    QTemporaryDir tmp;
    if (!tmp.isValid())
        return 2;
    const QString base = tmp.path() + "/crash base";
    QDir().mkpath(base + "/home");
    const QString cfg = base + "/gitconfig";
    put(cfg, "[user]\n\tname = Crash Test\n\temail = crash@example.invalid\n"
             "[init]\n\tdefaultBranch = main\n[advice]\n\tdetachedHead = false\n"
             "[core]\n\tautocrlf = false\n[gc]\n\tauto = 0\n");
    qputenv("HOME", (base + "/home").toUtf8());
    qputenv("XDG_CONFIG_HOME", (base + "/home/.config").toUtf8());
    qputenv("GIT_CONFIG_GLOBAL", cfg.toUtf8());
    qputenv("GIT_CONFIG_NOSYSTEM", "1");
    qputenv("GIT_TERMINAL_PROMPT", "0");
    for (const char *v : {"GIT_DIR", "GIT_WORK_TREE", "GIT_INDEX_FILE", "GIT_EDITOR"})
        qunsetenv(v);
    const QString self = QCoreApplication::applicationFilePath();
    struct Point {
        const char *action, *point;
    };
    const QList<Point> points{{"commit", "pre-commit"},  {"commit", "post-commit"},
                              {"merge", "smudge"},       {"cherry_pick", "smudge"},
                              {"rewrite", "smudge"},     {"stash_push", "smudge"},
                              {"stash_pop", "smudge"},   {"push", "pre-push"},
                              {"push", "pre-receive"},   {"undo", "smudge"}};
    const QString only = qEnvironmentVariable("NOTEPATRA_CRASH_ONLY");
    int n = 0;
    for (const Point &p : points)
        for (const char *mode : {"git-killed", "app-killed", "both-killed"}) {
            const QString key = QString("%1/%2/%3").arg(p.action, p.point, mode);
            if (!only.isEmpty() && !key.contains(only))
                continue;
            scenario(base, self, p.action, p.point, mode, (n++ % 4) == 1);
        }
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
#endif
}
