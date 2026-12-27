#include "git_engine_registry.h"

#include "git_engine.h"

#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>

GitEngineRegistry::GitEngineRegistry(QObject *parent) : QObject(parent) {}

GitEngineRegistry *GitEngineRegistry::instance() {
    static GitEngineRegistry *reg = nullptr;
    if (!reg) {
        reg = new GitEngineRegistry(QCoreApplication::instance());
        if (QCoreApplication::instance())
            QObject::connect(QCoreApplication::instance(), &QCoreApplication::aboutToQuit, reg,
                             &GitEngineRegistry::closeAll);
    }
    return reg;
}

QString GitEngineRegistry::normalized(const QString &path) {
    const QFileInfo fi(path);
    QString p = fi.exists() ? fi.canonicalFilePath() : QDir::cleanPath(fi.absoluteFilePath());
#ifdef Q_OS_WIN
    p = p.toLower();
#endif
    return p;
}

// A folder between `path` and `root` (root excluded) with its own .git: the
// path is in a nested repository, which may not be open yet.
static bool inNestedRepository(QString path, const QString &root) {
    for (; path.size() > root.size(); path = QFileInfo(path).path())
        if (QFileInfo::exists(path + QStringLiteral("/.git")))
            return true;
    return false;
}

GitEngine *GitEngineRegistry::findOpen(const QString &path) const {
    const QString p = normalized(path);
    GitEngine *best = nullptr;
    int bestLen = -1;
    for (auto it = m_byRoot.cbegin(); it != m_byRoot.cend(); ++it) {
        const QString &root = it.key();
        const bool inside = p == root || p.startsWith(root.endsWith(QLatin1Char('/'))
                                                          ? root
                                                          : root + QLatin1Char('/'));
        // The deepest root wins, so a nested repository gets its own engine,
        // also before it is open.
        if (inside && root.size() > bestLen && !inNestedRepository(p, root)) {
            best = it.value();
            bestLen = root.size();
        }
    }
    return best;
}

void GitEngineRegistry::engineFor(const QString &dir, Ready done) {
    if (GitEngine *e = findOpen(dir)) {
        done(e, QString());
        return;
    }
    const QString key = normalized(dir);
    m_waiters[key].append(std::move(done));
    if (m_opening.contains(key))
        return;

    auto *engine = new GitEngine(dir, this);
    m_opening.insert(key, engine);
    engine->whenOpen([this, key, engine](bool ok, const QString &error) {
        m_opening.remove(key);
        const QVector<Ready> waiters = m_waiters.take(key);
        if (!ok) {
            engine->deleteLater();
            for (const Ready &w : waiters)
                w(nullptr, error);
            return;
        }
        const QString root = normalized(engine->root());
        GitEngine *use = engine;
        if (GitEngine *existing = m_byRoot.value(root)) {
            // Two folders of the same repository opened at once: keep one.
            use = existing;
            engine->deleteLater();
        } else {
            m_byRoot.insert(root, engine);
        }
        for (const Ready &w : waiters)
            w(use, QString());
    });
}

void GitEngineRegistry::closeAll() {
    const auto open = m_byRoot.values();
    const auto opening = m_opening.values();
    m_byRoot.clear();
    m_opening.clear();
    m_waiters.clear();
    for (GitEngine *e : open)
        delete e;
    for (GitEngine *e : opening)
        delete e;
}
