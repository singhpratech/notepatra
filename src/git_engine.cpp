// SPDX-License-Identifier: GPL-3.0-or-later
#include "git_engine.h"
#include "git_engine_p.h"
#include "atomic_write.h"
#include "git_ssh.h"

#include <QCoreApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QLockFile>
#include <QProcess>
#include <QRegularExpression>
#include <QRunnable>
#include <QSet>
#include <QStandardPaths>
#include <QThreadPool>
#include <QUrl>

using namespace GitEngineDetail;

namespace {

constexpr int kOutputTail = 4000;
constexpr int kNetIdleMs = 120000;
constexpr qint64 kSnapshotMaxFile = 64LL * 1024 * 1024;

class FnRunnable : public QRunnable {
  public:
    explicit FnRunnable(std::function<void()> fn) : m_fn(std::move(fn)) {
        setAutoDelete(true);
    }
    void run() override {
        m_fn();
    }

  private:
    std::function<void()> m_fn;
};

QStringList nulSplit(const QByteArray &b) {
    QStringList out;
    for (const QByteArray &part : b.split('\0'))
        if (!part.isEmpty())
            out << QString::fromUtf8(part);
    return out;
}

QStringList lines(const QByteArray &b) {
    return QString::fromUtf8(b).split(QLatin1Char('\n'), Qt::SkipEmptyParts);
}

// Progress output rewrites one line with \r; keep each line's final state.
QString cleanOutput(const QByteArray &bytes) {
    QStringList out;
    for (const QString &line : QString::fromUtf8(bytes).split(QLatin1Char('\n'))) {
        const int cr = line.lastIndexOf(QLatin1Char('\r'),
                                        line.endsWith(QLatin1Char('\r')) ? line.size() - 2 : -1);
        QString l = cr >= 0 ? line.mid(cr + 1) : line;
        l.remove(QLatin1Char('\r'));
        out << l;
    }
    return out.join(QLatin1Char('\n')).trimmed();
}

// Bytes after the n-th space (porcelain v2 records end with the path).
QByteArray afterSpaces(const QByteArray &r, int n) {
    int pos = -1;
    for (int i = 0; i < n; ++i) {
        pos = r.indexOf(' ', pos + 1);
        if (pos < 0)
            return QByteArray();
    }
    return r.mid(pos + 1);
}

bool safeArg(const QString &s) {
    return !s.trimmed().isEmpty() && !s.startsWith(QLatin1Char('-'));
}

QDateTime fromUnix(const QString &s) {
    return QDateTime::fromSecsSinceEpoch(s.toLongLong(), Qt::UTC);
}

} // namespace

QString GitEngineDetail::redactCredentials(const QString &text) {
    if (!text.contains(QLatin1Char('@')))
        return text;
    static const QRegularExpression pass(
        QStringLiteral("([A-Za-z][A-Za-z0-9+.-]*://)([^/@\\s:]*):([^/@\\s]*)@"));
    // A user name that is a token: long, letters and digits (GitHub, GitLab
    // and Azure tokens are), not a name like first.last (dots).
    static const QRegularExpression token(
        QStringLiteral("(https?://)((?=[A-Za-z_-]*[0-9])[A-Za-z0-9_-]{24,})@"),
        QRegularExpression::CaseInsensitiveOption);
    QString out = text;
    out.replace(pass, QStringLiteral("\\1\\2:***@"));
    out.replace(token, QStringLiteral("\\1***@"));
    return out;
}

namespace {
QJsonValue redactJson(const QJsonValue &v) {
    if (v.isString())
        return redactCredentials(v.toString());
    if (v.isArray()) {
        QJsonArray a;
        for (const QJsonValue &x : v.toArray())
            a.append(redactJson(x));
        return a;
    }
    if (v.isObject()) {
        QJsonObject o = v.toObject();
        for (auto it = o.begin(); it != o.end(); ++it)
            it.value() = redactJson(it.value());
        return o;
    }
    return v;
}
} // namespace

bool GitEngineDetail::hasCredentials(const QJsonValue &v) {
    return redactJson(v) != v;
}

void GitEngineDetail::scrubSecrets(GitOutcome &o) {
    o.message = redactCredentials(o.message);
    o.data = redactJson(o.data).toObject();
    GitActivityEntry &e = o.entry;
    e.title = redactCredentials(e.title);
    e.explanation = redactCredentials(e.explanation);
    e.error = redactCredentials(e.error);
    e.undoUnavailable = redactCredentials(e.undoUnavailable);
    e.data = redactJson(e.data).toObject();
    for (GitCommandRecord &c : e.commands) {
        for (QString &a : c.args)
            a = redactCredentials(a);
        c.output = redactCredentials(c.output);
    }
    if (!e.undoKind.isEmpty()) {
        QJsonObject d = e.undoData;
        d[QStringLiteral("describe")] =
            redactCredentials(d.value(QLatin1String("describe")).toString());
        if (hasCredentials(d)) {
            // Undo would need the address with its password, kept in the
            // activity log: no copy is kept, so no Undo.
            e.undoKind.clear();
            e.undoData = QJsonObject();
            e.undoOptions.clear();
            e.undoUnavailable =
                GitEngine::tr("The address has a password in it, and Notepatra keeps no copy of "
                              "passwords, so this can't be undone here. Change the address in "
                              "the server settings if you need to.");
        } else {
            e.undoData = d;
        }
    }
}

// ── Detail helpers ─────────────────────────────────────────────────────

QString GitEngineDetail::shortOid(const QString &oid) {
    return oid.left(7);
}

bool GitEngineDetail::plainBranchArg(GitJobContext &ctx, const QString &branch) {
    return safeArg(branch) && !branch.startsWith(QLatin1Char('+')) &&
           ctx.git({QStringLiteral("check-ref-format"), QStringLiteral("refs/heads/") + branch}).ok;
}

QString GitEngineDetail::lockMessage(const QString &lockPath) {
    return GitEngine::tr("Another git program is working in this repository right now (it holds "
                         "a lock file). Wait for it to finish, then try again. If no git program "
                         "is running, the lock was left behind by a crash: delete %1, then try "
                         "again.")
        .arg(lockPath);
}

void GitEngineDetail::fail(GitOutcome &o, const QString &kind, const QString &message) {
    o.ok = false;
    o.errorKind = kind;
    o.message = message;
}

bool GitEngineDetail::refuseWhenBusy(GitJobContext &ctx, GitOutcome &o, bool movesHead) {
    const QString lock = ctx.heldLock();
    if (!lock.isEmpty()) {
        fail(o, QLatin1String(GitErrorKind::InProgress), lockMessage(lock));
        return true;
    }
    if (movesHead) {
        const QString why = ctx.busyReason();
        if (!why.isEmpty()) {
            fail(o, QLatin1String(GitErrorKind::InProgress), why);
            return true;
        }
    }
    return false;
}

QString GitEngine::errorKindForOutput(const QString &text, QString *plain) {
    const QString t = text.toLower();
    auto has = [&](const char *s) { return t.contains(QLatin1String(s)); };
    QString kind = QLatin1String(GitErrorKind::Failed);
    QString msg;
    // git's own lock files (index.lock, a ref's .lock): another git program
    // is working here, or one crashed. Never removed for the user: it may
    // still be running.
    static const QRegularExpression lockRe(
        QStringLiteral("unable to create '([^']+\\.lock)': file exists"),
        QRegularExpression::CaseInsensitiveOption);
    const QRegularExpressionMatch lock = lockRe.match(text);
    if (lock.hasMatch() || has("another git process seems to be running")) {
        if (plain)
            *plain = lockMessage(lock.hasMatch() ? QDir::toNativeSeparators(lock.captured(1))
                                                 : tr("the .lock file git names"));
        return QLatin1String(GitErrorKind::InProgress);
    }
    static const QRegularExpression openKeyRe(
        QStringLiteral("permissions \\S+ for '([^']+)' are too open"),
        QRegularExpression::CaseInsensitiveOption);
    const QRegularExpressionMatch openKey = openKeyRe.match(text);
    if (openKey.hasMatch() || has("unprotected private key file")) {
        kind = QLatin1String(GitErrorKind::NeedsSignIn);
        msg = openKey.hasMatch()
                  ? tr("ssh won't use the key %1: other people on this computer can read the "
                       "file. Choose the key under SSH key and press Make it private (or run "
                       "chmod 600 on it), then try again.")
                        .arg(QDir::toNativeSeparators(openKey.captured(1)))
                  : tr("ssh won't use your SSH key: other people on this computer can read the "
                       "key file. Choose the key under SSH key and press Make it private (or "
                       "run chmod 600 on it), then try again.");
    } else if (has("notepatra: the ssh key was not unlocked")) {
        kind = QLatin1String(GitErrorKind::NeedsSignIn);
        msg = tr("The passphrase for your SSH key wasn't given, so the server couldn't sign "
                 "you in. Try again and type the key's passphrase.");
    } else if (has("notepatra: sign-in was cancelled")) {
        kind = QLatin1String(GitErrorKind::NeedsSignIn);
        msg = tr("Sign-in was cancelled. Try again and enter your user name and access token.");
    } else if (has("terminal prompts disabled") || has("could not read username") ||
        has("could not read password") || has("authentication failed") ||
        has("permission denied (publickey") || has("invalid username or password") ||
        has("access denied") || has("returned error: 401") || has("returned error: 403") ||
        has("password authentication was removed") || has("host key verification failed") ||
        has("no supported authentication methods")) {
        kind = QLatin1String(GitErrorKind::NeedsSignIn);
        if (has("host key verification failed"))
            msg = tr("The server's SSH key isn't trusted on this computer yet. Connect once "
                     "from the terminal (ssh -T) to accept it, then try again.");
        else if (has("permission denied (publickey"))
            msg = tr("The server didn't accept your SSH key. Add the key's public half to "
                     "your account on the server (Copy public key), or choose the key that "
                     "is there, then try again.");
        else
            msg = tr("The server needs you to sign in. Set up an SSH key, or turn on "
                     "\"Remember me\" so git's credential manager can ask you once, then try "
                     "again.");
    } else if (has("could not resolve host") || has("connection refused") ||
               has("connection timed out") || has("network is unreachable") ||
               has("failed to connect") || has("operation timed out") || has("could not connect") ||
               has("connection reset")) {
        kind = QLatin1String(GitErrorKind::Network);
        msg = tr("Couldn't reach the server. Check the address and your connection, then try "
                 "again.");
    } else if (has("repository not found") || has("does not appear to be a git repository") ||
               has("not found") || has("does not exist")) {
        kind = QLatin1String(GitErrorKind::NotFound);
        msg = tr("Git couldn't find that repository, branch or file. Check the name or "
                 "address.");
    } else if (has("conflict")) {
        kind = QLatin1String(GitErrorKind::Conflict);
        msg = tr("Some files have conflicts. Pick a side for each file (or edit it), mark it "
                 "resolved, then Continue. Or Abort to go back.");
    } else if (has("in the middle of a merge") || has("you need to resolve your current index")) {
        kind = QLatin1String(GitErrorKind::Refused);
        msg = tr("Some files still have conflicts. Resolve or discard them first, then try "
                 "again.");
    } else if (has("would be overwritten") || has("please commit your changes or stash") ||
               has("your local changes") || has("not uptodate. cannot merge")) {
        kind = QLatin1String(GitErrorKind::Refused);
        msg = tr("Your unsaved changes to some files would be overwritten. Commit (Save "
                 "version), stash or discard them first.");
    } else if (has("[rejected]") || has("non-fast-forward") || has("fetch first") ||
               has("updates were rejected")) {
        kind = QLatin1String(GitErrorKind::Refused);
        msg = tr("The server has newer commits than you. Pull (Get latest) first, then push "
                 "again.");
    } else if (has("stale info")) {
        kind = QLatin1String(GitErrorKind::Refused);
        msg = tr("The server branch changed since Notepatra last looked, so nothing was "
                 "changed there. Fetch, check what changed, then decide again.");
    }
    if (plain)
        *plain = msg;
    return kind;
}

void GitEngineDetail::classify(const GitRunResult &r, const QString &what, GitOutcome &o) {
    o.ok = false;
    if (!r.started) {
        fail(o, QLatin1String(GitErrorKind::GitMissing),
             GitEngine::tr("Git isn't installed or isn't on the PATH. Install git, then restart "
                           "Notepatra."));
        return;
    }
    if (r.cancelled) {
        fail(o, QLatin1String(GitErrorKind::Cancelled),
             GitEngine::tr("%1 was cancelled.").arg(what));
        return;
    }
    if (r.timedOut) {
        fail(o, QLatin1String(GitErrorKind::Timeout),
             GitEngine::tr("%1 took too long and was stopped.").arg(what));
        return;
    }
    const QString text = r.text();
    QString plain;
    o.errorKind = GitEngine::errorKindForOutput(text, &plain);
    // Another git held a lock this command needed: git's own words can be
    // nothing at all (stash) or a wrong lead ("fix conflicts", from a merge
    // that couldn't write the index).
    if (!r.heldLock.isEmpty() && (o.errorKind == QLatin1String(GitErrorKind::Failed) ||
                                  o.errorKind == QLatin1String(GitErrorKind::Conflict))) {
        o.errorKind = QLatin1String(GitErrorKind::InProgress);
        plain = lockMessage(r.heldLock);
    }
    // ssh stopped at the server's own key, before any sign-in: the tool can
    // offer "Trust this server?" for a new server, and never for one whose
    // key changed.
    const QString lower = text.toLower();
    if (lower.contains(QLatin1String("remote host identification has changed"))) {
        o.data[QStringLiteral("host_key")] = QStringLiteral("changed");
        plain = GitEngine::tr("The server's SSH key is not the one this computer trusted "
                              "before. That can mean someone is between you and the server. "
                              "Don't go on: ask whoever runs the server whether its key "
                              "changed.");
    } else if (lower.contains(QLatin1String("host key verification failed"))) {
        o.data[QStringLiteral("host_key")] = QStringLiteral("unknown");
    }
    const QString gitSays = text.left(1500);
    o.message = plain.isEmpty() ? GitEngine::tr("%1 failed: %2").arg(what, gitSays)
                : gitSays.isEmpty()
                    ? plain
                    : plain + QLatin1String("\n\n") + GitEngine::tr("Git said: %1").arg(gitSays);
}

QString GitRunResult::text() const {
    const QString e = cleanOutput(err);
    return e.isEmpty() ? cleanOutput(out) : e;
}

QJsonObject GitWorkSnapshot::toJson() const {
    QJsonObject o{{QStringLiteral("commit"), commit},
                  {QStringLiteral("index_tree"), indexTree},
                  {QStringLiteral("head"), head}};
    if (!skipped.isEmpty())
        o[QStringLiteral("skipped")] = QJsonArray::fromStringList(skipped);
    if (!unmerged.isEmpty())
        o[QStringLiteral("unmerged")] = QJsonArray::fromStringList(unmerged);
    if (!raw.isEmpty())
        o[QStringLiteral("raw")] = raw;
    return o;
}

GitWorkSnapshot GitWorkSnapshot::fromJson(const QJsonObject &o) {
    GitWorkSnapshot s;
    s.commit = o.value(QLatin1String("commit")).toString();
    s.indexTree = o.value(QLatin1String("index_tree")).toString();
    s.head = o.value(QLatin1String("head")).toString();
    for (const QJsonValue &v : o.value(QLatin1String("skipped")).toArray())
        s.skipped << v.toString();
    for (const QJsonValue &v : o.value(QLatin1String("unmerged")).toArray())
        s.unmerged << v.toString();
    s.raw = o.value(QLatin1String("raw")).toString();
    return s;
}

// ── Job context (worker thread) ────────────────────────────────────────

GitJobContext::GitJobContext(GitEngine *engine, std::shared_ptr<GitEngineCore> core)
    : m_engine(engine), m_core(std::move(core)) {}

GitJobContext::~GitJobContext() {
    if (!m_askToken.isEmpty())
        GitAskpass::closeTicket(m_askToken);
}

QProcessEnvironment GitJobContext::baseEnv(const GitRunOptions &o) {
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    // Never prompt: a missing credential is an error, not a hang. That
    // includes askpass programs (a GUI dialog that waits for a click, from
    // GIT_ASKPASS, core.askPass or SSH_ASKPASS): an empty GIT_ASKPASS wins
    // over the other two, and ssh is told never to ask.
    env.insert(QStringLiteral("GIT_TERMINAL_PROMPT"), QStringLiteral("0"));
    env.insert(QStringLiteral("GCM_INTERACTIVE"), QStringLiteral("never"));
    env.insert(QStringLiteral("GIT_ASKPASS"), QString());
    env.remove(QStringLiteral("SSH_ASKPASS"));
    env.insert(QStringLiteral("SSH_ASKPASS_REQUIRE"), QStringLiteral("never"));
    // Parseable English output whatever the user's locale.
    env.insert(QStringLiteral("LC_ALL"), QStringLiteral("C"));
    // No editor ever opens from here: messages come from files.
    env.insert(QStringLiteral("GIT_EDITOR"), QStringLiteral(":"));
    env.insert(QStringLiteral("GIT_MERGE_AUTOEDIT"), QStringLiteral("no"));
    env.remove(QStringLiteral("GIT_SEQUENCE_EDITOR"));
    if (o.literal)
        env.insert(QStringLiteral("GIT_LITERAL_PATHSPECS"), QStringLiteral("1"));
    if (o.network) {
        if (GitAskpass::enabled() && m_askToken.isEmpty())
            m_askToken = GitAskpass::openTicket(m_title);
        // HTTPS sign-in (Personal Access Token / password) comes from
        // Notepatra's own dialog or the Clone/Connect token field via
        // GIT_ASKPASS, never hanging on a hidden console.
        if (!m_askToken.isEmpty()) {
            if (!o.httpAuth.isEmpty() && !o.httpUrl.isEmpty())
                GitAskpass::setTicketHttpAuth(m_askToken, o.httpUrl, o.httpAuth.user,
                                              o.httpAuth.secret, o.httpAuth.rememberSession,
                                              o.httpAuth.saveKeychain);
            const QList<QPair<QString, QString>> httpAsk = GitAskpass::httpEnv(m_askToken);
            for (const auto &kv : httpAsk)
                env.insert(kv.first, kv.second);
        }
        const bool hasEnvSsh = env.contains(QStringLiteral("GIT_SSH_COMMAND")) ||
                               env.contains(QStringLiteral("GIT_SSH"));
        if (!o.sshCommand.isEmpty() || !hasEnvSsh) {
            // A key's passphrase comes from Notepatra's own dialog (GitAskpass),
            // which answers nothing else: a host key prompt fails as in batch
            // mode, and password / keyboard-interactive sign-in stays off (an
            // empty answer would be sent as a password, and old servers' prompts
            // are raw text). ssh before 8.4 ignores SSH_ASKPASS_REQUIRE and
            // would ask on a terminal: batch mode there, as when the dialog
            // isn't available (a locked key that isn't in ssh-agent fails).
            QString ssh = o.sshCommand.isEmpty() ? configGet(QStringLiteral("core.sshCommand"))
                                                 : o.sshCommand;
            if (ssh.isEmpty())
                ssh = QStringLiteral("ssh");
            if (!m_askToken.isEmpty())
                GitAskpass::setTicketKey(m_askToken, GitSsh::keyFromCommand(ssh));
            QList<QPair<QString, QString>> ask = GitAskpass::env(m_askToken);
            if (!ask.isEmpty() && !GitSsh::askpassCapable(ssh))
                ask.clear();
            if (ask.isEmpty())
                ssh += QStringLiteral(" -o BatchMode=yes");
            else
                ssh += QStringLiteral(" -o PasswordAuthentication=no"
                                      " -o KbdInteractiveAuthentication=no");
            for (const auto &kv : ask)
                env.insert(kv.first, kv.second);
#ifdef Q_OS_WIN
            if (!ask.isEmpty() && !env.contains(QStringLiteral("DISPLAY")))
                env.insert(QStringLiteral("DISPLAY"), QStringLiteral("none"));
#endif
            if (!o.sshCommand.isEmpty())
                env.remove(QStringLiteral("GIT_SSH"));
            env.insert(QStringLiteral("GIT_SSH_COMMAND"), ssh);
        } else if (!m_askToken.isEmpty()) {
            // The user's environment sets GIT_SSH_COMMAND or GIT_SSH: still
            // wire SSH_ASKPASS when that ssh supports SSH_ASKPASS_REQUIRE, so
            // locked keys keep working instead of failing silently.
            const QString inherited = env.contains(QStringLiteral("GIT_SSH_COMMAND"))
                                          ? env.value(QStringLiteral("GIT_SSH_COMMAND"))
                                          : env.value(QStringLiteral("GIT_SSH"));
            GitAskpass::setTicketKey(m_askToken, GitSsh::keyFromCommand(inherited));
            if (GitSsh::askpassCapable(inherited)) {
                for (const auto &kv : GitAskpass::env(m_askToken))
                    env.insert(kv.first, kv.second);
#ifdef Q_OS_WIN
                if (!env.contains(QStringLiteral("DISPLAY")))
                    env.insert(QStringLiteral("DISPLAY"), QStringLiteral("none"));
#endif
            }
        }
    }
    for (const auto &kv : o.env)
        env.insert(kv.first, kv.second);
    return env;
}

GitRunResult GitJobContext::git(const QStringList &args, const GitRunOptions &o) {
    GitRunResult r;
    QElapsedTimer clock;
    clock.start();
    auto record = [&]() {
        if (!o.record)
            return;
        GitCommandRecord c;
        c.args = args;
        c.exitCode = r.started ? r.exitCode : -1;
        QString text = cleanOutput(r.out);
        const QString e = cleanOutput(r.err);
        if (!e.isEmpty())
            text += (text.isEmpty() ? QString() : QStringLiteral("\n")) + e;
        if (!r.started)
            text = GitEngine::tr("git could not be started");
        if (r.timedOut)
            text += QStringLiteral("\n") + GitEngine::tr("(stopped: took too long)");
        if (r.cancelled)
            text += QStringLiteral("\n") + GitEngine::tr("(cancelled)");
        c.output = text.size() > kOutputTail ? text.right(kOutputTail) : text;
        c.ms = clock.elapsed();
        commands.append(c);
    };
    if (cancelled()) {
        r.started = true;
        r.cancelled = true;
        record();
        return r;
    }
    QProcess p;
    QString cwd = o.cwd;
    if (cwd.isEmpty())
        cwd = m_core->root.isEmpty() ? m_core->dir : m_core->root;
    p.setWorkingDirectory(cwd);
    p.setProcessEnvironment(baseEnv(o));
    p.start(QStringLiteral("git"),
            QStringList{QStringLiteral("-c"), QStringLiteral("core.quotePath=false")} + o.preArgs +
                args);
    if (!p.waitForStarted(10000)) {
        record();
        return r;
    }
    r.started = true;
    if (!o.input.isEmpty()) {
        p.write(o.input);
        p.waitForBytesWritten(10000);
    }
    p.closeWriteChannel();
    QElapsedTimer idle;
    idle.start();
    QElapsedTimer lastEmit;
    lastEmit.start();
    QString lastLine;
    for (;;) {
        if (p.waitForFinished(50) || p.state() == QProcess::NotRunning)
            break;
        if (cancelled()) {
            p.kill();
            p.waitForFinished(3000);
            r.cancelled = true;
            break;
        }
        if (o.progress) {
            const QByteArray chunk = p.readAllStandardError();
            if (!chunk.isEmpty()) {
                idle.restart();
                r.err += chunk;
                const QString tail = QString::fromUtf8(r.err.right(400));
                const QStringList parts =
                    tail.split(QRegularExpression(QStringLiteral("[\r\n]")), Qt::SkipEmptyParts);
                const QString line = parts.isEmpty() ? QString() : parts.last().trimmed();
                if (!line.isEmpty() && line != lastLine &&
                    (lastLine.isEmpty() || lastEmit.elapsed() > 100)) {
                    lastLine = line;
                    lastEmit.restart();
                    const QRegularExpressionMatch m =
                        QRegularExpression(QStringLiteral("(\\d{1,3})%")).match(line);
                    progress(line, m.hasMatch() ? m.captured(1).toInt() : -1);
                }
            }
        }
        // The time limit stops while the user types a key's passphrase.
        if (!m_askToken.isEmpty() && GitAskpass::waiting(m_askToken))
            idle.restart();
        if (idle.elapsed() > o.timeoutMs) {
            p.kill();
            p.waitForFinished(3000);
            r.timedOut = true;
            break;
        }
    }
    r.out += p.readAllStandardOutput();
    r.err += p.readAllStandardError();
    if (o.progress && lastLine.isEmpty()) {
        // Finished before the first poll: report the final state once.
        const QStringList parts =
            QString::fromUtf8(r.err.right(400))
                .split(QRegularExpression(QStringLiteral("[\r\n]")), Qt::SkipEmptyParts);
        if (!parts.isEmpty()) {
            const QString line = parts.last().trimmed();
            const QRegularExpressionMatch m =
                QRegularExpression(QStringLiteral("(\\d{1,3})%")).match(line);
            progress(line, m.hasMatch() ? m.captured(1).toInt() : -1);
        }
    }
    r.exitCode = p.exitCode();
    r.ok = !r.timedOut && !r.cancelled && p.exitStatus() == QProcess::NormalExit && r.exitCode == 0;
    // Only when the server then refused the key or HTTPS sign-in: a cancelled
    // prompt says nothing about a later failure after another credential worked.
    if (r.ok && o.network && !m_askToken.isEmpty()) {
        QString saveUrl, saveUser;
        QByteArray saveSecret;
        if (GitAskpass::takeTicketSaveKeychain(m_askToken, &saveUrl, &saveUser, &saveSecret)) {
            approveCredential(saveUrl, saveUser, saveSecret);
            saveSecret.fill('\0');
            saveSecret.clear();
        }
    }
    if (!r.ok && o.network && !m_askToken.isEmpty()) {
        const QString errStr = QString::fromUtf8(r.err);
        if (GitAskpass::declined(m_askToken)) {
            if (errStr.contains(QLatin1String("permission denied (publickey"),
                                Qt::CaseInsensitive)) {
                r.err += "\nnotepatra: the ssh key was not unlocked\n";
            } else if (errStr.contains(QLatin1String("could not read username"),
                                       Qt::CaseInsensitive) ||
                       errStr.contains(QLatin1String("could not read password"),
                                       Qt::CaseInsensitive) ||
                       errStr.contains(QLatin1String("authentication failed"),
                                       Qt::CaseInsensitive) ||
                       errStr.contains(QLatin1String("terminal prompts disabled"),
                                       Qt::CaseInsensitive) ||
                       errStr.contains(QLatin1String("returned error: 401"),
                                       Qt::CaseInsensitive) ||
                       errStr.contains(QLatin1String("returned error: 403"),
                                       Qt::CaseInsensitive)) {
                r.err += "\nnotepatra: sign-in was cancelled\n";
            }
        } else if (errStr.contains(QLatin1String("authentication failed"), Qt::CaseInsensitive) ||
                   errStr.contains(QLatin1String("invalid username or password"),
                                   Qt::CaseInsensitive) ||
                   errStr.contains(QLatin1String("returned error: 401"), Qt::CaseInsensitive) ||
                   errStr.contains(QLatin1String("returned error: 403"), Qt::CaseInsensitive)) {
            GitAskpass::forgetTicketHttp(m_askToken);
            if (!o.httpUrl.isEmpty())
                GitAskpass::forgetHttp(o.httpUrl);
        }
    }
    if (!r.ok && !m_core->gitDir.isEmpty())
        r.heldLock = heldLock();
    record();
    return r;
}

bool GitJobContext::approveCredential(const QString &urlIn, const QString &username,
                                      const QByteArray &secret) {
    const QUrl u(urlIn.trimmed());
    const QString scheme = u.scheme().toLower();
    if (!u.isValid() || (scheme != QLatin1String("https") && scheme != QLatin1String("http")) ||
        u.host().isEmpty() || secret.isEmpty())
        return false;
    if (configGet(QStringLiteral("credential.helper"), true).isEmpty()) {
        GitRunOptions cfg;
        cfg.record = false;
        git({QStringLiteral("config"), QStringLiteral("--global"), QStringLiteral("--replace-all"),
             QStringLiteral("credential.helper"), GitEngine::platformCredentialHelper()},
            cfg);
    }
    QString host = u.host();
    if (u.port() > 0 && !((scheme == QLatin1String("https") && u.port() == 443) ||
                          (scheme == QLatin1String("http") && u.port() == 80)))
        host += QLatin1Char(':') + QString::number(u.port());
    QByteArray payload = "protocol=" + scheme.toUtf8() + "\nhost=" + host.toUtf8() +
                         "\nusername=" + username.toUtf8() + "\npassword=" + secret + "\n\n";
    GitRunOptions opt;
    opt.record = false;
    opt.network = false;
    opt.timeoutMs = 15000;
    opt.input = payload;
    payload.fill('\0');
    const GitRunResult res = git({QStringLiteral("credential"), QStringLiteral("approve")}, opt);
    opt.input.fill('\0');
    return res.ok;
}

GitRunResult GitJobContext::act(const QStringList &args, GitRunOptions o) {
    o.record = true;
    // The user's own action, shown with Cancel: a branch switch in a Git
    // LFS repository or a slow hook can take minutes, and killing it
    // half-way leaves a half-switched tree. The query limit is no cap here.
    constexpr int kActionMs = 30 * 60 * 1000;
    if (!o.network)
        o.timeoutMs = qMax(o.timeoutMs, kActionMs);
    const QString sub = args.value(0);
    if (sub != QLatin1String("checkout") && sub != QLatin1String("switch") &&
        sub != QLatin1String("restore"))
        return git(args, o);
    // A post-checkout hook's exit status becomes the command's, though git
    // has switched the files (and the branch) by then: a failing hook made
    // a finished switch or discard look failed, with no Undo. With such a
    // hook, the command runs with hooks off, then the hook runs on its own:
    // its failure is a warning, and what was done stands, with its Undo.
    // (Before git 2.36 there is no `git hook run`: git runs it as always.)
    const QString base =
        o.cwd.isEmpty() ? (m_core->root.isEmpty() ? m_core->dir : m_core->root) : o.cwd;
    const QString rel = git({QStringLiteral("rev-parse"), QStringLiteral("--git-path"),
                             QStringLiteral("hooks/post-checkout")})
                            .outText()
                            .trimmed();
    const QFileInfo hook(rel.isEmpty() ? QString() : QDir(base).absoluteFilePath(rel));
    bool present = hook.isFile();
#ifndef Q_OS_WIN
    present = present && hook.isExecutable(); // git skips one that isn't
#endif
    if (!present || m_core->gitDir.isEmpty())
        return git(args, o);
    if (gitVersion() < 2036)
        return git(args, o);
    const QString before = revParse(QStringLiteral("HEAD"));
    GitRunOptions quiet = o;
    quiet.preArgs << QStringLiteral("-c")
                  << QStringLiteral("core.hooksPath=") +
                         QDir(m_core->gitDir).filePath(QStringLiteral("notepatra/no-hooks"));
    const GitRunResult r = git(args, quiet);
    if (!r.ok)
        return r;
    // Flag 0 (files only) for restore and `checkout ... -- paths`, as git.
    const int dashes = args.indexOf(QStringLiteral("--"));
    const bool files = sub == QLatin1String("restore") ||
                       (dashes >= 0 && dashes + 1 < args.size()) ||
                       args.contains(QStringLiteral("--pathspec-from-file"));
    const QString after = revParse(QStringLiteral("HEAD"));
    const QString none(after.isEmpty() ? 40 : after.size(), QLatin1Char('0'));
    GitRunOptions h = o;
    h.literal = false;
    h.input.clear();
    h.progress = false;
    const GitRunResult hr =
        git({QStringLiteral("hook"), QStringLiteral("run"), QStringLiteral("--ignore-missing"),
             QStringLiteral("post-checkout"), QStringLiteral("--"),
             files ? (after.isEmpty() ? none : after) : (before.isEmpty() ? none : before),
             after.isEmpty() ? none : after, files ? QStringLiteral("0") : QStringLiteral("1")},
            h);
    if (!hr.ok) {
        const QString said = hr.text();
        hookWarnings << (said.isEmpty()
                             ? GitEngine::tr("it stopped with status %1").arg(hr.exitCode)
                             : said.left(1500));
    }
    return r;
}

int GitJobContext::gitVersion() {
    if (m_core->version.loadAcquire() < 0) {
        const QRegularExpressionMatch m = QRegularExpression(QStringLiteral("(\\d+)\\.(\\d+)"))
                                              .match(git({QStringLiteral("version")}).outText());
        m_core->version.storeRelease(
            m.hasMatch() ? m.captured(1).toInt() * 1000 + m.captured(2).toInt() : 0);
    }
    return m_core->version.loadAcquire();
}

QString GitJobContext::revParse(const QString &rev) {
    if (rev.isEmpty())
        return QString();
    const GitRunResult r =
        git({QStringLiteral("rev-parse"), QStringLiteral("-q"), QStringLiteral("--verify"),
             QStringLiteral("--end-of-options"), rev});
    return r.ok ? r.outText().trimmed() : QString();
}

QString GitJobContext::headBranch() {
    const GitRunResult r =
        git({QStringLiteral("symbolic-ref"), QStringLiteral("-q"), QStringLiteral("HEAD")});
    const QString ref = r.ok ? r.outText().trimmed() : QString();
    return ref.startsWith(QLatin1String("refs/heads/")) ? ref.mid(11) : QString();
}

GitRefSnapshot GitJobContext::refs() {
    GitRefSnapshot s;
    const GitRunResult r =
        git({QStringLiteral("for-each-ref"), QStringLiteral("--format=%(objectname) %(refname)")});
    if (!r.ok)
        return s;
    s.valid = true;
    for (const QString &line : lines(r.out)) {
        const int sp = line.indexOf(QLatin1Char(' '));
        if (sp <= 0)
            continue;
        const QString name = line.mid(sp + 1);
        if (name.startsWith(QLatin1String("refs/notepatra/")))
            continue;
        s.refs.insert(name, line.left(sp));
    }
    const GitRunResult h =
        git({QStringLiteral("symbolic-ref"), QStringLiteral("-q"), QStringLiteral("HEAD")});
    s.head.ref = h.ok ? h.outText().trimmed() : QString();
    s.head.oid = revParse(QStringLiteral("HEAD"));
    return s;
}

QString GitJobContext::operationHead() {
    const QDir g(gitDir());
    for (const char *f : {"rebase-merge/orig-head", "rebase-apply/orig-head", "MERGE_HEAD",
                          "CHERRY_PICK_HEAD", "REVERT_HEAD"}) {
        QFile file(g.filePath(QLatin1String(f)));
        if (file.open(QIODevice::ReadOnly))
            return QString::fromUtf8(file.readLine()).trimmed();
    }
    return QString();
}

QString GitJobContext::heldLock() const {
    const QDir g(gitDir());
    if (gitDir().isEmpty())
        return QString();
    for (const char *f : {"index.lock", "HEAD.lock"})
        if (QFileInfo::exists(g.filePath(QLatin1String(f))))
            return QDir::toNativeSeparators(g.filePath(QLatin1String(f)));
    // The branch HEAD names; its ref lives in the common git dir (a linked
    // worktree's own dir names it in "commondir").
    QFile head(g.filePath(QStringLiteral("HEAD")));
    if (!head.open(QIODevice::ReadOnly))
        return QString();
    const QString line = QString::fromUtf8(head.readLine(4096)).trimmed();
    if (!line.startsWith(QLatin1String("ref: refs/")) || line.contains(QLatin1String("..")))
        return QString();
    QString common = gitDir();
    QFile cd(g.filePath(QStringLiteral("commondir")));
    if (cd.open(QIODevice::ReadOnly))
        common =
            QDir::cleanPath(g.absoluteFilePath(QString::fromUtf8(cd.readLine(4096)).trimmed()));
    const QString lock = QDir(common).filePath(line.mid(5) + QStringLiteral(".lock"));
    return QFileInfo::exists(lock) ? QDir::toNativeSeparators(lock) : QString();
}

QString GitJobContext::busyReason() {
    const QDir g(gitDir());
    const QString st = state();
    if (st == QLatin1String("rebasing") && g.exists(QStringLiteral("rebase-apply/applying")))
        return GitEngine::tr("Patches are being applied (git am) in this repository. Finish "
                             "with git am --continue, or stop with git am --abort, then try "
                             "again.");
    if (st == QLatin1String("merging"))
        return GitEngine::tr("A merge is in progress. Finish it (Continue) or abort it first, "
                             "then try again.");
    if (st == QLatin1String("rebasing"))
        return GitEngine::tr("A rebase or history rewrite is in progress. Finish it (Continue) "
                             "or abort it first, then try again.");
    if (st == QLatin1String("cherry-picking"))
        return GitEngine::tr("A cherry-pick is in progress. Finish it (Continue) or abort it "
                             "first, then try again.");
    if (st == QLatin1String("reverting"))
        return GitEngine::tr("A revert is in progress. Finish it (Continue) or abort it first, "
                             "then try again.");
    if (QFileInfo::exists(g.filePath(QStringLiteral("BISECT_LOG"))))
        return GitEngine::tr("A bisect is in progress (git bisect). End it with git bisect "
                             "reset first, then try again.");
    return QString();
}

QString GitJobContext::state() {
    const QDir g(gitDir());
    if (g.exists(QStringLiteral("rebase-merge")) || g.exists(QStringLiteral("rebase-apply")))
        return QStringLiteral("rebasing");
    if (QFileInfo::exists(g.filePath(QStringLiteral("MERGE_HEAD"))))
        return QStringLiteral("merging");
    if (QFileInfo::exists(g.filePath(QStringLiteral("CHERRY_PICK_HEAD"))))
        return QStringLiteral("cherry-picking");
    if (QFileInfo::exists(g.filePath(QStringLiteral("REVERT_HEAD"))))
        return QStringLiteral("reverting");
    // A revert or cherry-pick of several commits that stopped before a
    // conflict (a file in the way): only its plan is left, and git refuses
    // a new one until it is continued or aborted.
    QFile todo(g.filePath(QStringLiteral("sequencer/todo")));
    if (todo.open(QIODevice::ReadOnly)) {
        const QByteArray first = todo.readLine().trimmed();
        if (first.startsWith("revert ") || first.startsWith("r "))
            return QStringLiteral("reverting");
        if (first.startsWith("pick ") || first.startsWith("p "))
            return QStringLiteral("cherry-picking");
    }
    return QString();
}

GitStatus GitJobContext::status() {
    GitRunOptions o;
    o.env << qMakePair(QStringLiteral("GIT_OPTIONAL_LOCKS"), QStringLiteral("0"));
    const GitRunResult r =
        git({QStringLiteral("status"), QStringLiteral("--porcelain=v2"), QStringLiteral("--branch"),
             QStringLiteral("-z"), QStringLiteral("--untracked-files=all")},
            o);
    if (!r.ok) {
        GitStatus s;
        s.error = r.text();
        return s;
    }
    GitStatus s = GitStatus::parsePorcelainV2(r.out);
    s.state = state();
    const GitRunResult st =
        git({QStringLiteral("stash"), QStringLiteral("list"), QStringLiteral("--format=%H")});
    s.stashCount = lines(st.out).size();
    return s;
}

bool GitJobContext::hasLocalChanges() {
    const GitStatus s = status();
    for (const GitStatusEntry &e : s.entries)
        if (!e.ignored)
            return true;
    return false;
}

QString GitJobContext::configGet(const QString &key, bool global) {
    QStringList args{QStringLiteral("config")};
    if (global)
        args << QStringLiteral("--global");
    args << QStringLiteral("--get") << key;
    const GitRunResult r = git(args);
    return r.ok ? r.outText().trimmed() : QString();
}

QStringList GitJobContext::configGetAll(const QString &key, bool global) {
    QStringList args{QStringLiteral("config")};
    args << (global ? QStringLiteral("--global") : QStringLiteral("--local"));
    args << QStringLiteral("-z") << QStringLiteral("--get-all") << key;
    const GitRunResult r = git(args);
    return r.ok ? nulSplit(r.out) : QStringList();
}

int GitJobContext::pushedCount(const QString &base, const QString &tip) {
    QStringList range{tip};
    if (!base.isEmpty())
        range << QLatin1Char('^') + base;
    const GitRunResult all =
        git(QStringList{QStringLiteral("rev-list"), QStringLiteral("--count")} + range);
    const GitRunResult local =
        git(QStringList{QStringLiteral("rev-list"), QStringLiteral("--count")} + range +
            QStringList{QStringLiteral("--not"), QStringLiteral("--remotes")});
    if (!all.ok || !local.ok)
        return 0;
    return all.outText().trimmed().toInt() - local.outText().trimmed().toInt();
}

bool GitJobContext::isPushed(const QString &oid) {
    const GitRunResult r = git({QStringLiteral("for-each-ref"), QStringLiteral("--count=1"),
                                QStringLiteral("--format=%(refname)"), QStringLiteral("--contains"),
                                oid, QStringLiteral("refs/remotes/")});
    return r.ok && !r.outText().trimmed().isEmpty();
}

bool GitJobContext::keepTree(const QString &id, const QString &name, const QString &tree) {
    GitRunOptions idOpts;
    idOpts.env << qMakePair(QStringLiteral("GIT_AUTHOR_NAME"), QStringLiteral("Notepatra"))
               << qMakePair(QStringLiteral("GIT_AUTHOR_EMAIL"),
                            QStringLiteral("notepatra@localhost"))
               << qMakePair(QStringLiteral("GIT_COMMITTER_NAME"), QStringLiteral("Notepatra"))
               << qMakePair(QStringLiteral("GIT_COMMITTER_EMAIL"),
                            QStringLiteral("notepatra@localhost"));
    const GitRunResult c = git({QStringLiteral("commit-tree"), tree, QStringLiteral("-m"),
                                QStringLiteral("notepatra %1 %2").arg(name, id)},
                               idOpts);
    return c.ok && protect(id, name, c.outText().trimmed());
}

bool GitJobContext::protect(const QString &id, const QString &name, const QString &oid) {
    if (oid.isEmpty())
        return false;
    return git({QStringLiteral("update-ref"), QStringLiteral("-m"),
                QStringLiteral("notepatra undo"),
                QStringLiteral("refs/notepatra/undo/%1/%2").arg(id, name), oid})
        .ok;
}

void GitJobContext::protectMany(const QString &id, const QString &prefix, const QStringList &oids) {
    QByteArray in;
    for (int i = 0; i < oids.size(); ++i)
        if (!oids.at(i).isEmpty())
            in += QStringLiteral("update refs/notepatra/undo/%1/%2%3 %4\n")
                      .arg(id, prefix)
                      .arg(i)
                      .arg(oids.at(i))
                      .toUtf8();
    if (in.isEmpty())
        return;
    GitRunOptions o;
    o.input = in;
    git({QStringLiteral("update-ref"), QStringLiteral("--stdin")}, o);
}

bool GitJobContext::keepEntries(const QString &id, const QString &name, const QJsonArray &entries) {
    // A flat tree of the blobs ("mode oid stage\tpath"), one per name: the
    // paths may repeat (conflict stages) and are kept in the undo data.
    QByteArray in;
    QSet<QString> seen;
    for (const QJsonValue &v : entries) {
        const QStringList f = v.toString().section(QLatin1Char('\t'), 0, 0).split(QLatin1Char(' '));
        if (f.size() != 3 || f.at(0) == QLatin1String("160000") || seen.contains(f.at(1)))
            continue;
        seen.insert(f.at(1));
        in += QStringLiteral("100644 blob %1\t%2").arg(f.at(1)).arg(seen.size()).toUtf8();
        in += '\0';
    }
    if (in.isEmpty())
        return true;
    GitRunOptions o;
    o.input = in;
    const GitRunResult t = git({QStringLiteral("mktree"), QStringLiteral("-z")}, o);
    return t.ok && keepTree(id, name, t.outText().trimmed());
}

QJsonArray GitJobContext::indexEntries(const QStringList &paths) {
    QJsonArray out;
    GitRunOptions o;
    o.literal = true;
    const GitRunResult r = git(QStringList{QStringLiteral("ls-files"), QStringLiteral("-s"),
                                           QStringLiteral("-z"), QStringLiteral("--")} +
                                   paths,
                               o);
    for (const QString &rec : nulSplit(r.out))
        out.append(rec);
    return out;
}

bool GitJobContext::restoreIndexEntries(const QStringList &paths, const QJsonArray &entries,
                                        QString *err) {
    // An entry for an object that is gone (git gc pruned it) would leave a
    // broken index: check them all first.
    QByteArray want;
    for (const QJsonValue &v : entries) {
        const QStringList f = v.toString().section(QLatin1Char('\t'), 0, 0).split(QLatin1Char(' '));
        if (f.size() == 3 && f.at(0) != QLatin1String("160000"))
            want += f.at(1).toLatin1() + '\n';
    }
    if (!want.isEmpty()) {
        GitRunOptions bo;
        bo.input = want;
        const GitRunResult b =
            git({QStringLiteral("cat-file"), QStringLiteral("--batch-check=%(objectname)")}, bo);
        if (!b.ok || b.out.contains(" missing")) {
            if (err)
                *err = GitEngine::tr("the saved versions are no longer in the repository (a "
                                     "clean-up such as git gc removed them), so nothing was "
                                     "changed");
            return false;
        }
    }
    // "mode oid stage\tpath": drop every path first (mode 0), then put back
    // what the index had, unmerged stages included.
    QString zero = revParse(QStringLiteral("HEAD"));
    zero = QString(zero.isEmpty() ? 40 : zero.size(), QLatin1Char('0'));
    QByteArray in;
    QSet<QString> seen;
    QStringList all = paths;
    for (const QJsonValue &v : entries) {
        const QString rec = v.toString();
        all << rec.mid(rec.indexOf(QLatin1Char('\t')) + 1);
    }
    for (const QString &p : all) {
        if (seen.contains(p))
            continue;
        seen.insert(p);
        in += QStringLiteral("0 %1\t%2").arg(zero, p).toUtf8();
        in += '\0';
    }
    for (const QJsonValue &v : entries) {
        in += v.toString().toUtf8();
        in += '\0';
    }
    GitRunOptions o;
    o.input = in;
    const GitRunResult r = act(
        {QStringLiteral("update-index"), QStringLiteral("-z"), QStringLiteral("--index-info")}, o);
    if (!r.ok && err)
        *err = r.text();
    return r.ok;
}

QStringList GitJobContext::missingFiles() {
    const GitRunResult r =
        git({QStringLiteral("ls-files"), QStringLiteral("-d"), QStringLiteral("-z")});
    QStringList out = r.ok ? nulSplit(r.out) : QStringList();
    out.removeDuplicates(); // a conflicted path comes once per stage
    return out;
}

QStringList GitJobContext::deleteAgainIfUnchanged(const QStringList &pathsIn) {
    QStringList paths = pathsIn;
    paths.removeDuplicates();
    const QDir top(root());
    QStringList back;
    for (const QString &p : paths) {
        const QFileInfo fi(top.filePath(p));
        if (fi.isFile() && !fi.isSymLink())
            back << p;
    }
    QStringList kept;
    GitRunOptions lit;
    lit.literal = true;
    for (int at = 0; at < back.size(); at += 500) {
        const QStringList part = back.mid(at, 500);
        // What the index holds for each now: "mode oid stage\tpath".
        QHash<QString, QString> blob;
        const GitRunResult ls = git(QStringList{QStringLiteral("ls-files"), QStringLiteral("-s"),
                                                QStringLiteral("-z"), QStringLiteral("--")} +
                                        part,
                                    lit);
        for (const QString &rec : nulSplit(ls.out)) {
            const int tab = rec.indexOf(QLatin1Char('\t'));
            const QStringList f = rec.left(tab).split(QLatin1Char(' '));
            if (tab > 0 && f.size() == 3 && f.at(2) == QLatin1String("0") &&
                (f.at(0) == QLatin1String("100644") || f.at(0) == QLatin1String("100755")))
                blob.insert(rec.mid(tab + 1), f.at(1));
        }
        QStringList tracked;
        for (const QString &p : part)
            if (blob.contains(p))
                tracked << p;
        if (tracked.isEmpty())
            continue;
        // The bytes on disk, unconverted, against that blob.
        const GitRunResult h =
            git(QStringList{QStringLiteral("hash-object"), QStringLiteral("--no-filters"),
                            QStringLiteral("--")} +
                tracked);
        const QStringList oids = QString::fromUtf8(h.out).split(QLatin1Char('\n'));
        for (int i = 0; i < tracked.size(); ++i) {
            const QString &p = tracked.at(i);
            const QString path = top.filePath(p);
            bool same = h.ok && i < oids.size() && oids.at(i).trimmed() == blob.value(p);
            if (!same) {
                // Or exactly what checking that blob out writes (line endings,
                // filters).
                const GitRunResult w = git({QStringLiteral("cat-file"), QStringLiteral("--filters"),
                                            QStringLiteral("--path=") + p, blob.value(p)});
                QFile f(path);
                same = w.ok && f.open(QIODevice::ReadOnly) && f.readAll() == w.out;
            }
            if (!same || !QFile::remove(path)) {
                kept << p;
                continue;
            }
            // Folders it left empty go too, as git does.
            for (QString dir = QFileInfo(p).path();
                 !dir.isEmpty() && dir != QLatin1String(".") && top.rmdir(dir);)
                dir = QFileInfo(dir).path();
        }
    }
    return kept;
}

QString GitJobContext::writeTempFile(const QString &name, const QString &text, QString *err) {
    const QString dir = QDir(gitDir()).filePath(QStringLiteral("notepatra/tmp"));
    QDir().mkpath(dir);
    const QString path = QDir(dir).filePath(name);
    if (!NpAtomic::writeFileNoFollow(path, text.toUtf8(), err))
        return QString();
    return path;
}

GitWorkSnapshot GitJobContext::snapshot(const QString &id, const QString &name,
                                        const QStringList &paths, QString *err, bool includeLarge) {
    GitWorkSnapshot s;
    s.head = revParse(QStringLiteral("HEAD"));
    // The index as a tree; with unmerged entries write-tree fails, so the
    // snapshot keeps HEAD's tree for the index side.
    GitRunResult wt = git({QStringLiteral("write-tree")});
    if (wt.ok) {
        s.indexTree = wt.outText().trimmed();
    } else {
        // Unmerged entries stop write-tree: the tree is every other entry as
        // staged (a private index without the conflicted paths), and the
        // conflict stages are kept beside it, so a restore brings both back.
        const QString noConflicts =
            QDir(gitDir()).filePath(QStringLiteral("notepatra/tmp/index-%1-merged").arg(id));
        QDir().mkpath(QFileInfo(noConflicts).absolutePath());
        QFile::remove(noConflicts);
        QFile::copy(QDir(gitDir()).filePath(QStringLiteral("index")), noConflicts);
        GitRunOptions nc;
        nc.env << qMakePair(QStringLiteral("GIT_INDEX_FILE"), noConflicts);
        QByteArray drop;
        QSet<QString> seen;
        for (const QString &rec :
             nulSplit(git({QStringLiteral("ls-files"), QStringLiteral("-u"), QStringLiteral("-z")},
                          nc)
                          .out)) {
            const QString p = rec.mid(rec.indexOf(QLatin1Char('\t')) + 1);
            if (!seen.contains(p)) {
                seen.insert(p);
                drop += p.toUtf8() + '\0';
            }
        }
        nc.input = drop;
        git({QStringLiteral("update-index"), QStringLiteral("--force-remove"), QStringLiteral("-z"),
             QStringLiteral("--stdin")},
            nc);
        nc.input.clear();
        const GitRunResult t = git({QStringLiteral("write-tree")}, nc);
        QFile::remove(noConflicts);
        if (t.ok) {
            s.indexTree = t.outText().trimmed();
        } else {
            const GitRunResult e =
                git({QStringLiteral("hash-object"), QStringLiteral("-t"), QStringLiteral("tree"),
                     QStringLiteral("-w"), QStringLiteral("--stdin")});
            s.indexTree = s.head.isEmpty() ? e.outText().trimmed()
                                           : revParse(s.head + QStringLiteral("^{tree}"));
        }
        // The conflict stages themselves, so a restore brings the conflict back.
        GitRunOptions lit;
        lit.literal = !paths.isEmpty();
        QStringList lsU{QStringLiteral("ls-files"), QStringLiteral("-u"), QStringLiteral("-z")};
        if (!paths.isEmpty())
            lsU << QStringLiteral("--") << paths;
        s.unmerged = nulSplit(git(lsU, lit).out);
    }
    // The files: a private copy of the index, then add every change.
    const QString tmpIndex =
        QDir(gitDir()).filePath(QStringLiteral("notepatra/tmp/index-%1").arg(id));
    QDir().mkpath(QFileInfo(tmpIndex).absolutePath());
    QFile::remove(tmpIndex);
    const QString realIndex = QDir(gitDir()).filePath(QStringLiteral("index"));
    if (QFileInfo::exists(realIndex))
        QFile::copy(realIndex, tmpIndex);
    GitRunOptions o;
    o.literal = !paths.isEmpty();
    o.env << qMakePair(QStringLiteral("GIT_INDEX_FILE"), tmpIndex);
    // A path that exists nowhere any more (a new file since discarded) makes
    // "add -u -- paths" add nothing at all: only the index's own paths go.
    QStringList addArgs{QStringLiteral("add"), QStringLiteral("-u")};
    bool addAny = paths.isEmpty();
    if (!paths.isEmpty()) {
        const QStringList known = nulSplit(
            git(QStringList{QStringLiteral("ls-files"), QStringLiteral("-z"), QStringLiteral("--")} +
                    paths,
                o)
                .out);
        QSet<QString> seenKnown;
        QStringList tracked;
        for (const QString &k : known)
            if (!seenKnown.contains(k)) {
                seenKnown.insert(k);
                tracked << k;
            }
        addArgs << QStringLiteral("--") << tracked;
        addAny = !tracked.isEmpty();
    }
    if (addAny) {
        const GitRunResult add = git(addArgs, o);
        if (!add.ok) {
            QFile::remove(tmpIndex);
            if (err)
                *err = add.text();
            return GitWorkSnapshot();
        }
    }
    // Conflicts in other files would stop write-tree; they are not part of
    // this snapshot, so they leave the private index.
    if (!paths.isEmpty()) {
        GitRunOptions all = o;
        all.literal = false;
        const QStringList left = nulSplit(
            git({QStringLiteral("ls-files"), QStringLiteral("-u"), QStringLiteral("-z")}, all).out);
        QByteArray drop;
        QSet<QString> seen;
        for (const QString &rec : left) {
            const QString p = rec.mid(rec.indexOf(QLatin1Char('\t')) + 1);
            if (seen.contains(p))
                continue;
            seen.insert(p);
            drop += p.toUtf8();
            drop += '\0';
        }
        if (!drop.isEmpty()) {
            all.input = drop;
            git({QStringLiteral("update-index"), QStringLiteral("--force-remove"),
                 QStringLiteral("-z"), QStringLiteral("--stdin")},
                all);
        }
    }
    // Untracked files (not ignored), skipping huge ones.
    QStringList lsArgs{QStringLiteral("ls-files"), QStringLiteral("-z"), QStringLiteral("-o"),
                       QStringLiteral("--exclude-standard")};
    if (!paths.isEmpty())
        lsArgs << QStringLiteral("--") << paths;
    const GitRunResult ls = git(lsArgs, o);
    QByteArray in;
    for (const QString &f : nulSplit(ls.out)) {
        const QFileInfo fi(QDir(root()).filePath(f));
        if (!includeLarge && fi.isFile() && fi.size() > kSnapshotMaxFile) {
            s.skipped << f;
            continue;
        }
        in += f.toUtf8();
        in += '\0';
    }
    if (!in.isEmpty()) {
        GitRunOptions u = o;
        u.literal = false;
        u.input = in;
        git({QStringLiteral("update-index"), QStringLiteral("--add"), QStringLiteral("-z"),
             QStringLiteral("--stdin")},
            u);
    }
    // The files this snapshot took from the disk (changed or new).
    QStringList fromDisk;
    {
        GitRunOptions t = o;
        t.literal = true;
        QStringList args{QStringLiteral("diff-index"), QStringLiteral("--cached"),
                         QStringLiteral("--name-only"), QStringLiteral("-z"),
                         QStringLiteral("--no-renames"), s.indexTree};
        if (!paths.isEmpty())
            args << QStringLiteral("--") << paths;
        fromDisk = nulSplit(git(args, t).out);
    }
    const GitRunResult w = git({QStringLiteral("write-tree")}, o);
    QFile::remove(tmpIndex);
    if (!w.ok) {
        if (err)
            *err = w.text();
        return GitWorkSnapshot();
    }
    const QString wTree = w.outText().trimmed();
    if (!s.head.isEmpty() && wTree == revParse(s.head + QStringLiteral("^{tree}")) &&
        s.indexTree == wTree && s.unmerged.isEmpty()) {
        GitWorkSnapshot none; // nothing to save, but say what was left out
        none.skipped = s.skipped;
        return none;
    }
    QStringList ci{QStringLiteral("commit-tree"), s.indexTree, QStringLiteral("-m"),
                   QStringLiteral("notepatra index %1").arg(id)};
    if (!s.head.isEmpty())
        ci << QStringLiteral("-p") << s.head;
    GitRunOptions idOpts;
    idOpts.env << qMakePair(QStringLiteral("GIT_AUTHOR_NAME"), QStringLiteral("Notepatra"))
               << qMakePair(QStringLiteral("GIT_AUTHOR_EMAIL"),
                            QStringLiteral("notepatra@localhost"))
               << qMakePair(QStringLiteral("GIT_COMMITTER_NAME"), QStringLiteral("Notepatra"))
               << qMakePair(QStringLiteral("GIT_COMMITTER_EMAIL"),
                            QStringLiteral("notepatra@localhost"));
    const GitRunResult ic = git(ci, idOpts);
    s.raw = rawCopy(id, fromDisk, idOpts);
    QStringList cw{QStringLiteral("commit-tree"), wTree, QStringLiteral("-m"),
                   QStringLiteral("Notepatra safety snapshot %1").arg(id)};
    if (!s.head.isEmpty())
        cw << QStringLiteral("-p") << s.head;
    if (ic.ok)
        cw << QStringLiteral("-p") << ic.outText().trimmed();
    if (!s.raw.isEmpty())
        cw << QStringLiteral("-p") << s.raw; // keeps the exact bytes from gc
    const GitRunResult wc = git(cw, idOpts);
    if (!wc.ok) {
        if (err)
            *err = wc.text();
        return GitWorkSnapshot();
    }
    s.commit = wc.outText().trimmed();
    protect(id, name, s.commit);
    return s;
}

QString GitJobContext::rawCopy(const QString &id, const QStringList &files,
                               const GitRunOptions &idOpts) {
    if (files.isEmpty())
        return QString();
    // git stores files through its conversions (core.autocrlf, eol, text
    // and filter attributes) and a restore converts back the other way, so
    // an LF file in a CRLF checkout would come back as CRLF. Where a
    // conversion can apply, the exact bytes are kept as well.
    const QString autocrlf = configGet(QStringLiteral("core.autocrlf")).toLower();
    const bool allConvert = autocrlf == QLatin1String("true") ||
                            autocrlf == QLatin1String("input") ||
                            autocrlf == QLatin1String("yes") || autocrlf == QLatin1String("on") ||
                            autocrlf == QLatin1String("1");
    QSet<QString> converted;
    if (!allConvert) {
        QByteArray in;
        for (const QString &f : files)
            in += f.toUtf8() + '\0';
        GitRunOptions a;
        a.input = in;
        const QStringList out =
            nulSplit(git({QStringLiteral("check-attr"), QStringLiteral("-z"),
                          QStringLiteral("--stdin"), QStringLiteral("text"), QStringLiteral("eol"),
                          QStringLiteral("crlf"), QStringLiteral("filter"), QStringLiteral("ident"),
                          QStringLiteral("working-tree-encoding")},
                         a)
                         .out);
        for (int i = 0; i + 2 < out.size(); i += 3)
            if (out.at(i + 2) != QLatin1String("unspecified"))
                converted.insert(out.at(i));
    }
    QStringList pick;
    QByteArray pathsIn;
    for (const QString &f : files) {
        if ((!allConvert && !converted.contains(f)) || f.contains(QLatin1Char('\n')))
            continue;
        const QFileInfo fi(QDir(root()).filePath(f));
        if (!fi.isFile() || fi.isSymLink() || fi.size() > kSnapshotMaxFile)
            continue;
        pick << f;
        pathsIn += f.toUtf8() + '\n';
    }
    if (pick.isEmpty())
        return QString();
    GitRunOptions h;
    h.input = pathsIn;
    const QStringList oids =
        lines(git({QStringLiteral("hash-object"), QStringLiteral("-w"),
                   QStringLiteral("--no-filters"), QStringLiteral("--stdin-paths")},
                  h)
                  .out);
    if (oids.size() != pick.size())
        return QString();
    const QString rawIndex =
        QDir(gitDir()).filePath(QStringLiteral("notepatra/tmp/raw-index-%1").arg(id));
    QFile::remove(rawIndex);
    QByteArray info;
    for (int i = 0; i < pick.size(); ++i)
        info += QStringLiteral("100644 %1 0\t%2").arg(oids.at(i).trimmed(), pick.at(i)).toUtf8() +
                '\0';
    GitRunOptions u;
    u.env << qMakePair(QStringLiteral("GIT_INDEX_FILE"), rawIndex);
    u.input = info;
    git({QStringLiteral("update-index"), QStringLiteral("--add"), QStringLiteral("-z"),
         QStringLiteral("--index-info")},
        u);
    u.input.clear();
    const GitRunResult t = git({QStringLiteral("write-tree")}, u);
    QFile::remove(rawIndex);
    if (!t.ok)
        return QString();
    const GitRunResult c =
        git({QStringLiteral("commit-tree"), t.outText().trimmed(), QStringLiteral("-m"),
             QStringLiteral("notepatra exact bytes %1").arg(id)},
            idOpts);
    return c.ok ? c.outText().trimmed() : QString();
}

bool GitJobContext::writeRawCopy(const QString &raw, const QStringList &paths, QString *err) {
    GitRunOptions lit;
    lit.literal = true;
    QStringList args{QStringLiteral("ls-tree"), QStringLiteral("-r"), QStringLiteral("-z"),
                     QStringLiteral("--full-tree"), raw};
    if (!paths.isEmpty())
        args << QStringLiteral("--") << paths;
    const QStringList recs = nulSplit(git(args, lit).out);
    for (int at = 0; at < recs.size(); at += 64) {
        QByteArray query;
        QStringList files;
        for (const QString &rec : recs.mid(at, 64)) {
            const int tab = rec.indexOf(QLatin1Char('\t'));
            const QStringList f = rec.left(tab).split(QLatin1Char(' '));
            if (tab < 0 || f.size() < 3 || f.at(1) != QLatin1String("blob"))
                continue;
            query += f.at(2).toUtf8() + '\n';
            files << rec.mid(tab + 1);
        }
        GitRunOptions b;
        b.input = query;
        const GitRunResult cat = git({QStringLiteral("cat-file"), QStringLiteral("--batch")}, b);
        int pos = 0;
        for (const QString &f : files) {
            const int nl = cat.out.indexOf('\n', pos);
            if (nl < 0)
                break;
            const QList<QByteArray> head = cat.out.mid(pos, nl - pos).split(' ');
            if (head.size() < 3 || head.at(1) != "blob")
                break;
            const qint64 size = head.at(2).toLongLong();
            const QByteArray bytes = cat.out.mid(nl + 1, size);
            pos = nl + 1 + int(size) + 1;
            QFile out(QDir(root()).filePath(f));
            if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate) ||
                out.write(bytes) != bytes.size() || !out.flush()) {
                if (err)
                    *err = QStringLiteral("%1: %2").arg(f, out.errorString());
                return false;
            }
        }
    }
    return true;
}

GitWorkSnapshot GitJobContext::snapshotBefore(const QString &id, const QString &name,
                                              const QString &overwrite, QString *err) {
    const GitWorkSnapshot s = snapshot(id, name, {}, err);
    if (s.skipped.isEmpty() || overwrite.isEmpty())
        return s;
    GitRunOptions lit;
    lit.literal = true;
    const GitRunResult hit =
        git(QStringList{QStringLiteral("ls-tree"), QStringLiteral("-r"), QStringLiteral("-z"),
                        QStringLiteral("--name-only"), QStringLiteral("--full-tree"),
                        overwrite, QStringLiteral("--")} +
                s.skipped,
            lit);
    if (nulSplit(hit.out).isEmpty())
        return s;
    return snapshot(id, name, {}, err, true);
}

bool GitJobContext::restoreSnapshot(const GitWorkSnapshot &s, const QStringList &paths,
                                    QString *err) {
    if (s.isNull())
        return true;
    const QString wTree = s.commit + QStringLiteral("^{tree}");
    GitRunOptions lit;
    lit.literal = true;
    // Which of the paths the snapshot has.
    QStringList inSnap;
    {
        QStringList args{QStringLiteral("ls-tree"),     QStringLiteral("-r"),
                         QStringLiteral("-z"),          QStringLiteral("--name-only"),
                         QStringLiteral("--full-tree"), wTree};
        if (!paths.isEmpty())
            args << QStringLiteral("--") << paths;
        inSnap = nulSplit(git(args, lit).out);
    }
    const QSet<QString> snapSet(inSnap.begin(), inSnap.end());
    // git restore deletes a folder (new files in it too) to put a file back
    // where it was, and a file to put a folder back: refuse before writing.
    {
        const QDir top(root());
        QStringList dirs; // a folder now where the snapshot has a file
        QString fileClash; // a file now where the snapshot has a folder
        QSet<QString> seen;
        for (const QString &f : inSnap) {
            const QFileInfo fi(top.filePath(f));
            if (fi.isDir() && !fi.isSymLink() && !QDir(fi.filePath()).isEmpty())
                dirs << f;
            for (int i = f.indexOf(QLatin1Char('/')); fileClash.isEmpty() && i > 0;
                 i = f.indexOf(QLatin1Char('/'), i + 1)) {
                const QString parent = f.left(i);
                if (seen.contains(parent))
                    continue;
                seen.insert(parent);
                const QFileInfo pi(top.filePath(parent));
                if (pi.isSymLink() || (pi.exists() && !pi.isDir()))
                    fileClash = parent;
            }
        }
        if (!dirs.isEmpty()) {
            // Submodules are folders in the snapshot too (gitlinks): fine.
            QStringList args{QStringLiteral("ls-tree"), QStringLiteral("-z"),
                             QStringLiteral("--full-tree"), wTree, QStringLiteral("--")};
            QStringList clash;
            for (const QString &rec : nulSplit(git(args + dirs, lit).out))
                if (!rec.startsWith(QLatin1String("160000 ")))
                    clash << rec.mid(rec.indexOf(QLatin1Char('\t')) + 1);
            dirs = clash;
        }
        if (!dirs.isEmpty() || !fileClash.isEmpty()) {
            if (err)
                *err = !dirs.isEmpty()
                           ? GitEngine::tr("%1 is a folder now (it was a file). Move it out of "
                                           "the way first; nothing was changed.")
                                 .arg(dirs.first())
                           : GitEngine::tr("%1 is a file now (it was a folder). Move it out of "
                                           "the way first; nothing was changed.")
                                 .arg(fileClash);
            return false;
        }
    }
    // A conflict here now (say a stash pop that just failed) stops git
    // restore ("path is unmerged"): those entries go first; the index is put
    // back from the snapshot below.
    {
        QStringList lsU{QStringLiteral("ls-files"), QStringLiteral("-u"), QStringLiteral("-z")};
        if (!paths.isEmpty())
            lsU << QStringLiteral("--") << paths;
        QByteArray drop;
        QSet<QString> seen;
        for (const QString &rec : nulSplit(git(lsU, lit).out)) {
            const QString p = rec.mid(rec.indexOf(QLatin1Char('\t')) + 1);
            if (!seen.contains(p)) {
                seen.insert(p);
                drop += p.toUtf8() + '\0';
            }
        }
        if (!drop.isEmpty()) {
            GitRunOptions in;
            in.input = drop;
            const GitRunResult r = act({QStringLiteral("update-index"),
                                        QStringLiteral("--force-remove"), QStringLiteral("-z"),
                                        QStringLiteral("--stdin")},
                                       in);
            if (!r.ok) {
                if (err)
                    *err = r.text();
                return false;
            }
        }
    }
    // Files: write the snapshot's version.
    if (!inSnap.isEmpty()) {
        QStringList args{QStringLiteral("restore"), QStringLiteral("--source=") + s.commit,
                         QStringLiteral("--worktree"), QStringLiteral("--")};
        args += paths.isEmpty() ? QStringList{QStringLiteral(".")} : inSnap;
        const GitRunResult r = act(args, lit);
        if (!r.ok) {
            if (err)
                *err = r.text();
            return false;
        }
        // Then the exact bytes of files git would have converted.
        if (!s.raw.isEmpty() && !writeRawCopy(s.raw, paths, err))
            return false;
    }
    // Files the snapshot didn't have go (they were created after it).
    QStringList extra;
    if (paths.isEmpty()) {
        const GitRunResult ls = git({QStringLiteral("ls-files"), QStringLiteral("-z"),
                                     QStringLiteral("-o"), QStringLiteral("--exclude-standard")});
        for (const QString &f : nulSplit(ls.out))
            if (!snapSet.contains(f))
                extra << f;
    } else {
        for (const QString &p : paths)
            if (!snapSet.contains(p))
                extra << p;
    }
    // On a case-insensitive disk a.txt and A.txt are one file.
    int icase = -1;
    auto caseInsensitive = [&]() {
        if (icase < 0)
            icase = git({QStringLiteral("config"), QStringLiteral("--bool"),
                         QStringLiteral("core.ignorecase")})
                            .out.trimmed() == "true";
        return icase == 1;
    };
    QSet<QString> snapFolded; // the snapshot's files, case folded
    if (!extra.isEmpty() && caseInsensitive())
        for (const QString &f : nulSplit(git({QStringLiteral("ls-tree"), QStringLiteral("-r"),
                                              QStringLiteral("-z"), QStringLiteral("--name-only"),
                                              QStringLiteral("--full-tree"), wTree},
                                             lit)
                                             .out))
            snapFolded.insert(f.toCaseFolded());
    for (const QString &f : extra) {
        const QString abs = QDir(root()).filePath(f);
        const QFileInfo fi(abs);
        // Never delete what no snapshot could have held, nor a file the
        // snapshot has under another spelling.
        if (s.skipped.contains(f) || (!fi.isSymLink() && fi.size() > kSnapshotMaxFile) ||
            snapFolded.contains(f.toCaseFolded()))
            continue;
        if (fi.isFile() || fi.isSymLink())
            QFile::remove(abs);
    }
    // git restore removes the index's spelling of a file the snapshot has
    // under another: write those again. Only those: a file away on purpose
    // (outside a sparse checkout) has no other spelling, and stays away.
    if (!inSnap.isEmpty() && caseInsensitive()) {
        const QDir top(root());
        QStringList missing;
        for (const QString &f : inSnap) {
            const QFileInfo fi(top.filePath(f));
            if (!fi.exists() && !fi.isSymLink())
                missing << f;
        }
        if (!missing.isEmpty()) {
            QHash<QString, QStringList> spelled; // folded -> the index's and the disk's names
            for (const QString &p :
                 nulSplit(git({QStringLiteral("ls-files"), QStringLiteral("-z")}, lit).out) + extra)
                spelled[p.toCaseFolded()] << p;
            QStringList respelled;
            for (const QString &f : qAsConst(missing))
                for (const QString &p : spelled.value(f.toCaseFolded()))
                    if (p != f) {
                        respelled << f;
                        break;
                    }
            missing = respelled;
        }
        if (!missing.isEmpty()) {
            const GitRunResult r =
                act(QStringList{QStringLiteral("restore"), QStringLiteral("--source=") + s.commit,
                                QStringLiteral("--worktree"), QStringLiteral("--")} +
                        missing,
                    lit);
            if (!r.ok) {
                if (err)
                    *err = r.text();
                return false;
            }
            if (!s.raw.isEmpty() && !writeRawCopy(s.raw, missing, err))
                return false;
        }
    }
    // Index: exactly as it was, conflict stages included.
    QSet<QString> unmergedPaths;
    QJsonArray unmergedEntries;
    for (const QString &rec : s.unmerged) {
        const QString p = rec.mid(rec.indexOf(QLatin1Char('\t')) + 1);
        if (!paths.isEmpty() && !paths.contains(p))
            continue;
        unmergedPaths.insert(p);
        unmergedEntries.append(rec);
    }
    if (paths.isEmpty()) {
        // read-tree drops the skip-worktree and assume-unchanged bits (a
        // sparse checkout, or files the user told git to leave alone);
        // without them those files look deleted or changed afterwards.
        QStringList skip, assume;
        for (const QString &rec : nulSplit(git({QStringLiteral("ls-files"), QStringLiteral("-z"),
                                                QStringLiteral("-t"), QStringLiteral("-v")})
                                               .out)) {
            if (rec.size() < 3)
                continue;
            const QChar tag = rec.at(0);
            if (tag == QLatin1Char('S') || tag == QLatin1Char('s'))
                skip << rec.mid(2);
            if (tag.isLower())
                assume << rec.mid(2);
        }
        const GitRunResult r = act({QStringLiteral("read-tree"), s.indexTree});
        if (!r.ok) {
            if (err)
                *err = r.text();
            return false;
        }
        if (!skip.isEmpty() || !assume.isEmpty()) {
            const QStringList now = nulSplit(git({QStringLiteral("ls-files"), QStringLiteral("-z")}).out);
            const QSet<QString> have(now.begin(), now.end());
            auto mark = [&](const QStringList &list, const QString &flag) {
                QByteArray in;
                for (const QString &f : list)
                    if (have.contains(f))
                        in += f.toUtf8() + '\0';
                if (in.isEmpty())
                    return;
                GitRunOptions io;
                io.input = in;
                git({QStringLiteral("update-index"), QStringLiteral("-z"), flag,
                     QStringLiteral("--stdin")},
                    io);
            };
            mark(skip, QStringLiteral("--skip-worktree"));
            mark(assume, QStringLiteral("--assume-unchanged"));
        }
        if (!unmergedEntries.isEmpty() &&
            !restoreIndexEntries(QStringList(unmergedPaths.begin(), unmergedPaths.end()),
                                 unmergedEntries, err))
            return false;
    } else {
        const GitRunResult ls =
            git(QStringList{QStringLiteral("ls-tree"), QStringLiteral("-r"), QStringLiteral("-z"),
                            QStringLiteral("--full-tree"), s.indexTree, QStringLiteral("--")} +
                    paths,
                lit);
        QJsonArray entries;
        for (const QString &rec : nulSplit(ls.out)) {
            // ls-tree: "mode type oid\tpath" -> index-info "mode oid 0\tpath"
            const int tab = rec.indexOf(QLatin1Char('\t'));
            const QStringList f = rec.left(tab).split(QLatin1Char(' '));
            if (f.size() < 3 || unmergedPaths.contains(rec.mid(tab + 1)))
                continue;
            entries.append(QStringLiteral("%1 %2 0\t%3").arg(f.at(0), f.at(2), rec.mid(tab + 1)));
        }
        for (const QJsonValue &v : unmergedEntries)
            entries.append(v);
        if (!restoreIndexEntries(paths, entries, err))
            return false;
    }
    return true;
}

void GitJobContext::progress(const QString &text, int percent) {
    GitEngine *e = m_engine;
    QMetaObject::invokeMethod(
        e, [e, text, percent]() { emit e->progress(text, percent); }, Qt::QueuedConnection);
}

void GitJobContext::started(const QString &title) {
    m_title = title;
    GitEngine *e = m_engine;
    QMetaObject::invokeMethod(
        e, [e, title]() { emit e->actionStarted(title); }, Qt::QueuedConnection);
}

// ── Value types ────────────────────────────────────────────────────────

QJsonObject GitOutcome::toJson() const {
    QJsonObject o{{QStringLiteral("ok"), ok}, {QStringLiteral("message"), message}};
    if (!errorKind.isEmpty())
        o[QStringLiteral("error_kind")] = errorKind;
    if (!entryId.isEmpty())
        o[QStringLiteral("activity_id")] = entryId;
    if (!data.isEmpty())
        o[QStringLiteral("data")] = data;
    if (!entry.id.isEmpty()) {
        o[QStringLiteral("can_undo")] = entry.canUndo();
        if (!entry.undoUnavailable.isEmpty())
            o[QStringLiteral("undo_unavailable")] = entry.undoUnavailable;
    }
    return o;
}

QString GitStatusEntry::conflictKind() const {
    if (!conflicted)
        return QString();
    const QString xy = QString(x) + y;
    if (xy == QLatin1String("DD"))
        return GitEngine::tr("both deleted");
    if (xy == QLatin1String("AU"))
        return GitEngine::tr("added by us");
    if (xy == QLatin1String("UD"))
        return GitEngine::tr("deleted by them");
    if (xy == QLatin1String("UA"))
        return GitEngine::tr("added by them");
    if (xy == QLatin1String("DU"))
        return GitEngine::tr("deleted by us");
    if (xy == QLatin1String("AA"))
        return GitEngine::tr("both added");
    return GitEngine::tr("both modified");
}

QJsonObject GitStatusEntry::toJson() const {
    QJsonObject o{{QStringLiteral("path"), path},
                  {QStringLiteral("x"), QString(x)},
                  {QStringLiteral("y"), QString(y)},
                  {QStringLiteral("staged"), staged()},
                  {QStringLiteral("unstaged"), unstaged()}};
    if (!origPath.isEmpty())
        o[QStringLiteral("orig_path")] = origPath;
    if (untracked)
        o[QStringLiteral("untracked")] = true;
    if (conflicted) {
        o[QStringLiteral("conflicted")] = true;
        o[QStringLiteral("conflict")] = conflictKind();
    }
    return o;
}

QVector<GitStatusEntry> GitStatus::conflicts() const {
    QVector<GitStatusEntry> out;
    for (const GitStatusEntry &e : entries)
        if (e.conflicted)
            out << e;
    return out;
}

bool GitStatus::isClean() const {
    for (const GitStatusEntry &e : entries)
        if (!e.ignored)
            return false;
    return true;
}

QJsonObject GitStatus::toJson() const {
    QJsonArray es;
    for (const GitStatusEntry &e : entries)
        es.append(e.toJson());
    QJsonObject o{{QStringLiteral("ok"), ok},         {QStringLiteral("branch"), branch},
                  {QStringLiteral("head"), headOid},  {QStringLiteral("detached"), detached},
                  {QStringLiteral("unborn"), unborn}, {QStringLiteral("upstream"), upstream},
                  {QStringLiteral("ahead"), ahead},   {QStringLiteral("behind"), behind},
                  {QStringLiteral("state"), state},   {QStringLiteral("stash_count"), stashCount},
                  {QStringLiteral("entries"), es}};
    if (!error.isEmpty())
        o[QStringLiteral("error")] = error;
    return o;
}

GitStatus GitStatus::parsePorcelainV2(const QByteArray &out) {
    GitStatus s;
    s.ok = true;
    const QList<QByteArray> recs = out.split('\0');
    for (int i = 0; i < recs.size(); ++i) {
        const QByteArray &r = recs.at(i);
        if (r.size() < 2)
            continue;
        if (r.startsWith("# ")) {
            const QString v = QString::fromUtf8(r.mid(r.indexOf(' ', 2) + 1));
            if (r.startsWith("# branch.oid ")) {
                if (v == QLatin1String("(initial)"))
                    s.unborn = true;
                else
                    s.headOid = v;
            } else if (r.startsWith("# branch.head ")) {
                if (v == QLatin1String("(detached)"))
                    s.detached = true;
                else
                    s.branch = v;
            } else if (r.startsWith("# branch.upstream ")) {
                s.upstream = v;
            } else if (r.startsWith("# branch.ab ")) {
                const QStringList ab = v.split(QLatin1Char(' '));
                if (ab.size() == 2) {
                    s.ahead = ab.at(0).mid(1).toInt();
                    s.behind = ab.at(1).mid(1).toInt();
                }
            }
            continue;
        }
        GitStatusEntry e;
        const char kind = r.at(0);
        if (kind == '?' || kind == '!') {
            e.path = QString::fromUtf8(r.mid(2));
            e.untracked = kind == '?';
            e.ignored = kind == '!';
            e.x = e.y = QLatin1Char(kind);
        } else if (r.size() >= 4 && (kind == '1' || kind == '2' || kind == 'u')) {
            e.x = QLatin1Char(r.at(2));
            e.y = QLatin1Char(r.at(3));
            const int fields = kind == '1' ? 8 : kind == '2' ? 9 : 10;
            e.path = QString::fromUtf8(afterSpaces(r, fields));
            if (kind == '2' && i + 1 < recs.size())
                e.origPath = QString::fromUtf8(recs.at(++i));
            e.conflicted = kind == 'u';
        } else {
            continue;
        }
        s.entries.append(e);
    }
    return s;
}

QJsonObject GitCommitInfo::toJson() const {
    return QJsonObject{{QStringLiteral("oid"), oid},
                       {QStringLiteral("parents"), QJsonArray::fromStringList(parents)},
                       {QStringLiteral("author"), authorName},
                       {QStringLiteral("email"), authorEmail},
                       {QStringLiteral("time"), authorTime.toString(Qt::ISODate)},
                       {QStringLiteral("refs"), QJsonArray::fromStringList(refs)},
                       {QStringLiteral("subject"), subject}};
}

QJsonObject GitBranchInfo::toJson() const {
    QJsonObject o{{QStringLiteral("name"), name},
                  {QStringLiteral("oid"), oid},
                  {QStringLiteral("remote_branch"), isRemote},
                  {QStringLiteral("current"), isHead},
                  {QStringLiteral("subject"), subject}};
    if (isRemote)
        o[QStringLiteral("remote")] = remote;
    if (!upstream.isEmpty()) {
        o[QStringLiteral("upstream")] = upstream;
        o[QStringLiteral("upstream_gone")] = upstreamGone;
        o[QStringLiteral("ahead")] = ahead;
        o[QStringLiteral("behind")] = behind;
    }
    return o;
}

QJsonObject GitRemoteInfo::toJson() const {
    return QJsonObject{{QStringLiteral("name"), name},
                       {QStringLiteral("fetch_url"), fetchUrl},
                       {QStringLiteral("push_url"), pushUrl}};
}

QJsonObject GitStashInfo::toJson() const {
    return QJsonObject{{QStringLiteral("index"), index},
                       {QStringLiteral("oid"), oid},
                       {QStringLiteral("message"), message}};
}

QJsonObject GitTagInfo::toJson() const {
    return QJsonObject{{QStringLiteral("name"), name},
                       {QStringLiteral("oid"), oid},
                       {QStringLiteral("target"), target},
                       {QStringLiteral("annotated"), annotated},
                       {QStringLiteral("subject"), subject}};
}

QJsonObject GitIdentity::toJson() const {
    return QJsonObject{{QStringLiteral("name"), name},
                       {QStringLiteral("email"), email},
                       {QStringLiteral("scope"), scope}};
}

// ── Engine plumbing ────────────────────────────────────────────────────

GitEngine::GitEngine(const QString &dir, QObject *parent)
    : QObject(parent), m_core(std::make_shared<GitEngineCore>()), m_pool(new QThreadPool) {
    m_pool->setMaxThreadCount(1); // one git at a time, in call order
    m_core->dir = dir;
    auto core = m_core;
    enqueue([this, core]() {
        GitJobContext ctx(this, core);
        QString err;
        QString root, gitDir;
        if (core->dir.isEmpty() || !QFileInfo(core->dir).isDir()) {
            err = tr("The folder doesn't exist.");
        } else {
            const GitRunResult r =
                ctx.git({QStringLiteral("rev-parse"), QStringLiteral("--show-toplevel"),
                         QStringLiteral("--absolute-git-dir")});
            const QStringList out = lines(r.out);
            if (!r.started) {
                err = tr("Git isn't installed or isn't on the PATH.");
            } else if (!r.ok || out.size() < 2) {
                err = tr("This folder isn't a git repository.");
            } else {
                root = QDir::fromNativeSeparators(out.at(0).trimmed());
                const QString canon = QFileInfo(root).canonicalFilePath();
                if (!canon.isEmpty())
                    root = canon;
                gitDir = QDir::fromNativeSeparators(out.at(1).trimmed());
            }
        }
        QVector<GitActivityEntry> entries;
        int corrupt = 0, nlines = 0;
        GitRefSnapshot snap;
        QVector<QJsonObject> interrupted;
        QString leftOver; // what an interrupted action left for the user
        if (err.isEmpty()) {
            core->root = root;
            core->gitDir = gitDir;
            core->open = true;
            QFile f(GitActivityLog::pathForGitDir(gitDir));
            if (f.open(QIODevice::ReadOnly))
                entries = GitActivityLog::parse(f.readAll(), &corrupt, &nlines);
            snap = ctx.refs();
            // Actions a crash or a forced quit stopped half-way: their lock
            // file's process is gone (one still held belongs to a running
            // Notepatra, another window).
            const QDir rdir(QDir(gitDir).filePath(QStringLiteral("notepatra/running")));
            for (const QString &n : rdir.entryList({QStringLiteral("*.json")}, QDir::Files)) {
                const QString id = n.left(n.size() - 5);
                QLockFile lf(rdir.filePath(id + QStringLiteral(".lock")));
                lf.setStaleLockTime(0);
                if (!lf.tryLock(0))
                    continue;
                QFile nf(rdir.filePath(n));
                QJsonObject note;
                if (nf.open(QIODevice::ReadOnly))
                    note = QJsonDocument::fromJson(nf.readAll()).object();
                nf.close();
                QFile::remove(rdir.filePath(n));
                lf.unlock();
                if (!note.isEmpty())
                    interrupted.append(note);
            }
            if (!interrupted.isEmpty()) {
                QStringList left;
                const QString st = ctx.state();
                if (!st.isEmpty())
                    left << ctx.busyReason();
                for (const char *lock : {"index.lock", "HEAD.lock"})
                    if (QFileInfo::exists(QDir(gitDir).filePath(QLatin1String(lock))))
                        left << tr("git's lock file %1 is still there. If no git program is "
                                   "running, delete it, then go on.")
                                    .arg(QDir::toNativeSeparators(
                                        QDir(gitDir).filePath(QLatin1String(lock))));
                leftOver = left.join(QLatin1Char(' '));
            }
        }
        QMetaObject::invokeMethod(
            this,
            [this, err, root, gitDir, entries, corrupt, nlines, snap, interrupted, leftOver]() {
                m_openDone = true;
                m_open = err.isEmpty();
                m_openError = err;
                m_root = root;
                m_gitDir = gitDir;
                if (m_open) {
                    m_log.setFile(GitActivityLog::pathForGitDir(gitDir));
                    m_log.setEntries(entries, corrupt, nlines);
                    m_lastRefs = snap;
                    for (const QJsonObject &note : interrupted) {
                        const QString title = note.value(QLatin1String("title")).toString();
                        recordExternal(
                            note.value(QLatin1String("action")).toString(), GitSource::Button,
                            GitRefSnapshot::fromJson(
                                note.value(QLatin1String("before")).toObject()),
                            snap, -1,
                            (tr("Notepatra stopped while this was running (it was closed or "
                                "crashed).") +
                             (leftOver.isEmpty() ? QString() : QLatin1Char(' ') + leftOver))
                                .trimmed(),
                            title.isEmpty() ? note.value(QLatin1String("action")).toString()
                                            : title);
                    }
                }
                emit opened(m_open, err);
                const auto waiters = m_openWaiters;
                m_openWaiters.clear();
                for (const auto &w : waiters)
                    w(m_open, err);
            },
            Qt::QueuedConnection);
    });
}

GitEngine::~GitEngine() {
    m_core->cancelled.storeRelease(1);
    m_pool->clear();
    m_pool->waitForDone();
    delete m_pool;
}

void GitEngine::whenOpen(std::function<void(bool, const QString &)> done) {
    if (m_openDone) {
        done(m_open, m_openError);
        return;
    }
    m_openWaiters.append(std::move(done));
}

void GitEngine::enqueue(std::function<void()> job) {
    m_pending.ref();
    m_pool->start(new FnRunnable([this, job]() {
        m_core->cancelJob.storeRelease(0);
        job();
        m_pending.deref();
    }));
}

template <typename T>
void GitEngine::runQuery(std::function<T(GitJobContext &)> work,
                         std::function<void(const T &)> done) {
    auto core = m_core;
    enqueue([this, core, work, done]() {
        GitJobContext ctx(this, core);
        const T value = work(ctx);
        QMetaObject::invokeMethod(
            this,
            [value, done]() {
                if (done)
                    done(value);
            },
            Qt::QueuedConnection);
    });
}

void GitEngine::runAction(const QString &action, const QString &title, GitSource src, Body body,
                          Done done, bool needsRepo) {
    auto core = m_core;
    enqueue([this, core, action, title, src, body, done, needsRepo]() {
        GitJobContext ctx(this, core);
        GitOutcome o;
        o.entry.id = GitActivityLog::newId();
        o.entry.time = QDateTime::currentDateTimeUtc();
        o.entry.action = action;
        o.entry.title = redactCredentials(title);
        o.entry.source = src;
        GitRefSnapshot after;
        std::shared_ptr<QLockFile> running;
        QString runningNote;
        if (needsRepo && !core->open) {
            fail(o, QLatin1String(GitErrorKind::NotARepo),
                 tr("This folder isn't a git repository."));
        } else {
            ctx.started(redactCredentials(title));
            if (needsRepo)
                ctx.before = ctx.refs();
            // A note of the action while it runs, held by a lock file with
            // this process's id: when Notepatra is killed or crashes half-way,
            // the next start finds it and says what was interrupted.
            if (needsRepo && core->open) {
                const QDir dir(QDir(ctx.gitDir()).filePath(QStringLiteral("notepatra/running")));
                if (QDir().mkpath(dir.path())) {
                    running = std::make_shared<QLockFile>(
                        dir.filePath(o.entry.id + QStringLiteral(".lock")));
                    running->setStaleLockTime(0);
                    if (running->tryLock(0)) {
                        runningNote = dir.filePath(o.entry.id + QStringLiteral(".json"));
                        const QJsonObject note{
                            {QStringLiteral("id"), o.entry.id},
                            {QStringLiteral("action"), action},
                            {QStringLiteral("title"), title},
                            {QStringLiteral("time"), o.entry.time.toString(Qt::ISODateWithMs)},
                            {QStringLiteral("before"), ctx.before.toJson()}};
                        if (!NpAtomic::writeFileNoFollow(
                                runningNote, QJsonDocument(note).toJson(QJsonDocument::Compact),
                                nullptr))
                            runningNote.clear();
                    } else {
                        running.reset();
                    }
                }
            }
            // Files the user deleted without staging: these actions write
            // back the ones they change, and Undo must delete them again.
            static const QSet<QString> rewrites{
                QStringLiteral("merge"),        QStringLiteral("pull"),
                QStringLiteral("cherry_pick"),  QStringLiteral("revert"),
                QStringLiteral("checkout"),     QStringLiteral("branch_create"),
                QStringLiteral("branch_track"), QStringLiteral("rewrite"),
                QStringLiteral("continue")};
            const QStringList missing = needsRepo && core->open && rewrites.contains(action)
                                            ? ctx.missingFiles()
                                            : QStringList();
            // A git in a terminal holding the index or a ref lock makes git
            // fail half-way (a reset moves the files, then can't move the
            // branch): wait for it instead. And nothing moves HEAD or a
            // branch under a merge, rebase, cherry-pick, revert, am or bisect.
            // (Branch create/track with a switch and Undo check in the body.)
            static const QSet<QString> writesIndex{
                QStringLiteral("stage"),       QStringLiteral("stage_all"),
                QStringLiteral("unstage"),     QStringLiteral("unstage_all"),
                QStringLiteral("discard"),     QStringLiteral("discard_all"),
                QStringLiteral("reset"),       QStringLiteral("commit"),
                QStringLiteral("amend"),       QStringLiteral("restore_version"),
                QStringLiteral("checkout"),    QStringLiteral("stash_push"),
                QStringLiteral("stash_pop"),   QStringLiteral("stash_apply"),
                QStringLiteral("merge"),       QStringLiteral("pull"),
                QStringLiteral("cherry_pick"), QStringLiteral("revert"),
                QStringLiteral("resolve"),     QStringLiteral("mark_resolved"),
                QStringLiteral("continue"),    QStringLiteral("abort"),
                QStringLiteral("rewrite")};
            static const QSet<QString> movesHead{
                QStringLiteral("checkout"),        QStringLiteral("reset"),
                QStringLiteral("restore_version"), QStringLiteral("discard_all"),
                QStringLiteral("merge"),           QStringLiteral("pull"),
                QStringLiteral("cherry_pick"),     QStringLiteral("revert"),
                QStringLiteral("rewrite"),         QStringLiteral("stash_pop"),
                QStringLiteral("stash_apply")};
            const bool refused = needsRepo && core->open && writesIndex.contains(action) &&
                                 refuseWhenBusy(ctx, o, movesHead.contains(action));
            if (!refused) {
                o.ok = true;
                body(ctx, o);
                // Failed while another git holds a lock (it took it between
                // two of the steps): say so first, whatever the step said.
                const QString lock = o.ok || o.errorKind != QLatin1String(GitErrorKind::Failed)
                                         ? QString()
                                         : ctx.heldLock();
                if (!lock.isEmpty()) {
                    o.errorKind = QLatin1String(GitErrorKind::InProgress);
                    o.message = lockMessage(lock) + QStringLiteral("\n\n") + o.message;
                }
                if (!o.ok && action == QLatin1String("undo") &&
                    o.errorKind == QLatin1String(GitErrorKind::InProgress) &&
                    !ctx.heldLock().isEmpty())
                    o.message +=
                        QLatin1Char('\n') + tr("Once it is done, Undo again finishes the job.");
                if (!ctx.hookWarnings.isEmpty()) {
                    const QString w =
                        tr("Your post-checkout hook reported a problem afterwards (what was "
                           "done stands): %1")
                            .arg(ctx.hookWarnings.last());
                    o.entry.explanation +=
                        (o.entry.explanation.isEmpty() ? QString() : QStringLiteral("\n\n")) + w;
                    if (!o.message.isEmpty())
                        o.message += QStringLiteral("\n\n") + w;
                    o.data[QStringLiteral("hook_warning")] = ctx.hookWarnings.last();
                    if (!o.entry.data.isEmpty())
                        o.entry.data[QStringLiteral("hook_warning")] = ctx.hookWarnings.last();
                }
            }
            if (!missing.isEmpty() && !o.entry.undoKind.isEmpty()) {
                QJsonArray back = o.entry.undoData.value(QLatin1String("deleted_before")).toArray();
                QSet<QString> seen;
                for (const QJsonValue &v : back)
                    seen.insert(v.toString());
                const QDir top(ctx.root());
                for (const QString &p : missing) {
                    const QFileInfo fi(top.filePath(p));
                    if ((fi.exists() || fi.isSymLink()) && !seen.contains(p)) {
                        seen.insert(p);
                        back.append(p);
                    }
                }
                if (!back.isEmpty())
                    o.entry.undoData[QStringLiteral("deleted_before")] = back;
            }
            if (o.entry.data.isEmpty())
                o.entry.data = o.data;
            if (needsRepo)
                after = ctx.refs();
        }
        o.entry.ok = o.ok;
        o.entry.error = o.ok ? QString() : o.message;
        o.entry.errorKind = o.errorKind;
        o.entry.commands = ctx.commands;
        if (needsRepo && ctx.before.valid && after.valid) {
            o.entry.headBefore = ctx.before.head;
            o.entry.headAfter = after.head;
            o.entry.refChanges = ctx.before.diff(after);
        }
        if (o.entry.undoKind.isEmpty() && o.entry.undoUnavailable.isEmpty())
            o.entry.undoUnavailable = o.ok ? tr("Nothing changed, so there is nothing to undo.")
                                           : tr("The action failed, so there is nothing to undo.");
        if (o.ok && o.message.isEmpty())
            o.message = o.entry.explanation;
        scrubSecrets(o);
        const QString undoes = o.entry.undoes;
        QMetaObject::invokeMethod(
            this,
            [this, o, after, done, undoes, running, runningNote]() {
                finishAction(o, after, done, undoes);
                // Logged (or not worth logging): no longer running.
                if (!runningNote.isEmpty())
                    QFile::remove(runningNote);
                if (running)
                    running->unlock();
            },
            Qt::QueuedConnection);
    });
}

void GitEngine::finishAction(GitOutcome o, const GitRefSnapshot &after, Done done,
                             const QString &undoneId) {
    // Logged when it ran a command; validation refusals are not. A
    // successful undo always is, so it can't be done twice.
    if (!o.entry.commands.isEmpty() || (o.ok && !undoneId.isEmpty())) {
        o.entryId = o.entry.id;
        if (o.entry.action == QLatin1String("clone") || o.entry.action == QLatin1String("init")) {
            if (o.ok) {
                GitActivityLog other(GitActivityLog::pathForGitDir(
                    o.data.value(QLatin1String("git_dir")).toString()));
                other.load();
                other.append(o.entry);
            }
        } else {
            m_log.append(o.entry);
            if (o.ok && !undoneId.isEmpty())
                m_log.markUndone(undoneId, o.entry.id);
            const QStringList dropped = m_log.takeDroppedIds();
            if (!dropped.isEmpty()) {
                auto core = m_core;
                enqueue([this, core, dropped]() {
                    GitJobContext ctx(this, core);
                    for (const QString &id : dropped) {
                        const GitRunResult r = ctx.git(
                            {QStringLiteral("for-each-ref"), QStringLiteral("--format=%(refname)"),
                             QStringLiteral("refs/notepatra/undo/%1/").arg(id)});
                        for (const QString &ref : lines(r.out))
                            ctx.git({QStringLiteral("update-ref"), QStringLiteral("-d"), ref});
                    }
                });
            }
        }
        emit activityChanged();
    } else {
        o.entry = GitActivityEntry();
    }
    if (after.valid) {
        const bool moved =
            !m_lastRefs.valid || m_lastRefs.head != after.head || !m_lastRefs.diff(after).isEmpty();
        m_lastRefs = after;
        if (moved)
            emit refsChanged();
    }
    emit actionFinished(o);
    if (done)
        done(o);
}

void GitEngine::cancelRunning() {
    m_core->cancelJob.storeRelease(1);
}

QString GitEngine::describeUndo(const QString &entryId) const {
    const GitActivityEntry *e = m_log.find(entryId);
    if (!e)
        return tr("That activity entry no longer exists.");
    if (e->undone)
        return tr("This was already undone.");
    if (e->undoKind.isEmpty())
        return e->undoUnavailable;
    return e->undoData.value(QLatin1String("describe")).toString();
}

// ── Queries ────────────────────────────────────────────────────────────

void GitEngine::status(std::function<void(const GitStatus &)> done) {
    runQuery<GitStatus>(
        [](GitJobContext &ctx) {
            if (ctx.root().isEmpty()) {
                GitStatus s;
                s.error = tr("This folder isn't a git repository.");
                return s;
            }
            return ctx.status();
        },
        done);
}

void GitEngine::log(const GitLogQuery &q, std::function<void(const GitLogPage &)> done) {
    runQuery<GitLogPage>(
        [q](GitJobContext &ctx) {
            GitLogPage page;
            if (ctx.root().isEmpty()) {
                page.error = tr("This folder isn't a git repository.");
                return page;
            }
            if (ctx.revParse(QStringLiteral("HEAD")).isEmpty() && !q.allRefs)
                return page;
            QStringList args{QStringLiteral("log"),
                             QStringLiteral("--topo-order"),
                             QStringLiteral("--decorate-refs-exclude=refs/notepatra/*"),
                             QStringLiteral("--decorate-refs-exclude=refs/stash"),
                             QStringLiteral("--format=%H%x1f%P%x1f%an%x1f%ae%x1f%at%x1f%ct%x1f%D"
                                            "%x1f%s%x1e"),
                             QStringLiteral("--skip=%1").arg(qMax(0, q.skip)),
                             QStringLiteral("--max-count=%1").arg(qMax(1, q.limit) + 1)};
            if (q.allRefs) {
                args << QStringLiteral("--branches") << QStringLiteral("--tags")
                     << QStringLiteral("--remotes");
                if (!ctx.revParse(QStringLiteral("HEAD")).isEmpty())
                    args << QStringLiteral("HEAD");
            } else {
                args << QStringLiteral("--end-of-options")
                     << (q.ref.isEmpty() ? QStringLiteral("HEAD") : q.ref);
            }
            GitRunOptions o;
            o.literal = true;
            if (!q.path.isEmpty())
                args << QStringLiteral("--") << q.path;
            const GitRunResult r = ctx.git(args, o);
            if (!r.ok) {
                // A repository with no commits has no history yet.
                if (!r.text().contains(QLatin1String("does not have any commits")))
                    page.error = r.text();
                return page;
            }
            for (const QByteArray &rec : r.out.split('\x1e')) {
                const QString t = QString::fromUtf8(rec).trimmed();
                if (t.isEmpty())
                    continue;
                const QStringList f = t.split(QChar(0x1f));
                if (f.size() < 8)
                    continue;
                GitCommitInfo c;
                c.oid = f.at(0);
                c.parents = f.at(1).split(QLatin1Char(' '), Qt::SkipEmptyParts);
                c.authorName = f.at(2);
                c.authorEmail = f.at(3);
                c.authorTime = fromUnix(f.at(4));
                c.commitTime = fromUnix(f.at(5));
                c.refs = f.at(6).split(QStringLiteral(", "), Qt::SkipEmptyParts);
                c.subject = f.mid(7).join(QChar(0x1f));
                page.commits.append(c);
            }
            if (page.commits.size() > qMax(1, q.limit)) {
                page.hasMore = true;
                page.commits.resize(qMax(1, q.limit));
            }
            return page;
        },
        done);
}

void GitEngine::branches(
    std::function<void(const QVector<GitBranchInfo> &, const QString &)> done) {
    using R = QPair<QVector<GitBranchInfo>, QString>;
    runQuery<R>(
        [](GitJobContext &ctx) {
            R res;
            const GitRunResult r =
                ctx.git({QStringLiteral("for-each-ref"),
                         QStringLiteral("--format=%(refname)%1f%(objectname)%1f%(HEAD)%1f"
                                        "%(upstream:short)%1f%(upstream:track,nobracket)%1f"
                                        "%(committerdate:unix)%1f%(contents:subject)"),
                         QStringLiteral("refs/heads/"), QStringLiteral("refs/remotes/")});
            if (!r.ok) {
                res.second = r.text();
                return res;
            }
            for (const QString &line : lines(r.out)) {
                const QStringList f = line.split(QChar(0x1f));
                if (f.size() < 7)
                    continue;
                GitBranchInfo b;
                b.fullRef = f.at(0);
                if (b.fullRef.endsWith(QLatin1String("/HEAD")))
                    continue;
                b.isRemote = b.fullRef.startsWith(QLatin1String("refs/remotes/"));
                b.name = b.fullRef.mid(b.isRemote ? 13 : 11);
                if (b.isRemote)
                    b.remote = b.name.section(QLatin1Char('/'), 0, 0);
                b.oid = f.at(1);
                b.isHead = f.at(2) == QLatin1String("*");
                b.upstream = f.at(3);
                const QString track = f.at(4);
                b.upstreamGone = track == QLatin1String("gone");
                const QRegularExpressionMatch a =
                    QRegularExpression(QStringLiteral("ahead (\\d+)")).match(track);
                const QRegularExpressionMatch bh =
                    QRegularExpression(QStringLiteral("behind (\\d+)")).match(track);
                if (a.hasMatch())
                    b.ahead = a.captured(1).toInt();
                if (bh.hasMatch())
                    b.behind = bh.captured(1).toInt();
                b.date = fromUnix(f.at(5));
                b.subject = f.mid(6).join(QChar(0x1f));
                res.first.append(b);
            }
            return res;
        },
        [done](const R &r) { done(r.first, r.second); });
}

void GitEngine::remotes(std::function<void(const QVector<GitRemoteInfo> &, const QString &)> done) {
    using R = QPair<QVector<GitRemoteInfo>, QString>;
    runQuery<R>(
        [](GitJobContext &ctx) {
            R res;
            const GitRunResult r = ctx.git({QStringLiteral("remote"), QStringLiteral("-v")});
            if (!r.ok) {
                res.second = r.text();
                return res;
            }
            QMap<QString, GitRemoteInfo> byName;
            QStringList order;
            for (const QString &line : lines(r.out)) {
                const int tab = line.indexOf(QLatin1Char('\t'));
                if (tab <= 0)
                    continue;
                const QString name = line.left(tab);
                QString rest = line.mid(tab + 1);
                const bool isPush = rest.endsWith(QLatin1String(" (push)"));
                rest = rest.left(rest.lastIndexOf(QLatin1Char(' ')));
                if (!byName.contains(name))
                    order << name;
                GitRemoteInfo &info = byName[name];
                info.name = name;
                (isPush ? info.pushUrl : info.fetchUrl) = rest;
            }
            for (const QString &n : order)
                res.first.append(byName.value(n));
            return res;
        },
        [done](const R &r) { done(r.first, r.second); });
}

void GitEngine::stashes(std::function<void(const QVector<GitStashInfo> &, const QString &)> done) {
    using R = QPair<QVector<GitStashInfo>, QString>;
    runQuery<R>(
        [](GitJobContext &ctx) {
            R res;
            const GitRunResult r = ctx.git({QStringLiteral("stash"), QStringLiteral("list"),
                                            QStringLiteral("--format=%H%x1f%gs")});
            if (!r.ok) {
                res.second = r.text();
                return res;
            }
            int i = 0;
            for (const QString &line : lines(r.out)) {
                const QStringList f = line.split(QChar(0x1f));
                res.first.append(GitStashInfo{i++, f.value(0), f.mid(1).join(QChar(0x1f))});
            }
            return res;
        },
        [done](const R &r) { done(r.first, r.second); });
}

void GitEngine::tags(std::function<void(const QVector<GitTagInfo> &, const QString &)> done) {
    using R = QPair<QVector<GitTagInfo>, QString>;
    runQuery<R>(
        [](GitJobContext &ctx) {
            R res;
            const GitRunResult r = ctx.git(
                {QStringLiteral("for-each-ref"),
                 QStringLiteral("--format=%(refname:strip=2)%1f%(objectname)%1f%(objecttype)%1f"
                                "%(*objectname)%1f%(contents:subject)"),
                 QStringLiteral("refs/tags/")});
            if (!r.ok) {
                res.second = r.text();
                return res;
            }
            for (const QString &line : lines(r.out)) {
                const QStringList f = line.split(QChar(0x1f));
                if (f.size() < 5)
                    continue;
                GitTagInfo t;
                t.name = f.at(0);
                t.oid = f.at(1);
                t.annotated = f.at(2) == QLatin1String("tag");
                t.target = t.annotated ? f.at(3) : f.at(1);
                t.subject = f.mid(4).join(QChar(0x1f));
                res.first.append(t);
            }
            return res;
        },
        [done](const R &r) { done(r.first, r.second); });
}

void GitEngine::identity(std::function<void(const GitIdentity &, const QString &)> done) {
    using R = QPair<GitIdentity, QString>;
    runQuery<R>(
        [](GitJobContext &ctx) {
            R res;
            if (!ctx.root().isEmpty()) {
                const QStringList n = ctx.configGetAll(QStringLiteral("user.name"), false);
                const QStringList e = ctx.configGetAll(QStringLiteral("user.email"), false);
                if (!n.isEmpty() || !e.isEmpty()) {
                    res.first = GitIdentity{n.value(0), e.value(0), QStringLiteral("local")};
                    return res;
                }
            }
            res.first.name = ctx.configGet(QStringLiteral("user.name"), true);
            res.first.email = ctx.configGet(QStringLiteral("user.email"), true);
            res.first.scope = QStringLiteral("global");
            return res;
        },
        [done](const R &r) { done(r.first, r.second); });
}

void GitEngine::snapshotRefs(std::function<void(const GitRefSnapshot &)> done) {
    runQuery<GitRefSnapshot>([](GitJobContext &ctx) { return ctx.refs(); }, done);
}

void GitEngine::testRemote(const QString &urlOrRemote, Done done, const QString &sshKey,
                           bool forClone, const GitHttpAuth &httpAuth) {
    auto auth = std::make_shared<GitHttpAuth>(httpAuth);
    runQuery<GitOutcome>(
        [urlOrRemote, sshKey, forClone, auth](GitJobContext &ctx) {
            GitOutcome o;
            ctx.setTitle(tr("Test the connection"));
            if (!safeArg(urlOrRemote)) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("Enter a server address."));
                auth->secret.fill('\0');
                return o;
            }
            // A probe: a hard limit on the whole call, not on silence.
            constexpr int kProbeMs = 15000;
            GitRunOptions opt;
            opt.network = true;
            opt.timeoutMs = kProbeMs;
            opt.httpUrl = urlOrRemote;
            opt.httpAuth = *auth;
            if (!sshKey.isEmpty())
                opt.sshCommand = GitSsh::commandWithKey(
                    ctx.configGet(QStringLiteral("core.sshCommand"), forClone), sshKey);
            const GitRunResult r =
                ctx.git({QStringLiteral("ls-remote"), QStringLiteral("--heads"), urlOrRemote}, opt);
            opt.httpAuth.secret.fill('\0');
            auth->secret.fill('\0');
            if (r.timedOut) {
                fail(o, QLatin1String(GitErrorKind::Timeout),
                     tr("The server didn't answer within %n second(s). Check the address and "
                        "your network, then try again.",
                        nullptr, kProbeMs / 1000));
                return o;
            }
            if (!r.ok) {
                classify(r, tr("Connection test"), o);
                return o;
            }
            o.ok = true;
            o.data[QStringLiteral("branches")] = lines(r.out).size();
            o.message =
                tr("Connected. The server has %n branch(es).", nullptr, lines(r.out).size());
            return o;
        },
        done);
}

void GitEngine::commitDetails(const QString &oid,
                              std::function<void(const GitCommitDetails &)> done) {
    runQuery<GitCommitDetails>(
        [oid](GitJobContext &ctx) {
            GitCommitDetails d;
            if (ctx.root().isEmpty()) {
                d.error = tr("This folder isn't a git repository.");
                return d;
            }
            const QString full =
                safeArg(oid) ? ctx.revParse(oid + QStringLiteral("^{commit}")) : QString();
            if (full.isEmpty()) {
                d.error = tr("Unknown commit %1.").arg(oid);
                return d;
            }
            d.oid = full;
            const GitRunResult info =
                ctx.git({QStringLiteral("log"), QStringLiteral("-1"),
                         QStringLiteral("--format=%P%x1f%an%x1f%ae%x1f%at%x1f%B"), full});
            const QStringList f = QString::fromUtf8(info.out).split(QChar(0x1f));
            if (f.size() >= 5) {
                d.parents = f.at(0).split(QLatin1Char(' '), Qt::SkipEmptyParts);
                d.authorName = f.at(1);
                d.authorEmail = f.at(2);
                d.authorTime = fromUnix(f.at(3));
                d.message = f.mid(4).join(QChar(0x1f)).trimmed();
            }
            // Against the first parent (merges too); the root against nothing.
            QStringList range;
            if (d.parents.isEmpty())
                range << QStringLiteral("diff-tree") << QStringLiteral("--root")
                      << QStringLiteral("-r") << QStringLiteral("--no-commit-id") << full;
            else
                range << QStringLiteral("diff") << d.parents.first() << full;
            GitRunOptions lit;
            lit.literal = true;
            const GitRunResult ns = ctx.git(
                range + QStringList{QStringLiteral("-z"), QStringLiteral("-M"),
                                    QStringLiteral("--name-status")},
                lit);
            const GitRunResult num = ctx.git(
                range + QStringList{QStringLiteral("-z"), QStringLiteral("-M"),
                                    QStringLiteral("--numstat")},
                lit);
            if (!ns.ok) {
                d.error = ns.text();
                return d;
            }
            // name-status -z: "R100\0old\0new\0" or "M\0path\0".
            const QList<QByteArray> parts = ns.out.split('\0');
            for (int i = 0; i < parts.size(); ++i) {
                const QByteArray code = parts.at(i);
                if (code.isEmpty())
                    continue;
                GitFileChange c;
                c.status = QLatin1Char(code.at(0));
                if ((c.status == QLatin1Char('R') || c.status == QLatin1Char('C')) &&
                    i + 2 < parts.size()) {
                    c.origPath = QString::fromUtf8(parts.at(i + 1));
                    c.path = QString::fromUtf8(parts.at(i + 2));
                    i += 2;
                } else if (i + 1 < parts.size()) {
                    c.path = QString::fromUtf8(parts.at(i + 1));
                    i += 1;
                }
                d.files.append(c);
            }
            // numstat -z: "a\tb\tpath\0" or "a\tb\t\0old\0new\0" for renames.
            const QList<QByteArray> nparts = num.out.split('\0');
            int fileIdx = 0;
            for (int i = 0; i < nparts.size() && fileIdx < d.files.size(); ++i) {
                const QByteArray rec = nparts.at(i);
                if (rec.isEmpty())
                    continue;
                const QList<QByteArray> cols = rec.split('\t');
                if (cols.size() < 3)
                    continue;
                GitFileChange &c = d.files[fileIdx++];
                c.binary = cols.at(0) == "-";
                c.added = cols.at(0).toInt();
                c.removed = cols.at(1).toInt();
                if (cols.at(2).isEmpty())
                    i += 2; // rename: the two paths follow
            }
            return d;
        },
        done);
}

void GitEngine::fileAt(const QString &rev, const QString &path,
                       std::function<void(const QByteArray &, const QString &)> done) {
    using R = QPair<QByteArray, QString>;
    runQuery<R>(
        [rev, path](GitJobContext &ctx) {
            R res;
            if (ctx.root().isEmpty()) {
                res.second = tr("This folder isn't a git repository.");
                return res;
            }
            const QString clean = QDir::cleanPath(QDir::fromNativeSeparators(path));
            if (clean.isEmpty() || clean.startsWith(QLatin1String("../")) || clean == QLatin1String("..") ||
                QDir::isAbsolutePath(clean)) {
                res.second = tr("Choose a file inside the repository.");
                return res;
            }
            if (rev.isEmpty()) {
                QFile f(QDir(ctx.root()).filePath(clean));
                if (!f.exists()) {
                    res.second = tr("%1 doesn't exist in your files.").arg(clean);
                    return res;
                }
                if (f.size() > kSnapshotMaxFile) {
                    res.second = tr("%1 is too big to show here.").arg(clean);
                    return res;
                }
                if (!f.open(QIODevice::ReadOnly)) {
                    res.second = f.errorString();
                    return res;
                }
                res.first = f.readAll();
                return res;
            }
            if (rev.startsWith(QLatin1Char('-'))) {
                res.second = tr("Unknown revision %1.").arg(rev);
                return res;
            }
            const QString spec = (rev == QLatin1String(":") ? QStringLiteral(":0") : rev) +
                                 QLatin1Char(':') + clean;
            const GitRunResult sz = ctx.git({QStringLiteral("cat-file"), QStringLiteral("-s"), spec});
            if (!sz.ok) {
                res.second = tr("%1 isn't in that version.").arg(clean);
                return res;
            }
            if (sz.outText().trimmed().toLongLong() > kSnapshotMaxFile) {
                res.second = tr("%1 is too big to show here.").arg(clean);
                return res;
            }
            const GitRunResult r =
                ctx.git({QStringLiteral("cat-file"), QStringLiteral("blob"), spec});
            if (!r.ok)
                res.second = r.text();
            else
                res.first = r.out;
            return res;
        },
        [done](const R &r) { done(r.first, r.second); });
}

// ── Branches ───────────────────────────────────────────────────────────

void GitEngine::checkout(const QString &target, bool discardLocalChanges, GitSource src,
                         Done done) {
    runAction(
        QStringLiteral("checkout"), tr("Switch to %1 (checkout)").arg(target), src,
        [target, discardLocalChanges](GitJobContext &ctx, GitOutcome &o) {
            if (!safeArg(target) || ctx.revParse(target + QStringLiteral("^{commit}")).isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotFound),
                     tr("There is no branch, tag or commit named \"%1\".").arg(target));
                return;
            }
            const bool isBranch = !ctx.revParse(QStringLiteral("refs/heads/") + target).isEmpty();
            GitWorkSnapshot snap;
            if (discardLocalChanges && ctx.hasLocalChanges())
                snap = ctx.snapshot(o.entry.id, QStringLiteral("snapshot"), {}, nullptr, true);
            // Local changes on a path the target has differently either stop
            // the switch or are taken in by it (they equal the target's
            // version, so the file is "unchanged" there); switching back
            // then drops them (a new file is deleted). A copy of just those
            // paths lets Undo put them back.
            GitWorkSnapshot carried;
            QStringList carriedPaths;
            const QString from = ctx.before.head.oid;
            if (!discardLocalChanges && !from.isEmpty()) {
                GitRunOptions lit;
                lit.literal = true;
                const QStringList differ =
                    nulSplit(ctx.git({QStringLiteral("diff"), QStringLiteral("--name-only"),
                                      QStringLiteral("-z"), QStringLiteral("--no-renames"), from,
                                      ctx.revParse(target + QStringLiteral("^{commit}")),
                                      QStringLiteral("--")},
                                     lit)
                                 .out);
                if (!differ.isEmpty()) {
                    const QSet<QString> d(differ.begin(), differ.end());
                    for (const GitStatusEntry &e : ctx.status().entries)
                        if (!e.ignored && d.contains(e.path))
                            carriedPaths << e.path;
                }
                if (!carriedPaths.isEmpty())
                    carried = ctx.snapshot(o.entry.id, QStringLiteral("carried"), carriedPaths,
                                           nullptr, true);
            }
            QStringList args{QStringLiteral("checkout"), QStringLiteral("-q")};
            if (discardLocalChanges)
                args << QStringLiteral("-f");
            if (!isBranch)
                args << QStringLiteral("--detach");
            args << target << QStringLiteral("--");
            const GitRunResult r = ctx.act(args);
            if (!r.ok) {
                classify(r, tr("Switching to %1").arg(target), o);
                return;
            }
            o.entry.explanation =
                isBranch ? tr("You're now on branch %1. Your files show that branch's version.")
                               .arg(target)
                         : tr("You're now looking at %1 directly (no branch). Create a branch "
                              "here if you want to keep new commits.")
                               .arg(target);
            const GitHeadState prev = ctx.before.head;
            o.entry.undoKind = QStringLiteral("checkout");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("to_ref"), prev.ref},
                {QStringLiteral("to_oid"), prev.oid},
                {QStringLiteral("snapshot"), snap.toJson()},
                {QStringLiteral("carried"), carried.toJson()},
                {QStringLiteral("carried_paths"), QJsonArray::fromStringList(carriedPaths)},
                {QStringLiteral("describe"),
                 tr("Switch back to %1.")
                     .arg(prev.branch().isEmpty() ? shortOid(prev.oid) : prev.branch())}};
        },
        done);
}

void GitEngine::createBranch(const QString &name, const QString &startPoint, bool switchTo,
                             GitSource src, Done done) {
    runAction(
        QStringLiteral("branch_create"), tr("Create branch %1").arg(name), src,
        [name, startPoint, switchTo](GitJobContext &ctx, GitOutcome &o) {
            if (!safeArg(name) ||
                !ctx.git({QStringLiteral("check-ref-format"), QStringLiteral("--branch"), name})
                     .ok) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("\"%1\" can't be a branch name. Use letters, numbers, - and /, "
                        "without spaces.")
                         .arg(name));
                return;
            }
            if (!ctx.revParse(QStringLiteral("refs/heads/") + name).isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("A branch named %1 already exists.").arg(name));
                return;
            }
            if (!startPoint.isEmpty() && !safeArg(startPoint)) {
                fail(o, QLatin1String(GitErrorKind::NotFound), tr("Unknown starting point."));
                return;
            }
            if (switchTo && refuseWhenBusy(ctx, o, true))
                return;
            QStringList args = switchTo
                                   ? QStringList{QStringLiteral("checkout"), QStringLiteral("-q"),
                                                 QStringLiteral("-b"), name}
                                   : QStringList{QStringLiteral("branch"), name};
            if (!startPoint.isEmpty())
                args << startPoint;
            const GitRunResult r = ctx.act(args);
            if (!r.ok) {
                classify(r, tr("Creating branch %1").arg(name), o);
                return;
            }
            const QString oid = ctx.revParse(QStringLiteral("refs/heads/") + name);
            o.data[QStringLiteral("oid")] = oid;
            o.entry.explanation =
                switchTo
                    ? tr("Made a new branch %1 and switched to it. New commits go there.").arg(name)
                    : tr("Made a new branch %1 at %2.").arg(name, shortOid(oid));
            o.entry.undoKind = QStringLiteral("branch_create");
            o.entry.undoData =
                QJsonObject{{QStringLiteral("name"), name},
                            {QStringLiteral("oid"), oid},
                            {QStringLiteral("switched"), switchTo},
                            {QStringLiteral("prev_ref"), ctx.before.head.ref},
                            {QStringLiteral("prev_oid"), ctx.before.head.oid},
                            {QStringLiteral("describe"), tr("Delete branch %1 again.").arg(name)}};
        },
        done);
}

void GitEngine::renameBranch(const QString &from, const QString &to, GitSource src, Done done) {
    runAction(
        QStringLiteral("branch_rename"), tr("Rename branch %1 to %2").arg(from, to), src,
        [from, to](GitJobContext &ctx, GitOutcome &o) {
            if (!safeArg(from) || !safeArg(to) ||
                !ctx.git({QStringLiteral("check-ref-format"), QStringLiteral("--branch"), to}).ok) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("\"%1\" can't be a branch name.").arg(to));
                return;
            }
            const GitRunResult r =
                ctx.act({QStringLiteral("branch"), QStringLiteral("-m"), from, to});
            if (!r.ok) {
                classify(r, tr("Renaming branch %1").arg(from), o);
                return;
            }
            o.entry.explanation = tr("Branch %1 is now called %2.").arg(from, to);
            o.entry.undoKind = QStringLiteral("branch_rename");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("from"), from},
                {QStringLiteral("to"), to},
                {QStringLiteral("describe"), tr("Rename %1 back to %2.").arg(to, from)}};
        },
        done);
}

void GitEngine::deleteBranch(const QString &name, bool force, GitSource src, Done done) {
    runAction(
        QStringLiteral("branch_delete"), tr("Delete branch %1").arg(name), src,
        [name, force](GitJobContext &ctx, GitOutcome &o) {
            const QString oid =
                safeArg(name) ? ctx.revParse(QStringLiteral("refs/heads/") + name) : QString();
            if (oid.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotFound),
                     tr("There is no local branch named %1.").arg(name));
                return;
            }
            const QString remote = ctx.configGet(QStringLiteral("branch.%1.remote").arg(name));
            const QString merge = ctx.configGet(QStringLiteral("branch.%1.merge").arg(name));
            ctx.protect(o.entry.id, QStringLiteral("branch"), oid);
            const GitRunResult r =
                ctx.act({QStringLiteral("branch"),
                         force ? QStringLiteral("-D") : QStringLiteral("-d"), name});
            if (!r.ok) {
                if (r.text().contains(QLatin1String("not fully merged"))) {
                    fail(o, QLatin1String(GitErrorKind::NeedsConfirm),
                         tr("Branch %1 has commits that no other branch has. Delete it anyway? "
                            "(Undo can bring it back.)")
                             .arg(name));
                    return;
                }
                classify(r, tr("Deleting branch %1").arg(name), o);
                return;
            }
            o.entry.explanation =
                tr("Deleted branch %1 (it was at %2). Its commits are kept for Undo.")
                    .arg(name, shortOid(oid));
            o.entry.undoKind = QStringLiteral("branch_delete");
            o.entry.undoData =
                QJsonObject{{QStringLiteral("name"), name},
                            {QStringLiteral("oid"), oid},
                            {QStringLiteral("remote"), remote},
                            {QStringLiteral("merge"), merge},
                            {QStringLiteral("describe"),
                             tr("Bring branch %1 back at %2.").arg(name, shortOid(oid))}};
        },
        done);
}

void GitEngine::trackRemoteBranch(const QString &remoteBranch, const QString &localName,
                                  bool switchTo, GitSource src, Done done) {
    const QString local =
        localName.isEmpty() ? remoteBranch.section(QLatin1Char('/'), 1) : localName;
    runAction(
        QStringLiteral("branch_track"), tr("Track %1 as %2").arg(remoteBranch, local), src,
        [remoteBranch, local, switchTo](GitJobContext &ctx, GitOutcome &o) {
            if (!safeArg(remoteBranch) ||
                ctx.revParse(QStringLiteral("refs/remotes/") + remoteBranch).isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotFound),
                     tr("There is no server branch %1. Fetch first.").arg(remoteBranch));
                return;
            }
            if (!safeArg(local) ||
                !ctx.git({QStringLiteral("check-ref-format"), QStringLiteral("--branch"), local})
                     .ok ||
                !ctx.revParse(QStringLiteral("refs/heads/") + local).isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("Can't use %1 as the local branch name (it is taken or invalid).")
                         .arg(local));
                return;
            }
            if (switchTo && refuseWhenBusy(ctx, o, true))
                return;
            const QStringList args =
                switchTo ? QStringList{QStringLiteral("checkout"),
                                       QStringLiteral("-q"),
                                       QStringLiteral("--track"),
                                       QStringLiteral("-b"),
                                       local,
                                       QStringLiteral("refs/remotes/") + remoteBranch}
                         : QStringList{QStringLiteral("branch"), QStringLiteral("--track"), local,
                                       QStringLiteral("refs/remotes/") + remoteBranch};
            const GitRunResult r = ctx.act(args);
            if (!r.ok) {
                classify(r, tr("Tracking %1").arg(remoteBranch), o);
                return;
            }
            const QString oid = ctx.revParse(QStringLiteral("refs/heads/") + local);
            o.entry.explanation =
                tr("Made local branch %1 that follows %2 on the server.").arg(local, remoteBranch);
            o.entry.undoKind = QStringLiteral("branch_create");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("name"), local},
                {QStringLiteral("oid"), oid},
                {QStringLiteral("switched"), switchTo},
                {QStringLiteral("prev_ref"), ctx.before.head.ref},
                {QStringLiteral("prev_oid"), ctx.before.head.oid},
                {QStringLiteral("describe"), tr("Delete local branch %1 again.").arg(local)}};
        },
        done);
}

namespace {
// Undo data that restores config keys to what they were.
QJsonObject configRestore(GitJobContext &ctx, const QStringList &keys, bool global) {
    QJsonArray items;
    for (const QString &k : keys)
        items.append(QJsonObject{
            {QStringLiteral("key"), k},
            {QStringLiteral("values"), QJsonArray::fromStringList(ctx.configGetAll(k, global))}});
    return QJsonObject{{QStringLiteral("global"), global}, {QStringLiteral("items"), items}};
}
} // namespace

void GitEngine::setUpstream(const QString &branch, const QString &upstream, GitSource src,
                            Done done) {
    runAction(
        QStringLiteral("set_upstream"), tr("Link %1 to %2").arg(branch, upstream), src,
        [branch, upstream](GitJobContext &ctx, GitOutcome &o) {
            if (!safeArg(branch) ||
                ctx.revParse(QStringLiteral("refs/heads/") + branch).isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotFound),
                     tr("There is no local branch named %1.").arg(branch));
                return;
            }
            QJsonObject undo = configRestore(ctx,
                                             {QStringLiteral("branch.%1.remote").arg(branch),
                                              QStringLiteral("branch.%1.merge").arg(branch)},
                                             false);
            const GitRunResult r =
                upstream.isEmpty()
                    ? ctx.act(
                          {QStringLiteral("branch"), QStringLiteral("--unset-upstream"), branch})
                    : ctx.act({QStringLiteral("branch"),
                               QStringLiteral("--set-upstream-to=") + upstream, branch});
            if (!r.ok) {
                classify(r, tr("Linking %1").arg(branch), o);
                return;
            }
            o.entry.explanation =
                upstream.isEmpty()
                    ? tr("%1 no longer follows a server branch.").arg(branch)
                    : tr("%1 now follows %2: Pull and Push use it.").arg(branch, upstream);
            undo[QStringLiteral("describe")] = tr("Put back %1's previous link.").arg(branch);
            o.entry.undoKind = QStringLiteral("config_restore");
            o.entry.undoData = undo;
        },
        done);
}

// ── Working tree ───────────────────────────────────────────────────────

namespace {
QStringList changedPaths(const GitStatus &s, bool stagedOnly) {
    QStringList out;
    for (const GitStatusEntry &e : s.entries) {
        if (e.ignored)
            continue;
        if (stagedOnly && !e.staged() && !e.conflicted)
            continue;
        out << e.path;
        if (!e.origPath.isEmpty())
            out << e.origPath;
    }
    return out;
}
} // namespace

namespace {
// The given paths plus every index entry now under them (a folder argument).
QStringList touchedPaths(GitJobContext &ctx, const QStringList &paths) {
    QStringList out = paths;
    for (const QJsonValue &v : ctx.indexEntries(paths)) {
        const QString rec = v.toString();
        const QString p = rec.mid(rec.indexOf(QLatin1Char('\t')) + 1);
        if (!out.contains(p))
            out << p;
    }
    return out;
}
} // namespace

void GitEngine::stage(const QStringList &paths, GitSource src, Done done) {
    runAction(
        QStringLiteral("stage"),
        paths.size() == 1 ? tr("Stage %1").arg(paths.first())
                          : tr("Stage %n file(s)", nullptr, paths.size()),
        src,
        [paths](GitJobContext &ctx, GitOutcome &o) {
            if (paths.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("No files were chosen."));
                return;
            }
            const QJsonArray before = ctx.indexEntries(paths);
            // What is staged now stays recoverable (its blobs may be nowhere else).
            ctx.keepEntries(o.entry.id, QStringLiteral("index"), before);
            GitRunOptions lit;
            lit.literal = true;
            const GitRunResult r = ctx.act(
                QStringList{QStringLiteral("add"), QStringLiteral("-A"), QStringLiteral("--")} +
                    paths,
                lit);
            if (!r.ok) {
                classify(r, tr("Staging"), o);
                return;
            }
            o.entry.explanation =
                tr("Marked %n file(s) to go into the next commit.", nullptr, paths.size());
            o.entry.undoKind = QStringLiteral("index_restore");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("paths"), QJsonArray::fromStringList(touchedPaths(ctx, paths))},
                {QStringLiteral("entries"), before},
                {QStringLiteral("describe"), tr("Unstage them again.")}};
        },
        done);
}

void GitEngine::stageAll(GitSource src, Done done) {
    runAction(
        QStringLiteral("stage_all"), tr("Stage all changes"), src,
        [](GitJobContext &ctx, GitOutcome &o) {
            const QStringList paths = changedPaths(ctx.status(), false);
            if (paths.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("There are no changes to stage."));
                return;
            }
            const QJsonArray before = ctx.indexEntries(paths);
            // What is staged now stays recoverable (its blobs may be nowhere else).
            ctx.keepEntries(o.entry.id, QStringLiteral("index"), before);
            const GitRunResult r = ctx.act({QStringLiteral("add"), QStringLiteral("-A")});
            if (!r.ok) {
                classify(r, tr("Staging"), o);
                return;
            }
            o.entry.explanation = tr("Marked all changes (%n file(s)) to go into the next commit.",
                                     nullptr, paths.size());
            o.entry.undoKind = QStringLiteral("index_restore");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("paths"), QJsonArray::fromStringList(touchedPaths(ctx, paths))},
                {QStringLiteral("entries"), before},
                {QStringLiteral("describe"), tr("Unstage them again.")}};
        },
        done);
}

void GitEngine::unstage(const QStringList &paths, GitSource src, Done done) {
    runAction(
        QStringLiteral("unstage"),
        paths.size() == 1 ? tr("Unstage %1").arg(paths.first())
                          : tr("Unstage %n file(s)", nullptr, paths.size()),
        src,
        [paths](GitJobContext &ctx, GitOutcome &o) {
            if (paths.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("No files were chosen."));
                return;
            }
            const QJsonArray before = ctx.indexEntries(paths);
            // What is staged now stays recoverable (its blobs may be nowhere else).
            ctx.keepEntries(o.entry.id, QStringLiteral("index"), before);
            GitRunOptions lit;
            lit.literal = true;
            const bool hasHead = !ctx.revParse(QStringLiteral("HEAD")).isEmpty();
            // No commit yet: rm --cached. -f: git refuses a file staged and
            // then changed again ("staged content different from both the
            // file and the HEAD"); --cached keeps the file on disk and what
            // was staged is kept above, so Undo stages it again.
            const QStringList args =
                hasHead ? QStringList{QStringLiteral("reset"), QStringLiteral("-q"),
                                      QStringLiteral("HEAD"), QStringLiteral("--")}
                        : QStringList{QStringLiteral("rm"), QStringLiteral("--cached"),
                                      QStringLiteral("-f"), QStringLiteral("-r"),
                                      QStringLiteral("-q"), QStringLiteral("--ignore-unmatch"),
                                      QStringLiteral("--")};
            const GitRunResult r = ctx.act(args + paths, lit);
            if (!r.ok) {
                classify(r, tr("Unstaging"), o);
                return;
            }
            o.entry.explanation = tr("Took %n file(s) out of the next commit. The files keep "
                                     "your changes.",
                                     nullptr, paths.size());
            o.entry.undoKind = QStringLiteral("index_restore");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("paths"), QJsonArray::fromStringList(touchedPaths(ctx, paths))},
                {QStringLiteral("entries"), before},
                {QStringLiteral("describe"), tr("Stage them again.")}};
        },
        done);
}

void GitEngine::unstageAll(GitSource src, Done done) {
    runAction(
        QStringLiteral("unstage_all"), tr("Unstage everything"), src,
        [](GitJobContext &ctx, GitOutcome &o) {
            const QStringList paths = changedPaths(ctx.status(), true);
            if (paths.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("Nothing is staged."));
                return;
            }
            const QJsonArray before = ctx.indexEntries(paths);
            // What is staged now stays recoverable (its blobs may be nowhere else).
            ctx.keepEntries(o.entry.id, QStringLiteral("index"), before);
            const bool hasHead = !ctx.revParse(QStringLiteral("HEAD")).isEmpty();
            // -f as in unstage(): a file changed again since it was staged.
            const GitRunResult r = hasHead
                                       ? ctx.act({QStringLiteral("reset"), QStringLiteral("-q")})
                                       : ctx.act({
                                             QStringLiteral("rm"),
                                             QStringLiteral("--cached"),
                                             QStringLiteral("-f"),
                                             QStringLiteral("-r"),
                                             QStringLiteral("-q"),
                                             QStringLiteral("."),
                                         });
            if (!r.ok) {
                classify(r, tr("Unstaging"), o);
                return;
            }
            o.entry.explanation = tr("Nothing is staged now. The files keep your changes.");
            o.entry.undoKind = QStringLiteral("index_restore");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("paths"), QJsonArray::fromStringList(touchedPaths(ctx, paths))},
                {QStringLiteral("entries"), before},
                {QStringLiteral("describe"), tr("Stage them again.")}};
        },
        done);
}

void GitEngine::discard(const QStringList &paths, GitSource src, Done done) {
    runAction(
        QStringLiteral("discard"),
        paths.size() == 1 ? tr("Discard changes to %1").arg(paths.first())
                          : tr("Discard changes to %n file(s)", nullptr, paths.size()),
        src,
        [paths](GitJobContext &ctx, GitOutcome &o) {
            if (paths.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("No files were chosen."));
                return;
            }
            // Only changed FILES, from status: a folder name must never turn
            // into "unstage and delete everything under it". A rename
            // discards both of its names.
            QStringList all;
            const GitStatus st = ctx.status();
            for (const GitStatusEntry &e : st.entries) {
                if (e.ignored)
                    continue;
                bool hit = false;
                for (const QString &p : paths) {
                    const QString dir = p.endsWith(QLatin1Char('/')) ? p : p + QLatin1Char('/');
                    if (e.path == p || e.path.startsWith(dir) || e.origPath == p)
                        hit = true;
                }
                if (!hit)
                    continue;
                if (!all.contains(e.path))
                    all << e.path;
                if (!e.origPath.isEmpty() && !all.contains(e.origPath))
                    all << e.origPath;
            }
            if (all.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("Those files have no changes to discard."));
                return;
            }
            QString err;
            const GitWorkSnapshot snap =
                ctx.snapshot(o.entry.id, QStringLiteral("snapshot"), all, &err, true);
            if (snap.isNull() && !err.isEmpty()) {
                fail(
                    o, QLatin1String(GitErrorKind::Failed),
                    tr("Couldn't save a safety copy first, so nothing was discarded: %1").arg(err));
                return;
            }
            GitRunOptions lit;
            lit.literal = true;
            QStringList inHead;
            if (!st.unborn)
                inHead = nulSplit(
                    ctx.git(QStringList{QStringLiteral("ls-tree"), QStringLiteral("-r"),
                                        QStringLiteral("-z"), QStringLiteral("--name-only"),
                                        QStringLiteral("--full-tree"), QStringLiteral("HEAD"),
                                        QStringLiteral("--")} +
                                all,
                            lit)
                        .out);
            QStringList fresh;
            for (const QString &p : all)
                if (!inHead.contains(p))
                    fresh << p;
            auto keepUndo = [&]() {
                o.entry.undoKind = QStringLiteral("snapshot_paths");
                o.entry.undoData = QJsonObject{
                    {QStringLiteral("snapshot"), snap.toJson()},
                    {QStringLiteral("paths"), QJsonArray::fromStringList(all)},
                    {QStringLiteral("describe"),
                     tr("Bring the discarded changes back from the safety copy.")}};
            };
            // A step that fails after another one changed files (another git
            // took the lock in between): Undo still brings it all back.
            bool changed = false;
            auto stopped = [&](const GitRunResult &r, const QString &what) {
                classify(r, what, o);
                if (changed && !snap.isNull()) {
                    keepUndo();
                    o.message += QStringLiteral("\n\n") +
                                 tr("Part of it was done before git stopped; Undo brings it all "
                                    "back from the safety copy.");
                }
            };
            if (!inHead.isEmpty()) {
                const GitRunResult r =
                    ctx.act(QStringList{QStringLiteral("restore"), QStringLiteral("--source=HEAD"),
                                        QStringLiteral("--staged"), QStringLiteral("--worktree"),
                                        QStringLiteral("--")} +
                                inHead,
                            lit);
                if (!r.ok) {
                    stopped(r, tr("Discarding"));
                    return;
                }
                changed = true;
            }
            if (!fresh.isEmpty()) {
                // New files: out of the index, then off the disk. -f: git
                // refuses a file staged and then changed again ("staged
                // content different from both"), and the discard then said
                // it was done; the safety copy above has both versions.
                GitRunResult r = ctx.act(
                    QStringList{QStringLiteral("rm"), QStringLiteral("--cached"),
                                QStringLiteral("-f"), QStringLiteral("-q"), QStringLiteral("-r"),
                                QStringLiteral("--ignore-unmatch"), QStringLiteral("--")} +
                        fresh,
                    lit);
                // -x: a file staged though an ignore rule matches it is no
                // longer listed once out of the index; it goes too.
                if (r.ok) {
                    changed = true;
                    r = ctx.act(QStringList{QStringLiteral("clean"), QStringLiteral("-f"),
                                            QStringLiteral("-x"), QStringLiteral("-q"),
                                            QStringLiteral("--")} +
                                    fresh,
                                lit);
                }
                if (!r.ok) {
                    stopped(r, tr("Deleting new files"));
                    return;
                }
            }
            o.entry.explanation =
                tr("Threw away the changes to %n file(s); they match the last commit again. "
                   "A safety copy is kept, so Undo brings the changes back.",
                   nullptr, all.size());
            if (snap.isNull()) {
                o.entry.undoUnavailable = tr("There were no changes to keep a copy of.");
                return;
            }
            keepUndo();
        },
        done);
}

void GitEngine::discardAll(bool includeUntracked, GitSource src, Done done) {
    runAction(
        QStringLiteral("discard_all"), tr("Discard all changes"), src,
        [includeUntracked](GitJobContext &ctx, GitOutcome &o) {
            // reset --hard would end the merge (or pick, revert, rebase) and
            // no undo brings it back; Abort is the way out of those.
            if (!ctx.state().isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::InProgress),
                     ctx.busyReason());
                return;
            }
            QString err;
            const GitWorkSnapshot snap =
                includeUntracked
                    ? ctx.snapshot(o.entry.id, QStringLiteral("snapshot"), {}, &err, true)
                    : ctx.snapshotBefore(o.entry.id, QStringLiteral("snapshot"),
                                         QStringLiteral("HEAD"), &err);
            if (snap.isNull()) {
                if (!err.isEmpty())
                    fail(o, QLatin1String(GitErrorKind::Failed),
                         tr("Couldn't save a safety copy first, so nothing was discarded: %1")
                             .arg(err));
                else
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("There are no changes to discard."));
                return;
            }
            const bool hasHead = !ctx.revParse(QStringLiteral("HEAD")).isEmpty();
            // No commit yet: staged files go, as git reset --hard does (and
            // as they do once there is a commit); --empty alone would leave
            // them behind as new files.
            const QString emptyTree =
                hasHead ? QString()
                        : ctx.git({QStringLiteral("hash-object"), QStringLiteral("-t"),
                                   QStringLiteral("tree"), QStringLiteral("-w"),
                                   QStringLiteral("--stdin")},
                                  GitRunOptions())
                              .outText()
                              .trimmed();
            // New files go first, while the ignore rules are the ones the user
            // has now: a .gitignore the reset takes away (a new one, or edits
            // to it) would let clean delete what it hides (build output, local
            // secrets), which no safety copy holds.
            o.entry.undoData = QJsonObject{
                {QStringLiteral("snapshot"), snap.toJson()},
                {QStringLiteral("describe"), tr("Bring every discarded change back from the safety "
                                                "copy.")}};
            GitRunResult r;
            r.ok = true;
            if (includeUntracked)
                r = ctx.act({QStringLiteral("clean"), QStringLiteral("-f"), QStringLiteral("-d"),
                             QStringLiteral("-q")});
            const bool cleaned = includeUntracked && r.ok;
            if (r.ok)
                r = hasHead ? ctx.act({QStringLiteral("reset"), QStringLiteral("-q"),
                                       QStringLiteral("--hard")})
                            : ctx.act({QStringLiteral("read-tree"), QStringLiteral("--reset"),
                                       QStringLiteral("-u"), emptyTree});
            if (!r.ok) {
                classify(r, tr("Discarding"), o);
                // The new files went before git stopped (another git took
                // the lock): Undo brings them back with the rest.
                if (cleaned) {
                    o.entry.undoKind = QStringLiteral("snapshot_all");
                    o.message += QStringLiteral("\n\n") +
                                 tr("Part of it was done before git stopped; Undo brings it all "
                                    "back from the safety copy.");
                } else {
                    o.entry.undoData = QJsonObject();
                }
                return;
            }
            o.entry.explanation = includeUntracked
                                      ? tr("Threw away every change, new files too. A safety copy "
                                           "is kept, so Undo brings it all back.")
                                      : tr("Threw away every change to tracked files. A safety "
                                           "copy is kept, so Undo brings it all back.");
            o.entry.undoKind = QStringLiteral("snapshot_all");
        },
        done);
}

void GitEngine::resetTo(const QString &target, const QString &mode, GitSource src, Done done) {
    runAction(
        QStringLiteral("reset"), tr("Reset to %1 (%2)").arg(target, mode), src,
        [target, mode](GitJobContext &ctx, GitOutcome &o) {
            if (mode != QLatin1String("soft") && mode != QLatin1String("mixed") &&
                mode != QLatin1String("hard")) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("Unknown reset mode %1.").arg(mode));
                return;
            }
            const QString to =
                safeArg(target) ? ctx.revParse(target + QStringLiteral("^{commit}")) : QString();
            const QString prev = ctx.revParse(QStringLiteral("HEAD"));
            if (to.isEmpty() || prev.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotFound),
                     tr("Unknown commit %1.").arg(target));
                return;
            }
            // reset drops the merge / cherry-pick / revert / rebase state,
            // which no undo can bring back; Abort is the way out of those.
            if (!ctx.state().isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::InProgress),
                     ctx.busyReason());
                return;
            }
            const GitRunResult it = ctx.git({QStringLiteral("write-tree")});
            // The staging area as it was, reachable until the undo is gone
            // (a staged-only version exists nowhere else).
            if (it.ok && mode == QLatin1String("mixed"))
                ctx.keepTree(o.entry.id, QStringLiteral("index"), it.outText().trimmed());
            GitWorkSnapshot snap;
            if (mode == QLatin1String("hard")) {
                QString err;
                snap = ctx.snapshotBefore(o.entry.id, QStringLiteral("snapshot"), to, &err);
                if (snap.isNull() && !err.isEmpty()) {
                    fail(
                        o, QLatin1String(GitErrorKind::Failed),
                        tr("Couldn't save a safety copy first, so nothing was reset: %1").arg(err));
                    return;
                }
            }
            ctx.protect(o.entry.id, QStringLiteral("tip"), prev);
            const GitRunResult r = ctx.act(
                {QStringLiteral("reset"), QStringLiteral("-q"), QStringLiteral("--") + mode, to});
            if (!r.ok) {
                classify(r, tr("Reset"), o);
                return;
            }
            o.entry.explanation =
                tr("Moved the branch back to %1. Undo moves it forward again.").arg(shortOid(to));
            o.entry.undoKind = QStringLiteral("reset");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("mode"), mode},
                {QStringLiteral("prev"), prev},
                {QStringLiteral("after"), to},
                {QStringLiteral("index_tree"), it.ok ? it.outText().trimmed() : QString()},
                {QStringLiteral("snapshot"), snap.toJson()},
                {QStringLiteral("describe"),
                 tr("Move the branch back to %1.").arg(shortOid(prev))}};
        },
        done);
}

void GitEngine::commit(const QString &message, bool amend, GitSource src, Done done) {
    runAction(
        amend ? QStringLiteral("amend") : QStringLiteral("commit"),
        amend ? tr("Amend the last commit") : tr("Commit (Save version)"), src,
        [message, amend](GitJobContext &ctx, GitOutcome &o) {
            if (message.trimmed().isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("Write a short note saying what changed."));
                return;
            }
            const QString prev = ctx.revParse(QStringLiteral("HEAD"));
            if (amend && prev.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("There is no commit to amend yet."));
                return;
            }
            const QString branch = ctx.headBranch();
            QString err;
            const QString msgFile =
                ctx.writeTempFile(QStringLiteral("msg-%1.txt").arg(o.entry.id), message, &err);
            if (msgFile.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Failed),
                     tr("Couldn't write the commit message: %1").arg(err));
                return;
            }
            QStringList args{QStringLiteral("commit"), QStringLiteral("-q"), QStringLiteral("-F"),
                             msgFile};
            if (amend)
                args << QStringLiteral("--amend");
            const GitRunResult r = ctx.act(args, GitRunOptions{120000});
            QFile::remove(msgFile);
            if (!r.ok) {
                const QString t = r.text();
                if (t.contains(QLatin1String("nothing to commit")) ||
                    t.contains(QLatin1String("no changes added to commit")) ||
                    t.contains(QLatin1String("nothing added to commit"))) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("Nothing is staged. Stage the files to save first."));
                    return;
                }
                if (t.contains(QLatin1String("Please tell me who you are")) ||
                    t.contains(QLatin1String("empty ident"))) {
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("Git needs your name and email before the first commit. Set them in "
                            "the Identity step."));
                    return;
                }
                classify(r, tr("Commit"), o);
                return;
            }
            const QString oid = ctx.revParse(QStringLiteral("HEAD"));
            if (amend)
                ctx.protect(o.entry.id, QStringLiteral("tip"), prev);
            o.data[QStringLiteral("oid")] = oid;
            o.data[QStringLiteral("branch")] = branch;
            o.entry.data = o.data;
            o.entry.explanation =
                amend ? tr("Replaced the last commit with %1 (new note and staged files).")
                            .arg(shortOid(oid))
                      : tr("Saved a version %1 on %2 with your note. It is only on this computer "
                           "until you Push.")
                            .arg(shortOid(oid), branch.isEmpty() ? tr("(no branch)") : branch);
            o.entry.undoKind = QStringLiteral("commit");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("oid"), oid},
                {QStringLiteral("parent"), prev},
                {QStringLiteral("branch"), branch},
                {QStringLiteral("amend"), amend},
                {QStringLiteral("describe"),
                 amend ? tr("Put the commit back as it was before the amend; the amended "
                            "changes stay staged.")
                       : tr("Take the commit back; its changes stay staged, nothing is lost.")}};
        },
        done);
}

void GitEngine::restoreVersion(const QString &oid, const QString &message, GitSource src,
                               Done done) {
    runAction(
        QStringLiteral("restore_version"), tr("Restore version %1").arg(shortOid(oid)), src,
        [oid, message](GitJobContext &ctx, GitOutcome &o) {
            const QString target =
                safeArg(oid) ? ctx.revParse(oid + QStringLiteral("^{commit}")) : QString();
            if (target.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotFound), tr("Unknown version %1.").arg(oid));
                return;
            }
            if (!ctx.state().isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::InProgress),
                     ctx.busyReason());
                return;
            }
            const QString branch = ctx.headBranch();
            const QString start = ctx.revParse(QStringLiteral("HEAD"));
            QString err;
            // Conflicted entries (a stash pop that stopped, say) can't be
            // saved as a version, nor put back if this fails half-way.
            if (!ctx.status().conflicts().isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("Some files still have conflicts. Resolve them (or discard them) first, "
                        "then restore."));
                return;
            }
            auto commitAll = [&](const QString &msg) -> bool {
                const QString file = ctx.writeTempFile(
                    QStringLiteral("restore-%1.txt").arg(o.entry.id), msg, &err);
                if (file.isEmpty()) {
                    fail(o, QLatin1String(GitErrorKind::Failed),
                         tr("Couldn't write the commit message: %1").arg(err));
                    return false;
                }
                const GitRunResult c =
                    ctx.act({QStringLiteral("commit"), QStringLiteral("-q"),
                             QStringLiteral("--allow-empty"), QStringLiteral("-F"), file},
                            GitRunOptions{120000});
                QFile::remove(file);
                if (!c.ok) {
                    const QString t = c.text();
                    if (t.contains(QLatin1String("Please tell me who you are")) ||
                        t.contains(QLatin1String("empty ident")))
                        fail(o, QLatin1String(GitErrorKind::Refused),
                             tr("Git needs your name and email before the first commit. Set "
                                "them in the Identity step."));
                    else
                        classify(c, tr("Saving a version"), o);
                    return false;
                }
                return true;
            };
            // The staging area as it is: "add -A" below replaces it, and a
            // failure part-way (a commit hook saying no) puts it back.
            const GitRunResult indexNow = ctx.git({QStringLiteral("write-tree")});
            const QString indexBefore = indexNow.ok ? indexNow.outText().trimmed() : QString();
            QString before = start;
            bool swapped = false; // step 2 touched the files
            GitWorkSnapshot saved; // the work as it was, when there was any
            auto rollBack = [&]() {
                bool back = true;
                auto step = [&](const QStringList &args) { back = ctx.act(args).ok && back; };
                if (swapped && !before.isEmpty()) {
                    step({QStringLiteral("reset"), QStringLiteral("-q"), QStringLiteral("--hard"),
                          before});
                } else if (swapped) { // unborn and clean: there were no files
                    GitRunOptions none;
                    const QString empty =
                        ctx.git({QStringLiteral("hash-object"), QStringLiteral("-t"),
                                 QStringLiteral("tree"), QStringLiteral("-w"),
                                 QStringLiteral("--stdin")},
                                none)
                            .outText()
                            .trimmed();
                    step({QStringLiteral("read-tree"), QStringLiteral("--reset"),
                          QStringLiteral("-u"), empty});
                }
                if (before != start) {
                    if (start.isEmpty())
                        step({QStringLiteral("update-ref"), QStringLiteral("-d"),
                              QStringLiteral("refs/heads/") + branch});
                    else
                        step({QStringLiteral("reset"), QStringLiteral("-q"),
                              QStringLiteral("--soft"), start});
                }
                if (!indexBefore.isEmpty())
                    step({QStringLiteral("read-tree"), indexBefore});
                if (back) {
                    o.message += QLatin1Char('\n') + tr("Nothing was changed.");
                    return;
                }
                // Another git took the index lock half-way: what is left to
                // put back is Undo's job (the branch back to where it was,
                // then the files and staging from the safety copy).
                o.message += QLatin1Char('\n') + tr("Not everything could be put back yet. Undo "
                                                    "puts your files, staging and branch back "
                                                    "as they were.");
                if (start.isEmpty())
                    return;
                o.entry.undoKind = QStringLiteral("reset");
                o.entry.undoData = QJsonObject{
                    {QStringLiteral("mode"), QStringLiteral("hard")},
                    {QStringLiteral("prev"), start},
                    {QStringLiteral("after"), ctx.revParse(QStringLiteral("HEAD"))},
                    {QStringLiteral("snapshot"), saved.toJson()},
                    {QStringLiteral("describe"),
                     tr("Put your files, staging and branch back as they were before the "
                        "restore.")}};
            };
            // 1. The current state becomes a version, so nothing is lost. The
            // version keeps the files; a safety copy keeps what was staged.
            if (ctx.hasLocalChanges()) {
                QString snapErr;
                const GitWorkSnapshot snap =
                    ctx.snapshot(o.entry.id, QStringLiteral("snapshot"), {}, &snapErr);
                if (snap.isNull() && !snapErr.isEmpty()) {
                    fail(o, QLatin1String(GitErrorKind::Failed),
                         tr("Couldn't save a safety copy first, so nothing changed: %1")
                             .arg(snapErr));
                    return;
                }
                if (!snap.isNull())
                    o.data[QStringLiteral("safety_snapshot")] = snap.commit;
                saved = snap;
                const GitRunResult add = ctx.act({QStringLiteral("add"), QStringLiteral("-A")});
                if (!add.ok) {
                    classify(add, tr("Saving your current files"), o);
                    rollBack();
                    return;
                }
                // Repository history stays in English, whatever the UI language.
                if (!commitAll(QStringLiteral("Saved before restoring %1").arg(shortOid(target)))) {
                    rollBack();
                    return;
                }
            }
            before = ctx.revParse(QStringLiteral("HEAD"));
            // 2. Files exactly as they were. The tree is clean now, so this
            // only swaps versions (files added since are removed).
            swapped = true;
            const GitRunResult r = ctx.act({QStringLiteral("read-tree"), QStringLiteral("--reset"),
                                            QStringLiteral("-u"), target});
            if (!r.ok) {
                classify(r, tr("Restoring"), o);
                rollBack();
                return;
            }
            const QString note = message.trimmed().isEmpty()
                                     ? QStringLiteral("Restored the version %1").arg(shortOid(target))
                                     : message.trimmed();
            if (!commitAll(note)) {
                rollBack();
                return;
            }
            const QString after = ctx.revParse(QStringLiteral("HEAD"));
            if (!start.isEmpty())
                ctx.protect(o.entry.id, QStringLiteral("start"), start);
            o.data[QStringLiteral("oid")] = after;
            o.data[QStringLiteral("saved_before")] = before != start ? before : QString();
            o.entry.data = o.data;
            o.entry.explanation =
                tr("Your files are back as they were in %1, saved as a new version. The "
                   "versions in between are kept.")
                    .arg(shortOid(target));
            o.entry.undoKind = QStringLiteral("reset_keep");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("to"), before},
                {QStringLiteral("expect"), after},
                {QStringLiteral("branch"), branch},
                // Then off the "Saved before restoring" version too, with the
                // staging area as it was.
                {QStringLiteral("start"), start},
                {QStringLiteral("index_before"), indexBefore},
                {QStringLiteral("describe"),
                 tr("Go back to your files as they were before the restore.")}};
            o.entry.undoData[QStringLiteral("was_on_server")] = ctx.isPushed(after);
        },
        done);
}

// ── Stash ──────────────────────────────────────────────────────────────

void GitEngine::stashPush(const QString &message, bool includeUntracked, GitSource src, Done done) {
    runAction(
        QStringLiteral("stash_push"), tr("Stash changes (put aside)"), src,
        [message, includeUntracked](GitJobContext &ctx, GitOutcome &o) {
            QStringList args{QStringLiteral("stash"), QStringLiteral("push"), QStringLiteral("-q")};
            if (includeUntracked)
                args << QStringLiteral("-u");
            if (!message.isEmpty())
                args << QStringLiteral("-m") << message;
            const QString before = ctx.revParse(QStringLiteral("refs/stash"));
            const GitRunResult r = ctx.act(args);
            const QString oid = ctx.revParse(QStringLiteral("refs/stash"));
            if (oid == before) {
                if (r.ok || r.text().contains(QLatin1String("No local changes")))
                    fail(o, QLatin1String(GitErrorKind::Refused),
                         tr("There are no changes to stash."));
                else
                    classify(r, tr("Stash"), o);
                return;
            }
            // Undo brings it back even after the list is cleared and gc ran.
            ctx.protect(o.entry.id, QStringLiteral("stash"), oid);
            o.data[QStringLiteral("oid")] = oid;
            if (r.ok) {
                o.entry.explanation = tr("Put your changes aside; your files match the last "
                                         "commit now. Pop the stash to bring them back.");
            } else {
                // The stash was made, then git stopped (another git held a
                // lock): say so, and keep Undo.
                classify(r, tr("Stash"), o);
                o.message += QLatin1Char('\n') + tr("Your changes were put in a stash before git "
                                                    "stopped. Undo brings them back.");
            }
            o.entry.undoKind = QStringLiteral("stash_push");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("oid"), oid},
                // What refs/stash was: popping the only listed entry deletes
                // it, though it may hold a stash the list lost (reflog expire).
                {QStringLiteral("stash_before"), before},
                {QStringLiteral("describe"), tr("Bring the stashed changes back (pop).")}};
        },
        done);
}

void GitEngine::stashPop(int index, GitSource src, Done done) {
    runAction(
        QStringLiteral("stash_pop"), tr("Pop stash %1 (bring back)").arg(index), src,
        [index](GitJobContext &ctx, GitOutcome &o) {
            const QString ref = QStringLiteral("stash@{%1}").arg(index);
            const QString oid = ctx.revParse(ref);
            if (index < 0 || oid.isEmpty()) {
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
            const GitRunResult r = ctx.act({QStringLiteral("stash"), QStringLiteral("pop"), ref});
            const bool dropped = !ctx.git({QStringLiteral("stash"), QStringLiteral("list"),
                                           QStringLiteral("--format=%H")})
                                      .outText()
                                      .contains(oid);
            if (!r.ok && !dropped) {
                classify(r, tr("Pop stash"), o);
                if (!ctx.status().conflicts().isEmpty()) {
                    o.message = tr("The stash conflicts with your files. It is still kept. Fix "
                                   "the conflicts or Undo to go back.");
                    o.entry.undoKind = QStringLiteral("stash_pop");
                    o.entry.undoData = QJsonObject{
                        {QStringLiteral("oid"), oid},
                        {QStringLiteral("message"), msg},
                        {QStringLiteral("dropped"), false},
                        {QStringLiteral("snapshot"), snap.toJson()},
                        {QStringLiteral("head"), ctx.before.head.oid},
                        {QStringLiteral("describe"), tr("Put your files back as before the pop.")}};
                }
                return;
            }
            o.entry.explanation = tr("Brought the stashed changes back into your files and "
                                     "removed the stash.");
            o.entry.undoKind = QStringLiteral("stash_pop");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("oid"), oid},
                {QStringLiteral("message"), msg},
                {QStringLiteral("dropped"), dropped},
                {QStringLiteral("snapshot"), snap.toJson()},
                {QStringLiteral("head"), ctx.before.head.oid},
                {QStringLiteral("describe"), tr("Put the changes back into the stash.")}};
        },
        done);
}

void GitEngine::stashDrop(int index, GitSource src, Done done) {
    runAction(
        QStringLiteral("stash_drop"), tr("Delete stash %1").arg(index), src,
        [index](GitJobContext &ctx, GitOutcome &o) {
            const QString ref = QStringLiteral("stash@{%1}").arg(index);
            const QString oid = ctx.revParse(ref);
            if (index < 0 || oid.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotFound),
                     tr("There is no stash %1.").arg(index));
                return;
            }
            const QString msg = ctx.git({QStringLiteral("log"), QStringLiteral("-1"),
                                         QStringLiteral("--format=%gs"), QStringLiteral("-g"), ref})
                                    .outText()
                                    .trimmed();
            ctx.protect(o.entry.id, QStringLiteral("stash"), oid);
            const GitRunResult r = ctx.act(
                {QStringLiteral("stash"), QStringLiteral("drop"), QStringLiteral("-q"), ref});
            if (!r.ok) {
                classify(r, tr("Delete stash"), o);
                return;
            }
            o.entry.explanation = tr("Deleted the stash \"%1\". A copy is kept for Undo.").arg(msg);
            o.entry.undoKind = QStringLiteral("stash_drop");
            o.entry.undoData = QJsonObject{{QStringLiteral("oid"), oid},
                                           {QStringLiteral("message"), msg},
                                           {QStringLiteral("describe"), tr("Put the stash back.")}};
        },
        done);
}

// ── Merge, revert, cherry-pick ─────────────────────────────────────────

namespace {
// Undo data shared by everything that moves the branch forward locally.
QJsonObject resetKeepData(const QString &to, const QString &expect, const QString &branch,
                          const QString &describe) {
    return QJsonObject{{QStringLiteral("to"), to},
                       {QStringLiteral("expect"), expect},
                       {QStringLiteral("branch"), branch},
                       {QStringLiteral("describe"), describe}};
}

void finishForward(GitJobContext &ctx, GitOutcome &o, const GitRunResult &r, const QString &what,
                   const QString &stateWord, const QString &doneText) {
    const QString before = ctx.before.head.oid;
    const QString after = ctx.revParse(QStringLiteral("HEAD"));
    const QString branch = ctx.headBranch();
    const QString state = ctx.state();
    if (!r.ok) {
        classify(r, what, o);
        if (state == stateWord) {
            const int n = ctx.status().conflicts().size();
            // git merge that couldn't write the index (another git held
            // index.lock) still says "fix conflicts" and leaves MERGE_HEAD,
            // with nothing merged: forget that merge, as if it never began.
            if (!r.heldLock.isEmpty() && n == 0 && state == QLatin1String("merging") &&
                after == before &&
                ctx.git({QStringLiteral("diff-index"), QStringLiteral("--cached"),
                         QStringLiteral("--quiet"), QStringLiteral("HEAD"), QStringLiteral("--")})
                    .ok &&
                ctx.act({QStringLiteral("merge"), QStringLiteral("--quit")}).ok)
                return;
            if (r.heldLock.isEmpty() || n > 0) {
                o.errorKind = QLatin1String(GitErrorKind::Conflict);
                o.message = GitEngine::tr("%n file(s) have conflicts. Pick a side for each (or "
                                          "edit it), mark it resolved, then Continue. Or Abort, "
                                          "or Undo.",
                                          nullptr, n);
            }
            o.entry.leftState = state;
            o.entry.undoKind = QStringLiteral("reset_keep");
            o.entry.undoData = resetKeepData(before, before, branch,
                                             GitEngine::tr("Abort and go back to how things "
                                                           "were before."));
            o.entry.undoData[QStringLiteral("abort")] = state;
            // Which operation this is, so Undo never aborts a newer one.
            o.entry.undoData[QStringLiteral("op_head")] = ctx.operationHead();
        }
        return;
    }
    if (after == before) {
        o.entry.explanation = GitEngine::tr("Already up to date; nothing changed.");
        return;
    }
    ctx.protect(o.entry.id, QStringLiteral("tip"), before);
    o.data[QStringLiteral("oid")] = after;
    o.entry.explanation = doneText;
    o.entry.undoKind = QStringLiteral("reset_keep");
    o.entry.undoData = resetKeepData(
        before, after, branch,
        GitEngine::tr("Move %1 back to %2 (your uncommitted work is "
                      "kept).")
            .arg(branch.isEmpty() ? QStringLiteral("HEAD") : branch, shortOid(before)));
    // A pull that only fast-forwarded to the server's tip moves nothing of
    // ours; only a tip made here and pushed LATER blocks a quiet undo.
    o.entry.undoData[QStringLiteral("was_on_server")] = ctx.isPushed(after);
}

bool isMergeCommit(GitJobContext &ctx, const QString &oid) {
    return !ctx.revParse(oid + QStringLiteral("^2")).isEmpty();
}
} // namespace

void GitEngine::merge(const QString &ref, bool noFastForward, GitSource src, Done done) {
    runAction(
        QStringLiteral("merge"), tr("Merge %1 into the current branch").arg(ref), src,
        [ref, noFastForward](GitJobContext &ctx, GitOutcome &o) {
            if (!safeArg(ref) || ctx.revParse(ref + QStringLiteral("^{commit}")).isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotFound),
                     tr("Unknown branch or commit %1.").arg(ref));
                return;
            }
            QStringList args{QStringLiteral("merge"), QStringLiteral("--no-edit")};
            if (noFastForward)
                args << QStringLiteral("--no-ff");
            args << ref;
            const GitRunResult r = ctx.act(args, GitRunOptions{120000});
            finishForward(ctx, o, r, tr("Merge"), QStringLiteral("merging"),
                          tr("Brought the changes from %1 into this branch.").arg(ref));
        },
        done);
}

void GitEngine::revert(const QString &oid, GitSource src, Done done) {
    runAction(
        QStringLiteral("revert"), tr("Revert %1 (undo it with a new commit)").arg(shortOid(oid)),
        src,
        [oid](GitJobContext &ctx, GitOutcome &o) {
            if (!safeArg(oid) || ctx.revParse(oid + QStringLiteral("^{commit}")).isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotFound), tr("Unknown commit %1.").arg(oid));
                return;
            }
            QStringList args{QStringLiteral("revert"), QStringLiteral("--no-edit")};
            if (isMergeCommit(ctx, oid))
                args << QStringLiteral("-m") << QStringLiteral("1");
            args << oid;
            const GitRunResult r = ctx.act(args, GitRunOptions{120000});
            finishForward(ctx, o, r, tr("Revert"), QStringLiteral("reverting"),
                          tr("Made a new commit that undoes %1. History is kept, so this is safe "
                             "even after a push.")
                              .arg(shortOid(oid)));
        },
        done);
}

void GitEngine::cherryPick(const QString &oid, GitSource src, Done done) {
    runAction(
        QStringLiteral("cherry_pick"), tr("Copy commit %1 here (cherry-pick)").arg(shortOid(oid)),
        src,
        [oid](GitJobContext &ctx, GitOutcome &o) {
            if (!safeArg(oid) || ctx.revParse(oid + QStringLiteral("^{commit}")).isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotFound), tr("Unknown commit %1.").arg(oid));
                return;
            }
            QStringList args{QStringLiteral("cherry-pick")};
            if (isMergeCommit(ctx, oid))
                args << QStringLiteral("-m") << QStringLiteral("1");
            args << oid;
            const GitRunResult r = ctx.act(args, GitRunOptions{120000});
            finishForward(ctx, o, r, tr("Cherry-pick"), QStringLiteral("cherry-picking"),
                          tr("Copied the changes of %1 onto this branch as a new commit.")
                              .arg(shortOid(oid)));
        },
        done);
}

void GitEngine::resolveConflict(const QString &path, const QString &side, GitSource src,
                                Done done) {
    runAction(
        QStringLiteral("resolve"), tr("Resolve %1 (keep %2)").arg(path, side), src,
        [path, side](GitJobContext &ctx, GitOutcome &o) {
            if (side != QLatin1String("ours") && side != QLatin1String("theirs")) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("Choose ours or theirs."));
                return;
            }
            bool found = false;
            for (const GitStatusEntry &e : ctx.status().conflicts())
                if (e.path == path)
                    found = true;
            if (!found) {
                fail(o, QLatin1String(GitErrorKind::NotFound), tr("%1 has no conflict.").arg(path));
                return;
            }
            // The file as it is now (markers, or a half-done hand edit), so
            // Undo can put it back.
            QString snapErr;
            const GitWorkSnapshot snap =
                ctx.snapshot(o.entry.id, QStringLiteral("snapshot"), {path}, &snapErr, true);
            if (snap.isNull() && !snapErr.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Failed),
                     tr("Couldn't save a safety copy of %1 first, so nothing changed: %2")
                         .arg(path, snapErr));
                return;
            }
            GitRunOptions lit;
            lit.literal = true;
            GitRunResult r = ctx.act({QStringLiteral("checkout"), QStringLiteral("--") + side,
                                      QStringLiteral("--"), path},
                                     lit);
            // That side deleted the file: resolving to it means deleting.
            if (!r.ok && r.text().contains(QLatin1String("does not have")))
                r = ctx.act(
                    {QStringLiteral("rm"), QStringLiteral("-q"), QStringLiteral("--"), path}, lit);
            else if (r.ok)
                r = ctx.act({QStringLiteral("add"), QStringLiteral("--"), path}, lit);
            if (!r.ok) {
                classify(r, tr("Resolving %1").arg(path), o);
                return;
            }
            o.entry.explanation =
                side == QLatin1String("ours")
                    ? tr("Kept your version of %1 and marked it resolved.").arg(path)
                    : tr("Took the incoming version of %1 and marked it resolved.").arg(path);
            o.entry.undoKind = QStringLiteral("unresolve");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("paths"), QJsonArray{path}},
                {QStringLiteral("snapshot"), snap.toJson()},
                {QStringLiteral("describe"),
                 tr("Put the conflict back in %1, with the file as it was.").arg(path)}};
        },
        done);
}

void GitEngine::markResolved(const QStringList &paths, GitSource src, Done done) {
    runAction(
        QStringLiteral("mark_resolved"), tr("Mark %n file(s) resolved", nullptr, paths.size()), src,
        [paths](GitJobContext &ctx, GitOutcome &o) {
            if (paths.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("No files were chosen."));
                return;
            }
            GitRunOptions lit;
            lit.literal = true;
            const GitRunResult r =
                ctx.act(QStringList{QStringLiteral("add"), QStringLiteral("--")} + paths, lit);
            if (!r.ok) {
                classify(r, tr("Marking resolved"), o);
                return;
            }
            o.entry.explanation = tr("Marked %n file(s) as resolved with their current content.",
                                     nullptr, paths.size());
            o.entry.undoKind = QStringLiteral("unresolve");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("paths"), QJsonArray::fromStringList(paths)},
                {QStringLiteral("keep_files"), true},
                {QStringLiteral("describe"),
                 tr("Mark them as conflicted again; their content stays as it is.")}};
        },
        done);
}

// ── Tags ───────────────────────────────────────────────────────────────

void GitEngine::tagCreate(const QString &name, const QString &target, const QString &message,
                          GitSource src, Done done) {
    runAction(
        QStringLiteral("tag_create"), tr("Create tag %1").arg(name), src,
        [name, target, message](GitJobContext &ctx, GitOutcome &o) {
            if (!safeArg(name) ||
                !ctx.git({QStringLiteral("check-ref-format"), QStringLiteral("refs/tags/") + name})
                     .ok) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("\"%1\" can't be a tag name.").arg(name));
                return;
            }
            if (!ctx.revParse(QStringLiteral("refs/tags/") + name).isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("Tag %1 already exists.").arg(name));
                return;
            }
            const QString at = target.isEmpty() ? QStringLiteral("HEAD") : target;
            if (!safeArg(at) || ctx.revParse(at).isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotFound), tr("Unknown commit %1.").arg(at));
                return;
            }
            QStringList args{QStringLiteral("tag")};
            QString msgFile;
            if (!message.isEmpty()) {
                QString err;
                msgFile =
                    ctx.writeTempFile(QStringLiteral("tag-%1.txt").arg(o.entry.id), message, &err);
                if (msgFile.isEmpty()) {
                    fail(o, QLatin1String(GitErrorKind::Failed), err);
                    return;
                }
                args << QStringLiteral("-a") << QStringLiteral("-F") << msgFile;
            }
            args << name << at;
            const GitRunResult r = ctx.act(args);
            if (!msgFile.isEmpty())
                QFile::remove(msgFile);
            if (!r.ok) {
                classify(r, tr("Creating tag %1").arg(name), o);
                return;
            }
            const QString oid = ctx.revParse(QStringLiteral("refs/tags/") + name);
            o.entry.explanation = tr("Labelled %1 as %2.").arg(shortOid(ctx.revParse(at)), name);
            o.entry.undoKind = QStringLiteral("tag_create");
            o.entry.undoData =
                QJsonObject{{QStringLiteral("name"), name},
                            {QStringLiteral("oid"), oid},
                            {QStringLiteral("describe"), tr("Delete tag %1 again.").arg(name)}};
        },
        done);
}

void GitEngine::tagDelete(const QString &name, GitSource src, Done done) {
    runAction(
        QStringLiteral("tag_delete"), tr("Delete tag %1").arg(name), src,
        [name](GitJobContext &ctx, GitOutcome &o) {
            const QString oid =
                safeArg(name) ? ctx.revParse(QStringLiteral("refs/tags/") + name) : QString();
            if (oid.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotFound), tr("There is no tag %1.").arg(name));
                return;
            }
            ctx.protect(o.entry.id, QStringLiteral("tag"), oid);
            const GitRunResult r = ctx.act({QStringLiteral("tag"), QStringLiteral("-d"), name});
            if (!r.ok) {
                classify(r, tr("Deleting tag %1").arg(name), o);
                return;
            }
            o.entry.explanation = tr("Deleted tag %1 on this computer.").arg(name);
            o.entry.undoKind = QStringLiteral("tag_delete");
            o.entry.undoData =
                QJsonObject{{QStringLiteral("name"), name},
                            {QStringLiteral("oid"), oid},
                            {QStringLiteral("describe"), tr("Bring tag %1 back.").arg(name)}};
        },
        done);
}

void GitEngine::tagPush(const QString &remote, const QString &name, GitSource src, Done done) {
    runAction(
        QStringLiteral("tag_push"), tr("Push tag %1 to %2").arg(name, remote), src,
        [remote, name](GitJobContext &ctx, GitOutcome &o) {
            const QString oid =
                safeArg(name) ? ctx.revParse(QStringLiteral("refs/tags/") + name) : QString();
            if (!safeArg(remote) || oid.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotFound), tr("Unknown remote or tag."));
                return;
            }
            GitRunOptions net;
            net.network = true;
            net.progress = true;
            net.timeoutMs = kNetIdleMs;
            const QString spec = QStringLiteral("refs/tags/%1:refs/tags/%1").arg(name);
            const GitRunResult r = ctx.act({QStringLiteral("push"), QStringLiteral("--porcelain"),
                                            QStringLiteral("--progress"), remote, spec},
                                           net);
            if (!r.ok) {
                classify(r, tr("Pushing tag %1").arg(name), o);
                return;
            }
            o.entry.explanation = tr("Uploaded tag %1 to %2.").arg(name, remote);
            o.entry.undoKind = QStringLiteral("tag_push");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("remote"), remote},
                {QStringLiteral("name"), name},
                {QStringLiteral("oid"), oid},
                {QStringLiteral("describe"), tr("Delete tag %1 from %2.").arg(name, remote)}};
            o.entry.undoOptions.append(
                GitUndoOption{QStringLiteral("delete_remote"), tr("Delete the tag from the server"),
                              tr("Others may already have downloaded it."), true, true});
        },
        done);
}

// ── Remotes ────────────────────────────────────────────────────────────

namespace {
bool validRemoteName(const QString &n) {
    static const QRegularExpression re(QStringLiteral("^[A-Za-z0-9][A-Za-z0-9._-]*$"));
    return re.match(n).hasMatch();
}
} // namespace

void GitEngine::remoteAdd(const QString &name, const QString &url, GitSource src, Done done) {
    runAction(
        QStringLiteral("remote_add"), tr("Add server %1").arg(name), src,
        [name, url](GitJobContext &ctx, GitOutcome &o) {
            if (!validRemoteName(name) || !safeArg(url)) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("Use a simple name (like origin) and the repository's address."));
                return;
            }
            const GitRunResult r =
                ctx.act({QStringLiteral("remote"), QStringLiteral("add"), name, url});
            if (!r.ok) {
                classify(r, tr("Adding server %1").arg(name), o);
                if (r.text().contains(QLatin1String("already exists")))
                    o.message = tr("A server named %1 already exists.").arg(name);
                return;
            }
            o.entry.explanation = tr("This repository now knows the server %1 as \"%2\". Fetch "
                                     "or Push to use it.")
                                      .arg(url, name);
            o.entry.undoKind = QStringLiteral("remote_add");
            o.entry.undoData =
                QJsonObject{{QStringLiteral("name"), name},
                            {QStringLiteral("describe"), tr("Remove server %1 again.").arg(name)}};
        },
        done);
}

void GitEngine::remoteRemove(const QString &name, GitSource src, Done done) {
    runAction(
        QStringLiteral("remote_remove"), tr("Remove server %1").arg(name), src,
        [name](GitJobContext &ctx, GitOutcome &o) {
            if (!validRemoteName(name)) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("Unknown server %1.").arg(name));
                return;
            }
            // Everything `remote remove` deletes: its config, its
            // remote-tracking refs and the branches' links to it.
            const QString esc = QRegularExpression::escape(name);
            const GitRunResult cfg = ctx.git({QStringLiteral("config"), QStringLiteral("--local"),
                                              QStringLiteral("-z"), QStringLiteral("--get-regexp"),
                                              QStringLiteral("^remote\\.%1\\.").arg(esc)});
            if (!cfg.ok) {
                fail(o, QLatin1String(GitErrorKind::NotFound),
                     tr("There is no server named %1.").arg(name));
                return;
            }
            QJsonArray config;
            for (const QString &rec : nulSplit(cfg.out)) {
                const int nl = rec.indexOf(QLatin1Char('\n'));
                config.append(
                    QJsonObject{{QStringLiteral("key"), rec.left(nl)},
                                {QStringLiteral("value"), nl < 0 ? QString() : rec.mid(nl + 1)}});
            }
            const GitRunResult br = ctx.git({QStringLiteral("config"), QStringLiteral("--local"),
                                             QStringLiteral("-z"), QStringLiteral("--get-regexp"),
                                             QStringLiteral("^branch\\..*\\.(remote|merge)$")});
            QMap<QString, QString> remoteOf, mergeOf;
            for (const QString &rec : nulSplit(br.out)) {
                const int nl = rec.indexOf(QLatin1Char('\n'));
                const QString key = rec.left(nl), value = rec.mid(nl + 1);
                const QString b = key.mid(7, key.lastIndexOf(QLatin1Char('.')) - 7);
                (key.endsWith(QLatin1String(".remote")) ? remoteOf : mergeOf)[b] = value;
            }
            QJsonArray links;
            for (auto it = remoteOf.constBegin(); it != remoteOf.constEnd(); ++it)
                if (it.value() == name)
                    links.append(QJsonObject{{QStringLiteral("branch"), it.key()},
                                             {QStringLiteral("merge"), mergeOf.value(it.key())}});
            // origin/HEAD names a branch rather than a commit; keep that link.
            QMap<QString, QString> symOf;
            for (const QString &line :
                 lines(ctx.git({QStringLiteral("for-each-ref"),
                                QStringLiteral("--format=%(refname) %(symref)"),
                                QStringLiteral("refs/remotes/%1/").arg(name)})
                           .out)) {
                const int sp = line.indexOf(QLatin1Char(' '));
                if (sp > 0 && sp + 1 < line.size())
                    symOf.insert(line.left(sp), line.mid(sp + 1));
            }
            QJsonArray tracking;
            QStringList keep;
            for (auto it = ctx.before.refs.constBegin(); it != ctx.before.refs.constEnd(); ++it) {
                if (!it.key().startsWith(QStringLiteral("refs/remotes/%1/").arg(name)))
                    continue;
                QJsonObject t{{QStringLiteral("ref"), it.key()}, {QStringLiteral("oid"), it.value()}};
                if (symOf.contains(it.key()))
                    t.insert(QStringLiteral("symref"), symOf.value(it.key()));
                tracking.append(t);
                keep << it.value();
            }
            ctx.protectMany(o.entry.id, QStringLiteral("r"), keep);
            const GitRunResult r =
                ctx.act({QStringLiteral("remote"), QStringLiteral("remove"), name});
            if (!r.ok) {
                classify(r, tr("Removing server %1").arg(name), o);
                return;
            }
            o.entry.explanation = tr("This repository no longer knows the server %1. Nothing on "
                                     "the server changed.")
                                      .arg(name);
            o.entry.undoKind = QStringLiteral("remote_remove");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("name"), name},
                {QStringLiteral("config"), config},
                {QStringLiteral("links"), links},
                {QStringLiteral("tracking"), tracking},
                {QStringLiteral("describe"), tr("Add server %1 back as it was.").arg(name)}};
        },
        done);
}

void GitEngine::remoteRename(const QString &from, const QString &to, GitSource src, Done done) {
    runAction(
        QStringLiteral("remote_rename"), tr("Rename server %1 to %2").arg(from, to), src,
        [from, to](GitJobContext &ctx, GitOutcome &o) {
            if (!validRemoteName(from) || !validRemoteName(to)) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("Use a simple name like origin."));
                return;
            }
            const GitRunResult r =
                ctx.act({QStringLiteral("remote"), QStringLiteral("rename"), from, to});
            if (!r.ok) {
                classify(r, tr("Renaming server %1").arg(from), o);
                return;
            }
            o.entry.explanation = tr("Server %1 is now called %2.").arg(from, to);
            o.entry.undoKind = QStringLiteral("remote_rename");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("from"), from},
                {QStringLiteral("to"), to},
                {QStringLiteral("describe"), tr("Rename server %1 back to %2.").arg(to, from)}};
        },
        done);
}

void GitEngine::remoteSetUrl(const QString &name, const QString &url, GitSource src, Done done) {
    runAction(
        QStringLiteral("remote_set_url"), tr("Change the address of %1").arg(name), src,
        [name, url](GitJobContext &ctx, GitOutcome &o) {
            if (!validRemoteName(name) || !safeArg(url)) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("Enter the repository's address."));
                return;
            }
            const QString prev =
                ctx.git({QStringLiteral("remote"), QStringLiteral("get-url"), name})
                    .outText()
                    .trimmed();
            const GitRunResult r =
                ctx.act({QStringLiteral("remote"), QStringLiteral("set-url"), name, url});
            if (!r.ok) {
                classify(r, tr("Changing the address of %1").arg(name), o);
                return;
            }
            o.entry.explanation = tr("%1 now points to %2.").arg(name, url);
            o.entry.undoKind = QStringLiteral("remote_set_url");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("name"), name},
                {QStringLiteral("url"), prev},
                {QStringLiteral("describe"), tr("Point %1 back to %2.").arg(name, prev)}};
        },
        done);
}

void GitEngine::fetchAll(GitSource src, Done done) {
    runAction(
        QStringLiteral("fetch"), tr("Fetch (Check the server for news)"), src,
        [](GitJobContext &ctx, GitOutcome &o) {
            GitRunOptions net;
            net.network = true;
            net.progress = true;
            net.timeoutMs = kNetIdleMs;
            const GitRunResult r =
                ctx.act({QStringLiteral("fetch"), QStringLiteral("--all"),
                         QStringLiteral("--prune"), QStringLiteral("--progress")},
                        net);
            if (!r.ok) {
                classify(r, tr("Fetch"), o);
                return;
            }
            o.entry.explanation = tr("Downloaded what's new on the servers. Your files and "
                                     "branches didn't change; Pull to bring changes in.");
            o.entry.undoUnavailable = tr("Fetch only downloads; nothing of yours changed.");
        },
        done);
}

void GitEngine::pull(const QString &remote, const QString &branch, GitSource src, Done done) {
    runAction(
        QStringLiteral("pull"), tr("Pull (Get latest)"), src,
        [remote, branch](GitJobContext &ctx, GitOutcome &o) {
            if ((!remote.isEmpty() && !validRemoteName(remote)) ||
                (!branch.isEmpty() && !plainBranchArg(ctx, branch)) ||
                (remote.isEmpty() && !branch.isEmpty())) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("Unknown server or branch."));
                return;
            }
            if (ctx.headBranch().isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("You're not on a branch. Switch to a branch first."));
                return;
            }
            GitRunOptions net;
            net.network = true;
            net.progress = true;
            net.timeoutMs = kNetIdleMs;
            QStringList args{QStringLiteral("pull"), QStringLiteral("--no-rebase"),
                             QStringLiteral("--progress")};
            if (!remote.isEmpty())
                args << remote;
            if (!branch.isEmpty())
                args << branch;
            const GitRunResult r = ctx.act(args, net);
            if (!r.ok && r.text().contains(QLatin1String("no tracking information"))) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("This branch isn't linked to a server branch yet. Push it with \"link "
                        "to server\" first, or choose the server and branch to pull."));
                return;
            }
            finishForward(ctx, o, r, tr("Pull"), QStringLiteral("merging"),
                          tr("Got the latest changes from the server and merged them into your "
                             "branch."));
        },
        done);
}

namespace {
QString defaultRemote(GitJobContext &ctx, const QString &branch) {
    const QString up = ctx.configGet(QStringLiteral("branch.%1.remote").arg(branch));
    if (!up.isEmpty() && up != QLatin1String("."))
        return up;
    const QStringList all = lines(ctx.git({QStringLiteral("remote")}).out);
    if (all.contains(QStringLiteral("origin")))
        return QStringLiteral("origin");
    return all.size() == 1 ? all.first() : QString();
}
} // namespace

void GitEngine::push(const QString &remoteIn, const QString &branchIn, bool setUpstream,
                     GitSource src, Done done) {
    runAction(
        QStringLiteral("push"), tr("Push (Upload)"), src,
        [remoteIn, branchIn, setUpstream](GitJobContext &ctx, GitOutcome &o) {
            const QString branch = branchIn.isEmpty() ? ctx.headBranch() : branchIn;
            if (branch.isEmpty() || !safeArg(branch)) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("You're not on a branch. Switch to a branch first."));
                return;
            }
            const QString local = ctx.revParse(QStringLiteral("refs/heads/") + branch);
            if (local.isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotFound),
                     tr("There is no local branch %1 (make a commit first).").arg(branch));
                return;
            }
            const QString remote = remoteIn.isEmpty() ? defaultRemote(ctx, branch) : remoteIn;
            if (remote.isEmpty() || !validRemoteName(remote)) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("Add a server first (Connect a host), then push."));
                return;
            }
            QString rbranch = branch;
            const QString merge = ctx.configGet(QStringLiteral("branch.%1.merge").arg(branch));
            if (ctx.configGet(QStringLiteral("branch.%1.remote").arg(branch)) == remote &&
                merge.startsWith(QLatin1String("refs/heads/")))
                rbranch = merge.mid(11);
            const QString trackingRef = QStringLiteral("refs/remotes/%1/%2").arg(remote, rbranch);
            const QString trackingBefore = ctx.revParse(trackingRef);
            GitRunOptions net;
            net.network = true;
            net.progress = true;
            net.timeoutMs = kNetIdleMs;
            QStringList args{QStringLiteral("push"), QStringLiteral("--porcelain"),
                             QStringLiteral("--progress")};
            // -u writes the branch's upstream link; Undo puts it back.
            const QJsonObject linkBefore =
                setUpstream ? configRestore(ctx,
                                            {QStringLiteral("branch.%1.remote").arg(branch),
                                             QStringLiteral("branch.%1.merge").arg(branch)},
                                            false)
                            : QJsonObject();
            if (setUpstream)
                args << QStringLiteral("-u");
            const QString dst = QStringLiteral("refs/heads/") + rbranch;
            args << remote << QStringLiteral("refs/heads/%1:%2").arg(branch, dst);
            const GitRunResult r = ctx.act(args, net);
            // Porcelain: "<flag>\t<from>:<to>\t<summary>"
            QChar flag;
            QString summary;
            for (const QString &line : lines(r.out)) {
                const QStringList f = line.split(QLatin1Char('\t'));
                if (f.size() >= 3 && f.at(1).endsWith(QLatin1Char(':') + dst)) {
                    flag = f.at(0).isEmpty() ? QLatin1Char(' ') : f.at(0).at(0);
                    summary = f.at(2);
                }
            }
            if (!r.ok) {
                classify(r, tr("Push"), o);
                return;
            }
            o.data[QStringLiteral("remote")] = remote;
            o.data[QStringLiteral("remote_branch")] = rbranch;
            if (flag == QLatin1Char('=')) {
                o.entry.explanation = tr("The server already had everything; nothing was "
                                         "uploaded.");
                return;
            }
            QString old;
            if (flag != QLatin1Char('*')) {
                const QString prefix = summary.section(QStringLiteral(".."), 0, 0)
                                           .section(QLatin1Char('.'), 0, 0)
                                           .trimmed();
                old = !prefix.isEmpty() && trackingBefore.startsWith(prefix)
                          ? trackingBefore
                          : ctx.revParse(prefix + QStringLiteral("^{commit}"));
            }
            if (!old.isEmpty())
                ctx.protect(o.entry.id, QStringLiteral("old"), old);
            o.data[QStringLiteral("old")] = old;
            o.data[QStringLiteral("new")] = local;
            o.entry.data = o.data;
            o.entry.explanation =
                old.isEmpty()
                    ? tr("Uploaded branch %1 to %2 as a new branch there.").arg(branch, remote)
                    : tr("Uploaded your new commits on %1 to %2 (%3 to %4).")
                          .arg(branch, remote, shortOid(old), shortOid(local));
            o.entry.undoKind = QStringLiteral("push");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("remote"), remote},
                {QStringLiteral("remote_branch"), rbranch},
                {QStringLiteral("branch"), branch},
                {QStringLiteral("old"), old},
                {QStringLiteral("new"), local},
                {QStringLiteral("link_before"), linkBefore},
                {QStringLiteral("describe"), tr("A push can't be taken back silently. Choose "
                                                "Revert and push (safe), or move the server "
                                                "back.")}};
            if (!old.isEmpty())
                o.entry.undoOptions.append(GitUndoOption{
                    QStringLiteral("revert"), tr("Revert and push (safe)"),
                    tr("Makes new commits that undo the uploaded ones and uploads them. History "
                       "is kept, so nobody's copy breaks."),
                    false, false});
            o.entry.undoOptions.append(GitUndoOption{
                QStringLiteral("force_back"),
                old.isEmpty() ? tr("Delete the branch from the server")
                              : tr("Move the server back"),
                old.isEmpty()
                    ? tr("Deletes %1 on %2. Anyone who already downloaded it keeps a copy.")
                          .arg(rbranch, remote)
                    : tr("Moves %1 on %2 back to %3 with --force-with-lease. Anyone who already "
                         "downloaded the new commits will have problems; use only if nobody "
                         "else uses this branch.")
                          .arg(rbranch, remote, shortOid(old)),
                true, true});
        },
        done);
}

void GitEngine::deleteRemoteBranch(const QString &remote, const QString &branch, GitSource src,
                                   Done done) {
    runAction(
        QStringLiteral("remote_branch_delete"), tr("Delete %1 from server %2").arg(branch, remote),
        src,
        [remote, branch](GitJobContext &ctx, GitOutcome &o) {
            if (!validRemoteName(remote) || !safeArg(branch) ||
                !ctx.git({QStringLiteral("check-ref-format"), QStringLiteral("--branch"), branch})
                     .ok) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("Unknown server or branch."));
                return;
            }
            const QString oid =
                ctx.revParse(QStringLiteral("refs/remotes/%1/%2").arg(remote, branch));
            if (!oid.isEmpty())
                ctx.protect(o.entry.id, QStringLiteral("branch"), oid);
            GitRunOptions net;
            net.network = true;
            net.timeoutMs = kNetIdleMs;
            const GitRunResult r = ctx.act({QStringLiteral("push"), QStringLiteral("--porcelain"),
                                            remote, QStringLiteral(":refs/heads/") + branch},
                                           net);
            if (!r.ok) {
                classify(r, tr("Deleting %1 from the server").arg(branch), o);
                return;
            }
            o.entry.explanation = tr("Deleted branch %1 on %2.").arg(branch, remote);
            if (oid.isEmpty()) {
                o.entry.undoUnavailable = tr("Notepatra had no copy of that branch (fetch first "
                                             "next time), so it can't be put back.");
                return;
            }
            o.entry.undoKind = QStringLiteral("remote_branch_delete");
            o.entry.undoData = QJsonObject{
                {QStringLiteral("remote"), remote},
                {QStringLiteral("branch"), branch},
                {QStringLiteral("oid"), oid},
                {QStringLiteral("describe"),
                 tr("Upload branch %1 to %2 again at %3.").arg(branch, remote, shortOid(oid))}};
        },
        done);
}

void GitEngine::clone(const QString &url, const QString &targetDir, GitSource src, Done done,
                      const QString &sshKey, const GitHttpAuth &httpAuth) {
    auto auth = std::make_shared<GitHttpAuth>(httpAuth);
    runAction(
        QStringLiteral("clone"), tr("Clone %1").arg(url), src,
        [url, targetDir, sshKey, auth](GitJobContext &ctx, GitOutcome &o) {
            const QFileInfo fi(targetDir);
            if (!safeArg(url) || targetDir.isEmpty() ||
                (fi.exists() &&
                 (!fi.isDir() || !QDir(targetDir).isEmpty(QDir::AllEntries | QDir::NoDotAndDotDot |
                                                          QDir::Hidden)))) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("Choose a repository address and an empty or new folder."));
                auth->secret.fill('\0');
                return;
            }
            const QString parent = fi.absolutePath();
            QDir().mkpath(parent);
            GitRunOptions net;
            net.network = true;
            net.progress = true;
            net.timeoutMs = kNetIdleMs;
            net.cwd = parent;
            net.httpUrl = url;
            net.httpAuth = *auth;
            QStringList args{QStringLiteral("clone")};
            if (!sshKey.isEmpty()) {
                // For this clone, and kept in the new repository's config.
                // The user's own ssh program from the global settings, not
                // from whichever repository this engine has open.
                net.sshCommand = GitSsh::commandWithKey(
                    ctx.configGet(QStringLiteral("core.sshCommand"), true), sshKey);
                args << QStringLiteral("-c")
                     << QStringLiteral("core.sshCommand=") + net.sshCommand;
            }
            args << QStringLiteral("--progress") << QStringLiteral("--") << url
                 << fi.absoluteFilePath();
            const bool existed = fi.exists();
            const GitRunResult r = ctx.act(args, net);
            net.httpAuth.secret.fill('\0');
            auth->secret.fill('\0');
            if (!r.ok) {
                classify(r, tr("Clone"), o);
                // git cleans up after itself, but not when it is stopped
                // (Cancel, the time limit): what it made goes, so the same
                // folder can be used again. It was new or empty before.
                QDir made(fi.absoluteFilePath());
                if (!existed)
                    made.removeRecursively();
                else
                    for (const QFileInfo &c :
                         made.entryInfoList(QDir::AllEntries | QDir::Hidden | QDir::System |
                                            QDir::NoDotAndDotDot)) {
                        if (c.isDir() && !c.isSymLink())
                            QDir(c.filePath()).removeRecursively();
                        else
                            QFile::remove(c.filePath());
                    }
                return;
            }
            GitRunOptions at;
            at.cwd = fi.absoluteFilePath();
            const QStringList out =
                lines(ctx.git({QStringLiteral("rev-parse"), QStringLiteral("--show-toplevel"),
                               QStringLiteral("--absolute-git-dir")},
                              at)
                          .out);
            o.data[QStringLiteral("root")] = QDir::fromNativeSeparators(out.value(0));
            o.data[QStringLiteral("git_dir")] = QDir::fromNativeSeparators(out.value(1));
            o.entry.data = o.data;
            o.entry.explanation =
                tr("Downloaded the repository into %1.").arg(fi.absoluteFilePath());
            o.entry.undoUnavailable =
                tr("To undo a clone, delete the folder %1.").arg(fi.absoluteFilePath());
        },
        done, false);
}

void GitEngine::init(const QString &dir, GitSource src, Done done) {
    runAction(
        QStringLiteral("init"), tr("Turn on versions for this folder (git init)"), src,
        [dir](GitJobContext &ctx, GitOutcome &o) {
            const QFileInfo fi(dir);
            if (dir.isEmpty() || !fi.isDir()) {
                fail(o, QLatin1String(GitErrorKind::Refused), tr("Choose an existing folder."));
                return;
            }
            GitRunOptions at;
            at.cwd = fi.absoluteFilePath();
            const GitRunResult inside = ctx.git(
                {QStringLiteral("rev-parse"), QStringLiteral("--show-toplevel")}, at);
            if (inside.ok && QFileInfo(inside.outText().trimmed()).canonicalFilePath() ==
                                 fi.canonicalFilePath()) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("Versions are already on for this folder."));
                return;
            }
            const GitRunResult r = ctx.act({QStringLiteral("init"), QStringLiteral("-q")}, at);
            if (!r.ok) {
                classify(r, tr("Turning on versions"), o);
                return;
            }
            const QStringList out =
                lines(ctx.git({QStringLiteral("rev-parse"), QStringLiteral("--show-toplevel"),
                               QStringLiteral("--absolute-git-dir")},
                              at)
                          .out);
            o.data[QStringLiteral("root")] = QDir::fromNativeSeparators(out.value(0));
            o.data[QStringLiteral("git_dir")] = QDir::fromNativeSeparators(out.value(1));
            o.entry.data = o.data;
            o.entry.explanation =
                tr("This folder now keeps versions. Nothing is saved yet: save a version to "
                   "start the timeline.");
            o.entry.undoUnavailable =
                tr("To turn versions off again, delete the hidden .git folder in %1.")
                    .arg(QDir::toNativeSeparators(fi.absoluteFilePath()));
        },
        done, false);
}

// ── Identity and sign-in ───────────────────────────────────────────────

void GitEngine::setIdentity(const QString &name, const QString &email, bool global, GitSource src,
                            Done done) {
    runAction(
        QStringLiteral("identity"), tr("Set your name and email"), src,
        [name, email, global](GitJobContext &ctx, GitOutcome &o) {
            if (name.trimmed().isEmpty() || !email.contains(QLatin1Char('@'))) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("Enter your name and an email address."));
                return;
            }
            if (!global && ctx.root().isEmpty()) {
                fail(o, QLatin1String(GitErrorKind::NotARepo),
                     tr("This folder isn't a git repository."));
                return;
            }
            QJsonObject undo = configRestore(
                ctx, {QStringLiteral("user.name"), QStringLiteral("user.email")}, global);
            const QString scope = global ? QStringLiteral("--global") : QStringLiteral("--local");
            GitRunResult r =
                ctx.act({QStringLiteral("config"), scope, QStringLiteral("--replace-all"),
                         QStringLiteral("user.name"), name.trimmed()});
            if (r.ok)
                r = ctx.act({QStringLiteral("config"), scope, QStringLiteral("--replace-all"),
                             QStringLiteral("user.email"), email.trimmed()});
            if (!r.ok) {
                classify(r, tr("Setting your identity"), o);
                return;
            }
            o.entry.explanation = tr("Your commits will be signed as %1 <%2>.").arg(name, email);
            undo[QStringLiteral("describe")] = tr("Put back the previous name and email.");
            o.entry.undoKind = QStringLiteral("config_restore");
            o.entry.undoData = undo;
        },
        done, false);
}

QString GitEngine::platformCredentialHelper() {
#if defined(Q_OS_WIN)
    return QStringLiteral("manager");
#elif defined(Q_OS_MACOS)
    return QStringLiteral("osxkeychain");
#else
    if (!QStandardPaths::findExecutable(QStringLiteral("git-credential-manager")).isEmpty())
        return QStringLiteral("manager");
    QProcess p;
    p.start(QStringLiteral("git"), {QStringLiteral("--exec-path")});
    if (p.waitForFinished(5000)) {
        const QString exec = QString::fromUtf8(p.readAllStandardOutput()).trimmed();
        if (QFileInfo(QDir(exec).filePath(QStringLiteral("git-credential-libsecret")))
                .isExecutable())
            return QStringLiteral("libsecret");
    }
    if (!QStandardPaths::findExecutable(QStringLiteral("git-credential-libsecret")).isEmpty())
        return QStringLiteral("libsecret");
    // Memory only: remembered for an hour, never written to disk.
    return QStringLiteral("cache --timeout=3600");
#endif
}

void GitEngine::setupCredentialHelper(GitSource src, Done done) {
    runAction(
        QStringLiteral("credential_helper"), tr("Remember me (sign-in)"), src,
        [](GitJobContext &ctx, GitOutcome &o) {
            const QString helper = platformCredentialHelper();
            QJsonObject undo = configRestore(ctx, {QStringLiteral("credential.helper")}, true);
            const GitRunResult r = ctx.act({QStringLiteral("config"), QStringLiteral("--global"),
                                            QStringLiteral("--replace-all"),
                                            QStringLiteral("credential.helper"), helper});
            if (!r.ok) {
                classify(r, tr("Setting up sign-in"), o);
                return;
            }
            o.data[QStringLiteral("helper")] = helper;
            o.entry.explanation =
                helper.startsWith(QLatin1String("cache"))
                    ? tr("Git will remember your sign-in in memory for an hour. No keychain "
                         "helper was found on this computer; nothing is written to disk.")
                    : tr("Git will remember your sign-in in this computer's keychain (%1). "
                         "Notepatra never stores passwords or tokens itself.")
                          .arg(helper);
            undo[QStringLiteral("describe")] = tr("Put back the previous sign-in setting.");
            o.entry.undoKind = QStringLiteral("config_restore");
            o.entry.undoData = undo;
        },
        done, false);
}

void GitEngine::saveHttpCredential(const QString &url, const QString &username,
                                   const QByteArray &secret, GitSource src, Done done) {
    auto sec = std::make_shared<QByteArray>(secret);
    runAction(
        QStringLiteral("credential_save"), tr("Save sign-in in keychain"), src,
        [url, username, sec](GitJobContext &ctx, GitOutcome &o) {
            const bool ok = ctx.approveCredential(url, username, *sec);
            sec->fill('\0');
            if (!ok) {
                fail(o, QLatin1String(GitErrorKind::Failed),
                     tr("Couldn't save your sign-in to this computer's keychain. Your token is "
                        "still remembered in memory until you quit Notepatra."));
                return;
            }
            o.entry.explanation =
                tr("Git saved your sign-in for %1 in this computer's keychain. Notepatra never "
                   "stores passwords or tokens itself.")
                    .arg(QUrl(url).host());
        },
        done, false);
}

void GitEngine::setSshKey(const QString &keyPath, GitSource src, Done done) {
    const QString title = keyPath.isEmpty()
                              ? tr("Let ssh choose the SSH key")
                              : tr("Use the SSH key %1").arg(QFileInfo(keyPath).fileName());
    runAction(
        QStringLiteral("ssh_key"), title, src,
        [keyPath](GitJobContext &ctx, GitOutcome &o) {
            if (!keyPath.isEmpty() &&
                (!safeArg(keyPath) || !GitSsh::inspect(keyPath).isPrivateKey)) {
                fail(o, QLatin1String(GitErrorKind::Refused),
                     tr("%1 isn't an SSH private key.").arg(QDir::toNativeSeparators(keyPath)));
                return;
            }
            const QString key = QStringLiteral("core.sshCommand");
            QJsonObject undo = configRestore(ctx, {key}, false);
            // Only the key changes: an ssh program or options of the user's
            // own (Windows' OpenSSH for its agent, -F, a proxy) stay.
            const QString current = ctx.configGet(key);
            const QString wanted = keyPath.isEmpty() ? GitSsh::commandWithoutKey(current)
                                                     : GitSsh::commandWithKey(current, keyPath);
            const auto setLocal = [&ctx, &key](const QString &value) {
                return ctx.act({QStringLiteral("config"), QStringLiteral("--local"),
                                QStringLiteral("--replace-all"), key, value});
            };
            GitRunResult r;
            if (!wanted.isEmpty()) {
                r = setLocal(wanted);
            } else {
                r = ctx.act({QStringLiteral("config"), QStringLiteral("--local"),
                             QStringLiteral("--unset-all"), key});
                // --unset-all exits 5 when there was nothing to remove.
                if (r.exitCode == 5)
                    r.ok = true;
                // A key named in the global settings would still be used.
                if (r.ok && !GitSsh::keyFromCommand(ctx.configGet(key)).isEmpty())
                    r = setLocal(QStringLiteral("ssh"));
            }
            if (!r.ok) {
                classify(r, tr("Choosing the SSH key"), o);
                return;
            }
            o.data[QStringLiteral("key")] = keyPath;
            o.entry.explanation =
                keyPath.isEmpty()
                    ? tr("ssh chooses the key again for this repository: ssh-agent, "
                         "~/.ssh/config, then the usual key files.")
                    : tr("This repository signs in to servers with the SSH key %1, in "
                         "Notepatra and in your terminal. If the key has a passphrase, "
                         "Notepatra asks for it when it connects.")
                          .arg(QDir::toNativeSeparators(keyPath));
            undo[QStringLiteral("describe")] = tr("Put back the previous SSH key setting.");
            o.entry.undoKind = QStringLiteral("config_restore");
            o.entry.undoData = undo;
        },
        done);
}

void GitEngine::sshKey(std::function<void(const QString &, const QString &)> done) {
    using R = QPair<QString, QString>;
    runQuery<R>(
        [](GitJobContext &ctx) {
            R r;
            if (!ctx.root().isEmpty()) {
                r.second = ctx.configGet(QStringLiteral("core.sshCommand"));
                r.first = GitSsh::keyFromCommand(r.second);
            }
            return r;
        },
        [done](const R &r) { done(r.first, r.second); });
}
