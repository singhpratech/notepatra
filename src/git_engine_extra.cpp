// SPDX-License-Identifier: GPL-3.0-or-later
// GitEngine actions added for the MCP tools: stash apply, a fast-forward-only
// pull and a dry run of the history rewrite. Kept apart from git_engine.cpp
// so the action layer's main file stays as the Git tool uses it.
#include "git_engine.h"
#include "git_engine_p.h"

#include <QDir>
#include <QHash>
#include <QJsonArray>
#include <QMetaObject>
#include <QRegularExpression>

using namespace GitEngineDetail;

namespace {

constexpr int kNetIdleMs = 120000;

QStringList outLines(const GitRunResult &r) {
    return r.outText().split(QLatin1Char('\n'), Qt::SkipEmptyParts);
}

// Same rules as git_engine.cpp.
bool safeArg(const QString &s) {
    return !s.trimmed().isEmpty() && !s.startsWith(QLatin1Char('-'));
}

bool validRemoteName(const QString &n) {
    static const QRegularExpression re(QStringLiteral("^[A-Za-z0-9][A-Za-z0-9._-]*$"));
    return re.match(n).hasMatch();
}

QString firstLine(const QString &s) {
    return s.trimmed().section(QLatin1Char('\n'), 0, 0).trimmed();
}

} // namespace

void GitEngine::stashApply(int index, GitSource src, Done done) {
    runAction(
        QStringLiteral("stash_apply"), tr("Apply stash %1 (keep it)").arg(index), src,
        [index](GitJobContext &ctx, GitOutcome &o) {
            const QString ref = QStringLiteral("stash@{%1}").arg(index);
            const QString oid = index < 0 ? QString() : ctx.revParse(ref);
            if (oid.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotFound),
                     tr("There is no stash %1.").arg(index));
                return;
            }
            const QString msg = ctx.git({QStringLiteral("log"), QStringLiteral("-1"),
                                         QStringLiteral("--format=%gs"), QStringLiteral("-g"), ref})
                                    .outText()
                                    .trimmed();
            QString err;
            const GitWorkSnapshot snap =
                ctx.snapshot(o.entry.id, QStringLiteral("snapshot"), {}, &err);
            ctx.protect(o.entry.id, QStringLiteral("stash"), oid);
            const GitRunResult r = ctx.act({QStringLiteral("stash"), QStringLiteral("apply"), ref});
            // Undo of a pop that kept the stash: put the files back as they were.
            const QJsonObject undo{
                {QStringLiteral("oid"), oid},
                {QStringLiteral("message"), msg},
                {QStringLiteral("dropped"), false},
                {QStringLiteral("snapshot"), snap.toJson()},
                {QStringLiteral("head"), ctx.before.head.oid},
                {QStringLiteral("describe"), tr("Put your files back as before the apply (the "
                                                "stash stays in the list).")}};
            if (!r.ok) {
                classify(r, tr("Apply stash"), o);
                if (!ctx.status().conflicts().isEmpty()) {
                    o.errorKind = QLatin1String(GitErrorKind::Conflict);
                    o.message = tr("The stash conflicts with your files. It is still kept. Fix "
                                   "the conflicts or Undo to go back.");
                    o.entry.undoKind = QStringLiteral("stash_pop");
                    o.entry.undoData = undo;
                }
                return;
            }
            o.data[QStringLiteral("oid")] = oid;
            o.entry.explanation = tr("Brought the stashed changes back into your files. The "
                                     "stash is still in the list.");
            o.entry.undoKind = QStringLiteral("stash_pop");
            o.entry.undoData = undo;
        },
        done);
}

void GitEngine::pullFastForwardOnly(const QString &remote, const QString &branch, GitSource src,
                                    Done done) {
    runAction(
        QStringLiteral("pull"), tr("Pull (Get latest, fast-forward only)"), src,
        [remote, branch](GitJobContext &ctx, GitOutcome &o) {
            if ((!remote.isEmpty() && !validRemoteName(remote)) ||
                (!branch.isEmpty() && !plainBranchArg(ctx, branch)) ||
                (remote.isEmpty() && !branch.isEmpty())) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("Unknown server or branch."));
                return;
            }
            const QString local = ctx.headBranch();
            if (local.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("You're not on a branch. Switch to a branch first."));
                return;
            }
            GitRunOptions net;
            net.network = true;
            net.progress = true;
            net.timeoutMs = kNetIdleMs;
            QStringList args{QStringLiteral("pull"), QStringLiteral("--ff-only"),
                             QStringLiteral("--no-rebase"), QStringLiteral("--progress")};
            if (!remote.isEmpty())
                args << remote;
            if (!branch.isEmpty())
                args << branch;
            const QString before = ctx.before.head.oid;
            const GitRunResult r = ctx.act(args, net);
            if (!r.ok) {
                const QString text = r.text();
                if (text.contains(QLatin1String("no tracking information"))) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("This branch isn't linked to a server branch yet. Push it with "
                            "\"link to server\" first, or choose the server and branch to "
                            "pull."));
                    return;
                }
                if (text.contains(QLatin1String("fast-forward"), Qt::CaseInsensitive) ||
                    text.contains(QLatin1String("diverg"), Qt::CaseInsensitive)) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("Your branch and the server's branch have both moved on, so a "
                            "fast-forward isn't possible. Nothing changed. Pull with a merge "
                            "to combine them."));
                    o.data[QStringLiteral("diverged")] = true;
                    return;
                }
                classify(r, tr("Pull"), o);
                return;
            }
            const QString after = ctx.revParse(QStringLiteral("HEAD"));
            if (after == before) {
                o.entry.explanation = tr("Already up to date; nothing changed.");
                return;
            }
            ctx.protect(o.entry.id, QStringLiteral("tip"), before);
            o.data[QStringLiteral("oid")] = after;
            o.entry.explanation = tr("Moved %1 forward to the server's latest commit.").arg(local);
            o.entry.undoKind = QStringLiteral("reset_keep");
            o.entry.undoData =
                QJsonObject{{QStringLiteral("to"), before},
                            {QStringLiteral("expect"), after},
                            {QStringLiteral("branch"), local},
                            {QStringLiteral("was_on_server"), ctx.isPushed(after)},
                            {QStringLiteral("describe"),
                             tr("Move %1 back to %2 (your uncommitted work is kept).")
                                 .arg(local, shortOid(before))}};
        },
        done);
}

void GitEngine::rewritePlan(const QVector<GitRewriteStep> &steps, Done done) {
    auto core = m_core;
    enqueue([this, core, steps, done]() {
        GitJobContext ctx(this, core);
        GitOutcome o;
        o.ok = true;
        auto refuse = [&o](const char *kind, const QString &msg) {
            fail(o, QLatin1String(kind), msg);
        };
        const QString branch = core->open ? ctx.headBranch() : QString();
        if (!core->open) {
            refuse(GitErrorKind::NotARepo, tr("This folder isn't a git repository."));
        } else if (branch.isEmpty()) {
            refuse(GitErrorKind::Refused, tr("Switch to a branch first."));
        } else if (!ctx.state().isEmpty()) {
            refuse(GitErrorKind::InProgress,
                   tr("Finish or abort the %1 in progress first.").arg(ctx.state()));
        } else if (steps.isEmpty()) {
            refuse(GitErrorKind::Refused, tr("Select the commits to change."));
        }
        QStringList full;
        if (o.ok) {
            for (const GitRewriteStep &st : steps) {
                const QString oid = st.oid.startsWith(QLatin1Char('-'))
                                        ? QString()
                                        : ctx.revParse(st.oid + QStringLiteral("^{commit}"));
                if (oid.isEmpty() || full.contains(oid)) {
                    refuse(GitErrorKind::NotFound, tr("Unknown commit %1.").arg(st.oid));
                    break;
                }
                full << oid;
            }
        }
        const QString head = o.ok ? ctx.revParse(QStringLiteral("HEAD")) : QString();
        // Oldest-first order and subjects of the newest N first-parent commits.
        QStringList recent;
        QHash<QString, QString> subject;
        if (o.ok) {
            const QStringList rows =
                outLines(ctx.git({QStringLiteral("log"), QStringLiteral("--first-parent"),
                                  QStringLiteral("--format=%H%x1f%s"),
                                  QStringLiteral("--max-count=%1").arg(steps.size()), head}));
            for (const QString &row : rows) {
                const QString oid = row.section(QChar(0x1f), 0, 0);
                recent.prepend(oid);
                subject.insert(oid, row.section(QChar(0x1f), 1));
            }
            QStringList a = recent, b = full;
            a.sort();
            b.sort();
            if (a != b)
                refuse(GitErrorKind::Refused,
                       tr("Select a continuous run of commits that ends with the newest one."));
        }
        QString base;
        if (o.ok) {
            base = ctx.revParse(recent.first() + QStringLiteral("^"));
            const QStringList range =
                base.isEmpty() ? QStringList{head} : QStringList{head, QLatin1Char('^') + base};
            if (ctx.git(QStringList{QStringLiteral("rev-list"), QStringLiteral("--min-parents=2"),
                                    QStringLiteral("--count")} +
                        range)
                    .outText()
                    .trimmed()
                    .toInt() > 0)
                refuse(GitErrorKind::Refused,
                       tr("These commits include a merge. Rewriting merges isn't supported; "
                          "pick newer commits."));
        }
        QJsonArray plan;
        QJsonArray dropped;
        if (o.ok) {
            QJsonObject group;
            QJsonArray members;
            bool anyKept = false;
            auto close = [&]() {
                if (group.isEmpty())
                    return;
                group[QStringLiteral("commits")] = members;
                plan.append(group);
                group = QJsonObject();
                members = QJsonArray();
            };
            for (int i = 0; i < steps.size() && o.ok; ++i) {
                const GitRewriteStep &st = steps.at(i);
                const QString oid = full.at(i);
                switch (st.op) {
                case GitRewriteStep::Drop:
                    dropped.append(oid);
                    break;
                case GitRewriteStep::Squash:
                    if (group.isEmpty() ||
                        group.value(QLatin1String("op")).toString() == QLatin1String("split")) {
                        refuse(GitErrorKind::Refused,
                               tr("A squashed commit needs a kept commit before it to join."));
                        break;
                    }
                    members.append(oid);
                    group[QStringLiteral("op")] = QStringLiteral("squash");
                    break;
                case GitRewriteStep::Reword:
                    if (st.message.trimmed().isEmpty()) {
                        refuse(GitErrorKind::Refused,
                               tr("Write the new message for %1.").arg(shortOid(oid)));
                        break;
                    }
                    [[fallthrough]];
                case GitRewriteStep::Pick:
                case GitRewriteStep::Split: {
                    close();
                    if (st.op == GitRewriteStep::Split && base.isEmpty() && i == 0) {
                        refuse(GitErrorKind::Refused, tr("The very first commit can't be split."));
                        break;
                    }
                    anyKept = true;
                    const char *op = st.op == GitRewriteStep::Split    ? "split"
                                     : st.op == GitRewriteStep::Reword ? "reword"
                                                                       : "pick";
                    group[QStringLiteral("op")] = QLatin1String(op);
                    group[QStringLiteral("subject")] = st.op == GitRewriteStep::Reword
                                                           ? firstLine(st.message)
                                                           : subject.value(oid);
                    if (!st.message.trimmed().isEmpty())
                        group[QStringLiteral("message_set")] = true;
                    members.append(oid);
                    break;
                }
                }
            }
            close();
            if (o.ok && !anyKept && base.isEmpty())
                refuse(GitErrorKind::Refused, tr("At least one commit must stay."));
        }
        if (o.ok) {
            const int pushed = ctx.pushedCount(base, head);
            QStringList newOrder;
            for (int i = 0; i < steps.size(); ++i)
                if (steps.at(i).op != GitRewriteStep::Drop)
                    newOrder << full.at(i);
            QStringList oldOrder;
            for (const QString &oid : recent)
                if (newOrder.contains(oid))
                    oldOrder << oid;
            o.data[QStringLiteral("branch")] = branch;
            o.data[QStringLiteral("head")] = head;
            o.data[QStringLiteral("base")] = base.isEmpty() ? QJsonValue() : QJsonValue(base);
            o.data[QStringLiteral("commits_in_range")] = int(steps.size());
            o.data[QStringLiteral("pushed")] = pushed;
            o.data[QStringLiteral("needs_force_push")] = pushed > 0;
            o.data[QStringLiteral("reordered")] = oldOrder != newOrder;
            o.data[QStringLiteral("plan")] = plan;
            o.data[QStringLiteral("dropped")] = dropped;
            o.message = tr("%n commit(s) after the rewrite.", nullptr, int(plan.size()));
        }
        QMetaObject::invokeMethod(
            this,
            [o, done]() {
                if (done)
                    done(o);
            },
            Qt::QueuedConnection);
    });
}
