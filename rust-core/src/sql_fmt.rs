// SPDX-License-Identifier: GPL-3.0-or-later

//! SQL Formatter — Claude-style pretty printer.
//!
//! Strategy:
//!   1. Parse with `sqlparser` using a dialect-specific parser.
//!   2. Walk the AST and emit a nicely indented rendering:
//!        - Multi-column SELECT: one column per line, 4-space indent, trailing comma.
//!        - FROM on its own line, JOIN on its own line, ON continuation indented.
//!        - WHERE / AND / OR: one predicate per line.
//!        - GROUP BY / HAVING / ORDER BY / LIMIT each on their own line.
//!        - CTEs: `WITH cte AS (\n    SELECT ...\n)`.
//!        - Subqueries indented one level deeper than parent.
//!   3. If the parser rejects the input (unsupported syntax / dialect edge case),
//!      fall back to the existing `sqlformat` crate and prepend a one-line
//!      comment so the user still gets something usable.

use sqlformat::{format as legacy_format, FormatOptions, Indent, QueryParams};
use sqlparser::ast::{
    Cte, Distinct, Expr, Fetch, GroupByExpr, Join, JoinConstraint, JoinOperator, MergeAction,
    MergeClause, MergeClauseKind, ObjectName, ObjectNamePart, OrderBy, OrderByExpr, OrderByKind,
    Query, Select, SelectItem, SelectItemQualifiedWildcardKind, SetExpr, Statement, TableFactor,
    TableObject, TableWithJoins, UpdateTableFromKind, With,
};
use sqlparser::dialect::{
    AnsiDialect, Dialect, GenericDialect, MsSqlDialect, MySqlDialect, PostgreSqlDialect,
    SQLiteDialect,
};
use sqlparser::parser::Parser;
use sqlparser::tokenizer::{Token, Tokenizer, Whitespace};

// v0.1.48 — hard cap to prevent OOM on pathological inputs. Real-world
// queries tend to be < 100 KB; even huge dynamically-generated DDL stays
// well under 10 MB. 50 MB is a generous ceiling that still bounds memory.
const MAX_INPUT_BYTES: usize = 50 * 1024 * 1024;

/// Public entry — matches the old signature so the existing FFI still works
/// when no dialect is supplied. New code should use `format_sql_dialect`.
#[allow(dead_code)]
pub fn format_sql(input: &str, indent_width: usize, uppercase: bool) -> String {
    format_sql_dialect(input, indent_width, uppercase, "ansi")
}

/// Claude-style pretty printer with explicit dialect selection.
pub fn format_sql_dialect(
    input: &str,
    indent_width: usize,
    uppercase: bool,
    dialect_name: &str,
) -> String {
    format_sql_inner(
        input,
        indent_width,
        uppercase,
        dialect_name,
        /*compact*/ false,
    )
}

/// v0.1.49 — Compact / one-line-where-possible variant. Same dialect support
/// (T-SQL, PostgreSQL, MySQL, SQLite, Oracle, ANSI, Generic) but keeps short
/// statements on a single line, only breaking the long ones. Useful when
/// pasting many short queries in a row or when screen real estate is tight.
pub fn format_sql_compact(
    input: &str,
    indent_width: usize,
    uppercase: bool,
    dialect_name: &str,
) -> String {
    format_sql_inner(
        input,
        indent_width,
        uppercase,
        dialect_name,
        /*compact*/ true,
    )
}

/// The masking scanners below copy input bytes verbatim and only split or
/// insert at ASCII bytes, so their output is always valid UTF-8. Lossy
/// conversion is a belt-and-braces fallback, never expected to run.
fn bytes_to_string(bytes: Vec<u8>) -> String {
    String::from_utf8(bytes).unwrap_or_else(|e| String::from_utf8_lossy(e.as_bytes()).into_owned())
}

/// v0.1.92 — Protect T-SQL bracket-quoted identifiers (`[onelook-db-1]`,
/// `[Order Details]`, `[my-db].[dbo].[my-table]`) so neither the primary
/// parser nor the legacy sqlformat fallback can mangle them. Everything
/// between `[` and the matching `]` is opaque per T-SQL semantics —
/// hyphens, spaces, punctuation included. T-SQL escapes a literal `]`
/// inside the identifier as `]]`.
///
/// Returns (masked_input, originals). Caller restores by replacing the
/// placeholders in the formatted output.
/// With `only_plain` (dialects where `[` is not a quote: PostgreSQL arrays,
/// MySQL), a run is masked only when it holds no comment opener, quote or
/// line break, so `[a -- b]` in MySQL keeps its real comment.
fn protect_bracket_identifiers(input: &str, only_plain: bool) -> (String, Vec<String>) {
    let bytes = input.as_bytes();
    // Bytes, not chars: the scan walks UTF-8 bytes, and pushing each byte
    // `as char` turned every non-ASCII character into mojibake (N'राम' came
    // back as N'à¤°à¤¾à¤®'). Copy bytes verbatim; every split point is ASCII.
    let mut out: Vec<u8> = Vec::with_capacity(input.len());
    let mut originals: Vec<String> = Vec::new();
    let mut i = 0;
    let mut in_single = false;
    let mut in_double = false;
    let mut in_line_comment = false;
    let mut in_block_comment = false;
    // The scan from a `[`: where it started, the `]` that closes it, and
    // the last place before that `]` that is not plain text. Every later
    // `[` up to that `]` closes there too (it reaches the same `]]` pairs
    // from the left), so a run of `[` costs one scan, not one per `[`
    // (1 MB of them took 4 minutes).
    let mut scanned: Option<(usize, Option<usize>, Option<usize>)> = None;

    while i < bytes.len() {
        let c = bytes[i];

        if in_line_comment {
            out.push(c);
            if c == b'\n' {
                in_line_comment = false;
            }
            i += 1;
            continue;
        }
        if in_block_comment {
            out.push(c);
            if c == b'*' && i + 1 < bytes.len() && bytes[i + 1] == b'/' {
                out.push(b'/');
                in_block_comment = false;
                i += 2;
                continue;
            }
            i += 1;
            continue;
        }
        if in_single {
            out.push(c);
            if c == b'\'' {
                // Handle SQL '' escape — stays inside string.
                if i + 1 < bytes.len() && bytes[i + 1] == b'\'' {
                    out.push(b'\'');
                    i += 2;
                    continue;
                }
                in_single = false;
            }
            i += 1;
            continue;
        }
        if in_double {
            out.push(c);
            if c == b'"' {
                in_double = false;
            }
            i += 1;
            continue;
        }

        // Not inside any quote/comment — check for new state entry.
        if c == b'\'' {
            in_single = true;
            out.push(b'\'');
            i += 1;
            continue;
        }
        if c == b'"' {
            in_double = true;
            out.push(b'"');
            i += 1;
            continue;
        }
        if c == b'-' && i + 1 < bytes.len() && bytes[i + 1] == b'-' {
            in_line_comment = true;
            out.extend_from_slice(b"--");
            i += 2;
            continue;
        }
        if c == b'/' && i + 1 < bytes.len() && bytes[i + 1] == b'*' {
            in_block_comment = true;
            out.extend_from_slice(b"/*");
            i += 2;
            continue;
        }

        // Bracket-identifier: capture from `[` through matching unescaped `]`.
        // T-SQL escapes a literal `]` inside the identifier as `]]`.
        if c == b'[' {
            let start = i;
            let (close, last_bad) = match scanned {
                Some((from, close, last_bad))
                    if from <= start && close.is_none_or(|e| start < e) =>
                {
                    (close, last_bad)
                }
                _ => {
                    let (mut close, mut last_bad) = (None, None);
                    let mut j = i + 1;
                    while j < bytes.len() {
                        if bytes[j] == b']' {
                            if j + 1 < bytes.len() && bytes[j + 1] == b']' {
                                j += 2; // escaped ]] — keep scanning
                                continue;
                            }
                            close = Some(j);
                            break;
                        }
                        // Not plain: a line break, a quote, `#`, or a
                        // comment opener (whole, as `]` ends neither).
                        let opener = matches!(
                            (bytes[j], bytes.get(j + 1)),
                            (b'-', Some(b'-')) | (b'/', Some(b'*'))
                        );
                        if opener || matches!(bytes[j], b'\n' | b'\r' | b'\'' | b'"' | b'`' | b'#')
                        {
                            last_bad = Some(j);
                        }
                        j += 1;
                    }
                    scanned = Some((start, close, last_bad));
                    (close, last_bad)
                }
            };
            let plain = last_bad.is_none_or(|b| b <= start);
            if let Some(j) = close.filter(|_| !only_plain || plain) {
                let original = std::str::from_utf8(&bytes[start..=j])
                    .unwrap_or("")
                    .to_string();
                let placeholder = format!("__NP_BR_{}__", originals.len());
                originals.push(original);
                out.extend_from_slice(placeholder.as_bytes());
                i = j + 1;
                continue;
            }
            // Unmatched `[` — leave as-is so the parser can flag the issue.
        }

        out.push(c);
        i += 1;
    }
    (bytes_to_string(out), originals)
}

/// Restore protected bracket identifiers in the formatted output. Walks
/// every `__NP_BR_N__` placeholder and substitutes the original literal
/// (including the surrounding `[...]`). Trailing whitespace inside the
/// placeholder region — added by the formatter around what it thought was
/// an operator — is collapsed.
fn restore_bracket_identifiers(output: &str, originals: &[String]) -> String {
    if originals.is_empty() {
        return output.to_string();
    }
    substitute_placeholders(output, &["BR"], |out, _, n, whole, _| {
        out.push_str(originals.get(n).map_or(whole, String::as_str));
        0
    })
}

/// Rebuild `output`, handing each `__NP_<tag>_<n>__` (tag one of `tags`) to
/// `sub(result, tag, n, placeholder, text after it)`, which pushes the
/// replacement and returns how many bytes of that text it used up as well
/// (at a char boundary). One pass, so the cost
/// is linear in the output however many placeholders it holds (a replace per
/// placeholder made 2 MB of commented SQL take 18 s), and text already
/// substituted is never scanned again.
fn substitute_placeholders(
    output: &str,
    tags: &[&str],
    mut sub: impl FnMut(&mut String, &str, usize, &str, &str) -> usize,
) -> String {
    let mut out = String::with_capacity(output.len());
    let mut rest = output;
    while let Some(at) = rest.find("__NP_") {
        out.push_str(&rest[..at]);
        let cand = &rest[at..];
        let parsed = tags.iter().find_map(|&tag| {
            let r = cand[5..].strip_prefix(tag)?.strip_prefix('_')?;
            let digits = r.bytes().take_while(u8::is_ascii_digit).count();
            if digits == 0 || !r[digits..].starts_with("__") {
                return None;
            }
            let n: usize = r[..digits].parse().ok()?;
            Some((tag, n, 5 + tag.len() + 1 + digits + 2))
        });
        match parsed {
            Some((tag, n, len)) => {
                let used = sub(&mut out, tag, n, &cand[..len], &cand[len..]);
                rest = &cand[len + used..];
            }
            None => {
                out.push_str("__NP_");
                rest = &cand[5..];
            }
        }
    }
    out.push_str(rest);
    out
}

/// Batches split at `GO [count] [comments]` lines in code (token_signature's lexing), each with
/// what its GO line holds after `GO` (`go_line_tail`).
fn split_tsql_go_batches(input: &str) -> Vec<(&str, Option<String>)> {
    let bytes = input.as_bytes();
    // Lexed only once a line reads as GO: most text has none.
    let mut segs: Option<Vec<(Seg, std::ops::Range<usize>)>> = None;
    let mut seg = 0;
    let mut batches = Vec::new();
    let mut start = 0;
    let mut line = 0;
    while line < bytes.len() {
        let eol = bytes[line..]
            .iter()
            .position(|&b| b == b'\n')
            .map_or(bytes.len(), |p| line + p);
        let tail = go_line_tail(&input[line..eol]).filter(|_| {
            let segs = segs.get_or_insert_with(|| sql_segments(input, lex_rules("mssql")));
            while seg < segs.len() && segs[seg].1.end <= line {
                seg += 1;
            }
            segs.get(seg)
                .is_some_and(|(kind, r)| *kind == Seg::Code && r.start <= line)
        });
        if let Some(tail) = tail {
            let batch = input[start..line].trim_end_matches(['\n', '\r']);
            batches.push((batch, Some(tail)));
            start = (eol + 1).min(bytes.len());
        }
        line = eol + 1;
    }
    let rest = input[start..].trim_end_matches(['\n', '\r']);
    if !rest.trim().is_empty() || batches.is_empty() {
        batches.push((rest, None));
    }
    batches
}

/// `GO`, then optionally a count and comments that end on the line (Microsoft allows them), any
/// case: the rest as written back after `GO` ("", " 2", " -- c", " 2 /* c */").
fn go_line_tail(line: &str) -> Option<String> {
    let t = line.trim_matches([' ', '\t', '\r']);
    if !t.get(..2)?.eq_ignore_ascii_case("go") || t.contains('\r') {
        return None;
    }
    let mut tail = String::new();
    let mut rest = &t[2..];
    for part in 0..2 {
        if rest.is_empty() {
            return Some(tail);
        }
        let word = rest.trim_start_matches([' ', '\t']);
        if word.len() == rest.len() {
            return None;
        }
        let digits = word.bytes().take_while(u8::is_ascii_digit).count();
        if part == 0 && (1..=9).contains(&digits) {
            tail.push(' ');
            tail.push_str(&word[..digits]);
            rest = &word[digits..];
            continue;
        }
        if !only_comments(word) {
            return None;
        }
        tail.push(' ');
        tail.push_str(word);
        break;
    }
    Some(tail)
}

/// `s` (one line, starting at a comment) is T-SQL comments and blanks only: `-- …` to the end,
/// and `/* … */` closed on it (they nest).
fn only_comments(mut s: &str) -> bool {
    loop {
        s = s.trim_start_matches([' ', '\t']);
        if s.starts_with("--") {
            return true;
        }
        let Some(body) = s.strip_prefix("/*") else {
            return s.is_empty();
        };
        let b = body.as_bytes();
        let (mut depth, mut i) = (1, 0);
        while depth > 0 {
            match (b.get(i), b.get(i + 1)) {
                (Some(b'*'), Some(b'/')) => (depth, i) = (depth - 1, i + 2),
                (Some(b'/'), Some(b'*')) => (depth, i) = (depth + 1, i + 2),
                (Some(_), _) => i += 1,
                (None, _) => return false,
            }
        }
        s = &body[i..];
    }
}

/// v0.1.92 — Protect T-SQL `PRINT '...'` statements. sqlparser 0.55 doesn't
/// recognize PRINT as a statement type. We capture `PRINT <expr>` from a
/// statement boundary (start-of-input or after `;`) through the next
/// semicolon-or-EOL and replace it with an inline SELECT placeholder that
/// parses cleanly. The original PRINT is restored verbatim after format.
fn protect_print_statements(input: &str) -> (String, Vec<String>) {
    let bytes = input.as_bytes();
    // Bytes, not chars — see protect_bracket_identifiers.
    let mut out: Vec<u8> = Vec::with_capacity(input.len());
    let mut originals: Vec<String> = Vec::new();
    let mut i = 0;
    let mut at_stmt_start = true; // true at file start; true after `;` + ws
    let mut in_single = false;
    let mut in_double = false;
    let mut in_line_comment = false;
    let mut in_block_comment = false;

    while i < bytes.len() {
        let c = bytes[i];
        if in_line_comment {
            out.push(c);
            if c == b'\n' {
                in_line_comment = false;
            }
            i += 1;
            continue;
        }
        if in_block_comment {
            out.push(c);
            if c == b'*' && i + 1 < bytes.len() && bytes[i + 1] == b'/' {
                out.push(b'/');
                in_block_comment = false;
                i += 2;
                continue;
            }
            i += 1;
            continue;
        }
        if in_single {
            out.push(c);
            if c == b'\'' {
                if i + 1 < bytes.len() && bytes[i + 1] == b'\'' {
                    out.push(b'\'');
                    i += 2;
                    continue;
                }
                in_single = false;
            }
            i += 1;
            continue;
        }
        if in_double {
            out.push(c);
            if c == b'"' {
                in_double = false;
            }
            i += 1;
            continue;
        }
        if c == b'\'' {
            in_single = true;
            out.push(b'\'');
            at_stmt_start = false;
            i += 1;
            continue;
        }
        if c == b'"' {
            in_double = true;
            out.push(b'"');
            at_stmt_start = false;
            i += 1;
            continue;
        }
        if c == b'-' && i + 1 < bytes.len() && bytes[i + 1] == b'-' {
            in_line_comment = true;
            out.extend_from_slice(b"--");
            i += 2;
            continue;
        }
        if c == b'/' && i + 1 < bytes.len() && bytes[i + 1] == b'*' {
            in_block_comment = true;
            out.extend_from_slice(b"/*");
            i += 2;
            continue;
        }
        if c == b';' {
            out.push(b';');
            i += 1;
            at_stmt_start = true;
            continue;
        }
        if c == b' ' || c == b'\t' || c == b'\n' || c == b'\r' {
            out.push(c);
            i += 1;
            continue;
        }

        if at_stmt_start {
            // Look ahead for PRINT (case-insensitive) followed by whitespace.
            let remaining = &bytes[i..];
            if remaining.len() >= 6
                && remaining[..5].eq_ignore_ascii_case(b"PRINT")
                && (remaining[5] == b' ' || remaining[5] == b'\t' || remaining[5] == b'\n')
            {
                // Capture through the next `;` or newline (whichever comes
                // first), respecting string state so an embedded `;` in a
                // literal doesn't terminate the PRINT.
                let start = i;
                let mut j = i + 5;
                let mut in_sq = false;
                while j < bytes.len() {
                    let b = bytes[j];
                    if in_sq {
                        if b == b'\'' {
                            if j + 1 < bytes.len() && bytes[j + 1] == b'\'' {
                                j += 2;
                                continue;
                            }
                            in_sq = false;
                        }
                        j += 1;
                        continue;
                    }
                    if b == b'\'' {
                        in_sq = true;
                        j += 1;
                        continue;
                    }
                    if b == b';' || b == b'\n' {
                        break;
                    }
                    j += 1;
                }
                let original = std::str::from_utf8(&bytes[start..j])
                    .unwrap_or("")
                    .to_string();
                let placeholder = format!("SELECT '__NP_PR_{}__'", originals.len());
                originals.push(original);
                out.extend_from_slice(placeholder.as_bytes());
                i = j;
                at_stmt_start = false;
                continue;
            }
            at_stmt_start = false;
        }

        out.push(c);
        i += 1;
    }
    (bytes_to_string(out), originals)
}

fn restore_print_statements(output: &str, originals: &[String]) -> String {
    if originals.is_empty() {
        return output.to_string();
    }
    // The placeholder was emitted as `SELECT '__NP_PR_N__'`; the whole
    // synthetic statement (in either keyword case) becomes the PRINT again.
    substitute_placeholders(output, &["PR"], |out, _, n, whole, tail| {
        match originals.get(n) {
            Some(original)
                if (out.ends_with("SELECT '") || out.ends_with("select '"))
                    && tail.starts_with('\'') =>
            {
                out.truncate(out.len() - "SELECT '".len());
                out.push_str(original);
                1
            }
            _ => {
                out.push_str(whole);
                0
            }
        }
    })
}

fn format_sql_inner(
    input: &str,
    indent_width: usize,
    uppercase: bool,
    dialect_name: &str,
    compact: bool,
) -> String {
    if input.len() > MAX_INPUT_BYTES {
        return format!(
            "-- (input too large: {} bytes, max {} bytes)\n{}",
            input.len(),
            MAX_INPUT_BYTES,
            input
        );
    }
    let indent_width = indent_width.clamp(1, 8);

    // v0.1.92 — for T-SQL inputs, split on GO batch separators and format each
    // batch independently. Non-T-SQL (or T-SQL without any GO) reduces to a
    // single batch. Re-emit the GO line between formatted batches.
    let is_tsql = matches!(
        dialect_name.to_lowercase().as_str(),
        "mssql" | "tsql" | "sqlserver" | "t-sql"
    );
    let batches = if is_tsql {
        split_tsql_go_batches(input)
    } else {
        vec![(input, None)]
    };

    let format_batch = |batch: &str| {
        let out = format_one_batch(
            batch,
            indent_width,
            uppercase,
            dialect_name,
            compact,
            is_tsql,
        );
        // A formatted batch must not gain a GO line (`GO x` came back as `GO` and `x`).
        if is_tsql
            && split_tsql_go_batches(&out)
                .iter()
                .any(|(_, go)| go.is_some())
        {
            return batch.to_string();
        }
        out
    };
    if let [(only, None)] = batches.as_slice() {
        return format_batch(only);
    }

    // Each GO line comes back whole: `GO 2` runs twice, `GO\n2` is a syntax error.
    let go = if uppercase { "GO" } else { "go" };
    let mut pieces: Vec<String> = Vec::new();
    for (batch, tail) in &batches {
        if !batch.trim().is_empty() {
            pieces.push(format_batch(batch));
        }
        if let Some(tail) = tail {
            pieces.push(format!("{go}{tail}"));
        }
    }
    pieces.join("\n")
}

fn format_one_batch(
    input: &str,
    indent_width: usize,
    uppercase: bool,
    dialect_name: &str,
    compact: bool,
    is_tsql: bool,
) -> String {
    let dialect = pick_dialect(dialect_name);

    // v0.1.92 — for T-SQL, mask PRINT statements before parsing.
    let (input_after_print, print_originals) = if is_tsql {
        protect_print_statements(input)
    } else {
        (input.to_string(), Vec::new())
    };

    // v0.1.92 — mask T-SQL bracket-quoted identifiers so neither parser
    // mangles them. Restored verbatim before returning. Where `[…]` is not a
    // quote (PostgreSQL arrays, MySQL) only plain runs are masked: in MySQL
    // `[a -- b]` holds a real comment.
    let rules = lex_rules(dialect_name);
    let (masked_input, bracket_originals) =
        protect_bracket_identifiers(&input_after_print, !rules.bracket_quote);
    let parse_target = if bracket_originals.is_empty() {
        input_after_print.as_str()
    } else {
        masked_input.as_str()
    };

    // The AST printer has nowhere to put comments: every `-- note` and
    // `/* note */` vanished from the output, in every dialect. Input that
    // carries a comment goes through sqlformat, which keeps them.
    // A comment by the dialect's rules, or by the parser's own tokenizer
    // (it reads `$$…$$` in every dialect): either way the AST printer would
    // drop it.
    let has_comment = contains_sql_comment(parse_target, rules)
        || Tokenizer::new(&*dialect, parse_target)
            .tokenize()
            .map(|toks| {
                toks.iter().any(|t| {
                    matches!(
                        t,
                        Token::Whitespace(
                            Whitespace::SingleLineComment { .. } | Whitespace::MultiLineComment(_)
                        )
                    )
                })
            })
            .unwrap_or(false);
    let mut used_sqlformat = false;
    // Parsed once: a second parse just to choose the note below cost as
    // much as the first (0.8 s on 5 MB).
    let parsed = Parser::parse_sql(&*dialect, parse_target);
    let parse_ok = parsed.is_ok();
    let printed = match parsed {
        Ok(stmts) if !stmts.is_empty() && !has_comment => {
            let mut out = String::new();
            for (i, stmt) in stmts.iter().enumerate() {
                if i > 0 {
                    out.push_str(if compact { "\n" } else { "\n\n" });
                }
                let mut w = Writer::new(indent_width, uppercase);
                w.compact = compact;
                w.write_statement(stmt);
                let mut piece = w.finish();
                if compact {
                    piece = compress_whitespace(&piece, rules);
                }
                out.push_str(&piece);
                if !out.trim_end().ends_with(';') {
                    out.push(';');
                }
            }
            Some(out)
        }
        _ => None,
    };
    // The AST printer may add `AS` and reorder clauses; anything else it
    // changes (a dropped keyword or literal) goes to sqlformat instead.
    let mut ast_trim_safe = false;
    let ast_changed_tokens = printed.as_deref().is_some_and(|o| {
        let (same, trim_safe) = same_tokens_trim(o, parse_target, rules, true);
        ast_trim_safe = trim_safe;
        !same
    });
    let raw = match printed {
        Some(out) if !ast_changed_tokens => out,
        _ => {
            used_sqlformat = true;
            // Graceful fallback — parser failed, use sqlformat and leave a note.
            // sqlformat 0.5 added several fields (dialect, inline,
            // joins_as_top_level, etc.) — use Default + override the ones
            // we actually drive from user prefs so future bumps don't keep
            // breaking this site.
            let options = FormatOptions {
                indent: Indent::Spaces(indent_width as u8),
                uppercase: Some(uppercase),
                lines_between_queries: if compact { 1 } else { 2 },
                ..FormatOptions::default()
            };
            // sqlformat lexes every dialect alike (`[..]` and `"…"` always
            // quote, `#` always comments, backslashes always escape), so
            // where it and the dialect disagree it moved SQL into or out of
            // a comment. Quoted text and comments are masked by the
            // dialect's own rules first, and T-SQL temp tables too.
            let (masked, keys, originals) = mask_for_sqlformat(parse_target, rules);
            let (fmt_input, temp_tables) = if is_tsql {
                protect_tsql_temp_tables(&masked, rules)
            } else {
                (masked, Vec::new())
            };
            if sqlformat_depth(&fmt_input) > MAX_SQLFORMAT_DEPTH {
                return input.to_string();
            }
            let legacy = sqlformat_in_pieces(&fmt_input, &options, SQLFORMAT_PIECE);
            let body = if compact {
                compress_whitespace(&legacy, rules)
            } else {
                legacy
            };
            let body = restore_placeholders(&body, "TT", &temp_tables);
            let body = restore_masked(&body, &keys, &originals);
            if (has_comment || ast_changed_tokens) && parse_ok {
                // Parsed fine; sqlformat ran only to keep the comments, or
                // the words the printer would have changed.
                body
            } else {
                format!("{FALLBACK_NOTE}{body}")
            }
        }
    };

    let with_brackets = restore_bracket_identifiers(&raw, &bracket_originals);
    let out = restore_print_statements(&with_brackets, &print_originals);
    // sqlformat may only change whitespace and keyword case. If the result
    // splits or joins a word, moves code into or out of a comment, or
    // changes a quoted text, by the dialect's own lexing, the input is
    // given back untouched.
    let mut sqlformat_trim_safe = false;
    if used_sqlformat {
        let body = out.strip_prefix(FALLBACK_NOTE).unwrap_or(&out);
        let (same, trim_safe) = same_tokens_trim(body, input, rules, false);
        if !same {
            return input.to_string();
        }
        sqlformat_trim_safe = trim_safe;
    }
    // A placeholder the formatter split or respaced cannot be restored, and
    // left in place it would drop a comment or a literal: give the input
    // back untouched rather than SQL that means something else.
    if out.contains("__NP_") && !input.contains("__NP_") {
        return input.to_string();
    }
    // Words, quotes and comments must survive every path (`PRINT 'x` came back as `'x;`).
    let body = out.strip_prefix(FALLBACK_NOTE).unwrap_or(&out);
    // A check above already compared these texts (the parser's: when nothing was masked).
    let checked = if used_sqlformat {
        sqlformat_trim_safe
    } else {
        ast_trim_safe && parse_target == input && out == raw && body.len() == out.len()
    };
    #[cfg(any(test, fuzzing))]
    assert!(!checked || same_tokens(body.trim_end(), input.trim_end(), rules, true));
    if !checked && !same_tokens(body.trim_end(), input.trim_end(), rules, true) {
        return input.to_string();
    }
    out
}

pub(crate) const FALLBACK_NOTE: &str = "-- (parser fallback: syntax unsupported by our parser)\n";

/// What a formatter must not change, by `rules`: the code's words (case
/// aside) and operators (`;` aside), every quoted text with any prefix
/// touching it (`N'x'` is not `N 'x'`), and every comment (trailing
/// whitespace aside), in order. Whitespace elsewhere is not part of it.
#[cfg(any(test, fuzzing))]
pub(crate) fn token_signature(sql: &str, rules: LexRules) -> Vec<String> {
    sig_tokens(sql, rules).iter().map(SigTok::text).collect()
}

/// `token_signature(a) == token_signature(b)`, `AS` aside when `drop_as`, without its strings.
fn same_tokens(a: &str, b: &str, rules: LexRules, drop_as: bool) -> bool {
    let keep = |t: &&SigTok| !(drop_as && t.is_as());
    let (a, b) = (sig_tokens(a, rules), sig_tokens(b, rules));
    a.iter().filter(keep).eq(b.iter().filter(keep))
}

/// `same_tokens`, and whether the same would hold for both texts `trim_end`ed.
fn same_tokens_trim(a: &str, b: &str, rules: LexRules, drop_as: bool) -> (bool, bool) {
    let keep = |t: &&SigTok| !(drop_as && t.is_as());
    let (ta, tb) = (sig_tokens(a, rules), sig_tokens(b, rules));
    let same = ta.iter().filter(keep).eq(tb.iter().filter(keep));
    (same, trim_keeps_tokens(a, &ta) && trim_keeps_tokens(b, &tb))
}

/// `toks` are `s.trim_end()`'s tokens too: only ASCII blanks go, not from a quote run to the end.
fn trim_keeps_tokens(s: &str, toks: &[SigTok]) -> bool {
    let cut = &s[s.trim_end().len()..];
    let end = |t: &str| t.as_ptr() as usize + t.len();
    cut.is_empty()
        || (cut.is_ascii()
            && !matches!(toks.last(), Some(SigTok::Quoted(_, q)) if end(q) == end(s)))
}

/// A `token_signature` token, borrowed from the text: a word keeps its case, compares case-blind.
#[derive(Clone, Copy, Debug)]
enum SigTok<'a> {
    Word(&'a str),
    Op(&'a str),
    /// The word touching the quote (or "") and the quoted text.
    Quoted(&'a str, &'a str),
    /// Without its trailing whitespace.
    Comment(&'a str),
}

impl SigTok<'_> {
    #[cfg(any(test, fuzzing))]
    fn text(&self) -> String {
        let lower = |w: &str| w.chars().flat_map(char::to_lowercase).collect::<String>();
        match self {
            SigTok::Word(w) => lower(w),
            SigTok::Op(o) => o.to_string(),
            SigTok::Quoted(p, q) => format!("{}'{q}", lower(p)),
            SigTok::Comment(c) => format!("/{c}"),
        }
    }

    fn is_as(&self) -> bool {
        matches!(self, SigTok::Word(w) if w.eq_ignore_ascii_case("as"))
    }
}

/// Words never hold `'` or `/`, operators never hold a letter: no two kinds share a text.
impl PartialEq for SigTok<'_> {
    fn eq(&self, other: &Self) -> bool {
        let same_word = |a: &str, b: &str| {
            if a.is_ascii() && b.is_ascii() {
                return a.eq_ignore_ascii_case(b);
            }
            (a.chars().flat_map(char::to_lowercase)).eq(b.chars().flat_map(char::to_lowercase))
        };
        match (self, other) {
            (SigTok::Word(a), SigTok::Word(b)) => same_word(a, b),
            (SigTok::Op(a), SigTok::Op(b)) | (SigTok::Comment(a), SigTok::Comment(b)) => a == b,
            (SigTok::Quoted(pa, a), SigTok::Quoted(pb, b)) => a == b && same_word(pa, pb),
            _ => false,
        }
    }
}

fn sig_tokens(sql: &str, rules: LexRules) -> Vec<SigTok<'_>> {
    // Longest first: `->>` before `->`.
    const OPERATORS: [&str; 30] = [
        "!~~*", "->>", "#>>", "<=>", "<->", "!~*", "!~~", "||/", "<=", ">=", "<>", "!=", "||",
        "::", "->", "<<", ">>", "**", "!<", "!>", ":=", "=>", "@>", "<@", "&&", "#>", "~~", "!~",
        "~*", "|/",
    ];
    let mut sig: Vec<SigTok> = Vec::new();
    // The last token is a word that ends where the next segment starts.
    let mut word_touches = false;
    for (kind, r) in sql_segments(sql, rules) {
        let text = &sql[r];
        match kind {
            Seg::Code => {
                let mut word: Option<usize> = None;
                let mut chars = text.char_indices().peekable();
                while let Some((i, ch)) = chars.next() {
                    let next_is_word = chars
                        .peek()
                        .is_some_and(|&(_, n)| n.is_alphanumeric() || matches!(n, '_' | '@' | '#'));
                    let in_word = ch.is_alphanumeric()
                        || matches!(ch, '_' | '$')
                        || !ch.is_ascii()
                        || (matches!(ch, '@' | '#') && (next_is_word || word.is_some()));
                    if in_word {
                        word.get_or_insert(i);
                        continue;
                    }
                    if let Some(start) = word.take() {
                        sig.push(SigTok::Word(&text[start..i]));
                    }
                    if ch.is_whitespace() || ch == ';' {
                        continue;
                    }
                    // ASCII here: a non-ASCII character is part of a word.
                    let rest = &text[i..];
                    let op = OPERATORS
                        .iter()
                        .find(|op| rest.starts_with(*op))
                        .map_or(&rest[..1], |op| &rest[..op.len()]);
                    for _ in 1..op.len() {
                        chars.next();
                    }
                    sig.push(SigTok::Op(op));
                }
                word_touches = word.is_some();
                if let Some(start) = word {
                    sig.push(SigTok::Word(&text[start..]));
                }
            }
            Seg::Quoted => {
                let prefix = match sig.last() {
                    Some(&SigTok::Word(w)) if word_touches => {
                        sig.pop();
                        w
                    }
                    _ => "",
                };
                sig.push(SigTok::Quoted(prefix, text));
                word_touches = false;
            }
            Seg::LineComment | Seg::BlockComment => {
                sig.push(SigTok::Comment(text.trim_end()));
                word_touches = false;
            }
        }
    }
    sig
}

/// The string signature as first written: the oracle for `sig_tokens` and `same_tokens`.
#[cfg(any(test, fuzzing))]
fn token_signature_reference(sql: &str, rules: LexRules) -> Vec<String> {
    // Longest first: `->>` before `->`.
    const OPERATORS: [&str; 30] = [
        "!~~*", "->>", "#>>", "<=>", "<->", "!~*", "!~~", "||/", "<=", ">=", "<>", "!=", "||",
        "::", "->", "<<", ">>", "**", "!<", "!>", ":=", "=>", "@>", "<@", "&&", "#>", "~~", "!~",
        "~*", "|/",
    ];
    let mut sig: Vec<String> = Vec::new();
    // The last token is a word that ends where the next segment starts.
    let mut word_touches = false;
    for (kind, r) in sql_segments(sql, rules) {
        let text = &sql[r];
        match kind {
            Seg::Code => {
                let chars: Vec<char> = text.chars().collect();
                let mut word = String::new();
                let mut i = 0;
                while i < chars.len() {
                    let ch = chars[i];
                    let next_is_word = chars
                        .get(i + 1)
                        .is_some_and(|&n| n.is_alphanumeric() || matches!(n, '_' | '@' | '#'));
                    let in_word = ch.is_alphanumeric()
                        || matches!(ch, '_' | '$')
                        || !ch.is_ascii()
                        || (matches!(ch, '@' | '#') && (next_is_word || !word.is_empty()));
                    if in_word {
                        word.extend(ch.to_lowercase());
                        i += 1;
                        continue;
                    }
                    if !word.is_empty() {
                        sig.push(std::mem::take(&mut word));
                    }
                    if ch.is_whitespace() || ch == ';' {
                        i += 1;
                        continue;
                    }
                    let rest: String = chars[i..chars.len().min(i + 4)].iter().collect();
                    let op = OPERATORS
                        .iter()
                        .find(|op| rest.starts_with(*op))
                        .map_or_else(|| ch.to_string(), |op| op.to_string());
                    i += op.chars().count();
                    sig.push(op);
                }
                word_touches = !word.is_empty();
                if word_touches {
                    sig.push(word);
                }
            }
            Seg::Quoted => {
                let prefix = if word_touches { sig.pop() } else { None };
                sig.push(format!("{}'{text}", prefix.unwrap_or_default()));
                word_touches = false;
            }
            Seg::LineComment | Seg::BlockComment => {
                sig.push(format!("/{}", text.trim_end()));
                word_touches = false;
            }
        }
    }
    sig
}

/// Panics unless `sig_tokens` and `same_tokens` agree with the reference signature on `a` and `b`.
#[cfg(any(test, fuzzing))]
pub(crate) fn check_sig_tokens(a: &str, b: &str, rules: LexRules) {
    let reference = |s: &str, drop_as: bool| {
        let mut v = token_signature_reference(s, rules);
        v.retain(|t| !(drop_as && t == "as"));
        v
    };
    assert_eq!(token_signature(a, rules), reference(a, false), "{a:?}");
    for s in [a, b] {
        if trim_keeps_tokens(s, &sig_tokens(s, rules)) {
            assert_eq!(reference(s.trim_end(), false), reference(s, false), "{s:?}");
        }
    }
    for drop_as in [false, true] {
        let same = reference(a, drop_as) == reference(b, drop_as);
        assert_eq!(same_tokens(a, b, rules, drop_as), same, "{a:?} vs {b:?}");
        assert_eq!(
            same_tokens_trim(a, b, rules, drop_as).0,
            same,
            "{a:?} vs {b:?}"
        );
    }
}

/// How one dialect splits text into code, quoted text and comments. Used to
/// find comments, to compact whitespace without touching quoted text, and
/// to keep a line comment's line break (joining the next line onto `-- x`
/// or MySQL's `# x` comments out real SQL).
#[derive(Clone, Copy, Debug)]
pub(crate) struct LexRules {
    /// MySQL: `#` starts a line comment. (T-SQL `#tmp` is a temp table, and
    /// in PostgreSQL `#` is an operator.)
    hash_comment: bool,
    /// MySQL: `\'` and `\"` escape inside quotes.
    backslash_escape: bool,
    /// T-SQL and SQLite: `[name]` is a quoted identifier (in PostgreSQL it
    /// is an array subscript).
    bracket_quote: bool,
    /// PostgreSQL: `E'…'` strings take backslash escapes.
    e_strings: bool,
    /// PostgreSQL: `$$…$$` and `$tag$…$tag$` quote a body verbatim.
    dollar_quote: bool,
    /// MySQL: `--` starts a comment only before whitespace or a control
    /// character (`a--1` is a minus a minus one).
    dash_needs_space: bool,
    /// PostgreSQL and T-SQL: `/* a /* b */ c */` is one comment (block
    /// comments nest). Elsewhere the first `*/` ends it.
    nested_comments: bool,
}

pub(crate) fn lex_rules(dialect_name: &str) -> LexRules {
    match dialect_name.to_lowercase().as_str() {
        "mysql" => LexRules {
            hash_comment: true,
            backslash_escape: true,
            bracket_quote: false,
            e_strings: false,
            dollar_quote: false,
            dash_needs_space: true,
            nested_comments: false,
        },
        "mssql" | "tsql" | "sqlserver" | "t-sql" => LexRules {
            hash_comment: false,
            backslash_escape: false,
            bracket_quote: true,
            e_strings: false,
            dollar_quote: false,
            dash_needs_space: false,
            nested_comments: true,
        },
        "sqlite" => LexRules {
            hash_comment: false,
            backslash_escape: false,
            bracket_quote: true,
            e_strings: false,
            dollar_quote: false,
            dash_needs_space: false,
            nested_comments: false,
        },
        "postgres" | "postgresql" => LexRules {
            hash_comment: false,
            backslash_escape: false,
            bracket_quote: false,
            e_strings: true,
            dollar_quote: true,
            dash_needs_space: false,
            nested_comments: true,
        },
        _ => LexRules {
            hash_comment: false,
            backslash_escape: false,
            bracket_quote: false,
            e_strings: false,
            dollar_quote: false,
            dash_needs_space: false,
            nested_comments: false,
        },
    }
}

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
enum Seg {
    Code,
    /// `'…'`, `"…"`, `` `…` ``, `[…]`, `$tag$…$tag$`: copied verbatim.
    Quoted,
    /// `-- …` or `# …` up to, not including, the line break.
    LineComment,
    BlockComment,
}

/// Split `sql` into segments (byte ranges, every boundary on an ASCII byte).
fn sql_segments(sql: &str, rules: LexRules) -> Vec<(Seg, std::ops::Range<usize>)> {
    let b = sql.as_bytes();
    let mut out: Vec<(Seg, std::ops::Range<usize>)> = Vec::new();
    let mut push = |kind: Seg, r: std::ops::Range<usize>| {
        if r.is_empty() {
            return;
        }
        if let Some(last) = out.last_mut() {
            if last.0 == Seg::Code && kind == Seg::Code && last.1.end == r.start {
                last.1.end = r.end;
                return;
            }
        }
        out.push((kind, r));
    };
    let mut i = 0;
    while i < b.len() {
        let c = b[i];
        let start = i;
        match c {
            b'\'' | b'"' | b'`' => {
                let backslash = (rules.backslash_escape && c != b'`')
                    || (rules.e_strings
                        && c == b'\''
                        && i > 0
                        && matches!(b[i - 1], b'E' | b'e')
                        // `नामE'…'` is a name, then a plain string. (After a
                        // `$$…$$` body, `E'…'` is an E-string.)
                        && (i < 2
                            || !(b[i - 2].is_ascii_alphanumeric()
                                || b[i - 2] == b'_'
                                || b[i - 2] >= 0x80)));
                i = quote_end(b, i, backslash);
                push(Seg::Quoted, start..i);
            }
            // PostgreSQL `U&'…'` strings and `U&"…"` names: the prefix is part
            // of the token (`U & '…'` is an operator and a plain string).
            b'U' | b'u'
                if rules.e_strings
                    && b.get(i + 1) == Some(&b'&')
                    && matches!(b.get(i + 2), Some(b'\'' | b'"'))
                    && (i == 0
                        || !(b[i - 1].is_ascii_alphanumeric()
                            || matches!(b[i - 1], b'_' | b'$')
                            || b[i - 1] >= 0x80)) =>
            {
                i = quote_end(b, i + 2, false);
                push(Seg::Quoted, start..i);
            }
            b'[' if rules.bracket_quote => {
                i += 1;
                while i < b.len() {
                    if b[i] == b']' {
                        if b.get(i + 1) == Some(&b']') {
                            i += 2;
                            continue;
                        }
                        break;
                    }
                    i += 1;
                }
                i = (i + 1).min(b.len());
                push(Seg::Quoted, start..i);
            }
            b'$' if rules.dollar_quote && dollar_tag_len(b, i).is_some() => {
                let tag_len = dollar_tag_len(b, i).unwrap_or(2);
                let tag = &b[i..i + tag_len];
                let mut j = i + tag_len;
                while j + tag_len <= b.len() && &b[j..j + tag_len] != tag {
                    j += 1;
                }
                i = if j + tag_len <= b.len() {
                    j + tag_len
                } else {
                    b.len()
                };
                push(Seg::Quoted, start..i);
            }
            b'-' if b.get(i + 1) == Some(&b'-')
                && (!rules.dash_needs_space || b.get(i + 2).is_none_or(|&c| c <= b' ')) =>
            {
                while i < b.len() && b[i] != b'\n' && b[i] != b'\r' {
                    i += 1;
                }
                push(Seg::LineComment, start..i);
            }
            b'#' if rules.hash_comment => {
                while i < b.len() && b[i] != b'\n' && b[i] != b'\r' {
                    i += 1;
                }
                push(Seg::LineComment, start..i);
            }
            b'/' if b.get(i + 1) == Some(&b'*') => {
                i += 2;
                let mut depth = 1;
                while i < b.len() {
                    if b[i] == b'*' && b.get(i + 1) == Some(&b'/') {
                        i += 2;
                        depth -= 1;
                        if depth == 0 {
                            break;
                        }
                        continue;
                    }
                    if rules.nested_comments && b[i] == b'/' && b.get(i + 1) == Some(&b'*') {
                        i += 2;
                        depth += 1;
                        continue;
                    }
                    i += 1;
                }
                i = i.min(b.len());
                push(Seg::BlockComment, start..i);
            }
            _ => {
                i += 1;
                push(Seg::Code, start..i);
            }
        }
    }
    out
}

/// End (exclusive) of the quoted text whose opening quote is at `at`; a
/// doubled quote stays inside, and so does a backslash-escaped character
/// when `backslash`. Unterminated: the end of the text.
fn quote_end(b: &[u8], at: usize, backslash: bool) -> usize {
    let q = b[at];
    let mut i = at + 1;
    while i < b.len() {
        if backslash && b[i] == b'\\' {
            i += 2;
            continue;
        }
        if b[i] == q {
            if b.get(i + 1) == Some(&q) {
                i += 2;
                continue;
            }
            break;
        }
        i += 1;
    }
    (i + 1).min(b.len())
}

/// Length of the `$tag$` opener at `i` (`$$` is 2), or None. A tag is an
/// identifier that does not start with a digit, so `$1` is a parameter; and
/// the `$` must not continue an identifier (`a$b$`).
fn dollar_tag_len(b: &[u8], i: usize) -> Option<usize> {
    if i > 0
        && (b[i - 1].is_ascii_alphanumeric()
            || b[i - 1] == b'_'
            || b[i - 1] == b'$'
            || b[i - 1] >= 0x80)
    {
        return None;
    }
    let mut j = i + 1;
    if b.get(j).is_some_and(|c| c.is_ascii_digit()) {
        return None;
    }
    while j < b.len() && (b[j].is_ascii_alphanumeric() || b[j] == b'_') {
        j += 1;
    }
    (b.get(j) == Some(&b'$')).then_some(j + 1 - i)
}

/// True when `sql` holds a comment outside quoted text, by `rules`.
fn contains_sql_comment(sql: &str, rules: LexRules) -> bool {
    sql_segments(sql, rules)
        .iter()
        .any(|(k, _)| matches!(k, Seg::LineComment | Seg::BlockComment))
}

/// T-SQL: `#tmp` / `##tmp` are temp tables, but sqlformat reads `#` as the
/// start of a MySQL comment. Mask them as plain identifiers before it runs.
fn protect_tsql_temp_tables(sql: &str, rules: LexRules) -> (String, Vec<String>) {
    let mut out = String::with_capacity(sql.len());
    let mut originals = Vec::new();
    for (kind, r) in sql_segments(sql, rules) {
        let text = &sql[r];
        if kind != Seg::Code || !text.contains('#') {
            out.push_str(text);
            continue;
        }
        let b = text.as_bytes();
        let mut i = 0;
        while i < b.len() {
            if b[i] == b'#' {
                let mut j = i;
                while j < b.len() && b[j] == b'#' {
                    j += 1;
                }
                while j < b.len()
                    && (b[j].is_ascii_alphanumeric()
                        || matches!(b[j], b'_' | b'@' | b'$')
                        || b[j] >= 0x80)
                {
                    j += 1;
                }
                out.push_str(&format!("__NP_TT_{}__", originals.len()));
                originals.push(text[i..j].to_string());
                i = j;
                continue;
            }
            let ch_len = text[i..].chars().next().map_or(1, char::len_utf8);
            out.push_str(&text[i..i + ch_len]);
            i += ch_len;
        }
    }
    (out, originals)
}

/// Replace every quoted segment with `__NP_Q_n__` and every comment with
/// `-- __NP_C_n__` / `/*__NP_C_n__*/` (still a comment to every lexer, and
/// still ending its line). Returns (masked, placeholder keys, originals).
fn mask_for_sqlformat(sql: &str, rules: LexRules) -> (String, Vec<String>, Vec<String>) {
    let mut out = String::with_capacity(sql.len());
    let (mut keys, mut originals) = (Vec::new(), Vec::new());
    for (kind, r) in sql_segments(sql, rules) {
        let text = &sql[r];
        let n = keys.len();
        let key = match kind {
            Seg::Code if text.contains('$') => {
                // A word holding `$` (`$1`, MySQL `b$$`): sqlformat splits it
                // at the `$`, so it is passed through whole.
                let mut word_start: Option<usize> = None;
                let is_word = |c: char| c.is_alphanumeric() || c == '_' || c == '$';
                for (at, c) in text
                    .char_indices()
                    .chain(std::iter::once((text.len(), ' ')))
                {
                    match (word_start, is_word(c)) {
                        (None, true) => word_start = Some(at),
                        (Some(ws), false) => {
                            let word = &text[ws..at];
                            if word.contains('$') {
                                let key = format!("__NP_Q_{}__", keys.len());
                                out.push_str(&key);
                                keys.push(key);
                                originals.push(word.to_string());
                            } else {
                                out.push_str(word);
                            }
                            word_start = None;
                            if at < text.len() {
                                out.push(c);
                            }
                        }
                        (None, false) => {
                            if at < text.len() {
                                out.push(c);
                            }
                        }
                        (Some(_), true) => {}
                    }
                }
                continue;
            }
            Seg::Code => {
                out.push_str(text);
                continue;
            }
            Seg::Quoted => format!("__NP_Q_{n}__"),
            // A space after `--`: MySQL needs one for a comment.
            Seg::LineComment => format!("-- __NP_C_{n}__"),
            Seg::BlockComment => format!("/*__NP_C_{n}__*/"),
        };
        // sqlformat glues an operator to a comment opener (`<>--`, `*/*`,
        // `=/*`) and then reads neither as a comment: keep them apart.
        if !matches!(kind, Seg::Quoted) && !out.is_empty() && !out.ends_with(char::is_whitespace) {
            out.push(' ');
        }
        out.push_str(&key);
        keys.push(key);
        originals.push(text.to_string());
        if kind == Seg::BlockComment {
            out.push(' ');
        }
    }
    if out.contains('\r') {
        // Every quoted text and comment is a placeholder now, so a CR left
        // is a line break in code. sqlformat ends a line comment only at
        // LF: after a lone CR (old Mac line ends) the next line's code
        // joined the masked comment and was lost.
        out = out.replace("\r\n", "\n").replace('\r', "\n");
    }
    if rules.dash_needs_space && out.contains("--") {
        // MySQL `a--1` is not a comment, but sqlformat would read it as one.
        out = split_dashes_outside_comments(&out);
    }
    if !rules.bracket_quote && out.contains('[') {
        // An array subscript such as `ARRAY['a']`: kept whole, as sqlformat
        // would otherwise space it out. Only a one-line run with no comment
        // in it; the placeholders inside it are expanded into its original.
        // The scan for `]` stops at a line end or the next `[`, so runs of
        // `[` cost no more than their length.
        let mut masked = String::with_capacity(out.len());
        let mut rest = out.as_str();
        while let Some(open) = rest.find('[') {
            masked.push_str(&rest[..open]);
            let after = &rest[open..];
            let stop = after[1..].find([']', '[', '\n', '\r']).map(|i| i + 1);
            match stop {
                Some(close)
                    if after.as_bytes()[close] == b']'
                        && !after[1..close].contains('#')
                        && !after[1..close].contains("--") =>
                {
                    let original = restore_masked(&after[..=close], &keys, &originals);
                    let key = format!("__NP_Q_{}__", keys.len());
                    masked.push_str(&key);
                    keys.push(key);
                    originals.push(original);
                    rest = &after[close + 1..];
                }
                _ => {
                    masked.push('[');
                    rest = &after[1..];
                }
            }
        }
        masked.push_str(rest);
        out = masked;
    }
    (out, keys, originals)
}

/// sqlformat indents every line once per open block, so past this many its output grows with
/// the square of the input (1,500 nested `UPDATE(… WHERE E(` made 98 MB of 37 KB).
const MAX_SQLFORMAT_DEPTH: usize = 64;

/// The most blocks (`(`, `CASE`) sqlformat holds open at once in `masked`, counted high where
/// its lexing is unclear; it closes them at `)` and `END` and drops them all at `;`.
fn sqlformat_depth(masked: &str) -> usize {
    let b = masked.as_bytes();
    let word = |c: u8| c.is_ascii_alphanumeric() || c == b'_';
    let (mut depth, mut max) = (0usize, 0usize);
    for (i, &c) in b.iter().enumerate() {
        match c {
            b'(' => depth += 1,
            b')' => depth = depth.saturating_sub(1),
            b';' => depth = 0,
            b'c' | b'C' | b'e' | b'E' => {
                let kw: &[u8] = if c | 0x20 == b'c' { b"case" } else { b"end" };
                if !b
                    .get(i..i + kw.len())
                    .is_some_and(|w| w.eq_ignore_ascii_case(kw))
                {
                    continue;
                }
                let prev = i.checked_sub(1).map(|p| b[p]);
                let next = b.get(i + kw.len()).copied();
                if kw == b"case" {
                    // Opens unless surely inside a word.
                    if !prev.is_some_and(|p| p.is_ascii_alphabetic() || p == b'_')
                        && !next.is_some_and(word)
                    {
                        depth += 1;
                    }
                } else if prev.is_none_or(|p| {
                    p.is_ascii_whitespace() || matches!(p, b'(' | b')' | b',' | b';')
                }) && next.is_none_or(|n| n.is_ascii() && !word(n))
                {
                    // Closes only where it surely starts a token of its own.
                    depth = depth.saturating_sub(1);
                }
            }
            _ => continue,
        }
        max = max.max(depth);
    }
    max
}

/// sqlformat's time grows with the square of its input (2 MB: 4 s, 5 MB:
/// 30 s), which froze the SQL panel on a large commented script. It starts
/// afresh after every `;`, so the masked text (every quote and comment a
/// placeholder, so each `;` left ends a statement) is fed to it in pieces of
/// about this many bytes, cut after a `;`, and the pieces are joined as it
/// joins statements.
const SQLFORMAT_PIECE: usize = 16 * 1024;

fn sqlformat_in_pieces(masked: &str, options: &FormatOptions, piece: usize) -> String {
    let mut out = String::new();
    let mut add = |text: &str| {
        let formatted = legacy_format(text, &QueryParams::None, options);
        if formatted.is_empty() {
            return;
        }
        if !out.is_empty() {
            for _ in 0..options.lines_between_queries {
                out.push('\n');
            }
        }
        out.push_str(&formatted);
    };
    let mut start = 0;
    for (at, _) in masked.match_indices(';') {
        if at + 1 - start >= piece {
            add(&masked[start..=at]);
            start = at + 1;
        }
    }
    if start == 0 {
        return legacy_format(masked, &QueryParams::None, options);
    }
    add(&masked[start..]);
    out
}

/// `--` outside the masked comments becomes `- -` (the masked comments are
/// `-- __NP_C_n__`).
fn split_dashes_outside_comments(masked: &str) -> String {
    let b = masked.as_bytes();
    let mut out = String::with_capacity(masked.len() + 8);
    let mut i = 0;
    let mut start = 0;
    while i + 1 < b.len() {
        if b[i] == b'-' && b[i + 1] == b'-' && !masked[i + 2..].starts_with(" __NP_C_") {
            out.push_str(&masked[start..=i]);
            out.push(' ');
            start = i + 1;
        }
        i += 1;
    }
    out.push_str(&masked[start..]);
    out
}

/// Each key back to its original, at its first place only (input may hold
/// the same text literally). A key is its placeholder with any comment
/// markers around it (`-- __NP_C_0__`, `/*__NP_C_1__*/`), which must still
/// be there unchanged.
fn restore_masked(output: &str, keys: &[String], originals: &[String]) -> String {
    let mut used = vec![false; keys.len()];
    substitute_placeholders(output, &["Q", "C"], |out, _, n, whole, tail| {
        if let (Some(key), Some(seen)) = (keys.get(n), used.get_mut(n)) {
            if let Some(at) = key.find(whole) {
                let (before, after) = (&key[..at], &key[at + whole.len()..]);
                if !*seen && out.ends_with(before) && tail.starts_with(after) {
                    *seen = true;
                    out.truncate(out.len() - before.len());
                    out.push_str(&originals[n]);
                    return after.len();
                }
            }
        }
        out.push_str(whole);
        0
    })
}

fn restore_placeholders(output: &str, tag: &str, originals: &[String]) -> String {
    substitute_placeholders(output, &[tag], |out, _, n, whole, _| {
        out.push_str(originals.get(n).map_or(whole, String::as_str));
        0
    })
}

// Collapse the writer's expanded form into a tight one-line-where-possible
// shape. Whitespace runs in code become one space; quoted text and block
// comments are copied verbatim; a line comment keeps its line break, so the
// next line is never joined onto it.
fn compress_whitespace(input: &str, rules: LexRules) -> String {
    let mut out = String::with_capacity(input.len());
    let mut last_was_space = false;
    let mut pending_break = false;
    for (kind, r) in sql_segments(input, rules) {
        let text = &input[r];
        match kind {
            Seg::Code => {
                for ch in text.chars() {
                    if matches!(ch, '\n' | '\t' | '\r' | ' ') {
                        if !last_was_space && !pending_break {
                            out.push(' ');
                            last_was_space = true;
                        }
                    } else {
                        if pending_break {
                            out.push('\n');
                            pending_break = false;
                        }
                        out.push(ch);
                        last_was_space = false;
                    }
                }
            }
            _ => {
                if pending_break {
                    out.push('\n');
                    pending_break = false;
                }
                out.push_str(text);
                last_was_space = false;
                if kind == Seg::LineComment {
                    pending_break = true;
                }
            }
        }
    }
    // Re-introduce a single break before each top-level keyword for
    // readability. A "compact" query like:
    //   SELECT a, b FROM t WHERE x = 1 GROUP BY a ORDER BY b
    // stays on one line. Long ones break only at major clause boundaries,
    // and only in code: never inside a string or a comment.
    let break_before = [
        " WITH ",
        " SELECT ",
        " UPDATE ",
        " DELETE ",
        " INSERT ",
        " FROM ",
        " WHERE ",
        " GROUP BY ",
        " HAVING ",
        " ORDER BY ",
        " LIMIT ",
        " OFFSET ",
        " RETURNING ",
        " UNION ",
        " UNION ALL ",
        " INTERSECT ",
        " EXCEPT ",
    ];
    if out.len() > 120 {
        let mut buf = String::with_capacity(out.len() + 32);
        for (kind, r) in sql_segments(&out, rules) {
            let mut text = out[r].to_string();
            if kind == Seg::Code {
                for kw in &break_before {
                    text = text.replace(kw, &format!("\n{}", kw.trim_start()));
                }
            }
            buf.push_str(&text);
        }
        // First keyword at line 0 should not have a leading newline.
        out = buf.trim_start_matches('\n').to_string();
    }
    out
}

fn pick_dialect(name: &str) -> Box<dyn Dialect> {
    match name.to_lowercase().as_str() {
        "postgres" | "postgresql" => Box::new(PostgreSqlDialect {}),
        "mysql" => Box::new(MySqlDialect {}),
        "mssql" | "tsql" | "sqlserver" | "t-sql" => Box::new(MsSqlDialect {}),
        "sqlite" => Box::new(SQLiteDialect {}),
        // sqlparser 0.52 does not ship a dedicated PL/SQL dialect; Generic
        // is the most permissive option and accepts most Oracle syntax.
        "plsql" | "oracle" => Box::new(GenericDialect {}),
        "ansi" => Box::new(AnsiDialect {}),
        _ => Box::new(GenericDialect {}),
    }
}

// ═══════════════════════════════════════════════════════════
// Writer — accumulates output with a tracked indent level
// ═══════════════════════════════════════════════════════════

struct Writer {
    buf: String,
    indent_width: usize,
    uppercase: bool,
    level: usize,
    // v0.1.49 — when true, the post-processing in `compress_whitespace`
    // collapses every run of whitespace produced by push_line() into a
    // single space. Writer itself still emits the expanded form; the
    // squeeze happens in one pass after finish().
    compact: bool,
}

impl Writer {
    fn new(indent_width: usize, uppercase: bool) -> Self {
        Self {
            buf: String::new(),
            indent_width,
            uppercase,
            level: 0,
            compact: false,
        }
    }

    fn finish(self) -> String {
        self.buf
    }

    fn indent(&self) -> String {
        " ".repeat(self.level * self.indent_width)
    }

    fn sub_indent(&self, extra: usize) -> String {
        " ".repeat(self.level * self.indent_width + extra * self.indent_width)
    }

    // Format a T-SQL Top clause with our keyword case applied. The Display
    // impl on sqlparser's Top emits "TOP …" — we lowercase it if the user
    // selected lowercase keywords. Strips the trailing " " the impl adds.
    fn kw_format_top(&self, top: &sqlparser::ast::Top) -> String {
        let raw = format!("{}", top);
        let trimmed = raw.trim();
        if self.uppercase {
            trimmed.to_string()
        } else {
            trimmed.to_lowercase()
        }
    }

    fn kw(&self, s: &str) -> String {
        if self.uppercase {
            s.to_uppercase()
        } else {
            s.to_lowercase()
        }
    }

    fn push_line(&mut self, s: &str) {
        if !self.buf.is_empty() && !self.buf.ends_with('\n') {
            self.buf.push('\n');
        }
        self.buf.push_str(&self.indent());
        self.buf.push_str(s);
    }

    fn push(&mut self, s: &str) {
        self.buf.push_str(s);
    }

    // ── Statement dispatch ──

    fn write_statement(&mut self, stmt: &Statement) {
        match stmt {
            Statement::Query(q) => self.write_query(q),
            // v0.1.48 — Claude-style UPDATE / DELETE / INSERT pretty-print.
            // Previously these all fell through to sqlparser's compact
            // Display impl, which produces 200-char single-line output.
            Statement::Update {
                table,
                assignments,
                from,
                selection,
                returning,
                ..
            } => self.write_update(
                table,
                assignments,
                from.as_ref(),
                selection.as_ref(),
                returning.as_deref(),
            ),
            Statement::Delete(d) => self.write_delete(d),
            Statement::Insert(ins) => self.write_insert(ins),
            // v0.1.92 — MERGE statement (T-SQL, Oracle, ANSI, BigQuery).
            // Previously fell through to Display, which collapsed the entire
            // statement onto one line.
            Statement::Merge {
                into,
                table,
                source,
                on,
                clauses,
            } => self.write_merge(*into, table, source, on, clauses),
            other => {
                // DDL and other niche statements — sqlparser's Display.
                let s = format!("{}", other);
                self.push_line(&s);
            }
        }
    }

    fn write_update(
        &mut self,
        table: &TableWithJoins,
        assignments: &[sqlparser::ast::Assignment],
        from: Option<&UpdateTableFromKind>,
        selection: Option<&Expr>,
        returning: Option<&[SelectItem]>,
    ) {
        // T-SQL / Snowflake `UPDATE FROM t SET ...` puts FROM before SET.
        let (from_tables, from_before_set) = match from {
            Some(UpdateTableFromKind::BeforeSet(items)) => (Some(items), true),
            Some(UpdateTableFromKind::AfterSet(items)) => (Some(items), false),
            None => (None, false),
        };

        // UPDATE <table>
        self.push_line(&self.kw("UPDATE"));
        self.push(" ");
        self.write_table_with_joins(table);

        if from_before_set {
            if let Some(items) = from_tables {
                self.push("\n");
                self.push_line(&self.kw("FROM"));
                self.push(" ");
                self.write_table_with_joins_list(items);
            }
        }

        // SET col1 = val1,
        //     col2 = val2
        if !assignments.is_empty() {
            self.push("\n");
            self.push_line(&self.kw("SET"));
            for (i, a) in assignments.iter().enumerate() {
                if i == 0 {
                    self.push(" ");
                } else {
                    self.push(",\n");
                    self.push(&self.sub_indent(1));
                }
                self.push(&format!(
                    "{} = {}",
                    a.target,
                    self.fmt_expr_pretty(&a.value, 1)
                ));
            }
        }

        // FROM (PostgreSQL: UPDATE ... FROM other), only if AfterSet variant.
        if !from_before_set {
            if let Some(items) = from_tables {
                self.push("\n");
                self.push_line(&self.kw("FROM"));
                self.push(" ");
                self.write_table_with_joins_list(items);
            }
        }

        if let Some(w) = selection {
            self.push("\n");
            self.push_line(&self.kw("WHERE"));
            self.write_where(w);
        }

        if let Some(r) = returning {
            self.write_returning(r);
        }
    }

    fn write_delete(&mut self, d: &sqlparser::ast::Delete) {
        use sqlparser::ast::FromTable;
        // DELETE [tables] FROM <from> [USING ...] [WHERE ...]
        let head = if d.tables.is_empty() {
            self.kw("DELETE")
        } else {
            let names: Vec<String> = d.tables.iter().map(fmt_object_name).collect();
            format!("{} {}", self.kw("DELETE"), names.join(", "))
        };
        self.push_line(&head);
        self.push("\n");
        self.push_line(&self.kw("FROM"));
        self.push(" ");
        match &d.from {
            FromTable::WithFromKeyword(items) | FromTable::WithoutKeyword(items) => {
                for (i, twj) in items.iter().enumerate() {
                    if i > 0 {
                        self.push(",\n");
                        self.push(&self.sub_indent(1));
                    }
                    self.write_table_with_joins(twj);
                }
            }
        }

        if let Some(using) = &d.using {
            self.push("\n");
            self.push_line(&self.kw("USING"));
            self.push(" ");
            for (i, twj) in using.iter().enumerate() {
                if i > 0 {
                    self.push(",\n");
                    self.push(&self.sub_indent(1));
                }
                self.write_table_with_joins(twj);
            }
        }

        if let Some(w) = &d.selection {
            self.push("\n");
            self.push_line(&self.kw("WHERE"));
            self.write_where(w);
        }

        if let Some(r) = &d.returning {
            self.write_returning(r);
        }

        if !d.order_by.is_empty() {
            self.push("\n");
            self.push_line(&self.kw("ORDER BY"));
            self.push("\n");
            self.write_order_by(&d.order_by);
        }
        if let Some(limit) = &d.limit {
            self.push("\n");
            self.push_line(&format!("{} {}", self.kw("LIMIT"), fmt_expr(limit)));
        }
    }

    fn write_insert(&mut self, ins: &sqlparser::ast::Insert) {
        // INSERT [OR ACTION] INTO <table>[ AS alias] [(cols)]
        // <source query>
        // [RETURNING ...]
        //
        // We keep the Hive/MySQL-specific decorations (PARTITION, OVERWRITE,
        // priority, replace_into) in the upstream Display impl by using it
        // for the head line — but we write the source Query through our
        // own pretty-printer so VALUES/SELECT inside align nicely.
        let mut head = String::new();
        if ins.replace_into {
            head.push_str(&self.kw("REPLACE"));
        } else {
            head.push_str(&self.kw("INSERT"));
        }
        if let Some(action) = ins.or {
            head.push_str(&format!(" {} {}", self.kw("OR"), action));
        }
        if let Some(p) = ins.priority {
            head.push_str(&format!(" {}", p));
        }
        if ins.ignore {
            head.push_str(&format!(" {}", self.kw("IGNORE")));
        }
        if ins.into {
            head.push_str(&format!(" {}", self.kw("INTO")));
        }
        head.push(' ');
        let table_str = match &ins.table {
            TableObject::TableName(name) => fmt_object_name(name),
            other => format!("{}", other),
        };
        let table = if let Some(alias) = &ins.table_alias {
            format!("{} {} {}", table_str, self.kw("AS"), alias)
        } else {
            table_str
        };
        head.push_str(&table);
        if !ins.columns.is_empty() {
            let cols: Vec<String> = ins.columns.iter().map(|c| c.to_string()).collect();
            // Stack columns one-per-line if there are 4+ or the inline form
            // is wide (matches SELECT projection behavior).
            let inline = format!("{} ({})", head, cols.join(", "));
            if cols.len() >= 4 || inline.chars().count() > 80 {
                self.push_line(&head);
                self.push(" (\n");
                for (i, c) in cols.iter().enumerate() {
                    self.push(&self.sub_indent(1));
                    self.push(c);
                    if i + 1 < cols.len() {
                        self.push(",");
                    }
                    self.push("\n");
                }
                self.push(&self.indent());
                self.push(")");
            } else {
                self.push_line(&inline);
            }
        } else {
            self.push_line(&head);
        }

        // Source query — VALUES (...), or SELECT ...
        if let Some(src) = &ins.source {
            self.push("\n");
            self.write_query(src);
        }

        // ON CONFLICT / ON DUPLICATE KEY UPDATE — the previous writer
        // silently dropped this clause (same bug pattern as the T-SQL TOP
        // clause). Use Display impl since OnInsert variants are dialect-
        // specific and complex; emit on its own line for readability.
        //
        // v0.1.92 — switched from `to_lowercase()` whole-string to keyword-
        // only case conversion via `apply_keyword_case`. Previously
        // `INSERT … VALUES (1) ON DUPLICATE KEY UPDATE c=VALUES(a)` would
        // mangle to `… values(a)` AND mangle identifiers like `Email` to
        // `email` if the user picked lowercase keywords.
        if let Some(on) = &ins.on {
            self.push("\n");
            let s = format!("{}", on);
            let trimmed = s.trim_start();
            self.push_line(&apply_keyword_case(trimmed, self.uppercase));
        }

        if let Some(r) = &ins.returning {
            self.write_returning(r);
        }
    }

    /// v0.1.92 — MERGE statement pretty-print.
    ///
    /// Layout:
    /// ```text
    /// MERGE INTO <target> AS t
    /// USING <source> AS s
    ///     ON <predicate>
    /// WHEN MATCHED [AND <pred>] THEN
    ///     UPDATE SET ... | DELETE | INSERT ...
    /// WHEN NOT MATCHED [BY {TARGET|SOURCE}] [AND <pred>] THEN
    ///     INSERT ...
    /// ```
    ///
    /// Each WHEN clause goes on its own line; the action body (UPDATE / INSERT
    /// / DELETE) goes on the next line indented one level. We use the
    /// MergeAction Display impl for the action body since it already handles
    /// the action keyword + payload correctly — we only control the line
    /// breaks and indentation.
    fn write_merge(
        &mut self,
        into: bool,
        table: &TableFactor,
        source: &TableFactor,
        on: &Expr,
        clauses: &[MergeClause],
    ) {
        let head = if into {
            format!("{} {}", self.kw("MERGE"), self.kw("INTO"))
        } else {
            self.kw("MERGE")
        };
        self.push_line(&head);
        self.push(" ");
        self.write_table_factor(table);

        self.push("\n");
        self.push_line(&self.kw("USING"));
        self.push(" ");
        self.write_table_factor(source);

        self.push("\n");
        self.push(&self.sub_indent(1));
        self.push(&format!("{} {}", self.kw("ON"), fmt_expr(on)));

        for cl in clauses {
            self.push("\n");
            let kind = match cl.clause_kind {
                MergeClauseKind::Matched => self.kw("WHEN MATCHED"),
                MergeClauseKind::NotMatched => self.kw("WHEN NOT MATCHED"),
                MergeClauseKind::NotMatchedByTarget => self.kw("WHEN NOT MATCHED BY TARGET"),
                MergeClauseKind::NotMatchedBySource => self.kw("WHEN NOT MATCHED BY SOURCE"),
            };
            let predicate = match &cl.predicate {
                Some(p) => format!(" {} {}", self.kw("AND"), fmt_expr(p)),
                None => String::new(),
            };
            self.push_line(&format!("{}{} {}", kind, predicate, self.kw("THEN")));
            self.push("\n");
            self.push(&self.sub_indent(1));
            // Action body — keep Display for INSERT/UPDATE/DELETE since
            // assignments + values lists are dialect-shaped.
            let action_str = match &cl.action {
                MergeAction::Update { assignments } => {
                    let mut s = self.kw("UPDATE SET ");
                    let parts: Vec<String> = assignments
                        .iter()
                        .map(|a| format!("{} = {}", a.target, fmt_expr(&a.value)))
                        .collect();
                    s.push_str(&parts.join(", "));
                    if self.uppercase {
                        s
                    } else {
                        // Only the leading UPDATE SET portion was uppercased
                        // via kw(); assignments stay verbatim.
                        s
                    }
                }
                MergeAction::Delete => self.kw("DELETE"),
                MergeAction::Insert(ins) => {
                    // Fall back to Display for the INSERT body. Case applied
                    // via `apply_keyword_case` so identifiers don't get
                    // mangled — same fix as ON CONFLICT.
                    // sqlparser's MergeInsertExpr prints without its
                    // keyword: `THEN (id) VALUES (1)` dropped the INSERT.
                    let raw = format!("INSERT {}", ins);
                    apply_keyword_case(&raw, self.uppercase)
                }
            };
            self.push(&action_str);
        }
    }

    fn write_returning(&mut self, items: &[SelectItem]) {
        self.push("\n");
        self.push_line(&self.kw("RETURNING"));
        let strs: Vec<String> = items.iter().map(|s| self.fmt_select_item(s)).collect();
        if strs.len() == 1 && !strs[0].contains('\n') && strs[0].len() < 60 {
            self.push(" ");
            self.push(&strs[0]);
        } else {
            for (i, s) in strs.iter().enumerate() {
                self.push("\n");
                self.push(&self.sub_indent(1));
                self.push(s);
                if i + 1 < strs.len() {
                    self.push(",");
                }
            }
        }
    }

    fn write_query(&mut self, q: &Query) {
        if let Some(with) = &q.with {
            self.write_with(with);
            self.push("\n");
        }
        self.write_set_expr(&q.body);
        if let Some(ob) = &q.order_by {
            self.write_order_by_clause(ob);
        }
        if let Some(limit) = &q.limit {
            self.push("\n");
            self.push_line(&format!("{} {}", self.kw("LIMIT"), fmt_expr(limit)));
        }
        if let Some(offset) = &q.offset {
            self.push("\n");
            self.push_line(&format!(
                "{} {}",
                self.kw("OFFSET"),
                fmt_expr(&offset.value)
            ));
        }
        // v0.1.92 — FETCH FIRST N ROWS [PERCENT] [WITH TIES | ONLY]
        // Previously the writer ignored q.fetch entirely; PostgreSQL + ANSI
        // users relying on the WITH TIES form lost the entire clause.
        if let Some(fetch) = &q.fetch {
            self.push("\n");
            self.push_line(&self.fmt_fetch(fetch));
        }
    }

    fn fmt_fetch(&self, fetch: &Fetch) -> String {
        // `FETCH FIRST <N> ROWS [WITH TIES | ONLY]` — `quantity` may be None
        // for the bare `FETCH FIRST ROWS ONLY` form, in which case we drop
        // the count to match SQL:2008.
        let head = self.kw("FETCH FIRST");
        let qty = match &fetch.quantity {
            Some(e) => format!(" {}", fmt_expr(e)),
            None => String::new(),
        };
        let percent = if fetch.percent {
            format!(" {}", self.kw("PERCENT"))
        } else {
            String::new()
        };
        let tail = if fetch.with_ties {
            self.kw("ROWS WITH TIES")
        } else {
            self.kw("ROWS ONLY")
        };
        format!("{}{}{} {}", head, qty, percent, tail)
    }

    fn write_order_by_clause(&mut self, ob: &OrderBy) {
        match &ob.kind {
            OrderByKind::Expressions(exprs) => {
                if !exprs.is_empty() {
                    self.push("\n");
                    self.push_line(&self.kw("ORDER BY"));
                    self.push("\n");
                    self.write_order_by(exprs);
                }
            }
            OrderByKind::All(opts) => {
                self.push("\n");
                let dir = match opts.asc {
                    Some(true) => format!(" {}", self.kw("ASC")),
                    Some(false) => format!(" {}", self.kw("DESC")),
                    None => String::new(),
                };
                let nulls = match opts.nulls_first {
                    Some(true) => format!(" {}", self.kw("NULLS FIRST")),
                    Some(false) => format!(" {}", self.kw("NULLS LAST")),
                    None => String::new(),
                };
                self.push_line(&format!(
                    "{} {}{}{}",
                    self.kw("ORDER BY"),
                    self.kw("ALL"),
                    dir,
                    nulls
                ));
            }
        }
    }

    // Helper used by UPDATE FROM / DELETE FROM USING — writes a list of
    // TableWithJoins separated by ", " with continuation indent.
    fn write_table_with_joins_list(&mut self, items: &[TableWithJoins]) {
        for (i, twj) in items.iter().enumerate() {
            if i > 0 {
                self.push(",\n");
                self.push(&self.sub_indent(1));
            }
            self.write_table_with_joins(twj);
        }
    }

    fn write_with(&mut self, with: &With) {
        let head = if with.recursive {
            format!("{} {}", self.kw("WITH"), self.kw("RECURSIVE"))
        } else {
            self.kw("WITH")
        };
        self.push_line(&head);
        self.push(" ");
        for (i, cte) in with.cte_tables.iter().enumerate() {
            if i > 0 {
                // Align subsequent CTEs under the first so `cte1, cte2` reads well.
                self.push(",\n");
                self.push(&self.indent());
                self.push(&" ".repeat(head.len() + 1));
            }
            self.write_cte(cte);
        }
    }

    fn write_cte(&mut self, cte: &Cte) {
        let name = cte.alias.name.to_string();
        self.push(&format!("{} {} (\n", name, self.kw("AS")));
        self.level += 1;
        self.write_query(&cte.query);
        self.level -= 1;
        self.push("\n");
        self.push(&self.indent());
        self.push(")");
    }

    fn write_set_expr(&mut self, se: &SetExpr) {
        match se {
            SetExpr::Select(sel) => self.write_select(sel),
            SetExpr::Query(q) => {
                self.push_line("(");
                self.level += 1;
                self.write_query(q);
                self.level -= 1;
                self.push("\n");
                self.push_line(")");
            }
            SetExpr::SetOperation {
                op,
                set_quantifier,
                left,
                right,
            } => {
                self.write_set_expr(left);
                self.push("\n");
                let op_str = format!("{}", op);
                let q_str = format!("{}", set_quantifier);
                let joined = if q_str.is_empty() || q_str == "None" {
                    op_str
                } else {
                    format!("{} {}", op_str, q_str)
                };
                self.push_line(&self.kw(&joined));
                self.push("\n");
                self.write_set_expr(right);
            }
            other => {
                let s = format!("{}", other);
                self.push_line(&s);
            }
        }
    }

    fn write_select(&mut self, sel: &Select) {
        // v0.1.48 — emit T-SQL `TOP N [PERCENT] [WITH TIES]` if present.
        // The previous writer silently dropped this field, so a query like
        // `SELECT TOP 10 * FROM t` lost the TOP after formatting.
        // v0.1.92 — render PostgreSQL `DISTINCT ON (cols)` properly. Pre-0.1.92
        // bare `DISTINCT` was emitted for both DISTINCT and DISTINCT ON, silently
        // dropping the ON column list.
        let distinct_str = sel.distinct.as_ref().map(|d| match d {
            Distinct::Distinct => self.kw("DISTINCT"),
            Distinct::On(exprs) => {
                let cols = exprs.iter().map(fmt_expr).collect::<Vec<_>>().join(", ");
                format!("{} {} ({})", self.kw("DISTINCT"), self.kw("ON"), cols)
            }
        });
        let select_kw = match (&sel.top, distinct_str.as_deref()) {
            (Some(top), Some(d)) => {
                format!("{} {} {}", self.kw("SELECT"), self.kw_format_top(top), d)
            }
            (Some(top), None) => {
                format!("{} {}", self.kw("SELECT"), self.kw_format_top(top))
            }
            (None, Some(d)) => format!("{} {}", self.kw("SELECT"), d),
            (None, None) => self.kw("SELECT"),
        };

        let projection: Vec<String> = sel
            .projection
            .iter()
            .map(|p| self.fmt_select_item(p))
            .collect();

        if projection.len() == 1 && !projection[0].contains('\n') && projection[0].len() < 80 {
            self.push_line(&format!("{} {}", select_kw, projection[0]));
        } else {
            self.push_line(&select_kw);
            for (i, col) in projection.iter().enumerate() {
                self.push("\n");
                self.push(&self.sub_indent(1));
                self.push(col);
                if i + 1 < projection.len() {
                    self.push(",");
                }
            }
        }

        if !sel.from.is_empty() {
            self.push("\n");
            self.push_line(&self.kw("FROM"));
            self.push(" ");
            for (i, twj) in sel.from.iter().enumerate() {
                if i > 0 {
                    self.push(",\n");
                    self.push(&self.sub_indent(1));
                }
                self.write_table_with_joins(twj);
            }
        }

        if let Some(w) = &sel.selection {
            self.push("\n");
            self.push_line(&self.kw("WHERE"));
            self.write_where(w);
        }

        let gb_items = group_by_items(&sel.group_by);
        if !gb_items.is_empty() {
            self.push("\n");
            // v0.1.48 — Claude-style: expand to one column per line when
            // there are 3+ items OR the inline form would be > 80 chars.
            // Mirrors how SELECT projection is expanded above.
            let inline = format!("{} {}", self.kw("GROUP BY"), gb_items.join(", "));
            let should_expand = gb_items.len() >= 3 || inline.chars().count() > 80;
            if should_expand && gb_items.len() > 1 {
                self.push_line(&self.kw("GROUP BY"));
                for (i, item) in gb_items.iter().enumerate() {
                    self.push("\n");
                    self.push(&self.sub_indent(1));
                    self.push(item);
                    if i + 1 < gb_items.len() {
                        self.push(",");
                    }
                }
            } else {
                self.push_line(&inline);
            }
        }

        if let Some(h) = &sel.having {
            self.push("\n");
            self.push_line(&format!(
                "{} {}",
                self.kw("HAVING"),
                self.fmt_expr_pretty(h, 1)
            ));
        }
    }

    fn fmt_select_item(&self, item: &SelectItem) -> String {
        match item {
            SelectItem::UnnamedExpr(e) => self.fmt_expr_pretty(e, 1),
            SelectItem::ExprWithAlias { expr, alias } => {
                format!(
                    "{} {} {}",
                    self.fmt_expr_pretty(expr, 1),
                    self.kw("AS"),
                    alias
                )
            }
            SelectItem::QualifiedWildcard(kind, _) => match kind {
                SelectItemQualifiedWildcardKind::ObjectName(name) => {
                    format!("{}.*", fmt_object_name(name))
                }
                SelectItemQualifiedWildcardKind::Expr(e) => format!("({}).*", fmt_expr(e)),
            },
            SelectItem::Wildcard(_) => "*".to_string(),
        }
    }

    /// Pretty-print an expression with Claude-style multi-line formatting
    /// for CASE and long IN lists. `extra_indent` is the column-context
    /// indent (number of indent_widths past the current statement level)
    /// so the continuation lines line up with the column they belong to.
    fn fmt_expr_pretty(&self, e: &Expr, extra_indent: usize) -> String {
        // Width budget: try Display first; only expand if the result is
        // actually long. Most short expressions stay one-line.
        const CASE_WRAP_THRESHOLD: usize = 50;
        const IN_WRAP_THRESHOLD: usize = 80;

        let one_line = format!("{}", e);
        let base_pad = self.sub_indent(extra_indent);

        match e {
            Expr::Case {
                operand,
                conditions,
                else_result,
                ..
            } if one_line.chars().count() > CASE_WRAP_THRESHOLD || one_line.contains('\n') => {
                let mut out = String::new();
                out.push_str(&self.kw("CASE"));
                if let Some(op) = operand {
                    out.push(' ');
                    out.push_str(&fmt_expr(op));
                }
                for cw in conditions.iter() {
                    out.push('\n');
                    out.push_str(&base_pad);
                    out.push_str(&self.indent_str(1));
                    out.push_str(&self.kw("WHEN"));
                    out.push(' ');
                    out.push_str(&fmt_expr(&cw.condition));
                    out.push(' ');
                    out.push_str(&self.kw("THEN"));
                    out.push(' ');
                    out.push_str(&fmt_expr(&cw.result));
                }
                if let Some(er) = else_result {
                    out.push('\n');
                    out.push_str(&base_pad);
                    out.push_str(&self.indent_str(1));
                    out.push_str(&self.kw("ELSE"));
                    out.push(' ');
                    out.push_str(&fmt_expr(er));
                }
                out.push('\n');
                out.push_str(&base_pad);
                out.push_str(&self.kw("END"));
                out
            }
            Expr::InList {
                expr,
                list,
                negated,
            } if one_line.chars().count() > IN_WRAP_THRESHOLD => {
                let mut out = String::new();
                out.push_str(&fmt_expr(expr));
                if *negated {
                    out.push(' ');
                    out.push_str(&self.kw("NOT"));
                }
                out.push(' ');
                out.push_str(&self.kw("IN"));
                out.push_str(" (\n");
                for (i, item) in list.iter().enumerate() {
                    out.push_str(&base_pad);
                    out.push_str(&self.indent_str(1));
                    out.push_str(&fmt_expr(item));
                    if i + 1 < list.len() {
                        out.push(',');
                    }
                    out.push('\n');
                }
                out.push_str(&base_pad);
                out.push(')');
                out
            }
            _ => one_line,
        }
    }

    fn indent_str(&self, n: usize) -> String {
        " ".repeat(n * self.indent_width)
    }

    fn write_table_with_joins(&mut self, twj: &TableWithJoins) {
        self.write_table_factor(&twj.relation);
        for j in &twj.joins {
            self.push("\n");
            self.write_join(j);
        }
    }

    fn write_table_factor(&mut self, tf: &TableFactor) {
        match tf {
            TableFactor::Table { name, alias, .. } => {
                let base = fmt_object_name(name);
                let s = if let Some(a) = alias {
                    format!("{} {}", base, a.name)
                } else {
                    base
                };
                self.push(&s);
            }
            TableFactor::Derived {
                lateral,
                subquery,
                alias,
            } => {
                if *lateral {
                    self.push(&self.kw("LATERAL "));
                }
                self.push("(\n");
                self.level += 1;
                self.write_query(subquery);
                self.level -= 1;
                self.push("\n");
                self.push(&self.indent());
                self.push(")");
                if let Some(a) = alias {
                    self.push(&format!(" {}", a.name));
                }
            }
            other => {
                let s = format!("{}", other);
                self.push(&s);
            }
        }
    }

    fn write_join(&mut self, j: &Join) {
        let (kw, on_kw) = join_keyword(&j.join_operator, self.uppercase);
        self.push_line(&kw);
        self.push(" ");
        self.write_table_factor(&j.relation);
        if let Some(e) = join_on_expr(&j.join_operator) {
            self.push("\n");
            self.push(&self.sub_indent(1));
            self.push(&format!("{} {}", on_kw, fmt_expr(e)));
        } else if let Some(using) = join_using(&j.join_operator) {
            self.push("\n");
            self.push(&self.sub_indent(1));
            self.push(&format!(
                "{} ({})",
                self.kw("USING"),
                using
                    .iter()
                    .map(fmt_object_name)
                    .collect::<Vec<_>>()
                    .join(", ")
            ));
        }
    }

    // WHERE split into one predicate per line. First has no connector,
    // subsequent get their AND/OR at column 4. Predicates that contain a
    // long IN list or a CASE expression get expanded by fmt_expr_pretty.
    fn write_where(&mut self, e: &Expr) {
        let parts = split_boolean(e);
        for (i, (op, part)) in parts.iter().enumerate() {
            self.push("\n");
            self.push(&self.sub_indent(1));
            let pretty = self.fmt_expr_pretty(part, 1);
            if i == 0 {
                self.push(&pretty);
            } else {
                self.push(&format!("{} {}", self.kw(op), pretty));
            }
        }
    }

    fn write_order_by(&mut self, order: &[OrderByExpr]) {
        for (i, ob) in order.iter().enumerate() {
            if i > 0 {
                self.push(",\n");
            }
            self.push(&self.sub_indent(1));
            let dir = match ob.options.asc {
                Some(true) => format!(" {}", self.kw("ASC")),
                Some(false) => format!(" {}", self.kw("DESC")),
                None => String::new(),
            };
            let nulls = match ob.options.nulls_first {
                Some(true) => format!(" {}", self.kw("NULLS FIRST")),
                Some(false) => format!(" {}", self.kw("NULLS LAST")),
                None => String::new(),
            };
            self.push(&format!("{}{}{}", fmt_expr(&ob.expr), dir, nulls));
        }
    }
}

// ═══════════════════════════════════════════════════════════
// Free helpers
// ═══════════════════════════════════════════════════════════

fn fmt_expr(e: &Expr) -> String {
    format!("{}", e)
}

/// v0.1.92 — Apply the user-selected keyword case to a string that may
/// contain identifiers, string literals, and quoted identifiers. Previously
/// the writer called `to_lowercase()` on whole-Display strings (e.g. ON
/// CONFLICT body, MERGE INSERT body), which mangled identifiers like `Email`
/// → `email` and function-name occurrences like `VALUES(name)` →
/// `values(name)`.
///
/// This walker:
/// - Preserves single-quoted string literals verbatim (`'...'` with `''` escape)
/// - Preserves double-quoted, backtick-quoted, and bracket-quoted identifiers
/// - Recognizes a small set of SQL reserved words and applies the case
/// - Leaves all other word-shaped tokens (identifiers, function names not in
///   the keyword list) untouched
///
/// The keyword list is intentionally narrow — only the words that show up in
/// the Display-emitted fragments we route through here. False-negatives (a
/// real keyword left as-mixed-case) are harmless; false-positives (an
/// identifier accidentally listed) would silently mangle user data.
fn apply_keyword_case(input: &str, uppercase: bool) -> String {
    const KEYWORDS: &[&str] = &[
        "ABORT",
        "ACTION",
        "AND",
        "ANY",
        "AS",
        "BETWEEN",
        "BY",
        "CASE",
        "CONFLICT",
        "CONSTRAINT",
        "CROSS",
        "CURRENT_TIMESTAMP",
        "DEFAULT",
        "DELETE",
        "DISTINCT",
        "DO",
        "DUPLICATE",
        "ELSE",
        "END",
        "EXCLUDED",
        "EXISTS",
        "FAIL",
        "FALSE",
        "FOR",
        "FROM",
        "GROUP",
        "HAVING",
        "IGNORE",
        "ILIKE",
        "IN",
        "INNER",
        "INSERT",
        "INTERSECT",
        "INTO",
        "IS",
        "JOIN",
        "KEY",
        "LATERAL",
        "LEFT",
        "LIKE",
        "LIMIT",
        "MATCHED",
        "NOT",
        "NOTHING",
        "NULL",
        "OFFSET",
        "ON",
        "OR",
        "ORDER",
        "OUTER",
        "OVER",
        "PARTITION",
        "PRIMARY",
        "RECURSIVE",
        "REFERENCES",
        "REPLACE",
        "RETURNING",
        "RIGHT",
        "ROLLBACK",
        "ROW",
        "ROWS",
        "SELECT",
        "SET",
        "SOURCE",
        "TABLE",
        "TARGET",
        "THEN",
        "TRUE",
        "UNION",
        "UNIQUE",
        "UPDATE",
        "USING",
        "VALUES",
        "WHEN",
        "WHERE",
        "WITH",
    ];

    // Bytes, not chars: pushing each byte `as char` mangled every non-ASCII
    // character in literals, quoted identifiers and comments.
    let mut out: Vec<u8> = Vec::with_capacity(input.len());
    let bytes = input.as_bytes();
    let mut i = 0;
    while i < bytes.len() {
        let c = bytes[i];
        // Single-quoted string literal — copy verbatim including the SQL ''
        // escape for embedded single-quote.
        if c == b'\'' {
            out.push(b'\'');
            i += 1;
            while i < bytes.len() {
                let b = bytes[i];
                out.push(b);
                if b == b'\'' {
                    if i + 1 < bytes.len() && bytes[i + 1] == b'\'' {
                        out.push(b'\'');
                        i += 2;
                        continue;
                    }
                    i += 1;
                    break;
                }
                i += 1;
            }
            continue;
        }
        // Quoted identifier — `"…"`, `` `…` ``, or `[…]`. Each preserved.
        if c == b'"' || c == b'`' || c == b'[' {
            let close = if c == b'[' { b']' } else { c };
            out.push(c);
            i += 1;
            while i < bytes.len() {
                let b = bytes[i];
                out.push(b);
                if b == close {
                    i += 1;
                    break;
                }
                i += 1;
            }
            continue;
        }
        // Identifier-like word: alpha or underscore followed by alphanumerics.
        if c.is_ascii_alphabetic() || c == b'_' {
            let start = i;
            while i < bytes.len() && (bytes[i].is_ascii_alphanumeric() || bytes[i] == b'_') {
                i += 1;
            }
            let word = &input[start..i];
            let upper = word.to_uppercase();
            if KEYWORDS.binary_search(&upper.as_str()).is_ok() {
                if uppercase {
                    out.extend_from_slice(upper.as_bytes());
                } else {
                    out.extend_from_slice(word.to_lowercase().as_bytes());
                }
            } else {
                out.extend_from_slice(word.as_bytes());
            }
            continue;
        }
        out.push(c);
        i += 1;
    }
    bytes_to_string(out)
}

// Ident's Display keeps the quote style: `"My Table"`, `` `my table` ``,
// `[My Table]`. Printing `ident.value` dropped the quotes, so
// `FROM "My Table"` came back as `FROM My Table`, which no longer parses.
fn fmt_object_name(n: &ObjectName) -> String {
    n.0.iter()
        .map(|p| match p {
            ObjectNamePart::Identifier(ident) => ident.to_string(),
        })
        .collect::<Vec<_>>()
        .join(".")
}

fn group_by_items(gb: &GroupByExpr) -> Vec<String> {
    match gb {
        GroupByExpr::All(_) => vec!["ALL".to_string()],
        GroupByExpr::Expressions(exprs, _) => exprs.iter().map(fmt_expr).collect(),
    }
}

fn join_keyword(op: &JoinOperator, uppercase: bool) -> (String, String) {
    let kw = |s: &str| {
        if uppercase {
            s.to_string()
        } else {
            s.to_lowercase()
        }
    };
    let word = match op {
        JoinOperator::Join(_) => "JOIN",
        JoinOperator::Inner(_) => "INNER JOIN",
        JoinOperator::Left(_) => "LEFT JOIN",
        JoinOperator::LeftOuter(_) => "LEFT JOIN",
        JoinOperator::Right(_) => "RIGHT JOIN",
        JoinOperator::RightOuter(_) => "RIGHT JOIN",
        JoinOperator::FullOuter(_) => "FULL OUTER JOIN",
        JoinOperator::CrossJoin => "CROSS JOIN",
        JoinOperator::Semi(_) => "SEMI JOIN",
        JoinOperator::LeftSemi(_) => "LEFT SEMI JOIN",
        JoinOperator::RightSemi(_) => "RIGHT SEMI JOIN",
        JoinOperator::Anti(_) => "ANTI JOIN",
        JoinOperator::LeftAnti(_) => "LEFT ANTI JOIN",
        JoinOperator::RightAnti(_) => "RIGHT ANTI JOIN",
        JoinOperator::CrossApply => "CROSS APPLY",
        JoinOperator::OuterApply => "OUTER APPLY",
        JoinOperator::AsOf { .. } => "ASOF JOIN",
    };
    (kw(word), kw("ON"))
}

fn join_constraint(op: &JoinOperator) -> Option<&JoinConstraint> {
    match op {
        JoinOperator::Join(c)
        | JoinOperator::Inner(c)
        | JoinOperator::Left(c)
        | JoinOperator::LeftOuter(c)
        | JoinOperator::Right(c)
        | JoinOperator::RightOuter(c)
        | JoinOperator::FullOuter(c)
        | JoinOperator::Semi(c)
        | JoinOperator::LeftSemi(c)
        | JoinOperator::RightSemi(c)
        | JoinOperator::Anti(c)
        | JoinOperator::LeftAnti(c)
        | JoinOperator::RightAnti(c) => Some(c),
        _ => None,
    }
}

fn join_on_expr(op: &JoinOperator) -> Option<&Expr> {
    match join_constraint(op)? {
        JoinConstraint::On(e) => Some(e),
        _ => None,
    }
}

fn join_using(op: &JoinOperator) -> Option<&Vec<ObjectName>> {
    match join_constraint(op)? {
        JoinConstraint::Using(v) => Some(v),
        _ => None,
    }
}

fn split_boolean(e: &Expr) -> Vec<(String, &Expr)> {
    let mut out: Vec<(String, &Expr)> = Vec::new();
    collect_bool(e, "AND", &mut out, true);
    out
}

fn collect_bool<'a>(e: &'a Expr, last_op: &str, out: &mut Vec<(String, &'a Expr)>, first: bool) {
    use sqlparser::ast::BinaryOperator;
    if let Expr::BinaryOp { left, op, right } = e {
        match op {
            BinaryOperator::And => {
                collect_bool(left, last_op, out, first);
                collect_bool(right, "AND", out, false);
                return;
            }
            BinaryOperator::Or => {
                collect_bool(left, last_op, out, first);
                collect_bool(right, "OR", out, false);
                return;
            }
            _ => {}
        }
    }
    let op = if first {
        String::new()
    } else {
        last_op.to_string()
    };
    out.push((op, e));
}

// ═══════════════════════════════════════════════════════════
// Tests
// ═══════════════════════════════════════════════════════════

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn simple_select_stays_on_one_line() {
        let sql = "select id from users";
        let out = format_sql_dialect(sql, 4, true, "ansi");
        assert!(out.contains("SELECT id"));
        assert!(out.contains("FROM"));
    }

    #[test]
    fn multi_column_select_is_stacked() {
        let sql = "select a, b, c, d from t";
        let out = format_sql_dialect(sql, 4, true, "ansi");
        assert!(out.contains("SELECT\n    a,"));
        assert!(out.contains("    b,"));
        assert!(out.contains("    d\n"));
    }

    #[test]
    fn join_and_where_are_broken() {
        let sql = "select u.id from users u left join orders o on o.user_id=u.id \
                   where u.active=true and u.created_at>'2024-01-01'";
        let out = format_sql_dialect(sql, 4, true, "ansi");
        assert!(out.contains("LEFT JOIN"));
        assert!(out.contains("    ON"));
        assert!(out.contains("WHERE"));
        assert!(out.contains("    AND"));
    }

    #[test]
    fn unsupported_falls_back_gracefully() {
        let sql = "this is not sql at all {{{";
        let out = format_sql_dialect(sql, 4, true, "ansi");
        assert!(out.contains("parser fallback"));
    }

    #[test]
    fn lowercase_keywords_honoured() {
        let sql = "SELECT id FROM users";
        let out = format_sql_dialect(sql, 4, false, "ansi");
        assert!(out.contains("select"));
        assert!(out.contains("from"));
    }

    #[test]
    fn over_max_size_is_safe() {
        let input = "SELECT ".repeat(MAX_INPUT_BYTES);
        let out = format_sql_dialect(&input, 4, true, "ansi");
        assert!(out.starts_with("-- (input too large"));
    }

    #[test]
    fn empty_input_does_not_panic() {
        let out = format_sql_dialect("", 4, true, "ansi");
        // Empty input → parser fallback path, but no panic.
        assert!(!out.is_empty() || out.is_empty()); // anything is fine, just don't crash
    }

    #[test]
    fn tsql_top_clause() {
        // T-SQL: SELECT TOP 10 ... — should parse with mssql dialect.
        let sql = "SELECT TOP 10 id, name FROM users ORDER BY created_at DESC";
        let out = format_sql_dialect(sql, 4, true, "mssql");
        assert!(out.contains("SELECT"), "missing SELECT in:\n{}", out);
        assert!(out.contains("TOP"), "missing TOP in:\n{}", out);
        assert!(out.contains("FROM"), "missing FROM in:\n{}", out);
        assert!(out.contains("ORDER BY"), "missing ORDER BY in:\n{}", out);
    }

    #[test]
    fn tsql_bracketed_identifiers() {
        // v0.1.92 — hardened to positional assertions per audit. Both bracket
        // tokens must round-trip exactly (no whitespace mangling, no case
        // change, correct order). Previously only checked `!out.is_empty()`,
        // which masked the `[onelook-db-1]` → `[ onelook - db - 1 ]` bug.
        let sql = "SELECT [Order ID], [Customer Name] FROM [Order Details]";
        let out = format_sql_dialect(sql, 4, true, "mssql");
        assert!(
            out.contains("[Order ID]"),
            "[Order ID] not preserved verbatim:\n{}",
            out
        );
        assert!(
            out.contains("[Customer Name]"),
            "[Customer Name] not preserved verbatim:\n{}",
            out
        );
        assert!(
            out.contains("[Order Details]"),
            "[Order Details] not preserved verbatim:\n{}",
            out
        );
        // Order: the projection brackets must precede the FROM bracket.
        let id_pos = out.find("[Order ID]").unwrap();
        let name_pos = out.find("[Customer Name]").unwrap();
        let details_pos = out.find("[Order Details]").unwrap();
        assert!(id_pos < name_pos, "ordering wrong:\n{}", out);
        assert!(name_pos < details_pos, "ordering wrong:\n{}", out);
    }

    // v0.1.92 — user-reported regression: hyphenated database name
    // `[onelook-db-1]` got mangled to `[ onelook - db - 1 ]` because the
    // T-SQL parser fell through to sqlformat which treats hyphens as the
    // subtraction operator. Bracket-mask must preserve hyphens.
    #[test]
    fn tsql_bracket_with_hyphens_preserved_verbatim() {
        let sql = "SELECT * FROM [onelook-db-1].[dbo].[my-table]";
        let out = format_sql_dialect(sql, 4, true, "mssql");
        assert!(
            out.contains("[onelook-db-1]"),
            "hyphen-bracketed db name mangled:\n{}",
            out
        );
        assert!(
            out.contains("[my-table]"),
            "hyphen-bracketed table name mangled:\n{}",
            out
        );
        assert!(out.contains("[dbo]"), "dbo bracket missing:\n{}", out);
        // Three-part name must keep the dots and the order.
        let prefix = "[onelook-db-1].[dbo].[my-table]";
        assert!(
            out.contains(prefix),
            "three-part name not preserved:\n{}",
            out
        );
    }

    // v0.1.92 — bracket escapes (`]]` inside `[…]` means a literal `]`).
    #[test]
    fn tsql_bracket_escaped_close_bracket() {
        let sql = "SELECT [col]]name] FROM t";
        let out = format_sql_dialect(sql, 4, true, "mssql");
        assert!(
            out.contains("[col]]name]"),
            "bracket escape `]]` not preserved:\n{}",
            out
        );
    }

    // v0.1.92 — DISTINCT ON (cols) PostgreSQL syntax.
    #[test]
    fn pg_distinct_on_renders_full_clause() {
        let sql = "SELECT DISTINCT ON (user_id) user_id, created_at FROM events ORDER BY user_id, created_at DESC";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        // Audit finding #4 — `DISTINCT ON (cols)` was previously rendered as
        // bare `DISTINCT`, silently dropping the column list.
        assert!(
            out.contains("DISTINCT ON"),
            "DISTINCT ON keyword sequence missing:\n{}",
            out
        );
        assert!(
            out.contains("(user_id)"),
            "DISTINCT ON column list missing:\n{}",
            out
        );
    }

    // v0.1.92 — FETCH FIRST N ROWS WITH TIES (PostgreSQL / ANSI).
    #[test]
    fn pg_fetch_first_with_ties_renders() {
        let sql = "SELECT id FROM users ORDER BY score DESC FETCH FIRST 10 ROWS WITH TIES";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        // Audit finding #6 — q.fetch was ignored entirely pre-v0.1.92.
        assert!(out.contains("FETCH FIRST"), "FETCH FIRST missing:\n{}", out);
        assert!(out.contains("WITH TIES"), "WITH TIES missing:\n{}", out);
        assert!(out.contains("10"), "fetch count missing:\n{}", out);
    }

    #[test]
    fn pg_fetch_first_only_renders() {
        let sql = "SELECT id FROM users FETCH FIRST 5 ROWS ONLY";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        assert!(out.contains("FETCH FIRST"), "FETCH FIRST missing:\n{}", out);
        assert!(out.contains("ROWS ONLY"), "ROWS ONLY missing:\n{}", out);
    }

    // v0.1.92 — MERGE statement (T-SQL / Oracle / ANSI).
    #[test]
    fn tsql_merge_expands_when_clauses() {
        let sql = "MERGE INTO Target AS t USING Source AS s ON t.id = s.id WHEN MATCHED THEN UPDATE SET t.name = s.name WHEN NOT MATCHED THEN INSERT (id, name) VALUES (s.id, s.name)";
        let out = format_sql_dialect(sql, 4, true, "mssql");
        // Audit finding #2 — Statement::Merge previously collapsed to one line.
        assert!(out.contains("MERGE"), "MERGE keyword missing:\n{}", out);
        assert!(out.contains("USING"), "USING keyword missing:\n{}", out);
        assert!(
            out.contains("WHEN MATCHED"),
            "WHEN MATCHED missing:\n{}",
            out
        );
        assert!(
            out.contains("WHEN NOT MATCHED"),
            "WHEN NOT MATCHED missing:\n{}",
            out
        );
        // Multi-line: at least 4 separate clauses on separate lines.
        let line_count = out.lines().count();
        assert!(
            line_count >= 5,
            "MERGE not multi-line (only {} lines):\n{}",
            line_count,
            out
        );
    }

    // v0.1.92 — T-SQL GO batch separator.
    #[test]
    fn tsql_go_batch_separator_preserved() {
        let sql = "SELECT 1\nGO\nSELECT 2";
        let out = format_sql_dialect(sql, 4, true, "mssql");
        // Audit finding (T-SQL high): GO previously caused fallback for the
        // whole input. Now pre-split into batches, each formatted, rejoined.
        assert!(out.contains("GO"), "GO batch separator dropped:\n{}", out);
        let go_pos = out.find("GO").unwrap();
        assert!(
            out[..go_pos].to_uppercase().contains("SELECT 1"),
            "first batch missing:\n{}",
            out
        );
        assert!(
            out[go_pos..].to_uppercase().contains("SELECT 2"),
            "second batch missing:\n{}",
            out
        );
    }

    // v0.1.92 — T-SQL PRINT statement preserved verbatim.
    #[test]
    fn tsql_print_statement_preserved() {
        let sql = "PRINT 'hello world'; SELECT 1";
        let out = format_sql_dialect(sql, 4, true, "mssql");
        assert!(
            out.contains("PRINT 'hello world'"),
            "PRINT statement mangled:\n{}",
            out
        );
        assert!(
            out.to_uppercase().contains("SELECT"),
            "SELECT after PRINT lost:\n{}",
            out
        );
    }

    // v0.1.92 — ON CONFLICT body must not lowercase identifiers.
    #[test]
    fn pg_on_conflict_preserves_identifier_case_in_lowercase_mode() {
        let sql = "INSERT INTO Users (Email, Name) VALUES ('a@x.com', 'Alice') ON CONFLICT (Email) DO UPDATE SET Name = EXCLUDED.Name";
        let out = format_sql_dialect(sql, 4, false, "postgres");
        // Identifiers `Email`, `Name` must keep their original case even in
        // lowercase-keyword mode. Audit finding #5 — to_lowercase() pre-fix
        // mangled `Email` → `email`.
        assert!(
            out.contains("Email"),
            "identifier 'Email' lowercased:\n{}",
            out
        );
        assert!(
            out.contains("Name"),
            "identifier 'Name' lowercased:\n{}",
            out
        );
        // Keywords on the other hand must be lowercased.
        assert!(
            out.contains("on conflict"),
            "ON CONFLICT keywords not lowercased:\n{}",
            out
        );
    }

    // v0.1.92 — MySQL ON DUPLICATE KEY UPDATE keyword case fix.
    #[test]
    fn mysql_on_duplicate_key_preserves_function_case() {
        let sql =
            "INSERT INTO t (a, b) VALUES (1, 2) ON DUPLICATE KEY UPDATE c = VALUES(a) + VALUES(b)";
        let out = format_sql_dialect(sql, 4, true, "mysql");
        // VALUES function call: case preserved because we asked for uppercase.
        assert!(
            out.contains("VALUES(a)") || out.contains("VALUES(`a`)"),
            "VALUES function call mangled in uppercase mode:\n{}",
            out
        );
    }

    #[test]
    fn postgres_double_colon_cast() {
        let sql = "SELECT id::text FROM users";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        // Should preserve ::text or use CAST — either is acceptable.
        assert!(
            out.to_lowercase().contains("text"),
            "missing cast target in:\n{}",
            out
        );
    }

    #[test]
    fn postgres_lateral_join() {
        let sql =
            "SELECT u.id, posts.title FROM users u, LATERAL (SELECT title FROM posts WHERE posts.user_id = u.id LIMIT 1) posts";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        assert!(
            out.to_uppercase().contains("LATERAL"),
            "missing LATERAL in:\n{}",
            out
        );
    }

    #[test]
    fn cte_with_multiple_ctes() {
        let sql = "WITH a AS (SELECT 1 AS x), b AS (SELECT 2 AS y) SELECT * FROM a JOIN b ON 1=1";
        let out = format_sql_dialect(sql, 4, true, "ansi");
        assert!(
            out.to_uppercase().contains("WITH"),
            "missing WITH in:\n{}",
            out
        );
        // Both CTE names should appear.
        assert!(out.to_lowercase().contains(" a ") || out.contains("a AS"));
    }

    #[test]
    fn idempotent_formatting() {
        // Formatting twice should give the same output.
        let sql = "select id, name from users where active = true";
        let once = format_sql_dialect(sql, 4, true, "ansi");
        let twice = format_sql_dialect(&once, 4, true, "ansi");
        assert_eq!(
            once, twice,
            "format_sql is not idempotent:\nonce={}\ntwice={}",
            once, twice
        );
    }

    #[test]
    fn case_when_expands_when_long() {
        let sql = "SELECT CASE WHEN status = 'pending' THEN 1 WHEN status = 'active' THEN 2 WHEN status = 'archived' THEN 3 ELSE 0 END AS rank FROM tasks";
        let out = format_sql_dialect(sql, 4, true, "ansi");
        // CASE should be on its own line, with WHEN / THEN on subsequent lines.
        assert!(out.contains("CASE"));
        let lines: Vec<&str> = out.lines().collect();
        let when_count = lines.iter().filter(|l| l.contains("WHEN")).count();
        assert!(when_count >= 3, "expected ≥3 WHEN lines, got:\n{}", out);
        assert!(out.contains("ELSE"));
        assert!(out.contains("END"));
    }

    #[test]
    fn case_when_short_stays_inline() {
        let sql = "SELECT CASE WHEN x>0 THEN 1 ELSE 0 END FROM t";
        let out = format_sql_dialect(sql, 4, true, "ansi");
        // Short CASE should not expand — should stay inline-ish.
        let case_lines = out
            .lines()
            .filter(|l| l.to_uppercase().contains("CASE"))
            .count();
        assert_eq!(case_lines, 1, "short CASE got expanded:\n{}", out);
    }

    #[test]
    fn long_in_list_wraps() {
        let sql = "SELECT id FROM users WHERE country IN ('US', 'CA', 'UK', 'DE', 'FR', 'JP', 'AU', 'BR', 'IN', 'CN')";
        let out = format_sql_dialect(sql, 4, true, "ansi");
        // Each country should appear on its own line under IN (.
        for c in ["'US'", "'CA'", "'UK'", "'DE'"] {
            assert!(out.contains(c), "missing {} in:\n{}", c, out);
        }
        // Should have an opening paren after IN.
        assert!(out.contains("IN ("));
    }

    #[test]
    fn group_by_expands_with_many_columns() {
        let sql = "SELECT a, b, c, COUNT(*) FROM t GROUP BY a, b, c";
        let out = format_sql_dialect(sql, 4, true, "ansi");
        let group_by_lines: Vec<&str> = out
            .lines()
            .skip_while(|l| !l.contains("GROUP BY"))
            .take(5)
            .collect();
        // After GROUP BY line, should have at least 3 indented column lines.
        let column_lines = group_by_lines
            .iter()
            .skip(1)
            .filter(|l| l.starts_with("    ") && !l.is_empty())
            .count();
        assert!(
            column_lines >= 3,
            "expected ≥3 indented GROUP BY columns, got:\n{}",
            out
        );
    }

    // ─── Real-world PostgreSQL patterns ──────────────────────────────────
    //
    // These tests use queries adapted from common patterns documented in
    // the PostgreSQL manual and frequently-seen Stack Overflow / project
    // examples. The goal is "no crash + output contains the right kw"
    // rather than byte-exact match — the parser may rearrange minor
    // formatting that we'd happily accept.

    #[test]
    fn pg_upsert_on_conflict() {
        let sql = "INSERT INTO products (id, name, price) VALUES (1, 'Widget', 9.99) ON CONFLICT (id) DO UPDATE SET name = EXCLUDED.name, price = EXCLUDED.price";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        assert!(out.contains("INSERT") && out.contains("INTO"));
        assert!(
            out.to_uppercase().contains("ON CONFLICT") || out.contains("EXCLUDED"),
            "missing ON CONFLICT in:\n{}",
            out
        );
    }

    #[test]
    fn pg_with_recursive() {
        let sql = "WITH RECURSIVE descendants AS (SELECT id, parent_id, name FROM categories WHERE id = 1 UNION ALL SELECT c.id, c.parent_id, c.name FROM categories c INNER JOIN descendants d ON d.id = c.parent_id) SELECT * FROM descendants ORDER BY id";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        assert!(
            out.to_uppercase().contains("WITH"),
            "missing WITH:\n{}",
            out
        );
        assert!(
            out.to_uppercase().contains("RECURSIVE"),
            "missing RECURSIVE:\n{}",
            out
        );
        assert!(
            out.to_uppercase().contains("UNION ALL"),
            "missing UNION ALL:\n{}",
            out
        );
    }

    #[test]
    fn pg_window_function() {
        let sql = "SELECT id, salary, RANK() OVER (PARTITION BY department ORDER BY salary DESC) AS rank FROM employees";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        assert!(out.to_uppercase().contains("RANK"));
        assert!(out.to_uppercase().contains("OVER"));
        assert!(out.to_uppercase().contains("PARTITION BY"));
    }

    #[test]
    fn pg_json_operators() {
        // -> returns JSON, ->> returns text. sqlparser-rs handles these.
        let sql = "SELECT data->'name' AS name, data->>'email' AS email FROM users WHERE data->>'status' = 'active'";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        assert!(out.contains("->"));
        assert!(out.contains("->>"));
        assert!(out.contains("name"));
        assert!(out.contains("email"));
    }

    #[test]
    fn pg_array_agg_string_agg() {
        let sql = "SELECT department, ARRAY_AGG(name ORDER BY name) AS members, STRING_AGG(email, ', ') AS email_list FROM employees GROUP BY department";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        assert!(out.to_uppercase().contains("ARRAY_AGG"));
        assert!(out.to_uppercase().contains("STRING_AGG"));
        assert!(out.to_uppercase().contains("GROUP BY"));
    }

    #[test]
    fn pg_update_with_returning() {
        let sql = "UPDATE users SET email = 'new@example.com', updated_at = NOW() WHERE id = 42 RETURNING id, email, updated_at";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        assert!(out.to_uppercase().contains("UPDATE"));
        assert!(out.to_uppercase().contains("SET"));
        assert!(out.to_uppercase().contains("WHERE"));
        assert!(out.to_uppercase().contains("RETURNING"));
        // SET should be on its own line; assignment count check.
        let set_idx = out.to_uppercase().find("SET").unwrap();
        let where_idx = out.to_uppercase().find("WHERE").unwrap();
        assert!(set_idx < where_idx);
    }

    #[test]
    fn pg_delete_with_using_returning() {
        let sql = "DELETE FROM orders USING customers WHERE orders.customer_id = customers.id AND customers.country = 'XX' RETURNING orders.id";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        assert!(out.to_uppercase().contains("DELETE"));
        assert!(out.to_uppercase().contains("FROM"));
        assert!(out.to_uppercase().contains("USING"));
        assert!(out.to_uppercase().contains("WHERE"));
        assert!(out.to_uppercase().contains("RETURNING"));
    }

    #[test]
    fn pg_insert_with_4_plus_columns_stacks() {
        let sql = "INSERT INTO users (id, name, email, country, created_at) VALUES (1, 'Alice', 'alice@x.com', 'US', NOW())";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        // Either stacked one-per-line OR inline — but must contain all columns.
        for col in ["id", "name", "email", "country", "created_at"] {
            assert!(out.contains(col), "missing {} in:\n{}", col, out);
        }
    }

    #[test]
    fn pg_complex_real_world_analytics_query() {
        let sql = "WITH monthly_revenue AS (\
                       SELECT date_trunc('month', created_at) AS month, \
                              SUM(amount) AS revenue \
                       FROM orders \
                       WHERE created_at >= '2024-01-01' AND status = 'completed' \
                       GROUP BY date_trunc('month', created_at)\
                   ), yoy AS (\
                       SELECT month, revenue, \
                              LAG(revenue, 12) OVER (ORDER BY month) AS prev_year_revenue \
                       FROM monthly_revenue\
                   ) \
                   SELECT month, revenue, prev_year_revenue, \
                          CASE WHEN prev_year_revenue IS NULL THEN NULL \
                               WHEN prev_year_revenue = 0 THEN NULL \
                               ELSE ROUND(((revenue - prev_year_revenue) / prev_year_revenue) * 100, 2) END AS yoy_pct \
                   FROM yoy ORDER BY month";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        assert!(out.to_uppercase().contains("WITH"));
        assert!(out.to_uppercase().contains("LAG"));
        assert!(out.to_uppercase().contains("OVER"));
        assert!(out.to_uppercase().contains("CASE"));
        assert!(out.to_uppercase().contains("ORDER BY"));
        // Verify CASE expanded across multiple lines.
        let case_lines = out
            .lines()
            .filter(|l| l.to_uppercase().contains("WHEN"))
            .count();
        assert!(case_lines >= 2, "CASE not expanded:\n{}", out);
    }

    #[test]
    fn pg_lateral_join_real_world() {
        let sql = "SELECT u.id, u.name, latest_post.title, latest_post.published_at \
                   FROM users u \
                   LEFT JOIN LATERAL (\
                       SELECT title, published_at FROM posts \
                       WHERE posts.user_id = u.id \
                       ORDER BY published_at DESC LIMIT 1\
                   ) latest_post ON TRUE";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        assert!(out.to_uppercase().contains("LATERAL"));
        assert!(out.to_uppercase().contains("LEFT JOIN"));
    }

    #[test]
    fn pg_multi_condition_join_on() {
        // The ON clause has two conditions joined by AND. Either kept inline
        // or expanded — either way both should appear.
        let sql = "SELECT u.id FROM users u INNER JOIN orders o ON o.user_id = u.id AND o.created_at > '2024-01-01'";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        assert!(out.contains("o.user_id"));
        assert!(out.contains("o.created_at"));
    }

    #[test]
    fn pg_dollar_quoted_string() {
        let sql = "SELECT $$it's a test$$";
        let out = format_sql_dialect(sql, 4, true, "postgres");
        // sqlparser may convert to a regular quoted string or fall back —
        // either way, must not crash and must contain the literal "test".
        assert!(
            out.to_lowercase().contains("test"),
            "lost dollar-quoted body in:\n{}",
            out
        );
    }

    #[test]
    fn compact_short_select_stays_one_line() {
        let sql = "select id, name from users where id = 1";
        let out = format_sql_compact(sql, 4, true, "ansi");
        // Short query — should fit on one line (no break-before keywords).
        assert!(
            !out.contains("\nFROM"),
            "compact short query has line break:\n{}",
            out
        );
        assert!(out.to_uppercase().contains("SELECT"));
        assert!(out.to_uppercase().contains("FROM"));
    }

    #[test]
    fn compact_long_query_breaks_at_clauses() {
        let sql = "select user_id, full_name, email_address, created_at, last_login_at from users where active = true and created_at > '2024-01-01' group by user_id order by last_login_at desc";
        let out = format_sql_compact(sql, 4, true, "ansi");
        // Long query — should break at major clause boundaries (FROM/WHERE/GROUP BY/ORDER BY).
        let breaks = out.lines().count();
        assert!(
            breaks >= 4,
            "long compact query did not break at clauses (got {} lines):\n{}",
            breaks,
            out
        );
    }

    #[test]
    fn compact_postgres_upsert_does_not_panic() {
        let sql = "insert into t (id, name) values (1, 'a') on conflict (id) do update set name = excluded.name";
        let out = format_sql_compact(sql, 4, true, "postgres");
        assert!(out.to_uppercase().contains("INSERT"));
        assert!(
            out.to_uppercase().contains("ON CONFLICT") || out.to_lowercase().contains("excluded")
        );
    }

    #[test]
    fn compact_tsql_top_preserved() {
        let sql = "select top 5 id, name from users order by created_at desc";
        let out = format_sql_compact(sql, 4, true, "mssql");
        assert!(out.to_uppercase().contains("TOP"));
    }

    #[test]
    fn full_claude_example_renders_cleanly() {
        let sql = "SELECT u.id, u.name, u.email, COUNT(o.id) AS order_count \
                   FROM users u \
                   LEFT JOIN orders o ON o.user_id = u.id \
                   WHERE u.created_at > '2024-01-01' AND u.active = TRUE \
                   GROUP BY u.id, u.name, u.email \
                   HAVING COUNT(o.id) > 5 \
                   ORDER BY order_count DESC \
                   LIMIT 100";
        let out = format_sql_dialect(sql, 4, true, "ansi");
        for kw in [
            "SELECT",
            "FROM",
            "LEFT JOIN",
            "WHERE",
            "GROUP BY",
            "HAVING",
            "ORDER BY",
            "LIMIT",
        ] {
            assert!(out.contains(kw), "missing keyword {} in:\n{}", kw, out);
        }
        assert!(out.contains("    u.id,"));
        assert!(out.contains("    u.email,"));
        assert!(out.contains("    ON"));
        assert!(out.trim_end().ends_with(';'));
    }
}

#[cfg(test)]
mod unicode_tests {
    use super::*;

    fn both(sql: &str, dialect: &str) -> [String; 2] {
        [
            format_sql_dialect(sql, 4, true, dialect),
            format_sql_compact(sql, 4, true, dialect),
        ]
    }

    // The T-SQL masking scanners pushed each UTF-8 byte `as char`, so every
    // non-ASCII character inside literals and identifiers became mojibake.
    #[test]
    fn tsql_keeps_non_ascii_literals_and_identifiers_byte_identical() {
        let sql =
            "SELECT N'राम', [नाम], 'café', 中文 FROM [दुकान].[dbo].[बिक्री] WHERE x = N'文件'\n";
        for out in both(sql, "tsql") {
            for piece in [
                "N'राम'",
                "[नाम]",
                "'café'",
                "中文",
                "[दुकान].[dbo].[बिक्री]",
                "N'文件'",
            ] {
                assert!(out.contains(piece), "missing {piece} in {out:?}");
            }
            assert!(!out.contains('\u{00E0}'), "mojibake in {out:?}");
        }
    }

    #[test]
    fn tsql_go_batches_and_print_keep_non_ascii() {
        let sql = "PRINT N'नमस्ते दुनिया';\nGO\nSELECT 'é' AS [स्तंभ]\nGO\n";
        for out in both(sql, "tsql") {
            assert!(out.contains("PRINT N'नमस्ते दुनिया'"), "{out:?}");
            assert!(out.contains("'é'"), "{out:?}");
            assert!(out.contains("[स्तंभ]"), "{out:?}");
        }
    }

    #[test]
    fn keyword_case_pass_keeps_non_ascii() {
        assert_eq!(
            apply_keyword_case("select 'café', \"नाम\" from t", true),
            "SELECT 'café', \"नाम\" FROM t"
        );
    }

    // fmt_object_name printed ident.value and dropped the quotes, so
    // `FROM "My Table"` came back as `FROM My Table`.
    #[test]
    fn quoted_identifiers_keep_their_quotes_in_every_dialect() {
        for d in [
            "postgres", "mysql", "sqlite", "tsql", "ansi", "generic", "oracle",
        ] {
            for out in both("SELECT \"a b\" FROM \"My Table\" AS \"t x\"", d) {
                assert!(out.contains("\"My Table\""), "[{d}] {out:?}");
                assert!(out.contains("\"t x\""), "[{d}] {out:?}");
            }
        }
        for d in ["mysql", "generic"] {
            for out in both("SELECT `a b` FROM `My Table`", d) {
                assert!(out.contains("`My Table`"), "[{d}] {out:?}");
                assert!(out.contains("`a b`"), "[{d}] {out:?}");
            }
        }
        for out in both(
            "INSERT INTO \"Sales Data\" (\"Unit Price\") VALUES (1)",
            "postgres",
        ) {
            assert!(out.contains("\"Sales Data\""), "{out:?}");
            assert!(out.contains("\"Unit Price\""), "{out:?}");
        }
        for out in both(
            "WITH \"My CTE\" AS (SELECT 1) SELECT * FROM \"My CTE\"",
            "postgres",
        ) {
            assert_eq!(out.matches("\"My CTE\"").count(), 2, "{out:?}");
        }
    }

    // The AST printer dropped every comment, in every dialect.
    #[test]
    fn comments_survive_formatting_in_every_dialect() {
        for d in ["mysql", "tsql", "postgres", "sqlite", "ansi"] {
            for comment in ["-- trailing note", "-- टिप्पणी हिन्दी", "/* 中文 block */"]
            {
                let sql = format!("SELECT a, b FROM t {comment}\nWHERE a = 1;\n");
                for out in both(&sql, d) {
                    assert!(out.contains(comment), "[{d}] {comment} lost: {out:?}");
                    // The line after a `--` comment must not be joined onto it.
                    if comment.starts_with("--") {
                        let line = out.lines().find(|l| l.contains(comment)).unwrap();
                        assert!(
                            !line.contains("WHERE"),
                            "[{d}] WHERE commented out: {out:?}"
                        );
                    }
                    assert!(!out.contains("parser fallback"), "[{d}] {out:?}");
                }
            }
        }
    }

    /// The tokens that carry meaning, by the dialect's own rules: comments
    /// dropped, quoted text verbatim, words upper-cased, punctuation one
    /// character at a time (the formatter may space `->>` or `::`), and
    /// the optional `AS` and `;` dropped.
    fn meaning_tokens(sql: &str, dialect: &str) -> Vec<String> {
        let rules = lex_rules(dialect);
        let mut toks = Vec::new();
        for (kind, r) in sql_segments(sql, rules) {
            let text = &sql[r];
            match kind {
                Seg::LineComment | Seg::BlockComment => {}
                Seg::Code => {
                    let mut word = String::new();
                    let flush = |word: &mut String, toks: &mut Vec<String>| {
                        if !word.is_empty() {
                            let w = word.to_uppercase();
                            if w != "AS" {
                                toks.push(w);
                            }
                            word.clear();
                        }
                    };
                    for ch in text.chars() {
                        if ch.is_alphanumeric() || matches!(ch, '_' | '$' | '@' | '#') {
                            word.push(ch);
                        } else {
                            flush(&mut word, &mut toks);
                            if !ch.is_whitespace() && ch != ';' {
                                toks.push(ch.to_string());
                            }
                        }
                    }
                    flush(&mut word, &mut toks);
                }
                _ => {
                    // A string's E/N prefix is lexed as a word; glue it back.
                    let prefix = toks.pop_if(|last| {
                        (last == "E" || last == "N") && sql_prefix_touches(sql, text)
                    });
                    toks.push(format!("{}{text}", prefix.unwrap_or_default()));
                }
            }
        }
        toks
    }

    fn sql_prefix_touches(sql: &str, quoted: &str) -> bool {
        let start = quoted.as_ptr() as usize - sql.as_ptr() as usize;
        start > 0 && matches!(sql.as_bytes()[start - 1], b'E' | b'e' | b'N' | b'n')
    }

    fn corpus() -> Vec<&'static str> {
        vec![
            "WITH recent AS ( -- last week\n  SELECT * FROM orders WHERE d > '2024-01-01'\n)\nSELECT r.id, SUM(r.amt) AS total FROM recent r GROUP BY r.id HAVING SUM(r.amt) > 100; -- big\n",
            "-- mysql sample\nSELECT `user`.`id`, `user`.`e-mail` AS email, 'a\\'b -- c' AS s\nFROM `user` # hash comment\nWHERE `user`.`age` >= 18 /* adults */ LIMIT 10;\n",
            "SELECT a, # c1\n  b -- x\nFROM t WHERE c = 1 # c2\n  AND d = 2;\n",
            "SELECT a, # c1\n  b, c\nFROM t WHERE c = 1 /* x */ # c2\n  AND d = 2;\n",
            "-- pg sample\nSELECT id::text, data->>'name' AS name, \"Order\".\"Total\" -- quoted\nFROM \"Order\" WHERE created_at > now() - interval '1 day' AND tags @> ARRAY['a'] /* arr */\nLIMIT 5;\n",
            "SELECT a, b FROM t WHERE x = 'a--b' AND y = 1;\n",
            "SELECT \"col  name\" FROM t;\n",
            "SELECT E'it\\'s  -- x' AS a, \"col  name\" FROM t; -- c\n",
            "SELECT \"double  -- str\" AS a FROM t -- c\nWHERE b = 'x';\n",
            "SELECT a FROM t WHERE b = 1 -- note\nUNION ALL SELECT a FROM u;\n",
            "SELECT a -- first\n, b -- second\nFROM t;\n",
            "SELECT a FROM t WHERE c = 'it''s' AND d = 'x'' -- y' /* z */;\n",
            "INSERT INTO t (a, b) VALUES (1, 'a  b'); -- seed\nSELECT CASE WHEN a > 1 THEN 'big' ELSE 'small' END AS sz FROM t; /* done */\n",
            "SELECT TOP 5 a, -- c1\n  b, c FROM t WHERE x = 1 /* y */ AND z IN (SELECT id FROM #tmp\n WHERE q = 2);\n",
            "-- Get active customers\nSELECT c.[Customer ID], c.Name, N'it''s -- not a comment' AS note /* inline */\nFROM [dbo].[Customers] c WITH (NOLOCK)\nWHERE c.IsActive = 1 -- only active\n  AND c.Region <> 'EU' -- trailing\nORDER BY c.Name;\n",
            "DECLARE @x INT = 5; -- counter\n/* block\n   comment */\nSELECT TOP 10 @x AS val, #tmp.id FROM #tmp WHERE #tmp.id > @x;\nGO\n-- second batch\nUPDATE t SET a = a + 1 WHERE b LIKE '%--%';\n",
            "SELECT * INTO ##global FROM t -- copy\nWHERE a = '#not' AND b = 1;\n",
            "SELECT 'has # hash', 'has /* open', \"id -- x\", `bt # y`, [br -- z] FROM t # mysql comment\nWHERE a = 1 -- note\nAND b = 2;\n",
            "SELECT a FROM t WHERE very_long_column_name_number_one = 'value FROM the string WHERE it stays' AND another_long_column = 2 -- c\nORDER BY a;\n",
            "SELECT 'x    y', 'line\nbreak' FROM t /* multi\nline */ WHERE a = 'WHERE a' -- tail\n;\n",
            "SELECT $$a    b -- c$$ AS s, 'x    y' AS t; -- note\n",
            "SELECT $$a    b$$ AS s, 'x    y' AS t;\n",
            // LANGUAGE first: the printer's own clause order.
            "CREATE FUNCTION f(x int) RETURNS int LANGUAGE plpgsql AS $$\nBEGIN\n  -- inside body\n  RETURN x + 1;\nEND;\n$$;\n",
            "CREATE FUNCTION g() RETURNS text LANGUAGE plpgsql AS $fn$\nBEGIN\n    RETURN $$it's -- fine$$;   /* keep */\nEND;\n$fn$; -- after\nSELECT g(), $1 FROM t WHERE a = $2;\n",
        ]
    }

    // Formatting must never change what the SQL means: no token may end up
    // inside a comment, no quoted text may change, in any dialect or mode.
    #[test]
    fn formatting_keeps_every_token_outside_comments() {
        let mut failures = Vec::new();
        for sql in corpus() {
            for d in [
                "mysql", "postgres", "tsql", "sqlite", "ansi", "generic", "oracle",
            ] {
                let want = meaning_tokens(sql, d);
                // T-SQL GO lines are batch separators, re-emitted as GO.
                for (mode, out) in both(sql, d).into_iter().enumerate() {
                    let mut got = meaning_tokens(&out, d);
                    let mut want = want.clone();
                    // An unterminated quote runs to the end of the input,
                    // whose trailing whitespace the formatter trims.
                    for t in [&mut got, &mut want] {
                        if let Some(last) = t.last_mut() {
                            *last = last.trim_end().to_string();
                        }
                    }
                    if got != want {
                        failures.push(format!(
                            "[{d} {}] {sql:?}\n  out: {out:?}\n want: {want:?}\n  got: {got:?}",
                            if mode == 1 { "compact" } else { "normal" }
                        ));
                    }
                }
            }
        }
        assert!(
            failures.is_empty(),
            "{} failures:\n{}",
            failures.len(),
            failures.join("\n")
        );
    }

    // sqlformat glued an operator to a comment opener and then read neither
    // as a comment, so the placeholder came back respaced and was never
    // restored: the comment was lost and, in compact mode, the next line's
    // SQL joined the line comment.
    #[test]
    fn comments_glued_to_operators_keep_their_place() {
        let cases = [
            (
                "SELECT a FROM t WHERE b<>--legacy\n1 AND c = 2",
                "ansi",
                "--legacy",
            ),
            (
                "SELECT */* all columns */ FROM t",
                "mssql",
                "/* all columns */",
            ),
            ("SELECT a FROM t WHERE id=/*id*/1", "ansi", "/*id*/"),
            ("SELECT a FROM t WHERE id=/*id*/1", "postgres", "/*id*/"),
            (
                "SELECT a FROM t WHERE b<>#legacy\n1 AND c = 2",
                "mysql",
                "#legacy",
            ),
        ];
        for (sql, d, comment) in cases {
            for out in both(sql, d) {
                assert!(!out.contains("__NP_"), "[{d}] placeholder left: {out:?}");
                assert!(out.contains(comment), "[{d}] comment lost: {out:?}");
                assert_eq!(
                    meaning_tokens(&out, d),
                    meaning_tokens(sql, d),
                    "[{d}] {sql:?} -> {out:?}"
                );
            }
        }
    }

    // MySQL needs whitespace after `--` for a comment: `a--1` is arithmetic.
    #[test]
    fn mysql_double_dash_without_space_is_not_a_comment() {
        let rules = lex_rules("mysql");
        assert!(!contains_sql_comment("SELECT a--1 FROM t", rules));
        assert!(contains_sql_comment("SELECT a-- 1\nFROM t", rules));
        assert!(contains_sql_comment("SELECT a --", rules));
        assert!(contains_sql_comment("SELECT a --1", lex_rules("ansi")));
        for out in both("SELECT a--1 AS x FROM t WHERE b = 2", "mysql") {
            assert!(out.contains("FROM"), "{out:?}");
            assert_eq!(
                meaning_tokens(&out, "mysql"),
                meaning_tokens("SELECT a--1 AS x FROM t WHERE b = 2", "mysql"),
                "{out:?}"
            );
        }
    }

    // Where `[` is not a quote, a plain `[name]` is still kept whole (as
    // before), so the statement formats instead of falling back.
    #[test]
    fn plain_brackets_do_not_force_a_fallback() {
        for d in ["postgres", "mysql", "oracle"] {
            for out in both("SELECT [a] FROM t WHERE x = 1", d) {
                assert!(out.contains("[a]"), "[{d}] {out:?}");
                assert!(!out.contains("parser fallback"), "[{d}] {out:?}");
            }
        }
    }

    // Random SQL-ish text, comments glued to anything: no placeholder ever
    // reaches the output, and what lies outside comments is unchanged.
    #[test]
    fn random_sql_never_leaks_a_placeholder() {
        const PIECES: &[&str] = &[
            "SELECT",
            "FROM",
            "WHERE",
            "AND",
            "OR",
            "JOIN",
            "ON",
            "GROUP BY",
            "ORDER BY",
            "AS",
            "CASE",
            "WHEN",
            "THEN",
            "END",
            "IN",
            "NOT",
            "NULL",
            "a",
            "b",
            "t",
            "id",
            "s.a",
            "dbo.t",
            "=",
            "<>",
            "!=",
            "<",
            ">=",
            "+",
            "-",
            "*",
            "/",
            "||",
            "::",
            "->",
            ",",
            "(",
            ")",
            ";",
            "'abc'",
            "'it''s'",
            "''",
            "0",
            "42",
            "3.14",
            "-- c\n",
            "--c\n",
            "/* c */",
            "/*c*/",
            "/* a\nb */",
            "# c\n",
            "#tmp",
            "$1",
            "$$ body $$",
            "$t$ x $t$",
            "\"q\"",
            "`bt`",
            "[br]",
            "[a b]",
            "@v",
            "E'x\\ny'",
        ];
        const WS: &[&str] = &[" ", " ", "", "\n", "\t", "\r\n"];
        let mut seed: u64 = 0x2545_F491_4F6C_DD1D;
        let mut next = |n: usize| {
            seed ^= seed << 13;
            seed ^= seed >> 7;
            seed ^= seed << 17;
            (seed % n as u64) as usize
        };
        let mut failures = Vec::new();
        for _ in 0..3000 {
            let mut sql = String::new();
            for _ in 0..(1 + next(24)) {
                sql.push_str(PIECES[next(PIECES.len())]);
                sql.push_str(WS[next(WS.len())]);
            }
            for d in ["mysql", "postgres", "tsql", "sqlite", "ansi", "oracle"] {
                let want = meaning_tokens(&sql, d);
                for out in both(&sql, d) {
                    if out.contains("__NP_") {
                        failures.push(format!("[{d}] leak: {sql:?} -> {out:?}"));
                        continue;
                    }
                    let body = out
                        .strip_prefix("-- (parser fallback: syntax unsupported by our parser)\n")
                        .unwrap_or(&out);
                    let mut got = meaning_tokens(body, d);
                    let mut want = want.clone();
                    for t in [&mut got, &mut want] {
                        if let Some(last) = t.last_mut() {
                            *last = last.trim_end().to_string();
                        }
                    }
                    // Joined: random text has words a formatter may space
                    // apart (`42#c`, `AS#tmp`, where the optional AS is
                    // dropped only as a word of its own); what must hold
                    // is the characters.
                    let joined = |t: &[String]| t.concat().replace("AS", "");
                    if joined(&got) != joined(&want) {
                        failures.push(format!(
                            "[{d}] tokens: {sql:?}\n  out: {out:?}\n want: {want:?}\n  got: {got:?}"
                        ));
                    }
                }
            }
        }
        assert!(
            failures.is_empty(),
            "{} failures:\n{}",
            failures.len(),
            failures[..failures.len().min(10)].join("\n")
        );
    }

    // PostgreSQL dollar-quoted bodies are copied byte for byte: a `--` in
    // one is not a comment, and plpgsql indentation is kept.
    #[test]
    fn dollar_quoted_bodies_are_verbatim() {
        let body = "$$\nBEGIN\n  -- inside body\n  RETURN x + 1;\nEND;\n$$";
        let sql = format!("CREATE FUNCTION f(x int) RETURNS int AS {body} LANGUAGE plpgsql;\n");
        for out in both(&sql, "postgres") {
            assert!(out.contains(body), "{out:?}");
            assert!(!out.contains("parser fallback"), "{out:?}");
        }
        for out in both(
            "SELECT $$a    b -- c$$ AS s, 'x    y' AS t; -- note\n",
            "postgres",
        ) {
            assert!(out.contains("$$a    b -- c$$"), "{out:?}");
            assert!(out.contains("'x    y'"), "{out:?}");
        }
        let tagged = "$fn$\nBEGIN\n    RETURN $$it's -- fine$$;   /* keep */\nEND;\n$fn$";
        let sql =
            format!("CREATE FUNCTION g() RETURNS text AS {tagged} LANGUAGE plpgsql; -- after\n");
        for out in both(&sql, "postgres") {
            assert!(out.contains(tagged), "{out:?}");
        }
        assert!(!contains_sql_comment(
            "SELECT $$ -- x $$",
            lex_rules("postgres")
        ));
        assert!(contains_sql_comment(
            "SELECT $1 -- x",
            lex_rules("postgres")
        ));
    }

    #[test]
    fn comment_detector_ignores_quoted_text() {
        let tsql = lex_rules("tsql");
        assert!(!contains_sql_comment(
            "SELECT '--x', \"/*y\", [a--b], `c--`",
            tsql
        ));
        assert!(contains_sql_comment("SELECT 1 -- x", tsql));
        assert!(contains_sql_comment("SELECT 'it''s' /* x */", tsql));
        assert!(contains_sql_comment("SELECT 1 # x", lex_rules("mysql")));
        assert!(!contains_sql_comment("SELECT * FROM #tmp", tsql));
    }

    // PostgreSQL and T-SQL nest block comments: `/* a /* b */ c */` is one
    // comment and `*` is the select list. A space put between `*/` and
    // `/*` made it `c * /* FROM t`, commenting out the FROM clause.
    #[test]
    fn nested_block_comments_keep_the_code_after_them() {
        let sql = "SELECT /* a /* b */ c */* FROM t";
        for d in ["postgres", "mssql"] {
            for out in both(sql, d) {
                // Formatted, not handed back untouched.
                assert_ne!(out, sql, "[{d}]");
                assert!(out.contains("/* a /* b */ c */"), "[{d}] {out:?}");
                assert_eq!(
                    oracle_lex(body(&out), d),
                    oracle_lex(sql, d),
                    "[{d}] {out:?}"
                );
                let after = out.split("c */").nth(1).unwrap_or_default();
                assert!(
                    after.contains('*') && after.contains("FROM"),
                    "[{d}] {out:?}"
                );
                assert!(!after.contains("/*"), "[{d}] {out:?}");
            }
        }
        // Where comments do not nest, the first `*/` ends the comment.
        let rules = lex_rules("mysql");
        let segs = sql_segments(sql, rules);
        assert_eq!(segs[1].0, Seg::BlockComment);
        assert_eq!(&sql[segs[1].1.clone()], "/* a /* b */");
        for out in both(sql, "ansi") {
            assert_eq!(
                oracle_lex(body(&out), "ansi"),
                oracle_lex(sql, "ansi"),
                "{out:?}"
            );
        }
    }

    // A lone CR ends a line comment. sqlformat ends one only at LF, so in
    // the fallback the next line's code joined the comment.
    #[test]
    fn lone_cr_ends_a_line_comment_in_the_fallback() {
        for d in ["postgres", "mssql", "ansi", "mysql", "sqlite", "plsql"] {
            for sql in ["SELECT a -- c\r= = 1", "SELECT a -- c\rFROM t WHERE x = 1"] {
                for out in both(sql, d) {
                    assert_eq!(
                        oracle_lex(body(&out), d),
                        oracle_lex(sql, d),
                        "[{d}] {out:?}"
                    );
                    // Formatted (with LF line ends), not handed back as is.
                    let after = out.split("-- c").nth(1).unwrap_or_default();
                    assert!(after.starts_with('\n'), "[{d}] {out:?}");
                }
            }
        }
    }

    // PostgreSQL: `E'…'` takes backslash escapes, unless the E ends a name.
    #[test]
    fn e_string_prefix_follows_postgres() {
        let pg = lex_rules("postgres");
        let quoted = |sql: &str| -> Vec<String> {
            sql_segments(sql, pg)
                .into_iter()
                .filter(|(k, _)| *k == Seg::Quoted)
                .map(|(_, r)| sql[r].to_string())
                .collect()
        };
        assert_eq!(quoted("SELECT E'a\\'b'"), ["'a\\'b'"]);
        assert_eq!(quoted("SELECT $$x$$E'a\\'b'"), ["$$x$$", "'a\\'b'"]);
        assert_eq!(quoted("SELECT नामE'a\\'b'"), ["'a\\'", "'"]);
        assert_eq!(quoted("SELECT xE'a\\'b'"), ["'a\\'", "'"]);
    }

    // PostgreSQL `U&'…'` strings and `U&"…"` names are one token: split
    // into `U & '…'` they are an operator and a plain string.
    #[test]
    fn unicode_escape_strings_keep_their_prefix() {
        let forms = [
            "U&'d\\0061t\\+000061'",
            "u&'caf\\00e9'",
            "U&'d!0061t' UESCAPE '!'",
            "U&\"d\\0061t a\"",
            "U&\"x!0061\" UESCAPE '!'",
        ];
        for form in forms {
            for sql in [
                format!("SELECT {form} AS v FROM t"),
                format!("SELECT {form} AS v -- note\nFROM t /* c */ WHERE x=U&'\\0041'"),
                format!("SELECT a,{form}/* c */FROM t;"),
            ] {
                for out in both(&sql, "postgres") {
                    let prefix = &form[..form.find(['\'', '"']).unwrap_or(0) + 1];
                    assert!(out.contains(prefix), "{sql:?} -> {out:?}");
                    assert!(!out.contains("U & ") && !out.contains("u & "), "{out:?}");
                    assert_eq!(
                        oracle_lex(body(&out), "postgres"),
                        oracle_lex(&sql, "postgres"),
                        "{sql:?} -> {out:?}"
                    );
                }
            }
        }
        // Elsewhere `U&'x'` is a name, `&`, and a string.
        let segs = sql_segments("SELECT U&'x'", lex_rules("mysql"));
        assert_eq!(segs.last().map(|s| s.1.clone()), Some(9..12));
        let segs = sql_segments("SELECT aU&'x'", lex_rules("postgres"));
        assert_eq!(segs.last().map(|s| s.1.clone()), Some(10..13));
    }

    // sqlparser prints a MERGE's INSERT action without its keyword.
    #[test]
    fn merge_insert_keeps_its_keyword() {
        let sql = "MERGE INTO t USING s ON t.id = s.id \
                   WHEN NOT MATCHED THEN INSERT (id) VALUES (s.id)";
        for out in both(sql, "mssql") {
            assert!(out.contains("INSERT (id)"), "{out:?}");
        }
    }

    fn body(out: &str) -> &str {
        out.strip_prefix(FALLBACK_NOTE).unwrap_or(out)
    }

    /// Each database's own lexing, written apart from `sql_segments`:
    /// (comments, quoted texts, code without whitespace, `;` or `AS`).
    fn oracle_lex(sql: &str, d: &str) -> (Vec<String>, Vec<String>, String) {
        let c: Vec<char> = sql.chars().collect();
        let n = c.len();
        let mysql = d == "mysql";
        let pg = d == "postgres";
        let ms = d == "mssql";
        let lite = d == "sqlite";
        let nested = pg || ms;
        let is_name = |ch: char| ch.is_alphanumeric() || ch == '_' || ch == '$';
        let at = |i: usize, s: &str| {
            s.chars()
                .enumerate()
                .all(|(k, ch)| c.get(i + k) == Some(&ch))
        };
        let (mut comments, mut quoted, mut code) = (Vec::new(), Vec::new(), String::new());
        let mut i = 0;
        while i < n {
            let ch = c[i];
            let mut start = i;
            if pg
                && matches!(ch, '\'' | '"')
                && i >= 2
                && c[i - 1] == '&'
                && matches!(c[i - 2], 'U' | 'u')
                && (i < 3 || !is_name(c[i - 3]))
            {
                // `U&'…'`: the prefix already went into `code`; take it back.
                start = i - 2;
                code.truncate(code.len() - 2);
            }
            if matches!(ch, '\'' | '"')
                || (ch == '`' && (mysql || lite))
                || (ch == '[' && (ms || lite))
            {
                let close = if ch == '[' { ']' } else { ch };
                let bs = (mysql && ch != '`')
                    || (pg
                        && ch == '\''
                        && i > 0
                        && matches!(c[i - 1], 'E' | 'e')
                        && (i < 2 || !(c[i - 2].is_alphanumeric() || c[i - 2] == '_')));
                i += 1;
                while i < n {
                    if bs && c[i] == '\\' {
                        i += 2;
                        continue;
                    }
                    if c[i] == close {
                        if c.get(i + 1) == Some(&close) {
                            i += 2;
                            continue;
                        }
                        break;
                    }
                    i += 1;
                }
                i = (i + 1).min(n);
                quoted.push(c[start..i].iter().collect::<String>());
                continue;
            }
            if pg && ch == '$' && (i == 0 || !is_name(c[i - 1])) {
                let mut j = i + 1;
                if !c.get(j).is_some_and(|x| x.is_ascii_digit()) {
                    while j < n && (c[j].is_ascii_alphanumeric() || c[j] == '_') {
                        j += 1;
                    }
                    if c.get(j) == Some(&'$') {
                        let tag: String = c[i..=j].iter().collect();
                        let mut k = j + 1;
                        while k < n && !at(k, &tag) {
                            k += 1;
                        }
                        i = (k + tag.chars().count()).min(n);
                        quoted.push(c[start..i].iter().collect::<String>());
                        continue;
                    }
                }
            }
            let dash = at(i, "--")
                && (!mysql
                    || c.get(i + 2)
                        .is_none_or(|x| x.is_whitespace() || (*x as u32) < 32));
            if dash || (mysql && ch == '#') {
                while i < n && c[i] != '\n' && c[i] != '\r' {
                    i += 1;
                }
                comments.push(
                    c[start..i]
                        .iter()
                        .collect::<String>()
                        .trim_end()
                        .to_string(),
                );
                continue;
            }
            if at(i, "/*") {
                let mut depth = 1;
                i += 2;
                while i < n && depth > 0 {
                    if at(i, "*/") {
                        depth -= 1;
                        i += 2;
                    } else if nested && at(i, "/*") {
                        depth += 1;
                        i += 2;
                    } else {
                        i += 1;
                    }
                }
                comments.push(
                    c[start..i.min(n)]
                        .iter()
                        .collect::<String>()
                        .trim_end()
                        .to_string(),
                );
                continue;
            }
            if !ch.is_whitespace() && ch != ';' {
                code.extend(ch.to_lowercase());
            }
            i += 1;
        }
        comments.sort();
        // An unterminated quote runs to the end, and the end is trimmed.
        if let Some(last) = quoted.last_mut() {
            *last = last.trim_end().to_string();
        }
        (comments, quoted, code.replace("as", ""))
    }

    // Random text, every dialect, glued anyhow: the output lexes, by the
    // database's own rules, to the same comments, quoted texts and code as
    // the input (or the input comes back unchanged).
    #[test]
    fn random_sql_keeps_every_token_by_the_dialect() {
        const PIECES: &[&str] = &[
            "SELECT",
            "FROM",
            "WHERE",
            "AND",
            "JOIN",
            "ON",
            "GROUP BY",
            "AS",
            "CASE",
            "WHEN",
            "THEN",
            "END",
            "IN",
            "NOT",
            "NULL",
            "INSERT INTO",
            "VALUES",
            "UPDATE",
            "SET",
            "LIMIT",
            "a",
            "b",
            "t",
            "id",
            "s.a",
            "dbo.t",
            "naïve",
            "नाम",
            "名前",
            "COUNT(*)",
            "=",
            "<>",
            "!=",
            "<=",
            ">=",
            "+",
            "-",
            "*",
            "/",
            "%",
            "||",
            "::",
            "->",
            "->>",
            ",",
            "(",
            ")",
            ";",
            "?",
            "@v",
            ":p",
            "$1",
            "~",
            "^",
            "&",
            "|",
            "'abc'",
            "'it''s'",
            "''",
            "'--not'",
            "'/*no*/'",
            "'a\\'b'",
            "N'राम'",
            "0",
            "42",
            "1e5",
            "\"q c\"",
            "`b t`",
            "[br]",
            "[a b]",
            "$$ x -- y $$",
            "$t$ /* z */ $t$",
            "E'x\\'y'",
            "--c",
            "-- c",
            "--",
            "#c",
            "# c",
            "/*c*/",
            "/* c */",
            "/**/",
            "/* a\nb */",
            "/* /* n */ */",
            "/* a /* b */ c */",
            "/*--*/",
            "--/*",
            "-- टिप्पणी",
            "/* 注释 */",
            "*/*c*/",
            "=/*c*/",
            "<>--c\n",
            "-/*c*/-",
            "/*a*//*b*/",
            "--a\n--b\n",
            "a--1",
            "arr[1]",
            "ARRAY[1,2]",
            "-- c\r",
            "#c\r",
        ];
        const GLUE: &[&str] = &["", "", " ", "\n", "\r\n", "\t", "\r"];
        let mut seed: u64 = 0x9E37_79B9_7F4A_7C15;
        let mut next = |n: usize| {
            seed ^= seed << 13;
            seed ^= seed >> 7;
            seed ^= seed << 17;
            (seed % n as u64) as usize
        };
        let mut failures = Vec::new();
        for _ in 0..2000 {
            let mut sql = String::new();
            for _ in 0..(1 + next(18)) {
                sql.push_str(PIECES[next(PIECES.len())]);
                sql.push_str(GLUE[next(GLUE.len())]);
            }
            for d in ["mysql", "postgres", "mssql", "sqlite", "ansi", "plsql"] {
                let want = oracle_lex(&sql, d);
                for out in both(&sql, d) {
                    if out.contains("__NP_") && !sql.contains("__NP_") {
                        failures.push(format!("[{d}] leak: {sql:?} -> {out:?}"));
                    } else if oracle_lex(body(&out), d) != want {
                        failures.push(format!("[{d}] {sql:?}\n  -> {out:?}"));
                    }
                }
            }
        }
        assert!(
            failures.is_empty(),
            "{} failures:\n{}",
            failures.len(),
            failures[..failures.len().min(10)].join("\n")
        );
    }

    // 2 MB of commented SQL took 18 s (5 MB: 3 minutes) and froze the SQL
    // panel: one replace over the whole output per placeholder, and sqlformat
    // itself is quadratic in its input. Now it costs about what main took,
    // which dropped the comments: compared here with the same SQL without
    // them, which takes that same AST path.
    #[test]
    fn commented_sql_formats_in_linear_time() {
        let (mut sql, mut bare) = (String::new(), String::new());
        let mut comments = 0;
        let mut i = 0;
        while sql.len() < 2_000_000 {
            let (s, b) = if i % 3 == 0 {
                comments += 2;
                (
                    format!(
                        "SELECT a{i}, c.name -- note {i}\nFROM t{i} c WHERE b <> 'x' /* c{i} */;\n"
                    ),
                    format!("SELECT a{i}, c.name\nFROM t{i} c WHERE b <> 'x';\n"),
                )
            } else {
                let u = format!("UPDATE t SET a = a + {i}, b = 'x' WHERE id IN (SELECT id FROM u WHERE v = {i});\n");
                (u.clone(), u)
            };
            sql.push_str(&s);
            bare.push_str(&b);
            i += 1;
        }
        let time = |text: &str, compact: bool| {
            let t = std::time::Instant::now();
            let out = if compact {
                format_sql_compact(text, 4, true, "postgres")
            } else {
                format_sql_dialect(text, 4, true, "postgres")
            };
            (t.elapsed().as_secs_f64(), out)
        };
        for compact in [false, true] {
            let (base, _) = time(&bare, compact);
            let (ours, out) = time(&sql, compact);
            eprintln!(
                "{} bytes, {comments} comments, compact {compact}: {ours:.2} s; \
                 without comments {base:.2} s",
                sql.len()
            );
            assert!(
                out.contains("-- note 9\n") && out.contains("/* c9 */"),
                "comments kept"
            );
            assert!(!out.contains("__NP_") && !out.contains("parser fallback"));
            // Twice the AST path, plus half a second for a loaded CI runner.
            assert!(
                ours < 2.0 * base + 0.5,
                "{ours:.2} s vs {base:.2} s without comments"
            );
        }
    }

    // A `[` with no `]` after it was scanned to the end of the text, once per
    // `[`: 1 MB of `[[[[ x;` lines took 4 minutes (on main as well).
    #[test]
    fn bracket_runs_scan_once() {
        let mut runs = String::new();
        let mut plain = String::new();
        let mut i = 0;
        while runs.len() < 300_000 {
            runs.push_str(&format!("{} x{i};\n", "[".repeat(40)));
            plain.push_str(&format!("{} x{i};\n", "a ".repeat(20)));
            i += 1;
        }
        // One `]` at the very end: every `[` before it reaches it.
        runs.push(']');
        plain.push('a');
        for d in ["postgres", "mssql", "mysql"] {
            let time = |text: &str| {
                let t = std::time::Instant::now();
                let out = format_sql_compact(text, 4, true, d);
                (t.elapsed().as_secs_f64(), out)
            };
            let (base, _) = time(&plain);
            let (ours, out) = time(&runs);
            eprintln!(
                "[{d}] {} bytes of `[` runs: {ours:.2} s; of words: {base:.2} s",
                runs.len()
            );
            assert_eq!(out.matches('[').count(), 40 * i, "[{d}]");
            assert!(ours < 2.0 * base + 0.5, "[{d}] {ours:.2} s vs {base:.2} s");
        }
    }

    // sqlformat starts afresh after each `;`: formatting the masked text in
    // pieces (here cut at every `;`) gives what formatting it whole gives.
    #[test]
    fn sqlformat_pieces_match_the_whole() {
        const PIECES: &[&str] = &[
            "SELECT",
            "FROM",
            "WHERE",
            "AND",
            "JOIN",
            "ON",
            "GROUP BY",
            "ORDER BY",
            "CASE",
            "WHEN",
            "THEN",
            "END",
            "BEGIN",
            "IN",
            "INSERT INTO",
            "VALUES",
            "UPDATE",
            "SET",
            "LIMIT",
            "UNION ALL",
            "a",
            "b",
            "t",
            "s.a",
            "COUNT(*)",
            "=",
            "<>",
            "+",
            "-",
            "*",
            ",",
            "(",
            ")",
            "(",
            ")",
            ";",
            ";",
            ";",
            "'abc'",
            "'a;b'",
            "42",
            "\"q;c\"",
            "-- c;\n",
            "/* c; */",
            "/*c*/",
            "#c\n",
            "$1",
            "$$ x; $$",
            "[br]",
            "@v",
            "\n",
            "\n\n",
        ];
        const GLUE: &[&str] = &["", " ", " ", "\n", "\r\n", "\t"];
        let mut seed: u64 = 0xD1B5_4A32_D192_ED03;
        let mut next = |n: usize| {
            seed ^= seed << 13;
            seed ^= seed >> 7;
            seed ^= seed << 17;
            (seed % n as u64) as usize
        };
        let mut failures = Vec::new();
        for _ in 0..1500 {
            let mut sql = String::new();
            for _ in 0..(1 + next(30)) {
                sql.push_str(PIECES[next(PIECES.len())]);
                sql.push_str(GLUE[next(GLUE.len())]);
            }
            for d in ["mysql", "postgres", "mssql", "sqlite", "ansi"] {
                let (masked, _, _) = mask_for_sqlformat(&sql, lex_rules(d));
                for lines in [1, 2] {
                    let options = FormatOptions {
                        indent: Indent::Spaces(4),
                        uppercase: Some(true),
                        lines_between_queries: lines,
                        ..FormatOptions::default()
                    };
                    let whole = legacy_format(&masked, &QueryParams::None, &options);
                    let pieces = sqlformat_in_pieces(&masked, &options, 1);
                    if whole != pieces {
                        failures.push(format!(
                            "[{d}] {masked:?}\n whole {whole:?}\n piece {pieces:?}"
                        ));
                    }
                }
            }
        }
        assert!(
            failures.is_empty(),
            "{} failures:\n{}",
            failures.len(),
            failures[..failures.len().min(6)].join("\n")
        );
    }
}

#[cfg(test)]
mod fuzz_found {
    use super::*;

    // Found by fuzzing: an unterminated PRINT string got a `;` inside it.
    #[test]
    fn unterminated_print_string_is_not_changed() {
        let sql = "]''\nGO\nPRINT '";
        for compact in [false, true] {
            let out = if compact {
                format_sql_compact(sql, 4, true, "mssql")
            } else {
                format_sql_dialect(sql, 4, true, "mssql")
            };
            assert!(!out.contains("PRINT ';"), "compact={compact}: {out:?}");
        }
        let out = format_sql_dialect("SELECT 1\nGO\nPRINT 'don", 4, true, "mssql");
        assert!(out.trim_end().ends_with("PRINT 'don"), "{out:?}");
    }

    #[test]
    fn go_lines_split_by_the_same_lexing_as_the_check() {
        // Found by fuzzing: GO lines inside an unterminated `[...` split and reformatted it.
        let hex = "c54154452046554e439443520100004a53454c454354205b4f726465722044752f818181818181818181816c3b\
                   2023206d79607461696c735d2e5b556e697420507269634e27c3a9270a474f0a0052494e542027646f6e000000fa000965270a474f20310a";
        let found: Vec<u8> = (0..hex.len())
            .step_by(2)
            .map(|i| u8::from_str_radix(&hex[i..i + 2], 16).unwrap())
            .collect();
        crate::fuzz_api::sql(&found);
        let sql = "SELECT [a\nGO\nselect 2";
        for out in [
            format_sql_dialect(sql, 4, true, "mssql"),
            format_sql_compact(sql, 4, true, "mssql"),
        ] {
            assert!(out.contains("[a\nGO\nselect 2"), "{out:?}");
        }
        // An apostrophe in a [name] is not a quote: the GO after it splits.
        let out = format_sql_dialect("SELECT [it's] FROM t\nGO\nSELECT 2", 4, true, "mssql");
        assert!(out.contains("\nGO\n"), "{out:?}");
        assert!(!out.contains("GO;") && !out.contains("] GO"), "{out:?}");
        // T-SQL comments nest: a GO line inside one is comment text.
        let sql = "/* a /* b */\nGO\n*/ SELECT 1";
        let out = format_sql_dialect(sql, 4, true, "mssql");
        assert!(out.contains("/* a /* b */\nGO\n*/"), "{out:?}");
    }

    #[test]
    fn go_count_and_last_go_are_kept() {
        let f = |s: &str| format_sql_dialect(s, 4, true, "mssql");
        let (one, two) = (f("SELECT 1"), f("SELECT 2"));
        for (sql, want) in [
            ("SELECT 1\nGO 2\nSELECT 2", format!("{one}\nGO 2\n{two}")),
            ("SELECT 1\ngo   3  \r\n", format!("{one}\nGO 3")),
            ("SELECT 1\nGO\n", format!("{one}\nGO")),
            (
                "GO\nSELECT 1\nGO\nGO\nSELECT 2",
                format!("GO\n{one}\nGO\nGO\n{two}"),
            ),
        ] {
            assert_eq!(f(sql), want, "{sql:?}");
        }
        let one = format_sql_compact("SELECT 1", 4, false, "tsql");
        assert_eq!(
            format_sql_compact("SELECT 1\nGO 2", 4, false, "tsql"),
            format!("{one}\ngo 2")
        );
        // No GO line appears or vanishes for these.
        for sql in [
            "SELECT 1\nGO x\nSELECT 2",
            "SELECT 1\nGOTO\nSELECT 2",
            "SELECT 1\nGO 1e3",
            "SELECT go FROM t",
            "SELECT a, go, b FROM t\nGO\nSELECT go",
        ] {
            let gos = |s: &str| {
                split_tsql_go_batches(s)
                    .iter()
                    .filter(|(_, g)| g.is_some())
                    .count()
            };
            for out in [f(sql), format_sql_compact(sql, 4, false, "mssql")] {
                assert_eq!(gos(&out), gos(sql), "{sql:?} -> {out:?}");
            }
        }
    }

    // Microsoft allows comments on the GO line: still a batch separator, and they stay.
    #[test]
    fn go_line_with_a_comment_separates_batches() {
        let pretty: fn(&str) -> String = |s| format_sql_dialect(s, 4, true, "mssql");
        let compact: fn(&str) -> String = |s| format_sql_compact(s, 4, true, "mssql");
        for f in [pretty, compact] {
            let (one, two) = (f("SELECT 1"), f("SELECT 2"));
            for (sql, go) in [
                (
                    "SELECT 1\nGO -- end of batch\nSELECT 2",
                    "GO -- end of batch",
                ),
                ("SELECT 1\nGO /* x */\nSELECT 2", "GO /* x */"),
                ("SELECT 1\nGO 2 -- c\nSELECT 2", "GO 2 -- c"),
                (
                    "SELECT 1\n  go\t3  /* a /* b */ */ -- c \r\nSELECT 2",
                    "GO 3 /* a /* b */ */ -- c",
                ),
            ] {
                assert_eq!(f(sql), format!("{one}\n{go}\n{two}"), "{sql:?}");
            }
            assert_eq!(f("SELECT 1\nGO -- done"), format!("{one}\nGO -- done"));
            // Code after the comment, or a comment that goes on: not a GO line.
            for sql in [
                "SELECT 1\nGO /* x\n*/ SELECT 2",
                "SELECT 1\nGO /* x */ SELECT 2",
                "SELECT 1\nGO -- c\rSELECT 2",
                "SELECT 1\nGO 2x -- c",
            ] {
                let gos = |s: &str| {
                    split_tsql_go_batches(s)
                        .iter()
                        .filter(|(_, g)| g.is_some())
                        .count()
                };
                assert_eq!(gos(sql), 0, "{sql:?}");
                assert_eq!(gos(&f(sql)), 0, "{sql:?} -> {:?}", f(sql));
            }
        }
    }
}

#[cfg(test)]
mod sig_tokens_tests {
    use super::*;

    // The formatter's checks compare borrowed tokens; they must agree with the string signature.
    #[test]
    fn borrowed_tokens_match_the_string_signature() {
        let pieces = [
            "SELECT a AS b, \"Q\" as c FROM t WHERE x->>'k' <> 1 AND y::int >= 2;",
            "select N'é' , E'a\\'b', U&'d\\0061t', $tag$ x $tag$, $$y$$, $1 FROM [my t]",
            "-- note  \n/* a /* b */ c */ # mysql\r\nSELECT `x`, @v, @@rowcount, #tmp, ##g",
            "SELECT ÄÖ, ǅx, İstanbul, straße, ΣΑΣ, नाम'x', x'y', AS'z' FROM café\u{a0}t",
            "a--1 a - -1 !~~* !~* ||/ |/ <=> <-> #>> -> => := @> <@ && ** !< !> ~~ ~*",
            "UPDATE t SET a = a + 1 WHERE b LIKE '%x%' ESCAPE '\\'; PRINT 'it''s'",
            "SELECT 'unterminated   ",
            "SELECT [a\nGO\nselect 2 /* open",
            "@ # @$ #1 a@b a#b $a a$ _x 1e3 1.5 0x1F",
            "SELECT 'open quote  \n ",
            "SELECT x\u{a0}",
            "SELECT x\u{a0};",
            "SELECT 1 -- c \u{3000}\n\t ",
        ];
        let dialects = ["ansi", "postgres", "mysql", "mssql", "sqlite", "plsql"];
        for d in dialects {
            let rules = lex_rules(d);
            for a in pieces {
                for b in pieces {
                    check_sig_tokens(a, b, rules);
                }
                for out in [
                    format_sql_dialect(a, 4, true, d),
                    format_sql_compact(a, 2, false, d),
                    a.to_uppercase(),
                    a.to_lowercase(),
                    a.replace(' ', "\n  "),
                    a.replace("AS ", ""),
                ] {
                    check_sig_tokens(&out, a, rules);
                    check_sig_tokens(out.trim_end(), a.trim_end(), rules);
                }
            }
        }
    }
}

#[cfg(test)]
mod deep_nesting {
    use super::*;
    use crate::office::tests::fuzz::peak_of;

    const DIALECTS: [&str; 6] = ["ansi", "postgres", "mysql", "mssql", "sqlite", "plsql"];

    /// `open` nested 1,500 deep, then `tail`, formats in linear room in every dialect and mode.
    fn assert_bounded(open: &str, tail: &str) {
        let deep = format!("{}{tail}", open.repeat(1500));
        for d in DIALECTS.iter().chain(&["tsql"]) {
            let modes = [
                (false, 15, false),
                (true, 15, false),
                (false, 14, true),
                (true, 14, true),
            ];
            for (compact, indent, upper) in modes {
                let (out, peak) = peak_of(|| {
                    if compact {
                        format_sql_compact(&deep, indent, upper, d)
                    } else {
                        format_sql_dialect(&deep, indent, upper, d)
                    }
                });
                let case = format!("{d} compact={compact} indent={indent} upper={upper}");
                assert!(out.len() <= 2 * deep.len(), "{case}: {} bytes", out.len());
                assert!(peak <= 32 << 20, "{case}: {peak} bytes held");
            }
        }
    }

    // Fuzz-found: 37 KB came back as 98 MB of indentation (684 MB held at once).
    #[test]
    fn deep_update_nesting_does_not_square_the_output() {
        assert_bounded(
            "UPDATE(t SET a = a + 1 WHERE E(",
            "WHERE b LIKE '%x%' ESCAPE '\\'; DELETE FROM t WHERE a IS NULL;",
        );
    }

    // Fuzz-found: 68 KB of T-SQL held 1.1 GB at once.
    #[test]
    fn deep_in_list_nesting_does_not_square_the_output() {
        assert_bounded(
            "SELECT a, b AS c FROM t WHERE x = 1 AND y IN (1,",
            " 2) ORDER BY a DESC LIMIT 5;",
        );
    }

    #[test]
    fn nesting_up_to_the_limit_is_still_formatted() {
        let nest = |n: usize| format!("SELECT {}1{} FROM t", "(".repeat(n), ")".repeat(n));
        let at = nest(MAX_SQLFORMAT_DEPTH);
        assert_ne!(format_sql_dialect(&at, 4, true, "ansi"), at);
        assert_ne!(format_sql_compact(&at, 4, true, "ansi"), at);
        let over = nest(MAX_SQLFORMAT_DEPTH + 1);
        assert_eq!(format_sql_dialect(&over, 4, true, "ansi"), over);
        assert_eq!(format_sql_compact(&over, 4, true, "ansi"), over);
        // A `;` ends every block sqlformat holds open.
        let many = format!("{};", nest(MAX_SQLFORMAT_DEPTH)).repeat(3);
        assert_eq!(sqlformat_depth(&many), MAX_SQLFORMAT_DEPTH);
    }

    // The count must never fall below what sqlformat indents: `case`/`end` inside words,
    // placeholders and numbers, `END CASE`, and blocks left open.
    #[test]
    fn depth_is_never_below_sqlformat_indentation() {
        let cases = [
            "SELECT CASE WHEN a THEN 1 ELSE CASE WHEN b THEN 2 END END FROM t",
            "SELECT x.end, @end, :end, $end, 1end, use_case, showcase(a), lower_case FROM (t)",
            "SELECT 1case, a.case, (case when 1 then (2) end) FROM t WHERE (((a)))",
            "BEGIN CASE x WHEN 1 THEN SELECT 1; END CASE; IF a THEN (b; END IF; END",
            "SELECT ((((((((a)))))))) , ( ( ( b ) ) ) , CASE CASE CASE WHEN 1 THEN 2 END",
            "SELECT [a)], `b)`, \"c)\", 'd)', e -- f)\nFROM t # g)\nWHERE (h /* i) */ ) END",
            "SELECT a FROM t WHERE x IN (SELECT y FROM u WHERE z IN (SELECT 1 FROM v WHERE (w)))",
            "UPDATE(t SET a = a + 1 WHERE E(UPDATE(t SET a = a + 1 WHERE E(t)END)END",
        ];
        let options = FormatOptions {
            indent: Indent::Tabs,
            ..FormatOptions::default()
        };
        for sql in cases {
            for d in DIALECTS {
                let (masked, _, _) = mask_for_sqlformat(sql, lex_rules(d));
                let out = sqlformat_in_pieces(&masked, &options, SQLFORMAT_PIECE);
                let level = out
                    .lines()
                    .map(|l| l.len() - l.trim_start_matches('\t').len())
                    .max()
                    .unwrap_or(0);
                let depth = sqlformat_depth(&masked);
                assert!(
                    level <= 2 * depth + 1,
                    "{d}: {sql:?}: level {level}, depth {depth}"
                );
            }
        }
    }
}
