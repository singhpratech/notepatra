// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef NOTEPATRA_GIT_ENGINE_P_H
#define NOTEPATRA_GIT_ENGINE_P_H

// Private to git_engine*.cpp: the worker-thread side of GitEngine.

#include "git_engine.h"

#include <QAtomicInt>
#include <QByteArray>
#include <QList>
#include <QPair>
#include <QProcessEnvironment>

struct GitEngineCore {
    QString dir;  // as given to the engine
    QString root; // set by the open job; read only by jobs after it
    QString gitDir;
    bool open = false;
    QAtomicInt cancelled{0};
    QAtomicInt cancelJob{0}; // GitEngine::cancelRunning(); cleared when the next job starts
    QAtomicInt version{-1};  // git's major * 1000 + minor; -1 not asked yet
};

struct GitRunOptions {
    int timeoutMs = 60000; // total; with progress, time without output
    bool literal = false;  // GIT_LITERAL_PATHSPECS=1 (client paths after "--")
    bool record = false;   // add to the activity entry's commands
    bool progress = false; // stream stderr progress lines to the UI
    bool network = false;  // ssh BatchMode
    QByteArray input;      // stdin
    QList<QPair<QString, QString>> env;
    QString cwd;         // default: the repository root
    QStringList preArgs; // before the subcommand ("-c", "x=y"), not in the record
    QString sshCommand;  // network: this ssh command, not core.sshCommand
    QString httpUrl;     // network: HTTPS URL for GIT_ASKPASS scope matching
    GitHttpAuth httpAuth; // network: optional pre-supplied HTTPS token/user
};

struct GitRunResult {
    bool started = false;
    bool ok = false;
    bool timedOut = false;
    bool cancelled = false;
    int exitCode = -1;
    QByteArray out;
    QByteArray err;
    // After a failure: a lock file another git holds right now (index.lock,
    // HEAD.lock, the current branch's), "" when none. git doesn't always say
    // so itself (a stash exits 1 in silence, a merge says "fix conflicts").
    QString heldLock;
    QString outText() const {
        return QString::fromUtf8(out);
    }
    QString errText() const {
        return QString::fromUtf8(err);
    }
    // git's own words: stderr, else stdout.
    QString text() const;
};

// Snapshot of uncommitted work saved as a commit (see GitJobContext::snapshot).
struct GitWorkSnapshot {
    QString commit;      // tree = files incl. untracked; protected by a ref
    QString indexTree;   // the index as it was
    QString head;        // HEAD at the time ("" unborn)
    QStringList skipped; // big untracked files left out
    QStringList unmerged; // conflict stages ("mode oid stage\tpath") indexTree can't hold
    QString raw;          // commit whose tree has the exact bytes of converted files ("" none)
    bool isNull() const {
        return commit.isEmpty();
    }
    QJsonObject toJson() const;
    static GitWorkSnapshot fromJson(const QJsonObject &o);
};

class GitJobContext {
  public:
    GitJobContext(GitEngine *engine, std::shared_ptr<GitEngineCore> core);
    ~GitJobContext();
    GitJobContext(const GitJobContext &) = delete;
    GitJobContext &operator=(const GitJobContext &) = delete;

    GitRunResult git(const QStringList &args, const GitRunOptions &o = GitRunOptions());
    // Same, recorded in the activity entry.
    GitRunResult act(const QStringList &args, GitRunOptions o = GitRunOptions());

    QString root() const {
        return m_core->root;
    }
    // git's version as major * 1000 + minor (2.43 is 2043); 0 if unknown.
    int gitVersion();
    QString gitDir() const {
        return m_core->gitDir;
    }
    bool cancelled() const {
        return m_core->cancelled.loadAcquire() != 0 || m_core->cancelJob.loadAcquire() != 0;
    }

    QString revParse(const QString &rev); // full oid, or "" when it doesn't resolve
    QString headBranch();                 // "main", "" when detached
    GitRefSnapshot refs();
    GitStatus status();
    QString state(); // "", "merging", "rebasing", "cherry-picking", "reverting"
    // A lock file another git program holds that an action writing the
    // index, HEAD or the current branch would hit: index.lock, HEAD.lock or
    // refs/heads/<branch>.lock (shown as a path; "" when none). Reads files
    // only, no git call.
    QString heldLock() const;
    // When a merge, rebase, cherry-pick, revert, git am or git bisect is in
    // progress (Notepatra's or the terminal's): why an action that moves
    // HEAD or a branch must wait, in plain words. "" when none.
    QString busyReason();
    // The operation in progress: rebase orig-head, else MERGE_HEAD /
    // CHERRY_PICK_HEAD / REVERT_HEAD ("" when none).
    QString operationHead();
    bool hasLocalChanges();
    QString configGet(const QString &key, bool global = false);
    QStringList configGetAll(const QString &key, bool global);

    // Commits in `tip` not in `base` that a remote-tracking ref already has.
    int pushedCount(const QString &base, const QString &tip);
    bool isPushed(const QString &oid);

    // refs/notepatra/undo/<id>/<name> -> oid, keeping it from gc.
    bool protect(const QString &id, const QString &name, const QString &oid);
    // A tree (a staging area) wrapped in a commit and protected the same way.
    bool keepTree(const QString &id, const QString &name, const QString &tree);
    // Same for many oids at once: refs/notepatra/undo/<id>/<prefix><n>.
    void protectMany(const QString &id, const QString &prefix, const QStringList &oids);
    // Saves the working tree (untracked files too) and the index as a
    // commit under refs/notepatra/undo/<id>/<name>. Empty paths = everything.
    // Untracked files over 64 MB are left out unless includeLarge (set it
    // when the action itself deletes or overwrites untracked files).
    // Returns a null snapshot when there is nothing to save.
    GitWorkSnapshot snapshot(const QString &id, const QString &name,
                             const QStringList &paths = QStringList(), QString *err = nullptr,
                             bool includeLarge = false);
    // The same, before something that writes `overwrite`'s files over the
    // working tree (reset --hard, checkout -f): a big untracked file that
    // tree also has is kept in the snapshot, or it would be lost.
    GitWorkSnapshot snapshotBefore(const QString &id, const QString &name,
                                   const QString &overwrite, QString *err = nullptr);
    // Puts files and index back as the snapshot had them. Empty paths =
    // everything (untracked files the snapshot didn't have are deleted,
    // except big ones it skipped or couldn't have held).
    bool restoreSnapshot(const GitWorkSnapshot &s, const QStringList &paths, QString *err);
    // Keeps the blobs of index entries reachable under the undo refs.
    bool keepEntries(const QString &id, const QString &name, const QJsonArray &entries);
    // Index entries ("mode oid stage\tpath") for paths, for an exact restore.
    QJsonArray indexEntries(const QStringList &paths);
    bool restoreIndexEntries(const QStringList &paths, const QJsonArray &entries, QString *err);
    // Tracked files missing from the working tree (deleted, not staged).
    QStringList missingFiles();
    // Deletes each of `paths` again that is back in the working tree with
    // exactly the content the index has for it. Returns those left because
    // they differ (or couldn't be checked or removed).
    QStringList deleteAgainIfUnchanged(const QStringList &paths);

    QString writeTempFile(const QString &name, const QString &text, QString *err);
    // Exact bytes of `files` (paths from the root) where git converts them,
    // as a commit; "" when nothing needs it. writeRawCopy puts them back.
    QString rawCopy(const QString &id, const QStringList &files, const GitRunOptions &idOpts);
    bool writeRawCopy(const QString &raw, const QStringList &paths, QString *err);

    void progress(const QString &text, int percent);
    void started(const QString &title);
    // What the passphrase dialog says the key is for (set by started()).
    void setTitle(const QString &title) {
        m_title = title;
    }
    // Stores an HTTPS username + access token in git's configured credential
    // helper (never recorded in activity logs). Ensures a helper is set first.
    bool approveCredential(const QString &url, const QString &username, const QByteArray &secret);

    QVector<GitCommandRecord> commands;
    // What a post-checkout hook said when it failed after its command had
    // done the job (see act()).
    QStringList hookWarnings;
    GitRefSnapshot before;

  private:
    QProcessEnvironment baseEnv(const GitRunOptions &o);
    GitEngine *m_engine;
    std::shared_ptr<GitEngineCore> m_core;
    QString m_title;    // the action, for the passphrase dialog
    QString m_askToken; // GitAskpass ticket, opened by the first ssh call
};

namespace GitEngineDetail {
// "Another git program holds <lock>": wait, or delete it after a crash.
QString lockMessage(const QString &lockPath);
// Classifies git's failure text: sets kind + a plain message.
void classify(const GitRunResult &r, const QString &what, GitOutcome &o);
void fail(GitOutcome &o, const QString &kind, const QString &message);
// Before writing the index or HEAD: refuses (InProgress, true) while
// another git holds a lock the action would hit and, when movesHead (it
// moves HEAD or a branch), while an operation is in progress.
bool refuseWhenBusy(GitJobContext &ctx, GitOutcome &o, bool movesHead);
QString shortOid(const QString &oid);
// The password in a URL (scheme://user:password@host), or a token used as
// the user name (https://<long token>@host), as ***: what Notepatra logs,
// shows or hands to an MCP client never carries it.
QString redactCredentials(const QString &text);
bool hasCredentials(const QJsonValue &v);
// Every text of an outcome and its activity entry, scrubbed; an Undo that
// would need a password-bearing address kept on disk is turned off.
void scrubSecrets(GitOutcome &o);
// A branch name as one plain argument of pull: a valid ref name that git
// can't read as a refspec ("+a:b" force-moves a local branch, ":x" too).
bool plainBranchArg(GitJobContext &ctx, const QString &branch);
} // namespace GitEngineDetail

#endif
