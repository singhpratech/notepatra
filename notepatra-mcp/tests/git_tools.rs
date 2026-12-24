// SPDX-License-Identifier: GPL-3.0-or-later
//! v0.1.141 git tools: every tool's input schema is a clean JSON Schema
//! subset any client can read, no description names a model or vendor, the
//! engine-backed git tools dispatch through the mock, destructive calls stop
//! at needs_confirm (or answer a dry run) without changing anything, and
//! every git failure is a JSON object with error_kind and next_step.

use notepatra_mcp::server::Server;
use notepatra_mcp::tools::{default_next_step, definitions, GIT_ERROR_KINDS, WRITE_TOOLS};
use notepatra_mcp::transport::mock::{ApprovalMode, MockEditor};
use notepatra_mcp::transport::EditorTransport;
use serde_json::{json, Value};

const NEW_TOOLS: &[&str] = &[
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
    "git_init",
];

fn run_on<T: EditorTransport>(editor: T, calls: &[(&str, Value)]) -> Vec<Value> {
    let lines: Vec<String> = calls
        .iter()
        .enumerate()
        .map(|(i, (name, args))| {
            json!({ "jsonrpc": "2.0", "id": i + 1, "method": "tools/call",
                    "params": { "name": name, "arguments": args } })
            .to_string()
        })
        .collect();
    let input = lines.join("\n") + "\n";
    let mut out = Vec::new();
    Server::new(editor).run(input.as_bytes(), &mut out).unwrap();
    String::from_utf8(out)
        .unwrap()
        .lines()
        .map(|l| serde_json::from_str(l).unwrap())
        .collect()
}

fn run(calls: &[(&str, Value)]) -> Vec<Value> {
    run_on(MockEditor::default(), calls)
}

fn text(r: &Value) -> &str {
    let c = r["result"]["content"]
        .as_array()
        .unwrap_or_else(|| panic!("no content: {r}"));
    c.last().unwrap()["text"].as_str().unwrap()
}

fn ok(r: &Value) -> Value {
    assert_eq!(r["result"]["isError"], false, "unexpected error: {r}");
    serde_json::from_str(text(r)).unwrap_or_else(|_| panic!("not JSON: {}", text(r)))
}

/// A git tool error: must be a JSON object with the full contract shape.
fn gerr(r: &Value) -> Value {
    assert!(
        r.get("error").is_none(),
        "JSON-RPC error instead of a tool error: {r}"
    );
    assert_eq!(r["result"]["isError"], true, "expected a tool error: {r}");
    let v: Value = serde_json::from_str(text(r))
        .unwrap_or_else(|_| panic!("tool error is not JSON: {}", text(r)));
    assert_eq!(v["ok"], false, "{v}");
    assert!(
        v["error"].as_str().is_some_and(|s| !s.trim().is_empty()),
        "{v}"
    );
    let kind = v["error_kind"].as_str().unwrap_or_default();
    assert!(
        GIT_ERROR_KINDS.contains(&kind),
        "unknown error_kind {kind:?}: {v}"
    );
    assert!(
        v["next_step"]
            .as_str()
            .is_some_and(|s| !s.trim().is_empty()),
        "{v}"
    );
    assert!(v.get("activity_id").is_some(), "{v}");
    assert!(v["can_undo"].is_boolean(), "{v}");
    v
}

fn kind(r: &Value) -> String {
    gerr(r)["error_kind"].as_str().unwrap().to_string()
}

fn with_mode(mode: ApprovalMode) -> MockEditor {
    let mut e = MockEditor::default();
    e.set_approval(mode);
    e
}

// ── (a) schema ──────────────────────────────────────────────────────────

const ALLOWED: &[&str] = &[
    "type",
    "description",
    "properties",
    "required",
    "additionalProperties",
    "enum",
    "items",
    "minimum",
    "maximum",
    "minItems",
    "maxItems",
];
const TYPES: &[&str] = &["object", "string", "integer", "number", "boolean", "array"];

/// Collects every way `s` leaves the portable subset (all at once, so one
/// run names every gap).
fn check_schema(tool: &str, at: &str, s: &Value, is_property: bool, bad: &mut Vec<String>) {
    let mut fail = |m: String| bad.push(format!("{tool} {at}: {m}"));
    let Some(o) = s.as_object() else {
        fail("schema is not an object".into());
        return;
    };
    for k in o.keys() {
        if !ALLOWED.contains(&k.as_str()) {
            fail(format!("keyword {k:?} is outside the portable subset"));
        }
    }
    match o.get("type") {
        Some(Value::String(t)) => {
            let t = t.as_str();
            if !TYPES.contains(&t) {
                fail(format!("type {t}"));
            }
            if t == "array" && !o.contains_key("items") {
                fail("array without items".into());
            }
            if o.contains_key("enum") && t != "string" {
                fail("enum on a non-string".into());
            }
            if (o.contains_key("minimum") || o.contains_key("maximum"))
                && t != "integer"
                && t != "number"
            {
                fail(format!("bounds on {t}"));
            }
            if (o.contains_key("minItems") || o.contains_key("maxItems")) && t != "array" {
                fail(format!("item bounds on {t}"));
            }
        }
        Some(t) => fail(format!("type must be one string, got {t}")),
        // No type means "any JSON value" (set_preference value); allowed.
        None => {}
    }
    if is_property
        && !o
            .get("description")
            .and_then(Value::as_str)
            .is_some_and(|d| !d.trim().is_empty())
    {
        fail("property without a description".into());
    }
    if let Some(e) = o.get("enum") {
        match e.as_array() {
            Some(e) if !e.is_empty() && e.iter().all(Value::is_string) => {}
            _ => fail("enum must be a non-empty list of strings".into()),
        }
    }
    if let (Some(lo), Some(hi)) = (o.get("minimum"), o.get("maximum")) {
        if lo.as_f64() > hi.as_f64() {
            fail("minimum > maximum".into());
        }
    }
    if let Some(props) = o.get("properties") {
        let Some(props) = props.as_object() else {
            fail("properties is not an object".into());
            return;
        };
        if let Some(req) = o.get("required") {
            for r in req.as_array().into_iter().flatten() {
                let r = r.as_str().unwrap_or_default();
                if !props.contains_key(r) {
                    fail(format!("required {r} is not a property"));
                }
            }
        }
        for (k, v) in props {
            check_schema(tool, &format!("{at}.{k}"), v, true, bad);
        }
    } else if o.contains_key("required") {
        fail("required without properties".into());
    }
    if let Some(items) = o.get("items") {
        let is_object = items.get("type").and_then(Value::as_str) == Some("object");
        if is_object && items["additionalProperties"] != false {
            bad.push(format!("{tool} {at}[]: object items must be closed"));
        }
        check_schema(tool, &format!("{at}[]"), items, is_object, bad);
    }
}

#[test]
fn every_input_schema_is_a_portable_json_schema_subset() {
    let defs = definitions();
    let tools = defs.as_array().unwrap();
    assert_eq!(tools.len(), 136);
    let mut bad = Vec::new();
    for t in tools {
        let name = t["name"].as_str().unwrap();
        let schema = &t["inputSchema"];
        if schema["type"] != "object" || schema["additionalProperties"] != false {
            bad.push(format!("{name}: top level must be a closed object"));
        }
        if !schema["properties"].is_object() || !schema["required"].is_array() {
            bad.push(format!("{name}: properties and required must be present"));
        }
        check_schema(name, "inputSchema", schema, false, &mut bad);
    }
    assert!(
        bad.is_empty(),
        "{} schema problems:\n{}",
        bad.len(),
        bad.join("\n")
    );
}

// ── (b) wording ─────────────────────────────────────────────────────────

const VENDORS: &[&str] = &[
    "claude",
    "anthropic",
    "openai",
    "chatgpt",
    "gpt",
    "gemini",
    "llama",
    "ollama",
    "mistral",
    "codex",
    "copilot",
    "deepseek",
    "qwen",
    "grok",
];

fn descriptions(v: &Value, out: &mut Vec<String>) {
    match v {
        Value::Object(o) => {
            for (k, x) in o {
                if k == "description" {
                    if let Some(s) = x.as_str() {
                        out.push(s.to_string());
                    }
                } else {
                    descriptions(x, out);
                }
            }
        }
        Value::Array(a) => a.iter().for_each(|x| descriptions(x, out)),
        _ => {}
    }
}

#[test]
fn no_description_names_a_model_or_vendor() {
    for t in definitions().as_array().unwrap() {
        let name = t["name"].as_str().unwrap();
        let mut all = Vec::new();
        descriptions(t, &mut all);
        for d in all {
            let lower = d.to_lowercase();
            for v in VENDORS {
                // Word match: "gpt" must not trip on an unrelated longer word.
                let hit = lower
                    .split(|c: char| !c.is_ascii_alphanumeric())
                    .any(|w| w == *v || (w.starts_with(v) && v.len() > 4));
                assert!(!hit, "{name}: description names {v:?}: {d}");
            }
        }
    }
}

#[test]
fn git_tool_descriptions_say_when_and_how() {
    let defs = definitions();
    for t in defs.as_array().unwrap() {
        let name = t["name"].as_str().unwrap();
        if !name.starts_with("git_") {
            continue;
        }
        let d = t["description"].as_str().unwrap();
        assert!(d.len() > 120, "{name}: description too thin");
        if WRITE_TOOLS.contains(&name) {
            assert!(d.contains("click Approve"), "{name}: approval note");
        }
        let props = t["inputSchema"]["properties"].as_object().unwrap();
        if props.contains_key("confirm") {
            assert!(d.contains("confirm"), "{name}: confirm not explained");
        }
        if props.contains_key("dry_run") {
            assert!(d.contains("dry_run"), "{name}: dry_run not explained");
        }
    }
    for n in NEW_TOOLS {
        let t = defs
            .as_array()
            .unwrap()
            .iter()
            .find(|t| t["name"] == *n)
            .unwrap_or_else(|| panic!("{n} missing"));
        assert!(
            t["description"].as_str().unwrap().contains("error_kind"),
            "{n}: must say errors carry error_kind"
        );
    }
}

// ── (c) dispatch ────────────────────────────────────────────────────────

#[test]
fn every_new_tool_dispatches_through_the_mock() {
    let r = run(&[
        ("git_activity", json!({})),
        ("git_activity", json!({ "activity_id": "mock-0000" })),
        ("git_history", json!({ "limit": 2 })),
        ("git_history", json!({ "commit": "4d32cc8" })),
        ("git_repo_info", json!({})),
        ("git_repo_info", json!({ "section": "remotes" })),
        ("git_commit", json!({ "message": "local work" })),
        (
            "git_rewrite_history",
            json!({ "steps": [{ "commit": "c000001", "op": "reword", "message": "better words" }], "confirm": true }),
        ),
        ("git_undo", json!({ "activity_id": "mock-0000" })),
        ("git_merge", json!({ "ref": "v0.1.0" })),
        ("git_revert", json!({ "commit": "0a180a9" })),
        ("git_cherry_pick", json!({ "commit": "1859cab" })),
        (
            "git_tag",
            json!({ "action": "create", "name": "v9", "message": "nine" }),
        ),
        ("git_tag", json!({ "action": "push", "name": "v9" })),
        ("git_tag", json!({ "action": "delete", "name": "v9" })),
        (
            "git_remote",
            json!({ "action": "add", "name": "upstream", "url": "https://example.invalid/up.git" }),
        ),
        (
            "git_remote",
            json!({ "action": "test", "name": "upstream" }),
        ),
        (
            "git_remote",
            json!({ "action": "rename", "name": "upstream", "new_name": "up" }),
        ),
        (
            "git_remote",
            json!({ "action": "set_url", "name": "up", "url": "git@example.invalid:up.git" }),
        ),
        ("git_remote", json!({ "action": "remove", "name": "up" })),
        ("git_remote_branch", json!({ "action": "publish" })),
        (
            "git_remote_branch",
            json!({ "action": "track", "branch": "origin/feature/lexer", "local_name": "lexer2", "switch": false }),
        ),
        (
            "git_remote_branch",
            json!({ "action": "delete", "branch": "feature/lexer", "confirm": true }),
        ),
        (
            "git_branch_manage",
            json!({ "action": "rename", "name": "lexer2", "new_name": "lexer3" }),
        ),
        (
            "git_branch_manage",
            json!({ "action": "set_upstream", "name": "main", "upstream": "origin/main" }),
        ),
        (
            "git_branch_manage",
            json!({ "action": "delete", "name": "lexer3" }),
        ),
        ("git_reset", json!({ "target": "HEAD~1", "mode": "soft" })),
        (
            "git_set_identity",
            json!({ "name": "Jane Doe", "email": "jane@example.invalid" }),
        ),
        (
            "git_clone",
            json!({ "url": "https://example.invalid/r.git", "folder": "/home/user/clone" }),
        ),
        ("git_init", json!({ "folder": "/home/user/fresh" })),
        ("git_activity", json!({ "source": "mcp", "limit": 5 })),
    ]);
    let list = ok(&r[0]);
    assert_eq!(list["entries"][0]["activity_id"], "mock-0000");
    assert!(list.get("next_cursor").is_some());
    assert_eq!(ok(&r[1])["entry"]["activity_id"], "mock-0000");
    let h = ok(&r[2]);
    assert_eq!(h["commits"].as_array().unwrap().len(), 2);
    assert!(h["next_cursor"].is_string());
    assert_eq!(h["commits"][0]["oid"].as_str().unwrap().len(), 40);
    assert!(ok(&r[3])["commit"]["files"].is_array());
    assert!(ok(&r[4])["identity"]["email"].is_string());
    assert!(ok(&r[5])["remotes"].is_array());
    let c = ok(&r[6]);
    assert!(c["oid"].as_str().unwrap().starts_with("c000001"));
    for (i, resp) in r.iter().enumerate().take(30).skip(6) {
        let v = ok(resp);
        assert!(v.get("activity_id").is_some(), "call #{i}: {v}");
        assert!(v["can_undo"].is_boolean(), "call #{i}: {v}");
    }
    assert!(ok(&r[7])["backup"].is_string());
    assert_eq!(ok(&r[8])["undid"], "mock-0000");
    assert_eq!(ok(&r[16])["reachable"], true);
    assert_eq!(ok(&r[16])["activity_id"], Value::Null);
    assert_eq!(ok(&r[28])["git_dir"], "/home/user/clone/.git");
    assert_eq!(ok(&r[28])["can_undo"], false);
    let mcp = ok(&r[30]);
    assert!(mcp["entries"]
        .as_array()
        .unwrap()
        .iter()
        .all(|e| e["source"] == "mcp"));
    assert_eq!(mcp["entries"].as_array().unwrap().len(), 5);
}

#[test]
fn moved_tools_take_old_and_new_argument_shapes() {
    // v0.1.133 shapes still validate
    let old = run(&[
        ("git_stage", json!({ "paths": ["src/lib.rs"] })),
        ("git_unstage", json!({ "paths": ["src/lib.rs"] })),
        ("git_commit", json!({ "message": "one file" })),
        ("git_discard", json!({ "paths": ["src/lib.rs"] })),
        ("git_stash", json!({ "action": "push", "message": "wip" })),
        ("git_stash", json!({ "action": "pop" })),
        ("git_fetch", json!({})),
        ("git_pull", json!({})),
        ("git_push", json!({})),
        ("git_branch_create", json!({ "name": "topic" })),
        ("git_checkout", json!({ "name": "topic" })),
    ]);
    // v0.1.141 shapes
    let new = run(&[
        ("git_stage", json!({ "all": true })),
        ("git_unstage", json!({ "all": true })),
        (
            "git_branch_create",
            json!({ "name": "t2", "switch": true, "start_point": "0a180a9" }),
        ),
        (
            "git_pull",
            json!({ "mode": "merge", "remote": "origin", "branch": "main" }),
        ),
        (
            "git_push",
            json!({ "remote": "origin", "branch": "t2", "set_upstream": true }),
        ),
        (
            "git_stash",
            json!({ "action": "push", "include_untracked": false }),
        ),
        ("git_stash", json!({ "action": "apply", "index": 0 })),
        ("git_stash", json!({ "action": "drop", "index": 0 })),
        ("git_commit", json!({ "message": "amended", "amend": true })),
        (
            "git_discard",
            json!({ "all": true, "include_untracked": true, "confirm": true }),
        ),
    ]);
    for (i, resp) in old.iter().chain(&new).enumerate() {
        let v = ok(resp);
        assert!(v.get("activity_id").is_some(), "call #{i}: {v}");
        assert!(v["can_undo"].is_boolean(), "call #{i}: {v}");
    }
    let c = ok(&old[2]);
    assert_eq!(c["files"], json!(["src/tools.rs"]));
    assert_eq!(c["amend"], false);
    assert_eq!(ok(&old[3])["discarded"], json!(["src/lib.rs"]));
    // The credential file is reported, never staged.
    assert_eq!(ok(&new[0])["skipped"], json!([".env"]));
    assert_eq!(ok(&new[2])["switched"], true);
    assert_eq!(ok(&new[4])["remote"], "origin");
    assert_eq!(ok(&new[8])["amend"], true);
}

#[test]
fn legacy_git_results_say_they_are_not_in_the_activity_log() {
    let r = run(&[
        (
            "git_hunk",
            json!({ "path": "src/lib.rs", "hunk_index": 0, "action": "stage" }),
        ),
        (
            "resolve_conflict",
            json!({ "path": "src/merge.rs", "region": 0, "take": "ours" }),
        ),
        ("git_status", json!({})),
    ]);
    for resp in &r[..2] {
        let v = ok(resp);
        assert_eq!(v["activity_id"], Value::Null, "{v}");
        assert_eq!(v["can_undo"], false, "{v}");
    }
    assert_eq!(r[2]["result"]["isError"], false);
}

#[test]
fn a_merge_conflict_is_worked_through_with_git_conflict() {
    let r = run(&[
        ("git_merge", json!({ "ref": "feature/lexer" })),
        ("git_repo_info", json!({ "section": "status" })),
        ("git_merge", json!({ "ref": "v0.1.0" })),
        (
            "git_conflict",
            json!({ "action": "keep_theirs", "paths": ["src/merge.rs"] }),
        ),
        ("git_conflict", json!({ "action": "continue" })),
        ("git_repo_info", json!({})),
    ]);
    let e = gerr(&r[0]);
    assert_eq!(e["error_kind"], "conflict");
    assert_eq!(e["left_state"], "merging");
    assert!(
        e["activity_id"].is_string(),
        "a conflicted merge is undoable"
    );
    assert_eq!(ok(&r[1])["state"], "merging");
    assert_eq!(kind(&r[2]), "in_progress");
    assert_eq!(ok(&r[3])["resolved"], json!(["src/merge.rs"]));
    ok(&r[4]);
    assert_eq!(ok(&r[5])["state"], "");
}

#[test]
fn undo_with_options_asks_which_one() {
    let r = run(&[
        ("git_push", json!({})),
        ("git_undo", json!({ "activity_id": "mock-0001" })),
        (
            "git_undo",
            json!({ "activity_id": "mock-0001", "option": "force_back" }),
        ),
        (
            "git_undo",
            json!({ "activity_id": "mock-0001", "option": "revert", "dry_run": true }),
        ),
        (
            "git_undo",
            json!({ "activity_id": "mock-0001", "option": "revert" }),
        ),
        (
            "git_undo",
            json!({ "activity_id": "mock-0001", "option": "revert" }),
        ),
    ]);
    assert_eq!(ok(&r[0])["activity_id"], "mock-0001");
    let e = gerr(&r[1]);
    assert_eq!(e["error_kind"], "needs_confirm");
    assert_eq!(e["options"].as_array().unwrap().len(), 2);
    assert!(e["next_step"].as_str().unwrap().contains("option"));
    assert_eq!(kind(&r[2]), "needs_confirm");
    let d = ok(&r[3]);
    assert_eq!(d["dry_run"], true);
    assert_eq!(d["changed"], false);
    assert_eq!(ok(&r[4])["undid"], "mock-0001");
    assert_eq!(kind(&r[5]), "refused");
}

// ── (d) needs_confirm and dry_run ───────────────────────────────────────

#[test]
fn destructive_calls_stop_at_needs_confirm_and_change_nothing() {
    let r = run(&[
        ("git_repo_info", json!({})),
        // git_reset hard
        ("git_reset", json!({ "target": "HEAD~1", "mode": "hard" })),
        (
            "git_reset",
            json!({ "target": "HEAD~1", "mode": "hard", "dry_run": true }),
        ),
        // git_rewrite_history: no confirm, then pushed commits without allow_pushed
        (
            "git_rewrite_history",
            json!({ "steps": [{ "commit": "4d32cc8", "op": "reword", "message": "x" }] }),
        ),
        (
            "git_rewrite_history",
            json!({ "steps": [{ "commit": "4d32cc8", "op": "reword", "message": "x" }], "confirm": true }),
        ),
        (
            "git_rewrite_history",
            json!({ "steps": [{ "commit": "0a180a9", "op": "pick" }, { "commit": "4d32cc8", "op": "squash" }], "dry_run": true }),
        ),
        // git_remote_branch delete
        (
            "git_remote_branch",
            json!({ "action": "delete", "branch": "feature/lexer" }),
        ),
        (
            "git_remote_branch",
            json!({ "action": "delete", "branch": "feature/lexer", "dry_run": true }),
        ),
        // git_discard all / untracked
        ("git_discard", json!({ "all": true })),
        (
            "git_discard",
            json!({ "all": true, "include_untracked": true, "dry_run": true }),
        ),
        (
            "git_discard",
            json!({ "paths": ["notes/scratch.md"], "include_untracked": true }),
        ),
        // git_branch_manage delete of an unmerged branch
        (
            "git_branch_manage",
            json!({ "action": "delete", "name": "feature/lexer" }),
        ),
        // git_checkout discarding local changes
        (
            "git_checkout",
            json!({ "name": "feature/lexer", "discard_local_changes": true }),
        ),
        ("git_repo_info", json!({})),
        ("git_activity", json!({})),
        // git_conflict abort (start a conflicted merge first)
        ("git_merge", json!({ "ref": "feature/lexer" })),
        ("git_conflict", json!({ "action": "abort" })),
        (
            "git_conflict",
            json!({ "action": "abort", "dry_run": true }),
        ),
        (
            "git_conflict",
            json!({ "action": "abort", "confirm": true }),
        ),
    ]);
    let before = ok(&r[0]);
    for i in [1, 3, 4, 6, 8, 10, 11, 12, 16] {
        let e = gerr(&r[i]);
        assert_eq!(e["error_kind"], "needs_confirm", "call #{i}: {e}");
        assert_eq!(e["activity_id"], Value::Null, "call #{i}");
    }
    let reset = gerr(&r[1]);
    assert_eq!(reset["commits_leaving"].as_array().unwrap().len(), 1);
    assert!(!reset["files_discarded"].as_array().unwrap().is_empty());
    let d = ok(&r[2]);
    assert_eq!(
        (d["dry_run"].clone(), d["changed"].clone()),
        (json!(true), json!(false))
    );
    assert_eq!(d["activity_id"], Value::Null);
    assert_eq!(d["mode"], "hard");
    assert_eq!(gerr(&r[3])["plan"]["commits_in_range"], 1);
    let pushed = gerr(&r[4]);
    assert_eq!(pushed["plan"]["needs_force_push"], true);
    assert!(pushed["next_step"].as_str().unwrap().contains("git_revert"));
    let plan = ok(&r[5]);
    assert_eq!(plan["dry_run"], true);
    assert_eq!(plan["plan"]["plan"].as_array().unwrap().len(), 1);
    assert_eq!(plan["plan"]["plan"][0]["op"], "squash");
    assert_eq!(gerr(&r[6])["preview"]["branch"], "feature/lexer");
    assert_eq!(ok(&r[7])["dry_run"], true);
    assert!(gerr(&r[8])["preview"]["discard"].is_array());
    assert_eq!(
        ok(&r[9])["preview"]["delete"],
        json!(["notes/scratch.md", ".env"])
    );
    // Nothing above changed the repository or the activity log.
    let after = ok(&r[13]);
    for k in ["staged", "unstaged", "untracked", "head", "branch"] {
        assert_eq!(before[k], after[k], "{k} changed");
    }
    assert_eq!(after["remotes"], before["remotes"]);
    assert_eq!(after["branches"], before["branches"]);
    assert_eq!(ok(&r[14])["entries"].as_array().unwrap().len(), 1);
    // abort: needs confirm, a dry run shows what is in progress, then it goes.
    assert_eq!(kind(&r[15]), "conflict");
    assert_eq!(ok(&r[17])["preview"]["state"], "merging");
    let done = ok(&r[18]);
    assert_eq!(done["can_undo"], false);
    assert!(done["undo_unavailable"].is_string());
}

// ── (e) every failure is structured ─────────────────────────────────────

#[test]
fn every_git_error_is_structured_json() {
    let bad: Vec<(&str, Value)> = vec![
        // argument errors (all invalid_arguments)
        ("git_stage", json!({})),
        ("git_stage", json!({ "paths": [] })),
        ("git_stage", json!({ "paths": ["a"], "all": true })),
        ("git_commit", json!({})),
        ("git_commit", json!({ "message": "x".repeat(10_001) })),
        ("git_stash", json!({ "action": "push", "index": 1 })),
        (
            "git_stash",
            json!({ "action": "drop", "include_untracked": true }),
        ),
        ("git_fetch", json!({ "remote": "origin" })),
        ("git_pull", json!({ "branch": "main" })),
        ("git_pull", json!({ "mode": "rebase" })),
        ("git_push", json!({ "force": true })),
        ("git_activity", json!({ "limit": 0 })),
        ("git_history", json!({ "limit": 201 })),
        ("git_repo_info", json!({ "section": "everything" })),
        ("git_undo", json!({})),
        ("git_rewrite_history", json!({ "steps": [] })),
        ("git_rewrite_history", json!({ "steps": "all" })),
        (
            "git_rewrite_history",
            json!({ "steps": [{ "commit": "a", "op": "fixup" }] }),
        ),
        (
            "git_rewrite_history",
            json!({ "steps": [{ "commit": "abcd", "op": "reword" }] }),
        ),
        (
            "git_rewrite_history",
            json!({ "steps": [{ "commit": "abcd", "op": "squash" }] }),
        ),
        (
            "git_rewrite_history",
            json!({ "steps": [{ "commit": "abcd", "op": "pick", "x": 1 }] }),
        ),
        ("git_merge", json!({})),
        ("git_conflict", json!({ "action": "keep_ours" })),
        (
            "git_conflict",
            json!({ "action": "continue", "paths": ["a"] }),
        ),
        ("git_revert", json!({ "commit": "" })),
        ("git_cherry_pick", json!({ "commit": 3 })),
        (
            "git_tag",
            json!({ "action": "delete", "name": "v1", "message": "m" }),
        ),
        (
            "git_tag",
            json!({ "action": "create", "name": "v1", "remote": "origin" }),
        ),
        ("git_remote", json!({ "action": "add", "name": "x" })),
        ("git_remote", json!({ "action": "test" })),
        (
            "git_remote",
            json!({ "action": "remove", "name": "x", "new_name": "y" }),
        ),
        (
            "git_remote_branch",
            json!({ "action": "track", "branch": "main" }),
        ),
        ("git_remote_branch", json!({ "action": "delete" })),
        (
            "git_remote_branch",
            json!({ "action": "publish", "local_name": "x" }),
        ),
        (
            "git_branch_manage",
            json!({ "action": "rename", "name": "a" }),
        ),
        (
            "git_branch_manage",
            json!({ "action": "set_upstream", "name": "a" }),
        ),
        ("git_reset", json!({ "target": "HEAD", "mode": "keep" })),
        ("git_set_identity", json!({ "name": "a", "email": "nope" })),
        (
            "git_clone",
            json!({ "url": "https://x/y.git", "folder": "relative/dir" }),
        ),
        (
            "git_clone",
            json!({ "url": "ext::sh -c id", "folder": "/tmp/x" }),
        ),
        (
            "git_clone",
            json!({ "url": "--upload-pack=x", "folder": "/tmp/x" }),
        ),
        (
            "git_remote",
            json!({ "action": "add", "name": "x", "url": "ext::sh -c id" }),
        ),
        ("git_init", json!({ "folder": "here" })),
        ("git_diff", json!({ "staged": "yes" })),
        ("git_log", json!({ "limit": 0 })),
        ("git_show", json!({})),
        ("git_status", json!({ "x": 1 })),
        ("git_branch", json!({ "x": 1 })),
        ("list_hunks", json!({})),
        ("list_conflicts", json!({ "path": 1 })),
        (
            "git_hunk",
            json!({ "path": "a", "hunk_index": -1, "action": "stage" }),
        ),
        (
            "resolve_conflict",
            json!({ "path": "a", "region": 0, "take": "mine" }),
        ),
    ];
    let r = run(&bad);
    for (i, resp) in r.iter().enumerate() {
        assert_eq!(
            kind(resp),
            "invalid_arguments",
            "{}: {}",
            bad[i].0,
            text(resp)
        );
    }
    assert_eq!(
        gerr(&r[0])["next_step"],
        default_next_step("invalid_arguments")
    );

    // State errors from the engine stand-in
    let r = run(&[
        ("git_stage", json!({ "paths": [".env"] })),
        ("git_stage", json!({ "paths": ["../out.txt"] })),
        ("git_unstage", json!({ "paths": ["src/lib.rs"] })),
        ("git_checkout", json!({ "name": "release" })),
        ("git_checkout", json!({ "name": "main" })),
        ("git_undo", json!({ "activity_id": "missing" })),
        ("git_history", json!({ "commit": "deadbeef" })),
        (
            "git_remote",
            json!({ "action": "test", "url": "https://unreachable.invalid/x" }),
        ),
        ("git_tag", json!({ "action": "delete", "name": "nope" })),
        ("git_init", json!({ "folder": "/home/user/project" })),
        ("git_stash", json!({ "action": "pop" })),
        ("git_discard", json!({ "paths": ["notes/scratch.md"] })),
        ("git_conflict", json!({ "action": "continue" })),
        (
            "git_branch_manage",
            json!({ "action": "delete", "name": "main" }),
        ),
    ]);
    let kinds: Vec<String> = r.iter().map(kind).collect();
    assert_eq!(
        kinds,
        [
            "refused",
            "refused",
            "refused",
            "not_found",
            "refused",
            "not_found",
            "not_found",
            "network",
            "not_found",
            "refused",
            "not_found",
            "refused",
            "refused",
            "refused",
        ]
    );
    // A bridge-specific next_step wins over the default.
    let co = gerr(&r[3]);
    assert!(co["next_step"].as_str().unwrap().contains("track"), "{co}");

    // Deny and Timeout, for every engine-backed write and the legacy writes.
    let writes: Vec<(&str, Value)> = vec![
        ("git_stage", json!({ "paths": ["src/lib.rs"] })),
        ("git_commit", json!({ "message": "m" })),
        ("git_push", json!({})),
        ("git_undo", json!({ "activity_id": "mock-0000" })),
        ("git_merge", json!({ "ref": "v0.1.0" })),
        ("git_revert", json!({ "commit": "4d32cc8" })),
        ("git_cherry_pick", json!({ "commit": "4d32cc8" })),
        ("git_tag", json!({ "action": "create", "name": "t" })),
        (
            "git_remote",
            json!({ "action": "add", "name": "u", "url": "https://x/y.git" }),
        ),
        ("git_remote_branch", json!({ "action": "publish" })),
        (
            "git_branch_manage",
            json!({ "action": "rename", "name": "feature/lexer", "new_name": "x" }),
        ),
        ("git_reset", json!({ "target": "HEAD~1" })),
        ("git_set_identity", json!({ "name": "a", "email": "a@b.c" })),
        (
            "git_clone",
            json!({ "url": "https://x/y.git", "folder": "/tmp/c" }),
        ),
        ("git_init", json!({ "folder": "/tmp/i" })),
        (
            "git_rewrite_history",
            json!({ "steps": [{ "commit": "4d32cc8", "op": "reword", "message": "x" }], "allow_pushed": true, "confirm": true }),
        ),
        (
            "git_hunk",
            json!({ "path": "src/lib.rs", "hunk_index": 0, "action": "stage" }),
        ),
        (
            "resolve_conflict",
            json!({ "path": "src/merge.rs", "region": 0, "take": "theirs" }),
        ),
    ];
    for (mode, want, msg) in [
        (ApprovalMode::Deny, "denied", "denied by user"),
        (
            ApprovalMode::Timeout,
            "approval_timeout",
            "approval timed out",
        ),
    ] {
        let mut ed = MockEditor::default();
        ed.set_approval(mode);
        let r = run_on(ed, &writes);
        for (i, resp) in r.iter().enumerate() {
            let e = gerr(resp);
            assert_eq!(e["error_kind"], want, "{}: {e}", writes[i].0);
            assert_eq!(e["error"], msg, "{}", writes[i].0);
            assert_eq!(e["next_step"], default_next_step(want));
        }
    }
    // Deny never reaches the log.
    let r = run_on(
        with_mode(ApprovalMode::Deny),
        &[("git_stage", json!({ "all": true }))],
    );
    assert_eq!(kind(&r[0]), "denied");
}

#[cfg(unix)]
#[test]
fn editor_unavailable_is_structured_for_every_git_tool() {
    use notepatra_mcp::transport::socket::SocketEditor;
    let calls: Vec<(&str, Value)> = vec![
        ("git_status", json!({})),
        ("git_diff", json!({})),
        ("git_log", json!({})),
        ("git_show", json!({ "ref": "HEAD" })),
        ("git_branch", json!({})),
        ("list_hunks", json!({ "path": "a" })),
        ("list_conflicts", json!({ "path": "a" })),
        (
            "git_hunk",
            json!({ "path": "a", "hunk_index": 0, "action": "stage" }),
        ),
        (
            "resolve_conflict",
            json!({ "path": "a", "region": 0, "take": "ours" }),
        ),
        ("git_stage", json!({ "all": true })),
        ("git_fetch", json!({})),
        ("git_activity", json!({})),
        ("git_history", json!({})),
        ("git_repo_info", json!({})),
        ("git_undo", json!({ "activity_id": "a" })),
        (
            "git_clone",
            json!({ "url": "https://x/y.git", "folder": "/tmp/c" }),
        ),
    ];
    let ed = SocketEditor::with_socket_path("/nonexistent/notepatra-git-test.sock");
    let r = run_on(ed, &calls);
    assert_eq!(r.len(), calls.len());
    for (i, resp) in r.iter().enumerate() {
        let e = gerr(resp);
        assert_eq!(e["error_kind"], "editor_unavailable", "{}: {e}", calls[i].0);
        assert_eq!(e["next_step"], default_next_step("editor_unavailable"));
    }
}

#[test]
fn every_error_kind_has_guidance() {
    for k in GIT_ERROR_KINDS {
        assert!(default_next_step(k).len() > 30, "{k}");
    }
    assert_eq!(GIT_ERROR_KINDS.len(), 17);
}
