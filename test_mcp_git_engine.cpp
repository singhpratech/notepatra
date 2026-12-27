// SPDX-License-Identifier: GPL-3.0-or-later
//
// v0.1.141: the MCP git verbs end to end through the real bridge and the
// real GitEngine, against temp repositories and a `git init --bare` server.
// A fake host approves every card the test means to approve. Asserts the
// engine's state and activity log (source "mcp"), that an MCP action is
// undone through the engine, needs_confirm / dry_run changing nothing, and
// the error envelope (error_kind on every failure).
//
// Isolated: HOME, GIT_CONFIG_GLOBAL (a temp file), GIT_CONFIG_NOSYSTEM=1.
// No network: the "server" is a local bare repository. A watchdog ends a
// wedged run with a message instead of a silent ctest TIMEOUT.

#include "mcp_bridge.h"
#include "src/git_engine.h"
#include "src/git_engine_registry.h"

#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QFrame>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLocalSocket>
#include <QPlainTextEdit>
#include <QProcess>
#include <QPushButton>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QThread>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>

static int g_pass = 0, g_fail = 0;
#define EXPECT(label, cond)                                                                        \
    do {                                                                                           \
        if (cond) {                                                                                \
            ++g_pass;                                                                              \
            std::printf("  [PASS] %s\n", label);                                                   \
        } else {                                                                                   \
            ++g_fail;                                                                              \
            std::printf("  [FAIL] %s\n", label);                                                   \
        }                                                                                          \
        std::fflush(stdout);                                                                       \
    } while (0)

namespace {
QWidget *g_win = nullptr;
QLocalSocket *g_sock = nullptr;
int g_id = 0;
QString g_ws;
QString g_cardDesc, g_cardWarn, g_cardPreview;
int g_refreshes = 0;
QJsonArray g_errors; // every failure reply, for the envelope check

void pump(int ms) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        QApplication::processEvents(QEventLoop::AllEvents, 10);
        QThread::msleep(2);
    }
}

QJsonObject readObj(int timeoutMs = 30000) {
    QElapsedTimer t;
    t.start();
    while (!g_sock->canReadLine() && t.elapsed() < timeoutMs)
        pump(5);
    if (!g_sock->canReadLine())
        return QJsonObject{{"timeout", true}};
    const QJsonObject o = QJsonDocument::fromJson(g_sock->readLine().trimmed()).object();
    if (o.contains("ok") && !o.value("ok").toBool())
        g_errors.append(o);
    return o;
}

void send(const QString &verb, const QJsonObject &args) {
    g_sock->write(QJsonDocument(QJsonObject{{"id", ++g_id}, {"verb", verb}, {"args", args}})
                      .toJson(QJsonDocument::Compact) +
                  '\n');
    g_sock->flush();
}

QFrame *liveCard(int timeoutMs) {
    QElapsedTimer t;
    t.start();
    do {
        for (QFrame *c : g_win->findChildren<QFrame *>(QStringLiteral("mcpApprovalCard")))
            if (c->isVisible())
                return c;
        pump(10);
    } while (t.elapsed() < timeoutMs);
    return nullptr;
}

// An answer that comes without a card.
QJsonObject call(const QString &verb, const QJsonObject &args = {}) {
    send(verb, args);
    const QJsonObject r = readObj();
    if (liveCard(50))
        return QJsonObject{{"unexpected_card", true}};
    return r;
}

// The host's user clicks Approve (or Deny) on the card.
QJsonObject approve(const QString &verb, const QJsonObject &args, bool yes = true) {
    send(verb, args);
    QFrame *card = liveCard(15000);
    if (!card)
        return QJsonObject{{"no_card", true}, {"early", readObj(200)}};
    auto text = [card](const char *name) {
        if (auto *l = card->findChild<QLabel *>(QLatin1String(name)))
            return l->text();
        if (auto *p = card->findChild<QPlainTextEdit *>(QLatin1String(name)))
            return p->toPlainText();
        return QString();
    };
    g_cardDesc = text("mcpApprovalDesc");
    g_cardWarn = text("mcpApprovalWarning");
    g_cardPreview = text("mcpApprovalPreview") + text("mcpApprovalPreviewFull");
    card->findChild<QPushButton *>(yes ? QStringLiteral("mcpApproveBtn")
                                       : QStringLiteral("mcpDenyBtn"))
        ->click();
    const QJsonObject r = readObj(120000);
    pump(30);
    return r;
}

bool ok(const QJsonObject &r) {
    return r.value(QLatin1String("ok")).toBool();
}
QString errOf(const QJsonObject &r) {
    return r.value(QLatin1String("error")).toString();
}
QString kindOf(const QJsonObject &r) {
    return r.value(QLatin1String("error_kind")).toString();
}
QJsonObject res(const QJsonObject &r) {
    return r.value(QLatin1String("result")).toObject();
}
QString actId(const QJsonObject &r) {
    return res(r).value(QLatin1String("activity_id")).toString();
}

bool writeFile(const QString &path, const QByteArray &bytes) {
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile f(path);
    return f.open(QIODevice::WriteOnly | QIODevice::Truncate) && f.write(bytes) == bytes.size();
}

QString readFile(const QString &path) {
    QFile f(path);
    return f.open(QIODevice::ReadOnly) ? QString::fromUtf8(f.readAll()) : QString();
}

QString gitIn(const QString &dir, const QStringList &args) {
    QProcess p;
    p.setWorkingDirectory(dir);
    p.setProcessChannelMode(QProcess::MergedChannels);
    p.start(QStringLiteral("git"), args);
    if (!p.waitForFinished(30000)) {
        p.kill();
        p.waitForFinished(2000);
        return QStringLiteral("<git timed out>");
    }
    return QString::fromUtf8(p.readAll()).trimmed();
}

// A card's description says the translated `tmpl` (the other arguments
// filled in) with `skip` left out: a repository path or an address, shown as
// the bridge words it. Card text is UI text: never English under a UI language.
bool cardSays(const QString &desc, const QString &tmpl, const QString &skip) {
    return desc.contains(tmpl.section(skip, 0, 0)) && desc.contains(tmpl.section(skip, 1));
}

// The engine's own record of an activity entry (not the wire's).
const GitActivityEntry *entryOf(const QString &repo, const QString &id) {
    GitEngine *e = GitEngineRegistry::instance()->findOpen(repo);
    return e ? e->activity().find(id) : nullptr;
}
} // namespace

int main(int argc, char *argv[]) {
    // Watchdog: a wedged socket or git process ends the run with a message.
    std::atomic<bool> finished{false};
    std::thread watchdog([&finished]() {
        for (int i = 0; i < 2400 && !finished.load(); ++i)
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        if (!finished.load()) {
            std::fprintf(stderr, "test_mcp_git_engine: WATCHDOG fired after 240 s\n");
            std::fflush(nullptr);
            std::_Exit(3);
        }
    });

    QTemporaryDir home;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", (home.path() + "/.config").toUtf8());
    qputenv("XDG_DATA_HOME", (home.path() + "/.local/share").toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", home.path().toUtf8());
    qputenv("USERPROFILE", home.path().toUtf8());
#endif
    // No identity in the global file: git_set_identity has to set it.
    const QString gitConfig = home.path() + "/gitconfig-test";
    writeFile(gitConfig, "[init]\n\tdefaultBranch = main\n[commit]\n\tgpgsign = false\n"
                         "[core]\n\tautocrlf = false\n[advice]\n\tdetachedHead = false\n");
    qputenv("GIT_CONFIG_GLOBAL", gitConfig.toUtf8());
    qputenv("GIT_CONFIG_NOSYSTEM", "1");
    qputenv("GIT_TERMINAL_PROMPT", "0");
    qunsetenv("GIT_AUTHOR_NAME");
    qunsetenv("GIT_AUTHOR_EMAIL");
    qunsetenv("GIT_COMMITTER_NAME");
    qunsetenv("GIT_COMMITTER_EMAIL");
    qunsetenv("EMAIL");
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QStandardPaths::setTestModeEnabled(true);
    QApplication app(argc, argv);
    std::printf("=== test_mcp_git_engine ===\n");

    if (QStandardPaths::findExecutable("git").isEmpty()) {
        std::printf("  [SKIP] git not available\n");
        finished = true;
        watchdog.join();
        return 0;
    }

    QTemporaryDir work;
    const QString base = QFileInfo(work.path()).canonicalFilePath();
    const QString repo = base + "/repo";
    const QString bare = base + "/server.git";
    QDir().mkpath(repo);
    const QStringList who{"-c", "user.name=Fixture", "-c", "user.email=fixture@example.invalid"};
    gitIn(base, {"init", "-q", "--bare", bare});
    gitIn(repo, {"init", "-q"});
    gitIn(repo, {"symbolic-ref", "HEAD", "refs/heads/main"});
    writeFile(repo + "/a.txt", "one\n");
    writeFile(repo + "/b.txt", "bee\n");
    writeFile(repo + "/m.txt", "line 1\nline 2\nline 3\n");
    gitIn(repo, {"add", "-A"});
    gitIn(repo, who + QStringList{"commit", "-q", "-m", "init"});
    gitIn(repo, {"remote", "add", "origin", bare});
    gitIn(repo, {"push", "-q", "-u", "origin", "main"});
    const QString init = gitIn(repo, {"rev-parse", "HEAD"});
    EXPECT("fixture: a repository pushed to a bare server",
           init.size() >= 40 && gitIn(base, {"--git-dir", bare, "rev-parse", "main"}) == init);

    g_win = new QWidget;
    g_win->resize(900, 600);
    g_win->show();
    g_ws = repo;

    McpEditorHost h;
    h.tabCount = [] { return 0; };
    h.approvalParent = [] { return g_win; };
    h.workspaceRoot = [] { return g_ws; };
    h.gitOp = [](const QString &op, const QJsonObject &, QString *err) -> QJsonObject {
        if (op == QLatin1String("refresh")) {
            ++g_refreshes;
            return {};
        }
        *err = QStringLiteral("not in this test");
        return {};
    };
    const QString name = QStringLiteral("np-mcp-git-%1").arg(QCoreApplication::applicationPid());
    auto *bridge = new McpBridge(h, nullptr, name, base);
    QLocalSocket sock;
    g_sock = &sock;
    sock.connectToServer(bridge->fullServerName());
    QElapsedTimer t;
    t.start();
    while (sock.state() != QLocalSocket::ConnectedState && t.elapsed() < 5000)
        pump(10);
    EXPECT("connected", sock.state() == QLocalSocket::ConnectedState);
    if (sock.state() != QLocalSocket::ConnectedState) {
        finished = true;
        watchdog.join();
        return 1;
    }
    readObj(); // greeting

    // ── read: repo info ──
    QJsonObject r = call("git_repo_info");
    EXPECT("git_repo_info: branch, upstream, remote, no identity yet",
           ok(r) && res(r).value("branch").toString() == "main" &&
               res(r).value("upstream").toString() == "origin/main" &&
               res(r).value("remotes").toArray().size() == 1 &&
               res(r).value("identity").toObject().value("email").toString().isEmpty());
    r = call("git_repo_info", {{"section", "everything"}});
    EXPECT("a bad enum is invalid_arguments, no card",
           !ok(r) && kindOf(r) == "invalid_arguments" &&
               errOf(r).contains("section must be one of"));
    r = call("git_repo_info", {{"sectoin", "all"}});
    EXPECT("an unknown argument is named",
           !ok(r) && errOf(r).contains("unknown argument 'sectoin'"));

    // ── stage, commit without identity, set identity, commit, undo ──
    writeFile(repo + "/a.txt", "one\ntwo\n");
    r = approve("git_stage", {{"paths", QJsonArray{"a.txt"}}});
    const QString stageId = actId(r);
    EXPECT("git_stage Approve: staged, logged, undoable",
           ok(r) && gitIn(repo, {"diff", "--cached", "--name-only"}) == "a.txt" &&
               !stageId.isEmpty() && res(r).value("can_undo").toBool());
    const GitActivityEntry *se = entryOf(repo, stageId);
    EXPECT("the engine logged the stage with source mcp",
           se && se->source == GitSource::Mcp && se->ok && se->canUndo());
    EXPECT("the host repaints the gutters after a change", g_refreshes > 0);

    r = call("git_commit", {{"message", "two"}});
    EXPECT("git_commit without a git identity is refused before a card, with a next step",
           !ok(r) && kindOf(r) == "refused" &&
               r.value("next_step").toString().contains("git_set_identity") &&
               r.contains("activity_id") && r.value("can_undo") == QJsonValue(false));
    r = approve("git_set_identity", {{"name", "Ada Tester"}, {"email", "ada@example.invalid"}});
    EXPECT("git_set_identity (repo scope) sets user.name / user.email in the repository",
           ok(r) && gitIn(repo, {"config", "--local", "user.name"}) == "Ada Tester" &&
               gitIn(repo, {"config", "--local", "user.email"}) == "ada@example.invalid" &&
               g_cardDesc.contains("Ada Tester"));
    r = approve("git_commit", {{"message", "two"}});
    const QString commitId = actId(r);
    const QString c2 = res(r).value("oid").toString();
    EXPECT("git_commit Approve: commit made, oid and files reported",
           ok(r) && c2 == gitIn(repo, {"rev-parse", "HEAD"}) &&
               res(r).value("files").toArray() == QJsonArray{"a.txt"} &&
               res(r).value("can_undo").toBool() && !res(r).value("undo").toString().isEmpty());
    const GitActivityEntry *ce = entryOf(repo, commitId);
    EXPECT("the commit's activity entry has source mcp",
           ce && ce->source == GitSource::Mcp && ce->action == "commit");

    r = call("git_undo", {{"activity_id", commitId}, {"dry_run", true}});
    EXPECT("git_undo dry_run says what it would do and changes nothing",
           ok(r) && res(r).value("dry_run").toBool() && !res(r).value("changed").toBool() &&
               !res(r).value("would").toString().isEmpty() &&
               gitIn(repo, {"rev-parse", "HEAD"}) == c2);
    r = approve("git_undo", {{"activity_id", commitId}});
    EXPECT("git_undo takes the MCP commit back through the engine; the change stays staged",
           ok(r) && gitIn(repo, {"rev-parse", "HEAD"}) == init &&
               gitIn(repo, {"diff", "--cached", "--name-only"}) == "a.txt" &&
               res(r).value("undid").toString() == commitId);
    ce = entryOf(repo, commitId);
    EXPECT("the engine marks the commit entry undone (by an mcp entry)",
           ce && ce->undone && !ce->undoneBy.isEmpty() && entryOf(repo, ce->undoneBy) &&
               entryOf(repo, ce->undoneBy)->source == GitSource::Mcp);
    r = call("git_undo", {{"activity_id", commitId}});
    EXPECT("undoing it twice is refused", !ok(r) && kindOf(r) == "refused");
    r = call("git_undo", {{"activity_id", "nope-123"}});
    EXPECT("an unknown activity id is not_found with a next step",
           !ok(r) && kindOf(r) == "not_found" && !r.value("next_step").toString().isEmpty());

    r = approve("git_commit", {{"message", "two again"}});
    const QString c3 = res(r).value("oid").toString();
    EXPECT("commit again", ok(r) && c3 == gitIn(repo, {"rev-parse", "HEAD"}));

    // ── push / fetch / pull ──
    r = approve("git_push", {});
    EXPECT("git_push: the server has the commit; the card says never forced",
           ok(r) && gitIn(base, {"--git-dir", bare, "rev-parse", "main"}) == c3 &&
               cardSays(g_cardDesc,
                        McpBridge::tr("git push: send '%1' to '%2' in %3 (network; never forced)")
                            .arg(QStringLiteral("main"), QStringLiteral("origin/main")),
                        QStringLiteral("%3")));
    r = approve("git_fetch", {});
    EXPECT("git_fetch", ok(r) && !actId(r).isEmpty());
    r = approve("git_pull", {});
    EXPECT("git_pull ff_only, up to date", ok(r) && res(r).value("mode").toString() == "ff_only");

    // ── activity paging ──
    r = call("git_activity", {{"limit", 2}});
    const QJsonArray page1 = res(r).value("entries").toArray();
    const QString cursor = res(r).value("next_cursor").toString();
    EXPECT("git_activity pages newest first with a cursor",
           ok(r) && page1.size() == 2 && !cursor.isEmpty() &&
               page1.at(0).toObject().value("action").toString() == "pull");
    r = call("git_activity", {{"limit", 2}, {"cursor", cursor}});
    const QJsonArray page2 = res(r).value("entries").toArray();
    EXPECT("the next page continues where the first stopped",
           ok(r) && page2.size() == 2 &&
               page2.at(0).toObject().value("activity_id") !=
                   page1.at(1).toObject().value("activity_id"));
    r = call("git_activity", {{"source", "mcp"}, {"limit", 100}});
    bool allMcp = true;
    for (const QJsonValue &v : res(r).value("entries").toArray())
        allMcp = allMcp && v.toObject().value("source").toString() == "mcp";
    EXPECT("git_activity source filter: every listed entry is mcp",
           ok(r) && res(r).value("entries").toArray().size() >= 6 && allMcp);
    r = call("git_activity", {{"activity_id", stageId}});
    EXPECT("one entry in detail: the git commands it ran",
           ok(r) && res(r).value("entry").toObject().value("commands").toArray().size() >= 1);

    // A refspec is not a branch name: "+main:keep" would force-move the
    // local branch keep (its commit lost) behind a card about pulling.
    {
        gitIn(repo, {"branch", "keep", "HEAD~1"});
        const QString keepTip = gitIn(repo, {"rev-parse", "keep"});
        for (const QString &bad : {QStringLiteral("+main:keep"), QStringLiteral("main:keep"),
                                   QStringLiteral(":keep")}) {
            for (const QString &mode : {QStringLiteral("ff_only"), QStringLiteral("merge")}) {
                send("git_pull", {{"remote", "origin"}, {"branch", bad}, {"mode", mode}});
                QFrame *card = liveCard(3000);
                if (card)
                    card->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"))->click();
                const QJsonObject pr = readObj(60000);
                EXPECT(qPrintable(QStringLiteral("git_pull branch '%1' (%2) is refused before a "
                                                 "card, keep is untouched")
                                      .arg(bad, mode)),
                       !card && !ok(pr) && kindOf(pr) == "invalid_arguments" &&
                           gitIn(repo, {"rev-parse", "keep"}) == keepTip);
            }
        }
        gitIn(repo, {"branch", "-D", "keep"});
    }

    // The push card names the branch the push really updates. With an
    // upstream of a different name on the same remote, git_push with
    // remote set pushes to the upstream, so the card must say so.
    {
        gitIn(repo, {"checkout", "-q", "-b", "local-name"});
        gitIn(repo, {"push", "-q", "-u", "origin", "local-name:server-name"});
        writeFile(repo + "/push-card.txt", "x\n");
        gitIn(repo, {"add", "push-card.txt"});
        gitIn(repo, {"commit", "-q", "-m", "push card"});
        const QString tip = gitIn(repo, {"rev-parse", "HEAD"});
        r = approve("git_push", {{"remote", "origin"}});
        const bool wentToUpstream =
            gitIn(base, {"--git-dir", bare, "rev-parse", "server-name"}) == tip;
        EXPECT("git_push with remote set: the card names the branch that was updated",
               ok(r) && wentToUpstream && g_cardDesc.contains("origin/server-name") &&
                   !g_cardDesc.contains("origin/local-name"));
        gitIn(repo, {"checkout", "-q", "main"});
    }

    // A card describes the branch as it was when shown. If the user switches
    // branch before approving, the approved change must not land on the
    // other branch (its commits would leave it behind a card about main).
    {
        const QString mainTip = gitIn(repo, {"rev-parse", "main"});
        const QString target = gitIn(repo, {"rev-parse", "main~1"});
        gitIn(repo, {"checkout", "-q", "-b", "card-other"});
        writeFile(repo + "/card-other.txt", "other work\n");
        gitIn(repo, {"add", "card-other.txt"});
        gitIn(repo, {"commit", "-q", "-m", "other work"});
        const QString otherTip = gitIn(repo, {"rev-parse", "HEAD"});
        gitIn(repo, {"checkout", "-q", "main"});
        send("git_reset", {{"target", target}, {"mode", "soft"}});
        QFrame *card = liveCard(15000);
        const QString desc =
            card ? card->findChild<QLabel *>(QStringLiteral("mcpApprovalDesc"))->text() : QString();
        gitIn(repo, {"checkout", "-q", "card-other"}); // while the card waits
        if (card)
            card->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"))->click();
        const QJsonObject rr = readObj(60000);
        pump(30);
        EXPECT("an approved reset never moves a branch its card didn't name",
               card &&
                   cardSays(desc,
                            McpBridge::tr("git reset --%1 in %2: move '%3' to %4")
                                .arg(QStringLiteral("soft"), QStringLiteral("%2"),
                                     QStringLiteral("main"), target.left(7)),
                            QStringLiteral("%2")) &&
                   !ok(rr) &&
                   gitIn(repo, {"rev-parse", "card-other"}) == otherTip &&
                   gitIn(repo, {"rev-parse", "main"}) == mainTip);
        if (ok(rr) || !card)
            std::printf("         card: %s\n         reply: %s\n", qPrintable(desc),
                        QJsonDocument(rr).toJson(QJsonDocument::Compact).constData());
        gitIn(repo, {"checkout", "-q", "-f", "main"});
        gitIn(repo, {"reset", "-q", "--hard", mainTip});
        gitIn(repo, {"branch", "-D", "card-other"});
    }

    // ── history ──
    r = call("git_history", {{"limit", 1}});
    EXPECT("git_history pages too", ok(r) && res(r).value("commits").toArray().size() == 1 &&
                                        res(r).value("next_cursor").toString() == "1");
    r = call("git_history", {{"commit", c3}});
    EXPECT(
        "git_history with commit: message and files",
        ok(r) &&
            res(r).value("commit").toObject().value("message").toString().contains("two again") &&
            res(r).value("commit").toObject().value("files").toArray().size() == 1);

    // ── reset: hard needs confirm; dry_run previews; undo restores ──
    writeFile(repo + "/b.txt", "local work\n");
    r = call("git_reset", {{"target", init}, {"mode", "hard"}});
    EXPECT("git_reset hard without confirm: needs_confirm, a preview, nothing changed",
           !ok(r) && kindOf(r) == "needs_confirm" &&
               r.value("preview").toObject().value("commits_leaving").toArray().size() == 1 &&
               gitIn(repo, {"rev-parse", "HEAD"}) == c3 &&
               readFile(repo + "/b.txt") == "local work\n");
    r = call("git_reset", {{"target", init}, {"mode", "hard"}, {"dry_run", true}});
    EXPECT("git_reset dry_run lists the commits leaving and the files discarded",
           ok(r) && res(r).value("dry_run").toBool() &&
               res(r).value("files_discarded").toArray() == QJsonArray{"b.txt"} &&
               gitIn(repo, {"rev-parse", "HEAD"}) == c3);
    r = approve("git_reset", {{"target", init}, {"mode", "hard"}, {"confirm", true}});
    const QString resetId = actId(r);
    EXPECT("git_reset hard with confirm, approved",
           ok(r) && gitIn(repo, {"rev-parse", "HEAD"}) == init &&
               readFile(repo + "/b.txt") == "bee\n" && !g_cardWarn.isEmpty());
    r = approve("git_undo", {{"activity_id", resetId}});
    if (!ok(r) && kindOf(r) == "needs_confirm") {
        const QJsonArray opts = r.value("options").toArray();
        const QString first =
            opts.isEmpty() ? QString() : opts.at(0).toObject().value("id").toString();
        r = approve("git_undo", {{"activity_id", resetId}, {"option", first}, {"confirm", true}});
    }
    EXPECT("undoing the reset brings back the commit and the local work",
           ok(r) && gitIn(repo, {"rev-parse", "HEAD"}) == c3 &&
               readFile(repo + "/b.txt") == "local work\n");

    // ── discard all needs confirm ──
    r = call("git_discard", {{"all", true}});
    EXPECT("git_discard all without confirm: needs_confirm, nothing discarded",
           !ok(r) && kindOf(r) == "needs_confirm" && readFile(repo + "/b.txt") == "local work\n");
    r = approve("git_discard", {{"paths", QJsonArray{"b.txt"}}});
    const QString discardId = actId(r);
    EXPECT("git_discard one file (no confirm needed), undoable",
           ok(r) && readFile(repo + "/b.txt") == "bee\n" && res(r).value("can_undo").toBool());
    r = approve("git_undo", {{"activity_id", discardId}});
    EXPECT("undoing the discard brings the local work back",
           ok(r) && readFile(repo + "/b.txt") == "local work\n");
    gitIn(repo, {"checkout", "--", "b.txt"});

    // ── rewrite history: dry run, needs_confirm, approve, undo ──
    for (int i = 1; i <= 3; ++i) {
        writeFile(repo + QStringLiteral("/r%1.txt").arg(i), "r\n");
        gitIn(repo, {"add", "-A"});
        gitIn(repo, {"commit", "-q", "-m", QStringLiteral("r%1").arg(i)});
    }
    const QString tip = gitIn(repo, {"rev-parse", "HEAD"});
    const QStringList three = gitIn(repo, {"rev-list", "--reverse", "-3", "HEAD"}).split('\n');
    const QJsonArray steps{
        QJsonObject{{"commit", three.value(0)}, {"op", "pick"}},
        QJsonObject{{"commit", three.value(2)}, {"op", "reword"}, {"message", "third, moved"}},
        QJsonObject{{"commit", three.value(1)}, {"op", "squash"}}};
    r = call("git_rewrite_history", {{"steps", steps}, {"dry_run", true}});
    EXPECT("git_rewrite_history dry_run returns the planned history",
           ok(r) && res(r).value("plan").toObject().value("plan").toArray().size() == 2 &&
               res(r).value("plan").toObject().value("reordered").toBool() &&
               gitIn(repo, {"rev-parse", "HEAD"}) == tip);
    r = call("git_rewrite_history", {{"steps", steps}});
    EXPECT("without confirm: needs_confirm with the plan, nothing changed",
           !ok(r) && kindOf(r) == "needs_confirm" && r.value("plan").isObject() &&
               gitIn(repo, {"rev-parse", "HEAD"}) == tip);
    r = call("git_rewrite_history",
             {{"steps", QJsonArray{QJsonObject{{"commit", three.value(2)}, {"op", "fixup"}}}}});
    EXPECT("an unknown op is invalid_arguments", !ok(r) && kindOf(r) == "invalid_arguments");
    r = approve("git_rewrite_history", {{"steps", steps}, {"confirm", true}});
    const QString rewriteId = actId(r);
    EXPECT("approved rewrite: two commits, the reworded one on top",
           ok(r) && gitIn(repo, {"log", "-1", "--format=%s"}) == "third, moved" &&
               gitIn(repo, {"rev-list", "--count", c3 + "..HEAD"}) == "2" &&
               res(r).value("can_undo").toBool());
    r = approve("git_undo", {{"activity_id", rewriteId}});
    EXPECT("undoing the rewrite restores the old history exactly",
           ok(r) && gitIn(repo, {"rev-parse", "HEAD"}) == tip);
    r = call("git_rewrite_history",
             {{"steps", QJsonArray{QJsonObject{{"commit", c3}, {"op", "reword"}, {"message", "x"}},
                                   QJsonObject{{"commit", three.value(0)}, {"op", "pick"}},
                                   QJsonObject{{"commit", three.value(1)}, {"op", "pick"}},
                                   QJsonObject{{"commit", three.value(2)}, {"op", "pick"}}}},
              {"confirm", true}});
    EXPECT("rewriting a pushed commit without allow_pushed: needs_confirm, suggests git_revert",
           !ok(r) && kindOf(r) == "needs_confirm" &&
               r.value("next_step").toString().contains("git_revert") &&
               gitIn(repo, {"rev-parse", "HEAD"}) == tip);

    // ── tags ──
    r = approve("git_tag", {{"action", "create"}, {"name", "v1"}, {"message", "first"}});
    EXPECT("git_tag create (annotated)", ok(r) && gitIn(repo, {"cat-file", "-t", "v1"}) == "tag");
    r = approve("git_tag", {{"action", "push"}, {"name", "v1"}});
    EXPECT("git_tag push: the server has the tag",
           ok(r) && !gitIn(base, {"--git-dir", bare, "rev-parse", "--verify", "-q", "refs/tags/v1"})
                         .isEmpty());
    r = approve("git_tag", {{"action", "delete"}, {"name", "v1"}});
    const QString tagDel = actId(r);
    EXPECT("git_tag delete (here only)", ok(r) && gitIn(repo, {"tag", "--list", "v1"}).isEmpty());
    r = approve("git_undo", {{"activity_id", tagDel}});
    EXPECT("undo brings the tag back", ok(r) && gitIn(repo, {"tag", "--list", "v1"}) == "v1");

    // ── remotes ──
    r = call("git_remote", {{"action", "test"}, {"name", "origin"}});
    EXPECT("git_remote test of a configured remote: reachable, no card, nothing logged",
           ok(r) && res(r).value("reachable").toBool() && res(r).value("activity_id").isNull());
    r = approve("git_remote", {{"action", "test"}, {"url", bare}}, false);
    EXPECT("testing a new address waits for the card (Deny: no request)",
           errOf(r) == "denied by user" &&
               cardSays(g_cardDesc,
                        McpBridge::tr(
                            "check that %1 answers (git ls-remote; network; nothing changes)"),
                        QStringLiteral("%1")));
    r = approve("git_remote", {{"action", "test"}, {"url", bare}});
    EXPECT("approved: the address answers", ok(r) && res(r).value("reachable").toBool());
    r = call("git_remote",
             {{"action", "add"}, {"name", "mirror"}, {"url", "ext::sh -c touch% /tmp/x"}});
    EXPECT("a transport-helper address is refused before a card",
           !ok(r) && kindOf(r) == "invalid_arguments");
    r = approve("git_remote", {{"action", "add"}, {"name", "mirror"}, {"url", bare}});
    EXPECT("git_remote add", ok(r) && gitIn(repo, {"remote"}).contains("mirror"));
    r = approve("git_remote", {{"action", "rename"}, {"name", "mirror"}, {"new_name", "backup"}});
    EXPECT("git_remote rename", ok(r) && gitIn(repo, {"remote"}).contains("backup"));
    r = approve("git_remote", {{"action", "remove"}, {"name", "backup"}});
    const QString rmRemote = actId(r);
    EXPECT("git_remote remove", ok(r) && !gitIn(repo, {"remote"}).contains("backup"));
    r = approve("git_undo", {{"activity_id", rmRemote}});
    EXPECT("undo adds the remote back", ok(r) && gitIn(repo, {"remote"}).contains("backup"));

    // ── remote branches: publish, delete needs confirm, undo ──
    gitIn(repo, {"branch", "topic"});
    r = approve("git_remote_branch",
                {{"action", "publish"}, {"branch", "topic"}, {"remote", "origin"}});
    EXPECT("publish topic: on the server and linked",
           ok(r) &&
               !gitIn(base, {"--git-dir", bare, "rev-parse", "--verify", "-q", "refs/heads/topic"})
                    .isEmpty() &&
               gitIn(repo, {"rev-parse", "--abbrev-ref", "topic@{u}"}) == "origin/topic");
    r = call("git_remote_branch", {{"action", "delete"}, {"branch", "origin/topic"}});
    EXPECT("deleting a server branch without confirm: needs_confirm, still there",
           !ok(r) && kindOf(r) == "needs_confirm" &&
               r.value("preview").toObject().value("would_delete").toString() == "origin/topic" &&
               !gitIn(base, {"--git-dir", bare, "rev-parse", "--verify", "-q", "refs/heads/topic"})
                    .isEmpty());
    r = approve("git_remote_branch",
                {{"action", "delete"}, {"branch", "origin/topic"}, {"confirm", true}});
    const QString rbDel = actId(r);
    EXPECT("confirmed and approved: gone from the server",
           ok(r) &&
               gitIn(base, {"--git-dir", bare, "rev-parse", "--verify", "-q", "refs/heads/topic"})
                   .isEmpty());
    r = approve("git_undo", {{"activity_id", rbDel}});
    EXPECT("undo uploads it again", ok(r) && !gitIn(base, {"--git-dir", bare, "rev-parse",
                                                           "--verify", "-q", "refs/heads/topic"})
                                                  .isEmpty());

    // ── branches: rename, delete unmerged needs confirm ──
    gitIn(repo, {"checkout", "-q", "-b", "side"});
    writeFile(repo + "/side.txt", "side\n");
    gitIn(repo, {"add", "side.txt"});
    gitIn(repo, {"commit", "-q", "-m", "side work"});
    const QString sideTip = gitIn(repo, {"rev-parse", "HEAD"});
    gitIn(repo, {"checkout", "-q", "main"});
    r = approve("git_branch_manage",
                {{"action", "rename"}, {"name", "side"}, {"new_name", "side2"}});
    EXPECT("git_branch_manage rename",
           ok(r) && gitIn(repo, {"branch", "--list", "side2"}).contains("side2"));
    r = approve("git_branch_manage", {{"action", "delete"}, {"name", "side2"}});
    EXPECT("deleting an unmerged branch: the engine asks for confirm, branch kept",
           !ok(r) && kindOf(r) == "needs_confirm" &&
               r.value("next_step").toString().contains("confirm") &&
               gitIn(repo, {"rev-parse", "side2"}) == sideTip);
    r = approve("git_branch_manage", {{"action", "delete"}, {"name", "side2"}, {"confirm", true}});
    const QString brDel = actId(r);
    EXPECT("with confirm: deleted", ok(r) && gitIn(repo, {"branch", "--list", "side2"}).isEmpty());
    r = approve("git_undo", {{"activity_id", brDel}});
    EXPECT("undo brings the branch back at the same commit",
           ok(r) && gitIn(repo, {"rev-parse", "side2"}) == sideTip);

    // ── merge with a conflict, resolve, continue ──
    gitIn(repo, {"checkout", "-q", "-b", "other"});
    writeFile(repo + "/m.txt", "line 1\nTHEIRS\nline 3\n");
    gitIn(repo, {"commit", "-q", "-am", "theirs"});
    gitIn(repo, {"checkout", "-q", "main"});
    writeFile(repo + "/m.txt", "line 1\nOURS\nline 3\n");
    gitIn(repo, {"commit", "-q", "-am", "ours"});
    r = approve("git_merge", {{"ref", "other"}});
    EXPECT("git_merge stops on a conflict: error_kind conflict with a next step",
           !ok(r) && kindOf(r) == "conflict" &&
               r.value("next_step").toString().contains("git_conflict"));
    r = call("git_conflict", {{"action", "abort"}});
    EXPECT("git_conflict abort without confirm: needs_confirm",
           !ok(r) && kindOf(r) == "needs_confirm");
    r = call("git_conflict", {{"action", "continue"}});
    EXPECT("continue with conflicts left is refused", !ok(r) && kindOf(r) == "conflict");
    r = approve("git_conflict", {{"action", "keep_theirs"}, {"paths", QJsonArray{"m.txt"}}});
    EXPECT("keep_theirs resolves the file",
           ok(r) && readFile(repo + "/m.txt") == "line 1\nTHEIRS\nline 3\n" &&
               res(r).value("activity_ids").toArray().size() == 1);
    r = approve("git_conflict", {{"action", "continue"}});
    EXPECT("continue finishes the merge",
           ok(r) && gitIn(repo, {"rev-list", "--parents", "-1", "HEAD"}).split(' ').size() == 3);

    // ── revert / cherry-pick ──
    const QString beforeRevert = gitIn(repo, {"rev-parse", "HEAD"});
    r = approve("git_revert", {{"commit", c3}});
    EXPECT("git_revert adds a commit that undoes it",
           ok(r) && gitIn(repo, {"rev-parse", "HEAD~1"}) == beforeRevert &&
               readFile(repo + "/a.txt") == "one\n");
    r = approve("git_cherry_pick", {{"commit", sideTip}});
    EXPECT("git_cherry_pick copies the side commit",
           ok(r) && readFile(repo + "/side.txt") == "side\n");

    // ── stash push / apply / drop, undo the drop ──
    writeFile(repo + "/b.txt", "stash this\n");
    r = approve("git_stash", {{"action", "push"}, {"message", "wip"}});
    EXPECT("git_stash push", ok(r) && readFile(repo + "/b.txt") == "bee\n");
    r = approve("git_stash", {{"action", "apply"}});
    EXPECT("git_stash apply keeps the stash", ok(r) &&
                                                  readFile(repo + "/b.txt") == "stash this\n" &&
                                                  gitIn(repo, {"stash", "list"}).contains("wip"));
    gitIn(repo, {"checkout", "--", "b.txt"});
    r = approve("git_stash", {{"action", "drop"}, {"index", 0}});
    const QString dropId = actId(r);
    EXPECT("git_stash drop",
           ok(r) && gitIn(repo, {"stash", "list"}).isEmpty() && res(r).value("can_undo").toBool());
    r = approve("git_undo", {{"activity_id", dropId}});
    EXPECT("undo brings the dropped stash back",
           ok(r) && gitIn(repo, {"stash", "list"}).contains("wip"));
    r = call("git_stash", {{"action", "pop"}, {"message", "x"}});
    EXPECT("message is only for push", !ok(r) && kindOf(r) == "invalid_arguments");

    // ── clone / init ──
    const QString cloneDir = base + "/cloned";
    r = approve("git_clone", {{"url", bare}, {"folder", cloneDir}});
    EXPECT("git_clone reports the new repository's path",
           ok(r) &&
               QFileInfo(res(r).value("path").toString()).canonicalFilePath() ==
                   QFileInfo(cloneDir).canonicalFilePath() &&
               QFileInfo::exists(cloneDir + "/a.txt"));
    r = call("git_clone", {{"url", bare}, {"folder", repo}});
    EXPECT("cloning into a non-empty folder is refused before a card",
           !ok(r) && kindOf(r) == "refused" && !r.value("next_step").toString().isEmpty());
    r = call("git_clone", {{"url", bare}, {"folder", home.path() + "/.ssh/x"}});
    EXPECT("cloning under ~/.ssh is refused", !ok(r) && kindOf(r) == "refused");
    const QString fresh = base + "/fresh";
    QDir().mkpath(fresh);
    r = approve("git_init", {{"folder", fresh}});
    EXPECT("git_init makes a repository and reports its path",
           ok(r) && QFileInfo::exists(fresh + "/.git") &&
               !res(r).value("path").toString().isEmpty());

    // ── a folder that is not a repository ──
    const QString plain = base + "/plain";
    QDir().mkpath(plain);
    g_ws = plain;
    r = call("git_stage", {{"all", true}});
    EXPECT("outside a repository: not_a_repo, next step git_init",
           !ok(r) && kindOf(r) == "not_a_repo" &&
               r.value("next_step").toString().contains("git_init"));
    g_ws = repo;

    // ── deny ──
    writeFile(repo + "/b.txt", "deny me\n");
    r = approve("git_stage", {{"paths", QJsonArray{"b.txt"}}}, false);
    EXPECT("Deny: nothing staged", errOf(r) == "denied by user" &&
                                       gitIn(repo, {"diff", "--cached", "--name-only"}).isEmpty());

    // ── the envelope: every engine-verb failure has error_kind, activity_id, can_undo ──
    int bad = 0;
    for (const QJsonValue &v : g_errors) {
        const QJsonObject o = v.toObject();
        if (o.value("error").toString() == "denied by user")
            continue; // the card's own answer; the sidecar classifies it
        if (o.value("error_kind").toString().isEmpty() || !o.contains("activity_id") ||
            !o.contains("can_undo") || o.value("error").toString().isEmpty()) {
            ++bad;
            std::printf("    envelope missing fields: %s\n",
                        QJsonDocument(o).toJson(QJsonDocument::Compact).constData());
        }
    }
    EXPECT(qPrintable(QStringLiteral("every one of %1 failures carries error_kind, activity_id, "
                                     "can_undo")
                          .arg(g_errors.size())),
           bad == 0 && g_errors.size() >= 15);

    sock.disconnectFromServer();
    delete bridge;
    delete g_win;
    GitEngineRegistry::instance()->closeAll();
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    finished = true;
    watchdog.join();
    return g_fail == 0 ? 0 : 1;
}
