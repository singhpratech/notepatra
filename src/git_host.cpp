// SPDX-License-Identifier: GPL-3.0-or-later
#include "git_host.h"

#include <QCoreApplication>
#include <QRegularExpression>

namespace GitHost {

namespace {

Kind kindForHost(const QString &hostIn) {
    const QString h = hostIn.toLower();
    if (h.isEmpty())
        return Kind::Server;
    if (h.contains(QLatin1String("github")))
        return Kind::GitHub;
    if (h.contains(QLatin1String("gitlab")))
        return Kind::GitLab;
    if (h.contains(QLatin1String("bitbucket")))
        return Kind::Bitbucket;
    if (h.contains(QLatin1String("codeberg")) || h.contains(QLatin1String("gitea")) ||
        h.contains(QLatin1String("forgejo")))
        return Kind::Gitea;
    if (h.contains(QLatin1String("dev.azure.com")) || h.endsWith(QLatin1String("visualstudio.com")))
        return Kind::Azure;
    return Kind::Server;
}

bool isWindowsDrive(const QString &u) {
    return u.size() >= 2 && u.at(1) == QLatin1Char(':') && u.at(0).isLetter() &&
           (u.size() == 2 || u.at(2) == QLatin1Char('\\') || u.at(2) == QLatin1Char('/'));
}

// Azure DevOps organisation from either URL form.
QString azureOrg(const Info &i) {
    QStringList parts = i.path.split(QLatin1Char('/'), Qt::SkipEmptyParts);
    if (i.host.endsWith(QLatin1String("visualstudio.com")))
        return i.host.section(QLatin1Char('.'), 0, 0);
    if (!parts.isEmpty() && parts.first() == QLatin1String("v3"))
        parts.removeFirst();
    return parts.value(0);
}

} // namespace

Info detect(const QString &urlIn) {
    Info i;
    const QString url = urlIn.trimmed();
    if (url.isEmpty())
        return i;
    if (url.startsWith(QLatin1Char('/')) || url.startsWith(QLatin1String("./")) ||
        url.startsWith(QLatin1String("../")) || url.startsWith(QLatin1Char('~')) ||
        url.startsWith(QLatin1String("\\\\")) || isWindowsDrive(url)) {
        i.kind = Kind::Local;
        i.protocol = Protocol::Local;
        i.path = url;
        return i;
    }
    const int scheme = url.indexOf(QLatin1String("://"));
    if (scheme > 0) {
        const QString s = url.left(scheme).toLower();
        const QUrl u(url);
        i.host = u.host();
        i.user = u.userName();
        i.path = u.path().mid(1);
        if (s == QLatin1String("file")) {
            i.kind = Kind::Local;
            i.protocol = Protocol::Local;
            i.path = u.toLocalFile();
            return i;
        }
        if (s == QLatin1String("https"))
            i.protocol = Protocol::Https;
        else if (s == QLatin1String("http"))
            i.protocol = Protocol::Http;
        else if (s == QLatin1String("git"))
            i.protocol = Protocol::Git;
        else if (s.contains(QLatin1String("ssh")))
            i.protocol = Protocol::Ssh;
        i.kind = kindForHost(i.host);
        return i;
    }
    // scp-like: [user@]host:path
    static const QRegularExpression scp(QStringLiteral("^(?:([^@/:]+)@)?([^/:]+):(.*)$"));
    const QRegularExpressionMatch m = scp.match(url);
    if (m.hasMatch()) {
        i.user = m.captured(1);
        i.host = m.captured(2);
        i.path = m.captured(3);
        i.protocol = Protocol::Ssh;
        i.kind = kindForHost(i.host);
        return i;
    }
    i.kind = Kind::Server;
    return i;
}

QString kindName(Kind k) {
    switch (k) {
    case Kind::GitHub:
        return QStringLiteral("GitHub");
    case Kind::GitLab:
        return QStringLiteral("GitLab");
    case Kind::Bitbucket:
        return QStringLiteral("Bitbucket");
    case Kind::Gitea:
        return QStringLiteral("Gitea / Forgejo");
    case Kind::Azure:
        return QStringLiteral("Azure DevOps");
    case Kind::Local:
        return QCoreApplication::translate("GitHost", "This computer");
    case Kind::Server:
        return QCoreApplication::translate("GitHost", "Git server");
    case Kind::None:
        break;
    }
    return QStringLiteral("-");
}

QString protocolName(Protocol p) {
    switch (p) {
    case Protocol::Ssh:
        return QStringLiteral("SSH");
    case Protocol::Https:
        return QStringLiteral("HTTPS");
    case Protocol::Http:
        return QStringLiteral("HTTP");
    case Protocol::Git:
        return QStringLiteral("git://");
    case Protocol::Local:
        return QCoreApplication::translate("GitHost", "a folder on this computer");
    case Protocol::None:
        break;
    }
    return QStringLiteral("-");
}

QUrl newRepoPage(Kind k) {
    switch (k) {
    case Kind::GitHub:
        return QUrl(QStringLiteral("https://github.com/new"));
    case Kind::GitLab:
        return QUrl(QStringLiteral("https://gitlab.com/projects/new"));
    case Kind::Bitbucket:
        return QUrl(QStringLiteral("https://bitbucket.org/repo/create"));
    case Kind::Gitea:
        return QUrl(QStringLiteral("https://codeberg.org/repo/create"));
    case Kind::Azure:
        return QUrl(QStringLiteral("https://dev.azure.com/"));
    default:
        return QUrl();
    }
}

QUrl newRepoPage(const Info &i) {
    const QString h = i.host.toLower();
    const bool selfHosted = !h.isEmpty() && h != QLatin1String("github.com") &&
                            h != QLatin1String("gitlab.com") && h != QLatin1String("bitbucket.org") &&
                            h != QLatin1String("codeberg.org");
    if (selfHosted && i.kind == Kind::GitLab)
        return QUrl(QStringLiteral("https://%1/projects/new").arg(h));
    if (selfHosted && i.kind == Kind::Gitea)
        return QUrl(QStringLiteral("https://%1/repo/create").arg(h));
    return newRepoPage(i.kind);
}

QUrl sshKeyPage(const Info &i) {
    QString h = i.host.toLower();
    if (h.startsWith(QLatin1String("ssh.")))
        h = h.mid(4);
    switch (i.kind) {
    case Kind::GitHub:
        return QUrl(QStringLiteral("https://github.com/settings/ssh/new"));
    case Kind::GitLab:
        return QUrl(QStringLiteral("https://%1/-/user_settings/ssh_keys")
                        .arg(h.isEmpty() ? QStringLiteral("gitlab.com") : h));
    case Kind::Bitbucket:
        return QUrl(QStringLiteral("https://bitbucket.org/account/settings/ssh-keys/"));
    case Kind::Gitea:
        return QUrl(QStringLiteral("https://%1/user/settings/keys")
                        .arg(h.isEmpty() ? QStringLiteral("codeberg.org") : h));
    case Kind::Azure: {
        const QString org = azureOrg(i);
        return QUrl(org.isEmpty() ? QStringLiteral("https://dev.azure.com/")
                                  : QStringLiteral("https://dev.azure.com/%1/_usersSettings/keys")
                                        .arg(org));
    }
    default:
        return QUrl();
    }
}

QUrl tokenPage(const Info &i) {
    QString h = i.host.toLower();
    if (h.startsWith(QLatin1String("ssh.")))
        h = h.mid(4);
    switch (i.kind) {
    case Kind::GitHub:
        return QUrl(QStringLiteral("https://%1/settings/tokens")
                        .arg(h.isEmpty() ? QStringLiteral("github.com") : h));
    case Kind::GitLab:
        return QUrl(QStringLiteral("https://%1/-/user_settings/personal_access_tokens")
                        .arg(h.isEmpty() ? QStringLiteral("gitlab.com") : h));
    case Kind::Bitbucket:
        return QUrl(QStringLiteral("https://bitbucket.org/account/settings/app-passwords/"));
    case Kind::Gitea:
        return QUrl(QStringLiteral("https://%1/user/settings/applications")
                        .arg(h.isEmpty() ? QStringLiteral("codeberg.org") : h));
    case Kind::Azure: {
        const QString org = azureOrg(i);
        return QUrl(org.isEmpty() ? QStringLiteral("https://dev.azure.com/")
                                  : QStringLiteral("https://dev.azure.com/%1/_usersSettings/tokens")
                                        .arg(org));
    }
    default:
        return QUrl();
    }
}

QString defaultTokenUser(const Info &i) {
    switch (i.kind) {
    case Kind::GitLab:
        return QStringLiteral("oauth2");
    case Kind::GitHub:
        return QStringLiteral("x-access-token");
    case Kind::Bitbucket:
        return QStringLiteral("x-token-auth");
    case Kind::Azure:
        return QStringLiteral("pat");
    default:
        return QStringLiteral("git");
    }
}

QString httpScope(const QString &urlIn) {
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

QString toSsh(const QString &url) {
    const Info i = detect(url);
    if ((i.protocol != Protocol::Https && i.protocol != Protocol::Http) || i.host.isEmpty())
        return url;
    if (i.kind == Kind::Azure) {
        QStringList p = i.path.split(QLatin1Char('/'), Qt::SkipEmptyParts);
        p.removeAll(QStringLiteral("_git"));
        return QStringLiteral("git@ssh.dev.azure.com:v3/") + p.join(QLatin1Char('/'));
    }
    return QStringLiteral("git@%1:%2").arg(i.host, i.path);
}

QString toHttps(const QString &url) {
    const Info i = detect(url);
    if (i.protocol != Protocol::Ssh || i.host.isEmpty())
        return url;
    if (i.kind == Kind::Azure) {
        QStringList p = i.path.split(QLatin1Char('/'), Qt::SkipEmptyParts);
        if (!p.isEmpty() && p.first() == QLatin1String("v3"))
            p.removeFirst();
        if (p.size() >= 3)
            return QStringLiteral("https://dev.azure.com/%1/%2/_git/%3").arg(p.at(0), p.at(1), p.at(2));
        return url;
    }
    QString host = i.host;
    if (host.startsWith(QLatin1String("ssh.")))
        host = host.mid(4);
    return QStringLiteral("https://%1/%2").arg(host, i.path);
}

QString withUser(const QString &url, const QString &user) {
    const QString u = user.trimmed();
    if (u.isEmpty())
        return url;
    QUrl q(url.trimmed());
    if (!q.isValid() ||
        (q.scheme() != QLatin1String("https") && q.scheme() != QLatin1String("http")) ||
        !q.userName().isEmpty())
        return url;
    q.setUserName(u);
    return q.toString();
}

QString repoName(const QString &url) {
    QString t = url.trimmed();
    while (t.endsWith(QLatin1Char('/')) || t.endsWith(QLatin1Char('\\')))
        t.chop(1);
    int cut = qMax(t.lastIndexOf(QLatin1Char('/')), t.lastIndexOf(QLatin1Char('\\')));
    cut = qMax(cut, t.lastIndexOf(QLatin1Char(':')));
    QString name = t.mid(cut + 1);
    if (name.endsWith(QLatin1String(".git")))
        name.chop(4);
    return name.isEmpty() ? QStringLiteral("repository") : name;
}

QColor badgeColor(Kind k) {
    switch (k) {
    case Kind::GitLab:
        return QColor(QStringLiteral("#F5A97E"));
    case Kind::Bitbucket:
    case Kind::Azure:
        return QColor(QStringLiteral("#8FB8E0"));
    case Kind::Gitea:
        return QColor(QStringLiteral("#7CCB98"));
    default:
        return QColor(QStringLiteral("#C9CCD1"));
    }
}

} // namespace GitHost
