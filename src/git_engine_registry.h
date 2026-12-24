#pragma once

// One GitEngine per repository, shared by the Git tool and MCP, so both see
// the same activity log and the same undo history.

#include <QHash>
#include <QObject>
#include <QString>
#include <QVector>

#include <functional>

class GitEngine;

class GitEngineRegistry : public QObject {
    Q_OBJECT
  public:
    using Ready = std::function<void(GitEngine *engine, const QString &error)>;

    static GitEngineRegistry *instance();

    // The engine for the repository containing `dir`. Calls `done` on the GUI
    // thread once it is open; `engine` is null and `error` says why when
    // `dir` is not in a repository. The registry owns every engine.
    void engineFor(const QString &dir, Ready done);

    // The open engine whose repository contains `path`, or null (no git call).
    GitEngine *findOpen(const QString &path) const;

    // Closes every engine (app shutdown, tests).
    void closeAll();

  private:
    explicit GitEngineRegistry(QObject *parent = nullptr);
    static QString normalized(const QString &path);

    QHash<QString, GitEngine *> m_byRoot;        // canonical repo root -> engine
    QHash<QString, GitEngine *> m_opening;       // requested dir -> engine still opening
    QHash<QString, QVector<Ready>> m_waiters;    // requested dir -> callbacks
};
