// SPDX-License-Identifier: GPL-3.0-or-later
// GitEngine: undo, history rewrite, continue/abort, and commands that ran
// outside the engine (the terminal).
#include "git_engine.h"
#include "git_engine_p.h"
#include "atomic_write.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QSet>

#include <algorithm>

using namespace GitEngineDetail;

namespace {

QStringList toStrings(const QJsonValue &v) {
    QStringList out;
    for (const QJsonValue &x : v.toArray())
        out << x.toString();
    return out;
}

QStringList nulSplit(const QByteArray &b) {
    QStringList out;
    for (const QByteArray &part : b.split('\0'))
        if (!part.isEmpty())
            out << QString::fromUtf8(part);
    return out;
}

QStringList outLines(const GitRunResult &r) {
    return r.outText().split(QLatin1Char('\n'), Qt::SkipEmptyParts);
}

QString abortVerb(const QString &state) {
    if (state == QLatin1String("merging"))
        return QStringLiteral("merge");
    if (state == QLatin1String("rebasing"))
        return QStringLiteral("rebase");
    if (state == QLatin1String("cherry-picking"))
        return QStringLiteral("cherry-pick");
    if (state == QLatin1String("reverting"))
        return QStringLiteral("revert");
    return QString();
}

// Before an undo touches files: keep what is there now.
// `overwrite`: the tree a following reset --hard / checkout -f writes.
void safetySnapshot(GitJobContext &ctx, GitOutcome &o, const QString &overwrite = QString()) {
    if (!ctx.hasLocalChanges())
        return;
    const GitWorkSnapshot s =
        ctx.snapshotBefore(o.entry.id, QStringLiteral("safety"), overwrite);
    if (!s.isNull())
        o.data[QStringLiteral("safety_snapshot")] = s.commit;
}

GitRunOptions netOptions() {
    GitRunOptions o;
    o.network = true;
    o.progress = true;
    o.timeoutMs = 120000;
    return o;
}

bool checkoutBack(GitJobContext &ctx, GitOutcome &o, const QString &ref, const QString &oid,
                  bool force) {
    QStringList args{QStringLiteral("checkout"), QStringLiteral("-q")};
    if (force)
        args << QStringLiteral("-f");
    if (ref.startsWith(QLatin1String("refs/heads/"))) {
        if (oid.isEmpty()) {
            fail(o, QLatin1String(GitErrorKind::Refused),
                 GitEngine::tr("The previous branch had no commits yet, so Notepatra can't switch "
                               "back to it."));
            return false;
        }
        args << ref.mid(11);
    } else {
        args << QStringLiteral("--detach") << oid;
    }
    args << QStringLiteral("--");
    const GitRunResult r = ctx.act(args);
    if (!r.ok)
        classify(r, GitEngine::tr("Switching back"), o);
    return r.ok;
}

// Moves the current branch back to `to` with reset --keep after the checks
// every local "move back" shares.
void resetKeepBack(GitJobContext &ctx, GitOutcome &o, const QString &to, const QString &expect,
                   const QString &branch, bool wasOnServer) {
    const QString head = ctx.revParse(QStringLiteral("HEAD"));
    if (head == to) {
        o.entry.explanation = GitEngine::tr("Already back at %1.").arg(shortOid(to));
        return;
    }
    if (!branch.isEmpty() && ctx.headBranch() != branch) {
        fail(o, QLatin1String(GitErrorKind::Refused),
             GitEngine::tr("Switch back to %1 first, then Undo.").arg(branch));
        return;
    }
    if (head != expect) {
        fail(o, QLatin1String(GitErrorKind::Refused),
             GitEngine::tr("The branch has moved since (newer commits). Undo the newer actions "
                           "first."));
        return;
    }
    if (!wasOnServer && ctx.isPushed(expect)) {
        fail(o, QLatin1String(GitErrorKind::Refused),
             GitEngine::tr("These commits are already on the server, so they can't be taken back "
                           "quietly. Use Revert instead."));
        o.data[QStringLiteral("suggest")] = QStringLiteral("revert");
        return;
    }
    safetySnapshot(ctx, o);
    ctx.protect(o.entry.id, QStringLiteral("tip"), head);
    // reset --keep resets the index of every path to `to`, so staged
    // changes elsewhere would be unstaged. It refuses when such a path also
    // differs between the commits, so those left are put back as they were.
    const QStringList staged =
        nulSplit(ctx.git({QStringLiteral("diff"), QStringLiteral("--cached"),
                          QStringLiteral("--no-renames"), QStringLiteral("--name-only"),
                          QStringLiteral("-z")})
                     .out);
    const QJsonArray stagedEntries = staged.isEmpty() ? QJsonArray() : ctx.indexEntries(staged);
    const GitRunResult r =
        ctx.act({QStringLiteral("reset"), QStringLiteral("-q"), QStringLiteral("--keep"), to});
    if (!r.ok) {
        classify(r, GitEngine::tr("Moving back"), o);
        return;
    }
    QString err;
    if (!staged.isEmpty() && !ctx.restoreIndexEntries(staged, stagedEntries, &err)) {
        fail(o, QLatin1String(GitErrorKind::Failed),
             GitEngine::tr("Moved back, but couldn't put your staged changes back: %1").arg(err));
        return;
    }
    o.entry.explanation =
        GitEngine::tr("Moved %1 back to %2. Uncommitted work was kept.")
            .arg(branch.isEmpty() ? QStringLiteral("HEAD") : branch, shortOid(to));
}

void configRestore(GitJobContext &ctx, GitOutcome &o, const QJsonObject &d) {
    const bool global = d.value(QLatin1String("global")).toBool();
    const QString scope = global ? QStringLiteral("--global") : QStringLiteral("--local");
    for (const QJsonValue &v : d.value(QLatin1String("items")).toArray()) {
        const QJsonObject it = v.toObject();
        const QString key = it.value(QLatin1String("key")).toString();
        ctx.act({QStringLiteral("config"), scope, QStringLiteral("--unset-all"), key});
        for (const QString &value : toStrings(it.value(QLatin1String("values")))) {
            const GitRunResult r =
                ctx.act({QStringLiteral("config"), scope, QStringLiteral("--add"), key, value});
            if (!r.ok) {
                classify(r, GitEngine::tr("Restoring settings"), o);
                return;
            }
        }
    }
    o.entry.explanation = GitEngine::tr("Put the previous settings back.");
}

// After undoing a rewrite: --autostash gave the uncommitted work back
// unstaged; the staging area before the rewrite comes back from its
// snapshot, unless something was staged since (that stays). The autostash
// stages the new files it gives back, so "nothing staged since" is known
// (`fresh`) when the rewrite was just aborted, or the staging is still
// exactly what the rewrite left.
void restoreStaging(GitJobContext &ctx, GitOutcome &o, const QJsonObject &d, bool fresh) {
    const GitWorkSnapshot snap =
        GitWorkSnapshot::fromJson(d.value(QLatin1String("snapshot")).toObject());
    if (snap.isNull() || snap.indexTree.isEmpty() ||
        ctx.revParse(QStringLiteral("HEAD")) != snap.head)
        return;
    if (fresh ? !ctx.git({QStringLiteral("ls-files"), QStringLiteral("-u")}).out.isEmpty()
              : !ctx.git({QStringLiteral("diff"), QStringLiteral("--cached"),
                          QStringLiteral("--quiet")})
                     .ok)
        return;
    const GitRunResult r = ctx.act({QStringLiteral("read-tree"), snap.indexTree});
    if (!r.ok) {
        classify(r, GitEngine::tr("Putting the staged changes back"), o);
        return;
    }
    if (!fresh)
        return;
    // The autostash comes back git's own way: a local change equal to the
    // new history's version was taken in by it (moving back deletes a new
    // file), and a file staged as new but deleted on disk is written back.
    // Where a file is now as git left it (the commit's version, the staged
    // one, or gone), the copy's version (or its absence) comes back.
    GitRunOptions lit;
    lit.literal = true;
    QSet<QString> paths;
    auto changed = [&](const QString &a, const QString &b) {
        for (const QString &p :
             nulSplit(ctx.git({QStringLiteral("diff"), QStringLiteral("--name-only"),
                               QStringLiteral("-z"), QStringLiteral("--no-renames"), a, b,
                               QStringLiteral("--")})
                          .out))
            paths.insert(p);
    };
    changed(QStringLiteral("HEAD"), snap.commit);
    changed(QStringLiteral("HEAD"), snap.indexTree);
    changed(snap.indexTree, snap.commit);
    QStringList sorted(paths.begin(), paths.end());
    std::sort(sorted.begin(), sorted.end());
    QStringList back;
    for (const QString &p : sorted) {
        const QFileInfo fi(QDir(ctx.root()).filePath(p));
        if (fi.isSymLink() || fi.isDir())
            continue; // a link or a folder there: leave it
        const QString now =
            fi.isFile() ? ctx.git({QStringLiteral("hash-object"), QStringLiteral("--"), p}, lit)
                              .outText()
                              .trimmed()
                        : QString();
        if (now == ctx.revParse(snap.commit + QStringLiteral(":") + p))
            continue;
        if (now.isEmpty() || now == ctx.revParse(QStringLiteral("HEAD:") + p) ||
            now == ctx.revParse(snap.indexTree + QStringLiteral(":") + p))
            back << p;
    }
    QString err;
    if (!back.isEmpty() && !ctx.restoreSnapshot(snap, back, &err))
        fail(o, QLatin1String(GitErrorKind::Failed),
             GitEngine::tr("History is back, but some of your changes couldn't be put back "
                           "from the safety copy (%1): %2")
                 .arg(shortOid(snap.commit), err));
}

// After a rebase step: an "edit" stop that is a split unstages the commit.
void afterRebaseStep(GitJobContext &ctx, GitOutcome &o) {
    if (ctx.state() != QLatin1String("rebasing"))
        return;
    o.entry.leftState = QStringLiteral("rebasing");
    const GitStatus st = ctx.status();
    if (!st.conflicts().isEmpty()) {
        o.ok = false;
        o.errorKind = QLatin1String(GitErrorKind::Conflict);
        o.message = GitEngine::tr("%n file(s) have conflicts. Fix them, mark them resolved, "
                                  "then Continue. Or Abort / Undo to go back.",
                                  nullptr, st.conflicts().size());
        return;
    }
    QFile done(QDir(ctx.gitDir()).filePath(QStringLiteral("rebase-merge/done")));
    QString last;
    if (done.open(QIODevice::ReadOnly)) {
        const QStringList l =
            QString::fromUtf8(done.readAll()).split(QLatin1Char('\n'), Qt::SkipEmptyParts);
        if (!l.isEmpty())
            last = l.last();
    }
    QFile marker(QDir(ctx.gitDir()).filePath(QStringLiteral("notepatra/rewrite/split-done")));
    const QString stopped = last.section(QLatin1Char(' '), 1, 1);
    QString already;
    if (marker.open(QIODevice::ReadOnly))
        already = QString::fromUtf8(marker.readAll()).trimmed();
    marker.close();
    if (last.startsWith(QLatin1String("edit ")) && already != stopped) {
        // -N: files the commit added stay known to the index (intent to add),
        // so Abort and Undo can still reset over them.
        ctx.act({QStringLiteral("reset"), QStringLiteral("-q"), QStringLiteral("-N"),
                 QStringLiteral("HEAD~1")});
        NpAtomic::writeFileNoFollow(marker.fileName(), stopped.toUtf8());
        o.message = GitEngine::tr("Stopped at %1 so you can split it: its changes are now "
                                  "unstaged. Stage and commit them in parts, then Continue.")
                        .arg(shortOid(stopped));
        o.entry.explanation = o.message;
        return;
    }
    o.ok = false;
    o.errorKind = QLatin1String(GitErrorKind::InProgress);
    o.message = GitEngine::tr("The rewrite is paused. Continue when ready, or Abort.");
    const QString said = ctx.commands.isEmpty() ? QString() : ctx.commands.last().output.trimmed();
    if (!said.isEmpty())
        o.message += QStringLiteral("\n\n") + GitEngine::tr("Git said: %1").arg(said.right(1500));
}

} // namespace

// ── Undo ───────────────────────────────────────────────────────────────

void GitEngine::undo(const QString &entryId, const QString &optionIn, bool confirm, GitSource src,
                     Done done) {
    GitOutcome refuse;
    const GitActivityEntry *found = m_log.find(entryId);
    QString option = optionIn;
    if (!found) {
        fail(refuse, QLatin1String(GitErrorKind::NotFound),
             tr("That activity entry no longer exists."));
    } else if (found->undone) {
        fail(refuse, QLatin1String(GitErrorKind::Refused), tr("This was already undone."));
    } else if (found->undoKind.isEmpty()) {
        fail(refuse, QLatin1String(GitErrorKind::Refused), found->undoUnavailable);
    } else if (!found->undoOptions.isEmpty()) {
        if (option.isEmpty() && found->undoOptions.size() == 1)
            option = found->undoOptions.first().id;
        const GitUndoOption *opt = nullptr;
        QStringList ids;
        QJsonArray opts;
        for (const GitUndoOption &u : found->undoOptions) {
            ids << u.id;
            opts.append(u.toJson());
            if (u.id == option)
                opt = &u;
        }
        if (!opt) {
            fail(refuse, QLatin1String(GitErrorKind::NeedsConfirm),
                 tr("Choose how to undo this: %1.").arg(ids.join(QStringLiteral(", "))));
            refuse.data[QStringLiteral("options")] = opts;
        } else if (opt->requiresConfirm && !confirm) {
            fail(refuse, QLatin1String(GitErrorKind::NeedsConfirm),
                 tr("%1: %2 Confirm to go ahead.").arg(opt->label, opt->detail));
            refuse.data[QStringLiteral("options")] = opts;
        }
    }
    if (!refuse.errorKind.isEmpty()) {
        QMetaObject::invokeMethod(
            this,
            [this, refuse, done]() {
                emit actionFinished(refuse);
                if (done)
                    done(refuse);
            },
            Qt::QueuedConnection);
        return;
    }
    const GitActivityEntry e = *found;
    auto undoBody =
        [e, option](GitJobContext &ctx, GitOutcome &o) {
            o.entry.undoes = e.id;
            o.entry.undoUnavailable =
                tr("An undo can't be undone from here; do the action again if you need it.");
            const QJsonObject d = e.undoData;
            const QString kind = e.undoKind;
            auto s = [&d](const char *k) { return d.value(QLatin1String(k)).toString(); };

            if (kind == QLatin1String("commit")) {
                const QString oid = s("oid"), parent = s("parent"), branch = s("branch");
                const bool amend = d.value(QLatin1String("amend")).toBool();
                if (ctx.revParse(QStringLiteral("HEAD")) != oid) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("The branch has moved since this commit. Undo the newer actions "
                            "first."));
                    return;
                }
                if (ctx.headBranch() != branch) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("Switch back to %1 first, then Undo.").arg(branch));
                    return;
                }
                if (!amend && ctx.isPushed(oid)) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("This commit is already on the server, so it can't be taken back "
                            "quietly. Use Revert to undo it with a new commit."));
                    o.data[QStringLiteral("suggest")] = QStringLiteral("revert");
                    return;
                }
                ctx.protect(o.entry.id, QStringLiteral("tip"), oid);
                const GitRunResult r =
                    parent.isEmpty() ? ctx.act({QStringLiteral("update-ref"), QStringLiteral("-d"),
                                                QStringLiteral("refs/heads/") + branch, oid})
                                     : ctx.act({QStringLiteral("reset"), QStringLiteral("-q"),
                                                QStringLiteral("--soft"), parent});
                if (!r.ok) {
                    classify(r, tr("Undo commit"), o);
                    return;
                }
                o.entry.explanation = tr("Took the commit back. Its changes are staged, so "
                                         "nothing is lost.");
            } else if (kind == QLatin1String("reset_keep")) {
                const QString abort = s("abort");
                // An earlier Undo of a restore got the branch back to where it
                // started, then stopped before the staging (another git took
                // the index lock): finish that.
                const QString headNow = ctx.revParse(QStringLiteral("HEAD"));
                if (abort.isEmpty() && !s("start").isEmpty() && s("start") != s("to") &&
                    headNow == s("start") && headNow != s("expect")) {
                    if (!s("index_before").isEmpty() &&
                        ctx.git({QStringLiteral("diff-index"), QStringLiteral("--cached"),
                                 QStringLiteral("--quiet"), s("to"), QStringLiteral("--")})
                            .ok) {
                        const GitRunResult r =
                            ctx.act({QStringLiteral("read-tree"), s("index_before")});
                        if (!r.ok) {
                            classify(r, tr("Putting the staging back"), o);
                            return;
                        }
                    }
                    o.entry.explanation = tr("Your files, staging and branch are back as they "
                                             "were before the restore.");
                    return;
                }
                if (!abort.isEmpty() && ctx.state() == abort) {
                    if (!s("op_head").isEmpty() && ctx.operationHead() != s("op_head")) {
                        fail(o, QLatin1String(GitErrorKind::Refused),
                             tr("Another %1 is in progress now, not the one this entry started. "
                                "Finish or abort it first.")
                                 .arg(abort));
                        return;
                    }
                    // The abort throws away conflict edits: keep a copy first.
                    safetySnapshot(ctx, o);
                    const GitRunResult r = ctx.act({abortVerb(abort), QStringLiteral("--abort")});
                    if (!r.ok) {
                        classify(r, tr("Abort"), o);
                        return;
                    }
                }
                const bool stagedSince =
                    !ctx.git({QStringLiteral("diff"), QStringLiteral("--cached"),
                              QStringLiteral("--quiet")})
                         .ok;
                resetKeepBack(ctx, o, s("to"), s("expect"), s("branch"),
                              d.value(QLatin1String("was_on_server")).toBool());
                // Restore version saved the work as a commit first: back off it
                // too, so files, staging and branch are exactly as before.
                if (o.ok && d.contains(QLatin1String("start")) && s("start") != s("to") &&
                    ctx.revParse(QStringLiteral("HEAD")) == s("to")) {
                    GitRunResult r =
                        s("start").isEmpty()
                            ? ctx.act({QStringLiteral("update-ref"), QStringLiteral("-d"),
                                       QStringLiteral("refs/heads/") + s("branch"), s("to")})
                            : ctx.act({QStringLiteral("reset"), QStringLiteral("-q"),
                                       QStringLiteral("--soft"), s("start")});
                    if (r.ok && !stagedSince && !s("index_before").isEmpty())
                        r = ctx.act({QStringLiteral("read-tree"), s("index_before")});
                    if (!r.ok) {
                        classify(r, tr("Going back before the saved version"), o);
                        return;
                    }
                    o.entry.explanation =
                        tr("Your files, staging and branch are back as they were before the "
                           "restore.");
                }
            } else if (kind == QLatin1String("rewrite")) {
                const QString backup = s("backup");
                if (ctx.state() == QLatin1String("rebasing")) {
                    if (ctx.operationHead() != backup) {
                        fail(o, QLatin1String(GitErrorKind::Refused),
                             tr("Another rebase is in progress now, not this rewrite. Finish or "
                                "abort it first."));
                        return;
                    }
                    safetySnapshot(ctx, o);
                    const GitRunResult r =
                        ctx.act({QStringLiteral("rebase"), QStringLiteral("--abort")});
                    if (!r.ok) {
                        classify(r, tr("Abort the rewrite"), o);
                        return;
                    }
                    if (ctx.revParse(QStringLiteral("HEAD")) == backup) {
                        restoreStaging(ctx, o, d, true);
                        if (o.ok)
                            o.entry.explanation = tr("Stopped the rewrite; history is as before.");
                        return;
                    }
                }
                const bool untouched =
                    !s("index_after").isEmpty() &&
                    ctx.git({QStringLiteral("write-tree")}).outText().trimmed() == s("index_after");
                resetKeepBack(ctx, o, backup, s("new_tip"), s("branch"),
                              d.value(QLatin1String("was_on_server")).toBool());
                if (o.ok)
                    restoreStaging(ctx, o, d, untouched);
                if (o.ok)
                    o.entry.explanation = tr("History is back as it was before the rewrite (%1).")
                                              .arg(shortOid(backup));
            } else if (kind == QLatin1String("checkout")) {
                const GitWorkSnapshot snap =
                    GitWorkSnapshot::fromJson(d.value(QLatin1String("snapshot")).toObject());
                if (!snap.isNull())
                    safetySnapshot(ctx, o, s("to_oid"));
                if (!checkoutBack(ctx, o, s("to_ref"), s("to_oid"), !snap.isNull()))
                    return;
                QString err;
                if (!snap.isNull() && !ctx.restoreSnapshot(snap, {}, &err)) {
                    fail(o, QLatin1String(GitErrorKind::Failed),
                         tr("Switched back, but couldn't restore your changes: %1").arg(err));
                    return;
                }
                // Local changes the switch had taken in (they matched the
                // other version): switching back dropped them; they come back
                // from their copy, where the file is as the commit has it.
                const GitWorkSnapshot carried =
                    GitWorkSnapshot::fromJson(d.value(QLatin1String("carried")).toObject());
                QStringList back;
                if (snap.isNull() && !carried.isNull()) {
                    GitRunOptions lit;
                    lit.literal = true;
                    // Only where nothing changed since: the staging is the
                    // commit's, and the file is the commit's, gone, or the copy's.
                    for (const QJsonValue &v : d.value(QLatin1String("carried_paths")).toArray()) {
                        const QString p = v.toString();
                        if (!ctx.git({QStringLiteral("diff"), QStringLiteral("--cached"),
                                      QStringLiteral("--quiet"), QStringLiteral("HEAD"),
                                      QStringLiteral("--"), p},
                                     lit)
                                 .ok)
                            continue;
                        const QFileInfo fi(QDir(ctx.root()).filePath(p));
                        const bool asCommitted =
                            ctx.git({QStringLiteral("diff"), QStringLiteral("--quiet"),
                                     QStringLiteral("--"), p},
                                    lit)
                                .ok &&
                            ctx.git({QStringLiteral("ls-files"), QStringLiteral("-o"),
                                     QStringLiteral("--exclude-standard"), QStringLiteral("--"), p},
                                    lit)
                                .out.isEmpty();
                        const bool asCopy =
                            fi.isFile() &&
                            ctx.git({QStringLiteral("hash-object"), QStringLiteral("--"), p}, lit)
                                    .outText()
                                    .trimmed() ==
                                ctx.revParse(carried.commit + QStringLiteral(":") + p);
                        if (!fi.exists() || asCommitted || asCopy)
                            back << p;
                    }
                }
                if (!back.isEmpty() && !ctx.restoreSnapshot(carried, back, &err)) {
                    fail(o, QLatin1String(GitErrorKind::Failed),
                         tr("Switched back, but couldn't restore your changes: %1").arg(err));
                    return;
                }
                o.entry.explanation = tr("Switched back.");
            } else if (kind == QLatin1String("branch_create")) {
                const QString name = s("name"), oid = s("oid");
                // Refuse before switching back, so a refusal changes nothing.
                const QString cur = ctx.revParse(QStringLiteral("refs/heads/") + name);
                if (!cur.isEmpty() && cur != oid) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("Branch %1 has new commits since; delete it yourself if you mean "
                            "to.")
                             .arg(name));
                    return;
                }
                if (d.value(QLatin1String("switched")).toBool() && ctx.headBranch() == name &&
                    !checkoutBack(ctx, o, s("prev_ref"), s("prev_oid"), false))
                    return;
                if (cur.isEmpty()) {
                    o.entry.explanation = tr("Branch %1 is already gone.").arg(name);
                    return;
                }
                ctx.protect(o.entry.id, QStringLiteral("branch"), cur);
                const GitRunResult r =
                    ctx.act({QStringLiteral("branch"), QStringLiteral("-D"), name});
                if (!r.ok) {
                    classify(r, tr("Deleting branch %1").arg(name), o);
                    return;
                }
                o.entry.explanation = tr("Deleted branch %1 again.").arg(name);
            } else if (kind == QLatin1String("branch_rename")) {
                const GitRunResult r =
                    ctx.act({QStringLiteral("branch"), QStringLiteral("-m"), s("to"), s("from")});
                if (!r.ok) {
                    classify(r, tr("Renaming back"), o);
                    return;
                }
                o.entry.explanation = tr("Branch is called %1 again.").arg(s("from"));
            } else if (kind == QLatin1String("branch_delete")) {
                const QString name = s("name");
                const GitRunResult r =
                    ctx.act({QStringLiteral("update-ref"), QStringLiteral("refs/heads/") + name,
                             s("oid"), QString()});
                if (!r.ok) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("A branch named %1 exists again, so it wasn't replaced.").arg(name));
                    return;
                }
                if (!s("remote").isEmpty()) {
                    ctx.act({QStringLiteral("config"), QStringLiteral("branch.%1.remote").arg(name),
                             s("remote")});
                    ctx.act({QStringLiteral("config"), QStringLiteral("branch.%1.merge").arg(name),
                             s("merge")});
                }
                o.entry.explanation = tr("Branch %1 is back at %2.").arg(name, shortOid(s("oid")));
            } else if (kind == QLatin1String("config_restore")) {
                configRestore(ctx, o, d);
            } else if (kind == QLatin1String("index_restore")) {
                QString err;
                // What was staged since stays recoverable too.
                ctx.keepEntries(o.entry.id, QStringLiteral("index"),
                                ctx.indexEntries(toStrings(d.value(QLatin1String("paths")))));
                if (!ctx.restoreIndexEntries(toStrings(d.value(QLatin1String("paths"))),
                                             d.value(QLatin1String("entries")).toArray(), &err)) {
                    fail(o, QLatin1String(GitErrorKind::Failed),
                         tr("Couldn't restore the staging area: %1").arg(err));
                    return;
                }
                o.entry.explanation = tr("The staging area is back as it was.");
            } else if (kind == QLatin1String("snapshot_paths") ||
                       kind == QLatin1String("snapshot_all")) {
                const GitWorkSnapshot snap =
                    GitWorkSnapshot::fromJson(d.value(QLatin1String("snapshot")).toObject());
                const QStringList paths = toStrings(d.value(QLatin1String("paths")));
                if (paths.isEmpty() && ctx.revParse(QStringLiteral("HEAD")) != snap.head) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("The branch has moved since. Switch back to the commit you were on "
                            "(%1) first.")
                             .arg(shortOid(snap.head)));
                    return;
                }
                if (paths.isEmpty()) {
                    safetySnapshot(ctx, o);
                } else {
                    QString snapErr;
                    const GitWorkSnapshot now =
                        ctx.snapshot(o.entry.id, QStringLiteral("safety"), paths, &snapErr);
                    if (now.isNull() && !snapErr.isEmpty()) {
                        fail(o, QLatin1String(GitErrorKind::Failed),
                             tr("Couldn't save a safety copy first, so nothing changed: %1")
                                 .arg(snapErr));
                        return;
                    }
                    if (!now.isNull())
                        o.data[QStringLiteral("safety_snapshot")] = now.commit;
                }
                QString err;
                if (!ctx.restoreSnapshot(snap, paths, &err)) {
                    fail(o, QLatin1String(GitErrorKind::Failed),
                         tr("Couldn't restore the files: %1").arg(err));
                    return;
                }
                o.entry.explanation = tr("Brought the discarded changes back.");
            } else if (kind == QLatin1String("reset")) {
                const QString mode = s("mode"), prev = s("prev");
                const GitWorkSnapshot work =
                    GitWorkSnapshot::fromJson(d.value(QLatin1String("snapshot")).toObject());
                const QString headNow = ctx.revParse(QStringLiteral("HEAD"));
                // An earlier Undo moved the branch back, then stopped (another
                // git took the index lock): carry on from there.
                const bool resumed =
                    headNow != s("after") && headNow == prev &&
                    ((mode == QLatin1String("hard") && !work.isNull()) ||
                     (mode == QLatin1String("mixed") && !s("index_tree").isEmpty()));
                if (headNow != s("after") && !resumed) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("The branch has moved since. Undo the newer actions first."));
                    return;
                }
                if (mode == QLatin1String("hard"))
                    safetySnapshot(ctx, o, prev);
                // The staging the mixed reset left is replaced: keep what is
                // staged now (it may be nowhere else).
                if (mode == QLatin1String("mixed") && !s("index_tree").isEmpty()) {
                    const GitRunResult wt = ctx.git({QStringLiteral("write-tree")});
                    if (wt.ok)
                        ctx.keepTree(o.entry.id, QStringLiteral("index"), wt.outText().trimmed());
                    else
                        ctx.keepEntries(o.entry.id, QStringLiteral("index"), ctx.indexEntries({}));
                }
                GitRunResult r;
                r.ok = true;
                if (!resumed)
                    r = ctx.act({QStringLiteral("reset"), QStringLiteral("-q"),
                                 mode == QLatin1String("hard") ? QStringLiteral("--hard")
                                                               : QStringLiteral("--soft"),
                                 prev});
                if (r.ok && mode == QLatin1String("mixed") && !s("index_tree").isEmpty())
                    r = ctx.act({QStringLiteral("read-tree"), s("index_tree")});
                if (!r.ok) {
                    classify(r, tr("Undo reset"), o);
                    return;
                }
                const GitWorkSnapshot &snap = work;
                QString err;
                if (!snap.isNull() && !ctx.restoreSnapshot(snap, {}, &err)) {
                    fail(o, QLatin1String(GitErrorKind::Failed),
                         tr("Moved back, but couldn't restore your changes: %1").arg(err));
                    return;
                }
                o.entry.explanation = tr("The branch is back at %1.").arg(shortOid(prev));
            } else if (kind == QLatin1String("stash_push")) {
                const QStringList list =
                    outLines(ctx.git({QStringLiteral("stash"), QStringLiteral("list"),
                                      QStringLiteral("--format=%H")}));
                const int idx = list.indexOf(s("oid"));
                // Gone from the list (git stash clear, reflog expire): the
                // copy Notepatra kept is applied instead.
                const bool listed = idx >= 0;
                if (!listed && ctx.revParse(s("oid") + QStringLiteral("^{commit}")).isEmpty()) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("That stash is gone, so there is nothing to bring back."));
                    return;
                }
                // What is here now; a pop that fails half-way is rolled back to it.
                QString snapErr;
                const GitWorkSnapshot here =
                    ctx.snapshot(o.entry.id, QStringLiteral("safety"), {}, &snapErr);
                if (here.isNull() && !snapErr.isEmpty()) {
                    fail(o, QLatin1String(GitErrorKind::Failed),
                         tr("Couldn't save a safety copy first, so nothing changed: %1")
                             .arg(snapErr));
                    return;
                }
                if (!here.isNull())
                    o.data[QStringLiteral("safety_snapshot")] = here.commit;
                const QString ref = listed ? QStringLiteral("stash@{%1}").arg(idx) : s("oid");
                const QString verb = listed ? QStringLiteral("pop") : QStringLiteral("apply");
                // The stash (its staged part too) stays reachable after the pop.
                ctx.protect(o.entry.id, QStringLiteral("stash"), s("oid"));
                GitRunResult r =
                    ctx.act({QStringLiteral("stash"), verb, QStringLiteral("--index"), ref});
                bool unstaged = false;
                if (!r.ok && ctx.status().conflicts().isEmpty() &&
                    (!listed || outLines(ctx.git({QStringLiteral("stash"), QStringLiteral("list"),
                                                  QStringLiteral("--format=%H")}))
                                    .contains(s("oid")))) {
                    r = ctx.act({QStringLiteral("stash"), verb, ref});
                    unstaged = r.ok;
                }
                if (!r.ok) {
                    classify(r, tr("Bringing the stash back"), o);
                    // A failed pop can leave conflicts or half the changes in the
                    // files; the stash itself stays. Put the files back as they were.
                    const QString headNow = ctx.revParse(QStringLiteral("HEAD"));
                    const GitWorkSnapshot back =
                        !here.isNull()
                            ? here
                            : GitWorkSnapshot{headNow,
                                              ctx.revParse(headNow + QStringLiteral("^{tree}")),
                                              headNow};
                    QString err;
                    if (!headNow.isEmpty() && ctx.restoreSnapshot(back, {}, &err))
                        o.message += QLatin1Char('\n') +
                                     tr("Your files were left as they were; the stash is still "
                                        "there.");
                    else
                        o.message += QLatin1Char('\n') +
                                     tr("Your files could not be put back (%1); the safety copy "
                                        "has them.")
                                         .arg(err);
                    return;
                }
                // The pop of the only listed entry deleted refs/stash, which
                // also held a stash git had stopped listing: it stays.
                const QString before = s("stash_before");
                if (listed && !before.isEmpty() &&
                    ctx.revParse(QStringLiteral("refs/stash")).isEmpty() &&
                    !ctx.revParse(before + QStringLiteral("^{commit}")).isEmpty())
                    ctx.act({QStringLiteral("update-ref"), QStringLiteral("refs/stash"), before,
                             QString()});
                o.entry.explanation =
                    unstaged ? tr("Your stashed changes are back in your files, but not staged: "
                                  "what was staged no longer fits. A copy of the stash is kept "
                                  "(%1).")
                                   .arg(shortOid(s("oid")))
                             : tr("Your stashed changes are back in your files.");
                if (!listed)
                    o.entry.explanation +=
                        QLatin1Char(' ') +
                        tr("The stash had been removed from the list outside Notepatra; it was "
                           "brought back from the copy Notepatra keeps.");
            } else if (kind == QLatin1String("stash_pop")) {
                const QString head = s("head");
                if (ctx.revParse(QStringLiteral("HEAD")) != head) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("The branch has moved since. Undo the newer actions first."));
                    return;
                }
                safetySnapshot(ctx, o);
                if (d.value(QLatin1String("dropped")).toBool()) {
                    const GitRunResult r =
                        ctx.act({QStringLiteral("stash"), QStringLiteral("store"),
                                 QStringLiteral("-m"), s("message"), s("oid")});
                    if (!r.ok) {
                        classify(r, tr("Putting the stash back"), o);
                        return;
                    }
                }
                GitWorkSnapshot snap =
                    GitWorkSnapshot::fromJson(d.value(QLatin1String("snapshot")).toObject());
                if (snap.isNull()) // the files were clean: back to HEAD
                    snap =
                        GitWorkSnapshot{head, ctx.revParse(head + QStringLiteral("^{tree}")), head};
                QString err;
                if (!ctx.restoreSnapshot(snap, {}, &err)) {
                    fail(o, QLatin1String(GitErrorKind::Failed),
                         tr("Couldn't restore the files: %1").arg(err));
                    // The stash goes out of the list again, so a failed undo
                    // changes nothing (the files still have the changes).
                    if (d.value(QLatin1String("dropped")).toBool() &&
                        ctx.revParse(QStringLiteral("refs/stash")) == s("oid"))
                        ctx.act({QStringLiteral("stash"), QStringLiteral("drop"),
                                 QStringLiteral("-q"), QStringLiteral("stash@{0}")});
                    return;
                }
                o.entry.explanation = tr("The changes are back in the stash and your files are "
                                         "as before.");
            } else if (kind == QLatin1String("stash_drop")) {
                const GitRunResult r = ctx.act({QStringLiteral("stash"), QStringLiteral("store"),
                                                QStringLiteral("-m"), s("message"), s("oid")});
                if (!r.ok) {
                    classify(r, tr("Putting the stash back"), o);
                    return;
                }
                o.entry.explanation = tr("The stash is back (at the top of the list).");
            } else if (kind == QLatin1String("unresolve")) {
                // Conflict stages only exist while the operation is open; after
                // it was committed or aborted they would come back orphaned.
                if (ctx.state().isEmpty()) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("The merge (or rebase, cherry-pick, revert) is finished, so the "
                            "conflict can't come back."));
                    return;
                }
                GitRunOptions lit;
                lit.literal = true;
                const QStringList paths = toStrings(d.value(QLatin1String("paths")));
                const GitWorkSnapshot snap =
                    GitWorkSnapshot::fromJson(d.value(QLatin1String("snapshot")).toObject());
                const bool keepFiles = d.value(QLatin1String("keep_files")).toBool();
                if (!keepFiles) {
                    const GitWorkSnapshot now =
                        ctx.snapshot(o.entry.id, QStringLiteral("safety"), paths);
                    if (!now.isNull())
                        o.data[QStringLiteral("safety_snapshot")] = now.commit;
                }
                GitRunResult r = ctx.act(QStringList{QStringLiteral("update-index"),
                                                     QStringLiteral("--unresolve"),
                                                     QStringLiteral("--")} +
                                             paths,
                                         lit);
                if (r.ok && !keepFiles && !snap.isNull()) {
                    // The file as it was before "keep ours/theirs" (worktree only:
                    // the index keeps the conflict stages).
                    const QStringList had = nulSplit(
                        ctx.git(QStringList{QStringLiteral("ls-tree"), QStringLiteral("-r"),
                                            QStringLiteral("-z"), QStringLiteral("--name-only"),
                                            QStringLiteral("--full-tree"), snap.commit,
                                            QStringLiteral("--")} +
                                    paths,
                                lit)
                            .out);
                    if (!had.isEmpty())
                        r = ctx.act(QStringList{QStringLiteral("restore"),
                                                QStringLiteral("--source=") + snap.commit,
                                                QStringLiteral("--worktree"),
                                                QStringLiteral("--")} +
                                        had,
                                    lit);
                    for (const QString &p : paths)
                        if (!had.contains(p))
                            QFile::remove(QDir(ctx.root()).filePath(p));
                } else if (r.ok && !keepFiles) {
                    r = ctx.act(QStringList{QStringLiteral("checkout"), QStringLiteral("-m"),
                                            QStringLiteral("--")} +
                                    paths,
                                lit);
                }
                if (!r.ok) {
                    classify(r, tr("Putting the conflict back"), o);
                    return;
                }
                o.entry.explanation =
                    keepFiles ? tr("Marked as conflicted again; the files are as you left them.")
                              : tr("The conflict is back, with the file as it was before.");
            } else if (kind == QLatin1String("tag_create")) {
                const QString name = s("name");
                if (ctx.revParse(QStringLiteral("refs/tags/") + name) != s("oid")) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("Tag %1 has changed since; it was left alone.").arg(name));
                    return;
                }
                const GitRunResult r = ctx.act({QStringLiteral("tag"), QStringLiteral("-d"), name});
                if (!r.ok) {
                    classify(r, tr("Deleting tag %1").arg(name), o);
                    return;
                }
                o.entry.explanation = tr("Deleted tag %1 again.").arg(name);
            } else if (kind == QLatin1String("tag_delete")) {
                const QString name = s("name");
                const GitRunResult r =
                    ctx.act({QStringLiteral("update-ref"), QStringLiteral("refs/tags/") + name,
                             s("oid"), QString()});
                if (!r.ok) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("A tag named %1 exists again, so it wasn't replaced.").arg(name));
                    return;
                }
                o.entry.explanation = tr("Tag %1 is back.").arg(name);
            } else if (kind == QLatin1String("tag_push")) {
                const GitRunResult r =
                    ctx.act({QStringLiteral("push"), QStringLiteral("--porcelain"), s("remote"),
                             QStringLiteral(":refs/tags/") + s("name")},
                            netOptions());
                if (!r.ok) {
                    classify(r, tr("Deleting the tag from the server"), o);
                    return;
                }
                o.entry.explanation = tr("Deleted tag %1 from %2.").arg(s("name"), s("remote"));
            } else if (kind == QLatin1String("remote_add")) {
                const GitRunResult r =
                    ctx.act({QStringLiteral("remote"), QStringLiteral("remove"), s("name")});
                if (!r.ok) {
                    classify(r, tr("Removing server %1").arg(s("name")), o);
                    return;
                }
                o.entry.explanation = tr("Server %1 is removed again.").arg(s("name"));
            } else if (kind == QLatin1String("remote_remove")) {
                const QString name = s("name");
                if (outLines(ctx.git({QStringLiteral("remote")})).contains(name)) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("A server named %1 exists again, so it was left alone.").arg(name));
                    return;
                }
                for (const QJsonValue &v : d.value(QLatin1String("config")).toArray()) {
                    const QJsonObject c = v.toObject();
                    const GitRunResult r =
                        ctx.act({QStringLiteral("config"), QStringLiteral("--local"),
                                 QStringLiteral("--add"), c.value(QLatin1String("key")).toString(),
                                 c.value(QLatin1String("value")).toString()});
                    if (!r.ok) {
                        classify(r, tr("Adding server %1 back").arg(name), o);
                        return;
                    }
                }
                for (const QJsonValue &v : d.value(QLatin1String("links")).toArray()) {
                    const QJsonObject l = v.toObject();
                    const QString b = l.value(QLatin1String("branch")).toString();
                    ctx.act({QStringLiteral("config"), QStringLiteral("branch.%1.remote").arg(b),
                             name});
                    if (!l.value(QLatin1String("merge")).toString().isEmpty())
                        ctx.act({QStringLiteral("config"), QStringLiteral("branch.%1.merge").arg(b),
                                 l.value(QLatin1String("merge")).toString()});
                }
                QByteArray in;
                QList<QPair<QString, QString>> syms;
                for (const QJsonValue &v : d.value(QLatin1String("tracking")).toArray()) {
                    const QJsonObject t = v.toObject();
                    const QString ref = t.value(QLatin1String("ref")).toString();
                    const QString sym = t.value(QLatin1String("symref")).toString();
                    if (!sym.isEmpty()) {
                        syms.append({ref, sym});
                        continue;
                    }
                    in += QStringLiteral("create %1 %2\n")
                              .arg(ref, t.value(QLatin1String("oid")).toString())
                              .toUtf8();
                }
                if (!in.isEmpty()) {
                    GitRunOptions io;
                    io.input = in;
                    ctx.act({QStringLiteral("update-ref"), QStringLiteral("--stdin")}, io);
                }
                for (const auto &sr : syms)
                    ctx.act({QStringLiteral("symbolic-ref"), sr.first, sr.second});
                o.entry.explanation = tr("Server %1 is back with its settings.").arg(name);
            } else if (kind == QLatin1String("remote_rename")) {
                const GitRunResult r = ctx.act(
                    {QStringLiteral("remote"), QStringLiteral("rename"), s("to"), s("from")});
                if (!r.ok) {
                    classify(r, tr("Renaming the server back"), o);
                    return;
                }
                o.entry.explanation = tr("Server is called %1 again.").arg(s("from"));
            } else if (kind == QLatin1String("remote_set_url")) {
                const GitRunResult r = ctx.act(
                    {QStringLiteral("remote"), QStringLiteral("set-url"), s("name"), s("url")});
                if (!r.ok) {
                    classify(r, tr("Restoring the address"), o);
                    return;
                }
                o.entry.explanation = tr("%1 points to %2 again.").arg(s("name"), s("url"));
            } else if (kind == QLatin1String("remote_branch_delete")) {
                const GitRunResult r =
                    ctx.act({QStringLiteral("push"), QStringLiteral("--porcelain"), s("remote"),
                             s("oid") + QStringLiteral(":refs/heads/") + s("branch")},
                            netOptions());
                if (!r.ok) {
                    classify(r, tr("Uploading the branch again"), o);
                    return;
                }
                o.entry.explanation = tr("Branch %1 is back on %2.").arg(s("branch"), s("remote"));
            } else if (kind == QLatin1String("push")) {
                const QString remote = s("remote"), rb = s("remote_branch"), branch = s("branch");
                const QString oldOid = s("old"), newOid = s("new");
                const QString lease =
                    QStringLiteral("--force-with-lease=refs/heads/%1:%2").arg(rb, newOid);
                if (option == QLatin1String("force_back")) {
                    const QString spec = oldOid.isEmpty()
                                             ? QStringLiteral(":refs/heads/") + rb
                                             : oldOid + QStringLiteral(":refs/heads/") + rb;
                    const GitRunResult r =
                        ctx.act({QStringLiteral("push"), QStringLiteral("--porcelain"), lease,
                                 remote, spec},
                                netOptions());
                    if (!r.ok) {
                        classify(r, tr("Moving the server back"), o);
                        return;
                    }
                    // The upstream link a "push -u" made goes back too.
                    const QJsonObject link = d.value(QLatin1String("link_before")).toObject();
                    if (!link.isEmpty()) {
                        configRestore(ctx, o, link);
                        if (!o.ok)
                            return;
                    }
                    o.entry.explanation =
                        oldOid.isEmpty()
                            ? tr("Deleted %1 from %2.").arg(rb, remote)
                            : tr("%1 on %2 is back at %3. Your local branch still has the "
                                 "commits; Reset it too if you want them gone here.")
                                  .arg(rb, remote, shortOid(oldOid));
                    return;
                }
                // Revert and push.
                if (ctx.headBranch() != branch) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("Switch to %1 first, then Undo.").arg(branch));
                    return;
                }
                const GitRunResult merges =
                    ctx.git({QStringLiteral("rev-list"), QStringLiteral("--min-parents=2"),
                             QStringLiteral("--count"), oldOid + QStringLiteral("..") + newOid});
                if (merges.outText().trimmed().toInt() > 0) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("The upload contains a merge, which can't be reverted in one step. "
                            "Revert the merge commit from History instead."));
                    return;
                }
                // Local changes on a file the upload changed would stop the
                // revert part-way (some commits reverted, the rest not): say
                // so before anything is done.
                {
                    GitRunOptions lit;
                    lit.literal = true;
                    const QStringList touched =
                        nulSplit(ctx.git({QStringLiteral("diff"), QStringLiteral("--name-only"),
                                          QStringLiteral("-z"), QStringLiteral("--no-renames"),
                                          oldOid, newOid, QStringLiteral("--")},
                                         lit)
                                     .out);
                    const QSet<QString> t(touched.begin(), touched.end());
                    QStringList clash;
                    for (const GitStatusEntry &e : ctx.status().entries)
                        if (!e.ignored && (t.contains(e.path) || t.contains(e.origPath)))
                            clash << e.path;
                    if (!clash.isEmpty()) {
                        fail(o, QLatin1String(GitErrorKind::Refused),
                             tr("You have unsaved changes in files the upload changed (%1). "
                                "Commit (Save version), stash or discard them first, then Undo.")
                                 .arg(clash.mid(0, 5).join(QStringLiteral(", ")) +
                                      (clash.size() > 5 ? QStringLiteral(", ...") : QString())));
                        return;
                    }
                }
                const QString start = ctx.revParse(QStringLiteral("HEAD"));
                GitRunResult r = ctx.act({QStringLiteral("revert"), QStringLiteral("--no-edit"),
                                          oldOid + QStringLiteral("..") + newOid});
                if (!r.ok) {
                    classify(r, tr("Revert"), o);
                    if (QFileInfo::exists(
                            QDir(ctx.gitDir()).filePath(QStringLiteral("REVERT_HEAD")))) {
                        o.entry.leftState = QStringLiteral("reverting"); // conflicts to resolve
                        return;
                    }
                    // Stopped before a conflict: the reverts made so far go.
                    if (!ctx.state().isEmpty() &&
                        ctx.act({QStringLiteral("revert"), QStringLiteral("--abort")}).ok &&
                        ctx.state().isEmpty() && ctx.revParse(QStringLiteral("HEAD")) == start) {
                        o.message += QStringLiteral("\n\n") + tr("Nothing was changed.");
                        return;
                    }
                    if (!ctx.state().isEmpty())
                        o.entry.leftState = ctx.state();
                    return;
                }
                r = ctx.act({QStringLiteral("push"), QStringLiteral("--porcelain"),
                             QStringLiteral("--progress"), remote,
                             QStringLiteral("refs/heads/%1:refs/heads/%2").arg(branch, rb)},
                            netOptions());
                if (!r.ok) {
                    classify(r, tr("Push"), o);
                    o.message += QLatin1Char('\n') +
                                 tr("The revert commits are made locally; push again when ready.");
                    return;
                }
                o.entry.explanation = tr("Made commits that undo the upload and pushed them. "
                                         "History is kept.");
            } else if (kind == QLatin1String("refs_restore")) {
                const GitHeadState hb =
                    GitHeadState::fromJson(d.value(QLatin1String("head_before")).toObject());
                const GitHeadState ha =
                    GitHeadState::fromJson(d.value(QLatin1String("head_after")).toObject());
                QVector<GitRefChange> changes;
                for (const QJsonValue &v : d.value(QLatin1String("changes")).toArray())
                    changes.append(GitRefChange::fromJson(v.toObject()));
                // Refuse up front when a branch move would drop uploaded commits.
                for (const GitRefChange &c : changes) {
                    if (!c.ref.startsWith(QLatin1String("refs/heads/")) || c.after.isEmpty())
                        continue;
                    if (ctx.revParse(c.ref) != c.after) {
                        fail(o, QLatin1String(GitErrorKind::Refused),
                             tr("%1 has moved again since; undo the newer actions first.")
                                 .arg(c.ref.mid(11)));
                        return;
                    }
                    if (!c.before.isEmpty() && ctx.pushedCount(c.before, c.after) > 0) {
                        fail(o, QLatin1String(GitErrorKind::Refused),
                             tr("%1 has commits that are already on the server. Use Revert "
                                "instead.")
                                 .arg(c.ref.mid(11)));
                        return;
                    }
                }
                const bool switched = hb.ref != ha.ref || (hb.ref.isEmpty() && hb.oid != ha.oid);
                if (switched && !checkoutBack(ctx, o, hb.ref, hb.oid, false))
                    return;
                for (const GitRefChange &c : changes) {
                    const bool current = c.ref == hb.ref && !hb.ref.isEmpty();
                    if (current && !c.before.isEmpty()) {
                        // Checked above with pushedCount.
                        resetKeepBack(ctx, o, c.before, c.after, hb.branch(), true);
                        if (!o.ok)
                            return;
                        continue;
                    }
                    QStringList args{QStringLiteral("update-ref")};
                    if (c.before.isEmpty())
                        args << QStringLiteral("-d") << c.ref << c.after;
                    else
                        args << c.ref << c.before << (c.after.isEmpty() ? QString() : c.after);
                    const GitRunResult r = ctx.act(args);
                    if (!r.ok) {
                        classify(r, tr("Restoring %1").arg(c.ref), o);
                        return;
                    }
                }
                o.entry.explanation = tr("Branches and tags are back as they were before the "
                                         "command.");
            } else {
                fail(o, QLatin1String(GitErrorKind::Failed), tr("Unknown undo kind %1.").arg(kind));
            }
        };
    runAction(
        QStringLiteral("undo"), tr("Undo: %1").arg(e.title), src,
        [e, undoBody](GitJobContext &ctx, GitOutcome &o) {
            // Like the actions themselves: not while another git holds a
            // lock this undo would hit, and nothing that moves HEAD or a
            // branch (or rewrites the index wholesale) under an operation in
            // progress, unless undoing is how this entry's own operation is
            // aborted (the body checks it is still that one).
            static const QSet<QString> noIndex{
                QStringLiteral("tag_create"),     QStringLiteral("tag_delete"),
                QStringLiteral("tag_push"),       QStringLiteral("remote_add"),
                QStringLiteral("remote_remove"),  QStringLiteral("remote_rename"),
                QStringLiteral("remote_set_url"), QStringLiteral("branch_delete"),
                QStringLiteral("branch_rename"),  QStringLiteral("config_restore"),
                QStringLiteral("stash_drop"),     QStringLiteral("remote_branch_delete")};
            static const QSet<QString> movesHead{
                QStringLiteral("commit"),        QStringLiteral("reset_keep"),
                QStringLiteral("rewrite"),       QStringLiteral("checkout"),
                QStringLiteral("branch_create"), QStringLiteral("reset"),
                QStringLiteral("stash_push"),    QStringLiteral("stash_pop"),
                QStringLiteral("refs_restore"),  QStringLiteral("push")};
            bool busyMoves = movesHead.contains(e.undoKind);
            if (busyMoves) {
                const QString st = ctx.state();
                const QString abort = e.undoData.value(QLatin1String("abort")).toString();
                if (!st.isEmpty() &&
                    ((e.undoKind == QLatin1String("reset_keep") && abort == st) ||
                     (e.undoKind == QLatin1String("rewrite") && st == QLatin1String("rebasing"))))
                    busyMoves = false;
            }
            if (!noIndex.contains(e.undoKind) && refuseWhenBusy(ctx, o, busyMoves))
                return;
            // Moving the branch back (or switching) writes back files the
            // user had deleted without staging, as the action itself may
            // have: they are deleted again when unchanged, so the deletion
            // stays and no content is lost.
            static const QSet<QString> moves{
                QStringLiteral("reset_keep"), QStringLiteral("rewrite"), QStringLiteral("checkout"),
                QStringLiteral("branch_create"), QStringLiteral("refs_restore")};
            const bool moving = moves.contains(e.undoKind);
            QStringList gone = moving ? ctx.missingFiles() : QStringList();
            undoBody(ctx, o);
            if (!moving || !o.ok)
                return;
            gone += toStrings(e.undoData.value(QLatin1String("deleted_before")));
            const QStringList kept = ctx.deleteAgainIfUnchanged(gone);
            if (!kept.isEmpty())
                o.entry.explanation +=
                    QLatin1Char(' ') +
                    tr("%n file(s) you had deleted are back and were kept, as they have changed "
                       "since or couldn't be removed: %1",
                       nullptr, kept.size())
                        .arg(kept.mid(0, 5).join(QStringLiteral(", ")) +
                             (kept.size() > 5 ? QStringLiteral(", ...") : QString()));
        },
        done);
}

// ── Continue / abort ───────────────────────────────────────────────────

void GitEngine::continueOperation(GitSource src, Done done) {
    const GitActivityEntry *origin = m_log.lastInProgress();
    QString originKind = origin ? origin->undoKind : QString();
    QJsonObject originData = origin ? origin->undoData : QJsonObject();
    const QString originState = origin ? origin->leftState : QString();
    const QString originHead = origin ? origin->headAfter.oid : QString();
    runAction(
        QStringLiteral("continue"), tr("Continue"), src,
        [originKind, originData, originState, originHead](GitJobContext &ctx,
                                                          GitOutcome &o) mutable {
            const QString st = ctx.state();
            if (st.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("Nothing is in progress."));
                return;
            }
            // The newest paused entry is only this operation's start if it
            // paused in the same kind of operation and that operation is
            // still the one in progress; else (it was finished or aborted
            // outside Notepatra) its starting point would be someone else's.
            {
                const QString opHead = ctx.operationHead();
                const QString want = originData.value(QLatin1String("op_head")).toString();
                const QString backup = originData.value(QLatin1String("backup")).toString();
                bool same = !originState.isEmpty() && originState == st;
                if (same && st == QLatin1String("rebasing"))
                    same = opHead == (backup.isEmpty()
                                          ? originData.value(QLatin1String("to")).toString()
                                          : backup);
                else if (same)
                    same = (want.isEmpty() || want == opHead) &&
                           originHead == ctx.before.head.oid;
                if (!same) {
                    originKind.clear();
                    originData = QJsonObject();
                }
            }
            const int left = ctx.status().conflicts().size();
            if (left > 0) {
                fail(o, QLatin1String(GitErrorKind::Conflict),
                     tr("%n file(s) still have conflicts. Resolve them first.", nullptr, left));
                return;
            }
            // Where Undo should go back to once this finishes.
            QString backTo = originData.value(QLatin1String("to")).toString();
            const bool rewrite = originKind == QLatin1String("rewrite");
            if (rewrite)
                backTo = originData.value(QLatin1String("backup")).toString();
            // A merge, or a single cherry-pick or revert (no sequencer), hasn't
            // moved HEAD yet: where it is now is where it started.
            if (backTo.isEmpty() &&
                (st == QLatin1String("merging") ||
                 ((st == QLatin1String("cherry-picking") || st == QLatin1String("reverting")) &&
                  !QDir(ctx.gitDir()).exists(QStringLiteral("sequencer")))))
                backTo = ctx.before.head.oid;
            if (backTo.isEmpty() && st == QLatin1String("rebasing")) {
                QFile f(QDir(ctx.gitDir()).filePath(QStringLiteral("rebase-merge/orig-head")));
                if (f.open(QIODevice::ReadOnly))
                    backTo = QString::fromUtf8(f.readAll()).trimmed();
            }
            const QString branch = ctx.headBranch();
            GitRunResult r;
            // --cleanup=strip: the message git prepared lists the conflicts in
            // comment lines; git merge --continue (through the editor) drops
            // them, plain --no-edit would keep them in the commit.
            if (st == QLatin1String("merging"))
                r = ctx.act({QStringLiteral("commit"), QStringLiteral("-q"),
                             QStringLiteral("--no-edit"), QStringLiteral("--cleanup=strip")});
            else
                r = ctx.act({abortVerb(st), QStringLiteral("--continue")});
            afterRebaseStep(ctx, o);
            const QString now = ctx.state();
            if (!r.ok && now == st && o.entry.leftState.isEmpty()) {
                classify(r, tr("Continue"), o);
                return;
            }
            if (!now.isEmpty()) {
                // Paused again (new conflicts or a split): Undo still goes all the way back.
                o.entry.leftState = now;
                o.entry.undoKind =
                    rewrite ? QStringLiteral("rewrite") : QStringLiteral("reset_keep");
                o.entry.undoData = QJsonObject{
                    {QStringLiteral("to"), backTo},
                    {QStringLiteral("backup"), backTo},
                    {QStringLiteral("expect"), backTo},
                    {QStringLiteral("abort"), now},
                    {QStringLiteral("op_head"), ctx.operationHead()},
                    {QStringLiteral("branch"), branch},
                    {QStringLiteral("snapshot"), originData.value(QLatin1String("snapshot"))},
                    {QStringLiteral("deleted_before"),
                     originData.value(QLatin1String("deleted_before"))},
                    {QStringLiteral("describe"), tr("Abort and go back to how things were.")}};
                return;
            }
            QDir(QDir(ctx.gitDir()).filePath(QStringLiteral("notepatra/rewrite")))
                .removeRecursively();
            const QString head = ctx.revParse(QStringLiteral("HEAD"));
            const QString cur = ctx.headBranch();
            o.entry.explanation =
                tr("Finished. %1 is at %2.")
                    .arg(cur.isEmpty() ? QStringLiteral("HEAD") : cur, shortOid(head));
            if (backTo.isEmpty()) {
                o.entry.undoUnavailable = tr("This was started outside Notepatra, so the starting "
                                             "point isn't known.");
                return;
            }
            o.entry.undoKind = rewrite ? QStringLiteral("rewrite") : QStringLiteral("reset_keep");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("to"), backTo},
                {QStringLiteral("backup"), backTo},
                {QStringLiteral("expect"), head},
                {QStringLiteral("new_tip"), head},
                {QStringLiteral("was_on_server"), ctx.isPushed(head)},
                {QStringLiteral("branch"), cur},
                {QStringLiteral("snapshot"), originData.value(QLatin1String("snapshot"))},
                {QStringLiteral("deleted_before"),
                 originData.value(QLatin1String("deleted_before"))},
                {QStringLiteral("index_after"),
                 ctx.git({QStringLiteral("write-tree")}).outText().trimmed()},
                {QStringLiteral("describe"),
                 tr("Go back to %1, before it all started.").arg(shortOid(backTo))}};
        },
        done);
}

void GitEngine::abortOperation(GitSource src, Done done) {
    const GitActivityEntry *origin = m_log.lastInProgress();
    const QString originKind = origin ? origin->undoKind : QString();
    const QJsonObject originData = origin ? origin->undoData : QJsonObject();
    const QString originState = origin ? origin->leftState : QString();
    runAction(
        QStringLiteral("abort"), tr("Abort"), src,
        [originKind, originData, originState](GitJobContext &ctx, GitOutcome &o) {
            const QString st = ctx.state();
            // Aborting a rewrite Notepatra started (still the one in
            // progress): its autostash gives the work back unstaged, so the
            // staging comes back from the rewrite's safety copy.
            const bool ownRewrite =
                originKind == QLatin1String("rewrite") && originState == st &&
                st == QLatin1String("rebasing") &&
                ctx.operationHead() == originData.value(QLatin1String("backup")).toString();
            if (st.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("Nothing is in progress."));
                return;
            }
            const GitWorkSnapshot snap = ctx.snapshot(o.entry.id, QStringLiteral("snapshot"));
            const GitRunResult r = ctx.act({abortVerb(st), QStringLiteral("--abort")});
            if (!r.ok) {
                classify(r, tr("Abort"), o);
                return;
            }
            QDir(QDir(ctx.gitDir()).filePath(QStringLiteral("notepatra/rewrite")))
                .removeRecursively();
            if (ownRewrite)
                restoreStaging(ctx, o, originData, true);
            if (!snap.isNull())
                o.data[QStringLiteral("snapshot")] = snap.commit;
            o.entry.explanation = tr("Stopped and went back to how things were before.");
            o.entry.undoUnavailable =
                tr("An abort can't be undone, but a safety copy of your files was saved (%1).")
                    .arg(snap.isNull() ? tr("nothing to save") : shortOid(snap.commit));
        },
        done);
}

// ── History rewrite ────────────────────────────────────────────────────

void GitEngine::rewrite(const QVector<GitRewriteStep> &steps, bool allowPushed, GitSource src,
                        Done done) {
    runAction(
        QStringLiteral("rewrite"), tr("Rewrite history (%n commit(s))", nullptr, steps.size()), src,
        [steps, allowPushed](GitJobContext &ctx, GitOutcome &o) {
            const QString branch = ctx.headBranch();
            if (branch.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("Switch to a branch first."));
                return;
            }
            if (!ctx.state().isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::InProgress),
                     ctx.busyReason());
                return;
            }
            if (steps.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("Select the commits to change."));
                return;
            }
            // The steps must cover the newest N commits exactly.
            QStringList full;
            for (const GitRewriteStep &st : steps) {
                const QString oid = ctx.revParse(st.oid + QStringLiteral("^{commit}"));
                if (st.oid.startsWith(QLatin1Char('-')) || oid.isEmpty() || full.contains(oid)) {
                    fail(o, QLatin1String(GitErrorKind::NotFound),
                         tr("Unknown commit %1.").arg(st.oid));
                    return;
                }
                full << oid;
            }
            const QString head = ctx.revParse(QStringLiteral("HEAD"));
            const QStringList recent =
                outLines(ctx.git({QStringLiteral("rev-list"), QStringLiteral("--first-parent"),
                                  QStringLiteral("--max-count=%1").arg(steps.size()), head}));
            QStringList a = recent, b = full;
            a.sort();
            b.sort();
            if (a != b) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("Select a continuous run of commits that ends with the newest one."));
                return;
            }
            const QString oldest = recent.last();
            const QString base = ctx.revParse(oldest + QStringLiteral("^"));
            const QStringList range =
                base.isEmpty() ? QStringList{head} : QStringList{head, QLatin1Char('^') + base};
            if (ctx.git(QStringList{QStringLiteral("rev-list"), QStringLiteral("--min-parents=2"),
                                    QStringLiteral("--count")} +
                        range)
                    .outText()
                    .trimmed()
                    .toInt() > 0) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("These commits include a merge. Rewriting merges isn't supported; pick "
                        "newer commits."));
                return;
            }
            const int pushed = ctx.pushedCount(base, head);
            o.data[QStringLiteral("needs_force")] = pushed > 0;
            if (pushed > 0 && !allowPushed) {
                fail(o, QLatin1String(GitErrorKind::NeedsConfirm),
                     tr("%n of these commits are already on the server. Rewriting them changes "
                        "history that others may have. Use Revert instead, or confirm to rewrite "
                        "(you'll need to push with force-with-lease afterwards).",
                        nullptr, pushed));
                return;
            }
            // Build the todo: messages go through exec + amend -F, so no
            // editor is ever involved and paths never need shell quoting.
            const QDir dir(QDir(ctx.gitDir()).filePath(QStringLiteral("notepatra/rewrite")));
            QDir(dir.path()).removeRecursively();
            QDir().mkpath(dir.path());
            QStringList todo;
            int msgN = 0;
            int groupStart = -1;
            QStringList squashed; // members of the current group
            QString err;
            auto closeGroup = [&]() -> bool {
                if (groupStart < 0)
                    return true;
                const GitRewriteStep &g = steps.at(groupStart);
                QString msg;
                if (!squashed.isEmpty()) {
                    msg = g.message;
                    if (msg.trimmed().isEmpty()) {
                        QStringList parts;
                        for (const QString &oid : QStringList{full.at(groupStart)} + squashed)
                            parts << ctx.git({QStringLiteral("log"), QStringLiteral("-1"),
                                              QStringLiteral("--format=%B"), oid})
                                         .outText()
                                         .trimmed();
                        msg = parts.join(QStringLiteral("\n\n"));
                    }
                } else if (g.op == GitRewriteStep::Reword) {
                    msg = g.message;
                }
                groupStart = -1;
                squashed.clear();
                if (msg.trimmed().isEmpty())
                    return true;
                const QString name = QStringLiteral("msg-%1.txt").arg(++msgN);
                if (!NpAtomic::writeFileNoFollow(dir.filePath(name), msg.toUtf8(), &err))
                    return false;
                todo << QStringLiteral("exec git commit --amend --allow-empty --no-verify -q -F "
                                       "\"$(git rev-parse --git-path notepatra/rewrite/%1)\"")
                            .arg(name);
                return true;
            };
            for (int i = 0; i < steps.size(); ++i) {
                const GitRewriteStep &st = steps.at(i);
                const QString oid = full.at(i);
                switch (st.op) {
                case GitRewriteStep::Squash:
                    if (groupStart < 0 || steps.at(groupStart).op == GitRewriteStep::Split) {
                        fail(o, QLatin1String(GitErrorKind::Refused),
                             tr("A squashed commit needs a kept commit before it to join."));
                        return;
                    }
                    todo << QStringLiteral("fixup ") + oid;
                    squashed << oid;
                    break;
                case GitRewriteStep::Drop:
                    todo << QStringLiteral("drop ") + oid;
                    break;
                case GitRewriteStep::Reword:
                    if (st.message.trimmed().isEmpty()) {
                        fail(o, QLatin1String(GitErrorKind::Refused),
                             tr("Write the new message for %1.").arg(shortOid(oid)));
                        return;
                    }
                    [[fallthrough]];
                case GitRewriteStep::Pick:
                case GitRewriteStep::Split:
                    if (!closeGroup())
                        break;
                    if (st.op == GitRewriteStep::Split && base.isEmpty() && i == 0) {
                        fail(o, QLatin1String(GitErrorKind::Refused),
                             tr("The very first commit can't be split."));
                        return;
                    }
                    todo << (st.op == GitRewriteStep::Split ? QStringLiteral("edit ")
                                                            : QStringLiteral("pick ")) +
                                oid;
                    groupStart = i;
                    break;
                }
            }
            if (!closeGroup() || !err.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Failed),
                     tr("Couldn't prepare the rewrite: %1").arg(err));
                return;
            }
            bool anyKept = false;
            for (const GitRewriteStep &st : steps)
                if (st.op != GitRewriteStep::Drop)
                    anyKept = true;
            if (!anyKept && base.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("At least one commit must stay."));
                return;
            }
            const QString todoFile = dir.filePath(QStringLiteral("todo"));
            if (!NpAtomic::writeFileNoFollow(
                    todoFile, (todo.join(QLatin1Char('\n')) + QLatin1Char('\n')).toUtf8(), &err)) {
                fail(o, QLatin1String(GitErrorKind::Failed),
                     tr("Couldn't prepare the rewrite: %1").arg(err));
                return;
            }
            ctx.protect(o.entry.id, QStringLiteral("backup"), head);
            o.data[QStringLiteral("backup")] = head;
            // --autostash puts uncommitted work back without what was staged
            // and then drops its stash; a safety copy keeps the staged versions.
            GitWorkSnapshot snap;
            if (ctx.hasLocalChanges()) {
                QString snapErr;
                snap = ctx.snapshot(o.entry.id, QStringLiteral("snapshot"), {}, &snapErr);
                if (snap.isNull() && !snapErr.isEmpty()) {
                    fail(o, QLatin1String(GitErrorKind::Failed),
                         tr("Couldn't save a safety copy first, so nothing changed: %1")
                             .arg(snapErr));
                    return;
                }
                if (!snap.isNull())
                    o.data[QStringLiteral("safety_snapshot")] = snap.commit;
            }
            // rebase -i --root starts from the empty tree without writing it,
            // so commits and refs made while paused point at a missing object.
            if (base.isEmpty())
                ctx.git({QStringLiteral("hash-object"), QStringLiteral("-t"), QStringLiteral("tree"),
                         QStringLiteral("-w"), QStringLiteral("--stdin")});
            GitRunOptions ro;
            ro.timeoutMs = 300000;
            // git runs the sequence editor through sh with the todo path as
            // "$1"; the source path travels in the environment, so spaces and
            // non-ASCII never meet shell quoting.
            ro.env << qMakePair(QStringLiteral("NOTEPATRA_REWRITE_TODO"),
                                QDir::fromNativeSeparators(todoFile))
                   << qMakePair(QStringLiteral("GIT_SEQUENCE_EDITOR"),
                                QStringLiteral("cp \"$NOTEPATRA_REWRITE_TODO\""));
            QStringList args{
                QStringLiteral("-c"),          QStringLiteral("rebase.updateRefs=false"),
                QStringLiteral("-c"),          QStringLiteral("rebase.missingCommitsCheck=ignore"),
                QStringLiteral("-c"),          QStringLiteral("rebase.abbreviateCommands=false"),
                QStringLiteral("rebase"),      QStringLiteral("-i"),
                QStringLiteral("--autostash"), QStringLiteral("--no-autosquash")};
            // A commit whose changes are already there once the others are
            // moved (its revert was dropped, say) goes, as without -i; an
            // interactive rebase would stop on it with nothing to resolve.
            if (ctx.gitVersion() >= 2026)
                args << QStringLiteral("--empty=drop");
            args << (base.isEmpty() ? QStringLiteral("--root") : base);
            const GitRunResult r = ctx.act(args, ro);
            o.entry.undoKind = QStringLiteral("rewrite");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("backup"), head},
                {QStringLiteral("branch"), branch},
                // The staging area before; --autostash gives the work back
                // unstaged, so Undo puts the staging back from this.
                {QStringLiteral("snapshot"), snap.toJson()},
                {QStringLiteral("describe"), tr("Put history back as it was before the rewrite "
                                                "(%1).")
                                                 .arg(shortOid(head))}};
            // Refused before it began (a pre-rebase hook) yet left behind
            // with only its autostash: Abort can't read that (git 2.43), and
            // the uncommitted work, staged files too, is in that stash alone.
            const QDir g(ctx.gitDir());
            if (ctx.state() == QLatin1String("rebasing") &&
                !QFileInfo::exists(g.filePath(QStringLiteral("rebase-merge/head-name"))) &&
                !QFileInfo::exists(g.filePath(QStringLiteral("rebase-apply/head-name")))) {
                QFile f(g.filePath(QStringLiteral("rebase-merge/autostash")));
                const QString stash = f.open(QIODevice::ReadOnly)
                                          ? QString::fromUtf8(f.readAll()).trimmed()
                                          : QString();
                f.close();
                classify(r, tr("Rewrite"), o);
                o.entry.undoKind.clear();
                o.entry.undoUnavailable = tr("The rewrite didn't start; nothing changed.");
                QDir(dir.path()).removeRecursively();
                // --quit keeps the autostash as a stash entry; it comes back
                // from there exactly (--index: what was staged stays staged).
                if (!ctx.act({QStringLiteral("rebase"), QStringLiteral("--quit")}).ok ||
                    !ctx.state().isEmpty()) {
                    o.entry.leftState = ctx.state();
                    return;
                }
                if (!stash.isEmpty() && ctx.revParse(QStringLiteral("refs/stash")) == stash &&
                    !ctx.act({QStringLiteral("stash"), QStringLiteral("pop"), QStringLiteral("-q"),
                              QStringLiteral("--index")})
                         .ok)
                    o.message += QStringLiteral("\n\n") +
                                 tr("Your uncommitted changes are safe in the newest stash "
                                    "entry; apply it to get them back.");
                return;
            }
            afterRebaseStep(ctx, o);
            // Stopped, but neither for conflicts nor for a split: a commit
            // couldn't be made (a hook said no, signing failed) or a file is
            // in the way. Nothing in it is the user's yet, so it all goes
            // back at once, with git's reason.
            const bool stuck = o.entry.leftState == QLatin1String("rebasing") &&
                               o.errorKind == QLatin1String(GitErrorKind::InProgress);
            if (stuck && ctx.act({QStringLiteral("rebase"), QStringLiteral("--abort")}).ok &&
                ctx.state().isEmpty() && ctx.revParse(QStringLiteral("HEAD")) == head) {
                o.entry.leftState.clear();
                GitOutcome staging;
                staging.ok = true;
                restoreStaging(ctx, staging, o.entry.undoData, true);
                classify(r, tr("Rewrite"), o);
                o.errorKind = QLatin1String(GitErrorKind::Failed);
                o.message = tr("The rewrite couldn't go through, so everything is back as it "
                               "was.") +
                            QStringLiteral("\n\n") + o.message;
                if (!staging.ok)
                    o.message += QStringLiteral("\n\n") + staging.message;
                o.entry.undoKind.clear();
                o.entry.undoUnavailable = tr("The rewrite was taken back; nothing changed.");
                QDir(dir.path()).removeRecursively();
                return;
            }
            if (!o.entry.leftState.isEmpty())
                return; // paused: conflicts or a split
            if (!r.ok) {
                // Refused before it began (a pre-rebase hook, say): its
                // autostash came back unstaged, so the staging comes back too.
                GitOutcome staging;
                staging.ok = true;
                if (ctx.revParse(QStringLiteral("HEAD")) == head)
                    restoreStaging(ctx, staging, o.entry.undoData, true);
                classify(r, tr("Rewrite"), o);
                if (!staging.ok)
                    o.message += QStringLiteral("\n\n") + staging.message;
                o.entry.undoKind.clear();
                o.entry.undoUnavailable = tr("The rewrite didn't start; nothing changed.");
                QDir(dir.path()).removeRecursively();
                return;
            }
            QDir(dir.path()).removeRecursively();
            const QString tip = ctx.revParse(QStringLiteral("HEAD"));
            o.entry.undoData[QStringLiteral("new_tip")] = tip;
            o.entry.undoData[QStringLiteral("index_after")] =
                ctx.git({QStringLiteral("write-tree")}).outText().trimmed();
            o.data[QStringLiteral("new_tip")] = tip;
            o.entry.explanation =
                pushed > 0
                    ? tr("Rewrote the history of %1. These commits were on the server, so push "
                         "with force-with-lease to update it. Undo restores the old history.")
                          .arg(branch)
                    : tr("Rewrote the history of %1. Undo restores the old history.").arg(branch);
            if (r.text().contains(QLatin1String("autostash")) &&
                r.text().contains(QLatin1String("conflict")))
                o.message = tr("Rewrote history, but your uncommitted changes conflicted when put "
                               "back. They are safe in the stash.");
        },
        done);
}

// ── Commands run outside the engine ────────────────────────────────────

namespace {
QString describeChanges(const GitHeadState &hb, const GitHeadState &ha,
                        const QVector<GitRefChange> &changes) {
    QStringList out;
    if (hb.ref != ha.ref)
        out << GitEngine::tr("Switched from %1 to %2.")
                   .arg(hb.branch().isEmpty() ? shortOid(hb.oid) : hb.branch(),
                        ha.branch().isEmpty() ? shortOid(ha.oid) : ha.branch());
    for (const GitRefChange &c : changes) {
        const bool tag = c.ref.startsWith(QLatin1String("refs/tags/"));
        const QString name = c.ref.mid(tag ? 10 : 11);
        if (c.before.isEmpty())
            out << (tag ? GitEngine::tr("Created tag %1.") : GitEngine::tr("Created branch %1."))
                       .arg(name);
        else if (c.after.isEmpty())
            out << (tag ? GitEngine::tr("Deleted tag %1.") : GitEngine::tr("Deleted branch %1."))
                       .arg(name);
        else
            out << GitEngine::tr("Moved %1 from %2 to %3.")
                       .arg(name, shortOid(c.before), shortOid(c.after));
    }
    return out.join(QLatin1Char(' '));
}
} // namespace

QString GitEngine::recordExternal(const QString &commandLine, GitSource src,
                                  const GitRefSnapshot &before, const GitRefSnapshot &after,
                                  int exitCode, const QString &output, const QString &interrupted) {
    GitActivityEntry e;
    e.id = GitActivityLog::newId();
    e.time = QDateTime::currentDateTimeUtc();
    e.action = interrupted.isEmpty() ? QStringLiteral("terminal") : QStringLiteral("interrupted");
    e.title = redactCredentials(interrupted.isEmpty()
                                    ? tr("Ran in terminal: %1").arg(commandLine.trimmed().left(200))
                                    : tr("Interrupted: %1").arg(interrupted.left(200)));
    e.source = src;
    e.ok = exitCode == 0;
    if (!e.ok && !interrupted.isEmpty()) {
        e.error = redactCredentials(output);
        e.errorKind = QLatin1String(GitErrorKind::Failed);
    }
    GitCommandRecord c;
    c.args = QStringList{redactCredentials(commandLine.trimmed())};
    c.exitCode = exitCode;
    c.output = redactCredentials(output.size() > 4000 ? output.right(4000) : output);
    e.commands.append(c);
    e.headBefore = before.head;
    e.headAfter = after.head;
    e.refChanges = before.diff(after);
    QVector<GitRefChange> local;
    for (const GitRefChange &ch : e.refChanges)
        if (ch.ref.startsWith(QLatin1String("refs/heads/")) ||
            ch.ref.startsWith(QLatin1String("refs/tags/")))
            local.append(ch);
    const bool switched = before.head.ref != after.head.ref ||
                          (before.head.ref.isEmpty() && before.head.oid != after.head.oid);
    e.explanation = describeChanges(before.head, after.head, local);
    if (!interrupted.isEmpty())
        e.explanation = output + QLatin1Char(' ') + e.explanation;
    if (!before.valid || !after.valid) {
        e.undoUnavailable = tr("Notepatra couldn't see the repository before and after.");
    } else if (local.isEmpty() && !switched) {
        e.undoUnavailable = tr("This command didn't move any branch or tag, so there is nothing "
                               "Notepatra can undo for it. File changes are in Changes.");
    } else {
        QJsonArray ch;
        for (const GitRefChange &x : local)
            ch.append(x.toJson());
        e.undoKind = QStringLiteral("refs_restore");
        e.undoData = QJsonObject{
            {QStringLiteral("changes"), ch},
            {QStringLiteral("head_before"), before.head.toJson()},
            {QStringLiteral("head_after"), after.head.toJson()},
            {QStringLiteral("describe"), tr("Put branches and tags back as they were before the "
                                            "command.")}};
        // Keep the old commits from garbage collection until Undo.
        QStringList oids;
        for (const GitRefChange &x : local)
            if (!x.before.isEmpty())
                oids << x.before;
        if (!before.head.oid.isEmpty())
            oids << before.head.oid;
        auto core = m_core;
        const QString id = e.id;
        enqueue([this, core, id, oids]() {
            GitJobContext ctx(this, core);
            ctx.protectMany(id, QStringLiteral("r"), oids);
        });
    }
    m_log.append(e);
    const bool moved = !e.refChanges.isEmpty() || before.head != after.head;
    if (after.valid)
        m_lastRefs = after;
    emit activityChanged();
    if (moved)
        emit refsChanged();
    return e.id;
}

void GitEngine::noteExternalCommand(const QString &commandLine, int exitCode, const QString &output,
                                    GitSource src, std::function<void(const QString &)> done) {
    snapshotRefs([this, commandLine, exitCode, output, src, done](const GitRefSnapshot &after) {
        QString id;
        const GitRefSnapshot before = m_lastRefs;
        const bool isGit = commandLine.trimmed().startsWith(QLatin1String("git ")) ||
                           commandLine.trimmed() == QLatin1String("git");
        if (before.valid && after.valid &&
            (isGit || before.head != after.head || !before.diff(after).isEmpty()))
            id = recordExternal(commandLine, src, before, after, exitCode, output);
        else if (after.valid)
            m_lastRefs = after;
        if (done)
            done(id);
    });
}

void GitEngine::refresh() {
    snapshotRefs([this](const GitRefSnapshot &s) {
        if (!s.valid)
            return;
        const bool moved =
            !m_lastRefs.valid || m_lastRefs.head != s.head || !m_lastRefs.diff(s).isEmpty();
        m_lastRefs = s;
        if (moved)
            emit refsChanged();
    });
}
