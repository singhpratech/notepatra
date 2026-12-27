// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_git_engine_undo_fuzz: a differential, randomized property test of the
// Git tool engine's Undo (src/git_engine*.cpp).
//
// Each seed builds a repository with branches, a bare "server" (plus a second
// one), untracked, ignored and partially staged files, and names with spaces,
// Hindi and glob characters. Then it runs a random sequence of engine actions,
// mixed with "user edits" made behind the engine's back. Around every action
// the full state is captured: every ref (symbolic or not), HEAD, the stash
// list, the index with conflict stages, every file in the working tree
// (untracked and ignored too) with its content hash, the operation in
// progress, the local config and the servers' refs. Undo is then either run at
// once and the state compared with what that undo promises, or left for later
// (a deferred undo after other actions must refuse with a reason, changing
// nothing, or succeed without losing anything).
//
// Invariants checked:
//   * an immediate Undo puts the state back as promised (exact for most
//     actions; documented approximations: a stash comes back at the top of
//     the list, a pull keeps what it fetched, a terminal command's Undo
//     restores refs only);
//   * no file content is ever lost: every blob that was in the working tree
//     (and the index, where the action promises it) is still in the working
//     tree, the index, or reachable from a ref or a stash entry;
//   * the no-loss oracle: every blob seen in the working tree or the index
//     during a run is still recoverable (refs, the undo refs and safety
//     copies under refs/notepatra, the stash, the reflogs) after every Undo
//     and at the end of the seed; only what the simulated user destroys
//     behind the engine's back (an edit, a terminal command) is exempt;
//   * a refused or failed action or Undo changes nothing;
//   * Undo applied twice is refused and changes nothing;
//   * no lock file is left behind and `git fsck` stays clean.
//
// NOTEPATRA_FUZZ_GC=1: between actions, now and then, the user cleans up
// in a terminal: git reflog expire --expire=now --all, then git gc
// --prune=now. The no-loss oracle is then strict (no reflogs): what the
// engine promised to bring back must be kept by its undo refs. Only what
// the cleanup itself drops (stash entries the reflog expire clears) is
// exempt.
//
// NOTEPATRA_FUZZ_DIFF=1: differential testing against the git command line.
// Before each action the whole seed folder (repository and servers) is
// copied. After it, the same intent is typed as the plain git commands a
// user would type (git add, git restore, git switch, git merge, ...) on that
// copy, put back at the same path so URLs and merge messages match. Commit
// dates are fixed, so commits get the same ids. Both end states must then
// be equal: refs, HEAD, stash list, index, files, the operation in progress,
// the local config and the servers. The only extras the engine keeps are
// its undo refs (refs/notepatra/*) and its activity log, neither of which is
// compared. Compared: every action that succeeded or stopped on a conflict;
// a refusal is already checked to change nothing. Two extra seeds (77, 88)
// always run this way; NOTEPATRA_FUZZ_DIFF=1 makes every seed do it and
// NOTEPATRA_FUZZ_DIFF=0 turns it off.
//
// The fixed seeds always run; NOTEPATRA_FUZZ_SEEDS="7,8,9" adds more and
// NOTEPATRA_FUZZ_STEPS sets the actions per seed. git runs with an isolated
// config: GIT_CONFIG_GLOBAL is a temp file, GIT_CONFIG_NOSYSTEM=1, HOME is a
// temp folder. No network.

#include "src/git_engine.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLockFile>
#include <QMap>
#include <QProcess>
#include <QProcessEnvironment>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QSet>
#include <QStandardPaths>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QVariant>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <memory>
#include <type_traits>
#include "test_env.h"

// ── Reporting ──────────────────────────────────────────────────────────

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
        std::printf("         %s\n", qPrintable(detail.left(4000)));
    std::fflush(stdout);
}

static bool waitFor(const std::function<bool()> &cond, int ms = 120000) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        if (cond())
            return true;
        QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    }
    return cond();
}

// ── Raw git ────────────────────────────────────────────────────────────

struct Sh {
    bool ok = false;
    int code = -1;
    QByteArray raw;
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
    p.waitForFinished(120000);
    s.raw = p.readAllStandardOutput();
    s.out = QString::fromUtf8(s.raw).trimmed();
    s.err = QString::fromUtf8(p.readAllStandardError()).trimmed();
    s.code = p.exitCode();
    s.ok = p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
    return s;
}

static QString rev(const QString &dir, const QString &r) {
    const Sh s = git(dir, {"rev-parse", "-q", "--verify", "--end-of-options", r});
    return s.ok ? s.out : QString();
}

static QStringList lines(const QString &s) {
    return s.split('\n', Qt::SkipEmptyParts);
}

static void put(const QString &dir, const QString &rel, const QByteArray &bytes) {
    const QString p = dir + "/" + rel;
    QDir().mkpath(QFileInfo(p).absolutePath());
    QFile f(p);
    f.open(QIODevice::WriteOnly | QIODevice::Truncate);
    f.write(bytes);
}

static QByteArray blobId(const QByteArray &bytes) {
    QCryptographicHash h(QCryptographicHash::Sha1);
    h.addData("blob " + QByteArray::number(bytes.size()));
    h.addData(QByteArray(1, '\0'));
    h.addData(bytes);
    return h.result().toHex();
}

// ── State capture ──────────────────────────────────────────────────────

struct State {
    QMap<QString, QString> refs; // refname -> oid, or "sym:<target>"
    QString head;                // "ref:refs/heads/x" or "detached:<oid>"
    QString headOid;
    QStringList stash; // "%H %gs", newest first
    QByteArray index;  // ls-files -s -z
    QMap<QString, QString> files;
    QMap<QString, QString> inprog;
    QMap<QString, QStringList> config;
    QMap<QString, QString> server;
    QSet<QString> wtBlobs;
    QSet<QString> idxBlobs;
};

static void walk(const QString &root, const QString &rel, State &s) {
    const QDir d(rel.isEmpty() ? root : root + "/" + rel);
    const QFileInfoList l = d.entryInfoList(
        QDir::AllEntries | QDir::Hidden | QDir::System | QDir::NoDotAndDotDot, QDir::Name);
    for (const QFileInfo &fi : l) {
        const QString name = fi.fileName();
        if (name == ".git")
            continue;
        const QString p = rel.isEmpty() ? name : rel + "/" + name;
        if (fi.isSymLink()) {
            s.files[p] = "l:" + fi.symLinkTarget();
            continue;
        }
        if (fi.isDir()) {
            walk(root, p, s);
            continue;
        }
        QFile f(fi.absoluteFilePath());
        if (!f.open(QIODevice::ReadOnly)) {
            s.files[p] = "unreadable";
            continue;
        }
        const QByteArray id = blobId(f.readAll());
#ifdef Q_OS_WIN
        const QString x = "-";
#else
        const QString x = (fi.permissions() & QFile::ExeOwner) ? "x" : "-";
#endif
        s.files[p] = "f:" + x + ":" + QString::fromLatin1(id);
        s.wtBlobs.insert(QString::fromLatin1(id));
    }
}

static const QString kEmptyBlob = "e69de29bb2d1d6434b8b29ae775ad8c2e48c5391";

static State capture(const QString &repo, const QStringList &servers) {
    State s;
    const Sh r = git(repo, {"for-each-ref", "--format=%(refname) %(objectname) %(symref)"});
    for (const QString &line : lines(r.out)) {
        const QStringList f = line.split(' ');
        if (f.size() < 2 || f.at(0).startsWith("refs/notepatra/"))
            continue;
        const QString sym = f.value(2);
        s.refs[f.at(0)] = sym.isEmpty() ? f.at(1) : "sym:" + sym;
    }
    s.headOid = rev(repo, "HEAD");
    const Sh h = git(repo, {"symbolic-ref", "-q", "HEAD"});
    s.head = h.ok ? "ref:" + h.out : "detached:" + s.headOid;
    s.stash = lines(git(repo, {"stash", "list", "--format=%H %gs"}).out);
    s.index = git(repo, {"ls-files", "-s", "-z"}).raw;
    for (const QByteArray &rec : s.index.split('\0')) {
        const QList<QByteArray> f = rec.split(' ');
        if (f.size() >= 2 && f.at(0) != "160000")
            s.idxBlobs.insert(QString::fromLatin1(f.at(1)));
    }
    walk(repo, QString(), s);
    const QString gd = git(repo, {"rev-parse", "--absolute-git-dir"}).out;
    for (const char *n : {"MERGE_HEAD", "CHERRY_PICK_HEAD", "REVERT_HEAD", "MERGE_MODE"}) {
        QFile f(gd + "/" + n);
        if (f.open(QIODevice::ReadOnly))
            s.inprog[n] = QString::fromUtf8(f.readAll()).trimmed();
    }
    for (const char *n : {"rebase-merge", "rebase-apply"})
        if (QFileInfo(gd + "/" + n).isDir())
            s.inprog[n] = "dir";
    const Sh cfg = git(repo, {"config", "--local", "--list", "-z"});
    for (const QByteArray &rec : cfg.raw.split('\0')) {
        if (rec.isEmpty())
            continue;
        const int nl = rec.indexOf('\n');
        const QString key = QString::fromUtf8(nl < 0 ? rec : rec.left(nl));
        s.config[key] << (nl < 0 ? QString() : QString::fromUtf8(rec.mid(nl + 1)));
    }
    for (const QString &srv : servers) {
        const Sh sr = git(srv, {"for-each-ref", "--format=%(refname) %(objectname)"});
        for (const QString &line : lines(sr.out)) {
            const int sp = line.indexOf(' ');
            s.server[QFileInfo(srv).fileName() + ":" + line.left(sp)] = line.mid(sp + 1);
        }
    }
    s.wtBlobs.remove(kEmptyBlob);
    s.idxBlobs.remove(kEmptyBlob);
    return s;
}

// What an Undo promises to put back.
struct Promise {
    bool refs = true;
    bool remoteTracking = true; // refs/remotes/* (when refs)
    bool stashOrder = true;     // false: the stash list as a set, refs/stash ignored
    bool head = true;
    bool index = true;
    bool files = true;
    bool inprog = true;
    bool config = true;
    bool server = true;
    bool localRefsOnly = false; // only refs/heads, refs/tags and HEAD
};

template <typename K, typename V>
static void diffMaps(const QString &what, const QMap<K, V> &a, const QMap<K, V> &b,
                     QStringList &out, const std::function<bool(const K &)> &skip = {}) {
    QSet<K> keys;
    for (auto it = a.cbegin(); it != a.cend(); ++it)
        keys.insert(it.key());
    for (auto it = b.cbegin(); it != b.cend(); ++it)
        keys.insert(it.key());
    QList<K> sorted = keys.values();
    std::sort(sorted.begin(), sorted.end());
    for (const K &k : sorted) {
        if (skip && skip(k))
            continue;
        const bool ina = a.contains(k), inb = b.contains(k);
        if (ina && inb && a.value(k) == b.value(k))
            continue;
        QString va = ina ? QVariant::fromValue(a.value(k)).toString() : QString("<none>");
        QString vb = inb ? QVariant::fromValue(b.value(k)).toString() : QString("<none>");
        if constexpr (std::is_same<V, QStringList>::value) {
            va = ina ? a.value(k).join("|") : QString("<none>");
            vb = inb ? b.value(k).join("|") : QString("<none>");
        }
        out << QString("%1 %2: %3 -> %4").arg(what, k, va, vb);
    }
}

static QStringList diffState(const State &a, const State &b, const Promise &p) {
    QStringList out;
    if (p.refs || p.localRefsOnly) {
        diffMaps<QString, QString>("ref", a.refs, b.refs, out, [&p](const QString &k) {
            if (p.localRefsOnly)
                return !(k.startsWith("refs/heads/") || k.startsWith("refs/tags/"));
            if (!p.remoteTracking && k.startsWith("refs/remotes/"))
                return true;
            if (!p.stashOrder && k == "refs/stash")
                return true;
            return false;
        });
    }
    if (p.head && a.head != b.head)
        out << QString("HEAD: %1 -> %2").arg(a.head, b.head);
    if (p.refs && !p.localRefsOnly) {
        if (p.stashOrder && a.stash != b.stash)
            out << QString("stash list: [%1] -> [%2]").arg(a.stash.join("; "), b.stash.join("; "));
        if (!p.stashOrder) {
            QStringList x = a.stash, y = b.stash;
            x.sort();
            y.sort();
            if (x != y)
                out << QString("stash set: [%1] -> [%2]").arg(a.stash.join("; "),
                                                              b.stash.join("; "));
        }
    }
    if (p.index && a.index != b.index) {
        QStringList x, y;
        for (const QByteArray &r : a.index.split('\0'))
            if (!r.isEmpty())
                x << QString::fromUtf8(r);
        for (const QByteArray &r : b.index.split('\0'))
            if (!r.isEmpty())
                y << QString::fromUtf8(r);
        const QSet<QString> sx(x.begin(), x.end()), sy(y.begin(), y.end());
        for (const QString &r : x)
            if (!sy.contains(r))
                out << "index lost: " + r;
        for (const QString &r : y)
            if (!sx.contains(r))
                out << "index gained: " + r;
    }
    if (p.files)
        diffMaps<QString, QString>("file", a.files, b.files, out);
    if (p.inprog)
        diffMaps<QString, QString>("in-progress", a.inprog, b.inprog, out);
    if (p.config)
        diffMaps<QString, QStringList>("config", a.config, b.config, out);
    if (p.server)
        diffMaps<QString, QString>("server", a.server, b.server, out);
    return out;
}

// Every blob a repository can give back: working tree, index, any ref
// (refs/notepatra included) and every stash entry.
static QSet<QString> available(const QString &repo, const State &now) {
    QSet<QString> out = now.wtBlobs;
    out.unite(now.idxBlobs);
    QStringList args{"rev-list", "--objects", "--all"};
    for (const QString &st : now.stash)
        args << st.section(' ', 0, 0);
    // An autostash lives in a file while a rebase or merge is paused.
    const QString gd = git(repo, {"rev-parse", "--absolute-git-dir"}).out;
    for (const char *n : {"rebase-merge/autostash", "rebase-apply/autostash", "MERGE_AUTOSTASH"}) {
        QFile f(gd + "/" + n);
        if (f.open(QIODevice::ReadOnly))
            args << QString::fromUtf8(f.readAll()).trimmed();
    }
    const Sh r = git(repo, args);
    for (const QString &line : lines(r.out))
        out.insert(line.section(' ', 0, 0));
    return out;
}

// What the no-loss oracle counts as recoverable: the above, plus every
// reflog entry (NOTEPATRA_FUZZ_STRICT_NOLOSS=1 leaves the reflogs out).
static bool gcMode() {
    return qEnvironmentVariableIntValue("NOTEPATRA_FUZZ_GC") > 0;
}

static bool diffMode() {
    return qEnvironmentVariableIntValue("NOTEPATRA_FUZZ_DIFF") > 0;
}
// The seeds that always run differentially (unless NOTEPATRA_FUZZ_ONLY or
// NOTEPATRA_FUZZ_DIFF=0).
static const QList<quint32> kDiffSeeds{77, 88};

static bool copyTree(const QString &from, const QString &to) {
    if (!QDir().mkpath(to))
        return false;
    const QFileInfoList l = QDir(from).entryInfoList(QDir::AllEntries | QDir::Hidden |
                                                     QDir::System | QDir::NoDotAndDotDot);
    for (const QFileInfo &fi : l) {
        const QString dst = to + "/" + fi.fileName();
        if (fi.isSymLink()) {
            if (!QFile::link(fi.symLinkTarget(), dst))
                return false;
        } else if (fi.isDir()) {
            if (!copyTree(fi.filePath(), dst))
                return false;
        } else if (!QFile::copy(fi.filePath(), dst)) {
            return false;
        }
    }
    return true;
}

// A path as a pathspec that means only that path (GIT_LITERAL_PATHSPECS
// would also change what git stash -u cleans).
static QString lit(const QString &p) {
    return ":(literal)" + p;
}
static QStringList lit(const QStringList &ps) {
    QStringList out;
    for (const QString &p : ps)
        out << lit(p);
    return out;
}

// The git command line on the copy, with no editor.
struct Twin {
    QString dir;
    QStringList log;
    bool failed = false;
    Sh git(const QStringList &args, const QMap<QString, QString> &env = {}) {
        QProcess p;
        p.setWorkingDirectory(dir);
        QProcessEnvironment pe = QProcessEnvironment::systemEnvironment();
        pe.insert("GIT_EDITOR", "true");
        for (auto it = env.cbegin(); it != env.cend(); ++it)
            pe.insert(it.key(), it.value());
        p.setProcessEnvironment(pe);
        p.start("git", QStringList{"-c", "core.quotePath=false"} + args);
        Sh s;
        if (p.waitForStarted(10000)) {
            p.closeWriteChannel();
            p.waitForFinished(120000);
            s.raw = p.readAllStandardOutput();
            s.out = QString::fromUtf8(s.raw).trimmed();
            s.err = QString::fromUtf8(p.readAllStandardError()).trimmed();
            s.code = p.exitStatus() == QProcess::NormalExit ? p.exitCode() : -1;
            s.ok = s.code == 0;
        }
        failed = failed || !s.ok;
        log << QString("$ git %1  -> %2%3")
                   .arg(args.join(' '))
                   .arg(s.code)
                   .arg(s.ok ? QString() : "  " + (s.err + " " + s.out).simplified().left(240));
        return s;
    }
};
using Cli = std::function<void(Twin &)>;

static QSet<QString> recoverable(const QString &repo, const State &now) {
    QSet<QString> out = available(repo, now);
    if (qEnvironmentVariableIntValue("NOTEPATRA_FUZZ_STRICT_NOLOSS") > 0 || gcMode())
        return out;
    const Sh r = git(repo, {"rev-list", "--objects", "--reflog"});
    for (const QString &line : lines(r.out))
        out.insert(line.section(' ', 0, 0));
    return out;
}

static QStringList lostBlobs(const QSet<QString> &had, const QSet<QString> &avail) {
    QStringList out;
    for (const QString &b : had)
        if (!avail.contains(b))
            out << b;
    return out;
}

// Where each lost blob was (working-tree path or index entry), for the report.
static QString whereLost(const QStringList &lost, const State &s) {
    QStringList out;
    for (const QString &b : lost) {
        for (auto it = s.files.cbegin(); it != s.files.cend(); ++it)
            if (it.value().endsWith(":" + b))
                out << b.left(10) + " was file " + it.key();
        for (const QByteArray &e : s.index.split('\0'))
            if (e.contains(" " + b.toLatin1() + " "))
                out << b.left(10) + " was index " + QString::fromUtf8(e.mid(e.indexOf('\t') + 1));
    }
    return out.join("; ");
}

// fsck's commit-graph and multi-pack-index checks run as child gits given
// the object folder by path; under a non-ASCII path in a linked worktree on
// macOS they die finding it. The tests never write either file.
static const QStringList kFsck{"-c", "core.commitGraph=false", "-c", "core.multiPackIndex=false",
                               "fsck"};

// No lock files, status works, fsck clean (fsck only when asked: it is slow).
static QStringList sanity(const QString &repo, bool fsck) {
    QStringList out;
    const QString gd = git(repo, {"rev-parse", "--absolute-git-dir"}).out;
    for (const char *n : {"index.lock", "HEAD.lock", "config.lock", "packed-refs.lock"})
        if (QFileInfo::exists(gd + "/" + n))
            out << QString("lock file left: %1").arg(n);
    if (!git(repo, {"status", "--porcelain"}).ok)
        out << "git status fails";
    if (fsck) {
        const Sh f = git(repo, kFsck + QStringList{"--no-progress", "--no-dangling"});
        if (!f.ok)
            out << "fsck: " + f.err.left(500) + f.out.left(500);
    }
    return out;
}

// ── Engine wrappers ────────────────────────────────────────────────────

static GitOutcome run(const std::function<void(GitEngine::Done)> &start) {
    auto done = std::make_shared<bool>(false);
    auto out = std::make_shared<GitOutcome>();
    start([done, out](const GitOutcome &o) {
        *out = o;
        *done = true;
    });
    if (!waitFor([done] { return *done; }, 300000)) {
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

static void settle(GitEngine &e) {
    waitFor([&e] { return e.pendingJobs() == 0; });
    for (int i = 0; i < 5; ++i)
        QCoreApplication::processEvents(QEventLoop::AllEvents, 5);
}

// ── The fuzzer ─────────────────────────────────────────────────────────

static QStringList namePool() {
    QStringList n{"plain.txt",
                  "a file with spaces.txt",
                  QString::fromUtf8("नमस्ते दुनिया.txt"),
                  "a[1].txt",
                  "dir/x.txt",
                  "dir/sub file.txt",
                  QString::fromUtf8("dir/deep/ü.md"),
                  "-dash.txt",
                  "notes.md"};
#ifndef Q_OS_WIN
    n << "star*.txt"
      << "q?.txt";
#endif
    return n;
}

struct Coverage {
    int runs = 0;
    int ok = 0;
    int undoNow = 0;
    int undoLater = 0;
    int undoRefused = 0;
};

class Fuzzer {
  public:
    Fuzzer(const QString &base, quint32 seed, int steps, bool diff = false)
        : m_base(base), m_seed(seed), m_steps(steps), m_rng(seed) {
        m_diff = diff;
    }

    void runSeed();
    QMap<QString, Coverage> coverage;
    int actions = 0;

  private:
    // setup
    void makeRepos();
    bool openEngine();
    // helpers
    int pick(int n) {
        return n <= 0 ? 0 : int(m_rng.bounded(quint32(n)));
    }
    bool chance(int percent) {
        return int(m_rng.bounded(100u)) < percent;
    }
    template <typename T> T any(const QList<T> &l) {
        return l.at(pick(l.size()));
    }
    QString fresh(const QString &prefix) {
        return QString("%1-%2-%3").arg(prefix).arg(m_seed).arg(++m_counter);
    }
    QByteArray content() {
        QByteArray b;
        const int n = 1 + pick(4);
        for (int i = 0; i < n; ++i)
            b += QByteArray("line ") + QByteArray::number(m_rng.bounded(1000u)) + '\n';
        return b;
    }
    QStringList servers() const {
        return {m_server, m_server2};
    }
    State snap() {
        State s = capture(m_repo, servers());
        see(s);
        return s;
    }
    // The no-loss oracle: every blob seen in the working tree or the index
    // during the run, with where it was first seen. Content the simulated
    // user destroys behind the engine's back (an edit, a terminal command)
    // is forgiven; anything else must stay recoverable.
    QHash<QString, QString> m_seen;
    void see(const State &s) {
        for (auto it = s.files.cbegin(); it != s.files.cend(); ++it) {
            const QString b = it.value().section(':', 2);
            if (it.value().startsWith("f:") && b != kEmptyBlob && !m_seen.contains(b))
                m_seen.insert(b, QString("#%1 file %2").arg(actions).arg(it.key()));
        }
        for (const QByteArray &rec : s.index.split('\0')) {
            const QList<QByteArray> f = rec.split(' ');
            const QString b = QString::fromLatin1(f.value(1));
            if (f.size() >= 3 && f.at(0) != "160000" && b != kEmptyBlob && !m_seen.contains(b))
                m_seen.insert(b, QString("#%1 index %2")
                                     .arg(actions)
                                     .arg(QString::fromUtf8(rec.mid(rec.indexOf('\t') + 1))));
        }
    }
    void forgive(const State &before, const State &after) {
        const QSet<QString> av = recoverable(m_repo, after);
        QSet<QString> had = before.wtBlobs;
        had.unite(before.idxBlobs);
        for (const QString &b : had)
            if (!av.contains(b))
                m_seen.remove(b);
    }
    void noLoss(const QString &tag) {
        const QSet<QString> av = recoverable(m_repo, snap());
        QStringList lost;
        for (auto it = m_seen.cbegin(); it != m_seen.cend(); ++it)
            if (!av.contains(it.key()))
                lost << it.key().left(10) + " (" + it.value() + ")";
        check(tag + " everything seen this run is still recoverable", lost.isEmpty(),
              lost.mid(0, 10).join("\n"));
        // Each loss is reported once.
        for (auto it = m_seen.begin(); it != m_seen.end();)
            it = av.contains(it.key()) ? std::next(it) : m_seen.erase(it);
    }
    QStringList localBranches() {
        return lines(git(m_repo, {"for-each-ref", "--format=%(refname:short)", "refs/heads/"}).out);
    }
    QString currentBranch() {
        const Sh s = git(m_repo, {"symbolic-ref", "--short", "-q", "HEAD"});
        return s.ok ? s.out : QString();
    }
    QStringList tagsList() {
        return lines(git(m_repo, {"tag", "--list"}).out);
    }
    QStringList remotesList() {
        return lines(git(m_repo, {"remote"}).out);
    }
    QStringList recent(const QString &tip, int n) {
        return lines(git(m_repo, {"rev-list", "--first-parent",
                                  QString("--max-count=%1").arg(n), tip, "--"})
                         .out);
    }
    QString inProgress(const State &s) {
        if (s.inprog.contains("rebase-merge") || s.inprog.contains("rebase-apply"))
            return "rebasing";
        if (s.inprog.contains("MERGE_HEAD"))
            return "merging";
        if (s.inprog.contains("CHERRY_PICK_HEAD"))
            return "cherry-picking";
        if (s.inprog.contains("REVERT_HEAD"))
            return "reverting";
        return QString();
    }
    GitStatus rawStatus() {
        return GitStatus::parsePorcelainV2(
            git(m_repo, {"status", "--porcelain=v2", "--branch", "-z", "--untracked-files=all"})
                .raw);
    }

    void userEdit();
    void serverMoves();
    // The user's own clean-up in a terminal (NOTEPATRA_FUZZ_GC).
    void externalCleanup();
    int cleanups = 0;
    void step(int n);
    void deferredUndo();
    // One action: fills name, runs it, returns the outcome.
    GitOutcome act(QString &name, Promise &promise, QString &option);

    void afterAction(const QString &name, const State &s0, const GitOutcome &o, const State &s1,
                     const Promise &promise, const QString &option);

    // NOTEPATRA_FUZZ_DIFF: the same intent as git commands, and the copy of
    // the seed folder made just before the engine ran.
    Cli m_cli;
    bool m_twin = false;
    bool m_diff = false;
    // What the simulated user did inside act() just before the engine ran
    // (a hand edit before Mark resolved, a split commit before Continue):
    // the state the action starts from.
    State m_actS0;
    bool m_haveActS0 = false;
    void userDidInAct() {
        m_actS0 = snap();
        m_haveActS0 = true;
    }
    GitOutcome go(const std::function<void(GitEngine::Done)> &start) {
        m_twin = false;
        if (m_diff && m_cli) {
            QDir(m_seedDir + ".pre").removeRecursively();
            m_twin = copyTree(m_seedDir, m_seedDir + ".pre");
            check(QString("[seed %1 #%2] the seed folder can be copied").arg(m_seed).arg(actions),
                  m_twin);
        }
        return run(start);
    }
    void differential(const QString &name, const GitOutcome &o, const State &s1);
    QSet<QString> trackedPaths();

  public:
    QMap<QString, int> diffCompared, diffNot;

  private:
    QString m_base, m_repo, m_server, m_server2, m_other, m_seedDir;
    quint32 m_seed;
    int m_steps;
    QRandomGenerator m_rng;
    int m_counter = 0;
    std::unique_ptr<GitEngine> m_eng;
    struct Hist {
        QString id;
        QString name;
    };
    QVector<Hist> m_history;
    QString m_tag;
    // Before the action that left an operation (merge, rebase, ...) paused:
    // where Undo of its Continue promises to go back to.
    State m_preOp;
    bool m_havePreOp = false;
    int m_fsckEvery = qMax(1, qEnvironmentVariableIntValue("NOTEPATRA_FUZZ_FSCK_EVERY") > 0
                                  ? qEnvironmentVariableIntValue("NOTEPATRA_FUZZ_FSCK_EVERY")
                                  : 10);
};

void Fuzzer::makeRepos() {
    const QString dir = QDir(m_base).filePath(QString("seed %1 ").arg(m_seed) +
                                              QString::fromUtf8("भंडार"));
    QDir(dir).removeRecursively();
    QDir().mkpath(dir);
    m_seedDir = dir;
    m_repo = dir + "/work tree";
    m_server = dir + "/server.git";
    m_server2 = dir + "/mirror.git";
    m_other = dir + "/other clone";
    git(dir, {"init", "-q", "--bare", m_server});
    git(dir, {"init", "-q", "--bare", m_server2});
    QDir().mkpath(m_repo);
    git(m_repo, {"init", "-q"});
    put(m_repo, ".gitignore", "*.log\nbuild/\n");
    put(m_repo, "debug.log", "ignored content " + QByteArray::number(m_seed) + "\n");
    put(m_repo, "build/out.bin", QByteArray(2048, 'b'));
    const int variant = int(m_seed % 4);
    m_tag = QString("v%1").arg(variant);
    if (variant == 1) {
        // Unborn: only untracked files to start with.
        put(m_repo, "plain.txt", "first\n");
        put(m_repo, "dir/x.txt", "x\n");
        return;
    }
    const QStringList pool = namePool();
    for (const QString &n : pool)
        put(m_repo, n, "base of " + n.toUtf8() + "\nshared line\n");
    git(m_repo, {"add", "-A"});
    git(m_repo, {"commit", "-q", "-m", "initial"});
    put(m_repo, "plain.txt", "base of plain.txt\nshared line\nmain 2\n");
    git(m_repo, {"commit", "-q", "-am", "main 2"});
    git(m_repo, {"branch", "feature"});
    git(m_repo, {"branch", "conflict"});
    git(m_repo, {"checkout", "-q", "feature"});
    put(m_repo, "feature.txt", "feature work\n");
    git(m_repo, {"add", "feature.txt"});
    git(m_repo, {"commit", "-q", "-m", "feature 1"});
    put(m_repo, "dir/x.txt", "x from feature\n");
    git(m_repo, {"commit", "-q", "-am", "feature 2"});
    git(m_repo, {"checkout", "-q", "conflict"});
    put(m_repo, "plain.txt", "conflicting first line\nshared line\nmain 2\n");
    git(m_repo, {"commit", "-q", "-am", "conflict side"});
    git(m_repo, {"checkout", "-q", "main"});
    put(m_repo, "plain.txt", "main changes the first line\nshared line\nmain 2\n");
    git(m_repo, {"commit", "-q", "-am", "main 3"});
    git(m_repo, {"tag", "-a", "-m", "release", "rel-1", "HEAD~1"});
    git(m_repo, {"remote", "add", "origin", m_server});
    git(m_repo, {"push", "-q", "-u", "origin", "main", "feature"});
    git(m_base, {"clone", "-q", m_server, m_other});
    if (variant == 2) {
        // A pre-commit hook that fails while .git/fail-hook exists.
        const QString hook = m_repo + "/.git/hooks/pre-commit";
        put(m_repo, ".git/hooks/pre-commit",
            "#!/bin/sh\nif [ -e \"$(git rev-parse --git-dir)/fail-hook\" ]; then\n"
            "  echo 'pre-commit: refused by test hook' >&2\n  exit 1\nfi\nexit 0\n");
        QFile::setPermissions(hook, QFile::permissions(hook) | QFile::ExeOwner | QFile::ExeUser);
    }
    if (variant == 3) {
        // The engine works in a linked worktree of the repository.
        const QString linked = QFileInfo(m_repo).absolutePath() + "/linked wt";
        git(m_repo, {"worktree", "add", "-q", "-b", "wt-branch", linked, "main"});
        m_repo = linked;
    }
    // Partially staged and untracked work to start with.
    put(m_repo, "notes.md", "staged version\n");
    git(m_repo, {"add", "notes.md"});
    put(m_repo, "notes.md", "staged version\nplus unstaged\n");
    put(m_repo, "untracked new.txt", "new\n");
}

bool Fuzzer::openEngine() {
    m_eng.reset(new GitEngine(m_repo));
    bool done = false, ok = false;
    m_eng->whenOpen([&](bool o, const QString &) {
        done = true;
        ok = o;
    });
    waitFor([&] { return done; });
    return ok;
}

void Fuzzer::userEdit() {
    const QStringList pool = namePool();
    const QString n = any(pool);
    const int what = pick(10);
    if (what <= 3) {
        put(m_repo, n, content());
    } else if (what == 4) {
        QFile::remove(m_repo + "/" + n);
    } else if (what == 5) {
        put(m_repo, fresh("scratch") + ".log", "ignored " + content());
    } else if (what == 6) {
        // Partially staged: index and working tree differ.
        put(m_repo, n, content());
        git(m_repo, {"add", "--", n});
        put(m_repo, n, content());
    } else if (what == 7) {
        put(m_repo, fresh("untracked") + ".txt", content());
    } else if (what == 8) {
        // Edit a conflicted file by hand (a half-done resolution).
        const GitStatus st = rawStatus();
        const QVector<GitStatusEntry> c = st.conflicts();
        if (!c.isEmpty())
            put(m_repo, c.at(pick(c.size())).path, "hand resolution " + content());
        else
            put(m_repo, n, content());
    } else {
#ifndef Q_OS_WIN
        const QString p = m_repo + "/" + n;
        if (QFileInfo::exists(p))
            QFile::setPermissions(p, QFile::permissions(p) ^ (QFile::ExeOwner | QFile::ExeUser));
#else
        put(m_repo, n, content());
#endif
    }
}

void Fuzzer::serverMoves() {
    git(m_other, {"fetch", "-q", "origin"});
    git(m_other, {"checkout", "-q", "-B", "main", "origin/main"});
    put(m_other, "server-side.txt", "from another computer " + content());
    if (chance(30))
        put(m_other, "plain.txt", "server edits the first line\nshared line\n");
    git(m_other, {"add", "-A"});
    git(m_other, {"commit", "-q", "-m", "server side change"});
    git(m_other, {"push", "-q", "origin", "main"});
}

static QString optionFor(const GitActivityEntry &e, QRandomGenerator &rng) {
    if (e.undoOptions.isEmpty())
        return QString();
    return e.undoOptions.at(int(rng.bounded(quint32(e.undoOptions.size())))).id;
}

GitOutcome Fuzzer::act(QString &name, Promise &promise, QString &option) {
    GitEngine &e = *m_eng;
    m_cli = nullptr;
    const GitSource src = chance(50) ? GitSource::Button : GitSource::Mcp;
    const GitStatus st = rawStatus();
    const State now = snap();
    const QString state = inProgress(now);
    QStringList changed, staged;
    for (const GitStatusEntry &s : st.entries) {
        if (s.ignored)
            continue;
        changed << s.path;
        if (s.staged() || s.conflicted)
            staged << s.path;
    }
    const QStringList branches = localBranches();
    const QString cur = currentBranch();
    const bool hasHead = !now.headOid.isEmpty();
    QStringList others = branches;
    others.removeAll(cur);

    // In the middle of a merge, rebase or cherry-pick: mostly finish it.
    const QString opVerb = state == "merging"          ? QString("merge")
                           : state == "rebasing"       ? QString("rebase")
                           : state == "cherry-picking" ? QString("cherry-pick")
                                                       : QString("revert");
    if (!state.isEmpty() && chance(75)) {
        const QVector<GitStatusEntry> conflicts = st.conflicts();
        const int w = pick(10);
        if (!conflicts.isEmpty() && w < 4) {
            const QString p = conflicts.at(pick(conflicts.size())).path;
            const QString side = chance(50) ? "ours" : "theirs";
            name = "resolve";
            m_cli = [p, side](Twin &t) {
                t.git({"checkout", "--" + side, "--", lit(p)});
                t.git({"add", "--", lit(p)});
            };
            return go([&](GitEngine::Done d) { e.resolveConflict(p, side, src, d); });
        }
        if (!conflicts.isEmpty() && w < 6) {
            QStringList ps;
            for (const GitStatusEntry &c : conflicts)
                ps << c.path;
            for (const QString &p : ps)
                if (chance(70))
                    put(m_repo, p, "resolved by hand " + content());
            userDidInAct(); // the hand edit is the user's, before the action
            name = "mark_resolved";
            m_cli = [ps](Twin &t) { t.git(QStringList{"add", "--"} + lit(ps)); };
            return go([&](GitEngine::Done d) { e.markResolved(ps, src, d); });
        }
        if (w < 8) {
            if (state == "rebasing" && conflicts.isEmpty() && !changed.isEmpty() && chance(50)) {
                // A split stop: commit the parts first.
                git(m_repo, {"add", "-A"});
                git(m_repo, {"commit", "-q", "-m", "split part"});
                userDidInAct();
            }
            name = "continue";
            m_cli = [opVerb](Twin &t) { t.git({opVerb, "--continue"}); };
            return go([&](GitEngine::Done d) { e.continueOperation(src, d); });
        }
        name = "abort";
        m_cli = [opVerb](Twin &t) { t.git({opVerb, "--abort"}); };
        return go([&](GitEngine::Done d) { e.abortOperation(src, d); });
    }

    struct Choice {
        const char *name;
        int weight;
        bool ok;
    };
    const QVector<Choice> choices{
        {"stage", 8, !changed.isEmpty()},
        {"stage_folder", 2, true},
        {"stage_all", 4, !changed.isEmpty()},
        {"unstage", 5, !staged.isEmpty()},
        {"unstage_all", 3, !staged.isEmpty()},
        {"discard", 6, !changed.isEmpty()},
        {"discard_folder", 2, true},
        {"discard_all", 4, true},
        {"commit", 8, !staged.isEmpty() || chance(10)},
        {"amend", 3, hasHead},
        {"checkout", 5, hasHead},
        {"branch_create", 4, hasHead},
        {"branch_rename", 3, !others.isEmpty() || !cur.isEmpty()},
        {"branch_delete", 3, !others.isEmpty()},
        {"merge", 5, hasHead && !others.isEmpty()},
        {"revert", 3, hasHead},
        {"cherry_pick", 3, hasHead && !others.isEmpty()},
        {"reset", 5, hasHead},
        {"stash_push", 4, true},
        {"stash_pop", 3, !now.stash.isEmpty()},
        {"stash_apply", 2, !now.stash.isEmpty()},
        {"stash_drop", 2, !now.stash.isEmpty()},
        {"tag_create", 3, hasHead},
        {"tag_delete", 2, !tagsList().isEmpty()},
        {"tag_push", 1, !tagsList().isEmpty()},
        {"remote_add", 2, true},
        {"remote_rename", 1, !remotesList().isEmpty()},
        {"remote_remove", 1, !remotesList().isEmpty()},
        {"remote_set_url", 1, !remotesList().isEmpty()},
        {"set_upstream", 1, !cur.isEmpty()},
        {"track", 1, true},
        {"push", 4, hasHead && !cur.isEmpty()},
        {"pull", 3, !cur.isEmpty()},
        {"pull_ff", 2, !cur.isEmpty()},
        {"fetch", 2, true},
        {"delete_remote_branch", 1, true},
        {"rewrite", 5, hasHead && !cur.isEmpty()},
        {"restore_version", 3, hasHead},
        {"terminal", 4, true},
    };
    int total = 0;
    for (const Choice &c : choices)
        if (c.ok)
            total += c.weight;
    int r = pick(total);
    QString chosen;
    for (const Choice &c : choices) {
        if (!c.ok)
            continue;
        if (r < c.weight) {
            chosen = c.name;
            break;
        }
        r -= c.weight;
    }
    name = chosen;
    auto subset = [&](const QStringList &from) {
        QStringList out;
        for (const QString &p : from)
            if (chance(40))
                out << p;
        if (out.isEmpty() && !from.isEmpty())
            out << any(from);
        return out;
    };
    const QStringList recentHead = hasHead ? recent("HEAD", 6) : QStringList();

    if (chosen == "stage") {
        const QStringList ps = subset(changed);
        m_cli = [ps](Twin &t) { t.git(QStringList{"add", "-A", "--"} + lit(ps)); };
        return go([&](GitEngine::Done d) { e.stage(ps, src, d); });
    }
    if (chosen == "stage_folder") {
        m_cli = [](Twin &t) { t.git({"add", "-A", "--", "dir"}); };
        return go([&](GitEngine::Done d) { e.stage({"dir"}, src, d); });
    }
    if (chosen == "stage_all") {
        m_cli = [](Twin &t) { t.git({"add", "-A"}); };
        return go([&](GitEngine::Done d) { e.stageAll(src, d); });
    }
    if (chosen == "unstage") {
        const QStringList ps = chance(20) ? QStringList{"dir"} : subset(staged);
        m_cli = [ps, hasHead](Twin &t) {
            if (hasHead)
                t.git(QStringList{"restore", "--staged", "--"} + lit(ps));
            else
                t.git(QStringList{"rm", "-r", "-q", "--cached", "--"} + lit(ps));
        };
        return go([&](GitEngine::Done d) { e.unstage(ps, src, d); });
    }
    if (chosen == "unstage_all") {
        m_cli = [](Twin &t) { t.git({"reset", "-q"}); };
        return go([&](GitEngine::Done d) { e.unstageAll(src, d); });
    }
    if (chosen == "discard") {
        const QStringList ps = subset(changed);
        const QSet<QString> tracked = trackedPaths();
        m_cli = [ps, tracked, hasHead](Twin &t) {
            for (const QString &p : ps) {
                if (!tracked.contains(p))
                    t.git({"clean", "-f", "-q", "--", lit(p)});
                else if (hasHead)
                    t.git({"restore", "--source=HEAD", "--staged", "--worktree", "--", lit(p)});
                else
                    t.git({"rm", "-q", "-f", "--", lit(p)});
            }
        };
        return go([&](GitEngine::Done d) { e.discard(ps, src, d); });
    }
    if (chosen == "discard_folder") {
        m_cli = [hasHead](Twin &t) {
            if (hasHead)
                t.git({"restore", "--source=HEAD", "--staged", "--worktree", "--", "dir"});
            else
                t.git({"rm", "-r", "-q", "-f", "--ignore-unmatch", "--", "dir"});
            t.git({"clean", "-f", "-d", "-q", "--", "dir"});
        };
        return go([&](GitEngine::Done d) { e.discard({"dir"}, src, d); });
    }
    if (chosen == "discard_all") {
        const bool untracked = chance(50);
        // New files first, under the ignore rules as they are now (a
        // .gitignore the reset takes away must not expose ignored files).
        m_cli = [untracked](Twin &t) {
            if (untracked)
                t.git({"clean", "-f", "-d", "-q"});
            t.git({"reset", "-q", "--hard"});
        };
        return go([&](GitEngine::Done d) { e.discardAll(untracked, src, d); });
    }
    if (chosen == "commit" || chosen == "amend") {
        if (m_tag == "v2" && chance(30))
            put(m_repo, ".git/fail-hook", "");
        else
            QFile::remove(m_repo + "/.git/fail-hook");
        const bool amend = chosen == "amend";
        const QString msg = QString::fromUtf8("message नमस्ते %1").arg(m_counter++);
        m_cli = [amend, msg](Twin &t) {
            QStringList a{"commit", "-q", "-m", msg};
            if (amend)
                a.insert(2, "--amend");
            t.git(a);
        };
        return go([&](GitEngine::Done d) { e.commit(msg, amend, src, d); });
    }
    if (chosen == "checkout") {
        QStringList targets = branches + tagsList();
        if (recentHead.size() > 1)
            targets << recentHead.at(1);
        const QString t = any(targets);
        const bool force = chance(40);
        const bool isBranch = branches.contains(t);
        m_cli = [t, force, isBranch](Twin &tw) {
            // "Switch anyway" is git checkout -f: it takes a new file in the
            // way too (kept for Undo), where switch --discard-changes stops.
            QStringList a =
                force ? QStringList{"checkout", "-q", "-f"} : QStringList{"switch", "-q"};
            if (!isBranch)
                a << "--detach";
            a << t;
            if (force)
                a << "--";
            tw.git(a);
        };
        return go([&](GitEngine::Done d) { e.checkout(t, force, src, d); });
    }
    if (chosen == "branch_create") {
        const QString n = fresh("br");
        QStringList starts{QString(), "HEAD"};
        if (recentHead.size() > 1)
            starts << recentHead.at(1);
        const QString start = any(starts);
        const bool sw = chance(50);
        m_cli = [n, start, sw](Twin &t) {
            QStringList a = sw ? QStringList{"switch", "-q", "-c", n} : QStringList{"branch", n};
            if (!start.isEmpty())
                a << start;
            t.git(a);
        };
        return go([&](GitEngine::Done d) { e.createBranch(n, start, sw, src, d); });
    }
    if (chosen == "branch_rename") {
        const QString from = (!others.isEmpty() && chance(70)) ? any(others) : cur;
        const QString to = fresh("renamed");
        m_cli = [from, to](Twin &t) { t.git({"branch", "-m", from, to}); };
        return go([&](GitEngine::Done d) { e.renameBranch(from, to, src, d); });
    }
    if (chosen == "branch_delete") {
        const QString b = any(others);
        const bool force = chance(50);
        m_cli = [b, force](Twin &t) { t.git({"branch", force ? "-D" : "-d", b}); };
        return go([&](GitEngine::Done d) { e.deleteBranch(b, force, src, d); });
    }
    if (chosen == "merge") {
        QStringList refs = others;
        if (!remotesList().isEmpty())
            refs << "origin/main";
        const QString ref = any(refs);
        const bool noff = chance(40);
        m_cli = [ref, noff](Twin &t) {
            QStringList a{"merge", "-q", "--no-edit"};
            if (noff)
                a << "--no-ff";
            t.git(a << ref);
        };
        return go([&](GitEngine::Done d) { e.merge(ref, noff, src, d); });
    }
    if (chosen == "revert") {
        const QString oid = any(recentHead);
        const bool isMerge = !rev(m_repo, oid + "^2").isEmpty();
        m_cli = [oid, isMerge](Twin &t) {
            QStringList a{"revert", "--no-edit"};
            if (isMerge)
                a << "-m" << "1";
            t.git(a << oid);
        };
        return go([&](GitEngine::Done d) { e.revert(oid, src, d); });
    }
    if (chosen == "cherry_pick") {
        const QString other = any(others);
        QStringList cands = lines(
            git(m_repo, {"rev-list", "--max-count=4", other, "^HEAD", "--"}).out);
        if (cands.isEmpty())
            cands << rev(m_repo, other);
        const QString oid = any(cands);
        const bool isMerge = !rev(m_repo, oid + "^2").isEmpty();
        m_cli = [oid, isMerge](Twin &t) {
            QStringList a{"cherry-pick"};
            if (isMerge)
                a << "-m" << "1";
            t.git(a << oid);
        };
        return go([&](GitEngine::Done d) { e.cherryPick(oid, src, d); });
    }
    if (chosen == "reset") {
        QStringList targets = recentHead;
        targets << others;
        const QString t = any(targets);
        const QString mode = any(QStringList{"soft", "mixed", "hard"});
        m_cli = [t, mode](Twin &tw) { tw.git({"reset", "-q", "--" + mode, t}); };
        return go([&](GitEngine::Done d) { e.resetTo(t, mode, src, d); });
    }
    if (chosen == "stash_push") {
        const bool u = chance(50);
        const QString msg = chance(50) ? QString() : fresh("stash msg");
        m_cli = [u, msg](Twin &t) {
            QStringList a{"stash", "push", "-q"};
            if (u)
                a << "-u";
            if (!msg.isEmpty())
                a << "-m" << msg;
            t.git(a);
        };
        return go([&](GitEngine::Done d) { e.stashPush(msg, u, src, d); });
    }
    if (chosen == "stash_pop" || chosen == "stash_apply" || chosen == "stash_drop") {
        const int idx = pick(now.stash.size());
        const QString verb = chosen.mid(6);
        m_cli = [verb, idx](Twin &t) {
            t.git({"stash", verb, "-q", QString("stash@{%1}").arg(idx)});
        };
        if (chosen == "stash_pop")
            return go([&](GitEngine::Done d) { e.stashPop(idx, src, d); });
        if (chosen == "stash_apply")
            return go([&](GitEngine::Done d) { e.stashApply(idx, src, d); });
        return go([&](GitEngine::Done d) { e.stashDrop(idx, src, d); });
    }
    if (chosen == "tag_create") {
        const QString n = fresh("tag");
        const QString target = chance(50) ? QString() : any(recentHead);
        const QString msg = chance(50) ? QString() : QString("annotated");
        m_cli = [n, target, msg](Twin &t) {
            QStringList a{"tag"};
            if (!msg.isEmpty())
                a << "-a" << "-m" << msg;
            a << n;
            if (!target.isEmpty())
                a << target;
            t.git(a);
        };
        return go([&](GitEngine::Done d) { e.tagCreate(n, target, msg, src, d); });
    }
    if (chosen == "tag_delete") {
        const QString t = any(tagsList());
        m_cli = [t](Twin &tw) { tw.git({"tag", "-d", t}); };
        return go([&](GitEngine::Done d) { e.tagDelete(t, src, d); });
    }
    if (chosen == "tag_push") {
        const QString t = any(tagsList());
        const QStringList rs = remotesList();
        const QString remote = rs.isEmpty() ? QString("origin") : any(rs);
        m_cli = [remote, t](Twin &tw) { tw.git({"push", "-q", remote, "refs/tags/" + t}); };
        return go([&](GitEngine::Done d) { e.tagPush(remote, t, src, d); });
    }
    if (chosen == "remote_add") {
        const QString n = chance(50) ? QString("mirror") : QString("origin");
        const QString url = n == "mirror" ? m_server2 : m_server;
        m_cli = [n, url](Twin &t) { t.git({"remote", "add", n, url}); };
        return go([&](GitEngine::Done d) { e.remoteAdd(n, url, src, d); });
    }
    if (chosen == "remote_rename") {
        const QString from = any(remotesList());
        const QString to = fresh("srv");
        m_cli = [from, to](Twin &t) { t.git({"remote", "rename", from, to}); };
        return go([&](GitEngine::Done d) { e.remoteRename(from, to, src, d); });
    }
    if (chosen == "remote_remove") {
        const QString n = any(remotesList());
        m_cli = [n](Twin &t) { t.git({"remote", "remove", n}); };
        return go([&](GitEngine::Done d) { e.remoteRemove(n, src, d); });
    }
    if (chosen == "remote_set_url") {
        const QString n = any(remotesList());
        const QString url = chance(50) ? m_server2 : m_server;
        m_cli = [n, url](Twin &t) { t.git({"remote", "set-url", n, url}); };
        return go([&](GitEngine::Done d) { e.remoteSetUrl(n, url, src, d); });
    }
    if (chosen == "set_upstream") {
        const QString up = chance(30) ? QString() : QString("origin/main");
        m_cli = [cur, up](Twin &t) {
            if (up.isEmpty())
                t.git({"branch", "--unset-upstream", cur});
            else
                t.git({"branch", "-q", "--set-upstream-to=" + up, cur});
        };
        return go([&](GitEngine::Done d) { e.setUpstream(cur, up, src, d); });
    }
    if (chosen == "track") {
        const QString rb = chance(50) ? QString("origin/feature") : QString("origin/main");
        const QString local = fresh("tracking");
        const bool sw = chance(50);
        m_cli = [rb, local, sw](Twin &t) {
            if (sw)
                t.git({"switch", "-q", "-c", local, "--track", rb});
            else
                t.git({"branch", "-q", "--track", local, rb});
        };
        return go([&](GitEngine::Done d) { e.trackRemoteBranch(rb, local, sw, src, d); });
    }
    if (chosen == "push") {
        const QStringList rs = remotesList();
        const QString remote = chance(50) || rs.isEmpty() ? QString() : any(rs);
        const bool up = chance(50);
        // The remote a user means by "push": the branch's, else origin, else
        // the only one.
        QString target = remote;
        if (target.isEmpty()) {
            target = git(m_repo, {"config", "branch." + cur + ".remote"}).out;
            if (target.isEmpty() || target == ".")
                target = rs.contains("origin") ? QString("origin")
                         : rs.size() == 1      ? rs.first()
                                               : QString();
        }
        m_cli = [target, cur, up](Twin &t) {
            QStringList a{"push", "-q"};
            if (up)
                a << "-u";
            t.git(a << target << cur);
        };
        return go([&](GitEngine::Done d) { e.push(remote, QString(), up, src, d); });
    }
    if (chosen == "pull" || chosen == "pull_ff") {
        const bool explicitRemote = chance(50) && remotesList().contains("origin");
        const QString remote = explicitRemote ? QString("origin") : QString();
        const QString branch = explicitRemote ? QString("main") : QString();
        promise.remoteTracking = false; // what a pull fetched stays fetched
        const bool ff = chosen == "pull_ff";
        m_cli = [ff, remote, branch](Twin &t) {
            QStringList a{"pull", "-q", ff ? "--ff-only" : "--no-rebase"};
            if (!remote.isEmpty())
                a << remote << branch;
            t.git(a);
        };
        if (chosen == "pull")
            return go([&](GitEngine::Done d) { e.pull(remote, branch, src, d); });
        return go([&](GitEngine::Done d) { e.pullFastForwardOnly(remote, branch, src, d); });
    }
    if (chosen == "fetch") {
        m_cli = [](Twin &t) { t.git({"fetch", "-q", "--all", "--prune"}); };
        return go([&](GitEngine::Done d) { e.fetchAll(src, d); });
    }
    if (chosen == "delete_remote_branch") {
        const QString b = chance(50) ? QString("feature") : fresh("nobranch");
        m_cli = [b](Twin &t) { t.git({"push", "-q", "origin", "--delete", b}); };
        return go([&](GitEngine::Done d) { e.deleteRemoteBranch("origin", b, src, d); });
    }
    if (chosen == "rewrite") {
        const int n = 1 + pick(qMin(4, recentHead.size()));
        QStringList oids = recentHead.mid(0, n);
        std::reverse(oids.begin(), oids.end()); // oldest first
        if (n > 1 && chance(30))
            std::swap(oids[0], oids[n - 1]);
        QVector<GitRewriteStep> steps;
        for (int i = 0; i < oids.size(); ++i) {
            GitRewriteStep s;
            s.oid = oids.at(i);
            const int w = pick(10);
            if (w < 4)
                s.op = GitRewriteStep::Pick;
            else if (w < 6) {
                s.op = GitRewriteStep::Reword;
                s.message = QString::fromUtf8("reworded \"quotes\" $HOME `x` %1").arg(i);
            } else if (w < 8 && i > 0)
                s.op = GitRewriteStep::Squash;
            else if (w < 9)
                s.op = GitRewriteStep::Drop;
            else
                s.op = GitRewriteStep::Split;
            steps << s;
        }
        const bool allow = chance(50);
        // git rebase -i from the parent of the oldest, with the same list;
        // a reword is typed as an amend right after its pick, a split is an
        // "edit" stop followed by git reset -N HEAD^.
        const QString oldest = recentHead.at(n - 1);
        const QString parent = rev(m_repo, oldest + "^");
        const QString todo = QDir(m_base).filePath(QString("todo-%1.txt").arg(m_seed));
        m_cli = [steps, parent, todo](Twin &t) {
            QByteArray list;
            bool split = false;
            for (const GitRewriteStep &st : steps) {
                const QByteArray oid = st.oid.toLatin1();
                switch (st.op) {
                case GitRewriteStep::Drop:
                    list += "drop " + oid + "\n";
                    break;
                case GitRewriteStep::Squash:
                    list += "squash " + oid + "\n";
                    break;
                case GitRewriteStep::Split:
                    list += "edit " + oid + "\n";
                    split = true;
                    break;
                case GitRewriteStep::Reword: {
                    QString m = st.message;
                    m.replace("'", "'\\''");
                    list +=
                        "pick " + oid + "\nexec git commit -q --amend -m '" + m.toUtf8() + "'\n";
                    break;
                }
                default:
                    list += "pick " + oid + "\n";
                }
            }
            QFile f(todo);
            f.open(QIODevice::WriteOnly);
            f.write(list);
            f.close();
            QStringList a{"rebase", "-q", "-i", "--autostash", "--empty=drop"};
            a << (parent.isEmpty() ? QString("--root") : parent);
            t.git(a, {{"GIT_SEQUENCE_EDITOR", "cp '" + todo + "'"}});
            const QString gd = t.git({"rev-parse", "--absolute-git-dir"}).out;
            QFile done(gd + "/rebase-merge/done");
            if (split && done.open(QIODevice::ReadOnly) &&
                t.git({"diff", "--name-only", "--diff-filter=U"}).out.isEmpty()) {
                const QList<QByteArray> l = done.readAll().trimmed().split('\n');
                // -N, as the engine does: the commit's new files stay known
                // (intent to add), so an abort can still reset over them.
                if (!l.isEmpty() && l.last().startsWith("edit "))
                    t.git({"reset", "-q", "-N", "HEAD^"});
            }
        };
        return go([&](GitEngine::Done d) { e.rewrite(steps, allow, src, d); });
    }
    if (chosen == "restore_version") {
        const QString oid = recentHead.size() > 1 ? recentHead.at(1 + pick(recentHead.size() - 1))
                                                  : recentHead.value(0);
        const QString msg = chance(50) ? QString() : QString("restored");
        // As the confirmation says: the current files are saved as a version
        // first (git add -A, git commit), then every file comes back.
        m_cli = [oid, msg](Twin &t) {
            if (!t.git({"status", "--porcelain"}).out.isEmpty()) {
                t.git({"add", "-A"});
                t.git({"commit", "-q", "--allow-empty", "-m",
                       "Saved before restoring " + oid.left(7)});
            }
            t.git({"restore", "--source=" + oid, "--staged", "--worktree", "--", "."});
            t.git({"commit", "-q", "--allow-empty", "-m",
                   msg.isEmpty() ? "Restored the version " + oid.left(7) : msg});
        };
        return go([&](GitEngine::Done d) { e.restoreVersion(oid, msg, src, d); });
    }
    if (chosen == "terminal") {
        promise = Promise();
        promise.refs = false;
        promise.localRefsOnly = true;
        promise.index = promise.files = promise.inprog = promise.config = promise.server = false;
        QList<QStringList> cmds{{"commit", "-q", "--allow-empty", "-m", "typed in terminal"},
                                {"tag", fresh("ttag")},
                                {"status"}};
        if (hasHead) {
            cmds << QStringList{"checkout", "-q", "-b", fresh("tbranch")};
            if (!others.isEmpty())
                cmds << QStringList{"branch", "-f", any(others), "HEAD"};
            if (!others.isEmpty())
                cmds << QStringList{"switch", "-q", any(others)};
        }
        const QStringList c = any(cmds);
        const Sh r = git(m_repo, c);
        auto id = std::make_shared<QString>();
        auto done = std::make_shared<bool>(false);
        e.noteExternalCommand("git " + c.join(' '), r.code, r.out + r.err, GitSource::Terminal,
                              [id, done](const QString &i) {
                                  *id = i;
                                  *done = true;
                              });
        waitFor([done] { return *done; });
        GitOutcome o;
        o.ok = r.ok;
        o.entryId = *id;
        if (const GitActivityEntry *en = e.activity().find(*id))
            o.entry = *en;
        return o;
    }
    name = "noop";
    return GitOutcome();
}

QSet<QString> Fuzzer::trackedPaths() {
    QSet<QString> out;
    for (const QStringList &args :
         {QStringList{"ls-files", "-z"}, QStringList{"ls-tree", "-r", "-z", "--name-only", "HEAD"}})
        for (const QByteArray &p : git(m_repo, args).raw.split('\0'))
            if (!p.isEmpty())
                out.insert(QString::fromUtf8(p));
    return out;
}

void Fuzzer::differential(const QString &name, const GitOutcome &o, const State &s1) {
    const Cli cli = std::move(m_cli);
    m_cli = nullptr;
    const QString pre = m_seedDir + ".pre", held = m_seedDir + ".engine";
    if (!m_twin) {
        ++diffNot[name];
        return;
    }
    m_twin = false;
    if (!o.ok && o.errorKind != GitErrorKind::Conflict) {
        QDir(pre).removeRecursively(); // a refusal: checked to change nothing
        ++diffNot[name];
        return;
    }
    // The copy goes where the repository is, so every path is the same.
    const QString tag = QString("[seed %1 #%2 %3]").arg(m_seed).arg(actions).arg(name);
    if (!QDir().rename(m_seedDir, held)) {
        check(tag + " the seed folder can be moved aside", false);
        return;
    }
    const bool in = QDir().rename(pre, m_seedDir);
    Twin t{m_repo};
    State c;
    if (in) {
        cli(t);
        c = capture(m_repo, servers());
        QDir(m_seedDir).removeRecursively();
    }
    const bool back = QDir().rename(held, m_seedDir);
    check(tag + " the engine's folder is back in place", in && back);
    if (!in || !back)
        std::exit(3); // nothing after this would mean anything
    ++diffCompared[name];
    const QStringList d = diffState(c, s1, Promise());
    check(tag + " ends exactly as the same git commands typed by hand", d.isEmpty(),
          describe(o) + "\n         " + t.log.join("\n         ") +
              "\n         (git -> engine)\n         " + d.mid(0, 16).join("\n         "));
}

void Fuzzer::afterAction(const QString &name, const State &s0, const GitOutcome &o,
                         const State &s1, const Promise &promise, const QString &) {
    const QString tag = QString("[seed %1 #%2 %3]").arg(m_seed).arg(actions).arg(name);
    Coverage &cov = coverage[name];
    ++cov.runs;
    if (o.ok)
        ++cov.ok;
    if (g_verbose)
        std::printf("  %s %s\n", qPrintable(tag), qPrintable(describe(o).left(200)));
    check(tag + " engine answered", o.errorKind != "test_timeout", describe(o));
    // 1. The action itself never loses file content.
    const QSet<QString> avail1 = available(m_repo, s1);
    static const QSet<QString> indexOverwriters{"stage",        "stage_folder", "stage_all",
                                                "unstage",      "unstage_all",  "mark_resolved",
                                                "resolve",      "terminal"};
    QSet<QString> had = s0.wtBlobs;
    if (!indexOverwriters.contains(name))
        had.unite(s0.idxBlobs);
    QStringList lost = lostBlobs(had, avail1);
    check(tag + " no content lost by the action", lost.isEmpty(),
          describe(o) + "\nlost: " + lost.join(", ") +
              "\nchanged: " + diffState(s0, s1, Promise()).mid(0, 20).join("\n"));
    // 2. A failed action with no undo changed nothing.
    if (!o.ok && !o.entry.canUndo() && name != "terminal") {
        QStringList d = diffState(s0, s1, promise);
        // A pull that stops after its fetch keeps what the fetch brought:
        // new tags, like the remote-tracking branches.
        if (name == "pull")
            d.erase(std::remove_if(d.begin(), d.end(),
                                   [](const QString &l) {
                                       return l.startsWith("ref refs/tags/") &&
                                              l.contains(": <none> -> ");
                                   }),
                    d.end());
        check(tag + " a failed action changes nothing", d.isEmpty(),
              describe(o) + "\n" + d.mid(0, 20).join("\n"));
    }
    const QStringList sane = sanity(m_repo, actions % m_fsckEvery == 0);
    check(tag + " repository sane after the action", sane.isEmpty(), sane.join("\n"));
    if (!sane.isEmpty() && qEnvironmentVariableIntValue("NOTEPATRA_FUZZ_STOP") > 0)
        std::exit(3);

    if (o.entryId.isEmpty() || !o.entry.canUndo())
        return;
    const QString entryId = o.entryId;
    if (!chance(65)) {
        m_history.append(Hist{entryId, name});
        return;
    }
    // 3. Undo at once: back to the promise.
    GitEngine &e = *m_eng;
    // A copy: the log grows (and reallocates) when the undo is appended.
    const GitActivityEntry *found = e.activity().find(entryId);
    if (!found)
        return;
    const GitActivityEntry entryCopy = *found;
    const GitActivityEntry *en = &entryCopy;
    const QString opt = optionFor(*en, m_rng);
    Promise p = promise;
    const bool serverRevert = name == "push" && opt == "revert";
    if (en->undoKind == "stash_pop")
        p.stashOrder = false;
    if (name == "stash_drop")
        p.stashOrder = false;
    if (name == "tag_push" || name == "push" || name == "delete_remote_branch")
        p.remoteTracking = false; // fetch-side copies may lag
    const bool serverMovedNow = (name == "push") && chance(20);
    if (serverMovedNow)
        serverMoves();
    const State s1b = serverMovedNow ? snap() : s1;
    const GitOutcome u =
        run([&](GitEngine::Done d) { e.undo(entryId, opt, true, GitSource::Button, d); });
    const State s2 = snap();
    ++cov.undoNow;
    const QString utag = tag + " undo" + (opt.isEmpty() ? QString() : "(" + opt + ")");
    noLoss(utag);
    QSet<QString> had2 = s0.wtBlobs;
    had2.unite(s1b.wtBlobs);
    const QSet<QString> avail2 = available(m_repo, s2);
    lost = lostBlobs(had2, avail2);
    check(utag + " loses no content", lost.isEmpty(),
          describe(u) + "\nlost: " + lost.join(", "));
    const QStringList sane2 = sanity(m_repo, false);
    check(utag + " repository sane", sane2.isEmpty(), sane2.join("\n"));
    if (!u.ok) {
        ++cov.undoRefused;
        const QStringList d = diffState(s1b, s2, Promise());
        // A refused undo changes nothing (a failed one may leave the safety
        // snapshot only, which is not in the state).
        check(utag + " refused undo changes nothing", d.isEmpty(),
              describe(u) + "\n" + d.mid(0, 20).join("\n"));
        // The server may refuse by its own policy (it won't delete its
        // default branch): the stated reason is its message.
        const bool serverSaidNo = name == "push" && u.message.contains("remote: error:");
        const bool expected =
            serverMovedNow || serverSaidNo || u.errorKind == GitErrorKind::Refused;
        check(utag + " immediate undo works (or refuses for a stated reason)",
              expected && !u.message.isEmpty(), describe(u));
        return;
    }
    if (serverRevert) {
        // Revert-and-push: the server's branch has the old files again.
        const QString rb = en->undoData.value("remote_branch").toString();
        const QString old = en->undoData.value("old").toString();
        const QString srvTip = rev(m_server, "refs/heads/" + rb);
        check(utag + " server branch has the old files",
              !srvTip.isEmpty() && rev(m_server, srvTip + "^{tree}") ==
                                       rev(m_repo, old + "^{tree}"),
              describe(u));
    } else {
        // The test itself moved the server in between: those refs stay as it
        // left them; only what the push changed goes back.
        State want = s0;
        if (serverMovedNow) {
            const QString rb = "refs/heads/" + en->undoData.value("remote_branch").toString();
            want.server = s1b.server;
            for (auto it = want.server.begin(); it != want.server.end();)
                it = it.key().endsWith(":" + rb) ? want.server.erase(it) : std::next(it);
            for (auto it = s0.server.cbegin(); it != s0.server.cend(); ++it)
                if (it.key().endsWith(":" + rb))
                    want.server[it.key()] = it.value();
        }
        if (name == "continue") {
            // Undo of a finished Continue goes back to before the whole
            // operation: that HEAD and branch, nothing in progress. (Other
            // actions may have run while it was paused, and the resolution
            // work is part of the commit it takes back.)
            QStringList d;
            if (!s2.inprog.isEmpty())
                d << "still in progress: " + s2.inprog.keys().join(", ");
            if (m_havePreOp) {
                if (s2.head != m_preOp.head || s2.headOid != m_preOp.headOid)
                    d << QString("HEAD %1 %2, before the operation %3 %4")
                             .arg(s2.head, s2.headOid, m_preOp.head, m_preOp.headOid);
            }
            check(utag + " goes back to before the operation", d.isEmpty(),
                  describe(o) + "\nundo: " + describe(u) + "\n" + d.join("\n"));
        } else {
            const QStringList d = diffState(want, s2, p);
            check(utag + " restores the state", d.isEmpty(),
                  describe(o) + "\nundo: " + describe(u) + "\n" + d.mid(0, 30).join("\n"));
        }
    }
    // 4. Twice is refused and changes nothing.
    const GitOutcome u2 =
        run([&](GitEngine::Done d) { e.undo(entryId, opt, true, GitSource::Button, d); });
    const State s3 = snap();
    check(utag + " a second undo is refused", !u2.ok && u2.errorKind == GitErrorKind::Refused,
          describe(u2));
    const QStringList d3 = diffState(s2, s3, Promise());
    check(utag + " a second undo changes nothing", d3.isEmpty(), d3.mid(0, 20).join("\n"));
}

void Fuzzer::deferredUndo() {
    if (m_history.isEmpty())
        return;
    const int i = pick(m_history.size());
    const Hist h = m_history.takeAt(i);
    GitEngine &e = *m_eng;
    const GitActivityEntry *found = e.activity().find(h.id);
    if (!found || found->undone)
        return;
    const GitActivityEntry entryCopy = *found;
    const GitActivityEntry *en = &entryCopy;
    const QString opt = optionFor(*en, m_rng);
    const QString tag =
        QString("[seed %1 #%2 later undo of %3]").arg(m_seed).arg(actions).arg(h.name);
    const State s0 = snap();
    const GitOutcome u =
        run([&](GitEngine::Done d) { e.undo(h.id, opt, true, GitSource::Button, d); });
    const State s1 = snap();
    Coverage &cov = coverage[h.name];
    ++cov.undoLater;
    noLoss(tag);
    const QSet<QString> avail = available(m_repo, s1);
    const QStringList lost = lostBlobs(s0.wtBlobs, avail);
    check(tag + " loses no content", lost.isEmpty(),
          describe(u) + "\nlost: " + lost.join(", ") + "\n" + whereLost(lost, s0) +
              "\nundo data: " + QString::fromUtf8(QJsonDocument(u.data).toJson(QJsonDocument::Compact)) +
              "\nentry paths: " + QString::fromUtf8(QJsonDocument(en->undoData.value("paths").toArray()).toJson(QJsonDocument::Compact)));
    const QStringList sane = sanity(m_repo, false);
    check(tag + " repository sane", sane.isEmpty(), sane.join("\n"));
    if (!u.ok) {
        ++cov.undoRefused;
        check(tag + " refusal says why", !u.message.trimmed().isEmpty(), describe(u));
        const QStringList d = diffState(s0, s1, Promise());
        check(tag + " refused/failed undo changes nothing", d.isEmpty(),
              describe(u) + "\n" + d.mid(0, 20).join("\n"));
        return;
    }
    // Kind-specific promises that must hold however late the undo is.
    const QJsonObject d = en->undoData;
    const QString kind = en->undoKind;
    if (kind == "tag_create")
        check(tag + " tag is gone", rev(m_repo, "refs/tags/" + d.value("name").toString()).isEmpty());
    else if (kind == "tag_delete")
        check(tag + " tag is back",
              rev(m_repo, "refs/tags/" + d.value("name").toString()) == d.value("oid").toString());
    else if (kind == "branch_delete")
        check(tag + " branch is back",
              rev(m_repo, "refs/heads/" + d.value("name").toString()) == d.value("oid").toString());
    else if (kind == "branch_create")
        check(tag + " branch is gone",
              rev(m_repo, "refs/heads/" + d.value("name").toString()).isEmpty());
    else if (kind == "commit")
        check(tag + " HEAD is the parent", s1.headOid == d.value("parent").toString(),
              s1.headOid);
    else if (kind == "reset")
        check(tag + " HEAD is back", s1.headOid == d.value("prev").toString());
    else if (kind == "reset_keep") {
        // Restore version: back off the "Saved before" commit too.
        const QString want = d.value(d.contains("start") ? "start" : "to").toString();
        check(tag + " HEAD is back", s1.headOid == want, s1.headOid + " vs " + want);
    }
    else if (kind == "stash_drop")
        check(tag + " stash is back",
              s1.stash.join("\n").contains(d.value("oid").toString()));
}

void Fuzzer::runSeed() {
    makeRepos();
    if (!openEngine()) {
        check(QString("[seed %1] engine opens").arg(m_seed), false, m_eng->openError());
        return;
    }
    std::printf("== seed %u (variant %s): %d actions%s ==\n", m_seed, qPrintable(m_tag), m_steps,
                m_diff ? ", each compared with the git command line" : "");
    // Fixed dates while comparing: the same commits get the same ids.
    const QByteArray oldAuthor = qgetenv("GIT_AUTHOR_DATE"),
                     oldCommitter = qgetenv("GIT_COMMITTER_DATE");
    if (m_diff) {
        qputenv("GIT_AUTHOR_DATE", "1767225600 +0000");
        qputenv("GIT_COMMITTER_DATE", "1767225600 +0000");
    }
    struct Restore {
        bool on;
        QByteArray a, c;
        ~Restore() {
            if (!on)
                return;
            if (a.isEmpty())
                qunsetenv("GIT_AUTHOR_DATE");
            else
                qputenv("GIT_AUTHOR_DATE", a);
            if (c.isEmpty())
                qunsetenv("GIT_COMMITTER_DATE");
            else
                qputenv("GIT_COMMITTER_DATE", c);
        }
    } restoreDates{m_diff, oldAuthor, oldCommitter};
    for (int i = 0; i < m_steps; ++i) {
        if (chance(35)) {
            const State before = snap();
            userEdit();
            forgive(before, snap());
        }
        if (chance(10))
            deferredUndo();
        if (chance(15))
            serverMoves();
        if (gcMode() && chance(15))
            externalCleanup();
        QString name, option;
        Promise promise;
        State s0 = snap();
        m_haveActS0 = false;
        const GitOutcome o = act(name, promise, option);
        if (m_haveActS0) {
            forgive(s0, m_actS0);
            s0 = m_actS0;
            m_haveActS0 = false;
        }
        settle(*m_eng);
        const State s1 = snap();
        if (m_diff)
            differential(name, o, s1);
        ++actions;
        if (name == "terminal") // typed by the user
            forgive(s0, s1);
        if (s0.inprog.isEmpty() && !s1.inprog.isEmpty() && !o.entry.leftState.isEmpty()) {
            m_preOp = s0;
            m_havePreOp = true;
        }
        afterAction(name, s0, o, s1, promise, option);
        settle(*m_eng);
        if (snap().inprog.isEmpty())
            m_havePreOp = false;
    }
    // Every remaining entry, newest first: refuse cleanly or work.
    while (!m_history.isEmpty()) {
        deferredUndo();
        settle(*m_eng);
    }
    noLoss(QString("[seed %1] at the end:").arg(m_seed));
    const QStringList sane = sanity(m_repo, true);
    check(QString("[seed %1] repository sane at the end (fsck)").arg(m_seed), sane.isEmpty(),
          sane.join("\n"));
    if (gcMode())
        std::printf("  seed %u: %d terminal clean-ups (reflog expire + gc --prune=now)\n", m_seed,
                    cleanups);
    m_eng.reset();
}

void Fuzzer::externalCleanup() {
    const State before = snap();
    // What only stash entries kept: the reflog expire drops those entries
    // (the user's own stash list), so that content is the user's to lose.
    QSet<QString> viaRefs = before.wtBlobs;
    viaRefs.unite(before.idxBlobs);
    for (const QString &l : lines(git(m_repo, {"rev-list", "--objects", "--all"}).out))
        viaRefs.insert(l.section(' ', 0, 0));
    const QSet<QString> all = available(m_repo, before);
    git(m_repo, {"reflog", "expire", "--expire=now", "--expire-unreachable=now", "--all"});
    const Sh gc = git(m_repo, {"gc", "-q", "--prune=now"});
    check(QString("[seed %1 #%2] terminal gc --prune=now ran").arg(m_seed).arg(actions), gc.ok,
          gc.err);
    ++cleanups;
    const QSet<QString> now = recoverable(m_repo, snap());
    for (auto it = m_seen.begin(); it != m_seen.end();)
        it = (!now.contains(it.key()) && all.contains(it.key()) && !viaRefs.contains(it.key()))
                 ? m_seen.erase(it)
                 : std::next(it);
    noLoss(QString("[seed %1 #%2 after a terminal gc]").arg(m_seed).arg(actions));
}

// ── Fixed regressions ──────────────────────────────────────────────────
// One deterministic scenario per bug the fuzz or the review found. Each is
// the bug's real shape: it fails on the code before the fix.

struct Lab {
    QString name, dir, repo, server;
    std::unique_ptr<GitEngine> eng;
    Lab(const QString &base, const QString &title) : name(title) {
        // The folder is named after the case, less what Windows forbids in a
        // name: with the ':' of "R12 sparse checkout: ..." nothing was built.
        dir = base + "/" + QString(title).replace(QRegularExpression("[<>:\"|?*]"), "-");
        QDir(dir).removeRecursively();
        QDir().mkpath(dir);
        repo = dir + "/repo " + QString::fromUtf8("ü");
        server = dir + "/server.git";
        git(dir, {"init", "-q", "--bare", server});
        QDir().mkpath(repo);
        git(repo, {"init", "-q"});
        std::printf("== %s ==\n", qPrintable(name));
    }
    ~Lab() {
        if (eng)
            settle(*eng);
    }
    QString commitFile(const QString &path, const QByteArray &bytes, const QString &msg) {
        put(repo, path, bytes);
        git(repo, {"add", "--", path});
        git(repo, {"commit", "-q", "-m", msg});
        return rev(repo, "HEAD");
    }
    GitEngine &open() {
        eng.reset(new GitEngine(repo));
        bool done = false;
        eng->whenOpen([&](bool, const QString &) { done = true; });
        waitFor([&] { return done; });
        return *eng;
    }
    GitOutcome undo(const GitOutcome &o, const QString &opt = {}) {
        const QString id = o.entryId;
        return run([&](GitEngine::Done d) { eng->undo(id, opt, true, GitSource::Button, d); });
    }
    State state() {
        return capture(repo, {server});
    }
    QByteArray read(const QString &rel) {
        QFile f(repo + "/" + rel);
        return f.open(QIODevice::ReadOnly) ? f.readAll() : QByteArray("<missing>");
    }
    QStringList conflicted() {
        QStringList out;
        const GitStatus st = GitStatus::parsePorcelainV2(
            git(repo, {"status", "--porcelain=v2", "-z", "--untracked-files=all"}).raw);
        for (const GitStatusEntry &e : st.conflicts())
            out << e.path;
        return out;
    }
    bool reachable(const QByteArray &content) {
        return available(repo, state()).contains(QString::fromLatin1(blobId(content)));
    }
    QString gitDir() {
        return git(repo, {"rev-parse", "--absolute-git-dir"}).out;
    }
    // A command typed in the Git tool's terminal.
    QString terminal(const QStringList &args) {
        settle(*eng);
        const Sh r = git(repo, args);
        auto id = std::make_shared<QString>();
        auto done = std::make_shared<bool>(false);
        eng->noteExternalCommand("git " + args.join(' '), r.code, r.out + r.err,
                                 GitSource::Terminal, [id, done](const QString &i) {
                                     *id = i;
                                     *done = true;
                                 });
        waitFor([done] { return *done; });
        return *id;
    }
    // f.txt conflicts between main and `other` (and `other2`).
    void conflictSetup() {
        commitFile("f.txt", "base\n", "base");
        commitFile("g.txt", "g base\n", "g");
        git(repo, {"branch", "other"});
        git(repo, {"branch", "other2"});
        git(repo, {"checkout", "-q", "other"});
        commitFile("f.txt", "theirs\n", "theirs");
        git(repo, {"checkout", "-q", "other2"});
        commitFile("f.txt", "theirs two\n", "theirs two");
        git(repo, {"checkout", "-q", "main"});
        commitFile("f.txt", "ours\n", "ours");
    }
};

static void runRegressions(const QString &base) {
    std::printf("\n==== fixed regressions ====\n");
    const bool was = g_verbose;
    g_verbose = true;

    {
        Lab L(base, "R1 undo of mark-resolved keeps the hand resolution");
        L.conflictSetup();
        GitEngine &e = L.open();
        const GitOutcome m = run([&](GitEngine::Done d) { e.merge("other", false, GitSource::Button, d); });
        check("R1 setup: the merge stops on a conflict", !m.ok && m.errorKind == GitErrorKind::Conflict, describe(m));
        put(L.repo, "f.txt", "my careful resolution\n");
        const GitOutcome mr = run([&](GitEngine::Done d) { e.markResolved({"f.txt"}, GitSource::Button, d); });
        check("R1 mark resolved", mr.ok && mr.entry.canUndo(), describe(mr));
        const GitOutcome u = L.undo(mr);
        check("R1 undo keeps the hand resolution in the file",
              u.ok && L.read("f.txt") == "my careful resolution\n",
              describe(u) + "\nfile: " + QString::fromUtf8(L.read("f.txt")));
        check("R1 undo marks the file conflicted again", L.conflicted().contains("f.txt"));
    }
    {
        Lab L(base, "R1b after the merge is committed, mark-resolved can't be undone");
        L.conflictSetup();
        GitEngine &e = L.open();
        run([&](GitEngine::Done d) { e.merge("other", false, GitSource::Button, d); });
        put(L.repo, "f.txt", "resolved\n");
        const GitOutcome mr = run([&](GitEngine::Done d) { e.markResolved({"f.txt"}, GitSource::Button, d); });
        const GitOutcome c = run([&](GitEngine::Done d) { e.continueOperation(GitSource::Button, d); });
        const State s0 = L.state();
        const GitOutcome u = L.undo(mr);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R1b the undo is refused and the index stays clean", c.ok && !u.ok && d.isEmpty(),
              describe(u) + "\n" + d.join("\n"));
    }
    {
        Lab L(base, "R2 undo of keep-theirs brings the hand edits back");
        L.conflictSetup();
        GitEngine &e = L.open();
        run([&](GitEngine::Done d) { e.merge("other", false, GitSource::Button, d); });
        put(L.repo, "f.txt", "half-done hand edit\n");
        const GitOutcome rc = run([&](GitEngine::Done d) { e.resolveConflict("f.txt", "theirs", GitSource::Button, d); });
        check("R2 keep theirs", rc.ok && L.read("f.txt") == "theirs\n", describe(rc));
        const GitOutcome u = L.undo(rc);
        check("R2 undo puts the hand edit back",
              u.ok && L.read("f.txt") == "half-done hand edit\n",
              describe(u) + "\nfile: " + QString::fromUtf8(L.read("f.txt")));
        check("R2 undo marks the file conflicted again", L.conflicted().contains("f.txt"));
    }
    {
        Lab L(base, "R3 undo of a conflicted merge keeps a copy of the resolution in progress");
        L.conflictSetup();
        GitEngine &e = L.open();
        const GitOutcome m = run([&](GitEngine::Done d) { e.merge("other", false, GitSource::Button, d); });
        put(L.repo, "f.txt", "resolution in progress\n");
        const GitOutcome u = L.undo(m);
        check("R3 undo aborts the merge", u.ok && L.state().inprog.isEmpty(), describe(u));
        check("R3 the half-done resolution is kept in a safety copy",
              L.reachable("resolution in progress\n"));
    }
    {
        Lab L(base, "R3b undo of an old merge never aborts a newer one");
        L.conflictSetup();
        GitEngine &e = L.open();
        const GitOutcome m1 = run([&](GitEngine::Done d) { e.merge("other", false, GitSource::Button, d); });
        L.terminal({"merge", "--abort"});
        L.terminal({"merge", "other2"});
        put(L.repo, "f.txt", "work on the second merge\n");
        const State s0 = L.state();
        const GitOutcome u = L.undo(m1);
        const State s1 = L.state();
        const QStringList d = diffState(s0, s1, Promise());
        check("R3b the newer merge and its work are left alone", !u.ok && d.isEmpty(),
              describe(u) + "\n" + d.join("\n"));
    }
    {
        Lab L(base, "R4 undo of Continue goes back to the start of THIS operation");
        L.conflictSetup();
        git(L.repo, {"checkout", "-q", "-b", "picks", "main~1"});
        const QString pick = L.commitFile("f.txt", "picked\n", "to pick");
        git(L.repo, {"checkout", "-q", "main"});
        GitEngine &e = L.open();
        run([&](GitEngine::Done d) { e.merge("other", false, GitSource::Button, d); });
        L.terminal({"merge", "--abort"});
        put(L.repo, "new.txt", "new\n");
        run([&](GitEngine::Done d) { e.stage({"new.txt"}, GitSource::Button, d); });
        const GitOutcome c1 = run([&](GitEngine::Done d) { e.commit("C1", false, GitSource::Button, d); });
        const QString c1oid = rev(L.repo, "HEAD");
        L.terminal({"cherry-pick", pick});
        put(L.repo, "f.txt", "resolved pick\n");
        run([&](GitEngine::Done d) { e.markResolved({"f.txt"}, GitSource::Button, d); });
        const GitOutcome cont = run([&](GitEngine::Done d) { e.continueOperation(GitSource::Button, d); });
        check("R4 setup: commit, cherry-pick resolved and continued", c1.ok && cont.ok, describe(cont));
        const QString picked = rev(L.repo, "HEAD");
        const GitOutcome u = L.undo(cont);
        check("R4 undo of Continue goes back to the commit made before the cherry-pick "
              "(or refuses), never further",
              (u.ok && rev(L.repo, "HEAD") == c1oid) || (!u.ok && rev(L.repo, "HEAD") == picked),
              describe(u) + "\nHEAD " + rev(L.repo, "HEAD") + " expected " + c1oid);
    }
    {
        Lab L(base, "R5 undo of a merge keeps unrelated staged changes");
        L.commitFile("f.txt", "one\n", "1");
        L.commitFile("s.txt", "s\n", "s");
        git(L.repo, {"checkout", "-q", "-b", "feature"});
        L.commitFile("f.txt", "two\n", "2");
        git(L.repo, {"checkout", "-q", "main"});
        put(L.repo, "s.txt", "staged\n");
        git(L.repo, {"add", "s.txt"});
        put(L.repo, "s.txt", "staged and more\n");
        GitEngine &e = L.open();
        const State s0 = L.state();
        const GitOutcome m = run([&](GitEngine::Done d) { e.merge("feature", false, GitSource::Button, d); });
        const GitOutcome u = L.undo(m);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R5 undo restores the index exactly", m.ok && u.ok && d.isEmpty(),
              describe(m) + "\n" + describe(u) + "\n" + d.join("\n"));
    }
    {
        Lab L(base, "R6 an undo that had nothing to do still counts");
        L.commitFile("f.txt", "1\n", "1");
        const QString a = L.commitFile("f.txt", "2\n", "2");
        GitEngine &e = L.open();
        QVector<GitRewriteStep> steps(1);
        steps[0].oid = a;
        const GitOutcome rw = run([&](GitEngine::Done d) { e.rewrite(steps, false, GitSource::Button, d); });
        const GitOutcome u1 = L.undo(rw);
        const GitOutcome u2 = L.undo(rw);
        check("R6 a second undo is refused", rw.ok && u1.ok && !u2.ok, describe(u1) + "\n" + describe(u2));
    }
    {
        Lab L(base, "R7 an undo of a stash that fails changes nothing");
        L.commitFile("f.txt", "base\n", "base");
        L.commitFile("g.txt", "g\n", "g");
        GitEngine &e = L.open();
        put(L.repo, "f.txt", "stashed change\n");
        const GitOutcome sp = run([&](GitEngine::Done d) { e.stashPush(QString(), false, GitSource::Button, d); });
        L.commitFile("f.txt", "committed since\n", "moved on");
        put(L.repo, "g.txt", "staged g\n");
        git(L.repo, {"add", "g.txt"});
        const State s0 = L.state();
        const GitOutcome u = L.undo(sp);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R7 the undo either works or leaves files, index and stash alone",
              u.ok || d.isEmpty(), describe(u) + "\n" + d.join("\n"));
    }
    {
        Lab L(base, "R8 a split of a commit that adds a file can be undone");
        L.commitFile("f.txt", "a\n", "1");
        const QString b = L.commitFile("added.txt", "new\n", "adds a file");
        GitEngine &e = L.open();
        QVector<GitRewriteStep> steps(1);
        steps[0].oid = b;
        steps[0].op = GitRewriteStep::Split;
        const GitOutcome rw = run([&](GitEngine::Done d) { e.rewrite(steps, false, GitSource::Button, d); });
        check("R8 the rewrite stops for the split", rw.entry.leftState == "rebasing", describe(rw));
        const GitOutcome u = L.undo(rw);
        check("R8 undo goes back", u.ok && rev(L.repo, "HEAD") == b && L.state().inprog.isEmpty(),
              describe(u));
        const GitOutcome ab = run([&](GitEngine::Done d) { e.abortOperation(GitSource::Button, d); });
        Q_UNUSED(ab)
    }
    {
        Lab L(base, "R9 Restore version keeps staged-only content");
        const QString v1 = L.commitFile("f.txt", "one\n", "v1");
        L.commitFile("f.txt", "two\n", "v2");
        put(L.repo, "s.txt", "staged only\n");
        git(L.repo, {"add", "s.txt"});
        put(L.repo, "s.txt", "worktree version\n");
        GitEngine &e = L.open();
        const GitOutcome rv = run([&](GitEngine::Done d) { e.restoreVersion(v1, QString(), GitSource::Button, d); });
        check("R9 restore works", rv.ok, describe(rv));
        check("R9 the staged-only version is kept", L.reachable("staged only\n"));
    }
#ifndef Q_OS_WIN
    for (int which = 1; which <= 2; ++which) {
        Lab L(base, QString("R9b Restore version with a commit hook failing on commit %1").arg(which));
        const QString v1 = L.commitFile("f.txt", "one\n", "v1");
        L.commitFile("f.txt", "two\n", "v2");
        const QString hook = L.repo + "/.git/hooks/pre-commit";
        put(L.repo, ".git/hooks/pre-commit",
            which == 1 ? QByteArray("#!/bin/sh\necho 'hook says no' >&2\nexit 1\n")
                       : QByteArray("#!/bin/sh\nm=\"$(git rev-parse --git-dir)/hook-ran\"\n"
                                    "if [ -e \"$m\" ]; then echo 'hook says no' >&2; exit 1; fi\n"
                                    "touch \"$m\"\nexit 0\n"));
        QFile::setPermissions(hook, QFile::permissions(hook) | QFile::ExeOwner | QFile::ExeUser);
        put(L.repo, "s.txt", "staged\n");
        git(L.repo, {"add", "s.txt"});
        put(L.repo, "s.txt", "staged plus more\n");
        GitEngine &e = L.open();
        const State s0 = L.state();
        const GitOutcome rv = run([&](GitEngine::Done d) { e.restoreVersion(v1, QString(), GitSource::Button, d); });
        const QStringList d = diffState(s0, L.state(), Promise());
        check(QString("R9b failing on commit %1: nothing changed").arg(which), !rv.ok && d.isEmpty(),
              describe(rv) + "\n" + d.join("\n"));
    }
#endif
    {
        Lab L(base, "R10 undo of a push with -u takes the link back too");
        L.commitFile("f.txt", "1\n", "1");
        git(L.repo, {"remote", "add", "origin", L.server});
        git(L.repo, {"push", "-q", "origin", "main"});
        git(L.repo, {"checkout", "-q", "-b", "topic"});
        L.commitFile("t.txt", "t\n", "t");
        GitEngine &e = L.open();
        const State s0 = L.state();
        const GitOutcome p = run([&](GitEngine::Done d) { e.push("origin", "topic", true, GitSource::Button, d); });
        const GitOutcome u = L.undo(p, "force_back");
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R10 undo restores server and config", p.ok && u.ok && d.isEmpty(),
              describe(u) + "\n" + d.join("\n"));
    }
    {
        Lab L(base, "R11 a rewrite from the first commit keeps the repository fsck-clean");
        const QString c1 = L.commitFile("f.txt", "1\n", "1");
        const QString c2 = L.commitFile("g.txt", "2\n", "2");
        GitEngine &e = L.open();
        QVector<GitRewriteStep> steps(2);
        steps[0].oid = c1;
        steps[1].oid = c2;
        steps[1].op = GitRewriteStep::Split;
        const GitOutcome rw = run([&](GitEngine::Done d) { e.rewrite(steps, false, GitSource::Button, d); });
        const QStringList sane = sanity(L.repo, true);
        check("R11 fsck is clean while the rewrite is paused", rw.entry.leftState == "rebasing" && sane.isEmpty(),
              describe(rw) + "\n" + sane.join("\n"));
        L.undo(rw);
    }
    {
        Lab L(base, "R12 sparse checkout: undo of discard all leaves no phantom deletions");
        put(L.repo, "in/a.txt", "a\n");
        put(L.repo, "out/b.txt", "b\n");
        git(L.repo, {"add", "-A"});
        git(L.repo, {"commit", "-q", "-m", "1"});
        const Sh sp = git(L.repo, {"sparse-checkout", "set", "in"});
        put(L.repo, "in/a.txt", "changed\n");
        GitEngine &e = L.open();
        const State s0 = L.state();
        const GitOutcome da = run([&](GitEngine::Done d) { e.discardAll(false, GitSource::Button, d); });
        const GitOutcome u = L.undo(da);
        const QString st = git(L.repo, {"status", "--porcelain"}).out;
        check("R12 status after undo shows only the restored change",
              !sp.ok || (da.ok && u.ok && st == "M in/a.txt"), describe(u) + "\nstatus:\n" + st);
        Q_UNUSED(s0)
    }
    {
        Lab L(base, "R12b a file marked skip-worktree by hand stays marked after an undo");
        L.commitFile("local.cfg", "shared\n", "1");
        L.commitFile("f.txt", "1\n", "2");
        git(L.repo, {"update-index", "--skip-worktree", "local.cfg"});
        put(L.repo, "local.cfg", "my machine only\n");
        put(L.repo, "f.txt", "changed\n");
        GitEngine &e = L.open();
        const GitOutcome dc = run([&](GitEngine::Done d) { e.discard({"f.txt"}, GitSource::Button, d); });
        const GitOutcome sp = run([&](GitEngine::Done d) { e.stashPush(QString(), false, GitSource::Button, d); });
        Q_UNUSED(sp)
        put(L.repo, "f.txt", "changed again\n");
        const GitOutcome da = run([&](GitEngine::Done d) { e.discardAll(false, GitSource::Button, d); });
        const GitOutcome u = L.undo(da);
        const QString tags = git(L.repo, {"ls-files", "-t", "local.cfg"}).out;
        check("R12b local.cfg is still skip-worktree with its local content",
              dc.ok && u.ok && tags.startsWith("S ") && L.read("local.cfg") == "my machine only\n",
              describe(u) + "\nls-files -t: " + tags + "\nfile: " + QString::fromUtf8(L.read("local.cfg")));
    }
    {
        Lab L(base, "R13 core.autocrlf: discard + undo gives back the exact bytes");
        git(L.repo, {"config", "core.autocrlf", "true"});
        L.commitFile("lf.txt", "one\ntwo\n", "1");
        put(L.repo, "lf.txt", "one\ntwo\nthree\n");
        GitEngine &e = L.open();
        const GitOutcome dc = run([&](GitEngine::Done d) { e.discard({"lf.txt"}, GitSource::Button, d); });
        const GitOutcome u = L.undo(dc);
        check("R13 the file has its own line endings again", u.ok && L.read("lf.txt") == "one\ntwo\nthree\n",
              describe(u) + "\nbytes: " + QString::fromLatin1(L.read("lf.txt").toPercentEncoding()));
    }
    for (int variant = 0; variant < 2; ++variant) {
        Lab L(base, variant == 0 ? QString("R13b autocrlf: discard all, new files too, then undo")
                                 : QString("R13b eol=crlf attribute: discard all, then undo"));
        if (variant == 0) {
            git(L.repo, {"config", "core.autocrlf", "true"});
        } else {
            put(L.repo, ".gitattributes", "*.txt text eol=crlf\n");
            git(L.repo, {"add", ".gitattributes"});
        }
        L.commitFile("crlf.txt", "a\r\nb\r\n", "1");
        put(L.repo, "crlf.txt", "a\r\nb\r\nc\r\n");
        put(L.repo, "new lf.txt", "x\ny\n");
        put(L.repo, "mixed.txt", "p\r\nq\n");
        GitEngine &e = L.open();
        const GitOutcome da = run([&](GitEngine::Done d) { e.discardAll(true, GitSource::Button, d); });
        const GitOutcome u = L.undo(da);
        check(L.name + ": every file has its exact bytes back",
              da.ok && u.ok && L.read("crlf.txt") == "a\r\nb\r\nc\r\n" &&
                  L.read("new lf.txt") == "x\ny\n" && L.read("mixed.txt") == "p\r\nq\n",
              describe(u) + "\n" + QString::fromLatin1(L.read("crlf.txt").toPercentEncoding()) +
                  " | " + QString::fromLatin1(L.read("new lf.txt").toPercentEncoding()) + " | " +
                  QString::fromLatin1(L.read("mixed.txt").toPercentEncoding()));
    }
    {
        Lab L(base, "R14 a rewrite keeps staged-only content");
        L.commitFile("f.txt", "1\n", "1");
        const QString c2 = L.commitFile("g.txt", "2\n", "2");
        put(L.repo, "s.txt", "staged only\n");
        git(L.repo, {"add", "s.txt"});
        put(L.repo, "s.txt", "worktree version\n");
        GitEngine &e = L.open();
        QVector<GitRewriteStep> steps(1);
        steps[0].oid = c2;
        steps[0].op = GitRewriteStep::Reword;
        steps[0].message = "reworded";
        const GitOutcome rw = run([&](GitEngine::Done d) { e.rewrite(steps, false, GitSource::Button, d); });
        check("R14 rewrite works", rw.ok, describe(rw));
        check("R14 the staged-only version is kept", L.reachable("staged only\n"));
    }
    {
        Lab L(base, "R15 discard of a conflicted file, then undo, brings the conflict back");
        L.conflictSetup();
        GitEngine &e = L.open();
        run([&](GitEngine::Done d) { e.merge("other", false, GitSource::Button, d); });
        const State s0 = L.state();
        const GitOutcome dc = run([&](GitEngine::Done d) { e.discard({"f.txt"}, GitSource::Button, d); });
        const GitOutcome u = L.undo(dc);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R15 undo restores the conflict exactly", dc.ok && u.ok && d.isEmpty(),
              describe(dc) + "\n" + describe(u) + "\n" + d.join("\n"));
    }
    {
        Lab L(base, "R15b discard one of two conflicted files");
        L.commitFile("f.txt", "base\n", "base");
        L.commitFile("g.txt", "base g\n", "g");
        git(L.repo, {"checkout", "-q", "-b", "other"});
        put(L.repo, "f.txt", "theirs\n");
        put(L.repo, "g.txt", "theirs g\n");
        git(L.repo, {"commit", "-q", "-am", "theirs"});
        git(L.repo, {"checkout", "-q", "main"});
        put(L.repo, "f.txt", "ours\n");
        put(L.repo, "g.txt", "ours g\n");
        git(L.repo, {"commit", "-q", "-am", "ours"});
        GitEngine &e = L.open();
        run([&](GitEngine::Done d) { e.merge("other", false, GitSource::Button, d); });
        const State s0 = L.state();
        const GitOutcome dc = run([&](GitEngine::Done d) { e.discard({"f.txt"}, GitSource::Button, d); });
        const GitOutcome u = L.undo(dc);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R15b discard works mid-conflict and undo restores it", dc.ok && u.ok && d.isEmpty(),
              describe(dc) + "\n" + describe(u) + "\n" + d.join("\n"));
    }
    {
        Lab L(base, "R16 reset --hard never silently overwrites a big untracked file");
        const QString c1 = L.commitFile("big.bin", "v1\n", "1");
        git(L.repo, {"rm", "-q", "big.bin"});
        git(L.repo, {"commit", "-q", "-m", "2"});
        QByteArray big(65 * 1024 * 1024 + 17, 'B');
        big.replace(0, 10, "BIG FILE\n\n");
        put(L.repo, "big.bin", big);
        GitEngine &e = L.open();
        const GitOutcome r = run([&](GitEngine::Done d) { e.resetTo(c1, "hard", GitSource::Button, d); });
        check("R16 the big untracked file is still there or kept",
              L.read("big.bin") == big || L.reachable(big), describe(r));
    }
    {
        Lab L(base, "R16b discard all (keep new files) never overwrites a big untracked file");
        L.commitFile("big.bin", "v1\n", "1");
        git(L.repo, {"rm", "-q", "--cached", "big.bin"});
        QByteArray big(65 * 1024 * 1024 + 5, 'C');
        put(L.repo, "big.bin", big);
        put(L.repo, "other.txt", "x\n");
        GitEngine &e = L.open();
        const GitOutcome r = run([&](GitEngine::Done d) { e.discardAll(false, GitSource::Button, d); });
        check("R16b the big untracked file is still there or kept",
              L.read("big.bin") == big || L.reachable(big), describe(r));
    }
#ifndef Q_OS_WIN
    {
        Lab L(base, "R17 cancelling a commit leaves no index.lock behind");
        L.commitFile("f.txt", "1\n", "1");
        const QString hook = L.repo + "/.git/hooks/pre-commit";
        put(L.repo, ".git/hooks/pre-commit", "#!/bin/sh\nsleep 8\nexit 0\n");
        QFile::setPermissions(hook, QFile::permissions(hook) | QFile::ExeOwner | QFile::ExeUser);
        put(L.repo, "f.txt", "2\n");
        git(L.repo, {"add", "f.txt"});
        GitEngine &e = L.open();
        auto done = std::make_shared<bool>(false);
        auto out = std::make_shared<GitOutcome>();
        e.commit("slow", false, GitSource::Button, [done, out](const GitOutcome &o) {
            *out = o;
            *done = true;
        });
        const QString lock = L.gitDir() + "/index.lock";
        waitFor([&] { return QFileInfo::exists(lock); }, 10000);
        e.cancelRunning();
        waitFor([done] { return *done; }, 30000);
        check("R17 the commit reports cancelled", *done && out->errorKind == GitErrorKind::Cancelled,
              describe(*out));
        check("R17 no index.lock is left", !QFileInfo::exists(lock));
        put(L.repo, ".git/hooks/pre-commit", "#!/bin/sh\nexit 0\n");
        const GitOutcome c = run([&](GitEngine::Done d) { e.commit("again", false, GitSource::Button, d); });
        check("R17 the next commit works", c.ok, describe(c));
    }
    {
        Lab L(base, "R18 a sign-in request never runs an askpass program");
        L.commitFile("f.txt", "1\n", "1");
        QTcpServer srv;
        srv.listen(QHostAddress::LocalHost);
        QObject::connect(&srv, &QTcpServer::newConnection, [&srv]() {
            while (QTcpSocket *s = srv.nextPendingConnection()) {
                QObject::connect(s, &QTcpSocket::readyRead, s, [s]() {
                    s->readAll();
                    s->write("HTTP/1.1 401 Unauthorized\r\nWWW-Authenticate: Basic realm=\"x\"\r\n"
                             "Content-Length: 0\r\nConnection: close\r\n\r\n");
                    s->disconnectFromHost();
                });
            }
        });
        const QString marker = L.dir + "/askpass-ran";
        const QString script = L.dir + "/askpass.sh";
        put(L.dir, "askpass.sh", QString("#!/bin/sh\ntouch '%1'\nsleep 20\necho secret\n").arg(marker).toUtf8());
        QFile::setPermissions(script, QFile::permissions(script) | QFile::ExeOwner | QFile::ExeUser);
        const QByteArray oldAsk = qgetenv("SSH_ASKPASS");
        npSetEnv("SSH_ASKPASS", script);
        GitEngine &e = L.open();
        QElapsedTimer t;
        t.start();
        const GitOutcome r = run([&](GitEngine::Done d) {
            e.testRemote(QString("http://127.0.0.1:%1/repo.git").arg(srv.serverPort()), d);
        });
        const qint64 ms = t.elapsed();
        if (oldAsk.isEmpty())
            qunsetenv("SSH_ASKPASS");
        else
            qputenv("SSH_ASKPASS", oldAsk);
        check("R18 needs_sign_in comes back fast, no askpass ran",
              r.errorKind == GitErrorKind::NeedsSignIn && ms < 15000 && !QFileInfo::exists(marker),
              describe(r) + QString(" after %1 ms, askpass ran: %2").arg(ms).arg(QFileInfo::exists(marker)));
    }
    {
        Lab L(base, "R18b a server that never answers: the probe stops with a clear message");
        L.commitFile("f.txt", "1\n", "1");
        QTcpServer silent; // accepts the connection, never answers
        silent.listen(QHostAddress::LocalHost);
        GitEngine &e = L.open();
        QElapsedTimer t;
        t.start();
        const GitOutcome r = run([&](GitEngine::Done d) {
            e.testRemote(QString("http://127.0.0.1:%1/repo.git").arg(silent.serverPort()), d);
        });
        const qint64 ms = t.elapsed();
        check("R18b timeout within 20 s, saying the server didn't answer",
              r.errorKind == GitErrorKind::Timeout && ms < 20000 &&
                  r.message.contains("didn't answer"),
              describe(r) + QString(" after %1 ms").arg(ms));
    }
#endif
    {
        Lab L(base, "R19 a torn last line in the activity log does not swallow the next entry");
        L.commitFile("f.txt", "1\n", "1");
        GitEngine &e = L.open();
        const QString log = L.gitDir() + "/notepatra/activity.jsonl";
        QDir().mkpath(QFileInfo(log).absolutePath());
        {
            QFile f(log);
            f.open(QIODevice::WriteOnly | QIODevice::Append);
            f.write("{\"id\":\"20261224T000000000-dead\",\"time\":\"2026-12-24T00:00:00.000Z\",\"acti");
        }
        const GitOutcome t = run([&](GitEngine::Done d) { e.tagCreate("t1", QString(), QString(), GitSource::Button, d); });
        settle(e);
        L.eng.reset();
        GitEngine &e2 = L.open();
        check("R19 the entry after a torn line survives a reload",
              t.ok && e2.activity().find(t.entryId) != nullptr, describe(t));
    }
    {
        Lab L(base, "R20 pull never takes a refspec as a branch name");
        L.commitFile("f.txt", "1\n", "1");
        git(L.repo, {"remote", "add", "origin", L.server});
        git(L.repo, {"push", "-q", "-u", "origin", "main"});
        git(L.repo, {"branch", "feature"});
        git(L.repo, {"checkout", "-q", "feature"});
        const QString local = L.commitFile("g.txt", "local work\n", "local only");
        git(L.repo, {"checkout", "-q", "main"});
        GitEngine &e = L.open();
        const GitOutcome p1 = run([&](GitEngine::Done d) { e.pull("origin", "+main:feature", GitSource::Mcp, d); });
        const GitOutcome p2 = run([&](GitEngine::Done d) {
            e.pullFastForwardOnly("origin", "+main:feature", GitSource::Mcp, d);
        });
        check("R20 both pulls refuse and feature keeps its commit",
              !p1.ok && !p2.ok && rev(L.repo, "refs/heads/feature") == local,
              describe(p1) + "\n" + describe(p2) + "\nfeature at " + rev(L.repo, "refs/heads/feature"));
    }
    {
        Lab L(base, "R21 undo of restore version puts branch, files and staging back");
        const QString v1 = L.commitFile("f.txt", "one\n", "v1");
        L.commitFile("f.txt", "two\n", "v2");
        put(L.repo, "s.txt", "staged new\n");
        git(L.repo, {"add", "s.txt"});
        put(L.repo, "f.txt", "uncommitted\n");
        const State s0 = L.state();
        GitEngine &e = L.open();
        const GitOutcome rv = run([&](GitEngine::Done d) { e.restoreVersion(v1, QString(), GitSource::Button, d); });
        const GitOutcome u = L.undo(rv);
        Promise p;
        p.remoteTracking = false;
        const QStringList d = diffState(s0, L.state(), p);
        check("R21 restore then undo leaves everything as before", rv.ok && u.ok && d.isEmpty(),
              describe(rv) + "\n" + describe(u) + "\n" + d.join("\n"));
    }
    {
        Lab L(base, "R22 reset during a cherry-pick is refused, the pick stays");
        L.conflictSetup();
        GitEngine &e = L.open();
        const QString theirs = rev(L.repo, "other");
        const GitOutcome cp = run([&](GitEngine::Done d) { e.cherryPick(theirs, GitSource::Button, d); });
        const QString pick = git(L.repo, {"rev-parse", "-q", "--verify", "CHERRY_PICK_HEAD"}).out;
        const State s0 = L.state();
        const GitOutcome r = run([&](GitEngine::Done d) { e.resetTo("HEAD", "mixed", GitSource::Button, d); });
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R22 setup: the pick stops on a conflict", !cp.ok && !pick.isEmpty(), describe(cp));
        check("R22 reset refuses and changes nothing", !r.ok && d.isEmpty(),
              describe(r) + "\n" + d.join("\n"));
    }
    {
        Lab L(base, "R23 a mixed reset keeps a staged-only version");
        L.commitFile("f.txt", "1\n", "1");
        L.commitFile("g.txt", "2\n", "2");
        put(L.repo, "f.txt", "staged only\n");
        git(L.repo, {"add", "f.txt"});
        put(L.repo, "f.txt", "worktree\n");
        GitEngine &e = L.open();
        const GitOutcome r = run([&](GitEngine::Done d) { e.resetTo("HEAD~1", "mixed", GitSource::Button, d); });
        check("R23 reset works and the staged-only version is kept",
              r.ok && L.reachable("staged only\n"), describe(r));
    }
    {
        Lab L(base, "R24 undo of a rewrite puts the staging back");
        L.commitFile("f.txt", "1\n", "1");
        const QString c2 = L.commitFile("g.txt", "2\n", "2");
        put(L.repo, "f.txt", "staged edit\n");
        git(L.repo, {"add", "f.txt"});
        put(L.repo, "g.txt", "unstaged edit\n");
        const State s0 = L.state();
        GitEngine &e = L.open();
        QVector<GitRewriteStep> steps(1);
        steps[0].oid = c2;
        steps[0].op = GitRewriteStep::Reword;
        steps[0].message = "reworded";
        const GitOutcome rw = run([&](GitEngine::Done d) { e.rewrite(steps, false, GitSource::Button, d); });
        const GitOutcome u = L.undo(rw);
        Promise p;
        p.remoteTracking = false;
        const QStringList d = diffState(s0, L.state(), p);
        check("R24 rewrite then undo leaves history, files and staging as before",
              rw.ok && u.ok && d.isEmpty(), describe(rw) + "\n" + describe(u) + "\n" + d.join("\n"));
    }
    for (int variant = 0; variant < 3; ++variant) {
        // git restore deletes a folder (new files in it too) to put a file
        // back, and a file to put a folder back. Undo must not do that.
        static const char *names[] = {"R25 undo of a discard where the file became a folder",
                                      "R25b undo of discard all where the file became a folder",
                                      "R25c undo of a discard where the folder became a file"};
        Lab L(base, names[variant]);
        const bool dirWas = variant == 2;
        const QString tracked = dirWas ? "d/a.txt" : "docs";
        L.commitFile(tracked, "base\n", "1");
        put(L.repo, tracked, "modified\n");
        GitEngine &e = L.open();
        const GitOutcome dc = variant == 1 ? run([&](GitEngine::Done d) { e.discardAll(false, GitSource::Button, d); })
                                           : run([&](GitEngine::Done d) { e.discard({tracked}, GitSource::Button, d); });
        QString newWork;
        if (dirWas) {
            QDir(L.repo + "/d").removeRecursively();
            put(L.repo, "d", "precious new work\n");
            newWork = "d";
        } else {
            QFile::remove(L.repo + "/docs");
            put(L.repo, "docs/new.md", "precious new work\n");
            newWork = "docs/new.md";
        }
        const GitOutcome u = L.undo(dc);
        check(QString(names[variant]).left(4).trimmed() +
                  " the new work is still on disk (the undo refuses or keeps it)",
              dc.ok && L.read(newWork) == "precious new work\n" &&
                  (u.ok || !u.message.isEmpty()),
              describe(dc) + "\n" + describe(u) + "\n" + newWork + ": " + L.read(newWork));
    }
    {
        Lab L(base, "R25d a submodule is not a folder in the way");
        const QString subSrc = L.dir + "/sub-src";
        QDir().mkpath(subSrc);
        git(subSrc, {"init", "-q"});
        put(subSrc, "s.txt", "sub\n");
        git(subSrc, {"add", "s.txt"});
        git(subSrc, {"commit", "-q", "-m", "sub"});
        L.commitFile("f.txt", "base\n", "1");
        git(L.repo, {"-c", "protocol.file.allow=always", "submodule", "add", "-q", subSrc, "sub"});
        git(L.repo, {"commit", "-q", "-m", "add sub"});
        put(L.repo, "sub/inner-new.txt", "inside the submodule\n");
        put(L.repo, "f.txt", "modified\n");
        GitEngine &e = L.open();
        const GitOutcome dc = run([&](GitEngine::Done d) { e.discardAll(false, GitSource::Button, d); });
        const GitOutcome u = L.undo(dc);
        check("R25d discard all and its undo work with a submodule there",
              dc.ok && u.ok && L.read("f.txt") == "modified\n" &&
                  L.read("sub/inner-new.txt") == "inside the submodule\n" &&
                  L.read("sub/s.txt") == "sub\n",
              describe(dc) + "\n" + describe(u));
    }
    for (int variant = 0; variant < 2; ++variant) {
        // The activity folder is not a folder: a file, or a link elsewhere.
        Lab L(base, variant == 0 ? QString("R27 .git/notepatra is a file")
                                 : QString("R27b .git/notepatra is a link to another folder"));
        L.commitFile("f.txt", "1\n", "1");
        const QString act = L.gitDir() + "/notepatra";
        QDir(act).removeRecursively();
        const QString elsewhere = L.dir + "/elsewhere";
        if (variant == 0) {
            put(L.gitDir(), "notepatra", "not a folder\n");
        } else {
            QDir().mkpath(elsewhere);
#ifdef Q_OS_WIN
            // QFile::link makes a .lnk shortcut, a plain file: a junction is
            // the folder link any Windows user can make.
            QProcess::execute("cmd", {"/c", "mklink", "/J", QDir::toNativeSeparators(act),
                                      QDir::toNativeSeparators(elsewhere)});
#else
            QFile::link(elsewhere, act);
#endif
        }
        put(L.repo, "f.txt", "2\n");
        GitEngine &e = L.open();
        const GitOutcome st = run([&](GitEngine::Done d) { e.stage({"f.txt"}, GitSource::Button, d); });
        const GitOutcome c = run([&](GitEngine::Done d) { e.commit("two", false, GitSource::Button, d); });
        if (variant == 0) {
            // No folder for the message file: the commit stops with a clear
            // message and changes nothing (the user's odd file stays).
            check("R27 stage works; commit refuses clearly, nothing committed",
                  st.ok && !c.ok && c.message.contains("notepatra") &&
                      git(L.repo, {"log", "-1", "--format=%s"}).out == "1" &&
                      git(L.repo, {"diff", "--cached", "--name-only"}).out == "f.txt",
                  describe(st) + "\n" + describe(c));
            check("R27 the file is left alone",
                  QFileInfo(act).isFile() && QFile(act).size() == 13);
        } else {
            const GitOutcome u = L.undo(c);
            check("R27b stage, commit and undo work through the link",
                  st.ok && c.ok && u.ok && git(L.repo, {"log", "-1", "--format=%s"}).out == "1" &&
                      QFileInfo(elsewhere + "/activity.jsonl").size() > 0,
                  describe(st) + "\n" + describe(c) + "\n" + describe(u));
        }
    }
    {
        Lab L(base, "R28 a refused undo of create-and-switch stays on the branch");
        L.commitFile("f.txt", "1\n", "1");
        GitEngine &e = L.open();
        const GitOutcome bc = run([&](GitEngine::Done d) { e.createBranch("topic", QString(), true, GitSource::Button, d); });
        L.commitFile("t.txt", "topic work\n", "topic work");
        put(L.repo, "f.txt", "uncommitted, carries over a switch\n");
        const State s0 = L.state();
        const GitOutcome u = L.undo(bc);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R28 the undo refuses and changes nothing",
              bc.ok && !u.ok && u.errorKind == GitErrorKind::Refused && d.isEmpty(),
              describe(bc) + "\n" + describe(u) + "\n" + d.join("\n"));
    }
    {
        Lab L(base, "R29 no commits yet: a later undo of a discard keeps the newer file");
        put(L.repo, "dir/sub file.txt", "first version\n");
        GitEngine &e = L.open();
        const GitOutcome dc = run([&](GitEngine::Done d) { e.discard({"dir"}, GitSource::Button, d); });
        put(L.repo, "dir/sub file.txt", "newer work\n");
        const GitOutcome u = L.undo(dc);
        check("R29 the newer work is kept (on disk or in the safety copy)",
              L.reachable("newer work\n") && L.reachable("first version\n"),
              describe(dc) + "\n" + describe(u) + "\nnow: " + L.read("dir/sub file.txt"));
    }
    {
        Lab L(base, "R30 a later stash undo whose pop conflicts changes nothing");
        L.commitFile("f.txt", "base\n", "1");
        L.commitFile("g.txt", "g base\n", "g");
        put(L.repo, "f.txt", "stashed change\n");
        GitEngine &e = L.open();
        const GitOutcome sp = run([&](GitEngine::Done d) { e.stashPush("work", false, GitSource::Button, d); });
        git(L.repo, {"rm", "-q", "f.txt"}); // the pop: modify/delete conflict
        git(L.repo, {"commit", "-q", "-m", "f.txt removed"});
        put(L.repo, "g.txt", "g staged only\n");
        git(L.repo, {"add", "g.txt"});
        put(L.repo, "g.txt", "g in the files\n");
        const State s0 = L.state();
        const GitOutcome u = L.undo(sp);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R30 the undo stops on the conflict and leaves everything as it was",
              sp.ok && !u.ok && d.isEmpty(), describe(sp) + "\n" + describe(u) + "\n" + d.join("\n"));
    }
    {
        // reset --hard would end the merge, and no undo brings it back.
        Lab L(base, "R30b discard all during a paused merge is refused");
        L.conflictSetup();
        GitEngine &e = L.open();
        run([&](GitEngine::Done d) { e.merge("other", false, GitSource::Button, d); });
        put(L.repo, "g.txt", "g staged only\n");
        git(L.repo, {"add", "g.txt"});
        const State s0 = L.state();
        const GitOutcome dc = run([&](GitEngine::Done d) { e.discardAll(false, GitSource::Button, d); });
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R30b discard all refuses and changes nothing (the merge stays)",
              !dc.ok && dc.errorKind == GitErrorKind::InProgress && d.isEmpty(),
              describe(dc) + "\n" + d.join("\n"));
    }
    {
        // A snapshot taken during a conflict keeps the other staged files.
        Lab L(base, "R30c a stash undo during a conflict keeps other staged work");
        L.conflictSetup();
        put(L.repo, "h.txt", "h base\n");
        git(L.repo, {"add", "h.txt"});
        git(L.repo, {"commit", "-q", "-m", "h"});
        put(L.repo, "h.txt", "h stashed\n");
        GitEngine &e = L.open();
        const GitOutcome sp = run([&](GitEngine::Done d) { e.stashPush("work", false, GitSource::Button, d); });
        git(L.repo, {"merge", "-q", "other"}); // stops on the f.txt conflict
        put(L.repo, "g.txt", "g staged only\n");
        git(L.repo, {"add", "g.txt"});
        put(L.repo, "g.txt", "g in the files\n");
        const State s0 = L.state();
        const GitOutcome u = L.undo(sp);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R30c setup: a conflict is in progress", !L.conflicted().isEmpty());
        check("R30c the undo stops and leaves the conflict and the staging as they were",
              sp.ok && !u.ok && d.isEmpty(), describe(sp) + "\n" + describe(u) + "\n" + d.join("\n"));
    }
    {
        // The discard removed new.txt; it is gone when the undo runs, and
        // "git add -u -- t.txt new.txt" then adds nothing at all.
        Lab L(base, "R31 a later undo of a discard keeps edits made since");
        L.commitFile("t.txt", "base\n", "1");
        put(L.repo, "t.txt", "discarded edit\n");
        put(L.repo, "new.txt", "a new file\n");
        GitEngine &e = L.open();
        const GitOutcome dc = run([&](GitEngine::Done d) { e.discard({"t.txt", "new.txt"}, GitSource::Button, d); });
        put(L.repo, "t.txt", "edited again since\n");
        const GitOutcome u = L.undo(dc);
        check("R31 the edit made since is kept (on disk or in the safety copy)",
              dc.ok && u.ok && L.reachable("edited again since\n") && L.read("t.txt") == "discarded edit\n",
              describe(dc) + "\n" + describe(u) + "\nt.txt: " + L.read("t.txt"));
    }
    // git writes back a tracked file the user deleted without staging when a
    // merge (pull, pick, revert, switch) changes it, and moving back writes
    // it again. Undo must leave the deletion as it was (seeds 118 and 128).
    // plain.txt differs between main and `other`; x.txt changed on both.
    auto deletedSetup = [](Lab &L, bool conflict) {
        L.commitFile("plain.txt", "a\nb\n", "1");
        L.commitFile("x.txt", "x\n", "x");
        git(L.repo, {"checkout", "-q", "-b", "other"});
        L.commitFile("plain.txt", "a\nb\nfrom other\n", "other");
        if (conflict)
            L.commitFile("x.txt", "x other\n", "x other");
        git(L.repo, {"checkout", "-q", "main"});
        L.commitFile("x.txt", "x main\n", "main 2");
    };
    {
        Lab L(base, "R32 undo of a merge leaves the file the user deleted deleted");
        deletedSetup(L, false);
        QFile::remove(L.repo + "/plain.txt");
        GitEngine &e = L.open();
        const State s0 = L.state();
        const GitOutcome m = run([&](GitEngine::Done d) { e.merge("other", false, GitSource::Button, d); });
        const bool back = L.read("plain.txt") == "a\nb\nfrom other\n";
        const GitOutcome u = L.undo(m);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R32 the merge wrote the file back (premise)", m.ok && back, describe(m));
        check("R32 after the undo the file is deleted again, all else as before",
              u.ok && d.isEmpty(), describe(u) + "\n" + d.join("\n"));
    }
    {
        Lab L(base, "R32b an edit made after the merge is kept by the undo");
        deletedSetup(L, false);
        QFile::remove(L.repo + "/plain.txt");
        GitEngine &e = L.open();
        const GitOutcome m = run([&](GitEngine::Done d) { e.merge("other", false, GitSource::Button, d); });
        put(L.repo, "plain.txt", "edited after the merge\n");
        const State s0 = L.state();
        const GitOutcome u = L.undo(m);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R32b the undo refuses with a reason, the edit stays and nothing changes",
              m.ok && !u.ok && !u.message.trimmed().isEmpty() &&
                  L.read("plain.txt") == "edited after the merge\n" && d.isEmpty(),
              describe(m) + "\n" + describe(u) + "\n" + d.join("\n"));
    }
    {
        struct Case {
            const char *name;
            std::function<GitOutcome(Lab &, GitEngine &)> act;
            bool conflict = false;
            bool deleteAfter = false; // deleted after the action, before the undo
            bool crlf = false;
        };
        auto mergeOther = [](Lab &, GitEngine &e) {
            return run([&](GitEngine::Done d) { e.merge("other", false, GitSource::Button, d); });
        };
        const QVector<Case> cases{
            {"cherry-pick",
             [](Lab &L, GitEngine &e) {
                 const QString oid = rev(L.repo, "other");
                 return run([&](GitEngine::Done d) { e.cherryPick(oid, GitSource::Button, d); });
             }},
            {"revert",
             [](Lab &L, GitEngine &e) {
                 const QString oid = rev(L.repo, "HEAD");
                 return run([&](GitEngine::Done d) { e.revert(oid, GitSource::Button, d); });
             }},
            {"switch branch",
             [](Lab &, GitEngine &e) {
                 return run([&](GitEngine::Done d) { e.checkout("other", false, GitSource::Button, d); });
             }},
            {"new branch from other, switched to",
             [](Lab &, GitEngine &e) {
                 return run([&](GitEngine::Done d) { e.createBranch("nb", "other", true, GitSource::Button, d); });
             }},
            {"pull",
             [](Lab &L, GitEngine &e) {
                 return run([&](GitEngine::Done d) { e.pull("origin", "main", GitSource::Button, d); });
             }},
            {"merge that stops on a conflict", mergeOther, true},
            {"merge, the file deleted after it", mergeOther, false, true},
            {"merge with core.autocrlf", mergeOther, false, false, true},
        };
        for (const Case &c : cases) {
            Lab L(base, QString("R32c %1: undo leaves the deleted file deleted").arg(c.name));
            deletedSetup(L, c.conflict);
            const QString name = c.name;
            if (name == "revert") {
                L.commitFile("plain.txt", "a\nb\nchanged on main\n", "to revert");
            } else if (name == "pull") {
                git(L.repo, {"remote", "add", "origin", L.server});
                git(L.repo, {"push", "-q", "-u", "origin", "main"});
                const QString other = L.dir + "/other clone";
                git(L.dir, {"clone", "-q", L.server, other});
                put(other, "plain.txt", "a\nb\nfrom the server\n");
                git(other, {"commit", "-q", "-am", "server"});
                git(other, {"push", "-q", "origin", "main"});
            }
            if (c.crlf) {
                git(L.repo, {"config", "core.autocrlf", "true"});
                QFile::remove(L.repo + "/x.txt");
                git(L.repo, {"checkout", "--", "x.txt"});
            }
            if (!c.deleteAfter)
                QFile::remove(L.repo + "/plain.txt");
            GitEngine &e = L.open();
            const State s0 = L.state();
            const QString head0 = rev(L.repo, "HEAD");
            const GitOutcome a = c.act(L, e);
            const bool back = L.read("plain.txt") != "<missing>";
            if (c.deleteAfter)
                QFile::remove(L.repo + "/plain.txt");
            const GitOutcome u = L.undo(a);
            const State s1 = L.state();
            Promise p;
            p.remoteTracking = name != "pull"; // a pull keeps what it fetched
            QStringList d = diffState(s0, s1, p);
            // Deleted since: that deletion is then the one change.
            if (c.deleteAfter && d.size() == 1 && d.first().startsWith("file plain.txt:"))
                d.clear();
            const QString tag = QString("R32c %1").arg(c.name);
            check(tag + ": the action wrote the file back (premise)",
                  back && (a.ok || c.conflict) && !a.entryId.isEmpty(), describe(a));
            check(tag + ": after the undo the file is deleted, all else as before",
                  u.ok && L.read("plain.txt") == "<missing>" && rev(L.repo, "HEAD") == head0 &&
                      d.isEmpty(),
                  describe(u) + "\n" + d.join("\n") + "\nstatus: " +
                      git(L.repo, {"status", "--short"}).out);
        }
    }
    {
        // Staging over a partly staged file replaced the staged version,
        // which lived only in the undo data as an object id: a git gc
        // pruned it and Undo then wrote an entry for a missing object.
        Lab L(base, "R33 undo of a stage after git gc gives the staged version back");
        L.commitFile("f.txt", "base\n", "1");
        put(L.repo, "f.txt", "staged version\n");
        git(L.repo, {"add", "f.txt"});
        put(L.repo, "f.txt", "staged version\nplus more on disk\n");
        GitEngine &e = L.open();
        const State s0 = L.state();
        const GitOutcome st = run([&](GitEngine::Done d) { e.stage({"f.txt"}, GitSource::Button, d); });
        git(L.repo, {"gc", "-q", "--prune=now"});
        const bool kept = L.reachable("staged version\n");
        const GitOutcome u = L.undo(st);
        const QStringList d = diffState(s0, L.state(), Promise());
        const QStringList sane = sanity(L.repo, true);
        check("R33 the staged version survives gc and the undo brings it back",
              st.ok && kept && u.ok && d.isEmpty() && sane.isEmpty(),
              describe(st) + "\n" + describe(u) + "\n" + d.join("\n") + "\n" + sane.join("\n"));
    }
    {
        // A later undo of a stage puts the old staging back; what was staged
        // since (and is no longer on disk) must stay recoverable.
        Lab L(base, "R33b a later undo of a stage keeps what was staged since");
        L.commitFile("f.txt", "base\n", "1");
        put(L.repo, "f.txt", "first edit\n");
        GitEngine &e = L.open();
        const GitOutcome st = run([&](GitEngine::Done d) { e.stage({"f.txt"}, GitSource::Button, d); });
        put(L.repo, "f.txt", "staged since\n");
        git(L.repo, {"add", "f.txt"});
        put(L.repo, "f.txt", "on disk now\n");
        const GitOutcome u = L.undo(st);
        check("R33b what was staged since is still recoverable",
              st.ok && u.ok && L.reachable("staged since\n") && L.read("f.txt") == "on disk now\n",
              describe(st) + "\n" + describe(u));
    }
    {
        // An undo whose saved staging is gone (an entry from an older
        // version, then git gc) must refuse, not write a broken index.
        Lab L(base, "R33c an undo whose saved staging was pruned refuses cleanly");
        L.commitFile("f.txt", "base\n", "1");
        put(L.repo, "f.txt", "staged version\n");
        git(L.repo, {"add", "f.txt"});
        put(L.repo, "f.txt", "staged version\nplus more on disk\n");
        GitEngine &e = L.open();
        const GitOutcome st = run([&](GitEngine::Done d) { e.stage({"f.txt"}, GitSource::Button, d); });
        for (const QString &ref : lines(git(L.repo, {"for-each-ref", "--format=%(refname)", "refs/notepatra/"}).out))
            git(L.repo, {"update-ref", "-d", ref});
        git(L.repo, {"reflog", "expire", "--expire=now", "--all"});
        git(L.repo, {"gc", "-q", "--prune=now"});
        const State s0 = L.state();
        const GitOutcome u = L.undo(st);
        const QStringList d = diffState(s0, L.state(), Promise());
        const QStringList sane = sanity(L.repo, true);
        check("R33c the undo refuses with a reason and the repository stays sound",
              st.ok && !L.reachable("staged version\n") && !u.ok && !u.message.isEmpty() &&
                  d.isEmpty() && sane.isEmpty(),
              describe(u) + "\n" + d.join("\n") + "\n" + sane.join("\n"));
    }
    {
        // Undo of a mixed reset put the old staging back with read-tree and
        // dropped what had been staged since (seed 118 #27).
        Lab L(base, "R34 a later undo of a mixed reset keeps what was staged since");
        const QString c1 = L.commitFile("f.txt", "one\n", "1");
        L.commitFile("f.txt", "two\n", "2");
        GitEngine &e = L.open();
        const GitOutcome rs = run([&](GitEngine::Done d) { e.resetTo(c1, "mixed", GitSource::Button, d); });
        put(L.repo, "f.txt", "staged since\n");
        git(L.repo, {"add", "f.txt"});
        put(L.repo, "f.txt", "on disk now\n");
        const GitOutcome u = L.undo(rs);
        check("R34 what was staged since is still recoverable",
              rs.ok && u.ok && L.reachable("staged since\n") && L.read("f.txt") == "on disk now\n",
              describe(rs) + "\n" + describe(u));
    }
    {
        // A later undo of a stash push whose staged part no longer applies
        // fell back to a plain pop, which dropped the stash and with it the
        // staged version (seed 128 #57).
        Lab L(base, "R35 a later undo of a stash push keeps its staged version");
        L.commitFile("f.txt", "a\nb\nc\nd\ne\n", "1");
        put(L.repo, "f.txt", "A\nb\nc\nd\ne\n");
        git(L.repo, {"add", "f.txt"});
        put(L.repo, "f.txt", "A\nb\nc\nd\nE\n");
        GitEngine &e = L.open();
        const GitOutcome sp = run([&](GitEngine::Done d) { e.stashPush(QString(), false, GitSource::Button, d); });
        L.commitFile("f.txt", "a\nb\nC\nd\ne\n", "changes the middle");
        const GitOutcome u = L.undo(sp);
        check("R35 the staged version is still recoverable and the message says it is unstaged",
              sp.ok && u.ok && L.reachable("A\nb\nc\nd\ne\n") &&
                  L.read("f.txt") == "A\nb\nC\nd\nE\n" && u.message.contains("not staged"),
              describe(sp) + "\n" + describe(u) + "\nf.txt: " + L.read("f.txt"));
    }
    {
        // A crash can leave git's own index.lock behind. Notepatra must not
        // delete it (a git may still be running), but say plainly what to do.
        Lab L(base, "R36 a left-over index.lock is reported in words and kept");
        L.commitFile("f.txt", "1\n", "1");
        put(L.repo, "f.txt", "2\n");
        put(L.gitDir(), "index.lock", "");
        GitEngine &e = L.open();
        const GitOutcome st = run([&](GitEngine::Done d) { e.stage({"f.txt"}, GitSource::Button, d); });
        const bool kept = QFileInfo::exists(L.gitDir() + "/index.lock");
        QFile::remove(L.gitDir() + "/index.lock");
        const GitOutcome st2 = run([&](GitEngine::Done d) { e.stage({"f.txt"}, GitSource::Button, d); });
        check("R36 the stage refuses naming the lock file, which stays; after it is gone it works",
              !st.ok && st.errorKind == GitErrorKind::InProgress && st.message.contains("index.lock") &&
                  kept && st2.ok,
              describe(st) + "\n" + describe(st2));
    }
    for (int variant = 0; variant < 2; ++variant) {
        // What a killed Notepatra leaves: the note of the action it was
        // running (the refs before it) and a lock file naming a process that
        // is gone. The next start logs it as interrupted, with an undo, and
        // tolerates a log line the crash cut short. A note whose lock is
        // still held belongs to a Notepatra still running: left alone.
        Lab L(base, variant == 0 ? QString("R37 an action a crash cut short is logged at the next start")
                                 : QString("R37b a running action of another window is left alone"));
        const QString c1 = L.commitFile("f.txt", "1\n", "1");
        L.commitFile("f.txt", "2\n", "2");
        const QString dir = L.gitDir() + "/notepatra/running";
        QDir().mkpath(dir);
        GitRefSnapshot before;
        before.valid = true;
        before.head.ref = "refs/heads/main";
        before.head.oid = c1;
        before.refs["refs/heads/main"] = c1;
        const QJsonObject note{{"id", "crashed-1"},
                               {"action", "commit"},
                               {"title", "Commit \"2\""},
                               {"time", "2026-12-25T10:00:00.000Z"},
                               {"before", before.toJson()}};
        put(dir, "crashed-1.json", QJsonDocument(note).toJson(QJsonDocument::Compact));
        QLockFile held(dir + "/crashed-1.lock");
        if (variant == 0)
            put(dir, "crashed-1.lock", "99999999\nnotepatra\n\n"); // no such process
        else
            held.tryLock(0);
        put(L.gitDir(), "notepatra/activity.jsonl", "{\"id\":\"torn"); // cut short
        {
            GitEngine &e = L.open();
            const GitActivityEntry *in = nullptr;
            for (const GitActivityEntry &en : e.activity().entries())
                if (en.action == "interrupted")
                    in = &en;
            if (variant == 1) {
                check("R37b no interrupted entry while its lock is held, the note stays",
                      !in && QFileInfo::exists(dir + "/crashed-1.json"));
                continue;
            }
            check("R37 the interrupted action is in the log with an undo, nothing left running",
                  in && in->title.contains("Commit \"2\"") && in->canUndo() &&
                      QDir(dir).entryList(QDir::Files).isEmpty(),
                  in ? in->title + " / " + in->explanation : QString("no entry"));
        }
        // After another restart it is still there; Undo puts the branch back.
        GitEngine &e = L.open();
        QString id;
        for (const GitActivityEntry &en : e.activity().entries())
            if (en.action == "interrupted")
                id = en.id;
        const GitOutcome u = run([&](GitEngine::Done d) { e.undo(id, QString(), true, GitSource::Button, d); });
        check("R37 the entry survives a restart and its undo moves the branch back",
              !id.isEmpty() && u.ok && rev(L.repo, "HEAD") == c1, describe(u));
    }
    {
        // Found by the comparison with the git command line: Continue after
        // a merge conflict kept git's "# Conflicts:" comment lines in the
        // commit message (plain commit --no-edit does); git merge
        // --continue drops them.
        Lab L(base, "R38 Continue after a merge conflict: no comment lines in the message");
        L.conflictSetup();
        GitEngine &e = L.open();
        const GitOutcome m =
            run([&](GitEngine::Done d) { e.merge("other", false, GitSource::Button, d); });
        put(L.repo, "f.txt", "resolved\n");
        const GitOutcome mr =
            run([&](GitEngine::Done d) { e.markResolved({"f.txt"}, GitSource::Button, d); });
        const GitOutcome c =
            run([&](GitEngine::Done d) { e.continueOperation(GitSource::Button, d); });
        const QString msg = git(L.repo, {"log", "-1", "--format=%B"}).out;
        check("R38 the merge commit's message is git's, without the conflict comment lines",
              m.errorKind == GitErrorKind::Conflict && mr.ok && c.ok &&
                  msg == "Merge branch 'other'" && !rev(L.repo, "HEAD^2").isEmpty(),
              describe(c) + "\n         message: " + msg);
    }
    {
        // Discard all (tracked files) before the first commit: staged files
        // go, as git reset --hard does and as they do once there is a
        // commit; it used to only unstage them.
        Lab L(
            base,
            "R39 discard all before the first commit removes staged files, Undo brings them back");
        put(L.repo, "staged.txt", "staged\n");
        put(L.repo, "new.txt", "untracked\n");
        git(L.repo, {"add", "staged.txt"});
        const State s0 = L.state();
        GitEngine &e = L.open();
        const GitOutcome d =
            run([&](GitEngine::Done dn) { e.discardAll(false, GitSource::Button, dn); });
        const bool gone = !QFileInfo::exists(L.repo + "/staged.txt") &&
                          git(L.repo, {"ls-files"}).out.isEmpty() &&
                          L.read("new.txt") == "untracked\n";
        const GitOutcome u = L.undo(d);
        const QStringList diff = diffState(s0, L.state(), Promise());
        check("R39 the staged file is gone (the new one stays), and Undo puts it back",
              d.ok && gone && u.ok && diff.isEmpty(),
              describe(d) + "\n         " + describe(u) + "\n         " + diff.join("\n         "));
    }
    for (int variant = 0; variant < 3; ++variant) {
        // Found by the fuzz with terminal clean-ups: a rewrite's --autostash
        // gives uncommitted work back unstaged, but stages the new files it
        // gives back, so "nothing staged since" looked false and the staging
        // never came back (an Undo or Abort of a paused rewrite, and an Undo
        // of a finished one).
        const char *how[] = {"Undo of a paused rewrite", "Abort of a paused rewrite",
                             "Undo of a finished rewrite"};
        Lab L(base, QString("R40%1 %2 puts the staging back")
                        .arg(variant == 0   ? ""
                             : variant == 1 ? "b"
                                            : "c")
                        .arg(how[variant]));
        L.commitFile("f.txt", "0\n", "base");
        L.commitFile("g.txt", "g\n", "g");
        const QString c1 = L.commitFile("f.txt", "1\n", "one");
        const QString c2 = L.commitFile("f.txt", "2\n", "two");
        put(L.repo, "g.txt", "g staged\n");
        put(L.repo, "n.txt", "new and staged\n");
        git(L.repo, {"add", "g.txt", "n.txt"});
        put(L.repo, "g.txt", "g staged\nand more, not staged\n");
        put(L.repo, "u.txt", "untracked\n");
        const State s0 = L.state();
        GitEngine &e = L.open();
        QVector<GitRewriteStep> steps(2);
        if (variant < 2) { // two first: it conflicts
            steps[0].oid = c2;
            steps[1].oid = c1;
        } else {
            steps[0].oid = c1;
            steps[1].oid = c2;
            steps[1].op = GitRewriteStep::Reword;
            steps[1].message = "two, reworded";
        }
        const GitOutcome rw =
            run([&](GitEngine::Done d) { e.rewrite(steps, false, GitSource::Button, d); });
        const bool paused = rw.entry.leftState == "rebasing";
        const GitOutcome back =
            variant == 1 ? run([&](GitEngine::Done d) { e.abortOperation(GitSource::Button, d); })
                         : L.undo(rw);
        const QStringList d = diffState(s0, L.state(), Promise());
        check(QString("R40 %1: files and staging exactly as before").arg(how[variant]),
              (variant < 2 ? paused : rw.ok) && back.ok && d.isEmpty(),
              describe(rw) + "\n         " + describe(back) + "\n         " +
                  d.join("\n         "));
    }
    {
        // The same shape from the other side: dropping the newest commit
        // brings back a file it had deleted, equal to a new file staged now;
        // the autostash's copy is "unchanged" there, so going back deleted it.
        Lab L(base, "R40d Undo of a rewrite that took a staged new file in keeps the file");
        L.commitFile("keep.txt", "k\n", "base");
        L.commitFile(".gitignore", "*.log\n", "ignore rules");
        git(L.repo, {"rm", "-q", "--cached", ".gitignore"});
        git(L.repo, {"commit", "-q", "-m", "drop the ignore rules"});
        const QString tip = rev(L.repo, "HEAD");
        git(L.repo, {"add", ".gitignore"}); // the same file, staged again
        put(L.repo, "debug.log", "ignored\n");
        const State s0 = L.state();
        GitEngine &e = L.open();
        QVector<GitRewriteStep> steps(1);
        steps[0].oid = tip;
        steps[0].op = GitRewriteStep::Drop;
        const GitOutcome rw =
            run([&](GitEngine::Done d) { e.rewrite(steps, true, GitSource::Button, d); });
        const GitOutcome u = L.undo(rw);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R40d .gitignore is still there and staged after Undo",
              rw.ok && u.ok && d.isEmpty() && L.read(".gitignore") == "*.log\n",
              describe(rw) + "\n         " + describe(u) + "\n         " + d.join("\n         "));
    }
    {
        // A stash pop that stopped on a conflict leaves conflicted entries
        // without a merge in progress. Restore version saved "everything"
        // with add -A (resolving them with the markers in), and when its
        // commit then failed, couldn't put that staging back.
        Lab L(base, "R41 Restore version with unresolved conflicts refuses, changing nothing");
        const QString v1 = L.commitFile("f.txt", "base\n", "v1");
        put(L.repo, "f.txt", "stashed\n");
        git(L.repo, {"stash", "push", "-q"});
        L.commitFile("f.txt", "other\n", "v2");
        git(L.repo, {"stash", "pop", "-q"}); // conflicts
        const State s0 = L.state();
        GitEngine &e = L.open();
        const GitOutcome r =
            run([&](GitEngine::Done d) { e.restoreVersion(v1, QString(), GitSource::Button, d); });
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R41 refused in words while files are conflicted, nothing changed",
              !L.conflicted().isEmpty() && !r.ok && r.errorKind == GitErrorKind::Refused &&
                  r.message.contains("conflict") && d.isEmpty(),
              describe(r) + "\n         " + d.join("\n         "));
    }
    for (int variant = 0; variant < 2; ++variant) {
        // Discard all, new files too: the reset ran first and took away a
        // new (staged) .gitignore, so clean then deleted the files it hid,
        // which no safety copy holds.
        Lab L(base, variant == 0
                        ? QString("R42 discard all with a new .gitignore keeps ignored files")
                        : QString("R42b the same before the first commit"));
        if (variant == 0)
            L.commitFile("a.txt", "a\n", "a");
        put(L.repo, ".gitignore", "*.log\nbuild/\n");
        git(L.repo, {"add", ".gitignore"});
        put(L.repo, "debug.log", "ignored log\n");
        put(L.repo, "build/out.bin", "ignored build output\n");
        put(L.repo, "u.txt", "untracked\n");
        const State s0 = L.state();
        GitEngine &e = L.open();
        const GitOutcome dsc =
            run([&](GitEngine::Done d) { e.discardAll(true, GitSource::Button, d); });
        const bool kept = L.read("debug.log") == "ignored log\n" &&
                          L.read("build/out.bin") == "ignored build output\n";
        const bool gone = L.read("u.txt") == "<missing>";
        const GitOutcome u = L.undo(dsc);
        const QStringList d = diffState(s0, L.state(), Promise());
        check(QString("R42%1 ignored files survive, the new ones go, Undo brings all back")
                  .arg(variant == 0 ? "" : "b"),
              dsc.ok && kept && gone && u.ok && d.isEmpty(),
              describe(dsc) + "\n         kept=" + QString::number(kept) +
                  " gone=" + QString::number(gone) + "\n         " + describe(u) + "\n         " +
                  d.join("\n         "));
    }
    {
        // git's own round trip: a staged new file equal to the target's
        // version becomes "unchanged" there, and switching back deletes it.
        Lab L(base, "R43 Undo of a switch keeps a staged new file the target also has");
        L.commitFile("a.txt", "a\n", "a");
        const QString withIt = L.commitFile(".gitignore", "*.log\n", "ignore rules");
        git(L.repo, {"rm", "-q", "--cached", ".gitignore"});
        git(L.repo, {"commit", "-q", "-m", "drop the ignore rules"});
        git(L.repo, {"add", ".gitignore"});
        const State s0 = L.state();
        GitEngine &e = L.open();
        const GitOutcome c =
            run([&](GitEngine::Done d) { e.checkout(withIt, false, GitSource::Button, d); });
        const GitOutcome u = L.undo(c);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R43 back on main with .gitignore staged and on disk",
              c.ok && u.ok && d.isEmpty() && L.read(".gitignore") == "*.log\n",
              describe(c) + "\n         " + describe(u) + "\n         " + d.join("\n         "));
    }
    // Found by the real-world matrix (test_git_engine_matrix).
    const bool haveSh = !QStandardPaths::findExecutable("sh").isEmpty();
    auto writeHook = [](const QString &repo, const QString &name, const QByteArray &body) {
        const QString p = repo + "/.git/hooks/" + name;
        put(repo, ".git/hooks/" + name, "#!/bin/sh\n" + body);
        QFile::setPermissions(p, QFile::permissions(p) | QFileDevice::ExeOwner);
    };
    bool hookRun = false;
    {
        const QRegularExpressionMatch m =
            QRegularExpression("(\\d+)\\.(\\d+)").match(git(base, {"version"}).out);
        hookRun = m.hasMatch() && (m.captured(1).toInt() > 2 ||
                                   (m.captured(1).toInt() == 2 && m.captured(2).toInt() >= 36));
    }
    if (!haveSh || !hookRun) {
        std::printf("  SKIP R44: %s\n", !haveSh ? "no sh to run hook scripts"
                                                : "git is older than 2.36 (no `git hook run`)");
    } else {
        // post-checkout's exit status becomes checkout's, though the switch
        // is done: a failing hook made a finished switch "failed", no Undo.
        Lab L(base, "R44 a failing post-checkout hook: the switch stands, with Undo");
        L.commitFile("f.txt", "main\n", "1");
        git(L.repo, {"checkout", "-q", "-b", "other"});
        L.commitFile("o.txt", "other\n", "o");
        git(L.repo, {"checkout", "-q", "main"});
        writeHook(L.repo, "post-checkout", "echo 'post-checkout: it broke' >&2\nexit 1\n");
        put(L.repo, "f.txt", "local edit\n");
        const State s0 = L.state();
        GitEngine &e = L.open();
        const GitOutcome c =
            run([&](GitEngine::Done d) { e.checkout("other", false, GitSource::Button, d); });
        const bool on = git(L.repo, {"symbolic-ref", "--short", "HEAD"}).out.trimmed() == "other";
        check("R44 the switch is reported done, with the hook's words",
              c.ok && on && c.message.contains("it broke"), describe(c));
        const GitOutcome u = L.undo(c);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R44 Undo switches back, local edit kept", u.ok && d.isEmpty(),
              describe(u) + "\n         " + d.join("\n         "));
        const GitOutcome dc =
            run([&](GitEngine::Done d) { e.discard({"f.txt"}, GitSource::Button, d); });
        const bool clean = L.read("f.txt") == "main\n";
        const GitOutcome du = L.undo(dc);
        check("R44b a discard is done with Undo, and Undo brings the edit back",
              dc.ok && clean && du.ok && L.read("f.txt") == "local edit\n",
              describe(dc) + "\n         " + describe(du));
    }
    {
        // Undo of a push (by reverting it) with a local edit on a file the
        // upload changed: the revert stopped part-way, some commits reverted,
        // its plan left in .git/sequencer, and it said "refused".
        Lab L(base, "R45 Undo of a push that local edits are in the way of refuses first");
        L.commitFile("f.txt", "1\n", "1");
        git(L.repo, {"remote", "add", "origin", L.server});
        git(L.repo, {"push", "-q", "-u", "origin", "main"});
        L.commitFile("g.txt", "g\n", "adds g");
        L.commitFile("f.txt", "2\n", "changes f");
        GitEngine &e = L.open();
        const GitOutcome p = run(
            [&](GitEngine::Done d) { e.push(QString(), QString(), false, GitSource::Button, d); });
        put(L.repo, "g.txt", "g edited here\n");
        const State s0 = L.state();
        const GitOutcome u = L.undo(p, "revert");
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R45 refused in words before anything, nothing changed, nothing in progress",
              p.ok && !u.ok && u.errorKind == GitErrorKind::Refused &&
                  u.message.contains("g.txt") && d.isEmpty() &&
                  !QDir(L.repo + "/.git/sequencer").exists(),
              describe(u) + "\n         " + d.join("\n         "));
        // The same stop made in a terminal: Notepatra sees it in progress
        // (git refuses a new revert until it's continued or aborted).
        git(L.repo, {"revert", "--no-edit", "HEAD~2..HEAD"});
        const GitOutcome ab =
            run([&](GitEngine::Done d) { e.abortOperation(GitSource::Button, d); });
        const QStringList d2 = diffState(s0, L.state(), Promise());
        check("R45b a revert of several commits stopped by a file in the way shows, and Abort "
              "ends it",
              ab.ok && d2.isEmpty() && !QDir(L.repo + "/.git/sequencer").exists(),
              describe(ab) + "\n         " + d2.join("\n         "));
    }
    if (!haveSh) {
        std::printf("  SKIP R46: no sh to run hook scripts\n");
    } else {
        // git 2.43: a pre-rebase hook that says no leaves the rebase half
        // set up, the uncommitted work (staged files too) in its autostash
        // and nowhere else, and Abort can't read it.
        Lab L(base, "R46 a rewrite a pre-rebase hook refuses changes nothing");
        L.commitFile("f.txt", "1\n", "1");
        const QString c2 = L.commitFile("f.txt", "2\n", "2");
        writeHook(L.repo, "pre-rebase", "echo 'pre-rebase: not today' >&2\nexit 1\n");
        put(L.repo, "f.txt", "2\nlocal\n");
        put(L.repo, "s.txt", "staged new\n");
        git(L.repo, {"add", "s.txt"});
        const State s0 = L.state();
        GitEngine &e = L.open();
        QVector<GitRewriteStep> steps(1);
        steps[0].oid = c2;
        steps[0].op = GitRewriteStep::Reword;
        steps[0].message = "two";
        const GitOutcome rw =
            run([&](GitEngine::Done d) { e.rewrite(steps, true, GitSource::Button, d); });
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R46 refused with the hook's words, work and staging exactly as before",
              !rw.ok && rw.message.contains("not today") && d.isEmpty() &&
                  rw.entry.leftState.isEmpty(),
              describe(rw) + "\n         " + d.join("\n         "));
    }
    {
        // Signing that fails while rewriting: the rebase stopped at its
        // first commit and said only "paused"; Continue fails the same way.
        Lab L(base, "R47 a rewrite whose commits can't be signed changes nothing");
        L.commitFile("f.txt", "1\n", "1");
        const QString c2 = L.commitFile("f.txt", "2\n", "2");
        git(L.repo, {"config", "commit.gpgsign", "true"});
        git(L.repo, {"config", "gpg.program", "notepatra-no-such-signer"});
        put(L.repo, "f.txt", "2\nlocal\n");
        put(L.repo, "s.txt", "staged new\n");
        git(L.repo, {"add", "s.txt"});
        const State s0 = L.state();
        GitEngine &e = L.open();
        QVector<GitRewriteStep> steps(1);
        steps[0].oid = c2;
        steps[0].op = GitRewriteStep::Reword;
        steps[0].message = "two";
        const GitOutcome rw =
            run([&](GitEngine::Done d) { e.rewrite(steps, true, GitSource::Button, d); });
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R47 it says why, and everything is back, nothing in progress",
              !rw.ok && rw.message.contains("everything is back") && d.isEmpty() &&
                  rw.entry.leftState.isEmpty(),
              describe(rw) + "\n         " + d.join("\n         "));
    }
    {
        // Found by the fuzz with terminal clean-ups. Dropping a commit whose
        // revert comes after it leaves the revert with nothing to do: the
        // interactive rebase stopped on it ("now empty", no Skip here), and
        // when that rewrite was taken back, a file staged as new but deleted
        // on disk came back on disk.
        Lab L(base, "R48 a rewrite that leaves a commit empty drops it, staging kept");
        L.commitFile("f.txt", "1\n", "1");
        const QString c2 = L.commitFile("g.txt", "g\n", "adds g");
        git(L.repo, {"revert", "--no-edit", "HEAD"});
        const QString c3 = rev(L.repo, "HEAD");
        put(L.repo, "n.txt", "staged new\n");
        git(L.repo, {"add", "n.txt"});
        QFile::remove(L.repo + "/n.txt"); // staged, then deleted on disk
        put(L.repo, "f.txt", "1\nlocal\n");
        const State s0 = L.state();
        GitEngine &e = L.open();
        QVector<GitRewriteStep> steps(2);
        steps[0].oid = c2;
        steps[0].op = GitRewriteStep::Drop;
        steps[1].oid = c3;
        const GitOutcome rw =
            run([&](GitEngine::Done d) { e.rewrite(steps, true, GitSource::Button, d); });
        const QString subjects = git(L.repo, {"log", "--format=%s"}).out;
        check("R48 the rewrite goes through, the emptied revert dropped",
              rw.ok && rw.entry.leftState.isEmpty() && !subjects.contains("adds g") &&
                  !subjects.contains("Revert"),
              describe(rw) + "\n         " + subjects);
        const GitOutcome u = L.undo(rw);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R48 Undo: history, files and staging exactly as before (n.txt not back on disk)",
              u.ok && d.isEmpty() && L.read("n.txt") == "<missing>",
              describe(u) + "\n         " + d.join("\n         "));
    }
    {
        // reflog expire --all empties the stash list, but refs/stash still
        // holds the newest stash (git stash show/apply use it). A stash and
        // its Undo (a pop of the only listed entry) deleted refs/stash.
        Lab L(base, "R49 Undo of a stash keeps a stash git had stopped listing");
        L.commitFile("f.txt", "1\n", "1");
        put(L.repo, "f.txt", "hidden away\n");
        git(L.repo, {"stash", "push", "-q"});
        const QString hidden = rev(L.repo, "refs/stash");
        git(L.repo, {"reflog", "expire", "--expire=now", "--expire-unreachable=now", "--all"});
        put(L.repo, "f.txt", "stash me\n");
        const State s0 = L.state();
        GitEngine &e = L.open();
        const GitOutcome sp =
            run([&](GitEngine::Done d) { e.stashPush(QString(), false, GitSource::Button, d); });
        const GitOutcome u = L.undo(sp);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R49 refs/stash is the hidden stash again, files as before",
              sp.ok && u.ok && d.isEmpty() && rev(L.repo, "refs/stash") == hidden,
              describe(u) + "\n         " + d.join("\n         "));
    }
    for (int variant = 0; variant < 3; ++variant) {
        // Found by the differential fuzz (seed 209): a new file staged and
        // then changed again: git rm --cached refuses it, the result wasn't
        // checked, and Discard said "Threw away" with the file still there.
        // A staged file an ignore rule matches stayed on disk the same way.
        const char *what[] = {"a staged new file changed again", "the same before the first commit",
                              "a staged new file an ignore rule matches"};
        Lab L(base, QString("R50%1 Discard of %2 throws it away")
                        .arg(variant == 0 ? "" : variant == 1 ? "b" : "c")
                        .arg(what[variant]));
        if (variant != 1)
            L.commitFile("a.txt", "a\n", "a");
        if (variant == 2) {
            L.commitFile(".gitignore", "*.env\n", "ignore rules");
            put(L.repo, "local.env", "staged anyway\n");
            git(L.repo, {"add", "-f", "local.env"});
        } else {
            put(L.repo, "n.txt", "staged\n");
            git(L.repo, {"add", "n.txt"});
            put(L.repo, "n.txt", "staged\nthen changed\n");
        }
        const QString file = variant == 2 ? "local.env" : "n.txt";
        const State s0 = L.state();
        GitEngine &e = L.open();
        const GitOutcome dc =
            run([&](GitEngine::Done d) { e.discard({file}, GitSource::Button, d); });
        const bool gone = L.read(file) == "<missing>" &&
                          git(L.repo, {"ls-files", "--", file}).out.trimmed().isEmpty();
        const GitOutcome u = L.undo(dc);
        const QStringList d = diffState(s0, L.state(), Promise());
        check(QString("R50%1 gone from staging and disk; Undo brings both versions back")
                  .arg(variant == 0 ? "" : variant == 1 ? "b" : "c"),
              dc.ok && gone && u.ok && d.isEmpty(),
              describe(dc) + " gone=" + QString::number(gone) + "\n         " + describe(u) +
                  "\n         " + d.join("\n         "));
    }
    {
        // Found by the differential fuzz on Windows (seed 77): Switch anyway
        // over a new file the target also has takes the target's version, as
        // its confirmation says; Undo brings the user's file back, still new.
        Lab L(base, "R51 Switch anyway over a new file the target has, then Undo");
        L.commitFile("a.txt", "a\n", "a");
        git(L.repo, {"checkout", "-q", "-b", "side"});
        const QString side = L.commitFile("-dash.txt", "theirs\n", "adds -dash.txt");
        git(L.repo, {"checkout", "-q", "main"});
        put(L.repo, "-dash.txt", "mine, never added\n");
        put(L.repo, "a.txt", "a, edited\n");
        const State s0 = L.state();
        GitEngine &e = L.open();
        const GitOutcome plain =
            run([&](GitEngine::Done d) { e.checkout(side, false, GitSource::Button, d); });
        check("R51 the plain switch stops, names the new file and leaves it",
              !plain.ok && plain.message.contains("-dash.txt") &&
                  L.read("-dash.txt") == "mine, never added\n",
              describe(plain));
        const GitOutcome c =
            run([&](GitEngine::Done d) { e.checkout(side, true, GitSource::Button, d); });
        check("R51 Switch anyway takes the target's version",
              c.ok && L.read("-dash.txt") == "theirs\n" && L.read("a.txt") == "a\n", describe(c));
        const GitOutcome u = L.undo(c);
        const QStringList d = diffState(s0, L.state(), Promise());
        check("R51 Undo brings the new file and the edit back, the new file still new",
              u.ok && d.isEmpty() && L.read("-dash.txt") == "mine, never added\n" &&
                  git(L.repo, {"ls-files", "--", "-dash.txt"}).out.trimmed().isEmpty(),
              describe(u) + "\n         " + d.join("\n         "));
    }
    if (qEnvironmentVariableIntValue("NOTEPATRA_FUZZ_SLOW") > 0) {
        // Slow (a minute of sleep), so off by default. A branch switch in a
        // Git LFS repository runs the smudge filter for every file and can
        // take minutes; it is the user's own action, with Cancel, and must
        // not be killed half-way by the time limit meant for queries.
        Lab L(base, "R26 a slow checkout (LFS-like filter) is not killed half-way");
        L.commitFile("f.txt", "1\n", "1");
        git(L.repo, {"checkout", "-q", "-b", "big"});
        put(L.repo, ".gitattributes", "*.bin filter=slow\n");
        git(L.repo, {"config", "filter.slow.clean", "cat"});
        git(L.repo, {"config", "filter.slow.smudge", "sleep 62; cat"});
        put(L.repo, "data.bin", "large file content\n");
        git(L.repo, {"add", ".gitattributes", "data.bin"});
        git(L.repo, {"commit", "-q", "-m", "big"});
        git(L.repo, {"checkout", "-q", "main"});
        GitEngine &e = L.open();
        QElapsedTimer t;
        t.start();
        auto done = std::make_shared<bool>(false);
        auto out = std::make_shared<GitOutcome>();
        e.checkout("big", false, GitSource::Button, [done, out](const GitOutcome &o) {
            *out = o;
            *done = true;
        });
        waitFor([done] { return *done; }, 150000);
        check("R26 the switch completes with the file in place",
              *done && out->ok && L.read("data.bin") == "large file content\n" &&
                  git(L.repo, {"rev-parse", "--abbrev-ref", "HEAD"}).out == "big",
              describe(*out) + QString(" after %1 ms").arg(t.elapsed()) + "\n" +
                  git(L.repo, {"status", "--short"}).out);
    }
    g_verbose = was;
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    g_verbose = qEnvironmentVariableIntValue("NOTEPATRA_FUZZ_VERBOSE") > 0;

    QTemporaryDir tmp;
    if (!tmp.isValid())
        return 2;
    if (qEnvironmentVariableIntValue("NOTEPATRA_FUZZ_KEEP") > 0) {
        tmp.setAutoRemove(false);
        std::printf("keeping %s\n", qPrintable(tmp.path()));
    }
    const QString base = QDir(tmp.path()).filePath(QString::fromUtf8("fuzz base ü नमस्ते"));
    QDir().mkpath(base + "/home");
    const QString globalCfg = base + "/gitconfig";
    {
        QFile f(globalCfg);
        f.open(QIODevice::WriteOnly);
        f.write("[user]\n\tname = Fuzz User\n\temail = fuzz@example.invalid\n"
                "[init]\n\tdefaultBranch = main\n[advice]\n\tdetachedHead = false\n"
                "[core]\n\tautocrlf = false\n[gc]\n\tauto = 0\n");
    }
    npSetEnv("HOME", base + "/home");
    npSetEnv("XDG_CONFIG_HOME", base + "/home/.config");
    npSetEnv("GIT_CONFIG_GLOBAL", globalCfg);
    qputenv("GIT_CONFIG_NOSYSTEM", "1");
    qputenv("GIT_TERMINAL_PROMPT", "0");
    for (const char *v : {"GIT_DIR", "GIT_WORK_TREE", "GIT_INDEX_FILE", "GIT_ASKPASS",
                          "SSH_ASKPASS", "GIT_EDITOR", "GIT_SEQUENCE_EDITOR"})
        qunsetenv(v);

    QList<quint32> seeds{11, 22, 33, 44, 55, 66};
    if (!qEnvironmentVariable("NOTEPATRA_FUZZ_ONLY").isEmpty()) {
        seeds.clear();
        for (const QString &s : qEnvironmentVariable("NOTEPATRA_FUZZ_ONLY")
                                    .split(QRegularExpression("[,\\s]+"), Qt::SkipEmptyParts))
            seeds << s.toUInt();
    }
    for (const QString &s : qEnvironmentVariable("NOTEPATRA_FUZZ_SEEDS")
                                .split(QRegularExpression("[,\\s]+"), Qt::SkipEmptyParts))
        seeds << s.toUInt();
    int steps = qEnvironmentVariableIntValue("NOTEPATRA_FUZZ_STEPS");
    if (steps <= 0)
        steps = 40;

    if (qEnvironmentVariableIntValue("NOTEPATRA_FUZZ_SKIP_REGRESSIONS") <= 0)
        runRegressions(base);
    if (qEnvironmentVariableIntValue("NOTEPATRA_FUZZ_REGRESSIONS_ONLY") > 0)
        seeds.clear();

    QElapsedTimer clock;
    clock.start();
    QMap<QString, Coverage> total;
    QMap<QString, int> diffCompared, diffNot;
    int actions = 0;
    QList<quint32> diffSeeds;
    if (qEnvironmentVariable("NOTEPATRA_FUZZ_ONLY").isEmpty() &&
        qEnvironmentVariable("NOTEPATRA_FUZZ_DIFF") != "0" && !seeds.isEmpty())
        diffSeeds = kDiffSeeds;
    for (quint32 seed : seeds + diffSeeds) {
        Fuzzer f(base, seed, steps, diffMode() || diffSeeds.contains(seed));
        f.runSeed();
        actions += f.actions;
        for (auto it = f.diffCompared.cbegin(); it != f.diffCompared.cend(); ++it)
            diffCompared[it.key()] += it.value();
        for (auto it = f.diffNot.cbegin(); it != f.diffNot.cend(); ++it)
            diffNot[it.key()] += it.value();
        for (auto it = f.coverage.cbegin(); it != f.coverage.cend(); ++it) {
            Coverage &c = total[it.key()];
            c.runs += it.value().runs;
            c.ok += it.value().ok;
            c.undoNow += it.value().undoNow;
            c.undoLater += it.value().undoLater;
            c.undoRefused += it.value().undoRefused;
        }
    }
    std::printf("\n== coverage: %d actions over %d seeds in %.1fs ==\n", actions,
                int(seeds.size()), clock.elapsed() / 1000.0);
    std::printf("  %-22s %5s %5s %9s %11s %8s\n", "action", "runs", "ok", "undo-now",
                "undo-later", "refused");
    for (auto it = total.cbegin(); it != total.cend(); ++it)
        std::printf("  %-22s %5d %5d %9d %11d %8d\n", qPrintable(it.key()), it.value().runs,
                    it.value().ok, it.value().undoNow, it.value().undoLater,
                    it.value().undoRefused);
    if (!diffCompared.isEmpty() || !diffNot.isEmpty()) {
        int n = 0;
        for (int v : diffCompared)
            n += v;
        std::printf("\n== compared with the git command line: %d end states ==\n", n);
        QSet<QString> names;
        for (auto it = diffCompared.cbegin(); it != diffCompared.cend(); ++it)
            names.insert(it.key());
        for (auto it = diffNot.cbegin(); it != diffNot.cend(); ++it)
            names.insert(it.key());
        QStringList sorted = names.values();
        sorted.sort();
        std::printf("  %-22s %8s %22s\n", "action", "compared", "not (refused/no twin)");
        for (const QString &k : sorted)
            std::printf("  %-22s %8d %22d\n", qPrintable(k), diffCompared.value(k),
                        diffNot.value(k));
    }
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
