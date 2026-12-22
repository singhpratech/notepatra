// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_git_tools_unicode — the AI / MCP git tools (git_tools.cpp) with
// non-ASCII (Hindi) file names.
//
// 1. git quotes non-ASCII paths as octal escapes by default
//    ("a/\340\244\260..."), so diff headers named no readable file. Every git
//    call now passes -c core.quotePath=false. Secret-path redaction must keep
//    working on the unquoted names.

#include <QCoreApplication>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QProcess>
#include <QStandardPaths>
#include <QString>
#include <QStringList>
#include <QTemporaryDir>
#include <cstdio>

#include "ai_tools.h"

static int g_pass = 0, g_fail = 0;
static QString g_ws;

static void check(const QString &label, bool ok, const QString &detail = QString()) {
    if (ok) {
        ++g_pass;
        std::printf("  [PASS] %s\n", qPrintable(label));
    } else {
        ++g_fail;
        std::printf("  [FAIL] %s\n", qPrintable(label));
        if (!detail.isEmpty()) std::printf("         %s\n", qPrintable(detail.left(2000)));
    }
}

static void put(const QString &rel, const QByteArray &bytes) {
    const QString p = g_ws + "/" + rel;
    QDir().mkpath(QFileInfo(p).absolutePath());
    QFile f(p);
    f.open(QIODevice::WriteOnly);
    f.write(bytes);
    f.close();
}

static QString git(const QStringList &args, bool *ok = nullptr) {
    QProcess p;
    p.setWorkingDirectory(g_ws);
    p.start("git", args);
    const bool done = p.waitForStarted(5000) && p.waitForFinished(15000);
    const bool good = done && p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
    if (ok) *ok = good;
    if (!good)
        std::printf("  git %s failed: %s\n", qPrintable(args.join(' ')),
                    p.readAllStandardError().constData());
    return QString::fromUtf8(p.readAllStandardOutput()).trimmed();
}

static AiTools::ToolResult run(const QString &tool, const QJsonObject &args) {
    AiTools::ToolCall c;
    c.id = "t";
    c.name = tool;
    c.args = args;
    return AiTools::execute(c, g_ws);
}

static QJsonObject resultOf(const AiTools::ToolResult &r) {
    return QJsonDocument::fromJson(r.content.toUtf8()).object().value("result").toObject();
}

static QString textOf(const AiTools::ToolResult &r) {
    return resultOf(r).value("text").toString();
}

static const char kLeak[] = "LEAKTOKEN";
static const QString kReport = QString::fromUtf8("रिपोर्ट २०२६.txt");
static const QString kNotes = QString::fromUtf8("नोट्स/सूची.md");

static void testQuotePath() {
    std::printf("=== diff / show headers name Hindi files as UTF-8 ===\n");
    put(kReport, QByteArray("v2 ") + QString::fromUtf8("बदला").toUtf8() + "\n");
    put(kNotes, "notes v2\n");
    put(QString::fromUtf8("गुप्त.env"), "API_KEY=LEAKTOKEN-hi-2\n");
    put(QString::fromUtf8("कुंजी/id_rsa"), "LEAKTOKEN rsa 2\n");

    const AiTools::ToolResult d = run("git_diff", QJsonObject{});
    const QString t = textOf(d);
    check("git_diff: ok", !d.isError, d.content);
    check("git_diff: header names the Hindi file",
          t.contains("diff --git a/" + kReport + " b/" + kReport), t);
    check("git_diff: nested Hindi path in header", t.contains("+++ b/" + kNotes), t);
    check("git_diff: no octal escapes", !t.contains("\\340") && !t.contains("\\244"), t);
    check("git_diff: Hindi secrets still redacted", !d.content.contains(kLeak), t);
    check("git_diff: two placeholders for the two Hindi secrets",
          t.count("[redacted: secret-pattern path]") == 2, t);

    git({"add", "-A"});
    git({"commit", "-q", "-m", QString::fromUtf8("दूसरा कमिट")});
    const AiTools::ToolResult s = run("git_show", QJsonObject{{"commit", "HEAD"}});
    const QString st = textOf(s);
    check("git_show: ok", !s.isError, s.content);
    check("git_show: header names the Hindi file", st.contains("+++ b/" + kReport), st);
    check("git_show: no octal escapes", !st.contains("\\340"), st);
    check("git_show: Hindi secrets still redacted", !s.content.contains(kLeak), st);

    // A secret reachable only through its Hindi name in an explicit path.
    const AiTools::ToolResult e =
        run("git_show", QJsonObject{{"commit", QString::fromUtf8("HEAD:गुप्त.env")}});
    check("git_show HEAD:<Hindi>.env refused", e.isError && !e.content.contains(kLeak), e.content);

    const AiTools::ToolResult l = run("git_log", QJsonObject{{"path", kReport}});
    check("git_log on a Hindi path: ok", !l.isError, l.content);
    check("git_log on a Hindi path: Hindi subject", l.content.contains(QString::fromUtf8("दूसरा कमिट")),
          l.content);
}

// The 32 KB diff cap cut bytes, so a Hindi diff could end in half a letter
// (U+FFFD) or on a bare virama. Several paddings shift the cut across every
// byte of a character and every part of a conjunct.
static void testDiffCapOnCharacterBoundary() {
    std::printf("=== 32 KB diff cap cuts between characters ===\n");
    put("big.txt", "v1\n");
    put("big-ascii.txt", "v1\n");
    git({"add", "-A"});
    git({"commit", "-q", "-m", "big"});
    const QString marker = "\n[... truncated";
    QString line;
    for (int i = 0; i < 8; ++i) line += QString::fromUtf8("क्षत्रिय श्रम ");
    line += "\n";
    bool clean = true;
    QString bad;
    for (int pad = 0; pad < 9; ++pad) {
        QByteArray body(pad, 'x');
        while (body.size() < 48 * 1024) body += line.toUtf8();
        put("big.txt", body);
        const AiTools::ToolResult d = run("git_diff", QJsonObject{{"path", "big.txt"}});
        const QJsonObject r = resultOf(d);
        QString t = r.value("text").toString();
        const int m = t.indexOf(marker);
        if (!r.value("truncated").toBool() || m < 0) { clean = false; bad = "not truncated"; break; }
        t.truncate(m);
        const QChar last = t.isEmpty() ? QChar() : t.at(t.size() - 1);
        if (t.contains(QChar(QChar::ReplacementCharacter)) || last.combiningClass() == 9 ||
            t.toUtf8().size() > 32 * 1024) {
            clean = false;
            bad = QString("pad %1 ends with U+%2").arg(pad).arg(last.unicode(), 4, 16, QChar('0'));
            break;
        }
    }
    check("git_diff cap: no U+FFFD, no bare virama, within 32 KB (9 offsets)", clean, bad);

    QByteArray ascii;
    while (ascii.size() < 48 * 1024) ascii += "plain ascii line of text 0123456789\n";
    put("big-ascii.txt", ascii);
    const QJsonObject ra = resultOf(run("git_diff", QJsonObject{{"path", "big-ascii.txt"}}));
    const QString ta = ra.value("text").toString();
    check("git_diff cap: ASCII still cut at exactly 32 KB",
          ta.indexOf(marker) == 32 * 1024, QString::number(ta.indexOf(marker)));
    git({"checkout", "--", "big.txt", "big-ascii.txt"});
}

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);
    setvbuf(stdout, nullptr, _IONBF, 0);

    QTemporaryDir home;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", (home.path() + "/.config").toUtf8());
    qputenv("APPDATA", (home.path() + "/AppData").toUtf8());
    qputenv("USERPROFILE", home.path().toUtf8());
    qputenv("GIT_CONFIG_GLOBAL", (home.path() + "/no-gitconfig").toUtf8());
    qputenv("GIT_CONFIG_NOSYSTEM", "1");

    if (QStandardPaths::findExecutable("git").isEmpty()) {
        std::printf("  [SKIP] git not found on PATH\n");
        return 0;
    }

    QTemporaryDir repo;
    g_ws = QDir(repo.path()).canonicalPath();
    bool ok = false;
    git({"init", "-q"}, &ok);
    if (!ok) {
        std::printf("FATAL: git init failed\n");
        return 1;
    }
    git({"config", "user.email", "test@example.invalid"});
    git({"config", "user.name", "Notepatra Test"});
    git({"config", "commit.gpgsign", "false"});
    git({"config", "core.autocrlf", "false"});

    put(kReport, "v1\n");
    put(kNotes, "notes v1\n");
    put(QString::fromUtf8("गुप्त.env"), "API_KEY=LEAKTOKEN-hi-1\n");
    put(QString::fromUtf8("कुंजी/id_rsa"), "LEAKTOKEN rsa\n");
    git({"add", "-A"});
    git({"commit", "-q", "-m", "c1"}, &ok);
    if (!ok) {
        std::printf("FATAL: commit failed\n");
        return 1;
    }

    testQuotePath();
    testDiffCapOnCharacterBoundary();

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
