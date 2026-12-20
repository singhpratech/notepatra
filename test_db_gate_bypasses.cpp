// SPDX-License-Identifier: GPL-3.0-or-later
//
// READ-ONLY SQL GATE — confirmed bypasses from the v0.1.133 adversarial review.
//
// Each REJECT row went through DbConnections::classifySql as read-only before
// the fix (several then ran on DuckDB): nested block comments, EXPLAIN option
// spellings that execute, Postgres U&"..." names, missing side-effect
// functions and locking reads, SQL Server batch statements with no ';', and
// DuckDB file scans through quoted / dotted table names. Every REJECT row also
// asserts the reason names the rule, and write rows assert the mutation flag
// that routes them to the approval card. ACCEPT rows pin the reads each new
// rule must leave alone.

#include "dbconnections.h"

#include <QCoreApplication>
#include <QString>
#include <QTemporaryDir>
#include <cstdio>

using DbConnections::SqlVerdict;
using DbConnections::classifySql;
using DbConnections::classifyApprovedWrite;

static int g_pass = 0, g_fail = 0;

// Std = desktop gate; RF = AI / MCP path (no file reads); Strict = QODBC batch
// verdict; StrictRF = the AI path on a QODBC connection.
enum Mode { Std, RF, Strict, StrictRF };

static SqlVerdict verdict(Mode m, const char *sql) {
    return classifySql(QString::fromUtf8(sql), m == RF || m == StrictRF,
                       m == Strict || m == StrictRF);
}

static const char *modeName(Mode m) {
    switch (m) {
    case Std: return "std";
    case RF: return "rf";
    case Strict: return "strict";
    case StrictRF: return "strictrf";
    }
    return "?";
}

static QString shown(const char *sql) {
    QString s = QString::fromUtf8(sql);
    s.replace(QLatin1Char('\r'), QStringLiteral("\\r")).replace(QLatin1Char('\n'), QStringLiteral("\\n"));
    s.replace(QChar(0x0B), QStringLiteral("\\v")).replace(QChar(0x0C), QStringLiteral("\\f"));
    s.replace(QChar(0x85), QStringLiteral("\\u0085")).replace(QChar(0x2028), QStringLiteral("\\u2028"));
    s.replace(QChar(0x2029), QStringLiteral("\\u2029"));
    return s;
}

struct Reject {
    const char *item;
    Mode mode;
    const char *sql;
    const char *reason;  // substring the rejection reason must contain
    bool mutation;       // must also be flagged for the approval card
};

struct Accept {
    const char *item;
    Mode mode;
    const char *sql;
};

static const char *const kNested = "nested comments";
static const char *const kWraps = "wraps a statement that is not read-only";
static const char *const kUnicode = "Unicode-escaped";
static const char *const kLock = "row-locking clause";
static const char *const kTsql = "T-SQL";
static const char *const kFileStr = "quoted string used as a table name";
static const char *const kFilePath = "looks like a file path";
static const char *const kFileDot = "data-file extension";

static const Reject kReject[] = {
    // ── 1. nested block comments ──────────────────────────────────────────
    {"1", Std,      "SELECT 1 /* /* */ -- */ ; DELETE FROM users", kNested, true},
    {"1", RF,       "SELECT 1 /* /* */ -- */ ; DELETE FROM users", kNested, true},
    {"1", Strict,   "SELECT 1 /* /* */ -- */ ; DELETE FROM users", kNested, true},
    {"1", Std,      "SELECT 1 /* /* */ ' */ ; DELETE FROM users", kNested, true},
    {"1", Std,      "SELECT 1 /* /* */ \" */ ; DELETE FROM users", kNested, true},
    {"1", Std,      "SELECT 1 /* /* */ ` */ ; DELETE FROM users", kNested, true},
    {"1", Strict,   "SELECT name FROM sys.tables /* /* */ -- */ DROP TABLE dbo.users", kNested, true},
    {"1", StrictRF, "SELECT name FROM sys.tables /* /* */ -- */ DROP TABLE dbo.users", kNested, true},
    {"1", Strict,   "SELECT 1 /*/* */ -- */ EXEC xp_cmdshell 'whoami'", kNested, true},
    {"1", Std,      "PIVOT t ON a USING sum(b) /* /* */ -- */ ; DELETE FROM t", kNested, true},
    {"1", RF,       "PIVOT t ON a USING sum(b) /* /* */ -- */ ; DELETE FROM t", kNested, true},
    {"1", Std,      "SELECT 1 /* /* /* */ */ -- */ ; DELETE FROM t", kNested, true},
    {"1", Std,      "/* /* */ SELECT 1 */ DELETE FROM t", kNested, true},
    {"1", Std,      "SELECT 1 /* /*\n*/ -- */\n; DELETE FROM t", kNested, true},
    {"1", Std,      "SELECT 1 /* /*\r*/ -- */\r; DELETE FROM t", kNested, true},
    {"1", Std,      "SELECT 1 /* /*\r\n*/ -- */\r\n; DELETE FROM t", kNested, true},
    {"1", Std,      "SELECT 1 /* /*\xE2\x80\xA8*/ -- */\xE2\x80\xA8; DELETE FROM t", kNested, true},
    {"1", Std,      "SELECT 1 /*! /* */ ; DELETE FROM t */", kNested, true},
    {"1", Std,      "SELECT 1 /*/*/ -- */ ; DELETE FROM t", kNested, false},  // overlapping opener
    {"1", Std,      "SELECT 1 /*/**/*/ ; DELETE FROM t", kNested, true},
    {"1", Std,      "SELECT 1 /* x /* */", kNested, false},

    // ── 2. EXPLAIN / DESCRIBE wrapping a statement that is not read-only ──
    {"2", Std, "EXPLAIN ANALYSE DELETE FROM users", kWraps, true},
    {"2", Std, "EXPLAIN (ANALYSE) DELETE FROM users", kWraps, true},
    {"2", Std, "EXPLAIN (\"analyze\") DELETE FROM users", kWraps, true},
    {"2", Std, "EXPLAIN ANALYSE DROP TABLE users", kWraps, true},
    {"2", Std, "EXPLAIN ANALYSE COPY (SELECT 'x') TO '/file'", kWraps, true},
    {"2", RF,  "EXPLAIN ANALYSE COPY (SELECT 'x') TO '/file'", kWraps, true},
    {"2", Std, "EXPLAIN (ANALYZE, BUFFERS, FORMAT JSON) UPDATE t SET a = 1", kWraps, true},
    {"2", Std, "EXPLAIN (FORMAT JSON, ANALYZE) DELETE FROM t1", kWraps, true},
    {"2", Std, "EXPLAIN (analyze true) INSERT INTO t1 VALUES (5)", kWraps, true},
    {"2", Std, "EXPLAIN (ANALYZE 1, VERBOSE on) DELETE FROM t", kWraps, true},
    {"2", Std, "EXPLAIN DELETE FROM t", kWraps, true},
    {"2", Std, "EXPLAIN VERBOSE DELETE FROM t", kWraps, true},
    {"2", Std, "EXPLAIN QUERY PLAN DELETE FROM t", kWraps, true},
    {"2", Std, "EXPLAIN FORMAT=JSON DELETE FROM t", kWraps, true},
    {"2", Std, "EXPLAIN FORMAT = TREE UPDATE t SET a = 1", kWraps, true},
    {"2", Std, "EXPLAIN ANALYZE FORMAT=TREE UPDATE t1 JOIN t2 ON t1.id = t2.id SET t1.a = 1", kWraps, true},
    {"2", Std, "EXPLAIN EXTENDED DELETE FROM t", kWraps, true},
    {"2", Std, "DESCRIBE ANALYZE DELETE t1 FROM t1 JOIN t2 ON t1.id = t2.id", kWraps, true},
    {"2", Std, "DESC FORMAT=JSON DELETE FROM t", kWraps, true},
    {"2", Std, "DESCRIBE DELETE FROM t", kWraps, true},
    {"2", Std, "EXPLAIN ANALYZE WITH c AS (DELETE FROM t RETURNING *) SELECT * FROM c", kWraps, true},
    {"2", Std, "EXPLAIN ANALYZE WITH c AS (SELECT 1) DELETE FROM t", kWraps, true},
    {"2", Std, "EXPLAIN ANALYZE SELECT * INTO newt FROM t", kWraps, true},
    {"2", Std, "EXPLAIN ANALYZE CREATE TABLE x AS SELECT 1", kWraps, true},
    {"2", Std, "EXPLAIN ANALYSE MERGE INTO t USING s ON t.id = s.id WHEN MATCHED THEN DELETE", kWraps, true},
    {"2", Std, "EXPLAIN ANALYZE VERBOSE INSERT INTO t VALUES (1)", kWraps, true},
    {"2", Std, "EXPLAIN /* c */ ANALYSE /* c */ DELETE FROM t", kWraps, true},
    {"2", Std, "EXPLAIN\nANALYSE\r\nDELETE FROM t", kWraps, true},
    {"2", Std, "EXPLAIN\x0B" "ANALYSE\x0C" "DELETE FROM t", kWraps, true},
    {"2", Std, "explain analyse delete from t", kWraps, true},
    {"2", Std, "(EXPLAIN ANALYSE DELETE FROM t)", kWraps, true},
    {"2", Std, "EXPLAIN (ANALYZE) (DELETE FROM t RETURNING *)", kWraps, true},
    {"2", Std, "EXPLAIN (ANALYZE (DELETE FROM t)) SELECT 1", kWraps, false},
    {"2", Std, "EXPLAIN \"analyze\" DELETE FROM t", kWraps, false},
    {"2", Std, "EXPLAIN EXPLAIN ANALYSE DELETE FROM t", kWraps, true},
    {"2", Std, "EXPLAIN ANALYZE EXECUTE stmt", kWraps, false},
    {"2", Std, "EXPLAIN (ANALYZE) DECLARE c CURSOR FOR SELECT 1", kWraps, false},
    {"2", Std, "EXPLAIN FORMAT=JSON INTO @v SELECT 1", kWraps, false},
    {"2", Std, "EXPLAIN FOR CONNECTION 5", kWraps, false},
    {"2", Std, "EXPLAIN ANALYZE SELECT * FROM t FOR UPDATE", kLock, true},
    {"2", Std, "EXPLAIN ANALYZE SELECT pg_sleep(10)", "side-effecting function 'PG_SLEEP'", true},

    // ── 3. Postgres U&"..." / U&'...' and quoted deny-listed names ────────
    {"3", Std, "SELECT U&\"pg\\005fread\\005ffile\"('/etc/passwd')", kUnicode, false},
    {"3", RF,  "SELECT U&\"pg\\005fread\\005ffile\"('/etc/passwd')", kUnicode, false},
    {"3", Std, "SELECT U&\"pg_terminate_backen\\0064\"(pid) FROM pg_stat_activity", kUnicode, false},
    {"3", Std, "SELECT * FROM U&\"dblink\\005fexec\"('host=x', 'DELETE FROM t')", kUnicode, false},
    {"3", Std, "SELECT U&\"nextva\\006c\"('s')", kUnicode, false},
    {"3", Std, "SELECT u&\"x\" FROM t", kUnicode, false},
    {"3", Std, "SELECT 1,U&\"x\" FROM t", kUnicode, false},
    {"3", Std, "SELECT (U&\"pg\\005fsleep\")(1)", kUnicode, false},
    {"3", Std, "SELECT U&'\\0041' UESCAPE '!'", kUnicode, false},
    {"3", Std, "SELECT U&'d!0061t!+000061' UESCAPE '!'", kUnicode, false},
    {"3", Std, "SELECT * FROM t WHERE a = U&'x'", kUnicode, false},
    {"3", RF,  "SELECT * FROM U&'/etc/passwd'", kUnicode, false},
    {"3", Std, "SELECT \"pg_read_file\"('/etc/passwd')", "side-effecting function 'PG_READ_FILE'", true},
    {"3", Std, "SELECT \"PG_READ_FILE\"('/etc/passwd')", "side-effecting function 'PG_READ_FILE'", true},
    {"3", Std, "SELECT \"Pg_Sleep\"(5)", "side-effecting function 'PG_SLEEP'", true},
    {"3", Std, "SELECT `sleep`(5)", "side-effecting function 'SLEEP'", true},
    {"3", Std, "SELECT [xp_cmdshell]('dir')", "side-effecting function 'XP_CMDSHELL'", true},
    {"3", Std, "SELECT \"dblink_exec\"('x', 'DELETE FROM t')", "side-effecting function 'DBLINK_EXEC'", true},
    {"3", Strict, "EXEC [xp_cmdshell] 'dir'", "'EXEC'", true},

    // ── 4. side-effect / session functions and locking reads ─────────────
    {"4", Std, "SELECT dblink_connect('c', 'host=x')", "'DBLINK_CONNECT'", true},
    {"4", Std, "SELECT dblink_send_query('c', 'DELETE FROM t')", "'DBLINK_SEND_QUERY'", true},
    {"4", Std, "SELECT * FROM dblink_open('c', 'select 1')", "'DBLINK_OPEN'", true},
    {"4", Std, "SELECT lo_unlink(1)", "'LO_UNLINK'", true},
    {"4", Std, "SELECT lo_from_bytea(0, 'x')", "'LO_FROM_BYTEA'", true},
    {"4", Std, "SELECT lo_put(1, 0, 'x')", "'LO_PUT'", true},
    {"4", Std, "SELECT lo_create(0)", "'LO_CREATE'", true},
    {"4", Std, "SELECT lo_creat(-1)", "'LO_CREAT'", true},
    {"4", Std, "SELECT lowrite(0, 'x')", "'LOWRITE'", true},
    {"4", Std, "SELECT lo_import('/etc/passwd')", "'LO_IMPORT'", true},
    {"4", Std, "SELECT lo_export(1, '/tmp/x')", "'LO_EXPORT'", true},
    {"4", Std, "SELECT pg_file_write('x', 'y', false)", "'PG_FILE_WRITE'", true},
    {"4", Std, "SELECT pg_file_unlink('x')", "'PG_FILE_UNLINK'", true},
    {"4", Std, "SELECT pg_file_rename('x', 'y')", "'PG_FILE_RENAME'", true},
    {"4", Std, "SELECT pg_read_binary_file('/etc/passwd')", "'PG_READ_BINARY_FILE'", true},
    {"4", Std, "SELECT pg_drop_replication_slot('s')", "'PG_DROP_REPLICATION_SLOT'", true},
    {"4", Std, "SELECT pg_create_physical_replication_slot('s')", "'PG_CREATE_PHYSICAL_REPLICATION_SLOT'", true},
    {"4", Std, "SELECT * FROM pg_create_logical_replication_slot('s', 'p')", "'PG_CREATE_LOGICAL_REPLICATION_SLOT'", true},
    {"4", Std, "SELECT pg_switch_wal()", "'PG_SWITCH_WAL'", true},
    {"4", Std, "SELECT pg_create_restore_point('x')", "'PG_CREATE_RESTORE_POINT'", true},
    {"4", Std, "SELECT pg_reload_conf()", "'PG_RELOAD_CONF'", true},
    {"4", Std, "SELECT pg_rotate_logfile()", "'PG_ROTATE_LOGFILE'", true},
    {"4", Std, "SELECT pg_cancel_backend(1)", "'PG_CANCEL_BACKEND'", true},
    {"4", Std, "SELECT pg_terminate_backend(1)", "'PG_TERMINATE_BACKEND'", true},
    {"4", Std, "SELECT set_config('work_mem', '1GB', false)", "'SET_CONFIG'", true},
    {"4", Std, "SELECT setval('s', 1)", "'SETVAL'", true},
    {"4", Std, "SELECT nextval('s')", "'NEXTVAL'", true},
    {"4", Std, "SELECT pg_advisory_lock(1)", "'PG_ADVISORY_LOCK'", true},
    {"4", Std, "SELECT pg_advisory_lock_shared(1)", "'PG_ADVISORY_LOCK_SHARED'", true},
    {"4", Std, "SELECT pg_advisory_xact_lock(1)", "'PG_ADVISORY_XACT_LOCK'", true},
    {"4", Std, "SELECT pg_advisory_xact_lock_shared(1)", "'PG_ADVISORY_XACT_LOCK_SHARED'", true},
    {"4", Std, "SELECT pg_try_advisory_lock(1)", "'PG_TRY_ADVISORY_LOCK'", true},
    {"4", Std, "SELECT pg_sleep(10)", "'PG_SLEEP'", true},
    {"4", Std, "SELECT pg_sleep_for('5 minutes')", "'PG_SLEEP_FOR'", true},
    {"4", Std, "SELECT pg_sleep_until('tomorrow')", "'PG_SLEEP_UNTIL'", true},
    {"4", Std, "SELECT pg_notify('c', 'x')", "'PG_NOTIFY'", true},
    {"4", Std, "SELECT pg_logical_emit_message(true, 'p', 'x')", "'PG_LOGICAL_EMIT_MESSAGE'", true},
    {"4", Std, "SELECT query_to_xml('DELETE FROM t RETURNING *', true, false, '')", "'QUERY_TO_XML'", true},
    {"4", Std, "SELECT query_to_xml_and_xmlschema('select 1', true, false, '')", "'QUERY_TO_XML_AND_XMLSCHEMA'", true},
    {"4", Std, "SELECT cursor_to_xml('c', 10, true, false, '')", "'CURSOR_TO_XML'", true},
    {"4", Std, "SELECT SLEEP(10)", "'SLEEP'", true},
    {"4", Std, "SELECT BENCHMARK(100000000, MD5('x'))", "'BENCHMARK'", true},
    {"4", Std, "SELECT GET_LOCK('x', 10)", "'GET_LOCK'", true},
    {"4", Std, "SELECT RELEASE_LOCK('x')", "'RELEASE_LOCK'", true},
    {"4", Std, "SELECT * FROM t WHERE id = 1 AND sleep (5)", "'SLEEP'", true},
    {"4", Std, "SELECT pg_sleep/* c */(5)", "'PG_SLEEP'", true},
    {"4", RF,  "SELECT LOAD_FILE('/etc/passwd')", "filesystem-reading function 'LOAD_FILE'", false},
    {"4", RF,  "SELECT pg_ls_dir('.')", "filesystem-reading function 'PG_LS_DIR'", false},
    {"4", RF,  "SELECT pg_stat_file('postgresql.conf')", "filesystem-reading function 'PG_STAT_FILE'", false},
    {"4", Std, "SELECT * FROM t FOR UPDATE", kLock, true},
    {"4", Std, "SELECT * FROM t FOR SHARE", kLock, true},
    {"4", Std, "SELECT * FROM t FOR NO KEY UPDATE", kLock, true},
    {"4", Std, "SELECT * FROM t FOR KEY SHARE", kLock, true},
    {"4", Std, "SELECT * FROM t FOR UPDATE SKIP LOCKED", kLock, true},
    {"4", Std, "SELECT * FROM t FOR UPDATE OF t NOWAIT", kLock, true},
    {"4", Std, "SELECT * FROM t LIMIT 1 FOR UPDATE", kLock, true},
    {"4", Std, "SELECT * FROM t LOCK IN SHARE MODE", kLock, true},
    {"4", Std, "SELECT * FROM (SELECT * FROM t FOR UPDATE) s", kLock, true},
    {"4", Std, "WITH c AS (SELECT * FROM t FOR UPDATE) SELECT * FROM c", kLock, true},
    {"4", Std, "SELECT * FROM t\nFOR\r\nUPDATE", kLock, true},
    {"4", Std, "SELECT * FROM t FOR /* c */ UPDATE", kLock, true},
    {"4", Std, "select * from t for update", kLock, true},
    {"4", Std, "SELECT * FROM t WITH (UPDLOCK)", kLock, true},
    {"4", Std, "SELECT * FROM t WITH (XLOCK, ROWLOCK)", kLock, true},
    {"4", Std, "SELECT * FROM t WITH (TABLOCKX)", kLock, true},
    {"4", Std, "SELECT * FROM t WITH (HOLDLOCK)", kLock, true},
    {"4", Strict, "SELECT 1 WAITFOR DELAY '00:00:10'", "T-SQL statement keyword 'WAITFOR'", true},
    {"4", Std, "WAITFOR DELAY '00:00:10'", "'WAITFOR' is not a read-only statement", false},

    // ── 5. SQL Server batches without ';' (strict) ───────────────────────
    {"5", Strict,   "SELECT 1 RECEIVE TOP(1) * FROM dbo.q", "'RECEIVE'", true},
    {"5", StrictRF, "SELECT 1 RECEIVE TOP(1) * FROM dbo.q", "'RECEIVE'", true},
    {"5", Strict,   "SELECT 1 END CONVERSATION @h WITH CLEANUP", "'END CONVERSATION'", true},
    {"5", Strict,   "SELECT 1 SEND ON CONVERSATION @h (N'x')", "'SEND ON'", true},
    {"5", Strict,   "SELECT 1 MOVE CONVERSATION @h TO @g", "'MOVE CONVERSATION'", true},
    {"5", Strict,   "SELECT 1 GET CONVERSATION GROUP @g FROM dbo.q", "'GET CONVERSATION'", true},
    {"5", Strict,   "SELECT 1 WHILE 1=1 SELECT 2", "'WHILE'", true},
    {"5", Strict,   "SELECT 1 xp_cmdshell 'dir'", "'XP_CMDSHELL'", true},
    {"5", Strict,   "SELECT 1 master..xp_cmdshell 'dir'", "'XP_CMDSHELL'", true},
    {"5", Strict,   "SELECT 1 EXEC master..xp_cmdshell 'dir'", kTsql, true},
    {"5", Strict,   "SELECT 1 sp_executesql N'DROP TABLE t'", "'SP_EXECUTESQL'", true},
    {"5", Strict,   "SELECT 1 DECLARE @x INT", "'DECLARE'", true},
    {"5", Strict,   "SELECT 1 OPEN SYMMETRIC KEY k DECRYPTION BY PASSWORD = 'p'", "'OPEN'", true},
    {"5", Strict,   "SELECT 1 CLOSE MASTER KEY", "'CLOSE'", true},
    {"5", Strict,   "SELECT 1 DEALLOCATE c", "'DEALLOCATE'", true},
    {"5", Strict,   "SELECT 1 BEGIN DIALOG @h FROM SERVICE a TO SERVICE 'b'", "'BEGIN'", true},
    {"5", Strict,   "SELECT 1 KILL 55", "'KILL'", true},
    {"5", Strict,   "SELECT 1 SHUTDOWN", "'SHUTDOWN'", true},
    {"5", Strict,   "SELECT 1 DBCC FREEPROCCACHE", "'DBCC'", true},
    {"5", Strict,   "SELECT 1 BACKUP DATABASE d TO DISK = 'x'", "'BACKUP'", true},
    {"5", Strict,   "SELECT 1 RESTORE DATABASE d FROM DISK = 'x'", "'RESTORE'", true},
    {"5", Strict,   "SELECT 1 RECONFIGURE", "'RECONFIGURE'", true},
    {"5", Strict,   "SELECT 1 GRANT SELECT ON t TO u", "'GRANT'", true},
    {"5", Strict,   "SELECT 1 REVOKE SELECT ON t FROM u", "'REVOKE'", true},
    {"5", Strict,   "SELECT 1 DENY SELECT ON t TO u", "'DENY'", true},
    {"5", Strict,   "SELECT 1 USE master", "'USE'", true},
    {"5", Strict,   "SELECT 1 SET NOCOUNT ON", "'SET'", true},
    {"5", Strict,   "SELECT 1 RAISERROR('x', 10, 1) WITH LOG", "'RAISERROR'", true},
    {"5", Strict,   "SELECT 1 GOTO l", "'GOTO'", true},
    {"5", Strict,   "SELECT 1\rEND CONVERSATION @h", "'END CONVERSATION'", true},
    {"5", Strict,   "SELECT 1\xC2\x85" "END CONVERSATION @h", "'END CONVERSATION'", true},
    {"5", Strict,   "SELECT 1 /* x */ END /* y */ CONVERSATION @h", "'END CONVERSATION'", true},
    {"5", Strict,   "SELECT 1 -- x\nEND CONVERSATION @h", "'END CONVERSATION'", true},
    {"5", Strict,   "SELECT 1 end conversation @h", "'END CONVERSATION'", true},
    {"5", Strict,   "SELECT CASE WHEN a = 1 THEN 1 END FROM t END CONVERSATION @h", "'END CONVERSATION'", true},
    {"5", Strict,   "SELECT [x] RECEIVE * FROM q", "'RECEIVE'", true},
    {"5", Strict,   "SELECT 1 [master]..[xp_cmdshell] 'dir'", "'XP_CMDSHELL'", true},

    // ── 6. DuckDB file scans through table names (restrictFilesystem) ────
    {"6", RF, "PIVOT \"/abs/data.csv\" ON a USING sum(b)", kFilePath, false},
    {"6", RF, "UNPIVOT \"/abs/data.csv\" ON a, b INTO NAME k VALUE v", kFilePath, false},
    {"6", RF, "SELECT * FROM \"/abs/data.csv\"", kFilePath, false},
    {"6", RF, "SELECT * FROM \"data.parquet\"", kFilePath, false},
    {"6", RF, "SELECT * FROM \"data.CSV\"", kFilePath, false},
    {"6", RF, "SELECT * FROM \"x.csv.gz\"", kFilePath, false},
    {"6", RF, "SELECT * FROM \"x\"\"y.csv\"", kFilePath, false},
    {"6", RF, "SELECT * FROM \"s3://bucket/x.parquet\"", kFilePath, false},
    {"6", RF, "SELECT * FROM \"*.csv\"", kFilePath, false},
    {"6", RF, "SELECT * FROM \"data_*\"", kFilePath, false},
    {"6", RF, "SELECT * FROM \"data.csv\" AS d", kFilePath, false},
    {"6", RF, "SELECT * FROM t1 NATURAL JOIN \"x.json\"", kFilePath, false},
    {"6", RF, "SELECT * FROM t JOIN `x.csv` USING (id)", kFilePath, false},
    {"6", RF, "SELECT * FROM [C:\\data\\x.csv]", kFilePath, false},
    {"6", RF, "SELECT * FROM (\"data.csv\" CROSS JOIN t1)", kFilePath, false},
    {"6", RF, "SELECT * FROM t WHERE id IN (SELECT id FROM \"x.csv\")", kFilePath, false},
    {"6", RF, "WITH c AS (SELECT * FROM \"x.csv\") SELECT * FROM c", kFilePath, false},
    {"6", RF, "SELECT * FROM /* c */ \"x.csv\"", kFilePath, false},
    {"6", RF, "SELECT * FROM\r\n\"x.csv\"", kFilePath, false},
    {"6", RF, "SUMMARIZE \"/abs/data.csv\"", kFilePath, false},
    {"6", RF, "DESCRIBE \"/abs/data.csv\"", kFilePath, false},
    {"6", RF, "SHOW \"/abs/data.csv\"", kFilePath, false},
    {"6", RF, "TABLE \"x.csv\"", kFilePath, false},
    {"6", RF, "DESCRIBE SELECT * FROM \"x.csv\"", kFilePath, false},
    {"6", RF, "FROM \"x.csv\"", kFilePath, false},
    {"6", StrictRF, "SELECT * FROM [x.csv]", kFilePath, false},
    {"6", RF, "DESCRIBE TABLE '/abs/data.csv'", kFileStr, false},
    {"6", RF, "SUMMARIZE TABLE '/abs/data.csv'", kFileStr, false},
    {"6", RF, "SHOW TABLE '/abs/data.csv'", kFileStr, false},
    {"6", RF, "TABLE '/abs/data.csv'", kFileStr, false},
    {"6", RF, "DESC '/abs/data.csv'", kFileStr, false},
    {"6", RF, "SELECT * FROM ('data.csv' CROSS JOIN t1)", kFileStr, false},
    {"6", RF, "SELECT * FROM ONLY 'data.csv'", kFileStr, false},
    {"6", RF, "describe table\n'/abs/data.csv'", kFileStr, false},
    {"6", RF, "SELECT * FROM data.csv", kFileDot, false},
    {"6", RF, "SELECT * FROM data.CSV", kFileDot, false},
    {"6", RF, "SELECT * FROM main.data.csv", kFileDot, false},
    {"6", RF, "SELECT * FROM \"data\".\"csv\"", kFileDot, false},
    {"6", RF, "SELECT * FROM t1, data.parquet", kFileDot, false},
    {"6", RF, "SELECT * FROM data . json", kFileDot, false},
    {"6", RF, "TABLE data.csv", kFileDot, false},
    {"6", RF, "DESCRIBE TABLE data.csv", kFileDot, false},
    // adversarial pass: VALUES rows in FROM no longer end the table list
    {"6", RF, "SELECT count(*) n FROM VALUES (1) v, data.csv", kFileDot, false},
    {"6", RF, "SELECT count(*) n FROM VALUES (1) v, 'data.csv'", kFileStr, false},
    {"6", RF, "SELECT count(*) n FROM VALUES (1), (2) AS v(x), \"data.csv\"", kFilePath, false},
    {"6", RF, "SELECT * FROM t1 POSITIONAL JOIN data.csv", kFileDot, false},
    {"6", RF, "SELECT * FROM (SHOW data.csv)", kFileDot, false},
    {"6", RF, "EXPLAIN SHOW data.csv", kFileDot, false},
    {"6", RF, "SELECT * FROM data/**/.csv", kFileDot, false},
    {"6", RF, "SELECT * FROM main.\"data.csv\"", kFilePath, false},

    // ── 7. a soft finding (lock clause, NEXT VALUE FOR) no longer ends the
    // scan: the hard-stop token after it decides the reason ─────────────
    {"7", Strict,   "SELECT * FROM t WITH (HOLDLOCK) EXEC xp_cmdshell 'calc'", kTsql, true},
    {"7", StrictRF, "SELECT * FROM t WITH (HOLDLOCK) EXEC xp_cmdshell 'calc'", kTsql, true},
    {"7", Strict,   "SELECT * FROM t WITH (UPDLOCK) DROP TABLE users", kTsql, true},
    {"7", Strict,   "SELECT NEXT VALUE FOR s EXEC sp_executesql N'DROP TABLE t'", kTsql, true},
    {"7", Strict,   "SELECT * FROM t WITH (XLOCK) WHERE a = 1 SHUTDOWN", kTsql, true},
    {"7", Std,      "SELECT * FROM t WHERE id IN (SELECT id FROM u FOR UPDATE) "
                    "AND dblink_exec('c', 'DROP TABLE x') IS NULL", "side-effecting function", true},
    {"7", Std,      "SELECT * FROM t FOR SHARE OF t NOWAIT, pg_sleep(10)", "side-effecting function", true},
    {"7", Std,      "SELECT NEXT VALUE FOR s, lo_import('/etc/passwd')", "side-effecting function", true},
    {"7", RF,       "SELECT * FROM t WHERE id IN (SELECT id FROM u FOR UPDATE) "
                    "AND pg_ls_dir('/') IS NULL", "filesystem-reading function", true},
    {"7", RF,       "SELECT * FROM t LOCK IN SHARE MODE UNION SELECT load_file('/etc/passwd')",
                    "filesystem-reading function", true},

    // ── 8. a keyword after an expression '(' followed by more words is still
    // a statement body (only (word) / (word op ...) is an operand) ───────
    {"8", Std, "SELECT (DELETE FROM t RETURNING 1)", "in verb position", true},
    {"8", Std, "SELECT * FROM t WHERE (UPDATE t SET a = 1 RETURNING 1) IS NULL", "in verb position", true},
    {"8", Std, "SELECT * FROM t WHERE a = 1 AND (DELETE * FROM t) IS NULL", "in verb position", true},
    {"8", Std, "SELECT * FROM (DELETE FROM t RETURNING *) d", "in verb position", true},
    {"8", Std, "SELECT * FROM t WHERE EXISTS (DELETE FROM t RETURNING 1)", "in verb position", true},
    {"8", Std, "SELECT a, (INSERT INTO t VALUES (1) RETURNING 1) FROM u", "in verb position", true},
    {"8", Std, "SELECT * FROM t WHERE x = (COPY t TO '/tmp/x')", "in verb position", true},

    // ── 9. SQL Server lexing on the strict READ path (run_query, no card):
    // a number ends where a letter begins, an ODBC {call} runs a procedure,
    // and USE HINT is a hint only inside OPTION ( ... ) ───────────────────
    {"9", Strict,   "SELECT 1DROP TABLE users", "'DROP'", true},
    {"9", StrictRF, "SELECT 1DROP TABLE users", "'DROP'", true},
    {"9", Strict,   "SELECT 1e5EXEC sp_who", "'EXEC'", true},
    {"9", Strict,   "SELECT 1E5EXECUTE ('DROP TABLE t')", "'EXECUTE'", true},
    {"9", Strict,   "SELECT 0xUPDATE t SET a = 1", kTsql, true},
    {"9", Strict,   "SELECT 0x1F WHERE 1 = 1 0xDROP TABLE users", kTsql, true},
    {"9", Strict,   "SELECT a FROM t WHERE b = 2.DELETE FROM t", "'DELETE'", true},
    {"9", Strict,   "SELECT a FROM t WHERE b = 2. DELETE FROM t", "'DELETE'", true},
    {"9", Strict,   "SELECT 1. DROP TABLE users", "'DROP'", true},
    {"9", Strict,   "SELECT $1. DROP TABLE users", "'DROP'", true},
    {"9", Strict,   "SELECT 1.EDROP TABLE users", "'DROP'", true},
    {"9", Strict,   "SELECT 1.5E3WAITFOR DELAY '0:0:10'", "'WAITFOR'", true},
    {"9", Strict,   "SELECT TOP 10 * FROM t ORDER BY 1SHUTDOWN", "'SHUTDOWN'", true},
    {"9", Strict,   "SELECT 1END CONVERSATION @h", "'END CONVERSATION'", true},
    {"9", Strict,   "SELECT 1xp_cmdshell 'dir'", "'XP_CMDSHELL'", true},
    {"9", Strict,   "SELECT 1\r\n2DECLARE @x int", "'DECLARE'", true},
    {"9", Strict,   "SELECT 1 {call dbo.wipe}", "ODBC {call}", true},
    {"9", Strict,   "SELECT 1 {CALL dbo.wipe(1, 2)}", "ODBC {call}", true},
    {"9", Strict,   "SELECT 1 {?= call dbo.wipe}", "ODBC {call}", true},
    {"9", Strict,   "SELECT 1 { ? = CALL dbo.wipe }", "ODBC {call}", true},
    {"9", StrictRF, "SELECT * FROM t WHERE a = 1 {call dbo.wipe}", "ODBC {call}", true},
    {"9", Strict,   "SELECT 1 USE HINT (SELECT 1)", "'USE'", true},
    {"9", Strict,   "SELECT 1 USE HINT ('x')", "'USE'", true},
    {"9", Strict,   "SELECT * FROM t WHERE a IN (SELECT 1 USE HINT('x'))", "'USE'", true},
};

// Hard-fail rows: the verdict an approval card can never override. Before the
// fix, a lock clause or NEXT VALUE FOR returned before these were examined, so
// the approval path offered a card for the first 9 (v0.1.133 review).
struct Hard {
    const char *driver;  // classifyApprovedWrite's driver
    const char *sql;
    const char *reason;  // substring of hardReason
};
static const Hard kHard[] = {
    {"QODBC", "SELECT * FROM t WITH (HOLDLOCK) EXEC xp_cmdshell 'calc'", kTsql},
    {"QODBC", "UPDATE t WITH (TABLOCK) SET a=1 DROP TABLE users", kTsql},
    {"QODBC", "UPDATE t WITH (UPDLOCK) SET a=1 EXEC xp_cmdshell 'calc'", kTsql},
    {"QODBC", "UPDATE t SET a = NEXT VALUE FOR s EXEC xp_cmdshell 'x'", kTsql},
    {"QODBC", "SELECT * FROM t WITH (TABLOCKX) EXEC master..xp_cmdshell 'x'", kTsql},
    {"QPSQL", "UPDATE t SET a=1 WHERE id IN (SELECT id FROM u FOR UPDATE) "
              "AND dblink_exec('c','DROP TABLE x') IS NULL", "DBLINK_EXEC"},
    {"QPSQL", "UPDATE t SET a=1 WHERE id IN (SELECT id FROM u FOR UPDATE) "
              "RETURNING pg_read_file('/etc/passwd')", "PG_READ_FILE"},
    {"QPSQL", "UPDATE t SET a = (SELECT b FROM u FOR NO KEY UPDATE), c = pg_ls_dir('/')",
              "PG_LS_DIR"},
    {"QMYSQL", "UPDATE t SET a=1 WHERE id IN (SELECT id FROM u LOCK IN SHARE MODE) "
               "AND SLEEP(5) = 0", "SLEEP"},
    // lock clause + each remaining hard family (these were already hard; pinned)
    {"QPSQL", "UPDATE t SET a=1 WHERE id IN (SELECT id FROM u FOR UPDATE) /* /* */ */",
              "nested"},
    {"QPSQL", "UPDATE t SET a=1 WHERE id IN (SELECT id FROM u FOR UPDATE) "
              "AND U&\"\\0070g_read_file\"('/x') IS NULL", "Unicode-escaped"},
    {"DUCKDB", "INSERT INTO t SELECT * FROM 'x.csv' FOR UPDATE", kFileStr},
    {"QPSQL", "UPDATE t SET a = dblink_exec('c','x') WHERE id IN (SELECT id FROM u FOR UPDATE)",
              "DBLINK_EXEC"},
    // forms the approval scan read only under standard lexing / only as the
    // statement's first word
    {"QMYSQL", "/*!LOAD DATA LOCAL INFILE '/etc/passwd' INTO TABLE t*/", "LOAD"},
    {"QMYSQL", "SELECT * FROM t /*!INTO OUTFILE '/tmp/x'*/", "OUTFILE"},
    {"QMYSQL", "UPDATE t SET a = 1 /*!50000 , b = (SELECT 1 INTO DUMPFILE '/tmp/x')*/", "DUMPFILE"},
    {"QPSQL", "EXPLAIN ANALYZE EXECUTE p", "EXECUTE"},
    {"DUCKDB", "EXPLAIN ANALYZE ATTACH 'x.db' AS x", "ATTACH"},
};

// Writes the approval path must still offer a card for.
static const Hard kApprovable[] = {
    {"QPSQL", "UPDATE t SET a = 1 WHERE id IN (SELECT id FROM u FOR UPDATE)", ""},
    {"QPSQL", "DELETE FROM t WHERE id = 1", ""},
    {"QMYSQL", "UPDATE t SET a = 1 WHERE b = 'x' -- note", ""},
    {"QPSQL", "EXPLAIN ANALYZE UPDATE t SET a = 1", ""},
    {"QSQLITE", "INSERT INTO t (a) VALUES (1)", ""},
};

// ── SQL Server (QODBC) approved writes ─────────────────────────────────
// The strict batch scan flagged a write's OWN keywords (UPDATE ... SET), so no
// T-SQL write could be approved. One ordinary write must now get a card; a
// second statement riding along without ';' must stay a hard refusal.
static const char *const kApprovableStrict[] = {
    "UPDATE t SET a = 1 WHERE id = 2",
    "UPDATE [dbo].[Orders] SET [Status] = N'shipped' WHERE [OrderId] = 42",
    "UPDATE dbo.t SET [select] = 1, [update] = 2 WHERE [delete] = 3 AND [set] = 4",
    "UPDATE t SET note = 'DROP TABLE users; EXEC xp_cmdshell ''x''' WHERE id = 1",
    "UPDATE t SET a = 1 -- then DROP TABLE users\nWHERE id = 1",
    "UPDATE t SET a = 1 /* DELETE FROM u; SET NOCOUNT ON */ WHERE id = 1",
    "UPDATE t SET t.a = s.b FROM dbo.t AS t INNER JOIN dbo.s AS s ON s.id = t.id WHERE s.flag = 1",
    "UPDATE t SET a = s.b FROM t LEFT OUTER JOIN s ON s.id = t.id AND s.kind = 'update'",
    "UPDATE TOP (10) t SET a = 0",
    "UPDATE t WITH (ROWLOCK) SET a = 1 WHERE id = 1",
    "UPDATE t WITH (UPDLOCK) SET a = 1 WHERE id = 1",
    "UPDATE t SET a = 1 OUTPUT inserted.a, deleted.a WHERE id = 1",
    "UPDATE t SET a = 1 OUTPUT inserted.* INTO dbo.audit (a) WHERE id = 1",
    "UPDATE t SET a = CASE WHEN b = 1 THEN 2 ELSE 3 END WHERE id IN (SELECT id FROM u)",
    "UPDATE t SET a = (SELECT MAX(b) FROM u WHERE u.id = t.id)",
    "UPDATE t SET a = NEXT VALUE FOR dbo.seq WHERE id = 1",
    "UPDATE t SET a = 1.5, b = .5 WHERE c = 2.",
    "UPDATE t SET a = 1 OPTION (MAXDOP 1)",
    "UPDATE t SET a = 1 OPTION (USE HINT ('FORCE_LEGACY_CARDINALITY_ESTIMATION'))",
    "UPDATE t SET a = s.x FROM t CROSS APPLY (SELECT TOP (1) x FROM u WHERE u.id = t.id) s",
    "UPDATE t SET a = 1 WHERE b > ALL (SELECT c FROM u) AND NOT EXISTS (SELECT 1 FROM v)",
    "UPDATE t SET a = 1 + (SELECT COUNT(*) FROM u), b = ISNULL((SELECT MAX(c) FROM u), 0)",
    "update t\r\nset a = 1\xE2\x80\xA8where id = 2",
    "DELETE FROM t WHERE id = 1",
    "DELETE FROM t WHERE id IN (SELECT id FROM u WHERE u.expired = 1)",
    "DELETE t FROM t INNER JOIN u ON u.id = t.id WHERE u.flag = 0",
    "DELETE TOP (100) FROM dbo.logs WHERE created < '2020-01-01'",
    "DELETE FROM t OUTPUT deleted.* WHERE id = 1",
    "DELETE FROM t WITH (TABLOCK) WHERE id = 1",
    "DELETE dbo.t WHERE EXISTS (SELECT 1 FROM u WHERE u.id = t.id)",
    "INSERT INTO t (a, b) VALUES (1, 'x')",
    "INSERT INTO [dbo].[t] ([select], [from]) VALUES (1, N'insert into u values (2)')",
    "INSERT INTO t (a) VALUES (1), (2), (3)",
    "INSERT t (a) VALUES (NEXT VALUE FOR dbo.seq)",
    "INSERT INTO t (a, b) SELECT a, b FROM s WHERE s.c = 1",
    "INSERT INTO t SELECT a FROM s UNION ALL SELECT a FROM u",
    "INSERT INTO t SELECT a FROM s EXCEPT SELECT a FROM u ORDER BY a",
    "INSERT INTO t (a) OUTPUT inserted.id INTO dbo.log (id) VALUES (1)",
    "INSERT INTO t (a) OUTPUT inserted.id SELECT a FROM s",
    "INSERT INTO t DEFAULT VALUES",
    "INSERT INTO t WITH (TABLOCK) (a) SELECT a FROM s",
    "INSERT TOP (5) INTO t (a) SELECT a FROM s",
    "INSERT INTO #tmp (a) SELECT a FROM t",
    "WITH c AS (SELECT id FROM u WHERE flag = 1) UPDATE t SET a = 1 WHERE id IN (SELECT id FROM c)",
    "WITH c AS (SELECT id FROM u) DELETE FROM t WHERE id IN (SELECT id FROM c)",
    "WITH c (x) AS (SELECT 1), d AS (SELECT 2 y) INSERT INTO t (a) SELECT x FROM c",
    "MERGE INTO dbo.t AS tgt USING dbo.s AS src ON tgt.id = src.id "
        "WHEN MATCHED THEN UPDATE SET tgt.a = src.a "
        "WHEN NOT MATCHED THEN INSERT (id, a) VALUES (src.id, src.a);",
    "MERGE t USING (SELECT id, a FROM s) AS src ON t.id = src.id "
        "WHEN MATCHED AND src.a IS NULL THEN DELETE "
        "WHEN MATCHED THEN UPDATE SET a = src.a "
        "WHEN NOT MATCHED BY TARGET THEN INSERT (id, a) VALUES (src.id, src.a) "
        "WHEN NOT MATCHED BY SOURCE THEN DELETE "
        "OUTPUT $action, inserted.*;",
    "MERGE t WITH (HOLDLOCK) USING s ON t.id = s.id "
        "WHEN MATCHED THEN UPDATE SET a = CASE WHEN s.a > 0 THEN s.a ELSE 0 END;",
    "MERGE TOP (10) INTO t USING s ON t.id = s.id WHEN NOT MATCHED THEN INSERT DEFAULT VALUES;",
    "SELECT a, b INTO dbo.backup_t FROM t WHERE c = 1",
    "CREATE TABLE dbo.t2 (id int IDENTITY(1,1) PRIMARY KEY, [name] nvarchar(50) NOT NULL DEFAULT N'x')",
    "CREATE TABLE c (id int, pid int REFERENCES p(id) ON DELETE CASCADE ON UPDATE NO ACTION)",
    "CREATE TABLE c (id int, pid int, CONSTRAINT fk FOREIGN KEY (pid) REFERENCES p (id) "
        "ON DELETE SET NULL ON UPDATE SET DEFAULT)",
    "CREATE UNIQUE NONCLUSTERED INDEX ix_t_a ON dbo.t (a) INCLUDE (b) WHERE a IS NOT NULL",
    "CREATE INDEX ix ON t (a) WITH (ONLINE = ON)",
    "CREATE VIEW dbo.v AS SELECT a FROM t UNION ALL SELECT a FROM u",
    "CREATE OR ALTER VIEW v WITH SCHEMABINDING AS SELECT a FROM dbo.t",
    "CREATE VIEW v (x) AS WITH c AS (SELECT 1 a) SELECT a FROM c",
    "ALTER TABLE t ADD c int NULL",
    "ALTER TABLE dbo.t ALTER COLUMN c bigint NOT NULL",
    "ALTER TABLE t DROP COLUMN IF EXISTS c",
    "ALTER TABLE [dbo].[t] DROP CONSTRAINT fk_old",
    "ALTER TABLE t WITH CHECK ADD CONSTRAINT fk FOREIGN KEY (pid) REFERENCES p (id) "
        "ON DELETE CASCADE",
    "DROP TABLE IF EXISTS dbo.t_old",
    "DROP TABLE t1, t2",
    "DROP INDEX ix_a ON dbo.t",
    "DROP VIEW IF EXISTS dbo.v",
    "TRUNCATE TABLE dbo.staging",
};

// Each row is ONE approvable write with a second statement after it, no ';'.
static const char *const kHardStrict[] = {
    "UPDATE t SET a=1 DROP TABLE users",
    "DELETE FROM t WHERE id=1 EXEC xp_cmdshell 'x'",
    "INSERT INTO t VALUES (1) DELETE FROM u",
    "UPDATE t SET a=1 SET IDENTITY_INSERT u ON",
    "UPDATE t SET a=1 WHERE b=2 UPDATE u SET c=3",
    "UPDATE t SET a=1 WAITFOR DELAY '0:0:10'",
    "DELETE FROM t WHERE id=1 WAITFOR DELAY '0:0:10'",
    "UPDATE t SET a=1 DECLARE @x int",
    "INSERT INTO t VALUES (1) DECLARE @x int",
    "UPDATE t SET a=1 /* c */ DROP TABLE users",
    "UPDATE t SET a=1 -- c\nDROP TABLE users",
    "UPDATE t SET a=1\rDROP TABLE users",
    "UPDATE t SET a=1\r\nEXEC sp_who",
    "UPDATE t SET a=1\xE2\x80\xA8" "DROP TABLE users",
    "DELETE FROM t\xE2\x80\xA8" "EXEC xp_cmdshell 'x'",
    "UPDATE t WITH (TABLOCK) SET a=1 DROP TABLE users",
    "UPDATE t WITH (UPDLOCK) SET a=1 EXEC xp_cmdshell 'calc'",
    "DELETE FROM t WITH (HOLDLOCK) WHERE id=1 SET NOCOUNT ON",
    "UPDATE t SET a = NEXT VALUE FOR s EXEC xp_cmdshell 'x'",
    "INSERT INTO t VALUES (NEXT VALUE FOR s) DROP TABLE users",
    "INSERT INTO t EXEC sp_who",
    "INSERT INTO t (a) EXECUTE ('SELECT 1')",
    "UPDATE t SET a=1 SET NOCOUNT ON",
    "UPDATE t SET a=1 USE master",
    "UPDATE t SET a=1 GO",
    "UPDATE t SET a=1 GO DROP TABLE users",
    "UPDATE t SET a=1 BEGIN TRAN",
    "UPDATE t SET a=1 IF 1=1 SELECT 1",
    "UPDATE t SET a=1 WHILE 1=1 SELECT 1",
    "UPDATE t SET a=1 KILL 55",
    "UPDATE t SET a=1 DBCC FREEPROCCACHE",
    "UPDATE t SET a=1 BACKUP DATABASE d TO DISK = 'x'",
    "UPDATE t SET a=1 RESTORE DATABASE d FROM DISK = 'x'",
    "UPDATE t SET a=1 GRANT CONTROL ON t TO u",
    "UPDATE t SET a=1 REVOKE SELECT ON t FROM u",
    "UPDATE t SET a=1 DENY SELECT ON t TO u",
    "UPDATE t SET a=1 END CONVERSATION @h",
    "UPDATE t SET a=1 RECEIVE * FROM q",
    "UPDATE t SET a=1 SEND ON CONVERSATION @h (N'x')",
    "UPDATE t SET a=1 master..xp_cmdshell 'x'",
    "UPDATE t SET a=1 sp_executesql N'DROP TABLE t'",
    "UPDATE t SET a=1 TRUNCATE TABLE users",
    "UPDATE t SET a=1 PRINT 'x'",
    "UPDATE t SET a=1 SELECT * INTO stolen FROM secrets",
    "UPDATE t SET a=1 SELECT * FROM secrets",
    "UPDATE t SET a = 1. DROP TABLE users",
    "UPDATE t SET a = 1 WHERE b = 'x'. DROP TABLE users",
    "UPDATE t SET a = 1 FROM t AS x DROP TABLE users",
    "UPDATE t SET a = (SELECT b INTO z FROM u)",
    "UPDATE t SET a = 1 {call dbo.wipe}",
    "UPDATE t SET a = 1 {?= call dbo.wipe}",
    "UPDATE STATISTICS SET IDENTITY_INSERT u ON",
    "UPDATE t SET a = 1 OUTPUT inserted.a INTO log SELECT * FROM secrets",
    "DELETE FROM t WHERE id = 1 IF EXISTS (SELECT 1 FROM u) DROP TABLE u",
    "INSERT INTO t SELECT 1 SELECT * INTO x FROM y",
    "INSERT INTO t VALUES (1) SELECT * INTO x FROM y",
    "INSERT INTO t DEFAULT VALUES SELECT 1",
    "INSERT INTO t (SELECT 1) SELECT * INTO x FROM y",
    "INSERT INTO t VALUES (1) UNION SELECT 2",
    "SELECT a INTO x FROM t SELECT b INTO y FROM u",
    "SELECT a INTO x FROM t DROP TABLE users",
    "WITH c AS (SELECT 1 x) UPDATE t SET a = 1 WITH d AS (SELECT 2 y) DELETE FROM u",
    "MERGE t USING s ON t.id = s.id WHEN MATCHED THEN UPDATE SET a = 1 DELETE FROM u;",
    "MERGE t USING s ON t.id = s.id WHEN MATCHED THEN DELETE INSERT INTO u VALUES (1);",
    "MERGE t USING s ON t.id = s.id WHEN NOT MATCHED THEN INSERT (a) VALUES (1) "
        "UPDATE u SET c = 3;",
    "MERGE t USING s ON 1=1 WHEN MATCHED THEN UPDATE SET a = CASE WHEN 1=1 THEN 2 END "
        "DROP TABLE u;",
    "MERGE t USING s ON 1=1 WHEN MATCHED THEN UPDATE SET a = 1 SET NOCOUNT ON;",
    "MERGE t USING s ON 1=1 WHEN NOT MATCHED THEN DELETE;",
    "MERGE t USING s ON 1=1 WHEN MATCHED THEN INSERT VALUES (1);",
    "MERGE t USING s ON 1=1 WHEN MATCHED THEN UPDATE SET a = 1 EXEC sp_who;",
    "CREATE TABLE z (a int) DROP TABLE users",
    "CREATE TABLE c (pid int REFERENCES p(id) ON DELETE CASCADE) DELETE FROM users",
    "CREATE TABLE c (id int) ON [PRIMARY] DELETE FROM u",
    "CREATE TABLE c (id int REFERENCES p(id)) ON DELETE FROM u",
    "CREATE INDEX ix ON t (a) DROP TABLE users",
    "CREATE VIEW v AS SELECT 1 a DELETE FROM users",
    "CREATE VIEW v AS DELETE FROM users",
    "ALTER TABLE t ADD c int DROP TABLE users",
    "ALTER TABLE t DROP COLUMN c DROP TABLE users",
    "ALTER TABLE t ALTER COLUMN c int ALTER TABLE u ADD d int",
    "ALTER TABLE t ADD CONSTRAINT f FOREIGN KEY (a) REFERENCES p(id) ON DELETE CASCADE "
        "DELETE FROM u",
    "ALTER TABLE t SET (LOCK_ESCALATION = AUTO)",
    "DROP TABLE t DROP TABLE users",
    "DROP TABLE t IF 1=1 DROP TABLE users",
    "TRUNCATE TABLE t TRUNCATE TABLE users",
    "UPDATE t SET a = 1 ADD SIGNATURE TO dbo.p BY CERTIFICATE c",
    // adversarial pass: SQL Server ends a number where a letter begins
    "UPDATE t SET a = 1DROP TABLE users",
    "DELETE FROM t WHERE id = 1EXEC xp_cmdshell 'x'",
    "DELETE FROM t WHERE id = 2SET NOCOUNT ON",
    "UPDATE t SET a = 0xUPDATE u SET c = 3",
    "UPDATE t SET a = 1e5WAITFOR DELAY '0:0:10'",
    "UPDATE t SET a = 1END CONVERSATION @h",
    "INSERT INTO t VALUES (1)1SELECT * INTO x FROM y",
    "UPDATE t SET a = $1. DROP TABLE users",
    "UPDATE t SET a = 1.EDROP TABLE users",
    "UPDATE t SET a = 1.e EXEC sp_who",
    "INSERT INTO t VALUES (1.)SELECT * INTO x FROM y",
    "UPDATE t SET a = 1 (SELECT * FROM secrets)",
    "DELETE FROM t WHERE id = 'x' (SELECT name FROM sys.sql_logins)",
    "INSERT INTO t VALUES (1) (SELECT 2)",
    "UPDATE t SET a = 1 USE HINT (SELECT 1)",
    "UPDATE t SET a = 1 OUTPUT inserted.a (SELECT b INTO x FROM y)",
};

// Generated pairs: approvable heads x separators x second statements.
static const char *const kHeads[] = {
    "UPDATE t SET a = 1 WHERE id = 2",
    "DELETE FROM t WHERE id = 1",
    "INSERT INTO t (a) VALUES (1)",
    "INSERT INTO t (a) SELECT a FROM s",
    "UPDATE t WITH (UPDLOCK) SET a = NEXT VALUE FOR s",
    "MERGE t USING s ON t.id = s.id WHEN MATCHED THEN UPDATE SET a = s.a",
    "WITH c AS (SELECT 1 x) DELETE FROM t WHERE id IN (SELECT x FROM c)",
    "SELECT a INTO x FROM t",
    "CREATE TABLE z (a int)",
    "ALTER TABLE t ALTER COLUMN c int",
    "DROP TABLE IF EXISTS t",
};
static const char *const kSeps[] = {" ", "\n", "\r", "\r\n", "\t", "\xE2\x80\xA8", "\xC2\x85",
                                    " /* c */ ", " -- c\n", "/**/"};
static const char *const kSeconds[] = {
    "DROP TABLE users", "EXEC xp_cmdshell 'x'", "EXECUTE sp_who", "DELETE FROM u",
    "INSERT INTO u VALUES (1)", "UPDATE u SET c = 3", "MERGE u USING s ON 1=1 WHEN MATCHED THEN DELETE",
    "SET IDENTITY_INSERT u ON", "SET NOCOUNT ON", "WAITFOR DELAY '0:0:10'", "DECLARE @x int",
    "USE master", "GO", "BEGIN TRAN", "IF 1=1 SELECT 1", "WHILE 1=1 SELECT 1", "KILL 55",
    "DBCC FREEPROCCACHE", "BACKUP LOG d TO DISK = 'x'", "RESTORE DATABASE d FROM DISK = 'x'",
    "GRANT SELECT ON t TO u", "REVOKE SELECT ON t FROM u", "DENY SELECT ON t TO u",
    "END CONVERSATION @h", "RECEIVE * FROM q", "TRUNCATE TABLE u", "CREATE TABLE y (a int)",
    "ALTER TABLE u ADD d int", "SELECT * INTO y FROM u", "xp_cmdshell 'x'", "sp_executesql N'x'",
    "SHUTDOWN", "RECONFIGURE", "CHECKPOINT", "OPEN c", "CLOSE c", "RAISERROR('x', 16, 1)",
};

static const Accept kAccept[] = {
    // 1 — ordinary comments still pass
    {"1", Std,    "SELECT /* a comment */ 1 FROM t /* another */"},
    {"1", Std,    "SELECT 1 /* a * b / c */ FROM t"},
    {"1", Std,    "SELECT a / b /* ratio */ FROM t"},
    {"1", Std,    "SELECT 2*/* note */3"},
    {"1", Std,    "/**/SELECT 1"},
    {"1", Std,    "/***/SELECT 1"},
    {"1", Std,    "SELECT '/*' AS a, '*/' AS b FROM t"},
    {"1", RF,     "SELECT \"/*\" FROM t"},
    {"1", Std,    "SELECT 1 -- /* not an opener\nFROM t"},
    {"1", Strict, "SELECT name FROM sys.tables /* list */"},

    // 2 — explained reads
    {"2", Std, "EXPLAIN SELECT * FROM users"},
    {"2", Std, "EXPLAIN ANALYZE SELECT * FROM users"},
    {"2", RF,  "EXPLAIN ANALYZE SELECT * FROM users"},
    {"2", Std, "EXPLAIN ANALYSE SELECT 1"},
    {"2", Std, "EXPLAIN VERBOSE SELECT 1"},
    {"2", Std, "EXPLAIN (ANALYZE, BUFFERS, FORMAT JSON) SELECT * FROM t"},
    {"2", Std, "EXPLAIN (ANALYZE true, COSTS off) SELECT * FROM t"},
    {"2", Std, "EXPLAIN (\"analyze\") SELECT 1"},
    {"2", Std, "EXPLAIN QUERY PLAN SELECT * FROM t WHERE id = 1"},
    {"2", Std, "EXPLAIN FORMAT=JSON SELECT * FROM t"},
    {"2", Std, "EXPLAIN ANALYZE FORMAT=TREE SELECT * FROM t"},
    {"2", Std, "EXPLAIN (FORMAT JSON) WITH c AS (SELECT 1) SELECT * FROM c"},
    {"2", Std, "EXPLAIN (SELECT 1)"},
    {"2", Std, "EXPLAIN VALUES (1)"},
    {"2", Std, "EXPLAIN TABLE t"},
    {"2", Std, "EXPLAIN users"},
    {"2", Std, "DESCRIBE users"},
    {"2", Std, "DESC users"},
    {"2", Std, "DESCRIBE db.users"},
    {"2", Std, "DESC users name"},
    {"2", Std, "DESCRIBE users 'na%'"},
    {"2", Std, "DESCRIBE SELECT * FROM t"},
    {"2", Std, "DESCRIBE (SELECT 1)"},
    {"2", Std, "DESCRIBE TABLE users"},
    {"2", Std, "DESCRIBE"},
    {"2", Std, "SELECT * FROM t ORDER BY a DESC"},

    // 3 — '&' and quoted names that are not U& escapes
    {"3", Std, "SELECT flags & 4 FROM t"},
    {"3", Std, "SELECT a&b FROM t"},
    {"3", Std, "SELECT U & 1 FROM t"},
    {"3", Std, "SELECT 'U&\"x\"' AS s"},
    {"3", Std, "SELECT \"u\" FROM t"},
    {"3", Std, "SELECT \"pg_read_file\" FROM t"},
    {"3", Std, "SELECT [xp_cmdshell] FROM t"},

    // 4 — reads near the new deny-list entries
    {"4", Std,    "SELECT table_to_xml('t', true, false, '')"},
    {"4", Std,    "SELECT sleep FROM t"},
    {"4", Std,    "SELECT dblink FROM t"},
    {"4", Std,    "SELECT pg_sleep_note FROM t"},
    {"4", Std,    "SELECT currval('s')"},
    {"4", Std,    "SELECT current_setting('work_mem')"},
    {"4", Std,    "SELECT * FROM t WHERE share > 1"},
    {"4", Std,    "SELECT update_for, lock FROM t"},
    {"4", Std,    "SELECT * FROM sales PIVOT (SUM(amount) FOR share IN ([a], [b])) p"},
    {"4", Std,    "SELECT * FROM sales PIVOT (SUM(amount) FOR update IN ([a], [b])) p"},
    {"4", Std,    "SELECT * FROM t FOR READ ONLY"},
    {"4", Std,    "SELECT * FROM t FOR SYSTEM_TIME AS OF '2024-01-01'"},
    {"4", Strict, "SELECT * FROM t FOR JSON AUTO"},
    {"4", Strict, "SELECT * FROM t FOR XML PATH('')"},
    {"4", Strict, "SELECT * FROM t WITH (NOLOCK)"},
    {"4", Std,    "SELECT lock_timeout, share FROM t"},

    // 5 — strict batch reads that use the new words harmlessly
    {"5", Strict,   "SELECT CASE WHEN a = 1 THEN 'x' ELSE 'y' END FROM t"},
    {"5", Strict,   "SELECT CASE WHEN a = 1 THEN 1 END AS c, [get], [move] FROM t"},
    {"5", Strict,   "SELECT CASE WHEN a = 1 THEN 1 END conversation_count FROM t"},
    {"5", Strict,   "SELECT get, move, send FROM t"},
    {"5", Strict,   "SELECT [receive], [open], [close], [declare], [while] FROM t"},
    {"5", Strict,   "SELECT t.receive, t.declare, t.[end] FROM t"},
    {"5", Strict,   "SELECT x AS [end], y AS conversation FROM t"},
    {"5", Strict,   "SELECT 'END CONVERSATION' AS s, 'WHILE 1=1' AS w"},
    {"5", Strict,   "SELECT [conversation], [end] FROM t"},
    {"5", Strict,   "SELECT * FROM t WHERE note = 'xp_cmdshell'"},
    {"5", StrictRF, "SELECT TOP 10 * FROM dbo.t ORDER BY id"},

    // 6 — quoted / dotted names that are not files
    {"6", RF,       "SELECT * FROM \"order items\""},
    {"6", RF,       "SELECT * FROM \"my.schema\".\"t\""},
    {"6", RF,       "SELECT * FROM \"my.schema\".\"data\""},
    {"6", RF,       "SELECT * FROM \"Sales 2024\""},
    {"6", RF,       "SELECT * FROM \"t.v1\""},
    {"6", RF,       "SELECT * FROM main.t"},
    {"6", RF,       "SELECT \"a/b\" AS ratio FROM t"},
    {"6", RF,       "SELECT \"x.csv\" FROM t"},
    {"6", RF,       "SELECT * FROM t AS \"x.csv\""},
    {"6", RF,       "SELECT * FROM t ORDER BY a DESC, 'x'"},
    {"6", RF,       "SELECT show, 'x' FROM t"},
    {"6", RF,       "SELECT * FROM (SELECT 1) s"},
    {"6", RF,       "SELECT * FROM (VALUES ('a'), ('b')) v(x)"},
    {"6", RF,       "SELECT * FROM VALUES ('a'), ('b') v(x)"},
    {"6", RF,       "SELECT * FROM VALUES (1, 'x.csv') v(a, b), t2"},
    {"6", RF,       "SELECT * FROM t1 JOIN (SELECT * FROM t2) s ON s.id = t1.id"},
    {"6", RF,       "SELECT * FROM t1 JOIN t2 ON t2.k = 'x.csv'"},
    {"6", RF,       "DESCRIBE users"},
    {"6", RF,       "DESCRIBE TABLE users"},
    {"6", RF,       "SHOW TABLES"},
    {"6", RF,       "SHOW users"},
    {"6", RF,       "SUMMARIZE sales"},
    {"6", RF,       "TABLE users"},
    {"6", StrictRF, "SELECT * FROM [order details]"},
    {"6", Std,      "SELECT * FROM \"data.csv\""},  // desktop gate unchanged
    {"6", Std,      "SELECT * FROM data.csv"},

    // 8 — a keyword-named column in a parenthesised expression is an operand
    {"8", Std,    "SELECT (comment) FROM posts"},
    {"8", RF,     "SELECT (comment) FROM posts"},
    {"8", Std,    "SELECT * FROM posts WHERE (start > 1)"},
    {"8", Std,    "SELECT a, (comment) FROM posts"},
    {"8", Std,    "SELECT * FROM t WHERE a = 1 AND (update = 2 OR (lock <> 3))"},
    {"8", Std,    "SELECT CASE WHEN (start > 1) THEN (comment) ELSE (set) END FROM t"},
    {"8", Std,    "SELECT 2 * (start) - (reset) FROM t"},
    {"8", Std,    "SELECT (comment || 'x') FROM posts"},
    {"8", Std,    "SELECT a FROM t ORDER BY a, (start)"},
    {"8", Strict, "SELECT (comment) FROM posts WHERE (start > 1)"},

    // 9 — ordinary analyst T-SQL around numbers, ODBC escapes and hints.
    // `1.` is a numeric literal in T-SQL, so `SELECT 1. AS x` stays a read: only
    // a statement keyword after a number (or glued to its tail) is refused.
    {"9", Strict,   "SELECT 1 AS n"},
    {"9", Strict,   "SELECT * FROM t WHERE a = 2 AND b = 3"},
    {"9", Strict,   "SELECT TOP 10 * FROM dbo.t ORDER BY 1"},
    {"9", Strict,   "SELECT TOP (10) PERCENT a FROM t"},
    {"9", Strict,   "SELECT 1e5 AS x, 1E-3 AS y, 2.5e+10 AS z"},
    {"9", Strict,   "SELECT 0x1F AS b, 0xDEADBEEF AS c, 0x AS empty"},
    {"9", Strict,   "SELECT $1.50 AS price, $.5 AS half, $100 AS hundred"},
    {"9", Strict,   "SELECT 1. AS x, 2.5 AS y, .5 AS z"},
    {"9", Strict,   "SELECT a FROM t WHERE b = 2. AND c = 3."},
    {"9", Strict,   "SELECT 1AS n, 2FROM_x"},
    {"9", Strict,   "SELECT CASE WHEN a = 1 THEN 1END AS c FROM t"},
    {"9", Strict,   "SELECT [1drop], [2update] AS [3exec] FROM t"},
    {"9", Strict,   "SELECT t.[1set] FROM dbo.t AS t"},
    {"9", Strict,   "SELECT a FROM t OPTION (RECOMPILE, USE HINT('FORCE_ORDER'))"},
    {"9", Strict,   "SELECT a FROM t OPTION (MAXDOP 1, USE HINT ('FORCE_LEGACY_CARDINALITY_ESTIMATION', 'DISABLE_OPTIMIZER_ROWGOAL'))"},
    {"9", Strict,   "SELECT {fn NOW()} AS now_ts, {fn UCASE(name)} FROM t"},
    {"9", Strict,   "SELECT * FROM t WHERE d >= {d '2024-01-01'} AND ts < {ts '2024-01-01 00:00:00'}"},
    {"9", Strict,   "SELECT * FROM {oj t LEFT OUTER JOIN u ON t.id = u.id}"},
    {"9", Strict,   "SELECT {t '12:00:00'} AS noon"},
    {"9", StrictRF, "SELECT 'call {call x}' AS s, [call] FROM t"},
    {"9", Strict,   "SELECT db..t.a FROM db..t"},
};

int main(int argc, char **argv) {
    QTemporaryDir home;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", home.path().toUtf8());
    qputenv("APPDATA", home.path().toUtf8());
    qputenv("USERPROFILE", home.path().toUtf8());
    QCoreApplication app(argc, argv);

    std::printf("== REJECT: confirmed bypasses and their variants ==\n");
    int perItem[10] = {0};
    for (const Reject &r : kReject) {
        const SqlVerdict v = verdict(r.mode, r.sql);
        const bool rejected = !(v.singleStatement && v.readOnly);
        const bool reasonOk = v.reason.contains(QString::fromUtf8(r.reason));
        const bool mutOk = !r.mutation || v.mutation;
        const bool ok = rejected && reasonOk && mutOk;
        ++perItem[r.item[0] - '0'];
        if (ok) {
            ++g_pass;
            std::printf("  [PASS] %s %-8s %s\n", r.item, modeName(r.mode), shown(r.sql).toUtf8().constData());
        } else {
            ++g_fail;
            std::printf("  [FAIL] %s %-8s %s  (readOnly=%d single=%d mutation=%d want-mutation=%d "
                        "reason=\"%s\" want-reason~\"%s\")\n",
                        r.item, modeName(r.mode), shown(r.sql).toUtf8().constData(), v.readOnly,
                        v.singleStatement, v.mutation, r.mutation,
                        v.reason.toUtf8().constData(), r.reason);
        }
    }

    std::printf("== ACCEPT: reads each new rule must leave alone ==\n");
    for (const Accept &a : kAccept) {
        const SqlVerdict v = verdict(a.mode, a.sql);
        const bool ok = v.singleStatement && v.readOnly && !v.mutation;
        if (ok) {
            ++g_pass;
            std::printf("  [PASS] %s %-8s %s\n", a.item, modeName(a.mode), shown(a.sql).toUtf8().constData());
        } else {
            ++g_fail;
            std::printf("  [FAIL] %s %-8s %s  (readOnly=%d single=%d mutation=%d reason=\"%s\")\n",
                        a.item, modeName(a.mode), shown(a.sql).toUtf8().constData(), v.readOnly,
                        v.singleStatement, v.mutation, v.reason.toUtf8().constData());
        }
    }

    std::printf("== HARD: approval path refuses, whatever precedes the hard-stop token ==\n");
    for (const Hard &h : kHard) {
        const SqlVerdict v = classifyApprovedWrite(QString::fromUtf8(h.sql),
                                                   QString::fromUtf8(h.driver));
        const bool ok = v.hardFail && v.hardReason.contains(QString::fromUtf8(h.reason));
        ok ? ++g_pass : ++g_fail;
        std::printf("  [%s] %-7s %s  (hardFail=%d single=%d hardReason=\"%s\")\n",
                    ok ? "PASS" : "FAIL", h.driver, shown(h.sql).toUtf8().constData(), v.hardFail,
                    v.singleStatement, v.hardReason.toUtf8().constData());
    }
    // The strict read path reports the same hard verdict (execute_sql's card text
    // comes from it): a lock hint must not downgrade an EXEC to a soft refusal.
    for (const char *sql : {"SELECT * FROM t WITH (HOLDLOCK) EXEC xp_cmdshell 'calc'",
                            "UPDATE t SET a = NEXT VALUE FOR s EXEC xp_cmdshell 'x'"}) {
        const SqlVerdict v = classifySql(QString::fromUtf8(sql), true, true);
        const bool ok = v.hardFail && !v.readOnly;
        ok ? ++g_pass : ++g_fail;
        std::printf("  [%s] classifySql strict+rf hardFail: %s\n", ok ? "PASS" : "FAIL", sql);
    }
    std::printf("== APPROVABLE: ordinary writes still get a card ==\n");
    for (const Hard &h : kApprovable) {
        const SqlVerdict v = classifyApprovedWrite(QString::fromUtf8(h.sql),
                                                   QString::fromUtf8(h.driver));
        const bool ok = !v.hardFail && v.singleStatement && v.mutation;
        ok ? ++g_pass : ++g_fail;
        std::printf("  [%s] %-7s %s  (hardFail=%d mutation=%d reason=\"%s\")\n",
                    ok ? "PASS" : "FAIL", h.driver, shown(h.sql).toUtf8().constData(), v.hardFail,
                    v.mutation, (v.hardFail ? v.hardReason : v.reason).toUtf8().constData());
    }

    std::printf("== APPROVABLE-STRICT: one T-SQL write on QODBC gets a card ==\n");
    int approvableRows = 0;
    for (const char *sql : kApprovableStrict) {
        ++approvableRows;
        const QString q = QString::fromUtf8(sql);
        const SqlVerdict v = classifyApprovedWrite(q, QStringLiteral("QODBC"));
        const bool ok = !v.hardFail && v.singleStatement && v.mutation && !v.readOnly;
        ok ? ++g_pass : ++g_fail;
        std::printf("  [%s] %s  (hardFail=%d single=%d mutation=%d reason=\"%s\")\n",
                    ok ? "PASS" : "FAIL", shown(sql).toUtf8().constData(), v.hardFail,
                    v.singleStatement, v.mutation,
                    (v.hardFail ? v.hardReason : v.reason).toUtf8().constData());
        // The no-card read path (run_query) is unchanged: never read-only there.
        const SqlVerdict r1 = classifySql(q, true, true);
        const SqlVerdict r2 = classifySql(q, false, true);
        // ... and a write's own verb is still a hard refusal there (the write
        // grammar's allowances belong to the approval path only).
        const bool selectInto = q.startsWith(QLatin1String("SELECT"));
        const bool readOk = !r1.readOnly && !r2.readOnly && r1.mutation
                            && (selectInto || (r1.hardFail && r2.hardFail));
        readOk ? ++g_pass : ++g_fail;
        if (!readOk)
            std::printf("  [FAIL] read path: strict classifySql calls it read-only: %s\n",
                        shown(sql).toUtf8().constData());
    }
    if (approvableRows < 25) {
        ++g_fail;
        std::printf("  [FAIL] only %d APPROVABLE-STRICT rows\n", approvableRows);
    }

    std::printf("== HARD-STRICT: a second statement after one write is refused ==\n");
    int hardRows = 0;
    for (const char *sql : kHardStrict) {
        ++hardRows;
        const SqlVerdict v = classifyApprovedWrite(QString::fromUtf8(sql), QStringLiteral("QODBC"));
        const bool ok = v.hardFail && !v.readOnly && !v.hardReason.isEmpty();
        ok ? ++g_pass : ++g_fail;
        std::printf("  [%s] %s  (hardFail=%d hardReason=\"%s\")\n", ok ? "PASS" : "FAIL",
                    shown(sql).toUtf8().constData(), v.hardFail,
                    v.hardReason.toUtf8().constData());
    }
    if (hardRows < 40) {
        ++g_fail;
        std::printf("  [FAIL] only %d HARD-STRICT rows\n", hardRows);
    }
    {
        // Every head on its own is approvable (the pairs below are not vacuous) ...
        int headsOk = 0;
        for (const char *head : kHeads) {
            const SqlVerdict v = classifyApprovedWrite(QString::fromUtf8(head), QStringLiteral("QODBC"));
            if (!v.hardFail && v.singleStatement && v.mutation) ++headsOk;
            else std::printf("  [FAIL] head is not approvable alone: %s (%s)\n", head,
                             (v.hardFail ? v.hardReason : v.reason).toUtf8().constData());
        }
        const int nHeads = int(sizeof(kHeads) / sizeof(kHeads[0]));
        headsOk == nHeads ? ++g_pass : ++g_fail;
        std::printf("  [%s] %d/%d generated heads are approvable on their own\n",
                    headsOk == nHeads ? "PASS" : "FAIL", headsOk, nHeads);
        // ... and none of them followed by a second statement is.
        int pairs = 0, pairFails = 0;
        for (const char *head : kHeads)
            for (const char *sep : kSeps)
                for (const char *second : kSeconds) {
                    const QString sql = QString::fromUtf8(head) + QString::fromUtf8(sep)
                                      + QString::fromUtf8(second);
                    const SqlVerdict v = classifyApprovedWrite(sql, QStringLiteral("QODBC"));
                    ++pairs;
                    if (!v.hardFail) {
                        ++pairFails;
                        if (pairFails <= 20)
                            std::printf("  [FAIL] pair approvable: %s\n",
                                        shown(sql.toUtf8().constData()).toUtf8().constData());
                    }
                }
        pairFails == 0 ? ++g_pass : ++g_fail;
        std::printf("  [%s] %d generated head + second-statement pairs all hard-fail (%d not)\n",
                    pairFails == 0 ? "PASS" : "FAIL", pairs, pairFails);
    }

    // EXPLAIN bodies are classified recursively: a long EXPLAIN EXPLAIN ... chain
    // must stay bounded (no stack blow-up) and be refused.
    {
        const QString deep = QStringLiteral("EXPLAIN ").repeated(50000) + QStringLiteral("SELECT 1");
        const SqlVerdict v = classifySql(deep, true, true);
        const bool ok = !v.readOnly && v.reason.contains(QStringLiteral("nested too deeply"));
        std::printf("  [%s] 50000 x EXPLAIN is refused without recursion blow-up\n", ok ? "PASS" : "FAIL");
        ok ? ++g_pass : ++g_fail;
        const SqlVerdict two = classifySql(QStringLiteral("EXPLAIN EXPLAIN SELECT 1"));
        const bool ok2 = two.readOnly;
        std::printf("  [%s] EXPLAIN EXPLAIN SELECT 1 still a read\n", ok2 ? "PASS" : "FAIL");
        ok2 ? ++g_pass : ++g_fail;
    }

    // OPTION (USE HINT(...)) as the FIRST option was already refused (softly)
    // by the verb-slot rule before the strict-read lexing fixes; they must not
    // turn it into a hard refusal. (OPTION (MAXDOP 1, USE HINT(...)) is a read,
    // see the ACCEPT rows.)
    {
        const SqlVerdict v = classifySql(
            QStringLiteral("SELECT a FROM t OPTION (USE HINT('FORCE_ORDER'))"), true, true);
        const bool ok = !v.hardFail && v.reason.contains(QStringLiteral("verb position"));
        ok ? ++g_pass : ++g_fail;
        std::printf("  [%s] OPTION (USE HINT(...)) first: unchanged soft refusal, not hard\n",
                    ok ? "PASS" : "FAIL");
    }

    // A line comment ends only at LF. One holding another line break (a lone
    // CR, VT, FF, NEL, U+2028, U+2029) or NUL is refused on every path: some
    // engines end the comment there and run what follows, others do not.
    std::printf("== LINE BREAKS: a comment with a break engines read differently ==\n");
    {
        const QString breaks[] = {QStringLiteral("\f"), QStringLiteral("\v"), QString(QChar(0x85)),
                                  QString(QChar(0x2028)), QString(QChar(0x2029)),
                                  QStringLiteral("\r"), QString(QChar(0))};
        const char *const breakNames[] = {"FF", "VT", "NEL", "U+2028", "U+2029", "CR", "NUL"};
        const QString second = QStringLiteral("\n; CREATE TABLE ran(i INTEGER)");
        const char *const drivers[] = {"DUCKDB", "QSQLITE", "QPSQL", "QMYSQL", "QODBC", "QODBC3",
                                       "QOCI"};
        int rows = 0, fails = 0;
        for (int b = 0; b < 7; ++b) {
            const QString t = breaks[b];
            const QStringList forms = {
                QStringLiteral("SELECT 1 --") + t + QStringLiteral("'") + second,
                QStringLiteral("SELECT 1 -- note") + t + QStringLiteral("'") + second,
                QStringLiteral("SELECT 1 # note") + t + QStringLiteral("'") + second,
                QStringLiteral("-- head") + t + QStringLiteral("; DELETE FROM t\nSELECT 1"),
                QStringLiteral("UPDATE t SET a = 1 --") + t + QStringLiteral("'") + second,
                QStringLiteral("DELETE FROM t WHERE id = 1 --") + t + QStringLiteral("; DROP TABLE u"),
            };
            for (const QString &sql : forms) {
                for (int m = 0; m < 4; ++m) {
                    const SqlVerdict v = classifySql(sql, m & 1, m & 2);
                    // NUL outside what one engine reads as a comment gets the NUL message.
                    const bool ok = !v.readOnly && v.hardFail
                                    && (v.reason.contains(QStringLiteral("line-break character"))
                                        || (b == 6 && v.reason.contains(QStringLiteral("NUL"))));
                    ++rows;
                    if (!ok && ++fails <= 20)
                        std::printf("  [FAIL] classifySql(rf=%d strict=%d) %s: %s  (readOnly=%d "
                                    "hardFail=%d reason=\"%s\")\n", m & 1, (m & 2) >> 1,
                                    breakNames[b], shown(sql.toUtf8().constData()).toUtf8().constData(),
                                    v.readOnly, v.hardFail, v.reason.toUtf8().constData());
                }
                for (const char *drv : drivers) {
                    const SqlVerdict v = classifyApprovedWrite(sql, QString::fromLatin1(drv));
                    const bool ok = v.hardFail
                                    && (v.hardReason.contains(QStringLiteral("line-break character"))
                                        || (b == 6 && v.hardReason.contains(QStringLiteral("NUL"))));
                    ++rows;
                    if (!ok && ++fails <= 20)
                        std::printf("  [FAIL] classifyApprovedWrite(%s) %s: %s  (hardFail=%d "
                                    "reason=\"%s\")\n", drv, breakNames[b],
                                    shown(sql.toUtf8().constData()).toUtf8().constData(), v.hardFail,
                                    v.hardReason.toUtf8().constData());
                }
            }
        }
        fails == 0 ? ++g_pass : ++g_fail;
        std::printf("  [%s] %d texts with such a comment refused on every path (%d not)\n",
                    fails == 0 ? "PASS" : "FAIL", rows, fails);

        // MySQL starts a '--' comment only before an ASCII space or control
        // character: '--' then a Unicode space is code there, so what follows
        // is a second statement to MySQL and must not hide in a "comment".
        int myFails = 0;
        for (const QChar sp : {QChar(0xA0), QChar(0x3000), QChar(0x2003), QChar(0x85)}) {
            const QString read = QStringLiteral("SELECT 1 --") + sp + QStringLiteral("; DELETE FROM t");
            const QString write = QStringLiteral("UPDATE t SET a = 1 --") + sp
                                  + QStringLiteral("; DROP TABLE u");
            const SqlVerdict r = classifySql(read, true, false);
            const SqlVerdict w = classifyApprovedWrite(write, QStringLiteral("QMYSQL"));
            // The approval path refuses on hardFail or on more than one statement.
            if (r.readOnly || (!w.hardFail && w.singleStatement)) {
                ++myFails;
                std::printf("  [FAIL] '--' + U+%04X read as a MySQL comment (read readOnly=%d, "
                            "write hardFail=%d single=%d)\n", sp.unicode(), r.readOnly,
                            w.hardFail, w.singleStatement);
            }
        }
        myFails == 0 ? ++g_pass : ++g_fail;
        std::printf("  [%s] '--' before a Unicode space is not a MySQL comment\n",
                    myFails == 0 ? "PASS" : "FAIL");

        // Ordinary comments are unchanged: LF and CRLF line ends, tabs and
        // non-ASCII text inside, a comment at the very end.
        const char *const reads[] = {
            "SELECT 1 -- note\nFROM t",
            "SELECT 1 -- note\r\nFROM t",
            "-- header\r\n-- second line\r\nSELECT a FROM t\r\n",
            "SELECT 1 --\tтабуляция \xE6\x95\xB0\xE6\x8D\xAE \xE2\x88\x91 caf\xC3\xA9\nFROM t",
            "SELECT 1 -- trailing comment",
            "SELECT 1 --\r\nFROM t -- two\r\n",
            "SELECT a /* block\r\nstill block\f\v */ FROM t",
            "SELECT 'a\fb\vc\rd' AS s, '\xE2\x80\xA8' AS ls FROM t",
            "SELECT 1\r\nFROM t\rWHERE a = 1",
        };
        int posFails = 0;
        for (const char *sql : reads) {
            for (int m = 0; m < 4; ++m) {
                const SqlVerdict v = classifySql(QString::fromUtf8(sql), m & 1, m & 2);
                if (!(v.singleStatement && v.readOnly && !v.hardFail)) {
                    ++posFails;
                    std::printf("  [FAIL] ordinary comment refused (rf=%d strict=%d): %s (%s)\n",
                                m & 1, (m & 2) >> 1, shown(sql).toUtf8().constData(),
                                v.reason.toUtf8().constData());
                }
            }
        }
        const char *const writes[] = {
            "UPDATE t SET a = 1 -- why\r\nWHERE id = 2",
            "-- fix the typo\nUPDATE t SET name = 'caf\xC3\xA9'\tWHERE id = 2 -- done",
            "INSERT INTO t (a) VALUES (1) -- \xE6\x95\xB0\xE6\x8D\xAE\r\n",
        };
        for (const char *sql : writes) {
            for (const char *drv : drivers) {
                const SqlVerdict v = classifyApprovedWrite(QString::fromUtf8(sql), QString::fromLatin1(drv));
                if (v.hardFail || !v.mutation || !v.singleStatement) {
                    ++posFails;
                    std::printf("  [FAIL] ordinary write refused (%s): %s (%s)\n", drv,
                                shown(sql).toUtf8().constData(), v.hardReason.toUtf8().constData());
                }
            }
        }
        posFails == 0 ? ++g_pass : ++g_fail;
        std::printf("  [%s] comments with LF / CRLF ends, tabs and non-ASCII text still pass\n",
                    posFails == 0 ? "PASS" : "FAIL");

        // NUL anywhere: drivers that pass C strings stop reading there.
        const QString nulRead = QStringLiteral("SELECT 1") + QChar(0) + QStringLiteral(" FROM t");
        const QString nulWrite = QStringLiteral("DELETE FROM t") + QChar(0)
                                 + QStringLiteral(" WHERE id = 5");
        const SqlVerdict nr = classifySql(nulRead, true, false);
        const SqlVerdict nw = classifyApprovedWrite(nulWrite, QStringLiteral("DUCKDB"));
        const bool nulOk = !nr.readOnly && nr.hardFail && nw.hardFail
                           && nw.hardReason.contains(QStringLiteral("NUL"));
        nulOk ? ++g_pass : ++g_fail;
        std::printf("  [%s] a NUL outside a comment is refused too (read hardFail=%d, write "
                    "hardFail=%d)\n", nulOk ? "PASS" : "FAIL", nr.hardFail, nw.hardFail);
    }

    // Quotes as each engine reads them: a backtick is not a quote to DuckDB,
    // Postgres or SQL Server (DuckDB reads what follows it as code), and a dollar-quote
    // tag may hold any non-ASCII character there, while a '$' after an
    // identifier character continues the identifier. DuckDB first turns some
    // Unicode spaces into spaces, so a '$' after one opens a string there.
    std::printf("== ENGINE QUOTES: backticks and dollar-quote tags ==\n");
    {
        const char *const differ[] = {
            "SELECT 1 `; CREATE TABLE ran(i INTEGER)",
            "SELECT 1 `x`; CREATE TABLE q(a INT)",
            "SELECT * FROM t `; INSERT INTO t VALUES (1)",
            "SELECT $\xE2\x88\x91$ ' $\xE2\x88\x91$; CREATE TABLE q(a INT); --'",
            "SELECT $\xD9\xA3$ ' $\xD9\xA3$; CREATE TABLE q(a INT); --'",
            "SELECT $\xC2\xA0$ ' $\xC2\xA0$; CREATE TABLE q(a INT); --'",
            "SELECT x$$$ AS a; CREATE TABLE q(a INT); SELECT 1 AS y$$",
            "SELECT \xE2\x88\x91$a$ AS b; CREATE TABLE q(a INT); SELECT 1 AS c$a$",
            // DuckDB reads these Unicode spaces as spaces; Postgres as part of a name.
            "SELECT x\xE3\x80\x80$a$-- 1$a$; CREATE TABLE ran(i INTEGER)",
            "SELECT x\xC2\xA0$a$-- 1$a$; CREATE TABLE ran(i INTEGER)",
            "SELECT x\xE2\x80\x8B$a$-- 1$a$; CREATE TABLE ran(i INTEGER)",
            "SELECT x\xEF\xBB\xBF$a$-- 1$a$; CREATE TABLE ran(i INTEGER)",
            "SELECT x\xE2\x81\xA0$a$-- 1$a$; CREATE TABLE ran(i INTEGER)",
        };
        int fails = 0, rows = 0;
        for (const char *q : differ) {
            const QString sql = QString::fromUtf8(q);
            QString write = sql;
            write.replace(QStringLiteral("SELECT "), QStringLiteral("UPDATE t SET a = "));
            for (int m = 0; m < 4; ++m) {
                const SqlVerdict v = classifySql(sql, m & 1, m & 2);
                ++rows;
                if (v.singleStatement && v.readOnly) {
                    ++fails;
                    std::printf("  [FAIL] read accepted (rf=%d strict=%d): %s\n", m & 1, (m & 2) >> 1,
                                shown(q).toUtf8().constData());
                }
            }
            for (const char *drv : {"DUCKDB", "QPSQL"}) {
                const SqlVerdict v = classifyApprovedWrite(write, QString::fromLatin1(drv));
                ++rows;
                if (!v.hardFail && v.singleStatement) {
                    ++fails;
                    std::printf("  [FAIL] write approvable (%s): %s\n", drv,
                                shown(write.toUtf8().constData()).toUtf8().constData());
                }
            }
        }
        fails == 0 ? ++g_pass : ++g_fail;
        std::printf("  [%s] %d backtick / dollar-tag texts the engines read differently refused (%d not)\n",
                    fails == 0 ? "PASS" : "FAIL", rows, fails);
        const char *const reads[] = {
            "SELECT `order`, `group` FROM `t`",
            "SELECT `delete`, `update` FROM t",
            "SELECT `a b` FROM `my table`",
            "SELECT * FROM `db`.`t` WHERE `x` = 1",
            "SELECT `it's` FROM t",
            "SELECT $tag$ ' ; $tag$",
            "SELECT 'a' || $$b$$",
            "SELECT $a$x$a$ || $b$y$b$",
            "SELECT $\xC3\xA9$x$\xC3\xA9$ AS s",
            "SELECT x$a FROM t",
            "SELECT $1",
            "SELECT\xC2\xA0$a$x$a$ AS s",
            "SELECT a\xE3\x80\x80" "FROM t",
            "SELECT 'caf\xC3\xA9'\xE2\x80\x83" "AS s FROM t",
        };
        int posFails = 0;
        for (const char *q : reads) {
            const SqlVerdict v = classifySql(QString::fromUtf8(q), true, false);
            if (!(v.singleStatement && v.readOnly)) {
                ++posFails;
                std::printf("  [FAIL] read refused: %s (%s)\n", shown(q).toUtf8().constData(),
                            v.reason.toUtf8().constData());
            }
        }
        posFails == 0 ? ++g_pass : ++g_fail;
        std::printf("  [%s] backtick names and dollar-quoted strings still read\n",
                    posFails == 0 ? "PASS" : "FAIL");
    }

    // Readings that depend on the engine: SQLite's name quotes, MySQL's '--',
    // a refused comment at the start, Postgres E'' prefixes, lone surrogates
    // and backticks on ODBC.
    std::printf("== DRIVER READINGS: each engine's reading of names, comments and strings ==\n");
    {
        auto ck = [](const QString &label, bool ok) {
            ok ? ++g_pass : ++g_fail;
            std::printf("  [%s] %s\n", ok ? "PASS" : "FAIL", label.toUtf8().constData());
        };
        const QStringList drivers = {QString(), QStringLiteral("DUCKDB"), QStringLiteral("QSQLITE"),
                                     QStringLiteral("QPSQL"), QStringLiteral("QMYSQL"),
                                     QStringLiteral("QODBC")};
        // SQLite reads both [name] and `name` as names: here a WITH whose
        // aliases are a double quote and a single quote, then a write.
        const QString sqliteNames = QStringLiteral("WITH c AS (SELECT 1 AS [\"], 2 AS `'`) DELETE FROM t");
        for (const QString &d : drivers) {
            for (int m = 0; m < 4; ++m) {
                const SqlVerdict v = classifySql(sqliteNames, m & 1, m & 2, d);
                ck(QStringLiteral("SQLite names (driver '%1', rf=%2 strict=%3): not a read, a mutation")
                       .arg(d).arg(m & 1).arg((m & 2) >> 1),
                   !(v.singleStatement && v.readOnly) && v.mutation);
            }
        }
        for (const char *d : {"QSQLITE", "DUCKDB", "QPSQL", "QMYSQL", "QODBC"}) {
            const SqlVerdict w = classifyApprovedWrite(sqliteNames, QString::fromLatin1(d));
            ck(QStringLiteral("SQLite names: the approval card sees a write (%1)").arg(QString::fromLatin1(d)),
               w.mutation);
        }

        // MySQL starts a '--' comment only before a plain space; the other
        // engines always do. A comment line pasted with a non-ASCII space.
        for (const ushort sp : {0x00A0, 0x202F, 0x3000, 0x2003}) {
            const QString read = QStringLiteral("--") + QChar(sp)
                                 + QStringLiteral("weekly report\nSELECT a FROM t");
            const QString write = QStringLiteral("--") + QChar(sp)
                                  + QStringLiteral("fix the total\nUPDATE t SET a = 1 WHERE id = 2");
            for (const char *d : {"DUCKDB", "QSQLITE", "QPSQL"}) {
                const SqlVerdict r = classifySql(read, true, false, QString::fromLatin1(d));
                const SqlVerdict w = classifyApprovedWrite(write, QString::fromLatin1(d));
                ck(QStringLiteral("'--' + U+%1 is a comment on %2 (read %3, write %4)")
                       .arg(sp, 4, 16, QLatin1Char('0')).arg(QString::fromLatin1(d))
                       .arg(r.reason, w.hardReason),
                   r.singleStatement && r.readOnly && !w.hardFail && w.singleStatement && w.mutation);
            }
            for (const QString &d : {QString(), QStringLiteral("QMYSQL"), QStringLiteral("QODBC")}) {
                const SqlVerdict r = classifySql(read, true, d == QStringLiteral("QODBC"), d);
                ck(QStringLiteral("'--' + U+%1 on '%2': refused, the reason names MySQL's rule (%3)")
                       .arg(sp, 4, 16, QLatin1Char('0')).arg(d, r.reason),
                   !r.readOnly && r.reason.contains(QStringLiteral("plain space follows it")));
            }
        }
        {
            const QString tight = QStringLiteral("--note\nSELECT a FROM t");
            const SqlVerdict duck = classifySql(tight, true, false, QStringLiteral("DUCKDB"));
            const SqlVerdict my = classifySql(tight, true, false, QStringLiteral("QMYSQL"));
            ck(QStringLiteral("'--note' is a comment on DuckDB, refused on MySQL (%1)").arg(my.reason),
               duck.singleStatement && duck.readOnly && !my.readOnly
                   && my.reason.contains(QStringLiteral("plain space follows it")));
            const QString ordinary = QStringLiteral("-- note\nSELECT a FROM t");
            for (const QString &d : drivers) {
                const SqlVerdict v = classifySql(ordinary, true, false, d);
                ck(QStringLiteral("'-- note' reads on '%1'").arg(d), v.singleStatement && v.readOnly);
            }
        }

        // A refused comment at the very start still reports why, and the
        // mutation an engine would run after it still counts.
        {
            const SqlVerdict r = classifySql(QStringLiteral("-- report\rSELECT a FROM t"), true, false);
            ck(QStringLiteral("a refused comment first: its own reason (%1)").arg(r.reason),
               !r.readOnly && r.hardFail && r.reason.contains(QStringLiteral("line-break character")));
            const SqlVerdict m = classifySql(QStringLiteral("-- report\rDELETE FROM t"), true, false);
            ck(QStringLiteral("a refused comment first: the write after it counts (%1)").arg(m.reason),
               m.mutation && m.hardFail && m.reason.contains(QStringLiteral("line-break character")));
            const SqlVerdict w = classifyApprovedWrite(QStringLiteral("-- report\rDELETE FROM t"),
                                                       QStringLiteral("DUCKDB"));
            ck(QStringLiteral("a refused comment first: the approval gate says why (%1)").arg(w.hardReason),
               w.hardFail && w.mutation && w.hardReason.contains(QStringLiteral("line-break character")));
        }

        // Postgres and DuckDB read '$' and non-ASCII characters as part of a
        // name, so E after one is not a string prefix.
        for (const QString &head : {QStringLiteral("x$E"), QStringLiteral("x") + QChar(0x00B7) + QStringLiteral("E")}) {
            const QString q = QStringLiteral("SELECT ") + head + QStringLiteral("'\\'' AS a, '\\' AS b; SELECT 2 AS c --'");
            for (const char *d : {"DUCKDB", "QPSQL"}) {
                const SqlVerdict v = classifySql(q, true, false, QString::fromLatin1(d));
                ck(QStringLiteral("E after a name character is no prefix on %1: %2 (%3)")
                       .arg(QString::fromLatin1(d), q, v.reason),
                   v.singleStatement && v.readOnly);
            }
        }

        // After a closed dollar quote or a lone '$', E does start a string
        // with backslash escapes there; the text is two statements to them.
        for (const QString &head : {QStringLiteral("$$a$$E"), QStringLiteral("$E")}) {
            const QString q = QStringLiteral("SELECT ") + head + QStringLiteral("'\\'' AS a, '\\' AS b; SELECT 2 AS c --'");
            for (const char *d : {"DUCKDB", "QPSQL"}) {
                const SqlVerdict v = classifySql(q, true, false, QString::fromLatin1(d));
                ck(QStringLiteral("E after %1 is a prefix on %2: refused (%3)")
                       .arg(head, QString::fromLatin1(d), v.reason),
                   !(v.singleStatement && v.readOnly));
            }
        }

        // Half a surrogate pair: UTF-8 conversion would change it.
        {
            const QString lone = QStringLiteral("SELECT 'a") + QChar(0xD800) + QStringLiteral("' AS s");
            const SqlVerdict r = classifySql(lone, true, false);
            const SqlVerdict w = classifyApprovedWrite(
                QStringLiteral("UPDATE t SET s = 'a") + QChar(0xDC00) + QStringLiteral("'"), QStringLiteral("DUCKDB"));
            ck(QStringLiteral("a lone surrogate is refused (%1 | %2)").arg(r.reason, w.hardReason),
               !r.readOnly && r.hardFail && r.reason.contains(QStringLiteral("surrogate"))
                   && w.hardFail && w.hardReason.contains(QStringLiteral("surrogate")));
            const QString pair = QStringLiteral("SELECT 'a") + QChar(0xD83D) + QChar(0xDE00) + QStringLiteral("' AS s");
            const SqlVerdict ok = classifySql(pair, true, false);
            ck("a complete surrogate pair reads", ok.singleStatement && ok.readOnly);
        }

        // ODBC: a backtick is not a name quote (the engine is unknown); say so.
        {
            const SqlVerdict r = classifySql(QStringLiteral("SELECT `delete` FROM t"), true, true,
                                             QStringLiteral("QODBC"));
            ck(QStringLiteral("ODBC read with a backtick name: refused, says why (%1)").arg(r.reason),
               !r.readOnly && r.reason.contains(QStringLiteral("backticks are not read as name quotes")));
            const QString upd = QStringLiteral("UPDATE `t` SET `delete` = 1 WHERE `id` = 2");
            const SqlVerdict w = classifyApprovedWrite(upd, QStringLiteral("QODBC"));
            ck(QStringLiteral("ODBC write with backtick names: refused, says why (%1)").arg(w.hardReason),
               w.hardFail && w.hardReason.contains(QStringLiteral("backticks are not read as name quotes")));
            const SqlVerdict my = classifyApprovedWrite(upd, QStringLiteral("QMYSQL"));
            ck("the same write is approvable on MySQL", !my.hardFail && my.singleStatement && my.mutation);
        }
    }

    // Every item keeps a real reject table (guards against a truncated array).
    for (int item = 1; item <= 9; ++item) {
        if (perItem[item] < 5) {
            ++g_fail;
            std::printf("  [FAIL] item %d has only %d reject rows\n", item, perItem[item]);
        }
    }

    std::printf("\n=== Summary: %d passed, %d failed ===\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
