// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef MCP_SQL_JOBS_H
#define MCP_SQL_JOBS_H

// v0.1.141: where the MCP SQL reads run. Never on the GUI thread: a pool of
// their own, so quitting can wait for it with a bound and leave a statement
// no engine could interrupt behind instead of hanging.

#include "mcp_bridge.h"

class QThreadPool;
namespace DbConnections { class QueryInterruptToken; }

namespace McpSqlJobs {

// Runs on a worker thread. token is interrupted when the request is
// cancelled; a non-empty *err is the reply's error text.
using Work = std::function<QJsonObject(DbConnections::QueryInterruptToken *token, QString *err)>;

// Runs work on the pool; done gets its result once, on ctx's thread. The
// returned call interrupts it (sqlite3_interrupt / duckdb_interrupt where the
// engine allows) and done is then never called.
McpEditorHost::Cancel start(QObject *ctx, const QString &verb, Work work,
                            McpEditorHost::Done done);

// ctx is going away: its jobs answer "<verb> cancelled: Notepatra is closing"
// and are interrupted, then the pool gets up to waitMs to empty. False when
// something still runs there.
bool shutdown(QObject *ctx, int waitMs);

// Something still runs in the pool (a statement no engine could interrupt):
// the process ends without static destruction (main.cpp).
bool leftRunning();

// Workers busy in the pool (tests and diagnostics).
int activeCount();

// The pool. The MCP database work that is not a read (test_connection,
// execute_sql) runs here too, so quitting bounds it the same way.
QThreadPool *pool();

} // namespace McpSqlJobs

#endif
