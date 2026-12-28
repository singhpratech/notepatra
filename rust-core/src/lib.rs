// SPDX-License-Identifier: GPL-3.0-or-later

//! Notepatra — Rust core library
//!
//! Memory-safe backend for file I/O, text processing, encoding, search, hashing.
//! Exposed to C++ via `extern "C"` FFI.
#![allow(clippy::missing_safety_doc)]

mod bracket_fix;
mod diff;
mod encoding;
mod file_io;
#[cfg(test)]
mod fuzz;
#[cfg(any(test, fuzzing))]
pub mod fuzz_api;
mod hash;
mod html_fmt;
mod json_fmt;
mod json_repair;
mod keygen;
mod literal_search;
mod office;
mod search;
mod sql_fmt;
mod text_ops;
mod translit;

use libc::{c_char, c_int, size_t};

// v0.1.129 — SSH key generation lives in keygen.rs; re-exported for the C ABI.
pub use keygen::{
    npc_free_ssh_key, npc_random_bytes, npc_ssh_key_unlocks, npc_ssh_keygen, SshKeyResult,
};
use std::ffi::{CStr, CString};
use std::ptr;
use std::slice;

// ═══════════════════════════════════════════════════════════
// FFI result types
// ═══════════════════════════════════════════════════════════

/// Result of loading a file.
#[repr(C)]
pub struct FileLoadResult {
    /// UTF-8 text content (caller must free with npc_free_string)
    pub text: *mut c_char,
    /// Length of text in bytes
    pub text_len: size_t,
    /// Detected encoding name (caller must free with npc_free_string)
    pub encoding: *mut c_char,
    /// EOL mode: 0=Unix(LF), 1=Windows(CRLF), 2=Mac(CR)
    pub eol_mode: c_int,
    /// File size in bytes
    pub file_size: u64,
    /// 0=ok, 1=binary, 2=too_large, 3=error, 4=oom
    pub status: c_int,
    /// Error message if status != 0 (caller must free with npc_free_string)
    pub error_msg: *mut c_char,
    /// 1 if file was truncated due to size
    pub truncated: c_int,
    /// Length in bytes of the longest line of `text` (`\n`, `\r\n` and a lone
    /// `\r` end a line; the break itself is not counted). The editor opens a
    /// file with a very long line read-only, since drawing one is slow.
    pub max_line_len: u64,
}

/// Result of a search operation.
#[repr(C)]
pub struct SearchResult {
    /// Array of match positions (byte offsets), caller frees with npc_free_matches
    pub positions: *mut size_t,
    /// Byte length of each match, parallel to `positions`. Callers highlight a
    /// range, and under a regex the match length is unrelated to the pattern
    /// length — assuming otherwise made Mark All paint the wrong spans.
    pub lengths: *mut size_t,
    /// Number of matches
    pub count: size_t,
}

/// Result of a text operation.
#[repr(C)]
pub struct TextResult {
    pub text: *mut c_char,
    pub text_len: size_t,
}

/// Result of a hash operation.
#[repr(C)]
pub struct HashResult {
    pub hex: *mut c_char,
}

// ═══════════════════════════════════════════════════════════
// File I/O
// ═══════════════════════════════════════════════════════════

/// Load a file with memory mapping for large files.
/// Returns FileLoadResult. Caller must free strings with npc_free_string.
#[no_mangle]
pub unsafe extern "C" fn npc_load_file(path: *const c_char) -> FileLoadResult {
    let path = match unsafe { CStr::from_ptr(path) }.to_str() {
        Ok(s) => s,
        Err(_) => return error_result("Invalid path encoding"),
    };
    file_io::load_file(path)
}

/// Save text to a file.
/// Returns 0 on success, -1 on error.
#[no_mangle]
pub unsafe extern "C" fn npc_save_file(
    path: *const c_char,
    text: *const c_char,
    text_len: size_t,
    encoding: *const c_char,
) -> c_int {
    let path = match unsafe { CStr::from_ptr(path) }.to_str() {
        Ok(s) => s,
        Err(_) => return -1,
    };
    let text_bytes = unsafe { slice::from_raw_parts(text as *const u8, text_len) };
    let enc = unsafe { CStr::from_ptr(encoding) }
        .to_str()
        .unwrap_or("UTF-8");
    file_io::save_file(path, text_bytes, enc)
}

// ═══════════════════════════════════════════════════════════
// Text operations
// ═══════════════════════════════════════════════════════════

/// Sort lines. mode: 0=asc, 1=desc, 2=int_asc, 3=int_desc, 4=length_asc, 5=length_desc
#[no_mangle]
pub unsafe extern "C" fn npc_sort_lines(
    text: *const c_char,
    text_len: size_t,
    mode: c_int,
) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    let result = text_ops::sort_lines(input, mode);
    text_to_result(result)
}

/// Remove duplicate lines. mode: 0=all, 1=consecutive
#[no_mangle]
pub unsafe extern "C" fn npc_remove_duplicates(
    text: *const c_char,
    text_len: size_t,
    mode: c_int,
) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    let result = text_ops::remove_duplicates(input, mode);
    text_to_result(result)
}

/// Remove empty lines. mode: 0=empty, 1=blank(whitespace-only)
#[no_mangle]
pub unsafe extern "C" fn npc_remove_empty_lines(
    text: *const c_char,
    text_len: size_t,
    mode: c_int,
) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    let result = text_ops::remove_empty_lines(input, mode);
    text_to_result(result)
}

/// Trim lines. mode: 0=trailing, 1=leading, 2=both
#[no_mangle]
pub unsafe extern "C" fn npc_trim_lines(
    text: *const c_char,
    text_len: size_t,
    mode: c_int,
) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    let result = text_ops::trim_lines(input, mode);
    text_to_result(result)
}

/// Reverse line order.
#[no_mangle]
pub unsafe extern "C" fn npc_reverse_lines(text: *const c_char, text_len: size_t) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    let result = text_ops::reverse_lines(input);
    text_to_result(result)
}

/// Join lines with a separator.
#[no_mangle]
pub unsafe extern "C" fn npc_join_lines(
    text: *const c_char,
    text_len: size_t,
    separator: *const c_char,
) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    let sep = unsafe { CStr::from_ptr(separator) }.to_str().unwrap_or(" ");
    let result = text_ops::join_lines(input, sep);
    text_to_result(result)
}

/// Convert case. mode: 0=upper, 1=lower, 2=title, 3=sentence, 4=invert
#[no_mangle]
pub unsafe extern "C" fn npc_convert_case(
    text: *const c_char,
    text_len: size_t,
    mode: c_int,
) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    let result = text_ops::convert_case(input, mode);
    text_to_result(result)
}

/// Convert tabs to spaces or vice versa. mode: 0=tab_to_space, 1=space_to_tab
#[no_mangle]
pub unsafe extern "C" fn npc_convert_whitespace(
    text: *const c_char,
    text_len: size_t,
    tab_width: c_int,
    mode: c_int,
) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    let width = usize::try_from(tab_width).unwrap_or(1);
    let result = text_ops::convert_whitespace(input, width, mode);
    text_to_result(result)
}

// ═══════════════════════════════════════════════════════════
// Search
// ═══════════════════════════════════════════════════════════

/// Matches starting in `from..to` (byte offsets, half-open), at most `limit`, searched
/// with the whole text as context. `text` need not be valid UTF-8 (it is not
/// validated, to keep Find Next on a large buffer cheap): invalid sequences
/// simply match nothing.
///
/// # Safety
/// `text` must point to `len` readable bytes and `pattern` to a NUL-terminated
/// string.
#[no_mangle]
pub unsafe extern "C" fn npc_find_from(
    text: *const c_char,
    len: size_t,
    pattern: *const c_char,
    is_regex: c_int,
    case_sensitive: c_int,
    from: size_t,
    to: size_t,
    limit: size_t,
) -> SearchResult {
    let bytes = if text.is_null() || len == 0 {
        &[][..]
    } else {
        unsafe { slice::from_raw_parts(text as *const u8, len) }
    };
    let needle = unsafe { CStr::from_ptr(pattern) }.to_str().unwrap_or("");
    search::find_from_result(
        bytes,
        needle,
        is_regex != 0,
        case_sensitive != 0,
        from,
        to,
        limit,
    )
}

/// Replace the given regex matches of `text` (byte ranges: `starts[i]`,
/// `lengths[i]`, in order) with `replacement` expanded per match. The text
/// unchanged when the pattern does not compile.
///
/// # Safety
/// `text` must point to `text_len` bytes, `pattern` and `replacement` to
/// NUL-terminated strings, and `starts` / `lengths` to `count` values each.
#[no_mangle]
pub unsafe extern "C" fn npc_replace_spans(
    text: *const c_char,
    text_len: size_t,
    pattern: *const c_char,
    case_sensitive: c_int,
    replacement: *const c_char,
    starts: *const size_t,
    lengths: *const size_t,
    count: size_t,
) -> TextResult {
    let haystack = unsafe { str_from_raw(text, text_len) };
    let (Ok(needle), Ok(repl)) = (
        unsafe { CStr::from_ptr(pattern) }.to_str(),
        unsafe { CStr::from_ptr(replacement) }.to_str(),
    ) else {
        return text_to_result(haystack.to_string());
    };
    let spans: Vec<(usize, usize)> = if count == 0 || starts.is_null() || lengths.is_null() {
        Vec::new()
    } else {
        let s = unsafe { slice::from_raw_parts(starts, count) };
        let l = unsafe { slice::from_raw_parts(lengths, count) };
        s.iter().zip(l).map(|(&a, &n)| (a, a + n)).collect()
    };
    let out = search::replace_spans(haystack, needle, case_sensitive != 0, repl, &spans)
        .unwrap_or_else(|| haystack.to_string());
    text_to_result(out)
}

/// Find all matches. Returns byte offset positions.
/// is_regex: 1=regex, 0=literal. case_sensitive: 1=yes, 0=no. whole_word: 1=yes, 0=no.
#[no_mangle]
pub unsafe extern "C" fn npc_find_all(
    text: *const c_char,
    text_len: size_t,
    pattern: *const c_char,
    is_regex: c_int,
    case_sensitive: c_int,
    whole_word: c_int,
) -> SearchResult {
    let haystack = unsafe { str_from_raw(text, text_len) };
    let needle = match unsafe { CStr::from_ptr(pattern) }.to_str() {
        Ok(s) => s,
        Err(_) => {
            return SearchResult {
                positions: ptr::null_mut(),
                lengths: ptr::null_mut(),
                count: 0,
            }
        }
    };
    search::find_all(
        haystack,
        needle,
        is_regex != 0,
        case_sensitive != 0,
        whole_word != 0,
    )
}

/// Count matches.
#[no_mangle]
pub unsafe extern "C" fn npc_count_matches(
    text: *const c_char,
    text_len: size_t,
    pattern: *const c_char,
    is_regex: c_int,
    case_sensitive: c_int,
) -> size_t {
    let haystack = unsafe { str_from_raw(text, text_len) };
    let needle = match unsafe { CStr::from_ptr(pattern) }.to_str() {
        Ok(s) => s,
        Err(_) => return 0,
    };
    search::count_matches(haystack, needle, is_regex != 0, case_sensitive != 0)
}

/// Escape a literal for use inside a regex pattern given to the search
/// functions above. Only regex metacharacters are escaped; every other
/// character (including all non-ASCII text) passes through unchanged.
/// Qt's QRegularExpression::escape backslash-escapes every non-ASCII char,
/// which this engine rejects as an unknown escape.
#[no_mangle]
pub unsafe extern "C" fn npc_regex_escape(text: *const c_char, text_len: size_t) -> TextResult {
    let s = unsafe { str_from_raw(text, text_len) };
    text_to_result(regex::escape(s))
}

/// Replace all matches.
#[no_mangle]
pub unsafe extern "C" fn npc_replace_all(
    text: *const c_char,
    text_len: size_t,
    pattern: *const c_char,
    replacement: *const c_char,
    is_regex: c_int,
    case_sensitive: c_int,
) -> TextResult {
    let haystack = unsafe { str_from_raw(text, text_len) };
    let needle = match unsafe { CStr::from_ptr(pattern) }.to_str() {
        Ok(s) => s,
        Err(_) => return text_to_result(haystack.to_string()),
    };
    let repl = match unsafe { CStr::from_ptr(replacement) }.to_str() {
        Ok(s) => s,
        Err(_) => return text_to_result(haystack.to_string()),
    };
    let result = search::replace_all(haystack, needle, repl, is_regex != 0, case_sensitive != 0);
    text_to_result(result)
}

// ═══════════════════════════════════════════════════════════
// Hashing
// ═══════════════════════════════════════════════════════════

/// Compute hash. algo: 0=md5, 1=sha1, 2=sha256, 3=sha512
#[no_mangle]
pub unsafe extern "C" fn npc_hash(
    data: *const c_char,
    data_len: size_t,
    algo: c_int,
) -> HashResult {
    let bytes = unsafe { slice::from_raw_parts(data as *const u8, data_len) };
    let hex = hash::compute_hash(bytes, algo);
    HashResult {
        hex: CString::new(hex).unwrap_or_default().into_raw(),
    }
}

/// Base64 encode.
#[no_mangle]
pub unsafe extern "C" fn npc_base64_encode(data: *const c_char, data_len: size_t) -> TextResult {
    let bytes = unsafe { slice::from_raw_parts(data as *const u8, data_len) };
    let result = encoding::base64_encode(bytes);
    text_to_result(result)
}

/// Base64 decode.
#[no_mangle]
pub unsafe extern "C" fn npc_base64_decode(data: *const c_char, data_len: size_t) -> TextResult {
    let bytes = unsafe { slice::from_raw_parts(data as *const u8, data_len) };
    let result = encoding::base64_decode(bytes);
    text_to_result(result)
}

/// URL encode.
#[no_mangle]
pub unsafe extern "C" fn npc_url_encode(text: *const c_char, text_len: size_t) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    text_to_result(encoding::url_encode(input))
}

/// URL decode.
#[no_mangle]
pub unsafe extern "C" fn npc_url_decode(text: *const c_char, text_len: size_t) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    text_to_result(encoding::url_decode(input))
}

// ═══════════════════════════════════════════════════════════
// Diff
// ═══════════════════════════════════════════════════════════

pub use diff::{DiffLine, DiffResult};

/// Compute line diff between two texts.
#[no_mangle]
pub unsafe extern "C" fn npc_diff(
    left: *const c_char,
    left_len: size_t,
    right: *const c_char,
    right_len: size_t,
) -> DiffResult {
    let l = unsafe { str_from_raw(left, left_len) };
    let r = unsafe { str_from_raw(right, right_len) };
    diff::compute_diff(l, r)
}

/// Like `npc_diff`; with `limit_ms > 0` it settles for a coarser diff after about that long
/// and sets `cut_short`.
///
/// # Safety
/// As for `npc_diff`.
#[no_mangle]
pub unsafe extern "C" fn npc_diff_limited(
    left: *const c_char,
    left_len: size_t,
    right: *const c_char,
    right_len: size_t,
    limit_ms: c_int,
) -> DiffResult {
    let l = unsafe { str_from_raw(left, left_len) };
    let r = unsafe { str_from_raw(right, right_len) };
    let limit = u64::try_from(limit_ms).ok().filter(|&ms| ms > 0);
    diff::compute_diff_limited(l, r, limit.map(std::time::Duration::from_millis))
}

/// Free a DiffResult.
#[no_mangle]
pub unsafe extern "C" fn npc_free_diff(result: DiffResult) {
    if !result.lines.is_null() && result.count > 0 {
        unsafe {
            let slice = Vec::from_raw_parts(result.lines, result.count, result.count);
            for line in &slice {
                if !line.text.is_null() {
                    let _ = CString::from_raw(line.text);
                }
            }
        }
    }
}

// ═══════════════════════════════════════════════════════════
// SQL Formatter
// ═══════════════════════════════════════════════════════════

/// Format SQL. indent_width: spaces per indent. uppercase: 1=yes, 0=no.
/// dialect: "ansi" | "postgres" | "mysql" | "mssql" | "sqlite" | "plsql"
/// (NULL or empty = "ansi").
#[no_mangle]
pub unsafe extern "C" fn npc_format_sql(
    text: *const c_char,
    text_len: size_t,
    indent_width: c_int,
    uppercase: c_int,
    dialect: *const c_char,
) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    let dialect_str = if dialect.is_null() {
        "ansi"
    } else {
        unsafe { CStr::from_ptr(dialect) }
            .to_str()
            .unwrap_or("ansi")
    };
    let result =
        sql_fmt::format_sql_dialect(input, indent_width as usize, uppercase != 0, dialect_str);
    text_to_result(result)
}

/// v0.1.49 — Compact / one-line-where-possible SQL formatter. Same dialect
/// support as `npc_format_sql`; only the line-break policy differs. Useful
/// when the user wants a tight rendering instead of the Claude-style
/// expanded form.
#[no_mangle]
pub unsafe extern "C" fn npc_format_sql_compact(
    text: *const c_char,
    text_len: size_t,
    indent_width: c_int,
    uppercase: c_int,
    dialect: *const c_char,
) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    let dialect_str = if dialect.is_null() {
        "ansi"
    } else {
        unsafe { CStr::from_ptr(dialect) }
            .to_str()
            .unwrap_or("ansi")
    };
    let result =
        sql_fmt::format_sql_compact(input, indent_width as usize, uppercase != 0, dialect_str);
    text_to_result(result)
}

// ═══════════════════════════════════════════════════════════
// JSON Formatter + Fixer
// ═══════════════════════════════════════════════════════════

#[no_mangle]
pub unsafe extern "C" fn npc_format_json(
    text: *const c_char,
    text_len: size_t,
    indent: c_int,
) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    text_to_result(json_fmt::format_json(input, indent.clamp(0, 16) as usize))
}

/// Format JSON for the editor's long-line view: no 50 MB input limit, the
/// output capped at `max_out` bytes. On success `*ok` is 1 and the result is
/// the formatted text; otherwise `*ok` is 0 and the result is why (parse
/// error with line/column, or the size cap). Free with npc_free_text_result.
#[no_mangle]
pub unsafe extern "C" fn npc_format_json_capped(
    text: *const c_char,
    text_len: size_t,
    indent: c_int,
    max_out: u64,
    ok: *mut c_int,
) -> TextResult {
    let bytes = if text.is_null() || text_len == 0 {
        &[][..]
    } else {
        unsafe { slice::from_raw_parts(text as *const u8, text_len) }
    };
    let cap = usize::try_from(max_out).unwrap_or(usize::MAX);
    // The editor's bytes are checked here, not assumed: a document can hold
    // bytes that are not UTF-8.
    let (done, out) = match std::str::from_utf8(bytes) {
        Err(e) => (
            0,
            format!("not valid JSON: byte {} is not UTF-8", e.valid_up_to()),
        ),
        Ok(input) => match json_fmt::pretty_capped(input, indent.clamp(0, 16) as usize, cap) {
            Ok(s) => (1, s),
            Err(e) if e.msg.starts_with("left unchanged") => (0, e.msg),
            Err(e) => (0, format!("not valid JSON: {}", e.describe(input))),
        },
    };
    if !ok.is_null() {
        unsafe { *ok = done };
    }
    text_to_result(out)
}

/// Strict JSON validation. Returns an empty string when the input is valid
/// JSON, otherwise a parse error with line/column. Unlike npc_format_json this
/// NEVER repairs — see json_fmt::json_parse_error for why the MCP surface
/// needs a non-repairing check.
#[no_mangle]
pub unsafe extern "C" fn npc_json_parse_error(text: *const c_char, text_len: size_t) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    text_to_result(json_fmt::json_parse_error(input))
}

/// Why npc_format_json (minify == 0) or npc_minify_json (minify != 0) would
/// return the input unchanged, or an empty string when it will transform it.
/// "not valid JSON: line L, column C: ..." or "left unchanged: <size limit>".
#[no_mangle]
pub unsafe extern "C" fn npc_json_format_refusal(
    text: *const c_char,
    text_len: size_t,
    indent: c_int,
    minify: c_int,
) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    text_to_result(json_fmt::format_refusal(
        input,
        indent.clamp(0, 16) as usize,
        minify != 0,
    ))
}

#[no_mangle]
pub unsafe extern "C" fn npc_minify_json(text: *const c_char, text_len: size_t) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    text_to_result(json_fmt::minify_json(input))
}

#[no_mangle]
pub unsafe extern "C" fn npc_fix_json(text: *const c_char, text_len: size_t) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    text_to_result(json_fmt::fix_json(input))
}

/// Fix JSON and return a report of what was fixed.
/// Returns the report (not the fixed JSON — use npc_fix_json for the fixed text).
#[no_mangle]
pub unsafe extern "C" fn npc_fix_json_report(text: *const c_char, text_len: size_t) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    let (_fixed, report) = json_fmt::fix_json_with_report(input);
    text_to_result(report)
}

// ═══════════════════════════════════════════════════════════
// HTML Formatter
// ═══════════════════════════════════════════════════════════

/// Formatted HTML, or the input unchanged when the formatter declines.
#[no_mangle]
pub unsafe extern "C" fn npc_format_html(
    text: *const c_char,
    text_len: size_t,
    indent: c_int,
) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    text_to_result(html_fmt::format_html(input, indent.max(0) as usize))
}

/// Store an optional decline message in `message` (if non-null): empty when
/// the formatter succeeded, otherwise what was found and where.
unsafe fn html_outcome(outcome: html_fmt::HtmlOutcome, message: *mut TextResult) -> TextResult {
    if !message.is_null() {
        unsafe { *message = text_to_result(outcome.message.unwrap_or_default()) };
    }
    text_to_result(outcome.text)
}

/// Like npc_format_html, plus the reason when the text was left unchanged.
/// `message` may be NULL; otherwise the caller frees it with
/// npc_free_text_result (it is always set, empty on success).
#[no_mangle]
pub unsafe extern "C" fn npc_format_html_ex(
    text: *const c_char,
    text_len: size_t,
    indent: c_int,
    message: *mut TextResult,
) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    unsafe {
        html_outcome(
            html_fmt::format_html_report(input, indent.max(0) as usize),
            message,
        )
    }
}

/// Remove only the whitespace the browser does not render; same contract
/// as npc_format_html_ex.
#[no_mangle]
pub unsafe extern "C" fn npc_minify_html_ex(
    text: *const c_char,
    text_len: size_t,
    message: *mut TextResult,
) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    unsafe { html_outcome(html_fmt::minify_html_report(input), message) }
}

// ═══════════════════════════════════════════════════════════
// Bracket Fixer
// ═══════════════════════════════════════════════════════════

#[no_mangle]
pub unsafe extern "C" fn npc_fix_brackets(text: *const c_char, text_len: size_t) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    text_to_result(bracket_fix::fix_brackets(input))
}

/// What npc_fix_brackets changes (each insertion/removal with line and
/// column), or why it changes nothing. Pair of npc_fix_json_report.
#[no_mangle]
pub unsafe extern "C" fn npc_fix_brackets_report(
    text: *const c_char,
    text_len: size_t,
) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    text_to_result(bracket_fix::fix_brackets_report(input))
}

#[no_mangle]
pub unsafe extern "C" fn npc_check_brackets(text: *const c_char, text_len: size_t) -> TextResult {
    let input = unsafe { str_from_raw(text, text_len) };
    text_to_result(bracket_fix::check_brackets(input))
}

// ═══════════════════════════════════════════════════════════
// Phonetic typing (translit/)
// ═══════════════════════════════════════════════════════════

/// JSON array of the typing schemes. Free with npc_free_string.
#[no_mangle]
pub extern "C" fn npc_translit_schemes() -> *mut c_char {
    let json = std::panic::catch_unwind(translit::schemes_json).unwrap_or_else(|_| "[]".into());
    CString::new(json).unwrap_or_default().into_raw()
}

/// JSON {"candidates":[...],"exact":"..."} for the pending Latin word.
/// flags bit 0: native digits (Hindi). Free with npc_free_string.
#[no_mangle]
pub unsafe extern "C" fn npc_translit_convert(
    scheme_id: *const c_char,
    input_utf8: *const c_char,
    flags: u32,
) -> *mut c_char {
    const EMPTY: &str = "{\"candidates\":[],\"exact\":\"\"}";
    let read = |p: *const c_char| -> String {
        if p.is_null() {
            String::new()
        } else {
            unsafe { CStr::from_ptr(p) }.to_string_lossy().into_owned()
        }
    };
    let scheme = read(scheme_id);
    let input = read(input_utf8);
    let json = std::panic::catch_unwind(|| translit::convert_json(&scheme, &input, flags))
        .unwrap_or_else(|_| EMPTY.into());
    CString::new(json).unwrap_or_default().into_raw()
}

/// Reserved for dictionary packs; returns 0 (not available).
#[no_mangle]
pub unsafe extern "C" fn npc_translit_load_pack(
    scheme_id: *const c_char,
    path: *const c_char,
) -> c_int {
    if scheme_id.is_null() || path.is_null() {
        return 0;
    }
    let scheme = unsafe { CStr::from_ptr(scheme_id) }
        .to_string_lossy()
        .into_owned();
    let path = unsafe { CStr::from_ptr(path) }
        .to_string_lossy()
        .into_owned();
    std::panic::catch_unwind(|| translit::load_pack(&scheme, &path)).unwrap_or(0)
}

// ═══════════════════════════════════════════════════════════
// Word / Excel / OpenDocument compare (office.rs)
// ═══════════════════════════════════════════════════════════

/// Bytes from a (ptr, len) pair; NULL or 0 is the empty slice.
unsafe fn bytes_or_empty<'a>(ptr: *const c_char, len: size_t) -> &'a [u8] {
    if ptr.is_null() || len == 0 {
        &[]
    } else {
        unsafe { slice::from_raw_parts(ptr as *const u8, len) }
    }
}

/// Run an office job, turning a panic into an error object so it never
/// crosses the C boundary.
fn office_guard(f: impl FnOnce() -> String) -> TextResult {
    let json = std::panic::catch_unwind(std::panic::AssertUnwindSafe(f)).unwrap_or_else(|_| {
        office::error_json("internal", "internal error while reading the file")
    });
    text_to_result(json)
}

/// Compare two versions of a .xlsx/.ods or .docx/.odt file (JSON, see
/// notepad_core.h). Either side may be empty (file added / deleted).
/// kind: 0 = detect, 1 = spreadsheet expected, 2 = document expected.
/// Free with npc_free_text_result.
#[no_mangle]
pub unsafe extern "C" fn npc_office_diff(
    old_data: *const c_char,
    old_len: size_t,
    new_data: *const c_char,
    new_len: size_t,
    kind: c_int,
) -> TextResult {
    let old = unsafe { bytes_or_empty(old_data, old_len) };
    let new = unsafe { bytes_or_empty(new_data, new_len) };
    office_guard(|| office::diff_json(old, new, kind, &office::Limits::default()))
}

/// Read one version: every sheet with its cells, or every paragraph (JSON,
/// see notepad_core.h). max_items caps the cells/items listed (0 = 200000).
/// Free with npc_free_text_result.
#[no_mangle]
pub unsafe extern "C" fn npc_office_read(
    data: *const c_char,
    len: size_t,
    kind: c_int,
    max_items: size_t,
) -> TextResult {
    let bytes = unsafe { bytes_or_empty(data, len) };
    office_guard(|| office::read_json(bytes, kind, max_items, &office::Limits::default()))
}

// ═══════════════════════════════════════════════════════════
// Memory management — C++ must call these to free Rust allocations
// ═══════════════════════════════════════════════════════════

#[no_mangle]
pub unsafe extern "C" fn npc_free_string(s: *mut c_char) {
    if !s.is_null() {
        unsafe {
            let _ = CString::from_raw(s);
        }
    }
}

/// Free a buffer allocated by `npc_load_file` for the FileLoadResult.text
/// field. v0.1.87 — file_io.rs no longer round-trips through CString
/// (saves 118 MB heap allocation + O(N) NUL-scan on a 118 MB file). The
/// text buffer is a `Box<[u8]>` so we must reclaim it as such, not via
/// CString::from_raw which assumes NUL-termination and would mis-compute
/// the size.
#[no_mangle]
pub unsafe extern "C" fn npc_free_file_text(text: *mut c_char, text_len: size_t) {
    if !text.is_null() && text_len > 0 {
        unsafe {
            let _ = Box::from_raw(ptr::slice_from_raw_parts_mut(text as *mut u8, text_len));
        }
    }
}

#[no_mangle]
pub unsafe extern "C" fn npc_free_matches(result: SearchResult) {
    if !result.positions.is_null() && result.count > 0 {
        unsafe {
            let _ = Vec::from_raw_parts(result.positions, result.count, result.count);
        }
    }
    // Two allocations in, two out. find_all boxes positions and lengths
    // separately; freeing only the first leaks one usize per match forever.
    if !result.lengths.is_null() && result.count > 0 {
        unsafe {
            let _ = Vec::from_raw_parts(result.lengths, result.count, result.count);
        }
    }
}

/// Free a TextResult. v0.1.104 — text_to_result now boxes the raw UTF-8
/// bytes (Box<[u8]>) instead of a CString so interior NULs survive, so we
/// must reclaim the boxed slice by length, NOT via npc_free_string which
/// would reconstruct a CString and mis-compute the size.
#[no_mangle]
pub unsafe extern "C" fn npc_free_text_result(result: TextResult) {
    if !result.text.is_null() && result.text_len > 0 {
        unsafe {
            let _ = Box::from_raw(ptr::slice_from_raw_parts_mut(
                result.text as *mut u8,
                result.text_len,
            ));
        }
    }
}

// ═══════════════════════════════════════════════════════════
// Internal helpers
// ═══════════════════════════════════════════════════════════

unsafe fn str_from_raw<'a>(ptr: *const c_char, len: size_t) -> &'a str {
    let bytes = slice::from_raw_parts(ptr as *const u8, len);
    std::str::from_utf8_unchecked(bytes)
}

fn text_to_result(s: String) -> TextResult {
    // v0.1.104 — hand back the raw UTF-8 bytes as a Box<[u8]> + explicit
    // length, NOT a CString. A CString stops at the first interior NUL, so
    // a payload that legitimately contains a NUL (e.g. Base64 Decode of
    // "QUJDAEVGRw==" → b"ABC\0EFG") would have its buffer truncated while
    // text_len still reported the original length — making the C++ side
    // read past the allocation. Same fix as npc_load_file (npc_free_file_text).
    // Caller MUST free with npc_free_text_result, which reclaims the slice.
    let bytes = s.into_bytes().into_boxed_slice();
    let text_len = bytes.len();
    let text = Box::into_raw(bytes) as *mut c_char;
    TextResult { text, text_len }
}

fn error_result(msg: &str) -> FileLoadResult {
    FileLoadResult {
        text: ptr::null_mut(),
        text_len: 0,
        encoding: ptr::null_mut(),
        eol_mode: 0,
        file_size: 0,
        status: 3,
        error_msg: CString::new(msg).unwrap_or_default().into_raw(),
        truncated: 0,
        max_line_len: 0,
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    // An rlib next to the staticlib made cargo drop `lto` (the .a went 20 -> 95 MB); CI's fuzz sed matches this line.
    #[test]
    fn shipped_manifest_keeps_lto() {
        // A Windows checkout has CRLF line ends.
        let toml = include_str!("../Cargo.toml").replace("\r\n", "\n");
        let types: Vec<&str> = toml.lines().filter(|l| l.contains("crate-type")).collect();
        assert_eq!(
            types,
            [r#"crate-type = ["staticlib"]"#],
            "rust-core/Cargo.toml"
        );
        let release = toml
            .split("\n[profile.release]\n")
            .nth(1)
            .expect("[profile.release]");
        let release = release.split("\n[").next().unwrap_or_default();
        assert!(
            release.lines().any(|l| l.trim() == "lto = true"),
            "{release}"
        );
    }

    /// Reconstruct the exact bytes a C++ caller would read via
    /// `QString::fromUtf8(r.text, r.text_len)`, then free the result the same
    /// way `rustbridge.cpp` does (`npc_free_text_result`).
    fn bytes_of(r: TextResult) -> Vec<u8> {
        assert!(!r.text.is_null());
        let bytes = unsafe { slice::from_raw_parts(r.text as *const u8, r.text_len) }.to_vec();
        unsafe { npc_free_text_result(r) };
        bytes
    }

    /// Regression for the interior-NUL heap over-read (v0.1.104 ship-blocker):
    /// Tools > Base64 Decode of "QUJDAEVGRw==" decodes to b"ABC\0EFG" (7 bytes,
    /// one interior NUL). The C++ side reads exactly `text_len` bytes, so
    /// `text_len` MUST be the full 7 — a CString round-trip would truncate the
    /// buffer at the NUL while still reporting 7, reading past the allocation.
    #[test]
    fn base64_decode_interior_nul_reports_full_length() {
        let input = b"QUJDAEVGRw==";
        let r = unsafe { npc_base64_decode(input.as_ptr() as *const c_char, input.len()) };
        assert_eq!(r.text_len, 7, "decoded length must be the full 7 bytes");
        let bytes = bytes_of(r);
        assert_eq!(
            bytes, b"ABC\0EFG",
            "all 7 bytes incl. the interior NUL survive"
        );
    }

    /// The reported length must match the buffer the caller reads for any
    /// text op routed through `text_to_result` — exercise one with an interior
    /// NUL to lock in that `text_len` equals the byte length, not a NUL-scan.
    #[test]
    fn text_to_result_length_matches_buffer() {
        let r = text_to_result("ab\0cd".to_string());
        assert_eq!(r.text_len, 5);
        assert_eq!(bytes_of(r), b"ab\0cd");
    }

    /// Empty results must be safe to read (0 bytes) and free.
    #[test]
    fn text_to_result_empty_is_safe() {
        let r = text_to_result(String::new());
        assert_eq!(r.text_len, 0);
        unsafe { npc_free_text_result(r) };
    }

    #[test]
    fn format_json_capped_reports_success_and_refusals() {
        let mut ok: c_int = -1;
        let input = b"{\"a\":[1,2]}";
        let r = unsafe {
            npc_format_json_capped(
                input.as_ptr() as *const c_char,
                input.len(),
                2,
                u64::MAX,
                &mut ok,
            )
        };
        let out = unsafe { std::slice::from_raw_parts(r.text as *const u8, r.text_len) }.to_vec();
        unsafe { npc_free_text_result(r) };
        assert_eq!(ok, 1);
        assert_eq!(
            String::from_utf8(out).unwrap(),
            "{\n  \"a\": [\n    1,\n    2\n  ]\n}"
        );

        let bad = b"{\"a\":}";
        let r = unsafe {
            npc_format_json_capped(
                bad.as_ptr() as *const c_char,
                bad.len(),
                2,
                u64::MAX,
                &mut ok,
            )
        };
        let msg = String::from_utf8(
            unsafe { std::slice::from_raw_parts(r.text as *const u8, r.text_len) }.to_vec(),
        )
        .unwrap();
        unsafe { npc_free_text_result(r) };
        assert_eq!(ok, 0);
        assert!(msg.starts_with("not valid JSON: line 1"), "{msg}");

        let not_utf8 = b"[\"\xff\"]";
        let r = unsafe {
            npc_format_json_capped(
                not_utf8.as_ptr() as *const c_char,
                not_utf8.len(),
                2,
                u64::MAX,
                &mut ok,
            )
        };
        unsafe { npc_free_text_result(r) };
        assert_eq!(ok, 0);
    }
}
