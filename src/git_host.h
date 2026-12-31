// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef NOTEPATRA_GIT_HOST_H
#define NOTEPATRA_GIT_HOST_H

// Which git host a remote URL points at, and the host's web pages the Git
// tool opens (new repository, add an SSH key). Pure functions, no network.

#include <QColor>
#include <QString>
#include <QUrl>

namespace GitHost {

enum class Kind { None, GitHub, GitLab, Bitbucket, Gitea, Azure, Server, Local };
enum class Protocol { None, Ssh, Https, Http, Local, Git };

struct Info {
    Kind kind = Kind::None;
    Protocol protocol = Protocol::None;
    QString host;  // "github.com"
    QString path;  // "owner/repo.git"
    QString user;  // "git" in git@host:..., or the https user
};

Info detect(const QString &url);
QString kindName(Kind k);         // "GitHub", "Gitea / Forgejo", "Git server", ...
QString protocolName(Protocol p); // "SSH", "HTTPS", ...
// The host's "create a repository" page; empty when unknown.
QUrl newRepoPage(const Info &info);
QUrl newRepoPage(Kind k);
// The host's "add an SSH key" page; empty when the host has no known one.
QUrl sshKeyPage(const Info &info);
// The host's "personal access tokens" page; empty when the host has no known one.
QUrl tokenPage(const Info &info);
// The username a host accepts with a personal access token when the user
// leaves User name blank ("oauth2" on GitLab, "x-access-token" on GitHub, ...).
QString defaultTokenUser(const Info &info);
// Normalized "scheme://host[:port]" for keying HTTP credentials in memory;
// empty when url isn't http(s).
QString httpScope(const QString &url);
// git@host:owner/repo.git <-> https://host/owner/repo.git (unchanged when
// it can't be converted).
QString toSsh(const QString &url);
QString toHttps(const QString &url);
// https://host/x -> https://user@host/x (no change when a user is set).
QString withUser(const QString &url, const QString &user);
// "myapp" for .../myapp.git, for the clone target folder.
QString repoName(const QString &url);
QColor badgeColor(Kind k);

} // namespace GitHost

#endif
