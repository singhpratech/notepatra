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
#include <QRandomGenerator>
#include <QRegularExpression>
#include <QtEndian>

#include <cstdio>
#ifdef Q_OS_WIN
#include <windows.h>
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

QString commandForKey(const QString &keyPath) {
    QString p = QDir::fromNativeSeparators(keyPath);
    p.replace(QLatin1Char('\''), QStringLiteral("'\\''"));
    return QStringLiteral("ssh -i '%1' -o IdentitiesOnly=yes").arg(p);
}

QString keyFromCommand(const QString &cmd) {
    // Split as the shell git runs it with does.
    QStringList toks;
    QString cur;
    bool inTok = false;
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
            if (inTok)
                toks << cur;
            cur.clear();
            inTok = false;
            continue;
        }
        inTok = true;
        if (c == QLatin1Char('\'') || c == QLatin1Char('"'))
            quote = c;
        else if (c == QLatin1Char('\\') && i + 1 < n)
            cur += cmd.at(++i);
        else
            cur += c;
    }
    if (inTok)
        toks << cur;
    QString path;
    for (int i = 0; i < toks.size() && path.isEmpty(); ++i) {
        if (toks.at(i) == QLatin1String("-i") && i + 1 < toks.size())
            path = toks.at(i + 1);
        else if (toks.at(i).startsWith(QLatin1String("-i")) && toks.at(i).size() > 2)
            path = toks.at(i).mid(2);
    }
    if (path.startsWith(QLatin1String("~/")))
        path = QDir::homePath() + path.mid(1);
    return path;
}

QString promptKey(const QString &prompt) {
    static const QRegularExpression re(
        QStringLiteral("^Enter passphrase for key '(.+)':\\s*$"));
    const QRegularExpressionMatch m = re.match(prompt.trimmed() + QLatin1Char(' '));
    return m.hasMatch() ? m.captured(1) : QString();
}

} // namespace GitSsh

// ── GitAskpass ─────────────────────────────────────────────────────────

namespace {

struct Ticket {
    QString purpose;
    int waiting = 0;
    bool declined = false;
    QString keyHint;
};

struct AskState {
    QMutex mu;
    QString program;
    QString serverName;
    GitAskpass::Provider provider;
    QHash<QString, Ticket> tickets;
    QHash<QString, QByteArray> remembered;
};

AskState &ask() {
    static AskState s;
    return s;
}

QLocalServer *g_server = nullptr; // GUI thread only

void wipe(QByteArray &b) {
    b.fill('\0');
    b.clear();
}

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

void handleRequest(QLocalSocket *s, const QString &token, const QString &prompt) {
    QString key = GitSsh::promptKey(prompt);
    GitAskpass::Provider provider;
    QString purpose;
    {
        QMutexLocker lock(&ask().mu);
        auto it = ask().tickets.find(token);
        if (token.isEmpty() || it == ask().tickets.end() || key.isEmpty()) {
            sendReply(s, false, QByteArray());
            return;
        }
        if (!it->keyHint.isEmpty() && key != it->keyHint) {
            // ssh's "%.100s": the path cut at 100 bytes, maybe mid-character.
            QByteArray cut = key.toUtf8();
            while (cut.endsWith("\xEF\xBF\xBD"))
                cut.chop(3);
            if (cut.size() >= 64 && it->keyHint.toUtf8().startsWith(cut))
                key = it->keyHint;
        }
        const auto mem = ask().remembered.constFind(key);
        if (mem != ask().remembered.constEnd()) {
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
    }
    auto prompt_ = std::make_shared<GitAskpassPrompt>();
    prompt_->request = {key, prompt, purpose};
    QPointer<QLocalSocket> sp(s);
    prompt_->m_reply = [sp, token, key](bool ok, const QByteArray &secret, bool remember) {
        if (ok && remember) {
            QMutexLocker lock(&ask().mu);
            QByteArray &slot = ask().remembered[key];
            wipe(slot);
            slot = secret;
        }
        changeWaiting(token, -1, !ok);
        if (sp)
            sendReply(sp, ok, secret);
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

void GitAskpass::setProvider(Provider provider) {
    QMutexLocker lock(&ask().mu);
    ask().provider = std::move(provider);
}

bool GitAskpass::enable(const QString &program) {
    {
        QMutexLocker lock(&ask().mu);
        ask().program = program;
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
                                  o.value(QLatin1String("p")).toString());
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
            ask().serverName = g_server->fullServerName();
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
    ask().tickets.insert(token, Ticket{purpose, 0, false});
    return token;
}

void GitAskpass::setTicketKey(const QString &token, const QString &keyPath) {
    QMutexLocker lock(&ask().mu);
    auto it = ask().tickets.find(token);
    if (it != ask().tickets.end())
        it->keyHint = keyPath;
}

void GitAskpass::closeTicket(const QString &token) {
    QMutexLocker lock(&ask().mu);
    ask().tickets.remove(token);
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
    return ask().remembered.contains(keyPath);
}

void GitAskpass::forgetAll() {
    QMutexLocker lock(&ask().mu);
    for (QByteArray &b : ask().remembered)
        wipe(b);
    ask().remembered.clear();
}

bool GitAskpass::isClientInvocation(int argc, char **argv) {
    Q_UNUSED(argv);
    return argc == 2 && !qgetenv("NOTEPATRA_ASKPASS_TOKEN").isEmpty() &&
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
    const QJsonObject o{{QStringLiteral("t"), qEnvironmentVariable("NOTEPATRA_ASKPASS_TOKEN")},
                        {QStringLiteral("p"), prompt}};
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
            // A GUI-subsystem binary: write to the pipe ssh gave us directly.
            const HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
            DWORD written = 0;
            rc = h && h != INVALID_HANDLE_VALUE &&
                         WriteFile(h, secret.constData(), DWORD(secret.size()), &written,
                                   nullptr) &&
                         written == DWORD(secret.size())
                     ? 0
                     : 1;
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
