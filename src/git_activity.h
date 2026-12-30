// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef NOTEPATRA_GIT_ACTIVITY_H
#define NOTEPATRA_GIT_ACTIVITY_H

// The Git activity log: one entry per action (a button, a terminal-typed
// git command or an MCP call), with the exact commands, the refs that moved
// and how to undo it. Stored per repository in
// <git-dir>/notepatra/activity.jsonl, so it is never committed.
//
// The file is append-only JSON lines. An entry is one line; marking an
// entry undone appends a small {"type":"undone"} line. A line that does not
// parse is skipped, never fatal. Past ~1.2x the cap the file is rewritten
// atomically with the newest kCap entries.

#include <QDateTime>
#include <QJsonObject>
#include <QMap>
#include <QString>
#include <QStringList>
#include <QVector>

enum class GitSource { Button, Terminal, Mcp };
QString gitSourceName(GitSource s);
GitSource gitSourceFromName(const QString &s);

// One git command an action ran.
struct GitCommandRecord {
    QStringList args; // without the leading "git"
    int exitCode = -1;
    QString output; // tail of stdout + stderr (capped)
    qint64 ms = 0;
    QJsonObject toJson() const;
    static GitCommandRecord fromJson(const QJsonObject &o);
};

// Where HEAD pointed: a branch ("refs/heads/main") or detached (ref empty).
struct GitHeadState {
    QString ref;
    QString oid; // empty on an unborn branch
    bool operator==(const GitHeadState &o) const {
        return ref == o.ref && oid == o.oid;
    }
    bool operator!=(const GitHeadState &o) const {
        return !(*this == o);
    }
    QString branch() const; // "main", or empty when detached
    QJsonObject toJson() const;
    static GitHeadState fromJson(const QJsonObject &o);
};

// A ref that changed; an empty side means the ref did not exist.
struct GitRefChange {
    QString ref;
    QString before;
    QString after;
    QJsonObject toJson() const;
    static GitRefChange fromJson(const QJsonObject &o);
};

// Every ref (heads, tags, remotes, stash; never refs/notepatra/) plus HEAD.
struct GitRefSnapshot {
    bool valid = false;
    GitHeadState head;
    QMap<QString, QString> refs; // refname -> oid
    // Refs that differ between this snapshot and `after`.
    QVector<GitRefChange> diff(const GitRefSnapshot &after) const;
    QJsonObject toJson() const;
    static GitRefSnapshot fromJson(const QJsonObject &o);
};

// One way to undo an entry, when there is a choice (a push has two).
struct GitUndoOption {
    QString id;
    QString label;
    QString detail;
    bool requiresConfirm = false; // the caller must pass confirm=true
    bool dangerous = false;       // red warning in the UI
    QJsonObject toJson() const;
    static GitUndoOption fromJson(const QJsonObject &o);
};

struct GitActivityEntry {
    QString id;
    QDateTime time;
    QString action;      // machine name: "commit", "push", "terminal", "undo", ...
    QString title;       // plain words: "Commit (Save version) on main"
    QString explanation; // "what this did"
    GitSource source = GitSource::Button;
    bool ok = false;
    QString error;
    QString errorKind;
    QVector<GitCommandRecord> commands;
    GitHeadState headBefore;
    GitHeadState headAfter;
    QVector<GitRefChange> refChanges;
    // Undo: kind + data say how; empty kind = cannot, with the reason.
    QString undoKind;
    QJsonObject undoData;
    QVector<GitUndoOption> undoOptions;
    QString undoUnavailable;
    bool undone = false;
    QString undoneBy;  // id of the entry that undid this one
    QString undoes;    // for an undo entry: the id it undid
    QString leftState; // "merging", "rebasing", ... when the action stopped midway
    QJsonObject data;  // action-specific extras (commit oid, files, ...)

    bool canUndo() const {
        return !undone && !undoKind.isEmpty();
    }
    QJsonObject toJson() const;
    static GitActivityEntry fromJson(const QJsonObject &o, bool *ok = nullptr);
};

class GitActivityLog {
  public:
    static constexpr int kCap = 1000;
    // Entries (and the safety copies behind their Undo) younger than this
    // are kept even past kCap.
    static constexpr int kKeepDays = 14;

    GitActivityLog() = default;
    explicit GitActivityLog(const QString &file) : m_file(file) {}

    // <git-dir>/notepatra/activity.jsonl
    static QString pathForGitDir(const QString &gitDir);
    // Sortable, ref-name safe, unique: "20261224T103000123-a1b2".
    static QString newId();

    QString file() const {
        return m_file;
    }
    void setFile(const QString &path) {
        m_file = path;
    }

    // Reads the file; a corrupt line is skipped and counted.
    bool load(QString *err = nullptr);
    // Parses the file's bytes the same way load() does (worker threads).
    static QVector<GitActivityEntry> parse(const QByteArray &bytes, int *corrupt, int *lines);
    void setEntries(const QVector<GitActivityEntry> &entries, int corrupt, int lines);

    const QVector<GitActivityEntry> &entries() const {
        return m_entries;
    }
    int corruptLines() const {
        return m_corrupt;
    }
    int indexOf(const QString &id) const;
    const GitActivityEntry *find(const QString &id) const;
    // The newest entry that left an operation in progress (merge, rebase).
    const GitActivityEntry *lastInProgress() const;

    bool append(const GitActivityEntry &e, QString *err = nullptr);
    bool markUndone(const QString &id, const QString &byId, QString *err = nullptr);
    // Ids dropped by the last compaction (their undo refs can go).
    QStringList takeDroppedIds();

  private:
    void trimToCap();

  public:

  private:
    bool appendLine(const QJsonObject &o, QString *err);
    bool compact(QString *err);

    QString m_file;
    QVector<GitActivityEntry> m_entries;
    int m_corrupt = 0;
    int m_lines = 0;
    QStringList m_dropped;
};

#endif
