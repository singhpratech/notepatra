#pragma once
// SSH keys for Tahni: reading key files (which key, is it locked, its public
// half), the core.sshCommand that picks one, and GitAskpass, which lets ssh
// ask Notepatra for a key's passphrase instead of failing.
//
// GitAskpass: git's ssh runs with SSH_ASKPASS set to Notepatra's own binary
// (SSH_ASKPASS_REQUIRE=force). That copy starts in client mode, sends ssh's
// prompt and a per-job token over a local socket to the running app, and
// prints the answer for ssh. The passphrase never touches disk, argv or the
// activity log; only "Enter passphrase for key '…'" prompts are answered.

#include <QByteArray>
#include <QList>
#include <QPair>
#include <QString>

class QObject;

#include <functional>
#include <memory>

namespace GitSsh {

struct KeyInfo {
    QString path;              // the private key file
    bool isPrivateKey = false; // an SSH private key this can read
    bool encrypted = false;    // locked with a passphrase
    bool opensshFormat = false;
    QString type;        // "ED25519", "RSA", "ECDSA", ... ("" if unknown)
    QString publicLine;  // "ssh-ed25519 AAAA… comment", "" if unknown
    QString fingerprint; // "SHA256:…", "" if unknown
    // Other users can read or write it: ssh refuses such a key file
    // ("UNPROTECTED PRIVATE KEY FILE"). Never set on Windows.
    bool tooOpen = false;
};

// Reads at most 64 KiB; never the passphrase-protected part.
KeyInfo inspect(const QString &path);
// chmod 600: true when the file is private afterwards (a FAT USB stick or
// a shared drive may not keep permissions).
bool makePrivate(const QString &path);
// The private keys in a folder (any file name), sorted by name.
QList<KeyInfo> keysIn(const QString &dir);
QString defaultKeyDir(); // ~/.ssh
// The key files ssh tries when none is chosen, in its order.
QStringList defaultKeyNames();
// "ssh -i '<key>' -o IdentitiesOnly=yes", quoted for the shell git uses
// (-o IdentityFile= with %% when the name has a %).
QString commandForKey(const QString &keyPath);
// current with its key options replaced by keyPath's; the program and the
// other options stay as written. commandForKey() when current is empty.
QString commandWithKey(const QString &current, const QString &keyPath);
// current without its key options; "" when only "ssh" is left.
QString commandWithoutKey(const QString &current);
// The key an ssh command names (-i, -o IdentityFile=; "" if none), ~ expanded.
QString keyFromCommand(const QString &sshCommand);
// ssh -V output: OpenSSH 8.4 or later, which honours
// SSH_ASKPASS_REQUIRE=force (older ones ask on a terminal instead).
bool honoursAskpassRequire(const QString &versionText);
// Runs the command's ssh with -V once (cached). Git for Windows' own ssh
// for a bare "ssh" on Windows.
bool askpassCapable(const QString &sshCommand);
// The key named in ssh's "Enter passphrase for key '…': " prompt, "" for
// any other prompt (host keys, passwords, PINs).
QString promptKey(const QString &prompt);

// ── A server this computer hasn't met ("Trust this server?") ───────────
// ssh stops at "Host key verification failed" before any passphrase. Tahni
// reads the server's keys (ssh-keyscan), shows their fingerprints, and on
// the user's yes writes them to known_hosts; the action then runs again.

struct HostKey {
    QString type;        // "ssh-ed25519", "ssh-rsa", "ecdsa-sha2-nistp256"
    QString blob;        // base64, as in known_hosts
    QString fingerprint; // "SHA256:…"
};

struct HostScan {
    QString host;           // the name known_hosts gets (after ~/.ssh/config)
    int port = 22;
    QString scanAddress;    // the machine to ask (differs from host with HostKeyAlias)
    QList<HostKey> keys;
    QString knownHostsFile; // where a yes is written
    QString publishedBy;    // "GitLab.com" / "GitHub.com" when a key matches theirs
    bool contradictsPublished = false; // a key differs from the published one: never trust
    QString error;          // why nothing could be read ("" when keys were read)
};

// Host and port in an ssh remote address ("git@host:path", "ssh://…");
// false for https, file paths and anything else.
bool sshTarget(const QString &url, QString *host, int *port);
// "SHA256:…" of a base64 key blob ("" when it isn't base64).
QString hostKeyFingerprint(const QString &blobBase64);
// ssh-keyscan's output: "host type blob" lines; comments and noise skipped.
QList<HostKey> parseKeyscan(const QString &output);
// The line(s) ssh -G printed for one option ("hostname", "port", …).
QString sshConfigValue(const QString &sshGOutput, const QString &option);
// Sets publishedBy / contradictsPublished from the fingerprints GitLab.com
// and GitHub.com publish (Ed25519).
void checkPublished(HostScan *scan);
// "host type blob" or "[host]:port type blob".
QString knownHostsLine(const HostScan &scan, const HostKey &key);
// Appends the keys to scan.knownHostsFile (made private if new).
bool trustHost(const HostScan &scan, QString *error);
// Reads the server's keys, off the GUI thread's time: `done` runs later on
// `context`'s thread, or never if `context` is gone.
void scanHost(const QString &url, QObject *context, std::function<void(const HostScan &)> done);

} // namespace GitSsh

struct GitAskpassRequest {
    QString keyPath;
    QString prompt;
    QString purpose; // the action that needs it ("Push to origin")
};

// One question from ssh, answered once.
class GitAskpassPrompt {
  public:
    GitAskpassRequest request;
    // remember: keep it in memory until Notepatra quits (never on disk).
    void answer(const QByteArray &secret, bool remember);
    void refuse(); // the user cancelled
    bool isOpen() const;
    // ssh stopped waiting (Cancel, the time limit): close the dialog.
    std::function<void()> onClosed;

    // GitAskpass's side: sends the answer to ssh.
    std::function<void(bool, const QByteArray &, bool)> m_reply;
    bool m_open = true;
};

class GitAskpass {
  public:
    using Provider = std::function<void(std::shared_ptr<GitAskpassPrompt>)>;
    // GUI thread. program: a binary whose main() calls runClient() when
    // isClientInvocation() (Notepatra's main.cpp, or a test's). Until this
    // is called, or when the local server can't start, ssh runs in batch
    // mode as before.
    static bool enable(const QString &program);
    // Who asks the user (Tahni's passphrase dialog). Without one, every
    // prompt is refused.
    static void setProvider(Provider provider);
    static void disable();
    static bool enabled();

    // Job side, any thread. A ticket per job: the env its ssh runs with,
    // whether a prompt is on screen (time limits pause), and whether the
    // user cancelled one.
    static QString openTicket(const QString &purpose);
    static void closeTicket(const QString &token);
    // The key the job's ssh command names (-i): ssh cuts the path in its
    // prompt at 100 bytes, so a cut-off prompt is matched back to this.
    static void setTicketKey(const QString &token, const QString &keyPath);
    static QList<QPair<QString, QString>> env(const QString &token);
    static bool waiting(const QString &token);
    static bool declined(const QString &token);

    static bool hasRemembered(const QString &keyPath);
    static void forgetAll();

    // Client mode: main() runs this before anything else.
    static bool isClientInvocation(int argc, char **argv);
    static int runClient(int argc, char **argv);
};
