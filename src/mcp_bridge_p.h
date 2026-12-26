// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef MCP_BRIDGE_P_H
#define MCP_BRIDGE_P_H

// Private to mcp_bridge*.cpp: the approval-card text helpers mcp_bridge.cpp
// defines, shared with the verb families that live in their own files.

#include <QString>
#include <QStringList>

#include <functional>

class McpBridge;
class QJsonObject;
class QLocalSocket;

// v0.1.141: the git verbs that run through the shared GitEngine
// (mcp_bridge_git.cpp). A friend of McpBridge: it uses the approval queue.
class McpGitVerbs {
  public:
    static bool handles(const QString &verb);
    static void run(McpBridge *bridge, QLocalSocket *client, int id, const QJsonObject &args,
                    const QString &verb);

    // McpBridge internals the git verbs use (defined in mcp_bridge_git.cpp).
    using Reply = std::function<void(const QJsonObject &result, const QString &err)>;
    using Exec = std::function<void(Reply)>;
    struct CardText {
        QString description;
        QString preview;
        QString warning;
        bool fullPreview = false;
    };
    static void reply(McpBridge *b, QLocalSocket *c, int id, const QJsonObject &result);
    static void replyError(McpBridge *b, QLocalSocket *c, int id, const QString &message,
                           const QJsonObject &detail);
    // Queues an Approve/Deny card; exec runs on Approve and answers through
    // Reply (an err with result.error_kind keeps the structured fields).
    static void ask(McpBridge *b, QLocalSocket *c, int id, const QString &verb,
                    const CardText &card, Exec exec);
    static QString workspaceRoot(McpBridge *b);
    static QString relPath(const QString &root, const QString &path, QString *err);
    // Repaints git gutters after a change.
    static void refresh(McpBridge *b);
    // The bridge is going away: approved git requests still running answer
    // "<verb> cancelled: Notepatra is closing" now, and the engine stops them.
    static void cancelAll(McpBridge *b);
};

namespace McpBridgeCard {
// Control and format characters made visible (display text only).
QString sanitize(const QString &s);
// sanitize() per line; every line terminator becomes a real line break.
QString sanitizeMultiline(const QString &s);
// s cut to cap characters with an ellipsis.
QString elide(const QString &s, int cap);
// A client text for a scrollable preview; *note says what was left out.
QString fullTextPreview(const QString &text, QString *note = nullptr);
// "- item" lines, at most cap of them.
QString bulletList(const QStringList &items, int cap = 50);
// " [code points: U+...]" after a non-ASCII branch name; "" for ASCII.
QString branchNameCodePoints(const QString &name);
} // namespace McpBridgeCard

#endif
