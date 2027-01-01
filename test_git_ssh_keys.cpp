// Tahni over SSH with a key the user picks (v0.1.142): reading key files
// (any name, locked or not, OpenSSH or the older PEM format, with or
// without the .pub), the core.sshCommand that names a key, GitAskpass (ssh
// asks Notepatra for a passphrase through a local socket: right token and a
// passphrase prompt only), and a real sshd on 127.0.0.1 with a locked key
// named "work gitlab key" kept outside ~/.ssh: test, clone, push and fetch
// with it; a passphrase remembered or not; Cancel; a key the server
// refuses; the time limit pausing while the user types; and the passphrase
// never in the activity log, the outcome, git's config or the home folder.
//
// Needs ssh-keygen for the key part and sshd + ssh for the server part
// (NOTEPATRA_TEST_SSHD=/path/to/sshd to point at one); without them those
// parts print SKIP. The server part runs on Linux only.

#include "src/git_engine.h"
#include "src/git_ssh.h"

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
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QTimer>

#include <cstdio>
#include <functional>
#include <memory>
#include "test_env.h"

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

// CI sets NOTEPATRA_TEST_REQUIRE_SSHD=1 on Linux, where it installs
// openssh-server: there a server part that can't run is a failure, not a
// quiet skip.
static void serverSkip(const QString &why) {
    if (qEnvironmentVariableIsSet("NOTEPATRA_TEST_REQUIRE_SSHD"))
        check("the ssh server part ran (NOTEPATRA_TEST_REQUIRE_SSHD is set)", false, why);
    else
        skip("ssh server", why);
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
    int code = -1;
    QString out, err;
};

// Qt on macOS hands a program its arguments decomposed ("ü" as u + U+0308),
// so a path sh prints back is in that form there. Elsewhere: the bytes.
static QString shForm(const QString &s) {
#ifdef Q_OS_DARWIN
    return s.normalized(QString::NormalizationForm_C);
#else
    return s;
#endif
}

static Sh run(const QString &program, const QStringList &args, const QString &dir = QString(),
              const QProcessEnvironment &env = QProcessEnvironment::systemEnvironment()) {
    QProcess p;
    if (!dir.isEmpty())
        p.setWorkingDirectory(dir);
    p.setProcessEnvironment(env);
    p.start(program, args);
    Sh s;
    if (!p.waitForStarted(10000))
        return s;
    p.closeWriteChannel();
    // Events keep flowing: the askpass server lives on this thread.
    waitFor([&p] { return p.state() == QProcess::NotRunning; }, 120000);
    s.out = QString::fromUtf8(p.readAllStandardOutput());
    s.err = QString::fromUtf8(p.readAllStandardError()).trimmed();
    s.code = p.exitCode();
    s.ok = p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
    return s;
}

static Sh git(const QString &dir, const QStringList &args) {
    return run("git", args, dir);
}

static QByteArray slurp(const QString &path) {
    QFile f(path);
    return f.open(QIODevice::ReadOnly) ? f.readAll() : QByteArray();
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

static GitOutcome runAndWait(const std::function<void(GitEngine::Done)> &start, int ms = 120000) {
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

// Files under dir whose bytes hold `secret`.
static QStringList filesHolding(const QString &dir, const QByteArray &secret) {
    QStringList found;
    QDirIterator it(dir, QDir::Files | QDir::Hidden | QDir::System, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        const QString f = it.next();
        if (QFileInfo(f).size() < 64 * 1024 * 1024 && slurp(f).contains(secret))
            found << f;
    }
    return found;
}

// ── The fake passphrase dialog ─────────────────────────────────────────

struct FakeUser {
    int asked = 0;
    QList<GitAskpassRequest> requests;
    QByteArray answer;    // empty = Cancel
    bool remember = false;
    int delayMs = 0;
    std::shared_ptr<GitAskpassPrompt> held; // kept open, never answered
    bool hold = false;
    bool closedSeen = false;
};

static FakeUser g_user;

static void installFakeUser() {
    GitAskpass::setProvider([](std::shared_ptr<GitAskpassPrompt> p) {
        ++g_user.asked;
        g_user.requests << p->request;
        p->onClosed = [] { g_user.closedSeen = true; };
        if (g_user.hold) {
            g_user.held = p;
            return;
        }
        auto reply = [p]() {
            if (g_user.answer.isEmpty())
                p->refuse();
            else
                p->answer(g_user.answer, g_user.remember);
        };
        if (g_user.delayMs > 0)
            QTimer::singleShot(g_user.delayMs, reply);
        else
            reply();
    });
}

// ── Key files ──────────────────────────────────────────────────────────

static QString keygen(const QString &path, const QStringList &extra) {
    QFile::remove(path);
    QFile::remove(path + ".pub");
    const Sh s = run("ssh-keygen", QStringList{"-q", "-f", path, "-C", "test@example.invalid"} +
                                       extra);
    return s.ok ? QString() : s.err;
}

static QString fingerprintByKeygen(const QString &pubPath) {
    const Sh s = run("ssh-keygen", {"-l", "-E", "sha256", "-f", pubPath});
    return s.ok ? s.out.section(' ', 1, 1) : QString();
}

static void testKeyFiles(const QString &root) {
    std::printf("== key files ==\n");
    if (QStandardPaths::findExecutable("ssh-keygen").isEmpty()) {
        skip("key files", "ssh-keygen is not installed");
        return;
    }
    const QString dir = root + "/keys";
    QDir().mkpath(dir);
    QString err;
    err += keygen(dir + "/id_ed25519", {"-t", "ed25519", "-N", ""});
    err += keygen(dir + "/work gitlab key", {"-t", "ed25519", "-N", "correct horse"});
    err += keygen(dir + "/legacy_rsa", {"-t", "rsa", "-b", "2048", "-m", "PEM", "-N", "old pw"});
    err += keygen(dir + "/ecdsa_nopub", {"-t", "ecdsa", "-N", ""});
    check("ssh-keygen made the test keys", err.isEmpty(), err);
    // What the public half says, before it goes.
    const Sh ecdsaPub = run("ssh-keygen", {"-y", "-f", dir + "/ecdsa_nopub"});
    QFile::remove(dir + "/ecdsa_nopub.pub");
    put(dir + "/known_hosts", "[127.0.0.1]:22 ssh-ed25519 AAAAC3NzaC1lZDI1NTE5AAAAIA\n");
    put(dir + "/config", "Host *\n  ServerAliveInterval 30\n");
    put(dir + "/notes.txt", QByteArray(200, 'x'));
    put(dir + "/orphan.pub", slurp(dir + "/id_ed25519.pub"));

    const QList<GitSsh::KeyInfo> keys = GitSsh::keysIn(dir);
    QStringList names;
    for (const GitSsh::KeyInfo &k : keys)
        names << QFileInfo(k.path).fileName();
    check("every private key is listed, whatever its name, and nothing else",
          names == QStringList({"ecdsa_nopub", "id_ed25519", "legacy_rsa", "work gitlab key"}),
          names.join(" | "));
    auto find = [&](const QString &name) {
        for (const GitSsh::KeyInfo &k : keys)
            if (QFileInfo(k.path).fileName() == name)
                return k;
        return GitSsh::KeyInfo();
    };
    const GitSsh::KeyInfo plain = find("id_ed25519"), work = find("work gitlab key"),
                          legacy = find("legacy_rsa"), nopub = find("ecdsa_nopub");
    check("a key without a passphrase reads as not locked", !plain.encrypted);
    check("a key with a passphrase reads as locked", work.encrypted && work.opensshFormat);
    check("an old PEM key with a passphrase reads as locked", legacy.encrypted &&
                                                                   !legacy.opensshFormat &&
                                                                   legacy.type == "RSA");
    check("types are named", plain.type == "ED25519" && work.type == "ED25519" &&
                                 nopub.type == "ECDSA",
          plain.type + " " + work.type + " " + nopub.type);
    check("the fingerprint is ssh-keygen's",
          !plain.fingerprint.isEmpty() &&
              plain.fingerprint == fingerprintByKeygen(dir + "/id_ed25519.pub") &&
              work.fingerprint == fingerprintByKeygen(dir + "/work gitlab key.pub"),
          plain.fingerprint + " / " + work.fingerprint);
    check("the public line comes from the .pub, with its comment",
          work.publicLine == QString::fromUtf8(slurp(dir + "/work gitlab key.pub")).trimmed(),
          work.publicLine);
    check("without a .pub the public half is read from the key file itself",
          ecdsaPub.ok && ecdsaPub.out.section(' ', 0, 1) == nopub.publicLine.section(' ', 0, 1),
          nopub.publicLine + " vs " + ecdsaPub.out);
    put(root + "/derived.pub", nopub.publicLine.toUtf8() + "\n");
    check("and its fingerprint is right too",
          nopub.fingerprint == fingerprintByKeygen(root + "/derived.pub"), nopub.fingerprint);
    check("a .pub file is not a private key", !GitSsh::inspect(dir + "/orphan.pub").isPrivateKey);
    check("known_hosts is not a key", !GitSsh::inspect(dir + "/known_hosts").isPrivateKey);
    check("a missing file is not a key", !GitSsh::inspect(dir + "/nope").isPrivateKey);
    put(dir + "/broken", "-----BEGIN OPENSSH PRIVATE KEY-----\nbm90IGEga2V5\n"
                         "-----END OPENSSH PRIVATE KEY-----\n");
    check("a damaged key file is not listed", !GitSsh::inspect(dir + "/broken").isPrivateKey);
#ifndef Q_OS_WIN
    // A key copied from Downloads or another computer: readable by others.
    QFile::setPermissions(dir + "/id_ed25519", QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                                                   QFileDevice::ReadGroup |
                                                   QFileDevice::ReadOther);
    check("a key other people can read is flagged", GitSsh::inspect(dir + "/id_ed25519").tooOpen);
    check("Make it private fixes it", GitSsh::makePrivate(dir + "/id_ed25519") &&
                                          !GitSsh::inspect(dir + "/id_ed25519").tooOpen);
#endif
}

static void testCommands(const QString &root) {
    std::printf("== the ssh command that names a key ==\n");
    const QString odd = root + "/a b/it's \"the\" key";
    const QString cmd = GitSsh::commandForKey(odd);
    check("the command uses only that key", cmd.startsWith("ssh -i ") &&
                                                 cmd.endsWith(" -o IdentitiesOnly=yes"),
          cmd);
    check("a path with spaces and quotes reads back", GitSsh::keyFromCommand(cmd) == odd,
          GitSsh::keyFromCommand(cmd));
#ifndef Q_OS_WIN
    // The shell git runs core.sshCommand with splits it the same way.
    const Sh sh = run("sh", {"-c", "set -- " + cmd + "; printf '%s' \"$3\""});
    check("sh sees the same path", sh.ok && shForm(sh.out) == odd, sh.out + " " + sh.err);
#endif
    check("~ is the home folder", GitSsh::keyFromCommand("ssh -i ~/.ssh/k -o X=y") ==
                                      QDir::homePath() + "/.ssh/k");
    check("-i joined to its path", GitSsh::keyFromCommand("ssh -i/keys/k") == "/keys/k");
    check("double quotes", GitSsh::keyFromCommand("ssh -i \"/my keys/k\"") == "/my keys/k");
    check("no -i, no key", GitSsh::keyFromCommand("ssh -o BatchMode=yes").isEmpty());
    check("a passphrase prompt names its key",
          GitSsh::promptKey("Enter passphrase for key '/home/u/.ssh/work key': ") ==
              "/home/u/.ssh/work key");
    check("a host key question is not a passphrase prompt",
          GitSsh::promptKey("The authenticity of host 'x' can't be established.\nAre you sure "
                            "you want to continue connecting (yes/no/[fingerprint])? ")
              .isEmpty());
    check("a password prompt is not one", GitSsh::promptKey("git@host's password: ").isEmpty());
    check("a PIN prompt is not one",
          GitSsh::promptKey("Enter PIN for ED25519-SK key /k: ").isEmpty());

    // ssh expands %-tokens in key paths (-i ones too): IdentityFile + %%.
    const QString pct = root + "/keys/100%done key";
    const QString pctCmd = GitSsh::commandForKey(pct);
    check("a % in the name uses IdentityFile with %%",
          pctCmd.contains("IdentityFile=") && pctCmd.contains("100%%done") &&
              !pctCmd.contains(" -i "),
          pctCmd);
    check("and reads back as the real name", GitSsh::keyFromCommand(pctCmd) == pct,
          GitSsh::keyFromCommand(pctCmd));
#ifndef Q_OS_WIN
    const Sh shp = run("sh", {"-c", "set -- " + pctCmd + "; printf '%s' \"$3\""});
    check("sh hands ssh IdentityFile=...%%...", shp.ok && shForm(shp.out) == "IdentityFile=" +
                                                    QString(pct).replace("%", "%%"),
          shp.out);
#endif
    check("-o IdentityFile=~/... names a key",
          GitSsh::keyFromCommand("ssh -o IdentityFile=~/.ssh/w") == QDir::homePath() + "/.ssh/w");
    check("-oIdentityFile with %d", GitSsh::keyFromCommand("ssh -oIdentityFile=%d/k%%1") ==
                                        QDir::homePath() + "/k%1");

    // Choosing a key keeps the user's own program and options.
    const QString own = "C:/Windows/System32/OpenSSH/ssh.exe -F ~/.ssh/work_config";
    const QString withKey = GitSsh::commandWithKey(own, "/k/new key");
    check("the program and -F stay, the key is added after the program",
          withKey.startsWith("C:/Windows/System32/OpenSSH/ssh.exe -i '/k/new key' "
                             "-o IdentitiesOnly=yes") &&
              withKey.endsWith("-F ~/.ssh/work_config") &&
              GitSsh::keyFromCommand(withKey) == "/k/new key",
          withKey);
    const QString again = GitSsh::commandWithKey(withKey, "/k/other");
    check("choosing another key replaces it, once",
          GitSsh::keyFromCommand(again) == "/k/other" && !again.contains("new key") &&
              again.count("IdentitiesOnly") == 1 && again.contains("-F ~/.ssh/work_config"),
          again);
    check("VAR=value before the program stays first",
          GitSsh::commandWithKey("GIT_TRACE=0 ssh -v", "/k") ==
              "GIT_TRACE=0 ssh -i '/k' -o IdentitiesOnly=yes -v",
          GitSsh::commandWithKey("GIT_TRACE=0 ssh -v", "/k"));
    // A wrapper takes its own options before ssh: the key goes after ssh.
    check("torsocks ssh: the key after ssh, not as torsocks' -i",
          GitSsh::commandWithKey("torsocks ssh -v", "/k") ==
              "torsocks ssh -i '/k' -o IdentitiesOnly=yes -v",
          GitSsh::commandWithKey("torsocks ssh -v", "/k"));
    check("env FOO=1 ssh", GitSsh::commandWithKey("env FOO=1 ssh", "/k") ==
                               "env FOO=1 ssh -i '/k' -o IdentitiesOnly=yes",
          GitSsh::commandWithKey("env FOO=1 ssh", "/k"));
    check("a wrapper script of the user's passes them on at the end",
          GitSsh::commandWithKey("my-wrapper --flag", "/k") ==
              "my-wrapper --flag -i '/k' -o IdentitiesOnly=yes",
          GitSsh::commandWithKey("my-wrapper --flag", "/k"));
    check("torsocks' own -i is not the key", GitSsh::keyFromCommand("torsocks -i ssh -i /k") == "/k",
          GitSsh::keyFromCommand("torsocks -i ssh -i /k"));
    check("an empty setting gets the plain command",
          GitSsh::commandWithKey("", "/k") == GitSsh::commandForKey("/k"));
    check("Let ssh choose: our own command goes away entirely",
          GitSsh::commandWithoutKey(GitSsh::commandForKey("/k")).isEmpty());
    check("Let ssh choose: the user's program and options stay",
          GitSsh::commandWithoutKey(withKey) == own, GitSsh::commandWithoutKey(withKey));

    // ssh before 8.4 ignores SSH_ASKPASS_REQUIRE and asks on a terminal.
    check("OpenSSH 9.6 and 8.4 honour SSH_ASKPASS_REQUIRE",
          GitSsh::honoursAskpassRequire("OpenSSH_9.6p1 Ubuntu-3ubuntu13.5, OpenSSL 3.0.13") &&
              GitSsh::honoursAskpassRequire("OpenSSH_8.4p1 Debian-5, OpenSSL 1.1.1") &&
              GitSsh::honoursAskpassRequire("OpenSSH_for_Windows_9.5p1, LibreSSL 3.8.2") &&
              GitSsh::honoursAskpassRequire("OpenSSH_10.0p2, OpenSSL 3.5.0"));
    check("8.2, Windows 8.1 and other programs don't",
          !GitSsh::honoursAskpassRequire("OpenSSH_8.2p1 Ubuntu-4ubuntu0.11, OpenSSL 1.1.1f") &&
              !GitSsh::honoursAskpassRequire("OpenSSH_for_Windows_8.1p1, LibreSSL 3.0.2") &&
              !GitSsh::honoursAskpassRequire("plink: Release 0.81") &&
              !GitSsh::honoursAskpassRequire(""));
}

// ── GitAskpass: the client and the local server ────────────────────────

// viaShell: the client runs under a sh of its own, as a second ssh
// process of the same job would run it (another parent process).
static Sh askAs(const QString &token, const QString &prompt, int killAfterMs = 0,
                bool viaShell = false) {
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    for (const auto &kv : GitAskpass::env(token))
        env.insert(kv.first, kv.second);
    if (!env.contains("NOTEPATRA_ASKPASS_TOKEN")) {
        // A ticket that doesn't exist (closed, or never opened).
        QString server;
        const QString probe = GitAskpass::openTicket("probe");
        for (const auto &kv : GitAskpass::env(probe))
            if (kv.first == "NOTEPATRA_ASKPASS_SERVER")
                server = kv.second;
        GitAskpass::closeTicket(probe);
        env.insert("NOTEPATRA_ASKPASS_SERVER", server);
        env.insert("NOTEPATRA_ASKPASS_TOKEN", token.isEmpty() ? QString("0") : token);
    }
    QProcess p;
    p.setProcessEnvironment(env);
    if (viaShell)
        p.start("sh", {"-c", "\"$0\" \"$1\"; exit $?", QCoreApplication::applicationFilePath(),
                       prompt});
    else
        p.start(QCoreApplication::applicationFilePath(), {prompt});
    Sh s;
    if (!p.waitForStarted(10000))
        return s;
    if (killAfterMs > 0) {
        waitFor([] { return false; }, killAfterMs);
        p.kill();
    }
    waitFor([&p] { return p.state() == QProcess::NotRunning; }, 60000);
    s.out = QString::fromUtf8(p.readAllStandardOutput());
    s.code = p.exitCode();
    s.ok = p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
    return s;
}

static void testAskpass() {
    std::printf("== askpass: ssh asks Notepatra ==\n");
    check("without enable() there is no askpass env",
          GitAskpass::env(GitAskpass::openTicket("x")).isEmpty() && !GitAskpass::enabled());
    check("the local server starts", GitAskpass::enable(QCoreApplication::applicationFilePath()));
    installFakeUser();
    const QString token = GitAskpass::openTicket("Push to origin");
    const auto env = GitAskpass::env(token);
    QStringList names;
    for (const auto &kv : env)
        names << kv.first;
    check("the job's env names the program, force mode, the server and the ticket",
          names == QStringList({"SSH_ASKPASS", "SSH_ASKPASS_REQUIRE", "NOTEPATRA_ASKPASS_SERVER",
                                "NOTEPATRA_ASKPASS_TOKEN"}),
          names.join(","));
    const QString prompt = "Enter passphrase for key '/keys/work gitlab key': ";

    g_user = FakeUser();
    g_user.answer = "pass phrase 1";
    Sh s = askAs(token, prompt);
    check("the answer reaches ssh on stdout", s.ok && s.out == "pass phrase 1\n",
          QString("code=%1 out=%2").arg(s.code).arg(s.out));
    check("the dialog is told which key and what for",
          g_user.asked == 1 && g_user.requests.value(0).keyPath == "/keys/work gitlab key" &&
              g_user.requests.value(0).purpose == "Push to origin");
    check("not remembered unless asked", !GitAskpass::hasRemembered("/keys/work gitlab key"));
    s = askAs(token, prompt);
    check("so the next connection asks again", g_user.asked == 2 && s.ok);

    g_user = FakeUser();
    g_user.answer = "pass phrase 2";
    g_user.remember = true;
    askAs(token, prompt);
    check("remembered when asked", GitAskpass::hasRemembered("/keys/work gitlab key"));
    const QString next = GitAskpass::openTicket("Fetch");
    GitAskpass::setTicketKey(next, "/keys/work gitlab key");
    s = askAs(next, prompt);
    check("then the next job with that key is answered without asking",
          g_user.asked == 1 && s.out == "pass phrase 2\n", QString("asked=%1").arg(g_user.asked));
#ifndef Q_OS_WIN
    // Fetch with two remotes, or git-lfs: another ssh process, same job.
    s = askAs(next, prompt, 0, true);
    check("another ssh of the same job gets it too",
          g_user.asked == 1 && s.out == "pass phrase 2\n", QString("asked=%1").arg(g_user.asked));
#endif
    // The same ssh asking again: the remembered passphrase didn't work.
    s = askAs(next, prompt);
    check("ssh asking again opens the dialog instead",
          g_user.asked == 2 && s.out == "pass phrase 2\n", QString("asked=%1").arg(g_user.asked));
    const QString other = GitAskpass::openTicket("Fetch");
    GitAskpass::setTicketKey(other, "/keys/work gitlab key");
    s = askAs(other, prompt);
    check("and every new job with that key until Notepatra quits gets it",
          s.out == "pass phrase 2\n" && g_user.asked == 2);
    GitAskpass::closeTicket(other);
    GitAskpass::closeTicket(next);
    // A job that uses another key (or a hook of its repository) asking for
    // this one: never answered from memory.
    const QString stranger = GitAskpass::openTicket("Push");
    GitAskpass::setTicketKey(stranger, "/keys/personal key");
    s = askAs(stranger, prompt);
    check("a job for another key doesn't get this key's passphrase from memory",
          g_user.asked == 3, QString("asked=%1").arg(g_user.asked));
    GitAskpass::closeTicket(stranger);
    const QString choose = GitAskpass::openTicket("Fetch");
    s = askAs(choose, prompt);
    check("nor a job where ssh chooses, for a key that isn't one of ssh's usual files",
          g_user.asked == 4, QString("asked=%1").arg(g_user.asked));
    GitAskpass::closeTicket(choose);

    // macOS hands ssh the key's path decomposed ("ü" as u + U+0308), so its
    // prompt can name the key in another form than the one Notepatra holds:
    // the same key there. Elsewhere the two forms are two different files.
    const QString composed = QString::fromUtf8("/keys/schl\xC3\xBCssel f\xC3\xBCr gitlab");
    const QString decomposed = composed.normalized(QString::NormalizationForm_D);
    check("vacuity: the composed and decomposed names differ", composed != decomposed);
    g_user = FakeUser();
    g_user.answer = "umlaut";
    g_user.remember = true;
    const QString u1 = GitAskpass::openTicket("Fetch");
    GitAskpass::setTicketKey(u1, composed);
    s = askAs(u1, "Enter passphrase for key '" + composed + "': ");
    check("a key with an umlaut: asked, and remembered under its name",
          s.ok && g_user.asked == 1 && GitAskpass::hasRemembered(composed),
          QString("asked=%1").arg(g_user.asked));
    const QString u2 = GitAskpass::openTicket("Fetch");
    GitAskpass::setTicketKey(u2, composed);
    s = askAs(u2, "Enter passphrase for key '" + decomposed + "': ");
#ifdef Q_OS_DARWIN
    check("macOS: ssh naming it decomposed gets the remembered passphrase",
          g_user.asked == 1 && s.out == "umlaut\n", QString("asked=%1").arg(g_user.asked));
    check("and the dialog named it as Notepatra holds it",
          g_user.requests.value(0).keyPath == composed, g_user.requests.value(0).keyPath);
#else
    check("a decomposed name is another file here: the dialog opens",
          g_user.asked == 2 && g_user.requests.value(1).keyPath == decomposed,
          QString("asked=%1").arg(g_user.asked));
#endif
    GitAskpass::closeTicket(u2);
    GitAskpass::closeTicket(u1);
    GitAskpass::forgetAll();
    check("forgetAll forgets", !GitAskpass::hasRemembered("/keys/work gitlab key") &&
                                   !GitAskpass::hasRemembered(composed));

    // ssh prints at most 100 bytes of the path ("%.100s"): here the cut
    // falls inside "ü", whose first byte is byte 100.
    const QString deep = "/home/someone/keys/" + QString(80, 'k') +
                         QString::fromUtf8("ü/schlüssel für gitlab");
    const QByteArray cut = deep.toUtf8().left(100);
    check("the test path is cut mid-character", cut.endsWith("\xC3"));
    const QString t3 = GitAskpass::openTicket("Fetch");
    GitAskpass::setTicketKey(t3, deep);
    g_user = FakeUser();
    g_user.answer = "deep";
    s = askAs(t3, "Enter passphrase for key '" + QString::fromUtf8(cut) + "': ");
    check("a prompt with the path cut short still names the whole key",
          s.ok && g_user.requests.value(0).keyPath == deep, g_user.requests.value(0).keyPath);
    GitAskpass::closeTicket(t3);
    // A shorter key whose path happens to start the chosen one's is not a cut.
    const QString prod = "/home/someone/keys/" + QString(60, 'd') + "/id_ed25519_prod";
    const QString plain = "/home/someone/keys/" + QString(60, 'd') + "/id_ed25519";
    const QString t5 = GitAskpass::openTicket("Fetch");
    GitAskpass::setTicketKey(t5, prod);
    g_user = FakeUser();
    g_user.answer = "other";
    s = askAs(t5, "Enter passphrase for key '" + plain + "': ");
    check("a different key with a common start keeps its own name",
          s.ok && g_user.requests.value(0).keyPath == plain, g_user.requests.value(0).keyPath);
    GitAskpass::closeTicket(t5);

    // The job ends (Cancel, time limit) while the dialog is open.
    const QString t4 = GitAskpass::openTicket("Push");
    g_user = FakeUser();
    g_user.hold = true;
    QTimer::singleShot(800, [t4] { GitAskpass::closeTicket(t4); });
    s = askAs(t4, prompt);
    check("the job's end closes its dialog and ssh gets nothing",
          !s.ok && s.out.isEmpty() && g_user.closedSeen && g_user.asked == 1,
          QString("code=%1 closed=%2").arg(s.code).arg(g_user.closedSeen));
    if (g_user.held)
        g_user.held->answer("too late", true);
    check("a late answer in that dialog is neither sent nor remembered",
          !GitAskpass::hasRemembered("/keys/work gitlab key"));
    g_user.held.reset();

    g_user = FakeUser();
    g_user.answer = "x";
    s = askAs(token, "The authenticity of host '[127.0.0.1]:22' can't be established.\nAre "
                     "you sure you want to continue connecting (yes/no/[fingerprint])? ");
    check("a host key question is refused, the dialog never opens", !s.ok && g_user.asked == 0);
    s = askAs(token, "git@127.0.0.1's password: ");
    check("a password prompt is refused", !s.ok && g_user.asked == 0);
    s = askAs("not-a-ticket", prompt);
    check("an unknown ticket is refused", !s.ok && g_user.asked == 0 && s.out.isEmpty());

    g_user = FakeUser();
    s = askAs(token, prompt);
    check("Cancel: ssh gets nothing", !s.ok && s.out.isEmpty() && g_user.asked == 1);
    check("and the job knows the user said no", GitAskpass::declined(token));

    const QString t2 = GitAskpass::openTicket("Pull");
    g_user = FakeUser();
    g_user.answer = "slow";
    g_user.delayMs = 1500;
    bool sawWaiting = false;
    QTimer probe;
    QObject::connect(&probe, &QTimer::timeout, [&] { sawWaiting |= GitAskpass::waiting(t2); });
    probe.start(50);
    s = askAs(t2, prompt);
    probe.stop();
    check("while the dialog is open the job is told to wait", sawWaiting);
    check("and not after", !GitAskpass::waiting(t2) && s.out == "slow\n");

    g_user = FakeUser();
    g_user.hold = true;
    askAs(t2, prompt, 1500);
    check("ssh giving up closes the dialog", waitFor([] { return g_user.closedSeen; }, 5000));
    check("and the job stops waiting", waitFor([&] { return !GitAskpass::waiting(t2); }, 5000));
    g_user.held.reset();
    GitAskpass::closeTicket(t2);
    GitAskpass::closeTicket(token);
    check("a closed ticket has no env", GitAskpass::env(token).isEmpty());
}

// ── A real sshd ────────────────────────────────────────────────────────

static QString findSshd() {
    const QString env = qEnvironmentVariable("NOTEPATRA_TEST_SSHD");
    if (!env.isEmpty())
        return QFileInfo(env).isExecutable() ? env : QString();
    for (const char *p : {"/usr/sbin/sshd", "/usr/local/sbin/sshd", "/usr/bin/sshd"})
        if (QFileInfo(QString::fromLatin1(p)).isExecutable())
            return QString::fromLatin1(p);
    return QStandardPaths::findExecutable("sshd");
}

static void testServer(const QString &root) {
    std::printf("== a real ssh server ==\n");
#ifndef Q_OS_LINUX
    Q_UNUSED(root);
    skip("ssh server", "the ssh server part runs on Linux");
    return;
#else
    const QString sshd = findSshd();
    const QString ssh = QStandardPaths::findExecutable("ssh");
    if (sshd.isEmpty() || ssh.isEmpty() || QStandardPaths::findExecutable("ssh-keygen").isEmpty()) {
        serverSkip("sshd, ssh or ssh-keygen is not installed (NOTEPATRA_TEST_SSHD names "
                           "an sshd)");
        return;
    }
    // sshd_config and ssh:// paths without spaces; the key's folder and
    // name have them, as a user's might.
    const QString srv = QFileInfo(root).path() + "/srv", bin = QFileInfo(root).path() + "/bin",
                  keys = root + "/my keys";
    QDir().mkpath(srv);
    QDir().mkpath(bin);
    QDir().mkpath(keys);
    const QByteArray secret = "Np-ssh-passphrase-7f3a";
    const QString key = keys + "/work gitlab key", stranger = keys + "/other_key";
    QString err = keygen(srv + "/hostkey", {"-t", "ed25519", "-N", ""});
    err += keygen(key, {"-t", "ed25519", "-N", QString::fromLatin1(secret)});
    err += keygen(stranger, {"-t", "ed25519", "-N", ""});
    check("keys made", err.isEmpty(), err);
    put(srv + "/authorized_keys", slurp(key + ".pub"));
    QFile::setPermissions(srv + "/authorized_keys", QFileDevice::ReadOwner | QFileDevice::WriteOwner);

    int port = 0;
    {
        QTcpServer probe;
        probe.listen(QHostAddress::LocalHost, 0);
        port = probe.serverPort();
    }
    put(srv + "/sshd_config", QString("Port %1\nListenAddress 127.0.0.1\nHostKey %2/hostkey\n"
                                      "AuthorizedKeysFile %2/authorized_keys\nPidFile %2/sshd.pid\n"
                                      "UsePAM no\nStrictModes no\nPasswordAuthentication no\n"
                                      "KbdInteractiveAuthentication no\nPubkeyAuthentication yes\n"
                                      "LogLevel ERROR\n")
                                  .arg(port)
                                  .arg(srv)
                                  .toUtf8());
    QProcess server;
    server.setProcessChannelMode(QProcess::MergedChannels);
    server.start(sshd, {"-D", "-e", "-f", srv + "/sshd_config"});
    const bool up = waitFor(
        [port] {
            QTcpSocket s;
            s.connectToHost(QHostAddress::LocalHost, quint16(port));
            return s.waitForConnected(200);
        },
        10000);
    if (!up) {
        serverSkip("sshd didn't start here: " +
                               QString::fromUtf8(server.readAll()).left(400));
        server.kill();
        server.waitForFinished(3000);
        return;
    }
    // ssh reads the passwd home, not $HOME: keep the real ~/.ssh out of it.
    put(srv + "/known_hosts", QString("[127.0.0.1]:%1 ").arg(port).toUtf8() +
                                  slurp(srv + "/hostkey.pub").split(' ').mid(0, 2).join(' ') +
                                  "\n");
    // Each call's arguments go to ssh_args.log (the options git was given).
    const QString argsLog = srv + "/ssh_args.log";
    put(bin + "/ssh", ("#!/bin/sh\nprintf '%s\\n' \"$*\" >> '" + argsLog + "'\nexec '" + ssh +
                       "' -F /dev/null -o IdentityAgent=none "
                       "-o UserKnownHostsFile='" + srv + "/known_hosts' "
                       "-o GlobalKnownHostsFile=/dev/null -o StrictHostKeyChecking=yes "
                       "\"$@\"\n").toUtf8(),
        true);
    npSetEnv("PATH", bin + ":" + qEnvironmentVariable("PATH"));
    qunsetenv("SSH_AUTH_SOCK");

    // The repository on the server.
    const QString bare = srv + "/project.git", seed = root + "/seed";
    git(root, {"init", "-q", "--bare", bare});
    git(root, {"init", "-q", seed});
    put(seed + "/README.md", "hello over ssh\n");
    git(seed, {"add", "README.md"});
    git(seed, {"commit", "-q", "-m", "first"});
    git(seed, {"push", "-q", bare, "HEAD:main"});
    git(bare, {"symbolic-ref", "HEAD", "refs/heads/main"});
    const QString user = run("id", {"-un"}).out.trimmed();
    const QString url = QString("ssh://%1@127.0.0.1:%2%3").arg(user).arg(port).arg(bare);

    // Before: batch mode, as v0.1.141 ran it. The locked key can't be used.
    GitAskpass::disable();
    GitEngine probe(root);
    GitOutcome o = runAndWait([&](GitEngine::Done d) { probe.testRemote(url, d, key); });
    check("without the passphrase dialog a locked key is refused at once (the old bug)",
          !o.ok && o.errorKind == GitErrorKind::NeedsSignIn, describe(o));
    const auto lastArgs = [&argsLog]() {
        const QStringList lines =
            QString::fromUtf8(slurp(argsLog)).split(QLatin1Char('\n'), Qt::SkipEmptyParts);
        return lines.isEmpty() ? QString() : lines.last();
    };
    check("and ssh ran in batch mode", lastArgs().contains("BatchMode=yes"), lastArgs());

    check("askpass back on", GitAskpass::enable(QCoreApplication::applicationFilePath()));
    installFakeUser();
    g_user = FakeUser();
    g_user.answer = secret;
    o = runAndWait([&](GitEngine::Done d) { probe.testRemote(url, d, key); });
    check("Test connection with the chosen key unlocks it and connects", o.ok, describe(o));
    // An empty askpass answer would go out as a password, and an old
    // server's keyboard-interactive prompt is raw text that could ask for
    // a passphrase: both stay off, as batch mode had them.
    check("ssh signs in by key only: no password, no keyboard-interactive",
          lastArgs().contains("PasswordAuthentication=no") &&
              lastArgs().contains("KbdInteractiveAuthentication=no") &&
              !lastArgs().contains("BatchMode=yes"),
          lastArgs());
    check("the dialog was asked once, for that key and for the test",
          g_user.asked == 1 && g_user.requests.value(0).keyPath == key &&
              g_user.requests.value(0).purpose == "Test the connection",
          QString("asked=%1 key=%2 purpose=%3")
              .arg(g_user.asked)
              .arg(g_user.requests.value(0).keyPath, g_user.requests.value(0).purpose));

    // ssh before 8.4 ignores SSH_ASKPASS_REQUIRE and would ask on a
    // terminal: batch mode for it, as before. Set as the user's own ssh
    // program, which choosing a key keeps.
    const QString oldSsh = bin + "/old-ssh";
    put(oldSsh,
        ("#!/bin/sh\ncase \"$1\" in -V) echo 'OpenSSH_8.2p1 Ubuntu-4ubuntu0.11, OpenSSL "
         "1.1.1f' >&2; exit 0;; esac\nexec '" + bin + "/ssh' \"$@\"\n")
            .toUtf8(),
        true);
    git(root, {"config", "--global", "core.sshCommand", oldSsh});
    g_user = FakeUser();
    g_user.answer = secret;
    o = runAndWait([&](GitEngine::Done d) { probe.testRemote(url, d, key); });
    check("an ssh older than 8.4 runs in batch mode: no dialog, refused at once",
          !o.ok && g_user.asked == 0 && lastArgs().contains("BatchMode=yes") &&
              lastArgs().contains("IdentitiesOnly=yes"),
          describe(o) + " / " + lastArgs());
    git(root, {"config", "--global", "--unset", "core.sshCommand"});

    const QString clone = root + "/work/project";
    g_user = FakeUser();
    g_user.answer = secret;
    QDir().mkpath(root + "/work");
    GitEngine cloner(root + "/work");
    o = runAndWait([&](GitEngine::Done d) {
        cloner.clone(url, clone, GitSource::Button, d, key);
    });
    check("Clone with the chosen key", o.ok && QFileInfo::exists(clone + "/README.md"),
          describe(o));
    check("the clone keeps using that key",
          git(clone, {"config", "--get", "core.sshCommand"}).out.trimmed() ==
              GitSsh::commandForKey(key));

    GitEngine e(clone);
    openEngine(e);
    QString seen;
    e.sshKey([&](const QString &k, const QString &) { seen = k; });
    waitFor([&] { return !seen.isEmpty(); }, 30000);
    check("the engine reads the key back", seen == key, seen);

    put(clone + "/b.txt", "pushed over ssh\n");
    git(clone, {"add", "b.txt"});
    git(clone, {"-c", "user.name=T", "-c", "user.email=t@example.invalid", "commit", "-q", "-m",
                "second"});
    g_user = FakeUser();
    g_user.answer = secret;
    o = runAndWait([&](GitEngine::Done d) { e.push("origin", "main", true, GitSource::Button, d); });
    check("Push over ssh with the locked key", o.ok, describe(o));
    check("the server has the commit",
          git(bare, {"log", "-1", "--format=%s", "main"}).out.trimmed() == "second");
    check("not remembered: Push asked again", g_user.asked == 1);

    g_user = FakeUser();
    g_user.answer = secret;
    g_user.remember = true;
    o = runAndWait([&](GitEngine::Done d) { e.fetchAll(GitSource::Button, d); });
    check("Fetch, remembering the passphrase", o.ok && g_user.asked == 1, describe(o));
    o = runAndWait([&](GitEngine::Done d) { e.fetchAll(GitSource::Button, d); });
    check("the next Fetch doesn't ask", o.ok && g_user.asked == 1, describe(o));
    GitAskpass::forgetAll();

    g_user = FakeUser(); // Cancel
    o = runAndWait([&](GitEngine::Done d) { e.fetchAll(GitSource::Button, d); });
    check("Cancel in the dialog: Fetch fails at once, saying the passphrase wasn't given",
          !o.ok && o.errorKind == GitErrorKind::NeedsSignIn && o.message.contains("passphrase"),
          describe(o));

    g_user = FakeUser();
    g_user.answer = "wrong passphrase";
    o = runAndWait([&](GitEngine::Done d) { e.fetchAll(GitSource::Button, d); }, 60000);
    check("a wrong passphrase (unchecked) fails, it never hangs", !o.ok, describe(o));
    check("ssh asked again after the wrong one", g_user.asked >= 2,
          QString("asked=%1").arg(g_user.asked));

    g_user = FakeUser();
    g_user.answer = secret;
    g_user.delayMs = 17000;
    o = runAndWait([&](GitEngine::Done d) { probe.testRemote(url, d, key); }, 60000);
    check("the 15 s test limit waits while the passphrase is being typed (17 s)", o.ok,
          describe(o));

    // ssh refuses a key file others can read, before any passphrase.
    QFile::setPermissions(key, QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                                   QFileDevice::ReadGroup | QFileDevice::ReadOther);
    g_user = FakeUser();
    g_user.answer = secret;
    o = runAndWait([&](GitEngine::Done d) { e.fetchAll(GitSource::Button, d); });
    check("a key file other people can read: refused, saying why and naming the file",
          !o.ok && o.errorKind == GitErrorKind::NeedsSignIn &&
              o.message.contains("other people") && o.message.contains("work gitlab key"),
          describe(o));
    check("Make it private, and Fetch works again",
          GitSsh::makePrivate(key) &&
              runAndWait([&](GitEngine::Done d) { e.fetchAll(GitSource::Button, d); }).ok);

    o = runAndWait([&](GitEngine::Done d) { e.setSshKey(stranger, GitSource::Button, d); });
    check("Choose another key for the repository", o.ok &&
                                                       git(clone, {"config", "--get",
                                                                   "core.sshCommand"})
                                                               .out.trimmed() ==
                                                           GitSsh::commandForKey(stranger),
          describe(o));
    const QString keyEntry = o.entry.id;
    g_user = FakeUser();
    o = runAndWait([&](GitEngine::Done d) { e.fetchAll(GitSource::Button, d); });
    check("a key the server doesn't know: refused in words that say so",
          !o.ok && o.errorKind == GitErrorKind::NeedsSignIn &&
              o.message.contains("didn't accept your SSH key") && g_user.asked == 0,
          describe(o));
    o = runAndWait([&](GitEngine::Done d) {
        e.undo(keyEntry, QString(), true, GitSource::Button, d);
    });
    check("Undo puts the previous key back",
          o.ok && git(clone, {"config", "--get", "core.sshCommand"}).out.trimmed() ==
                      GitSsh::commandForKey(key),
          describe(o));
    o = runAndWait([&](GitEngine::Done d) { e.setSshKey(QString(), GitSource::Button, d); });
    check("Let ssh choose removes the setting",
          o.ok && !git(clone, {"config", "--get", "core.sshCommand"}).ok, describe(o));
    o = runAndWait([&](GitEngine::Done d) { e.setSshKey(root + "/seed/README.md",
                                                        GitSource::Button, d); });
    check("a file that isn't a key is refused", !o.ok && o.errorKind == GitErrorKind::Refused,
          describe(o));

    const QStringList leaks = filesHolding(clone, secret) + filesHolding(root + "/home", secret) +
                              filesHolding(root + "/work", secret);
    check("the passphrase is in no file: activity log, git config, home", leaks.isEmpty(),
          leaks.join("\n"));
    QString log;
    for (const GitActivityEntry &en : e.activity().entries())
        log += QString::fromUtf8(QJsonDocument(en.toJson()).toJson());
    check("nor in the activity entries handed to the UI and MCP",
          !log.isEmpty() && !log.contains(QString::fromLatin1(secret)));

    // ── A server this computer hasn't met ──
    std::printf("== first contact: Trust this server? ==\n");
    const QByteArray trusted = slurp(srv + "/known_hosts");
    put(srv + "/known_hosts", "");
    g_user = FakeUser();
    g_user.answer = secret;
    o = runAndWait([&](GitEngine::Done d) { probe.testRemote(url, d, key); });
    check("a server not met before stops the connection, and says it is the server's key",
          !o.ok && o.data.value("host_key").toString() == "unknown", describe(o));
    check("... before any passphrase was asked for", g_user.asked == 0,
          QString::number(g_user.asked));
    if (QStandardPaths::findExecutable("ssh-keyscan").isEmpty()) {
        skip("reading the server's key", "ssh-keyscan is not installed");
    } else {
        GitSsh::HostScan scan;
        bool scanned = false;
        GitSsh::scanHost(url, &probe, [&](const GitSsh::HostScan &sc) {
            scan = sc;
            scanned = true;
        });
        check("the server's key is read", waitFor([&]() { return scanned; }, 20000) &&
                                               !scan.keys.isEmpty(),
              scan.error);
        QString fp;
        for (const GitSsh::HostKey &k : scan.keys)
            if (k.type == "ssh-ed25519")
                fp = k.fingerprint;
        check("its fingerprint is the one ssh-keygen gives for the server's key",
              !fp.isEmpty() && fp == fingerprintByKeygen(srv + "/hostkey.pub"),
              fp + " vs " + fingerprintByKeygen(srv + "/hostkey.pub"));
        check("the port and the known_hosts file ssh uses are found",
              scan.port == port && scan.knownHostsFile == srv + "/known_hosts",
              QString::number(scan.port) + " " + scan.knownHostsFile);
        check("an unknown private server is neither matched nor contradicted",
              scan.publishedBy.isEmpty() && !scan.contradictsPublished);
        QString why;
        check("Trust writes it to known_hosts", GitSsh::trustHost(scan, &why), why);
        check("... under [host]:port",
              slurp(srv + "/known_hosts").contains(QString("[127.0.0.1]:%1 ssh-ed25519 ").arg(port).toUtf8()),
              QString::fromUtf8(slurp(srv + "/known_hosts")).left(200));
        o = runAndWait([&](GitEngine::Done d) { probe.testRemote(url, d, key); });
        check("then the same action asks for the passphrase and connects",
              o.ok && g_user.asked >= 1, describe(o));
    }
    // A key that changed is never offered for trust.
    put(srv + "/known_hosts",
        QString("[127.0.0.1]:%1 ssh-ed25519 "
                "AAAAC3NzaC1lZDI1NTE5AAAAIOMqqnkVzrm0SdG6UOoqKLsabgH5C9okWi0dh2l9GKJl\n")
            .arg(port)
            .toUtf8());
    o = runAndWait([&](GitEngine::Done d) { probe.testRemote(url, d, key); });
    check("a server whose key changed is refused and named as changed",
          !o.ok && o.data.value("host_key").toString() == "changed" &&
              o.message.contains("not the one this computer trusted"),
          describe(o));
    put(srv + "/known_hosts", trusted);

    server.kill();
    server.waitForFinished(3000);
#endif
}

static void testHostTrust(const QString &root) {
    std::printf("== a new server: addresses, fingerprints, known_hosts ==\n");
    QString h;
    int p = 0;
    check("git@host:path is an ssh address",
          GitSsh::sshTarget("git@gitlab.com:team/app.git", &h, &p) && h == "gitlab.com" && p == 22,
          h);
    check("ssh://user@host:port/path gives the port",
          GitSsh::sshTarget("ssh://git@git.example.com:2222/team/app.git", &h, &p) &&
              h == "git.example.com" && p == 2222);
    check("ssh://host/path with no user",
          GitSsh::sshTarget("ssh://example.org/x.git", &h, &p) && h == "example.org" && p == 22);
    check("an IPv6 host in brackets",
          GitSsh::sshTarget("ssh://git@[::1]:2200/x.git", &h, &p) && h == "::1" && p == 2200, h);
    for (const char *no : {"https://gitlab.com/team/app.git", "/home/me/repo.git", "../repo",
                           "C:\\work\\repo", "file:///srv/repo.git", "", "-oProxyCommand=x:y"})
        check(QString("not an ssh address: %1").arg(no), !GitSsh::sshTarget(no, &h, &p));

    const QString dir = root + "/trust";
    QDir().mkpath(dir);
    keygen(dir + "/hostkey", {"-t", "ed25519", "-N", ""});
    const QString pub = QString::fromUtf8(slurp(dir + "/hostkey.pub")).trimmed();
    const QStringList w = pub.split(' ');
    check("a host key was made", w.size() >= 2, pub);
    if (w.size() >= 2) {
        check("our fingerprint is ssh-keygen's",
              GitSsh::hostKeyFingerprint(w.at(1)) == fingerprintByKeygen(dir + "/hostkey.pub"),
              GitSsh::hostKeyFingerprint(w.at(1)));
        const QList<GitSsh::HostKey> keys = GitSsh::parseKeyscan(
            "# 127.0.0.1:22 SSH-2.0-OpenSSH_9.6\nexample.org " + w.at(0) + " " + w.at(1) +
            "\nexample.org " + w.at(0) + " " + w.at(1) + "\ngarbage\nexample.org nope AAAA\n");
        check("keyscan output: one key per type, noise skipped",
              keys.size() == 1 && keys.first().type == "ssh-ed25519" &&
                  keys.first().blob == w.at(1),
              QString::number(keys.size()));
        GitSsh::HostScan sc;
        sc.host = "git.example.com";
        sc.port = 2222;
        sc.keys = keys;
        sc.knownHostsFile = dir + "/new/known_hosts";
        check("a port that isn't 22 is written as [host]:port",
              GitSsh::knownHostsLine(sc, keys.first()) ==
                  "[git.example.com]:2222 ssh-ed25519 " + w.at(1));
        QString why;
        check("trust makes the folder and the file", GitSsh::trustHost(sc, &why), why);
#ifndef Q_OS_WIN
        check("... private to the user",
              (QFile::permissions(sc.knownHostsFile) &
               (QFile::ReadGroup | QFile::ReadOther | QFile::WriteGroup | QFile::WriteOther)) == 0);
#else
        // Windows: the file takes its folder's access list (the user's
        // profile), as ssh's own known_hosts does; trustHost sets no Unix
        // permissions there, and Qt's permission bits don't describe NTFS.
#endif
        put(dir + "/kh", "old.example ssh-ed25519 AAAAC3NzaC1lZDI1NTE5AAAAIA");
        sc.knownHostsFile = dir + "/kh";
        sc.port = 22;
        check("an existing file is added to", GitSsh::trustHost(sc, &why), why);
        const QList<QByteArray> lines = slurp(dir + "/kh").split('\n');
        check("... on a line of its own, the old entry intact",
              lines.size() == 3 && lines.at(0).startsWith("old.example ") &&
                  lines.at(1) == QByteArray("git.example.com ssh-ed25519 ") + w.at(1).toUtf8(),
              QString::fromUtf8(slurp(dir + "/kh")));
        // The published keys.
        GitSsh::HostScan lab;
        lab.host = "GitLab.com";
        lab.keys = keys; // not GitLab's key
        GitSsh::checkPublished(&lab);
        check("a key that isn't the one GitLab.com publishes is flagged",
              lab.contradictsPublished && lab.publishedBy.isEmpty());
        check("... and can't be trusted", !GitSsh::trustHost(lab, &why));
        lab.keys.first().fingerprint = "SHA256:eUXGGm1YGsMAS7vkcx6JOJdOGHPem5gQp4taiCfCLB8";
        GitSsh::checkPublished(&lab);
        check("GitLab.com's published Ed25519 fingerprint is recognised",
              !lab.contradictsPublished && lab.publishedBy == "GitLab.com");
        GitSsh::HostScan hub;
        hub.host = "github.com";
        hub.keys = keys;
        hub.keys.first().fingerprint = "SHA256:+DiY3wvvV6TuJJhbpZisF/zLDA0zPMSvHdkr4UvCOqU";
        GitSsh::checkPublished(&hub);
        check("GitHub.com's too", hub.publishedBy == "GitHub.com" && !hub.contradictsPublished);
        hub.port = 2222;
        GitSsh::checkPublished(&hub);
        check("another port on that name is not vouched for", hub.publishedBy.isEmpty());
    }
    check("ssh -G output is read by option name",
          GitSsh::sshConfigValue("user git\nhostname gitlab.example\nport 2200\n", "hostname") ==
                  "gitlab.example" &&
              GitSsh::sshConfigValue("hostname a\nport 2200\n", "Port") == "2200" &&
              GitSsh::sshConfigValue("hostname a\n", "hostkeyalias").isEmpty());
    check("firstKnownHostsFile expands ~ and keeps the first entry",
          GitSsh::firstKnownHostsFile("~/.ssh/known_hosts ~/.ssh/known_hosts2") ==
              QDir::homePath() + "/.ssh/known_hosts",
          GitSsh::firstKnownHostsFile("~/.ssh/known_hosts ~/.ssh/known_hosts2"));
    check("firstKnownHostsFile preserves spaces inside a Windows user folder",
          GitSsh::firstKnownHostsFile(
              "C:/Users/First Last/.ssh/known_hosts C:/Users/First Last/.ssh/known_hosts2") ==
              "C:/Users/First Last/.ssh/known_hosts",
          GitSsh::firstKnownHostsFile(
              "C:/Users/First Last/.ssh/known_hosts C:/Users/First Last/.ssh/known_hosts2"));
    check("firstKnownHostsFile handles quoted paths and ignores /dev/null",
          GitSsh::firstKnownHostsFile("\"/srv/my dir/known_hosts\" ~/.ssh/known_hosts2") ==
                  "/srv/my dir/known_hosts" &&
              GitSsh::firstKnownHostsFile("/dev/null").isEmpty() &&
              GitSsh::firstKnownHostsFile("none").isEmpty());
    check("promptKey accepts quoted and (again) variants, rejects password prompts",
          GitSsh::promptKey("Enter passphrase for key '/a/b': ") == "/a/b" &&
              GitSsh::promptKey("Enter passphrase for key \"/a/b\": ") == "/a/b" &&
              GitSsh::promptKey("Enter passphrase for '/a/b': ") == "/a/b" &&
              GitSsh::promptKey("Enter passphrase for key '/a/b' (again): ") == "/a/b" &&
              GitSsh::promptKey("git@gitlab.com's password: ").isEmpty());
    bool isPass = false;
    QString httpUrl;
    check("httpPrompt recognizes git Username and Password prompts only",
          GitSsh::httpPrompt("Username for 'https://gitlab.com': ", &isPass, &httpUrl) &&
              !isPass && httpUrl == "https://gitlab.com" &&
              GitSsh::httpPrompt("Password for 'https://oauth2@gitlab.com': ", &isPass, &httpUrl) &&
              isPass && httpUrl == "https://oauth2@gitlab.com" &&
              !GitSsh::httpPrompt("Enter passphrase for key '/a/b': ", &isPass, &httpUrl));
}

// ── HTTPS token auth (GIT_ASKPASS) ─────────────────────────────────────

struct FakeHttpUser {
    int asked = 0;
    QList<GitHttpAuthRequest> requests;
    QString user;
    QByteArray secret; // empty = Cancel
    bool remember = true;
    bool saveKeychain = false;
};

static FakeHttpUser g_httpUser;

static void installFakeHttpUser() {
    GitAskpass::setHttpProvider([](std::shared_ptr<GitHttpAuthPrompt> p) {
        ++g_httpUser.asked;
        g_httpUser.requests << p->request;
        if (g_httpUser.secret.isEmpty())
            p->refuse();
        else
            p->answer(g_httpUser.user, g_httpUser.secret, g_httpUser.remember,
                      g_httpUser.saveKeychain);
    });
}

static Sh askHttpAs(const QString &token, const QString &prompt,
                    const QString &program = QString()) {
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    for (const auto &kv : GitAskpass::httpEnv(token))
        env.insert(kv.first, kv.second);
    QProcess p;
    p.setProcessEnvironment(env);
    p.start(program.isEmpty() ? QCoreApplication::applicationFilePath() : program, {prompt});
    Sh s;
    if (!p.waitForStarted(10000))
        return s;
    waitFor([&p] { return p.state() == QProcess::NotRunning; }, 60000);
    s.out = QString::fromUtf8(p.readAllStandardOutput());
    s.code = p.exitCode();
    s.ok = p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
    return s;
}

static void testHttpAskpass() {
    std::printf("== askpass: HTTPS access tokens (GIT_ASKPASS) ==\n");
    GitAskpass::forgetAll();
    check("askpass server is enabled", GitAskpass::enable(QCoreApplication::applicationFilePath()));
    installFakeHttpUser();

    const QString t1 = GitAskpass::openTicket("Clone from GitLab");
    const auto henv = GitAskpass::httpEnv(t1);
    QStringList hnames;
    for (const auto &kv : henv)
        hnames << kv.first;
    check("httpEnv names GIT_ASKPASS, server and ticket",
          hnames == QStringList({"GIT_ASKPASS", "NOTEPATRA_ASKPASS_SERVER",
                                 "NOTEPATRA_ASKPASS_TOKEN"}),
          hnames.join(","));

    // Pre-supplied token with blank username: GitLab -> oauth2, GitHub -> x-access-token.
    const QByteArray tok = "nptok-gitlab-secret-99887766";
    GitAskpass::setTicketHttpAuth(t1, "https://gitlab.com/team/repo.git", QString(), tok, true,
                                  true);
    g_httpUser = FakeHttpUser();
    Sh u = askHttpAs(t1, "Username for 'https://gitlab.com': ");
    Sh pw = askHttpAs(t1, "Password for 'https://oauth2@gitlab.com': ");
    check("GitLab token with blank username answers oauth2 + token without a popup",
          u.ok && u.out == "oauth2\n" && pw.ok && pw.out == QString::fromLatin1(tok) + "\n" &&
              g_httpUser.asked == 0,
          QString("u=%1 pw=%2 asked=%3").arg(u.out.trimmed(), pw.out.trimmed()).arg(g_httpUser.asked));
    QString saveUrl, saveUser;
    QByteArray saveSec;
    check("saveKeychain records the credential once and wipes on take",
          GitAskpass::takeTicketSaveKeychain(t1, &saveUrl, &saveUser, &saveSec) &&
              saveUrl == "https://gitlab.com" && saveUser == "oauth2" && saveSec == tok &&
              !GitAskpass::takeTicketSaveKeychain(t1, &saveUrl, &saveUser, &saveSec));
    check("the GitLab token is remembered in memory for this session",
          GitAskpass::hasRememberedHttp("https://gitlab.com/team/other.git"));
    GitAskpass::closeTicket(t1);

    const QString tGh = GitAskpass::openTicket("Clone from GitHub");
    GitAskpass::setTicketHttpAuth(tGh, "https://github.com/org/app.git", QString(),
                                  "nptok-gh-112233", false, false);
    u = askHttpAs(tGh, "Username for 'https://github.com': ");
    pw = askHttpAs(tGh, "Password for 'https://x-access-token@github.com': ");
    check("GitHub token with blank username answers x-access-token + token",
          u.ok && u.out == "x-access-token\n" && pw.ok && pw.out == "nptok-gh-112233\n");
    GitAskpass::closeTicket(tGh);

    // Interactive single-dialog flow: Username asks ONCE, follow-up Password reuses it.
    GitAskpass::forgetAll();
    const QString t2 = GitAskpass::openTicket("Push to origin");
    g_httpUser = FakeHttpUser();
    g_httpUser.user = "devuser";
    g_httpUser.secret = "nptok-interactive-5544";
    g_httpUser.remember = true;
    u = askHttpAs(t2, "Username for 'https://git.example.com': ");
    pw = askHttpAs(t2, "Password for 'https://devuser@git.example.com': ");
    check("interactive sign-in opens ONE dialog for both Username and Password",
          u.ok && u.out == "devuser\n" && pw.ok && pw.out == "nptok-interactive-5544\n" &&
              g_httpUser.asked == 1 &&
              g_httpUser.requests.value(0).host == "git.example.com" &&
              g_httpUser.requests.value(0).purpose == "Push to origin",
          QString("asked=%1 u=%2 pw=%3").arg(g_httpUser.asked).arg(u.out.trimmed(), pw.out.trimmed()));
    // Next job reuses the remembered credential without opening a dialog.
    const QString t3 = GitAskpass::openTicket("Fetch");
    u = askHttpAs(t3, "Username for 'https://git.example.com': ");
    pw = askHttpAs(t3, "Password for 'https://devuser@git.example.com': ");
    check("next job reuses remembered HTTP token without prompting",
          u.ok && u.out == "devuser\n" && pw.ok && pw.out == "nptok-interactive-5544\n" &&
              g_httpUser.asked == 1);
    GitAskpass::forgetTicketHttp(t3);
    check("forgetTicketHttp evicts a rejected token from memory",
          !GitAskpass::hasRememberedHttp("https://git.example.com"));
    GitAskpass::closeTicket(t3);
    GitAskpass::closeTicket(t2);

    // Cancel in the HTTP dialog marks the ticket declined.
    const QString t4 = GitAskpass::openTicket("Fetch");
    g_httpUser = FakeHttpUser(); // empty secret = Cancel
    u = askHttpAs(t4, "Username for 'https://gitlab.com': ");
    check("Cancel in HTTP sign-in refuses and marks ticket declined",
          !u.ok && u.out.isEmpty() && GitAskpass::declined(t4));
    GitAskpass::closeTicket(t4);
    GitAskpass::forgetAll();
}

// Local git-http-backend server requiring Basic Auth (runs on Linux, macOS, Windows).
static const char kHttpTokenServer[] = R"PY(
import base64, http.server, os, subprocess, sys

root, portfile, user, token, backend = sys.argv[1:6]
want = 'Basic ' + base64.b64encode((user + ':' + token).encode()).decode()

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
        if not path.startswith('/locked/'):
            return self.reply(404)
        if self.headers.get('Authorization', '') != want:
            return self.reply(401, [('WWW-Authenticate', 'Basic realm="token-test"')])
        path = path[len('/locked'):]
        env = dict(os.environ)
        env.update({'GIT_PROJECT_ROOT': root, 'GIT_HTTP_EXPORT_ALL': '1', 'PATH_INFO': path,
                    'QUERY_STRING': query, 'REQUEST_METHOD': self.command,
                    'CONTENT_TYPE': self.headers.get('Content-Type', ''),
                    'CONTENT_LENGTH': str(len(data)), 'REMOTE_USER': user,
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

static void testHttpTokenServer(const QString &root) {
    std::printf("== real HTTP token server: Test, Clone, Connect, Push, Fetch ==\n");
    QString python = QStandardPaths::findExecutable("python3");
    if (python.isEmpty())
        python = QStandardPaths::findExecutable("python");
    const QString execPath = git(root, {"--exec-path"}).out.trimmed();
    QString backend = execPath + "/git-http-backend";
#ifdef Q_OS_WIN
    backend += ".exe";
#endif
    if (python.isEmpty() || !QFileInfo(backend).isFile()) {
        skip("http token server", "python3 or git-http-backend unavailable");
        return;
    }
    const QString srvDir = root + "/http_srv";
    const QString seedDir = root + "/http_seed";
    QDir().mkpath(srvDir);
    QDir().mkpath(seedDir);
    git(seedDir, {"init", "-q"});
    put(seedDir + "/README.md", "hello over https token\n");
    git(seedDir, {"add", "README.md"});
    git(seedDir, {"-c", "user.name=T", "-c", "user.email=t@example.invalid", "commit", "-q", "-m",
                  "seed"});
    git(root, {"clone", "-q", "--bare", seedDir, srvDir + "/project.git"});

    const QByteArray token = "NpToken-RealServer-88332211";
    const QString script = root + "/http_token_srv.py";
    const QString portFile = root + "/http_token_port";
    put(script, kHttpTokenServer);
    QProcess server;
    server.setProcessChannelMode(QProcess::ForwardedErrorChannel);
    server.start(python, {"-I", script, srvDir, portFile, "oauth2", QString::fromLatin1(token),
                          backend});
    const bool up = waitFor([&] { return QFileInfo::exists(portFile); }, 20000);
    check("local HTTP token server started", up);
    if (!up) {
        server.kill();
        server.waitForFinished(3000);
        return;
    }
    const QString url =
        "http://127.0.0.1:" + QString::fromUtf8(slurp(portFile)).trimmed() + "/locked/project.git";

    // Also test askpass from a folder containing spaces (like C:\Program Files\Notepatra)
    // to verify Git for Windows / POSIX GIT_ASKPASS handles spaced binary paths.
    const QString spacedDir = root + "/Program Files Like";
    QDir().mkpath(spacedDir);
    const QString selfBin = QCoreApplication::applicationFilePath();
    const QString spacedBin = spacedDir + "/" + QFileInfo(selfBin).fileName();
    QFile::remove(spacedBin);
    const bool copied = QFile::copy(selfBin, spacedBin);
    if (copied) {
        QFile::setPermissions(spacedBin, QFile::permissions(selfBin));
        GitAskpass::enable(spacedBin);
    } else {
        GitAskpass::enable(selfBin);
    }
    GitAskpass::forgetAll();
    installFakeHttpUser();

    GitEngine probe(root);
    // 1. Test connection with pre-supplied token succeeds with zero popup.
    GitHttpAuth goodAuth;
    goodAuth.user = "oauth2";
    goodAuth.secret = token;
    goodAuth.rememberSession = false;
    g_httpUser = FakeHttpUser();
    GitOutcome o = runAndWait(
        [&](GitEngine::Done d) { probe.testRemote(url, d, QString(), true, goodAuth); });
    check("Test connection over HTTP with access token succeeds (from spaced exe path)",
          o.ok && g_httpUser.asked == 0, describe(o));

    // 2. Test connection with wrong token fails and does not cache bad token.
    GitHttpAuth badAuth;
    badAuth.user = "oauth2";
    badAuth.secret = "wrong-token-value";
    badAuth.rememberSession = true;
    g_httpUser = FakeHttpUser(); // Cancel if asked again
    o = runAndWait([&](GitEngine::Done d) { probe.testRemote(url, d, QString(), true, badAuth); });
    check("Test connection with wrong token fails and evicts cached token",
          !o.ok && o.errorKind == GitErrorKind::NeedsSignIn &&
              !GitAskpass::hasRememberedHttp(url),
          describe(o));

    // 3. Clone with pre-supplied token succeeds and never writes token to .git/config.
    const QString cloned = root + "/http_work/cloned_repo";
    QDir().mkpath(root + "/http_work");
    GitEngine cloner(root + "/http_work");
    goodAuth.rememberSession = true;
    o = runAndWait([&](GitEngine::Done d) {
        cloner.clone(url, cloned, GitSource::Button, d, QString(), goodAuth);
    });
    check("Clone with HTTPS access token succeeds",
          o.ok && QFileInfo::exists(cloned + "/README.md"), describe(o));
    const QString remoteCfg = git(cloned, {"remote", "get-url", "origin"}).out.trimmed();
    check("Clone writes clean remote URL with NO token in .git/config",
          remoteCfg == url && !remoteCfg.contains(QString::fromLatin1(token)), remoteCfg);

    // 4. Connect (remoteAdd) + Push + Fetch via interactive sign-in dialog (ONE prompt).
    GitAskpass::forgetAll();
    const QString connected = root + "/http_work/connected_repo";
    QDir().mkpath(connected);
    git(connected, {"init", "-q"});
    GitEngine connEng(connected);
    openEngine(connEng);
    o = runAndWait(
        [&](GitEngine::Done d) { connEng.remoteAdd("origin", url, GitSource::Button, d); });
    check("Connect (remoteAdd) adds the clean HTTPS URL", o.ok, describe(o));
    g_httpUser = FakeHttpUser();
    g_httpUser.user = "oauth2";
    g_httpUser.secret = token;
    g_httpUser.remember = true;
    o = runAndWait([&](GitEngine::Done d) { connEng.fetchAll(GitSource::Button, d); });
    check("Fetch after Connect prompts interactively ONCE and succeeds",
          o.ok && g_httpUser.asked == 1, QString("asked=%1 %2").arg(g_httpUser.asked).arg(describe(o)));
    o = runAndWait([&](GitEngine::Done d) { connEng.fetchAll(GitSource::Button, d); });
    check("Next Fetch reuses the session token without prompting again",
          o.ok && g_httpUser.asked == 1, QString("asked=%1").arg(g_httpUser.asked));

    // Push a commit from the cloned repo using the remembered token.
    GitEngine cloneEng(cloned);
    openEngine(cloneEng);
    put(cloned + "/pushed.txt", "pushed with token\n");
    git(cloned, {"add", "pushed.txt"});
    git(cloned, {"-c", "user.name=T", "-c", "user.email=t@example.invalid", "commit", "-q", "-m",
                 "push with token"});
    o = runAndWait(
        [&](GitEngine::Done d) { cloneEng.push("origin", "main", true, GitSource::Button, d); });
    check("Push with token succeeds", o.ok, describe(o));
    check("Server received the commit pushed with token",
          git(srvDir + "/project.git", {"log", "-1", "--format=%s", "main"}).out.trimmed() ==
              "push with token");

    // 5. Cancel in interactive dialog fails cleanly with plain message.
    GitAskpass::forgetAll();
    g_httpUser = FakeHttpUser(); // Cancel
    o = runAndWait([&](GitEngine::Done d) { cloneEng.fetchAll(GitSource::Button, d); });
    check("Cancel in HTTP sign-in fails with NeedsSignIn and plain message",
          !o.ok && o.errorKind == GitErrorKind::NeedsSignIn &&
              o.message.contains("cancelled", Qt::CaseInsensitive),
          describe(o));

    // 6. Zero token leaks anywhere in repo, .git/config, home, or activity log.
    const QStringList leaks = filesHolding(cloned, token) + filesHolding(connected, token) +
                              filesHolding(root + "/home", token);
    check("HTTP access token is in NO file on disk (.git/config, activity log, home)",
          leaks.isEmpty(), leaks.join("\n"));
    QString log;
    for (const GitActivityEntry &en : cloneEng.activity().entries())
        log += QString::fromUtf8(QJsonDocument(en.toJson()).toJson());
    for (const GitActivityEntry &en : connEng.activity().entries())
        log += QString::fromUtf8(QJsonDocument(en.toJson()).toJson());
    check("HTTP access token is never in activity entries",
          !log.contains(QString::fromLatin1(token)));

    GitAskpass::enable(selfBin);
    GitAskpass::forgetAll();
    server.kill();
    server.waitForFinished(3000);
}

int main(int argc, char **argv) {
    // ssh/git runs this binary as its askpass program, like Notepatra's own.
    if (GitAskpass::isClientInvocation(argc, argv))
        return GitAskpass::runClient(argc, argv);
    QCoreApplication app(argc, argv);
    QTemporaryDir tmp;
    if (!tmp.isValid())
        return 2;
    const QString root = tmp.path() + QString::fromUtf8("/ssh ü");
    const QString home = root + "/home";
    QDir().mkpath(home + "/.config");
    put(home + "/gitconfig", "[user]\n\tname = Ssh Test\n\temail = ssh@example.invalid\n"
                             "[init]\n\tdefaultBranch = main\n[gc]\n\tauto = 0\n");
    npSetEnv("HOME", home);
    npSetEnv("XDG_CONFIG_HOME", home + "/.config");
    npSetEnv("GIT_CONFIG_GLOBAL", home + "/gitconfig");
    qputenv("GIT_CONFIG_NOSYSTEM", "1");
    for (const char *v : {"GIT_DIR", "GIT_WORK_TREE", "GIT_INDEX_FILE", "GIT_SSH",
                          "GIT_SSH_COMMAND", "GIT_ASKPASS", "SSH_ASKPASS", "SSH_ASKPASS_REQUIRE"})
        qunsetenv(v);
    if (!git(root, {"--version"}).ok) {
        std::printf("SKIP: git is not installed\n\n0 passed, 0 failed\n");
        return 0;
    }
    testKeyFiles(root);
    testCommands(root);
    testHostTrust(root);
    testAskpass();
    testHttpAskpass();
    testHttpTokenServer(root);
    testServer(root);
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
