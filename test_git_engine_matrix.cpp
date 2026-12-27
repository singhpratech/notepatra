// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_git_engine_matrix: the Git tool engine on repositories as people
// really have them. Each scenario below is built fresh for every action;
// the action runs through the engine with local changes present (a modified
// file, a staged change, an untracked file, an ignored one), then its Undo.
// Every action must either
//   * work, and its Undo put everything back (refs, HEAD, index, every file
//     byte for byte, stash list, local config), or
//   * refuse in words, changing nothing;
// and never leave a lock file or a repository git fsck complains about.
//
// Scenarios: a plain repository (the control); a dirty submodule (new
// commits, edits and new files inside); a submodule never initialised; Git
// LFS (when git-lfs is installed); a linked worktree (the main worktree's
// files are never touched); a shallow clone; a detached HEAD; hooks that say
// no (pre-commit, commit-msg, pre-merge-commit, pre-push, pre-rebase);
// hooks that fail after the fact (post-checkout, post-commit, post-merge,
// post-rewrite); SSH commit signing with a test key (every commit and tag the
// user asked for is signed) and a signing setup that fails; symlinks; names
// with spaces, quotes, Hindi, a leading dash, glob characters, a tab and a
// newline; a case-only rename; CRLF with core.autocrlf=true and
// .gitattributes.
//
// Opt-in, because they are big:
//   NOTEPATRA_MATRIX_BIG=1        100,000 files and 50,000 commits, with the
//                                 time every action takes;
//   NOTEPATRA_MATRIX_SELF=<repo>  a copy (git clone --no-hardlinks, its origin
//                                 removed at once) of a real repository, such
//                                 as a Notepatra checkout; the original is
//                                 only read.
// NOTEPATRA_MATRIX_ONLY=a,b       run only scenarios whose name contains a or b
// NOTEPATRA_MATRIX_ACTIONS=x,y    run only actions whose name contains x or y
// NOTEPATRA_MATRIX_VERBOSE=1      print every passing check, and every message

#include "src/git_engine.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QDirIterator>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QProcess>
#include <QProcessEnvironment>
#include <QSet>
#include <QStandardPaths>
#include <QTemporaryDir>

#include <algorithm>
#include <cstdio>
#include <functional>
#include <memory>
#include "test_env.h"

static int g_pass = 0, g_fail = 0;
static bool g_verbose = false;

static void check(const QString &what, bool ok, const QString &detail = QString()) {
    if (ok) {
        ++g_pass;
        if (g_verbose)
            std::printf("  [PASS] %s\n", qPrintable(what));
        return;
    }
    ++g_fail;
    std::printf("  [FAIL] %s\n", qPrintable(what));
    if (!detail.isEmpty())
        std::printf("         %s\n", qPrintable(detail.left(3000)));
    std::fflush(stdout);
}

static void skip(const QString &what, const QString &why) {
    std::printf("  SKIP [%s]: %s\n", qPrintable(what), qPrintable(why));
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
    QByteArray raw;
    QString out, err;
};

static Sh run(const QString &dir, const QString &prog, const QStringList &args,
              const QByteArray &input = {}, int ms = 300000) {
    QProcess p;
    p.setWorkingDirectory(dir);
    p.start(prog, args);
    Sh s;
    if (!p.waitForStarted(10000))
        return s;
    if (!input.isEmpty()) {
        p.write(input);
        p.waitForBytesWritten(ms);
    }
    p.closeWriteChannel();
    p.waitForFinished(ms);
    s.raw = p.readAllStandardOutput();
    s.out = QString::fromUtf8(s.raw).trimmed();
    s.err = QString::fromUtf8(p.readAllStandardError()).trimmed();
    s.ok = p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
    return s;
}

static Sh git(const QString &dir, const QStringList &args, const QByteArray &input = {}) {
    return run(dir, "git", QStringList{"-c", "core.quotePath=false"} + args, input);
}

static QString rev(const QString &repo, const QString &r) {
    return git(repo, {"rev-parse", "-q", "--verify", r + "^{commit}"}).out;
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

static bool posix() {
#ifdef Q_OS_WIN
    return false;
#else
    return true;
#endif
}

static bool have(const QString &tool) {
    return !QStandardPaths::findExecutable(tool).isEmpty();
}

// Every file under the working tree (not .git, not a submodule's .git
// file), with a symlink as its target, a file as a hash of its bytes.
static QStringList fileLines(const QString &root) {
    QStringList out;
    std::function<void(const QString &)> walk = [&](const QString &d) {
        for (const QFileInfo &fi : QDir(d).entryInfoList(QDir::AllEntries | QDir::Hidden |
                                                         QDir::System | QDir::NoDotAndDotDot)) {
            if (fi.fileName() == ".git")
                continue;
            const QString rel = QDir(root).relativeFilePath(fi.absoluteFilePath());
            if (fi.isSymLink())
                out << "file " + rel + " -> " + fi.symLinkTarget();
            else if (fi.isDir())
                walk(fi.absoluteFilePath());
            else
                out << "file " + rel + " " + blobId(slurp(fi.absoluteFilePath())).left(12) +
                           (fi.isExecutable() ? " x" : "");
        }
    };
    walk(root);
    std::sort(out.begin(), out.end());
    return out;
}

static QString gitDirOf(const QString &repo) {
    return git(repo, {"rev-parse", "--absolute-git-dir"}).out;
}

static QString commonDirOf(const QString &repo) {
    const QString c = git(repo, {"rev-parse", "--git-common-dir"}).out;
    return QDir::isAbsolutePath(c) ? QDir::cleanPath(c) : QDir::cleanPath(repo + "/" + c);
}

static QString opInProgress(const QString &repo) {
    const QString g = gitDirOf(repo) + "/";
    QStringList ops;
    for (const char *f : {"MERGE_HEAD", "CHERRY_PICK_HEAD", "REVERT_HEAD", "BISECT_LOG",
                          "rebase-merge", "rebase-apply", "sequencer"})
        if (QFileInfo::exists(g + QLatin1String(f)))
            ops << QLatin1String(f);
    return ops.join(',');
}

// "My repository": refs (not the engine's undo refs), HEAD, the index, the
// files, the stash list, the local config, the operation in progress.
struct State {
    QStringList lines;
};

static State capture(const QString &repo) {
    State s;
    for (const QString &l : git(repo, {"for-each-ref", "--format=%(refname) %(objectname)"})
                                .out.split('\n', Qt::SkipEmptyParts))
        if (!l.startsWith("refs/notepatra/"))
            s.lines << "ref " + l;
    s.lines << "HEAD " + git(repo, {"symbolic-ref", "-q", "HEAD"}).out + " " +
                   git(repo, {"rev-parse", "-q", "--verify", "HEAD"}).out;
    for (const QByteArray &l : git(repo, {"ls-files", "-s", "-z"}).raw.split('\0'))
        if (!l.isEmpty())
            s.lines << "index " + QString::fromUtf8(l);
    s.lines << fileLines(repo);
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

static QStringList only(const QStringList &lines, const QString &prefix) {
    QStringList out;
    for (const QString &l : lines)
        if (l.startsWith(prefix))
            out << l;
    return out;
}

// Lock files left behind (index.lock, HEAD.lock, a ref's .lock).
static QStringList locksLeft(const QString &repo) {
    QStringList out;
    for (const QString &dir : {gitDirOf(repo), commonDirOf(repo)}) {
        QDirIterator it(dir, {"*.lock"}, QDir::Files | QDir::Hidden, QDirIterator::Subdirectories);
        while (it.hasNext()) {
            const QString p = it.next();
            if (!p.contains("/notepatra/") && !out.contains(p))
                out << p;
        }
    }
    return out;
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
    return (f.out + "\n" + f.err).left(600);
}

static GitOutcome runAndWait(const std::function<void(GitEngine::Done)> &start, int ms = 300000) {
    auto done = std::make_shared<bool>(false);
    auto out = std::make_shared<GitOutcome>();
    start([done, out](const GitOutcome &o) {
        *out = o;
        *done = true;
    });
    if (!waitFor([done] { return *done; }, ms)) {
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
    waitFor([&] { return done; }, 300000);
    return ok;
}

static void settle(GitEngine &e) {
    bool done = false;
    e.status([&](const GitStatus &) { done = true; });
    waitFor([&] { return done; }, 300000);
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

static bool wanted(const QString &name, const char *env) {
    const QString w = qEnvironmentVariable(env);
    if (w.isEmpty())
        return true;
    for (const QString &x : w.split(',', Qt::SkipEmptyParts))
        if (name.contains(x.trimmed()))
            return true;
    return false;
}

// ── Building blocks ────────────────────────────────────────────────────

static const GitSource kSrc = GitSource::Button;

// The common shape: main has c1 (a, b, dir/c) and c2 (a changed); side
// starts at c1 with s.txt. Both are on the bare server, with upstreams. An
// ignored file and folder are there too.
static void standardHistory(const QString &repo, const QString &server) {
    git(QFileInfo(server).absolutePath(), {"init", "-q", "--bare", server});
    QDir().mkpath(repo);
    git(repo, {"init", "-q"});
    put(repo + "/.gitignore", "*.log\nbuild/\n");
    put(repo + "/a.txt", "a one\nshared\n");
    put(repo + "/b.txt", "b one\n");
    put(repo + "/dir/c.txt", "c one\n");
    git(repo, {"add", "-A"});
    git(repo, {"commit", "-q", "-m", "c1"});
    git(repo, {"branch", "side"});
    put(repo + "/a.txt", "a two\nshared\n");
    git(repo, {"commit", "-q", "-am", "c2"});
    git(repo, {"checkout", "-q", "side"});
    put(repo + "/s.txt", "side\n");
    git(repo, {"add", "s.txt"});
    git(repo, {"commit", "-q", "-m", "s1"});
    git(repo, {"checkout", "-q", "main"});
    git(repo, {"remote", "add", "origin", server});
    git(repo, {"push", "-q", "-u", "origin", "main", "side"});
    put(repo + "/debug.log", "ignored\n");
    put(repo + "/build/out.bin", QByteArray(512, 'b'));
}

// Local changes: an edit, a staged edit, a new file.
static void localChanges(const QString &repo, const QString &file = "b.txt") {
    put(repo + "/" + file, slurp(repo + "/" + file) + "local edit\n");
    put(repo + "/dir/c.txt", "c staged\n");
    git(repo, {"add", "--", "dir/c.txt"});
    put(repo + "/u.txt", "untracked\n");
}

struct Scenario {
    QString name;
    QString skip; // why it can't run here
    // Builds the repository in an empty folder; returns the path to open.
    std::function<QString(const QString &dir)> build;
    QString file = "b.txt"; // has a local edit
    QString branch = "side";
    // Lines (prefixes) that must stay exactly as they were through the
    // action itself, not only after its Undo (a submodule's files).
    QStringList untouched;
    // Another worktree whose files must never change (a linked worktree's
    // main one).
    std::function<QString(const QString &dir)> watch;
    // Commits and tags the user asked for must be signed.
    bool signedCommits = false;
};

struct Action {
    QString name;
    std::function<void(GitEngine &, const QString &repo, const Scenario &, GitEngine::Done)> start;
    std::function<void(const QString &repo, const QString &dir)> prep;
    QStringList ignoreAfterUndo; // capture prefixes Undo needn't put back
    QStringList ignoreOnRefusal; // and a refusal may change (a pull's download)
    bool commits = false;        // makes a commit the user asked for
    bool tags = false;           // makes an annotated tag
    // Undo's own contract, when it isn't "everything as before" (a push is
    // undone by new commits that revert it, history kept): "" when met.
    std::function<QString(const QString &repo, const State &s0, const State &s2)> undoOracle;
};

static QList<Action> actions() {
    QList<Action> l;
    l << Action{"stage_file", [](GitEngine &e, const QString &, const Scenario &s,
                                 GitEngine::Done d) { e.stage({s.file}, kSrc, d); }};
    l << Action{"stage_all", [](GitEngine &e, const QString &, const Scenario &,
                                GitEngine::Done d) { e.stageAll(kSrc, d); }};
    l << Action{"unstage_all", [](GitEngine &e, const QString &, const Scenario &,
                                  GitEngine::Done d) { e.unstageAll(kSrc, d); }};
    l << Action{"discard_file", [](GitEngine &e, const QString &, const Scenario &s,
                                   GitEngine::Done d) { e.discard({s.file}, kSrc, d); }};
    l << Action{"discard_all", [](GitEngine &e, const QString &, const Scenario &,
                                  GitEngine::Done d) { e.discardAll(true, kSrc, d); }};
    Action commit{"commit", [](GitEngine &e, const QString &, const Scenario &, GitEngine::Done d) {
                      e.commit("matrix commit", false, kSrc, d);
                  }};
    commit.commits = true;
    l << commit;
    Action amend{"amend", [](GitEngine &e, const QString &, const Scenario &, GitEngine::Done d) {
                     e.commit("amended", true, kSrc, d);
                 }};
    amend.commits = true;
    l << amend;
    l << Action{"checkout", [](GitEngine &e, const QString &, const Scenario &s,
                               GitEngine::Done d) { e.checkout(s.branch, false, kSrc, d); }};
    l << Action{"checkout_discarding",
                [](GitEngine &e, const QString &, const Scenario &s, GitEngine::Done d) {
                    e.checkout(s.branch, true, kSrc, d);
                }};
    l << Action{"branch_create_switch",
                [](GitEngine &e, const QString &, const Scenario &, GitEngine::Done d) {
                    e.createBranch("matrix-new", QString(), true, kSrc, d);
                }};
    l << Action{"branch_rename",
                [](GitEngine &e, const QString &, const Scenario &s, GitEngine::Done d) {
                    e.renameBranch(s.branch, s.branch + "-renamed", kSrc, d);
                }};
    l << Action{"branch_delete",
                [](GitEngine &e, const QString &, const Scenario &s, GitEngine::Done d) {
                    e.deleteBranch(s.branch, true, kSrc, d);
                }};
    Action merge{"merge", [](GitEngine &e, const QString &, const Scenario &s, GitEngine::Done d) {
                     e.merge(s.branch, true, kSrc, d);
                 }};
    merge.commits = true;
    l << merge;
    Action revert{"revert", [](GitEngine &e, const QString &repo, const Scenario &,
                               GitEngine::Done d) { e.revert(rev(repo, "HEAD"), kSrc, d); }};
    revert.commits = true;
    l << revert;
    Action pick{"cherry_pick",
                [](GitEngine &e, const QString &repo, const Scenario &s, GitEngine::Done d) {
                    const QString oid = rev(repo, s.branch);
                    e.cherryPick(oid.isEmpty() ? s.branch : oid, kSrc, d);
                }};
    pick.commits = true;
    l << pick;
    for (const char *mode : {"soft", "mixed", "hard"})
        l << Action{QString("reset_%1").arg(mode),
                    [mode](GitEngine &e, const QString &, const Scenario &, GitEngine::Done d) {
                        e.resetTo("HEAD~1", mode, kSrc, d);
                    }};
    l << Action{"stash_push", [](GitEngine &e, const QString &, const Scenario &,
                                 GitEngine::Done d) { e.stashPush("matrix", true, kSrc, d); }};
    Action pop{"stash_pop", [](GitEngine &e, const QString &, const Scenario &, GitEngine::Done d) {
                   e.stashPop(0, kSrc, d);
               }};
    pop.prep = [](const QString &repo, const QString &) {
        git(repo, {"stash", "push", "-q", "-u", "-m", "made in the terminal"});
    };
    l << pop;
    Action tag{"tag_create",
               [](GitEngine &e, const QString &, const Scenario &, GitEngine::Done d) {
                   e.tagCreate("v-matrix", QString(), "annotated", kSrc, d);
               }};
    tag.tags = true;
    l << tag;
    Action restore{"restore_version",
                   [](GitEngine &e, const QString &repo, const Scenario &, GitEngine::Done d) {
                       const QString oid = rev(repo, "HEAD~1");
                       e.restoreVersion(oid.isEmpty() ? QString("HEAD~1") : oid, QString(), kSrc,
                                        d);
                   }};
    restore.commits = true;
    l << restore;
    Action reword{"rewrite_reword",
                  [](GitEngine &e, const QString &repo, const Scenario &, GitEngine::Done d) {
                      GitRewriteStep st;
                      st.op = GitRewriteStep::Reword;
                      st.oid = rev(repo, "HEAD");
                      st.message = "reworded in the matrix";
                      e.rewrite({st}, true, kSrc, d);
                  }};
    reword.commits = true;
    l << reword;
    Action push{"push", [](GitEngine &e, const QString &, const Scenario &, GitEngine::Done d) {
                    e.push(QString(), QString(), false, kSrc, d);
                }};
    push.prep = [](const QString &repo, const QString &) {
        // Something to push: a commit of its own (the local changes stay),
        // made past the scenario's hooks and signing.
        put(repo + "/pushed.txt", "to push\n");
        git(repo, {"add", "pushed.txt"});
        git(repo, {"-c", "commit.gpgsign=false", "commit", "-q", "--no-verify", "-m", "to push"});
    };
    push.ignoreAfterUndo << "ref refs/remotes/";
    // Undo (the default option) makes commits that revert the upload and
    // pushes them: the server's branch has its old files again, the local
    // branch is the server's, and the work not committed stays as it was.
    push.undoOracle = [](const QString &repo, const State &s0, const State &s2) -> QString {
        const QString branch = git(repo, {"symbolic-ref", "-q", "--short", "HEAD"}).out;
        QString old, pushed;
        const QString key = "ref refs/remotes/origin/" + branch + " ";
        const QString mine = "ref refs/heads/" + branch + " ";
        for (const QString &l : s0.lines) {
            if (l.startsWith(key))
                old = l.mid(key.size()).trimmed();
            if (l.startsWith(mine))
                pushed = l.mid(mine.size()).trimmed();
        }
        const QString now = git(repo, {"ls-remote", "origin", "refs/heads/" + branch})
                                .out.section('\t', 0, 0)
                                .trimmed();
        if (old.isEmpty()) // a new branch there: Undo deletes it, all as before
            return diffState(s0, s2, {"ref refs/remotes/"}).join("\n         ");
        if (now.isEmpty())
            return "the branch is gone from the server";
        if (rev(repo, now + "^{tree}") != rev(repo, old + "^{tree}"))
            return "the server's files aren't back: " + now + " vs " + old;
        if (rev(repo, "HEAD") != now)
            return "the local branch isn't the server's";
        QStringList ignore{"ref refs/remotes/", "ref refs/heads/" + branch + " ", "HEAD "};
        for (const QString &f : git(repo, {"diff", "--name-only", "--no-renames", old, pushed})
                                    .out.split('\n', Qt::SkipEmptyParts))
            ignore << "file " + f + " " << "file " + f + " -> ";
        QStringList d;
        for (const QString &l : diffState(s0, s2, ignore))
            if (!l.startsWith("- index ") && !l.startsWith("+ index "))
                d << l;
        // The staging of the work not committed: the same entries, but the
        // reverted paths now at the old version.
        QStringList idx0, idx2;
        for (const QString &l : s0.lines)
            if (l.startsWith("index ") && !ignore.contains("file " + l.section('\t', 1) + " "))
                idx0 << l;
        for (const QString &l : s2.lines)
            if (l.startsWith("index ") && !ignore.contains("file " + l.section('\t', 1) + " "))
                idx2 << l;
        if (idx0 != idx2)
            d << "staging of other files changed";
        return d.join("\n         ");
    };
    l << push;
    Action pull{"pull", [](GitEngine &e, const QString &, const Scenario &, GitEngine::Done d) {
                    e.pull(QString(), QString(), kSrc, d);
                }};
    pull.prep = [](const QString &repo, const QString &dir) {
        // A teammate pushed a new file to the branch.
        const QString url = git(repo, {"remote", "get-url", "origin"}).out;
        const QString branch = git(repo, {"symbolic-ref", "-q", "--short", "HEAD"}).out;
        const QString mate = dir + "/teammate";
        if (url.isEmpty() || branch.isEmpty() ||
            !git(dir, {"clone", "-q", "--branch", branch, url, mate}).ok)
            return;
        put(mate + "/teammate.txt", "from a teammate\n");
        git(mate, {"add", "teammate.txt"});
        git(mate, {"-c", "commit.gpgsign=false", "commit", "-q", "-m", "teammate"});
        git(mate, {"push", "-q", "origin", branch});
    };
    pull.ignoreAfterUndo << "ref refs/remotes/";
    // Refused after the download (the merge can't start with staged work):
    // the new commits are there to look at; nothing else changed.
    pull.ignoreOnRefusal << "ref refs/remotes/";
    pull.commits = true;
    l << pull;
    Action fetch{"fetch", [](GitEngine &e, const QString &, const Scenario &, GitEngine::Done d) {
                     e.fetchAll(kSrc, d);
                 }};
    fetch.ignoreAfterUndo << "ref refs/remotes/";
    l << fetch;
    return l;
}

// ── Running one action in one scenario ─────────────────────────────────

struct Tally {
    int worked = 0, refused = 0, undoRefused = 0, failed = 0;
};
static QMap<QString, Tally> g_tally;
static QStringList g_refusals; // "scenario / action: message", for review

static bool isSigned(const QString &repo, const QString &object) {
    const Sh c = git(repo, {"cat-file", "-p", object});
    return c.out.contains("BEGIN SSH SIGNATURE") || c.out.contains("BEGIN PGP SIGNATURE");
}

static void runOne(const QString &base, const Scenario &sc, const Action &a) {
    const QString tag = QString("[%1 / %2]").arg(sc.name, a.name);
    const QString dir = QDir(base).filePath(QString(sc.name + " " + a.name).replace('/', '_'));
    QDir(dir).removeRecursively();
    QDir().mkpath(dir);
    const QString repo = sc.build(dir);
    if (repo.isEmpty()) {
        check(tag + " the scenario can be built", false);
        return;
    }
    if (a.prep)
        a.prep(repo, dir);
    const QString watched = sc.watch ? sc.watch(dir) : QString();
    const QStringList watch0 = watched.isEmpty() ? QStringList() : fileLines(watched);
    const State s0 = capture(repo);
    const QString head0 = rev(repo, "HEAD");
    if (head0.isEmpty()) {
        // Every scenario has commits. Without them (git had no identity, say)
        // each action only refuses, and the tallies pass on nothing.
        check(tag + " the scenario has its commits (test premise)", false,
              git(repo, {"log", "-1"}).err);
        return;
    }
    const QStringList tags0 = git(repo, {"tag"}).out.split('\n', Qt::SkipEmptyParts);

    GitEngine e(repo);
    if (!openEngine(e)) {
        check(tag + " the engine opens", false, e.openError());
        return;
    }
    settle(e);
    QElapsedTimer clock;
    clock.start();
    const GitOutcome o = runAndWait([&](GitEngine::Done d) { a.start(e, repo, sc, d); });
    const qint64 ms = clock.elapsed();
    settle(e);
    const State s1 = capture(repo);
    Tally &t = g_tally[sc.name];
    const int failsBefore = g_fail;

    check(tag + " no lock file left", locksLeft(repo).isEmpty(), locksLeft(repo).join(", "));
    const QString fsck = fsckProblem(repo);
    check(tag + " git fsck is clean", fsck.isEmpty(), fsck);
    for (const QString &p : sc.untouched)
        check(tag + " never touches " + p.mid(5), only(s0.lines, p) == only(s1.lines, p),
              diffState(State{only(s0.lines, p)}, State{only(s1.lines, p)}).join("\n         "));
    if (!watched.isEmpty())
        check(tag + " the other worktree's files are untouched", fileLines(watched) == watch0);
    if (g_verbose || ms > 20000)
        std::printf("  %s %s in %lld ms\n", qPrintable(tag), o.ok ? "worked" : "stopped",
                    static_cast<long long>(ms));
    if (g_verbose)
        for (const QString &l : diffState(s0, s1))
            std::printf("         after the action: %s\n", qPrintable(l));

    if (o.errorKind == "test_timeout") {
        check(tag + " the engine answers", false, describe(o));
        ++t.failed;
        return;
    }
    if (!o.ok && o.errorKind != GitErrorKind::Conflict) {
        // A refusal (or a failure git reported): in words, changing nothing.
        check(tag + " refuses in words", !o.message.trimmed().isEmpty(), describe(o));
        const QStringList d = diffState(s0, s1, a.ignoreOnRefusal);
        check(tag + " refused and changed nothing", d.isEmpty(),
              describe(o) + "\n         " + d.mid(0, 14).join("\n         "));
        g_refusals << QString("%1 / %2 [%3]: %4")
                          .arg(sc.name, a.name, o.errorKind, o.message.simplified().left(220));
        if (g_fail == failsBefore)
            ++t.refused;
        else
            ++t.failed;
        return;
    }

    // It worked (or stopped on a conflict, which its Undo also ends).
    if (o.ok && sc.signedCommits && a.commits && rev(repo, "HEAD") != head0) {
        // Every commit made here (not a teammate's, fetched): signed.
        QStringList made, bad;
        for (const QString &c : git(repo, {"rev-list", "HEAD", "--not", head0, "--remotes"})
                                    .out.split('\n', Qt::SkipEmptyParts)) {
            made << c;
            if (!isSigned(repo, c))
                bad << c;
        }
        if (!made.isEmpty())
            check(tag + " the new commits are signed", bad.isEmpty(),
                  bad.join(", ") + "\n" +
                      git(repo, {"cat-file", "-p", bad.value(0)}).out.left(400));
    }
    if (o.ok && sc.signedCommits && a.tags) {
        QString made;
        for (const QString &tg : git(repo, {"tag"}).out.split('\n', Qt::SkipEmptyParts))
            if (!tags0.contains(tg))
                made = tg;
        check(tag + " the new tag is signed", !made.isEmpty() && isSigned(repo, made), made);
    }
    if (!canUndo(e, o)) {
        // Only when nothing changed ("Already up to date") or a download.
        check(tag + " has an Undo", a.name == "fetch" || diffState(s0, s1).isEmpty(), describe(o));
        if (g_fail == failsBefore)
            ++t.worked;
        else
            ++t.failed;
        return;
    }
    const GitOutcome u = undoEntry(e, o.entryId);
    settle(e);
    const State s2 = capture(repo);
    check(tag + " Undo leaves no lock file", locksLeft(repo).isEmpty(), locksLeft(repo).join(", "));
    if (!watched.isEmpty())
        check(tag + " Undo leaves the other worktree's files untouched",
              fileLines(watched) == watch0);
    if (!u.ok && u.errorKind != GitErrorKind::Conflict) {
        check(tag + " Undo refuses in words", !u.message.trimmed().isEmpty(), describe(u));
        const QStringList d = diffState(s1, s2);
        check(tag + " Undo refused and changed nothing", d.isEmpty(),
              describe(u) + "\n         " + d.mid(0, 14).join("\n         "));
        g_refusals << QString("%1 / %2 UNDO [%3]: %4")
                          .arg(sc.name, a.name, u.errorKind, u.message.simplified().left(220));
        if (g_fail == failsBefore)
            ++t.undoRefused;
        else
            ++t.failed;
        return;
    }
    const QStringList d = a.undoOracle ? QStringList{a.undoOracle(repo, s0, s2)}
                                       : diffState(s0, s2, a.ignoreAfterUndo);
    const bool back = d.isEmpty() || (d.size() == 1 && d.first().isEmpty());
    check(tag + " Undo puts everything back", u.ok && back,
          describe(o) + "\n         undo: " + describe(u) + "\n         " +
              d.mid(0, 16).join("\n         "));
    const QString fsck2 = fsckProblem(repo);
    check(tag + " git fsck is clean after Undo", fsck2.isEmpty(), fsck2);
    if (g_fail == failsBefore)
        ++t.worked;
    else
        ++t.failed;
}

// ── The scenarios ──────────────────────────────────────────────────────

static QList<Scenario> scenarios(const QString &base) {
    QList<Scenario> l;
    const bool sh = have("sh");

    Scenario plain;
    plain.name = "plain";
    plain.build = [](const QString &dir) {
        const QString repo = dir + "/repo";
        standardHistory(repo, dir + "/server.git");
        localChanges(repo);
        return repo;
    };
    l << plain;

    // A submodule with work in it: a new commit checked out, an edit and a
    // new file inside. git never touches a submodule's files unless asked
    // to recurse, and neither may Notepatra.
    auto superproject = [](const QString &dir, const QString &repo) {
        const QString lib = dir + "/libsrc";
        QDir().mkpath(lib);
        git(lib, {"init", "-q"});
        put(lib + "/lib.txt", "lib one\n");
        git(lib, {"add", "-A"});
        git(lib, {"commit", "-q", "-m", "lib1"});
        standardHistory(repo, dir + "/server.git");
        git(repo, {"-c", "protocol.file.allow=always", "submodule", "add", "-q", lib, "lib"});
        git(repo, {"commit", "-q", "-m", "add lib"});
        put(repo + "/a.txt", "a three\nshared\n");
        git(repo, {"commit", "-q", "-am", "c3"});
        git(repo, {"push", "-q", "origin", "main"});
    };
    Scenario sub;
    sub.name = "submodule, dirty";
    sub.untouched << "file lib/";
    sub.build = [superproject](const QString &dir) {
        const QString repo = dir + "/repo";
        superproject(dir, repo);
        put(repo + "/lib/lib.txt", "lib two\n");
        git(repo + "/lib", {"commit", "-q", "-am", "lib2 (in the submodule)"});
        put(repo + "/lib/lib.txt", "lib edited, not committed\n");
        put(repo + "/lib/new in lib.txt", "new in the submodule\n");
        localChanges(repo);
        return repo;
    };
    l << sub;

    Scenario uninit;
    uninit.name = "submodule, not initialised";
    uninit.build = [superproject](const QString &dir) {
        const QString src = dir + "/src";
        superproject(dir, src);
        const QString repo = dir + "/repo";
        git(dir, {"clone", "-q", dir + "/server.git", repo});
        git(repo, {"branch", "-q", "side", "origin/side"});
        localChanges(repo);
        return repo;
    };
    l << uninit;

    Scenario lfs;
    lfs.name = "git lfs";
    if (!git(base, {"lfs", "version"}).ok)
        lfs.skip = "git-lfs is not installed, so Git LFS repositories are not covered here";
    lfs.file = "big.bin";
    lfs.build = [](const QString &dir) {
        const QString repo = dir + "/repo";
        standardHistory(repo, dir + "/server.git");
        git(repo, {"lfs", "install", "--local"});
        git(repo, {"lfs", "track", "*.bin"});
        put(repo + "/big.bin", QByteArray(4096, 'L'));
        git(repo, {"add", ".gitattributes", "big.bin"});
        git(repo, {"commit", "-q", "-m", "lfs file"});
        localChanges(repo, "big.bin");
        return repo;
    };
    l << lfs;

    // The engine works in a linked worktree; the main worktree has its own
    // changes, which nothing may touch.
    Scenario wt;
    wt.name = "linked worktree";
    wt.branch = "side";
    wt.build = [](const QString &dir) {
        const QString main = dir + "/repo";
        standardHistory(main, dir + "/server.git");
        git(main, {"branch", "-q", "wt-branch", "main"});
        git(main, {"worktree", "add", "-q", dir + "/linked", "wt-branch"});
        put(main + "/b.txt", "main worktree's own edit\n");
        put(main + "/main-only.txt", "main worktree's new file\n");
        const QString linked = dir + "/linked";
        localChanges(linked);
        return linked;
    };
    wt.watch = [](const QString &dir) { return dir + "/repo"; };
    l << wt;

    Scenario wtBusy = wt;
    wtBusy.name = "linked worktree, branch checked out in the other";
    wtBusy.branch = "main"; // checked out in the main worktree
    l << wtBusy;

    Scenario shallow;
    shallow.name = "shallow clone";
    shallow.build = [](const QString &dir) {
        const QString src = dir + "/src";
        standardHistory(src, dir + "/server.git");
        const QString repo = dir + "/repo";
        git(dir, {"clone", "-q", "--depth", "1", "--no-single-branch",
                  "file://" + QDir::fromNativeSeparators(dir + "/server.git"), repo});
        git(repo, {"branch", "-q", "side", "origin/side"});
        localChanges(repo);
        return repo;
    };
    l << shallow;

    Scenario detached;
    detached.name = "detached HEAD";
    detached.build = [](const QString &dir) {
        const QString repo = dir + "/repo";
        standardHistory(repo, dir + "/server.git");
        git(repo, {"checkout", "-q", "--detach", "HEAD"});
        localChanges(repo);
        return repo;
    };
    l << detached;

    auto hook = [](const QString &repo, const QString &name, const QByteArray &body) {
        const QString p = gitDirOf(repo) + "/hooks/" + name;
        put(p, "#!/bin/sh\n" + body);
        QFile::setPermissions(p,
                              QFile::permissions(p) | QFileDevice::ExeOwner | QFileDevice::ExeUser);
    };
    Scenario no;
    no.name = "hooks that say no";
    if (!sh)
        no.skip = "no sh to run hook scripts";
    no.build = [hook](const QString &dir) {
        const QString repo = dir + "/repo";
        standardHistory(repo, dir + "/server.git");
        for (const char *h : {"pre-commit", "commit-msg", "pre-merge-commit", "pre-push",
                              "pre-rebase", "pre-applypatch"})
            hook(repo, h, QByteArray("echo \"") + h + ": the team rule says no\" >&2\nexit 1\n");
        localChanges(repo);
        return repo;
    };
    l << no;

    Scenario late;
    late.name = "hooks that fail after the fact";
    if (!sh)
        late.skip = "no sh to run hook scripts";
    late.build = [hook](const QString &dir) {
        const QString repo = dir + "/repo";
        standardHistory(repo, dir + "/server.git");
        for (const char *h : {"post-checkout", "post-commit", "post-merge", "post-rewrite"})
            hook(repo, h, QByteArray("echo \"") + h + ": something went wrong\" >&2\nexit 1\n");
        localChanges(repo);
        return repo;
    };
    l << late;

    // SSH signing with a test key: every commit and tag the user asked for
    // comes out signed.
    Scenario sig;
    sig.name = "ssh commit signing";
    sig.signedCommits = true;
    if (!have("ssh-keygen"))
        sig.skip = "ssh-keygen is not installed";
    sig.build = [](const QString &dir) {
        const QString repo = dir + "/repo";
        standardHistory(repo, dir + "/server.git");
        const QString key = dir + "/signing key";
        run(dir, "ssh-keygen", {"-q", "-t", "ed25519", "-N", "", "-C", "matrix", "-f", key});
        git(repo, {"config", "gpg.format", "ssh"});
        git(repo, {"config", "user.signingkey", key + ".pub"});
        git(repo, {"config", "commit.gpgsign", "true"});
        git(repo, {"config", "tag.gpgsign", "true"});
        localChanges(repo);
        return repo;
    };
    l << sig;

    Scenario badsig;
    badsig.name = "commit signing that fails";
    badsig.build = [](const QString &dir) {
        const QString repo = dir + "/repo";
        standardHistory(repo, dir + "/server.git");
        git(repo, {"config", "gpg.format", "ssh"});
        git(repo, {"config", "user.signingkey", dir + "/no such key.pub"});
        git(repo, {"config", "commit.gpgsign", "true"});
        git(repo, {"config", "tag.gpgsign", "true"});
        localChanges(repo);
        return repo;
    };
    l << badsig;

    Scenario links;
    links.name = "symlinks";
    if (!posix())
        links.skip = "symlinks need extra rights on Windows";
    links.file = "link to a";
    links.build = [](const QString &dir) {
        const QString repo = dir + "/repo";
        standardHistory(repo, dir + "/server.git");
        QFile::link("a.txt", repo + "/link to a");
        QFile::link("dir", repo + "/link to dir");
        QFile::link("nowhere/at all", repo + "/dangling");
        git(repo, {"add", "-A"});
        git(repo, {"commit", "-q", "-m", "links"});
        localChanges(repo, "b.txt");
        QFile::remove(repo + "/link to a"); // now points elsewhere
        QFile::link("b.txt", repo + "/link to a");
        QFile::link("dir/c.txt", repo + "/new link");
        return repo;
    };
    l << links;

    Scenario names;
    names.name = "names";
    names.file = QString::fromUtf8("नमस्ते दुनिया.txt");
    names.build = [](const QString &dir) {
        const QString repo = dir + "/repo";
        standardHistory(repo, dir + "/server.git");
        QStringList n{QString::fromUtf8("नमस्ते दुनिया.txt"), "with space/a file.md",
                      "quote\"d and 'single'.txt",         "-leading dash.txt",
                      QString::fromUtf8("über/ä ö ü.txt"), "#hash and ;semi.txt"};
        if (posix())
            n << "star*.txt" << "q?.txt" << "tab\there.txt" << "new\nline.txt" << "back\\slash.txt";
        else // '"' can't be in a Windows file name
            n.replaceInStrings("quote\"d", "quote'd");
        for (const QString &f : n)
            put(repo + "/" + f, "named " + f.toUtf8() + "\n");
        git(repo, {"add", "-A"});
        git(repo, {"commit", "-q", "-m", "names"});
        for (const QString &f : n)
            put(repo + "/" + f, "changed " + f.toUtf8() + "\n");
        git(repo, {"add", "--", "with space/a file.md"});
        put(repo + "/" + QString::fromUtf8("नया फ़ाइल.txt"), "new\n");
        return repo;
    };
    l << names;

    Scenario caseOnly;
    caseOnly.name = "case-only rename";
    caseOnly.file = "b.txt";
    caseOnly.build = [](const QString &dir) {
        const QString repo = dir + "/repo";
        standardHistory(repo, dir + "/server.git");
        put(repo + "/Readme.md", "read me\n");
        git(repo, {"add", "Readme.md"});
        git(repo, {"commit", "-q", "-m", "readme"});
        git(repo, {"checkout", "-q", "side"});
        put(repo + "/Readme.md", "read me\n");
        git(repo, {"add", "Readme.md"});
        git(repo, {"commit", "-q", "-m", "readme on side"});
        git(repo, {"mv", "Readme.md", "README.md"});
        git(repo, {"commit", "-q", "-m", "case-only rename on side"});
        git(repo, {"checkout", "-q", "main"});
        localChanges(repo);
        git(repo, {"mv", "a.txt", "A.txt"}); // staged, case only
        // A casefold Linux folder keeps the old spelling on disk; APFS and
        // NTFS take the new one, as people see it.
        if (QDir(repo).entryList(QDir::Files).contains("a.txt")) {
            QDir(repo).rename("a.txt", "a.txt.case");
            QDir(repo).rename("a.txt.case", "A.txt");
        }
        return repo;
    };
    l << caseOnly;

    Scenario crlf;
    crlf.name = "crlf and autocrlf";
    crlf.file = "lf.txt";
    crlf.build = [](const QString &dir) {
        const QString src = dir + "/src";
        standardHistory(src, dir + "/server.git");
        put(src + "/.gitattributes", "*.sh text eol=lf\n*.bat text eol=crlf\n*.bin binary\n");
        put(src + "/lf.txt", "one\ntwo\n");
        put(src + "/stored crlf.txt", "one\r\ntwo\r\n");
        put(src + "/mixed.txt", "one\r\ntwo\nthree\r\n");
        put(src + "/run.sh", "echo hi\n");
        put(src + "/run.bat", "echo hi\n");
        put(src + "/data.bin", QByteArray("a\r\nb\n\0c\r\n", 10));
        git(src, {"-c", "core.autocrlf=false", "add", "-A"});
        git(src, {"commit", "-q", "-m", "line endings"});
        git(src, {"push", "-q", "origin", "main"});
        const QString repo = dir + "/repo";
        git(dir, {"-c", "core.autocrlf=true", "clone", "-q", dir + "/server.git", repo});
        git(repo, {"config", "core.autocrlf", "true"});
        git(repo, {"branch", "-q", "side", "origin/side"});
        put(repo + "/lf.txt", slurp(repo + "/lf.txt") + "three\r\n");
        put(repo + "/mixed.txt", slurp(repo + "/mixed.txt") + "four\n");
        put(repo + "/dir/c.txt", "c staged\r\n");
        git(repo, {"add", "--", "dir/c.txt"});
        put(repo + "/u.txt", "untracked\r\n");
        return repo;
    };
    l << crlf;
    return l;
}

// ── Big and real repositories: one repository, action after action ─────

static void sequential(const QString &name, const QString &repo, const QList<Action> &acts,
                       const Scenario &sc) {
    GitEngine e(repo);
    QElapsedTimer open;
    open.start();
    if (!openEngine(e)) {
        check("[" + name + "] the engine opens", false, e.openError());
        return;
    }
    settle(e);
    std::printf("  [%s] open + first status: %lld ms\n", qPrintable(name),
                static_cast<long long>(open.elapsed()));
    for (const Action &a : acts) {
        if (!wanted(a.name, "NOTEPATRA_MATRIX_ACTIONS") || a.prep)
            continue;
        const QString tag = QString("[%1 / %2]").arg(name, a.name);
        const State s0 = capture(repo);
        QElapsedTimer clock;
        clock.start();
        const GitOutcome o =
            runAndWait([&](GitEngine::Done d) { a.start(e, repo, sc, d); }, 900000);
        const qint64 ms = clock.elapsed();
        settle(e);
        check(tag + " the engine answers", o.errorKind != "test_timeout", describe(o));
        check(tag + " no lock file left", locksLeft(repo).isEmpty(), locksLeft(repo).join(", "));
        qint64 undoMs = -1;
        QString how = o.ok ? "worked" : "stopped: " + o.message.simplified().left(120);
        if ((o.ok || o.errorKind == GitErrorKind::Conflict) && canUndo(e, o)) {
            clock.restart();
            const GitOutcome u = undoEntry(e, o.entryId);
            undoMs = clock.elapsed();
            settle(e);
            const QStringList d = diffState(s0, capture(repo), a.ignoreAfterUndo);
            check(tag + " Undo puts everything back", u.ok && d.isEmpty(),
                  describe(u) + "\n         " + d.mid(0, 12).join("\n         "));
        } else if (!o.ok) {
            const QStringList d = diffState(s0, capture(repo));
            check(tag + " refused in words and changed nothing",
                  !o.message.trimmed().isEmpty() && d.isEmpty(),
                  describe(o) + "\n         " + d.mid(0, 12).join("\n         "));
        }
        std::printf("  %-44s %7lld ms  undo %7lld ms  %s\n", qPrintable(tag),
                    static_cast<long long>(ms), static_cast<long long>(undoMs), qPrintable(how));
        std::fflush(stdout);
    }
    const QString fsck = fsckProblem(repo);
    check("[" + name + "] git fsck is clean at the end", fsck.isEmpty(), fsck);
}

static void bigRepo(const QString &base) {
    const QString dir = base + "/big";
    QDir().mkpath(dir);
    const QString repo = dir + "/repo";
    QDir().mkpath(repo);
    git(repo, {"init", "-q"});
    QElapsedTimer clock;
    clock.start();
    // fast-import: one commit with 100,000 files, then 50,000 commits that
    // each change one of them; side branches off near the start.
    const int files = 100000, commits = 50000;
    QByteArray in;
    in.reserve(32 * 1024 * 1024);
    auto path = [](int i) {
        return QByteArray("d") + QByteArray::number(i / 500) + "/f" + QByteArray::number(i) +
               ".txt";
    };
    in += "commit refs/heads/main\nmark :1\ncommitter M <m@e.invalid> 1767225600 +0000\n"
          "data 4\nbase\n";
    for (int i = 0; i < files; ++i) {
        const QByteArray body = "file " + QByteArray::number(i) + "\n";
        in += "M 100644 inline " + path(i) + "\ndata " + QByteArray::number(body.size()) + "\n" +
              body;
    }
    in += "\n";
    for (int c = 2; c <= commits; ++c) {
        const QByteArray msg = "change " + QByteArray::number(c) + "\n";
        const QByteArray body = "file changed by " + QByteArray::number(c) + "\n";
        in += "commit refs/heads/main\nmark :" + QByteArray::number(c) +
              "\ncommitter M <m@e.invalid> " + QByteArray::number(1767225600 + c) +
              " +0000\ndata " + QByteArray::number(msg.size()) + "\n" + msg +
              "from :" + QByteArray::number(c - 1) + "\nM 100644 inline " +
              path((c * 7919) % files) + "\ndata " + QByteArray::number(body.size()) + "\n" + body +
              "\n";
    }
    in += "commit refs/heads/side\ncommitter M <m@e.invalid> 1767225600 +0000\ndata 5\nside\n"
          "from :2\nM 100644 inline s.txt\ndata 5\nside\n\n";
    const Sh fi = run(repo, "git", {"fast-import", "--quiet"}, in, 900000);
    check("[big] fast-import made the history", fi.ok, fi.err.left(400));
    git(repo, {"checkout", "-q", "-f", "main"});
    std::printf("  [big] %d files, %d commits built in %lld ms\n", files, commits,
                static_cast<long long>(clock.elapsed()));
    const QString server = dir + "/server.git";
    git(dir, {"init", "-q", "--bare", server});
    git(repo, {"remote", "add", "origin", server});
    git(repo, {"push", "-q", "-u", "origin", "main", "side"});
    localChanges(repo, "d0/f0.txt");
    Scenario sc;
    sc.file = "d0/f0.txt";
    sequential("big", repo, actions(), sc);
}

static void selfCopy(const QString &base, const QString &original) {
    const QString dir = base + "/self";
    QDir().mkpath(dir);
    const QString repo = dir + "/copy";
    QElapsedTimer clock;
    clock.start();
    const Sh c = git(dir, {"clone", "-q", "--no-hardlinks", original, repo});
    // At once: no remote may lead back to the original.
    git(repo, {"remote", "remove", "origin"});
    check("[self] the copy is made and points nowhere", c.ok && git(repo, {"remote"}).out.isEmpty(),
          c.err.left(400));
    if (!c.ok)
        return;
    std::printf("  [self] cloned in %lld ms\n", static_cast<long long>(clock.elapsed()));
    const QString server = dir + "/server.git";
    git(dir, {"init", "-q", "--bare", server});
    git(repo, {"remote", "add", "origin", server});
    const QString branch = git(repo, {"symbolic-ref", "-q", "--short", "HEAD"}).out;
    git(repo, {"push", "-q", "-u", "origin", branch});
    git(repo, {"branch", "-q", "side", "HEAD~3"});
    put(repo + "/README.md", slurp(repo + "/README.md") + "\nlocal edit\n");
    put(repo + "/u.txt", "untracked\n");
    put(repo + "/AGENTS.md", slurp(repo + "/AGENTS.md") + "\nstaged edit\n");
    git(repo, {"add", "AGENTS.md"});
    Scenario sc;
    sc.file = "README.md";
    sequential("self", repo, actions(), sc);
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    g_verbose = qEnvironmentVariableIntValue("NOTEPATRA_MATRIX_VERBOSE") > 0;
    if (!have("git")) {
        std::printf("SKIP: git is not installed\n\n0 passed, 0 failed\n");
        return 0;
    }
    QTemporaryDir tmp;
    if (!tmp.isValid())
        return 2;
    const QString base = QDir(tmp.path()).filePath(QString::fromUtf8("matrix ü नमस्ते"));
    QDir().mkpath(base + "/home");
    const QString cfg = base + "/gitconfig";
    put(cfg, "[user]\n\tname = Matrix User\n\temail = matrix@example.invalid\n"
             "[init]\n\tdefaultBranch = main\n[advice]\n\tdetachedHead = false\n"
             "[gc]\n\tauto = 0\n[protocol \"file\"]\n\tallow = always\n");
    npSetEnv("HOME", base + "/home");
    npSetEnv("XDG_CONFIG_HOME", base + "/home/.config");
    npSetEnv("GIT_CONFIG_GLOBAL", cfg);
    qputenv("GIT_CONFIG_NOSYSTEM", "1");
    qputenv("GIT_TERMINAL_PROMPT", "0");
    for (const char *v : {"GIT_DIR", "GIT_WORK_TREE", "GIT_INDEX_FILE", "GIT_EDITOR",
                          "GIT_SEQUENCE_EDITOR", "GIT_ASKPASS", "SSH_ASKPASS"})
        qunsetenv(v);

    const QList<Action> acts = actions();
    for (const Scenario &sc : scenarios(base)) {
        if (!wanted(sc.name, "NOTEPATRA_MATRIX_ONLY"))
            continue;
        std::printf("== %s ==\n", qPrintable(sc.name));
        if (!sc.skip.isEmpty()) {
            skip(sc.name, sc.skip);
            continue;
        }
        for (const Action &a : acts)
            if (wanted(a.name, "NOTEPATRA_MATRIX_ACTIONS"))
                runOne(base, sc, a);
    }
    if (qEnvironmentVariableIntValue("NOTEPATRA_MATRIX_BIG") > 0) {
        std::printf("== 100,000 files, 50,000 commits ==\n");
        bigRepo(base);
    } else {
        skip("big", "set NOTEPATRA_MATRIX_BIG=1 for 100,000 files and 50,000 commits");
    }
    const QString self = qEnvironmentVariable("NOTEPATRA_MATRIX_SELF");
    if (!self.isEmpty()) {
        std::printf("== a copy of %s ==\n", qPrintable(QFileInfo(self).fileName()));
        selfCopy(base, self);
    } else {
        skip("self", "set NOTEPATRA_MATRIX_SELF=<a checkout> to cover a copy of a real "
                     "repository");
    }

    std::printf("\n== per scenario: worked (with Undo) / refused in words / Undo refused in "
                "words / failed ==\n");
    for (auto it = g_tally.cbegin(); it != g_tally.cend(); ++it)
        std::printf("  %-52s %3d %3d %3d %3d\n", qPrintable(it.key()), it.value().worked,
                    it.value().refused, it.value().undoRefused, it.value().failed);
    if (g_verbose) {
        std::printf("\n== what the refusals said ==\n");
        for (const QString &r : g_refusals)
            std::printf("  %s\n", qPrintable(r));
    }
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
