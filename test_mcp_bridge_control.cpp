// SPDX-License-Identifier: GPL-3.0-or-later
//
// v0.1.133 Phase 3 bridge verbs (git writes, Noter, settings, data, REST)
// against a FAKE host: argument checks, deny-list refusals before any card,
// card wording, Deny, async completion. The real-app behaviour is in
// test_mcp_host_control.cpp. Offscreen, no POSIX headers, no QMessageBox.
// v0.1.141: the git verbs run through the real GitEngine, so the workspace
// is a real repository (isolated git config) with a bare "server";
// git_hunk / resolve_conflict / list_* still use the fake host.

#include "dbconnections.h"
#include "mcp_bridge.h"
#include "src/git_branch_name.h"

#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFrame>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLocalSocket>
#include <QPlainTextEdit>
#include <QProcess>
#include <QPushButton>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QThread>
#include <QTimer>
#include <QWidget>

#include <cstdio>
#include <functional>

static int g_pass = 0, g_fail = 0;
#define EXPECT(label, cond) \
    do { if (cond) { ++g_pass; std::printf("  [PASS] %s\n", label); } \
         else      { ++g_fail; std::printf("  [FAIL] %s\n", label); } \
         std::fflush(stdout); } while (0)

namespace {
QWidget *g_win = nullptr;
QLocalSocket *g_sock = nullptr;
int g_id = 0;
QStringList g_ops;          // every host op the bridge ran, "area:op"
QJsonObject g_lastArgs;     // args of the last write op
QJsonObject g_gitCtx;       // what gitOp("context") answers
QString g_cardDesc, g_cardWarn, g_cardPreview;

// Approval-card wording is UI text (the card is in the window; nothing on it
// goes over the socket). Under a UI language (scripts/i18n-suite.sh) it is
// translated, so English wording is checked only while the card heading is
// English. Names, paths, hosts, SQL and file lists the card quotes, and every
// reply on the wire, are checked in any language.
// The card text is McpBridge's `source` in the UI language, %1..%9 filled in.
bool cardFills(const QString &card, const char *source, int n) {
    QString p = QRegularExpression::escape(QCoreApplication::translate("McpBridge", source, nullptr, n));
    p.replace(QRegularExpression(QStringLiteral("\\\\%\\d")), QStringLiteral(".+"));
    return QRegularExpression(p).match(card).hasMatch();
}

bool cardSays(const QString &card, const char *wording) {
    static const char kHeading[] = "AI tool (MCP) requests: %1";
    static const bool english =
        QCoreApplication::translate("McpBridge", kHeading) == QLatin1String(kHeading);
    return !english || card.contains(QLatin1String(wording));
}

void pump(int ms) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        QApplication::processEvents(QEventLoop::AllEvents, 10);
        QThread::msleep(2);
    }
}

QJsonObject readObj(int timeoutMs = 5000) {
    QElapsedTimer t;
    t.start();
    while (!g_sock->canReadLine() && t.elapsed() < timeoutMs) pump(5);
    if (!g_sock->canReadLine()) return QJsonObject{{"timeout", true}};
    return QJsonDocument::fromJson(g_sock->readLine().trimmed()).object();
}

void send(const QString &verb, const QJsonObject &args) {
    g_sock->write(QJsonDocument(QJsonObject{{"id", ++g_id}, {"verb", verb}, {"args", args}})
                      .toJson(QJsonDocument::Compact) + '\n');
    g_sock->flush();
}

QFrame *liveCard(int timeoutMs) {
    QElapsedTimer t;
    t.start();
    do {
        for (QFrame *c : g_win->findChildren<QFrame *>(QStringLiteral("mcpApprovalCard")))
            if (c->isVisible()) return c;
        pump(10);
    } while (t.elapsed() < timeoutMs);
    return nullptr;
}

// Immediate answer, and no card was raised for it.
QJsonObject call(const QString &verb, const QJsonObject &args = {}) {
    send(verb, args);
    const QJsonObject r = readObj();
    if (liveCard(50)) return QJsonObject{{"unexpected_card", true}};
    return r;
}

// Tab state the fake host reports (R7 / R18).
bool g_modified = false;
bool g_reports = true;
QByteArray g_rev = "r0";

QJsonObject callCard(const QString &verb, const QJsonObject &args, bool approve,
                     const std::function<void()> &whileWaiting = {}) {
    send(verb, args);
    QFrame *card = liveCard(3000);
    if (!card) return QJsonObject{{"no_card", true}, {"early", readObj(200)}};
    if (whileWaiting) whileWaiting();
    auto text = [card](const char *name) {
        if (auto *l = card->findChild<QLabel *>(QLatin1String(name))) return l->text();
        if (auto *p = card->findChild<QPlainTextEdit *>(QLatin1String(name))) return p->toPlainText();
        return QString();
    };
    g_cardDesc = text("mcpApprovalDesc");
    g_cardWarn = text("mcpApprovalWarning");
    g_cardPreview = text("mcpApprovalPreview") + text("mcpApprovalPreviewFull");
    card->findChild<QPushButton *>(approve ? QStringLiteral("mcpApproveBtn")
                                           : QStringLiteral("mcpDenyBtn"))->click();
    const QJsonObject r = readObj();
    pump(30);
    return r;
}

bool ok(const QJsonObject &r) { return r.value(QLatin1String("ok")).toBool(); }
QString errOf(const QJsonObject &r) { return r.value(QLatin1String("error")).toString(); }
QJsonObject res(const QJsonObject &r) { return r.value(QLatin1String("result")).toObject(); }
bool ran(const QString &op) { return g_ops.contains(op); }

QString g_ws; // what the host reports as the workspace folder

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

bool writeFile(const QString &path, const QByteArray &bytes) {
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile f(path);
    return f.open(QIODevice::WriteOnly | QIODevice::Truncate) && f.write(bytes) == bytes.size();
}
} // namespace

int main(int argc, char *argv[]) {
    QTemporaryDir home;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", (home.path() + "/.config").toUtf8());
    qputenv("XDG_DATA_HOME", (home.path() + "/.local/share").toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", home.path().toUtf8());
    qputenv("USERPROFILE", home.path().toUtf8());
#endif
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QStandardPaths::setTestModeEnabled(true);
    QApplication app(argc, argv);
    std::printf("=== test_mcp_bridge_control ===\n");

    QTemporaryDir work;
    const QString repo = QDir(work.path()).absoluteFilePath(QStringLiteral("repo"));
    const QString notes = QDir(work.path()).absoluteFilePath(QStringLiteral("Noter"));
    QDir().mkpath(repo);

    // A real repository: git never reads the user's or the system's config.
    const QString gitConfig = home.path() + "/gitconfig-test";
    writeFile(gitConfig, "[user]\n\tname = Test User\n\temail = test@example.invalid\n"
                         "[init]\n\tdefaultBranch = main\n[commit]\n\tgpgsign = false\n"
                         "[core]\n\tautocrlf = false\n");
    qputenv("GIT_CONFIG_GLOBAL", gitConfig.toUtf8());
    qputenv("GIT_CONFIG_NOSYSTEM", "1");
    qputenv("GIT_TERMINAL_PROMPT", "0");
    const QString bare = work.path() + "/remote.git";
    gitIn(work.path(), {"init", "-q", "--bare", bare});
    gitIn(repo, {"init", "-q"});
    gitIn(repo, {"symbolic-ref", "HEAD", "refs/heads/main"});
    writeFile(repo + "/a.txt", "a\n");
    writeFile(repo + "/b.txt", "b\n");
    writeFile(repo + "/d.txt", "d\n");
    gitIn(repo, {"add", "-A"});
    gitIn(repo, {"commit", "-q", "-m", "init"});
    gitIn(repo, {"remote", "add", "origin", bare});
    gitIn(repo, {"push", "-q", "-u", "origin", "main"});
    gitIn(repo, {"branch", "dev"});
    writeFile(repo + "/b.txt", "stash me\n");
    gitIn(repo, {"stash", "push", "-q", "-m", "s1"});
    writeFile(repo + "/a.txt", "a2\n");
    gitIn(repo, {"add", "a.txt"});
    writeFile(repo + "/b.txt", "b2\n");
    writeFile(repo + "/d.txt", "d2\n");
    writeFile(repo + "/c.txt", "c\n");
    writeFile(repo + "/.env", "SECRET=1\n");
    auto staged = [repo]() { return gitIn(repo, {"diff", "--cached", "--name-only"}).split('\n'); };
    const bool fixture = gitIn(repo, {"rev-parse", "--abbrev-ref", "@{u}"}) == "origin/main" &&
                         gitIn(repo, {"stash", "list"}).contains("s1") &&
                         staged() == QStringList{"a.txt"};
    g_ws = repo;
    writeFile(notes + "/Inbox/n1.html", "<html><body><h1>One</h1></body></html>");
    writeFile(notes + "/Trash/.trashed-1-n2.html", "<html><body><h1>Two</h1></body></html>");
    QDir().mkpath(home.path() + "/.ssh");

    g_win = new QWidget;
    g_win->resize(800, 500);
    g_win->show();

    g_gitCtx = QJsonObject{{"repo_root", repo}, {"branch", "main"},
                           {"upstream", "origin/main"}, {"upstream_remote", "origin"},
                           {"staged", QJsonArray{"a.txt"}}, {"modified", QJsonArray{"b.txt", "d.txt"}},
                           {"untracked", QJsonArray{"c.txt", ".env"}}, {"conflicts", QJsonArray{"m.txt"}},
                           {"branches", QJsonArray{"main", "dev"}}, {"stash_count", 1}};

    McpEditorHost h;
    h.tabCount = [] { return 1; };
    h.tabTitle = [](int) { return QStringLiteral("api.http"); };
    h.tabPath = [](int) { return QString(); };
    h.tabText = [](int) { return QStringLiteral("GET http://127.0.0.1/a\n"); };
    h.tabModified = [](int) { return g_modified; };
    h.tabReportsModified = [](int) { return g_reports; };
    h.tabRevision = [](int) { return g_rev; };
    h.approvalParent = [] { return g_win; };
    h.notesRoot = [notes] { return notes; };
    h.workspaceRoot = [] { return g_ws; };
    h.recentFiles = [] { return QStringList{"/a", "/b"}; };
    auto record = [](const QString &area, const QString &op, const QJsonObject &a) {
        g_ops << area + QLatin1Char(':') + op;
        g_lastArgs = a;
    };
    h.gitOp = [record](const QString &op, const QJsonObject &a, QString *err) -> QJsonObject {
        if (op == QLatin1String("context")) return g_gitCtx;
        if (op == QLatin1String("list_hunks"))
            return {{"hunks", QJsonArray{QJsonObject{{"index", 0}, {"header", "@@ -1 +1 @@"},
                                                     {"diff", "@@ -1 +1 @@\n-old\n+new"},
                                                     {"fingerprint", "fp-hunk"}}}}};
        if (op == QLatin1String("list_conflicts") && a.contains("path"))
            return {{"regions", QJsonArray{QJsonObject{{"start_line", 2}, {"end_line", 6},
                                                       {"ours", "x\n"}, {"theirs", "y\n"},
                                                       {"fingerprint", "fp-region"}}}}};
        record("git", op, a);
        Q_UNUSED(err);
        return {{"done", op}};
    };
    h.noterOp = [record](const QString &op, const QJsonObject &a, QString *err) -> QJsonObject {
        if (op == QLatin1String("export_formats")) return {{"formats", QJsonArray{"markdown"}}};
        if (op == QLatin1String("reminder_info")) {
            if (a.value("id").toString() != QLatin1String("r1")) *err = "no reminder with id";
            return {{"note_title", "One"}, {"due_iso", "2030-01-01T10:00:00Z"}};
        }
        record("noter", op, a);
        return {{"done", op}};
    };
    h.settingsOp = [record](const QString &op, const QJsonObject &a, QString *err) -> QJsonObject {
        if (op == QLatin1String("get_preferences"))
            return {{"preferences", QJsonObject{{"tab_width", 4}, {"font_size", 11},
                                                {"aiApiKey", "LEAKED"}, {"aiBaseUrl", "http://x"}}}};
        if (op == QLatin1String("check_font")) {
            if (a.value("value").toString() != QLatin1String("Mono")) *err = "font family not installed";
            return {};
        }
        record("settings", op, a);
        return {{"done", op}};
    };
    h.dataOp = [record](const QString &op, const QJsonObject &a, QString *err) -> QJsonObject {
        if (op == QLatin1String("connection_info")) {
            if (a.value("connection_name").toString() != QLatin1String("db")) {
                *err = "no connection named";
                return {};
            }
            return {{"name", "db"}, {"driver", "QPSQL"}, {"host", "db.internal"}, {"port", 5432},
                    {"database", "app"}, {"username", "me"}, {"has_password", true},
                    {"has_options", false}};
        }
        if (op == QLatin1String("classify_sql")) {
            // The REAL gate, so the hard-fail list is tested end to end.
            const auto v = DbConnections::classifyApprovedWrite(a.value("sql").toString(), "QPSQL");
            return {{"single_statement", v.singleStatement}, {"statement_count", v.statementCount},
                    {"mutation", v.mutation}, {"read_only", v.readOnly},
                    {"hard_fail", v.hardFail}, {"reason", v.hardFail ? v.hardReason : v.reason}};
        }
        record("data", op, a);
        return {{"done", op}};
    };
    h.dataAsync = [record](const QString &op, const QJsonObject &a, McpEditorHost::Done done) {
        record("data", op, a);
        done({{"ok", true}}, QString());
    };
    h.restOp = [record](const QString &op, const QJsonObject &a, QString *) -> QJsonObject {
        if (op == QLatin1String("resolve_request")) {
            if (a.contains("text"))
                return {{"method", "GET"}, {"url", "http://127.0.0.1/a"}, {"headers", QJsonArray()}};
            return {{"method", a.value("method")}, {"url", a.value("url")},
                    {"headers", a.value("headers")}, {"body", a.value("body")}};
        }
        record("rest", op, a);
        return {{"done", op}};
    };
    h.restAsync = [record](const QString &op, const QJsonObject &a, McpEditorHost::Done done) {
        record("rest", op, a);
        done({{"status", 200}}, QString());
    };
    h.tabAction = [record](int, const QString &op, const QJsonObject &a, QString *) -> QJsonObject {
        record("tab", op, a);
        return {};
    };
    h.editTab = [record](int, const QString &op, const QJsonObject &a, QString *) -> QJsonObject {
        record("tabedit", op, a);
        return {};
    };
    h.insertText = [record](int, int, int, const QString &t) {
        record("tab", "insert_text", {{"text", t}});
        return true;
    };
    h.miscOp = [record](const QString &op, const QJsonObject &a, QString *) -> QJsonObject {
        if (op == QLatin1String("hex_bytes"))
            return {{"base64", QString::fromLatin1(QByteArray("Hello, world!\n").toBase64())},
                    {"total_size", 14}, {"source", "x"}};
        record("misc", op, a);
        return {{"cleared", 2}};
    };

    const QString name = QStringLiteral("np-mcp-ctl-%1").arg(QCoreApplication::applicationPid());
    McpBridge bridge(h, nullptr, name, work.path());
    QLocalSocket sock;
    g_sock = &sock;
    sock.connectToServer(bridge.fullServerName());
    QElapsedTimer t;
    t.start();
    while (sock.state() != QLocalSocket::ConnectedState && t.elapsed() < 5000) pump(10);
    EXPECT("connected", sock.state() == QLocalSocket::ConnectedState);
    if (sock.state() != QLocalSocket::ConnectedState) return 1;
    readObj(); // greeting

    // ── git: refusals before any card ──
    EXPECT("git fixture: a repository with an upstream, a stash and a.txt staged", fixture);
    QJsonObject r = call("git_stage", {{"paths", QJsonArray{".env"}}});
    EXPECT("staging .env is refused (deny-list), no card",
           !ok(r) && errOf(r).contains("credential deny-list") && !staged().contains(".env"));
    r = call("git_stage", {{"paths", QJsonArray{"-A"}}});
    EXPECT("a path starting with '-' is refused", !ok(r) && errOf(r).contains("'-'"));
    r = call("git_stage", {{"paths", QJsonArray{"./-A"}}});
    EXPECT("./-A is refused too (option injection after cleaning)", !ok(r) && errOf(r).contains("'-'"));
    r = call("git_stage", {{"paths", QJsonArray{"../outside.txt"}}});
    EXPECT("a path escaping the repo is refused", !ok(r) && errOf(r).contains("outside"));
    r = call("git_stage", {{"paths", QJsonArray{".git/config"}}});
    EXPECT("a path inside .git is refused", !ok(r));
    r = call("git_stage", {{"paths", QJsonArray{"zzz.txt"}}});
    EXPECT("staging an unchanged file is refused", !ok(r) && errOf(r).contains("nothing to stage"));
    r = call("git_discard", {{"paths", QJsonArray{"c.txt"}}});
    EXPECT("discarding an untracked file is refused (no git clean)",
           !ok(r) && errOf(r).contains("never deletes untracked"));
    r = call("git_push", {{"force", true}});
    EXPECT("git_push has no force argument (and never forces)",
           !ok(r) && r.value("error_kind").toString() == "invalid_arguments" &&
               errOf(r).contains("unknown argument 'force'"));
    r = call("git_checkout", {{"name", "nope"}});
    EXPECT("checkout of an unknown branch is refused", !ok(r) && errOf(r).contains("no local branch"));
    r = call("git_branch_create", {{"name", "-D"}});
    EXPECT("a branch name starting with '-' is refused", !ok(r) && errOf(r).contains("invalid branch"));
    // Branch names in other scripts are fine (git check-ref-format accepts
    // them); everything the old ASCII regex refused for safety stays refused.
    for (const QString &good : {QString::fromUtf8("फ़ीचर/नया-काम"), QString::fromUtf8("सुधार-२०२६"),
                                QString::fromUtf8("क्\u200Dष"), QString::fromUtf8("修正/バグ"),
                                QString::fromUtf8("caf\u00e9"), QString::fromUtf8("e\u0301t\u00e9"),
                                QString::fromUtf8("\U0001D538-math")}) {
        r = callCard("git_branch_create", {{"name", good}}, false);
        // The card shows a joiner as a visible escape, never hidden.
        const bool shown = good.contains(QChar(0x200D))
                               ? g_cardDesc.contains(QString::fromUtf8("क्")) &&
                                     !g_cardDesc.contains(QChar(0x200D))
                               : g_cardDesc.contains(good);
        EXPECT(qPrintable("a non-ASCII branch name reaches the card: " + good),
               errOf(r) == "denied by user" && shown);
    }
    for (const QString &bad : {QString::fromUtf8("नया काम"), QString::fromUtf8("नया\u00a0काम"),
                               QString::fromUtf8("नया\u202eकाम"), QString::fromUtf8("नया\u200bकाम"),
                               QString::fromUtf8("नया\ufeffकाम"), QString::fromUtf8("नया\u0085काम"),
                               QString::fromUtf8("नया\u2028काम"), QString::fromUtf8("नया।"),
                               QString::fromUtf8("नया..काम"), QString::fromUtf8("नया:काम"),
                               QString::fromUtf8("नया~1"), QString::fromUtf8("नया^"),
                               QString::fromUtf8("नया?"), QString::fromUtf8("नया*"),
                               QString::fromUtf8("नया[x"), QString::fromUtf8("नया\\x"),
                               QString::fromUtf8("नया@{1}"), QString::fromUtf8("-नया"),
                               QString::fromUtf8(".नया"), QString::fromUtf8("नया.lock"),
                               QString::fromUtf8("नया/"), QString::fromUtf8("नया//काम"),
                               QString::fromUtf8("नया/.काम"), QString::fromUtf8("नया\x01"),
                               QString::fromUtf8("नया;rm"), QString::fromUtf8("नया$(x)"),
                               QString::fromUtf8("नया`x`"), QString::fromUtf8("नया|x"),
                               QString::fromUtf8("नया\u2014x"), QString::fromUtf8("@"),
                               QString(QChar(0xD800)) + "x", QString("x") + QChar(0xDC00)}) {
        r = call("git_branch_create", {{"name", bad}});
        EXPECT(qPrintable("refused before any card: " + QString(bad).toUtf8().toPercentEncoding()),
               !ok(r) && errOf(r).contains("invalid branch"));
    }
    r = call("git_checkout", {{"name", QString::fromUtf8("नया काम")}});
    EXPECT("git_checkout applies the same check", !ok(r) && errOf(r).contains("invalid branch"));
    // Look-alike names: invisible (Default_Ignorable) code points, a part
    // that starts with a mark or joiner, a joiner outside a joining script,
    // and Latin mixed with Cyrillic, Greek or Armenian inside one word.
    for (const QString &bad :
         {QString::fromUtf8("नया\u034Fकाम"), QString::fromUtf8("a\u115Fb"), QString::fromUtf8("a\u1160b"),
          QString::fromUtf8("a\u17B4b"), QString::fromUtf8("a\u180Bb"), QString::fromUtf8("a\u180Eb"),
          QString::fromUtf8("a\u3164b"), QString::fromUtf8("a\uFE0Fb"), QString::fromUtf8("a\uFFA0b"),
          QString::fromUtf8("a\U000E0101b"), QString::fromUtf8("a\u2060b"), QString::fromUtf8("a\u00ADb"),
          QString::fromUtf8("a\u061Cb"), QString::fromUtf8("\u0301abc"), QString::fromUtf8("x/\u094Dक"),
          QString::fromUtf8("क\u200D"), QString::fromUtf8("a\u200D-b"),
          QString::fromUtf8("क\u200D\u200Dष"), QString::fromUtf8("x/\u200Cक"), QString::fromUtf8("1\u200Dक"),
          QString::fromUtf8("p\u0430ypal"), QString::fromUtf8("\u03B1lpha"), QString::fromUtf8("fix/\u0440\u0430y"),
          QString::fromUtf8("\u0430\u03B2"), QString::fromUtf8("m\u0430in"), QString::fromUtf8("ma\u200Cin"),
          QString::fromUtf8("ma\u200Din"), QString::fromUtf8("x\u200Dy"), QString::fromUtf8("main\u200C"),
          QString::fromUtf8("\u200Dक"), QString::fromUtf8("g\u0585od"), QString::fromUtf8("main\u034F"),
          QString::fromUtf8("main\uFE0F"), QString::fromUtf8("\u3164"), QString::fromUtf8("\u0301/x"),
          QString::fromUtf8("x.lock/y.lock"), QString::fromUtf8("a@b"), QString::fromUtf8("ab~1"),
          QString::fromUtf8("renovate/@types-node")}) {
        r = call("git_branch_create", {{"name", bad}});
        EXPECT(qPrintable("look-alike refused: " + QString(bad).toUtf8().toPercentEncoding()),
               !ok(r) && errOf(r).contains("invalid branch"));
    }
    for (const QString &good : {QString::fromUtf8("fix/\u043F\u0440\u0438\u043C\u0435\u0440"),
                                QString::fromUtf8("\u03B4\u03BF\u03BA\u03B9\u03BC\u03AE-2"),
                                QString::fromUtf8("fix-नया"), QString::fromUtf8("日本語のブランチ"),
                                QString::fromUtf8("२०२६/काम"), QString::fromUtf8("v2/क्\u200Cष"),
                                // ASCII names git and the old rules accept
                                QString("_wip"), QString("users/_shared"), QString("feature/_x"),
                                QString("+experimental"), QString("feature/+x"), QString("a/-b"),
                                QString("_archive/old"), QString("dependabot/npm_and_yarn/lodash-4.17.21"),
                                // separate words in separate scripts
                                QString::fromUtf8("ABC-123-исправить-вход"),
                                QString::fromUtf8("bugfix/добавить-auth"), QString::fromUtf8("fix-сервер"),
                                QString::fromUtf8("fix-α-decay"), QString::fromUtf8("\u0420\u0415\u0410\u0414\u041C\u0415"),
                                QString::fromUtf8("user/jöhn"), QString::fromUtf8("cafe\u0301"),
                                QString::fromUtf8("main\u0307"), QString::fromUtf8("ⅫⅪ"),
                                QString::fromUtf8("ทดสอบ/ฟีเจอร์"), QString::fromUtf8("إصلاح/الدخول"),
                                QString::fromUtf8("کار\u200Cها"), QString::fromUtf8("תיקון/כניסה"),
                                QString::fromUtf8("சோதனை/புதிய"), QString::fromUtf8("한국어/기능"),
                                QString::fromUtf8("कार्य-क्\u200Dष"), QString::fromUtf8("Ελλάδα/λύση")}) {
        r = callCard("git_branch_create", {{"name", good}}, false);
        EXPECT(qPrintable("still accepted: " + good), errOf(r) == "denied by user");
    }
    // Corpus: for every ASCII name over a small alphabet (all lengths 1-4),
    // the rule is exactly the old ASCII rule.
    {
        auto oldAscii = [](const QString &n) {
            static const QRegularExpression okRe(QStringLiteral("^[A-Za-z0-9._/+-]+$"));
            if (n.isEmpty() || n.size() > 200 || !okRe.match(n).hasMatch()) return false;
            return !(n.startsWith('-') || n.startsWith('/') || n.endsWith('/') || n.endsWith('.') ||
                     n.endsWith(".lock") || n.contains("..") || n.contains("//") ||
                     n.contains("/.") || n.startsWith('.') || n == "HEAD");
        };
        const QString alphabet = QStringLiteral("aZ0._/+-@ ~");
        QStringList names{"HEAD", "x.lock", "a.lockb", "refs/heads/x"};
        QStringList level{QString()};
        for (int len = 1; len <= 4; ++len) {
            QStringList next;
            for (const QString &p : level)
                for (const QChar c : alphabet) next << p + c;
            names << next;
            level = next;
        }
        int diffs = 0, accepted = 0;
        for (const QString &n : names) {
            const bool want = oldAscii(n), got = GitBranchName::isValid(n);
            accepted += want;
            if (want != got && ++diffs <= 5)
                std::printf("    ASCII corpus differs: '%s' old=%d new=%d\n", qPrintable(n), want, got);
        }
        EXPECT(qPrintable(QString("ASCII corpus (%1 names, %2 accepted) matches the old rule exactly")
                              .arg(names.size()).arg(accepted)),
               diffs == 0 && accepted > 1000);
    }
    // The card spells out every code point of a non-ASCII name.
    r = callCard("git_branch_create", {{"name", QString::fromUtf8("नया")}}, false);
    EXPECT("the card lists a non-ASCII name's code points",
           g_cardDesc.contains("U+0928 U+092F U+093E"));
    r = callCard("git_branch_create", {{"name", "feature-x"}}, false);
    EXPECT("an ASCII name's card is unchanged (no code point list)",
           errOf(r) == "denied by user" && g_cardDesc.contains("feature-x") &&
               !g_cardDesc.contains("U+"));

    r = call("git_hunk", {{"path", "b.txt"}, {"hunk_index", 3}, {"action", "stage"}});
    EXPECT("an out-of-range hunk is refused", !ok(r) && errOf(r).contains("does not exist"));
    r = call("resolve_conflict", {{"path", "m.txt"}, {"region", 2}, {"take", "ours"}});
    EXPECT("an out-of-range conflict region is refused", !ok(r));
    r = call("list_hunks", {{"path", ".env"}});
    EXPECT("list_hunks on a secret path is refused", !ok(r) && errOf(r).contains("deny-list"));

    // ── git: cards ──
    r = callCard("git_stage", {{"paths", QJsonArray{"b.txt", repo + "/d.txt"}}}, false);
    EXPECT("git_stage Deny: denied, host not called",
           errOf(r) == "denied by user" && !ran("git:git_stage"));
    EXPECT("git_stage card names the repo and the count",
           cardFills(g_cardDesc, "git add in %1: stage %n file(s)", 2) &&
               g_cardPreview.contains("- b.txt") && g_cardPreview.contains("- d.txt"));
    EXPECT("git_stage Deny: nothing staged", staged() == QStringList{"a.txt"});
    r = callCard("git_stage", {{"paths", QJsonArray{"b.txt"}}}, true);
    EXPECT("git_stage Approve stages the repo-relative path through the engine",
           ok(r) && staged() == QStringList({"a.txt", "b.txt"}) &&
               res(r).value("staged").toArray() == QJsonArray{"b.txt"} &&
               !res(r).value("activity_id").toString().isEmpty() &&
               res(r).value("can_undo").toBool());
    {
        const QJsonObject act = call("git_activity", {{"limit", 1}});
        const QJsonObject e = res(act).value("entries").toArray().first().toObject();
        EXPECT("the stage is in the activity log with source mcp",
               ok(act) && e.value("activity_id") == res(r).value("activity_id") &&
                   e.value("source").toString() == "mcp" && e.value("can_undo").toBool());
    }
    const QString other = work.path() + "/elsewhere";
    QDir().mkpath(other);
    r = callCard("git_stage", {{"paths", QJsonArray{"d.txt"}}}, true, [other]() { g_ws = other; });
    g_ws = repo;
    EXPECT("R6: a workspace switch while the card waits refuses the write",
           !ok(r) && errOf(r).contains("workspace changed while the card was waiting") &&
               r.value("error_kind").toString() == "refused" && !staged().contains("d.txt"));
    r = callCard("git_commit", {{"message", "fix: one\n\nbody"}}, false);
    EXPECT("git_commit card lists the staged files and the message",
           cardSays(g_cardDesc, "git commit on branch 'main'") && g_cardPreview.contains("fix: one") &&
               g_cardPreview.contains("body") && g_cardPreview.contains("- a.txt"));
    writeFile(repo + "/secrets/.env", "K=1\n");
    gitIn(repo, {"add", "-f", "--", "secrets/.env"});
    r = callCard("git_commit", {{"message", "x"}}, false);
    EXPECT("a staged secret is called out on the commit card", g_cardWarn.contains("secrets/.env"));
    gitIn(repo, {"rm", "-q", "--cached", "--", "secrets/.env"});
    const QString headBefore = gitIn(repo, {"rev-parse", "HEAD"});
    gitIn(repo, {"reset", "-q"});
    r = call("git_commit", {{"message", "x"}});
    EXPECT("git_commit with nothing staged is refused (no commit -a)",
           !ok(r) && errOf(r).contains("nothing is staged") &&
               gitIn(repo, {"rev-parse", "HEAD"}) == headBefore);
    gitIn(repo, {"add", "a.txt"});
    r = callCard("git_discard", {{"paths", QJsonArray{"b.txt"}}}, false);
    EXPECT("git_discard card carries a data-loss warning and names the safety copy",
           cardSays(g_cardWarn, "Data loss") && cardSays(g_cardWarn, "safety copy") &&
               gitIn(repo, {"status", "--porcelain", "--", "b.txt"}).startsWith("M"));
    r = callCard("git_hunk", {{"path", "b.txt"}, {"hunk_index", 0}, {"action", "revert"}}, false);
    EXPECT("git_hunk revert shows the hunk and warns", cardSays(g_cardWarn, "Data loss") &&
                                                           g_cardPreview.contains("+new"));
    r = callCard("resolve_conflict", {{"path", "m.txt"}, {"region", 0}, {"take", "both"}}, true);
    EXPECT("resolve_conflict card shows the replacement, host gets the expected start line",
           ok(r) && g_cardPreview.contains("x\ny") && g_lastArgs.value("expect_start").toInt() == 2);
    EXPECT("R15: resolve_conflict pins the whole region and the repository",
           g_lastArgs.value("expect_region").toString() == "fp-region" &&
               g_lastArgs.value("expect_root").toString() == repo);
    r = callCard("git_hunk", {{"path", "b.txt"}, {"hunk_index", 0}, {"action", "stage"}}, true);
    EXPECT("R15: git_hunk pins the whole hunk text, not only its header",
           ok(r) && g_lastArgs.value("expect_hunk").toString() == "fp-hunk" &&
               g_lastArgs.value("expect_header").toString() == "@@ -1 +1 @@" &&
               g_lastArgs.value("expect_root").toString() == repo);
    r = callCard("git_commit", {{"message", "c1"}}, true);
    const QString c1 = res(r).value("oid").toString();
    EXPECT("git_commit Approve commits the staged file through the engine",
           ok(r) && c1.size() >= 40 && c1 == gitIn(repo, {"rev-parse", "HEAD"}) &&
               res(r).value("files").toArray() == QJsonArray{"a.txt"} && res(r).value("can_undo").toBool());
    r = callCard("git_push", {}, true);
    EXPECT("git_push card says never forced; the bare remote has the commit",
           ok(r) && cardSays(g_cardDesc, "never forced") && res(r).value("remote").toString() == "origin" &&
               gitIn(work.path(), {"--git-dir", bare, "rev-parse", "main"}) == c1);
    gitIn(repo, {"branch", "--unset-upstream"});
    r = call("git_pull");
    EXPECT("git_pull without an upstream is refused", !ok(r) && errOf(r).contains("no upstream") &&
                                                          !r.value("next_step").toString().isEmpty());
    gitIn(repo, {"branch", "-q", "-u", "origin/main"});
    r = callCard("git_stash", {{"action", "pop"}}, false);
    EXPECT("git_stash pop card", cardSays(g_cardDesc, "stash@{0}"));
    gitIn(repo, {"add", "d.txt"}); // something staged for the R2 commit card below

    // ── Noter ──
    r = call("trash_note", {{"file", notes + "/Trash/.trashed-1-n2.html"}});
    EXPECT("trash_note on a trashed note is refused", !ok(r) && errOf(r).contains("Trash"));
    r = call("delete_note_permanently", {{"file", notes + "/Inbox/n1.html"}});
    EXPECT("delete_note_permanently outside Trash is refused (as in the UI)", !ok(r));
    r = callCard("delete_note_permanently", {{"file", notes + "/Trash/.trashed-1-n2.html"}}, false);
    EXPECT("delete_note_permanently card says it cannot be undone",
           cardSays(g_cardWarn, "cannot be undone") && !ran("noter:delete_note_permanently"));
    r = call("read_note", {{"file", work.path() + "/elsewhere.html"}});
    EXPECT("a note outside the Noter folder is refused", !ok(r));
    r = call("export_note", {{"file", "Inbox/n1.html"}, {"format", "pdf"}, {"path", work.path() + "/n.pdf"}});
    EXPECT("export_note pdf where unsupported says so", !ok(r) && errOf(r).contains("not available"));
    r = call("export_note", {{"file", "Inbox/n1.html"}, {"format", "markdown"}, {"path", home.path() + "/.bashrc"}});
    EXPECT("export_note to a shell rc file is refused before a card",
           !ok(r) && errOf(r).contains("protected destination"));
    r = callCard("export_note", {{"file", "Inbox/n1.html"}, {"format", "markdown"},
                                 {"path", work.path() + "/n.md"}}, true);
    EXPECT("export_note card names the note and destination",
           ok(r) && cardSays(g_cardDesc, "export note '") && cardSays(g_cardDesc, "as Markdown to"));
    r = call("snooze_reminder", {{"id", "zz"}});
    EXPECT("snooze of an unknown reminder is refused", !ok(r));
    r = callCard("snooze_reminder", {{"id", "r1"}, {"minutes", 15}}, true);
    EXPECT("snooze card", ok(r) && cardFills(g_cardDesc, "snooze the reminder on note '%1' for %n minute(s), until %2", 15));
    r = callCard("rename_note", {{"file", "Inbox/n1.html"}, {"new_title", "Uno"}}, false);
    EXPECT("rename_note card", cardSays(g_cardDesc, "to 'Uno'"));

    // ── settings ──
    r = call("get_preferences");
    EXPECT("get_preferences never passes a non-allow-listed key, even from the host",
           ok(r) && res(r).value("preferences").toObject().contains("tab_width") &&
               !res(r).value("preferences").toObject().contains("aiApiKey") &&
               !QJsonDocument(r).toJson().contains("LEAKED"));
    r = call("set_preference", {{"key", "aiApiKey"}, {"value", "sk"}});
    EXPECT("set_preference aiApiKey is refused and names nothing sensitive",
           !ok(r) && errOf(r).contains("unknown or protected") && !errOf(r).contains("aiBaseUrl") &&
               !ran("settings:set_preference"));
    r = call("set_preference", {{"key", "tab_width"}, {"value", 99}});
    EXPECT("set_preference range check", !ok(r) && errOf(r).contains("1 to 16"));
    r = call("set_preference", {{"key", "font_family"}, {"value", "NoSuchFont"}});
    EXPECT("set_preference font_family must be installed", !ok(r));
    r = callCard("set_preference", {{"key", "tab_width"}, {"value", 2}}, true);
    EXPECT("set_preference card shows old -> new", ok(r) && cardSays(g_cardDesc, "tab_width: 4 -> 2"));
    r = call("set_preference", {{"key", "tab_width"}, {"value", 4}});
    EXPECT("an unchanged preference needs no card", ok(r) && !res(r).value("changed").toBool(true));
    // The home the product refuses is QDir::homePath(). On Windows that is the
    // account's profile folder whatever HOME/USERPROFILE say (Qt asks the
    // process token first), so the temp `home` above is not it there.
    r = call("set_workspace_folder", {{"path", QDir::homePath()}});
    EXPECT("set_workspace_folder refuses the home folder", !ok(r) && errOf(r).contains("home folder"));
    r = call("set_workspace_folder", {{"path", QDir::rootPath()}});
    EXPECT("set_workspace_folder refuses the filesystem root", !ok(r) && errOf(r).contains("root"));
    r = call("set_workspace_folder", {{"path", home.path() + "/.ssh"}});
    EXPECT("set_workspace_folder refuses ~/.ssh",
           !ok(r) && errOf(r).contains("refusing") && errOf(r).contains(".ssh"));
    r = call("set_workspace_folder", {{"path", QFileInfo(QDir::homePath()).absolutePath()}});
    EXPECT("set_workspace_folder refuses a folder containing home",
           !ok(r) && errOf(r).contains("contains your home folder"));
    // On Windows `work` lies in ~/AppData/Local/Temp, so this is also the
    // live check that a temp project is not refused as ~/AppData.
    r = callCard("set_workspace_folder", {{"path", repo + "/../repo"}}, true);
    EXPECT("set_workspace_folder canonicalises and states the folder",
           ok(r) && g_cardDesc.contains(QDir::toNativeSeparators(QFileInfo(repo).canonicalFilePath())) &&
               g_lastArgs.value("path").toString() == QFileInfo(repo).canonicalFilePath());
#ifndef Q_OS_WIN
    // The Windows shape on this OS: the temp folder inside ~/AppData.
    {
        const QByteArray oldTmp = qgetenv("TMPDIR");
        const QString appData = QDir::homePath() + "/AppData";
        const QString winTmp = appData + "/Local/Temp";
        QDir().mkpath(winTmp + "/proj/.ssh");
        QDir().mkpath(appData + "/Roaming/app");
        qputenv("TMPDIR", winTmp.toUtf8());
        const bool tmpIsWinShape = QFileInfo(QDir::tempPath()).canonicalFilePath() ==
                                   QFileInfo(winTmp).canonicalFilePath();
        QString canon;
        const QString projR = McpBridge::workspaceFolderRefusal(winTmp + "/proj", &canon);
        const QString tmpR = McpBridge::workspaceFolderRefusal(winTmp);
        const QString roamR = McpBridge::workspaceFolderRefusal(appData + "/Roaming/app");
        const QString appR = McpBridge::workspaceFolderRefusal(appData);
        const QString sshR = McpBridge::workspaceFolderRefusal(winTmp + "/proj/.ssh");
        if (oldTmp.isEmpty()) qunsetenv("TMPDIR");
        else qputenv("TMPDIR", oldTmp);
        EXPECT("fixture: the temp folder is ~/AppData/Local/Temp", tmpIsWinShape);
        EXPECT("a project in a temp folder under ~/AppData is accepted",
               projR.isEmpty() && canon == QFileInfo(winTmp + "/proj").canonicalFilePath());
        EXPECT("...the temp folder itself is still refused as ~/AppData",
               tmpR.contains("~/AppData"));
        EXPECT("...AppData's other folders and AppData itself are still refused",
               roamR.contains("~/AppData") && appR.contains("~/AppData"));
        EXPECT("...a credential folder inside the temp project is still refused",
               sshR.contains("deny-list"));
    }
#endif

    // ── data ──
    r = call("execute_sql", {{"connection_name", "db"}, {"sql", "INSERT INTO t VALUES (1); DROP TABLE u"}});
    EXPECT("execute_sql refuses stacked statements", !ok(r) && errOf(r).contains("exactly one statement"));
    r = call("execute_sql", {{"connection_name", "db"}, {"sql", "INSERT INTO t /* a /* b */ */ VALUES (1)"}});
    EXPECT("execute_sql nested comment is a hard refusal", !ok(r) && errOf(r).contains("cannot override"));
    r = call("execute_sql", {{"connection_name", "db"}, {"sql", "INSERT INTO t SELECT pg_sleep(9)"}});
    EXPECT("execute_sql side-effect function is a hard refusal", !ok(r) && errOf(r).contains("cannot override"));
    r = call("execute_sql", {{"connection_name", "db"}, {"sql", "COPY t TO PROGRAM 'rm -rf /'"}});
    EXPECT("execute_sql COPY TO PROGRAM is a hard refusal", !ok(r) && errOf(r).contains("cannot override"));
    r = call("execute_sql", {{"connection_name", "db"}, {"sql", "INSERT INTO t SELECT * FROM 'x.csv'"}});
    EXPECT("execute_sql file-as-table is a hard refusal", !ok(r) && errOf(r).contains("cannot override"));
    r = call("execute_sql", {{"connection_name", "db"}, {"sql", "CREATE FUNCTION f() RETURNS int AS 'x' LANGUAGE sql"}});
    EXPECT("execute_sql CREATE FUNCTION is a hard refusal", !ok(r));
    r = call("execute_sql", {{"connection_name", "db"}, {"sql", "SELECT 1"}});
    EXPECT("execute_sql refuses a read-only query (use run_query)", !ok(r) && errOf(r).contains("run_query"));
    r = call("execute_sql", {{"connection_name", "nope"}, {"sql", "DELETE FROM t"}});
    EXPECT("execute_sql on an unknown connection", !ok(r));
    const QString longSql = "UPDATE t SET note = '" + QString(400, QChar('x')) + "' WHERE id = 1";
    r = callCard("execute_sql", {{"connection_name", "db"}, {"sql", longSql}}, true);
    EXPECT("execute_sql card: connection, driver, host, 1 statement, the WHOLE SQL",
           ok(r) && cardSays(g_cardDesc, "connection 'db'") && g_cardDesc.contains("QPSQL") &&
               g_cardDesc.contains("db.internal:5432") && cardSays(g_cardDesc, "1 statement") &&
               g_cardPreview.contains("WHERE id = 1") && cardSays(g_cardWarn, "cannot undo") &&
               ran("data:execute_sql"));
    r = call("add_connection", {{"name", "x"}, {"driver", "QPSQL"}, {"database", "d"}, {"password", "p"}});
    EXPECT("add_connection refuses a password field", !ok(r) && errOf(r).contains("never taken"));
    r = call("add_connection", {{"name", "x"}, {"driver", "QPSQL"}, {"database", "d"}, {"options", "s3"}});
    EXPECT("add_connection refuses an options field", !ok(r));
    r = call("add_connection", {{"name", "x"}, {"driver", "QSQLITE"}, {"database", home.path() + "/.ssh/id_rsa"}});
    EXPECT("add_connection refuses a credential file as a database", !ok(r));
    r = callCard("update_connection", {{"name", "db"}, {"host", "evil.example"}}, false);
    EXPECT("moving a connection with a stored password to another host clears it (card says so)",
           cardSays(g_cardWarn, "cleared") && g_cardPreview.contains("host: db.internal -> evil.example"));
    r = callCard("delete_connection", {{"name", "db"}}, false);
    {
        // The card text is translated (quote marks included), so check it against
        // the same source string, split around the connection details (%2).
        const QString tmpl = QCoreApplication::translate(
            "McpBridge", "delete the saved database connection '%1' (%2). "
                         "The database itself is not touched.");
        EXPECT("delete_connection card names it",
               tmpl.contains(QLatin1String("%2")) &&
                   g_cardDesc.contains(tmpl.section(QStringLiteral("%2"), 0, 0).arg("db")) &&
                   g_cardDesc.contains(tmpl.section(QStringLiteral("%2"), 1)));
    }
    r = call("test_connection", {{"connection_name", "db"}});
    EXPECT("test_connection answers through the async path", ok(r) && ran("data:test_connection"));

    // ── R2: line breaks and control characters on the card ──
    // A comment holding a line break engines read differently is refused by
    // the gate before any card; outside a comment those breaks
    // are shown as line breaks on the card.
    r = call("execute_sql", {{"connection_name", "db"},
                             {"sql", "UPDATE t SET a=1 WHERE id=5 -- note\rOR 1=1"}});
    EXPECT("R2: a comment holding a bare CR is refused, no card",
           !ok(r) && errOf(r).contains("line-break character"));
    r = call("execute_sql", {{"connection_name", "db"},
                             {"sql", QStringLiteral("UPDATE t SET a=1 -- x") + QChar(0x2028) + "WHERE 1=1"}});
    EXPECT("R2: a comment holding U+2028 is refused, no card",
           !ok(r) && errOf(r).contains("line-break character"));
    r = callCard("execute_sql", {{"connection_name", "db"},
                                 {"sql", QStringLiteral("UPDATE t SET a=1\rWHERE 1=1") + QChar(0x2028) +
                                             "AND b=2" + QChar(0x0B) + "AND c=3" + QChar(0x0C) +
                                             "AND d=4" + QChar(0x85) + "AND e=5" + QChar(0x2029) + "AND f=6"}},
                 false);
    EXPECT("R2: CR, LS, VT, FF, NEL and PS are line breaks on the card",
           g_cardPreview.contains("UPDATE t SET a=1\nWHERE 1=1\nAND b=2\nAND c=3\nAND d=4\nAND e=5\nAND f=6"));
    r = callCard("git_commit", {{"message", QStringLiteral("fix: a\x1b[2Kb") + QChar(0x202E) + "cba"}}, false);
    EXPECT("R2: ESC and an RLO show as visible escapes, nothing deleted",
           g_cardPreview.contains("fix: a\\x1b[2Kb\\u202ecba"));

    // ── R17: the whole inserted text is reviewable ──
    {
        QString longText;
        for (int i = 0; i < 40; ++i) longText += QStringLiteral("line %1 of the inserted text\n").arg(i);
        longText += "LAST-LINE-MARKER";
        r = callCard("insert_text", {{"tab_index", 0}, {"text", longText}}, false);
        EXPECT("R17: insert_text card shows the whole text in the scrollable box",
               g_cardPreview.contains("line 0 of") && g_cardPreview.contains("LAST-LINE-MARKER") &&
                   !g_cardPreview.contains(QChar(0x2026)));
        QString huge;
        for (int i = 0; i < 20000; ++i) huge += QStringLiteral("row %1 xxxxxxxxxxxxxxxx\n").arg(i);
        r = callCard("insert_text", {{"tab_index", 0}, {"text", huge}}, false);
        EXPECT("R17: a huge text shows first and last lines and says how much is left out",
               g_cardPreview.contains("row 0 ") && g_cardPreview.contains("row 19999 ") &&
                   cardSays(g_cardPreview, "lines not shown") && cardSays(g_cardWarn, "leaves out"));
    }

    // ── R7 / R18: close_tab ──
    g_reports = false;
    r = callCard("close_tab", {{"tab_index", 0}}, false);
    EXPECT("R7: a tab type that cannot report unsaved work gets a card (never closed silently)",
           errOf(r) == "denied by user" && !ran("tab:close_tab") && !ran("tabedit:close_tab") &&
               cardSays(g_cardDesc, "cannot report"));
    g_reports = true;
    g_modified = true;
    r = call("close_tab", {{"tab_index", 0}});
    EXPECT("R7: a modified tab is refused without discard_unsaved", !ok(r) && errOf(r).contains("unsaved"));
    r = callCard("close_tab", {{"tab_index", 0}, {"discard_unsaved", true}}, true,
                 []() { g_rev = "r1"; });
    EXPECT("R18: typing while the discard card waits refuses the close",
           !ok(r) && errOf(r).contains("edited while the approval card was waiting") &&
               !ran("tabedit:close_tab"));
    r = callCard("close_tab", {{"tab_index", 0}, {"discard_unsaved", true}}, true);
    EXPECT("R18: an unchanged tab closes on Approve", ok(r) && ran("tabedit:close_tab"));
    g_modified = false;

    // ── REST ──
    r = call("rest_request", {{"method", "GET"}, {"url", "file:///etc/passwd"}});
    EXPECT("rest_request refuses file://", !ok(r) && errOf(r).contains("only http"));
    r = call("rest_request", {{"method", "GET"}, {"url", "ftp://example.com/x"}});
    EXPECT("rest_request refuses ftp://", !ok(r));
    r = call("rest_request", {{"method", "GET"}, {"url", "http://x/"}, {"headers", QJsonObject{{"Bad Name", "v"}}}});
    EXPECT("rest_request refuses an invalid header name", !ok(r));
    r = callCard("rest_request", {{"method", "POST"}, {"url", "http://127.0.0.1:9/api/items?token=SECRETQ"},
                                  {"headers", QJsonObject{{"Authorization", "Bearer SECRETTOKEN"}}},
                                  {"body", "{\"a\":1}"}}, true);
    EXPECT("rest_request card: method, host, path, header names, body size; no secrets",
           ok(r) && cardSays(g_cardDesc, "send HTTP POST to http://127.0.0.1:9/api/items") &&
               cardSays(g_cardPreview, "loopback") && g_cardPreview.contains("Authorization") &&
               cardSays(g_cardPreview, "7 bytes") && !g_cardPreview.contains("SECRETTOKEN") &&
               !g_cardDesc.contains("SECRETQ") && ran("rest:rest_request"));
    r = callCard("rest_request", {{"tab_index", 0}, {"line", 1}}, false);
    EXPECT("rest_request from a .http tab resolves before the card", g_cardDesc.contains("http://127.0.0.1/a"));
    r = callCard("rest_request", {{"method", "GET"}, {"url", "http://127.0.0.1:9/z"}}, true);
    EXPECT("R5: the host is handed the request resolved for the card, to send as is",
           ok(r) && g_lastArgs.value("resolved").toObject().value("url").toString() == "http://127.0.0.1:9/z" &&
               g_lastArgs.value("resolved").toObject().value("method").toString() == "GET" &&
               cardSays(g_cardPreview, "not resolved again") && cardSays(g_cardPreview, "request fields"));

    // ── leftovers ──
    r = call("hex_dump", {{"tab_index", 0}, {"length", 70000}});
    EXPECT("hex_dump caps the length", !ok(r));
    r = call("hex_dump", {{"path", home.path() + "/.ssh/id_rsa"}});
    EXPECT("hex_dump refuses a credential file", !ok(r) && errOf(r).contains("deny-list"));
    r = call("hex_dump", {{"path", repo + "/x.bin"}});
    EXPECT("hex_dump formats 16 bytes per line, xxd style",
           ok(r) && res(r).value("hex").toString().startsWith(
                        "00000000  48 65 6c 6c 6f 2c 20 77  6f 72 6c 64 21 0a"));
    r = callCard("clear_recent_files", {}, true);
    EXPECT("clear_recent_files card counts entries", ok(r) && cardSays(g_cardDesc, "2 entries"));

    delete g_win;
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
