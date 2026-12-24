// SPDX-License-Identifier: GPL-3.0-or-later
//! Mock answers for the v0.1.141 engine-backed git verbs. Result and error
//! SHAPES mirror the C++ bridge (src/mcp_bridge_git.cpp): results carry
//! activity_id and can_undo, failures carry error_kind (as a JSON object in
//! the error text, the way the socket transport hands it over), and
//! destructive calls without confirm answer needs_confirm with a preview.
//! The repository is a small in-memory stand-in with an activity log.

use serde_json::{json, Map, Value};

use super::control::{rel_path, secret, MOCK_REPO};
use super::{MockEditor, TransportError};

/// The verbs this module answers (the rest of git stays in control.rs).
pub(super) fn handles(verb: &str) -> bool {
    matches!(
        verb,
        "git_stage"
            | "git_unstage"
            | "git_discard"
            | "git_commit"
            | "git_branch_create"
            | "git_checkout"
            | "git_stash"
            | "git_fetch"
            | "git_pull"
            | "git_push"
            | "git_activity"
            | "git_history"
            | "git_repo_info"
            | "git_undo"
            | "git_rewrite_history"
            | "git_merge"
            | "git_conflict"
            | "git_revert"
            | "git_cherry_pick"
            | "git_tag"
            | "git_remote"
            | "git_remote_branch"
            | "git_branch_manage"
            | "git_reset"
            | "git_set_identity"
            | "git_clone"
            | "git_init"
    )
}

#[derive(Clone)]
struct Commit {
    oid: String,
    subject: String,
}

pub(super) struct State {
    log: Vec<Value>, // oldest first
    seq: u64,
    made: u64,            // commits created in this session (stable mock oids)
    commits: Vec<Commit>, // newest first
    pushed: usize,        // the oldest `pushed` commits are on the server
    remotes: Vec<(String, String)>,
    remote_branches: Vec<String>,
    tags: Vec<(String, String)>,
    stashes: Vec<String>, // 0 = latest
    identity: (String, String),
    upstream: Option<String>,
    in_progress: String,
}

fn oid(seed: &str) -> String {
    format!("{seed:0<40}")
}

impl Default for State {
    fn default() -> Self {
        let commits = vec![
            Commit {
                oid: oid("4d32cc8"),
                subject: "ci: harden NSIS install fallback".into(),
            },
            Commit {
                oid: oid("0a180a9"),
                subject: "docs: bare-binary size bump".into(),
            },
            Commit {
                oid: oid("1859cab"),
                subject: "v0.1.116: Compare readability".into(),
            },
        ];
        let first = commits[2].oid.clone();
        Self {
            // One entry made from the Git tool's window, so git_activity and
            // git_undo have something to show before any MCP write.
            log: vec![json!({
                "activity_id": "mock-0000", "time": "2026-12-24T11:58:00Z",
                "action": "commit", "title": "Commit (Save version)", "source": "button",
                "ok": true, "can_undo": true, "undone": false,
                "undo": "Take the commit back; its changes stay staged.",
            })],
            seq: 0,
            made: 0,
            pushed: commits.len(),
            commits,
            remotes: vec![(
                "origin".into(),
                "https://example.invalid/user/project.git".into(),
            )],
            remote_branches: vec![
                "origin/main".into(),
                "origin/feature/lexer".into(),
                "origin/release".into(),
            ],
            tags: vec![("v0.1.0".into(), first)],
            stashes: Vec::new(),
            identity: ("Mock User".into(), "mock@example.invalid".into()),
            upstream: Some("origin/main".into()),
            in_progress: String::new(),
        }
    }
}

fn gerr(kind: &str, msg: impl Into<String>) -> TransportError {
    gerr_x(kind, msg, json!({}))
}

/// The bridge's structured failure, as the socket transport delivers it.
fn gerr_x(kind: &str, msg: impl Into<String>, extra: Value) -> TransportError {
    let mut o = Map::new();
    o.insert("error".into(), json!(msg.into()));
    o.insert("error_kind".into(), json!(kind));
    o.insert("activity_id".into(), Value::Null);
    o.insert("can_undo".into(), json!(false));
    if let Value::Object(m) = extra {
        o.extend(m);
    }
    TransportError(Value::Object(o).to_string())
}

fn s<'a>(a: &'a Value, k: &str) -> &'a str {
    a.get(k).and_then(Value::as_str).unwrap_or("")
}

fn b(a: &Value, k: &str, def: bool) -> bool {
    a.get(k).and_then(Value::as_bool).unwrap_or(def)
}

fn dry(extra: Value) -> Value {
    let mut o =
        json!({ "dry_run": true, "changed": false, "activity_id": null, "can_undo": false });
    if let (Value::Object(m), Value::Object(x)) = (&mut o, extra) {
        m.extend(x);
    }
    o
}

fn rel(p: &str) -> Result<String, TransportError> {
    rel_path(p).map_err(|e| gerr("refused", e.0))
}

fn paths(a: &Value) -> Result<Vec<String>, TransportError> {
    a.get("paths")
        .and_then(Value::as_array)
        .map(|v| v.iter().map(|p| rel(p.as_str().unwrap_or(""))).collect())
        .unwrap_or_else(|| Ok(Vec::new()))
}

impl MockEditor {
    /// Adds an activity entry and returns the result fields every write carries.
    fn logged(
        &mut self,
        action: &str,
        title: &str,
        undo: Option<&str>,
        options: Option<Value>,
        mut result: Value,
    ) -> Value {
        let g = &mut self.git;
        g.seq += 1;
        let id = format!("mock-{:04}", g.seq);
        let mut e = json!({
            "activity_id": id, "time": format!("2026-12-24T12:{:02}:00Z", g.seq % 60),
            "action": action, "title": title, "source": "mcp", "ok": true,
            "can_undo": undo.is_some(), "undone": false,
        });
        match undo {
            Some(u) => e["undo"] = json!(u),
            None => e["undo_unavailable"] = json!("Nothing to undo for this action."),
        }
        if let Some(o) = options {
            e["options"] = o;
        }
        g.log.push(e.clone());
        if let Value::Object(m) = &mut result {
            m.insert("message".into(), json!(format!("{title}: done")));
            m.insert("activity_id".into(), json!(id));
            m.insert("can_undo".into(), json!(undo.is_some()));
            match undo {
                Some(u) => m.insert("undo".into(), json!(u)),
                None => m.insert(
                    "undo_unavailable".into(),
                    json!("Nothing to undo for this action."),
                ),
            };
        }
        result
    }

    fn new_commit(&mut self, subject: &str) -> String {
        self.git.made += 1;
        let o = format!("c{:06x}{:033x}", self.git.made, self.git.made);
        self.git.commits.insert(
            0,
            Commit {
                oid: o.clone(),
                subject: subject.to_string(),
            },
        );
        o
    }

    fn find_commit(&self, r: &str) -> Option<usize> {
        if r == "HEAD" || r == self.control.branch {
            return Some(0);
        }
        if let Some(n) = r
            .strip_prefix("HEAD~")
            .and_then(|n| n.parse::<usize>().ok())
        {
            return (n < self.git.commits.len()).then_some(n);
        }
        if self.control.branches.iter().any(|x| x == r) {
            return Some(0);
        }
        if let Some((_, t)) = self.git.tags.iter().find(|(n, _)| n == r) {
            let t = t.clone();
            return self.git.commits.iter().position(|c| c.oid == t);
        }
        if r.len() >= 4 {
            return self.git.commits.iter().position(|c| c.oid.starts_with(r));
        }
        None
    }

    fn changed(&self) -> Vec<String> {
        let c = &self.control;
        let mut v: Vec<String> = c.staged.clone();
        for p in c.modified.iter().chain(&c.untracked).chain(&c.conflicts) {
            if !v.contains(p) {
                v.push(p.clone());
            }
        }
        v
    }

    fn default_remote(&self) -> String {
        self.git
            .upstream
            .as_deref()
            .and_then(|u| u.split_once('/'))
            .map(|(r, _)| r.to_string())
            .unwrap_or_else(|| "origin".into())
    }

    fn has_remote(&self, name: &str) -> bool {
        self.git.remotes.iter().any(|(n, _)| n == name)
    }

    pub(super) fn mock_git(&mut self, verb: &str, a: &Value) -> Result<Value, TransportError> {
        match verb {
            "git_stage" => {
                let (list, skipped) = if b(a, "all", false) {
                    let mut ok = Vec::new();
                    let mut skip = Vec::new();
                    for p in self.changed() {
                        if self.control.staged.contains(&p) {
                            continue;
                        }
                        if secret(&p) {
                            skip.push(p);
                        } else {
                            ok.push(p);
                        }
                    }
                    if ok.is_empty() {
                        return Err(gerr(
                            "refused",
                            "nothing to stage (no changes in the working tree)",
                        ));
                    }
                    (ok, skip)
                } else {
                    let ps = paths(a)?;
                    for p in &ps {
                        let c = &self.control;
                        if !c.modified.contains(p)
                            && !c.untracked.contains(p)
                            && !c.conflicts.contains(p)
                        {
                            return Err(gerr(
                                "refused",
                                format!(
                                    "nothing to stage for {p} (no changes in the working tree)"
                                ),
                            ));
                        }
                    }
                    (ps, Vec::new())
                };
                self.check_approval()?;
                for p in &list {
                    let c = &mut self.control;
                    c.modified.retain(|x| x != p);
                    c.untracked.retain(|x| x != p);
                    c.conflicts.retain(|x| x != p);
                    if !c.staged.contains(p) {
                        c.staged.push(p.clone());
                    }
                }
                let mut r = json!({ "staged": list });
                if !skipped.is_empty() {
                    r["skipped"] = json!(skipped);
                }
                Ok(self.logged("stage", "Stage files", Some("Unstage them again."), None, r))
            }
            "git_unstage" => {
                let list = if b(a, "all", false) {
                    if self.control.staged.is_empty() {
                        return Err(gerr("refused", "nothing is staged"));
                    }
                    self.control.staged.clone()
                } else {
                    let ps = paths(a)?;
                    if let Some(p) = ps.iter().find(|p| !self.control.staged.contains(p)) {
                        return Err(gerr("refused", format!("{p} is not staged")));
                    }
                    ps
                };
                self.check_approval()?;
                for p in &list {
                    self.control.staged.retain(|x| x != p);
                    self.control.modified.push(p.clone());
                }
                Ok(self.logged(
                    "unstage",
                    "Unstage files",
                    Some("Stage them again."),
                    None,
                    json!({ "unstaged": list }),
                ))
            }
            "git_discard" => {
                let untracked_too = b(a, "include_untracked", false);
                let (discard, delete): (Vec<String>, Vec<String>) = if b(a, "all", false) {
                    let c = &self.control;
                    let d: Vec<String> = c
                        .staged
                        .iter()
                        .chain(&c.modified)
                        .filter(|p| !c.untracked.contains(p))
                        .cloned()
                        .collect();
                    let del = if untracked_too {
                        c.untracked.clone()
                    } else {
                        Vec::new()
                    };
                    (d, del)
                } else {
                    let mut d = Vec::new();
                    let mut del = Vec::new();
                    for p in paths(a)? {
                        let c = &self.control;
                        if c.untracked.contains(&p) {
                            if !untracked_too {
                                return Err(gerr(
                                    "refused",
                                    format!("{p} is untracked: git_discard never deletes untracked files unless include_untracked is true"),
                                ));
                            }
                            del.push(p);
                        } else if c.modified.contains(&p) || c.staged.contains(&p) {
                            d.push(p);
                        } else {
                            return Err(gerr(
                                "refused",
                                format!("{p} has no uncommitted changes to discard"),
                            ));
                        }
                    }
                    (d, del)
                };
                if discard.is_empty() && delete.is_empty() {
                    return Err(gerr(
                        "refused",
                        "nothing to discard: there are no uncommitted changes",
                    ));
                }
                let preview = json!({ "discard": discard, "delete": delete });
                if b(a, "dry_run", false) {
                    return Ok(dry(json!({ "preview": preview })));
                }
                if (b(a, "all", false) || !delete.is_empty()) && !b(a, "confirm", false) {
                    return Err(gerr_x(
                        "needs_confirm",
                        "This throws away uncommitted work (a safety copy is kept for git_undo). Confirm to go ahead.",
                        json!({ "preview": preview }),
                    ));
                }
                self.check_approval()?;
                let c = &mut self.control;
                c.staged.retain(|x| !discard.contains(x));
                c.modified.retain(|x| !discard.contains(x));
                c.untracked.retain(|x| !delete.contains(x));
                let mut r = json!({ "discarded": discard });
                if !delete.is_empty() {
                    r["deleted"] = json!(delete);
                }
                Ok(self.logged(
                    "discard",
                    "Discard changes",
                    Some("Bring the discarded changes back from the safety copy."),
                    None,
                    r,
                ))
            }
            "git_commit" => {
                let amend = b(a, "amend", false);
                if self.control.staged.is_empty() && !amend {
                    return Err(gerr("refused", "nothing is staged: stage files with git_stage first (git_commit never commits unstaged changes)"));
                }
                self.check_approval()?;
                let msg = s(a, "message").lines().next().unwrap_or("").to_string();
                if amend {
                    self.git.commits.remove(0);
                }
                let o = self.new_commit(&msg);
                let files = std::mem::take(&mut self.control.staged);
                let r = json!({ "commit": &o[..7], "oid": o, "branch": self.control.branch, "files": files, "amend": amend });
                Ok(self.logged(
                    if amend { "amend" } else { "commit" },
                    "Commit (Save version)",
                    Some("Take the commit back; its changes stay staged."),
                    None,
                    r,
                ))
            }
            "git_branch_create" => {
                let name = s(a, "name").to_string();
                if name.starts_with('-') || name.contains("..") || name.contains(' ') {
                    return Err(gerr(
                        "invalid_arguments",
                        format!("invalid branch name: {name}"),
                    ));
                }
                if self.control.branches.contains(&name) {
                    return Err(gerr("refused", format!("branch '{name}' already exists")));
                }
                if let Some(sp) = a.get("start_point").and_then(Value::as_str) {
                    if self.find_commit(sp).is_none() {
                        return Err(gerr("not_found", format!("Unknown branch or commit {sp}.")));
                    }
                }
                self.check_approval()?;
                self.control.branches.push(name.clone());
                let sw = b(a, "switch", false);
                if sw {
                    self.control.branch = name.clone();
                }
                Ok(self.logged(
                    "branch_create",
                    &format!("Create branch {name}"),
                    Some("Delete the new branch."),
                    None,
                    json!({ "branch": name, "switched": sw }),
                ))
            }
            "git_checkout" => {
                let name = s(a, "name").to_string();
                if !self.control.branches.contains(&name) {
                    let remote = format!("origin/{name}");
                    let next = if self.git.remote_branches.contains(&remote) {
                        format!("'{remote}' exists on the server: use git_remote_branch with action track and branch {remote}.")
                    } else {
                        "git_repo_info section branches lists the local branches.".to_string()
                    };
                    return Err(gerr_x(
                        "not_found",
                        format!("no local branch named '{name}'"),
                        json!({ "next_step": next }),
                    ));
                }
                if name == self.control.branch {
                    return Err(gerr("refused", format!("already on branch '{name}'")));
                }
                if b(a, "discard_local_changes", false) && !b(a, "confirm", false) {
                    return Err(gerr_x(
                        "needs_confirm",
                        "Switching with discard_local_changes overwrites uncommitted changes (a safety copy is kept). Confirm to go ahead.",
                        json!({ "preview": { "overwritten": self.control.modified } }),
                    ));
                }
                self.check_approval()?;
                let prev = std::mem::replace(&mut self.control.branch, name.clone());
                Ok(self.logged(
                    "checkout",
                    &format!("Switch to {name}"),
                    Some(&format!("Switch back to {prev}.")),
                    None,
                    json!({ "branch": name }),
                ))
            }
            "git_stash" => {
                let action = s(a, "action").to_string();
                let idx = a.get("index").and_then(Value::as_u64).unwrap_or(0) as usize;
                if action == "push" {
                    if self.changed().is_empty() {
                        return Err(gerr(
                            "refused",
                            "nothing to stash: the working tree is clean",
                        ));
                    }
                } else if self.git.stashes.is_empty() {
                    return Err(gerr("not_found", format!("there is no stash to {action}")));
                } else if idx >= self.git.stashes.len() {
                    return Err(gerr(
                        "not_found",
                        format!(
                            "there is no stash@{{{idx}}} (there are {})",
                            self.git.stashes.len()
                        ),
                    ));
                }
                self.check_approval()?;
                let undo = match action.as_str() {
                    "push" => {
                        let msg = a
                            .get("message")
                            .and_then(Value::as_str)
                            .unwrap_or("WIP on main");
                        self.git.stashes.insert(0, msg.to_string());
                        let c = &mut self.control;
                        c.staged.clear();
                        c.modified.clear();
                        if b(a, "include_untracked", true) {
                            c.untracked.clear();
                        }
                        "Bring the stashed changes back (pop)."
                    }
                    "pop" => {
                        self.git.stashes.remove(idx);
                        self.control.modified.push("src/stashed.rs".into());
                        "Put the changes back into the stash."
                    }
                    "apply" => {
                        self.control.modified.push("src/stashed.rs".into());
                        "Put your files back as before the apply."
                    }
                    _ => {
                        self.git.stashes.remove(idx);
                        "Put the stash back."
                    }
                };
                let mut r = json!({ "action": action, "output": "" });
                if action != "push" {
                    r["index"] = json!(idx);
                }
                Ok(self.logged(
                    &format!("stash_{action}"),
                    &format!("Stash {action}"),
                    Some(undo),
                    None,
                    r,
                ))
            }
            "git_fetch" => {
                if self.git.remotes.is_empty() {
                    return Err(gerr_x(
                        "refused",
                        "this repository has no remote",
                        json!({ "next_step": "Add one with git_remote action add, then fetch." }),
                    ));
                }
                self.check_approval()?;
                let r = json!({ "ok": true, "branch": self.control.branch, "output": "" });
                Ok(self.logged("fetch", "Fetch (Check the server for news)", None, None, r))
            }
            "git_pull" => {
                let mode = a
                    .get("mode")
                    .and_then(Value::as_str)
                    .unwrap_or("ff_only")
                    .to_string();
                if a.get("remote").is_none() && self.git.upstream.is_none() {
                    return Err(gerr_x(
                        "refused",
                        format!(
                            "branch '{}' has no upstream configured",
                            self.control.branch
                        ),
                        json!({ "next_step": "Pass remote and branch, or publish the branch first with git_remote_branch action publish." }),
                    ));
                }
                if let Some(r) = a.get("remote").and_then(Value::as_str) {
                    if !self.has_remote(r) {
                        return Err(gerr("not_found", format!("no remote named '{r}'")));
                    }
                }
                self.check_approval()?;
                let r = json!({ "ok": true, "branch": self.control.branch, "mode": mode, "output": "Already up to date." });
                Ok(self.logged("pull", "Pull (Get latest)", None, None, r))
            }
            "git_push" => {
                let set_up = b(a, "set_upstream", false);
                let remote = a
                    .get("remote")
                    .and_then(Value::as_str)
                    .map(str::to_string)
                    .unwrap_or_else(|| self.default_remote());
                if !self.has_remote(&remote) {
                    return Err(gerr("not_found", format!("no remote named '{remote}'")));
                }
                let branch = a
                    .get("branch")
                    .and_then(Value::as_str)
                    .map(str::to_string)
                    .unwrap_or_else(|| self.control.branch.clone());
                if !self.control.branches.contains(&branch) {
                    return Err(gerr(
                        "not_found",
                        format!("no local branch named '{branch}'"),
                    ));
                }
                if self.git.upstream.is_none() && !set_up && a.get("remote").is_none() {
                    return Err(gerr_x(
                        "refused",
                        format!("branch '{branch}' has no upstream configured"),
                        json!({ "next_step": format!("Call git_push again with set_upstream: true to publish '{branch}' to '{remote}' and link it.") }),
                    ));
                }
                self.check_approval()?;
                if set_up {
                    self.git.upstream = Some(format!("{remote}/{branch}"));
                }
                let rb = format!("{remote}/{branch}");
                if !self.git.remote_branches.contains(&rb) {
                    self.git.remote_branches.push(rb);
                }
                self.git.pushed = self.git.commits.len();
                let options = json!([
                    { "id": "revert", "label": "Revert and push", "detail": "Adds commits that undo the pushed changes and pushes them.", "requires_confirm": false, "dangerous": false },
                    { "id": "force_back", "label": "Move the server back", "detail": "Moves the server branch back with force-with-lease; others may lose work.", "requires_confirm": true, "dangerous": true },
                ]);
                let r = json!({ "ok": true, "branch": branch, "remote": remote, "output": "Everything up-to-date" });
                Ok(self.logged(
                    "push",
                    "Push (Send to server)",
                    Some("Revert and push, or move the server branch back."),
                    Some(options),
                    r,
                ))
            }
            "git_activity" => self.mock_activity(a),
            "git_history" => {
                if let Some(c) = a.get("commit").and_then(Value::as_str) {
                    let Some(i) = self.find_commit(c) else {
                        return Err(gerr("not_found", format!("Unknown commit {c}.")));
                    };
                    let cm = &self.git.commits[i];
                    let parents: Vec<&str> = self
                        .git
                        .commits
                        .get(i + 1)
                        .map(|p| p.oid.as_str())
                        .into_iter()
                        .collect();
                    return Ok(json!({ "commit": {
                        "oid": cm.oid, "parents": parents, "author": "Mock User",
                        "email": "mock@example.invalid", "date": "2026-12-24T12:00:00Z",
                        "message": cm.subject,
                        "files": [{ "path": "src/lib.rs", "status": "M", "added": 3, "removed": 1, "binary": false }],
                    }}));
                }
                if let Some(r) = a.get("ref").and_then(Value::as_str) {
                    if self.find_commit(r).is_none() {
                        return Err(gerr("not_found", format!("Unknown branch or commit {r}.")));
                    }
                }
                let skip: usize = match a.get("cursor").and_then(Value::as_str) {
                    None => 0,
                    Some(c) => c.parse().map_err(|_| {
                        gerr(
                            "invalid_arguments",
                            format!("cursor {c:?} is not a cursor this tool returned"),
                        )
                    })?,
                };
                let limit = a.get("limit").and_then(Value::as_u64).unwrap_or(30) as usize;
                let n = self.git.commits.len();
                let commits: Vec<Value> = self
                    .git
                    .commits
                    .iter()
                    .enumerate()
                    .skip(skip)
                    .take(limit)
                    .map(|(i, c)| {
                        let parents: Vec<&str> = self.git.commits.get(i + 1).map(|p| p.oid.as_str()).into_iter().collect();
                        let refs: Vec<String> = if i == 0 { vec![format!("HEAD -> {}", self.control.branch)] } else { Vec::new() };
                        json!({ "oid": c.oid, "short": &c.oid[..7], "parents": parents, "author": "Mock User",
                                "email": "mock@example.invalid", "date": "2026-12-24T12:00:00Z",
                                "subject": c.subject, "refs": refs })
                    })
                    .collect();
                let next = (skip + limit < n).then(|| (skip + limit).to_string());
                Ok(
                    json!({ "branch": self.control.branch, "head": self.git.commits[0].oid, "commits": commits, "next_cursor": next }),
                )
            }
            "git_repo_info" => Ok(self.mock_repo_info(s(a, "section"))),
            "git_undo" => self.mock_undo(a),
            "git_rewrite_history" => self.mock_rewrite(a),
            "git_merge" => {
                let r = s(a, "ref").to_string();
                if !self.git.in_progress.is_empty() {
                    return Err(gerr(
                        "in_progress",
                        format!(
                            "Finish or abort the {} in progress first.",
                            self.git.in_progress
                        ),
                    ));
                }
                if self.find_commit(&r).is_none() && !self.git.remote_branches.contains(&r) {
                    return Err(gerr("not_found", format!("Unknown branch or commit {r}.")));
                }
                self.check_approval()?;
                if r == "feature/lexer" {
                    // The demo conflict: src/merge.rs is conflicted on both sides.
                    self.git.in_progress = "merging".into();
                    let mut e = self.logged(
                        "merge",
                        &format!("Merge {r} into the current branch"),
                        Some("Abort and go back to how things were before."),
                        None,
                        json!({}),
                    );
                    e["left_state"] = json!("merging");
                    return Err(gerr_x("conflict", "1 file has conflicts. Pick a side for each (or edit it), mark it resolved, then Continue. Or Abort, or Undo.", e));
                }
                let o = self.new_commit(&format!("Merge {r}"));
                Ok(self.logged(
                    "merge",
                    &format!("Merge {r} into the current branch"),
                    Some("Move the branch back to before the merge."),
                    None,
                    json!({ "oid": o }),
                ))
            }
            "git_conflict" => self.mock_conflict(a),
            "git_revert" | "git_cherry_pick" => {
                let c = s(a, "commit").to_string();
                let Some(i) = self.find_commit(&c) else {
                    return Err(gerr("not_found", format!("Unknown commit {c}.")));
                };
                self.check_approval()?;
                let subject = self.git.commits[i].subject.clone();
                let (action, title) = if verb == "git_revert" {
                    ("revert", format!("Revert \"{subject}\""))
                } else {
                    ("cherry_pick", subject.clone())
                };
                let o = self.new_commit(&title);
                Ok(self.logged(
                    action,
                    &title,
                    Some("Move the branch back to before it."),
                    None,
                    json!({ "oid": o }),
                ))
            }
            "git_tag" => {
                let action = s(a, "action").to_string();
                let name = s(a, "name").to_string();
                let exists = self.git.tags.iter().any(|(n, _)| *n == name);
                match action.as_str() {
                    "create" => {
                        if exists {
                            return Err(gerr("refused", format!("tag '{name}' already exists")));
                        }
                        let target = a.get("target").and_then(Value::as_str).unwrap_or("HEAD");
                        let Some(i) = self.find_commit(target) else {
                            return Err(gerr("not_found", format!("Unknown commit {target}.")));
                        };
                        self.check_approval()?;
                        let o = self.git.commits[i].oid.clone();
                        self.git.tags.push((name.clone(), o));
                        Ok(self.logged(
                            "tag_create",
                            &format!("Create tag {name}"),
                            Some("Delete the tag."),
                            None,
                            json!({ "tag": name }),
                        ))
                    }
                    "delete" => {
                        if !exists {
                            return Err(gerr("not_found", format!("there is no tag '{name}'")));
                        }
                        self.check_approval()?;
                        self.git.tags.retain(|(n, _)| *n != name);
                        Ok(self.logged(
                            "tag_delete",
                            &format!("Delete tag {name}"),
                            Some("Put the tag back."),
                            None,
                            json!({ "tag": name }),
                        ))
                    }
                    _ => {
                        if !exists {
                            return Err(gerr("not_found", format!("there is no tag '{name}'")));
                        }
                        let remote = a
                            .get("remote")
                            .and_then(Value::as_str)
                            .map(str::to_string)
                            .unwrap_or_else(|| self.default_remote());
                        if !self.has_remote(&remote) {
                            return Err(gerr("not_found", format!("no remote named '{remote}'")));
                        }
                        self.check_approval()?;
                        Ok(self.logged(
                            "tag_push",
                            &format!("Push tag {name} to {remote}"),
                            Some("Delete the tag on the server again."),
                            None,
                            json!({ "tag": name, "remote": remote }),
                        ))
                    }
                }
            }
            "git_remote" => self.mock_remote(a),
            "git_remote_branch" => self.mock_remote_branch(a),
            "git_branch_manage" => self.mock_branch_manage(a),
            "git_reset" => {
                let target = s(a, "target").to_string();
                let mode = a
                    .get("mode")
                    .and_then(Value::as_str)
                    .unwrap_or("mixed")
                    .to_string();
                let Some(i) = self.find_commit(&target) else {
                    return Err(gerr("not_found", format!("Unknown commit {target}.")));
                };
                let leaving: Vec<Value> = self.git.commits[..i]
                    .iter()
                    .map(|c| json!({ "oid": c.oid, "subject": c.subject }))
                    .collect();
                let files: Vec<String> = if mode == "hard" {
                    self.changed()
                } else {
                    Vec::new()
                };
                let preview = json!({ "target_oid": self.git.commits[i].oid, "mode": mode, "commits_leaving": leaving, "files_discarded": files });
                if b(a, "dry_run", false) {
                    return Ok(dry(preview));
                }
                if mode == "hard" && !b(a, "confirm", false) {
                    return Err(gerr_x("needs_confirm", "reset --hard discards uncommitted work (a safety copy is kept for git_undo). Confirm to go ahead.", preview));
                }
                self.check_approval()?;
                self.git.commits.drain(..i);
                self.git.pushed = self.git.pushed.min(self.git.commits.len());
                if mode == "hard" {
                    let c = &mut self.control;
                    c.staged.clear();
                    c.modified.clear();
                }
                Ok(self.logged(
                    "reset",
                    &format!("Reset to {target} ({mode})"),
                    Some("Move the branch back to where it was."),
                    None,
                    json!({ "target": target, "mode": mode }),
                ))
            }
            "git_set_identity" => {
                self.check_approval()?;
                let scope = a
                    .get("scope")
                    .and_then(Value::as_str)
                    .unwrap_or("repo")
                    .to_string();
                self.git.identity = (s(a, "name").to_string(), s(a, "email").to_string());
                Ok(self.logged(
                    "identity",
                    "Set your name and email",
                    Some("Put back the previous name and email."),
                    None,
                    json!({ "name": s(a, "name"), "email": s(a, "email"), "scope": scope }),
                ))
            }
            "git_clone" | "git_init" => {
                let folder = s(a, "folder").trim_end_matches('/').to_string();
                if verb == "git_init" && folder == MOCK_REPO {
                    return Err(gerr("refused", "Versions are already on for this folder."));
                }
                if verb == "git_clone" && folder == MOCK_REPO {
                    return Err(gerr(
                        "refused",
                        "Choose a repository address and an empty or new folder.",
                    ));
                }
                self.check_approval()?;
                self.git.seq += 1;
                let id = format!("mock-{:04}", self.git.seq);
                // The entry goes into the NEW repository's activity log.
                Ok(json!({
                    "path": folder, "git_dir": format!("{folder}/.git"),
                    "message": if verb == "git_clone" { "Downloaded the repository." } else { "This folder now keeps versions." },
                    "activity_id": id, "can_undo": false,
                    "undo_unavailable": format!("To undo, delete {folder}/.git (or the folder)."),
                }))
            }
            other => Err(gerr("unsupported", format!("unknown verb: {other}"))),
        }
    }

    fn mock_activity(&self, a: &Value) -> Result<Value, TransportError> {
        if let Some(id) = a.get("activity_id").and_then(Value::as_str) {
            let Some(e) = self.git.log.iter().find(|e| e["activity_id"] == id) else {
                return Err(gerr("not_found", format!("no activity entry with id {id}")));
            };
            let mut d = e.clone();
            d["explanation"] = json!(format!("{} (mock)", e["title"].as_str().unwrap_or("")));
            d["commands"] = json!([{ "args": ["status"], "exit": 0, "ms": 1, "output": "" }]);
            d["ref_changes"] = json!([]);
            return Ok(json!({ "entry": d }));
        }
        let source = a.get("source").and_then(Value::as_str).unwrap_or("all");
        let limit = a.get("limit").and_then(Value::as_u64).unwrap_or(20) as usize;
        let all: Vec<&Value> = self
            .git
            .log
            .iter()
            .rev()
            .filter(|e| source == "all" || e["source"] == source)
            .collect();
        let start = match a.get("cursor").and_then(Value::as_str) {
            None => 0,
            Some(c) => match all.iter().position(|e| e["activity_id"] == c) {
                Some(p) => p + 1,
                None => {
                    return Err(gerr(
                        "invalid_arguments",
                        format!("cursor {c:?} is not an activity id in this log (it may have been dropped); list again without cursor"),
                    ))
                }
            },
        };
        let page: Vec<Value> = all
            .iter()
            .skip(start)
            .take(limit)
            .map(|e| (*e).clone())
            .collect();
        let next = (start + limit < all.len())
            .then(|| page.last().map(|e| e["activity_id"].clone()))
            .flatten()
            .unwrap_or(Value::Null);
        Ok(
            json!({ "repo_root": MOCK_REPO, "entries": page, "next_cursor": next, "total": all.len() }),
        )
    }

    fn mock_repo_info(&self, section: &str) -> Value {
        let section = if section.is_empty() { "all" } else { section };
        let want = |s: &str| section == "all" || section == s;
        let c = &self.control;
        let g = &self.git;
        let mut r = json!({
            "repo_root": MOCK_REPO, "branch": c.branch, "head": g.commits.first().map(|c| c.oid.clone()),
            "detached": false, "upstream": g.upstream, "ahead": g.commits.len() - g.pushed.min(g.commits.len()),
            "behind": 0, "state": g.in_progress,
        });
        if want("status") {
            r["staged"] = json!(c.staged);
            r["unstaged"] = json!(c.modified);
            r["untracked"] = json!(c.untracked);
            r["conflicts"] = json!(c.conflicts);
            r["truncated"] = json!(false);
        }
        if want("branches") {
            let local: Vec<Value> = c.branches.iter().map(|b| json!({
                "name": b, "current": *b == c.branch,
                "upstream": if *b == c.branch { g.upstream.clone() } else { None },
                "ahead": 0, "behind": 0, "upstream_gone": false,
                "oid": g.commits.first().map(|c| c.oid.clone()), "subject": g.commits.first().map(|c| c.subject.clone()),
            })).collect();
            let remote: Vec<Value> = g.remote_branches.iter().map(|b| json!({
                "name": b, "remote": b.split('/').next().unwrap_or(""), "oid": g.commits.last().map(|c| c.oid.clone()),
            })).collect();
            r["branches"] = json!({ "local": local, "remote": remote });
        }
        if want("remotes") {
            r["remotes"] = json!(g
                .remotes
                .iter()
                .map(|(n, u)| json!({ "name": n, "fetch_url": u, "push_url": u }))
                .collect::<Vec<_>>());
        }
        if want("tags") {
            r["tags"] = json!(g
                .tags
                .iter()
                .map(|(n, t)| json!({ "name": n, "target": t, "annotated": false, "subject": "" }))
                .collect::<Vec<_>>());
        }
        if want("stashes") {
            r["stashes"] = json!(g
                .stashes
                .iter()
                .enumerate()
                .map(|(i, m)| json!({ "index": i, "message": m, "oid": oid(&format!("5a5{i}")) }))
                .collect::<Vec<_>>());
        }
        if want("identity") {
            r["identity"] =
                json!({ "name": g.identity.0, "email": g.identity.1, "scope": "local" });
        }
        r
    }

    fn mock_undo(&mut self, a: &Value) -> Result<Value, TransportError> {
        let id = s(a, "activity_id").to_string();
        let Some(i) = self
            .git
            .log
            .iter()
            .position(|e| e["activity_id"] == id.as_str())
        else {
            return Err(gerr("not_found", format!("no activity entry with id {id}")));
        };
        let e = self.git.log[i].clone();
        if e["undone"] == true {
            return Err(gerr("refused", "This was already undone."));
        }
        if e["can_undo"] != true {
            let why = e["undo_unavailable"]
                .as_str()
                .unwrap_or("This can't be undone.")
                .to_string();
            return Err(gerr("refused", why));
        }
        let mut option = a.get("option").and_then(Value::as_str).map(str::to_string);
        if let Some(opts) = e["options"].as_array() {
            let ids: Vec<&str> = opts.iter().filter_map(|o| o["id"].as_str()).collect();
            if option.is_none() && ids.len() == 1 {
                option = Some(ids[0].to_string());
            }
            let chosen = option
                .as_deref()
                .and_then(|o| opts.iter().find(|x| x["id"] == o));
            match chosen {
                None => {
                    return Err(gerr_x(
                        "needs_confirm",
                        format!("Choose how to undo this: {}.", ids.join(", ")),
                        json!({ "options": opts, "next_step": "Call git_undo again with option set to one of the listed ids (and confirm: true if that option requires it), after the user picked one." }),
                    ))
                }
                Some(o)
                    if o["requires_confirm"] == true
                        && !b(a, "confirm", false)
                        && !b(a, "dry_run", false) =>
                {
                    return Err(gerr_x(
                        "needs_confirm",
                        format!(
                            "{}: {} Confirm to go ahead.",
                            o["label"].as_str().unwrap_or(""),
                            o["detail"].as_str().unwrap_or("")
                        ),
                        json!({ "options": opts }),
                    ))
                }
                _ => {}
            }
        }
        if b(a, "dry_run", false) {
            return Ok(dry(
                json!({ "target": { "activity_id": id, "title": e["title"], "action": e["action"], "undo": e["undo"], "option": option, "options": e.get("options") } }),
            ));
        }
        self.check_approval()?;
        self.git.log[i]["undone"] = json!(true);
        self.git.log[i]["can_undo"] = json!(false);
        if e["action"] == "merge" && self.git.in_progress == "merging" {
            self.git.in_progress.clear();
        }
        let title = format!("Undo: {}", e["title"].as_str().unwrap_or(""));
        let mut r = self.logged("undo", &title, None, None, json!({ "undid": id }));
        r["undo_unavailable"] =
            json!("An undo can't be undone from here; do the action again if you need it.");
        let n = self.git.log.len() - 1;
        self.git.log[n]["undoes"] = json!(id);
        self.git.log[i]["undone_by"] = r["activity_id"].clone();
        Ok(r)
    }

    fn mock_rewrite(&mut self, a: &Value) -> Result<Value, TransportError> {
        if !self.git.in_progress.is_empty() {
            return Err(gerr(
                "in_progress",
                format!(
                    "Finish or abort the {} in progress first.",
                    self.git.in_progress
                ),
            ));
        }
        let steps = a
            .get("steps")
            .and_then(Value::as_array)
            .cloned()
            .unwrap_or_default();
        let n = steps.len();
        if n > self.git.commits.len() {
            return Err(gerr(
                "refused",
                "Select a continuous run of commits that ends with the newest one.",
            ));
        }
        let mut full = Vec::new();
        for st in &steps {
            let c = st["commit"].as_str().unwrap_or("");
            let Some(i) = (c.len() >= 4)
                .then(|| self.git.commits.iter().position(|x| x.oid.starts_with(c)))
                .flatten()
            else {
                return Err(gerr("not_found", format!("Unknown commit {c}.")));
            };
            if full.contains(&i) {
                return Err(gerr("not_found", format!("Unknown commit {c}.")));
            }
            full.push(i);
        }
        let mut sorted = full.clone();
        sorted.sort_unstable();
        if sorted != (0..n).collect::<Vec<_>>() {
            return Err(gerr(
                "refused",
                "Select a continuous run of commits that ends with the newest one.",
            ));
        }
        // Plan: groups of kept commits, oldest first.
        let mut plan: Vec<Value> = Vec::new();
        let mut dropped = Vec::new();
        for (st, &i) in steps.iter().zip(&full) {
            let c = &self.git.commits[i];
            match st["op"].as_str().unwrap_or("pick") {
                "drop" => dropped.push(json!(c.oid)),
                "squash" => {
                    let Some(last) = plan.last_mut() else {
                        return Err(gerr(
                            "refused",
                            "A squashed commit needs a kept commit before it to join.",
                        ));
                    };
                    last["op"] = json!("squash");
                    if let Some(arr) = last["commits"].as_array_mut() {
                        arr.push(json!(c.oid));
                    }
                }
                op => {
                    let subject = if op == "reword" {
                        st["message"]
                            .as_str()
                            .unwrap_or("")
                            .lines()
                            .next()
                            .unwrap_or("")
                            .to_string()
                    } else {
                        c.subject.clone()
                    };
                    plan.push(json!({ "op": op, "subject": subject, "commits": [c.oid] }));
                }
            }
        }
        if plan.is_empty() && n == self.git.commits.len() {
            return Err(gerr("refused", "At least one commit must stay."));
        }
        let first_pushed = self.git.commits.len() - self.git.pushed.min(self.git.commits.len());
        let pushed = full.iter().filter(|&&i| i >= first_pushed).count();
        let new_order: Vec<usize> = steps
            .iter()
            .zip(&full)
            .filter(|(s, _)| s["op"] != "drop")
            .map(|(_, &i)| i)
            .collect();
        let mut old_order = new_order.clone();
        old_order.sort_unstable_by(|x, y| y.cmp(x));
        let summary = json!({
            "branch": self.control.branch, "head": self.git.commits[0].oid,
            "base": self.git.commits.get(n).map(|c| c.oid.clone()),
            "commits_in_range": n, "pushed": pushed, "needs_force_push": pushed > 0,
            "reordered": old_order != new_order, "plan": plan, "dropped": dropped,
        });
        if b(a, "dry_run", false) {
            return Ok(dry(json!({ "plan": summary })));
        }
        if pushed > 0 && !b(a, "allow_pushed", false) {
            return Err(gerr_x(
                "needs_confirm",
                format!("{pushed} of these commits are already on the server. Rewriting them changes history that others may have."),
                json!({ "plan": summary, "next_step": "Prefer git_revert for commits on the server. To rewrite anyway, call again with allow_pushed: true and confirm: true after the user agreed; the branch will then need a force push, which these tools never do." }),
            ));
        }
        if !b(a, "confirm", false) {
            return Err(gerr_x(
                "needs_confirm",
                "Rewriting history gives these commits new ids. Review the plan, then call again with confirm: true.",
                json!({ "plan": summary }),
            ));
        }
        self.check_approval()?;
        let backup = self.git.commits[0].oid.clone();
        let rest = self.git.commits.split_off(n);
        self.git.commits = rest;
        for g in &plan {
            self.new_commit(g["subject"].as_str().unwrap_or(""));
        }
        let tip = self.git.commits[0].oid.clone();
        let mut r = self.logged(
            "rewrite",
            &format!("Rewrite history ({n} commits)"),
            Some("Put history back as it was before the rewrite."),
            None,
            json!({ "new_tip": tip, "backup": backup }),
        );
        if plan.iter().any(|g| g["op"] == "split") {
            self.git.in_progress = "rebasing".into();
            r["left_state"] = json!("rebasing");
            r["next_step"] = json!("Stage and commit the split commit's changes in parts (git_stage, git_commit), then call git_conflict with action continue.");
        }
        Ok(r)
    }

    fn mock_conflict(&mut self, a: &Value) -> Result<Value, TransportError> {
        let action = s(a, "action").to_string();
        match action.as_str() {
            "keep_ours" | "keep_theirs" | "mark_resolved" => {
                let ps = paths(a)?;
                if let Some(p) = ps.iter().find(|p| !self.control.conflicts.contains(p)) {
                    return Err(gerr("refused", format!("{p} is not conflicted")));
                }
                self.check_approval()?;
                let mut ids = Vec::new();
                let mut last = json!({});
                for p in &ps {
                    self.control.conflicts.retain(|x| x != p);
                    self.control.staged.push(p.clone());
                    last = self.logged(
                        &format!("conflict_{action}"),
                        &format!("Resolve {p} ({action})"),
                        Some("Put the conflict back."),
                        None,
                        json!({}),
                    );
                    ids.push(last["activity_id"].clone());
                }
                last["resolved"] = json!(ps);
                last["activity_ids"] = json!(ids);
                Ok(last)
            }
            "continue" => {
                if self.git.in_progress.is_empty() {
                    return Err(gerr(
                        "refused",
                        "There is no merge, rebase, cherry-pick or revert in progress.",
                    ));
                }
                if !self.control.conflicts.is_empty() {
                    return Err(gerr(
                        "conflict",
                        format!(
                            "{} file(s) still have conflicts.",
                            self.control.conflicts.len()
                        ),
                    ));
                }
                self.check_approval()?;
                let what = std::mem::take(&mut self.git.in_progress);
                if what == "merging" {
                    self.new_commit("Merge feature/lexer");
                }
                Ok(self.logged(
                    "continue",
                    &format!("Continue the {what}"),
                    Some("Go back to before the operation."),
                    None,
                    json!({}),
                ))
            }
            _ => {
                if self.git.in_progress.is_empty() {
                    return Err(gerr(
                        "refused",
                        "There is no merge, rebase, cherry-pick or revert in progress.",
                    ));
                }
                let preview =
                    json!({ "state": self.git.in_progress, "conflicts": self.control.conflicts });
                if b(a, "dry_run", false) {
                    return Ok(dry(json!({ "preview": preview })));
                }
                if !b(a, "confirm", false) {
                    return Err(gerr_x("needs_confirm", format!("Abort the {} in progress? Files go back to how they were before it started; this cannot be undone.", self.git.in_progress), json!({ "preview": preview })));
                }
                self.check_approval()?;
                let what = std::mem::take(&mut self.git.in_progress);
                let mut r =
                    self.logged("abort", &format!("Abort the {what}"), None, None, json!({}));
                r["undo_unavailable"] = json!("An abort can't be undone.");
                Ok(r)
            }
        }
    }

    fn mock_remote(&mut self, a: &Value) -> Result<Value, TransportError> {
        let action = s(a, "action").to_string();
        let name = s(a, "name").to_string();
        let exists = self.has_remote(&name);
        match action.as_str() {
            "test" => {
                if !name.is_empty() && !exists {
                    return Err(gerr("not_found", format!("no remote named '{name}'")));
                }
                let url = s(a, "url");
                // A new address waits for the card; a configured remote does not.
                if !url.is_empty() {
                    self.check_approval()?;
                }
                if url.contains("unreachable") {
                    return Err(gerr("network", "Couldn't reach the server. Check the address and your connection, then try again."));
                }
                Ok(
                    json!({ "reachable": true, "message": "The server answered.", "activity_id": null, "can_undo": false }),
                )
            }
            "add" => {
                if exists {
                    return Err(gerr("refused", format!("remote '{name}' already exists")));
                }
                self.check_approval()?;
                self.git
                    .remotes
                    .push((name.clone(), s(a, "url").to_string()));
                Ok(self.logged(
                    "remote_add",
                    &format!("Add server {name}"),
                    Some("Remove it again."),
                    None,
                    json!({ "remote": name }),
                ))
            }
            _ => {
                if !exists {
                    return Err(gerr("not_found", format!("no remote named '{name}'")));
                }
                let new_name = s(a, "new_name").to_string();
                if action == "rename" && self.has_remote(&new_name) {
                    return Err(gerr(
                        "refused",
                        format!("remote '{new_name}' already exists"),
                    ));
                }
                self.check_approval()?;
                let g = &mut self.git;
                match action.as_str() {
                    "remove" => g.remotes.retain(|(n, _)| *n != name),
                    "rename" => {
                        for r in &mut g.remotes {
                            if r.0 == name {
                                r.0 = new_name.clone();
                            }
                        }
                    }
                    _ => {
                        for r in &mut g.remotes {
                            if r.0 == name {
                                r.1 = s(a, "url").to_string();
                            }
                        }
                    }
                }
                let remote = if action == "rename" {
                    new_name
                } else {
                    name.clone()
                };
                Ok(self.logged(
                    &format!("remote_{action}"),
                    &format!("Server {name}: {action}"),
                    Some("Put the server settings back."),
                    None,
                    json!({ "remote": remote }),
                ))
            }
        }
    }

    fn mock_remote_branch(&mut self, a: &Value) -> Result<Value, TransportError> {
        let action = s(a, "action").to_string();
        match action.as_str() {
            "publish" => {
                let branch = a
                    .get("branch")
                    .and_then(Value::as_str)
                    .map(str::to_string)
                    .unwrap_or_else(|| self.control.branch.clone());
                if !self.control.branches.contains(&branch) {
                    return Err(gerr(
                        "not_found",
                        format!("no local branch named '{branch}'"),
                    ));
                }
                let remote = a
                    .get("remote")
                    .and_then(Value::as_str)
                    .map(str::to_string)
                    .unwrap_or_else(|| self.default_remote());
                if !self.has_remote(&remote) {
                    return Err(gerr("not_found", format!("no remote named '{remote}'")));
                }
                self.check_approval()?;
                let rb = format!("{remote}/{branch}");
                if !self.git.remote_branches.contains(&rb) {
                    self.git.remote_branches.push(rb.clone());
                }
                if branch == self.control.branch {
                    self.git.upstream = Some(rb);
                }
                Ok(self.logged(
                    "push",
                    &format!("Publish {branch} to {remote}"),
                    Some("Delete the branch on the server again."),
                    None,
                    json!({ "branch": branch, "remote": remote }),
                ))
            }
            "track" => {
                let rb = s(a, "branch").to_string();
                if !self.git.remote_branches.contains(&rb) {
                    return Err(gerr(
                        "not_found",
                        format!("no remote branch named '{rb}' (git_fetch first if it is new)"),
                    ));
                }
                let local = a
                    .get("local_name")
                    .and_then(Value::as_str)
                    .map(str::to_string)
                    .unwrap_or_else(|| {
                        rb.split_once('/')
                            .map(|(_, n)| n.to_string())
                            .unwrap_or_default()
                    });
                if self.control.branches.contains(&local) {
                    return Err(gerr("refused", format!("branch '{local}' already exists")));
                }
                self.check_approval()?;
                self.control.branches.push(local.clone());
                if b(a, "switch", true) {
                    self.control.branch = local.clone();
                    self.git.upstream = Some(rb.clone());
                }
                Ok(self.logged(
                    "track",
                    &format!("Track {rb} as {local}"),
                    Some("Delete the local branch again."),
                    None,
                    json!({ "branch": local, "remote": rb.split('/').next().unwrap_or("") }),
                ))
            }
            _ => {
                let remote = a
                    .get("remote")
                    .and_then(Value::as_str)
                    .map(str::to_string)
                    .unwrap_or_else(|| self.default_remote());
                let mut branch = s(a, "branch").to_string();
                if let Some(rest) = branch.strip_prefix(&format!("{remote}/")) {
                    branch = rest.to_string();
                }
                let rb = format!("{remote}/{branch}");
                if !self.git.remote_branches.contains(&rb) {
                    return Err(gerr(
                        "not_found",
                        format!("no branch '{branch}' on '{remote}'"),
                    ));
                }
                let preview = json!({ "remote": remote, "branch": branch, "last_known_commit": self.git.commits.last().map(|c| c.oid.clone()), "can_restore": true });
                if b(a, "dry_run", false) {
                    return Ok(dry(json!({ "preview": preview })));
                }
                if !b(a, "confirm", false) {
                    return Err(gerr_x("needs_confirm", format!("Deleting '{branch}' on '{remote}' changes the server for everyone. Confirm to go ahead."), json!({ "preview": preview })));
                }
                self.check_approval()?;
                self.git.remote_branches.retain(|x| *x != rb);
                Ok(self.logged(
                    "remote_branch_delete",
                    &format!("Delete {branch} from server {remote}"),
                    Some("Upload the branch to the server again."),
                    None,
                    json!({ "branch": branch, "remote": remote }),
                ))
            }
        }
    }

    fn mock_branch_manage(&mut self, a: &Value) -> Result<Value, TransportError> {
        let action = s(a, "action").to_string();
        let name = s(a, "name").to_string();
        if !self.control.branches.contains(&name) {
            return Err(gerr("not_found", format!("no local branch named '{name}'")));
        }
        match action.as_str() {
            "rename" => {
                let new_name = s(a, "new_name").to_string();
                if self.control.branches.contains(&new_name) {
                    return Err(gerr(
                        "refused",
                        format!("branch '{new_name}' already exists"),
                    ));
                }
                self.check_approval()?;
                for x in &mut self.control.branches {
                    if *x == name {
                        x.clone_from(&new_name);
                    }
                }
                if self.control.branch == name {
                    self.control.branch.clone_from(&new_name);
                }
                Ok(self.logged(
                    "branch_rename",
                    &format!("Rename branch {name} to {new_name}"),
                    Some("Rename it back."),
                    None,
                    json!({ "branch": new_name }),
                ))
            }
            "delete" => {
                if name == self.control.branch {
                    return Err(gerr(
                        "refused",
                        format!("'{name}' is the current branch: switch to another branch first"),
                    ));
                }
                if name == "feature/lexer" && !b(a, "confirm", false) {
                    return Err(gerr_x("needs_confirm", format!("Branch {name} has commits that no other branch has. Delete it anyway? (Undo can bring it back.)"),
                        json!({ "next_step": "Call git_branch_manage again with confirm: true if the user agrees; git_undo can bring the branch back." })));
                }
                self.check_approval()?;
                self.control.branches.retain(|x| *x != name);
                Ok(self.logged(
                    "branch_delete",
                    &format!("Delete branch {name}"),
                    Some("Bring the branch back."),
                    None,
                    json!({ "branch": name }),
                ))
            }
            _ => {
                let up = s(a, "upstream").to_string();
                if !self.git.remote_branches.contains(&up) {
                    return Err(gerr("not_found", format!("no remote branch named '{up}'")));
                }
                self.check_approval()?;
                if name == self.control.branch {
                    self.git.upstream = Some(up.clone());
                }
                Ok(self.logged(
                    "set_upstream",
                    &format!("Link {name} to {up}"),
                    Some("Put the previous link back."),
                    None,
                    json!({ "branch": name, "upstream": up }),
                ))
            }
        }
    }
}
