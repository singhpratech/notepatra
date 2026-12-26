# MCP: let your AI assistant drive the editor

`notepatra-mcp` connects Claude Desktop, Claude Code, OpenAI Codex and any MCP client to the running editor. 136 tools; every write is approved by you, inside the editor.

From v0.1.118, Notepatra ships **`notepatra-mcp`** — a stdio JSON-RPC 2.0 [Model Context Protocol](https://modelcontextprotocol.io) server that connects external AI assistants (Claude Desktop, Claude Code, OpenAI Codex, the OpenAI Agents SDK, and any spec-compliant MCP client) to the running editor over a local socket. **Local by default.** The server opens no network connections of its own: stdio to the client, a local socket to the editor. Tools that use a saved database connection talk to that database with the credentials you stored: `run_query`, `list_tables`, `describe_table` (read) and `test_connection` (act) do so without a card, `export_query_results` and `execute_sql` only after you approve. The REST and git network tools (`rest_request`, `git_fetch`, `git_pull`, `git_push`) run only after you approve them.

**136 tools in three tiers**:

| Tier | Tools | Gate |
|---|---|---|
| **Read** (49) | tabs and editor: `list_open_tabs`, `read_tab`, `get_selection`, `get_status`, `app_info`, `list_recent_files`, `list_languages`, `get_capabilities`, `get_preferences`, `list_symbols`; search: `find_in_tab`, `search_project`; Noter: `list_notes`, `read_note`, `list_reminders`, `search_notes`; Git: `git_status`, `git_diff`, `git_log`, `git_show`, `git_branch`, `list_hunks`, `list_conflicts`, `git_repo_info`, `git_history`, `git_activity`; diagrams: `validate_npd`, `get_diagram_source`, `mermaid_to_npd`; SQL and saved connections: `run_sql`, `list_connections`, `run_query`, `list_tables`, `describe_table`; pure text tools: `format_json`, `format_sql`, `format_html`, `check_brackets`, `fix_brackets`, `repair_json`, `hash_text`, `encode_text`, `diff_text`, `markdown_convert`, `generate_password`, `hex_dump`; REST helpers: `parse_http_file`, `curl_to_request`, `request_to_curl` | No card. Observation only, but the tools that use a saved connection (`run_query`, `list_tables`, `describe_table`) query that database with its stored credentials |
| **Act** (22) | tabs and navigation: `open_file`, `new_tab`, `activate_tab`, `goto_line`, `select_range`, `set_language`, `set_read_only`, `bookmarks`, `fold`; view: `set_view`, `set_theme`, `set_preview`, `compare_tabs`, `compare_with_file`; Noter and diagrams: `open_note`, `open_noter`, `create_diagram`; data: `open_data_analyst`, `render_chart`, `open_connections_dialog`, `open_schema_browser`, `test_connection` | No card. Visible, non-destructive editor actions; view and theme changes are saved as preferences; `test_connection` opens a saved connection to report whether it works |
| **Write** (65) | editing: `insert_text`, `replace_selection`, `apply_edit`, `undo`, `redo`, `transform_lines`, `convert_case`, `comment_lines`, `line_edit`, `set_eol`, `set_encoding`; tabs and files: `save_tab`, `save_all`, `close_tab`, `reload_tab`, `rename_file`, `set_workspace_folder`, `set_preference`, `clear_recent_files`; Noter: `create_note`, `append_note`, `set_reminder`, `rename_note`, `trash_note`, `restore_note`, `delete_note_permanently`, `delete_reminder`, `snooze_reminder`, `dismiss_reminder`, `export_note`; diagrams and exports: `set_diagram_source`, `export_diagram`, `export_query_results`, `export_chart`; Git: `git_stage`, `git_unstage`, `git_commit`, `git_branch_create`, `git_checkout`, `git_stash`, `git_discard`, `git_hunk`, `resolve_conflict`, `git_fetch`, `git_pull`, `git_push`, `git_undo`, `git_rewrite_history`, `git_merge`, `git_conflict`, `git_revert`, `git_cherry_pick`, `git_tag`, `git_remote`, `git_remote_branch`, `git_branch_manage`, `git_reset`, `git_set_identity`, `git_clone`, `git_init`; data and REST: `execute_sql`, `add_connection`, `update_connection`, `delete_connection`, `rest_request` | **Approve/Deny card inside the editor**: 120 s auto-deny, FIFO one card at a time, no headless bypass (`close_tab` / `reload_tab` skip the card only when nothing unsaved would be lost) |

Since v0.1.141 the git tools run through the same engine as Tahni's buttons: every change lands in its activity log and returns an `activity_id` that `git_undo` reverses, destructive actions (`git_reset` hard, `git_rewrite_history`, deleting a server branch, `git_conflict` abort, discarding everything) stop with a preview until called again with `confirm: true` or answer a `dry_run`, and every git error carries an `error_kind` and a plain-English `next_step`. `find_in_tab` and `search_project` also take an optional `regex` flag. `run_sql` is **SELECT-only** (rejected by the SQL classifier otherwise) and, on the Full/DuckDB edition, runs in an engine sandbox — the target file is materialized into an in-memory table, then DuckDB's external filesystem access is disabled (`enable_external_access=false`) before the untrusted query runs, so it cannot read host files. Since v0.1.119 the sidecar also supports Windows over a named pipe.

Hook it up in one line each (from v0.1.118):

```sh
# Claude Code (Anthropic)
claude mcp add notepatra -- notepatra-mcp --socket
```

```toml
# Codex CLI (OpenAI) — ~/.codex/config.toml
[mcp_servers.notepatra]
command = "notepatra-mcp"
args = ["--socket"]
```

Full tool reference, Claude Desktop / Agents SDK snippets, security model, and honest limitations (the editor must be running; cloud-only connector surfaces can't reach a desktop editor). Each release also ships a prebuilt, cosign-signed Windows sidecar (`notepatra-mcp-windows-x64.zip`) and a one-click Claude Desktop bundle (`notepatra-mcp.mcpb`); `cargo install notepatra-mcp` works on every platform: [docs/mcp.html](../docs/mcp.html) / [notepatra.org/mcp.html](https://notepatra.org/mcp.html).

---

[Back to the README](../README.md) · [All guides](README.md) · [notepatra.org/docs](https://notepatra.org/docs.html)
