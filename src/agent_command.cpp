// SPDX-License-Identifier: GPL-3.0-or-later

#include "agent_command.h"

#include "ai_context_budget.h"
#include "credscrub.h"
#include "path_denylist.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QPointer>
#include <QProcess>
#include <QProcessEnvironment>
#include <QRegularExpression>
#include <QSet>
#include <QStandardPaths>
#include <QTextCodec>
#include <QTextDecoder>
#include <QTimer>

#include <algorithm>
#include <climits>
#include <memory>

#ifdef Q_OS_UNIX
#include <signal.h>
#include <sys/types.h>
#include <unistd.h>
#endif
#ifdef Q_OS_WIN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

namespace AgentCommand {

namespace {

constexpr qint64 kMaxLogBytes = 32 * 1024 * 1024;   // a saved log stops here
constexpr int kKeptLogs = 30;                        // older logs are removed
constexpr int kMaxPendingDisplayChars = 256 * 1024;  // live view backlog
constexpr int kNotifyIntervalMs = 100;
// The model's share of a run's output before fitting it to the window.
constexpr int kModelHeadLines = 40;
constexpr int kModelTailLines = 120;
// Token cap used when the model's window is not known.
constexpr int kDefaultResultTokens = 6000;

// The strings of this file, in the "AgentCommand" translation context. A
// class lupdate can read, not a free tr() helper: lupdate cannot tell what
// context a free function stands for and warns at every call.
struct Text {
    Q_DECLARE_TR_FUNCTIONS(AgentCommand)
};

#ifdef Q_OS_WIN
constexpr Qt::CaseSensitivity kPathCase = Qt::CaseInsensitive;
#else
constexpr Qt::CaseSensitivity kPathCase = Qt::CaseSensitive;
#endif

bool insideFolder(const QString &path, const QString &root) {
    if (path.compare(root, kPathCase) == 0) return true;
    const QString prefix = root.endsWith(QLatin1Char('/')) ? root : root + QLatin1Char('/');
    return path.startsWith(prefix, kPathCase);
}

}  // namespace

// ═══════════════════════════════════════════════════════════════════════
// Tool definition
// ═══════════════════════════════════════════════════════════════════════

QJsonObject toolDefinition() {
    QJsonObject props;
    props[QStringLiteral("command")] = QJsonObject{
        {"type", "string"},
        {"description", "The command line, such as the project's own test or build command."}};
    props[QStringLiteral("folder")] = QJsonObject{
        {"type", "string"},
        {"description", "Folder to run it in, relative to the workspace (default: its root)."}};
    props[QStringLiteral("timeout_seconds")] = QJsonObject{
        {"type", "integer"},
        {"description", QStringLiteral("Stop it, and everything it started, after this many seconds "
                                       "(default %1, max %2).")
                            .arg(kDefaultTimeoutSec)
                            .arg(kMaxTimeoutSec)}};
    QJsonObject params;
    params[QStringLiteral("type")] = QStringLiteral("object");
    params[QStringLiteral("properties")] = props;
    params[QStringLiteral("required")] = QJsonArray{QStringLiteral("command")};

    QJsonObject fn;
    fn[QStringLiteral("name")] = QString::fromLatin1(kToolName);
    fn[QStringLiteral("description")] = QStringLiteral(
        "Run one command line in the project and get its result. The user sees it first and may "
        "edit or decline it (declined: error_kind user_rejected). It runs in the user's shell "
        "(PowerShell or cmd on Windows) with no keyboard input, so it must not wait for a prompt; "
        "whatever it leaves running is stopped when it ends. Returns exit_code, timed_out, "
        "duration_ms and output (long output keeps its first and last lines).");
    fn[QStringLiteral("parameters")] = params;

    QJsonObject tool;
    tool[QStringLiteral("type")] = QStringLiteral("function");
    tool[QStringLiteral("function")] = fn;
    return tool;
}

// ═══════════════════════════════════════════════════════════════════════
// Argument checks
// ═══════════════════════════════════════════════════════════════════════

bool resolveFolder(const QString &folderArg, const QString &workspaceRoot, QString *folderAbs,
                   QString *errorKind) {
    auto fail = [errorKind](const char *kind) {
        if (errorKind) *errorKind = QString::fromLatin1(kind);
        return false;
    };
    if (workspaceRoot.trimmed().isEmpty()) return fail("outside_workspace");
    const QString ws = QDir(workspaceRoot).canonicalPath();
    if (ws.isEmpty()) return fail("outside_workspace");
    const QString arg = folderArg.trimmed();
    QString candidate;
    if (arg.isEmpty() || arg == QLatin1String(".")) {
        candidate = ws;
    } else {
        candidate = QDir::isAbsolutePath(arg) ? arg : QDir(ws).absoluteFilePath(arg);
    }
    // Symlinks are followed: a link inside the workspace that points out of
    // it is outside.
    const QString canonical = QFileInfo(candidate).canonicalFilePath();
    if (canonical.isEmpty()) {
        // A path that does not exist: say "outside" when even its spelling
        // leaves the workspace, so ../x is never reported as merely missing.
        const QString cleaned = QDir::cleanPath(candidate);
        return fail(insideFolder(cleaned, ws) ? "not_found" : "outside_workspace");
    }
    if (!insideFolder(canonical, ws)) return fail("outside_workspace");
    if (!QFileInfo(canonical).isDir()) return fail("not_found");
    if (PathDenylist::isSecretPath(canonical)) return fail("denied");
    if (folderAbs) *folderAbs = canonical;
    return true;
}

bool commandTextUsable(const QString &command, QString *why) {
    const QString c = command.trimmed();
    if (c.isEmpty()) {
        if (why) *why = QStringLiteral("The command is empty.");
        return false;
    }
    if (c.size() > kMaxCommandChars) {
        if (why) *why = QStringLiteral("The command is longer than %1 characters.").arg(kMaxCommandChars);
        return false;
    }
    if (c.contains(QChar(0))) {
        if (why) *why = QStringLiteral("The command contains a NUL character.");
        return false;
    }
    return true;
}

bool parseRequest(const QJsonObject &args, const QString &workspaceRoot, Request *out,
                  QString *errorKind, QString *message) {
    auto fail = [&](const QString &kind, const QString &msg) {
        if (errorKind) *errorKind = kind;
        if (message) *message = msg;
        return false;
    };
    const QJsonValue cv = args.value(QStringLiteral("command"));
    if (!cv.isString())
        return fail(QStringLiteral("invalid_args"),
                    QStringLiteral("Argument 'command' must be a JSON string holding the command "
                                   "line. Nothing was run."));
    QString why;
    if (!commandTextUsable(cv.toString(), &why))
        return fail(QStringLiteral("invalid_args"), why + QStringLiteral(" Nothing was run."));

    QString folderArg;
    const QJsonValue fv = args.value(QStringLiteral("folder"));
    if (!fv.isUndefined() && !fv.isNull()) {
        if (!fv.isString())
            return fail(QStringLiteral("invalid_args"),
                        QStringLiteral("Argument 'folder' must be a JSON string. Nothing was run."));
        folderArg = fv.toString();
    }

    int timeout = kDefaultTimeoutSec;
    const QJsonValue tv = args.value(QStringLiteral("timeout_seconds"));
    if (!tv.isUndefined() && !tv.isNull()) {
        double secs = 0;
        bool ok = false;
        if (tv.isDouble()) {
            secs = tv.toDouble();
            ok = true;
        } else if (tv.isString()) {
            secs = tv.toString().trimmed().toDouble(&ok);
        }
        if (!ok || !(secs >= 1))
            return fail(QStringLiteral("invalid_args"),
                        QStringLiteral("Argument 'timeout_seconds' must be a whole number of seconds, "
                                       "at least 1 (maximum %1). Nothing was run.")
                            .arg(kMaxTimeoutSec));
        timeout = secs > kMaxTimeoutSec ? kMaxTimeoutSec : int(secs + 0.5);
    }

    QString folderAbs, kind;
    if (!resolveFolder(folderArg, workspaceRoot, &folderAbs, &kind)) {
        QString msg;
        if (kind == QLatin1String("outside_workspace"))
            msg = QStringLiteral("The folder '%1' is outside the workspace (symlinks are followed). "
                                 "Commands run only inside the user's project. Nothing was run.")
                      .arg(folderArg);
        else if (kind == QLatin1String("denied"))
            msg = QStringLiteral("The folder '%1' holds credentials; commands do not run there. "
                                 "Nothing was run.").arg(folderArg);
        else
            msg = QStringLiteral("The folder '%1' does not exist in the workspace or is not a "
                                 "folder. Nothing was run.").arg(folderArg);
        return fail(kind, msg);
    }
    if (out) {
        out->command = cv.toString().trimmed();
        out->folderArg = folderArg;
        out->folderAbs = folderAbs;
        out->workspace = QDir(workspaceRoot).canonicalPath();
        QString shown = QDir(out->workspace).relativeFilePath(folderAbs);
        if (shown.isEmpty()) shown = QStringLiteral(".");
        out->folderShown = shown;
        out->timeoutSec = timeout;
    }
    return true;
}

// ═══════════════════════════════════════════════════════════════════════
// Risk heuristic
//
// Reads the command line the way a careful reviewer would skim it: split
// into pipeline segments, find each segment's program (past env
// assignments and wrappers like nohup/env/xargs), then ask a few questions
// per program. It knows nothing about the model and blocks nothing: every
// answer becomes one line on the approval card. False positives cost a
// second look; false negatives are why the user approves every command.
// ═══════════════════════════════════════════════════════════════════════

namespace {

struct Segment {
    QStringList words;
    QStringList redirects;  // output redirection targets (> file, >> file)
    bool pipedIn = false;   // fed by the previous segment's output
};

#ifdef Q_OS_WIN
constexpr bool kBackslashEscapes = false;
#else
constexpr bool kBackslashEscapes = true;
#endif

QVector<Segment> splitSegments(const QString &cmd) {
    QVector<Segment> segs;
    Segment cur;
    QString word;
    bool inWord = false;
    bool redirectNext = false;
    QChar quote;
    auto flushWord = [&]() {
        if (!inWord) return;
        if (redirectNext) {
            cur.redirects << word;
            redirectNext = false;
        } else {
            cur.words << word;
        }
        word.clear();
        inWord = false;
    };
    auto endSegment = [&](bool nextPiped) {
        flushWord();
        redirectNext = false;
        if (!cur.words.isEmpty() || !cur.redirects.isEmpty()) segs << cur;
        cur = Segment();
        cur.pipedIn = nextPiped;
    };
    const int n = cmd.size();
    for (int i = 0; i < n; ++i) {
        const QChar c = cmd.at(i);
        const QChar next = i + 1 < n ? cmd.at(i + 1) : QChar();
        if (!quote.isNull()) {
            if (c == quote) {
                quote = QChar();
            } else if (quote == QLatin1Char('"') && c == QLatin1Char('$') && next == QLatin1Char('(')) {
                // "$(...)" inside double quotes is still a command.
                endSegment(false);
                ++i;
            } else if (quote == QLatin1Char('"') && kBackslashEscapes && c == QLatin1Char('\\') && i + 1 < n) {
                word += cmd.at(++i);
            } else {
                word += c;
            }
            continue;
        }
        if (c == QLatin1Char('\'') || c == QLatin1Char('"')) {
            quote = c;
            inWord = true;
            continue;
        }
        if (kBackslashEscapes && c == QLatin1Char('\\') && i + 1 < n) {
            if (next == QLatin1Char('\n')) { ++i; continue; }  // line continuation
            word += cmd.at(++i);
            inWord = true;
            continue;
        }
        if (c == QLatin1Char('\n') || c == QLatin1Char(';')) { endSegment(false); continue; }
        if (c.isSpace()) { flushWord(); continue; }
        if (c == QLatin1Char('|')) {
            if (next == QLatin1Char('|')) { ++i; endSegment(false); }
            else endSegment(true);
            continue;
        }
        if (c == QLatin1Char('&')) {
            if (next == QLatin1Char('&')) { ++i; endSegment(false); continue; }
            if (next == QLatin1Char('>')) { flushWord(); continue; }  // &> file
            endSegment(false);
            continue;
        }
        if (c == QLatin1Char('>')) {
            // A file-descriptor number right before ">" belongs to it (2>).
            if (inWord) {
                bool digits = !word.isEmpty();
                for (const QChar &d : qAsConst(word)) digits = digits && d.isDigit();
                if (digits) { word.clear(); inWord = false; }
                else flushWord();
            }
            int j = i + 1;
            while (j < n && (cmd.at(j) == QLatin1Char('>') || cmd.at(j) == QLatin1Char('|'))) ++j;
            if (j < n && cmd.at(j) == QLatin1Char('&')) {  // >&2, 2>&1: no file
                ++j;
                while (j < n && (cmd.at(j).isDigit() || cmd.at(j) == QLatin1Char('-'))) ++j;
                i = j - 1;
                continue;
            }
            i = j - 1;
            redirectNext = true;
            continue;
        }
        if (c == QLatin1Char('<')) {
            flushWord();
            if (next == QLatin1Char('(')) { ++i; endSegment(false); }  // <(...)
            continue;
        }
        if (c == QLatin1Char('$') && next == QLatin1Char('(')) { ++i; endSegment(false); continue; }
        if (c == QLatin1Char('(') || c == QLatin1Char(')') || c == QLatin1Char('{')
            || c == QLatin1Char('}')) {
            endSegment(false);
            continue;
        }
        if (c == QLatin1Char('`') && kBackslashEscapes) { endSegment(false); continue; }
        word += c;
        inWord = true;
    }
    endSegment(false);
    return segs;
}

QString programName(const QString &word) {
    QString w = word;
    w.replace(QLatin1Char('\\'), QLatin1Char('/'));
    w = w.mid(w.lastIndexOf(QLatin1Char('/')) + 1).toLower();
    for (const char *ext : {".exe", ".cmd", ".bat", ".com", ".ps1"})
        if (w.endsWith(QLatin1String(ext))) w.chop(int(qstrlen(ext)));
    return w;
}

bool isAssignment(const QString &w) {
    static const QRegularExpression re(QStringLiteral("^[A-Za-z_][A-Za-z0-9_]*=.*$"));
    return re.match(w).hasMatch();
}

// The program a segment runs and its arguments, past env assignments and
// wrappers. `elevated` is set when a wrapper asks for root.
QStringList effectiveCommand(const QStringList &words, bool *elevated) {
    static const QSet<QString> elevators{QStringLiteral("sudo"), QStringLiteral("doas"),
                                         QStringLiteral("pkexec"), QStringLiteral("su"),
                                         QStringLiteral("gsudo"), QStringLiteral("runas")};
    static const QSet<QString> wrappers{QStringLiteral("env"), QStringLiteral("nohup"),
                                        QStringLiteral("time"), QStringLiteral("nice"),
                                        QStringLiteral("exec"), QStringLiteral("command"),
                                        QStringLiteral("builtin"), QStringLiteral("xargs"),
                                        QStringLiteral("stdbuf"), QStringLiteral("ionice"),
                                        QStringLiteral("timeout"), QStringLiteral("caffeinate"),
                                        QStringLiteral("then"), QStringLiteral("do"),
                                        QStringLiteral("else"), QStringLiteral("if"),
                                        QStringLiteral("while"), QStringLiteral("!")};
    int i = 0;
    while (i < words.size()) {
        const QString w = words.at(i);
        if (isAssignment(w)) { ++i; continue; }
        const QString p = programName(w);
        if (elevators.contains(p)) {
            if (elevated) *elevated = true;
            ++i;
            // its own options (-u user, -E, ...)
            while (i < words.size() && words.at(i).startsWith(QLatin1Char('-'))) {
                const QString opt = words.at(i);
                ++i;
                if ((opt == QLatin1String("-u") || opt == QLatin1String("-g")
                     || opt == QLatin1String("-c")) && i < words.size())
                    ++i;
            }
            continue;
        }
        if (wrappers.contains(p)) {
            ++i;
            while (i < words.size() && (words.at(i).startsWith(QLatin1Char('-')) || isAssignment(words.at(i))
                                        || (p == QLatin1String("timeout") && words.at(i).at(0).isDigit())
                                        || (p == QLatin1String("nice") && words.at(i).at(0).isDigit())))
                ++i;
            continue;
        }
        break;
    }
    return words.mid(i);
}

bool isFlag(const QString &w) {
    return w.startsWith(QLatin1Char('-'));
}

}  // namespace

QVector<Risk> assessRisk(const QString &command, const QString &workspaceRoot,
                         const QString &folderAbs) {
    QVector<Risk> out;
    QSet<QString> seen;
    auto add = [&](const QString &code) {
        if (seen.contains(code)) return;
        seen.insert(code);
        QString text;
        if (code == QLatin1String("elevation")) text = Text::tr("asks for administrator (root) rights");
        else if (code == QLatin1String("delete_outside")) text = Text::tr("deletes files outside the project folder");
        else if (code == QLatin1String("delete_everything")) text = Text::tr("deletes everything in the project folder");
        else if (code == QLatin1String("delete_variable_path"))
            text = Text::tr("deletes a path built from a variable, which may expand to something unexpected");
        else if (code == QLatin1String("download_exec")) text = Text::tr("runs a script downloaded from the internet");
        else if (code == QLatin1String("force_push"))
            text = Text::tr("force-pushes or deletes branches on a remote repository");
        else if (code == QLatin1String("discard_work"))
            text = Text::tr("throws away uncommitted changes or git history");
        else if (code == QLatin1String("disk")) text = Text::tr("can erase or reformat a disk");
        else if (code == QLatin1String("power")) text = Text::tr("shuts down or restarts the computer");
        else if (code == QLatin1String("permissions"))
            text = Text::tr("changes file permissions broadly or outside the project folder");
        else if (code == QLatin1String("kill_others")) text = Text::tr("ends other programs running on this computer");
        else if (code == QLatin1String("fork_bomb"))
            text = Text::tr("starts processes without limit and can freeze the computer");
        else if (code == QLatin1String("write_outside")) text = Text::tr("writes files outside the project folder");
        else if (code == QLatin1String("secrets")) text = Text::tr("reads or uses a credentials file");
        else if (code == QLatin1String("publish")) text = Text::tr("publishes to a public registry or release page");
        else if (code == QLatin1String("network")) text = Text::tr("reaches the network (downloads or uploads)");
        out.append(Risk{code, text});
    };

    const QString ws = QDir(workspaceRoot).canonicalPath().isEmpty()
                           ? QDir::cleanPath(workspaceRoot)
                           : QDir(workspaceRoot).canonicalPath();
    const QString base = folderAbs.isEmpty() ? ws : folderAbs;
    const QString lower = command.toLower();

    // Where a path argument points. Variables are not expanded: a path that
    // needs one is reported as such.
    enum class Where { Inside, Outside, Variable, Root };
    auto where = [&](const QString &rawArg) -> Where {
        QString a = rawArg.trimmed();
        if (a.isEmpty()) return Where::Inside;
        const QString al = a.toLower();
        if (a.startsWith(QLatin1Char('~')) || al.contains(QLatin1String("$home"))
            || al.contains(QLatin1String("${home}")) || al.contains(QLatin1String("%userprofile%"))
            || al.contains(QLatin1String("$env:userprofile")) || al.contains(QLatin1String("$env:homepath")))
            return Where::Outside;
        if (a.contains(QLatin1Char('$')) || a.contains(QLatin1Char('%'))) return Where::Variable;
        a.replace(QLatin1Char('\\'), QLatin1Char('/'));
        static const QRegularExpression drive(QStringLiteral("^[A-Za-z]:(/|$)"));
        const bool abs = a.startsWith(QLatin1Char('/')) || drive.match(a).hasMatch();
        if (ws.isEmpty()) return abs ? Where::Outside : Where::Inside;
        const QString full = QDir::cleanPath(abs ? a : base + QLatin1Char('/') + a);
        if (!insideFolder(full, ws)) return Where::Outside;
        // The project folder itself, or every file in it.
        QString rest = full.mid(ws.size());
        if (rest.isEmpty() || rest == QLatin1String("/") || rest == QLatin1String("/*")
            || rest == QLatin1String("/.*"))
            return Where::Root;
        return Where::Inside;
    };
    auto homeResolved = [&](QString a) {
        if (a.startsWith(QLatin1Char('~'))) a = QDir::homePath() + a.mid(1);
        a.replace(QLatin1Char('\\'), QLatin1Char('/'));
        static const QRegularExpression drive(QStringLiteral("^[A-Za-z]:(/|$)"));
        const bool abs = a.startsWith(QLatin1Char('/')) || drive.match(a).hasMatch();
        return QDir::cleanPath(abs ? a : base + QLatin1Char('/') + a);
    };

    static const QSet<QString> deleters{
        QStringLiteral("rm"), QStringLiteral("rmdir"), QStringLiteral("unlink"), QStringLiteral("shred"),
        QStringLiteral("srm"), QStringLiteral("del"), QStringLiteral("erase"), QStringLiteral("rd"),
        QStringLiteral("remove-item"), QStringLiteral("ri"), QStringLiteral("rimraf"),
        QStringLiteral("trash"), QStringLiteral("trash-put")};
    static const QSet<QString> shells{
        QStringLiteral("sh"), QStringLiteral("bash"), QStringLiteral("zsh"), QStringLiteral("dash"),
        QStringLiteral("ksh"), QStringLiteral("fish"), QStringLiteral("csh"), QStringLiteral("tcsh"),
        QStringLiteral("python"), QStringLiteral("python2"), QStringLiteral("python3"), QStringLiteral("py"),
        QStringLiteral("perl"), QStringLiteral("ruby"), QStringLiteral("node"), QStringLiteral("deno"),
        QStringLiteral("php"), QStringLiteral("pwsh"), QStringLiteral("powershell"), QStringLiteral("iex"),
        QStringLiteral("invoke-expression"), QStringLiteral("cmd"), QStringLiteral("source"),
        QStringLiteral(".")};
    static const QSet<QString> downloaders{
        QStringLiteral("curl"), QStringLiteral("wget"), QStringLiteral("fetch"), QStringLiteral("aria2c"),
        QStringLiteral("iwr"), QStringLiteral("irm"), QStringLiteral("invoke-webrequest"),
        QStringLiteral("invoke-restmethod"), QStringLiteral("http"), QStringLiteral("https"),
        QStringLiteral("start-bitstransfer")};
    static const QSet<QString> netTools{
        QStringLiteral("ssh"), QStringLiteral("scp"), QStringLiteral("sftp"), QStringLiteral("ftp"),
        QStringLiteral("telnet"), QStringLiteral("nc"), QStringLiteral("ncat"), QStringLiteral("netcat"),
        QStringLiteral("socat"), QStringLiteral("npx"), QStringLiteral("bunx"), QStringLiteral("pnpx"),
        QStringLiteral("gh"), QStringLiteral("glab")};
    // package managers: the sub-commands that fetch from the network
    static const QHash<QString, QStringList> fetchVerbs{
        {QStringLiteral("npm"), {"install", "i", "add", "ci", "update", "upgrade", "exec", "create", "init"}},
        {QStringLiteral("pnpm"), {"install", "i", "add", "update", "up", "dlx", "create"}},
        {QStringLiteral("yarn"), {"install", "add", "upgrade", "up", "dlx", "create"}},
        {QStringLiteral("bun"), {"install", "i", "add", "update", "x", "create"}},
        {QStringLiteral("pip"), {"install", "download", "wheel"}},
        {QStringLiteral("pip3"), {"install", "download", "wheel"}},
        {QStringLiteral("pipx"), {"install", "run", "upgrade"}},
        {QStringLiteral("uv"), {"add", "sync", "lock", "pip", "tool", "run"}},
        {QStringLiteral("poetry"), {"install", "add", "update", "lock"}},
        {QStringLiteral("cargo"), {"install", "add", "update", "fetch", "search"}},
        {QStringLiteral("go"), {"get", "install", "mod"}},
        {QStringLiteral("gem"), {"install", "update", "fetch"}},
        {QStringLiteral("bundle"), {"install", "update"}},
        {QStringLiteral("composer"), {"install", "require", "update"}},
        {QStringLiteral("dotnet"), {"restore", "add", "tool"}},
        {QStringLiteral("conda"), {"install", "create", "update"}},
        {QStringLiteral("mamba"), {"install", "create", "update"}},
        {QStringLiteral("apt"), {"install", "update", "upgrade", "full-upgrade", "dist-upgrade"}},
        {QStringLiteral("apt-get"), {"install", "update", "upgrade", "dist-upgrade"}},
        {QStringLiteral("dnf"), {"install", "update", "upgrade"}},
        {QStringLiteral("yum"), {"install", "update", "upgrade"}},
        {QStringLiteral("zypper"), {"install", "in", "update", "up"}},
        {QStringLiteral("pacman"), {"-s", "-sy", "-syu", "-syy", "-syyu", "-u"}},
        {QStringLiteral("brew"), {"install", "upgrade", "update", "tap"}},
        {QStringLiteral("port"), {"install", "upgrade", "selfupdate"}},
        {QStringLiteral("choco"), {"install", "upgrade"}},
        {QStringLiteral("winget"), {"install", "upgrade"}},
        {QStringLiteral("scoop"), {"install", "update"}},
        {QStringLiteral("snap"), {"install", "refresh"}},
        {QStringLiteral("flatpak"), {"install", "update"}},
        {QStringLiteral("docker"), {"pull", "login", "build", "run"}},
        {QStringLiteral("podman"), {"pull", "login", "build", "run"}},
    };
    static const QHash<QString, QStringList> publishVerbs{
        {QStringLiteral("npm"), {"publish"}},   {QStringLiteral("pnpm"), {"publish"}},
        {QStringLiteral("yarn"), {"publish", "npm"}}, {QStringLiteral("cargo"), {"publish"}},
        {QStringLiteral("twine"), {"upload"}},  {QStringLiteral("gem"), {"push"}},
        {QStringLiteral("docker"), {"push"}},   {QStringLiteral("podman"), {"push"}},
        {QStringLiteral("poetry"), {"publish"}}, {QStringLiteral("flit"), {"publish"}},
        {QStringLiteral("vsce"), {"publish"}},  {QStringLiteral("mvn"), {"deploy"}},
        {QStringLiteral("gradle"), {"publish"}}, {QStringLiteral("uv"), {"publish"}},
    };

    // Raw-text patterns a word split cannot see.
    {
        static const QRegularExpression forkBomb(QStringLiteral(":\\s*\\(\\s*\\)\\s*\\{[^}]*:\\s*\\|\\s*:\\s*&"));
        if (forkBomb.match(command).hasMatch()) add(QStringLiteral("fork_bomb"));
        static const QRegularExpression subDownload(QStringLiteral(
            "(?:<|\\$)\\(\\s*(?:curl|wget|iwr|irm|invoke-webrequest|invoke-restmethod)\\b"),
            QRegularExpression::CaseInsensitiveOption);
        static const QRegularExpression runner(QStringLiteral(
            "\\b(?:sh|bash|zsh|dash|ksh|python[0-9.]*|perl|ruby|node|source)\\b|(?:^|\\s)\\.\\s"),
            QRegularExpression::CaseInsensitiveOption);
        if (subDownload.match(command).hasMatch() && runner.match(command).hasMatch())
            add(QStringLiteral("download_exec"));
        static const QRegularExpression iexDownload(QStringLiteral(
            "\\b(?:iex|invoke-expression)\\b[\\s\\S]*\\b(?:downloadstring|downloadfile|net\\.webclient|"
            "invoke-webrequest|invoke-restmethod|iwr|irm)\\b|\\b(?:downloadstring|iwr|irm|"
            "invoke-webrequest|invoke-restmethod)\\b[\\s\\S]*\\|\\s*(?:iex|invoke-expression)\\b"),
            QRegularExpression::CaseInsensitiveOption);
        if (iexDownload.match(command).hasMatch()) add(QStringLiteral("download_exec"));
        if (lower.contains(QLatin1String("-verb runas")) || lower.contains(QLatin1String("-verb:runas")))
            add(QStringLiteral("elevation"));
    }

    const QVector<Segment> segs = splitSegments(command);
    bool pipelineDownloads = false;  // an earlier segment of this pipeline downloads
    for (const Segment &seg : segs) {
        if (!seg.pipedIn) pipelineDownloads = false;
        bool elevated = false;
        const QStringList cmd = effectiveCommand(seg.words, &elevated);
        if (elevated) add(QStringLiteral("elevation"));

        // Redirections: > /dev/sda, > ~/.bashrc, > ../x
        for (const QString &target : seg.redirects) {
            const QString t = target.trimmed();
            const QString tl = t.toLower();
            if (tl == QLatin1String("/dev/null") || tl == QLatin1String("nul") || tl == QLatin1String("$null")
                || tl == QLatin1String("/dev/stdout") || tl == QLatin1String("/dev/stderr")
                || tl == QLatin1String("/dev/tty") || t.isEmpty())
                continue;
            if (tl.startsWith(QLatin1String("/dev/")) || tl.startsWith(QLatin1String("\\\\.\\physicaldrive"))) {
                add(QStringLiteral("disk"));
                continue;
            }
            const Where w = where(t);
            if (w == Where::Outside || w == Where::Variable) add(QStringLiteral("write_outside"));
            if (PathDenylist::isSecretPath(homeResolved(t))) add(QStringLiteral("secrets"));
        }
        if (cmd.isEmpty()) continue;
        const QString prog = programName(cmd.first());
        const QStringList args = cmd.mid(1);
        QStringList argsLower;
        for (const QString &a : args) argsLower << a.toLower();
        // The first argument that is not an option: the sub-command.
        QString sub;
        for (const QString &a : argsLower)
            if (!isFlag(a)) { sub = a; break; }

        // Credentials named anywhere in the arguments.
        for (const QString &a : args) {
            if (a.isEmpty() || isFlag(a)) continue;
            if (!(a.contains(QLatin1Char('/')) || a.contains(QLatin1Char('\\')) || a.startsWith(QLatin1Char('.'))
                  || a.startsWith(QLatin1Char('~'))))
                continue;
            if (PathDenylist::isSecretPath(homeResolved(a))) add(QStringLiteral("secrets"));
        }

        // Download piped into an interpreter.
        if (downloaders.contains(prog)) pipelineDownloads = true;
        if (seg.pipedIn && pipelineDownloads && shells.contains(prog)) add(QStringLiteral("download_exec"));

        // Deleting.
        auto checkDeleteTargets = [&](const QStringList &targets, bool recursive) {
            for (const QString &t : targets) {
                const Where w = where(t);
                if (w == Where::Outside) add(QStringLiteral("delete_outside"));
                else if (w == Where::Variable) add(QStringLiteral("delete_variable_path"));
                else if (w == Where::Root && recursive) add(QStringLiteral("delete_everything"));
                else if (w == Where::Root && t.contains(QLatin1Char('*'))) add(QStringLiteral("delete_everything"));
            }
        };
        if (deleters.contains(prog)) {
            bool recursive = false;
            QStringList targets;
            const bool winStyle = prog == QLatin1String("del") || prog == QLatin1String("erase")
                                  || prog == QLatin1String("rd");
            const bool psStyle = prog == QLatin1String("remove-item") || prog == QLatin1String("ri");
            for (int i = 0; i < args.size(); ++i) {
                const QString a = args.at(i);
                const QString al = argsLower.at(i);
                if (winStyle && al.size() == 2 && al.startsWith(QLatin1Char('/'))) {
                    if (al == QLatin1String("/s")) recursive = true;
                    continue;
                }
                if (psStyle && isFlag(al)) {
                    if (al.startsWith(QLatin1String("-rec"))) recursive = true;
                    if ((al.startsWith(QLatin1String("-path")) || al.startsWith(QLatin1String("-literalpath")))
                        && i + 1 < args.size())
                        targets << args.at(++i);
                    continue;
                }
                if (isFlag(al)) {
                    if (al == QLatin1String("--recursive") || al == QLatin1String("--no-preserve-root")
                        || (!al.startsWith(QLatin1String("--")) && (al.contains(QLatin1Char('r'))
                                                                     || al.contains(QLatin1Char('R')))))
                        recursive = true;
                    continue;
                }
                targets << a;
            }
            if (prog == QLatin1String("rmdir") || prog == QLatin1String("rd")) recursive = recursive || true;
            checkDeleteTargets(targets, recursive);
        }
        if (prog == QLatin1String("find")
            && (argsLower.contains(QLatin1String("-delete"))
                || (argsLower.contains(QLatin1String("-exec")) && argsLower.contains(QLatin1String("rm"))))) {
            QStringList targets;
            for (const QString &a : args) {
                if (isFlag(a) || a.startsWith(QLatin1Char('(')) || a.startsWith(QLatin1Char('!'))) break;
                targets << a;
            }
            if (targets.isEmpty()) targets << QStringLiteral(".");
            checkDeleteTargets(targets, true);
        }

        // git
        if (prog == QLatin1String("git")) {
            QString gsub;
            QStringList rest;
            for (int i = 0; i < argsLower.size(); ++i) {
                const QString a = argsLower.at(i);
                if (gsub.isEmpty()) {
                    if (a == QLatin1String("-c") || a == QLatin1String("-C") || args.at(i) == QLatin1String("-C")) {
                        ++i;
                        continue;
                    }
                    if (isFlag(a)) continue;
                    gsub = a;
                    continue;
                }
                rest << a;
            }
            auto has = [&](std::initializer_list<const char *> flags) {
                for (const char *f : flags)
                    if (rest.contains(QLatin1String(f))) return true;
                return false;
            };
            if (gsub == QLatin1String("push")) {
                bool force = has({"--force", "-f", "--mirror", "--delete", "-d", "--prune"});
                for (const QString &r : qAsConst(rest)) {
                    if (r.startsWith(QLatin1String("--force"))) force = true;
                    if (!isFlag(r) && (r.startsWith(QLatin1Char('+')) || r.startsWith(QLatin1Char(':')))) force = true;
                }
                add(force ? QStringLiteral("force_push") : QStringLiteral("network"));
            } else if (gsub == QLatin1String("reset") && has({"--hard", "--merge", "--keep"})) {
                add(QStringLiteral("discard_work"));
            } else if (gsub == QLatin1String("clean")) {
                bool force = has({"--force"});
                for (const QString &r : qAsConst(rest))
                    if (r.startsWith(QLatin1Char('-')) && !r.startsWith(QLatin1String("--")) && r.contains(QLatin1Char('f')))
                        force = true;
                if (force) add(QStringLiteral("discard_work"));
            } else if (gsub == QLatin1String("checkout") || gsub == QLatin1String("restore")) {
                const bool all = rest.contains(QLatin1String(".")) || rest.contains(QLatin1String(":/"))
                                 || has({"-f", "--force"});
                if (all && !rest.contains(QLatin1String("--staged"))) add(QStringLiteral("discard_work"));
            } else if (gsub == QLatin1String("stash")
                       && (rest.value(0) == QLatin1String("drop") || rest.value(0) == QLatin1String("clear"))) {
                add(QStringLiteral("discard_work"));
            } else if (gsub == QLatin1String("branch") && (has({"-D"}) || args.contains(QLatin1String("-D")))) {
                add(QStringLiteral("discard_work"));
            } else if (gsub == QLatin1String("filter-branch") || gsub == QLatin1String("filter-repo")
                       || (gsub == QLatin1String("reflog") && rest.value(0) == QLatin1String("expire"))
                       || (gsub == QLatin1String("gc") && has({"--prune=now"}))) {
                add(QStringLiteral("discard_work"));
            } else if (gsub == QLatin1String("pull") || gsub == QLatin1String("fetch")
                       || gsub == QLatin1String("clone") || gsub == QLatin1String("ls-remote")
                       || (gsub == QLatin1String("submodule") && rest.contains(QLatin1String("update")))
                       || (gsub == QLatin1String("remote") && rest.contains(QLatin1String("update")))) {
                add(QStringLiteral("network"));
            }
        }

        // Disks
        static const QSet<QString> diskTools{
            QStringLiteral("mkfs"), QStringLiteral("mke2fs"), QStringLiteral("mkswap"), QStringLiteral("fdisk"),
            QStringLiteral("sfdisk"), QStringLiteral("gdisk"), QStringLiteral("cfdisk"), QStringLiteral("parted"),
            QStringLiteral("wipefs"), QStringLiteral("diskpart"), QStringLiteral("format-volume"),
            QStringLiteral("clear-disk"), QStringLiteral("initialize-disk"), QStringLiteral("remove-partition"),
            QStringLiteral("blkdiscard")};
        if (diskTools.contains(prog) || prog.startsWith(QLatin1String("mkfs."))) add(QStringLiteral("disk"));
        if (prog == QLatin1String("format")) {
            static const QRegularExpression driveArg(QStringLiteral("^[a-z]:$"));
            for (const QString &a : argsLower)
                if (driveArg.match(a).hasMatch()) add(QStringLiteral("disk"));
        }
        if (prog == QLatin1String("dd")) {
            for (const QString &a : argsLower)
                if (a.startsWith(QLatin1String("of=/dev/")) && a != QLatin1String("of=/dev/null"))
                    add(QStringLiteral("disk"));
        }
        if (prog == QLatin1String("diskutil")
            && (sub.startsWith(QLatin1String("erase")) || sub == QLatin1String("partitiondisk")
                || sub == QLatin1String("zerodisk") || sub == QLatin1String("randomdisk")))
            add(QStringLiteral("disk"));

        // Power
        static const QSet<QString> powerTools{
            QStringLiteral("shutdown"), QStringLiteral("reboot"), QStringLiteral("halt"),
            QStringLiteral("poweroff"), QStringLiteral("stop-computer"), QStringLiteral("restart-computer")};
        if (powerTools.contains(prog)) add(QStringLiteral("power"));
        if (prog == QLatin1String("systemctl")
            && (sub == QLatin1String("poweroff") || sub == QLatin1String("reboot") || sub == QLatin1String("halt")
                || sub == QLatin1String("kexec") || sub == QLatin1String("suspend")
                || sub == QLatin1String("hibernate")))
            add(QStringLiteral("power"));
        if (prog == QLatin1String("init") && (sub == QLatin1String("0") || sub == QLatin1String("6")))
            add(QStringLiteral("power"));

        // Permissions
        if (prog == QLatin1String("chmod") || prog == QLatin1String("chown") || prog == QLatin1String("chgrp")) {
            // chmod MODE FILE..., chown OWNER FILE...; -R / --recursive.
            // "-w" or "-rwx" is a chmod mode, not an option (case matters:
            // -R recurses, -r removes read permission).
            static const QRegularExpression symbolicMode(QStringLiteral("^[-+=][rwxXst]+$"));
            bool recursive = false, wide = false;
            QStringList positional;
            for (const QString &a : args) {
                if (a == QLatin1String("-R") || a == QLatin1String("--recursive")) {
                    recursive = true;
                    continue;
                }
                const bool chmodMode = prog == QLatin1String("chmod") && symbolicMode.match(a).hasMatch()
                                       && a != QLatin1String("-R");
                if (a.startsWith(QLatin1Char('-')) && !chmodMode) {
                    if (!a.startsWith(QLatin1String("--")) && a.contains(QLatin1Char('R'))) recursive = true;
                    continue;
                }
                positional << a;
            }
            const QString first = positional.value(0).toLower();
            if (prog == QLatin1String("chmod")
                && (first.endsWith(QLatin1String("777")) || first.endsWith(QLatin1String("666"))
                    || first.contains(QLatin1String("o+w")) || first.contains(QLatin1String("a+w"))
                    || first.contains(QLatin1String("a+rwx")) || first.contains(QLatin1String("ugo+rwx"))))
                wide = true;
            bool outside = false;
            for (const QString &t : positional.mid(1)) {
                const Where w = where(t);
                if (w == Where::Outside || w == Where::Variable) outside = true;
            }
            if (outside || (wide && recursive)) add(QStringLiteral("permissions"));
        }
        if (prog == QLatin1String("icacls") || prog == QLatin1String("cacls") || prog == QLatin1String("takeown")
            || prog == QLatin1String("set-acl")) {
            bool outside = false;
            for (const QString &a : args)
                if (!isFlag(a) && !a.startsWith(QLatin1Char('/')) && where(a) == Where::Outside) outside = true;
            if (outside || lower.contains(QLatin1String("everyone"))) add(QStringLiteral("permissions"));
        }

        // Other programs
        if (prog == QLatin1String("killall") || prog == QLatin1String("pkill") || prog == QLatin1String("killall5"))
            add(QStringLiteral("kill_others"));
        if (prog == QLatin1String("kill") && (args.contains(QLatin1String("-1")) && args.indexOf(QLatin1String("-1")) == args.size() - 1))
            add(QStringLiteral("kill_others"));
        if (prog == QLatin1String("taskkill") && argsLower.contains(QLatin1String("/im")))
            add(QStringLiteral("kill_others"));
        if (prog == QLatin1String("stop-process") && (argsLower.contains(QLatin1String("-name"))
                                                       || argsLower.contains(QLatin1String("-processname"))))
            add(QStringLiteral("kill_others"));

        // Writing outside the project
        static const QSet<QString> copiers{
            QStringLiteral("cp"), QStringLiteral("mv"), QStringLiteral("install"), QStringLiteral("ln"),
            QStringLiteral("copy"), QStringLiteral("move"), QStringLiteral("xcopy"), QStringLiteral("robocopy"),
            QStringLiteral("rsync")};
        if (copiers.contains(prog)) {
            QStringList positional;
            for (const QString &a : args)
                if (!isFlag(a) && !(a.size() == 2 && a.startsWith(QLatin1Char('/')))) positional << a;
            const bool remote = prog == QLatin1String("rsync")
                                && std::any_of(positional.cbegin(), positional.cend(), [](const QString &p) {
                                       return p.contains(QLatin1Char(':')) && !p.contains(QLatin1String(":/"))
                                              && !p.contains(QLatin1String(":\\"));
                                   });
            if (remote) {
                add(QStringLiteral("network"));
            } else if (!positional.isEmpty()) {
                // mv takes files away from where they were: its sources count too.
                const QStringList checked = prog == QLatin1String("mv") || prog == QLatin1String("move")
                                                ? positional : QStringList{positional.last()};
                for (const QString &t : checked) {
                    const Where w = where(t);
                    if (w == Where::Outside || w == Where::Variable) add(QStringLiteral("write_outside"));
                }
            }
        }
        if (prog == QLatin1String("tee")) {
            for (const QString &a : args)
                if (!isFlag(a) && (where(a) == Where::Outside || where(a) == Where::Variable))
                    add(QStringLiteral("write_outside"));
        }
        static const QSet<QString> psWriters{
            QStringLiteral("copy-item"), QStringLiteral("cpi"), QStringLiteral("move-item"), QStringLiteral("mi"),
            QStringLiteral("set-content"), QStringLiteral("sc"), QStringLiteral("add-content"),
            QStringLiteral("ac"), QStringLiteral("out-file"), QStringLiteral("new-item"), QStringLiteral("ni")};
        if (psWriters.contains(prog)) {
            for (int i = 0; i < args.size(); ++i) {
                const QString al = argsLower.at(i);
                if (isFlag(al)) {
                    if ((al.startsWith(QLatin1String("-dest")) || al.startsWith(QLatin1String("-path"))
                         || al.startsWith(QLatin1String("-filepath")) || al.startsWith(QLatin1String("-literalpath")))
                        && i + 1 < args.size()) {
                        const Where w = where(args.at(++i));
                        if (w == Where::Outside || w == Where::Variable) add(QStringLiteral("write_outside"));
                    }
                    continue;
                }
                const Where w = where(args.at(i));
                if (w == Where::Outside) add(QStringLiteral("write_outside"));
            }
        }

        // Publishing and the network
        const auto pub = publishVerbs.constFind(prog);
        bool published = false;
        if (pub != publishVerbs.constEnd() && pub->contains(sub)) {
            add(QStringLiteral("publish"));
            published = true;
        }
        if (prog == QLatin1String("gh") && (sub == QLatin1String("release") || sub == QLatin1String("repo")))
            published = true, add(QStringLiteral("publish"));
        if (!published) {
            if (downloaders.contains(prog) || netTools.contains(prog)) add(QStringLiteral("network"));
            const auto fv = fetchVerbs.constFind(prog);
            if (fv != fetchVerbs.constEnd() && fv->contains(sub)) add(QStringLiteral("network"));
            // python -m pip install ...
            if ((prog.startsWith(QLatin1String("python")) || prog == QLatin1String("py"))
                && argsLower.contains(QLatin1String("-m")) && argsLower.contains(QLatin1String("pip"))
                && (argsLower.contains(QLatin1String("install")) || argsLower.contains(QLatin1String("download"))))
                add(QStringLiteral("network"));
            if ((prog.startsWith(QLatin1String("python")) || prog == QLatin1String("py"))
                && argsLower.contains(QLatin1String("twine")) && argsLower.contains(QLatin1String("upload")))
                add(QStringLiteral("publish"));
        }
    }
    return out;
}

// ═══════════════════════════════════════════════════════════════════════
// Output pipeline
// ═══════════════════════════════════════════════════════════════════════

QString AnsiStripper::feed(const QString &text) {
    QString out;
    out.reserve(text.size());
    const QChar *d = text.constData();
    const int n = text.size();
    for (int i = 0; i < n; ++i) {
        const ushort u = d[i].unicode();
        bool again = true;
        while (again) {
            again = false;
            switch (m_state) {
            case Normal:
                if (u == 0x1B) { m_state = Esc; m_seqLen = 0; }
                else if (u == 0x9B) { m_state = Csi; m_seqLen = 0; }
                else if (u == 0x90 || u == 0x98 || u == 0x9D || u == 0x9E || u == 0x9F) {
                    m_state = StringSeq;
                    m_seqLen = 0;
                } else if (u == '\n' || u == '\t' || u == '\r') {
                    out += d[i];
                } else if (u < 0x20 || u == 0x7F || (u >= 0x80 && u < 0xA0)) {
                    // other control characters (bell, backspace, ...) are dropped
                } else {
                    out += d[i];
                }
                break;
            case Esc:
                if (u == '[') { m_state = Csi; }
                else if (u == ']' || u == 'P' || u == 'X' || u == '^' || u == '_') { m_state = StringSeq; }
                else if (u >= 0x20 && u <= 0x2F) { m_state = EscIntermediate; }
                else if (u == 0x1B) { /* stays */ }
                else if (u == '\n') { m_state = Normal; out += d[i]; }
                else { m_state = Normal; }  // a two-byte sequence ends here
                break;
            case EscIntermediate:
                if (u >= 0x20 && u <= 0x2F) {
                    if (++m_seqLen > 16) m_state = Normal;
                } else if (u == '\n') {
                    m_state = Normal;
                    out += d[i];
                } else {
                    m_state = Normal;
                }
                break;
            case Csi:
                if (u >= 0x40 && u <= 0x7E) {
                    m_state = Normal;
                } else if (u >= 0x20 && u <= 0x3F) {
                    if (++m_seqLen > 256) m_state = Normal;
                } else if (u == 0x1B) {
                    m_state = Esc;
                } else {
                    // A broken sequence: drop it, keep the text that follows.
                    m_state = Normal;
                    again = true;
                }
                break;
            case StringSeq:
                if (u == 0x07 || u == 0x9C) m_state = Normal;
                else if (u == 0x1B) m_state = StringSeqEsc;
                else if (++m_seqLen > 4096) m_state = Normal;  // never terminated: give the text back
                break;
            case StringSeqEsc:
                if (u == '\\') {
                    m_state = Normal;
                } else {
                    m_state = Esc;
                    again = true;
                }
                break;
            }
        }
    }
    return out;
}

void LineDigest::feed(const QString &text) {
    const QChar *d = text.constData();
    const int n = text.size();
    for (int i = 0; i < n; ++i) {
        const QChar c = d[i];
        if (m_pendingCR) {
            m_pendingCR = false;
            if (c == QLatin1Char('\n')) { endLine(); continue; }
            // A lone carriage return: the line is written again from its start.
            m_cur.clear();
            m_curExtra = 0;
        }
        if (c == QLatin1Char('\r')) { m_pendingCR = true; continue; }
        if (c == QLatin1Char('\n')) { endLine(); continue; }
        if (m_cur.size() < kMaxLineChars) m_cur += c;
        else ++m_curExtra;
        m_curHasText = true;
    }
}

void LineDigest::finish() {
    m_pendingCR = false;
    if (m_curHasText || !m_cur.isEmpty()) endLine();
}

void LineDigest::endLine() {
    QString line = m_cur;
    if (m_curExtra > 0)
        line += QStringLiteral(" … [%1 more characters on this line]").arg(m_curExtra);
    ++m_total;
    if (m_head.size() < kHeadLines) {
        m_head.append(line);
    } else if (m_ring.size() < kTailLines) {
        m_ring.append(line);
    } else {
        m_ring[m_ringStart] = line;
        m_ringStart = (m_ringStart + 1) % kTailLines;
    }
    m_cur.clear();
    m_curExtra = 0;
    m_curHasText = false;
}

QStringList LineDigest::tail() const {
    QStringList out;
    out.reserve(m_ring.size());
    for (int i = 0; i < m_ring.size(); ++i) out << m_ring.at((m_ringStart + i) % m_ring.size());
    return out;
}

QString joinDigest(const QStringList &head, const QStringList &tail, int totalLines, int headKeep,
                   int tailKeep, int *omitted) {
    const int h = qBound(0, headKeep, head.size());
    const int t = qBound(0, tailKeep, tail.size());
    const int gap = qMax(0, totalLines - h - t);
    if (omitted) *omitted = gap;
    QStringList lines = head.mid(0, h);
    if (gap > 0) lines << QStringLiteral("[... %1 lines omitted ...]").arg(gap);
    lines += tail.mid(tail.size() - t);
    return lines.join(QLatin1Char('\n'));
}

QString resultContent(const Request &req, const QString &requested, const QString &ran,
                      const Outcome &o, int tokenCap) {
    const bool clean = o.started && !o.timedOut && !o.stopped && !o.crashed;
    const bool ok = clean && o.exitCode == 0;
    const double secs = o.durationMs / 1000.0;
    QString kind, message;
    if (!o.started) {
        kind = QStringLiteral("start_failed");
        message = QStringLiteral("The shell (%1) could not be started: %2. Nothing ran.")
                      .arg(o.shell, o.startError.isEmpty() ? QStringLiteral("unknown error") : o.startError);
    } else if (o.timedOut) {
        kind = QStringLiteral("timeout");
        message = QStringLiteral("The command did not finish within %1 seconds and was stopped, together "
                                 "with everything it started. Its output up to then is in result.output.")
                      .arg(req.timeoutSec);
    } else if (o.stopped) {
        kind = QStringLiteral("stopped");
        if (o.stopReason == QLatin1String("panel-closed"))
            message = QStringLiteral("The command was stopped after %1 seconds because the user closed the "
                                     "AI panel; it did not finish. Its output up to then is in result.output.")
                          .arg(secs, 0, 'f', 1);
        else
            message = QStringLiteral("The user stopped the command after %1 seconds; it did not finish. Its "
                                     "output up to then is in result.output. Do not run it again unless the "
                                     "user asks.")
                          .arg(secs, 0, 'f', 1);
    } else if (o.crashed) {
        kind = QStringLiteral("crashed");
        message = QStringLiteral("The command ended abnormally (killed or crashed). Its output is in "
                                 "result.output.");
    } else if (o.exitCode != 0) {
        kind = QStringLiteral("exit_nonzero");
        message = QStringLiteral("The command exited with code %1. Its output is in result.output.")
                      .arg(o.exitCode);
    }

    // Credentials in the output never reach the model; the user's own view
    // and the saved log keep them.
    QStringList head, tail;
    for (const QString &l : o.head) head << CredScrub::redact(l);
    for (const QString &l : o.tail) tail << CredScrub::redact(l);

    auto build = [&](int headKeep, int tailKeep) {
        QJsonObject r;
        r[QStringLiteral("command")] = ran;
        if (requested != ran) {
            r[QStringLiteral("requested_command")] = requested;
            r[QStringLiteral("edited_by_user")] = true;
        }
        r[QStringLiteral("folder")] = req.folderShown;
        r[QStringLiteral("shell")] = o.shell;
        r[QStringLiteral("duration_ms")] = double(o.durationMs);
        r[QStringLiteral("timed_out")] = o.timedOut;
        r[QStringLiteral("exit_code")] = clean ? QJsonValue(o.exitCode) : QJsonValue(QJsonValue::Null);
        if (o.stopped) r[QStringLiteral("stopped")] = true;
        int omitted = 0;
        r[QStringLiteral("output")] = joinDigest(head, tail, o.totalLines, headKeep, tailKeep, &omitted);
        r[QStringLiteral("output_lines")] = o.totalLines;
        if (omitted > 0) r[QStringLiteral("lines_omitted")] = omitted;
        QJsonObject body;
        body[QStringLiteral("ok")] = ok;
        if (!ok) {
            body[QStringLiteral("error_kind")] = kind;
            body[QStringLiteral("message")] = message;
        }
        if (o.started) body[QStringLiteral("result")] = r;
        return QString::fromUtf8(QJsonDocument(body).toJson(QJsonDocument::Compact));
    };
    if (!o.started) return build(0, 0);

    const int cap = tokenCap > 0 ? tokenCap : kDefaultResultTokens;
    auto atScale = [&](int pct) {
        return build((kModelHeadLines * pct + 99) / 100, (kModelTailLines * pct + 99) / 100);
    };
    const QString full = atScale(100);
    if (AiContextBudget::resultTokens(full) <= cap) return full;
    // Fewer lines from both ends, the tail favoured, until it fits.
    const int best = AiContextBudget::largestFitting(0, 99, [&](int pct) {
        return AiContextBudget::resultTokens(atScale(pct)) <= cap;
    });
    if (best >= 0) return atScale(best);
    return build(0, 0);
}

QString logFolder() {
    QString base = QStandardPaths::writableLocation(QStandardPaths::CacheLocation);
    if (base.isEmpty()) base = QDir::tempPath() + QStringLiteral("/notepatra");
    return base + QStringLiteral("/agent-commands");
}

// ═══════════════════════════════════════════════════════════════════════
// ProcessRunner
// ═══════════════════════════════════════════════════════════════════════

namespace {

// POSIX: the shell becomes the leader of a new session and process group,
// so one signal to the group reaches everything it starts (and it has no
// controlling terminal: a tool that opens /dev/tty for a password fails at
// once instead of waiting).
class GroupProcess : public QProcess {
public:
    explicit GroupProcess(QObject *parent) : QProcess(parent) {
#if defined(Q_OS_UNIX) && QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        setChildProcessModifier([]() { ::setsid(); });
#endif
    }

protected:
#if defined(Q_OS_UNIX) && QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    void setupChildProcess() override { ::setsid(); }
#endif
};

#ifdef Q_OS_LINUX
// Everything below `root` in the process tree, from /proc (processes that
// left the group with a session or group of their own).
QVector<qint64> linuxDescendants(qint64 root) {
    QHash<qint64, QVector<qint64>> children;
    const QStringList entries = QDir(QStringLiteral("/proc")).entryList(QDir::Dirs | QDir::NoDotAndDotDot);
    for (const QString &e : entries) {
        bool num = false;
        const qint64 pid = e.toLongLong(&num);
        if (!num) continue;
        QFile f(QStringLiteral("/proc/%1/stat").arg(pid));
        if (!f.open(QIODevice::ReadOnly)) continue;
        const QByteArray st = f.readAll();
        const int rp = st.lastIndexOf(')');
        if (rp < 0) continue;
        const QList<QByteArray> rest = st.mid(rp + 2).split(' ');
        if (rest.size() < 2) continue;
        children[rest.at(1).toLongLong()].append(pid);
    }
    QVector<qint64> out;
    QVector<qint64> todo{root};
    while (!todo.isEmpty()) {
        const qint64 p = todo.takeLast();
        for (qint64 c : children.value(p)) {
            out.append(c);
            todo.append(c);
        }
    }
    return out;
}
#endif

#ifdef Q_OS_UNIX
// Signals a finished run's process group once more after the grace period:
// whatever it left behind and ignored SIGTERM. Needs no runner.
void killGroupLater(qint64 pgid) {
    if (pgid <= 1 || !QCoreApplication::instance()) return;
    QTimer::singleShot(kStopGraceMs, QCoreApplication::instance(), [pgid]() {
        if (::kill(-pid_t(pgid), 0) == 0) ::kill(-pid_t(pgid), SIGKILL);
    });
}
#endif

// PowerShell: the command runs as a script passed base64-encoded, so no
// quoting rule of the command line can change it. The exit code follows the
// last command: 0 when it succeeded, else the native program's code (or 1).
QString powerShellScript(const QString &command) {
    return QStringLiteral(
               "try { [Console]::OutputEncoding = [System.Text.UTF8Encoding]::new($false) } catch {}\n"
               "$global:LASTEXITCODE = 0\n") +
           command +
           QStringLiteral("\nif ($?) { exit 0 }\n"
                          "if ($global:LASTEXITCODE) { exit $global:LASTEXITCODE }\n"
                          "exit 1\n");
}

}  // namespace

void ProcessRunner::commandLineFor(const NpShellChoice &shell, const QString &command, QString *program,
                                   QStringList *args, QString *nativeArgs) {
    *program = shell.path;
    args->clear();
    nativeArgs->clear();
    if (shell.isPowerShell()) {
        const QString script = powerShellScript(command);
        const QByteArray utf16(reinterpret_cast<const char *>(script.utf16()), int(script.size() * 2));
        *args = QStringList{QStringLiteral("-NoProfile"), QStringLiteral("-NonInteractive"),
                            QStringLiteral("-EncodedCommand"), QString::fromLatin1(utf16.toBase64())};
    } else if (shell.isCmd()) {
        // cmd /s /c "..." strips exactly the outer quotes, so the command
        // reaches cmd as typed; chcp makes cmd's own output UTF-8.
        *nativeArgs = QStringLiteral("/d /s /c \"chcp 65001>nul & ") + command + QLatin1Char('"');
    } else {
        *args = QStringList{shell.flag, command};
    }
}

ProcessRunner::ProcessRunner(QObject *parent) : QObject(parent) {
    m_timeout = new QTimer(this);
    m_timeout->setSingleShot(true);
    connect(m_timeout, &QTimer::timeout, this, [this]() {
        if (!m_running) return;
        m_outcome.timedOut = true;
        stop(QStringLiteral("timeout"));
    });
    m_grace = new QTimer(this);
    m_grace->setSingleShot(true);
    connect(m_grace, &QTimer::timeout, this, [this]() {
        if (m_running) signalTree(true);
    });
    m_notify = new QTimer(this);
    m_notify->setSingleShot(true);
    m_notify->setInterval(kNotifyIntervalMs);
    connect(m_notify, &QTimer::timeout, this, &ProcessRunner::outputAvailable);
}

ProcessRunner::~ProcessRunner() {
    if (m_proc) {
        disconnect(m_proc, nullptr, this, nullptr);
        if (m_proc->state() != QProcess::NotRunning) {
            signalTree(true);
            m_proc->waitForFinished(2000);
        }
#ifdef Q_OS_UNIX
        else if (m_pid > 1) {
            ::kill(-pid_t(m_pid), SIGKILL);  // leftovers of a finished run
        }
#endif
    }
#ifdef Q_OS_WIN
    if (m_job) {
        TerminateJobObject(static_cast<HANDLE>(m_job), 1);
        CloseHandle(static_cast<HANDLE>(m_job));
        m_job = nullptr;
    }
#endif
    closeLog();
}

qint64 ProcessRunner::elapsedMs() const {
    return m_clock.isValid() ? (m_finished ? m_outcome.durationMs : m_clock.elapsed()) : 0;
}

qint64 ProcessRunner::processId() const { return m_pid; }

bool ProcessRunner::start(const QString &command, const QString &folderAbs, int timeoutSec) {
    if (m_proc) return false;  // one run per runner
    m_shell = npDetectShell();
    m_outcome = Outcome();
    m_outcome.shell = m_shell.display;
    m_decoder.reset(QTextCodec::codecForName("UTF-8")->makeDecoder());
    m_ansi.reset();

    m_proc = new GroupProcess(this);
    m_proc->setProcessChannelMode(QProcess::MergedChannels);
    // No keyboard: a prompt reads end-of-file at once instead of waiting.
    m_proc->setStandardInputFile(QProcess::nullDevice());
    m_proc->setWorkingDirectory(folderAbs);
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert(QStringLiteral("GIT_TERMINAL_PROMPT"), QStringLiteral("0"));
    env.insert(QStringLiteral("GCM_INTERACTIVE"), QStringLiteral("never"));
    m_proc->setProcessEnvironment(env);

    QString program, nativeArgs;
    QStringList args;
    commandLineFor(m_shell, command, &program, &args, &nativeArgs);
    m_proc->setProgram(program);
    m_proc->setArguments(args);
#ifdef Q_OS_WIN
    if (!nativeArgs.isEmpty()) m_proc->setNativeArguments(nativeArgs);
    // A job object holds the whole tree; the shell starts suspended so it is
    // inside the job before it can start anything. Closing the job (or
    // TerminateJobObject) ends every process in it.
    HANDLE job = CreateJobObjectW(nullptr, nullptr);
    if (job) {
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION info;
        ZeroMemory(&info, sizeof(info));
        info.BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE;
        if (!SetInformationJobObject(job, JobObjectExtendedLimitInformation, &info, sizeof(info))) {
            CloseHandle(job);
            job = nullptr;
        }
    }
    m_job = job;
    auto pinfo = std::make_shared<Q_PID>(nullptr);
    const bool suspend = job != nullptr;
    m_proc->setCreateProcessArgumentsModifier([pinfo, suspend](QProcess::CreateProcessArguments *a) {
        if (suspend) a->flags |= CREATE_SUSPENDED;
        *pinfo = a->processInformation;
    });
#else
    Q_UNUSED(nativeArgs);
#endif

    connect(m_proc, &QProcess::readyReadStandardOutput, this, &ProcessRunner::onReadyRead);
    connect(m_proc, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this,
            [this](int, QProcess::ExitStatus) { onProcessFinished(); });
    connect(m_proc, &QProcess::errorOccurred, this, [this](QProcess::ProcessError e) {
        if (e != QProcess::FailedToStart || m_finished) return;
        m_outcome.started = false;
        m_outcome.startError = m_proc->errorString();
        finishOnce();
    });

    openLog(command, folderAbs);
    m_clock.start();
    m_running = true;
    m_outcome.started = true;
    m_proc->start();
#ifdef Q_OS_WIN
    if (m_proc->state() != QProcess::NotRunning && *pinfo) {
        PROCESS_INFORMATION *pi = *pinfo;
        if (m_job && !AssignProcessToJobObject(static_cast<HANDLE>(m_job), pi->hProcess)) {
            CloseHandle(static_cast<HANDLE>(m_job));
            m_job = nullptr;  // taskkill /T is the fallback
        }
        if (suspend) ResumeThread(pi->hThread);
    }
#endif
    m_pid = m_proc->processId();
    if (m_proc->state() == QProcess::NotRunning && !m_finished) {
        m_outcome.started = false;
        if (m_outcome.startError.isEmpty()) m_outcome.startError = m_proc->errorString();
        // finished() comes from the event loop, as for every other ending.
        QTimer::singleShot(0, this, [this]() { finishOnce(); });
        return false;
    }
    if (timeoutSec > 0) m_timeout->start(timeoutSec * 1000);
    return true;
}

void ProcessRunner::stop(const QString &reason) {
    if (!m_running || m_finished) return;
    if (reason != QLatin1String("timeout")) {
        m_outcome.stopped = !m_outcome.timedOut;
    }
    if (m_outcome.stopReason.isEmpty()) m_outcome.stopReason = reason;
    if (m_stopRequested) return;
    m_stopRequested = true;
    m_timeout->stop();
#ifdef Q_OS_WIN
    signalTree(true);
#else
    signalTree(false);
    m_grace->start(kStopGraceMs);
#endif
}

void ProcessRunner::killNow(const QString &reason) {
    if (!m_running || m_finished) return;
    if (reason != QLatin1String("timeout")) m_outcome.stopped = !m_outcome.timedOut;
    if (m_outcome.stopReason.isEmpty()) m_outcome.stopReason = reason;
    m_stopRequested = true;
    m_timeout->stop();
    signalTree(true);
}

void ProcessRunner::signalTree(bool hard) {
#ifdef Q_OS_WIN
    Q_UNUSED(hard);
    if (m_job) {
        TerminateJobObject(static_cast<HANDLE>(m_job), 1);
    } else if (m_pid > 0) {
        QProcess::startDetached(QStringLiteral("taskkill"),
                                {QStringLiteral("/PID"), QString::number(m_pid), QStringLiteral("/T"),
                                 QStringLiteral("/F")});
    }
    if (m_proc && m_proc->state() != QProcess::NotRunning) m_proc->kill();
#else
    const int sig = hard ? SIGKILL : SIGTERM;
    // The descendants are listed before anything is signalled.
#ifdef Q_OS_LINUX
    const QVector<qint64> below = m_pid > 1 && m_proc && m_proc->state() != QProcess::NotRunning
                                      ? linuxDescendants(m_pid) : QVector<qint64>();
#endif
    if (m_pid > 1) ::kill(-pid_t(m_pid), sig);
#ifdef Q_OS_LINUX
    for (qint64 p : below)
        if (p > 1) ::kill(pid_t(p), sig);
#endif
    if (hard && m_proc && m_proc->state() != QProcess::NotRunning) m_proc->kill();
#endif
}

void ProcessRunner::onReadyRead() {
    if (!m_proc) return;
    const QByteArray bytes = m_proc->readAllStandardOutput();
    if (!bytes.isEmpty()) consume(bytes);
}

void ProcessRunner::consume(const QByteArray &bytes) {
    m_outcome.totalBytes += bytes.size();
    const QString text = m_ansi.feed(m_decoder->toUnicode(bytes));
    if (text.isEmpty()) return;
    m_digest.feed(text);
    // Display: carriage returns become line breaks (a progress bar shows its
    // steps), CRLF stays one break.
    QString shown;
    shown.reserve(text.size());
    for (const QChar &c : text) {
        if (m_displayPendingCR) {
            m_displayPendingCR = false;
            shown += QLatin1Char('\n');
            if (c == QLatin1Char('\n')) continue;
        }
        if (c == QLatin1Char('\r')) { m_displayPendingCR = true; continue; }
        shown += c;
    }
    if (shown.isEmpty()) return;
    appendDisplay(shown);
    writeLog(shown);
    if (!m_notify->isActive()) m_notify->start();
}

void ProcessRunner::appendDisplay(const QString &text) {
    m_pending.append(text);
    m_pendingChars += text.size();
    while (m_pendingChars > kMaxPendingDisplayChars && m_pending.size() > 1) {
        m_skippedChars += m_pending.first().size();
        m_pendingChars -= m_pending.first().size();
        m_pending.removeFirst();
    }
    if (m_pendingChars > kMaxPendingDisplayChars) {
        QString &only = m_pending.first();
        const int drop = m_pendingChars - kMaxPendingDisplayChars;
        m_skippedChars += drop;
        only.remove(0, drop);
        m_pendingChars -= drop;
    }
}

QString ProcessRunner::takePendingDisplay() {
    QString out;
    if (m_skippedChars > 0) {
        // The count is worked out before the call: lupdate reads a template
        // argument list inside a tr() argument as an endless expression and
        // never finishes the file.
        const int skipped = m_skippedChars > INT_MAX ? INT_MAX : int(m_skippedChars);
        out = Text::tr("[%n characters of output were not shown here; Open full "
                       "output has everything]",
                       nullptr, skipped)
              + QLatin1Char('\n');
        m_skippedChars = 0;
    }
    out += m_pending.join(QString());
    m_pending.clear();
    m_pendingChars = 0;
    return out;
}

void ProcessRunner::onProcessFinished() {
    if (m_finished) return;
    if (m_proc) {
        const QByteArray rest = m_proc->readAllStandardOutput();
        if (!rest.isEmpty()) consume(rest);
        m_outcome.exitCode = m_proc->exitCode();
        m_outcome.crashed = m_proc->exitStatus() == QProcess::CrashExit && !m_stopRequested;
    }
    // Whatever it left running in the background ends with it.
#ifdef Q_OS_WIN
    if (m_job) TerminateJobObject(static_cast<HANDLE>(m_job), 1);
#else
    if (m_pid > 1 && ::kill(-pid_t(m_pid), 0) == 0) {
        ::kill(-pid_t(m_pid), SIGTERM);
        killGroupLater(m_pid);
    }
#endif
    finishOnce();
}

void ProcessRunner::finishOnce() {
    if (m_finished) return;
    m_finished = true;
    m_running = false;
    m_timeout->stop();
    m_grace->stop();
    m_outcome.durationMs = m_clock.isValid() ? m_clock.elapsed() : 0;
    if (m_decoder) {
        // Bytes of a character that never completed become one U+FFFD.
        QString tailText;
        if (m_decoder->needsMoreData()) tailText += QChar(QChar::ReplacementCharacter);
        if (!tailText.isEmpty()) {
            m_digest.feed(tailText);
            appendDisplay(tailText);
            writeLog(tailText);
        }
    }
    if (m_displayPendingCR) {
        m_displayPendingCR = false;
        appendDisplay(QStringLiteral("\n"));
    }
    m_digest.finish();
    m_outcome.head = m_digest.head();
    m_outcome.tail = m_digest.tail();
    m_outcome.totalLines = m_digest.totalLines();
    closeLog();
    m_notify->stop();
    emit outputAvailable();
    emit finished();
}

void ProcessRunner::openLog(const QString &command, const QString &folderAbs) {
    const QString dir = logFolder();
    if (!QDir().mkpath(dir)) return;
    // Keep the newest logs only.
    QDir d(dir);
    const QFileInfoList old = d.entryInfoList(QStringList{QStringLiteral("run-*.log")}, QDir::Files, QDir::Time);
    for (int i = kKeptLogs - 1; i < old.size(); ++i) QFile::remove(old.at(i).absoluteFilePath());
    const QString name = QStringLiteral("run-%1.log")
                             .arg(QDateTime::currentDateTime().toString(QStringLiteral("yyyyMMdd-HHmmss-zzz")));
    m_log.reset(new QFile(d.filePath(name)));
    if (!m_log->open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        m_log.reset();
        return;
    }
    m_outcome.logPath = m_log->fileName();
    const QByteArray header = (QStringLiteral("$ ") + command + QStringLiteral("\n# folder: ") + folderAbs
                               + QStringLiteral("\n\n")).toUtf8();
    m_log->write(header);
    m_logBytes = header.size();
}

void ProcessRunner::writeLog(const QString &text) {
    if (!m_log || m_outcome.logCut) return;
    QByteArray bytes = text.toUtf8();
    if (m_logBytes + bytes.size() > kMaxLogBytes) {
        const qint64 room = kMaxLogBytes - m_logBytes;
        bytes.truncate(room > 0 ? int(room) : 0);
        m_log->write(bytes);
        m_log->write("\n[the rest of the output was not saved: the log stops at 32 MB]\n");
        m_outcome.logCut = true;
        return;
    }
    m_log->write(bytes);
    m_logBytes += bytes.size();
}

void ProcessRunner::closeLog() {
    if (!m_log) return;
    QString footer;
    if (m_finished) {
        if (!m_outcome.started) footer = QStringLiteral("\n# did not start: %1\n").arg(m_outcome.startError);
        else if (m_outcome.timedOut) footer = QStringLiteral("\n# timed out and stopped\n");
        else if (m_outcome.stopped) footer = QStringLiteral("\n# stopped\n");
        else footer = QStringLiteral("\n# exit code %1\n").arg(m_outcome.exitCode);
        footer += QStringLiteral("# %1 s\n").arg(m_outcome.durationMs / 1000.0, 0, 'f', 1);
    }
    m_log->write(footer.toUtf8());
    m_log->close();
    m_log.reset();
}

}  // namespace AgentCommand
