// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_git_engine: the Git tool's engine (src/git_engine*.cpp) against real
// temporary repositories and a `git init --bare` "server". No network: the
// only socket is a loopback HTTP server that answers 401, to prove a sign-in
// request fails fast with needs_sign_in instead of hanging.
//
// Every action is run and then undone, and the repository is checked to be
// back exactly where it was. Paths contain spaces and non-ASCII, the repo
// itself lives under a path with spaces. Global git config is isolated with
// GIT_CONFIG_GLOBAL + GIT_CONFIG_NOSYSTEM, HOME is a temp folder.

#include "src/git_engine.h"
#include "src/git_engine_registry.h"

#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QProcess>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QTimer>
#include <QUrl>

#include <cstdio>
#include <functional>
#include <memory>
#include "test_env.h"

static int g_pass = 0, g_fail = 0;
static void check(const QString &what, bool ok, const QString &detail = QString()) {
    if (ok) {
        ++g_pass;
        std::printf("  [PASS] %s\n", qPrintable(what));
    } else {
        ++g_fail;
        std::printf("  [FAIL] %s\n", qPrintable(what));
        if (!detail.isEmpty())
            std::printf("         %s\n", qPrintable(detail.left(2000)));
    }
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
    QString out;
    QString err;
};

static Sh git(const QString &dir, const QStringList &args, const QByteArray &input = {}) {
    QProcess p;
    p.setWorkingDirectory(dir);
    p.start("git", QStringList{"-c", "core.quotePath=false"} + args);
    Sh s;
    if (!p.waitForStarted(10000))
        return s;
    if (!input.isEmpty())
        p.write(input);
    p.closeWriteChannel();
    p.waitForFinished(60000);
    s.out = QString::fromUtf8(p.readAllStandardOutput()).trimmed();
    s.err = QString::fromUtf8(p.readAllStandardError()).trimmed();
    s.ok = p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
    return s;
}

static QString rev(const QString &dir, const QString &r) {
    const Sh s = git(dir, {"rev-parse", "-q", "--verify", r});
    return s.ok ? s.out : QString();
}

static void put(const QString &dir, const QString &rel, const QByteArray &bytes) {
    const QString p = dir + "/" + rel;
    QDir().mkpath(QFileInfo(p).absolutePath());
    QFile f(p);
    f.open(QIODevice::WriteOnly | QIODevice::Truncate);
    f.write(bytes);
}

static QByteArray get(const QString &dir, const QString &rel) {
    QFile f(dir + "/" + rel);
    if (!f.open(QIODevice::ReadOnly))
        return QByteArray("<missing>");
    return f.readAll();
}

static bool exists(const QString &dir, const QString &rel) {
    return QFileInfo::exists(dir + "/" + rel);
}

// Sync wrappers over the async engine.
static GitOutcome wait(const std::function<void(GitEngine::Done)> &start) {
    auto done = std::make_shared<bool>(false);
    auto out = std::make_shared<GitOutcome>();
    start([done, out](const GitOutcome &o) {
        *out = o;
        *done = true;
    });
    if (!waitFor([done] { return *done; }, 120000)) {
        GitOutcome t;
        t.message = "TEST TIMEOUT";
        return t;
    }
    return *out;
}

static GitStatus statusOf(GitEngine &e) {
    auto done = std::make_shared<bool>(false);
    auto out = std::make_shared<GitStatus>();
    e.status([done, out](const GitStatus &s) {
        *out = s;
        *done = true;
    });
    waitFor([done] { return *done; });
    return *out;
}

static const GitStatusEntry *entryFor(const GitStatus &s, const QString &path) {
    for (const GitStatusEntry &e : s.entries)
        if (e.path == path)
            return &e;
    return nullptr;
}

static QString porcelain(const QString &dir) {
    return git(dir, {"status", "--porcelain=v1", "-uall"}).out;
}

static QString describe(const GitOutcome &o) {
    return QString("ok=%1 kind=%2 msg=%3 entry=%4")
        .arg(o.ok)
        .arg(o.errorKind, o.message, o.entryId);
}

static GitOutcome undo(GitEngine &e, const GitOutcome &o, const QString &option = {},
                       bool confirm = false) {
    return wait(
        [&](GitEngine::Done d) { e.undo(o.entryId, option, confirm, GitSource::Button, d); });
}

// Index entries ("mode oid stage\tpath") for the whole index.
static QString indexState(const QString &dir) {
    return git(dir, {"ls-files", "-s"}).out;
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    std::setvbuf(stdout, nullptr, _IONBF, 0);

    QTemporaryDir tmp;
    if (!tmp.isValid())
        return 2;
    const QString base = QDir(tmp.path()).filePath("base with spaces ü");
    QDir().mkpath(base + "/home");
    // Isolated git: no system config, a private global config, private HOME.
    const QString globalCfg = base + "/gitconfig";
    {
        QFile f(globalCfg);
        f.open(QIODevice::WriteOnly);
        f.write("[user]\n\tname = Test User\n\temail = test@example.invalid\n"
                "[init]\n\tdefaultBranch = main\n[advice]\n\tdetachedHead = false\n");
    }
    npSetEnv("HOME", base + "/home");
    npSetEnv("XDG_CONFIG_HOME", base + "/home/.config");
    npSetEnv("GIT_CONFIG_GLOBAL", globalCfg);
    qputenv("GIT_CONFIG_NOSYSTEM", "1");
    qunsetenv("GIT_DIR");
    qunsetenv("GIT_WORK_TREE");
    qunsetenv("GIT_INDEX_FILE");
    qunsetenv("GIT_ASKPASS");
    qunsetenv("SSH_ASKPASS");
    qunsetenv("GIT_EDITOR");
    qunsetenv("GIT_SEQUENCE_EDITOR");

    const QString repo = base + "/my repo नमस्ते";
    const QString remote = base + "/server repo.git";
    QDir().mkpath(repo);
    git(base, {"init", "-q", "--bare", remote});
    git(repo, {"init", "-q"});

    const QString hindi = QString::fromUtf8("नमस्ते दुनिया.txt");
    const QString spaced = "a file with spaces.txt";
    const QString glob = "a[1].txt";

    std::printf("== open ==\n");
    GitEngine eng(repo);
    bool opened = false, openOk = false;
    eng.whenOpen([&](bool ok, const QString &) {
        opened = true;
        openOk = ok;
    });
    waitFor([&] { return opened; });
    check("engine opens a repo whose path has spaces and Hindi", openOk, eng.openError());
    check("root is the repository",
          QFileInfo(eng.root()).canonicalFilePath() == QFileInfo(repo).canonicalFilePath(),
          eng.root());
    const QString activityFile = eng.gitDir() + "/notepatra/activity.jsonl";

    int progressCount = 0;
    QObject::connect(&eng, &GitEngine::progress, [&](const QString &, int) { ++progressCount; });

    std::printf("== first commit on an unborn branch, and its undo ==\n");
    put(repo, "readme.md", "hello\n");
    GitOutcome o = wait([&](GitEngine::Done d) { eng.stage({"readme.md"}, GitSource::Button, d); });
    check("stage on unborn branch", o.ok, describe(o));
    o = wait([&](GitEngine::Done d) {
        eng.commit(QString::fromUtf8("पहला commit"), false, GitSource::Button, d);
    });
    check("first commit", o.ok && !rev(repo, "HEAD").isEmpty(), describe(o));
    check("commit is logged with an id", !o.entryId.isEmpty() && o.entry.canUndo(), describe(o));
    GitOutcome u = undo(eng, o);
    check("undo first commit: branch unborn again", u.ok && rev(repo, "HEAD").isEmpty(),
          describe(u));
    check("undo first commit: file still staged",
          git(repo, {"diff", "--cached", "--name-only"}).out == "readme.md", porcelain(repo));
    // Staged, then changed again, still no commit: Unstage keeps the file
    // and Undo stages the earlier version again (git rm --cached alone
    // refuses: "staged content different from both the file and the HEAD").
    put(repo, "readme.md", "hello, edited\n");
    const QString unbornIdx = indexState(repo);
    o = wait([&](GitEngine::Done d) { eng.unstage({"readme.md"}, GitSource::Button, d); });
    check("unstage with no commit yet, the file changed since staging",
          o.ok && rev(repo, "HEAD").isEmpty() && indexState(repo).isEmpty() &&
              get(repo, "readme.md") == "hello, edited\n",
          describe(o));
    u = undo(eng, o);
    check("undo of that unstage stages the earlier version again",
          u.ok && indexState(repo) == unbornIdx, describe(u));
    o = wait([&](GitEngine::Done d) { eng.unstageAll(GitSource::Button, d); });
    check("unstage all with no commit yet, the file changed since staging",
          o.ok && indexState(repo).isEmpty() && get(repo, "readme.md") == "hello, edited\n",
          describe(o));
    u = undo(eng, o);
    check("undo of that unstage all stages the earlier version again",
          u.ok && indexState(repo) == unbornIdx, describe(u));
    put(repo, "readme.md", "hello\n");
    o = wait([&](GitEngine::Done d) { eng.commit("initial", false, GitSource::Button, d); });
    check("commit again", o.ok, describe(o));
    const QString c0 = rev(repo, "HEAD");

    std::printf("== stage / unstage with odd names; undo restores the index exactly ==\n");
    put(repo, hindi, "one\n");
    put(repo, spaced, "two\n");
    put(repo, glob, "three\n");
    put(repo, "a1.txt", "not matched by a[1]\n");
    o = wait([&](GitEngine::Done d) { eng.stage({hindi, spaced, glob}, GitSource::Button, d); });
    GitStatus st = statusOf(eng);
    check("stage Hindi/space/glob names",
          o.ok && entryFor(st, hindi) && entryFor(st, hindi)->staged() && entryFor(st, glob) &&
              entryFor(st, glob)->staged(),
          describe(o) + "\n" + porcelain(repo));
    check("a[1].txt staged literally (a1.txt untouched)",
          entryFor(st, "a1.txt") && entryFor(st, "a1.txt")->untracked, porcelain(repo));
    o = wait([&](GitEngine::Done d) { eng.commit("add files", false, GitSource::Button, d); });
    check("commit files", o.ok, describe(o));
    // Partially staged: index has v2, worktree has v3.
    put(repo, hindi, "one\ntwo\n");
    git(repo, {"add", "--", hindi});
    put(repo, hindi, "one\ntwo\nthree\n");
    const QString idxBefore = indexState(repo);
    o = wait([&](GitEngine::Done d) { eng.stage({hindi}, GitSource::Button, d); });
    check("stage over a partially staged file", o.ok && indexState(repo) != idxBefore, describe(o));
    u = undo(eng, o);
    check("undo stage restores the exact earlier index blob", u.ok && indexState(repo) == idxBefore,
          describe(u) + "\n" + indexState(repo));
    o = wait([&](GitEngine::Done d) { eng.unstage({hindi}, GitSource::Button, d); });
    check("unstage", o.ok && indexState(repo) != idxBefore, describe(o));
    u = undo(eng, o);
    check("undo unstage", u.ok && indexState(repo) == idxBefore, describe(u));
    o = wait([&](GitEngine::Done d) { eng.stageAll(GitSource::Button, d); });
    check("stage all", o.ok && git(repo, {"diff", "--name-only"}).out.isEmpty(), describe(o));
    u = undo(eng, o);
    check("undo stage all", u.ok && indexState(repo) == idxBefore, describe(u));
    o = wait([&](GitEngine::Done d) { eng.unstageAll(GitSource::Button, d); });
    check("unstage all", o.ok && git(repo, {"diff", "--cached", "--name-only"}).out.isEmpty(),
          describe(o));
    u = undo(eng, o);
    check("undo unstage all", u.ok && indexState(repo) == idxBefore, describe(u));
    u = undo(eng, o);
    check("undo twice is refused", !u.ok && u.errorKind == GitErrorKind::Refused, describe(u));

    std::printf("== commit + undo (red/green target) ==\n");
    const QString beforeCommit = rev(repo, "HEAD");
    o = wait([&](GitEngine::Done d) { eng.commit("second version", false, GitSource::Button, d); });
    const QString c2 = rev(repo, "HEAD");
    check("commit", o.ok && c2 != beforeCommit && o.data.value("oid").toString() == c2,
          describe(o));
    u = undo(eng, o);
    check("UNDO COMMIT: HEAD back to the parent", u.ok && rev(repo, "HEAD") == beforeCommit,
          describe(u));
    check("UNDO COMMIT: the change is staged again",
          git(repo, {"diff", "--cached", "--name-only"}).out == hindi, porcelain(repo));
    check("undone flag is set on the commit entry",
          eng.activity().find(o.entryId) && eng.activity().find(o.entryId)->undone);
    o = wait([&](GitEngine::Done d) { eng.commit("second version", false, GitSource::Button, d); });
    const QString c1 = rev(repo, "HEAD");

    std::printf("== amend + undo ==\n");
    put(repo, spaced, "two amended\n");
    git(repo, {"add", "--", spaced});
    o = wait([&](GitEngine::Done d) {
        eng.commit("second version (amended)", true, GitSource::Button, d);
    });
    check("amend", o.ok && rev(repo, "HEAD") != c1 && rev(repo, "HEAD^") == rev(repo, c1 + "^"),
          describe(o));
    u = undo(eng, o);
    check("undo amend: back at the original commit, amended file staged",
          u.ok && rev(repo, "HEAD") == c1 &&
              git(repo, {"diff", "--cached", "--name-only"}).out == spaced,
          describe(u));
    git(repo, {"commit", "-q", "-m", "amend content"});
    const QString base1 = rev(repo, "HEAD");

    std::printf("== discard (per file and all) + undo ==\n");
    put(repo, spaced, "local edit\n");
    put(repo, "new untracked ü.txt", "fresh\n");
    put(repo, hindi, "staged change\n");
    git(repo, {"add", "--", hindi});
    put(repo, hindi, "staged change\nplus worktree\n");
    const QString porcelainBefore = porcelain(repo);
    const QString idx2 = indexState(repo);
    o = wait([&](GitEngine::Done d) {
        eng.discard({spaced, "new untracked ü.txt", hindi}, GitSource::Button, d);
    });
    check("discard three files",
          o.ok && porcelain(repo).contains("a1.txt") && !exists(repo, "new untracked ü.txt") &&
              get(repo, spaced) == "two amended\n",
          describe(o) + "\n" + porcelain(repo));
    u = undo(eng, o);
    check("undo discard: contents, untracked file and staged part all back",
          u.ok && get(repo, spaced) == "local edit\n" &&
              get(repo, "new untracked ü.txt") == "fresh\n" &&
              get(repo, hindi) == "staged change\nplus worktree\n" && indexState(repo) == idx2 &&
              porcelain(repo) == porcelainBefore,
          describe(u) + "\n" + porcelain(repo));
    o = wait([&](GitEngine::Done d) { eng.discardAll(true, GitSource::Button, d); });
    check("discard all incl. untracked", o.ok && porcelain(repo).isEmpty(),
          describe(o) + "\n" + porcelain(repo));
    u = undo(eng, o);
    check("undo discard all",
          u.ok && porcelain(repo) == porcelainBefore && indexState(repo) == idx2,
          describe(u) + "\n" + porcelain(repo));
    git(repo, {"add", "-A"});
    git(repo, {"commit", "-q", "-m", "more"});

    std::printf("== reset --hard + undo ==\n");
    const QString tipBeforeReset = rev(repo, "HEAD");
    put(repo, spaced, "dirty before reset\n");
    o = wait([&](GitEngine::Done d) { eng.resetTo("HEAD~1", "hard", GitSource::Button, d); });
    check("reset --hard HEAD~1", o.ok && rev(repo, "HEAD") == base1, describe(o));
    u = undo(eng, o);
    check("undo reset --hard: tip and dirty file back",
          u.ok && rev(repo, "HEAD") == tipBeforeReset &&
              get(repo, spaced) == "dirty before reset\n",
          describe(u) + "\n" + porcelain(repo));
    o = wait([&](GitEngine::Done d) { eng.resetTo("HEAD~1", "mixed", GitSource::Button, d); });
    u = undo(eng, o);
    check("reset --mixed + undo", o.ok && u.ok && rev(repo, "HEAD") == tipBeforeReset, describe(u));
    git(repo, {"checkout", "-q", "--", spaced});

    std::printf("== folder arguments and big files are never lost ==\n");
    put(repo, "docs/keep.md", "tracked and unchanged\n");
    put(repo, "docs/edit.md", "tracked\n");
    git(repo, {"add", "docs"});
    git(repo, {"commit", "-q", "-m", "docs"});
    put(repo, "docs/edit.md", "edited\n");
    put(repo, "docs/new ü.md", "untracked\n");
    const QString docsBefore = porcelain(repo);
    o = wait([&](GitEngine::Done d) { eng.discard({"docs"}, GitSource::Button, d); });
    check("discard of a folder touches only its changed files",
          o.ok && get(repo, "docs/keep.md") == "tracked and unchanged\n" &&
              !git(repo, {"ls-files", "--error-unmatch", "docs/keep.md"}).out.isEmpty() &&
              get(repo, "docs/edit.md") == "tracked\n" && !exists(repo, "docs/new ü.md"),
          describe(o) + "\n" + porcelain(repo));
    u = undo(eng, o);
    check("undo folder discard", u.ok && porcelain(repo) == docsBefore, describe(u));
    o = wait([&](GitEngine::Done d) { eng.stage({"docs"}, GitSource::Button, d); });
    check("stage a folder", o.ok && git(repo, {"diff", "--name-only"}).out.isEmpty(), describe(o));
    u = undo(eng, o);
    check("undo folder stage unstages the new file too", u.ok && porcelain(repo) == docsBefore,
          describe(u) + "\n" + porcelain(repo));
    git(repo, {"checkout", "-q", "--", "docs"});
    QFile::remove(repo + "/docs/new ü.md");
    {
        QFile big(repo + "/big data.csv");
        big.open(QIODevice::WriteOnly);
        big.write("id,value\n");
        big.resize(65LL * 1024 * 1024);
    }
    put(repo, spaced, "small edit\n");
    o = wait([&](GitEngine::Done d) { eng.discardAll(false, GitSource::Button, d); });
    u = undo(eng, o);
    check("a 65 MB untracked file survives discard-all (tracked only) + undo",
          o.ok && u.ok && QFileInfo(repo + "/big data.csv").size() == 65LL * 1024 * 1024 &&
              get(repo, spaced) == "small edit\n",
          describe(u));
    o = wait([&](GitEngine::Done d) { eng.discard({"big data.csv"}, GitSource::Button, d); });
    check("discarding the big untracked file deletes it", o.ok && !exists(repo, "big data.csv"),
          describe(o));
    u = undo(eng, o);
    check("undo brings the big file back",
          u.ok && QFileInfo(repo + "/big data.csv").size() == 65LL * 1024 * 1024, describe(u));
    QFile::remove(repo + "/big data.csv");
    git(repo, {"checkout", "-q", "--", spaced});

    std::printf("== branches ==\n");
    o = wait([&](GitEngine::Done d) {
        eng.createBranch("feature/x", QString(), true, GitSource::Button, d);
    });
    check("create + switch", o.ok && git(repo, {"branch", "--show-current"}).out == "feature/x",
          describe(o));
    u = undo(eng, o);
    check("undo create: back on main, branch gone",
          u.ok && git(repo, {"branch", "--show-current"}).out == "main" &&
              rev(repo, "refs/heads/feature/x").isEmpty(),
          describe(u));
    o = wait([&](GitEngine::Done d) {
        eng.createBranch("topic", QString(), false, GitSource::Button, d);
    });
    GitOutcome rn =
        wait([&](GitEngine::Done d) { eng.renameBranch("topic", "topic2", GitSource::Button, d); });
    check("rename", rn.ok && !rev(repo, "refs/heads/topic2").isEmpty(), describe(rn));
    u = undo(eng, rn);
    check("undo rename",
          u.ok && !rev(repo, "refs/heads/topic").isEmpty() &&
              rev(repo, "refs/heads/topic2").isEmpty(),
          describe(u));
    git(repo, {"checkout", "-q", "topic"});
    put(repo, "topic.txt", "topic work\n");
    git(repo, {"add", "topic.txt"});
    git(repo, {"commit", "-q", "-m", "topic work"});
    const QString topicTip = rev(repo, "HEAD");
    git(repo, {"checkout", "-q", "main"});
    o = wait([&](GitEngine::Done d) { eng.deleteBranch("topic", false, GitSource::Button, d); });
    check("delete unmerged branch needs confirm",
          !o.ok && o.errorKind == GitErrorKind::NeedsConfirm, describe(o));
    o = wait([&](GitEngine::Done d) { eng.deleteBranch("topic", true, GitSource::Button, d); });
    check("force delete", o.ok && rev(repo, "refs/heads/topic").isEmpty(), describe(o));
    u = undo(eng, o);
    check("undo delete: branch back at its commit",
          u.ok && rev(repo, "refs/heads/topic") == topicTip, describe(u));

    std::printf("== checkout over local changes + undo ==\n");
    put(repo, "topic.txt", "would be lost\n"); // untracked on main, tracked on topic
    o = wait([&](GitEngine::Done d) { eng.checkout("topic", false, GitSource::Button, d); });
    check("checkout refuses to overwrite", !o.ok, describe(o));
    o = wait([&](GitEngine::Done d) { eng.checkout("topic", true, GitSource::Button, d); });
    check("checkout with discard", o.ok && git(repo, {"branch", "--show-current"}).out == "topic",
          describe(o));
    u = undo(eng, o);
    check("undo checkout: back on main with the local file",
          u.ok && git(repo, {"branch", "--show-current"}).out == "main" &&
              get(repo, "topic.txt") == "would be lost\n",
          describe(u) + "\n" + porcelain(repo));
    QFile::remove(repo + "/topic.txt");

    std::printf("== stash push / pop / drop + undo ==\n");
    put(repo, spaced, "stash me\n");
    put(repo, "stash-untracked ü.txt", "u\n");
    const QString beforeStash = porcelain(repo);
    o = wait([&](GitEngine::Done d) { eng.stashPush("wip ü", true, GitSource::Button, d); });
    check("stash push -u",
          o.ok && porcelain(repo).contains("a1.txt") == false &&
              !exists(repo, "stash-untracked ü.txt"),
          describe(o) + "\n" + porcelain(repo));
    u = undo(eng, o);
    check("undo stash push: changes back, stash gone",
          u.ok && porcelain(repo) == beforeStash && rev(repo, "refs/stash").isEmpty(),
          describe(u) + "\n" + porcelain(repo));
    o = wait([&](GitEngine::Done d) { eng.stashPush("again", true, GitSource::Button, d); });
    const QString stashOid = rev(repo, "refs/stash");
    o = wait([&](GitEngine::Done d) { eng.stashPop(0, GitSource::Button, d); });
    check("stash pop", o.ok && porcelain(repo) == beforeStash && rev(repo, "refs/stash").isEmpty(),
          describe(o));
    u = undo(eng, o);
    check("undo stash pop: stash back, files clean",
          u.ok && rev(repo, "refs/stash") == stashOid && !exists(repo, "stash-untracked ü.txt") &&
              get(repo, spaced) != "stash me\n",
          describe(u) + "\n" + porcelain(repo));
    o = wait([&](GitEngine::Done d) { eng.stashDrop(0, GitSource::Button, d); });
    check("stash drop", o.ok && rev(repo, "refs/stash").isEmpty(), describe(o));
    u = undo(eng, o);
    check("undo stash drop", u.ok && rev(repo, "refs/stash") == stashOid, describe(u));
    git(repo, {"stash", "drop", "-q"});

    std::printf("== tags ==\n");
    o = wait([&](GitEngine::Done d) {
        eng.tagCreate("v1.0", QString(), QString::fromUtf8("रिलीज़ one"), GitSource::Button, d);
    });
    const QString tagObj = rev(repo, "refs/tags/v1.0");
    check("annotated tag", o.ok && git(repo, {"cat-file", "-t", "v1.0"}).out == "tag", describe(o));
    u = undo(eng, o);
    check("undo tag create", u.ok && rev(repo, "refs/tags/v1.0").isEmpty(), describe(u));
    git(repo, {"tag", "-a", "v1.0", "-m", "again"});
    const QString tagObj2 = rev(repo, "refs/tags/v1.0");
    o = wait([&](GitEngine::Done d) { eng.tagDelete("v1.0", GitSource::Button, d); });
    check("tag delete", o.ok && rev(repo, "refs/tags/v1.0").isEmpty(), describe(o));
    u = undo(eng, o);
    check("undo tag delete: same tag object", u.ok && rev(repo, "refs/tags/v1.0") == tagObj2,
          describe(u) + " " + tagObj);

    std::printf("== remotes ==\n");
    o = wait([&](GitEngine::Done d) { eng.remoteAdd("origin", remote, GitSource::Button, d); });
    check("remote add (path with spaces)", o.ok && git(repo, {"remote"}).out == "origin",
          describe(o));
    u = undo(eng, o);
    check("undo remote add", u.ok && git(repo, {"remote"}).out.isEmpty(), describe(u));
    o = wait([&](GitEngine::Done d) { eng.remoteAdd("origin", remote, GitSource::Button, d); });
    o = wait(
        [&](GitEngine::Done d) { eng.remoteRename("origin", "upstream", GitSource::Button, d); });
    u = undo(eng, o);
    check("rename + undo", o.ok && u.ok && git(repo, {"remote"}).out == "origin", describe(u));
    o = wait([&](GitEngine::Done d) {
        eng.remoteSetUrl("origin", "/nowhere/else.git", GitSource::Button, d);
    });
    u = undo(eng, o);
    check("set-url + undo",
          o.ok && u.ok && git(repo, {"remote", "get-url", "origin"}).out == remote, describe(u));
    auto testOk = wait([&](GitEngine::Done d) { eng.testRemote(remote, d); });
    check("ls-remote test reaches the bare repo", testOk.ok, describe(testOk));
    auto testBad = wait([&](GitEngine::Done d) { eng.testRemote(base + "/missing.git", d); });
    check("ls-remote test reports a missing repo", !testBad.ok, describe(testBad));

    std::printf("== push, pushed-detection, push undo ==\n");
    o = wait([&](GitEngine::Done d) { eng.push("origin", QString(), true, GitSource::Button, d); });
    check("push -u to the bare remote", o.ok && rev(remote, "refs/heads/main") == rev(repo, "HEAD"),
          describe(o));
    check("first push has an undo with options", o.entry.undoOptions.size() >= 1, describe(o));
    put(repo, "pushed.txt", "p1\n");
    git(repo, {"add", "pushed.txt"});
    o = wait([&](GitEngine::Done d) { eng.commit("will be pushed", false, GitSource::Button, d); });
    const GitOutcome pushedCommit = o;
    const QString serverBefore = rev(remote, "refs/heads/main");
    GitOutcome pushO = wait(
        [&](GitEngine::Done d) { eng.push("origin", QString(), false, GitSource::Button, d); });
    const QString pushedTip = rev(repo, "HEAD");
    check("push new commit", pushO.ok && rev(remote, "refs/heads/main") == pushedTip,
          describe(pushO));
    u = undo(eng, pushedCommit);
    check("undo of a pushed commit is refused (suggests revert)",
          !u.ok && u.errorKind == GitErrorKind::Refused && rev(repo, "HEAD") == pushedTip,
          describe(u));
    u = undo(eng, pushO);
    check("push undo without a choice asks for one",
          !u.ok && u.errorKind == GitErrorKind::NeedsConfirm &&
              u.data.value("options").toArray().size() == 2,
          describe(u));
    u = undo(eng, pushO, "force_back", false);
    check("force-with-lease path refuses without confirm",
          !u.ok && u.errorKind == GitErrorKind::NeedsConfirm &&
              rev(remote, "refs/heads/main") == pushedTip,
          describe(u));
    u = undo(eng, pushO, "force_back", true);
    check("force-with-lease with confirm moves the server back",
          u.ok && rev(remote, "refs/heads/main") == serverBefore && rev(repo, "HEAD") == pushedTip,
          describe(u));
    o = wait(
        [&](GitEngine::Done d) { eng.push("origin", QString(), false, GitSource::Button, d); });
    check("push again", o.ok && rev(remote, "refs/heads/main") == pushedTip, describe(o));
    u = undo(eng, o, "revert");
    check("revert-and-push: server has a revert commit, file gone",
          u.ok && rev(remote, "refs/heads/main") == rev(repo, "HEAD") &&
              rev(repo, "HEAD^") == pushedTip && !exists(repo, "pushed.txt"),
          describe(u));

    std::printf("== branch listing / log ==\n");
    {
        bool got = false;
        QVector<GitBranchInfo> bs;
        eng.branches([&](const QVector<GitBranchInfo> &b, const QString &) {
            bs = b;
            got = true;
        });
        waitFor([&] { return got; });
        bool mainOk = false, remoteOk = false;
        for (const GitBranchInfo &b : bs) {
            if (b.name == "main" && b.isHead && b.upstream == "origin/main")
                mainOk = true;
            if (b.isRemote && b.name == "origin/main")
                remoteOk = true;
        }
        check("branches: local with upstream + remote-tracking", mainOk && remoteOk);
        bool lg = false;
        GitLogPage page;
        GitLogQuery q;
        q.limit = 2;
        eng.log(q, [&](const GitLogPage &p) {
            page = p;
            lg = true;
        });
        waitFor([&] { return lg; });
        check("log page of 2 with more and parents",
              page.commits.size() == 2 && page.hasMore && !page.commits.first().parents.isEmpty(),
              page.error);
        bool noRefsLeak = true;
        for (const GitCommitInfo &c : page.commits)
            for (const QString &r : c.refs)
                if (r.contains("notepatra"))
                    noRefsLeak = false;
        check("log hides refs/notepatra decorations", noRefsLeak);
    }

    std::printf("== clone, fetch, pull, merge conflict, resolve, continue ==\n");
    const QString other = base + "/other clone ü";
    o = wait([&](GitEngine::Done d) {
        eng.clone(QUrl::fromLocalFile(remote).toString(), other, GitSource::Button, d);
    });
    check("clone over file:// with progress", o.ok && exists(other, "readme.md"), describe(o));
    check("clone outcome names the new root", !o.data.value("root").toString().isEmpty(),
          describe(o));
    check("clone logged into the new repo",
          QFileInfo::exists(o.data.value("git_dir").toString() + "/notepatra/activity.jsonl"));
    std::printf("  (progress signals during clone: %d)\n", progressCount);
    put(other, "pulled.txt", "from other\n");
    git(other, {"add", "pulled.txt"});
    git(other, {"commit", "-q", "-m", "other work"});
    git(other, {"push", "-q", "origin", "main"});
    o = wait([&](GitEngine::Done d) { eng.fetchAll(GitSource::Button, d); });
    check("fetch --all --prune",
          o.ok && rev(repo, "refs/remotes/origin/main") == rev(other, "HEAD") && !o.entry.canUndo(),
          describe(o));
    const QString prePull = rev(repo, "HEAD");
    o = wait([&](GitEngine::Done d) { eng.pull(QString(), QString(), GitSource::Button, d); });
    check("pull (fast-forward)", o.ok && rev(repo, "HEAD") == rev(other, "HEAD"), describe(o));
    u = undo(eng, o);
    check("undo pull (fast-forward from the server) moves the branch back",
          u.ok && rev(repo, "HEAD") == prePull, describe(u));
    o = wait([&](GitEngine::Done d) { eng.pull(QString(), QString(), GitSource::Button, d); });
    check("pull again", o.ok && rev(repo, "HEAD") == rev(other, "HEAD"), describe(o));
    // Local-only merge that can be undone: a local branch.
    git(repo, {"checkout", "-q", "-b", "side"});
    put(repo, "side.txt", "side\n");
    git(repo, {"add", "side.txt"});
    git(repo, {"commit", "-q", "-m", "side"});
    git(repo, {"checkout", "-q", "main"});
    const QString preMerge = rev(repo, "HEAD");
    o = wait([&](GitEngine::Done d) { eng.merge("side", true, GitSource::Button, d); });
    check("merge --no-ff", o.ok && rev(repo, "HEAD^1") == preMerge, describe(o));
    u = undo(eng, o);
    check("undo merge", u.ok && rev(repo, "HEAD") == preMerge, describe(u));
    // Conflict.
    git(repo, {"checkout", "-q", "side"});
    put(repo, spaced, "side line\n");
    git(repo, {"commit", "-q", "-am", "side edit"});
    git(repo, {"checkout", "-q", "main"});
    put(repo, spaced, "main line\n");
    git(repo, {"commit", "-q", "-am", "main edit"});
    const QString preConflict = rev(repo, "HEAD");
    o = wait([&](GitEngine::Done d) { eng.merge("side", false, GitSource::Button, d); });
    st = statusOf(eng);
    check("merge conflict reported",
          !o.ok && o.errorKind == GitErrorKind::Conflict && st.state == "merging" &&
              st.conflicts().size() == 1,
          describe(o));
    check("conflict entry kind",
          !st.conflicts().isEmpty() && st.conflicts().first().conflictKind() == "both modified");
    GitOutcome res = wait(
        [&](GitEngine::Done d) { eng.resolveConflict(spaced, "theirs", GitSource::Button, d); });
    check("resolve theirs",
          res.ok && get(repo, spaced) == "side line\n" && statusOf(eng).conflicts().isEmpty(),
          describe(res));
    u = undo(eng, res);
    check("undo resolve: conflict is back",
          u.ok && statusOf(eng).conflicts().size() == 1 && get(repo, spaced).contains("<<<<<<<"),
          describe(u) + "\n" + porcelain(repo));
    res =
        wait([&](GitEngine::Done d) { eng.resolveConflict(spaced, "ours", GitSource::Button, d); });
    check("resolve ours", res.ok && get(repo, spaced) == "main line\n", describe(res));
    GitOutcome cont = wait([&](GitEngine::Done d) { eng.continueOperation(GitSource::Button, d); });
    check("continue makes the merge commit",
          cont.ok && statusOf(eng).state.isEmpty() && rev(repo, "HEAD^1") == preConflict,
          describe(cont));
    u = undo(eng, cont);
    check("undo continue: back before the merge", u.ok && rev(repo, "HEAD") == preConflict,
          describe(u));
    o = wait([&](GitEngine::Done d) { eng.merge("side", false, GitSource::Button, d); });
    u = undo(eng, o);
    check("undo of a conflicted merge aborts it",
          u.ok && statusOf(eng).state.isEmpty() && rev(repo, "HEAD") == preConflict &&
              get(repo, spaced) == "main line\n",
          describe(u));
    o = wait([&](GitEngine::Done d) { eng.merge("side", false, GitSource::Button, d); });
    GitOutcome ab = wait([&](GitEngine::Done d) { eng.abortOperation(GitSource::Button, d); });
    check("abort merge", ab.ok && statusOf(eng).state.isEmpty() && !ab.entry.canUndo(),
          describe(ab));

    std::printf("== revert / cherry-pick + undo ==\n");
    const QString preRevert = rev(repo, "HEAD");
    o = wait([&](GitEngine::Done d) { eng.revert(preRevert, GitSource::Button, d); });
    check("revert", o.ok && rev(repo, "HEAD^") == preRevert, describe(o));
    u = undo(eng, o);
    check("undo revert", u.ok && rev(repo, "HEAD") == preRevert, describe(u));
    o = wait([&](GitEngine::Done d) { eng.cherryPick(rev(repo, "side~1"), GitSource::Button, d); });
    check("cherry-pick", o.ok && exists(repo, "side.txt"), describe(o));
    u = undo(eng, o);
    check("undo cherry-pick", u.ok && rev(repo, "HEAD") == preRevert && !exists(repo, "side.txt"),
          describe(u));

    std::printf("== remote branch delete + undo; remote remove + undo ==\n");
    git(repo, {"push", "-q", "origin", "side"});
    git(repo, {"fetch", "-q", "origin"});
    const QString sideTip = rev(repo, "side");
    o = wait(
        [&](GitEngine::Done d) { eng.deleteRemoteBranch("origin", "side", GitSource::Button, d); });
    check("delete branch on the server", o.ok && rev(remote, "refs/heads/side").isEmpty(),
          describe(o));
    u = undo(eng, o);
    check("undo: branch is back on the server", u.ok && rev(remote, "refs/heads/side") == sideTip,
          describe(u));
    git(repo, {"fetch", "-q", "origin"});
    const QString trackingMain = rev(repo, "refs/remotes/origin/main");
    // origin/HEAD follows a branch (as after a clone); Undo must keep that.
    git(repo, {"symbolic-ref", "refs/remotes/origin/HEAD", "refs/remotes/origin/main"});
    o = wait([&](GitEngine::Done d) { eng.remoteRemove("origin", GitSource::Button, d); });
    check("remote remove",
          o.ok && git(repo, {"remote"}).out.isEmpty() &&
              rev(repo, "refs/remotes/origin/main").isEmpty(),
          describe(o));
    u = undo(eng, o);
    check("undo remote remove: url, tracking refs and upstream link back",
          u.ok && git(repo, {"remote", "get-url", "origin"}).out == remote &&
              rev(repo, "refs/remotes/origin/main") == trackingMain &&
              git(repo, {"config", "branch.main.remote"}).out == "origin",
          describe(u));
    check("undo remote remove: origin/HEAD follows origin/main again, not a fixed commit",
          git(repo, {"symbolic-ref", "-q", "refs/remotes/origin/HEAD"}).out ==
              "refs/remotes/origin/main",
          git(repo, {"show-ref", "refs/remotes/origin/HEAD"}).out);

    std::printf("== history rewrite ==\n");
    git(repo, {"checkout", "-q", "-b", "rw"});
    QStringList cs;
    for (int i = 1; i <= 4; ++i) {
        put(repo, QString("rw%1 ü.txt").arg(i), QByteArray::number(i) + "\n");
        git(repo, {"add", "-A"});
        git(repo, {"commit", "-q", "-m", QString("c%1").arg(i)});
        cs << rev(repo, "HEAD");
    }
    const QString rwTip = rev(repo, "HEAD");
    put(repo, spaced, "uncommitted during rewrite\n");
    QVector<GitRewriteStep> steps{{GitRewriteStep::Pick, cs[0], {}},
                                  {GitRewriteStep::Reword, cs[1], QString::fromUtf8("c2 नया संदेश")},
                                  {GitRewriteStep::Pick, cs[2], "c3+c4 combined"},
                                  {GitRewriteStep::Squash, cs[3], {}}};
    GitOutcome rw =
        wait([&](GitEngine::Done d) { eng.rewrite(steps, false, GitSource::Button, d); });
    const QString msgs = git(repo, {"log", "--format=%s", "-3"}).out;
    check("reword + squash", rw.ok && msgs == QString::fromUtf8("c3+c4 combined\nc2 नया संदेश\nc1"),
          describe(rw) + "\n" + msgs);
    check("autostash kept the uncommitted change",
          get(repo, spaced) == "uncommitted during rewrite\n");
    check("squashed commit has both files",
          exists(repo, "rw4 ü.txt") && rev(repo, "HEAD~3") == rev(repo, cs[0] + "^"));
    u = undo(eng, rw);
    check("UNDO REWRITE: history back at the backup", u.ok && rev(repo, "HEAD") == rwTip,
          describe(u) + "\n" + git(repo, {"log", "--oneline", "-5"}).out);
    check("undo rewrite kept the uncommitted change",
          get(repo, spaced) == "uncommitted during rewrite\n");
    git(repo, {"checkout", "-q", "--", spaced});
    // Reorder + drop.
    steps = {{GitRewriteStep::Pick, cs[0], {}},
             {GitRewriteStep::Pick, cs[2], {}},
             {GitRewriteStep::Drop, cs[1], {}},
             {GitRewriteStep::Pick, cs[3], {}}};
    rw = wait([&](GitEngine::Done d) { eng.rewrite(steps, false, GitSource::Button, d); });
    check("reorder + drop",
          rw.ok && git(repo, {"log", "--format=%s", "-3"}).out == "c4\nc3\nc1" &&
              !exists(repo, "rw2 ü.txt"),
          describe(rw) + "\n" + git(repo, {"log", "--format=%s", "-4"}).out);
    u = undo(eng, rw);
    check("undo reorder + drop", u.ok && rev(repo, "HEAD") == rwTip && exists(repo, "rw2 ü.txt"),
          describe(u));
    // Split.
    put(repo, "split a.txt", "a\n");
    put(repo, "split b.txt", "b\n");
    git(repo, {"add", "-A"});
    git(repo, {"commit", "-q", "-m", "two things"});
    const QString splitTip = rev(repo, "HEAD");
    rw = wait([&](GitEngine::Done d) {
        eng.rewrite({{GitRewriteStep::Split, splitTip, {}}}, false, GitSource::Button, d);
    });
    st = statusOf(eng);
    check("split stops with the commit's changes unstaged",
          rw.ok && st.state == "rebasing" && entryFor(st, "split a.txt") &&
              entryFor(st, "split a.txt")->unstaged() && !entryFor(st, "split a.txt")->staged(),
          describe(rw) + "\n" + porcelain(repo));
    git(repo, {"add", "split a.txt"});
    git(repo, {"commit", "-q", "-m", "thing a"});
    git(repo, {"add", "split b.txt"});
    git(repo, {"commit", "-q", "-m", "thing b"});
    cont = wait([&](GitEngine::Done d) { eng.continueOperation(GitSource::Button, d); });
    check("continue after split",
          cont.ok && statusOf(eng).state.isEmpty() &&
              git(repo, {"log", "--format=%s", "-2"}).out == "thing b\nthing a",
          describe(cont));
    u = undo(eng, cont);
    check("undo split (one undo for the whole rewrite)", u.ok && rev(repo, "HEAD") == splitTip,
          describe(u));
    // Conflicting reorder.
    put(repo, "same.txt", "1\n");
    git(repo, {"add", "-A"});
    git(repo, {"commit", "-q", "-m", "s1"});
    put(repo, "same.txt", "2\n");
    git(repo, {"commit", "-q", "-am", "s2"});
    const QString conflictTip = rev(repo, "HEAD");
    rw = wait([&](GitEngine::Done d) {
        eng.rewrite({{GitRewriteStep::Pick, rev(repo, "HEAD"), {}},
                     {GitRewriteStep::Pick, rev(repo, "HEAD~1"), {}}},
                    false, GitSource::Button, d);
    });
    check("conflicting reorder stops in a rebase",
          !rw.ok && rw.errorKind == GitErrorKind::Conflict && statusOf(eng).state == "rebasing",
          describe(rw));
    u = undo(eng, rw);
    check("undo aborts the rebase and restores history",
          u.ok && statusOf(eng).state.isEmpty() && rev(repo, "HEAD") == conflictTip, describe(u));
    // Commits on a remote.
    git(repo, {"checkout", "-q", "main"});
    const QString mainTip = rev(repo, "HEAD");
    git(repo, {"push", "-q", "origin", "main"});
    rw = wait([&](GitEngine::Done d) {
        eng.rewrite({{GitRewriteStep::Reword, mainTip, "changed"}}, false, GitSource::Button, d);
    });
    check("rewrite of pushed commits needs confirm (needsForce)",
          !rw.ok && rw.errorKind == GitErrorKind::NeedsConfirm && rev(repo, "HEAD") == mainTip,
          describe(rw));
    rw = wait([&](GitEngine::Done d) {
        eng.rewrite({{GitRewriteStep::Reword, mainTip, "changed"}}, true, GitSource::Button, d);
    });
    check("rewrite with allowPushed reports needs_force",
          rw.ok && rw.data.value("needs_force").toBool() &&
              git(repo, {"log", "-1", "--format=%s"}).out == "changed",
          describe(rw));
    u = undo(eng, rw);
    check("undo pushed rewrite (local only)", u.ok && rev(repo, "HEAD") == mainTip, describe(u));

    std::printf("== terminal commands recorded from ref snapshots ==\n");
    {
        bool done = false;
        eng.refresh();
        eng.snapshotRefs([&](const GitRefSnapshot &) { done = true; });
        waitFor([&] { return done; });
        put(repo, "term.txt", "from terminal\n");
        git(repo, {"add", "term.txt"});
        git(repo, {"commit", "-q", "-m", "terminal commit"});
        QString id;
        bool got = false;
        eng.noteExternalCommand("git commit -m 'terminal commit'", 0, "", GitSource::Terminal,
                                [&](const QString &i) {
                                    id = i;
                                    got = true;
                                });
        waitFor([&] { return got; });
        const GitActivityEntry *e = eng.activity().find(id);
        check("terminal commit recorded with refs before/after",
              e && e->source == GitSource::Terminal && e->canUndo() && !e->refChanges.isEmpty());
        GitOutcome tu =
            wait([&](GitEngine::Done d) { eng.undo(id, {}, false, GitSource::Button, d); });
        check("undo terminal commit", tu.ok && rev(repo, "HEAD") == mainTip, describe(tu));
        git(repo, {"reset", "-q", "--hard"});
        QFile::remove(repo + "/term.txt");
        git(repo, {"checkout", "-q", "-b", "from-term"});
        got = false;
        eng.noteExternalCommand("git checkout -b from-term", 0, "", GitSource::Terminal,
                                [&](const QString &i) {
                                    id = i;
                                    got = true;
                                });
        waitFor([&] { return got; });
        tu = wait([&](GitEngine::Done d) { eng.undo(id, {}, false, GitSource::Button, d); });
        check("undo terminal checkout -b: back on main, branch gone",
              tu.ok && git(repo, {"branch", "--show-current"}).out == "main" &&
                  rev(repo, "refs/heads/from-term").isEmpty(),
              describe(tu));
        got = false;
        eng.noteExternalCommand("ls", 0, "", GitSource::Terminal, [&](const QString &i) {
            id = i;
            got = true;
        });
        waitFor([&] { return got; });
        check("a non-git command that changed nothing is not logged", id.isEmpty());
    }

    std::printf("== identity and credential helper ==\n");
    o = wait([&](GitEngine::Done d) {
        eng.setIdentity(QString::fromUtf8("नया नाम"), "new@example.invalid", true,
                        GitSource::Button, d);
    });
    check("set global identity",
          o.ok &&
              git(repo, {"config", "--global", "user.name"}).out == QString::fromUtf8("नया नाम"),
          describe(o));
    u = undo(eng, o);
    check("undo identity",
          u.ok && git(repo, {"config", "--global", "user.name"}).out == "Test User", describe(u));
    o = wait([&](GitEngine::Done d) { eng.setupCredentialHelper(GitSource::Button, d); });
    check("credential helper set to the platform helper",
          o.ok && git(repo, {"config", "--global", "credential.helper"}).out ==
                      GitEngine::platformCredentialHelper(),
          describe(o));
    u = undo(eng, o);
    check("undo credential helper",
          u.ok && !git(repo, {"config", "--global", "credential.helper"}).ok, describe(u));

    std::printf("== sign-in needed: fails fast, never prompts ==\n");
    {
        QTcpServer server;
        server.listen(QHostAddress::LocalHost);
        QObject::connect(&server, &QTcpServer::newConnection, [&]() {
            while (QTcpSocket *s = server.nextPendingConnection()) {
                QObject::connect(s, &QTcpSocket::readyRead, s, [s]() {
                    const QByteArray req = s->readAll();
                    Q_UNUSED(req);
                    s->write("HTTP/1.1 401 Unauthorized\r\nWWW-Authenticate: Basic realm=\"t\"\r\n"
                             "Content-Length: 0\r\nConnection: close\r\n\r\n");
                    s->flush();
                    s->disconnectFromHost();
                });
                QObject::connect(s, &QTcpSocket::disconnected, s, &QObject::deleteLater);
            }
        });
        const QString url = QString("http://127.0.0.1:%1/repo.git").arg(server.serverPort());
        QElapsedTimer t;
        t.start();
        GitOutcome so = wait([&](GitEngine::Done d) { eng.testRemote(url, d); });
        check("401 -> needs_sign_in", !so.ok && so.errorKind == GitErrorKind::NeedsSignIn,
              describe(so));
        check("and it did not hang", t.elapsed() < 30000, QString::number(t.elapsed()));
        check("connection refused -> network",
              GitEngine::errorKindForOutput("fatal: unable to access 'x': Failed to connect to "
                                            "127.0.0.1 port 1: Connection refused") ==
                  GitErrorKind::Network);
        check("ssh publickey -> needs_sign_in",
              GitEngine::errorKindForOutput("git@github.com: Permission denied (publickey).") ==
                  GitErrorKind::NeedsSignIn);
        check("rejected push -> refused",
              GitEngine::errorKindForOutput(" ! [rejected]        main -> main (fetch first)") ==
                  GitErrorKind::Refused);
    }

    std::printf("== porcelain v2 parser ==\n");
    {
        const QByteArray raw = QByteArray("# branch.oid 1234", 17) + '\0' + "# branch.head main" +
                               '\0' + "# branch.upstream origin/main" + '\0' + "# branch.ab +2 -1" +
                               '\0' + "1 .M N... 100644 100644 100644 aaa bbb " +
                               QString::fromUtf8("नाम with space.txt").toUtf8() + '\0' +
                               "2 R. N... 100644 100644 100644 aaa bbb R100 new name.txt" + '\0' +
                               "old name.txt" + '\0' +
                               "u UU N... 100644 100644 100644 100644 a b c conf.txt" + '\0' +
                               "? untracked dir/f.txt" + '\0';
        const GitStatus ps = GitStatus::parsePorcelainV2(raw);
        check("parser: branch/upstream/ahead/behind", ps.branch == "main" &&
                                                          ps.upstream == "origin/main" &&
                                                          ps.ahead == 2 && ps.behind == 1);
        check("parser: entries",
              ps.entries.size() == 4 &&
                  ps.entries[0].path == QString::fromUtf8("नाम with space.txt") &&
                  ps.entries[1].origPath == "old name.txt" &&
                  ps.entries[1].path == "new name.txt" && ps.entries[2].conflicted &&
                  ps.entries[3].untracked && ps.entries[3].path == "untracked dir/f.txt");
    }

    std::printf("== activity log: persistence, reload, corrupt line, cap ==\n");
    {
        const int n = eng.activity().entries().size();
        GitActivityLog reloaded(activityFile);
        check("log file exists", QFileInfo::exists(activityFile), activityFile);
        check("reload has every entry", reloaded.load() && reloaded.entries().size() == n,
              QString("%1 vs %2").arg(reloaded.entries().size()).arg(n));
        bool sameFlags = reloaded.entries().size() == n;
        for (int i = 0; sameFlags && i < n; ++i) {
            const GitActivityEntry &a = eng.activity().entries().at(i);
            const GitActivityEntry &b = reloaded.entries().at(i);
            sameFlags = a.id == b.id && a.undone == b.undone && a.undoKind == b.undoKind &&
                        a.title == b.title && a.commands.size() == b.commands.size();
        }
        check("reloaded entries keep ids, titles, undo and undone flags", sameFlags);
        {
            QFile f(activityFile);
            f.open(QIODevice::Append);
            f.write("{this is not json\n");
            f.write("{\"type\":\"entry\"}\n");
        }
        GitActivityLog withJunk(activityFile);
        check("corrupt lines are skipped",
              withJunk.load() && withJunk.entries().size() == n && withJunk.corruptLines() == 2,
              QString::number(withJunk.corruptLines()));
        // A second engine on the same repo sees the same history.
        GitEngine second(repo);
        bool ok2 = false;
        second.whenOpen([&](bool, const QString &) { ok2 = true; });
        waitFor([&] { return ok2; });
        check("a new engine loads the log", second.activity().entries().size() == n);
        check("and can still undo an entry from it", second.activity().find(o.entryId) != nullptr);

        const QString capFile = base + "/cap/activity.jsonl";
        GitActivityLog cap(capFile);
        for (int i = 0; i < 1300; ++i) {
            GitActivityEntry e;
            e.id = QString("id-%1").arg(i, 5, 10, QChar('0'));
            // Older than the 14 days kept whatever the count.
            e.time = QDateTime::currentDateTimeUtc().addDays(-30);
            e.title = "x";
            cap.append(e);
        }
        GitActivityLog capRe(capFile);
        capRe.load();
        int fileLines = 0;
        {
            QFile f(capFile);
            f.open(QIODevice::ReadOnly);
            fileLines = f.readAll().count('\n');
        }
        check("cap keeps the newest 1000",
              cap.entries().size() == 1000 && capRe.entries().size() == 1000 &&
                  capRe.entries().last().id == "id-01299" &&
                  capRe.entries().first().id == "id-00300",
              QString("%1 %2")
                  .arg(capRe.entries().size())
                  .arg(capRe.entries().isEmpty() ? "" : capRe.entries().first().id));
        check("file is compacted (<= 1200 lines)", fileLines <= 1200, QString::number(fileLines));

        // The last 14 days stay, past the 1000 cap: what Undo restores
        // after a Discard is there at least that long.
        GitActivityLog recent(base + "/cap/recent.jsonl");
        for (int i = 0; i < 1100; ++i) {
            GitActivityEntry e;
            e.id = QString("r-%1").arg(i, 5, 10, QChar('0'));
            e.time = QDateTime::currentDateTimeUtc().addDays(i < 50 ? -20 : -13);
            e.title = "x";
            recent.append(e);
        }
        const QStringList dropped = recent.takeDroppedIds();
        check("past the cap, only entries older than 14 days are dropped",
              recent.entries().size() == 1050 && recent.entries().first().id == "r-00050" &&
                  dropped.size() == 50 && dropped.first() == "r-00000",
              QString("%1 kept, %2 dropped").arg(recent.entries().size()).arg(dropped.size()));
    }

    std::printf("== init, restore a version, commit details, file at a revision, cancel ==\n");
    {
        const QString plainDir = base + "/plain folder ü";
        QDir().mkpath(plainDir);
        put(plainDir, "notes.txt", "one\n");
        // An engine on a folder that isn't a repository can still init it.
        GitEngine boot(plainDir);
        bool bootDone = false, bootOk = true;
        boot.whenOpen([&](bool ok, const QString &) {
            bootDone = true;
            bootOk = ok;
        });
        waitFor([&] { return bootDone; });
        check("an engine on a plain folder does not open", !bootOk);
        GitOutcome in = wait([&](GitEngine::Done d) { boot.init(plainDir, GitSource::Button, d); });
        check("init turns versions on", in.ok && QFileInfo::exists(plainDir + "/.git"), describe(in));
        check("init reports the new root",
              QFileInfo(in.data.value("root").toString()).canonicalFilePath() ==
                  QFileInfo(plainDir).canonicalFilePath(),
              in.data.value("root").toString());
        check("init is logged in the new repository",
              get(plainDir, ".git/notepatra/activity.jsonl").contains("\"init\""));
        check("init says how to turn it off (no silent undo)",
              !in.entry.canUndo() && in.entry.undoUnavailable.contains(".git"));
        GitOutcome again =
            wait([&](GitEngine::Done d) { boot.init(plainDir, GitSource::Button, d); });
        check("init twice is refused", !again.ok && again.errorKind == "refused", describe(again));

        GitEngine pe(plainDir);
        bool peOpen = false;
        pe.whenOpen([&](bool, const QString &) { peOpen = true; });
        waitFor([&] { return peOpen; });
        check("the new repository opens", pe.isOpen(), pe.openError());
        wait([&](GitEngine::Done d) { pe.stageAll(GitSource::Button, d); });
        GitOutcome v1 = wait([&](GitEngine::Done d) { pe.commit("v1", false, GitSource::Button, d); });
        const QString v1oid = v1.data.value("oid").toString();
        put(plainDir, "notes.txt", "two\n");
        put(plainDir, "added later.txt", "new\n");
        wait([&](GitEngine::Done d) { pe.stageAll(GitSource::Button, d); });
        GitOutcome v2 = wait([&](GitEngine::Done d) { pe.commit("v2", false, GitSource::Button, d); });
        check("two versions saved", v1.ok && v2.ok, describe(v2));

        // Commit details: message, files with +/- and status.
        auto detailsDone = std::make_shared<bool>(false);
        auto details = std::make_shared<GitCommitDetails>();
        pe.commitDetails(v2.data.value("oid").toString(), [=](const GitCommitDetails &d) {
            *details = d;
            *detailsDone = true;
        });
        waitFor([&] { return *detailsDone; });
        int added = -1, removed = -1;
        QChar newStatus;
        for (const GitFileChange &f : details->files) {
            if (f.path == "notes.txt") {
                added = f.added;
                removed = f.removed;
            }
            if (f.path == "added later.txt")
                newStatus = f.status;
        }
        check("commit details: message and parent", details->message == "v2" &&
                                                        details->parents.size() == 1,
              details->message + " " + details->error);
        check("commit details: +1 -1 on the edited file, A on the new one",
              details->files.size() == 2 && added == 1 && removed == 1 && newStatus == 'A',
              QString("%1 files, +%2 -%3").arg(details->files.size()).arg(added).arg(removed));
        auto rootDone = std::make_shared<bool>(false);
        auto rootDetails = std::make_shared<GitCommitDetails>();
        pe.commitDetails(v1oid, [=](const GitCommitDetails &d) {
            *rootDetails = d;
            *rootDone = true;
        });
        waitFor([&] { return *rootDone; });
        check("commit details of the first commit list its files",
              rootDetails->files.size() == 1 && rootDetails->files.first().status == 'A',
              rootDetails->error);

        // File bytes at a revision and in the working tree.
        auto fileDone = std::make_shared<int>(0);
        auto oldBytes = std::make_shared<QByteArray>();
        auto workBytes = std::make_shared<QByteArray>();
        auto missingErr = std::make_shared<QString>();
        pe.fileAt(v1oid, "notes.txt", [=](const QByteArray &b, const QString &) {
            *oldBytes = b;
            ++*fileDone;
        });
        pe.fileAt(QString(), "notes.txt", [=](const QByteArray &b, const QString &) {
            *workBytes = b;
            ++*fileDone;
        });
        pe.fileAt(v1oid, "added later.txt", [=](const QByteArray &, const QString &e) {
            *missingErr = e;
            ++*fileDone;
        });
        waitFor([&] { return *fileDone == 3; });
        check("fileAt reads an old version", *oldBytes == "one\n", QString::fromUtf8(*oldBytes));
        check("fileAt with no revision reads the working tree", *workBytes == "two\n");
        check("fileAt says when the file isn't in that version", !missingErr->isEmpty());

        // Restore: uncommitted work is saved first, then v1's files come back.
        put(plainDir, "notes.txt", "uncommitted three\n");
        const QString tipBefore = rev(plainDir, "HEAD");
        GitOutcome rs = wait([&](GitEngine::Done d) {
            pe.restoreVersion(v1oid, "Restore v1", GitSource::Button, d);
        });
        check("restore a version", rs.ok, describe(rs));
        check("restored files match the old version",
              get(plainDir, "notes.txt") == "one\n" && !exists(plainDir, "added later.txt"));
        check("restore is a new version on top (history kept)",
              git(plainDir, {"log", "-1", "--format=%s"}).out == "Restore v1" &&
                  git(plainDir, {"rev-list", "--count", "HEAD"}).out == "4",
              git(plainDir, {"log", "--format=%s"}).out);
        check("the uncommitted work was saved as a version first",
              git(plainDir, {"show", "HEAD~1:notes.txt"}).out == "uncommitted three");
        check("working tree is clean after restore", porcelain(plainDir).isEmpty(),
              porcelain(plainDir));
        GitOutcome ru = undo(pe, rs);
        check("undo restore brings back the files as they were before",
              ru.ok && get(plainDir, "notes.txt") == "uncommitted three\n" &&
                  get(plainDir, "added later.txt") == "new\n",
              describe(ru));
        check("undo restore goes back to before it, work uncommitted again; the saved "
              "version is kept for safety",
              rev(plainDir, "HEAD") == tipBefore && porcelain(plainDir).trimmed() == "M notes.txt" &&
                  git(plainDir, {"log", "--all", "--format=%s"}).out.contains("Saved before"),
              porcelain(plainDir) + "\n" + git(plainDir, {"log", "-2", "--format=%s"}).out);

        // Cancel: a network command that would hang 30 s stops at once.
        git(plainDir, {"remote", "add", "slow", "ssh://example.invalid/repo.git"});
        git(plainDir, {"config", "core.sshCommand", "sleep 30 #"});
        QElapsedTimer ct;
        ct.start();
        auto fetchDone = std::make_shared<bool>(false);
        auto fetchOut = std::make_shared<GitOutcome>();
        pe.fetchAll(GitSource::Button, [=](const GitOutcome &o) {
            *fetchOut = o;
            *fetchDone = true;
        });
        QTimer::singleShot(800, &pe, [&pe] { pe.cancelRunning(); });
        waitFor([&] { return *fetchDone; }, 40000);
        check("cancelRunning stops a hanging fetch quickly",
              *fetchDone && fetchOut->errorKind == "cancelled" && ct.elapsed() < 15000,
              describe(*fetchOut) + QString(" after %1 ms").arg(ct.elapsed()));
        put(plainDir, "after cancel.txt", "x\n");
        GitOutcome after = wait([&](GitEngine::Done d) { pe.stageAll(GitSource::Button, d); });
        check("the next action is not cancelled", after.ok, describe(after));
        git(plainDir, {"config", "--unset", "core.sshCommand"});
    }

    std::printf("== destroying an engine with queued work does not hang ==\n");
    {
        QElapsedTimer t;
        t.start();
        {
            GitEngine doomed(repo);
            for (int i = 0; i < 20; ++i)
                doomed.status([](const GitStatus &) {});
        }
        check("teardown with 20 queued jobs is quick", t.elapsed() < 20000,
              QString::number(t.elapsed()));
    }

    std::printf("== one shared engine per repository ==\n");
    {
        GitEngineRegistry *reg = GitEngineRegistry::instance();
        const QString sub = repo + "/sub folder";
        QDir().mkpath(sub);
        GitEngine *a = nullptr, *b = nullptr, *c = nullptr;
        QString errNone;
        bool gotA = false, gotB = false, gotNone = false;
        // Two folders of the same repository asked for at once.
        reg->engineFor(repo, [&](GitEngine *e, const QString &) { a = e; gotA = true; });
        reg->engineFor(sub, [&](GitEngine *e, const QString &) { b = e; gotB = true; });
        waitFor([&] { return gotA && gotB; });
        check("registry opens the repository", a != nullptr);
        check("both folders of one repository share one engine", a && a == b);
        bool gotC = false;
        reg->engineFor(sub, [&](GitEngine *e, const QString &) { c = e; gotC = true; });
        check("an open repository is answered at once", gotC && c == a);
        check("findOpen finds it by a path inside", reg->findOpen(sub + "/x.txt") == a);
        const QString outside = base + "/not a repo";
        QDir().mkpath(outside);
        GitEngine *none = reinterpret_cast<GitEngine *>(1);
        reg->engineFor(outside, [&](GitEngine *e, const QString &err) {
            none = e;
            errNone = err;
            gotNone = true;
        });
        waitFor([&] { return gotNone; });
        check("a folder outside any repository gets no engine and a reason",
              none == nullptr && !errNone.isEmpty(), errNone);
        check("findOpen is null outside", reg->findOpen(outside) == nullptr);
        // A repository nested in the open one is a repository of its own.
        const QString nested = repo + "/nested repo";
        QDir().mkpath(nested);
        git(nested, {"init", "-q"});
        check("findOpen doesn't answer a nested repository's path with the outer engine",
              reg->findOpen(nested + "/n.txt") == nullptr);
        GitEngine *n = nullptr;
        bool gotN = false;
        reg->engineFor(nested, [&](GitEngine *e, const QString &) {
            n = e;
            gotN = true;
        });
        waitFor([&] { return gotN; });
        check("a nested repository gets its own engine",
              n && n != a &&
                  QFileInfo(n->root()).canonicalFilePath() ==
                      QFileInfo(nested).canonicalFilePath(),
              n ? n->root() : QString("no engine"));
        check("... which findOpen then answers", n && reg->findOpen(nested + "/n.txt") == n);
        reg->closeAll();
        check("closeAll forgets every engine", reg->findOpen(sub) == nullptr);
    }

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
