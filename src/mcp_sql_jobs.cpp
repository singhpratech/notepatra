// SPDX-License-Identifier: GPL-3.0-or-later

#include "mcp_sql_jobs.h"

#include "dbconnections.h"

#include <QElapsedTimer>
#include <QFutureWatcher>
#include <QPointer>
#include <QThreadPool>
#include <QTimer>
#include <QtConcurrent/QtConcurrentRun>

#include <memory>

namespace {

struct Out {
    QJsonObject r;
    QString e;
};

struct Job {
    QObject *ctx = nullptr;
    QString verb;
    std::shared_ptr<DbConnections::QueryInterruptToken> token;
    McpEditorHost::Done done; // empty once answered or cancelled
    QPointer<QFutureWatcher<Out>> watcher;
    bool repeating = false;
};
using JobPtr = std::shared_ptr<Job>;

// GUI thread only.
QList<JobPtr> &jobs() {
    static QList<JobPtr> list;
    return list;
}

void interrupt(const JobPtr &j) {
    j->done = nullptr;
    j->token->requestInterrupt();
    // An interrupt that reaches SQLite before its statement steps is lost:
    // repeat it until the worker returns (the timer dies with the watcher).
    if (j->watcher && !j->repeating) {
        j->repeating = true;
        auto *t = new QTimer(j->watcher.data());
        t->setInterval(100);
        const std::shared_ptr<DbConnections::QueryInterruptToken> token = j->token;
        auto left = std::make_shared<int>(100); // ~10 s, then the engine is not listening
        QObject::connect(t, &QTimer::timeout, t, [t, token, left]() {
            token->requestInterrupt();
            if (--*left <= 0)
                t->stop();
        });
        t->start();
    }
}

} // namespace

QThreadPool *McpSqlJobs::pool() {
    // Never deleted: the exit must not wait for a worker stuck in a driver.
    static QThreadPool *p = [] {
        auto *tp = new QThreadPool;
        tp->setMaxThreadCount(16);
        return tp;
    }();
    return p;
}

McpEditorHost::Cancel McpSqlJobs::start(QObject *ctx, const QString &verb, Work work,
                                        McpEditorHost::Done done) {
    auto j = std::make_shared<Job>();
    j->ctx = ctx;
    j->verb = verb;
    j->token = std::make_shared<DbConnections::QueryInterruptToken>();
    j->done = std::move(done);
    auto *w = new QFutureWatcher<Out>(ctx);
    j->watcher = w;
    jobs().append(j);
    const std::weak_ptr<Job> weak = j;
    QObject::connect(w, &QFutureWatcher<Out>::finished, ctx, [w, weak]() {
        w->deleteLater();
        const JobPtr job = weak.lock();
        if (!job)
            return;
        jobs().removeOne(job);
        if (!job->done)
            return; // cancelled: nobody waits for it
        const McpEditorHost::Done d = std::move(job->done);
        job->done = nullptr;
        const Out o = w->result();
        d(o.r, o.e);
    });
    const std::shared_ptr<DbConnections::QueryInterruptToken> token = j->token;
    w->setFuture(QtConcurrent::run(pool(), [work, token]() {
        Out o;
        o.r = work(token.get(), &o.e);
        return o;
    }));
    return [weak]() {
        if (const JobPtr job = weak.lock())
            if (job->done)
                interrupt(job);
    };
}

bool McpSqlJobs::shutdown(QObject *ctx, int waitMs) {
    QList<JobPtr> mine;
    for (const JobPtr &j : jobs())
        if (j->ctx == ctx)
            mine.append(j);
    for (const JobPtr &j : mine) {
        jobs().removeOne(j);
        const McpEditorHost::Done d = std::move(j->done);
        j->done = nullptr;
        j->token->requestInterrupt();
        if (d)
            d(QJsonObject(), QStringLiteral("%1 cancelled: Notepatra is closing").arg(j->verb));
    }
    QElapsedTimer t;
    t.start();
    while (!pool()->waitForDone(25)) {
        if (t.elapsed() >= waitMs)
            return false;
        for (const JobPtr &j : mine)
            j->token->requestInterrupt();
    }
    return true;
}

bool McpSqlJobs::leftRunning() {
    return pool()->activeThreadCount() > 0;
}

int McpSqlJobs::activeCount() {
    return pool()->activeThreadCount();
}
