// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_git_engine_concurrency: the Git tool engine next to a git the user
// runs in a terminal at the same time.
//
//   1  held lock     a terminal git holds index.lock (or the branch's ref
//                    lock) for the whole action: every action that needs it
//                    refuses in plain words naming the lock, changes
//                    nothing, never deletes the lock, and works once the
//                    terminal git is done.
//   2  lock between  (POSIX) the terminal git grabs index.lock between two
//                    of the engine's own git commands, at every point in
//                    turn: no content is lost, the repository stays sound, a
//                    failed action changed nothing or can be undone, and the
//                    lock is never deleted.
//   3  operation     a merge, rebase, cherry-pick, revert, am or bisect
//                    started in the terminal is stopped: actions that would
//                    move HEAD or a branch under it refuse in words; what
//                    goes ahead leaves the operation intact (it can still be
//                    aborted back to where it started).
//   4  clean-up      git reflog expire + git gc --prune=now between an
//                    action and its Undo: the undo refs keep what Undo needs,
//                    Undo works, nothing seen is lost even without reflogs.
//   5  refresh       engine queries never take the index lock (a terminal
//                    git working at the same moment is never pushed out),
//                    and (POSIX) a terminal commit and rebase held half-way
//                    finish fine while the engine refreshes.
//
// NOTEPATRA_CC_ONLY=1,3   run only these parts
// NOTEPATRA_CC_ACTIONS=x  run only actions whose name contains x
// NOTEPATRA_CC_EVERY=n    part 2: try every n-th point (default 1 = all)

#include "src/git_engine.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDateTime>
#include <QDir>
#include <QDirIterator>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QProcess>
#include <QProcessEnvironment>
#include <QSet>
#include <QStandardPaths>
#include <QTemporaryDir>

#include <algorithm>
#include <cstdio>
#include <functional>
#include <memory>

static int g_pass = 0, g_fail = 0;
static QString g_git = QStringLiteral("git"); // the real git, never the wrapper

static void check(const QString &what, bool ok, const QString &detail = QString()) {
    if (ok) {
        ++g_pass;
        if (qEnvironmentVariableIsSet("NOTEPATRA_CC_VERBOSE"))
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

static Sh run(const QString &dir, const QString &prog, const QStringList &args,
              const QStringList &env = {}) {
    QProcess p;
    p.setWorkingDirectory(dir);
    if (!env.isEmpty()) {
        QProcessEnvironment pe = QProcessEnvironment::systemEnvironment();
        for (const QString &kv : env)
            pe.insert(kv.section('=', 0, 0), kv.section('=', 1));
        p.setProcessEnvironment(pe);
    }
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

static Sh git(const QString &dir, const QStringList &args, const QStringList &env = {}) {
    return run(dir, g_git, QStringList{"-c", "core.quotePath=false"} + args, env);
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

static QString blobId(const QByteArray &bytes) {
    QCryptographicHash h(QCryptographicHash::Sha1);
    h.addData("blob " + QByteArray::number(bytes.size()));
    h.addData(QByteArray(1, '\0'));
    h.addData(bytes);
    return QString::fromLatin1(h.result().toHex());
}

static QStringList worktreeFiles(const QString &repo) {
    QStringList out;
    std::function<void(const QString &)> walk = [&](const QString &d) {
        for (const QFileInfo &fi :
             QDir(d).entryInfoList(QDir::AllEntries | QDir::Hidden | QDir::NoDotAndDotDot)) {
            if (fi.fileName() == ".git")
                continue;
            if (fi.isDir() && !fi.isSymLink())
                walk(fi.absoluteFilePath());
            else
                out << fi.absoluteFilePath();
        }
    };
    walk(repo);
    std::sort(out.begin(), out.end());
    return out;
}

// Blobs in the working tree (raw bytes) and the index (every stage).
static QSet<QString> blobsNow(const QString &repo) {
    QSet<QString> out;
    for (const QString &p : worktreeFiles(repo))
        out.insert(blobId(slurp(p)));
    for (const QString &l : git(repo, {"ls-files", "-s"}).out.split('\n', Qt::SkipEmptyParts))
        out.insert(l.section(' ', 1, 1));
    out.remove(blobId(QByteArray()));
    return out;
}

// What is still there: files, index, every ref (the undo refs too) and,
// unless strict, the reflogs.
static QSet<QString> recoverable(const QString &repo, bool strict) {
    QSet<QString> out = blobsNow(repo);
    QStringList args{"rev-list", "--objects", "--all"};
    if (!strict)
        args << "--reflog";
    for (const QString &l : git(repo, args).out.split('\n', Qt::SkipEmptyParts))
        out.insert(l.section(' ', 0, 0));
    for (const QString &l :
         git(repo, {"stash", "list", "--format=%H"}).out.split('\n', Qt::SkipEmptyParts))
        for (const QString &o : git(repo, {"rev-list", "--objects", "-1", l + "^2", l + "^1", l})
                                    .out.split('\n', Qt::SkipEmptyParts))
            out.insert(o.section(' ', 0, 0));
    return out;
}

static QStringList lostSince(const QSet<QString> &before, const QString &repo, bool strict) {
    const QSet<QString> now = recoverable(repo, strict);
    QStringList lost;
    for (const QString &b : before)
        if (!now.contains(b))
            lost << b.left(10);
    return lost;
}

// fsck's commit-graph and multi-pack-index checks run as child gits given
// the object folder by path; under a non-ASCII path in a linked worktree on
// macOS they die finding it. The tests never write either file.
static const QStringList kFsck{"-c", "core.commitGraph=false", "-c", "core.multiPackIndex=false",
                               "fsck"};

static QString fsckProblem(const QString &repo) {
    const Sh f = git(repo, kFsck + QStringList{"--no-progress", "--no-dangling"});
    if (f.ok && !f.err.contains("error") && !f.err.contains("missing") && !f.err.contains("broken"))
        return QString();
    return f.out + "\n" + f.err;
}

// What the user would call "my repository": refs (not Notepatra's own undo
// refs), HEAD, the index, the files, the stash list, the local config and
// any operation in progress.
struct State {
    QStringList lines;
};

static QString opInProgress(const QString &repo) {
    const QString g = repo + "/.git/";
    QStringList ops;
    for (const char *f : {"MERGE_HEAD", "CHERRY_PICK_HEAD", "REVERT_HEAD", "BISECT_LOG",
                          "rebase-merge", "rebase-apply", "sequencer"})
        if (QFileInfo::exists(g + QLatin1String(f)))
            ops << QLatin1String(f);
    return ops.join(',');
}

static State capture(const QString &repo) {
    State s;
    for (const QString &l : git(repo, {"for-each-ref", "--format=%(refname) %(objectname)"})
                                .out.split('\n', Qt::SkipEmptyParts))
        if (!l.startsWith("refs/notepatra/"))
            s.lines << "ref " + l;
    s.lines << "HEAD " + git(repo, {"symbolic-ref", "-q", "HEAD"}).out + " " +
                   git(repo, {"rev-parse", "-q", "--verify", "HEAD"}).out;
    for (const QString &l : git(repo, {"ls-files", "-s"}).out.split('\n', Qt::SkipEmptyParts))
        s.lines << "index " + l;
    for (const QString &p : worktreeFiles(repo))
        s.lines << "file " + QDir(repo).relativeFilePath(p) + " " + blobId(slurp(p)).left(12);
    for (const QString &l :
         git(repo, {"stash", "list", "--format=%H"}).out.split('\n', Qt::SkipEmptyParts))
        s.lines << "stash " + l;
    for (const QString &l :
         git(repo, {"config", "--local", "-l"}).out.split('\n', Qt::SkipEmptyParts))
        s.lines << "config " + l;
    s.lines << "op " + opInProgress(repo);
    return s;
}

static QStringList diffState(const State &a, const State &b, const QStringList &ignore = {}) {
    const QSet<QString> sa(a.lines.begin(), a.lines.end()), sb(b.lines.begin(), b.lines.end());
    QStringList out;
    auto ignored = [&](const QString &l) {
        for (const QString &p : ignore)
            if (l.startsWith(p))
                return true;
        return false;
    };
    for (const QString &l : a.lines)
        if (!sb.contains(l) && !ignored(l))
            out << "- " + l;
    for (const QString &l : b.lines)
        if (!sa.contains(l) && !ignored(l))
            out << "+ " + l;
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

static GitOutcome undoEntry(GitEngine &e, const QString &id) {
    QString option;
    if (const GitActivityEntry *en = e.activity().find(id))
        if (!en->undoOptions.isEmpty())
            option = en->undoOptions.first().id;
    return runAndWait([&](GitEngine::Done d) { e.undo(id, option, true, GitSource::Button, d); });
}

static bool canUndo(GitEngine &e, const GitOutcome &o) {
    const GitActivityEntry *en = e.activity().find(o.entryId);
    return en && en->canUndo();
}

// ── The repository ─────────────────────────────────────────────────────
//
// main: c1 (a b d/e, tag v1) - c2 (a; on the server) - c3 (b; local only)
// feature: c1 - cf (adds f, changes a: conflicts with c2)
// side: c3 - cs (adds s)
// server: main = c2 + cr (pushed from elsewhere, not fetched yet), topic = cf
// a stash (b), an untracked file; "dirty": a staged new file and an
// unstaged edit too.

struct Scene {
    QString dir, repo, server, c1, c2, c3, cf, cs;
};

static QString head(const QString &repo, const QString &rev = "HEAD") {
    return git(repo, {"rev-parse", rev}).out;
}

static Scene buildScene(const QString &dir, bool dirty) {
    Scene s;
    s.dir = dir;
    QDir(s.dir).removeRecursively();
    QDir().mkpath(s.dir);
    s.repo = s.dir + "/repo";
    s.server = s.dir + "/server.git";
    const QString r = s.repo;
    git(s.dir, {"init", "-q", "--bare", s.server});
    git(s.dir, {"init", "-q", r});
    put(r + "/a.txt", "a1\n");
    put(r + "/b.txt", "b1\n");
    put(r + "/d/e.txt", "e1\n");
    git(r, {"add", "-A"});
    git(r, {"commit", "-q", "-m", "c1"});
    s.c1 = head(r);
    git(r, {"tag", "v1"});
    git(r, {"checkout", "-q", "-b", "feature"});
    put(r + "/f.txt", "f\n");
    put(r + "/a.txt", "a from feature\n");
    git(r, {"add", "-A"});
    git(r, {"commit", "-q", "-m", "feature work"});
    s.cf = head(r);
    git(r, {"checkout", "-q", "main"});
    put(r + "/a.txt", "a2\n");
    git(r, {"commit", "-q", "-am", "c2"});
    s.c2 = head(r);
    git(r, {"remote", "add", "origin", s.server});
    git(r, {"push", "-q", "-u", "origin", "main"});
    git(r, {"push", "-q", "origin", "feature:topic"});
    const QString other = s.dir + "/elsewhere";
    git(s.dir, {"clone", "-q", s.server, other});
    put(other + "/r.txt", "r\n");
    git(other, {"add", "-A"});
    git(other, {"commit", "-q", "-m", "from elsewhere"});
    git(other, {"push", "-q", "origin", "main"});
    put(r + "/b.txt", "b3\n");
    git(r, {"commit", "-q", "-am", "c3"});
    s.c3 = head(r);
    git(r, {"checkout", "-q", "-b", "side"});
    put(r + "/s.txt", "s\n");
    git(r, {"add", "-A"});
    git(r, {"commit", "-q", "-m", "side work"});
    s.cs = head(r);
    git(r, {"checkout", "-q", "main"});
    put(r + "/b.txt", "b stashed\n");
    git(r, {"stash", "push", "-q", "-m", "saved"});
    put(r + "/u.txt", "untracked\n");
    if (dirty) {
        put(r + "/n.txt", "n staged\n");
        git(r, {"add", "n.txt"});
        put(r + "/d/e.txt", "e work\n");
    }
    return s;
}

// Every file (with its permissions) and folder under from, copied to to.
static bool copyTree(const QString &from, const QString &to) {
    bool ok = QDir().mkpath(to);
    QDirIterator it(from, QDir::AllEntries | QDir::Hidden | QDir::System | QDir::NoDotAndDotDot,
                    QDirIterator::Subdirectories);
    while (it.hasNext()) {
        const QString p = it.next();
        const QString q = to + p.mid(from.size());
        if (it.fileInfo().isDir()) {
            ok = QDir().mkpath(q) && ok;
            continue;
        }
        if (QFileInfo::exists(q)) { // a read-only object a removal left behind
            QFile::setPermissions(q, QFile::permissions(q) | QFile::WriteOwner);
            QFile::remove(q);
        }
        ok = QDir().mkpath(QFileInfo(q).absolutePath()) && QFile::copy(p, q) && ok;
    }
    return ok;
}

// Each scene is built once with git and then copied: the ~40 git runs of a
// build were most of a case's time where a process starts slowly (macOS,
// Git for Windows). With the fixed dates a copy has the commits, refs,
// staging and stash a build in its folder makes (the index's file times
// differ, as after makeStatDirty); only the server's path in the config
// differs, and is set. "elsewhere" (it pushed the server's newer commit)
// isn't needed after the build.
static Scene makeScene(const QString &base, const QString &name, bool dirty) {
    static QHash<QString, Scene> built;
    const QString from = base + (dirty ? "/scene dirty" : "/scene clean");
    if (!built.contains(from)) {
        built.insert(from, buildScene(from, dirty));
        QDir(from + "/elsewhere").removeRecursively();
    }
    Scene s = built.value(from);
    s.dir = base + "/" + name;
    s.repo = s.dir + "/repo";
    s.server = s.dir + "/server.git";
    QDir(s.dir).removeRecursively();
    check("[" + name + "] the scene is copied (test premise)", copyTree(from, s.dir));
    git(s.repo, {"remote", "set-url", "origin", s.server});
    return s;
}

// ── The actions ────────────────────────────────────────────────────────

using Start = std::function<void(GitEngine &, const Scene &, const QString &, GitEngine::Done)>;
using Prep = std::function<QString(GitEngine &, const Scene &)>;

struct Act {
    QString name;
    bool dirty = false;  // needs the dirty scene (else the clean one)
    bool moves = false;  // moves HEAD or a branch: must refuse during an operation
    bool opOnly = false; // only meaningful while an operation is stopped
    Prep prep;           // run first (no lock), e.g. the action an undo undoes
    Start start;
};

static const GitSource kSrc = GitSource::Button;

static QList<Act> actions() {
    QList<Act> a;
    auto add = [&](const QString &name, bool dirty, bool moves, Start st) {
        Act x;
        x.name = name;
        x.dirty = dirty;
        x.moves = moves;
        x.start = std::move(st);
        a << x;
    };
    add("stage", true, false, [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
        e.stage({"d/e.txt", "u.txt"}, kSrc, d);
    });
    add("stage_all", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.stageAll(kSrc, d);
        });
    add("unstage", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.unstage({"n.txt"}, kSrc, d);
        });
    add("unstage_all", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.unstageAll(kSrc, d);
        });
    add("discard", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.discard({"d/e.txt", "u.txt"}, kSrc, d);
        });
    add("discard_all", true, true,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.discardAll(true, kSrc, d);
        });
    add("reset_soft", true, true,
        [](GitEngine &e, const Scene &s, const QString &, GitEngine::Done d) {
            e.resetTo(s.c2, "soft", kSrc, d);
        });
    add("reset_mixed", true, true,
        [](GitEngine &e, const Scene &s, const QString &, GitEngine::Done d) {
            e.resetTo(s.c2, "mixed", kSrc, d);
        });
    add("reset_hard", true, true,
        [](GitEngine &e, const Scene &s, const QString &, GitEngine::Done d) {
            e.resetTo(s.c2, "hard", kSrc, d);
        });
    add("commit", true, false, [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
        e.commit("work", false, kSrc, d);
    });
    add("commit_amend", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.commit("c3 amended", true, kSrc, d);
        });
    add("restore_version", true, true,
        [](GitEngine &e, const Scene &s, const QString &, GitEngine::Done d) {
            e.restoreVersion(s.c1, QString(), kSrc, d);
        });
    add("checkout", true, true,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.checkout("side", false, kSrc, d);
        });
    add("checkout_force", true, true,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.checkout("feature", true, kSrc, d);
        });
    add("branch_create", true, true,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.createBranch("made", "HEAD", true, kSrc, d);
        });
    add("branch_create_only", true, false,
        [](GitEngine &e, const Scene &s, const QString &, GitEngine::Done d) {
            e.createBranch("made", s.c1, false, kSrc, d);
        });
    add("branch_rename", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.renameBranch("side", "side2", kSrc, d);
        });
    add("branch_delete", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.deleteBranch("side", true, kSrc, d);
        });
    add("track", true, false, [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
        e.trackRemoteBranch("origin/topic", "topic", false, kSrc, d);
    });
    add("track_switch", false, true,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.trackRemoteBranch("origin/topic", "topic", true, kSrc, d);
        });
    add("set_upstream", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.setUpstream("side", "origin/main", kSrc, d);
        });
    add("stash_push", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.stashPush("pushed", false, kSrc, d);
        });
    add("stash_push_untracked", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.stashPush("pushed", true, kSrc, d);
        });
    add("stash_pop", false, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.stashPop(0, kSrc, d);
        });
    add("stash_apply", false, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.stashApply(0, kSrc, d);
        });
    add("stash_drop", false, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.stashDrop(0, kSrc, d);
        });
    add("merge", false, true, [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
        e.merge("side", true, kSrc, d);
    });
    add("merge_conflict", false, true,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.merge("feature", false, kSrc, d);
        });
    add("revert", false, true,
        [](GitEngine &e, const Scene &s, const QString &, GitEngine::Done d) {
            e.revert(s.c3, kSrc, d);
        });
    add("cherry_pick", false, true,
        [](GitEngine &e, const Scene &s, const QString &, GitEngine::Done d) {
            e.cherryPick(s.cs, kSrc, d);
        });
    add("tag_create", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.tagCreate("t1", "HEAD", "a tag", kSrc, d);
        });
    add("tag_delete", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.tagDelete("v1", kSrc, d);
        });
    add("tag_push", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.tagPush("origin", "v1", kSrc, d);
        });
    add("remote_add", true, false,
        [](GitEngine &e, const Scene &s, const QString &, GitEngine::Done d) {
            e.remoteAdd("mirror", s.server, kSrc, d);
        });
    add("remote_rename", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.remoteRename("origin", "upstream", kSrc, d);
        });
    add("remote_set_url", true, false,
        [](GitEngine &e, const Scene &s, const QString &, GitEngine::Done d) {
            e.remoteSetUrl("origin", s.server + "/", kSrc, d);
        });
    add("remote_remove", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.remoteRemove("origin", kSrc, d);
        });
    add("fetch", true, false, [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
        e.fetchAll(kSrc, d);
    });
    add("pull", false, true, [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
        e.pull(QString(), QString(), kSrc, d);
    });
    add("pull_ff", false, true,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.pullFastForwardOnly(QString(), QString(), kSrc, d);
        });
    add("push", true, false, [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
        e.push("origin", "side", true, kSrc, d);
    });
    add("delete_remote_branch", true, false,
        [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
            e.deleteRemoteBranch("origin", "topic", kSrc, d);
        });
    add("rewrite", false, true,
        [](GitEngine &e, const Scene &s, const QString &, GitEngine::Done d) {
            QVector<GitRewriteStep> steps(1);
            steps[0].op = GitRewriteStep::Reword;
            steps[0].oid = s.c3;
            steps[0].message = "c3 reworded";
            e.rewrite(steps, false, kSrc, d);
        });

    // While an operation is stopped.
    auto addOp = [&](const QString &name, Start st) {
        Act x;
        x.name = name;
        x.opOnly = true;
        x.start = std::move(st);
        a << x;
    };
    addOp("resolve_ours", [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
        e.resolveConflict("a.txt", "ours", kSrc, d);
    });
    addOp("mark_resolved", [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
        e.markResolved({"a.txt"}, kSrc, d);
    });
    addOp("continue", [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
        e.continueOperation(kSrc, d);
    });
    addOp("abort", [](GitEngine &e, const Scene &, const QString &, GitEngine::Done d) {
        e.abortOperation(kSrc, d);
    });

    // Undo of an earlier action: the action runs first, without a lock.
    // moves: the Undo moves HEAD or a branch, or rewrites the index wholesale.
    struct U {
        const char *name, *of;
        bool moves;
    };
    for (const U &u :
         {U{"undo_commit", "commit", true}, U{"undo_stage", "stage", false},
          U{"undo_discard", "discard", false}, U{"undo_reset_hard", "reset_hard", true},
          U{"undo_stash_push", "stash_push", false}, U{"undo_stash_pop", "stash_pop", true},
          U{"undo_checkout", "checkout", true}, U{"undo_merge", "merge", true},
          U{"undo_rewrite", "rewrite", true}, U{"undo_branch_delete", "branch_delete", false},
          U{"undo_restore_version", "restore_version", true}, U{"undo_pull", "pull", true},
          U{"undo_cherry_pick", "cherry_pick", true}, U{"undo_tag_delete", "tag_delete", false}}) {
        const Act *base = nullptr;
        for (const Act &b : a)
            if (b.name == QLatin1String(u.of))
                base = &b;
        Act x;
        x.name = QLatin1String(u.name);
        x.dirty = base->dirty;
        x.moves = u.moves;
        const Start bs = base->start;
        x.prep = [bs](GitEngine &e, const Scene &s) {
            const GitOutcome o = runAndWait([&](GitEngine::Done d) { bs(e, s, QString(), d); });
            return o.ok ? o.entryId : QString();
        };
        x.start = [](GitEngine &e, const Scene &, const QString &id, GitEngine::Done d) {
            if (id.isEmpty()) {
                GitOutcome o;
                o.message = "the action to undo failed";
                d(o);
                return;
            }
            QString option;
            if (const GitActivityEntry *en = e.activity().find(id))
                if (!en->undoOptions.isEmpty())
                    option = en->undoOptions.first().id;
            e.undo(id, option, true, kSrc, d);
        };
        a << x;
    }
    return a;
}

static bool wanted(const Act &a) {
    const QString f = qEnvironmentVariable("NOTEPATRA_CC_ACTIONS");
    if (f.isEmpty())
        return true;
    for (const QString &p : f.split(',', Qt::SkipEmptyParts))
        if (a.name.contains(p))
            return true;
    return false;
}

static QString caseDir(const QString &part, const QString &name) {
    return QString("%1-%2").arg(part, name);
}

// Ref changes a pull or fetch brings by design (what the server has).
static QStringList fetchExtras(const Act &a) {
    if (a.name.contains("pull") || a.name == "fetch")
        return {"ref refs/remotes/", "ref refs/tags/"};
    return {};
}

// ── Part 1: the lock is held for the whole action ─────────────────────

static void partHeldLock(const QString &base) {
    std::printf("== 1 held lock ==\n");
    for (const Act &a : actions()) {
        if (a.opOnly || !wanted(a))
            continue;
        // Control: the same action with no lock.
        bool ctrlOk = false;
        {
            const Scene s = makeScene(base, caseDir("1c", a.name), a.dirty);
            GitEngine e(s.repo);
            openEngine(e);
            const QString arg = a.prep ? a.prep(e, s) : QString();
            const GitOutcome o = runAndWait([&](GitEngine::Done d) { a.start(e, s, arg, d); });
            ctrlOk = o.ok;
        }
        for (const QString &lock :
             {QStringLiteral("index.lock"), QStringLiteral("refs/heads/main.lock")}) {
            const QString tag = QString("[1 %1, %2 held]").arg(a.name, lock);
            const Scene s = makeScene(base, caseDir("1", a.name), a.dirty);
            GitEngine e(s.repo);
            openEngine(e);
            const QString arg = a.prep ? a.prep(e, s) : QString();
            settle(e);
            const State st0 = capture(s.repo);
            const QSet<QString> b0 = blobsNow(s.repo);
            const QString lockPath = s.repo + "/.git/" + lock;
            const QByteArray lockBytes = "held by a terminal git\n";
            put(lockPath, lockBytes);
            const GitOutcome o = runAndWait([&](GitEngine::Done d) { a.start(e, s, arg, d); });
            check(tag + " engine answered", o.errorKind != "test_timeout");
            check(tag + " the lock is left alone",
                  QFileInfo::exists(lockPath) && slurp(lockPath) == lockBytes);
            const State st1 = capture(s.repo);
            const QStringList lost = lostSince(b0, s.repo, false);
            check(tag + " no content lost", lost.isEmpty(),
                  describe(o) + " lost " + lost.join(","));
            if (!o.ok) {
                const QStringList d = diffState(st0, st1, fetchExtras(a));
                check(tag + " refused and changed nothing", d.isEmpty(),
                      describe(o) + "\n" + d.mid(0, 12).join("\n         "));
                if (ctrlOk)
                    check(tag + " says another git holds the lock, and names it",
                          o.errorKind == GitErrorKind::InProgress &&
                              o.message.contains(QFileInfo(lock).fileName()),
                          describe(o));
                check(tag + " a message in words", !o.message.trimmed().isEmpty(), describe(o));
            }
            QFile::remove(lockPath); // the terminal git is done
            if (!o.ok && ctrlOk) {
                const GitOutcome again =
                    runAndWait([&](GitEngine::Done d) { a.start(e, s, arg, d); });
                check(tag + " works once the terminal git is done", again.ok, describe(again));
            }
            const QString f = fsckProblem(s.repo);
            check(tag + " repository sound", f.isEmpty(), f);
        }
    }
}

// ── Part 2: the lock appears between two of the engine's commands ──────

#ifndef Q_OS_WIN
struct Wrapper {
    QString dir, count, at, lock;
};

static Wrapper g_wrap;

static void armWrapper(int at, const QString &lockPath) {
    put(g_wrap.count, "0\n");
    put(g_wrap.at, QByteArray::number(at) + "\n");
    put(g_wrap.lock, lockPath.toUtf8() + "\n");
}

static int wrapperCalls() {
    return slurp(g_wrap.count).trimmed().toInt();
}

static void partLockBetween(const QString &base) {
    std::printf("== 2 lock between the engine's commands ==\n");
    const int every = qMax(1, qEnvironmentVariableIntValue("NOTEPATRA_CC_EVERY"));
    for (const Act &a : actions()) {
        if (a.opOnly || !wanted(a))
            continue;
        // How many git commands the action runs.
        int calls = 0;
        bool ctrlOk = false;
        State ctrlEnd; // where an undisturbed run ends (dates are fixed: same oids)
        {
            // The same folder as the runs below, so even the paths match.
            const Scene s = makeScene(base, caseDir("2", a.name), a.dirty);
            GitEngine e(s.repo);
            openEngine(e);
            const QString arg = a.prep ? a.prep(e, s) : QString();
            settle(e);
            armWrapper(0, QString());
            const GitOutcome o = runAndWait([&](GitEngine::Done d) { a.start(e, s, arg, d); });
            calls = wrapperCalls();
            ctrlOk = o.ok;
            ctrlEnd = capture(s.repo);
        }
        std::printf("  %s: %d git commands (%s)\n", qPrintable(a.name), calls,
                    ctrlOk ? "ok" : "fails without a lock too");
        int tried = 0;
        for (int k = 1; k <= calls; k += every) {
            ++tried;
            const QString tag =
                QString("[2 %1, lock before command %2/%3]").arg(a.name).arg(k).arg(calls);
            const Scene s = makeScene(base, caseDir("2", a.name), a.dirty);
            GitEngine e(s.repo);
            openEngine(e);
            const QString arg = a.prep ? a.prep(e, s) : QString();
            settle(e);
            const State st0 = capture(s.repo);
            const QSet<QString> b0 = blobsNow(s.repo);
            const QString lockPath = s.repo + "/.git/index.lock";
            armWrapper(k, lockPath);
            const GitOutcome o = runAndWait([&](GitEngine::Done d) { a.start(e, s, arg, d); });
            const int ran = wrapperCalls();
            armWrapper(0, QString());
            check(tag + " engine answered", o.errorKind != "test_timeout");
            if (ran >= k)
                check(tag + " the terminal git's lock is left alone", QFileInfo::exists(lockPath),
                      describe(o));
            const State st1 = capture(s.repo);
            QFile::remove(lockPath); // the terminal git is done
            const QStringList lost = lostSince(b0, s.repo, false);
            check(tag + " no content lost", lost.isEmpty(),
                  describe(o) + " lost " + lost.join(","));
            QString f = fsckProblem(s.repo);
            check(tag + " repository sound", f.isEmpty(), f);
            const bool opNew =
                !opInProgress(s.repo).isEmpty() && opInProgress(s.repo) != st0.lines.last().mid(3);
            const GitActivityEntry *en = e.activity().find(o.entryId);
            if (opNew)
                check(tag + " an operation left in progress is reported",
                      en && !en->leftState.isEmpty(), describe(o) + " op " + opInProgress(s.repo));
            if (!o.ok) {
                check(tag + " a message in words", !o.message.trimmed().isEmpty(), describe(o));
                if (o.message.contains("index.lock"))
                    check(tag + " the lock is named as the reason",
                          o.errorKind == GitErrorKind::InProgress, describe(o));
                if (!canUndo(e, o) && !a.prep) {
                    const QStringList d = diffState(st0, st1, fetchExtras(a));
                    check(tag + " failed and changed nothing (it has no Undo)", d.isEmpty(),
                          describe(o) + "\n         " + d.mid(0, 14).join("\n         "));
                }
                // What the message promises: once the other git is done, the
                // same action again (an Undo again) ends where an undisturbed
                // run ends.
                if (!canUndo(e, o) && ctrlOk && o.errorKind == GitErrorKind::InProgress) {
                    const GitOutcome again =
                        runAndWait([&](GitEngine::Done d) { a.start(e, s, arg, d); });
                    const QStringList d = diffState(ctrlEnd, capture(s.repo));
                    check(tag + " once the lock is gone, doing it again ends as if undisturbed",
                          again.ok && d.isEmpty(),
                          describe(o) + "\n         again: " + describe(again) + "\n         " +
                              d.mid(0, 14).join("\n         "));
                }
            }
            if (canUndo(e, o)) {
                const GitOutcome u = undoEntry(e, o.entryId);
                check(tag + " its Undo works once the lock is gone",
                      u.ok || (u.errorKind == GitErrorKind::Refused && !u.message.isEmpty()),
                      describe(o) + "\n         undo: " + describe(u));
                if (!o.ok && u.ok) {
                    const QStringList d = diffState(st0, capture(s.repo), fetchExtras(a));
                    check(tag + " Undo of the half-done action puts everything back", d.isEmpty(),
                          describe(o) + "\n         " + d.mid(0, 14).join("\n         "));
                }
                const QStringList lost2 = lostSince(b0, s.repo, false);
                check(tag + " no content lost after Undo", lost2.isEmpty(), lost2.join(","));
                f = fsckProblem(s.repo);
                check(tag + " repository sound after Undo", f.isEmpty(), f);
            }
        }
        Q_UNUSED(tried);
    }
}
#endif

// ── Part 3: an operation started in the terminal is stopped ────────────

struct Op {
    const char *name;
    // Starts it in `repo` with real git; true when it stopped as expected.
    std::function<bool(const Scene &)> start;
    const char *abortArgs; // what the user runs to get out
};

static QList<Op> operations() {
    QList<Op> ops;
    ops << Op{"merge conflict",
              [](const Scene &s) {
                  git(s.repo, {"merge", "feature"});
                  return QFileInfo::exists(s.repo + "/.git/MERGE_HEAD");
              },
              "merge --abort"};
    ops << Op{"rebase conflict",
              [](const Scene &s) {
                  git(s.repo, {"rebase", "feature"});
                  return QFileInfo::exists(s.repo + "/.git/rebase-merge");
              },
              "rebase --abort"};
    ops << Op{"rebase stopped to edit",
              [](const Scene &s) {
                  git(s.repo, {"rebase", "-i", s.c1},
                      {"GIT_SEQUENCE_EDITOR=sed -i -e 1s/^pick/edit/"});
                  return QFileInfo::exists(s.repo + "/.git/rebase-merge");
              },
              "rebase --abort"};
    ops << Op{"cherry-pick conflict",
              [](const Scene &s) {
                  git(s.repo, {"cherry-pick", s.cf});
                  return QFileInfo::exists(s.repo + "/.git/CHERRY_PICK_HEAD");
              },
              "cherry-pick --abort"};
    ops << Op{"revert conflict",
              [](const Scene &s) {
                  git(s.repo, {"revert", "--no-edit", s.c1});
                  return QFileInfo::exists(s.repo + "/.git/REVERT_HEAD");
              },
              "revert --abort"};
    ops << Op{"am stopped",
              [](const Scene &s) {
                  const Sh p = git(s.repo, {"format-patch", "-1", "--stdout", s.cf});
                  put(s.dir + "/p.patch", p.out.toUtf8() + "\n");
                  git(s.repo, {"am", s.dir + "/p.patch"});
                  return QFileInfo::exists(s.repo + "/.git/rebase-apply");
              },
              "am --abort"};
    ops << Op{"bisect",
              [](const Scene &s) {
                  git(s.repo, {"bisect", "start", "main", s.c1});
                  return QFileInfo::exists(s.repo + "/.git/BISECT_LOG");
              },
              "bisect reset"};
    return ops;
}

static void partOperation(const QString &base) {
    std::printf("== 3 an operation started in the terminal ==\n");
    for (const Op &op : operations()) {
        for (const Act &a : actions()) {
            if (!wanted(a))
                continue;
            const QString tag = QString("[3 %1 during a terminal %2]").arg(a.name, op.name);
            const Scene s = makeScene(base, caseDir("3", a.name), a.prep && a.dirty);
            GitEngine e(s.repo);
            openEngine(e);
            const QString arg = a.prep ? a.prep(e, s) : QString();
            if (a.prep && arg.isEmpty()) {
                check(tag + " the action to undo ran (test premise)", false);
                continue;
            }
            // The terminal operation needs a clean tree: the user puts the
            // rest of the work away first.
            git(s.repo, {"stash", "push", "-q", "-u", "-m", "tidy"});
            settle(e);
            const QString tipBefore = head(s.repo, "main");
            if (!op.start(s)) {
                // The earlier action changed what the operation would do.
                check(tag + " the operation stopped (test premise)", a.prep != nullptr,
                      git(s.repo, {"status"}).out);
                std::printf("  SKIP %s: the terminal %s didn't stop after %s\n", qPrintable(tag),
                            op.name, qPrintable(a.name));
                continue;
            }
            e.refresh();
            settle(e);
            const State st0 = capture(s.repo);
            const QSet<QString> b0 = blobsNow(s.repo);
            const GitOutcome o = runAndWait([&](GitEngine::Done d) { a.start(e, s, arg, d); });
            const State st1 = capture(s.repo);
            check(tag + " engine answered", o.errorKind != "test_timeout");
            const QStringList lost = lostSince(b0, s.repo, false);
            check(tag + " no content lost", lost.isEmpty(),
                  describe(o) + " lost " + lost.join(","));
            if (a.moves)
                check(tag + " refuses: it would move HEAD or a branch under the operation", !o.ok,
                      describe(o));
            if (!o.ok) {
                check(tag + " a message in words", !o.message.trimmed().isEmpty(), describe(o));
                if (!canUndo(e, o)) {
                    const QStringList d = diffState(st0, st1, fetchExtras(a));
                    check(tag + " refused and changed nothing", d.isEmpty(),
                          describe(o) + "\n         " + d.mid(0, 12).join("\n         "));
                }
            }
            std::printf("  %-40s %s\n", qPrintable(tag.mid(3, tag.size() - 4)),
                        qPrintable(describe(o).left(150)));
            // The user can still get out the way git says.
            if (!opInProgress(s.repo).isEmpty()) {
                const Sh ab = git(s.repo, QString(op.abortArgs).split(' '));
                check(tag + " the operation can still be aborted", ab.ok, ab.err);
                const bool concluded = a.name == "continue" || a.name == "abort" ||
                                       a.name == "commit" || a.name.startsWith("branch_") ||
                                       a.name == "commit_amend";
                if (!concluded)
                    check(tag + " ... back to where it started", head(s.repo, "main") == tipBefore,
                          "main " + head(s.repo, "main") + " was " + tipBefore + " / " +
                              describe(o));
            }
            const QString f = fsckProblem(s.repo);
            check(tag + " repository sound", f.isEmpty(), f);
        }
    }
}

// ── Part 4: reflog expire + gc --prune=now before Undo ────────────────

static void partCleanup(const QString &base) {
    std::printf("== 4 git gc --prune=now before Undo ==\n");
    for (const Act &a : actions()) {
        if (a.opOnly || a.prep || !wanted(a))
            continue;
        const QString tag = QString("[4 %1, gc, then Undo]").arg(a.name);
        const Scene s = makeScene(base, caseDir("4", a.name), a.dirty);
        GitEngine e(s.repo);
        openEngine(e);
        settle(e);
        const QSet<QString> b0 = blobsNow(s.repo);
        const GitOutcome o = runAndWait([&](GitEngine::Done d) { a.start(e, s, QString(), d); });
        if (!canUndo(e, o))
            continue;
        git(s.repo, {"reflog", "expire", "--expire=now", "--expire-unreachable=now", "--all"});
        const Sh gc = git(s.repo, {"gc", "-q", "--prune=now"});
        check(tag + " gc ran (test premise)", gc.ok, gc.err);
        const QStringList lost = lostSince(b0, s.repo, true);
        check(tag + " everything from before is kept without reflogs", lost.isEmpty(),
              describe(o) + " lost " + lost.join(","));
        const GitOutcome u = undoEntry(e, o.entryId);
        check(tag + " Undo works after the clean-up", u.ok,
              describe(o) + "\n         undo: " + describe(u));
        const QStringList lost2 = lostSince(b0, s.repo, true);
        check(tag + " nothing lost after Undo", lost2.isEmpty(), lost2.join(","));
        const QString f = fsckProblem(s.repo);
        check(tag + " repository sound", f.isEmpty(), f);
    }
    // Two in a row, the older undone after the newer, with a gc between.
    {
        const QString tag = "[4 stash push, commit, gc, undo both]";
        const Scene s = makeScene(base, "4-chain", true);
        GitEngine e(s.repo);
        openEngine(e);
        settle(e);
        const QSet<QString> b0 = blobsNow(s.repo);
        const State st0 = capture(s.repo);
        const GitOutcome p =
            runAndWait([&](GitEngine::Done d) { e.stashPush("first", true, kSrc, d); });
        put(s.repo + "/a.txt", "a edited after the stash\n");
        const GitOutcome st = runAndWait([&](GitEngine::Done d) { e.stageAll(kSrc, d); });
        const GitOutcome c =
            runAndWait([&](GitEngine::Done d) { e.commit("next", false, kSrc, d); });
        check(tag + " actions ran (test premise)", p.ok && st.ok && c.ok,
              describe(p) + " / " + describe(c));
        git(s.repo, {"reflog", "expire", "--expire=now", "--expire-unreachable=now", "--all"});
        git(s.repo, {"gc", "-q", "--prune=now"});
        const GitOutcome u1 = undoEntry(e, c.entryId);
        const GitOutcome u2 = undoEntry(e, st.entryId);
        put(s.repo + "/a.txt", "a2\n"); // the user's own edit, taken back by hand
        const GitOutcome u3 = undoEntry(e, p.entryId);
        check(tag + " each Undo works", u1.ok && u2.ok && u3.ok,
              describe(u1) + " / " + describe(u2) + " / " + describe(u3));
        // The terminal's reflog expire emptied the stash list itself (the
        // older stash too); everything else is as it was.
        const QStringList d = diffState(st0, capture(s.repo), {"stash ", "ref refs/stash"});
        check(tag + " back where it started", d.isEmpty(), d.mid(0, 12).join("\n         "));
        const QStringList lost = lostSince(b0, s.repo, true);
        check(tag + " nothing lost", lost.isEmpty(), lost.join(","));
    }
}

// ── Part 5: refreshing while the terminal works ───────────────────────

// Every tracked file rewritten with the same bytes and a newer time: a
// git that refreshes the index now writes it (and so takes its lock).
static void makeStatDirty(const QString &repo) {
    for (const QString &l : git(repo, {"ls-files"}).out.split('\n', Qt::SkipEmptyParts)) {
        const QString p = repo + "/" + l;
        const QByteArray b = slurp(p);
        QFile::remove(p);
        put(p, b);
        QFile f(p);
        if (f.open(QIODevice::ReadWrite))
            f.setFileTime(QDateTime::currentDateTime().addSecs(5),
                          QFileDevice::FileModificationTime);
    }
}

static void partRefresh(const QString &base) {
    std::printf("== 5 refresh while the terminal works ==\n");
    {
        const Scene s = makeScene(base, "5-queries", true);
        GitEngine e(s.repo);
        openEngine(e);
        settle(e);
        struct Q {
            const char *name;
            std::function<void(std::function<void()>)> run;
        };
        const QList<Q> queries{
            {"status", [&](std::function<void()> d) { e.status([d](const GitStatus &) { d(); }); }},
            {"log",
             [&](std::function<void()> d) {
                 e.log(GitLogQuery(), [d](const GitLogPage &) { d(); });
             }},
            {"branches",
             [&](std::function<void()> d) {
                 e.branches([d](const QVector<GitBranchInfo> &, const QString &) { d(); });
             }},
            {"remotes",
             [&](std::function<void()> d) {
                 e.remotes([d](const QVector<GitRemoteInfo> &, const QString &) { d(); });
             }},
            {"stashes",
             [&](std::function<void()> d) {
                 e.stashes([d](const QVector<GitStashInfo> &, const QString &) { d(); });
             }},
            {"tags",
             [&](std::function<void()> d) {
                 e.tags([d](const QVector<GitTagInfo> &, const QString &) { d(); });
             }},
            {"identity",
             [&](std::function<void()> d) {
                 e.identity([d](const GitIdentity &, const QString &) { d(); });
             }},
            {"snapshotRefs",
             [&](std::function<void()> d) {
                 e.snapshotRefs([d](const GitRefSnapshot &) { d(); });
             }},
            {"commitDetails",
             [&](std::function<void()> d) {
                 e.commitDetails(s.c3, [d](const GitCommitDetails &) { d(); });
             }},
            {"fileAt working tree",
             [&](std::function<void()> d) {
                 e.fileAt(QString(), "a.txt", [d](const QByteArray &, const QString &) { d(); });
             }},
            {"fileAt index",
             [&](std::function<void()> d) {
                 e.fileAt(":", "a.txt", [d](const QByteArray &, const QString &) { d(); });
             }},
            {"fileAt HEAD",
             [&](std::function<void()> d) {
                 e.fileAt("HEAD", "a.txt", [d](const QByteArray &, const QString &) { d(); });
             }},
            {"refresh",
             [&](std::function<void()> d) {
                 e.refresh();
                 e.status([d](const GitStatus &) { d(); });
             }},
        };
        for (const Q &q : queries) {
            makeStatDirty(s.repo);
            const QByteArray before = slurp(s.repo + "/.git/index");
            const qint64 mtime =
                QFileInfo(s.repo + "/.git/index").lastModified().toMSecsSinceEpoch();
            bool done = false;
            q.run([&done] { done = true; });
            waitFor([&] { return done; });
            const bool same =
                slurp(s.repo + "/.git/index") == before &&
                QFileInfo(s.repo + "/.git/index").lastModified().toMSecsSinceEpoch() == mtime;
            check(QString("[5 %1] never writes the index (no lock a terminal git could hit)")
                      .arg(q.name),
                  done && same);
        }
        // And with a terminal git holding the lock, every query still answers.
        put(s.repo + "/.git/index.lock", "held\n");
        bool got = false;
        GitStatus seen;
        e.status([&](const GitStatus &st) {
            seen = st;
            got = true;
        });
        waitFor([&] { return got; });
        check("[5 status while a terminal git holds index.lock] answers, no error",
              got && seen.error.isEmpty() && QFileInfo::exists(s.repo + "/.git/index.lock"),
              seen.error);
        QFile::remove(s.repo + "/.git/index.lock");
    }
#ifndef Q_OS_WIN
    // A terminal rebase and commit held half-way while the engine refreshes.
    struct Held {
        const char *name;
        QStringList args;
        const char *hook;
    };
    for (const Held &h :
         {Held{"rebase -x", {"rebase", "-x", "GATE", "HEAD~2"}, nullptr},
          Held{"commit -a, pre-commit hook", {"commit", "-q", "-a", "-m", "t"}, "pre-commit"},
          Held{"merge, pre-merge-commit hook",
               {"merge", "--no-ff", "-m", "m", "side"},
               "pre-merge-commit"}}) {
        const QString tag = QString("[5 terminal %1 held]").arg(h.name);
        const Scene s = makeScene(base, "5-held", true);
        git(s.repo, {"stash", "push", "-q", "-u", "-m", "out of the way"});
        if (QString(h.name).startsWith("commit"))
            put(s.repo + "/a.txt", "a for the terminal commit\n");
        const QString mark = s.dir + "/mark", release = s.dir + "/release";
        const QString gate = s.dir + "/gate.sh";
        put(gate, QString("#!/bin/sh\n[ -e '%1' ] && exit 0\n: > '%2'\n"
                          "while [ ! -e '%1' ]; do sleep 0.05; done\nexit 0\n")
                      .arg(release, mark)
                      .toUtf8());
        QFile::setPermissions(gate, QFile::permissions(gate) | QFile::ExeOwner | QFile::ExeUser);
        if (h.hook) {
            const QString hp = s.repo + "/.git/hooks/" + h.hook;
            put(hp, QString("#!/bin/sh\nexec '%1'\n").arg(gate).toUtf8());
            QFile::setPermissions(hp, QFile::permissions(hp) | QFile::ExeOwner | QFile::ExeUser);
        }
        if (QString(h.name).startsWith("merge"))
            git(s.repo, {"reset", "-q", "--hard", s.c2});
        GitEngine e(s.repo);
        openEngine(e);
        settle(e);
        QStringList args = h.args;
        args.replaceInStrings("GATE", "sh '" + gate + "'");
        QProcess term;
        term.setWorkingDirectory(s.repo);
        term.start(g_git, args);
        const bool held = waitFor([&] { return QFileInfo::exists(mark); }, 30000);
        check(tag + " the terminal git reached the gate (test premise)", held);
        makeStatDirty(s.repo);
        for (int i = 0; i < 3; ++i) {
            e.refresh();
            settle(e);
            bool d1 = false, d2 = false, d3 = false;
            e.log(GitLogQuery(), [&](const GitLogPage &) { d1 = true; });
            e.branches([&](const QVector<GitBranchInfo> &, const QString &) { d2 = true; });
            e.stashes([&](const QVector<GitStashInfo> &, const QString &) { d3 = true; });
            waitFor([&] { return d1 && d2 && d3; });
        }
        put(release, "go\n");
        term.waitForFinished(60000);
        const QString err = QString::fromUtf8(term.readAllStandardError());
        check(tag + " finishes fine after the engine refreshed",
              term.exitStatus() == QProcess::NormalExit && term.exitCode() == 0 &&
                  opInProgress(s.repo).isEmpty(),
              err + " op=" + opInProgress(s.repo));
        const QString f = fsckProblem(s.repo);
        check(tag + " repository sound", f.isEmpty(), f);
    }
#endif
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    g_git = QStandardPaths::findExecutable("git");
    if (g_git.isEmpty()) {
        std::printf("SKIP test_git_engine_concurrency: git is not installed\n");
        return 0;
    }
    QTemporaryDir tmp;
    if (!tmp.isValid())
        return 2;
    const QString base = tmp.path() + "/cc base";
    QDir().mkpath(base + "/home");
    const QString cfg = base + "/gitconfig";
    put(cfg, "[user]\n\tname = Concurrency Test\n\temail = cc@example.invalid\n"
             "[init]\n\tdefaultBranch = main\n[advice]\n\tdetachedHead = false\n"
             "[core]\n\tautocrlf = false\n[gc]\n\tauto = 0\n[maintenance]\n\tauto = false\n");
    qputenv("HOME", (base + "/home").toUtf8());
    qputenv("XDG_CONFIG_HOME", (base + "/home/.config").toUtf8());
    qputenv("GIT_CONFIG_GLOBAL", cfg.toUtf8());
    qputenv("GIT_CONFIG_NOSYSTEM", "1");
    qputenv("GIT_TERMINAL_PROMPT", "0");
    // Fixed dates: every scene, and what the engine commits in it, gets the
    // same object ids, so an interrupted run can be compared with a clean one.
    qputenv("GIT_AUTHOR_DATE", "1767225600 +0000");
    qputenv("GIT_COMMITTER_DATE", "1767225600 +0000");
    for (const char *v : {"GIT_DIR", "GIT_WORK_TREE", "GIT_INDEX_FILE", "GIT_EDITOR",
                          "GIT_SEQUENCE_EDITOR", "GIT_OPTIONAL_LOCKS"})
        qunsetenv(v);
    const QString only = qEnvironmentVariable("NOTEPATRA_CC_ONLY");
    auto part = [&](const char *n) { return only.isEmpty() || only.contains(QLatin1String(n)); };

    // What each part took: the TIMEOUT in CMakeLists.txt is set from these.
    QElapsedTimer clock;
    clock.start();
    auto took = [&](const char *n) {
        std::printf("  (part %s took %lld s)\n", n, static_cast<long long>(clock.restart() / 1000));
    };
    if (part("1")) {
        partHeldLock(base);
        took("1");
    }
#ifdef Q_OS_WIN
    if (part("2"))
        std::printf("SKIP part 2 (lock between the engine's commands): needs a POSIX sh "
                    "wrapper around git\n");
#else
    if (part("2")) {
        if (QStandardPaths::findExecutable("sh").isEmpty()) {
            std::printf("SKIP part 2: sh is not installed\n");
        } else {
            // A `git` first on PATH: counts the engine's commands and, at
            // the chosen one, creates the lock just before running it, as
            // a terminal git starting at that moment would. Shell builtins
            // only: a $(cat) per value was two more processes per command.
            g_wrap.dir = base + "/wrap";
            g_wrap.count = base + "/wrap-count";
            g_wrap.at = base + "/wrap-at";
            g_wrap.lock = base + "/wrap-lock";
            const QString w = g_wrap.dir + "/git";
            put(w, QString("#!/bin/sh\n"
                           "n=0 at=0\n"
                           "{ read n < '%1'; read at < '%2'; } 2>/dev/null\n"
                           "n=$((n+1)); echo $n > '%1'\n"
                           "if [ \"$n\" -eq \"$at\" ]; then read -r l < '%3'; : > \"$l\"; fi\n"
                           "exec '%4' \"$@\"\n")
                       .arg(g_wrap.count, g_wrap.at, g_wrap.lock, g_git)
                       .toUtf8());
            QFile::setPermissions(w, QFile::permissions(w) | QFile::ExeOwner | QFile::ExeUser);
            const QByteArray path = qgetenv("PATH");
            qputenv("PATH", g_wrap.dir.toUtf8() + ":" + path);
            partLockBetween(base);
            qputenv("PATH", path);
            took("2");
        }
    }
#endif
    if (part("3")) {
        partOperation(base);
        took("3");
    }
    if (part("4")) {
        partCleanup(base);
        took("4");
    }
    if (part("5")) {
        partRefresh(base);
        took("5");
    }
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
