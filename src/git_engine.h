// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef NOTEPATRA_GIT_ENGINE_H
#define NOTEPATRA_GIT_ENGINE_H

// GitEngine: the action layer of the Git tool for one repository. Every
// action runs the real git CLI on a worker thread (one at a time, in call
// order), never on the GUI thread, and every callback runs on the GUI
// thread. Each write action becomes a GitActivityEntry with the commands it
// ran, the refs that moved and an undo plan (or the reason there is none).
//
// git never prompts: GIT_TERMINAL_PROMPT=0, GCM_INTERACTIVE=never, ssh in
// BatchMode. A missing credential comes back as ErrorKind::NeedsSignIn.
// Anything that can lose work (discard, reset --hard, branch -D, rewrite,
// checkout over changes, stash drop) first saves a safety snapshot under
// refs/notepatra/undo/<id>/.

#include "git_activity.h"

#include <QAtomicInt>
#include <QJsonObject>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVector>

#include <functional>
#include <memory>

class QThreadPool;
struct GitEngineCore;
class GitJobContext;

namespace GitErrorKind {
// Values of GitOutcome::errorKind (also written to the activity log).
inline const char *const None = "";
inline const char *const NotARepo = "not_a_repo";
inline const char *const GitMissing = "git_missing";
inline const char *const NeedsSignIn = "needs_sign_in";
inline const char *const Network = "network";
inline const char *const NotFound = "not_found";
inline const char *const Conflict = "conflict";
inline const char *const NeedsConfirm = "needs_confirm";
inline const char *const Refused = "refused";
inline const char *const InProgress = "in_progress";
inline const char *const Timeout = "timeout";
inline const char *const Cancelled = "cancelled";
inline const char *const Failed = "failed";
} // namespace GitErrorKind

struct GitOutcome {
    bool ok = false;
    QString errorKind; // GitErrorKind::*
    QString message;   // plain words: what happened, or what to do next
    QString entryId;   // the activity entry, when the action was logged
    QJsonObject data;  // action extras (commit oid, options, ...)
    GitActivityEntry entry;
    QJsonObject toJson() const;
};

struct GitStatusEntry {
    QString path;
    QString origPath;           // renames/copies
    QChar x = QLatin1Char('.'); // index side ('.' unchanged)
    QChar y = QLatin1Char('.'); // working-tree side
    bool untracked = false;
    bool ignored = false;
    bool conflicted = false;
    bool staged() const {
        return !untracked && !conflicted && x != QLatin1Char('.');
    }
    bool unstaged() const {
        return untracked || (!conflicted && y != QLatin1Char('.'));
    }
    QString conflictKind() const; // "both modified", "deleted by them", ...
    QJsonObject toJson() const;
};

struct GitStatus {
    bool ok = false;
    QString error;
    QString branch; // empty when detached
    QString headOid;
    bool detached = false;
    bool unborn = false;
    QString upstream;
    int ahead = 0;
    int behind = 0;
    QString state; // "", "merging", "rebasing", "cherry-picking", "reverting"
    int stashCount = 0;
    QVector<GitStatusEntry> entries;
    QVector<GitStatusEntry> conflicts() const;
    bool isClean() const;
    QJsonObject toJson() const;
    // Parses `git status --porcelain=v2 --branch -z` output.
    static GitStatus parsePorcelainV2(const QByteArray &out);
};

struct GitCommitInfo {
    QString oid;
    QStringList parents;
    QString authorName;
    QString authorEmail;
    QDateTime authorTime;
    QDateTime commitTime;
    QStringList refs; // decorations: "HEAD -> main", "origin/main", "tag: v1"
    QString subject;
    QJsonObject toJson() const;
};

struct GitLogQuery {
    int skip = 0;
    int limit = 200;
    bool allRefs = true; // every branch/tag/remote, for the graph
    QString ref;         // when !allRefs; empty = HEAD
    QString path;        // optional: history of one file
};

struct GitLogPage {
    QVector<GitCommitInfo> commits;
    bool hasMore = false;
    QString error;
};

struct GitBranchInfo {
    QString name; // "main" or "origin/main"
    QString fullRef;
    QString oid;
    bool isRemote = false;
    bool isHead = false;
    QString remote;   // for remote branches
    QString upstream; // for local branches: "origin/main"
    bool upstreamGone = false;
    int ahead = 0;
    int behind = 0;
    QString subject;
    QDateTime date;
    QJsonObject toJson() const;
};

struct GitRemoteInfo {
    QString name;
    QString fetchUrl;
    QString pushUrl;
    QJsonObject toJson() const;
};

struct GitStashInfo {
    int index = 0;
    QString oid;
    QString message;
    QJsonObject toJson() const;
};

struct GitTagInfo {
    QString name;
    QString oid;    // the tag ref's object (tag object when annotated)
    QString target; // the commit it points at
    bool annotated = false;
    QString subject;
    QJsonObject toJson() const;
};

// One file a commit changed (against its first parent).
struct GitFileChange {
    QString path;
    QString origPath; // renames/copies
    QChar status = QLatin1Char('M'); // A, M, D, R, C, T
    int added = 0;
    int removed = 0;
    bool binary = false;
};

struct GitCommitDetails {
    QString oid;
    QStringList parents;
    QString authorName;
    QString authorEmail;
    QDateTime authorTime;
    QString message; // full message
    QVector<GitFileChange> files;
    QString error;
};

struct GitIdentity {
    QString name;
    QString email;
    QString scope; // "global" or "local": where the values came from
    QJsonObject toJson() const;
};

// Optional HTTPS sign-in supplied by the user in Clone / Connect (memory only,
// never written to remote URLs, .git/config, or the activity log).
struct GitHttpAuth {
    QString user;
    QByteArray secret; // Personal Access Token or password
    bool rememberSession = true;
    bool saveKeychain = false;
    bool isEmpty() const {
        return user.isEmpty() && secret.isEmpty();
    }
};

// One commit of a history rewrite, in the new order (oldest first).
struct GitRewriteStep {
    enum Op { Pick, Reword, Squash, Drop, Split };
    Op op = Pick;
    QString oid;
    // Reword: the new message. Squash: the commit joins the one before it;
    // the message on the FIRST commit of a squash group is the combined
    // message (empty keeps the first commit's message).
    QString message;
};

class GitEngine : public QObject {
    Q_OBJECT
  public:
    using Done = std::function<void(const GitOutcome &)>;

    // Opens the repository containing `dir` on the worker (see opened()).
    explicit GitEngine(const QString &dir, QObject *parent = nullptr);
    // Cancels the running git command and waits for the worker.
    ~GitEngine() override;

    bool isOpen() const {
        return m_open;
    }
    QString openError() const {
        return m_openError;
    }
    QString root() const {
        return m_root;
    }
    QString gitDir() const {
        return m_gitDir;
    }
    // Runs `done` once the repository is open (at once if it already is).
    void whenOpen(std::function<void(bool ok, const QString &error)> done);

    GitActivityLog &activity() {
        return m_log;
    }
    const GitActivityLog &activity() const {
        return m_log;
    }
    // What Undo of this entry would do, in plain words (no git call).
    QString describeUndo(const QString &entryId) const;

    // ── Queries (not logged) ───────────────────────────────────────────
    void status(std::function<void(const GitStatus &)> done);
    void log(const GitLogQuery &q, std::function<void(const GitLogPage &)> done);
    void branches(std::function<void(const QVector<GitBranchInfo> &, const QString &err)> done);
    void remotes(std::function<void(const QVector<GitRemoteInfo> &, const QString &err)> done);
    void stashes(std::function<void(const QVector<GitStashInfo> &, const QString &err)> done);
    void tags(std::function<void(const QVector<GitTagInfo> &, const QString &err)> done);
    void identity(std::function<void(const GitIdentity &, const QString &err)> done);
    void snapshotRefs(std::function<void(const GitRefSnapshot &)> done);
    // `git ls-remote --heads` against a URL or remote name: reachable,
    // needs sign-in, or not found. sshKey: sign in with this private key
    // file instead of the repository's setting.
    // forClone: for a new repository, so the global ssh settings apply (as
    // clone() uses them), not those of the repository this engine has open.
    void testRemote(const QString &urlOrRemote, Done done, const QString &sshKey = QString(),
                    bool forClone = false, const GitHttpAuth &httpAuth = GitHttpAuth());
    // The SSH key core.sshCommand names (its -i file, "" when ssh picks),
    // and the command itself.
    void sshKey(std::function<void(const QString &keyPath, const QString &command)> done);
    // The full message and the files a commit changed, with +/- counts.
    void commitDetails(const QString &oid, std::function<void(const GitCommitDetails &)> done);
    // A file's bytes at a revision ("HEAD", an oid, ":" = the index); an
    // empty rev reads the working tree. Files over 64 MB are refused.
    void fileAt(const QString &rev, const QString &path,
                std::function<void(const QByteArray &bytes, const QString &err)> done);

    // ── Branches ───────────────────────────────────────────────────────
    // A branch name, tag or commit. discardLocalChanges = --force, after a
    // safety snapshot.
    void checkout(const QString &target, bool discardLocalChanges, GitSource src, Done done);
    void createBranch(const QString &name, const QString &startPoint, bool switchTo, GitSource src,
                      Done done);
    void renameBranch(const QString &from, const QString &to, GitSource src, Done done);
    void deleteBranch(const QString &name, bool force, GitSource src, Done done);
    // "origin/feature" -> local "feature" tracking it.
    void trackRemoteBranch(const QString &remoteBranch, const QString &localName, bool switchTo,
                           GitSource src, Done done);
    void setUpstream(const QString &branch, const QString &upstream, GitSource src, Done done);

    // ── Working tree ───────────────────────────────────────────────────
    void stage(const QStringList &paths, GitSource src, Done done);
    void stageAll(GitSource src, Done done);
    void unstage(const QStringList &paths, GitSource src, Done done);
    void unstageAll(GitSource src, Done done);
    // Back to the last commit (index and files); untracked files are deleted.
    void discard(const QStringList &paths, GitSource src, Done done);
    void discardAll(bool includeUntracked, GitSource src, Done done);
    // mode: "soft", "mixed" or "hard".
    void resetTo(const QString &target, const QString &mode, GitSource src, Done done);
    void commit(const QString &message, bool amend, GitSource src, Done done);
    // Simple mode "Restore this version": saves uncommitted work as a
    // commit first, then commits the files exactly as they were at oid.
    // History is kept; Undo goes back to the state before the restore.
    void restoreVersion(const QString &oid, const QString &message, GitSource src, Done done);

    // ── Stash ──────────────────────────────────────────────────────────
    void stashPush(const QString &message, bool includeUntracked, GitSource src, Done done);
    void stashPop(int index, GitSource src, Done done);
    void stashDrop(int index, GitSource src, Done done);

    // ── Merge, revert, cherry-pick, conflicts ──────────────────────────
    void merge(const QString &ref, bool noFastForward, GitSource src, Done done);
    void revert(const QString &oid, GitSource src, Done done);
    void cherryPick(const QString &oid, GitSource src, Done done);
    // side: "ours" or "theirs".
    void resolveConflict(const QString &path, const QString &side, GitSource src, Done done);
    void markResolved(const QStringList &paths, GitSource src, Done done);
    // Finishes / abandons the merge, rebase, cherry-pick or revert in progress.
    void continueOperation(GitSource src, Done done);
    void abortOperation(GitSource src, Done done);

    // ── Tags ───────────────────────────────────────────────────────────
    // Annotated when message is non-empty.
    void tagCreate(const QString &name, const QString &target, const QString &message,
                   GitSource src, Done done);
    void tagDelete(const QString &name, GitSource src, Done done);
    void tagPush(const QString &remote, const QString &name, GitSource src, Done done);

    // ── Remotes and the server side ────────────────────────────────────
    void remoteAdd(const QString &name, const QString &url, GitSource src, Done done);
    void remoteRemove(const QString &name, GitSource src, Done done);
    void remoteRename(const QString &from, const QString &to, GitSource src, Done done);
    void remoteSetUrl(const QString &name, const QString &url, GitSource src, Done done);
    void fetchAll(GitSource src, Done done);
    // Merge pull (never rebase). Empty remote/branch = the upstream.
    void pull(const QString &remote, const QString &branch, GitSource src, Done done);
    // Pushes local `branch` (empty = current) to remote/<branch>.
    void push(const QString &remote, const QString &branch, bool setUpstream, GitSource src,
              Done done);
    void deleteRemoteBranch(const QString &remote, const QString &branch, GitSource src, Done done);
    // Clones into targetDir (must not exist or be empty); progress() reports.
    // The outcome's data.root names the new repository. sshKey: sign in
    // with this private key file, and keep using it in the new repository.
    void clone(const QString &url, const QString &targetDir, GitSource src, Done done,
               const QString &sshKey = QString(), const GitHttpAuth &httpAuth = GitHttpAuth());
    // `git init` in dir (no repository needed). data.root/git_dir name the
    // new repository; the entry goes into its activity log.
    void init(const QString &dir, GitSource src, Done done);

    // ── Identity and sign-in ───────────────────────────────────────────
    void setIdentity(const QString &name, const QString &email, bool global, GitSource src,
                     Done done);
    // "Remember me": credential.helper = the platform's keychain helper.
    void setupCredentialHelper(GitSource src, Done done);
    // Saves an HTTPS username + access token via `git credential approve`
    // (system keychain / git credential helper; never logged or stored by Notepatra).
    void saveHttpCredential(const QString &url, const QString &username, const QByteArray &secret,
                            GitSource src, Done done);
    // This repository signs in over SSH with keyPath (core.sshCommand
    // "ssh -i <key> -o IdentitiesOnly=yes"); "" = let ssh pick again.
    void setSshKey(const QString &keyPath, GitSource src, Done done);
    // The helper setupCredentialHelper would pick on this machine.
    static QString platformCredentialHelper();
    // GitErrorKind for git's failure text, plus a plain-words hint.
    static QString errorKindForOutput(const QString &gitOutput, QString *plainMessage = nullptr);

    // ── History rewrite ────────────────────────────────────────────────
    // `steps` covers a contiguous range ending at HEAD (oldest first, in
    // the NEW order). Commits already on a remote refuse with NeedsConfirm
    // unless allowPushed.
    void rewrite(const QVector<GitRewriteStep> &steps, bool allowPushed, GitSource src, Done done);

    // ── Undo ───────────────────────────────────────────────────────────
    // option: one of entry.undoOptions[].id when the entry has options.
    // Options with requiresConfirm refuse (NeedsConfirm) unless confirm.
    void undo(const QString &entryId, const QString &option, bool confirm, GitSource src,
              Done done);

    // ── More actions (git_engine_extra.cpp) ────────────────────────────
    // `git stash apply`: like stashPop, but the stash stays in the list.
    void stashApply(int index, GitSource src, Done done);
    // `git pull --ff-only`: refuses (Refused, data.diverged) instead of
    // making a merge commit when the branches have both moved on.
    void pullFastForwardOnly(const QString &remote, const QString &branch, GitSource src,
                             Done done);
    // What rewrite(steps) would do, without doing it (not logged). Fails
    // with the same refusals rewrite gives; data.plan describes the new
    // history (oldest first), data.pushed how many commits the server has.
    void rewritePlan(const QVector<GitRewriteStep> &steps, Done done);

    // ── Commands run outside the engine (terminal, other tools) ────────
    // Records an entry from two ref snapshots taken around the command.
    // Undo moves changed local refs back; returns the entry id.
    // `interrupted`: instead an action of Notepatra's own that a crash or a
    // forced quit stopped half-way (found at the next start).
    QString recordExternal(const QString &commandLine, GitSource src, const GitRefSnapshot &before,
                           const GitRefSnapshot &after, int exitCode, const QString &output,
                           const QString &interrupted = QString());
    // Convenience: snapshots now and diffs against the last snapshot the
    // engine took (after its own last action or refresh()). Records an
    // entry when refs moved or the command was a git command.
    void noteExternalCommand(const QString &commandLine, int exitCode, const QString &output,
                             GitSource src, std::function<void(const QString &entryId)> done = {});
    // Refreshes the baseline snapshot used by noteExternalCommand.
    void refresh();

    // Stops the git command running now (network actions report
    // ErrorKind::Cancelled). Queued jobs still run.
    void cancelRunning();

    // Async jobs not yet finished (queued + running).
    int pendingJobs() const {
        return m_pending.loadAcquire();
    }

  signals:
    void opened(bool ok, const QString &error);
    void actionStarted(const QString &title);
    void actionFinished(const GitOutcome &outcome);
    void progress(const QString &text, int percent);
    void refsChanged();
    void activityChanged();

  private:
    friend class GitJobContext;
    using Body = std::function<void(GitJobContext &, GitOutcome &)>;
    void enqueue(std::function<void()> job);
    // A logged write action: snapshots refs around `body`, builds the entry.
    void runAction(const QString &action, const QString &title, GitSource src, Body body, Done done,
                   bool needsRepo = true);
    void finishAction(GitOutcome outcome, const GitRefSnapshot &after, Done done,
                      const QString &undoneId);
    template <typename T>
    void runQuery(std::function<T(GitJobContext &)> work, std::function<void(const T &)> done);

    std::shared_ptr<GitEngineCore> m_core;
    QThreadPool *m_pool = nullptr;
    GitActivityLog m_log;
    QString m_root;
    QString m_gitDir;
    bool m_open = false;
    bool m_openDone = false;
    QString m_openError;
    QVector<std::function<void(bool, const QString &)>> m_openWaiters;
    GitRefSnapshot m_lastRefs;
    QAtomicInt m_pending{0};
};

#endif
