// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_AI_TOOLS_H
#define NOTEPATRA_AI_TOOLS_H

// ═══════════════════════════════════════════════════════════════════════
// Agentic file-reading tools for Coding Mode.
//
// v0.1.35 introduces tool-calling for Ollama backend models that support
// it (qwen3, llama3.1+, hermes3, mistral-nemo, granite3, etc.). When
// Coding Mode is on AND the active model is in the tool-allowlist, the
// chat request includes a `tools` array describing read_file and
// list_dir. The model can call them; OllamaClient parses the
// `tool_calls` frames out of the NDJSON stream and re-emits as Qt
// signals; AIPanel runs an agent loop that executes each call against
// the workspace and feeds the result back into the conversation.
//
// SECURITY MODEL (defense in depth):
//   1. Workspace anchor — every tool path is resolved relative to
//      AIPanel::m_workspaceRoot. Absolute paths are accepted only if
//      they canonicalize to a path inside the workspace root.
//   2. Canonicalize-and-check — symlinks are followed; the canonical
//      result must start with canonical(workspaceRoot) + "/" (or BE
//      the workspace root itself for list_dir).
//   3. Hardcoded deny-list — even paths inside the workspace are
//      rejected if they match secret patterns (~/.ssh/*, *.pem,
//      *.key, id_rsa*, /etc/{passwd,shadow}, ~/.gnupg/*, ~/.aws/*,
//      ~/.netrc). Catches symlinks-to-secrets that survive (1) + (2).
//   4. Size + count limits — read_file caps at 1500 lines / 2000
//      chars-per-line; list_dir caps at 500 entries. Bigger reads
//      return truncated content + truncated:true so the model can
//      paginate via offset/limit.
//
// Wire format (per the multi-editor research): JSON-Schema function
// definitions, OpenAI-style; arguments come back as a parsed
// QJsonObject (Ollama wire format — note that's an OBJECT, not the
// stringified JSON OpenAI canonical uses; defensive parsing handles
// both shapes).
// ═══════════════════════════════════════════════════════════════════════

#include <QByteArray>
#include <QJsonArray>
#include <QJsonObject>
#include <QString>

namespace DbConnections {
class QueryInterruptToken;
struct QueryResult;
struct Record;
struct SqlVerdict;
}

namespace AiTools {

// ── Tool call descriptors ────────────────────────────────────────────

// One tool invocation requested by the model. `id` is synthesized
// client-side when the backend (Ollama) doesn't supply one — the agent
// loop uses it to correlate result messages.
struct ToolCall {
    QString id;        // synthetic if Ollama; backend-supplied if OpenAI/llama.cpp
    QString name;      // "read_file" or "list_dir"
    QJsonObject args;  // already-parsed arguments object
};

// Result of executing a tool call. Even errors are returned as
// structured results (never thrown) so the agent loop can give the
// model a recoverable error rather than crashing the conversation.
//
// v0.1.56 — write_file / apply_diff support a `dry_run: true` arg
// that DOES NOT touch the filesystem. The result body carries
// {ok:true, result: {dry_run:true, proposed: {path, before, after,
// mode}}} so the Composer UI can render a diff preview. When
// dry_run is false (default) behaviour is unchanged: the file IS
// written and the result body has the legacy shape.
struct ToolResult {
    QString id;        // matches ToolCall.id
    QString name;      // matches ToolCall.name
    QString content;   // text body for the role:tool message
    bool isError = false;
    QString errorKind; // "not_found" | "denied" | "too_large" |
                       // "outside_workspace" | "binary" | "io_error" |
                       // "exists" (write_file mode=create, target exists) |
                       // "invalid_args" (a shortened copy of an earlier call) |
                       // "conflict" (apply_diff, file drifted from expected) |
                       // "degenerate_hunk" (apply_diff, no-op-plus-append hunk
                       //   followed by a fix-up hunk on the same region) |
                       // "no_connection" (query_sql, name not in db-connections.json) |
                       // "non_select" (query_sql, mutation without confirm) |
                       // "open_failed" (query_sql, driver/connection error) |
                       // "exec_failed" (query_sql / csv_query, SQL error)
};

// ── Tool registry ─────────────────────────────────────────────────────

// Returns the JSON-Schema tool definitions to send in chat requests.
// Shape per Ollama / OpenAI tools spec:
//   [{ "type": "function",
//      "function": {
//        "name": "...",
//        "description": "...",
//        "parameters": { "type": "object", "properties": {...}, "required": [...] }
//      }}, ...]
QJsonArray availableTools();

// Returns true if the model name is in the allowlist of tool-trained
// Ollama models (qwen3*, llama3.1+, hermes3, mistral-nemo, etc.).
// Used by AIPanel to decide whether to attach the tools array. Match
// is case-insensitive substring against well-known tool-trained
// families. False is the safe default.
bool modelLikelySupportsTools(const QString &modelName);

// v0.1.43 — stricter bar than tool support. Returns true only if the
// model is plausibly capable of: writing correct SQL across multiple
// dialects, reasoning about CSV schemas, and emitting correct chart-
// spec JSON. Most cloud frontier models pass. Local models pass only
// when the param-count tag in the name is ≥7B or it's a known-strong
// family (qwen-coder, deepseek-coder, etc.).
//
// Used by AIPanel to show a "weak model" banner when the user toggles
// Data Analyst Mode on with an underpowered model. Mode still works —
// banner is a heads-up.
bool modelCapableOfDataAnalysis(const QString &modelName);

// List of model names known to be strong for data-analysis work. The
// banner shown for unknown / weak models cites a few of these. Order
// is rough preference (most capable first).
QStringList suggestedModelsForDataAnalysis();

// ── Execution ─────────────────────────────────────────────────────────

// Execute a tool call. Always returns a ToolResult — never throws.
// `workspaceRoot` is the canonical absolute path the user has open
// in Notepatra (Explorer root or current-file directory). All paths
// in `call.args` are resolved relative to it; absolute paths must
// canonicalize to a location inside it.
//
// `dbInterrupt` (optional) is threaded into the query_sql DuckDB path so a
// controller thread can abort a slow/hung query mid-flight (Stop / timeout)
// via dbInterrupt->requestInterrupt(). nullptr keeps the fully-synchronous
// behaviour. It does not change the result JSON in any way.
//
// `boundConnection` (optional, query_sql): the saved connection to run on,
// as the caller holds it (an approved change runs on the connection the user
// approved it for). The name in call.args is then not looked up again.
ToolResult execute(const ToolCall &call, const QString &workspaceRoot,
                   DbConnections::QueryInterruptToken *dbInterrupt = nullptr,
                   const DbConnections::Record *boundConnection = nullptr);

// Shared query_sql result-body builder — the SINGLE source of truth for the
// {connection_name, driver, columns, rows, rows_returned, truncated[, warning]}
// shape returned to the model. executeQuerySql uses it, so the on-the-wire JSON
// is identical regardless of who ran the query. `warning` is emitted only when
// qr.warning is non-empty (F6 — surfaces degraded read-only enforcement).
QJsonObject buildQuerySqlResultBody(const QString &connectionName,
                                    const QString &driver,
                                    const DbConnections::QueryResult &qr);

// Shared read-only / mutation verdict for AI query_sql / csv_query (approval routing + csv gate).
DbConnections::SqlVerdict sqlToolVerdict(const QString &toolName, const QJsonObject &args);

// The gate for a mutation the user approves in the AI panel: the same
// DbConnections::classifyApprovedWrite the MCP execute_sql path runs, with the
// driver of the named connection (query_sql; every engine's reading when the
// name is unknown) or SQLite (csv_query). A caller that already holds the
// record that will run passes its driver in `driver`, so the gate reads the
// text as that engine will. Returns an empty string when the statement may run
// once approved, else the refusal reason. No approval overrides a refusal
// (COPY, ATTACH, LOAD/INSTALL, SET, several statements, file reads, ...).
QString approvedSqlWriteRefusal(const QString &toolName, const QJsonObject &args,
                                const QString *driver = nullptr);

// The saved connection an AI query_sql runs against, as executeQuerySql uses
// it: the filesystem sandbox (classifier + DuckDB engine lockdown) is on for
// every AI query, approved writes included. False when no such connection.
bool aiSqlRecord(const QString &connectionName, bool approvedMutation,
                 DbConnections::Record *out);

// ── Path safety helpers (exposed for unit testing) ────────────────────

// Returns true if `absPath` matches a hardcoded secret/credential
// pattern (~/.ssh/, ~/.gnupg/, ~/.aws/, ~/.netrc, *.pem, *.key,
// id_rsa*, /etc/passwd, /etc/shadow). Matched on the lowercased
// absolute path with platform-aware separators. Defense in depth —
// even paths that survived the workspace-anchor check via symlink
// shenanigans are caught here.
bool isHardDenied(const QString &absPath);

// Resolves `pathArg` relative to `workspaceRoot` and verifies the
// resulting canonical path is inside the workspace. Sets `outCanonical`
// to the canonical path on success. Returns false if:
//   - pathArg empty
//   - resolved path doesn't exist
//   - canonical path falls outside workspaceRoot (after symlink resolve)
//   - canonical path matches the hardcoded deny-list
bool resolveSafePath(const QString &pathArg,
                     const QString &workspaceRoot,
                     QString *outCanonical,
                     QString *outErrorKind = nullptr);

// Like resolveSafePath but for WRITE-side tools (write_file / apply_diff
// targeting a file that may not yet exist). The target itself need not
// exist, but the PARENT directory must exist + be inside the workspace.
// On success, outCanonical is set to the resolved absolute path of the
// target (the path the tool will write to). The hardcoded deny-list is
// also checked against that path so we never create `~/.ssh/foo` even
// when the parent exists.
//
// outAbsTarget: same as outCanonical but always populated (even if the
// target file doesn't yet exist; in that case it's parent + filename).
bool resolveSafeWritePath(const QString &pathArg,
                          const QString &workspaceRoot,
                          QString *outAbsTarget,
                          QString *outErrorKind = nullptr);

// Text-file encoding round-trip shared by write_file, apply_diff and Compose apply.
struct TextFileFormat {
    QByteArray bom;                       // raw BOM bytes, re-emitted as-is
    QByteArray codec = "UTF-8";
    QString label = QStringLiteral("UTF-8");
};
// Detects BOM / UTF-8 / Windows-1252; false (with *why) when the bytes do not round-trip.
bool decodeTextFile(const QByteArray &raw, TextFileFormat *fmt, QString *text, QString *why);
// *ok is false when `text` has characters the codec cannot encode.
QByteArray encodeWithCodec(const QByteArray &codecName, const QString &text, bool *ok);
QString dominantEol(const QString &text);
QString withEol(const QString &s, const QString &eol);

} // namespace AiTools

#endif // NOTEPATRA_AI_TOOLS_H
