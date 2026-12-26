// Git engine against servers that ask for a password: clone, fetch, pull
// and push through a local HTTP server with basic auth (git http-backend
// behind a small Python server on 127.0.0.1, inside the test's own folder),
// and over ssh to a port nothing listens on.
//
// For each: it works with the right credentials; with a wrong password or
// none it fails at once in plain words (never a prompt: no terminal, no
// askpass program, ssh in batch mode), a server that hangs can be
// cancelled, a server error is reported; and a password or token never ends
// up in what Notepatra writes (activity log, its own files, the outcome
// handed to the UI and to MCP clients). git itself keeps an address you
// typed with a password in .git/config; that is reported, not judged here.
//
// Needs python3 (or python) and git-http-backend; without them the HTTP
// part is skipped and says so. An ssh server is not started: the cases that
// need one (a key that's refused, a host key that changed) print SKIP.
//
// NOTEPATRA_AUTH_SLOW=1 also waits out the 2-minute "no answer" limit.

#include "src/git_engine.h"

#include <QCoreApplication>
#include <QDir>
#include <QDirIterator>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QProcess>
#include <QStandardPaths>
#include <QTcpServer>
#include <QTemporaryDir>
#include <QThread>

#include <cstdio>
#include <functional>
#include <memory>

static int g_pass = 0, g_fail = 0;

static void check(const QString &what, bool ok, const QString &detail = QString()) {
    if (ok) {
        ++g_pass;
        std::printf("  [PASS] %s\n", qPrintable(what));
    } else {
        ++g_fail;
        std::printf("  [FAIL] %s\n", qPrintable(what));
        if (!detail.isEmpty())
            std::printf("         %s\n", qPrintable(detail.left(3000)));
    }
    std::fflush(stdout);
}

static void skip(const QString &what, const QString &why) {
    std::printf("  SKIP [%s]: %s\n", qPrintable(what), qPrintable(why));
    std::fflush(stdout);
}

static bool waitFor(const std::function<bool()> &cond, int ms) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        if (cond())
            return true;
        QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
    }
    return cond();
}

struct Sh {
    bool ok = false;
    QString out, err;
};

static Sh git(const QString &dir, const QStringList &args) {
    QProcess p;
    p.setWorkingDirectory(dir);
    p.start("git", args);
    Sh s;
    if (!p.waitForStarted(10000))
        return s;
    p.closeWriteChannel();
    p.waitForFinished(120000);
    s.out = QString::fromUtf8(p.readAllStandardOutput()).trimmed();
    s.err = QString::fromUtf8(p.readAllStandardError()).trimmed();
    s.ok = p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
    return s;
}

static void put(const QString &path, const QByteArray &bytes, bool exec = false) {
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile f(path);
    f.open(QIODevice::WriteOnly | QIODevice::Truncate);
    f.write(bytes);
    f.close();
    if (exec)
        QFile::setPermissions(path, QFile::permissions(path) | QFileDevice::ExeOwner |
                                        QFileDevice::ExeUser);
}

static QByteArray slurp(const QString &path) {
    QFile f(path);
    return f.open(QIODevice::ReadOnly) ? f.readAll() : QByteArray();
}

static GitOutcome runAndWait(const std::function<void(GitEngine::Done)> &start, int ms = 300000) {
    auto done = std::make_shared<bool>(false);
    auto out = std::make_shared<GitOutcome>();
    start([done, out](const GitOutcome &o) {
        *out = o;
        *done = true;
    });
    if (!waitFor([done] { return *done; }, ms)) {
        GitOutcome t;
        t.errorKind = "test_timeout";
        t.message = "TEST TIMEOUT (engine never answered)";
        return t;
    }
    return *out;
}

static QString describe(const GitOutcome &o) {
    return QString("ok=%1 kind=%2 msg=%3").arg(o.ok).arg(o.errorKind, o.message.left(600));
}

static void openEngine(GitEngine &e) {
    bool done = false;
    e.whenOpen([&](bool, const QString &) { done = true; });
    waitFor([&] { return done; }, 120000);
}

// ── What must never hold a secret ──────────────────────────────────────

static const char *const kPass = "Np-s3cr3t-Pa55";
static const char *const kToken = "nptok0123456789abcdefghijklmnopqrstuv";

static QStringList secretsIn(const QString &text) {
    QStringList found;
    for (const char *s : {kPass, kToken})
        if (text.contains(QLatin1String(s)))
            found << QLatin1String(s);
    return found;
}

static QString outcomeText(const GitOutcome &o) {
    return o.message + "\n" + QString::fromUtf8(QJsonDocument(o.data).toJson()) + "\n" +
           QString::fromUtf8(QJsonDocument(o.entry.toJson()).toJson());
}

// Files under dir (recursively) that hold a secret.
static QStringList filesWithSecrets(const QString &dir) {
    QStringList out;
    QDirIterator it(dir, QDir::Files | QDir::Hidden | QDir::NoDotAndDotDot,
                    QDirIterator::Subdirectories);
    while (it.hasNext()) {
        const QString f = it.next();
        if (!secretsIn(QString::fromUtf8(slurp(f))).isEmpty())
            out << f;
    }
    return out;
}

static void noSecrets(const QString &tag, GitEngine &e, const GitOutcome &o,
                      const QString &repo = QString()) {
    const QStringList inOutcome = secretsIn(outcomeText(o));
    check(tag + ": no password or token in the outcome (UI, MCP)", inOutcome.isEmpty(),
          outcomeText(o).left(1500));
    QString log;
    for (const GitActivityEntry &en : e.activity().entries())
        log += QString::fromUtf8(QJsonDocument(en.toJson()).toJson());
    check(tag + ": none in the activity log in memory", secretsIn(log).isEmpty(), log.left(1500));
    if (!repo.isEmpty()) {
        const QStringList files = filesWithSecrets(repo + "/.git/notepatra");
        check(tag + ": none in Notepatra's files in the repository", files.isEmpty(),
              files.join(", "));
    }
}

// ── The server ─────────────────────────────────────────────────────────

// /open/<repo> read-only, /locked/<repo> needs alice + the password (and may
// push), /fail/ answers 500, /hang/ never answers.
static const char kServer[] = R"PY(
import base64, http.server, os, subprocess, sys, time

root, portfile, user, pw, backend = sys.argv[1:6]
want = 'Basic ' + base64.b64encode((user + ':' + pw).encode()).decode()

class H(http.server.BaseHTTPRequestHandler):
    protocol_version = 'HTTP/1.1'

    def log_message(self, *a):
        pass

    def body(self):
        if self.headers.get('Transfer-Encoding', '').lower() == 'chunked':
            out = b''
            while True:
                n = int(self.rfile.readline().strip().split(b';')[0], 16)
                if n == 0:
                    while self.rfile.readline() not in (b'\r\n', b'\n', b''):
                        pass
                    return out
                out += self.rfile.read(n)
                self.rfile.readline()
        n = int(self.headers.get('Content-Length') or 0)
        return self.rfile.read(n) if n else b''

    def reply(self, code, headers=(), data=b''):
        self.send_response(code)
        for k, v in headers:
            self.send_header(k, v)
        self.send_header('Content-Length', str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def go(self):
        path, _, query = self.path.partition('?')
        data = self.body()
        if path.startswith('/hang/'):
            time.sleep(3600)
            return
        if path.startswith('/fail/'):
            return self.reply(500, [('Content-Type', 'text/plain')], b'the server broke\n')
        remote_user = ''
        if path.startswith('/locked/'):
            if self.headers.get('Authorization', '') != want:
                return self.reply(401, [('WWW-Authenticate', 'Basic realm="notepatra test"')])
            remote_user = user
            path = path[len('/locked'):]
        elif path.startswith('/open/'):
            path = path[len('/open'):]
        else:
            return self.reply(404)
        env = dict(os.environ)
        env.update({'GIT_PROJECT_ROOT': root, 'GIT_HTTP_EXPORT_ALL': '1', 'PATH_INFO': path,
                    'QUERY_STRING': query, 'REQUEST_METHOD': self.command,
                    'CONTENT_TYPE': self.headers.get('Content-Type', ''),
                    'CONTENT_LENGTH': str(len(data)), 'REMOTE_USER': remote_user,
                    'REMOTE_ADDR': '127.0.0.1'})
        if self.headers.get('Git-Protocol'):
            env['GIT_PROTOCOL'] = self.headers['Git-Protocol']
        if self.headers.get('Content-Encoding'):
            env['HTTP_CONTENT_ENCODING'] = self.headers['Content-Encoding']
        p = subprocess.run([backend], input=data, env=env, stdout=subprocess.PIPE,
                           stderr=subprocess.DEVNULL)
        out = p.stdout
        sep, skip = out.find(b'\r\n\r\n'), 4
        if sep < 0:
            sep, skip = out.find(b'\n\n'), 2
        head, rest = out[:sep], out[sep + skip:]
        code, headers = 200, []
        for line in head.decode('latin-1').splitlines():
            k, _, v = line.partition(':')
            if k.lower() == 'status':
                code = int(v.strip().split()[0])
            elif k and k.lower() != 'content-length':
                headers.append((k, v.strip()))
        self.reply(code, headers, rest)

    do_GET = do_POST = go

class S(http.server.ThreadingHTTPServer):
    daemon_threads = True

s = S(('127.0.0.1', 0), H)
with open(portfile + '.tmp', 'w') as f:
    f.write(str(s.server_address[1]))
os.replace(portfile + '.tmp', portfile)
s.serve_forever()
)PY";

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    QTemporaryDir tmp;
    if (!tmp.isValid())
        return 2;
    // Scripts (they hold the password by design) live apart from what is
    // scanned: the home folder and the repositories' Notepatra files.
    const QString bin = tmp.path() + "/bin";
    const QString home = tmp.path() + QString::fromUtf8("/home ü");
    const QString work = tmp.path() + QString::fromUtf8("/work नमस्ते");
    QDir().mkpath(bin);
    QDir().mkpath(home + "/.config");
    QDir().mkpath(work);
    const QString cfg = home + "/gitconfig";
    const QString marker = tmp.path() + "/prompted";
    const bool posix =
#ifdef Q_OS_WIN
        false;
#else
        true;
#endif
    // A prompt program that, if git ever ran it, leaves a mark and answers
    // wrong: the engine must never let git ask.
    put(bin + "/askpass.sh", "#!/bin/sh\necho asked >> '" + marker.toUtf8() + "'\necho nope\n",
        true);
    put(bin + "/helper-good.sh",
        QByteArray("#!/bin/sh\ntest \"$1\" = get || exit 0\ncat >/dev/null\n"
                   "echo username=alice\necho password=") +
            kPass + "\n",
        true);
    put(bin + "/helper-wrong.sh",
        "#!/bin/sh\ntest \"$1\" = get || exit 0\ncat >/dev/null\n"
        "echo username=alice\necho password=wrong-password\n",
        true);
    auto config = [&](const QString &helper) {
        QByteArray c = "[user]\n\tname = Auth Test\n\temail = auth@example.invalid\n"
                       "[init]\n\tdefaultBranch = main\n[gc]\n\tauto = 0\n"
                       "[core]\n\taskPass = " +
                       (bin + "/askpass.sh").toUtf8() + "\n";
        if (!helper.isEmpty())
            c += "[credential]\n\thelper = " + (bin + "/" + helper).toUtf8() + "\n";
        put(cfg, c);
    };
    config(QString());
    qputenv("HOME", home.toUtf8());
    qputenv("XDG_CONFIG_HOME", (home + "/.config").toUtf8());
    qputenv("GIT_CONFIG_GLOBAL", cfg.toUtf8());
    qputenv("GIT_CONFIG_NOSYSTEM", "1");
    qputenv("GIT_ASKPASS", (bin + "/askpass.sh").toUtf8());
    qputenv("SSH_ASKPASS", (bin + "/askpass.sh").toUtf8());
    qputenv("SSH_ASKPASS_REQUIRE", "force");
    qputenv("DISPLAY", ":0");
    // The engine has to turn the terminal prompt off itself.
    for (const char *v : {"GIT_TERMINAL_PROMPT", "GIT_DIR", "GIT_WORK_TREE", "GIT_INDEX_FILE",
                          "GIT_SSH", "GIT_SSH_COMMAND", "GCM_INTERACTIVE"})
        qunsetenv(v);
    auto prompted = [&] { return QFileInfo::exists(marker); };

    if (!git(work, {"--version"}).ok) {
        std::printf("SKIP: git is not installed\n\n0 passed, 0 failed\n");
        return 0;
    }

    // ── HTTP with basic auth ───────────────────────────────────────────
    std::printf("== http with basic auth ==\n");
    QString python = QStandardPaths::findExecutable("python3");
    if (python.isEmpty())
        python = QStandardPaths::findExecutable("python");
    const QString execPath = git(work, {"--exec-path"}).out;
    QString backend = execPath + "/git-http-backend";
    if (!posix)
        backend += ".exe";
    std::unique_ptr<QProcess> server;
    QString url; // http://127.0.0.1:<port>
    if (python.isEmpty()) {
        skip("http", "python3 is not installed, so there is no local HTTP server to test against");
    } else if (!QFileInfo(backend).isFile()) {
        skip("http", "git-http-backend is not there (" + backend + ")");
    } else {
        const QString root = work + "/served";
        const QString src = work + "/src";
        QDir().mkpath(src);
        git(src, {"init", "-q"});
        put(src + "/readme.md", "served\n");
        git(src, {"add", "-A"});
        git(src, {"commit", "-q", "-m", "first"});
        QDir().mkpath(root);
        git(work, {"clone", "-q", "--bare", src, root + "/r.git"});
        put(bin + "/serve.py", kServer);
        const QString portFile = tmp.path() + "/port";
        server.reset(new QProcess);
        server->setProcessChannelMode(QProcess::ForwardedErrorChannel);
        server->start(python, {"-I", bin + "/serve.py", root, portFile, "alice",
                               QString::fromLatin1(kPass), backend});
        const bool up = waitFor([&] { return QFileInfo::exists(portFile); }, 20000);
        check("the local HTTP server starts", up);
        if (up)
            url = "http://127.0.0.1:" + QString::fromUtf8(slurp(portFile)).trimmed();
    }

    if (!url.isEmpty()) {
        QElapsedTimer clock;
        const QString nowhere = work + "/nowhere";
        QDir().mkpath(nowhere);
        GitEngine outside(nowhere); // clones start from no repository
        openEngine(outside);
        auto cloneTo = [&](const QString &from, const QString &dest) {
            return runAndWait(
                [&](GitEngine::Done d) { outside.clone(from, dest, GitSource::Button, d); });
        };

        // An open repository, no credentials needed.
        config(QString());
        GitOutcome o = cloneTo(url + "/open/r.git", work + "/open clone");
        check("clone an open repository", o.ok && QFileInfo::exists(work + "/open clone/readme.md"),
              describe(o));

        // Locked: the right password from a credential helper.
        config("helper-good.sh");
        const QString mine = work + "/my clone";
        o = cloneTo(url + "/locked/r.git", mine);
        check("clone with the right password (credential helper)",
              o.ok && QFileInfo::exists(mine + "/readme.md"), describe(o));
        noSecrets("clone", outside, o, mine);

        GitEngine e(mine);
        openEngine(e);
        put(mine + "/mine.txt", "pushed with a password\n");
        git(mine, {"add", "mine.txt"});
        git(mine, {"commit", "-q", "-m", "mine"});
        o = runAndWait(
            [&](GitEngine::Done d) { e.push(QString(), QString(), false, GitSource::Button, d); });
        check("push with the right password", o.ok, describe(o));
        check("the server has the commit",
              git(work, {"--git-dir", work + "/served/r.git", "rev-parse", "main"}).out ==
                  git(mine, {"rev-parse", "HEAD"}).out);
        // A teammate pushes; fetch and pull bring it.
        const QString mate = work + "/teammate";
        git(work, {"clone", "-q", url + "/locked/r.git", mate});
        put(mate + "/theirs.txt", "from a teammate\n");
        git(mate, {"add", "theirs.txt"});
        git(mate, {"commit", "-q", "-m", "theirs"});
        git(mate, {"push", "-q", "origin", "main"});
        o = runAndWait([&](GitEngine::Done d) { e.fetchAll(GitSource::Button, d); });
        check("fetch with the right password", o.ok, describe(o));
        o = runAndWait(
            [&](GitEngine::Done d) { e.pull(QString(), QString(), GitSource::Button, d); });
        check("pull with the right password", o.ok && QFileInfo::exists(mine + "/theirs.txt"),
              describe(o));
        noSecrets("push, fetch and pull", e, o, mine);
        check("no prompt so far", !prompted());

        // A wrong password, then none at all: fast, plain, no prompt.
        for (const QString &helper : {QString("helper-wrong.sh"), QString()}) {
            const QString what = helper.isEmpty() ? "no password" : "a wrong password";
            config(helper);
            clock.restart();
            o = cloneTo(url + "/locked/r.git", work + "/denied " + what);
            const qint64 ms = clock.elapsed();
            check("clone with " + what + " fails at once, asking to sign in",
                  !o.ok && o.errorKind == GitErrorKind::NeedsSignIn && ms < 30000 &&
                      !o.message.trimmed().isEmpty(),
                  describe(o) + QString(" (%1 ms)").arg(ms));
            check("clone with " + what + " leaves no folder behind",
                  !QFileInfo::exists(work + "/denied " + what) ||
                      QDir(work + "/denied " + what)
                          .isEmpty(QDir::AllEntries | QDir::Hidden | QDir::NoDotAndDotDot));
            clock.restart();
            o = runAndWait([&](GitEngine::Done d) { e.fetchAll(GitSource::Button, d); });
            check("fetch with " + what + " fails at once, asking to sign in",
                  !o.ok && o.errorKind == GitErrorKind::NeedsSignIn && clock.elapsed() < 30000,
                  describe(o));
            o = runAndWait([&](GitEngine::Done d) {
                e.push(QString(), QString(), false, GitSource::Button, d);
            });
            check("push with " + what + " fails, never hangs",
                  !o.ok || o.message.contains("already"), describe(o));
            check("no prompt with " + what, !prompted());
        }

        // A password typed into the address.
        config(QString());
        const QString withPass = url;
        QString secretUrl = withPass;
        secretUrl.replace("http://", QString("http://alice:%1@").arg(QLatin1String(kPass)));
        const QString typed = work + "/typed clone";
        o = cloneTo(secretUrl + "/locked/r.git", typed);
        check("clone with the password in the address", o.ok, describe(o));
        noSecrets("clone with the password in the address", outside, o, typed);
        if (secretsIn(QString::fromUtf8(slurp(typed + "/.git/config"))).isEmpty())
            std::printf("  INFO: git did not keep the password in .git/config\n");
        else
            std::printf("  INFO: git itself keeps the address with the password in "
                        ".git/config (remote.origin.url); Notepatra never shows or logs it\n");
        GitEngine t(typed);
        openEngine(t);
        o = runAndWait([&](GitEngine::Done d) { t.fetchAll(GitSource::Button, d); });
        check("fetch through the address with the password", o.ok, describe(o));
        noSecrets("fetch through the address with the password", t, o, typed);
        // Setting an address with a password, then back to one without:
        // the second one's Undo would have to keep the password.
        o = runAndWait([&](GitEngine::Done d) {
            e.remoteSetUrl("origin", secretUrl + "/locked/r.git", GitSource::Button, d);
        });
        check("set an address with a password", o.ok, describe(o));
        noSecrets("set an address with a password", e, o, mine);
        o = runAndWait([&](GitEngine::Done d) {
            e.remoteSetUrl("origin", url + "/locked/r.git", GitSource::Button, d);
        });
        const GitActivityEntry *en = e.activity().find(o.entryId);
        check("its Undo is off, saying why (no copy of passwords is kept)",
              o.ok && en && !en->canUndo() && en->undoUnavailable.contains("password"),
              describe(o) + (en ? " / " + en->undoUnavailable : QString()));
        noSecrets("set the address back", e, o, mine);
        // A token as the user name in an address (as hosting sites hand out).
        o = runAndWait([&](GitEngine::Done d) {
            e.remoteAdd("tokened", QString("https://%1@git.example.invalid/r.git").arg(kToken),
                        GitSource::Button, d);
        });
        check("add a server whose address carries a token", o.ok, describe(o));
        noSecrets("add a server with a token", e, o, mine);
        en = e.activity().find(o.entryId);
        check("its Undo (remove it again) stays", en && en->canUndo());

        // The server breaks, or never answers.
        config("helper-good.sh");
        clock.restart();
        o = cloneTo(url + "/fail/r.git", work + "/broken");
        check("a server error is reported at once",
              !o.ok && clock.elapsed() < 30000 && !o.message.trimmed().isEmpty(), describe(o));
        const QString hung = work + "/hung clone";
        clock.restart();
        bool cancelled = false;
        o = runAndWait([&](GitEngine::Done d) {
            outside.clone(url + "/hang/r.git", hung, GitSource::Button, d);
            QElapsedTimer w;
            w.start();
            while (w.elapsed() < 2000)
                QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
            outside.cancelRunning();
            cancelled = true;
        });
        check("a clone from a server that never answers can be cancelled",
              cancelled && !o.ok && o.errorKind == GitErrorKind::Cancelled &&
                  clock.elapsed() < 30000,
              describe(o) + QString(" (%1 ms)").arg(clock.elapsed()));
        check("a cancelled clone leaves no half-made folder",
              !QFileInfo::exists(hung) ||
                  QDir(hung).isEmpty(QDir::AllEntries | QDir::Hidden | QDir::NoDotAndDotDot),
              QDir(hung)
                  .entryList(QDir::AllEntries | QDir::Hidden | QDir::NoDotAndDotDot)
                  .join(", "));
        o = cloneTo(url + "/open/r.git", hung);
        check("cloning into that folder again works", o.ok, describe(o));
        if (qEnvironmentVariableIntValue("NOTEPATRA_AUTH_SLOW") > 0) {
            GitEngine h(mine);
            openEngine(h);
            git(mine, {"remote", "add", "hang", url + "/hang/r.git"});
            clock.restart();
            o = runAndWait([&](GitEngine::Done d) { h.fetchAll(GitSource::Button, d); }, 400000);
            check("with no answer at all, fetch stops by itself", !o.ok && clock.elapsed() < 300000,
                  describe(o) + QString(" (%1 ms)").arg(clock.elapsed()));
            git(mine, {"remote", "remove", "hang"});
        } else {
            skip("no answer for 2 minutes", "set NOTEPATRA_AUTH_SLOW=1 to wait out the limit");
        }
        check("no prompt at all over HTTP", !prompted());
        const QStringList inHome = filesWithSecrets(home);
        check("no password or token anywhere in the home folder", inHome.isEmpty(),
              inHome.join(", "));
    }

    // ── ssh ────────────────────────────────────────────────────────────
    std::printf("== ssh ==\n");
    if (QStandardPaths::findExecutable("ssh").isEmpty()) {
        skip("ssh", "ssh is not installed");
    } else {
        // A port nothing listens on.
        quint16 port = 0;
        {
            QTcpServer probe;
            if (probe.listen(QHostAddress::LocalHost, 0))
                port = probe.serverPort();
        }
        const QString nowhere = work + "/ssh nowhere";
        QDir().mkpath(nowhere);
        GitEngine outside(nowhere);
        openEngine(outside);
        config(QString());
        QElapsedTimer clock;
        clock.start();
        const GitOutcome o = runAndWait([&](GitEngine::Done d) {
            outside.clone(QString("ssh://git@127.0.0.1:%1/r.git").arg(port), work + "/ssh clone",
                          GitSource::Button, d);
        });
        check("ssh to a closed port fails at once, in words",
              !o.ok && clock.elapsed() < 30000 && !o.message.trimmed().isEmpty(),
              describe(o) + QString(" (%1 ms)").arg(clock.elapsed()));
        check("no prompt over ssh", !prompted());
    }
    if (QStandardPaths::findExecutable("sshd").isEmpty() && !QFileInfo::exists("/usr/sbin/sshd"))
        skip("ssh server", "sshd is not installed: clone, fetch, pull and push over ssh, a key "
                           "the server refuses and a host key that changed are not covered here");
    else
        skip("ssh server", "an ssh server is not started by this test yet");

    if (server) {
        server->kill();
        server->waitForFinished(5000);
    }
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
