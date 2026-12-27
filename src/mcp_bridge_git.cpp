// SPDX-License-Identifier: GPL-3.0-or-later
//
// v0.1.141: the MCP git verbs that run through the shared GitEngine — the
// same engine (one per repository, GitEngineRegistry) the Git tool uses, so
// every change an AI tool makes lands in the repository's activity log with
// source "mcp" and can be undone from the Git tool or with git_undo.
//
// Wire contract (bridge verb == MCP tool name):
//   success  {"ok":true,"result":{..., "message", "activity_id", "can_undo",
//             "undo" | "undo_unavailable", "left_state"?, "data"?}}
//   failure  {"ok":false,"error":"<plain words>","error_kind":"...",
//             "next_step"?: "...", "activity_id": id|null, "can_undo": bool,
//             + "options" / "plan" / "preview" when they explain the refusal}
// error_kind is a GitErrorKind value or "invalid_arguments". Every change
// shows the Approve/Deny card first; validation runs before the card, and a
// destructive call without confirm (or with dry_run) changes nothing and
// answers with what it would do. The card names the repository; Approve
// re-checks that the workspace still points at it (R6).
//
// Card text is UI text (McpBridge::tr); error_kind and next_step are for the
// calling program and stay English. message and error carry the engine's own
// words, which are in the UI language.

#include "mcp_bridge.h"
#include "mcp_bridge_p.h"
#include "git_branch_name.h"
#include "git_engine.h"
#include "git_engine_registry.h"
#include "path_denylist.h"

#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QLocalSocket>
#include <QPointer>
#include <QSet>
#include <QUrl>

#include <memory>

namespace Card = McpBridgeCard;
using Reply = McpGitVerbs::Reply;

namespace {

constexpr int kMaxPaths = 100;
constexpr int kCommitMessageMax = 10000;
constexpr int kCardNameChars = 60;
constexpr int kListCap = 500;    // file lists in git_repo_info / previews
constexpr int kOutputCap = 4000; // command output in results
constexpr int kMaxRewriteSteps = 200;

const char *const kInvalid = "invalid_arguments";

// ── One request ────────────────────────────────────────────────────────

struct Req {
    QPointer<McpBridge> b;
    QPointer<QLocalSocket> c;
    int id = -1;
    QString verb;
    QJsonObject a;
    QPointer<GitEngine> e;
    QString root;          // the repository the card names
    bool approved = false; // running after Approve
    bool answered = false;
    // HEAD as the card was built on it (from the last status read before
    // Approve); the approved change is refused if it moved meanwhile.
    bool headSeen = false;
    QString headBranch, headOid;
    bool alive() const {
        return !answered && b && c && c->state() == QLocalSocket::ConnectedState;
    }
};
using R = std::shared_ptr<Req>;

// Approved requests still running (GUI thread only): the window closing
// answers them (McpGitVerbs::cancelAll).
QList<std::weak_ptr<Req>> &running() {
    static QList<std::weak_ptr<Req>> list;
    return list;
}

QJsonObject errDetail(const QString &kind, const QString &next, QJsonObject extra = QJsonObject()) {
    extra[QStringLiteral("error_kind")] = kind;
    if (!next.isEmpty())
        extra[QStringLiteral("next_step")] = next;
    if (!extra.contains(QLatin1String("activity_id")))
        extra[QStringLiteral("activity_id")] = QJsonValue();
    if (!extra.contains(QLatin1String("can_undo")))
        extra[QStringLiteral("can_undo")] = false;
    return extra;
}

void fail(const R &r, const QString &kind, const QString &msg, const QString &next = QString(),
          const QJsonObject &extra = QJsonObject()) {
    if (!r->alive())
        return;
    r->answered = true;
    McpGitVerbs::replyError(r->b, r->c, r->id, msg, errDetail(kind, next, extra));
}

void invalid(const R &r, const QString &msg) {
    fail(r, QLatin1String(kInvalid), msg);
}

void reply(const R &r, const QJsonObject &result) {
    if (!r->alive())
        return;
    r->answered = true;
    McpGitVerbs::reply(r->b, r->c, r->id, result);
}

QJsonObject dryRun(QJsonObject o) {
    o[QStringLiteral("dry_run")] = true;
    o[QStringLiteral("changed")] = false;
    o[QStringLiteral("activity_id")] = QJsonValue();
    o[QStringLiteral("can_undo")] = false;
    return o;
}

QString shownPath(const QString &p) {
    return Card::sanitize(QDir::toNativeSeparators(p));
}

QString shownName(const QString &s) {
    return Card::elide(Card::sanitize(s), kCardNameChars);
}

// A URL for a card: never shows a password.
QString shownUrl(const QString &url) {
    const QUrl u(url);
    if (u.isValid() && !u.scheme().isEmpty() && u.scheme().size() > 1)
        return Card::sanitize(u.toDisplayString(QUrl::RemovePassword));
    return Card::sanitize(url);
}

QStringList uniq(const QStringList &in) {
    QStringList out;
    for (const QString &s : in)
        if (!out.contains(s))
            out << s;
    return out;
}

bool isSecret(const QString &rel) {
    return PathDenylist::isSecretPath(QLatin1Char('/') + rel);
}

// ── Arguments ──────────────────────────────────────────────────────────

QString checkKeys(const R &r, const QStringList &allowed) {
    for (auto it = r->a.constBegin(); it != r->a.constEnd(); ++it)
        if (!allowed.contains(it.key()))
            return allowed.isEmpty()
                       ? QStringLiteral("%1 takes no arguments").arg(r->verb)
                       : QStringLiteral("unknown argument '%1' for %2 (it takes: %3)")
                             .arg(it.key(), r->verb, allowed.join(QStringLiteral(", ")));
    return QString();
}

QString argStr(const QJsonObject &a, const char *k, bool required, QString *out,
               int maxLen = 4096) {
    const QLatin1String key(k);
    out->clear();
    if (!a.contains(key))
        return required ? QStringLiteral("missing %1").arg(key) : QString();
    const QJsonValue v = a.value(key);
    if (!v.isString())
        return QStringLiteral("%1 must be a string").arg(key);
    const QString s = v.toString();
    if (s.size() > maxLen)
        return QStringLiteral("%1 is too long (max %2 characters)").arg(key).arg(maxLen);
    if (s.contains(QChar(0)))
        return QStringLiteral("%1 contains a NUL character").arg(key);
    if (required && s.trimmed().isEmpty())
        return QStringLiteral("missing %1").arg(key);
    *out = s;
    return QString();
}

QString argBool(const QJsonObject &a, const char *k, bool def, bool *out) {
    const QLatin1String key(k);
    *out = def;
    if (!a.contains(key))
        return QString();
    if (!a.value(key).isBool())
        return QStringLiteral("%1 must be a boolean").arg(key);
    *out = a.value(key).toBool();
    return QString();
}

QString argInt(const QJsonObject &a, const char *k, int lo, int hi, int def, int *out) {
    const QLatin1String key(k);
    *out = def;
    if (!a.contains(key))
        return QString();
    const QJsonValue v = a.value(key);
    const double d = v.toDouble(-1e18);
    if (!v.isDouble() || d != double(qint64(d)) || d < lo || d > hi)
        return QStringLiteral("%1 must be an integer from %2 to %3").arg(key).arg(lo).arg(hi);
    *out = int(d);
    return QString();
}

// def empty: required.
QString argEnum(const QJsonObject &a, const char *k, const QStringList &allowed, const QString &def,
                QString *out) {
    const QLatin1String key(k);
    *out = def;
    if (!a.contains(key))
        return def.isEmpty()
                   ? QStringLiteral("missing %1 (%2)").arg(key, allowed.join(QLatin1Char('|')))
                   : QString();
    const QString v = a.value(key).toString();
    for (const QString &x : allowed)
        if (x.compare(v, Qt::CaseInsensitive) == 0) {
            *out = x;
            return QString();
        }
    return QStringLiteral("%1 must be one of %2").arg(key, allowed.join(QLatin1Char('|')));
}

QString argPaths(const QJsonObject &a, QStringList *out) {
    const QJsonValue v = a.value(QLatin1String("paths"));
    if (!v.isArray() || v.toArray().isEmpty())
        return QStringLiteral("paths must be a non-empty array of file paths");
    const QJsonArray arr = v.toArray();
    if (arr.size() > kMaxPaths)
        return QStringLiteral("at most %1 paths per call").arg(kMaxPaths);
    for (const QJsonValue &p : arr) {
        if (!p.isString() || p.toString().isEmpty())
            return QStringLiteral("paths must be a non-empty array of file paths");
        if (!out->contains(p.toString()))
            out->append(p.toString());
    }
    return QString();
}

// A commit, branch, tag or ref expression ("HEAD~2", "origin/main").
QString argRef(const QJsonObject &a, const char *k, bool required, QString *out) {
    QString err = argStr(a, k, required, out, 256);
    if (!err.isEmpty() || out->isEmpty())
        return err;
    const QString s = *out;
    if (s.startsWith(QLatin1Char('-')))
        return QStringLiteral("%1 may not start with '-'").arg(QLatin1String(k));
    for (const QChar ch : s)
        if (ch.isSpace() || ch.unicode() < 0x20 || ch.category() == QChar::Other_Format)
            return QStringLiteral("%1 may not contain spaces or control characters")
                .arg(QLatin1String(k));
    return QString();
}

bool validRemoteName(const QString &n) {
    if (n.isEmpty() || n.size() > 100)
        return false;
    for (int i = 0; i < n.size(); ++i) {
        const QChar ch = n.at(i);
        const bool alnum = ch.unicode() < 0x80 && ch.isLetterOrNumber();
        if (!alnum && (i == 0 || (ch != QLatin1Char('.') && ch != QLatin1Char('_') &&
                                  ch != QLatin1Char('-'))))
            return false;
    }
    return true;
}

// Repository addresses git_clone / git_remote accept. Never a transport
// helper ("ext::sh -c ..."), never an option.
QString urlRefusal(const QString &url) {
    if (url.trimmed().isEmpty())
        return QStringLiteral("missing url");
    if (url.startsWith(QLatin1Char('-')))
        return QStringLiteral("a repository address may not start with '-'");
    for (const QChar ch : url)
        if (ch.unicode() < 0x20 || ch.isSpace() || ch.category() == QChar::Other_Format)
            return QStringLiteral("a repository address may not contain spaces or control "
                                  "characters");
    if (url.contains(QLatin1String("::")))
        return QStringLiteral("transport helpers (ext::, fd::, ...) are not allowed");
    if (QDir::isAbsolutePath(url))
        return QString();
    static const QRegularExpression scp(
        QStringLiteral("^[A-Za-z0-9._~-]+@[A-Za-z0-9.-]+:[^/\\\\].*$"));
    if (scp.match(url).hasMatch())
        return QString();
    const QString scheme = QUrl(url).scheme().toLower();
    if (scheme == QLatin1String("https") || scheme == QLatin1String("http") ||
        scheme == QLatin1String("ssh") || scheme == QLatin1String("git") ||
        scheme == QLatin1String("file"))
        return QString();
    return QStringLiteral("unsupported repository address: use https://, ssh://, git://, "
                          "user@host:path, file:// or an absolute local path");
}

// ── Working-tree state from GitStatus ──────────────────────────────────

struct Work {
    QString branch;
    bool detached = false;
    QString upstream;
    QString state;
    int stashCount = 0;
    QStringList staged, modified, untracked, conflicts;
    QStringList uncommitted() const {
        return uniq(staged + modified + conflicts);
    }
    QStringList changed() const {
        return uniq(modified + untracked + conflicts);
    }
};

Work workOf(const GitStatus &s) {
    Work w;
    w.branch = s.branch;
    w.detached = s.detached;
    w.upstream = s.upstream;
    w.state = s.state;
    w.stashCount = s.stashCount;
    for (const GitStatusEntry &e : s.entries) {
        if (e.ignored)
            continue;
        if (e.conflicted) {
            w.conflicts << e.path;
            continue;
        }
        if (e.untracked) {
            w.untracked << e.path;
            continue;
        }
        if (e.x != QLatin1Char('.'))
            w.staged << e.path;
        if (e.y != QLatin1Char('.'))
            w.modified << e.path;
    }
    return w;
}

// Entries of `list` that are `rel` or lie under the folder `rel`.
QStringList within(const QStringList &list, const QString &rel) {
    QStringList out;
    const QString prefix = rel + QLatin1Char('/');
    for (const QString &p : list)
        if (p == rel || p.startsWith(prefix))
            out << p;
    return out;
}

QJsonArray capped(const QStringList &l, bool *truncated = nullptr) {
    if (truncated && l.size() > kListCap)
        *truncated = true;
    return QJsonArray::fromStringList(l.mid(0, kListCap));
}

QString lastOutput(const GitOutcome &o) {
    if (o.entry.commands.isEmpty())
        return QString();
    return o.entry.commands.last().output.trimmed().right(kOutputCap);
}

// ── Engine plumbing ────────────────────────────────────────────────────

QString engineNext(const QString &verb, const GitOutcome &o) {
    const QString k = o.errorKind;
    if (o.data.value(QLatin1String("diverged")).toBool())
        return QStringLiteral("Call git_pull again with mode: merge to combine the two branches "
                              "(it may stop on conflicts), or leave the branch as it is.");
    if (o.data.value(QLatin1String("suggest")).toString() == QLatin1String("revert"))
        return QStringLiteral("These commits are already on the server. Use git_revert on the "
                              "commit to undo it with a new commit instead.");
    if (k == QLatin1String(GitErrorKind::Conflict)) {
        QString s = QStringLiteral(
            "Resolve the conflicts: list_conflicts shows them; git_conflict with keep_ours or "
            "keep_theirs picks a side per file (resolve_conflict works per region); then "
            "git_conflict mark_resolved and git_conflict continue.");
        if (!o.entryId.isEmpty() && o.entry.canUndo())
            s +=
                QStringLiteral(" To go back instead: git_undo with activity_id %1.").arg(o.entryId);
        else
            s += QStringLiteral(" To go back instead: git_conflict abort.");
        return s;
    }
    if (k == QLatin1String(GitErrorKind::NeedsConfirm)) {
        if (verb == QLatin1String("git_branch_manage"))
            return QStringLiteral("The branch has commits no other branch has. Only if the user "
                                  "agrees, call git_branch_manage again with confirm: true "
                                  "(git_undo can bring the branch back).");
        if (verb == QLatin1String("git_undo"))
            return QStringLiteral("Call git_undo again with option set to one of the ids in "
                                  "options (an option with requires_confirm also needs confirm: "
                                  "true). Explain the choice to the user first.");
        if (verb == QLatin1String("git_rewrite_history"))
            return QStringLiteral("Prefer git_revert for commits that are already on the server. "
                                  "Only if the user insists, call again with allow_pushed: true "
                                  "and confirm: true; the branch will then need a force push, "
                                  "which these tools never do.");
    }
    if (k == QLatin1String(GitErrorKind::InProgress) && !o.entry.leftState.isEmpty())
        return QStringLiteral("The %1 is paused. Finish it with git_conflict action continue "
                              "(after staging and committing what it asks for), or stop it with "
                              "git_conflict action abort.")
            .arg(o.entry.leftState);
    return QString();
}

QJsonObject outcomeFields(const GitOutcome &o) {
    QJsonObject r;
    r[QStringLiteral("message")] = o.message;
    const bool logged = !o.entryId.isEmpty();
    r[QStringLiteral("activity_id")] = logged ? QJsonValue(o.entryId) : QJsonValue();
    const bool canUndo = logged && o.entry.canUndo();
    r[QStringLiteral("can_undo")] = canUndo;
    if (canUndo) {
        r[QStringLiteral("undo")] = o.entry.undoData.value(QLatin1String("describe")).toString();
        if (!o.entry.undoOptions.isEmpty()) {
            QJsonArray opts;
            for (const GitUndoOption &u : o.entry.undoOptions)
                opts.append(u.toJson());
            r[QStringLiteral("undo_options")] = opts;
        }
    } else if (logged && !o.entry.undoUnavailable.isEmpty()) {
        r[QStringLiteral("undo_unavailable")] = o.entry.undoUnavailable;
    }
    if (!o.entry.leftState.isEmpty())
        r[QStringLiteral("left_state")] = o.entry.leftState;
    if (!o.data.isEmpty())
        r[QStringLiteral("data")] = o.data;
    return r;
}

// The engine's answer, as the wire reply. `extra` joins a success.
void finish(const R &r, const GitOutcome &o, const QJsonObject &extra, const Reply &done) {
    QJsonObject out = outcomeFields(o);
    if (o.ok) {
        for (auto it = extra.constBegin(); it != extra.constEnd(); ++it)
            out[it.key()] = it.value();
        if (!o.entry.leftState.isEmpty())
            out[QStringLiteral("next_step")] =
                QStringLiteral(
                    "The %1 stopped so you can split a commit: its changes are now unstaged. Stage "
                    "and commit them in parts with git_stage and git_commit, then call "
                    "git_conflict "
                    "with action continue (or abort).")
                    .arg(o.entry.leftState);
        done(out, QString());
    } else {
        out[QStringLiteral("error_kind")] =
            o.errorKind.isEmpty() ? QLatin1String(GitErrorKind::Failed) : o.errorKind;
        if (o.data.contains(QLatin1String("options")))
            out[QStringLiteral("options")] = o.data.value(QLatin1String("options"));
        const QString next = engineNext(r->verb, o);
        if (!next.isEmpty())
            out[QStringLiteral("next_step")] = next;
        done(out, o.message.isEmpty() ? QStringLiteral("%1 failed").arg(r->verb) : o.message);
    }
    if (r->b)
        McpGitVerbs::refresh(r->b);
}

// "" while the workspace still points at the repository the card named.
QString workspaceMoved(const R &r) {
    if (!r->e)
        return QStringLiteral("the repository was closed while the card was waiting; nothing "
                              "was changed");
    const QString ws = r->b ? McpGitVerbs::workspaceRoot(r->b) : QString();
    GitEngine *now = ws.isEmpty() ? nullptr : GitEngineRegistry::instance()->findOpen(ws);
    if (now != r->e.data())
        return QStringLiteral("the workspace changed while the card was waiting; nothing was "
                              "changed");
    return QString();
}

// Shows the card; `run` executes after Approve. pinRepo: refuse when the
// workspace moved to another repository meanwhile.
void ask(const R &r, const QString &desc, const QString &preview, const QString &warning,
         std::function<void(Reply)> run, bool pinRepo = true, bool fullPreview = true) {
    if (!r->alive())
        return;
    McpGitVerbs::CardText card;
    card.description = desc;
    card.preview = preview;
    card.warning = warning;
    card.fullPreview = fullPreview && !preview.isEmpty();
    McpGitVerbs::ask(r->b, r->c, r->id, r->verb, card, [r, run, pinRepo](Reply approvedDone) {
        // One answer per request: cancelAll may have answered already.
        const Reply done = [r, approvedDone](const QJsonObject &res, const QString &err) {
            if (r->answered)
                return;
            r->answered = true;
            approvedDone(res, err);
        };
        r->approved = true;
        running().append(r);
        if (pinRepo) {
            const QString moved = workspaceMoved(r);
            if (!moved.isEmpty()) {
                done(errDetail(QLatin1String(GitErrorKind::Refused),
                               QStringLiteral("Check the current repository with git_repo_info, "
                                              "then call again if the change is still wanted.")),
                     moved);
                return;
            }
        }
        if (!r->headSeen || !r->e) {
            run(done);
            return;
        }
        // The card was about this branch at this commit: if either moved
        // while it waited (a switch, a commit), the change would land
        // somewhere the card didn't describe.
        r->e->status([r, run, done](const GitStatus &s) {
            const QString branch = s.detached ? QString() : s.branch;
            if (s.ok && branch == r->headBranch && s.headOid == r->headOid) {
                run(done);
                return;
            }
            auto where = [](const QString &b, const QString &oid) {
                return (b.isEmpty() ? QStringLiteral("detached HEAD") : QLatin1Char('\'') + b +
                                                                         QLatin1Char('\'')) +
                       QStringLiteral(" at ") + (oid.isEmpty() ? QStringLiteral("no commit")
                                                               : oid.left(7));
            };
            done(errDetail(QLatin1String(GitErrorKind::Refused),
                           QStringLiteral("Check the repository with git_repo_info, then call "
                                          "again if the change is still wanted.")),
                 s.ok ? QStringLiteral("the branch changed while the card was waiting (it was "
                                       "%1, now %2); nothing was changed")
                            .arg(where(r->headBranch, r->headOid), where(branch, s.headOid))
                      : QStringLiteral("couldn't re-check the repository after approval; "
                                       "nothing was changed"));
        });
    });
}

// The engine for the workspace's repository, open.
void withEngine(const R &r, std::function<void()> go) {
    const QString ws = McpGitVerbs::workspaceRoot(r->b);
    if (ws.isEmpty() || !QFileInfo(ws).isDir()) {
        fail(r, QLatin1String(GitErrorKind::NotARepo),
             QStringLiteral("no workspace folder is open (set one with set_workspace_folder or "
                            "File > Open Folder as Workspace)"),
             QStringLiteral("Ask the user which project folder to use and call "
                            "set_workspace_folder, then retry."));
        return;
    }
    GitEngineRegistry::instance()->engineFor(ws, [r, go](GitEngine *e, const QString &err) {
        if (!r->alive())
            return;
        if (!e) {
            const bool missing = err == GitEngine::tr("Git isn't installed or isn't on the PATH.");
            if (missing)
                fail(r, QLatin1String(GitErrorKind::GitMissing),
                     QStringLiteral("git executable not found on PATH"));
            else
                fail(r, QLatin1String(GitErrorKind::NotARepo),
                     QStringLiteral("the workspace folder is not inside a git repository"),
                     QStringLiteral("Create a repository there with git_init (folder = the "
                                    "workspace folder), or open a folder inside one."));
            return;
        }
        r->e = e;
        r->root = e->root();
        go();
    });
}

void withStatus(const R &r, std::function<void(const Work &)> go) {
    if (!r->e)
        return;
    r->e->status([r, go](const GitStatus &s) {
        if (!r->alive())
            return;
        if (!s.ok) {
            fail(r, QLatin1String(GitErrorKind::Failed),
                 s.error.isEmpty() ? QStringLiteral("git status failed") : s.error);
            return;
        }
        if (!r->approved) {
            r->headSeen = true;
            r->headBranch = s.detached ? QString() : s.branch;
            r->headOid = s.headOid;
        }
        go(workOf(s));
    });
}

void withBranches(const R &r, std::function<void(const QVector<GitBranchInfo> &)> go) {
    r->e->branches([r, go](const QVector<GitBranchInfo> &b, const QString &err) {
        if (!r->alive())
            return;
        if (!err.isEmpty()) {
            fail(r, QLatin1String(GitErrorKind::Failed), err);
            return;
        }
        go(b);
    });
}

void withRemotes(const R &r, std::function<void(const QVector<GitRemoteInfo> &)> go) {
    r->e->remotes([r, go](const QVector<GitRemoteInfo> &l, const QString &err) {
        if (!r->alive())
            return;
        if (!err.isEmpty()) {
            fail(r, QLatin1String(GitErrorKind::Failed), err);
            return;
        }
        go(l);
    });
}

QStringList localNames(const QVector<GitBranchInfo> &bs) {
    QStringList out;
    for (const GitBranchInfo &b : bs)
        if (!b.isRemote)
            out << b.name;
    return out;
}

QStringList remoteBranchNames(const QVector<GitBranchInfo> &bs) {
    QStringList out;
    for (const GitBranchInfo &b : bs)
        if (b.isRemote && !b.name.endsWith(QLatin1String("/HEAD")))
            out << b.name;
    return out;
}

const GitBranchInfo *findLocal(const QVector<GitBranchInfo> &bs, const QString &name) {
    for (const GitBranchInfo &b : bs)
        if (!b.isRemote && b.name == name)
            return &b;
    return nullptr;
}

QStringList remoteNames(const QVector<GitRemoteInfo> &rs) {
    QStringList out;
    for (const GitRemoteInfo &x : rs)
        out << x.name;
    return out;
}

// The remote a push / tag push goes to when none is named.
QString defaultRemote(const QStringList &remotes, const QString &upstream) {
    const QString up = upstream.section(QLatin1Char('/'), 0, 0);
    if (!up.isEmpty() && remotes.contains(up))
        return up;
    if (remotes.contains(QStringLiteral("origin")))
        return QStringLiteral("origin");
    return remotes.size() == 1 ? remotes.first() : QString();
}

QString shownRepo(const R &r) {
    return shownPath(r->root);
}

// Repository-relative paths for the client's paths; folders expand to the
// matching entries of `pool`. Secret files inside a folder are skipped
// (named in *skipped); a secret named directly is refused by gitRelPath.
bool resolvePaths(const R &r, const QStringList &in, const QStringList &pool, QStringList *out,
                  QStringList *skipped, QString *err, QStringList *notInPool) {
    for (const QString &p : in) {
        const QString rel = McpGitVerbs::relPath(r->root, p, err);
        if (rel.isEmpty())
            return false;
        if (QFileInfo(r->root + QLatin1Char('/') + rel).isDir()) {
            const QStringList inside = within(pool, rel);
            if (inside.isEmpty()) {
                notInPool->append(rel);
                continue;
            }
            for (const QString &f : inside) {
                if (isSecret(f))
                    skipped->append(f);
                else if (!out->contains(f))
                    out->append(f);
            }
            continue;
        }
        if (!pool.contains(rel)) {
            notInPool->append(rel);
            continue;
        }
        if (!out->contains(rel))
            out->append(rel);
    }
    return true;
}

// ── git_stage / git_unstage / git_discard ──────────────────────────────

void verbPaths(const R &r) {
    const bool stage = r->verb == QLatin1String("git_stage");
    const bool discard = r->verb == QLatin1String("git_discard");
    QStringList keys{QStringLiteral("paths"), QStringLiteral("all")};
    if (discard)
        keys << QStringLiteral("include_untracked") << QStringLiteral("confirm")
             << QStringLiteral("dry_run");
    bool all = false, inclU = false, confirm = false, dry = false;
    QString err = checkKeys(r, keys);
    if (err.isEmpty())
        err = argBool(r->a, "all", false, &all);
    if (err.isEmpty())
        err = argBool(r->a, "include_untracked", false, &inclU);
    if (err.isEmpty())
        err = argBool(r->a, "confirm", false, &confirm);
    if (err.isEmpty())
        err = argBool(r->a, "dry_run", false, &dry);
    QStringList in;
    if (err.isEmpty() && all && r->a.contains(QLatin1String("paths")))
        err = QStringLiteral("give either paths or all: true, not both");
    if (err.isEmpty() && !all)
        err = argPaths(r->a, &in);
    if (!err.isEmpty())
        return invalid(r, err);

    withEngine(r, [r, stage, discard, all, inclU, confirm, dry, in]() {
        withStatus(r, [r, stage, discard, all, inclU, confirm, dry, in](const Work &w) {
            QStringList rels, skipped, missing, del;
            QString err;
            if (stage) {
                const QStringList pool = w.changed();
                if (all) {
                    for (const QString &f : pool)
                        (isSecret(f) ? skipped : rels) << f;
                } else if (!resolvePaths(r, in, pool, &rels, &skipped, &err, &missing)) {
                    return fail(r, QLatin1String(GitErrorKind::Refused), err);
                }
                if (!missing.isEmpty())
                    return fail(r, QLatin1String(GitErrorKind::Refused),
                                QStringLiteral("nothing to stage for %1 (no changes in the "
                                               "working tree)")
                                    .arg(missing.first()),
                                QStringLiteral("git_repo_info with section status lists the "
                                               "changed files."));
                if (rels.isEmpty())
                    return fail(r, QLatin1String(GitErrorKind::Refused),
                                skipped.isEmpty()
                                    ? QStringLiteral("nothing to stage (no changes in the "
                                                     "working tree)")
                                    : QStringLiteral("nothing to stage: the only changed files "
                                                     "are on the credential deny-list"));
                const QString desc =
                    McpBridge::tr("git add in %1: stage %n file(s)", nullptr, int(rels.size()))
                        .arg(shownRepo(r));
                const bool useAll = all && skipped.isEmpty();
                ask(r, desc, Card::bulletList(rels), QString(),
                    [r, rels, skipped, useAll](Reply done) {
                        auto fin = [r, rels, skipped, done](const GitOutcome &o) {
                            QJsonObject x{
                                {QStringLiteral("staged"), QJsonArray::fromStringList(rels)}};
                            if (!skipped.isEmpty())
                                x[QStringLiteral("skipped")] = QJsonArray::fromStringList(skipped);
                            finish(r, o, x, done);
                        };
                        if (useAll)
                            r->e->stageAll(GitSource::Mcp, fin);
                        else
                            r->e->stage(rels, GitSource::Mcp, fin);
                    });
                return;
            }
            if (!discard) { // unstage
                if (all) {
                    rels = w.staged;
                    if (rels.isEmpty())
                        return fail(r, QLatin1String(GitErrorKind::Refused),
                                    QStringLiteral("nothing is staged"));
                } else if (!resolvePaths(r, in, w.staged, &rels, &skipped, &err, &missing)) {
                    return fail(r, QLatin1String(GitErrorKind::Refused), err);
                }
                if (!missing.isEmpty())
                    return fail(r, QLatin1String(GitErrorKind::Refused),
                                QStringLiteral("%1 is not staged").arg(missing.first()),
                                QStringLiteral("git_repo_info with section status lists the "
                                               "staged files."));
                const QString desc =
                    McpBridge::tr("git reset in %1: unstage %n file(s) (the working copy is "
                                  "kept)",
                                  nullptr, int(rels.size()))
                        .arg(shownRepo(r));
                ask(r, desc, Card::bulletList(rels), QString(), [r, rels, all](Reply done) {
                    auto fin = [r, rels, done](const GitOutcome &o) {
                        finish(r, o,
                               {{QStringLiteral("unstaged"), QJsonArray::fromStringList(rels)}},
                               done);
                    };
                    if (all)
                        r->e->unstageAll(GitSource::Mcp, fin);
                    else
                        r->e->unstage(rels, GitSource::Mcp, fin);
                });
                return;
            }
            // discard
            if (all) {
                for (const QString &f : w.uncommitted())
                    (isSecret(f) ? skipped : rels) << f;
                if (inclU)
                    for (const QString &f : w.untracked)
                        (isSecret(f) ? skipped : del) << f;
            } else {
                for (const QString &p : in) {
                    const QString rel = McpGitVerbs::relPath(r->root, p, &err);
                    if (rel.isEmpty())
                        return fail(r, QLatin1String(GitErrorKind::Refused), err);
                    const bool dir = QFileInfo(r->root + QLatin1Char('/') + rel).isDir();
                    const QStringList changed =
                        dir ? within(w.uncommitted(), rel)
                            : (w.uncommitted().contains(rel) ? QStringList{rel} : QStringList());
                    const QStringList untracked =
                        dir ? within(w.untracked, rel)
                            : (w.untracked.contains(rel) ? QStringList{rel} : QStringList());
                    if (!untracked.isEmpty() && !inclU && (!dir || changed.isEmpty()))
                        return fail(r, QLatin1String(GitErrorKind::Refused),
                                    QStringLiteral("%1 is untracked: git_discard never deletes "
                                                   "untracked files unless include_untracked "
                                                   "is true")
                                        .arg(untracked.first()),
                                    QStringLiteral("To delete it, call git_discard with "
                                                   "include_untracked: true and confirm: true "
                                                   "(a safety copy is kept for git_undo)."));
                    if (changed.isEmpty() && (untracked.isEmpty() || !inclU))
                        return fail(
                            r, QLatin1String(GitErrorKind::Refused),
                            QStringLiteral("%1 has no uncommitted changes to discard").arg(rel),
                            QStringLiteral("git_repo_info with section status lists "
                                           "the changed files."));
                    for (const QString &f : changed)
                        if (!rels.contains(f))
                            (isSecret(f) ? skipped : rels) << f;
                    if (inclU)
                        for (const QString &f : untracked)
                            if (!del.contains(f))
                                (isSecret(f) ? skipped : del) << f;
                }
            }
            if (rels.isEmpty() && del.isEmpty())
                return fail(r, QLatin1String(GitErrorKind::Refused),
                            QStringLiteral("nothing to discard: there are no uncommitted changes"));
            const QJsonObject preview{
                {QStringLiteral("discard"), QJsonArray::fromStringList(rels)},
                {QStringLiteral("delete"), QJsonArray::fromStringList(del)},
                {QStringLiteral("skipped"), QJsonArray::fromStringList(skipped)}};
            if (dry)
                return reply(r, dryRun({{QStringLiteral("preview"), preview}}));
            if ((all || !del.isEmpty()) && !confirm)
                return fail(r, QLatin1String(GitErrorKind::NeedsConfirm),
                            all ? QStringLiteral("discarding every uncommitted change needs "
                                                 "confirm: true")
                                : QStringLiteral("deleting untracked files needs confirm: true"),
                            QStringLiteral("Nothing was changed. Show the user the preview, and "
                                           "only if they agree call git_discard again with the "
                                           "same arguments and confirm: true."),
                            {{QStringLiteral("preview"), preview}});
            QString desc = McpBridge::tr("discard the uncommitted changes (staged and unstaged) "
                                         "in %n file(s) in %1",
                                         nullptr, int(rels.size()))
                               .arg(shownRepo(r));
            if (!del.isEmpty())
                desc += QLatin1Char(' ') +
                        McpBridge::tr("and delete %n untracked file(s)", nullptr, int(del.size()));
            QString pv = Card::bulletList(rels);
            if (!del.isEmpty())
                pv += (pv.isEmpty() ? QString() : QStringLiteral("\n\n")) +
                      McpBridge::tr("Deleted:") + QLatin1Char('\n') + Card::bulletList(del);
            const QString warn = McpBridge::tr(
                "Data loss risk: the uncommitted changes in these files are thrown away (staged "
                "ones too). A safety copy is kept, so Undo in Tahni (or git_undo) can bring "
                "them back.");
            const bool useAll = all && skipped.isEmpty();
            ask(r, desc, pv, warn, [r, rels, del, skipped, useAll, inclU](Reply done) {
                auto fin = [r, rels, del, skipped, done](const GitOutcome &o) {
                    QJsonObject x{{QStringLiteral("discarded"), QJsonArray::fromStringList(rels)}};
                    if (!del.isEmpty())
                        x[QStringLiteral("deleted")] = QJsonArray::fromStringList(del);
                    if (!skipped.isEmpty())
                        x[QStringLiteral("skipped")] = QJsonArray::fromStringList(skipped);
                    finish(r, o, x, done);
                };
                if (useAll)
                    r->e->discardAll(inclU, GitSource::Mcp, fin);
                else
                    r->e->discard(rels + del, GitSource::Mcp, fin);
            });
        });
    });
}

// ── git_commit ─────────────────────────────────────────────────────────

void verbCommit(const R &r) {
    QString msg;
    bool amend = false;
    QString err = checkKeys(r, {QStringLiteral("message"), QStringLiteral("amend")});
    if (err.isEmpty())
        err = argStr(r->a, "message", true, &msg, 1 << 20);
    if (err.isEmpty() && msg.size() > kCommitMessageMax)
        err = QStringLiteral("message too long (max %1 characters)").arg(kCommitMessageMax);
    if (err.isEmpty())
        err = argBool(r->a, "amend", false, &amend);
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, msg, amend]() {
        withStatus(r, [r, msg, amend](const Work &w) {
            if (w.staged.isEmpty() && !amend)
                return fail(r, QLatin1String(GitErrorKind::Refused),
                            QStringLiteral("nothing is staged: stage files with git_stage first "
                                           "(git_commit never commits unstaged changes)"),
                            QStringLiteral("Stage the files to commit with git_stage, then call "
                                           "git_commit again."));
            if (!w.conflicts.isEmpty())
                return fail(
                    r, QLatin1String(GitErrorKind::Conflict),
                    QStringLiteral("%1 file(s) still have conflicts").arg(w.conflicts.size()));
            r->e->identity([r, msg, amend, w](const GitIdentity &id, const QString &) {
                if (!r->alive())
                    return;
                if (id.name.trimmed().isEmpty() || id.email.trimmed().isEmpty())
                    return fail(r, QLatin1String(GitErrorKind::Refused),
                                QStringLiteral("git does not know who is committing yet "
                                               "(user.name and user.email are not set)"),
                                QStringLiteral("Ask the user for the name and email to record on "
                                               "commits, call git_set_identity, then commit "
                                               "again."));
                const QStringList staged = w.staged;
                QStringList secret;
                for (const QString &s : staged)
                    if (isSecret(s))
                        secret << s;
                const QString warn =
                    secret.isEmpty() ? QString()
                                     : McpBridge::tr("Staged files on the credential deny-list: %1")
                                           .arg(Card::sanitize(secret.join(QStringLiteral(", "))));
                const QString branch = w.detached ? QStringLiteral("HEAD") : w.branch;
                const QString desc =
                    amend ? McpBridge::tr("git commit --amend on branch '%1' in %2: replace the "
                                          "last commit (%n staged file(s) added); hooks run",
                                          nullptr, int(staged.size()))
                                .arg(shownName(branch), shownRepo(r))
                          : McpBridge::tr("git commit on branch '%1' in %2: %n staged file(s); "
                                          "hooks run",
                                          nullptr, int(staged.size()))
                                .arg(shownName(branch), shownRepo(r));
                const QString preview =
                    McpBridge::tr("Message:\n%1\n\nStaged files:\n%2")
                        .arg(Card::fullTextPreview(msg), Card::bulletList(staged));
                ask(r, desc, preview, warn, [r, msg, amend, staged](Reply done) {
                    // The files on the card are the files committed, or nothing is.
                    r->e->status([r, msg, amend, staged, done](const GitStatus &s) {
                        QStringList now = workOf(s).staged, want = staged;
                        now.sort();
                        want.sort();
                        if (now != want) {
                            done(errDetail(QLatin1String(GitErrorKind::Refused),
                                           QStringLiteral("Check git_repo_info section status, "
                                                          "then call git_commit again.")),
                                 QStringLiteral("the staged files changed after the approval "
                                                "card was shown; nothing was committed"));
                            return;
                        }
                        r->e->commit(msg, amend, GitSource::Mcp,
                                     [r, staged, amend, done](const GitOutcome &o) {
                                         const QString oid =
                                             o.data.value(QLatin1String("oid")).toString();
                                         finish(r, o,
                                                {{QStringLiteral("commit"), oid.left(7)},
                                                 {QStringLiteral("oid"), oid},
                                                 {QStringLiteral("branch"),
                                                  o.data.value(QLatin1String("branch"))},
                                                 {QStringLiteral("files"),
                                                  QJsonArray::fromStringList(staged)},
                                                 {QStringLiteral("amend"), amend}},
                                                done);
                                     });
                    });
                });
            });
        });
    });
}

// ── git_branch_create / git_checkout ───────────────────────────────────

void verbBranchCreate(const R &r) {
    QString name, start;
    bool sw = false;
    QString err = checkKeys(
        r, {QStringLiteral("name"), QStringLiteral("switch"), QStringLiteral("start_point")});
    if (err.isEmpty())
        err = argStr(r->a, "name", true, &name, 255);
    if (err.isEmpty() && !GitBranchName::isValid(name))
        err = QStringLiteral("invalid branch name: %1").arg(Card::sanitize(name));
    if (err.isEmpty())
        err = argBool(r->a, "switch", false, &sw);
    if (err.isEmpty())
        err = argRef(r->a, "start_point", false, &start);
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, name, sw, start]() {
        withStatus(r, [r, name, sw, start](const Work &w) {
            withBranches(r, [r, name, sw, start, w](const QVector<GitBranchInfo> &bs) {
                if (localNames(bs).contains(name))
                    return fail(r, QLatin1String(GitErrorKind::Refused),
                                QStringLiteral("branch '%1' already exists").arg(name),
                                QStringLiteral("Switch to it with git_checkout, or pick another "
                                               "name."));
                const QString cur = w.detached ? QStringLiteral("HEAD") : w.branch;
                QString desc;
                if (start.isEmpty())
                    desc = (sw ? McpBridge::tr("create branch '%1' at the current commit of '%2' "
                                               "in %3 and switch to it")
                               : McpBridge::tr("create branch '%1' at the current commit of '%2' "
                                               "in %3"))
                               .arg(name, shownName(cur), shownRepo(r));
                else
                    desc = (sw ? McpBridge::tr("create branch '%1' at '%2' in %3 and switch to it")
                               : McpBridge::tr("create branch '%1' at '%2' in %3"))
                               .arg(name, shownName(start), shownRepo(r));
                desc += Card::branchNameCodePoints(name);
                ask(r, desc, QString(), QString(), [r, name, sw, start](Reply done) {
                    r->e->createBranch(name, start, sw, GitSource::Mcp,
                                       [r, name, sw, done](const GitOutcome &o) {
                                           finish(r, o,
                                                  {{QStringLiteral("branch"), name},
                                                   {QStringLiteral("switched"), sw}},
                                                  done);
                                       });
                });
            });
        });
    });
}

void verbCheckout(const R &r) {
    QString name;
    bool discard = false, confirm = false;
    QString err = checkKeys(r, {QStringLiteral("name"), QStringLiteral("discard_local_changes"),
                                QStringLiteral("confirm")});
    if (err.isEmpty())
        err = argStr(r->a, "name", true, &name, 255);
    if (err.isEmpty() && !GitBranchName::isValid(name))
        err = QStringLiteral("invalid branch name: %1").arg(Card::sanitize(name));
    if (err.isEmpty())
        err = argBool(r->a, "discard_local_changes", false, &discard);
    if (err.isEmpty())
        err = argBool(r->a, "confirm", false, &confirm);
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, name, discard, confirm]() {
        withStatus(r, [r, name, discard, confirm](const Work &w) {
            withBranches(r, [r, name, discard, confirm, w](const QVector<GitBranchInfo> &bs) {
                if (!localNames(bs).contains(name)) {
                    QString remote;
                    for (const QString &rb : remoteBranchNames(bs))
                        if (rb.section(QLatin1Char('/'), 1) == name)
                            remote = rb;
                    return fail(
                        r, QLatin1String(GitErrorKind::NotFound),
                        QStringLiteral("no local branch named '%1'").arg(name),
                        remote.isEmpty()
                            ? QStringLiteral("git_repo_info with section branches lists the "
                                             "local branches; git_branch_create makes a new one.")
                            : QStringLiteral("The server has %1: call git_remote_branch with "
                                             "action track and branch '%1' to get a local copy.")
                                  .arg(remote));
                }
                if (!w.detached && name == w.branch)
                    return fail(r, QLatin1String(GitErrorKind::Refused),
                                QStringLiteral("already on branch '%1'").arg(name));
                const QStringList changed = w.uncommitted();
                if (discard && !confirm)
                    return fail(r, QLatin1String(GitErrorKind::NeedsConfirm),
                                QStringLiteral("discard_local_changes throws away uncommitted "
                                               "changes; it needs confirm: true"),
                                QStringLiteral("Nothing was changed. Prefer committing or "
                                               "stashing (git_stash) first. Only if the user "
                                               "agrees, call again with confirm: true."),
                                {{QStringLiteral("preview"),
                                  QJsonObject{{QStringLiteral("discard"), capped(changed)}}}});
                const QString cur = w.detached ? QStringLiteral("HEAD") : w.branch;
                QString desc, warn, pv;
                if (!discard) {
                    desc = McpBridge::tr("switch branch in %1: '%2' -> '%3' (git refuses if it "
                                         "would overwrite local changes; open files reload from "
                                         "disk)")
                               .arg(shownRepo(r), shownName(cur), name) +
                           Card::branchNameCodePoints(name);
                } else {
                    desc = McpBridge::tr("switch branch in %1: '%2' -> '%3', throwing away the "
                                         "uncommitted changes in %n file(s) (open files reload "
                                         "from disk)",
                                         nullptr, int(changed.size()))
                               .arg(shownRepo(r), shownName(cur), name) +
                           Card::branchNameCodePoints(name);
                    warn = McpBridge::tr("Data loss risk: uncommitted changes are thrown away. A "
                                         "safety copy is kept, so Undo in Tahni (or git_undo) "
                                         "can bring them back.");
                    pv = Card::bulletList(changed);
                }
                ask(r, desc, pv, warn, [r, name, discard](Reply done) {
                    r->e->checkout(name, discard, GitSource::Mcp,
                                   [r, name, done](const GitOutcome &o) {
                                       finish(r, o, {{QStringLiteral("branch"), name}}, done);
                                   });
                });
            });
        });
    });
}

// ── git_stash ──────────────────────────────────────────────────────────

void verbStash(const R &r) {
    QString action, msg;
    int index = 0;
    bool inclU = true;
    QString err = checkKeys(r, {QStringLiteral("action"), QStringLiteral("message"),
                                QStringLiteral("index"), QStringLiteral("include_untracked")});
    if (err.isEmpty())
        err = argEnum(r->a, "action",
                      {QStringLiteral("push"), QStringLiteral("pop"), QStringLiteral("apply"),
                       QStringLiteral("drop")},
                      QString(), &action);
    const bool push = action == QLatin1String("push");
    if (err.isEmpty() && r->a.contains(QLatin1String("message")) &&
        (!push || !r->a.value(QLatin1String("message")).isString()))
        err = QStringLiteral("message is only for action push");
    if (err.isEmpty())
        err = argStr(r->a, "message", false, &msg, kCommitMessageMax);
    if (err.isEmpty() && push && r->a.contains(QLatin1String("index")))
        err = QStringLiteral("index is only for pop, apply and drop");
    if (err.isEmpty())
        err = argInt(r->a, "index", 0, 1000, 0, &index);
    if (err.isEmpty() && !push && r->a.contains(QLatin1String("include_untracked")))
        err = QStringLiteral("include_untracked is only for action push");
    if (err.isEmpty())
        err = argBool(r->a, "include_untracked", true, &inclU);
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, action, msg, index, inclU, push]() {
        withStatus(r, [r, action, msg, index, inclU, push](const Work &w) {
            if (push) {
                const QStringList files =
                    uniq(w.staged + w.modified + (inclU ? w.untracked : QStringList()));
                if (files.isEmpty())
                    return fail(r, QLatin1String(GitErrorKind::Refused),
                                QStringLiteral("nothing to stash: the working tree is clean"));
                const int n = int(files.size());
                QString desc;
                if (inclU)
                    desc = msg.isEmpty()
                               ? McpBridge::tr("git stash push -u in %1: set aside the changes "
                                               "in %n file(s), untracked ones included",
                                               nullptr, n)
                                     .arg(shownRepo(r))
                               //: %2 is the stash message the client supplied.
                               : McpBridge::tr("git stash push -u in %1: set aside the changes "
                                               "in %n file(s), untracked ones included ('%2')",
                                               nullptr, n)
                                     .arg(shownRepo(r), shownName(msg));
                else
                    desc = McpBridge::tr("git stash push in %1: set aside the changes in %n "
                                         "tracked file(s) (untracked files stay)",
                                         nullptr, n)
                               .arg(shownRepo(r));
                QString note;
                const QString pv =
                    msg.isEmpty() ? QString()
                                  : McpBridge::tr("Message:\n") + Card::fullTextPreview(msg, &note);
                ask(r, desc, pv, note, [r, msg, inclU](Reply done) {
                    r->e->stashPush(msg, inclU, GitSource::Mcp, [r, done](const GitOutcome &o) {
                        finish(r, o,
                               {{QStringLiteral("action"), QStringLiteral("push")},
                                {QStringLiteral("output"), lastOutput(o)}},
                               done);
                    });
                });
                return;
            }
            if (w.stashCount == 0)
                return fail(r, QLatin1String(GitErrorKind::Refused),
                            QStringLiteral("there is no stash to %1").arg(action));
            r->e->stashes([r, action, index](const QVector<GitStashInfo> &list, const QString &) {
                if (!r->alive())
                    return;
                if (index >= list.size())
                    return fail(r, QLatin1String(GitErrorKind::NotFound),
                                QStringLiteral("there is no stash@{%1} (there are %2)")
                                    .arg(index)
                                    .arg(list.size()),
                                QStringLiteral("git_repo_info with section stashes lists them."));
                const QString what = shownName(list.at(index).message);
                QString desc, warn;
                if (action == QLatin1String("drop")) {
                    desc = McpBridge::tr("git stash drop in %1: delete stash@{%2} ('%3')")
                               .arg(shownRepo(r))
                               .arg(index)
                               .arg(what);
                    warn = McpBridge::tr("A copy is kept, so Undo in Tahni (or git_undo) "
                                         "can bring the stash back.");
                } else if (index == 0) {
                    //: %1 is the git stash action, pop or apply (kept in English).
                    desc = (action == QLatin1String("pop")
                                ? McpBridge::tr("git stash %1 in %2: re-apply the latest stash "
                                                "(stash@{0}) and drop it if it applies cleanly")
                                : McpBridge::tr("git stash %1 in %2: re-apply the latest stash "
                                                "(stash@{0}) and keep it"))
                               .arg(action, shownRepo(r));
                } else {
                    //: %1 is the git stash action, pop or apply (kept in English).
                    desc = (action == QLatin1String("pop")
                                ? McpBridge::tr("git stash %1 in %2: re-apply stash@{%3} ('%4') "
                                                "and drop it if it applies cleanly")
                                : McpBridge::tr("git stash %1 in %2: re-apply stash@{%3} ('%4') "
                                                "and keep it"))
                               .arg(action, shownRepo(r))
                               .arg(index)
                               .arg(what);
                }
                ask(r, desc, QString(), warn, [r, action, index](Reply done) {
                    auto fin = [r, action, index, done](const GitOutcome &o) {
                        finish(r, o,
                               {{QStringLiteral("action"), action},
                                {QStringLiteral("index"), index},
                                {QStringLiteral("output"), lastOutput(o)}},
                               done);
                    };
                    if (action == QLatin1String("pop"))
                        r->e->stashPop(index, GitSource::Mcp, fin);
                    else if (action == QLatin1String("apply"))
                        r->e->stashApply(index, GitSource::Mcp, fin);
                    else
                        r->e->stashDrop(index, GitSource::Mcp, fin);
                });
            });
        });
    });
}

// ── git_fetch / git_pull / git_push ────────────────────────────────────

void verbFetch(const R &r) {
    if (!r->a.isEmpty())
        return invalid(r, QStringLiteral("git_fetch takes no arguments: it fetches every remote"));
    withEngine(r, [r]() {
        withStatus(r, [r](const Work &w) {
            withRemotes(r, [r, w](const QVector<GitRemoteInfo> &rs) {
                if (rs.isEmpty())
                    return fail(r, QLatin1String(GitErrorKind::Refused),
                                QStringLiteral("this repository has no remote"),
                                QStringLiteral("Add one with git_remote action add (name and "
                                               "url), then fetch."));
                const QString desc = McpBridge::tr("git fetch --all --prune in %1: download what "
                                                   "is new from %n remote(s) (network; your files "
                                                   "and branches do not change)",
                                                   nullptr, int(rs.size()))
                                         .arg(shownRepo(r));
                const QString branch = w.branch;
                ask(r, desc, QString(), QString(), [r, branch](Reply done) {
                    r->e->fetchAll(GitSource::Mcp, [r, branch, done](const GitOutcome &o) {
                        finish(r, o,
                               {{QStringLiteral("ok"), true},
                                {QStringLiteral("branch"), branch},
                                {QStringLiteral("output"), lastOutput(o)}},
                               done);
                    });
                });
            });
        });
    });
}

void verbPull(const R &r) {
    QString mode, remote, branch;
    QString err =
        checkKeys(r, {QStringLiteral("mode"), QStringLiteral("remote"), QStringLiteral("branch")});
    if (err.isEmpty())
        err = argEnum(r->a, "mode", {QStringLiteral("ff_only"), QStringLiteral("merge")},
                      QStringLiteral("ff_only"), &mode);
    if (err.isEmpty())
        err = argRef(r->a, "remote", false, &remote);
    if (err.isEmpty())
        err = argRef(r->a, "branch", false, &branch);
    if (err.isEmpty() && !branch.isEmpty() && remote.isEmpty())
        err = QStringLiteral("branch needs remote (the server the branch is on)");
    // One branch name, never a refspec: "+main:other" would force-move the
    // local branch "other".
    if (err.isEmpty() && !branch.isEmpty() &&
        (branch.startsWith(QLatin1Char('+')) || branch.contains(QLatin1Char(':')) ||
         branch.contains(QLatin1Char('*')) || branch.contains(QLatin1Char('^')) ||
         branch.contains(QLatin1Char('~')) || branch.contains(QLatin1Char('?')) ||
         branch.contains(QLatin1Char('[')) || branch.contains(QLatin1Char('\\')) ||
         branch.contains(QLatin1String("..")) || branch.contains(QLatin1String("@{"))))
        err = QStringLiteral("branch must be a plain branch name on the server, not a refspec");
    if (err.isEmpty() && !remote.isEmpty() && !validRemoteName(remote))
        err = QStringLiteral("invalid remote name: %1").arg(Card::sanitize(remote));
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, mode, remote, branch]() {
        withStatus(r, [r, mode, remote, branch](const Work &w) {
            if (w.detached || w.branch.isEmpty())
                return fail(r, QLatin1String(GitErrorKind::Refused),
                            QStringLiteral("not on a branch (detached HEAD)"),
                            QStringLiteral("Switch to a branch with git_checkout first."));
            withRemotes(r, [r, mode, remote, branch, w](const QVector<GitRemoteInfo> &rs) {
                if (!remote.isEmpty() && !remoteNames(rs).contains(remote))
                    return fail(r, QLatin1String(GitErrorKind::NotFound),
                                QStringLiteral("no remote named '%1'").arg(remote),
                                QStringLiteral("git_repo_info with section remotes lists them."));
                if (remote.isEmpty() && w.upstream.isEmpty())
                    return fail(
                        r, QLatin1String(GitErrorKind::Refused),
                        QStringLiteral("branch '%1' has no upstream configured").arg(w.branch),
                        QStringLiteral("Name the server branch with remote and branch, "
                                       "or link it first with git_branch_manage action "
                                       "set_upstream (or publish it with "
                                       "git_remote_branch action publish)."));
                const QString from =
                    remote.isEmpty()
                        ? w.upstream
                        : (branch.isEmpty() ? remote : remote + QLatin1Char('/') + branch);
                const QString desc =
                    mode == QLatin1String("ff_only")
                        ? McpBridge::tr("git pull --ff-only: fast-forward '%1' to '%2' in %3 "
                                        "(network; refused if the branches diverged)")
                              .arg(shownName(w.branch), shownName(from), shownRepo(r))
                        : McpBridge::tr("git pull: merge '%2' into '%1' in %3 (network; may "
                                        "create a merge commit or stop on conflicts)")
                              .arg(shownName(w.branch), shownName(from), shownRepo(r));
                const QString local = w.branch;
                ask(r, desc, QString(), QString(), [r, mode, remote, branch, local](Reply done) {
                    auto fin = [r, mode, local, done](const GitOutcome &o) {
                        finish(r, o,
                               {{QStringLiteral("ok"), true},
                                {QStringLiteral("branch"), local},
                                {QStringLiteral("mode"), mode},
                                {QStringLiteral("output"), lastOutput(o)}},
                               done);
                    };
                    if (mode == QLatin1String("ff_only"))
                        r->e->pullFastForwardOnly(remote, branch, GitSource::Mcp, fin);
                    else
                        r->e->pull(remote, branch, GitSource::Mcp, fin);
                });
            });
        });
    });
}

void verbPush(const R &r) {
    QString remote, branch;
    bool setUp = false;
    QString err = checkKeys(
        r, {QStringLiteral("remote"), QStringLiteral("branch"), QStringLiteral("set_upstream")});
    if (err.isEmpty())
        err = argRef(r->a, "remote", false, &remote);
    if (err.isEmpty())
        err = argRef(r->a, "branch", false, &branch);
    if (err.isEmpty())
        err = argBool(r->a, "set_upstream", false, &setUp);
    if (err.isEmpty() && !remote.isEmpty() && !validRemoteName(remote))
        err = QStringLiteral("invalid remote name: %1").arg(Card::sanitize(remote));
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, remote, branch, setUp]() {
        withStatus(r, [r, remote, branch, setUp](const Work &w) {
            if (branch.isEmpty() && (w.detached || w.branch.isEmpty()))
                return fail(r, QLatin1String(GitErrorKind::Refused),
                            QStringLiteral("not on a branch (detached HEAD)"),
                            QStringLiteral("Switch to a branch with git_checkout, or name the "
                                           "branch to push."));
            withBranches(r, [r, remote, branch, setUp, w](const QVector<GitBranchInfo> &bs) {
                const QString local = branch.isEmpty() ? w.branch : branch;
                const GitBranchInfo *info = findLocal(bs, local);
                if (!info)
                    return fail(r, QLatin1String(GitErrorKind::NotFound),
                                QStringLiteral("no local branch named '%1'").arg(local));
                const QString upstream = info->upstream;
                withRemotes(r, [r, remote, setUp, local,
                                upstream](const QVector<GitRemoteInfo> &rs) {
                    const QStringList names = remoteNames(rs);
                    if (names.isEmpty())
                        return fail(r, QLatin1String(GitErrorKind::Refused),
                                    QStringLiteral("this repository has no remote"),
                                    QStringLiteral("Add one with git_remote action add (name and "
                                                   "url), then push."));
                    if (!remote.isEmpty() && !names.contains(remote))
                        return fail(r, QLatin1String(GitErrorKind::NotFound),
                                    QStringLiteral("no remote named '%1'").arg(remote),
                                    QStringLiteral("git_repo_info with section remotes lists "
                                                   "them."));
                    const QString target =
                        remote.isEmpty() ? defaultRemote(names, upstream) : remote;
                    if (remote.isEmpty() && upstream.isEmpty() && !setUp)
                        return fail(
                            r, QLatin1String(GitErrorKind::Refused),
                            QStringLiteral("branch '%1' has no upstream configured").arg(local),
                            target.isEmpty()
                                ? QStringLiteral("Name the remote, and pass set_upstream: true "
                                                 "to link the branch to it.")
                                : QStringLiteral("Call git_push again with set_upstream: true to "
                                                 "publish it to '%1' and link it.")
                                      .arg(target));
                    if (target.isEmpty())
                        return fail(r, QLatin1String(GitErrorKind::Refused),
                                    QStringLiteral("there are several remotes; name the one to "
                                                   "push to"),
                                    QStringLiteral("Call git_push again with remote set."));
                    // As the engine decides: the upstream's branch when the push
                    // goes to the upstream's remote, else the same name.
                    const QString dest =
                        (!upstream.isEmpty() && upstream.startsWith(target + QLatin1Char('/')))
                            ? upstream
                            : target + QLatin1Char('/') + local;
                    const QString desc =
                        setUp ? McpBridge::tr("git push -u: send '%1' to '%2' in %3 and link "
                                              "them (network; never forced)")
                                    .arg(shownName(local), shownName(dest), shownRepo(r))
                              : McpBridge::tr("git push: send '%1' to '%2' in %3 (network; never "
                                              "forced)")
                                    .arg(shownName(local), shownName(dest), shownRepo(r));
                    ask(r, desc, QString(), QString(),
                        [r, remote, local, setUp, target](Reply done) {
                            r->e->push(remote, local, setUp, GitSource::Mcp,
                                       [r, local, target, done](const GitOutcome &o) {
                                           finish(r, o,
                                                  {{QStringLiteral("ok"), true},
                                                   {QStringLiteral("branch"), local},
                                                   {QStringLiteral("remote"), target},
                                                   {QStringLiteral("output"), lastOutput(o)}},
                                                  done);
                                       });
                        });
                });
            });
        });
    });
}

// ── git_activity / git_undo ────────────────────────────────────────────

QJsonObject entrySummary(const GitEngine *e, const GitActivityEntry &x) {
    QJsonObject o{{QStringLiteral("activity_id"), x.id},
                  {QStringLiteral("time"), x.time.toUTC().toString(Qt::ISODate)},
                  {QStringLiteral("action"), x.action},
                  {QStringLiteral("title"), x.title},
                  {QStringLiteral("source"), gitSourceName(x.source)},
                  {QStringLiteral("ok"), x.ok},
                  {QStringLiteral("can_undo"), x.canUndo()},
                  {QStringLiteral("undone"), x.undone}};
    if (!x.errorKind.isEmpty())
        o[QStringLiteral("error_kind")] = x.errorKind;
    if (x.canUndo())
        o[QStringLiteral("undo")] = e->describeUndo(x.id);
    else if (!x.undone && !x.undoUnavailable.isEmpty())
        o[QStringLiteral("undo_unavailable")] = x.undoUnavailable;
    if (!x.undoneBy.isEmpty())
        o[QStringLiteral("undone_by")] = x.undoneBy;
    if (!x.undoes.isEmpty())
        o[QStringLiteral("undoes")] = x.undoes;
    if (!x.leftState.isEmpty())
        o[QStringLiteral("left_state")] = x.leftState;
    if (x.canUndo() && !x.undoOptions.isEmpty()) {
        QJsonArray opts;
        for (const GitUndoOption &u : x.undoOptions)
            opts.append(u.toJson());
        o[QStringLiteral("options")] = opts;
    }
    return o;
}

QJsonObject entryDetail(const GitEngine *e, const GitActivityEntry &x) {
    QJsonObject o = entrySummary(e, x);
    const QJsonObject full = x.toJson();
    for (const char *k :
         {"explanation", "error", "head_before", "head_after", "ref_changes", "data"})
        if (full.contains(QLatin1String(k)))
            o[QLatin1String(k)] = full.value(QLatin1String(k));
    QJsonArray cmds;
    for (const GitCommandRecord &c : x.commands)
        cmds.append(QJsonObject{{QStringLiteral("args"), QJsonArray::fromStringList(c.args)},
                                {QStringLiteral("exit"), c.exitCode},
                                {QStringLiteral("ms"), double(c.ms)},
                                {QStringLiteral("output"), c.output.right(2000)}});
    o[QStringLiteral("commands")] = cmds;
    return o;
}

void verbActivity(const R &r) {
    QString id, cursor, source;
    int limit = 20;
    QString err = checkKeys(r, {QStringLiteral("activity_id"), QStringLiteral("limit"),
                                QStringLiteral("cursor"), QStringLiteral("source")});
    if (err.isEmpty())
        err = argStr(r->a, "activity_id", false, &id, 100);
    if (err.isEmpty())
        err = argInt(r->a, "limit", 1, 100, 20, &limit);
    if (err.isEmpty())
        err = argStr(r->a, "cursor", false, &cursor, 100);
    if (err.isEmpty())
        err = argEnum(r->a, "source",
                      {QStringLiteral("all"), QStringLiteral("mcp"), QStringLiteral("button"),
                       QStringLiteral("terminal")},
                      QStringLiteral("all"), &source);
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, id, cursor, source, limit]() {
        const GitActivityLog &log = r->e->activity();
        if (!id.isEmpty()) {
            const GitActivityEntry *x = log.find(id);
            if (!x)
                return fail(r, QLatin1String(GitErrorKind::NotFound),
                            QStringLiteral("no activity entry %1 in this repository").arg(id),
                            QStringLiteral("Call git_activity without activity_id to list the "
                                           "entries (newest first)."));
            return reply(r, {{QStringLiteral("repo_root"), r->root},
                             {QStringLiteral("entry"), entryDetail(r->e, *x)}});
        }
        QVector<const GitActivityEntry *> pick;
        const QVector<GitActivityEntry> &all = log.entries();
        for (int i = all.size() - 1; i >= 0; --i)
            if (source == QLatin1String("all") || gitSourceName(all.at(i).source) == source)
                pick << &all.at(i);
        int start = 0;
        if (!cursor.isEmpty()) {
            start = -1;
            for (int i = 0; i < pick.size(); ++i)
                if (pick.at(i)->id == cursor)
                    start = i + 1;
            if (start < 0)
                return invalid(r, QStringLiteral("cursor is not valid any more (that entry "
                                                 "left the log); start again without cursor"));
        }
        QJsonArray out;
        for (int i = start; i < pick.size() && out.size() < limit; ++i)
            out.append(entrySummary(r->e, *pick.at(i)));
        const int end = start + int(out.size());
        reply(r, {{QStringLiteral("repo_root"), r->root},
                  {QStringLiteral("entries"), out},
                  {QStringLiteral("next_cursor"),
                   end < pick.size() ? QJsonValue(pick.at(end - 1)->id) : QJsonValue()},
                  {QStringLiteral("total"), int(pick.size())}});
    });
}

void verbUndo(const R &r) {
    QString id, option;
    bool confirm = false, dry = false;
    QString err = checkKeys(r, {QStringLiteral("activity_id"), QStringLiteral("option"),
                                QStringLiteral("confirm"), QStringLiteral("dry_run")});
    if (err.isEmpty())
        err = argStr(r->a, "activity_id", true, &id, 100);
    if (err.isEmpty())
        err = argStr(r->a, "option", false, &option, 100);
    if (err.isEmpty())
        err = argBool(r->a, "confirm", false, &confirm);
    if (err.isEmpty())
        err = argBool(r->a, "dry_run", false, &dry);
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, id, option, confirm, dry]() {
        const GitActivityEntry *x = r->e->activity().find(id);
        if (!x)
            return fail(r, QLatin1String(GitErrorKind::NotFound),
                        QStringLiteral("no activity entry %1 in this repository").arg(id),
                        QStringLiteral("Call git_activity to list the entries (newest first)."));
        if (x->undone)
            return fail(r, QLatin1String(GitErrorKind::Refused),
                        QStringLiteral("entry %1 was already undone (by %2)").arg(id, x->undoneBy));
        if (x->undoKind.isEmpty())
            return fail(r, QLatin1String(GitErrorKind::Refused),
                        x->undoUnavailable.isEmpty()
                            ? QStringLiteral("this action cannot be undone")
                            : x->undoUnavailable,
                        QStringLiteral("For a commit that is already on the server use "
                                       "git_revert; otherwise ask the user how to proceed."));
        QJsonArray opts;
        QStringList ids;
        const GitUndoOption *chosen = nullptr;
        QString use = option;
        if (use.isEmpty() && x->undoOptions.size() == 1)
            use = x->undoOptions.first().id;
        for (const GitUndoOption &u : x->undoOptions) {
            opts.append(u.toJson());
            ids << u.id;
            if (u.id == use)
                chosen = &u;
        }
        if (!x->undoOptions.isEmpty() && !option.isEmpty() && !chosen)
            return invalid(
                r, QStringLiteral("option must be one of: %1").arg(ids.join(QStringLiteral(", "))));
        if (!x->undoOptions.isEmpty() && !chosen)
            return fail(
                r, QLatin1String(GitErrorKind::NeedsConfirm),
                QStringLiteral("choose how to undo this: %1").arg(ids.join(QStringLiteral(", "))),
                QStringLiteral("Call git_undo again with option set to one of the ids "
                               "in options (an option with requires_confirm also needs "
                               "confirm: true). Explain the choice to the user first."),
                {{QStringLiteral("options"), opts}});
        const QString would =
            chosen ? chosen->label + QStringLiteral(": ") + chosen->detail : r->e->describeUndo(id);
        const QJsonObject target{{QStringLiteral("activity_id"), id},
                                 {QStringLiteral("title"), x->title},
                                 {QStringLiteral("action"), x->action},
                                 {QStringLiteral("time"), x->time.toUTC().toString(Qt::ISODate)}};
        if (dry) {
            QJsonObject d{{QStringLiteral("target"), target},
                          {QStringLiteral("would"), would},
                          {QStringLiteral("requires_confirm"), chosen && chosen->requiresConfirm}};
            if (!opts.isEmpty())
                d[QStringLiteral("options")] = opts;
            if (chosen)
                d[QStringLiteral("option")] = chosen->id;
            return reply(r, dryRun(d));
        }
        if (chosen && chosen->requiresConfirm && !confirm)
            return fail(
                r, QLatin1String(GitErrorKind::NeedsConfirm),
                QStringLiteral("%1 needs confirm: true: %2").arg(chosen->id, chosen->detail),
                QStringLiteral("Nothing was changed. Explain to the user what this undo "
                               "does; only if they agree call git_undo again with "
                               "confirm: true."),
                {{QStringLiteral("options"), opts}});
        const QString desc =
            McpBridge::tr("undo in %1: %2").arg(shownRepo(r), Card::sanitize(x->title));
        const QString warn =
            chosen && chosen->dangerous ? Card::sanitize(chosen->detail) : QString();
        const QString chosenId = chosen ? chosen->id : QString();
        ask(r, desc, Card::sanitizeMultiline(would), warn, [r, id, chosenId, confirm](Reply done) {
            r->e->undo(id, chosenId, confirm, GitSource::Mcp, [r, id, done](const GitOutcome &o) {
                finish(r, o, {{QStringLiteral("undid"), id}}, done);
            });
        });
    });
}

// ── git_history / git_repo_info ────────────────────────────────────────

QJsonObject commitJson(const GitCommitInfo &c) {
    return QJsonObject{{QStringLiteral("oid"), c.oid},
                       {QStringLiteral("short"), c.oid.left(7)},
                       {QStringLiteral("parents"), QJsonArray::fromStringList(c.parents)},
                       {QStringLiteral("author"), c.authorName},
                       {QStringLiteral("email"), c.authorEmail},
                       {QStringLiteral("date"), c.authorTime.toUTC().toString(Qt::ISODate)},
                       {QStringLiteral("subject"), c.subject},
                       {QStringLiteral("refs"), QJsonArray::fromStringList(c.refs)}};
}

void verbHistory(const R &r) {
    QString commit, ref, path, cursor;
    bool allRefs = false;
    int limit = 30;
    QString err = checkKeys(r, {QStringLiteral("commit"), QStringLiteral("ref"),
                                QStringLiteral("all_branches"), QStringLiteral("path"),
                                QStringLiteral("limit"), QStringLiteral("cursor")});
    if (err.isEmpty())
        err = argRef(r->a, "commit", false, &commit);
    if (err.isEmpty())
        err = argRef(r->a, "ref", false, &ref);
    if (err.isEmpty())
        err = argBool(r->a, "all_branches", false, &allRefs);
    if (err.isEmpty())
        err = argStr(r->a, "path", false, &path, 4096);
    if (err.isEmpty())
        err = argInt(r->a, "limit", 1, 200, 30, &limit);
    if (err.isEmpty())
        err = argStr(r->a, "cursor", false, &cursor, 20);
    bool numOk = true;
    const int skip = cursor.isEmpty() ? 0 : cursor.toInt(&numOk);
    if (err.isEmpty() && (!numOk || skip < 0))
        err = QStringLiteral("cursor must be the next_cursor of an earlier git_history call");
    if (err.isEmpty() && allRefs && !ref.isEmpty())
        err = QStringLiteral("give ref or all_branches: true, not both");
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, commit, ref, path, allRefs, limit, skip]() {
        if (!commit.isEmpty()) {
            r->e->commitDetails(commit, [r, commit](const GitCommitDetails &d) {
                if (!r->alive())
                    return;
                if (!d.error.isEmpty() || d.oid.isEmpty())
                    return fail(r, QLatin1String(GitErrorKind::NotFound),
                                d.error.isEmpty() ? QStringLiteral("unknown commit %1").arg(commit)
                                                  : d.error,
                                QStringLiteral("git_history without commit lists the commits."));
                QJsonArray files;
                for (const GitFileChange &f : d.files) {
                    QJsonObject fo{{QStringLiteral("path"), f.path},
                                   {QStringLiteral("status"), QString(f.status)},
                                   {QStringLiteral("added"), f.added},
                                   {QStringLiteral("removed"), f.removed},
                                   {QStringLiteral("binary"), f.binary}};
                    if (!f.origPath.isEmpty())
                        fo[QStringLiteral("orig_path")] = f.origPath;
                    files.append(fo);
                }
                reply(r, {{QStringLiteral("commit"),
                           QJsonObject{
                               {QStringLiteral("oid"), d.oid},
                               {QStringLiteral("parents"), QJsonArray::fromStringList(d.parents)},
                               {QStringLiteral("author"), d.authorName},
                               {QStringLiteral("email"), d.authorEmail},
                               {QStringLiteral("date"), d.authorTime.toUTC().toString(Qt::ISODate)},
                               {QStringLiteral("message"), d.message},
                               {QStringLiteral("files"), files}}}});
            });
            return;
        }
        QString rel;
        if (!path.isEmpty()) {
            QString perr;
            rel = McpGitVerbs::relPath(r->root, path, &perr);
            if (rel.isEmpty())
                return fail(r, QLatin1String(GitErrorKind::Refused), perr);
        }
        withStatus(r, [r, ref, rel, allRefs, limit, skip](const Work &w) {
            GitLogQuery q;
            q.skip = skip;
            q.limit = limit;
            q.allRefs = allRefs;
            q.ref = ref;
            q.path = rel;
            r->e->log(q, [r, w, skip](const GitLogPage &page) {
                if (!r->alive())
                    return;
                if (!page.error.isEmpty())
                    return fail(r, QLatin1String(GitErrorKind::NotFound), page.error);
                QJsonArray commits;
                for (const GitCommitInfo &c : page.commits)
                    commits.append(commitJson(c));
                reply(r, {{QStringLiteral("branch"), w.branch},
                          {QStringLiteral("detached"), w.detached},
                          {QStringLiteral("commits"), commits},
                          {QStringLiteral("next_cursor"),
                           page.hasMore ? QJsonValue(QString::number(skip + page.commits.size()))
                                        : QJsonValue()}});
            });
        });
    });
}

void verbRepoInfo(const R &r) {
    QString section;
    QString err = checkKeys(r, {QStringLiteral("section")});
    if (err.isEmpty())
        err = argEnum(r->a, "section",
                      {QStringLiteral("all"), QStringLiteral("status"), QStringLiteral("branches"),
                       QStringLiteral("remotes"), QStringLiteral("tags"), QStringLiteral("stashes"),
                       QStringLiteral("identity")},
                      QStringLiteral("all"), &section);
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, section]() {
        r->e->status([r, section](const GitStatus &s) {
            if (!r->alive())
                return;
            auto out = std::make_shared<QJsonObject>();
            const Work w = workOf(s);
            (*out)[QStringLiteral("repo_root")] = r->root;
            (*out)[QStringLiteral("branch")] = s.branch;
            (*out)[QStringLiteral("head")] = s.headOid;
            (*out)[QStringLiteral("detached")] = s.detached;
            (*out)[QStringLiteral("unborn")] = s.unborn;
            (*out)[QStringLiteral("upstream")] = s.upstream;
            (*out)[QStringLiteral("ahead")] = s.ahead;
            (*out)[QStringLiteral("behind")] = s.behind;
            (*out)[QStringLiteral("state")] = s.state;
            const auto want = [section](const char *k) {
                return section == QLatin1String("all") || section == QLatin1String(k);
            };
            if (want("status")) {
                bool trunc = false;
                (*out)[QStringLiteral("staged")] = capped(w.staged, &trunc);
                (*out)[QStringLiteral("unstaged")] = capped(w.modified, &trunc);
                (*out)[QStringLiteral("untracked")] = capped(w.untracked, &trunc);
                (*out)[QStringLiteral("conflicts")] = capped(w.conflicts, &trunc);
                (*out)[QStringLiteral("stash_count")] = s.stashCount;
                (*out)[QStringLiteral("truncated")] = trunc;
            }
            // The other sections, one query after another.
            using Step = std::function<void(std::function<void()>)>;
            auto steps = std::make_shared<QVector<Step>>();
            if (want("branches"))
                steps->append([r, out](std::function<void()> next) {
                    r->e->branches([r, out, next](const QVector<GitBranchInfo> &bs,
                                                  const QString &) {
                        QJsonArray local, remote;
                        for (const GitBranchInfo &b : bs) {
                            if (b.isRemote) {
                                if (!b.name.endsWith(QLatin1String("/HEAD")))
                                    remote.append(QJsonObject{{QStringLiteral("name"), b.name},
                                                              {QStringLiteral("remote"), b.remote},
                                                              {QStringLiteral("oid"), b.oid}});
                                continue;
                            }
                            local.append(
                                QJsonObject{{QStringLiteral("name"), b.name},
                                            {QStringLiteral("current"), b.isHead},
                                            {QStringLiteral("upstream"), b.upstream},
                                            {QStringLiteral("ahead"), b.ahead},
                                            {QStringLiteral("behind"), b.behind},
                                            {QStringLiteral("upstream_gone"), b.upstreamGone},
                                            {QStringLiteral("oid"), b.oid},
                                            {QStringLiteral("subject"), b.subject}});
                        }
                        (*out)[QStringLiteral("branches")] = QJsonObject{
                            {QStringLiteral("local"), local}, {QStringLiteral("remote"), remote}};
                        next();
                    });
                });
            if (want("remotes"))
                steps->append([r, out](std::function<void()> next) {
                    r->e->remotes([out, next](const QVector<GitRemoteInfo> &rs, const QString &) {
                        QJsonArray a;
                        for (const GitRemoteInfo &x : rs) {
                            QJsonObject o = x.toJson();
                            // Never hand a stored password to the client.
                            for (const char *k : {"fetch_url", "push_url"}) {
                                const QUrl u(o.value(QLatin1String(k)).toString());
                                if (u.isValid() && !u.password().isEmpty())
                                    o[QLatin1String(k)] = u.toDisplayString(QUrl::RemovePassword);
                            }
                            a.append(o);
                        }
                        (*out)[QStringLiteral("remotes")] = a;
                        next();
                    });
                });
            if (want("tags"))
                steps->append([r, out](std::function<void()> next) {
                    r->e->tags([out, next](const QVector<GitTagInfo> &ts, const QString &) {
                        QJsonArray a;
                        for (const GitTagInfo &t : ts)
                            a.append(QJsonObject{{QStringLiteral("name"), t.name},
                                                 {QStringLiteral("target"), t.target},
                                                 {QStringLiteral("annotated"), t.annotated},
                                                 {QStringLiteral("subject"), t.subject}});
                        (*out)[QStringLiteral("tags")] = a;
                        next();
                    });
                });
            if (want("stashes"))
                steps->append([r, out](std::function<void()> next) {
                    r->e->stashes([out, next](const QVector<GitStashInfo> &ss, const QString &) {
                        QJsonArray a;
                        for (const GitStashInfo &x : ss)
                            a.append(x.toJson());
                        (*out)[QStringLiteral("stashes")] = a;
                        next();
                    });
                });
            if (want("identity"))
                steps->append([r, out](std::function<void()> next) {
                    r->e->identity([out, next](const GitIdentity &id, const QString &) {
                        (*out)[QStringLiteral("identity")] = id.toJson();
                        next();
                    });
                });
            auto runNext = std::make_shared<std::function<void(int)>>();
            *runNext = [r, out, steps, runNext](int i) {
                if (!r->alive()) {
                    *runNext = nullptr; // break the cycle
                    return;
                }
                if (i >= steps->size()) {
                    reply(r, *out);
                    *runNext = nullptr;
                    return;
                }
                steps->at(i)([runNext, i]() {
                    if (*runNext)
                        (*runNext)(i + 1);
                });
            };
            (*runNext)(0);
        });
    });
}

// ── git_rewrite_history ────────────────────────────────────────────────

QString planPreview(const QJsonObject &plan) {
    QStringList lines;
    for (const QJsonValue &v : plan.value(QLatin1String("plan")).toArray()) {
        const QJsonObject g = v.toObject();
        const QJsonArray cs = g.value(QLatin1String("commits")).toArray();
        QStringList shorts;
        for (const QJsonValue &c : cs)
            shorts << c.toString().left(7);
        lines << QStringLiteral("%1 %2  %3")
                     .arg(g.value(QLatin1String("op")).toString(), shorts.join(QLatin1Char('+')),
                          Card::sanitize(g.value(QLatin1String("subject")).toString()));
    }
    for (const QJsonValue &v : plan.value(QLatin1String("dropped")).toArray())
        lines << QStringLiteral("drop %1").arg(v.toString().left(7));
    return lines.join(QLatin1Char('\n'));
}

void verbRewrite(const R &r) {
    bool allowPushed = false, dry = false, confirm = false;
    QString err = checkKeys(r, {QStringLiteral("steps"), QStringLiteral("allow_pushed"),
                                QStringLiteral("dry_run"), QStringLiteral("confirm")});
    if (err.isEmpty())
        err = argBool(r->a, "allow_pushed", false, &allowPushed);
    if (err.isEmpty())
        err = argBool(r->a, "dry_run", false, &dry);
    if (err.isEmpty())
        err = argBool(r->a, "confirm", false, &confirm);
    QVector<GitRewriteStep> steps;
    if (err.isEmpty()) {
        const QJsonValue sv = r->a.value(QLatin1String("steps"));
        if (!sv.isArray() || sv.toArray().isEmpty())
            err = QStringLiteral("steps must be a non-empty array of {commit, op, message?}");
        else if (sv.toArray().size() > kMaxRewriteSteps)
            err = QStringLiteral("at most %1 steps").arg(kMaxRewriteSteps);
        const QJsonArray arr = sv.toArray();
        for (int i = 0; err.isEmpty() && i < arr.size(); ++i) {
            if (!arr.at(i).isObject()) {
                err = QStringLiteral("steps[%1] must be an object {commit, op, message?}").arg(i);
                break;
            }
            const QJsonObject so = arr.at(i).toObject();
            for (auto it = so.constBegin(); it != so.constEnd(); ++it)
                if (it.key() != QLatin1String("commit") && it.key() != QLatin1String("op") &&
                    it.key() != QLatin1String("message"))
                    err = QStringLiteral("steps[%1]: unknown key '%2' (allowed: commit, op, "
                                         "message)")
                              .arg(i)
                              .arg(it.key());
            QString commit, op, msg;
            if (err.isEmpty())
                err = argRef(so, "commit", true, &commit);
            if (err.isEmpty())
                err = argEnum(so, "op",
                              {QStringLiteral("pick"), QStringLiteral("reword"),
                               QStringLiteral("squash"), QStringLiteral("drop"),
                               QStringLiteral("split")},
                              QString(), &op);
            if (err.isEmpty())
                err = argStr(so, "message", false, &msg, kCommitMessageMax);
            if (err.isEmpty() && op == QLatin1String("reword") && msg.trimmed().isEmpty())
                err = QStringLiteral("steps[%1]: reword needs a message").arg(i);
            if (err.isEmpty() && !msg.isEmpty() && op != QLatin1String("reword") &&
                op != QLatin1String("pick") && op != QLatin1String("squash"))
                err = QStringLiteral("steps[%1]: message is only for reword (or the first commit "
                                     "of a squash group)")
                          .arg(i);
            if (!err.isEmpty()) {
                if (!err.startsWith(QLatin1String("steps[")))
                    err = QStringLiteral("steps[%1]: %2").arg(i).arg(err);
                break;
            }
            GitRewriteStep st;
            st.oid = commit;
            st.message = msg;
            st.op = op == QLatin1String("reword")   ? GitRewriteStep::Reword
                    : op == QLatin1String("squash") ? GitRewriteStep::Squash
                    : op == QLatin1String("drop")   ? GitRewriteStep::Drop
                    : op == QLatin1String("split")  ? GitRewriteStep::Split
                                                    : GitRewriteStep::Pick;
            steps << st;
        }
    }
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, steps, allowPushed, dry, confirm]() {
        r->e->rewritePlan(steps, [r, steps, allowPushed, dry, confirm](const GitOutcome &po) {
            if (!r->alive())
                return;
            if (!po.ok)
                return fail(
                    r, po.errorKind.isEmpty() ? QLatin1String(GitErrorKind::Failed) : po.errorKind,
                    po.message,
                    po.errorKind == QLatin1String(GitErrorKind::InProgress)
                        ? QString()
                        : QStringLiteral("git_history lists the branch's newest commits "
                                         "(oldest last); steps must name exactly the "
                                         "newest N of them, oldest first, in the new "
                                         "order."));
            const QJsonObject plan = po.data;
            const int pushed = plan.value(QLatin1String("pushed")).toInt();
            if (dry) {
                QJsonObject d{{QStringLiteral("plan"), plan}};
                if (pushed > 0)
                    d[QStringLiteral("warning")] =
                        QStringLiteral("%1 of these commits are already on the server; the "
                                       "rewrite would need allow_pushed: true and then a force "
                                       "push, which these tools never do")
                            .arg(pushed);
                return reply(r, dryRun(d));
            }
            if (!confirm)
                return fail(r, QLatin1String(GitErrorKind::NeedsConfirm),
                            QStringLiteral("rewriting history replaces these commits with new "
                                           "ones; review the plan, then call again with "
                                           "confirm: true"),
                            QStringLiteral("Nothing was changed. Show the user the plan; only if "
                                           "they agree call git_rewrite_history again with the "
                                           "same steps and confirm: true."),
                            {{QStringLiteral("plan"), plan}});
            if (pushed > 0 && !allowPushed)
                return fail(r, QLatin1String(GitErrorKind::NeedsConfirm),
                            QStringLiteral("%1 of these commits are already on the server; "
                                           "rewriting them changes history others may have")
                                .arg(pushed),
                            QStringLiteral("Prefer git_revert for commits that are already on "
                                           "the server. Only if the user insists, call again "
                                           "with allow_pushed: true and confirm: true; the "
                                           "branch will then need a force push, which these "
                                           "tools never do."),
                            {{QStringLiteral("plan"), plan}});
            const int after = plan.value(QLatin1String("plan")).toArray().size();
            const QString desc =
                McpBridge::tr("rewrite history of '%1' in %2: the newest %n commit(s) become %3",
                              nullptr, int(steps.size()))
                    .arg(shownName(plan.value(QLatin1String("branch")).toString()), shownRepo(r))
                    .arg(after);
            QString warn = McpBridge::tr("Commit ids change. A backup is kept, so Undo in Tahni "
                                         "(or git_undo) puts the history back.");
            if (pushed > 0)
                warn += QLatin1Char(' ') +
                        McpBridge::tr("%n of these commits are already on the server.", nullptr,
                                      pushed);
            ask(r, desc, planPreview(plan), warn, [r, steps, allowPushed](Reply done) {
                r->e->rewrite(steps, allowPushed, GitSource::Mcp, [r, done](const GitOutcome &o) {
                    finish(r, o,
                           {{QStringLiteral("new_tip"), o.data.value(QLatin1String("new_tip"))},
                            {QStringLiteral("backup"), o.data.value(QLatin1String("backup"))}},
                           done);
                });
            });
        });
    });
}

// ── git_merge / git_revert / git_cherry_pick / git_conflict ───────────

void verbMerge(const R &r) {
    QString ref;
    bool noFf = false;
    QString err = checkKeys(r, {QStringLiteral("ref"), QStringLiteral("no_ff")});
    if (err.isEmpty())
        err = argRef(r->a, "ref", true, &ref);
    if (err.isEmpty())
        err = argBool(r->a, "no_ff", false, &noFf);
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, ref, noFf]() {
        withStatus(r, [r, ref, noFf](const Work &w) {
            if (!w.state.isEmpty())
                return fail(r, QLatin1String(GitErrorKind::InProgress),
                            QStringLiteral("a %1 is already in progress").arg(w.state));
            if (w.detached || w.branch.isEmpty())
                return fail(r, QLatin1String(GitErrorKind::Refused),
                            QStringLiteral("not on a branch (detached HEAD)"),
                            QStringLiteral("Switch to the branch to merge into with "
                                           "git_checkout first."));
            const QString desc = (noFf ? McpBridge::tr("git merge --no-ff '%1' into '%2' in %3 "
                                                       "(always makes a merge commit; stops on "
                                                       "conflicts)")
                                       : McpBridge::tr("git merge '%1' into '%2' in %3 (stops on "
                                                       "conflicts)"))
                                     .arg(shownName(ref), shownName(w.branch), shownRepo(r));
            ask(r, desc, QString(), QString(), [r, ref, noFf](Reply done) {
                r->e->merge(ref, noFf, GitSource::Mcp, [r, ref, done](const GitOutcome &o) {
                    finish(r, o, {{QStringLiteral("merged"), ref}}, done);
                });
            });
        });
    });
}

void verbPickOrRevert(const R &r) {
    const bool revert = r->verb == QLatin1String("git_revert");
    QString commit;
    QString err = checkKeys(r, {QStringLiteral("commit")});
    if (err.isEmpty())
        err = argRef(r->a, "commit", true, &commit);
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, revert, commit]() {
        withStatus(r, [r, revert, commit](const Work &w) {
            if (!w.state.isEmpty())
                return fail(r, QLatin1String(GitErrorKind::InProgress),
                            QStringLiteral("a %1 is already in progress").arg(w.state));
            r->e->commitDetails(commit, [r, revert, commit, w](const GitCommitDetails &d) {
                if (!r->alive())
                    return;
                if (!d.error.isEmpty() || d.oid.isEmpty())
                    return fail(r, QLatin1String(GitErrorKind::NotFound),
                                QStringLiteral("unknown commit %1").arg(commit),
                                QStringLiteral("git_history lists the commits."));
                const QString cur = w.detached ? QStringLiteral("HEAD") : w.branch;
                const QString desc =
                    revert ? McpBridge::tr("git revert %1 in %2: add a new commit on '%3' that "
                                           "undoes it (stops on conflicts)")
                                 .arg(d.oid.left(7), shownRepo(r), shownName(cur))
                           : McpBridge::tr("git cherry-pick %1 in %2: copy it onto '%3' as a new "
                                           "commit (stops on conflicts)")
                                 .arg(d.oid.left(7), shownRepo(r), shownName(cur));
                QStringList files;
                for (const GitFileChange &f : d.files)
                    files << QStringLiteral("%1 %2").arg(QString(f.status), f.path);
                const QString pv =
                    Card::sanitizeMultiline(d.message.trimmed().section(QLatin1Char('\n'), 0, 0)) +
                    QStringLiteral("\n\n") + Card::bulletList(files);
                const QString oid = d.oid;
                ask(r, desc, pv, QString(), [r, revert, oid](Reply done) {
                    auto fin = [r, oid, done](const GitOutcome &o) {
                        finish(r, o, {{QStringLiteral("commit"), oid}}, done);
                    };
                    if (revert)
                        r->e->revert(oid, GitSource::Mcp, fin);
                    else
                        r->e->cherryPick(oid, GitSource::Mcp, fin);
                });
            });
        });
    });
}

void verbConflict(const R &r) {
    QString action;
    bool confirm = false, dry = false;
    QStringList in;
    QString err = checkKeys(r, {QStringLiteral("action"), QStringLiteral("paths"),
                                QStringLiteral("confirm"), QStringLiteral("dry_run")});
    if (err.isEmpty())
        err = argEnum(r->a, "action",
                      {QStringLiteral("keep_ours"), QStringLiteral("keep_theirs"),
                       QStringLiteral("mark_resolved"), QStringLiteral("continue"),
                       QStringLiteral("abort")},
                      QString(), &action);
    const bool perFile = action == QLatin1String("keep_ours") ||
                         action == QLatin1String("keep_theirs") ||
                         action == QLatin1String("mark_resolved");
    if (err.isEmpty() && perFile)
        err = argPaths(r->a, &in);
    if (err.isEmpty() && !perFile && r->a.contains(QLatin1String("paths")))
        err = QStringLiteral("paths is only for keep_ours, keep_theirs and mark_resolved");
    if (err.isEmpty())
        err = argBool(r->a, "confirm", false, &confirm);
    if (err.isEmpty())
        err = argBool(r->a, "dry_run", false, &dry);
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, action, confirm, dry, in, perFile]() {
        withStatus(r, [r, action, confirm, dry, in, perFile](const Work &w) {
            if (perFile) {
                QStringList rels, skipped, missing;
                QString perr;
                if (!resolvePaths(r, in, w.conflicts, &rels, &skipped, &perr, &missing))
                    return fail(r, QLatin1String(GitErrorKind::Refused), perr);
                if (!missing.isEmpty())
                    return fail(r, QLatin1String(GitErrorKind::Refused),
                                QStringLiteral("%1 has no conflict").arg(missing.first()),
                                QStringLiteral("list_conflicts (no path) lists the conflicted "
                                               "files."));
                if (rels.isEmpty())
                    return fail(r, QLatin1String(GitErrorKind::Refused),
                                QStringLiteral("no conflicted files to change"));
                if (dry)
                    return reply(
                        r, dryRun({{QStringLiteral("action"), action},
                                   {QStringLiteral("paths"), QJsonArray::fromStringList(rels)}}));
                if (action == QLatin1String("mark_resolved")) {
                    const QString desc =
                        McpBridge::tr("mark %n file(s) as resolved in %1 (git add)", nullptr,
                                      int(rels.size()))
                            .arg(shownRepo(r));
                    ask(r, desc, Card::bulletList(rels), QString(), [r, rels](Reply done) {
                        r->e->markResolved(rels, GitSource::Mcp,
                                           [r, rels, done](const GitOutcome &o) {
                                               finish(r, o,
                                                      {{QStringLiteral("resolved"),
                                                        QJsonArray::fromStringList(rels)}},
                                                      done);
                                           });
                    });
                    return;
                }
                const bool ours = action == QLatin1String("keep_ours");
                const QString desc =
                    (ours ? McpBridge::tr("resolve %n conflicted file(s) in %1 by keeping our "
                                          "side (the current branch)",
                                          nullptr, int(rels.size()))
                          : McpBridge::tr("resolve %n conflicted file(s) in %1 by keeping their "
                                          "side (the incoming change)",
                                          nullptr, int(rels.size())))
                        .arg(shownRepo(r));
                const QString warn = McpBridge::tr("The other side's changes in these files are "
                                                   "dropped. Undo in Tahni (or git_undo) brings "
                                                   "them back.");
                ask(r, desc, Card::bulletList(rels), warn, [r, rels, ours](Reply done) {
                    // One engine action per file, in order; stop at the first failure.
                    auto ids = std::make_shared<QJsonArray>();
                    auto step = std::make_shared<std::function<void(int)>>();
                    *step = [r, rels, ours, done, ids, step](int i) {
                        if (!r->e) {
                            *step = nullptr;
                            done(errDetail(QLatin1String(GitErrorKind::Failed), QString()),
                                 QStringLiteral("the repository was closed"));
                            return;
                        }
                        r->e->resolveConflict(
                            rels.at(i), ours ? QStringLiteral("ours") : QStringLiteral("theirs"),
                            GitSource::Mcp, [r, rels, i, done, ids, step](const GitOutcome &o) {
                                if (!o.entryId.isEmpty())
                                    ids->append(o.entryId);
                                if (!o.ok || i + 1 >= rels.size()) {
                                    QJsonObject x{
                                        {QStringLiteral("resolved"),
                                         QJsonArray::fromStringList(rels.mid(0, o.ok ? i + 1 : i))},
                                        {QStringLiteral("activity_ids"), *ids}};
                                    *step = nullptr;
                                    finish(r, o, x, done);
                                    return;
                                }
                                (*step)(i + 1);
                            });
                    };
                    (*step)(0);
                });
                return;
            }
            if (w.state.isEmpty())
                return fail(r, QLatin1String(GitErrorKind::Refused),
                            QStringLiteral("no merge, rebase, cherry-pick or revert is in "
                                           "progress"));
            if (action == QLatin1String("continue")) {
                if (!w.conflicts.isEmpty())
                    return fail(
                        r, QLatin1String(GitErrorKind::Conflict),
                        QStringLiteral("%1 file(s) still have conflicts").arg(w.conflicts.size()),
                        QStringLiteral("Pick a side per file with git_conflict "
                                       "keep_ours/keep_theirs (or edit and git_conflict "
                                       "mark_resolved), then continue."),
                        {{QStringLiteral("conflicts"), capped(w.conflicts)}});
                if (dry)
                    return reply(r, dryRun({{QStringLiteral("action"), action},
                                            {QStringLiteral("state"), w.state}}));
                const QString desc =
                    McpBridge::tr("continue the %1 in progress in %2").arg(w.state, shownRepo(r));
                ask(r, desc, QString(), QString(), [r](Reply done) {
                    r->e->continueOperation(GitSource::Mcp, [r, done](const GitOutcome &o) {
                        finish(r, o, QJsonObject(), done);
                    });
                });
                return;
            }
            // abort
            const QJsonObject preview{{QStringLiteral("state"), w.state},
                                      {QStringLiteral("conflicts"), capped(w.conflicts)}};
            if (dry)
                return reply(r, dryRun({{QStringLiteral("action"), action},
                                        {QStringLiteral("preview"), preview}}));
            if (!confirm)
                return fail(r, QLatin1String(GitErrorKind::NeedsConfirm),
                            QStringLiteral("aborting the %1 throws away the work done to resolve "
                                           "it; it needs confirm: true")
                                .arg(w.state),
                            QStringLiteral("Nothing was changed. Only if the user agrees, call "
                                           "git_conflict again with action abort and confirm: "
                                           "true."),
                            {{QStringLiteral("preview"), preview}});
            const QString desc = McpBridge::tr("abort the %1 in progress in %2 and go back to "
                                               "how things were before it started")
                                     .arg(w.state, shownRepo(r));
            const QString warn = McpBridge::tr("Changes made while resolving are thrown away. A "
                                               "safety copy of your files is kept.");
            ask(r, desc, Card::bulletList(w.conflicts), warn, [r](Reply done) {
                r->e->abortOperation(GitSource::Mcp, [r, done](const GitOutcome &o) {
                    finish(r, o, QJsonObject(), done);
                });
            });
        });
    });
}

// ── git_tag / git_remote / git_remote_branch / git_branch_manage ──────

void verbTag(const R &r) {
    QString action, name, target, msg, remote;
    QString err =
        checkKeys(r, {QStringLiteral("action"), QStringLiteral("name"), QStringLiteral("target"),
                      QStringLiteral("message"), QStringLiteral("remote")});
    if (err.isEmpty())
        err = argEnum(r->a, "action",
                      {QStringLiteral("create"), QStringLiteral("delete"), QStringLiteral("push")},
                      QString(), &action);
    if (err.isEmpty())
        err = argStr(r->a, "name", true, &name, 255);
    if (err.isEmpty() && !GitBranchName::isValid(name))
        err = QStringLiteral("invalid tag name: %1").arg(Card::sanitize(name));
    if (err.isEmpty())
        err = argRef(r->a, "target", false, &target);
    if (err.isEmpty())
        err = argStr(r->a, "message", false, &msg, kCommitMessageMax);
    if (err.isEmpty())
        err = argRef(r->a, "remote", false, &remote);
    if (err.isEmpty() && action != QLatin1String("create") &&
        (r->a.contains(QLatin1String("target")) || r->a.contains(QLatin1String("message"))))
        err = QStringLiteral("target and message are only for action create");
    if (err.isEmpty() && action != QLatin1String("push") && r->a.contains(QLatin1String("remote")))
        err = QStringLiteral("remote is only for action push");
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, action, name, target, msg, remote]() {
        r->e->tags([r, action, name, target, msg, remote](const QVector<GitTagInfo> &ts,
                                                          const QString &) {
            if (!r->alive())
                return;
            bool exists = false;
            for (const GitTagInfo &t : ts)
                exists = exists || t.name == name;
            if (action == QLatin1String("create")) {
                if (exists)
                    return fail(r, QLatin1String(GitErrorKind::Refused),
                                QStringLiteral("tag '%1' already exists").arg(name));
                const QString at = target.isEmpty() ? QStringLiteral("HEAD") : target;
                const QString desc =
                    (msg.isEmpty() ? McpBridge::tr("create tag '%1' at %2 in %3")
                                   : McpBridge::tr("create annotated tag '%1' at %2 in %3"))
                        .arg(shownName(name), shownName(at), shownRepo(r));
                QString note;
                const QString pv =
                    msg.isEmpty() ? QString()
                                  : McpBridge::tr("Message:\n") + Card::fullTextPreview(msg, &note);
                ask(r, desc, pv, note, [r, name, target, msg](Reply done) {
                    r->e->tagCreate(name, target, msg, GitSource::Mcp,
                                    [r, name, done](const GitOutcome &o) {
                                        finish(r, o, {{QStringLiteral("tag"), name}}, done);
                                    });
                });
                return;
            }
            if (!exists)
                return fail(r, QLatin1String(GitErrorKind::NotFound),
                            QStringLiteral("no tag named '%1'").arg(name),
                            QStringLiteral("git_repo_info with section tags lists them."));
            if (action == QLatin1String("delete")) {
                const QString desc = McpBridge::tr("delete tag '%1' in %2 (only here, not on the "
                                                   "server)")
                                         .arg(shownName(name), shownRepo(r));
                ask(r, desc, QString(), QString(), [r, name](Reply done) {
                    r->e->tagDelete(name, GitSource::Mcp, [r, name, done](const GitOutcome &o) {
                        finish(r, o, {{QStringLiteral("tag"), name}}, done);
                    });
                });
                return;
            }
            withStatus(r, [r, name, remote](const Work &w) {
                withRemotes(r, [r, name, remote, w](const QVector<GitRemoteInfo> &rs) {
                    const QStringList names = remoteNames(rs);
                    const QString to = remote.isEmpty() ? defaultRemote(names, w.upstream) : remote;
                    if (to.isEmpty() || !names.contains(to))
                        return fail(r, QLatin1String(GitErrorKind::NotFound),
                                    names.isEmpty()
                                        ? QStringLiteral("this repository has no remote")
                                        : QStringLiteral("name the remote to push the tag to"),
                                    QStringLiteral("git_repo_info with section remotes lists "
                                                   "them; git_remote action add adds one."));
                    const QString desc = McpBridge::tr("git push %1 tag '%2' from %3 (network)")
                                             .arg(shownName(to), shownName(name), shownRepo(r));
                    ask(r, desc, QString(), QString(), [r, name, to](Reply done) {
                        r->e->tagPush(to, name, GitSource::Mcp,
                                      [r, name, to, done](const GitOutcome &o) {
                                          finish(r, o,
                                                 {{QStringLiteral("tag"), name},
                                                  {QStringLiteral("remote"), to}},
                                                 done);
                                      });
                    });
                });
            });
        });
    });
}

// A GitEngine that lives for one action, for folders outside the workspace
// repository (clone, init, testing an address).
GitEngine *transientEngine(const QString &dir) {
    QString d = QDir::cleanPath(dir);
    while (!d.isEmpty() && !QFileInfo(d).isDir()) {
        const QString up = QFileInfo(d).absolutePath();
        if (up == d)
            break;
        d = up;
    }
    return new GitEngine(d.isEmpty() ? QDir::homePath() : d);
}

void verbRemote(const R &r) {
    QString action, name, url, newName;
    QString err = checkKeys(r, {QStringLiteral("action"), QStringLiteral("name"),
                                QStringLiteral("url"), QStringLiteral("new_name")});
    if (err.isEmpty())
        err = argEnum(r->a, "action",
                      {QStringLiteral("add"), QStringLiteral("remove"), QStringLiteral("rename"),
                       QStringLiteral("set_url"), QStringLiteral("test")},
                      QString(), &action);
    const bool test = action == QLatin1String("test");
    if (err.isEmpty())
        err = argStr(r->a, "name", !test, &name, 100);
    if (err.isEmpty() && !name.isEmpty() && !validRemoteName(name))
        err = QStringLiteral("invalid remote name: %1 (letters, digits, '.', '_' and '-')")
                  .arg(Card::sanitize(name));
    if (err.isEmpty())
        err = argStr(r->a, "url",
                     action == QLatin1String("add") || action == QLatin1String("set_url"), &url,
                     2048);
    if (err.isEmpty() && !url.isEmpty())
        err = urlRefusal(url);
    if (err.isEmpty())
        err = argStr(r->a, "new_name", action == QLatin1String("rename"), &newName, 100);
    if (err.isEmpty() && !newName.isEmpty() && !validRemoteName(newName))
        err = QStringLiteral("invalid remote name: %1").arg(Card::sanitize(newName));
    if (err.isEmpty() && test && name.isEmpty() == url.isEmpty())
        err = QStringLiteral("test takes either name (a remote) or url (an address), not both");
    if (err.isEmpty() && !test && action != QLatin1String("add") &&
        action != QLatin1String("set_url") && r->a.contains(QLatin1String("url")))
        err = QStringLiteral("url is only for add, set_url and test");
    if (err.isEmpty() && action != QLatin1String("rename") &&
        r->a.contains(QLatin1String("new_name")))
        err = QStringLiteral("new_name is only for rename");
    if (!err.isEmpty())
        return invalid(r, err);

    if (test) {
        // git ls-remote; nothing changes and nothing is logged.
        auto runTest = [r, name, url](GitEngine *e, bool own, Reply done) {
            e->testRemote(name.isEmpty() ? url : name, [e, own, done](const GitOutcome &o) {
                if (own)
                    e->deleteLater();
                if (o.ok) {
                    done({{QStringLiteral("reachable"), true},
                          {QStringLiteral("message"), o.message},
                          {QStringLiteral("activity_id"), QJsonValue()},
                          {QStringLiteral("can_undo"), false}},
                         QString());
                    return;
                }
                done(errDetail(o.errorKind.isEmpty() ? QLatin1String(GitErrorKind::Failed)
                                                     : o.errorKind,
                               QString(), {{QStringLiteral("reachable"), false}}),
                     o.message.isEmpty() ? QStringLiteral("the server could not be reached")
                                         : o.message);
            });
        };
        if (!url.isEmpty()) {
            // A new address is a request to a server the user never chose:
            // it waits for the card (the address itself could carry data).
            const QString desc =
                McpBridge::tr("check that %1 answers (git ls-remote; network; nothing changes)")
                    .arg(shownUrl(url));
            ask(
                r, desc, QString(), QString(),
                [runTest](Reply done) { runTest(transientEngine(QDir::homePath()), true, done); },
                false);
            return;
        }
        // A configured remote: the same server fetch talks to, no card.
        withEngine(r, [r, runTest]() {
            runTest(r->e, false, [r](const QJsonObject &res, const QString &err) {
                if (err.isEmpty()) {
                    reply(r, res);
                } else if (r->alive()) {
                    r->answered = true;
                    McpGitVerbs::replyError(r->b, r->c, r->id, err, res);
                }
            });
        });
        return;
    }
    withEngine(r, [r, action, name, url, newName]() {
        withRemotes(r, [r, action, name, url, newName](const QVector<GitRemoteInfo> &rs) {
            const QStringList names = remoteNames(rs);
            if (action == QLatin1String("add")) {
                if (names.contains(name))
                    return fail(r, QLatin1String(GitErrorKind::Refused),
                                QStringLiteral("remote '%1' already exists").arg(name),
                                QStringLiteral("Use action set_url to change its address."));
            } else if (!names.contains(name)) {
                return fail(r, QLatin1String(GitErrorKind::NotFound),
                            QStringLiteral("no remote named '%1'").arg(name),
                            QStringLiteral("git_repo_info with section remotes lists them."));
            }
            if (action == QLatin1String("rename") && names.contains(newName))
                return fail(r, QLatin1String(GitErrorKind::Refused),
                            QStringLiteral("remote '%1' already exists").arg(newName));
            QString desc, warn;
            if (action == QLatin1String("add"))
                desc = McpBridge::tr("git remote add '%1' %2 in %3")
                           .arg(shownName(name), shownUrl(url), shownRepo(r));
            else if (action == QLatin1String("set_url"))
                desc = McpBridge::tr("point remote '%1' at %2 in %3")
                           .arg(shownName(name), shownUrl(url), shownRepo(r));
            else if (action == QLatin1String("rename"))
                desc = McpBridge::tr("rename remote '%1' to '%2' in %3")
                           .arg(shownName(name), shownName(newName), shownRepo(r));
            else {
                desc =
                    McpBridge::tr("remove remote '%1' from %2").arg(shownName(name), shownRepo(r));
                warn = McpBridge::tr("Its remote-tracking branches go too. Undo in Tahni "
                                     "(or git_undo) adds it back.");
            }
            ask(r, desc, QString(), warn, [r, action, name, url, newName](Reply done) {
                auto fin = [r, name, newName, done](const GitOutcome &o) {
                    finish(r, o, {{QStringLiteral("remote"), newName.isEmpty() ? name : newName}},
                           done);
                };
                if (action == QLatin1String("add"))
                    r->e->remoteAdd(name, url, GitSource::Mcp, fin);
                else if (action == QLatin1String("set_url"))
                    r->e->remoteSetUrl(name, url, GitSource::Mcp, fin);
                else if (action == QLatin1String("rename"))
                    r->e->remoteRename(name, newName, GitSource::Mcp, fin);
                else
                    r->e->remoteRemove(name, GitSource::Mcp, fin);
            });
        });
    });
}

void verbRemoteBranch(const R &r) {
    QString action, branch, remote, localName;
    bool sw = true, confirm = false, dry = false;
    QString err =
        checkKeys(r, {QStringLiteral("action"), QStringLiteral("branch"), QStringLiteral("remote"),
                      QStringLiteral("local_name"), QStringLiteral("switch"),
                      QStringLiteral("confirm"), QStringLiteral("dry_run")});
    if (err.isEmpty())
        err =
            argEnum(r->a, "action",
                    {QStringLiteral("publish"), QStringLiteral("track"), QStringLiteral("delete")},
                    QString(), &action);
    if (err.isEmpty())
        err = argRef(r->a, "branch", action != QLatin1String("publish"), &branch);
    if (err.isEmpty())
        err = argRef(r->a, "remote", false, &remote);
    if (err.isEmpty() && !remote.isEmpty() && !validRemoteName(remote))
        err = QStringLiteral("invalid remote name: %1").arg(Card::sanitize(remote));
    if (err.isEmpty())
        err = argStr(r->a, "local_name", false, &localName, 255);
    if (err.isEmpty() && !localName.isEmpty() && !GitBranchName::isValid(localName))
        err = QStringLiteral("invalid branch name: %1").arg(Card::sanitize(localName));
    if (err.isEmpty())
        err = argBool(r->a, "switch", true, &sw);
    if (err.isEmpty())
        err = argBool(r->a, "confirm", false, &confirm);
    if (err.isEmpty())
        err = argBool(r->a, "dry_run", false, &dry);
    if (err.isEmpty() && action != QLatin1String("track") &&
        (r->a.contains(QLatin1String("local_name")) || r->a.contains(QLatin1String("switch"))))
        err = QStringLiteral("local_name and switch are only for action track");
    if (err.isEmpty() && action == QLatin1String("track") && r->a.contains(QLatin1String("remote")))
        err = QStringLiteral("for track, name the server branch as branch: 'remote/name'");
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, action, branch, remote, localName, sw, confirm, dry]() {
        withStatus(r, [r, action, branch, remote, localName, sw, confirm, dry](const Work &w) {
            withBranches(r, [r, action, branch, remote, localName, sw, confirm, dry,
                             w](const QVector<GitBranchInfo> &bs) {
                withRemotes(r, [r, action, branch, remote, localName, sw, confirm, dry, w,
                                bs](const QVector<GitRemoteInfo> &rs) {
                    const QStringList names = remoteNames(rs);
                    const QStringList locals = localNames(bs);
                    if (action == QLatin1String("track")) {
                        if (!remoteBranchNames(bs).contains(branch))
                            return fail(
                                r, QLatin1String(GitErrorKind::NotFound),
                                QStringLiteral("no server branch '%1' (fetch first?)").arg(branch),
                                QStringLiteral("Run git_fetch, then git_repo_info with "
                                               "section branches lists the server "
                                               "branches as remote/name."));
                        const QString local =
                            localName.isEmpty() ? branch.section(QLatin1Char('/'), 1) : localName;
                        if (locals.contains(local))
                            return fail(
                                r, QLatin1String(GitErrorKind::Refused),
                                QStringLiteral("a local branch '%1' already exists").arg(local),
                                QStringLiteral("Pass a different local_name, or link the "
                                               "existing branch with git_branch_manage "
                                               "action set_upstream."));
                        const QString desc =
                            (sw ? McpBridge::tr("create local branch '%1' tracking '%2' in %3 and "
                                                "switch to it")
                                : McpBridge::tr("create local branch '%1' tracking '%2' in %3"))
                                .arg(shownName(local), shownName(branch), shownRepo(r));
                        ask(r, desc, QString(), QString(), [r, branch, local, sw](Reply done) {
                            r->e->trackRemoteBranch(
                                branch, local, sw, GitSource::Mcp,
                                [r, local, branch, done](const GitOutcome &o) {
                                    finish(r, o,
                                           {{QStringLiteral("branch"), local},
                                            {QStringLiteral("remote"),
                                             branch.section(QLatin1Char('/'), 0, 0)},
                                            {QStringLiteral("tracking"), branch}},
                                           done);
                                });
                        });
                        return;
                    }
                    if (names.isEmpty())
                        return fail(r, QLatin1String(GitErrorKind::Refused),
                                    QStringLiteral("this repository has no remote"),
                                    QStringLiteral("Add one with git_remote action add."));
                    if (!remote.isEmpty() && !names.contains(remote))
                        return fail(r, QLatin1String(GitErrorKind::NotFound),
                                    QStringLiteral("no remote named '%1'").arg(remote));
                    if (action == QLatin1String("publish")) {
                        const QString local = branch.isEmpty() ? w.branch : branch;
                        if (local.isEmpty() || (branch.isEmpty() && w.detached))
                            return fail(r, QLatin1String(GitErrorKind::Refused),
                                        QStringLiteral("not on a branch (detached HEAD)"),
                                        QStringLiteral("Name the branch to publish."));
                        const GitBranchInfo *info = findLocal(bs, local);
                        if (!info)
                            return fail(r, QLatin1String(GitErrorKind::NotFound),
                                        QStringLiteral("no local branch named '%1'").arg(local));
                        const QString to =
                            remote.isEmpty() ? defaultRemote(names, info->upstream) : remote;
                        if (to.isEmpty())
                            return fail(r, QLatin1String(GitErrorKind::Refused),
                                        QStringLiteral("there are several remotes; name the one "
                                                       "to publish to"));
                        const QString desc =
                            McpBridge::tr("git push -u %1 %2 in %3: publish '%2' and link it "
                                          "(network; never forced)")
                                .arg(shownName(to), shownName(local), shownRepo(r));
                        ask(r, desc, QString(), QString(), [r, to, local](Reply done) {
                            r->e->push(to, local, true, GitSource::Mcp,
                                       [r, to, local, done](const GitOutcome &o) {
                                           finish(r, o,
                                                  {{QStringLiteral("branch"), local},
                                                   {QStringLiteral("remote"), to},
                                                   {QStringLiteral("output"), lastOutput(o)}},
                                                  done);
                                       });
                        });
                        return;
                    }
                    // delete on the server
                    QString to = remote;
                    QString name = branch;
                    if (to.isEmpty()) {
                        const QString first = branch.section(QLatin1Char('/'), 0, 0);
                        if (branch.contains(QLatin1Char('/')) && names.contains(first)) {
                            to = first;
                            name = branch.section(QLatin1Char('/'), 1);
                        } else {
                            to = defaultRemote(names, w.upstream);
                        }
                    } else if (branch.startsWith(remote + QLatin1Char('/'))) {
                        name = branch.mid(remote.size() + 1);
                    }
                    if (to.isEmpty())
                        return fail(r, QLatin1String(GitErrorKind::Refused),
                                    QStringLiteral("there are several remotes; name the one to "
                                                   "delete the branch on"));
                    QString known;
                    for (const GitBranchInfo &b : bs)
                        if (b.isRemote && b.name == to + QLatin1Char('/') + name)
                            known = b.oid;
                    const QJsonObject preview{
                        {QStringLiteral("would_delete"), to + QLatin1Char('/') + name},
                        {QStringLiteral("last_known_oid"),
                         known.isEmpty() ? QJsonValue() : QJsonValue(known)},
                        {QStringLiteral("restorable"), !known.isEmpty()}};
                    if (dry)
                        return reply(r, dryRun({{QStringLiteral("preview"), preview}}));
                    if (!confirm)
                        return fail(r, QLatin1String(GitErrorKind::NeedsConfirm),
                                    QStringLiteral("deleting a branch on the server affects "
                                                   "everyone; it needs confirm: true"),
                                    QStringLiteral("Nothing was changed. Only if the user agrees, "
                                                   "call git_remote_branch again with action "
                                                   "delete and confirm: true."),
                                    {{QStringLiteral("preview"), preview}});
                    const QString desc =
                        McpBridge::tr("delete branch '%1' on the server '%2' (from %3; network)")
                            .arg(shownName(name), shownName(to), shownRepo(r));
                    const QString warn =
                        known.isEmpty()
                            ? McpBridge::tr("Notepatra has no copy of this branch, so it cannot "
                                            "be restored afterwards.")
                            : McpBridge::tr("It goes for everyone using the server. Undo in "
                                            "Tahni (or git_undo) can upload it again.");
                    ask(r, desc, QString(), warn, [r, to, name](Reply done) {
                        r->e->deleteRemoteBranch(
                            to, name, GitSource::Mcp, [r, to, name, done](const GitOutcome &o) {
                                finish(r, o,
                                       {{QStringLiteral("deleted"), to + QLatin1Char('/') + name},
                                        {QStringLiteral("branch"), name},
                                        {QStringLiteral("remote"), to}},
                                       done);
                            });
                    });
                });
            });
        });
    });
}

void verbBranchManage(const R &r) {
    QString action, name, newName, upstream;
    bool confirm = false;
    QString err =
        checkKeys(r, {QStringLiteral("action"), QStringLiteral("name"), QStringLiteral("new_name"),
                      QStringLiteral("upstream"), QStringLiteral("confirm")});
    if (err.isEmpty())
        err = argEnum(
            r->a, "action",
            {QStringLiteral("rename"), QStringLiteral("delete"), QStringLiteral("set_upstream")},
            QString(), &action);
    if (err.isEmpty())
        err = argStr(r->a, "name", true, &name, 255);
    if (err.isEmpty() && !GitBranchName::isValid(name))
        err = QStringLiteral("invalid branch name: %1").arg(Card::sanitize(name));
    if (err.isEmpty())
        err = argStr(r->a, "new_name", action == QLatin1String("rename"), &newName, 255);
    if (err.isEmpty() && !newName.isEmpty() && !GitBranchName::isValid(newName))
        err = QStringLiteral("invalid branch name: %1").arg(Card::sanitize(newName));
    if (err.isEmpty())
        err = argRef(r->a, "upstream", action == QLatin1String("set_upstream"), &upstream);
    if (err.isEmpty())
        err = argBool(r->a, "confirm", false, &confirm);
    if (err.isEmpty() && action != QLatin1String("rename") &&
        r->a.contains(QLatin1String("new_name")))
        err = QStringLiteral("new_name is only for rename");
    if (err.isEmpty() && action != QLatin1String("set_upstream") &&
        r->a.contains(QLatin1String("upstream")))
        err = QStringLiteral("upstream is only for set_upstream");
    if (err.isEmpty() && action != QLatin1String("delete") &&
        r->a.contains(QLatin1String("confirm")))
        err = QStringLiteral("confirm is only for delete");
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, action, name, newName, upstream, confirm]() {
        withBranches(r, [r, action, name, newName, upstream,
                         confirm](const QVector<GitBranchInfo> &bs) {
            const GitBranchInfo *info = findLocal(bs, name);
            if (!info)
                return fail(r, QLatin1String(GitErrorKind::NotFound),
                            QStringLiteral("no local branch named '%1'").arg(name),
                            QStringLiteral("git_repo_info with section branches lists them."));
            QString desc, warn;
            if (action == QLatin1String("rename")) {
                if (localNames(bs).contains(newName))
                    return fail(r, QLatin1String(GitErrorKind::Refused),
                                QStringLiteral("branch '%1' already exists").arg(newName));
                desc = McpBridge::tr("rename branch '%1' to '%2' in %3")
                           .arg(shownName(name), newName, shownRepo(r)) +
                       Card::branchNameCodePoints(newName);
            } else if (action == QLatin1String("delete")) {
                if (info->isHead)
                    return fail(r, QLatin1String(GitErrorKind::Refused),
                                QStringLiteral("cannot delete the branch you are on"),
                                QStringLiteral("Switch to another branch with git_checkout "
                                               "first."));
                desc = (confirm ? McpBridge::tr("delete branch '%1' in %2, even if it has commits "
                                                "no other branch has (it was at %3)")
                                : McpBridge::tr("delete branch '%1' in %2 (it was at %3)"))
                           .arg(shownName(name), shownRepo(r), info->oid.left(7));
                warn = McpBridge::tr("Its last commit is kept, so Undo in Tahni (or "
                                     "git_undo) can bring the branch back.");
            } else {
                if (!remoteBranchNames(bs).contains(upstream))
                    return fail(
                        r, QLatin1String(GitErrorKind::NotFound),
                        QStringLiteral("no server branch '%1' (fetch first?)").arg(upstream),
                        QStringLiteral("Run git_fetch; git_repo_info with section "
                                       "branches lists server branches as remote/name."));
                desc = McpBridge::tr("link branch '%1' to '%2' in %3 (pull and push use it)")
                           .arg(shownName(name), shownName(upstream), shownRepo(r));
            }
            ask(r, desc, QString(), warn,
                [r, action, name, newName, upstream, confirm](Reply done) {
                    auto fin = [r, name, newName, done](const GitOutcome &o) {
                        finish(r, o,
                               {{QStringLiteral("branch"), newName.isEmpty() ? name : newName}},
                               done);
                    };
                    if (action == QLatin1String("rename"))
                        r->e->renameBranch(name, newName, GitSource::Mcp, fin);
                    else if (action == QLatin1String("delete"))
                        r->e->deleteBranch(name, confirm, GitSource::Mcp, fin);
                    else
                        r->e->setUpstream(name, upstream, GitSource::Mcp, fin);
                });
        });
    });
}

// ── git_reset ──────────────────────────────────────────────────────────

void verbReset(const R &r) {
    QString target, mode;
    bool confirm = false, dry = false;
    QString err = checkKeys(r, {QStringLiteral("target"), QStringLiteral("mode"),
                                QStringLiteral("confirm"), QStringLiteral("dry_run")});
    if (err.isEmpty())
        err = argRef(r->a, "target", true, &target);
    if (err.isEmpty())
        err = argEnum(r->a, "mode",
                      {QStringLiteral("soft"), QStringLiteral("mixed"), QStringLiteral("hard")},
                      QStringLiteral("mixed"), &mode);
    if (err.isEmpty())
        err = argBool(r->a, "confirm", false, &confirm);
    if (err.isEmpty())
        err = argBool(r->a, "dry_run", false, &dry);
    if (!err.isEmpty())
        return invalid(r, err);
    withEngine(r, [r, target, mode, confirm, dry]() {
        withStatus(r, [r, target, mode, confirm, dry](const Work &w) {
            if (!w.state.isEmpty())
                return fail(r, QLatin1String(GitErrorKind::InProgress),
                            QStringLiteral("a %1 is in progress").arg(w.state));
            r->e->commitDetails(target, [r, target, mode, confirm, dry,
                                         w](const GitCommitDetails &d) {
                if (!r->alive())
                    return;
                if (!d.error.isEmpty() || d.oid.isEmpty())
                    return fail(r, QLatin1String(GitErrorKind::NotFound),
                                QStringLiteral("unknown commit %1").arg(target),
                                QStringLiteral("git_history lists the commits."));
                GitLogQuery q;
                q.limit = 200;
                q.allRefs = false;
                r->e->log(q, [r, target, mode, confirm, dry, w, d](const GitLogPage &page) {
                    if (!r->alive())
                        return;
                    QJsonArray leaving;
                    QStringList leavingText;
                    bool found = false;
                    for (const GitCommitInfo &c : page.commits) {
                        if (c.oid == d.oid) {
                            found = true;
                            break;
                        }
                        leaving.append(QJsonObject{{QStringLiteral("oid"), c.oid},
                                                   {QStringLiteral("subject"), c.subject}});
                        leavingText << c.oid.left(7) + QLatin1Char(' ') + c.subject;
                    }
                    if (!found) {
                        leaving = QJsonArray();
                        leavingText.clear();
                    }
                    const bool hard = mode == QLatin1String("hard");
                    const QStringList files = hard ? w.uncommitted() : QStringList();
                    QJsonObject preview{{QStringLiteral("target"), d.oid},
                                        {QStringLiteral("mode"), mode},
                                        {QStringLiteral("commits_leaving"), leaving},
                                        {QStringLiteral("commits_leaving_known"), found},
                                        {QStringLiteral("files_discarded"), capped(files)}};
                    if (dry)
                        return reply(r, dryRun(preview));
                    if (hard && !confirm)
                        return fail(r, QLatin1String(GitErrorKind::NeedsConfirm),
                                    QStringLiteral("reset --hard throws away uncommitted changes; "
                                                   "it needs confirm: true"),
                                    QStringLiteral("Nothing was changed. Show the user the "
                                                   "preview; only if they agree call git_reset "
                                                   "again with confirm: true."),
                                    {{QStringLiteral("preview"), preview}});
                    const QString cur = w.detached ? QStringLiteral("HEAD") : w.branch;
                    const QString desc =
                        McpBridge::tr("git reset --%1 in %2: move '%3' to %4")
                            .arg(mode, shownRepo(r), shownName(cur), d.oid.left(7));
                    QString pv;
                    if (!leavingText.isEmpty())
                        pv = McpBridge::tr("Commits that leave the branch:") + QLatin1Char('\n') +
                             Card::bulletList(leavingText);
                    if (!files.isEmpty())
                        pv += (pv.isEmpty() ? QString() : QStringLiteral("\n\n")) +
                              McpBridge::tr("Uncommitted changes thrown away:") +
                              QLatin1Char('\n') + Card::bulletList(files);
                    const QString warn =
                        hard ? McpBridge::tr("Data loss risk: uncommitted changes in tracked files "
                                             "are thrown away. A safety copy is kept, so Undo in "
                                             "Tahni (or git_undo) can bring them back.")
                             : QString();
                    const QString oid = d.oid;
                    ask(r, desc, pv, warn, [r, oid, mode](Reply done) {
                        r->e->resetTo(oid, mode, GitSource::Mcp,
                                      [r, oid, mode, done](const GitOutcome &o) {
                                          finish(r, o,
                                                 {{QStringLiteral("target"), oid},
                                                  {QStringLiteral("mode"), mode}},
                                                 done);
                                      });
                    });
                });
            });
        });
    });
}

// ── git_set_identity / git_clone / git_init ────────────────────────────

void verbIdentity(const R &r) {
    QString name, email, scope;
    QString err =
        checkKeys(r, {QStringLiteral("name"), QStringLiteral("email"), QStringLiteral("scope")});
    if (err.isEmpty())
        err = argStr(r->a, "name", true, &name, 200);
    if (err.isEmpty())
        err = argStr(r->a, "email", true, &email, 200);
    if (err.isEmpty() && (!email.contains(QLatin1Char('@')) || email.contains(QLatin1Char(' '))))
        err = QStringLiteral("email must be an email address");
    for (const QString &s : {name, email})
        for (const QChar ch : s)
            if (err.isEmpty() && (ch.unicode() < 0x20 || ch == QLatin1Char('<') ||
                                  ch == QLatin1Char('>') || ch.category() == QChar::Other_Format))
                err = QStringLiteral("name and email may not contain control characters, '<' or "
                                     "'>'");
    if (err.isEmpty())
        err = argEnum(r->a, "scope", {QStringLiteral("repo"), QStringLiteral("global")},
                      QStringLiteral("repo"), &scope);
    if (!err.isEmpty())
        return invalid(r, err);
    const bool global = scope == QLatin1String("global");
    const QString desc =
        (global ? McpBridge::tr("set your git name and email for every repository (global) to "
                                "%1 <%2>")
                : McpBridge::tr("set your git name and email for %3 to %1 <%2>"));
    auto run = [r, name, email, global](GitEngine *e, bool own) {
        return [r, name, email, global, e, own](Reply done) {
            e->setIdentity(name.trimmed(), email.trimmed(), global, GitSource::Mcp,
                           [r, e, own, name, email, global, done](const GitOutcome &o) {
                               if (own)
                                   e->deleteLater();
                               finish(r, o,
                                      {{QStringLiteral("name"), name.trimmed()},
                                       {QStringLiteral("email"), email.trimmed()},
                                       {QStringLiteral("scope"), global ? QStringLiteral("global")
                                                                        : QStringLiteral("repo")}},
                                      done);
                           });
        };
    };
    if (!global) {
        withEngine(r, [r, desc, run, name, email]() {
            ask(r,
                desc.arg(Card::sanitize(name.trimmed()), Card::sanitize(email.trimmed()),
                         shownRepo(r)),
                QString(), QString(), [r, run](Reply done) { run(r->e, false)(done); });
        });
        return;
    }
    // Global: log into the workspace repository's activity when there is one.
    const QString ws = McpGitVerbs::workspaceRoot(r->b);
    GitEngine *open = ws.isEmpty() ? nullptr : GitEngineRegistry::instance()->findOpen(ws);
    const QString shown = desc.arg(Card::sanitize(name.trimmed()), Card::sanitize(email.trimmed()));
    ask(
        r, shown, QString(), QString(),
        [r, run, open = QPointer<GitEngine>(open)](Reply done) {
            if (open)
                run(open, false)(done);
            else
                run(transientEngine(QDir::homePath()), true)(done);
        },
        false);
}

// Refusal for a folder git_clone / git_init would write into.
QString folderRefusal(const QString &folder, bool mustExist) {
    if (!QDir::isAbsolutePath(QDir::fromNativeSeparators(folder)))
        return QStringLiteral("folder must be an absolute path");
    const QFileInfo fi(folder);
    if (mustExist && !fi.isDir())
        return QStringLiteral("not an existing folder: %1").arg(QDir::toNativeSeparators(folder));
    if (fi.exists() && !fi.isDir())
        return QStringLiteral("%1 is a file, not a folder").arg(QDir::toNativeSeparators(folder));
    if (!mustExist && fi.isDir() &&
        !QDir(folder).isEmpty(QDir::AllEntries | QDir::NoDotAndDotDot | QDir::Hidden))
        return QStringLiteral("%1 is not empty: clone into a new or empty folder")
            .arg(QDir::toNativeSeparators(folder));
    // The nearest folder that exists must be a sensible project place (not
    // the root, not $HOME itself, nothing under ~/.ssh, ~/.config, ...).
    QString probe = QDir::cleanPath(fi.absoluteFilePath());
    while (!QFileInfo(probe).isDir()) {
        const QString up = QFileInfo(probe).absolutePath();
        if (up == probe)
            break;
        probe = up;
    }
    const QString home = QFileInfo(QDir::homePath()).canonicalFilePath();
    const bool newChildOfHome = !fi.exists() && QFileInfo(probe).canonicalFilePath() == home;
    if (!newChildOfHome) {
        const QString why = McpBridge::workspaceFolderRefusal(probe);
        if (!why.isEmpty())
            return QStringLiteral("refusing %1 for git: %2")
                .arg(QDir::toNativeSeparators(folder), why);
    }
    const QString w = McpBridge::writeDestinationRefusal(fi.absoluteFilePath());
    if (!w.isEmpty())
        return w;
    return QString();
}

void verbClone(const R &r) {
    QString url, folder;
    QString err = checkKeys(r, {QStringLiteral("url"), QStringLiteral("folder")});
    if (err.isEmpty())
        err = argStr(r->a, "url", true, &url, 2048);
    if (err.isEmpty())
        err = urlRefusal(url);
    if (err.isEmpty())
        err = argStr(r->a, "folder", true, &folder, 4096);
    if (!err.isEmpty())
        return invalid(r, err);
    const QString why = folderRefusal(folder, false);
    if (!why.isEmpty())
        return fail(r, QLatin1String(GitErrorKind::Refused), why,
                    QStringLiteral("Ask the user for a new or empty folder inside their projects "
                                   "folder, then call git_clone again."));
    const QString abs = QDir::cleanPath(QFileInfo(folder).absoluteFilePath());
    const QString desc =
        McpBridge::tr("git clone %1 into %2 (network)").arg(shownUrl(url), shownPath(abs));
    ask(
        r, desc, QString(), QString(),
        [r, url, abs](Reply done) {
            GitEngine *e = transientEngine(abs);
            e->clone(url, abs, GitSource::Mcp, [r, e, done](const GitOutcome &o) {
                e->deleteLater();
                finish(r, o,
                       {{QStringLiteral("path"), o.data.value(QLatin1String("root"))},
                        {QStringLiteral("git_dir"), o.data.value(QLatin1String("git_dir"))}},
                       done);
            });
        },
        false);
}

void verbInit(const R &r) {
    QString folder;
    QString err = checkKeys(r, {QStringLiteral("folder")});
    if (err.isEmpty())
        err = argStr(r->a, "folder", true, &folder, 4096);
    if (!err.isEmpty())
        return invalid(r, err);
    const QString why = folderRefusal(folder, true);
    if (!why.isEmpty())
        return fail(r, QLatin1String(GitErrorKind::Refused), why,
                    QStringLiteral("Ask the user which project folder should keep versions."));
    const QString abs = QFileInfo(folder).canonicalFilePath();
    const QString desc =
        McpBridge::tr("git init in %1: start keeping versions of this folder").arg(shownPath(abs));
    ask(
        r, desc, QString(), QString(),
        [r, abs](Reply done) {
            GitEngine *e = transientEngine(abs);
            e->init(abs, GitSource::Mcp, [r, e, done](const GitOutcome &o) {
                e->deleteLater();
                finish(r, o,
                       {{QStringLiteral("path"), o.data.value(QLatin1String("root"))},
                        {QStringLiteral("git_dir"), o.data.value(QLatin1String("git_dir"))}},
                       done);
            });
        },
        false);
}

using Handler = void (*)(const R &);

const QHash<QString, Handler> &handlers() {
    static const QHash<QString, Handler> h = {
        {QStringLiteral("git_stage"), verbPaths},
        {QStringLiteral("git_unstage"), verbPaths},
        {QStringLiteral("git_discard"), verbPaths},
        {QStringLiteral("git_commit"), verbCommit},
        {QStringLiteral("git_branch_create"), verbBranchCreate},
        {QStringLiteral("git_checkout"), verbCheckout},
        {QStringLiteral("git_stash"), verbStash},
        {QStringLiteral("git_fetch"), verbFetch},
        {QStringLiteral("git_pull"), verbPull},
        {QStringLiteral("git_push"), verbPush},
        {QStringLiteral("git_activity"), verbActivity},
        {QStringLiteral("git_undo"), verbUndo},
        {QStringLiteral("git_history"), verbHistory},
        {QStringLiteral("git_repo_info"), verbRepoInfo},
        {QStringLiteral("git_rewrite_history"), verbRewrite},
        {QStringLiteral("git_merge"), verbMerge},
        {QStringLiteral("git_revert"), verbPickOrRevert},
        {QStringLiteral("git_cherry_pick"), verbPickOrRevert},
        {QStringLiteral("git_conflict"), verbConflict},
        {QStringLiteral("git_tag"), verbTag},
        {QStringLiteral("git_remote"), verbRemote},
        {QStringLiteral("git_remote_branch"), verbRemoteBranch},
        {QStringLiteral("git_branch_manage"), verbBranchManage},
        {QStringLiteral("git_reset"), verbReset},
        {QStringLiteral("git_set_identity"), verbIdentity},
        {QStringLiteral("git_clone"), verbClone},
        {QStringLiteral("git_init"), verbInit},
    };
    return h;
}

} // namespace

// ── McpGitVerbs ────────────────────────────────────────────────────────

bool McpGitVerbs::handles(const QString &verb) {
    return handlers().contains(verb);
}

void McpGitVerbs::cancelAll(McpBridge *bridge) {
    const QList<std::weak_ptr<Req>> list = running();
    running().clear();
    for (const std::weak_ptr<Req> &w : list) {
        const R r = w.lock();
        if (!r || r->b != bridge) {
            if (r && !r->answered)
                running().append(r);
            continue;
        }
        if (r->answered)
            continue;
        if (r->e)
            r->e->cancelRunning();
        fail(r, QLatin1String(GitErrorKind::Cancelled),
             QStringLiteral("%1 cancelled: Notepatra is closing").arg(r->verb),
             QStringLiteral("Open Notepatra again and check git_activity: the action may have "
                            "finished or stopped part-way."));
    }
}

void McpGitVerbs::run(McpBridge *bridge, QLocalSocket *client, int id, const QJsonObject &args,
                      const QString &verb) {
    // Forget requests that have answered.
    QList<std::weak_ptr<Req>> &list = running();
    for (int i = list.size() - 1; i >= 0; --i) {
        const R x = list.at(i).lock();
        if (!x || x->answered)
            list.removeAt(i);
    }
    auto r = std::make_shared<Req>();
    r->b = bridge;
    r->c = client;
    r->id = id;
    r->verb = verb;
    r->a = args;
    handlers().value(verb)(r);
}

void McpGitVerbs::reply(McpBridge *b, QLocalSocket *c, int id, const QJsonObject &result) {
    b->sendResult(c, id, result);
}

void McpGitVerbs::replyError(McpBridge *b, QLocalSocket *c, int id, const QString &message,
                             const QJsonObject &detail) {
    b->sendErrorDetail(c, id, message, detail);
}

void McpGitVerbs::ask(McpBridge *b, QLocalSocket *c, int id, const QString &verb,
                      const CardText &card, Exec exec) {
    McpBridge::CardOptions o;
    o.warning = card.warning;
    o.fullPreview = card.fullPreview;
    b->m_verb = verb; // the card's verb, also when this runs after an async query
    b->enqueueApprovalEx(c, id, card.description, card.preview, o, nullptr,
                         [exec](McpEditorHost::Done done) { exec(done); });
}

QString McpGitVerbs::workspaceRoot(McpBridge *b) {
    return b && b->m_host.workspaceRoot ? b->m_host.workspaceRoot() : QString();
}

QString McpGitVerbs::relPath(const QString &root, const QString &path, QString *err) {
    return McpBridge::gitRelPath(root, path, err);
}

void McpGitVerbs::refresh(McpBridge *b) {
    if (b && b->m_host.gitOp) {
        QString err;
        b->m_host.gitOp(QStringLiteral("refresh"), QJsonObject(), &err);
    }
}
