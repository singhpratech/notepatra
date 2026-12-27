// SPDX-License-Identifier: GPL-3.0-or-later
//! Full JSON-RPC round-trips through the server loop with in-memory I/O.

use std::sync::Mutex;

use notepatra_mcp::server::{Server, LATEST_PROTOCOL_VERSION};
use notepatra_mcp::transport::mock::{ApprovalMode, MockEditor};
use serde_json::{json, Value};

/// Serializes the tests that read or write the NOTEPATRA_MCP_VERSION env
/// var (Server::new reads it, set_var is process-global).
static VERSION_ENV_LOCK: Mutex<()> = Mutex::new(());

/// Feeds newline-delimited messages through Server::run (over the given
/// editor) and parses the newline-delimited responses.
fn run_lines_with(editor: MockEditor, lines: &[String]) -> Vec<Value> {
    let input = lines.join("\n") + "\n";
    let mut out: Vec<u8> = Vec::new();
    let mut server = Server::new(editor);
    server
        .run(input.as_bytes(), &mut out)
        .expect("server loop failed");
    String::from_utf8(out)
        .expect("non-UTF-8 output")
        .lines()
        .map(|l| serde_json::from_str(l).expect("response line is not valid JSON"))
        .collect()
}

fn run_lines(lines: &[String]) -> Vec<Value> {
    run_lines_with(MockEditor::default(), lines)
}

fn initialize_line(id: u64, protocol_version: &str) -> String {
    json!({
        "jsonrpc": "2.0", "id": id, "method": "initialize",
        "params": {
            "protocolVersion": protocol_version,
            "capabilities": {},
            "clientInfo": { "name": "test-client", "version": "0.0.0" }
        }
    })
    .to_string()
}

fn call_line(id: u64, tool: &str, arguments: Value) -> String {
    json!({
        "jsonrpc": "2.0", "id": id, "method": "tools/call",
        "params": { "name": tool, "arguments": arguments }
    })
    .to_string()
}

#[test]
fn initialize_handshake() {
    let _guard = VERSION_ENV_LOCK.lock().unwrap_or_else(|e| e.into_inner());
    let responses = run_lines(&[
        initialize_line(1, LATEST_PROTOCOL_VERSION),
        json!({ "jsonrpc": "2.0", "method": "notifications/initialized" }).to_string(),
    ]);
    // The initialized notification must produce no response.
    assert_eq!(responses.len(), 1);
    let r = &responses[0]["result"];
    assert_eq!(responses[0]["id"], 1);
    assert_eq!(r["protocolVersion"], LATEST_PROTOCOL_VERSION);
    assert_eq!(r["serverInfo"]["name"], "notepatra-mcp");
    // Default version comes from Cargo.toml (no env override). Derive it from
    // CARGO_PKG_VERSION so a version bump never leaves this test stale again.
    assert_eq!(r["serverInfo"]["version"], env!("CARGO_PKG_VERSION"));
    assert!(r["capabilities"]["tools"].is_object());
    assert!(r["capabilities"]["resources"].is_object());
    assert!(r["capabilities"]["prompts"].is_object());
    // listChanged is not supported anywhere — it must be absent, not false.
    for cap in ["tools", "resources", "prompts"] {
        assert!(r["capabilities"][cap].get("listChanged").is_none());
    }
}

#[test]
fn initialize_unknown_version_counter_offers_latest() {
    let responses = run_lines(&[initialize_line(1, "1999-12-31")]);
    assert_eq!(
        responses[0]["result"]["protocolVersion"],
        LATEST_PROTOCOL_VERSION
    );
}

#[test]
fn ping_returns_empty_result() {
    let responses =
        run_lines(&[json!({ "jsonrpc": "2.0", "id": 7, "method": "ping" }).to_string()]);
    assert_eq!(responses[0]["result"], json!({}));
}

#[test]
fn tools_list_shape() {
    let responses = run_lines(&[
        initialize_line(1, LATEST_PROTOCOL_VERSION),
        json!({ "jsonrpc": "2.0", "id": 2, "method": "tools/list" }).to_string(),
    ]);
    let tools = responses[1]["result"]["tools"]
        .as_array()
        .expect("tools must be an array");
    let names: Vec<&str> = tools.iter().map(|t| t["name"].as_str().unwrap()).collect();
    assert_eq!(
        names,
        [
            "open_file",
            "list_open_tabs",
            "read_tab",
            "search_project",
            "get_selection",
            "get_status",
            "app_info",
            "list_recent_files",
            "find_in_tab",
            "new_tab",
            "goto_line",
            "select_range",
            "set_language",
            "compare_tabs",
            "format_json",
            "format_sql",
            "format_html",
            "list_notes",
            "read_note",
            "insert_text",
            "replace_selection",
            "apply_edit",
            "save_tab",
            // v0.1.119 — 13 new tools (read / act / write tiers)
            "list_reminders",
            "git_status",
            "git_diff",
            "git_log",
            "git_show",
            "git_branch",
            "validate_npd",
            "run_sql",
            "open_note",
            "create_note",
            "append_note",
            "set_reminder",
            "export_diagram",
            // p0a
            "list_languages",
            "get_capabilities",
            // phase 1
            "create_diagram",
            "get_diagram_source",
            "set_diagram_source",
            "open_noter",
            // phase 2 — data-analyst + charts
            "list_connections",
            "run_query",
            "list_tables",
            "open_data_analyst",
            "render_chart",
            "export_query_results",
            "export_chart",
            // v0.1.133 — tabs/files, editing, view, pure tools
            "activate_tab",
            "close_tab",
            "reload_tab",
            "rename_file",
            "save_all",
            "set_read_only",
            "undo",
            "redo",
            "transform_lines",
            "convert_case",
            "comment_lines",
            "line_edit",
            "set_eol",
            "set_encoding",
            "bookmarks",
            "fold",
            "set_view",
            "set_theme",
            "set_preview",
            "compare_with_file",
            "check_brackets",
            "fix_brackets",
            "hash_text",
            "encode_text",
            "diff_text",
            "repair_json",
            "markdown_convert",
            "mermaid_to_npd",
            "list_symbols",
            "generate_password",
            "list_hunks",
            "list_conflicts",
            "git_hunk",
            "resolve_conflict",
            "search_notes",
            "rename_note",
            "trash_note",
            "restore_note",
            "delete_note_permanently",
            "delete_reminder",
            "snooze_reminder",
            "dismiss_reminder",
            "export_note",
            "get_preferences",
            "set_preference",
            "set_workspace_folder",
            "describe_table",
            "test_connection",
            "execute_sql",
            "add_connection",
            "update_connection",
            "delete_connection",
            "open_connections_dialog",
            "open_schema_browser",
            "parse_http_file",
            "curl_to_request",
            "request_to_curl",
            "rest_request",
            "hex_dump",
            "clear_recent_files",
            // v0.1.141 — the Git engine tools (the v0.1.133 writes moved here)
            "git_stage",
            "git_unstage",
            "git_discard",
            "git_commit",
            "git_branch_create",
            "git_checkout",
            "git_stash",
            "git_fetch",
            "git_pull",
            "git_push",
            "git_activity",
            "git_history",
            "git_repo_info",
            "git_undo",
            "git_rewrite_history",
            "git_merge",
            "git_conflict",
            "git_revert",
            "git_cherry_pick",
            "git_tag",
            "git_remote",
            "git_remote_branch",
            "git_branch_manage",
            "git_reset",
            "git_set_identity",
            "git_clone",
            "git_init"
        ]
    );
    assert_eq!(names.len(), 136);
    for tool in tools {
        assert!(tool["description"].as_str().is_some_and(|d| !d.is_empty()));
        let schema = &tool["inputSchema"];
        assert_eq!(schema["type"], "object");
        assert_eq!(schema["additionalProperties"], false);
        assert!(schema["required"].is_array());
        assert!(schema["properties"].is_object());
    }
}

#[test]
fn tools_call_happy_paths() {
    let responses = run_lines(&[
        initialize_line(1, LATEST_PROTOCOL_VERSION),
        call_line(2, "list_open_tabs", json!({})),
        call_line(3, "read_tab", json!({ "tab_index": 0 })),
        call_line(4, "read_tab", json!({ "title": "NOTES.md" })),
        call_line(
            5,
            "search_project",
            json!({ "query": "lexer", "max_results": 10 }),
        ),
        call_line(6, "get_selection", json!({})),
        call_line(7, "open_file", json!({ "path": "/tmp/new_file.txt" })),
    ]);
    for r in &responses[1..] {
        assert_eq!(r["result"]["isError"], false, "unexpected error in {r}");
        assert_eq!(r["result"]["content"][0]["type"], "text");
    }
    // list_open_tabs: text payload is JSON with the three mock tabs.
    let tabs: Value = json_of(&responses[1]);
    assert_eq!(tabs.as_array().unwrap().len(), 3);
    assert_eq!(tabs[1]["title"], "NOTES.md");
    // v0.1.121 (issue #1): every entry carries the editable flag; the mock's
    // text tabs are all editable.
    assert_eq!(tabs[0]["editable"], true);
    assert_eq!(tabs[1]["editable"], true);
    // read_tab by index returns the raw content.
    assert!(text_of(&responses[2]).contains("hello from notepatra"));
    assert!(text_of(&responses[3]).contains("Release notes"));
    // search_project finds the mock NOTES.md line — bridge shape:
    // {"results":[{path,line,text}],"truncated"}.
    let hits: Value = serde_json::from_str(text_of(&responses[4])).unwrap();
    assert_eq!(hits["results"][0]["path"], "/home/user/project/NOTES.md");
    assert_eq!(hits["results"][0]["line"], 3);
    assert_eq!(hits["truncated"], false);
    // get_selection returns tab index + text (no title on the wire).
    let sel: Value = serde_json::from_str(text_of(&responses[5])).unwrap();
    assert_eq!(sel["tab_index"], 0);
    assert!(sel["text"].as_str().unwrap().contains("println!"));
    // open_file reports the new tab.
    assert!(text_of(&responses[6]).contains("/tmp/new_file.txt"));
}

#[test]
fn tool_level_error_is_iserror_result_not_protocol_error() {
    let responses = run_lines(&[call_line(1, "read_tab", json!({ "tab_index": 99 }))]);
    let r = &responses[0]["result"];
    assert_eq!(r["isError"], true);
    assert!(text_of(&responses[0]).contains("no tab"));
    assert!(responses[0].get("error").is_none());
}

#[test]
fn unknown_tool_is_invalid_params_error() {
    let responses = run_lines(&[call_line(1, "delete_everything", json!({}))]);
    assert_eq!(responses[0]["error"]["code"], -32602);
    assert!(responses[0]["error"]["message"]
        .as_str()
        .unwrap()
        .contains("Unknown tool: delete_everything"));
}

#[test]
fn malformed_arguments_are_invalid_params_errors() {
    let responses = run_lines(&[
        call_line(1, "open_file", json!({})), // missing required
        call_line(2, "read_tab", json!({ "tab_index": 0, "title": "x" })), // both selectors
        call_line(3, "search_project", json!({ "query": "x", "bogus": 1 })), // extra key
        call_line(
            4,
            "search_project",
            json!({ "query": "x", "max_results": 0 }),
        ), // < 1
    ]);
    for r in &responses {
        assert_eq!(r["error"]["code"], -32602, "expected -32602 in {r}");
    }
}

#[test]
fn unknown_method_is_method_not_found() {
    let responses =
        run_lines(&[json!({ "jsonrpc": "2.0", "id": 5, "method": "bogus/method" }).to_string()]);
    assert_eq!(responses[0]["error"]["code"], -32601);
    assert_eq!(responses[0]["id"], 5);
}

#[test]
fn malformed_json_is_parse_error_with_null_id() {
    let responses = run_lines(&["{this is not json".to_string()]);
    assert_eq!(responses[0]["error"]["code"], -32700);
    assert_eq!(responses[0]["id"], Value::Null);
}

#[test]
fn non_object_message_is_invalid_request() {
    let responses = run_lines(&["[1,2,3]".to_string()]);
    assert_eq!(responses[0]["error"]["code"], -32600);
}

#[test]
fn unknown_notification_is_ignored_and_eof_shuts_down() {
    // run_lines returning at all proves graceful EOF shutdown.
    let responses = run_lines(&[
        json!({ "jsonrpc": "2.0", "method": "notifications/cancelled", "params": {} }).to_string(),
    ]);
    assert!(responses.is_empty());
}

// ---------------------------------------------------------------------------
// Wave-2 tools (v0.1.118)
// ---------------------------------------------------------------------------

/// The PAYLOAD text block.
///
/// v0.1.126 (NP-06): against the mock transport the server prepends a
/// "[MOCK DATA]" content block, so the payload is the LAST block, not the
/// first. Every test in this file runs on the mock, which is exactly the
/// configuration that needed the marker.
fn text_of(response: &Value) -> &str {
    let blocks = response["result"]["content"]
        .as_array()
        .expect("content array");
    blocks.last().expect("at least one content block")["text"]
        .as_str()
        .expect("text content block")
}

/// The mock warning that must precede every payload, and its absence is a
/// regression: without it a dropped `--socket` is silent.
fn mock_notice_of(response: &Value) -> Option<&str> {
    let blocks = response["result"]["content"].as_array()?;
    if blocks.len() < 2 {
        return None;
    }
    blocks[0]["text"].as_str()
}

fn json_of(response: &Value) -> Value {
    serde_json::from_str(text_of(response)).expect("tool text payload is JSON")
}

#[test]
fn wave2_tools_call_happy_paths() {
    let responses = run_lines(&[
        initialize_line(1, LATEST_PROTOCOL_VERSION),
        call_line(2, "get_status", json!({})),
        call_line(3, "app_info", json!({})),
        call_line(4, "list_recent_files", json!({})),
        call_line(
            5,
            "find_in_tab",
            json!({ "query": "lexer", "tab_index": 1 }),
        ),
        call_line(6, "new_tab", json!({ "text": "generated content\n" })),
        call_line(7, "goto_line", json!({ "line": 2, "tab_index": 0 })),
        call_line(
            8,
            "set_language",
            json!({ "language": "SQL", "tab_index": 2 }),
        ),
        call_line(9, "compare_tabs", json!({ "index_a": 0, "index_b": 1 })),
        call_line(10, "list_notes", json!({})),
        call_line(
            11,
            "read_note",
            json!({ "file": "/home/user/Documents/Notepatra/Noter/release-checklist.html" }),
        ),
    ]);
    for r in &responses[1..] {
        assert_eq!(r["result"]["isError"], false, "unexpected error in {r}");
    }
    let status = json_of(&responses[1]);
    assert_eq!(status["title"], "main.rs");
    assert_eq!(status["language"], "Rust");
    assert_eq!(status["encoding"], "UTF-8");
    assert!(status["cursor_line"].is_u64());
    let info = json_of(&responses[2]);
    assert_eq!(info["name"], "Notepatra");
    assert!(info["version"].as_str().is_some_and(|v| !v.is_empty()));
    assert!(info["edition"].as_str().is_some());
    assert!(info["platform"].as_str().is_some());
    let recent = json_of(&responses[3]);
    assert!(!recent["files"].as_array().unwrap().is_empty());
    let found = json_of(&responses[4]);
    assert_eq!(found["matches"][0]["line"], 3);
    assert_eq!(found["truncated"], false);
    // Mock has "Untitled 1" open, so the new tab lands at index 3.
    let new_tab = json_of(&responses[5]);
    assert_eq!(new_tab["tab_index"], 3);
    // goto_line/set_language echo the resolved tab per the bridge shape.
    let went = json_of(&responses[6]);
    assert_eq!(went["ok"], true);
    assert_eq!(went["tab_index"], 0);
    assert_eq!(went["line"], 2);
    let lang = json_of(&responses[7]);
    assert_eq!(lang["ok"], true);
    assert_eq!(lang["tab_index"], 2);
    assert_eq!(lang["language"], "SQL");
    assert_eq!(json_of(&responses[8])["opened"], true);
    let notes = json_of(&responses[9]);
    let list = notes["notes"].as_array().unwrap();
    assert_eq!(list.len(), 4);
    assert_eq!(list[0]["title"], "Standup 2026-07-15");
    assert!(list[0]["file"].as_str().unwrap().ends_with(".html"));
    assert!(list[0]["modified_iso"].as_str().unwrap().contains('T'));
    let note = json_of(&responses[10]);
    assert_eq!(note["title"], "Release checklist");
    assert!(note["text"].as_str().unwrap().contains("release-check.sh"));
}

#[test]
fn set_language_is_reflected_in_status() {
    // Contract: picking a language actually changes the tab's language.
    let responses = run_lines(&[
        call_line(1, "goto_line", json!({ "line": 1, "tab_index": 2 })), // focus tab 2
        call_line(2, "set_language", json!({ "language": "Python" })),
        call_line(3, "get_status", json!({})),
    ]);
    let status = json_of(&responses[2]);
    assert_eq!(status["tab_index"], 2);
    assert_eq!(status["language"], "Python");
}

#[test]
fn format_tools_return_formatted_text() {
    let responses = run_lines(&[
        call_line(1, "format_json", json!({ "text": "{\"b\":1,\"a\":[2,3]}" })),
        call_line(2, "format_sql", json!({ "text": "select 1   \nfrom t  " })),
        call_line(3, "format_html", json!({ "text": "<p>hi</p>   " })),
    ]);
    for r in &responses {
        assert_eq!(r["result"]["isError"], false, "unexpected error in {r}");
    }
    let pretty = text_of(&responses[0]);
    assert!(pretty.contains("\"b\": 1"), "not pretty-printed: {pretty}");
    assert!(pretty.ends_with('\n'));
    assert_eq!(text_of(&responses[1]), "select 1\nfrom t\n");
    assert_eq!(text_of(&responses[2]), "<p>hi</p>\n");
}

#[test]
fn wave2_tool_level_errors_are_iserror_results() {
    let responses = run_lines(&[
        call_line(1, "find_in_tab", json!({ "query": "x", "tab_index": 99 })),
        call_line(2, "read_note", json!({ "file": "no-such-note.md" })),
        call_line(3, "format_json", json!({ "text": "{not json" })),
        call_line(4, "compare_tabs", json!({ "index_a": 1, "index_b": 1 })),
    ]);
    for r in &responses {
        assert_eq!(r["result"]["isError"], true, "expected isError in {r}");
        assert!(r.get("error").is_none());
    }
    assert!(text_of(&responses[0]).contains("no tab at index 99"));
    assert!(text_of(&responses[1]).contains("no note named"));
    assert!(text_of(&responses[2]).contains("invalid JSON"));
    assert!(text_of(&responses[3]).contains("two different tabs"));
}

#[test]
fn wave2_malformed_arguments_are_invalid_params_errors() {
    let responses = run_lines(&[
        call_line(1, "find_in_tab", json!({})), // missing query
        call_line(2, "goto_line", json!({ "line": 0 })), // < 1
        call_line(3, "goto_line", json!({})),   // missing line
        call_line(4, "compare_tabs", json!({ "index_a": 0 })), // missing index_b
        call_line(5, "set_language", json!({})), // missing language
        call_line(6, "format_json", json!({})), // missing text
        call_line(7, "read_note", json!({ "file": 3 })), // mistyped
        call_line(8, "get_status", json!({ "bogus": 1 })), // extra key
        call_line(9, "new_tab", json!({ "text": 5 })), // mistyped
    ]);
    for r in &responses {
        assert_eq!(r["error"]["code"], -32602, "expected -32602 in {r}");
    }
}

/// goto_line must report where the cursor LANDED, never echo the request.
///
/// The mock is the default transport of the shipped binary, and every test in
/// this file runs through it — so while it echoed the requested line, the Rust
/// suite could pass with the NP-01 false report fully intact. It did, for the
/// whole of the fix that was supposed to remove it.
#[test]
fn goto_line_past_eof_clamps_and_reports_where_it_landed() {
    // Mock tab 0 is a 3-line Rust file; derive the count rather than hardcode.
    let read = run_lines(&[call_line(1, "read_tab", json!({ "tab_index": 0 }))]);
    let total = text_of(&read[0]).lines().count();
    assert!(total > 0, "vacuity guard: mock tab 0 must have content");

    let responses = run_lines(&[
        call_line(2, "goto_line", json!({ "line": 99999, "tab_index": 0 })),
        call_line(3, "goto_line", json!({ "line": 1, "tab_index": 0 })),
    ]);

    let past: Value = serde_json::from_str(text_of(&responses[0])).unwrap();
    assert_eq!(
        past["line"].as_u64(),
        Some(total as u64),
        "expected a clamp to the last line, got {past}"
    );
    assert_ne!(
        past["line"].as_u64(),
        Some(99999),
        "goto_line echoed the requested line instead of the real one: {past}"
    );
    assert_eq!(past["requested_line"].as_u64(), Some(99999));
    assert_eq!(past["clamped"].as_bool(), Some(true));

    // An in-range jump must not be flagged as clamped.
    let ok: Value = serde_json::from_str(text_of(&responses[1])).unwrap();
    assert_eq!(ok["line"].as_u64(), Some(1));
    assert_eq!(ok["clamped"].as_bool(), Some(false));
}

/// A 1-based argument must be rejected with ONE rule, whatever the bad value.
///
/// `required_one_based` used to delegate to `required_index`, whose `as_u64()`
/// rejected negatives before the `>= 1` check ran. So the same mistake produced
/// two contradictory sentences — `line: 0` got "must be an integer >= 1" while
/// `line: -5` got "must be a non-negative integer", a rule that explicitly
/// PERMITS the value the other one rejects. A caller cannot correct against
/// guidance that disagrees with itself.
#[test]
fn one_based_arguments_have_a_single_consistent_rule() {
    let responses = run_lines(&[
        call_line(1, "goto_line", json!({ "line": 0 })),
        call_line(2, "goto_line", json!({ "line": -5 })),
        call_line(3, "goto_line", json!({ "line": 1.5 })),
        call_line(4, "goto_line", json!({ "line": "3" })),
    ]);

    for r in &responses {
        assert_eq!(r["error"]["code"], -32602, "expected -32602 in {r}");
    }

    let msgs: Vec<String> = responses
        .iter()
        .map(|r| {
            r["error"]["message"]
                .as_str()
                .unwrap_or_default()
                .to_string()
        })
        .collect();

    // Vacuity guard: prove the messages are real before comparing them, or an
    // all-empty result set would satisfy the equality check below for free.
    assert!(
        msgs.iter().all(|m| m.contains("line")),
        "expected each message to name the offending key, got {msgs:?}"
    );
    assert!(
        msgs.iter().all(|m| m.contains(">= 1")),
        "every 1-based rejection must state the >= 1 rule, got {msgs:?}"
    );
    assert!(
        !msgs.iter().any(|m| m.contains("non-negative")),
        "\"non-negative\" permits 0, which is exactly what this rejects: {msgs:?}"
    );
    assert!(
        msgs.windows(2).all(|w| w[0] == w[1]),
        "the same mistake must produce the same message, got {msgs:?}"
    );
}

// ---------------------------------------------------------------------------
// Resources (spec 2025-06-18)
// ---------------------------------------------------------------------------

fn request_line(id: u64, method: &str, params: Value) -> String {
    json!({ "jsonrpc": "2.0", "id": id, "method": method, "params": params }).to_string()
}

#[test]
fn resources_list_exposes_tabs_and_notes() {
    let responses = run_lines(&[request_line(1, "resources/list", json!({}))]);
    let resources = responses[0]["result"]["resources"].as_array().unwrap();
    // 3 mock tabs + 4 mock notes.
    assert_eq!(resources.len(), 7);
    assert_eq!(resources[0]["uri"], "notepatra://tab/0");
    assert_eq!(resources[0]["name"], "main.rs");
    // Note URIs are root-relative: the basename of the absolute path that
    // list_notes reports (full-path fallback only on basename collisions).
    assert_eq!(
        resources[3]["uri"],
        "notepatra://note/standup-2026-07-15.html"
    );
    assert_eq!(resources[3]["name"], "Standup 2026-07-15");
    for r in resources {
        assert_eq!(r["mimeType"], "text/plain");
    }
}

#[test]
fn resources_read_round_trips_tab_and_note() {
    let responses = run_lines(&[
        request_line(1, "resources/read", json!({ "uri": "notepatra://tab/1" })),
        request_line(
            2,
            "resources/read",
            json!({ "uri": "notepatra://note/meeting-design.html" }),
        ),
    ]);
    let tab = &responses[0]["result"]["contents"][0];
    assert_eq!(tab["uri"], "notepatra://tab/1");
    assert_eq!(tab["mimeType"], "text/plain");
    assert!(tab["text"].as_str().unwrap().contains("Release notes"));
    let note = &responses[1]["result"]["contents"][0];
    assert_eq!(note["uri"], "notepatra://note/meeting-design.html");
    assert!(note["text"].as_str().unwrap().contains("dark theme parity"));
}

#[test]
fn unknown_resources_are_not_found_errors() {
    let responses = run_lines(&[
        request_line(1, "resources/read", json!({ "uri": "file:///etc/passwd" })),
        request_line(2, "resources/read", json!({ "uri": "notepatra://tab/99" })),
        request_line(3, "resources/read", json!({ "uri": "notepatra://tab/xyz" })),
        request_line(
            4,
            "resources/read",
            json!({ "uri": "notepatra://note/ghost.md" }),
        ),
    ]);
    for r in &responses {
        assert_eq!(r["error"]["code"], -32002, "expected -32002 in {r}");
        assert_eq!(r["error"]["message"], "Resource not found");
        assert!(r["error"]["data"]["uri"].as_str().is_some());
    }
}

#[test]
fn resources_read_without_uri_is_invalid_params() {
    let responses = run_lines(&[request_line(1, "resources/read", json!({}))]);
    assert_eq!(responses[0]["error"]["code"], -32602);
}

// ---------------------------------------------------------------------------
// Prompts (spec 2025-06-18)
// ---------------------------------------------------------------------------

#[test]
fn prompts_list_shape() {
    let responses = run_lines(&[request_line(1, "prompts/list", json!({}))]);
    let prompts = responses[0]["result"]["prompts"].as_array().unwrap();
    let names: Vec<&str> = prompts
        .iter()
        .map(|p| p["name"].as_str().unwrap())
        .collect();
    assert_eq!(
        names,
        [
            "review-current-file",
            "explain-selection",
            "summarize-notes"
        ]
    );
    for p in prompts {
        assert!(p["description"].as_str().is_some_and(|d| !d.is_empty()));
        assert!(p["arguments"].is_array());
    }
}

fn prompt_text(response: &Value) -> &str {
    let messages = response["result"]["messages"].as_array().unwrap();
    assert_eq!(messages.len(), 1);
    assert_eq!(messages[0]["role"], "user");
    assert_eq!(messages[0]["content"]["type"], "text");
    messages[0]["content"]["text"].as_str().unwrap()
}

#[test]
fn prompts_get_embeds_editor_state() {
    let responses = run_lines(&[
        request_line(1, "prompts/get", json!({ "name": "review-current-file" })),
        request_line(2, "prompts/get", json!({ "name": "explain-selection" })),
        request_line(3, "prompts/get", json!({ "name": "summarize-notes" })),
    ]);
    // review-current-file embeds the active tab (mock: main.rs).
    let review = prompt_text(&responses[0]);
    assert!(review.contains("main.rs"));
    assert!(review.contains("hello from notepatra"));
    // explain-selection embeds the selected text (the wire carries no tab
    // title for a selection, so none is asserted).
    let explain = prompt_text(&responses[1]);
    assert!(explain.contains("println!"));
    // summarize-notes embeds at most 3 notes: the 4th mock note is excluded.
    let summarize = prompt_text(&responses[2]);
    assert!(summarize.contains("Standup"));
    assert!(summarize.contains("Release checklist"));
    assert!(summarize.contains("Design sync"));
    assert!(!summarize.contains("old ideas"));
    assert!(summarize.contains("1 more note"));
    for r in &responses {
        assert!(r["result"]["description"].as_str().is_some());
    }
}

#[test]
fn unknown_prompt_is_invalid_params_error() {
    let responses = run_lines(&[
        request_line(1, "prompts/get", json!({ "name": "no-such-prompt" })),
        request_line(2, "prompts/get", json!({})),
    ]);
    for r in &responses {
        assert_eq!(r["error"]["code"], -32602, "expected -32602 in {r}");
    }
    assert!(responses[0]["error"]["message"]
        .as_str()
        .unwrap()
        .contains("unknown prompt: no-such-prompt"));
}

// ---------------------------------------------------------------------------
// Write tools (v0.1.118) — approval-gated in the editor
// ---------------------------------------------------------------------------

const APPROVAL_SENTENCE: &str = "Requires the user to click Approve on a card inside Notepatra; \
     the call blocks until they respond (up to 2 minutes) and returns an error if denied \
     or timed out.";

#[test]
fn write_tool_descriptions_state_the_approval_gate() {
    let responses =
        run_lines(&[json!({ "jsonrpc": "2.0", "id": 1, "method": "tools/list" }).to_string()]);
    let tools = responses[0]["result"]["tools"].as_array().unwrap();
    assert_eq!(tools.len(), 136);
    // Derived from the tier table, so a new write tool is covered by default.
    let write_tools = notepatra_mcp::tools::WRITE_TOOLS;
    for tool in tools {
        let name = tool["name"].as_str().unwrap();
        let description = tool["description"].as_str().unwrap();
        if write_tools.contains(&name) {
            assert!(
                description.contains(APPROVAL_SENTENCE),
                "{name} must state the approval gate: {description}"
            );
        } else {
            assert!(
                !description.contains("click Approve"),
                "read tool {name} must not claim an approval gate"
            );
        }
    }
    // search_project documents the server-side result cap.
    let search = tools
        .iter()
        .find(|t| t["name"] == "search_project")
        .unwrap();
    assert!(search["description"]
        .as_str()
        .unwrap()
        .contains("caps results at 200"));
}

#[test]
fn write_tools_happy_paths() {
    let responses = run_lines(&[
        call_line(
            1,
            "insert_text",
            json!({ "text": "// header\n", "tab_index": 0, "line": 1, "col": 1 }),
        ),
        call_line(2, "read_tab", json!({ "tab_index": 0 })),
        call_line(
            3,
            "replace_selection",
            json!({ "text": "eprintln!(\"replaced\");" }),
        ),
        call_line(4, "read_tab", json!({ "tab_index": 0 })),
        call_line(
            5,
            "apply_edit",
            json!({ "find": "lexer", "replace": "parser", "tab_index": 1 }),
        ),
        call_line(
            6,
            "apply_edit",
            json!({ "find": "- ", "replace": "* ", "tab_index": 1, "all": true }),
        ),
        call_line(7, "read_tab", json!({ "tab_index": 1 })),
        call_line(8, "save_tab", json!({ "tab_index": 1 })),
        call_line(9, "list_open_tabs", json!({})),
    ]);
    for r in &responses {
        assert_eq!(r["result"]["isError"], false, "unexpected error in {r}");
    }
    // insert_text echoes the resolved tab.
    let inserted = json_of(&responses[0]);
    assert_eq!(inserted["ok"], true);
    assert_eq!(inserted["tab_index"], 0);
    assert!(text_of(&responses[1]).starts_with("// header\nfn main()"));
    // replace_selection swaps the selected text in the active tab.
    assert_eq!(json_of(&responses[2]), json!({ "ok": true }));
    let after_replace = text_of(&responses[3]);
    assert!(after_replace.contains("eprintln!(\"replaced\");"));
    assert!(!after_replace.contains("println!(\"hello"));
    // apply_edit: first-only by default, all:true replaces every occurrence.
    let first_only = json_of(&responses[4]);
    assert_eq!(first_only["ok"], true);
    assert_eq!(first_only["count"], 1);
    let all = json_of(&responses[5]);
    assert_eq!(all["ok"], true);
    assert_eq!(all["count"], 2);
    let notes_tab = text_of(&responses[6]);
    assert!(notes_tab.contains("parser edge case"));
    assert!(notes_tab.contains("* fix"));
    assert!(notes_tab.contains("* ship"));
    // save_tab clears the modified flag (the user-visible contract).
    assert_eq!(json_of(&responses[7]), json!({ "ok": true }));
    let tabs = json_of(&responses[8]);
    assert_eq!(tabs[1]["modified"], false);
}

// v0.1.121 (issue #4): save_tab with a path is a "Save As" — the tab adopts
// the new absolute path and basename title; a relative path is rejected.
#[test]
fn save_tab_with_path_is_a_save_as() {
    let responses = run_lines(&[
        call_line(
            1,
            "save_tab",
            json!({ "tab_index": 2, "path": "/tmp/exported.txt" }),
        ),
        call_line(2, "list_open_tabs", json!({})),
        call_line(
            3,
            "save_tab",
            json!({ "tab_index": 2, "path": "relative/x.txt" }),
        ),
    ]);
    assert_eq!(responses[0]["result"]["isError"], false);
    let tabs = json_of(&responses[1]);
    assert_eq!(tabs[2]["path"], "/tmp/exported.txt");
    assert_eq!(tabs[2]["title"], "exported.txt");
    // A relative path fails with the verbatim editor error.
    assert_eq!(responses[2]["result"]["isError"], true);
    assert!(text_of(&responses[2]).contains("must be absolute"));
}

// v0.1.121 (issue #5): select_range moves the selection (ACT, no card); a
// following get_selection reflects the spanned text, and an out-of-range line
// errors.
#[test]
fn select_range_moves_the_selection() {
    let responses = run_lines(&[
        call_line(
            1,
            "select_range",
            json!({ "tab_index": 0, "start_line": 1, "start_col": 1,
                    "end_line": 1, "end_col": 3 }),
        ),
        call_line(2, "get_selection", json!({})),
        call_line(
            3,
            "select_range",
            json!({ "tab_index": 0, "start_line": 99, "start_col": 1,
                    "end_line": 99, "end_col": 2 }),
        ),
    ]);
    assert_eq!(responses[0]["result"]["isError"], false);
    // tab 0 content starts "fn main() {" — cols 1..3 (exclusive) select "fn".
    let sel = json_of(&responses[1]);
    assert_eq!(sel["tab_index"], 0);
    assert_eq!(sel["text"], "fn");
    // A line past the buffer end is a verbatim editor error.
    assert_eq!(responses[2]["result"]["isError"], true);
    assert!(text_of(&responses[2]).contains("could not select range"));
}

#[test]
fn denied_write_tools_return_the_verbatim_error() {
    let mut editor = MockEditor::default();
    editor.set_approval(ApprovalMode::Deny);
    let responses = run_lines_with(
        editor,
        &[
            call_line(1, "insert_text", json!({ "text": "x" })),
            call_line(2, "replace_selection", json!({ "text": "x" })),
            call_line(3, "apply_edit", json!({ "find": "a", "replace": "b" })),
            call_line(4, "save_tab", json!({})),
            // Read tools are NOT approval-gated: they keep working on deny.
            call_line(5, "read_tab", json!({ "tab_index": 0 })),
        ],
    );
    for r in &responses[..4] {
        assert_eq!(r["result"]["isError"], true, "expected isError in {r}");
        assert_eq!(text_of(r), "denied by user");
        assert!(r.get("error").is_none());
    }
    assert_eq!(responses[4]["result"]["isError"], false);
}

#[test]
fn timed_out_approvals_return_the_verbatim_error() {
    let mut editor = MockEditor::default();
    editor.set_approval(ApprovalMode::Timeout);
    let responses = run_lines_with(
        editor,
        &[
            call_line(1, "insert_text", json!({ "text": "x" })),
            call_line(2, "replace_selection", json!({ "text": "x" })),
            call_line(3, "apply_edit", json!({ "find": "a", "replace": "b" })),
            call_line(4, "save_tab", json!({})),
        ],
    );
    for r in &responses {
        assert_eq!(r["result"]["isError"], true, "expected isError in {r}");
        assert_eq!(text_of(r), "approval timed out");
    }
}

#[test]
fn write_tools_malformed_arguments_are_invalid_params_errors() {
    let responses = run_lines(&[
        call_line(1, "insert_text", json!({})), // missing text
        call_line(2, "insert_text", json!({ "text": "x", "line": 0 })), // line < 1
        call_line(3, "insert_text", json!({ "text": "x", "col": 0 })), // col < 1
        call_line(4, "insert_text", json!({ "text": 7 })), // mistyped
        call_line(5, "replace_selection", json!({})), // missing text
        call_line(6, "apply_edit", json!({ "find": "a" })), // missing replace
        call_line(
            7,
            "apply_edit",
            json!({ "find": "a", "replace": "b", "all": 1 }),
        ), // mistyped all
        call_line(8, "save_tab", json!({ "tab_index": -1 })), // negative
        call_line(9, "save_tab", json!({ "bogus": true })), // extra key
    ]);
    for r in &responses {
        assert_eq!(r["error"]["code"], -32602, "expected -32602 in {r}");
    }
}

#[test]
fn write_tool_errors_on_bad_tabs_are_iserror_results() {
    let responses = run_lines(&[
        call_line(1, "insert_text", json!({ "text": "x", "tab_index": 99 })),
        call_line(2, "save_tab", json!({ "tab_index": 99 })),
    ]);
    for r in &responses {
        assert_eq!(r["result"]["isError"], true, "expected isError in {r}");
        assert!(text_of(r).contains("no tab at index 99"));
    }
}

// ---------------------------------------------------------------------------
// E2E-report gap fixes (v0.1.118)
// ---------------------------------------------------------------------------

#[test]
fn truncated_reads_carry_the_marker_in_tool_and_resource_text() {
    let mut editor = MockEditor::default();
    editor.simulate_truncated_tab(0);
    let responses = run_lines_with(
        editor,
        &[
            call_line(1, "read_tab", json!({ "tab_index": 0 })),
            request_line(2, "resources/read", json!({ "uri": "notepatra://tab/0" })),
            // An untruncated tab must NOT carry the marker.
            call_line(3, "read_tab", json!({ "tab_index": 1 })),
        ],
    );
    // v0.1.127 (NP-10): the marker states the REAL numbers. It used to be the
    // fixed string "[truncated at 5 MB]", which was a lie whenever max_bytes
    // was what actually capped the read — and the tool result is plain text,
    // so the marker is the only place those counts can live.
    let marked = text_of(&responses[0]);
    assert!(
        marked.contains("[truncated: showing "),
        "no marker: {marked:?}"
    );
    assert!(
        marked.contains(" characters"),
        "marker lacks counts: {marked:?}"
    );
    assert!(
        !marked.contains("5 MB"),
        "marker still claims the 5 MB ceiling: {marked:?}"
    );
    assert!(responses[1]["result"]["contents"][0]["text"]
        .as_str()
        .unwrap()
        .contains("[truncated: showing "));
    assert!(!text_of(&responses[2]).contains("[truncated"));
}

#[test]
fn duplicate_note_basenames_fall_back_to_encoded_full_paths() {
    let mut editor = MockEditor::default();
    editor.add_note(
        "Standup (archived)",
        "/home/user/Documents/Notepatra/Noter/archive/standup-2026-07-15.html",
        "archived standup\n",
    );
    let archived_uri = format!(
        "notepatra://note/{}",
        "/home/user/Documents/Notepatra/Noter/archive/standup-2026-07-15.html".replace('/', "%2F")
    );
    let original_uri = format!(
        "notepatra://note/{}",
        "/home/user/Documents/Notepatra/Noter/standup-2026-07-15.html".replace('/', "%2F")
    );
    let responses = run_lines_with(
        editor,
        &[
            request_line(1, "resources/list", json!({})),
            request_line(2, "resources/read", json!({ "uri": archived_uri.clone() })),
            request_line(3, "resources/read", json!({ "uri": original_uri.clone() })),
            // The ambiguous basename URI resolves to neither collided note.
            request_line(
                4,
                "resources/read",
                json!({ "uri": "notepatra://note/standup-2026-07-15.html" }),
            ),
        ],
    );
    let resources = responses[0]["result"]["resources"].as_array().unwrap();
    // 3 tabs + 5 notes.
    assert_eq!(resources.len(), 8);
    let uris: Vec<&str> = resources
        .iter()
        .map(|r| r["uri"].as_str().unwrap())
        .collect();
    assert!(uris.contains(&original_uri.as_str()), "uris: {uris:?}");
    assert!(uris.contains(&archived_uri.as_str()), "uris: {uris:?}");
    assert!(
        !uris.contains(&"notepatra://note/standup-2026-07-15.html"),
        "colliding basename must not be listed bare: {uris:?}"
    );
    // Non-colliding notes keep their basename URIs.
    assert!(uris.contains(&"notepatra://note/release-checklist.html"));
    assert!(responses[1]["result"]["contents"][0]["text"]
        .as_str()
        .unwrap()
        .contains("archived standup"));
    assert!(responses[2]["result"]["contents"][0]["text"]
        .as_str()
        .unwrap()
        .contains("shipped lexer fix"));
    assert_eq!(responses[3]["error"]["code"], -32002);
}

#[test]
fn serverinfo_version_env_override_wins() {
    let _guard = VERSION_ENV_LOCK.lock().unwrap_or_else(|e| e.into_inner());
    std::env::set_var("NOTEPATRA_MCP_VERSION", "9.9.9-test");
    let responses = run_lines(&[initialize_line(1, LATEST_PROTOCOL_VERSION)]);
    std::env::remove_var("NOTEPATRA_MCP_VERSION");
    assert_eq!(
        responses[0]["result"]["serverInfo"]["version"],
        "9.9.9-test"
    );
}

// ---------------------------------------------------------------------------
// v0.1.119 "MCP depth" — 13 new tools + regex flag
// ---------------------------------------------------------------------------

const RELEASE_NOTE: &str = "/home/user/Documents/Notepatra/Noter/release-checklist.html";

#[test]
fn v0119_read_tools_happy_paths() {
    let responses = run_lines(&[
        call_line(1, "list_reminders", json!({})),
        call_line(2, "git_status", json!({})),
        call_line(3, "git_diff", json!({})),
        call_line(4, "git_diff", json!({ "path": "src/tools.rs" })),
        call_line(5, "git_log", json!({})),
        call_line(6, "git_log", json!({ "limit": 2 })),
        call_line(7, "git_show", json!({ "ref": "4d32cc8" })),
        call_line(8, "git_branch", json!({})),
        call_line(9, "validate_npd", json!({ "source": "node a\nnode b\n" })),
        call_line(10, "run_sql", json!({ "sql": "SELECT id, name FROM t" })),
    ]);
    for r in &responses {
        assert_eq!(r["result"]["isError"], false, "unexpected error in {r}");
    }
    // list_reminders: four temporal buckets, each bound to a note file
    // (bridge keys: note_file / note_title).
    let reminders = json_of(&responses[0]);
    let list = reminders["reminders"].as_array().unwrap();
    assert_eq!(list.len(), 4);
    let buckets: Vec<&str> = list.iter().map(|r| r["bucket"].as_str().unwrap()).collect();
    assert_eq!(buckets, ["Overdue", "Today", "This week", "Later"]);
    assert!(list[0]["note_file"].as_str().unwrap().ends_with(".html"));
    assert!(list[0]["note_title"].as_str().is_some());
    assert!(list[0]["due_iso"].as_str().unwrap().contains('T'));
    // git verbs: raw CLI text under a single "output" key.
    assert!(json_of(&responses[1])["output"]
        .as_str()
        .unwrap()
        .contains("branch"));
    assert!(json_of(&responses[2])["output"]
        .as_str()
        .unwrap()
        .contains("diff --git"));
    assert!(json_of(&responses[3])["output"]
        .as_str()
        .unwrap()
        .contains("src/tools.rs"));
    // git_log: default limit returns text; limit=2 caps to two lines.
    assert!(!json_of(&responses[4])["output"]
        .as_str()
        .unwrap()
        .is_empty());
    let log2 = json_of(&responses[5]);
    assert_eq!(log2["output"].as_str().unwrap().trim().lines().count(), 2);
    // git_show: echoes the ref inside the output text.
    assert!(json_of(&responses[6])["output"]
        .as_str()
        .unwrap()
        .contains("4d32cc8"));
    // git_branch: output lists branches.
    assert!(json_of(&responses[7])["output"]
        .as_str()
        .unwrap()
        .contains("main"));
    // validate_npd on clean source: valid, no errors.
    let npd = json_of(&responses[8]);
    assert_eq!(npd["valid"], true);
    assert!(npd["errors"].as_array().unwrap().is_empty());
    // run_sql SELECT: columns + rows + truncated + engine.
    let sql = json_of(&responses[9]);
    assert_eq!(sql["columns"], json!(["id", "name"]));
    assert_eq!(sql["truncated"], false);
    assert!(sql["engine"].as_str().is_some());
    assert_eq!(sql["rows"].as_array().unwrap().len(), 2);
}

#[test]
fn validate_npd_reports_parse_errors_and_reads_a_tab() {
    let responses = run_lines(&[
        // Source with a malformed "!!" directive on line 2.
        call_line(
            1,
            "validate_npd",
            json!({ "source": "ok line\n!! bad directive\n" }),
        ),
        // Also works against an open tab (the mock's main.rs at index 0).
        call_line(2, "validate_npd", json!({ "tab_index": 0 })),
    ]);
    let npd = json_of(&responses[0]);
    assert_eq!(npd["valid"], false);
    let errors = npd["errors"].as_array().unwrap();
    assert_eq!(errors.len(), 1);
    assert_eq!(errors[0]["line"], 2);
    assert_eq!(errors[0]["message"], "unknown directive");
    // Reading a tab's (valid) content parses clean.
    assert_eq!(json_of(&responses[1])["valid"], true);
}

#[test]
fn validate_npd_requires_exactly_one_selector() {
    let responses = run_lines(&[
        call_line(1, "validate_npd", json!({})), // neither
        call_line(2, "validate_npd", json!({ "tab_index": 0, "source": "x" })), // both
    ]);
    for r in &responses {
        assert_eq!(r["error"]["code"], -32602, "expected -32602 in {r}");
    }
}

#[test]
fn run_sql_rejects_non_select_statements() {
    let responses = run_lines(&[
        call_line(1, "run_sql", json!({ "sql": "UPDATE t SET x = 1" })),
        call_line(2, "run_sql", json!({ "sql": "DROP TABLE t" })),
    ]);
    for r in &responses {
        assert_eq!(r["result"]["isError"], true, "expected isError in {r}");
        assert!(text_of(r).contains("SELECT"));
    }
}

#[test]
fn open_note_opens_a_tab_and_errors_on_unknown() {
    let responses = run_lines(&[
        call_line(1, "open_note", json!({ "file": RELEASE_NOTE })),
        call_line(2, "open_note", json!({ "file": "/no/such/note.html" })),
    ]);
    let opened = json_of(&responses[0]);
    assert_eq!(opened["opened"], true);
    // Bridge shape: {opened, title}.
    assert!(opened["title"].as_str().is_some());
    assert_eq!(responses[1]["result"]["isError"], true);
    assert!(text_of(&responses[1]).contains("no note named"));
}

#[test]
fn v0119_write_tools_happy_paths() {
    let mut editor = MockEditor::default();
    let diagram = editor.add_diagram_tab("flow.npd", "diagram flow\n");
    let responses = run_lines_with(
        editor,
        &[
            call_line(
                1,
                "create_note",
                json!({ "title": "New Note", "body": "hello body" }),
            ),
            call_line(
                2,
                "append_note",
                json!({ "file": RELEASE_NOTE, "text": "\n- one more" }),
            ),
            call_line(
                3,
                "set_reminder",
                json!({ "file": RELEASE_NOTE, "due_iso": "2026-07-20T09:00:00Z" }),
            ),
            // v0.1.133: the mock, like the bridge, exports Diagram tabs only.
            call_line(
                4,
                "export_diagram",
                json!({ "tab_id": diagram, "path": "/tmp/out.png", "format": "png" }),
            ),
            // The created note now exists and is readable.
            call_line(5, "list_reminders", json!({})),
        ],
    );
    for r in &responses {
        assert_eq!(r["result"]["isError"], false, "unexpected error in {r}");
    }
    // Bridge write-verb result shapes (v0.1.119, byte-exact with mcp_bridge).
    let created = json_of(&responses[0]);
    assert!(created["file"].as_str().unwrap().ends_with(".html"));
    assert!(created["file"].as_str().unwrap().contains("Noter"));
    assert_eq!(created["title"], "New Note");
    assert_eq!(json_of(&responses[1]), json!({ "file": RELEASE_NOTE }));
    assert_eq!(
        json_of(&responses[2]),
        json!({ "file": RELEASE_NOTE, "due_iso": "2026-07-20T09:00:00Z" })
    );
    assert_eq!(json_of(&responses[3]), json!({ "path": "/tmp/out.png" }));
    // set_reminder added a fifth reminder.
    assert_eq!(
        json_of(&responses[4])["reminders"]
            .as_array()
            .unwrap()
            .len(),
        5
    );
}

#[test]
fn v0119_write_tool_descriptions_state_the_approval_gate() {
    // Belt-and-suspenders alongside the count test: the four new write tools
    // carry the exact approval sentence.
    let responses =
        run_lines(&[json!({ "jsonrpc": "2.0", "id": 1, "method": "tools/list" }).to_string()]);
    let tools = responses[0]["result"]["tools"].as_array().unwrap();
    for name in [
        "create_note",
        "append_note",
        "set_reminder",
        "export_diagram",
    ] {
        let tool = tools.iter().find(|t| t["name"] == name).unwrap();
        assert!(
            tool["description"]
                .as_str()
                .unwrap()
                .contains(APPROVAL_SENTENCE),
            "{name} must state the approval gate"
        );
    }
    // The new read/act tools must NOT claim an approval gate.
    for name in ["list_reminders", "git_status", "run_sql", "open_note"] {
        let tool = tools.iter().find(|t| t["name"] == name).unwrap();
        assert!(
            !tool["description"]
                .as_str()
                .unwrap()
                .contains("click Approve"),
            "{name} must not claim an approval gate"
        );
    }
}

#[test]
fn v0119_write_tools_denied_and_timed_out_pass_through_verbatim() {
    for (mode, expected) in [
        (ApprovalMode::Deny, "denied by user"),
        (ApprovalMode::Timeout, "approval timed out"),
    ] {
        let mut editor = MockEditor::default();
        editor.set_approval(mode);
        let diagram = editor.add_diagram_tab("flow.npd", "diagram flow\n");
        let responses = run_lines_with(
            editor,
            &[
                call_line(1, "create_note", json!({ "title": "t", "body": "b" })),
                call_line(
                    2,
                    "append_note",
                    json!({ "file": RELEASE_NOTE, "text": "x" }),
                ),
                call_line(
                    3,
                    "set_reminder",
                    json!({ "file": RELEASE_NOTE, "due_iso": "2026-07-20T09:00:00Z" }),
                ),
                call_line(
                    4,
                    "export_diagram",
                    json!({ "tab_id": diagram, "path": "/tmp/o.pdf", "format": "pdf" }),
                ),
            ],
        );
        for r in &responses {
            assert_eq!(r["result"]["isError"], true, "expected isError in {r}");
            assert_eq!(text_of(r), expected);
        }
    }
}

#[test]
fn v0119_write_tools_malformed_arguments_are_invalid_params() {
    let responses = run_lines(&[
        call_line(1, "create_note", json!({ "title": "t" })), // missing body
        call_line(2, "append_note", json!({ "file": RELEASE_NOTE })), // missing text
        call_line(3, "set_reminder", json!({ "file": RELEASE_NOTE })), // missing due_iso
        call_line(
            4,
            "export_diagram",
            json!({ "tab_index": 0, "path": "/tmp/o.gif", "format": "GIF!" }),
        ), // not a format name (the editor judges real names: see below)
        call_line(
            5,
            "export_diagram",
            json!({ "path": "/tmp/o.png", "format": "png" }),
        ), // missing tab_index
        call_line(8, "run_sql", json!({})),                   // missing sql
        call_line(9, "open_note", json!({ "file": 3 })),      // mistyped
        call_line(10, "list_reminders", json!({ "bogus": 1 })), // extra key
    ]);
    for r in &responses {
        assert_eq!(r["error"]["code"], -32602, "expected -32602 in {r}");
    }
    // v0.1.141: git tools answer bad arguments with a structured tool error
    // (error_kind invalid_arguments + next_step) instead of -32602.
    let responses = run_lines(&[
        call_line(6, "git_show", json!({})),            // missing ref
        call_line(7, "git_log", json!({ "limit": 0 })), // < 1
    ]);
    for r in &responses {
        assert_eq!(r["result"]["isError"], true, "expected a tool error: {r}");
        let e: Value = serde_json::from_str(text_of(r)).unwrap();
        assert_eq!(e["error_kind"], "invalid_arguments", "{r}");
        assert!(e["next_step"].as_str().is_some_and(|s| !s.is_empty()));
    }
}

#[test]
fn regex_flag_is_validated_on_find_and_search() {
    let responses = run_lines(&[
        // Valid regex flag: accepted (mock falls back to substring matching).
        call_line(
            1,
            "find_in_tab",
            json!({ "query": "main", "tab_index": 0, "regex": true }),
        ),
        call_line(
            2,
            "search_project",
            json!({ "query": "lexer", "regex": true }),
        ),
        // Invalid patterns: the server rejects them as tool errors.
        call_line(
            3,
            "find_in_tab",
            json!({ "query": "unbalanced(", "tab_index": 0, "regex": true }),
        ),
        call_line(
            4,
            "search_project",
            json!({ "query": "bad[", "regex": true }),
        ),
        // regex:false (default) never validates — a bare "(" is a literal.
        call_line(
            5,
            "find_in_tab",
            json!({ "query": "(", "tab_index": 0, "regex": false }),
        ),
    ]);
    assert_eq!(responses[0]["result"]["isError"], false);
    assert_eq!(responses[1]["result"]["isError"], false);
    assert_eq!(responses[2]["result"]["isError"], true);
    assert!(text_of(&responses[2]).contains("invalid regular expression"));
    assert_eq!(responses[3]["result"]["isError"], true);
    assert!(text_of(&responses[3]).contains("invalid regular expression"));
    assert_eq!(responses[4]["result"]["isError"], false);
}

#[test]
fn search_project_clamps_max_results_to_200() {
    // 250 matching lines in a fresh tab; asking for 1000 must clamp to the
    // editor's 200-result cap and flag truncation.
    let body = (0..250)
        .map(|i| format!("zz {i}"))
        .collect::<Vec<_>>()
        .join("\n");
    let responses = run_lines(&[
        call_line(1, "new_tab", json!({ "text": body })),
        call_line(
            2,
            "search_project",
            json!({ "query": "zz", "max_results": 1000 }),
        ),
    ]);
    let hits = json_of(&responses[1]);
    assert_eq!(hits["results"].as_array().unwrap().len(), 200);
    assert_eq!(hits["truncated"], true);
}

#[test]
fn p0a_list_languages_and_get_capabilities() {
    let responses = run_lines(&[
        initialize_line(1, LATEST_PROTOCOL_VERSION),
        call_line(2, "list_languages", json!({})),
        call_line(3, "get_capabilities", json!({})),
        call_line(4, "get_capabilities", json!({ "bogus": 1 })),
    ]);
    // list_languages: canonical tokens, exact case.
    assert_eq!(responses[1]["result"]["isError"], false);
    let langs: Value = json_of(&responses[1]);
    let arr = langs["languages"].as_array().unwrap();
    assert_eq!(arr[0], "Plain Text");
    assert!(arr.iter().any(|l| l == "Python"));
    assert!(arr.iter().any(|l| l == "C++"));
    // get_capabilities: editor fields pass through; tool_count and tiers are
    // injected by the tool layer and MUST match the definitions list.
    assert_eq!(responses[2]["result"]["isError"], false);
    let caps: Value = serde_json::from_str(text_of(&responses[2])).unwrap();
    let expected = notepatra_mcp::tools::definitions()
        .as_array()
        .unwrap()
        .len();
    assert_eq!(caps["tool_count"], expected as u64);
    assert_eq!(caps["tool_count"], 136);
    assert_eq!(caps["tiers"]["read"], 49); // v0.1.141: +3 git reads
    assert_eq!(caps["tiers"]["act"], 22); // +2 non-modal windows, test_connection
    assert_eq!(caps["tiers"]["write"], 65); // v0.1.141: +14 git writes
                                            // v0.1.133: export_diagram's accepted formats come from the editor.
    assert!(caps["diagram_export_formats"]
        .as_array()
        .is_some_and(|a| !a.is_empty()));
    assert!(caps["features"]["duckdb"].is_boolean());
    assert!(caps["features"]["webengine"].is_boolean());
    assert!(caps["features"]["noter"].is_boolean());
    assert_eq!(caps["edition"], "Lite"); // mock's canned edition
                                         // Extra argument → -32602 (additionalProperties: false enforced).
    assert_eq!(responses[3]["error"]["code"], -32602);
}

#[test]
fn p0a_tier_lists_partition_the_tool_surface() {
    use notepatra_mcp::tools::{definitions, ACT_TOOLS, READ_TOOLS, WRITE_TOOLS};
    let defs = definitions();
    let names: std::collections::BTreeSet<String> = defs
        .as_array()
        .unwrap()
        .iter()
        .map(|t| t["name"].as_str().unwrap().to_string())
        .collect();
    let mut tiered: Vec<&str> = Vec::new();
    tiered.extend(READ_TOOLS);
    tiered.extend(ACT_TOOLS);
    tiered.extend(WRITE_TOOLS);
    // No tool in two tiers, no tool untiered, no phantom tier entry.
    assert_eq!(tiered.len(), names.len());
    let tiered_set: std::collections::BTreeSet<String> =
        tiered.iter().map(|s| s.to_string()).collect();
    assert_eq!(tiered_set, names);
}

#[test]
fn phase1_diagram_and_noter_tools() {
    let responses = run_lines(&[
        initialize_line(1, LATEST_PROTOCOL_VERSION),
        call_line(
            2,
            "create_diagram",
            json!({ "source": "diagram flow\n", "title": "flow" }),
        ),
        call_line(3, "get_diagram_source", json!({ "tab_index": 3 })),
        call_line(
            4,
            "set_diagram_source",
            json!({ "tab_index": 3, "source": "diagram er\n" }),
        ),
        call_line(5, "get_diagram_source", json!({ "tab_index": 3 })),
        call_line(6, "get_diagram_source", json!({ "tab_index": 0 })), // not a diagram
        call_line(7, "create_diagram", json!({ "source": "!!bad\n" })), // invalid still creates
        call_line(8, "open_noter", json!({})),
    ]);
    let created = json_of(&responses[1]);
    assert_eq!(created["tab_index"], 3);
    assert_eq!(created["valid"], true);
    assert_eq!(json_of(&responses[2])["source"], "diagram flow\n");
    let set = json_of(&responses[3]);
    assert_eq!(set["ok"], true);
    assert_eq!(set["tab_index"], 3);
    assert_eq!(set["valid"], true);
    assert_eq!(json_of(&responses[4])["source"], "diagram er\n");
    assert_eq!(responses[5]["result"]["isError"], true);
    assert!(text_of(&responses[5]).contains("not a diagram"));
    let bad = json_of(&responses[6]);
    assert_eq!(bad["valid"], false);
    assert!(bad["errors"].as_array().is_some_and(|e| !e.is_empty()));
    assert_eq!(json_of(&responses[7])["opened"], true);
}

#[test]
fn phase1_set_diagram_source_is_approval_gated_but_create_is_not() {
    let mut editor = MockEditor::default();
    editor.set_approval(ApprovalMode::Deny);
    let responses = run_lines_with(
        editor,
        &[
            call_line(1, "create_diagram", json!({ "source": "diagram flow\n" })), // ACT: unaffected
            call_line(
                2,
                "set_diagram_source",
                json!({ "tab_index": 3, "source": "x" }),
            ),
        ],
    );
    assert_eq!(responses[0]["result"]["isError"], false);
    assert_eq!(responses[1]["result"]["isError"], true);
    assert_eq!(text_of(&responses[1]), "denied by user");
}

#[test]
fn phase1_malformed_arguments_are_invalid_params() {
    let responses = run_lines(&[
        call_line(1, "get_diagram_source", json!({})), // missing tab_index
        call_line(2, "set_diagram_source", json!({ "tab_index": 0 })), // missing source
        call_line(3, "create_diagram", json!({ "source": 7 })), // mistyped
        call_line(4, "open_noter", json!({ "bogus": true })), // extra key
    ]);
    for r in &responses {
        assert_eq!(r["error"]["code"], -32602, "expected -32602 in {r}");
    }
}

// ---------------------------------------------------------------------------
// Phase 2 — data-analyst + charts (7 new tools, 41 → 48)
// ---------------------------------------------------------------------------

#[test]
fn phase2_data_tools_happy_paths() {
    let responses = run_lines(&[
        call_line(1, "list_connections", json!({})),
        call_line(
            2,
            "run_query",
            json!({ "connection_name": "demo", "sql": "SELECT id, name FROM t" }),
        ),
        call_line(3, "list_tables", json!({ "connection_name": "demo" })),
        call_line(4, "open_data_analyst", json!({})),
    ]);
    for r in &responses {
        assert_eq!(r["result"]["isError"], false, "unexpected error in {r}");
    }
    // list_connections: sanitized entry, NO password leak.
    let conns = json_of(&responses[0]);
    let list = conns["connections"].as_array().unwrap();
    assert_eq!(list[0]["name"], "demo");
    assert_eq!(list[0]["read_only"], true);
    assert!(list[0].get("password").is_none());
    // run_query over a saved connection: columns + rows + engine.
    let q = json_of(&responses[1]);
    assert_eq!(q["columns"], json!(["id", "name"]));
    assert_eq!(q["rows"].as_array().unwrap().len(), 2);
    assert!(q["engine"].as_str().is_some());
    // list_tables.
    let t = json_of(&responses[2]);
    assert!(t["tables"].as_array().unwrap().contains(&json!("invoices")));
    // open_data_analyst.
    assert_eq!(json_of(&responses[3])["opened"], true);
}

#[test]
fn phase2_run_query_rejects_mutations_and_unknown_connections() {
    let responses = run_lines(&[
        call_line(
            1,
            "run_query",
            json!({ "connection_name": "demo", "sql": "UPDATE t SET x = 1" }),
        ),
        call_line(
            2,
            "run_query",
            json!({ "connection_name": "nope", "sql": "SELECT 1" }),
        ),
    ]);
    assert_eq!(responses[0]["result"]["isError"], true);
    assert!(text_of(&responses[0]).contains("SELECT"));
    assert_eq!(responses[1]["result"]["isError"], true);
    assert!(text_of(&responses[1]).contains("no connection named"));
}

#[test]
fn phase2_render_chart_returns_id() {
    let responses = run_lines(&[call_line(
        1,
        "render_chart",
        json!({ "spec": { "mark": "bar" }, "title": "sales" }),
    )]);
    assert_eq!(responses[0]["result"]["isError"], false);
    let c = json_of(&responses[0]);
    assert!(c["chart_id"].as_str().is_some());
    assert_eq!(c["rendered"], true);
}

#[test]
fn phase2_write_tools_approval_gate() {
    // Approve (default): both write verbs succeed.
    let responses = run_lines(&[
        call_line(
            1,
            "export_query_results",
            json!({
                "connection_name": "demo", "sql": "SELECT 1", "path": "/tmp/out.csv", "format": "csv"
            }),
        ),
        call_line(
            2,
            "export_chart",
            json!({
                "spec": { "mark": "bar" }, "path": "/tmp/chart.png", "format": "png"
            }),
        ),
    ]);
    let eqr = json_of(&responses[0]);
    assert_eq!(eqr["ok"], true);
    assert_eq!(eqr["path"], "/tmp/out.csv");
    assert_eq!(json_of(&responses[1])["path"], "/tmp/chart.png");
    // Deny: both fail with the verbatim editor error.
    let mut editor = MockEditor::default();
    editor.set_approval(ApprovalMode::Deny);
    let denied = run_lines_with(
        editor,
        &[
            call_line(
                1,
                "export_query_results",
                json!({
                    "connection_name": "demo", "sql": "SELECT 1", "path": "/tmp/out.csv", "format": "csv"
                }),
            ),
            call_line(
                2,
                "export_chart",
                json!({
                    "spec": { "mark": "bar" }, "path": "/tmp/chart.png", "format": "png"
                }),
            ),
        ],
    );
    for r in &denied {
        assert_eq!(r["result"]["isError"], true);
        assert_eq!(text_of(r), "denied by user");
    }
}

#[test]
fn phase2_malformed_arguments_are_invalid_params() {
    let responses = run_lines(&[
        call_line(1, "run_query", json!({ "connection_name": "demo" })), // missing sql
        call_line(
            2,
            "export_chart",
            json!({ "spec": { "mark": "bar" }, "path": "/tmp/x.gif", "format": "gif" }),
        ),
        call_line(3, "render_chart", json!({ "spec": "not-an-object" })), // spec not object
        call_line(
            4,
            "export_chart",
            json!({ "spec": { "mark": "bar" }, "path": "/tmp/x.png", "format": "png", "scale": 9 }),
        ),
    ]);
    for r in &responses {
        assert_eq!(r["error"]["code"], -32602, "expected -32602 in {r}");
    }
}

// ═══════════════════════════════════════════════════════════════════════
// v0.1.126 — the second-wave defects from the 0.1.125 retest.
// ═══════════════════════════════════════════════════════════════════════

/// NP-06. Without `--socket` this server fabricates everything it returns.
/// v0.1.125 said so only in `--help` — which the consumer, a language model,
/// never reads — so every mock response was `isError:false` with no marker of
/// any kind. Drop the `--socket` from a config and the assistant confidently
/// discussed three files that did not exist, on POSIX paths, on a Windows box.
#[test]
fn mock_transport_labels_every_result_as_fabricated() {
    let responses = run_lines(&[
        initialize_line(1, LATEST_PROTOCOL_VERSION),
        call_line(2, "list_open_tabs", json!({})),
        call_line(3, "app_info", json!({})),
        call_line(4, "read_tab", json!({ "tab_index": 99 })), // an ERROR result
    ]);

    // initialize is the first thing a client learns, so it says so there too.
    assert_eq!(responses[0]["result"]["serverInfo"]["mock"], true);
    assert!(responses[0]["result"]["instructions"]
        .as_str()
        .expect("instructions")
        .contains("WITHOUT --socket"));

    for r in &responses[1..] {
        let notice = mock_notice_of(r).expect("every tool result carries the notice");
        assert!(notice.contains("[MOCK DATA]"), "weak notice: {notice}");
        assert!(notice.contains("--socket"), "notice must say how to fix it");
        assert_eq!(
            r["result"]["_meta"]["mock"], true,
            "no machine-readable flag"
        );
    }

    // The notice must not have corrupted the payload: a JSON result still
    // parses. Prefixing the text (the obvious fix) would have broken every
    // JSON-returning tool on the surface to fix a labelling problem.
    let tabs = json_of(&responses[1]);
    assert_eq!(tabs.as_array().expect("tabs array").len(), 3);

    // And the mock no longer claims to be a three-releases-stale editor.
    let info = json_of(&responses[2]);
    assert_eq!(info["mock"], true);
    assert_eq!(info["version"], env!("CARGO_PKG_VERSION"));
}

/// The real transport must NOT be labelled — otherwise the marker means
/// nothing. There is no socket in a unit test, so this asserts the property
/// that decides it.
#[test]
fn only_the_mock_transport_is_labelled() {
    use notepatra_mcp::transport::socket::SocketEditor;
    use notepatra_mcp::transport::EditorTransport;
    assert!(MockEditor::default().is_mock());
    assert!(
        !SocketEditor::new().is_mock(),
        "a real editor connection must never be labelled as mock data"
    );
}

/// NP-07. The C++ bridge has sent `workspace_searched` and `scope` since
/// v0.1.125 — the changelog promised them — but the Rust `SearchResults`
/// struct declared only `results` and `truncated`, so serde dropped the rest
/// before the tool result was built and no client ever saw them.
#[test]
fn search_project_reports_the_scope_it_actually_covered() {
    let responses = run_lines(&[call_line(1, "search_project", json!({ "query": "hello" }))]);
    let r = json_of(&responses[0]);
    assert!(
        r.get("workspace_searched").is_some(),
        "workspace_searched was dropped again: {r}"
    );
    assert!(r.get("scope").is_some(), "scope was dropped again: {r}");
    // The mock walks no filesystem and must say so rather than implying a
    // project-wide search it never ran.
    assert_eq!(r["workspace_searched"], false);
    assert_eq!(r["scope"], "open_tabs_only");
}

/// NP-08. Zero matches is a successful search. Reporting it as an error — and
/// specifically as "no workspace folder is open" — states a different fact
/// about the world, and pushes the user to fix a problem that does not exist.
#[test]
fn a_search_with_no_matches_is_success_not_an_error() {
    let responses = run_lines(&[call_line(
        1,
        "search_project",
        json!({ "query": "zzz-no-such-token-zzz" }),
    )]);
    assert_eq!(
        responses[0]["result"]["isError"], false,
        "not-found was reported as an error: {}",
        responses[0]
    );
    let r = json_of(&responses[0]);
    assert_eq!(r["results"].as_array().expect("results array").len(), 0);
    assert_eq!(r["truncated"], false);
}

/// NP-10. A 2.69 MB buffer came back whole with no `truncated` flag and no way
/// to ask for less — one call could fill an assistant's entire context.
#[test]
fn read_tab_can_be_capped_by_the_caller() {
    let responses = run_lines(&[
        call_line(1, "read_tab", json!({ "tab_index": 0, "max_bytes": 5 })),
        call_line(2, "read_tab", json!({ "tab_index": 0 })),
        call_line(3, "read_tab", json!({ "tab_index": 0, "max_bytes": 0 })),
        call_line(4, "read_tab", json!({ "tab_index": 0, "max_bytes": "5" })),
    ]);
    let capped = text_of(&responses[0]);
    // The truncation marker is appended, so the TEXT is 5 chars plus it.
    assert!(
        capped.starts_with("fn ma"),
        "max_bytes was ignored: {capped:?}"
    );
    // NP-10: the marker must report the CAP that was applied, not the 5 MB
    // ceiling. "showing 5 of 47" is actionable; "truncated at 5 MB" is false.
    assert!(
        capped.contains("[truncated: showing 5 of "),
        "the marker does not report the applied cap: {capped:?}"
    );
    assert!(
        !capped.contains("5 MB"),
        "the marker still claims the 5 MB ceiling: {capped:?}"
    );
    // Vacuity guard: uncapped, the same tab returns the whole buffer, so the
    // assertions above are about max_bytes and not about a tab that is short.
    //
    // Compare CONTENT, not string length: since v0.1.127 the marker is longer
    // than this fixture's whole buffer, so a length comparison would fail on
    // a correct implementation — it was measuring the marker, not the read.
    let whole = text_of(&responses[1]);
    assert!(whole.contains("hello from notepatra"));
    assert!(
        !capped.contains("hello from notepatra"),
        "the capped read returned content past its cap: {capped:?}"
    );
    assert!(
        !whole.contains("[truncated"),
        "an uncapped read is not truncated"
    );
    // Nonsense caps are rejected rather than silently clamped.
    assert_eq!(responses[2]["error"]["code"], -32602);
    assert_eq!(responses[3]["error"]["code"], -32602);
}

/// NP-11. `title` was the selector `read_tab` always took, and `find_in_tab`
/// answered it with -32602 "unexpected argument" — the same argument, two
/// answers, on neighbouring tools.
#[test]
fn find_in_tab_accepts_the_selectors_read_tab_accepts() {
    let responses = run_lines(&[
        call_line(
            1,
            "find_in_tab",
            json!({ "title": "NOTES.md", "query": "lexer" }),
        ),
        call_line(2, "read_tab", json!({ "title": "NOTES.md" })),
        call_line(
            3,
            "find_in_tab",
            json!({ "title": "no-such-tab", "query": "x" }),
        ),
    ]);
    assert_eq!(
        responses[0]["result"]["isError"], false,
        "find_in_tab rejected a title read_tab accepts: {}",
        responses[0]
    );
    let found = json_of(&responses[0]);
    assert!(
        !found["matches"].as_array().expect("matches").is_empty(),
        "the title resolved to the wrong tab"
    );
    assert_eq!(responses[1]["result"]["isError"], false);
    // An unknown title fails the same way on both.
    assert_eq!(responses[2]["result"]["isError"], true);
}

/// NP-13. The write tier addressed tabs positionally, so an assistant that
/// read `list_open_tabs` and wrote a few seconds later could land its edit in
/// a different document — and out-of-range was the lucky case.
#[test]
fn tab_ids_are_published_and_accepted() {
    let responses = run_lines(&[
        call_line(1, "list_open_tabs", json!({})),
        call_line(2, "read_tab", json!({ "tab_id": 2 })),
        call_line(3, "read_tab", json!({ "tab_id": 99999 })),
        call_line(4, "read_tab", json!({ "tab_id": 2, "tab_index": 0 })),
    ]);
    let tabs = json_of(&responses[0]);
    let ids: Vec<i64> = tabs
        .as_array()
        .expect("tabs")
        .iter()
        .map(|t| t["id"].as_i64().expect("every tab publishes an id"))
        .collect();
    assert_eq!(ids.len(), 3);
    assert!(
        ids.iter().collect::<std::collections::HashSet<_>>().len() == 3,
        "ids must be unique: {ids:?}"
    );

    // id 2 is the second mock tab, whatever its index happens to be.
    assert_eq!(responses[1]["result"]["isError"], false);
    assert!(text_of(&responses[1]).contains("Release notes"));

    // A closed/unknown id reports what actually happened, rather than an index
    // error about a number the caller never supplied.
    assert_eq!(responses[2]["result"]["isError"], true);
    assert!(
        text_of(&responses[2]).contains("was closed"),
        "unhelpful stale-id error: {}",
        text_of(&responses[2])
    );

    // Two selectors at once is a caller bug worth reporting, not a coin flip.
    assert_eq!(responses[3]["error"]["code"], -32602);
}

/// NP-12. This server returns every entry in one page and never issues a
/// `nextCursor`, so any cursor a client sends is invalid. v0.1.125 ignored it
/// and returned the full list — indistinguishable from "your cursor was valid,
/// here is page 2", which makes a paginating client loop or double-count.
#[test]
fn an_invalid_pagination_cursor_is_rejected() {
    let responses = run_lines(&[
        json!({ "jsonrpc": "2.0", "id": 1, "method": "tools/list",
                "params": { "cursor": "bogus-cursor" } })
        .to_string(),
        json!({ "jsonrpc": "2.0", "id": 2, "method": "prompts/list",
                "params": { "cursor": "bogus-cursor" } })
        .to_string(),
        // Vacuity guard: the same calls WITHOUT a cursor must still work, or
        // this would pass against a server that had simply stopped listing.
        json!({ "jsonrpc": "2.0", "id": 3, "method": "tools/list", "params": {} }).to_string(),
        json!({ "jsonrpc": "2.0", "id": 4, "method": "prompts/list" }).to_string(),
    ]);
    assert_eq!(responses[0]["error"]["code"], -32602, "{}", responses[0]);
    assert_eq!(responses[1]["error"]["code"], -32602, "{}", responses[1]);
    assert!(!responses[2]["result"]["tools"]
        .as_array()
        .expect("tools list")
        .is_empty());
    assert!(!responses[3]["result"]["prompts"]
        .as_array()
        .expect("prompts list")
        .is_empty());
}

/// NP-13 (v0.1.127). `select_range`'s inputSchema advertised `tab_id` while
/// its `reject_extras` allow-list omitted it, so a client generating calls
/// from the published schema got `-32602 unexpected argument "tab_id"`.
///
/// The per-verb assertion below would only ever cover the verb someone
/// remembered to write it for, so this walks the WHOLE tool list and checks
/// every advertised property is actually accepted. A schema that lies is
/// worse than a missing feature: it makes correct clients fail.
#[test]
fn every_advertised_tab_selector_is_actually_accepted() {
    let responses = run_lines(&[json!({
        "jsonrpc": "2.0", "id": 1, "method": "tools/list", "params": {}
    })
    .to_string()]);
    let tools = responses[0]["result"]["tools"]
        .as_array()
        .expect("tools list");

    let mut advertising = Vec::new();
    for t in tools {
        let name = t["name"].as_str().expect("tool name");
        if t["inputSchema"]["properties"].get("tab_id").is_some() {
            advertising.push(name.to_string());
        }
    }
    // Vacuity guard: if no tool advertises tab_id, the loop below proves
    // nothing and the whole test is a no-op.
    assert!(
        advertising.len() >= 10,
        "expected most tab-taking tools to advertise tab_id, found {}: {advertising:?}",
        advertising.len()
    );

    // Call each with tab_id and assert the ARGUMENT was not rejected. A tool
    // error (isError) is fine — the tab may not suit that verb. What must not
    // happen is -32602 naming tab_id, which is the schema contradicting the
    // implementation.
    let calls: Vec<String> = advertising
        .iter()
        .enumerate()
        .map(|(i, name)| call_line(100 + i as u64, name, json!({ "tab_id": 1 })))
        .collect();
    let results = run_lines(&calls);
    for (name, r) in advertising.iter().zip(results.iter()) {
        let msg = r["error"]["message"].as_str().unwrap_or("");
        assert!(
            !msg.contains("unexpected argument \"tab_id\""),
            "{name} advertises tab_id in its schema and then rejects it: {msg}"
        );
    }
}

// ═══════════════════════════════════════════════════════════════════════
// v0.1.133 — Phase 1 contract defects.
// ═══════════════════════════════════════════════════════════════════════

/// D2: the diagram tools advertised tab_id, then required tab_index.
#[test]
fn v0133_diagram_tools_take_tab_id_or_tab_index() {
    let mut editor = MockEditor::default();
    let id = editor.add_diagram_tab("flow.npd", "diagram flow\n");
    let responses = run_lines_with(
        editor,
        &[
            json!({ "jsonrpc": "2.0", "id": 1, "method": "tools/list" }).to_string(),
            call_line(2, "get_diagram_source", json!({ "tab_id": id })),
            call_line(3, "validate_npd", json!({ "tab_id": id })),
            call_line(
                4,
                "set_diagram_source",
                json!({ "tab_id": id, "source": "diagram er\n" }),
            ),
            call_line(
                5,
                "export_diagram",
                json!({ "tab_id": id, "path": "/tmp/f.pdf", "format": "pdf" }),
            ),
            call_line(6, "get_diagram_source", json!({ "tab_index": 3 })),
            call_line(7, "get_diagram_source", json!({})),
            call_line(8, "validate_npd", json!({ "tab_id": id, "source": "x" })),
            call_line(9, "get_diagram_source", json!({ "tab_id": 424242 })),
        ],
    );
    let tools = responses[0]["result"]["tools"].as_array().unwrap();
    for name in [
        "get_diagram_source",
        "set_diagram_source",
        "export_diagram",
        "validate_npd",
    ] {
        let t = tools.iter().find(|t| t["name"] == name).unwrap();
        let req = t["inputSchema"]["required"].as_array().unwrap();
        assert!(
            !req.iter().any(|r| r == "tab_index" || r == "tab_id"),
            "{name} must not require one particular selector: {req:?}"
        );
        assert!(t["inputSchema"]["properties"].get("tab_id").is_some());
    }
    for r in &responses[1..5] {
        assert_eq!(r["result"]["isError"], false, "{r}");
    }
    assert_eq!(json_of(&responses[5])["source"], "diagram er\n");
    assert_eq!(responses[6]["error"]["code"], -32602);
    assert_eq!(responses[7]["error"]["code"], -32602);
    assert_eq!(responses[8]["result"]["isError"], true);
    assert!(text_of(&responses[8]).contains("was closed"));
}

/// D2: export_diagram's format set belongs to the editor, which names what
/// it supports when it refuses one.
#[test]
fn v0133_export_diagram_format_is_judged_by_the_editor() {
    let mut editor = MockEditor::default();
    let id = editor.add_diagram_tab("flow.npd", "diagram flow\n");
    let responses = run_lines_with(
        editor,
        &[
            call_line(
                1,
                "export_diagram",
                json!({ "tab_id": id, "path": "/tmp/f.jpeg", "format": "jpeg" }),
            ),
            call_line(
                2,
                "export_diagram",
                json!({ "tab_id": id, "path": "/tmp/f.gif", "format": "gif" }),
            ),
            call_line(
                3,
                "export_diagram",
                json!({ "tab_index": 0, "path": "/tmp/f.png", "format": "png" }),
            ),
        ],
    );
    assert_eq!(responses[0]["result"]["isError"], false);
    assert_eq!(responses[1]["result"]["isError"], true);
    assert!(text_of(&responses[1]).contains("this build supports"));
    assert!(text_of(&responses[2]).contains("not a diagram"));
}

/// D3: compare_tabs takes stable ids; a stale one is an error.
#[test]
fn v0133_compare_tabs_by_tab_id() {
    let responses = run_lines(&[
        call_line(1, "compare_tabs", json!({ "tab_id_a": 1, "tab_id_b": 2 })),
        call_line(2, "compare_tabs", json!({ "tab_id_a": 1, "index_b": 2 })),
        call_line(3, "compare_tabs", json!({ "tab_id_a": 1, "tab_id_b": 99 })),
        call_line(
            4,
            "compare_tabs",
            json!({ "tab_id_a": 1, "index_a": 0, "index_b": 1 }),
        ),
        call_line(5, "compare_tabs", json!({ "index_a": 0 })),
        call_line(6, "compare_tabs", json!({ "index_a": 0, "index_b": 1 })),
    ]);
    assert_eq!(responses[0]["result"]["isError"], false);
    assert_eq!(responses[1]["result"]["isError"], false);
    assert_eq!(responses[2]["result"]["isError"], true);
    assert!(text_of(&responses[2]).contains("was closed"));
    assert_eq!(responses[3]["error"]["code"], -32602);
    assert_eq!(responses[4]["error"]["code"], -32602);
    assert_eq!(responses[5]["result"]["isError"], false); // the old shape still works
}

/// D9: tab-creating tools return the stable id, additively.
#[test]
fn v0133_results_carry_tab_id() {
    let responses = run_lines(&[
        call_line(
            1,
            "open_file",
            json!({ "path": "/home/user/project/src/main.rs" }),
        ),
        call_line(2, "new_tab", json!({ "text": "x" })),
        call_line(3, "create_diagram", json!({})),
        call_line(4, "get_status", json!({})),
    ]);
    assert!(
        text_of(&responses[0]).contains("(tab_id 1)"),
        "{}",
        text_of(&responses[0])
    );
    assert!(json_of(&responses[1])["tab_id"].as_i64().is_some());
    assert!(json_of(&responses[2])["tab_id"].as_i64().is_some());
    assert!(json_of(&responses[3])["tab_id"].as_i64().is_some());
    // Additive: the old field is still there.
    assert!(json_of(&responses[1])["tab_index"].as_u64().is_some());
}

/// D14: the pure formatters are READ tier (no editor state is touched).
#[test]
fn v0133_formatters_are_read_tier() {
    use notepatra_mcp::tools::{ACT_TOOLS, READ_TOOLS};
    for name in ["format_json", "format_sql", "format_html"] {
        assert!(READ_TOOLS.contains(&name), "{name} must be READ");
        assert!(!ACT_TOOLS.contains(&name));
    }
}

/// D8b: a blocked Noter folder is reported in resources/list, not hidden.
#[test]
fn v0133_resources_list_reports_unlistable_notes() {
    let mut editor = MockEditor::default();
    editor.simulate_notes_error("the OS denied access to the Noter folder");
    let responses = run_lines_with(
        editor,
        &[
            request_line(1, "resources/list", json!({})),
            request_line(
                2,
                "resources/read",
                json!({ "uri": "notepatra://notes/unavailable" }),
            ),
        ],
    );
    let res = responses[0]["result"]["resources"].as_array().unwrap();
    // Tabs are still listed.
    assert!(res
        .iter()
        .any(|r| r["uri"].as_str().unwrap().starts_with("notepatra://tab/")));
    let marker = res
        .iter()
        .find(|r| r["uri"] == "notepatra://notes/unavailable")
        .expect("an explanatory resource");
    assert!(marker["description"].as_str().unwrap().contains("denied"));
    let text = responses[1]["result"]["contents"][0]["text"]
        .as_str()
        .unwrap();
    assert!(text.contains("denied"), "{text}");
}
