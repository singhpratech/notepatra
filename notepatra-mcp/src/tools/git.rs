// SPDX-License-Identifier: GPL-3.0-or-later
//! v0.1.141: the git tools that run through the editor's Git engine.
//!
//! Every change made here goes through the same engine as the Git tool's
//! buttons, so it lands in the repository's activity log (source "mcp") and
//! can be undone with git_undo. Results are compact JSON that always carry
//! `activity_id` and `can_undo`; every failure, argument errors included, is
//! a tool error whose text is a JSON object with `error_kind` and a plain
//! English `next_step`, so any model can recover without guessing.
//!
//! The bridge validates again, words the approval card, enforces
//! `confirm` / `dry_run` for destructive actions and runs the engine.

use serde_json::{json, Map, Value};

use super::editing::{add, check, opt, req, tool, Arg, Kind};
use super::{CallOutcome, APPROVAL_NOTE};
use crate::transport::{EditorTransport, TransportError};

const GIT_SCOPE: &str = "Runs in the git repository of the workspace folder (set_workspace_folder sets it); git never prompts for input.";
const LOGGED: &str = "The change is recorded in the Git tool's activity log: pass the returned activity_id to git_undo to reverse it (can_undo says whether that is possible).";
const ERRORS: &str = "Errors are JSON with error_kind and next_step that say what to do next.";
const PATHS_DESC: &str = "Repository-relative (or absolute, inside the repository) file or folder paths, 1 to 100. A path starting with '-', escaping the repository, inside .git or on the credential deny-list is refused.";
const CONFIRM_DESC: &str = "Set to true only after the user agreed to the change shown by a dry_run or a needs_confirm result (default false)";
const DRY_RUN_DESC: &str = "Return what would happen, change nothing, show no card (default false)";

const STASH_ACTIONS: &[&str] = &["push", "pop", "apply", "drop"];
const PULL_MODES: &[&str] = &["ff_only", "merge"];
const SOURCES: &[&str] = &["all", "mcp", "button", "terminal"];
const SECTIONS: &[&str] = &[
    "all", "status", "branches", "remotes", "tags", "stashes", "identity",
];
const REWRITE_OPS: &[&str] = &["pick", "reword", "squash", "drop", "split"];
const CONFLICT_ACTIONS: &[&str] = &[
    "keep_ours",
    "keep_theirs",
    "mark_resolved",
    "continue",
    "abort",
];
const TAG_ACTIONS: &[&str] = &["create", "delete", "push"];
const REMOTE_ACTIONS: &[&str] = &["add", "remove", "rename", "set_url", "test"];
const REMOTE_BRANCH_ACTIONS: &[&str] = &["publish", "track", "delete"];
const BRANCH_ACTIONS: &[&str] = &["rename", "delete", "set_upstream"];
const RESET_MODES: &[&str] = &["soft", "mixed", "hard"];
const IDENTITY_SCOPES: &[&str] = &["repo", "global"];

/// Most commits one rewrite may cover (the bridge caps it too).
const MAX_REWRITE_STEPS: usize = 200;
const MAX_MESSAGE: usize = 10_000;

/// Every git tool this module dispatches (the engine-backed ones).
pub(super) const ENGINE_TOOLS: &[&str] = &[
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
    "git_init",
];

// ── structured errors ───────────────────────────────────────────────────

/// The default `next_step` for an `error_kind` (the bridge may send a more
/// specific one, which wins).
pub fn default_next_step(kind: &str) -> &'static str {
    match kind {
        "invalid_arguments" => "Fix the arguments as the error says (see the tool's input schema) and call again.",
        "not_a_repo" => "Open a folder inside a git repository as the workspace (set_workspace_folder), or create a repository with git_init.",
        "git_missing" => "Git is not installed or not on PATH on the user's machine. Ask the user to install git and restart Notepatra.",
        "needs_sign_in" => "The server needs credentials. Ask the user to sign in outside this tool (SSH key or credential manager), then retry. Never ask for passwords in chat.",
        "network" => "The server could not be reached. Check the address with git_remote action test, or retry later.",
        "not_found" => "Check the name: git_repo_info lists branches, remotes, tags and stashes; git_history lists commits; git_activity lists activity ids.",
        "conflict" => "Resolve the conflicts: list_conflicts shows them; git_conflict keep_ours/keep_theirs picks a side per file (resolve_conflict works per region); then git_conflict mark_resolved and continue. Or git_conflict abort, or git_undo the activity_id.",
        "needs_confirm" => "Nothing was changed. Show the user the preview in this result, and only if they agree call the same tool again with confirm: true (or with the option named).",
        "refused" => "Nothing was changed. Read the error, check the current state with git_repo_info, adjust the request and try again.",
        "in_progress" => "A merge, rebase, cherry-pick or revert is in progress. Finish it with git_conflict action continue, or stop it with git_conflict action abort.",
        "timeout" => "Git took too long and was stopped. Retry once; if it keeps timing out, ask the user to run it in a terminal.",
        "cancelled" => "The operation was cancelled in the editor. Retry only if the user still wants it.",
        "denied" => "The user declined this change (or no approval card could be shown). Do not retry unless the user asks again.",
        "approval_timeout" => "Nobody answered the approval card within 2 minutes. Ask the user to watch Notepatra for the card, then call again.",
        "editor_unavailable" => "Notepatra is not reachable. Ask the user to start Notepatra, then retry.",
        "unsupported" => "This Notepatra version does not support this tool or argument. Ask the user to update Notepatra.",
        _ => "Git reported an error (see the message). Check git_repo_info or git_activity before retrying.",
    }
}

/// Every `error_kind` a git tool can return.
pub const ERROR_KINDS: &[&str] = &[
    "invalid_arguments",
    "not_a_repo",
    "git_missing",
    "needs_sign_in",
    "network",
    "not_found",
    "conflict",
    "needs_confirm",
    "refused",
    "in_progress",
    "timeout",
    "cancelled",
    "failed",
    "denied",
    "approval_timeout",
    "editor_unavailable",
    "unsupported",
];

/// error_kind for a plain-text error (legacy verbs, approval outcomes and
/// transport failures), plus a next_step when the default would mislead.
/// The rules and their order are the wire contract's.
fn classify(msg: &str) -> (&'static str, Option<&'static str>) {
    let m = msg.to_ascii_lowercase();
    let has = |s: &str| m.contains(s);
    if m == "denied by user" || m == "approval unavailable" {
        return ("denied", None);
    }
    if m == "approval timed out" {
        return ("approval_timeout", None);
    }
    // No answer in time: a long git action may still have finished.
    if has("timed out waiting") {
        return (
            "editor_unavailable",
            Some("Notepatra did not answer in time, but the change may still have happened. Check git_activity (or git_repo_info) before calling again; never repeat a write blindly."),
        );
    }
    // The transport's own failures (socket.rs): not running, connection
    // lost or failed, a broken or foreign peer.
    if msg.starts_with(crate::transport::socket::NOT_RUNNING)
        || has("editor connection")
        || has("editor closed the connection")
        || has("malformed response from the editor")
        || has("editor response id mismatch")
        || has("unexpected greeting")
        || has("cannot set socket timeout")
        || has("bridge socket is not supported")
    {
        return ("editor_unavailable", None);
    }
    if has("unknown verb") {
        return ("unsupported", None);
    }
    if has("not inside a git repository") || has("no workspace folder") {
        return ("not_a_repo", None);
    }
    if has("git executable not found") {
        return ("git_missing", None);
    }
    if has("changed while the card was waiting") || has("changed after the approval card") {
        return (
            "refused",
            Some("Nothing was changed because the state moved while the approval card was up. Re-read it (git_repo_info, list_hunks or list_conflicts) and call again."),
        );
    }
    if has("deny-list")
        || has("refusing")
        || has("nothing to")
        || has("is not staged")
        || has("already")
    {
        return ("refused", None);
    }
    if has("does not exist") || has("no local branch") || has("not found") || has("unknown") {
        return ("not_found", None);
    }
    ("failed", None)
}

/// The JSON object every git tool error carries.
fn error_object(kind: &str, msg: &str, next: Option<&str>, extra: Map<String, Value>) -> Value {
    let mut o = Map::new();
    o.insert("ok".into(), json!(false));
    o.insert("error".into(), json!(msg));
    o.insert("error_kind".into(), json!(kind));
    o.insert(
        "next_step".into(),
        json!(next.unwrap_or_else(|| default_next_step(kind))),
    );
    o.insert("activity_id".into(), Value::Null);
    o.insert("can_undo".into(), json!(false));
    for (k, v) in extra {
        if k == "id" || k == "ok" {
            continue;
        }
        o.insert(k, v);
    }
    Value::Object(o)
}

fn tool_error(kind: &str, msg: &str) -> CallOutcome {
    CallOutcome::ToolError(error_object(kind, msg, None, Map::new()).to_string())
}

fn invalid(msg: impl Into<String>) -> CallOutcome {
    tool_error("invalid_arguments", &msg.into())
}

/// A failure from the editor: the bridge's structured error (a JSON object
/// with error_kind in the error text), or a plain string classified here.
fn from_error_text(text: &str) -> CallOutcome {
    if let Ok(Value::Object(mut o)) = serde_json::from_str::<Value>(text) {
        if let Some(kind) = o.get("error_kind").and_then(Value::as_str) {
            let kind = kind.to_string();
            let msg = o
                .remove("error")
                .and_then(|v| v.as_str().map(str::to_string))
                .unwrap_or_else(|| "the editor reported an unspecified error".into());
            let next = o
                .remove("next_step")
                .and_then(|v| v.as_str().map(str::to_string))
                .filter(|s| !s.trim().is_empty());
            o.remove("error_kind");
            return CallOutcome::ToolError(
                error_object(&kind, &msg, next.as_deref(), o).to_string(),
            );
        }
    }
    let (kind, next) = classify(text);
    CallOutcome::ToolError(error_object(kind, text, next, Map::new()).to_string())
}

fn from_transport(result: Result<Value, TransportError>) -> CallOutcome {
    match result {
        Ok(v) => CallOutcome::Ok(v.to_string()),
        Err(e) => from_error_text(&e.0),
    }
}

/// Gives a legacy git tool (git_status, git_diff, git_log, git_show,
/// git_branch, list_hunks, list_conflicts, git_hunk, resolve_conflict) the
/// same structured errors. git_hunk / resolve_conflict are not in the
/// activity log, so their results say so with activity_id null.
pub(super) fn wrap_legacy(name: &str, outcome: CallOutcome) -> CallOutcome {
    match outcome {
        CallOutcome::InvalidParams(m) => invalid(m),
        CallOutcome::ToolError(t) => from_error_text(&t),
        CallOutcome::Ok(t) if name == "git_hunk" || name == "resolve_conflict" => {
            match serde_json::from_str::<Value>(&t) {
                Ok(Value::Object(mut o)) => {
                    o.entry("activity_id").or_insert(Value::Null);
                    o.entry("can_undo").or_insert(json!(false));
                    CallOutcome::Ok(Value::Object(o).to_string())
                }
                _ => CallOutcome::Ok(t),
            }
        }
        other => other,
    }
}

// ── definitions ─────────────────────────────────────────────────────────

pub(super) fn definitions() -> Vec<Value> {
    let s = |d: &str| json!({ "type": "string", "description": d });
    let b = |d: &str| json!({ "type": "boolean", "description": d });
    let e = |list: &[&str], d: &str| json!({ "type": "string", "enum": list, "description": d });
    let int = |lo: i64, hi: i64, d: &str| json!({ "type": "integer", "minimum": lo, "maximum": hi, "description": d });
    let paths = json!({ "type": "array", "items": { "type": "string" }, "minItems": 1, "maxItems": 100, "description": PATHS_DESC });
    let none = Map::new;
    let one = |k: &str, v: Value| {
        let mut m = Map::new();
        m.insert(k.into(), v);
        m
    };
    let w = |body: &str| format!("{body} {GIT_SCOPE} {LOGGED} {ERRORS} {APPROVAL_NOTE}");
    let r = |body: &str| format!("{body} {GIT_SCOPE} {ERRORS}");
    let steps = json!({
        "type": "array",
        "minItems": 1,
        "maxItems": MAX_REWRITE_STEPS,
        "description": "Exactly the newest N commits of the current branch (git_history lists them), OLDEST FIRST, in the order they should have afterwards. Listing a commit in another position reorders it.",
        "items": {
            "type": "object",
            "description": "One commit and what to do with it",
            "properties": {
                "commit": { "type": "string", "description": "Commit id (full or abbreviated oid) from git_history" },
                "op": { "type": "string", "enum": REWRITE_OPS, "description": "pick keeps it; reword changes its message (message required); squash joins it into the kept commit before it; drop removes it; split pauses the rewrite at it so its changes can be committed in parts (git_stage + git_commit), then git_conflict action continue" },
                "message": { "type": "string", "description": "reword: the new message. On the first commit of a squash group: the combined message (default: the messages joined)" }
            },
            "required": ["commit", "op"],
            "additionalProperties": false
        }
    });
    vec![
        // ── engine-backed versions of the v0.1.133 tools ──
        tool(
            "git_stage",
            w("Stage changes for the next commit: the given paths (git add), or with all:true every changed file. Credential files (keys, .env, keystores) are never staged: all:true reports them as skipped. Each path must have changes. Give paths or all, not both. Returns {staged, skipped?, activity_id, can_undo}."),
            add(one("paths", paths.clone()), "all", b("Stage every changed file instead of paths (default false)")),
            &[],
        ),
        tool(
            "git_unstage",
            w("Unstage changes (the working copy keeps them): the given paths, or with all:true everything staged. Each path must be staged. Give paths or all, not both. Returns {unstaged, activity_id, can_undo}."),
            add(one("paths", paths.clone()), "all", b("Unstage everything that is staged (default false)")),
            &[],
        ),
        tool(
            "git_discard",
            w("DISCARD uncommitted changes: the given paths (or all:true for every changed file) go back to the last commit, staged and unstaged changes alike. A safety copy is saved first, so git_undo with the returned activity_id brings the changes back. Untracked files are never deleted unless include_untracked is true. all:true and deleting untracked files need confirm:true: without it nothing changes and the result (error_kind needs_confirm) lists what would be lost; dry_run:true returns that list too. Returns {discarded, deleted?, activity_id, can_undo}."),
            {
                let m = one("paths", paths.clone());
                let m = add(m, "all", b("Discard the changes in every changed file instead of paths (default false); needs confirm"));
                let m = add(m, "include_untracked", b("Also DELETE untracked files among paths (or all untracked files with all:true); needs confirm (default false)"));
                let m = add(m, "confirm", b(CONFIRM_DESC));
                add(m, "dry_run", b(DRY_RUN_DESC))
            },
            &[],
        ),
        tool(
            "git_commit",
            w("Commit the files that are ALREADY staged (stage them with git_stage first) with this message; hooks run normally and git's own error is returned if one fails. Refused when nothing is staged: this tool never commits unstaged changes (no commit -a). amend:true replaces the last commit instead (new message plus anything staged). The card lists the staged files and the message; if the staged set changes before approval, nothing is committed. git_undo takes a commit back (its changes stay staged). Returns {commit, oid, branch, files, amend, activity_id, can_undo}."),
            add(one("message", s("The commit message (up to 10000 characters)")), "amend", b("Replace the last commit instead of adding a new one (default false); avoid for commits already pushed")),
            &["message"],
        ),
        tool(
            "git_branch_create",
            w("Create a local branch at the current commit (or at start_point); with switch:true also check it out. The name must be a valid branch name not starting with '-' and must not exist yet. Returns {branch, switched, activity_id, can_undo}."),
            {
                let m = one("name", s("New branch name"));
                let m = add(m, "switch", b("Also switch to the new branch (default false)"));
                add(m, "start_point", s("Branch, tag or commit to start from (default: the current commit)"))
            },
            &["name"],
        ),
        tool(
            "git_checkout",
            w("Switch to an existing local branch. If local changes would be overwritten it is refused with git's message; discard_local_changes:true with confirm:true overwrites them after saving a safety copy (git_undo restores it). Open tabs whose files change go through the editor's reload prompt, which never drops unsaved edits. For a branch that exists only on a remote use git_remote_branch action track. Returns {branch, activity_id, can_undo}."),
            {
                let m = one("name", s("Local branch name (git_repo_info or git_branch lists them)"));
                let m = add(m, "discard_local_changes", b("Overwrite uncommitted changes that block the switch (a safety copy is kept); needs confirm (default false)"));
                add(m, "confirm", b(CONFIRM_DESC))
            },
            &["name"],
        ),
        tool(
            "git_stash",
            w("Stash: push sets aside all changes (untracked files too unless include_untracked is false; optional message); pop re-applies a stash (index, default 0 = the latest) and drops it if it applies cleanly; apply re-applies it and keeps it; drop deletes it (a copy is kept, so git_undo can restore it). git_repo_info section stashes lists them. Returns {action, index?, output, activity_id, can_undo}."),
            {
                let m = one("action", e(STASH_ACTIONS, "push, pop, apply or drop"));
                let m = add(m, "message", s("Stash message (push only)"));
                let m = add(m, "index", int(0, 1000, "Which stash for pop, apply or drop: 0 is the latest (default 0)"));
                add(m, "include_untracked", b("push only: also stash untracked files (default true)"))
            },
            &["action"],
        ),
        tool(
            "git_fetch",
            w("Download what is new from every remote (git fetch --all --prune; network). Your branches and files do not change: use git_pull to bring changes in. No arguments. Returns {ok, branch, output, activity_id, can_undo}."),
            none(),
            &[],
        ),
        tool(
            "git_pull",
            w("Bring the server's changes into the current branch (network). mode ff_only (the default) only fast-forwards and is refused when the branches have diverged; mode merge merges them (it may create a merge commit or stop on conflicts with error_kind conflict). remote + branch pull a specific branch instead of the configured upstream. git_undo moves the branch back. Returns {ok, branch, mode, output, activity_id, can_undo}."),
            {
                let m = one("mode", e(PULL_MODES, "ff_only (default): fast-forward only; merge: merge diverged branches"));
                let m = add(m, "remote", s("Remote name, e.g. origin (default: the branch's upstream)"));
                add(m, "branch", s("Branch on that remote to pull (needs remote)"))
            },
            &[],
        ),
        tool(
            "git_push",
            w("Upload the current branch (or branch) to its upstream (or to remote); never forced. A branch with no upstream needs set_upstream:true (or git_remote_branch action publish). The server rejects the push when it has newer commits: git_pull first. git_undo of a push offers revert (a new commit that is pushed) or force_back (moves the server branch back; needs confirm). Returns {ok, branch, remote, output, activity_id, can_undo}."),
            {
                let m = one("remote", s("Remote name, e.g. origin (default: the branch's upstream remote)"));
                let m = add(m, "branch", s("Local branch to push (default: the current branch)"));
                add(m, "set_upstream", b("Also make remote/branch the branch's upstream (git push -u); needed for a branch never pushed before (default false)"))
            },
            &[],
        ),
        // ── reads ──
        tool(
            "git_activity",
            r("List the Git tool's activity log for the workspace repository, newest first: every change made from the Git tool's buttons, its terminal and MCP, each with an activity_id, what it did, and whether it can be undone (can_undo; undo says what git_undo would do; options when undo offers a choice). Use it to find the activity_id for git_undo or to see what changed recently. activity_id returns one entry in detail (commands run, refs moved). Pages: pass next_cursor back as cursor."),
            {
                let m = one("activity_id", s("Return this one entry in detail instead of a list"));
                let m = add(m, "limit", int(1, 100, "Entries per page (default 20)"));
                let m = add(m, "cursor", s("next_cursor from the previous page (default: start at the newest)"));
                add(m, "source", e(SOURCES, "Only entries made from here: mcp (tools like this one), button (the Git tool's window), terminal (default all)"))
            },
            &[],
        ),
        tool(
            "git_history",
            r("List commits as structured data, newest first: full oid, parents, author, date, subject and branch/tag labels. Use it to pick commits for git_revert, git_cherry_pick, git_reset or git_rewrite_history (they need oids). commit returns that commit's full message and changed files with +/- line counts. Pages: pass next_cursor back as cursor. git_log is the plain-text alternative."),
            {
                let m = one("commit", s("Return this commit's details (oid, branch or tag) instead of a list"));
                let m = add(m, "ref", s("Branch, tag or commit to list from (default: the current branch)"));
                let m = add(m, "all_branches", b("List commits of every branch, tag and remote branch (default false)"));
                let m = add(m, "path", s("Only commits that changed this file (repository-relative)"));
                let m = add(m, "limit", int(1, 200, "Commits per page (default 30)"));
                add(m, "cursor", s("next_cursor from the previous page (default: start at the newest)"))
            },
            &[],
        ),
        tool(
            "git_repo_info",
            r("Structured snapshot of the workspace repository: current branch, upstream and ahead/behind, any merge or rebase in progress (state), staged/unstaged/untracked/conflicted files, local and remote branches, remotes, tags, stashes and the commit identity (name and email). Use it before a git write to check the state and to find branch, remote, tag and stash names. section limits the answer to one part."),
            one("section", e(SECTIONS, "Which part to return besides the branch summary (default all)")),
            &[],
        ),
        // ── writes ──
        tool(
            "git_undo",
            w("Undo an earlier git action by its activity_id (from any git write result or git_activity), as the Git tool's Undo button does: a commit goes back to staged changes, a discard brings the files back, a deleted branch returns, and so on. Some entries offer options (a push: revert, or force_back which moves the server branch back and needs confirm:true); when one is needed the needs_confirm error lists them. dry_run:true says what would happen without doing it. An undo cannot itself be undone. Returns {undid, message, activity_id, can_undo}."),
            {
                let m = one("activity_id", s("The activity_id of the action to undo"));
                let m = add(m, "option", s("Which undo option to use when the entry offers several (ids from git_activity or the needs_confirm error)"));
                let m = add(m, "confirm", b(CONFIRM_DESC));
                add(m, "dry_run", b(DRY_RUN_DESC))
            },
            &["activity_id"],
        ),
        tool(
            "git_rewrite_history",
            w("Rewrite the newest commits of the current branch: reorder them, reword messages, squash a commit into the one before it, drop one, or split one. Check first: dry_run:true (or any call without confirm) returns the planned new history and changes nothing; call again with confirm:true to do it. Commits already on the server are refused unless allow_pushed:true; prefer git_revert for those, because rewriting them needs a force push, which these tools never do. A backup is kept, so git_undo puts history back. Returns {new_tip, backup, activity_id, can_undo}, or left_state rebasing when a split or conflict paused it."),
            {
                let m = one("steps", steps);
                let m = add(m, "allow_pushed", b("Allow rewriting commits the server already has (default false)"));
                let m = add(m, "dry_run", b(DRY_RUN_DESC));
                add(m, "confirm", b(CONFIRM_DESC))
            },
            &["steps"],
        ),
        tool(
            "git_merge",
            w("Merge another branch (or a tag or commit) into the current branch. Conflicts stop the merge with error_kind conflict: resolve them (list_conflicts, git_conflict, resolve_conflict) or go back with git_conflict action abort or git_undo. Returns {activity_id, can_undo, message}."),
            add(one("ref", s("Branch, tag or commit to merge in")), "no_ff", b("Always create a merge commit, even when a fast-forward is possible (default false)")),
            &["ref"],
        ),
        tool(
            "git_conflict",
            w("Work through a merge, rebase, cherry-pick or revert that stopped on conflicts. keep_ours / keep_theirs takes one whole side for each listed file (ours = the current branch, theirs = the incoming change; resolve_conflict works per region instead); mark_resolved marks files you fixed as resolved (git add); continue finishes the operation once nothing is conflicted; abort stops it and puts everything back as before it started. abort cannot be undone, so it needs confirm:true (dry_run:true shows what is in progress). Returns {resolved?, activity_ids?, activity_id, can_undo}."),
            {
                let m = one("action", e(CONFLICT_ACTIONS, "keep_ours, keep_theirs, mark_resolved, continue or abort"));
                let m = add(m, "paths", json!({ "type": "array", "items": { "type": "string" }, "minItems": 1, "maxItems": 100, "description": "The conflicted files (keep_ours, keep_theirs, mark_resolved), repository-relative" }));
                let m = add(m, "confirm", b(CONFIRM_DESC));
                add(m, "dry_run", b(DRY_RUN_DESC))
            },
            &["action"],
        ),
        tool(
            "git_revert",
            w("Undo a commit's changes by adding a new commit that reverses it. History is kept, so this is the safe way to undo commits already on the server. Conflicts stop it with error_kind conflict. Returns {activity_id, can_undo, message}."),
            one("commit", s("The commit to revert (oid from git_history)")),
            &["commit"],
        ),
        tool(
            "git_cherry_pick",
            w("Copy one commit (usually from another branch) onto the current branch as a new commit. Conflicts stop it with error_kind conflict. Returns {activity_id, can_undo, message}."),
            one("commit", s("The commit to copy (oid from git_history)")),
            &["commit"],
        ),
        tool(
            "git_tag",
            w("Tags: create a tag at the current commit (or target; annotated when message is set), delete a local tag (git_undo restores it), or push one tag to a remote (network). git_repo_info section tags lists them. Returns {tag, activity_id, can_undo}."),
            {
                let m = one("action", e(TAG_ACTIONS, "create, delete or push"));
                let m = add(m, "name", s("Tag name, e.g. v1.2.0"));
                let m = add(m, "target", s("create only: commit, branch or tag to tag (default: the current commit)"));
                let m = add(m, "message", s("create only: makes an annotated tag with this message"));
                add(m, "remote", s("push only: remote to push to (default: the upstream remote, else origin)"))
            },
            &["action", "name"],
        ),
        tool(
            "git_remote",
            format!("Manage the repository's remotes (servers): add a remote with its url, remove one (its remote-tracking branches go too; git_undo restores it), rename one, change its url (set_url), or test whether a remote is reachable with the user's credentials (test changes nothing and is not logged; network; testing a configured remote by name shows no card, testing a new url does). git_repo_info section remotes lists them. Returns {{remote, activity_id, can_undo}}; test returns {{reachable, message}}. {GIT_SCOPE} {LOGGED} {ERRORS} {APPROVAL_NOTE} (action test with name excepted)"),
            {
                let m = one("action", e(REMOTE_ACTIONS, "add, remove, rename, set_url or test"));
                let m = add(m, "name", s("Remote name, e.g. origin (required except for test with url)"));
                let m = add(m, "url", s("Repository address: https://, ssh://, git@host:path or a local path (add, set_url; test)"));
                add(m, "new_name", s("rename only: the new remote name"))
            },
            &["action"],
        ),
        tool(
            "git_remote_branch",
            w("Branches on a server: publish a local branch (default: the current one) to a remote and link it (git push -u; never forced); track a remote branch (branch \"origin/name\") as a new local branch, switching to it by default; delete a branch on the server, which changes it for everyone, so delete needs confirm:true (dry_run:true shows what would be deleted; git_undo can upload it again only when a local copy exists). git_repo_info section branches lists remote branches. Returns {branch, remote, activity_id, can_undo}."),
            {
                let m = one("action", e(REMOTE_BRANCH_ACTIONS, "publish, track or delete"));
                let m = add(m, "branch", s("publish: local branch (default current); track: remote branch as remote/name; delete: the branch name on the server"));
                let m = add(m, "remote", s("Remote name for publish and delete (default: the upstream remote, else origin)"));
                let m = add(m, "local_name", s("track only: local branch name (default: the remote branch's name)"));
                let m = add(m, "switch", b("track only: switch to the new local branch (default true)"));
                let m = add(m, "confirm", b(CONFIRM_DESC));
                add(m, "dry_run", b(DRY_RUN_DESC))
            },
            &["action"],
        ),
        tool(
            "git_branch_manage",
            w("Rename or delete a local branch, or set which remote branch it tracks (set_upstream with upstream like \"origin/main\"). Deleting a branch whose commits are not merged anywhere is refused (error_kind needs_confirm) unless confirm:true; its last commit is kept, so git_undo brings the branch back. Create and switch branches with git_branch_create and git_checkout. Returns {branch, activity_id, can_undo}."),
            {
                let m = one("action", e(BRANCH_ACTIONS, "rename, delete or set_upstream"));
                let m = add(m, "name", s("The local branch"));
                let m = add(m, "new_name", s("rename only: the new branch name"));
                let m = add(m, "upstream", s("set_upstream only: remote branch to track, e.g. origin/main"));
                add(m, "confirm", b(CONFIRM_DESC))
            },
            &["action", "name"],
        ),
        tool(
            "git_reset",
            w("Move the current branch to another commit (target: oid, branch, or HEAD~N). mode soft keeps the changes staged, mixed (the default) keeps them as unstaged changes, hard also DISCARDS uncommitted work. hard needs confirm:true; dry_run:true lists the commits that leave the branch and the files whose changes would be lost. A safety copy is kept, so git_undo restores. Use git_revert instead for commits already on the server. Returns {target, mode, activity_id, can_undo}."),
            {
                let m = one("target", s("Commit to move to: oid from git_history, a branch, or HEAD~N"));
                let m = add(m, "mode", e(RESET_MODES, "soft, mixed (default) or hard"));
                let m = add(m, "confirm", b(CONFIRM_DESC));
                add(m, "dry_run", b(DRY_RUN_DESC))
            },
            &["target"],
        ),
        tool(
            "git_set_identity",
            w("Set the name and email recorded on commits, for this repository (scope repo, the default) or for every repository of this user (scope global). Needed before the first commit on a new machine. git_repo_info section identity shows the current values; git_undo puts the old ones back. Returns {name, email, scope, activity_id, can_undo}."),
            {
                let m = one("name", s("Author name, e.g. Jane Doe"));
                let m = add(m, "email", s("Author email address"));
                add(m, "scope", e(IDENTITY_SCOPES, "repo (default): this repository only; global: every repository of this user"))
            },
            &["name", "email"],
        ),
        tool(
            "git_clone",
            format!("Download a repository from url into folder (an absolute path of a new or empty folder). Supports https://, ssh://, git@host:path, file:// and local paths. Network; credentials come from the user's own git setup. Returns {{path, git_dir, activity_id, can_undo}}: open the copy with set_workspace_folder. A clone cannot be undone from here (delete the folder). {ERRORS} {APPROVAL_NOTE}"),
            add(one("url", s("Repository address")), "folder", s("Absolute path of the new (or empty) folder to clone into")),
            &["url", "folder"],
        ),
        tool(
            "git_init",
            format!("Start version control in an existing folder (git init). Use when the workspace folder is not a git repository yet. Returns {{path, git_dir, activity_id, can_undo}}. {ERRORS} {APPROVAL_NOTE}"),
            one("folder", s("Absolute path of an existing folder")),
            &["folder"],
        ),
    ]
}

// ── handlers ────────────────────────────────────────────────────────────

fn checked(a: &Map<String, Value>, spec: &[Arg]) -> Result<(), CallOutcome> {
    check(a, spec).map_err(|e| match e {
        CallOutcome::InvalidParams(m) => invalid(m),
        other => other,
    })
}

fn nonblank(a: &Map<String, Value>, keys: &[&str]) -> Result<(), CallOutcome> {
    for k in keys {
        if let Some(v) = a.get(*k).and_then(Value::as_str) {
            if v.trim().is_empty() {
                return Err(invalid(format!("{k} must not be empty")));
            }
        }
    }
    Ok(())
}

fn str_of<'a>(a: &'a Map<String, Value>, k: &str) -> Option<&'a str> {
    a.get(k).and_then(Value::as_str)
}

fn flag(a: &Map<String, Value>, k: &str) -> bool {
    a.get(k).and_then(Value::as_bool).unwrap_or(false)
}

/// `keys` are allowed only when `cond` holds (for `what`).
fn only_for(
    a: &Map<String, Value>,
    keys: &[&str],
    cond: bool,
    what: &str,
) -> Result<(), CallOutcome> {
    if cond {
        return Ok(());
    }
    for k in keys {
        if a.contains_key(*k) {
            return Err(invalid(format!("{k} is only for {what}")));
        }
    }
    Ok(())
}

fn needs(a: &Map<String, Value>, key: &str, what: &str) -> Result<(), CallOutcome> {
    if a.contains_key(key) {
        Ok(())
    } else {
        Err(invalid(format!("{key} is required for {what}")))
    }
}

/// A repository address git would hand to a program instead of a server:
/// "ext::cmd" / "fd::" transport helpers, or an option ("-..."). IPv6
/// literals ("https://[::1]/r") are addresses, not helpers.
fn unsafe_url(url: &str) -> Option<&'static str> {
    if url.starts_with('-') {
        return Some("url may not start with '-'");
    }
    if let Some(i) = url.find("::") {
        let scheme = &url[..i];
        if !scheme.is_empty()
            && scheme
                .chars()
                .all(|c| c.is_ascii_alphanumeric() || "+-.".contains(c))
        {
            return Some("transport helpers (ext::, fd::) are not allowed in url");
        }
    }
    None
}

fn is_absolute(p: &str) -> bool {
    p.starts_with('/') || p.starts_with('\\') || (p.len() > 2 && p.as_bytes()[1] == b':')
}

/// paths or all:true, exactly one.
fn paths_or_all(a: &Map<String, Value>) -> Result<(), CallOutcome> {
    let all = flag(a, "all");
    match (a.contains_key("paths"), all) {
        (true, true) => Err(invalid("give paths or all: true, not both")),
        (false, false) => Err(invalid(
            "paths must be a non-empty array of file paths (or pass all: true)",
        )),
        _ => Ok(()),
    }
}

fn rewrite_steps(a: &Map<String, Value>) -> Result<(), CallOutcome> {
    let Some(steps) = a.get("steps").and_then(Value::as_array) else {
        return Err(invalid("steps must be an array of {commit, op, message?}"));
    };
    if steps.is_empty() || steps.len() > MAX_REWRITE_STEPS {
        return Err(invalid(format!(
            "steps must list 1 to {MAX_REWRITE_STEPS} commits"
        )));
    }
    for (i, st) in steps.iter().enumerate() {
        let Some(o) = st.as_object() else {
            return Err(invalid(format!(
                "steps[{i}] must be an object {{commit, op, message?}}"
            )));
        };
        for k in o.keys() {
            if !["commit", "op", "message"].contains(&k.as_str()) {
                return Err(invalid(format!("steps[{i}]: unexpected argument {k:?}")));
            }
        }
        match o.get("commit").and_then(Value::as_str) {
            Some(c) if !c.trim().is_empty() && !c.starts_with('-') => {}
            _ => {
                return Err(invalid(format!(
                    "steps[{i}].commit must be a commit id from git_history"
                )))
            }
        }
        let op = o.get("op").and_then(Value::as_str).unwrap_or("");
        if !REWRITE_OPS.contains(&op) {
            return Err(invalid(format!(
                "steps[{i}].op must be one of {}",
                REWRITE_OPS.join("|")
            )));
        }
        match o.get("message") {
            None => {
                if op == "reword" {
                    return Err(invalid(format!("steps[{i}]: reword needs the new message")));
                }
            }
            Some(Value::String(m)) => {
                if m.chars().count() > MAX_MESSAGE {
                    return Err(invalid(format!(
                        "steps[{i}].message is longer than {MAX_MESSAGE} characters"
                    )));
                }
                if op == "reword" && m.trim().is_empty() {
                    return Err(invalid(format!("steps[{i}]: reword needs the new message")));
                }
            }
            Some(_) => return Err(invalid(format!("steps[{i}].message must be a string"))),
        }
    }
    if steps
        .first()
        .and_then(|s| s.get("op"))
        .and_then(Value::as_str)
        == Some("squash")
    {
        return Err(invalid(
            "the first step cannot be squash: a squashed commit joins the kept commit before it",
        ));
    }
    Ok(())
}

/// Validates one engine-backed git tool's arguments.
fn validate(name: &str, a: &Map<String, Value>) -> Result<(), CallOutcome> {
    use Kind::*;
    nonblank(
        a,
        &[
            "name",
            "message",
            "activity_id",
            "commit",
            "ref",
            "target",
            "remote",
            "branch",
            "url",
            "folder",
            "new_name",
            "upstream",
            "local_name",
            "start_point",
            "email",
            "option",
            "cursor",
            "path",
        ],
    )?;
    match name {
        "git_stage" | "git_unstage" => {
            checked(a, &[opt("paths", StrArray), opt("all", Bool)])?;
            paths_or_all(a)
        }
        "git_discard" => {
            checked(
                a,
                &[
                    opt("paths", StrArray),
                    opt("all", Bool),
                    opt("include_untracked", Bool),
                    opt("confirm", Bool),
                    opt("dry_run", Bool),
                ],
            )?;
            paths_or_all(a)
        }
        "git_commit" => {
            checked(a, &[req("message", Str), opt("amend", Bool)])?;
            if str_of(a, "message").is_some_and(|m| m.chars().count() > MAX_MESSAGE) {
                return Err(invalid(format!(
                    "message too long (max {MAX_MESSAGE} characters)"
                )));
            }
            Ok(())
        }
        "git_branch_create" => checked(
            a,
            &[
                req("name", Str),
                opt("switch", Bool),
                opt("start_point", Str),
            ],
        ),
        "git_checkout" => checked(
            a,
            &[
                req("name", Str),
                opt("discard_local_changes", Bool),
                opt("confirm", Bool),
            ],
        ),
        "git_stash" => {
            checked(
                a,
                &[
                    req("action", Enum(STASH_ACTIONS)),
                    opt("message", Str),
                    opt("index", Int(0, 1000)),
                    opt("include_untracked", Bool),
                ],
            )?;
            let push = str_of(a, "action") == Some("push");
            only_for(a, &["message", "include_untracked"], push, "action push")?;
            only_for(a, &["index"], !push, "actions pop, apply and drop")
        }
        "git_fetch" => {
            if !a.is_empty() {
                return Err(invalid(
                    "git_fetch takes no arguments: it fetches every remote",
                ));
            }
            Ok(())
        }
        "git_pull" => {
            checked(
                a,
                &[
                    opt("mode", Enum(PULL_MODES)),
                    opt("remote", Str),
                    opt("branch", Str),
                ],
            )?;
            if a.contains_key("branch") && !a.contains_key("remote") {
                return Err(invalid("branch needs remote (name both, or neither)"));
            }
            Ok(())
        }
        "git_push" => checked(
            a,
            &[
                opt("remote", Str),
                opt("branch", Str),
                opt("set_upstream", Bool),
            ],
        ),
        "git_activity" => checked(
            a,
            &[
                opt("activity_id", Str),
                opt("limit", Int(1, 100)),
                opt("cursor", Str),
                opt("source", Enum(SOURCES)),
            ],
        ),
        "git_history" => checked(
            a,
            &[
                opt("commit", Str),
                opt("ref", Str),
                opt("all_branches", Bool),
                opt("path", Str),
                opt("limit", Int(1, 200)),
                opt("cursor", Str),
            ],
        ),
        "git_repo_info" => checked(a, &[opt("section", Enum(SECTIONS))]),
        "git_undo" => checked(
            a,
            &[
                req("activity_id", Str),
                opt("option", Str),
                opt("confirm", Bool),
                opt("dry_run", Bool),
            ],
        ),
        "git_rewrite_history" => {
            checked(
                a,
                &[
                    req("steps", Any),
                    opt("allow_pushed", Bool),
                    opt("dry_run", Bool),
                    opt("confirm", Bool),
                ],
            )?;
            rewrite_steps(a)
        }
        "git_merge" => checked(a, &[req("ref", Str), opt("no_ff", Bool)]),
        "git_conflict" => {
            checked(
                a,
                &[
                    req("action", Enum(CONFLICT_ACTIONS)),
                    opt("paths", StrArray),
                    opt("confirm", Bool),
                    opt("dry_run", Bool),
                ],
            )?;
            let action = str_of(a, "action").unwrap_or("");
            let with_paths = matches!(action, "keep_ours" | "keep_theirs" | "mark_resolved");
            if with_paths {
                needs(a, "paths", "keep_ours, keep_theirs and mark_resolved")?;
            }
            only_for(
                a,
                &["paths"],
                with_paths,
                "keep_ours, keep_theirs and mark_resolved",
            )
        }
        "git_revert" | "git_cherry_pick" => checked(a, &[req("commit", Str)]),
        "git_tag" => {
            checked(
                a,
                &[
                    req("action", Enum(TAG_ACTIONS)),
                    req("name", Str),
                    opt("target", Str),
                    opt("message", Str),
                    opt("remote", Str),
                ],
            )?;
            let action = str_of(a, "action").unwrap_or("");
            only_for(
                a,
                &["target", "message"],
                action == "create",
                "action create",
            )?;
            only_for(a, &["remote"], action == "push", "action push")
        }
        "git_remote" => {
            checked(
                a,
                &[
                    req("action", Enum(REMOTE_ACTIONS)),
                    opt("name", Str),
                    opt("url", Str),
                    opt("new_name", Str),
                ],
            )?;
            let action = str_of(a, "action").unwrap_or("");
            if let Some(why) = a.get("url").and_then(Value::as_str).and_then(unsafe_url) {
                return Err(invalid(why));
            }
            only_for(a, &["new_name"], action == "rename", "action rename")?;
            only_for(
                a,
                &["url"],
                matches!(action, "add" | "set_url" | "test"),
                "actions add, set_url and test",
            )?;
            match action {
                "test" => {
                    if a.contains_key("name") == a.contains_key("url") {
                        return Err(invalid("test needs name or url (exactly one)"));
                    }
                    Ok(())
                }
                "add" | "set_url" => {
                    needs(a, "name", &format!("action {action}"))?;
                    needs(a, "url", &format!("action {action}"))
                }
                "rename" => {
                    needs(a, "name", "action rename")?;
                    needs(a, "new_name", "action rename")
                }
                _ => needs(a, "name", "action remove"),
            }
        }
        "git_remote_branch" => {
            checked(
                a,
                &[
                    req("action", Enum(REMOTE_BRANCH_ACTIONS)),
                    opt("branch", Str),
                    opt("remote", Str),
                    opt("local_name", Str),
                    opt("switch", Bool),
                    opt("confirm", Bool),
                    opt("dry_run", Bool),
                ],
            )?;
            let action = str_of(a, "action").unwrap_or("");
            only_for(
                a,
                &["local_name", "switch"],
                action == "track",
                "action track",
            )?;
            match action {
                "track" => {
                    needs(a, "branch", "action track")?;
                    if !str_of(a, "branch").is_some_and(|b| b.contains('/')) {
                        return Err(invalid(
                            "track needs branch as remote/name, e.g. origin/feature",
                        ));
                    }
                    Ok(())
                }
                "delete" => needs(a, "branch", "action delete"),
                _ => Ok(()),
            }
        }
        "git_branch_manage" => {
            checked(
                a,
                &[
                    req("action", Enum(BRANCH_ACTIONS)),
                    req("name", Str),
                    opt("new_name", Str),
                    opt("upstream", Str),
                    opt("confirm", Bool),
                ],
            )?;
            let action = str_of(a, "action").unwrap_or("");
            only_for(a, &["new_name"], action == "rename", "action rename")?;
            only_for(
                a,
                &["upstream"],
                action == "set_upstream",
                "action set_upstream",
            )?;
            match action {
                "rename" => needs(a, "new_name", "action rename"),
                "set_upstream" => needs(a, "upstream", "action set_upstream"),
                _ => Ok(()),
            }
        }
        "git_reset" => checked(
            a,
            &[
                req("target", Str),
                opt("mode", Enum(RESET_MODES)),
                opt("confirm", Bool),
                opt("dry_run", Bool),
            ],
        ),
        "git_set_identity" => {
            checked(
                a,
                &[
                    req("name", Str),
                    req("email", Str),
                    opt("scope", Enum(IDENTITY_SCOPES)),
                ],
            )?;
            if !str_of(a, "email").is_some_and(|m| m.contains('@')) {
                return Err(invalid("email must be an email address"));
            }
            Ok(())
        }
        "git_clone" => {
            checked(a, &[req("url", Str), req("folder", Str)])?;
            if let Some(why) = unsafe_url(str_of(a, "url").unwrap_or("")) {
                return Err(invalid(why));
            }
            if !is_absolute(str_of(a, "folder").unwrap_or("")) {
                return Err(invalid("folder must be an absolute path"));
            }
            Ok(())
        }
        "git_init" => {
            checked(a, &[req("folder", Str)])?;
            if !is_absolute(str_of(a, "folder").unwrap_or("")) {
                return Err(invalid("folder must be an absolute path"));
            }
            Ok(())
        }
        _ => Ok(()),
    }
}

/// Validate, then forward the same arguments to the bridge verb of the same name.
pub(super) fn call(t: &mut dyn EditorTransport, name: &str, a: &Map<String, Value>) -> CallOutcome {
    if !ENGINE_TOOLS.contains(&name) {
        return CallOutcome::UnknownTool(name.to_string());
    }
    if let Err(e) = validate(name, a) {
        return e;
    }
    from_transport(t.call_verb(name, Value::Object(a.clone())))
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn every_kind_has_a_specific_next_step() {
        let fallback = default_next_step("no_such_kind");
        for k in ERROR_KINDS {
            let s = default_next_step(k);
            assert!(!s.trim().is_empty(), "{k}");
            if *k != "failed" {
                assert_ne!(s, fallback, "{k} uses the fallback text");
            }
        }
    }

    #[test]
    fn plain_errors_are_classified() {
        let k = |m: &str| classify(m).0;
        assert_eq!(k("denied by user"), "denied");
        assert_eq!(k("approval unavailable"), "denied");
        assert_eq!(k("approval timed out"), "approval_timeout");
        assert_eq!(
            k(crate::transport::socket::NOT_RUNNING),
            "editor_unavailable"
        );
        assert_eq!(k("unknown verb: git_undo"), "unsupported");
        assert_eq!(
            k("the workspace folder is not inside a git repository"),
            "not_a_repo"
        );
        assert_eq!(
            k("refusing .env: it matches the credential deny-list"),
            "refused"
        );
        assert_eq!(k("no local branch named 'x'"), "not_found");
        assert_eq!(
            k("timed out waiting for the git_push response from the editor"),
            "editor_unavailable"
        );
        assert_eq!(k("file has unsaved changes"), "failed");
        assert_eq!(k("something odd"), "failed");
    }

    #[test]
    fn transport_helpers_are_refused_but_ipv6_is_an_address() {
        assert!(unsafe_url("ext::sh -c id").is_some());
        assert!(unsafe_url("fd::3").is_some());
        assert!(unsafe_url("--upload-pack=x").is_some());
        assert!(unsafe_url("https://[::1]:8080/r.git").is_none());
        assert!(unsafe_url("git@example.invalid:team/r.git").is_none());
        assert!(unsafe_url("/srv/git/r.git").is_none());
    }

    #[test]
    fn structured_bridge_errors_keep_their_extras() {
        let text = json!({
            "error": "Choose how to undo this: revert, force_back.",
            "error_kind": "needs_confirm",
            "activity_id": "a1",
            "can_undo": true,
            "options": [{ "id": "revert" }],
        })
        .to_string();
        let CallOutcome::ToolError(out) = from_error_text(&text) else {
            panic!("expected a tool error");
        };
        let v: Value = serde_json::from_str(&out).unwrap();
        assert_eq!(v["error_kind"], "needs_confirm");
        assert_eq!(v["activity_id"], "a1");
        assert_eq!(v["can_undo"], true);
        assert_eq!(v["options"][0]["id"], "revert");
        assert_eq!(v["next_step"], default_next_step("needs_confirm"));
        assert_eq!(v["ok"], false);
    }
}
