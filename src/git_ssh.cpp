#include "git_ssh.h"

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLocalServer>
#include <QLocalSocket>
#include <QMutex>
#include <QMutexLocker>
#include <QPointer>
#include <QProcess>
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QSet>
#include <QStandardPaths>
#include <QUrl>
#include <QtEndian>

#include <cstdio>
#ifdef Q_OS_WIN
#include <windows.h>
#include <tlhelp32.h>
#else
#include <unistd.h>
#endif

namespace GitSsh {
namespace {

constexpr qint64 kMaxKeyFile = 64 * 1024;

QString typeName(const QByteArray &alg) {
    if (alg == "ssh-ed25519")
        return QStringLiteral("ED25519");
    if (alg == "sk-ssh-ed25519@openssh.com")
        return QStringLiteral("ED25519-SK");
    if (alg == "ssh-rsa")
        return QStringLiteral("RSA");
    if (alg.startsWith("ecdsa-sha2-"))
        return QStringLiteral("ECDSA");
    if (alg.startsWith("sk-ecdsa-sha2-"))
        return QStringLiteral("ECDSA-SK");
    if (alg == "ssh-dss")
        return QStringLiteral("DSA");
    return QString::fromLatin1(alg);
}

QString fingerprintOf(const QByteArray &blob) {
    return QStringLiteral("SHA256:") +
           QString::fromLatin1(QCryptographicHash::hash(blob, QCryptographicHash::Sha256)
                                   .toBase64(QByteArray::OmitTrailingEquals));
}

// The first string inside a public key blob is its algorithm name.
QByteArray blobAlgorithm(const QByteArray &blob) {
    if (blob.size() < 4)
        return QByteArray();
    const quint32 n = qFromBigEndian<quint32>(blob.constData());
    if (n > quint32(blob.size() - 4))
        return QByteArray();
    return blob.mid(4, int(n));
}

// "alg base64 comment" from a .pub file; false when it isn't one.
bool readPublicLine(const QString &path, QByteArray *alg, QByteArray *blob, QString *line) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly) || f.size() > kMaxKeyFile)
        return false;
    const QByteArray text = f.readAll().trimmed();
    const QList<QByteArray> parts = text.split(' ');
    if (parts.size() < 2)
        return false;
    const QByteArray b = QByteArray::fromBase64(parts.at(1));
    if (b.isEmpty() || blobAlgorithm(b) != parts.at(0))
        return false;
    *alg = parts.at(0);
    *blob = b;
    *line = QString::fromUtf8(text).simplified();
    return true;
}

} // namespace

KeyInfo inspect(const QString &path) {
    KeyInfo k;
    k.path = path;
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly) || f.size() > kMaxKeyFile)
        return k;
    const QByteArray text = f.readAll().trimmed();
    QByteArray alg, blob;
    if (text.startsWith("-----BEGIN OPENSSH PRIVATE KEY-----")) {
        const int s = text.indexOf('\n');
        const int e = text.indexOf("-----END OPENSSH PRIVATE KEY-----");
        if (s < 0 || e <= s)
            return k;
        QByteArray b64 = text.mid(s, e - s);
        b64.replace('\n', QByteArray()).replace('\r', QByteArray()).replace(' ', QByteArray());
        const QByteArray raw = QByteArray::fromBase64(b64);
        static const QByteArray magic("openssh-key-v1\0", 15);
        if (!raw.startsWith(magic))
            return k;
        int pos = magic.size();
        auto u32 = [&](quint32 *v) {
            if (pos + 4 > raw.size())
                return false;
            *v = qFromBigEndian<quint32>(raw.constData() + pos);
            pos += 4;
            return true;
        };
        auto str = [&](QByteArray *out) {
            quint32 n = 0;
            if (!u32(&n) || n > quint32(raw.size() - pos))
                return false;
            *out = raw.mid(pos, int(n));
            pos += int(n);
            return true;
        };
        QByteArray cipher, kdf, kdfOptions;
        quint32 count = 0;
        if (!str(&cipher) || !str(&kdf) || !str(&kdfOptions) || !u32(&count) || count < 1 ||
            !str(&blob))
            return k;
        k.isPrivateKey = true;
        k.opensshFormat = true;
        k.encrypted = cipher != "none";
        alg = blobAlgorithm(blob);
    } else {
        static const struct {
            const char *header;
            const char *type;
        } legacy[] = {{"-----BEGIN RSA PRIVATE KEY-----", "RSA"},
                      {"-----BEGIN EC PRIVATE KEY-----", "ECDSA"},
                      {"-----BEGIN DSA PRIVATE KEY-----", "DSA"},
                      {"-----BEGIN PRIVATE KEY-----", ""},
                      {"-----BEGIN ENCRYPTED PRIVATE KEY-----", ""}};
        for (const auto &l : legacy) {
            if (!text.startsWith(l.header))
                continue;
            k.isPrivateKey = true;
            k.type = QString::fromLatin1(l.type);
            k.encrypted = text.contains("Proc-Type: 4,ENCRYPTED") ||
                          text.startsWith("-----BEGIN ENCRYPTED PRIVATE KEY-----");
            break;
        }
        if (!k.isPrivateKey)
            return k;
    }
    // The .pub next to it carries the comment; only when it is this key's.
    QByteArray pubAlg, pubBlob;
    QString line;
    if (readPublicLine(path + QStringLiteral(".pub"), &pubAlg, &pubBlob, &line) &&
        (blob.isEmpty() || pubBlob == blob)) {
        alg = pubAlg;
        blob = pubBlob;
        k.publicLine = line;
    } else if (!blob.isEmpty() && !alg.isEmpty()) {
        k.publicLine =
            QString::fromLatin1(alg) + QLatin1Char(' ') + QString::fromLatin1(blob.toBase64());
    }
    if (!alg.isEmpty())
        k.type = typeName(alg);
    if (!blob.isEmpty())
        k.fingerprint = fingerprintOf(blob);
#ifndef Q_OS_WIN
    // OpenSSH's own test: any group or other bit on the file.
    k.tooOpen = QFileInfo(path).permissions() &
                (QFileDevice::ReadGroup | QFileDevice::WriteGroup | QFileDevice::ExeGroup |
                 QFileDevice::ReadOther | QFileDevice::WriteOther | QFileDevice::ExeOther);
#endif
    return k;
}

bool makePrivate(const QString &path) {
#ifdef Q_OS_WIN
    Q_UNUSED(path);
    return true;
#else
    QFile::setPermissions(path, QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                                    QFileDevice::ReadUser | QFileDevice::WriteUser);
    return !inspect(path).tooOpen;
#endif
}

QList<KeyInfo> keysIn(const QString &dir) {
    QList<KeyInfo> out;
    const QFileInfoList files = QDir(dir).entryInfoList(
        QDir::Files | QDir::Hidden | QDir::NoDotAndDotDot | QDir::Readable, QDir::Name);
    for (const QFileInfo &fi : files) {
        const QString name = fi.fileName();
        if (name.endsWith(QLatin1String(".pub")) || name.startsWith(QLatin1String("known_hosts")) ||
            name.startsWith(QLatin1String("authorized_keys")) || name == QLatin1String("config") ||
            fi.size() > kMaxKeyFile || fi.size() < 64)
            continue;
        const KeyInfo k = inspect(fi.absoluteFilePath());
        if (k.isPrivateKey)
            out.append(k);
    }
    return out;
}

QString defaultKeyDir() {
    return QDir::home().filePath(QStringLiteral(".ssh"));
}

QStringList defaultKeyNames() {
    // OpenSSH's own order when no key is named.
    return {QStringLiteral("id_rsa"),     QStringLiteral("id_ecdsa"),
            QStringLiteral("id_ecdsa_sk"), QStringLiteral("id_ed25519"),
            QStringLiteral("id_ed25519_sk"), QStringLiteral("id_dsa")};
}

namespace {

// A word of an ssh command, split as the shell git runs it with does, and
// where it sits in the command ([start, end)).
struct Word {
    QString text;
    int start = 0;
    int end = 0;
};

QList<Word> splitCommand(const QString &cmd) {
    QList<Word> words;
    QString cur;
    bool inWord = false;
    int start = 0;
    QChar quote;
    const int n = cmd.size();
    for (int i = 0; i < n; ++i) {
        const QChar c = cmd.at(i);
        if (quote == QLatin1Char('\'')) {
            if (c == QLatin1Char('\''))
                quote = QChar();
            else
                cur += c;
            continue;
        }
        if (quote == QLatin1Char('"')) {
            if (c == QLatin1Char('"'))
                quote = QChar();
            else if (c == QLatin1Char('\\') && i + 1 < n &&
                     QStringLiteral("\"\\$`").contains(cmd.at(i + 1)))
                cur += cmd.at(++i);
            else
                cur += c;
            continue;
        }
        if (c.isSpace()) {
            if (inWord)
                words << Word{cur, start, i};
            cur.clear();
            inWord = false;
            continue;
        }
        if (!inWord) {
            inWord = true;
            start = i;
        }
        if (c == QLatin1Char('\'') || c == QLatin1Char('"'))
            quote = c;
        else if (c == QLatin1Char('\\') && i + 1 < n)
            cur += cmd.at(++i);
        else
            cur += c;
    }
    if (inWord)
        words << Word{cur, start, n};
    return words;
}

// The program's word, after any VAR=value prefixes; -1 if none.
int programIndex(const QList<Word> &w) {
    static const QRegularExpression assignment(QStringLiteral("^[A-Za-z_][A-Za-z0-9_]*="));
    for (int i = 0; i < w.size(); ++i)
        if (!assignment.match(w.at(i).text).hasMatch())
            return i;
    return -1;
}

// The word that runs ssh itself ("ssh", "/usr/bin/ssh", ".../ssh.exe"),
// -1 if none: a wrapper (torsocks ssh, env FOO=1 ssh, sshpass ... ssh)
// takes its own options before it.
int sshIndex(const QList<Word> &w) {
    for (int i = qMax(0, programIndex(w)); i < w.size(); ++i) {
        QString base = QFileInfo(w.at(i).text).fileName();
        if (base.endsWith(QLatin1String(".exe"), Qt::CaseInsensitive))
            base.chop(4);
        if (base.compare(QLatin1String("ssh"), Qt::CaseInsensitive) == 0)
            return i;
    }
    return -1;
}

// Where ssh's own options start: after the ssh word, else (a wrapper
// script of the user's) after the program.
int optionsFrom(const QList<Word> &w) {
    const int s = sshIndex(w);
    return s >= 0 ? s + 1 : programIndex(w) + 1;
}

QString shellQuote(const QString &s) {
    QString q = s;
    q.replace(QLatin1Char('\''), QStringLiteral("'\\''"));
    return QLatin1Char('\'') + q + QLatin1Char('\'');
}

// An option that names a key: -i FILE, -iFILE, -o IdentityFile=FILE, or
// -o IdentitiesOnly=... (file stays "").
struct KeyOption {
    int first = 0; // word indexes, inclusive
    int last = 0;
    bool identityFile = false;
    QString file;
};

// ssh's %-tokens in an IdentityFile: %% is a %, %d the home folder; the
// others (%u, %h...) are left as they are.
QString expandPercent(const QString &f) {
    QString out;
    for (int i = 0; i < f.size(); ++i) {
        if (f.at(i) == QLatin1Char('%') && i + 1 < f.size()) {
            const QChar n = f.at(i + 1);
            if (n == QLatin1Char('%')) {
                out += QLatin1Char('%');
                ++i;
                continue;
            }
            if (n == QLatin1Char('d')) {
                out += QDir::homePath();
                ++i;
                continue;
            }
        }
        out += f.at(i);
    }
    return out;
}

QList<KeyOption> keyOptions(const QList<Word> &w, int from) {
    static const QRegularExpression opt(
        QStringLiteral("^\\s*(IdentityFile|IdentitiesOnly)\\s*(?:=|\\s)\\s*(.*)$"),
        QRegularExpression::CaseInsensitiveOption);
    QList<KeyOption> out;
    for (int i = qMax(0, from); i < w.size(); ++i) {
        const QString &s = w.at(i).text;
        if (s == QLatin1String("-i") && i + 1 < w.size()) {
            out << KeyOption{i, i + 1, true, w.at(i + 1).text};
            ++i;
            continue;
        }
        if (s.startsWith(QLatin1String("-i")) && s.size() > 2) {
            out << KeyOption{i, i, true, s.mid(2)};
            continue;
        }
        QString value;
        int last = i;
        if (s == QLatin1String("-o") && i + 1 < w.size()) {
            value = w.at(i + 1).text;
            last = i + 1;
        } else if (s.startsWith(QLatin1String("-o")) && s.size() > 2) {
            value = s.mid(2);
        }
        const QRegularExpressionMatch m = opt.match(value);
        if (!value.isEmpty() && m.hasMatch()) {
            const bool file = m.captured(1).compare(QLatin1String("IdentityFile"),
                                                    Qt::CaseInsensitive) == 0;
            QString f = m.captured(2).trimmed();
            if (f.size() >= 2 && f.startsWith(QLatin1Char('"')) && f.endsWith(QLatin1Char('"')))
                f = f.mid(1, f.size() - 2);
            out << KeyOption{i, last, file, file ? expandPercent(f) : QString()};
            i = last;
        }
    }
    return out;
}

// The ssh options that choose keyPath, quoted for the shell.
QString keyArgs(const QString &keyPath) {
    QString p = QDir::fromNativeSeparators(keyPath);
    // ssh expands %-tokens in key paths, -i ones too, and -i checks the
    // unexpanded name exists: a % in the name needs IdentityFile and %%.
    if (p.contains(QLatin1Char('%'))) {
        p.replace(QLatin1String("%"), QLatin1String("%%"));
        return QStringLiteral("-o ") + shellQuote(QStringLiteral("IdentityFile=") + p) +
               QStringLiteral(" -o IdentitiesOnly=yes");
    }
    return QStringLiteral("-i ") + shellQuote(p) + QStringLiteral(" -o IdentitiesOnly=yes");
}

// cmd without its key options (the rest kept as written).
QString withoutKeyOptions(const QString &cmd, const QList<Word> &w) {
    QString out = cmd;
    const QList<KeyOption> opts = keyOptions(w, optionsFrom(w));
    for (int k = opts.size() - 1; k >= 0; --k) {
        const int s = w.at(opts.at(k).first).start;
        int e = w.at(opts.at(k).last).end;
        while (e < out.size() && out.at(e).isSpace())
            ++e;
        out.remove(s, e - s);
    }
    return out.trimmed();
}

} // namespace

QString commandForKey(const QString &keyPath) {
    return QStringLiteral("ssh ") + keyArgs(keyPath);
}

QString commandWithKey(const QString &current, const QString &keyPath) {
    const QList<Word> w = splitCommand(current);
    if (programIndex(w) < 0)
        return commandForKey(keyPath);
    QString out = withoutKeyOptions(current, w);
    const int ssh = sshIndex(w);
    if (ssh < 0) // a wrapper script of the user's: it passes them on
        return out + QLatin1Char(' ') + keyArgs(keyPath);
    // The removed options all come after the ssh word, so its end holds.
    out.insert(w.at(ssh).end, QLatin1Char(' ') + keyArgs(keyPath));
    return out.trimmed();
}

QString commandWithoutKey(const QString &current) {
    const QList<Word> w = splitCommand(current);
    if (programIndex(w) < 0)
        return QString();
    const QString rest = withoutKeyOptions(current, w);
    const QList<Word> left = splitCommand(rest);
    if (left.size() == 1 && left.first().text == QLatin1String("ssh"))
        return QString(); // nothing of the user's own: unset it
    return rest;
}

QString keyFromCommand(const QString &cmd) {
    const QList<Word> w = splitCommand(cmd);
    QString path;
    for (const KeyOption &o : keyOptions(w, optionsFrom(w)))
        if (o.identityFile && !o.file.isEmpty()) {
            path = o.file;
            break;
        }
    if (path.startsWith(QLatin1String("~/")))
        path = QDir::homePath() + path.mid(1);
    return path;
}

bool honoursAskpassRequire(const QString &versionText) {
    static const QRegularExpression re(QStringLiteral("OpenSSH_(?:for_Windows_)?(\\d+)\\.(\\d+)"));
    const QRegularExpressionMatch m = re.match(versionText);
    if (!m.hasMatch())
        return false;
    const int major = m.captured(1).toInt(), minor = m.captured(2).toInt();
    return major > 8 || (major == 8 && minor >= 4);
}

#ifdef Q_OS_WIN
// Git for Windows' own OpenSSH tools (ssh.exe, ssh-keyscan.exe), which live
// in <root>/usr/bin/ — NOT on Windows PATH. Derived from `git --exec-path`
// (<root>/mingw64/libexec/git-core; scoop and choco shims included).
static QString gitForWindowsTool(const QString &toolName) {
    static QMutex mu;
    static QString usrBin;
    static bool looked = false;
    QMutexLocker lock(&mu);
    if (!looked) {
        QProcess p;
        p.start(QStringLiteral("git"), {QStringLiteral("--exec-path")});
        p.closeWriteChannel();
        if (p.waitForStarted(5000) && p.waitForFinished(5000) &&
            p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0) {
            looked = true;
            const QString exec = QString::fromLocal8Bit(p.readAllStandardOutput()).trimmed();
            if (!exec.isEmpty()) {
                for (const char *rel : {"/../../../usr/bin", "/../../usr/bin"}) {
                    const QString cand = QDir::cleanPath(exec + QLatin1String(rel));
                    if (QFileInfo(cand + QLatin1String("/ssh.exe")).isExecutable()) {
                        usrBin = cand;
                        break;
                    }
                }
            }
        } else if (p.state() != QProcess::NotRunning) {
            p.kill();
            p.waitForFinished(1000);
        }
    }
    if (usrBin.isEmpty())
        return QString();
    const QString path = usrBin + QLatin1Char('/') + toolName;
    return QFileInfo(path).isExecutable() ? path : QString();
}
#endif

bool askpassCapable(const QString &sshCommand) {
    const QList<Word> w = splitCommand(sshCommand);
    const int ssh = sshIndex(w), program = programIndex(w);
    if (program < 0)
        return false;
    QString exe = w.at(ssh >= 0 ? ssh : program).text;
    if (exe.startsWith(QLatin1String("~/")))
        exe = QDir::homePath() + exe.mid(1);
#ifdef Q_OS_WIN
    if (exe.compare(QLatin1String("ssh"), Qt::CaseInsensitive) == 0 ||
        exe.compare(QLatin1String("ssh.exe"), Qt::CaseInsensitive) == 0) {
        const QString own = gitForWindowsTool(QStringLiteral("ssh.exe"));
        if (!own.isEmpty())
            exe = own;
    }
#endif
    static QMutex mu;
    static QHash<QString, bool> known;
    {
        QMutexLocker lock(&mu);
        const auto it = known.constFind(exe);
        if (it != known.constEnd())
            return *it;
    }
    QProcess p;
    p.setProcessChannelMode(QProcess::MergedChannels);
    p.start(exe, {QStringLiteral("-V")});
    p.closeWriteChannel();
    if (!p.waitForStarted(5000) || !p.waitForFinished(5000) ||
        p.exitStatus() != QProcess::NormalExit) {
        // Slow (a cold start, a virus scan) or missing: batch mode this
        // time, and ask again next time.
        if (p.state() != QProcess::NotRunning) {
            p.kill();
            p.waitForFinished(1000);
        }
        return false;
    }
    const bool ok = honoursAskpassRequire(QString::fromLocal8Bit(p.readAll()));
    QMutexLocker lock(&mu);
    known.insert(exe, ok);
    return ok;
}

QString normalizeKeyPath(const QString &pathIn) {
    QString p = pathIn.trimmed();
    if (p.isEmpty())
        return p;
#ifdef Q_OS_WIN
    // Git for Windows' MSYS2 ssh names a key /c/Users/...
    static const QRegularExpression drive(QStringLiteral("^/([A-Za-z])/"));
    const QRegularExpressionMatch dm = drive.match(p);
    if (dm.hasMatch())
        p = dm.captured(1).toUpper() + QStringLiteral(":/") + p.mid(3);
    p = QDir::fromNativeSeparators(p);
#endif
    if (p.startsWith(QLatin1String("~/")) || p.startsWith(QLatin1String("~\\")))
        p = QDir::homePath() + QLatin1Char('/') + p.mid(2);
    return p;
}

QString firstKnownHostsFile(const QString &val) {
    const QString s = val.trimmed();
    if (s.isEmpty())
        return QString();
    QString first;
    if (s.startsWith(QLatin1Char('"'))) {
        const int end = s.indexOf(QLatin1Char('"'), 1);
        first = end > 1 ? s.mid(1, end - 1) : s.mid(1);
    } else {
        // ssh -G separates multiple UserKnownHostsFile entries with spaces,
        // e.g. "~/.ssh/known_hosts ~/.ssh/known_hosts2" or
        // "C:\Users\First Last\.ssh\known_hosts C:\Users\First Last\.ssh\known_hosts2".
        // Split only at whitespace that starts a new path root so spaces inside
        // a Windows user folder survive intact.
        static const QRegularExpression nextEntry(
            QStringLiteral("\\s+(?=\"|~/|/|~\\\\|[A-Za-z]:[/\\\\])"));
        const QRegularExpressionMatch m = nextEntry.match(s);
        first = m.hasMatch() ? s.left(m.capturedStart()).trimmed() : s;
    }
    first = normalizeKeyPath(first);
    if (first == QLatin1String("/dev/null") ||
        first.compare(QLatin1String("none"), Qt::CaseInsensitive) == 0)
        return QString();
    return first;
}

QString promptKey(const QString &prompt) {
    // OpenSSH sends "Enter passphrase for key '<path>': " (or older/quoted
    // variants, optionally with "(again)"). Never match host-key prompts or
    // server password prompts ("user@host's password:").
    static const QRegularExpression re(
        QStringLiteral("^Enter passphrase for (?:key )?['\"](.+)['\"](?:\\s*\\(again\\))?:\\s*$"));
    const QRegularExpressionMatch m = re.match(prompt.trimmed() + QLatin1Char(' '));
    return m.hasMatch() ? m.captured(1) : QString();
}

bool httpPrompt(const QString &prompt, bool *isPassword, QString *url) {
    static const QRegularExpression re(
        QStringLiteral("^(Username|Password) for '(https?://[^']+)':\\s*$"),
        QRegularExpression::CaseInsensitiveOption);
    const QRegularExpressionMatch m = re.match(prompt.trimmed() + QLatin1Char(' '));
    if (!m.hasMatch())
        return false;
    if (isPassword)
        *isPassword = m.captured(1).compare(QLatin1String("Password"), Qt::CaseInsensitive) == 0;
    if (url)
        *url = m.captured(2);
    return true;
}

// ── A server this computer hasn't met ──────────────────────────────────

bool sshTarget(const QString &urlIn, QString *host, int *port) {
    const QString url = urlIn.trimmed();
    QString h;
    int p = 22;
    static const QRegularExpression schemeRe(
        QStringLiteral("^(?:git\\+)?ssh://(?:[^@/]+@)?(\\[[^\\]]+\\]|[^:/]+)(?::(\\d+))?(?:/|$)"),
        QRegularExpression::CaseInsensitiveOption);
    const QRegularExpressionMatch m = schemeRe.match(url);
    if (m.hasMatch()) {
        h = m.captured(1);
        if (!m.captured(2).isEmpty())
            p = m.captured(2).toInt();
    } else if (!url.contains(QLatin1String("://"))) {
        // scp form "user@host:path". A drive ("C:\\x") or a path isn't one.
        static const QRegularExpression scpRe(
            QStringLiteral("^(?:[^@/\\\\:]+@)?(\\[[^\\]]+\\]|[^:/\\\\]{2,}):(?!\\\\)"));
        const QRegularExpressionMatch s = scpRe.match(url);
        if (!s.hasMatch())
            return false;
        h = s.captured(1);
    } else {
        return false;
    }
    if (h.startsWith(QLatin1Char('[')) && h.endsWith(QLatin1Char(']')))
        h = h.mid(1, h.size() - 2);
    if (h.isEmpty() || h.startsWith(QLatin1Char('-')) || p <= 0 || p > 65535)
        return false;
    if (host)
        *host = h;
    if (port)
        *port = p;
    return true;
}

QString hostKeyFingerprint(const QString &blobBase64) {
    const QByteArray raw =
        QByteArray::fromBase64(blobBase64.toLatin1(), QByteArray::AbortOnBase64DecodingErrors);
    if (raw.isEmpty())
        return QString();
    QByteArray b64 = QCryptographicHash::hash(raw, QCryptographicHash::Sha256).toBase64();
    while (b64.endsWith('='))
        b64.chop(1);
    return QStringLiteral("SHA256:") + QString::fromLatin1(b64);
}

QList<HostKey> parseKeyscan(const QString &output) {
    QList<HostKey> keys;
    QSet<QString> seen;
    for (const QString &raw : output.split(QLatin1Char('\n'))) {
        const QString line = raw.trimmed();
        if (line.isEmpty() || line.startsWith(QLatin1Char('#')))
            continue;
        const QStringList w = line.split(QLatin1Char(' '), Qt::SkipEmptyParts);
        if (w.size() < 3)
            continue;
        HostKey k;
        k.type = w.at(1);
        k.blob = w.at(2);
        if (!k.type.startsWith(QLatin1String("ssh-")) &&
            !k.type.startsWith(QLatin1String("ecdsa-")) &&
            !k.type.startsWith(QLatin1String("sk-")))
            continue;
        k.fingerprint = hostKeyFingerprint(k.blob);
        if (k.fingerprint.isEmpty() || seen.contains(k.type))
            continue;
        seen.insert(k.type);
        keys.append(k);
    }
    return keys;
}

QString sshConfigValue(const QString &out, const QString &option) {
    const QString want = option.toLower() + QLatin1Char(' ');
    for (const QString &raw : out.split(QLatin1Char('\n'))) {
        const QString line = raw.trimmed();
        if (line.startsWith(want, Qt::CaseInsensitive))
            return line.mid(want.size()).trimmed();
    }
    return QString();
}

void checkPublished(HostScan *scan) {
    // Ed25519 host keys as published by the hosts themselves (and read
    // from them when this was written, 2026-12-29).
    struct Published {
        const char *host, *name, *ed25519;
    };
    static const Published table[] = {
        {"gitlab.com", "GitLab.com", "SHA256:eUXGGm1YGsMAS7vkcx6JOJdOGHPem5gQp4taiCfCLB8"},
        {"github.com", "GitHub.com", "SHA256:+DiY3wvvV6TuJJhbpZisF/zLDA0zPMSvHdkr4UvCOqU"},
    };
    scan->publishedBy.clear();
    scan->contradictsPublished = false;
    if (scan->port != 22)
        return;
    for (const Published &p : table) {
        if (scan->host.compare(QLatin1String(p.host), Qt::CaseInsensitive) != 0)
            continue;
        for (const HostKey &k : scan->keys) {
            if (k.type != QLatin1String("ssh-ed25519"))
                continue;
            if (k.fingerprint == QLatin1String(p.ed25519))
                scan->publishedBy = QLatin1String(p.name);
            else
                scan->contradictsPublished = true;
        }
    }
}

QString knownHostsLine(const HostScan &scan, const HostKey &key) {
    const QString name = scan.port == 22
                             ? scan.host
                             : QStringLiteral("[%1]:%2").arg(scan.host).arg(scan.port);
    return name + QLatin1Char(' ') + key.type + QLatin1Char(' ') + key.blob;
}

bool trustHost(const HostScan &scan, QString *error) {
    auto failWith = [error](const QString &why) {
        if (error)
            *error = why;
        return false;
    };
    if (scan.keys.isEmpty() || scan.host.isEmpty() || scan.contradictsPublished)
        return failWith(QCoreApplication::translate("GitSsh", "There is no server key to trust."));
    const QString path = scan.knownHostsFile.isEmpty()
                             ? defaultKeyDir() + QStringLiteral("/known_hosts")
                             : scan.knownHostsFile;
    const QFileInfo fi(path);
    if (!QDir().mkpath(fi.absolutePath()))
        return failWith(QCoreApplication::translate("GitSsh", "Couldn't create the folder %1.")
                            .arg(QDir::toNativeSeparators(fi.absolutePath())));
    const bool existed = fi.exists();
    QByteArray add;
    if (existed) {
        // A last line with no newline would swallow ours.
        QFile in(path);
        if (in.open(QIODevice::ReadOnly) && in.size() > 0) {
            in.seek(in.size() - 1);
            if (in.read(1) != "\n")
                add += '\n';
        }
    }
    for (const HostKey &k : scan.keys)
        add += knownHostsLine(scan, k).toUtf8() + '\n';
    QFile out(path);
    if (!out.open(QIODevice::WriteOnly | QIODevice::Append))
        return failWith(QCoreApplication::translate("GitSsh", "Couldn't write %1: %2")
                            .arg(QDir::toNativeSeparators(path), out.errorString()));
    if (out.write(add) != add.size() || !out.flush())
        return failWith(QCoreApplication::translate("GitSsh", "Couldn't write %1: %2")
                            .arg(QDir::toNativeSeparators(path), out.errorString()));
    out.close();
#ifndef Q_OS_WIN
    if (!existed) {
        QFile::setPermissions(path, QFile::ReadOwner | QFile::WriteOwner);
        QFile::setPermissions(fi.absolutePath(),
                              QFile::ReadOwner | QFile::WriteOwner | QFile::ExeOwner);
    }
#endif
    return true;
}

void scanHost(const QString &url, QObject *context, std::function<void(const HostScan &)> done) {
    auto scan = std::make_shared<HostScan>();
    QPointer<QObject> ctx(context);
    auto finish = [scan, ctx, done](const QString &error) {
        if (!ctx)
            return;
        scan->error = scan->keys.isEmpty() ? error : QString();
        checkPublished(scan.get());
        done(*scan);
    };
    QString host;
    int port = 22;
    if (!sshTarget(url, &host, &port)) {
        // Later, like every other answer.
        QMetaObject::invokeMethod(
            context,
            [finish]() {
                finish(QCoreApplication::translate("GitSsh", "That isn't an SSH address."));
            },
            Qt::QueuedConnection);
        return;
    }
    scan->host = host;
    scan->port = port;
    // ~/.ssh/config first: an alias has its real name, port and known_hosts
    // file there. Then the keys themselves.
    auto *cfg = new QProcess(context);
    cfg->setProcessChannelMode(QProcess::MergedChannels);
    const bool portGiven = port != 22;
    auto keyscan = [scan, ctx, finish, context]() {
        if (!ctx)
            return;
        auto *ks = new QProcess(context);
        QObject::connect(ks, &QProcess::errorOccurred, context, [ks, finish](QProcess::ProcessError e) {
            if (e != QProcess::FailedToStart)
                return;
            ks->deleteLater();
            finish(QCoreApplication::translate(
                "GitSsh", "ssh-keyscan wasn't found, so the server's key couldn't be read."));
        });
        QObject::connect(ks, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), context,
                         [ks, scan, finish](int, QProcess::ExitStatus) {
                             scan->keys = parseKeyscan(QString::fromUtf8(ks->readAllStandardOutput()));
                             ks->deleteLater();
                             finish(QCoreApplication::translate(
                                 "GitSsh", "The server didn't answer with an SSH key. Check the "
                                           "address and your connection."));
                         });
        QString keyscanExe = QStringLiteral("ssh-keyscan");
#ifdef Q_OS_WIN
        const QString gfwKs = gitForWindowsTool(QStringLiteral("ssh-keyscan.exe"));
        if (!gfwKs.isEmpty())
            keyscanExe = gfwKs;
#endif
        ks->start(keyscanExe,
                  {QStringLiteral("-T"), QStringLiteral("8"), QStringLiteral("-p"),
                   QString::number(scan->port), QStringLiteral("-t"),
                   QStringLiteral("ed25519,ecdsa,rsa"), QStringLiteral("--"),
                   scan->scanAddress.isEmpty() ? scan->host : scan->scanAddress});
        ks->closeWriteChannel();
    };
    auto afterCfg = [cfg, scan, portGiven, keyscan](bool ran) {
        if (ran) {
            const QString out = QString::fromUtf8(cfg->readAll());
            const QString alias = sshConfigValue(out, QStringLiteral("hostkeyalias"));
            const QString real = sshConfigValue(out, QStringLiteral("hostname"));
            const QString lookFor = real.isEmpty() ? scan->host : real;
            const int cfgPort = sshConfigValue(out, QStringLiteral("port")).toInt();
            if (!portGiven && cfgPort > 0 && cfgPort <= 65535)
                scan->port = cfgPort;
            const QString file =
                firstKnownHostsFile(sshConfigValue(out, QStringLiteral("userknownhostsfile")));
            if (!file.isEmpty())
                scan->knownHostsFile = file;
            // Ask the real machine; record it under the alias when one is set.
            scan->scanAddress = lookFor;
            scan->host = alias.isEmpty() ? lookFor : alias;
        }
        cfg->deleteLater();
        keyscan();
    };
    QObject::connect(cfg, &QProcess::errorOccurred, context, [afterCfg](QProcess::ProcessError e) {
        if (e == QProcess::FailedToStart)
            afterCfg(false);
    });
    QObject::connect(cfg, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), context,
                     [afterCfg](int code, QProcess::ExitStatus st) {
                         afterCfg(st == QProcess::NormalExit && code == 0);
                     });
    QStringList args{QStringLiteral("-G")};
    if (portGiven)
        args << QStringLiteral("-p") << QString::number(port);
    args << QStringLiteral("--") << host;
    QString sshExe = QStringLiteral("ssh");
#ifdef Q_OS_WIN
    const QString gfwSsh = gitForWindowsTool(QStringLiteral("ssh.exe"));
    if (!gfwSsh.isEmpty())
        sshExe = gfwSsh;
#endif
    cfg->start(sshExe, args);
    cfg->closeWriteChannel();
}

} // namespace GitSsh

// ── GitAskpass ─────────────────────────────────────────────────────────

namespace {

void wipe(QByteArray &b) {
    b.fill('\0');
    b.clear();
}

QString httpScopeOf(const QString &urlIn) {
    const QUrl u(urlIn.trimmed());
    const QString scheme = u.scheme().toLower();
    if (!u.isValid() || (scheme != QLatin1String("https") && scheme != QLatin1String("http")) ||
        u.host().isEmpty())
        return QString();
    const QString host = u.host().toLower();
    const int port = u.port();
    const bool defaultPort = (scheme == QLatin1String("https") && port == 443) ||
                             (scheme == QLatin1String("http") && port == 80);
    if (port > 0 && !defaultPort)
        return QStringLiteral("%1://%2:%3").arg(scheme, host).arg(port);
    return QStringLiteral("%1://%2").arg(scheme, host);
}

QString defaultHttpTokenUser(const QString &urlIn) {
    const QString h = QUrl(urlIn.trimmed()).host().toLower();
    if (h.contains(QLatin1String("gitlab")))
        return QStringLiteral("oauth2");
    if (h.contains(QLatin1String("github")))
        return QStringLiteral("x-access-token");
    if (h.contains(QLatin1String("bitbucket")))
        return QStringLiteral("x-token-auth");
    if (h.contains(QLatin1String("dev.azure.com")) || h.endsWith(QLatin1String("visualstudio.com")))
        return QStringLiteral("pat");
    return QStringLiteral("git");
}

struct RememberedHttp {
    QString user;
    QByteArray secret;
};

struct Ticket {
    QString purpose;
    int waiting = 0;
    bool declined = false;
    QString keyHint;
    // (ssh process, key) pairs asked in this job: a remembered passphrase
    // answers once per ssh and key. ssh asking again (the passphrase is
    // stale) gets the dialog.
    QSet<QString> asked;
    QList<std::weak_ptr<GitAskpassPrompt>> prompts; // dialogs open for it

    // HTTPS credentials (GIT_ASKPASS) for this job.
    QString httpScope;
    QString httpUser;
    QByteArray httpSecret;
    bool httpRemember = false;
    bool httpSaveKeychain = false;
    // Pending password paired with the Username answer from the same git PID.
    QHash<QString, QByteArray> httpPendingPass; // (asker + \n + scope) -> secret
    QSet<QString> httpPassAsked;                // (asker + \n + scope) already tried
    QSet<QString> httpScopesUsed;               // scopes answered during this job
    // Credential to pass to `git credential approve` once this job succeeds.
    bool savePending = false;
    QString saveUrl;
    QString saveUser;
    QByteArray saveSecret;
    QList<std::weak_ptr<GitHttpAuthPrompt>> httpPrompts;

    void wipeSecrets() {
        wipe(httpSecret);
        wipe(saveSecret);
        for (QByteArray &b : httpPendingPass)
            wipe(b);
        httpPendingPass.clear();
        savePending = false;
    }
};

// macOS hands a path to another program decomposed (Qt's QFile::encodeName
// on QProcess arguments: "ü" goes out as "u" + U+0308), so ssh can name
// a key in another form than the one Notepatra holds. There both are kept
// and compared composed; elsewhere a name is its bytes.
QString pathForm(const QString &p) {
#ifdef Q_OS_DARWIN
    return p.normalized(QString::NormalizationForm_C);
#else
    return p;
#endif
}

bool samePath(const QString &a, const QString &b) {
#ifdef Q_OS_WIN
    return QDir::fromNativeSeparators(a).compare(QDir::fromNativeSeparators(b),
                                                Qt::CaseInsensitive) == 0;
#else
    return pathForm(a) == pathForm(b);
#endif
}

struct AskState {
    QMutex mu;
    QString program;
    QString serverName;
    GitAskpass::Provider provider;
    GitAskpass::HttpProvider httpProvider;
    QHash<QString, Ticket> tickets;
    QHash<QString, QByteArray> remembered;
    QHash<QString, RememberedHttp> rememberedHttp;
};

AskState &ask() {
    static AskState s;
    return s;
}

QLocalServer *g_server = nullptr; // GUI thread only

void sendReply(QLocalSocket *s, bool ok, QByteArray secret) {
    QPointer<QLocalSocket> sp(s);
    QByteArray msg = ok ? QByteArray("OK\n") + secret + '\n' : QByteArray("NO\n");
    wipe(secret);
    // Never from inside the socket's own readyRead.
    QMetaObject::invokeMethod(
        s,
        [sp, msg]() mutable {
            if (sp) {
                sp->write(msg);
                sp->flush();
                sp->disconnectFromServer();
            }
            wipe(msg);
        },
        Qt::QueuedConnection);
}

void changeWaiting(const QString &token, int delta, bool declined = false) {
    QMutexLocker lock(&ask().mu);
    auto it = ask().tickets.find(token);
    if (it == ask().tickets.end())
        return;
    it->waiting = qMax(0, it->waiting + delta);
    if (declined)
        it->declined = true;
}

// The key this job is expected to unlock: the one its ssh command names,
// or with none ("Let ssh choose") one of ssh's usual files in ~/.ssh. A
// remembered passphrase answers for nothing else, so a hook of the
// repository can't ask for another key's.
bool expectedKey(const QString &key, const QString &hint) {
    if (!hint.isEmpty())
        return samePath(key, hint);
    const QFileInfo fi(key);
    return samePath(QDir::cleanPath(fi.absolutePath()),
                    QDir::cleanPath(QDir(GitSsh::defaultKeyDir()).absolutePath())) &&
           GitSsh::defaultKeyNames().contains(fi.fileName());
}

void handleHttpRequest(QLocalSocket *s, const QString &token, const QString &asker,
                       bool isPassword, const QString &rawUrl) {
    const QString scope = httpScopeOf(rawUrl);
    if (scope.isEmpty()) {
        sendReply(s, false, QByteArray());
        return;
    }
    const QUrl parsed(rawUrl);
    const QString urlUser = parsed.userName();
    const QString pair = asker + QLatin1Char('\n') + scope;
    GitAskpass::HttpProvider provider;
    QString purpose;
    QString userHint = urlUser;
    auto prompt_ = std::make_shared<GitHttpAuthPrompt>();
    {
        QMutexLocker lock(&ask().mu);
        auto it = ask().tickets.find(token);
        if (token.isEmpty() || it == ask().tickets.end()) {
            sendReply(s, false, QByteArray());
            return;
        }
        it->httpScopesUsed.insert(scope);
        if (isPassword) {
            // 1. Immediate follow-up to our Username reply from the same git process.
            auto pend = it->httpPendingPass.find(pair);
            if (pend != it->httpPendingPass.end()) {
                QByteArray sec = *pend;
                wipe(*pend);
                it->httpPendingPass.erase(pend);
                it->httpPassAsked.insert(pair);
                sendReply(s, true, sec);
                wipe(sec);
                return;
            }
            const bool again = it->httpPassAsked.contains(pair);
            it->httpPassAsked.insert(pair);
            if (again) {
                // Previous credential was rejected by the server: drop any cached copy.
                auto rm = ask().rememberedHttp.find(scope);
                if (rm != ask().rememberedHttp.end()) {
                    wipe(rm->secret);
                    ask().rememberedHttp.erase(rm);
                }
            } else {
                // 2. Pre-supplied token from Clone / Connect dialog (URL carried username).
                if (!it->httpSecret.isEmpty() && it->httpScope == scope) {
                    const QString effectiveUser =
                        !urlUser.isEmpty()
                            ? urlUser
                            : (it->httpUser.isEmpty() ? defaultHttpTokenUser(rawUrl)
                                                      : it->httpUser);
                    if (it->httpRemember) {
                        auto &slot = ask().rememberedHttp[scope];
                        wipe(slot.secret);
                        slot.user = effectiveUser;
                        slot.secret = it->httpSecret;
                    }
                    if (it->httpSaveKeychain) {
                        it->savePending = true;
                        it->saveUrl = scope;
                        it->saveUser = effectiveUser;
                        wipe(it->saveSecret);
                        it->saveSecret = it->httpSecret;
                    }
                    sendReply(s, true, it->httpSecret);
                    return;
                }
                // 3. Session-remembered credential for this host.
                const auto mem = ask().rememberedHttp.constFind(scope);
                if (mem != ask().rememberedHttp.constEnd() && !mem->secret.isEmpty() &&
                    (urlUser.isEmpty() || mem->user.isEmpty() || mem->user == urlUser)) {
                    sendReply(s, true, mem->secret);
                    return;
                }
            }
        } else {
            // Username prompt.
            const bool again = it->httpPassAsked.contains(pair);
            if (again) {
                auto rm = ask().rememberedHttp.find(scope);
                if (rm != ask().rememberedHttp.end()) {
                    wipe(rm->secret);
                    ask().rememberedHttp.erase(rm);
                }
            } else {
                // 1. Pre-supplied dialog credentials.
                if ((!it->httpUser.isEmpty() || !it->httpSecret.isEmpty()) &&
                    it->httpScope == scope) {
                    const QString user =
                        it->httpUser.isEmpty() ? defaultHttpTokenUser(rawUrl) : it->httpUser;
                    if (!it->httpSecret.isEmpty()) {
                        QByteArray &pend = it->httpPendingPass[pair];
                        wipe(pend);
                        pend = it->httpSecret;
                        if (it->httpRemember) {
                            auto &slot = ask().rememberedHttp[scope];
                            wipe(slot.secret);
                            slot.user = user;
                            slot.secret = it->httpSecret;
                        }
                        if (it->httpSaveKeychain) {
                            it->savePending = true;
                            it->saveUrl = scope;
                            it->saveUser = user;
                            wipe(it->saveSecret);
                            it->saveSecret = it->httpSecret;
                        }
                    }
                    sendReply(s, true, user.toUtf8());
                    return;
                }
                // 2. Session-remembered credential for this host.
                const auto mem = ask().rememberedHttp.constFind(scope);
                if (mem != ask().rememberedHttp.constEnd() && !mem->secret.isEmpty()) {
                    const QString user =
                        mem->user.isEmpty() ? defaultHttpTokenUser(rawUrl) : mem->user;
                    QByteArray &pend = it->httpPendingPass[pair];
                    wipe(pend);
                    pend = mem->secret;
                    sendReply(s, true, user.toUtf8());
                    return;
                }
            }
        }
        if (!ask().httpProvider) {
            sendReply(s, false, QByteArray());
            return;
        }
        if (userHint.isEmpty() && !it->httpUser.isEmpty() && it->httpScope == scope)
            userHint = it->httpUser;
        provider = ask().httpProvider;
        purpose = it->purpose;
        it->waiting++;
        it->httpPrompts << prompt_;
    }
    prompt_->request = {scope, parsed.host(), userHint, purpose};
    QPointer<QLocalSocket> sp(s);
    prompt_->m_reply = [sp, token, scope, pair, isPassword, rawUrl](
                           bool ok, const QString &userIn, const QByteArray &secret,
                           bool rememberSession, bool saveKeychain) {
        const QString user =
            userIn.trimmed().isEmpty() ? defaultHttpTokenUser(rawUrl) : userIn.trimmed();
        bool live = false;
        {
            QMutexLocker lock(&ask().mu);
            auto it = ask().tickets.find(token);
            live = it != ask().tickets.end();
            if (ok && live) {
                if (!isPassword) {
                    QByteArray &pend = it->httpPendingPass[pair];
                    wipe(pend);
                    pend = secret;
                }
                if (rememberSession && !secret.isEmpty()) {
                    auto &slot = ask().rememberedHttp[scope];
                    wipe(slot.secret);
                    slot.user = user;
                    slot.secret = secret;
                }
                if (saveKeychain && !secret.isEmpty()) {
                    it->savePending = true;
                    it->saveUrl = scope;
                    it->saveUser = user;
                    wipe(it->saveSecret);
                    it->saveSecret = secret;
                }
            }
        }
        changeWaiting(token, -1, !ok);
        if (sp) {
            QByteArray reply = isPassword ? secret : user.toUtf8();
            sendReply(sp, ok && live, live ? reply : QByteArray());
            wipe(reply);
        }
    };
    QObject::connect(s, &QLocalSocket::disconnected, s, [prompt_, token]() {
        if (!prompt_->m_open)
            return;
        prompt_->m_open = false;
        changeWaiting(token, -1);
        if (prompt_->onClosed)
            prompt_->onClosed();
    });
    provider(prompt_);
}

void handleRequest(QLocalSocket *s, const QString &token, const QString &prompt,
                   const QString &asker) {
    bool isHttpPass = false;
    QString httpUrl;
    if (GitSsh::httpPrompt(prompt, &isHttpPass, &httpUrl)) {
        handleHttpRequest(s, token, asker, isHttpPass, httpUrl);
        return;
    }
    QString key = GitSsh::normalizeKeyPath(GitSsh::promptKey(prompt));
    const QString raw = key; // the form ssh had, for the 100-byte cut
    key = pathForm(key);
    GitAskpass::Provider provider;
    QString purpose;
    auto prompt_ = std::make_shared<GitAskpassPrompt>();
    {
        QMutexLocker lock(&ask().mu);
        auto it = ask().tickets.find(token);
        if (token.isEmpty() || it == ask().tickets.end() || key.isEmpty()) {
            sendReply(s, false, QByteArray());
            return;
        }
        if (!it->keyHint.isEmpty() && samePath(key, it->keyHint)) {
            key = it->keyHint;
        } else if (!it->keyHint.isEmpty()) {
            // ssh's "%.100s": a longer path arrives cut at exactly 100
            // bytes, maybe mid-character (decoded as U+FFFD). The bytes
            // are those of the form ssh had (on macOS maybe decomposed).
            QByteArray cut = raw.toUtf8();
            while (cut.endsWith("\xEF\xBF\xBD"))
                cut.chop(3);
            QStringList forms{it->keyHint};
#ifdef Q_OS_DARWIN
            forms << it->keyHint.normalized(QString::NormalizationForm_D);
#endif
            for (const QString &form : forms) {
                const QByteArray hint = form.toUtf8();
                if (hint.size() > 100 && (raw == QString::fromUtf8(hint.left(100)) ||
                                          (cut.size() >= 97 && cut.size() <= 100 &&
                                           hint.startsWith(cut)))) {
                    key = it->keyHint;
                    break;
                }
            }
        }
        const QString pair = asker + QLatin1Char('\n') + key;
        const bool again = it->asked.contains(pair);
        it->asked.insert(pair);
        const auto mem = ask().remembered.constFind(key);
        if (!again && expectedKey(key, it->keyHint) && mem != ask().remembered.constEnd()) {
            sendReply(s, true, *mem);
            return;
        }
        if (!ask().provider) {
            sendReply(s, false, QByteArray());
            return;
        }
        provider = ask().provider;
        purpose = it->purpose;
        it->waiting++;
        it->prompts << prompt_;
    }
    prompt_->request = {key, prompt, purpose};
    QPointer<QLocalSocket> sp(s);
    prompt_->m_reply = [sp, token, key](bool ok, const QByteArray &secret, bool remember) {
        bool live = false;
        {
            QMutexLocker lock(&ask().mu);
            // The job may have ended while the dialog was open.
            live = ask().tickets.contains(token);
            if (ok && remember && live) {
                QByteArray &slot = ask().remembered[key];
                wipe(slot);
                slot = secret;
            }
        }
        changeWaiting(token, -1, !ok);
        if (sp)
            sendReply(sp, ok && live, live ? secret : QByteArray());
    };
    QObject::connect(s, &QLocalSocket::disconnected, s, [prompt_, token]() {
        if (!prompt_->m_open)
            return;
        prompt_->m_open = false;
        changeWaiting(token, -1);
        if (prompt_->onClosed)
            prompt_->onClosed();
    });
    provider(prompt_);
}

} // namespace

void GitAskpassPrompt::answer(const QByteArray &secret, bool remember) {
    if (!m_open)
        return;
    m_open = false;
    if (m_reply)
        m_reply(true, secret, remember);
}

void GitAskpassPrompt::refuse() {
    if (!m_open)
        return;
    m_open = false;
    if (m_reply)
        m_reply(false, QByteArray(), false);
}

bool GitAskpassPrompt::isOpen() const {
    return m_open;
}

void GitHttpAuthPrompt::answer(const QString &username, const QByteArray &secret,
                               bool rememberSession, bool saveKeychain) {
    if (!m_open)
        return;
    m_open = false;
    if (m_reply)
        m_reply(true, username, secret, rememberSession, saveKeychain);
}

void GitHttpAuthPrompt::refuse() {
    if (!m_open)
        return;
    m_open = false;
    if (m_reply)
        m_reply(false, QString(), QByteArray(), false, false);
}

bool GitHttpAuthPrompt::isOpen() const {
    return m_open;
}

void GitAskpass::setProvider(Provider provider) {
    QMutexLocker lock(&ask().mu);
    ask().provider = std::move(provider);
}

void GitAskpass::setHttpProvider(HttpProvider provider) {
    QMutexLocker lock(&ask().mu);
    ask().httpProvider = std::move(provider);
}

bool GitAskpass::enable(const QString &program) {
    QString prog = program;
#ifdef Q_OS_WIN
    // Win32-OpenSSH (C:\Windows\System32\OpenSSH\ssh.exe) invokes SSH_ASKPASS
    // through CreateProcess without quoting spaces, which fails for
    // "C:\Program Files\Notepatra\notepatra.exe" with error 193. Using the
    // 8.3 short path when available removes spaces for both Win32-OpenSSH
    // and Git for Windows' MSYS2 ssh.exe / git.exe.
    if (prog.contains(QLatin1Char(' '))) {
        const std::wstring native = QDir::toNativeSeparators(prog).toStdWString();
        const DWORD need = GetShortPathNameW(native.c_str(), nullptr, 0);
        if (need > 0) {
            std::wstring buf(need, L'\0');
            const DWORD got = GetShortPathNameW(native.c_str(), buf.data(), need);
            if (got > 0 && got < need) {
                buf.resize(got);
                prog = QDir::fromNativeSeparators(QString::fromStdWString(buf));
            }
        }
    }
    prog = QDir::fromNativeSeparators(prog);
#endif
    {
        QMutexLocker lock(&ask().mu);
        ask().program = prog;
    }
    if (g_server && g_server->isListening())
        return true;
    if (!g_server) {
        g_server = new QLocalServer;
        g_server->setSocketOptions(QLocalServer::UserAccessOption);
        QObject::connect(g_server, &QLocalServer::newConnection, g_server, []() {
            while (QLocalSocket *s = g_server->nextPendingConnection()) {
                auto buf = std::make_shared<QByteArray>();
                auto done = std::make_shared<bool>(false);
                QObject::connect(s, &QLocalSocket::disconnected, s, &QObject::deleteLater);
                QObject::connect(s, &QLocalSocket::readyRead, s, [s, buf, done]() {
                    QByteArray chunk = s->readAll();
                    if (*done) {
                        wipe(chunk);
                        return;
                    }
                    buf->append(chunk);
                    wipe(chunk);
                    const int nl = buf->indexOf('\n');
                    if (nl < 0 && buf->size() < 65536)
                        return;
                    *done = true;
                    const QJsonObject o = QJsonDocument::fromJson(buf->left(qMax(0, nl))).object();
                    wipe(*buf);
                    handleRequest(s, o.value(QLatin1String("t")).toString(),
                                  o.value(QLatin1String("p")).toString(),
                                  o.value(QLatin1String("pp")).toVariant().toString());
                });
            }
        });
        if (QCoreApplication *app = QCoreApplication::instance())
            QObject::connect(app, &QCoreApplication::aboutToQuit, g_server, []() {
                GitAskpass::forgetAll();
                g_server->close();
            });
    }
    for (int attempt = 0; attempt < 3; ++attempt) {
        const QString name = QStringLiteral("notepatra-askpass-%1")
                                 .arg(QRandomGenerator::system()->generate64(), 16, 16,
                                      QLatin1Char('0'));
        if (g_server->listen(name)) {
            QMutexLocker lock(&ask().mu);
#ifdef Q_OS_WIN
            // Keep the bare pipe name (no \\.\pipe\ prefix) so Git for Windows'
            // MSYS2 sh.exe/ssh.exe never mangles backslashes in the env var;
            // QLocalSocket::connectToServer() prepends \\.\pipe\ natively.
            ask().serverName = name;
#else
            ask().serverName = g_server->fullServerName();
#endif
            return true;
        }
    }
    return false;
}

void GitAskpass::disable() {
    if (g_server)
        g_server->close();
    QMutexLocker lock(&ask().mu);
    ask().serverName.clear();
    ask().program.clear();
    ask().provider = nullptr;
    ask().httpProvider = nullptr;
}

bool GitAskpass::enabled() {
    QMutexLocker lock(&ask().mu);
    return !ask().serverName.isEmpty() && !ask().program.isEmpty();
}

QString GitAskpass::openTicket(const QString &purpose) {
    quint32 r[8];
    QRandomGenerator::system()->fillRange(r);
    QString token;
    for (quint32 v : r)
        token += QStringLiteral("%1").arg(v, 8, 16, QLatin1Char('0'));
    QMutexLocker lock(&ask().mu);
    Ticket t;
    t.purpose = purpose;
    ask().tickets.insert(token, std::move(t));
    return token;
}

void GitAskpass::setTicketKey(const QString &token, const QString &keyPath) {
    QMutexLocker lock(&ask().mu);
    auto it = ask().tickets.find(token);
    if (it != ask().tickets.end())
        it->keyHint = pathForm(GitSsh::normalizeKeyPath(keyPath));
}

void GitAskpass::setTicketHttpAuth(const QString &token, const QString &url,
                                   const QString &username, const QByteArray &secret,
                                   bool rememberSession, bool saveKeychain) {
    const QString scope = httpScopeOf(url);
    if (scope.isEmpty())
        return;
    QMutexLocker lock(&ask().mu);
    auto it = ask().tickets.find(token);
    if (it == ask().tickets.end())
        return;
    it->httpScope = scope;
    it->httpUser = username.trimmed();
    wipe(it->httpSecret);
    it->httpSecret = secret;
    it->httpRemember = rememberSession;
    it->httpSaveKeychain = saveKeychain;
}

bool GitAskpass::takeTicketSaveKeychain(const QString &token, QString *url, QString *username,
                                        QByteArray *secret) {
    QMutexLocker lock(&ask().mu);
    auto it = ask().tickets.find(token);
    if (it == ask().tickets.end() || !it->savePending || it->saveSecret.isEmpty())
        return false;
    if (url)
        *url = it->saveUrl;
    if (username)
        *username = it->saveUser;
    if (secret)
        *secret = it->saveSecret;
    wipe(it->saveSecret);
    it->savePending = false;
    return true;
}

void GitAskpass::closeTicket(const QString &token) {
    QList<std::shared_ptr<GitAskpassPrompt>> open;
    QList<std::shared_ptr<GitHttpAuthPrompt>> openHttp;
    {
        QMutexLocker lock(&ask().mu);
        auto it = ask().tickets.find(token);
        if (it == ask().tickets.end())
            return;
        for (const std::weak_ptr<GitAskpassPrompt> &w : it->prompts)
            if (auto p = w.lock())
                open << p;
        for (const std::weak_ptr<GitHttpAuthPrompt> &w : it->httpPrompts)
            if (auto p = w.lock())
                openHttp << p;
        it->wipeSecrets();
        ask().tickets.erase(it);
    }
    if ((open.isEmpty() && openHttp.isEmpty()) || !g_server)
        return;
    // The job is over (done, cancelled, timed out): ssh/git gets no answer and
    // its dialog closes. On the GUI thread, where the dialogs live.
    QMetaObject::invokeMethod(
        g_server,
        [open, openHttp]() {
            for (const auto &p : open) {
                if (!p->isOpen())
                    continue;
                p->refuse();
                if (p->onClosed)
                    p->onClosed();
            }
            for (const auto &p : openHttp) {
                if (!p->isOpen())
                    continue;
                p->refuse();
                if (p->onClosed)
                    p->onClosed();
            }
        },
        Qt::QueuedConnection);
}

QList<QPair<QString, QString>> GitAskpass::env(const QString &token) {
    QMutexLocker lock(&ask().mu);
    if (token.isEmpty() || ask().serverName.isEmpty() || ask().program.isEmpty() ||
        !ask().tickets.contains(token))
        return {};
    return {{QStringLiteral("SSH_ASKPASS"), ask().program},
            {QStringLiteral("SSH_ASKPASS_REQUIRE"), QStringLiteral("force")},
            {QStringLiteral("NOTEPATRA_ASKPASS_SERVER"), ask().serverName},
            {QStringLiteral("NOTEPATRA_ASKPASS_TOKEN"), token}};
}

QList<QPair<QString, QString>> GitAskpass::httpEnv(const QString &token) {
    QMutexLocker lock(&ask().mu);
    if (token.isEmpty() || ask().serverName.isEmpty() || ask().program.isEmpty() ||
        !ask().tickets.contains(token))
        return {};
    return {{QStringLiteral("GIT_ASKPASS"), ask().program},
            {QStringLiteral("NOTEPATRA_ASKPASS_SERVER"), ask().serverName},
            {QStringLiteral("NOTEPATRA_ASKPASS_TOKEN"), token}};
}

bool GitAskpass::waiting(const QString &token) {
    QMutexLocker lock(&ask().mu);
    const auto it = ask().tickets.constFind(token);
    return it != ask().tickets.constEnd() && it->waiting > 0;
}

bool GitAskpass::declined(const QString &token) {
    QMutexLocker lock(&ask().mu);
    const auto it = ask().tickets.constFind(token);
    return it != ask().tickets.constEnd() && it->declined;
}

bool GitAskpass::hasRemembered(const QString &keyPath) {
    QMutexLocker lock(&ask().mu);
    return ask().remembered.contains(pathForm(GitSsh::normalizeKeyPath(keyPath)));
}

void GitAskpass::rememberHttp(const QString &url, const QString &username,
                              const QByteArray &secret) {
    const QString scope = httpScopeOf(url);
    if (scope.isEmpty() || secret.isEmpty())
        return;
    QMutexLocker lock(&ask().mu);
    auto &slot = ask().rememberedHttp[scope];
    wipe(slot.secret);
    slot.user = username.trimmed().isEmpty() ? defaultHttpTokenUser(url) : username.trimmed();
    slot.secret = secret;
}

bool GitAskpass::hasRememberedHttp(const QString &url) {
    const QString scope = httpScopeOf(url);
    if (scope.isEmpty())
        return false;
    QMutexLocker lock(&ask().mu);
    const auto it = ask().rememberedHttp.constFind(scope);
    return it != ask().rememberedHttp.constEnd() && !it->secret.isEmpty();
}

void GitAskpass::forgetHttp(const QString &url) {
    const QString scope = httpScopeOf(url);
    if (scope.isEmpty())
        return;
    QMutexLocker lock(&ask().mu);
    auto it = ask().rememberedHttp.find(scope);
    if (it != ask().rememberedHttp.end()) {
        wipe(it->secret);
        ask().rememberedHttp.erase(it);
    }
}

void GitAskpass::forgetTicketHttp(const QString &token) {
    QMutexLocker lock(&ask().mu);
    auto it = ask().tickets.find(token);
    if (it == ask().tickets.end())
        return;
    for (const QString &scope : qAsConst(it->httpScopesUsed)) {
        auto rm = ask().rememberedHttp.find(scope);
        if (rm != ask().rememberedHttp.end()) {
            wipe(rm->secret);
            ask().rememberedHttp.erase(rm);
        }
    }
    wipe(it->saveSecret);
    it->savePending = false;
}

void GitAskpass::forgetAll() {
    QMutexLocker lock(&ask().mu);
    for (QByteArray &b : ask().remembered)
        wipe(b);
    ask().remembered.clear();
    for (RememberedHttp &h : ask().rememberedHttp)
        wipe(h.secret);
    ask().rememberedHttp.clear();
}

bool GitAskpass::isClientInvocation(int argc, char **argv) {
    Q_UNUSED(argv);
    return argc >= 2 && !qgetenv("NOTEPATRA_ASKPASS_TOKEN").isEmpty() &&
           !qgetenv("NOTEPATRA_ASKPASS_SERVER").isEmpty();
}

int GitAskpass::runClient(int argc, char **argv) {
    int n = argc;
    QCoreApplication app(n, argv); // QLocalSocket needs one on Windows
#ifdef Q_OS_WIN
    const QString prompt = QCoreApplication::arguments().value(1);
#else
    // ssh's bytes as they are: git runs with LC_ALL=C, which would decode
    // a non-ASCII key path as Latin-1.
    const QString prompt = QString::fromUtf8(argv[1]);
#endif
    QLocalSocket s;
    s.connectToServer(qEnvironmentVariable("NOTEPATRA_ASKPASS_SERVER"));
    if (!s.waitForConnected(5000))
        return 1;
    // pp: the ssh/git process asking (this one's parent), so the app can tell
    // asking again from another connection of the same job. Not a security
    // check: anyone can write any number here.
    qint64 parent = 0;
#ifdef Q_OS_WIN
    const HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32W pe;
        pe.dwSize = sizeof(pe);
        const DWORD self = GetCurrentProcessId();
        for (BOOL more = Process32FirstW(snap, &pe); more; more = Process32NextW(snap, &pe))
            if (pe.th32ProcessID == self) {
                parent = qint64(pe.th32ParentProcessID);
                break;
            }
        CloseHandle(snap);
    }
#else
    parent = qint64(getppid());
#endif
    const QJsonObject o{{QStringLiteral("t"), qEnvironmentVariable("NOTEPATRA_ASKPASS_TOKEN")},
                        {QStringLiteral("p"), prompt},
                        {QStringLiteral("pp"), QString::number(parent)}};
    s.write(QJsonDocument(o).toJson(QJsonDocument::Compact) + '\n');
    if (!s.waitForBytesWritten(5000))
        return 1;
    // The user may take a while to type it; the app ends the wait.
    QByteArray in;
    QElapsedTimer clock;
    clock.start();
    while (clock.elapsed() < 3600 * 1000) {
        if (s.bytesAvailable() > 0 || s.waitForReadyRead(1000))
            in += s.readAll();
        if (in.startsWith("NO\n") || (in.startsWith("OK\n") && in.indexOf('\n', 3) >= 0))
            break;
        if (s.state() != QLocalSocket::ConnectedState && s.bytesAvailable() == 0)
            break;
    }
    int rc = 1;
    if (in.startsWith("OK\n")) {
        const int end = in.indexOf('\n', 3);
        if (end >= 3) {
            QByteArray secret = in.mid(3, end - 3);
            secret += '\n';
#ifdef Q_OS_WIN
            // A GUI-subsystem binary: write to the pipe ssh/git gave us directly.
            const HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
            DWORD written = 0;
            rc = h && h != INVALID_HANDLE_VALUE &&
                         WriteFile(h, secret.constData(), DWORD(secret.size()), &written,
                                   nullptr) &&
                         written == DWORD(secret.size())
                     ? 0
                     : 1;
            if (rc == 0)
                FlushFileBuffers(h);
#else
            rc = std::fwrite(secret.constData(), 1, size_t(secret.size()), stdout) ==
                             size_t(secret.size()) &&
                         std::fflush(stdout) == 0
                     ? 0
                     : 1;
#endif
            wipe(secret);
        }
    }
    wipe(in);
    return rc;
}
