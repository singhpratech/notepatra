// SPDX-License-Identifier: GPL-3.0-or-later

//! Fuzz targets (tests and cargo-fuzz only): raw bytes in, a panic on a broken invariant.

use crate::{bracket_fix, encoding, file_io, hash, html_fmt, json_fmt, office, search, sql_fmt};
use crate::{text_ops, translit};
use std::ffi::{CStr, CString};
use std::io::Write as _;

/// One harness: takes any bytes, panics on a broken invariant.
pub type Target = fn(&[u8]);

/// Every target, by name.
pub const TARGETS: &[(&str, Target)] = &[
    ("encoding", encoding),
    ("codecs", codecs),
    ("text_ops", text_ops),
    ("search", search),
    ("diff", diff),
    ("sql", sql),
    ("json", json),
    ("html", html),
    ("brackets", brackets),
    ("office", office),
    ("translit", translit),
    ("keygen", keygen),
];

fn text(b: &[u8]) -> String {
    String::from_utf8_lossy(b).into_owned()
}

fn split1(data: &[u8]) -> (u8, &[u8]) {
    match data.split_first() {
        Some((&b, rest)) => (b, rest),
        None => (0, data),
    }
}

/// Bytes of a TextResult, then freed the way the C++ side frees it.
fn take_text(r: crate::TextResult) -> Vec<u8> {
    let out = if r.text.is_null() || r.text_len == 0 {
        Vec::new()
    } else {
        unsafe { std::slice::from_raw_parts(r.text as *const u8, r.text_len) }.to_vec()
    };
    unsafe { crate::npc_free_text_result(r) };
    out
}

fn take_spans(r: crate::SearchResult) -> Vec<(usize, usize)> {
    let mut v = Vec::with_capacity(r.count);
    for i in 0..r.count {
        let (s, n) = unsafe { (*r.positions.add(i), *r.lengths.add(i)) };
        v.push((s, s + n));
    }
    unsafe { crate::npc_free_matches(r) };
    v
}

/// Reference for `file_io::longest_line`.
fn naive_longest(t: &[u8]) -> u64 {
    let (mut best, mut cur, mut i) = (0usize, 0usize, 0usize);
    while i < t.len() {
        match t[i] {
            b'\r' | b'\n' => {
                best = best.max(cur);
                cur = 0;
                if t[i] == b'\r' && t.get(i + 1) == Some(&b'\n') {
                    i += 1;
                }
            }
            _ => cur += 1,
        }
        i += 1;
    }
    best.max(cur) as u64
}

// ── File decoding ─────────────────────────────────────────

pub fn encoding(data: &[u8]) {
    for truncated in [0, 1] {
        let r = file_io::load_bytes(data, data.len() as u64, truncated);
        assert!(r.status == 0 || r.status == 1, "status {}", r.status);
        assert!(r.error_msg.is_null());
        assert!((0..=2).contains(&r.eol_mode), "eol {}", r.eol_mode);
        let body = if r.text_len == 0 {
            Vec::new()
        } else {
            unsafe { std::slice::from_raw_parts(r.text as *const u8, r.text_len) }.to_vec()
        };
        let label = unsafe { CStr::from_ptr(r.encoding) }
            .to_string_lossy()
            .into_owned();
        assert!(
            std::str::from_utf8(&body).is_ok(),
            "{label}: text is not UTF-8"
        );
        assert_eq!(
            r.max_line_len,
            naive_longest(&body),
            "{label}: longest line"
        );
        if r.status == 0 && truncated == 0 {
            if label == "UTF-8" && std::str::from_utf8(data).is_ok() {
                assert_eq!(body, data, "valid UTF-8 changed");
            }
            if label == "UTF-8 BOM" && std::str::from_utf8(&data[3..]).is_ok() {
                assert_eq!(body, &data[3..], "UTF-8 after the BOM changed");
            }
        }
        unsafe {
            crate::npc_free_file_text(r.text, r.text_len);
            crate::npc_free_string(r.encoding);
        }
    }
    // The 4096-byte sample can end anywhere; try every cut the input allows.
    let cut = data
        .len()
        .min(4096)
        .min(data.first().copied().unwrap_or(0) as usize * 17);
    let (sample, rest) = data.split_at(cut);
    let following = &rest[..rest.len().min(3)];
    let _ = file_io::detect_encoding(sample, following).label();
    let mut joined = sample.to_vec();
    joined.extend_from_slice(following);
    if std::str::from_utf8(&joined).is_ok() {
        assert!(
            file_io::sample_is_utf8(sample, following),
            "UTF-8 sample rejected"
        );
    }
}

// ── Base64, URL, hashes, regex escape ─────────────────────

pub fn codecs(data: &[u8]) {
    let enc = take_text(unsafe { crate::npc_base64_encode(data.as_ptr().cast(), data.len()) });
    let back = take_text(unsafe { crate::npc_base64_decode(enc.as_ptr().cast(), enc.len()) });
    assert_eq!(
        back,
        String::from_utf8_lossy(data).as_bytes(),
        "base64 round trip"
    );
    let _ = encoding::base64_decode(data);
    let s = text(data);
    assert_eq!(
        encoding::url_decode(&encoding::url_encode(&s)),
        s,
        "url round trip"
    );
    let _ = encoding::url_decode(&s);
    for (algo, len) in [(0, 32), (1, 40), (2, 64), (3, 128)] {
        let h = hash::compute_hash(data, algo);
        assert!(h.len() == len && h.bytes().all(|b| b.is_ascii_hexdigit()));
    }
    for algo in [-1, 4, i32::MIN, i32::MAX] {
        assert!(!hash::compute_hash(data, algo).is_empty());
    }
    let esc = take_text(unsafe { crate::npc_regex_escape(s.as_ptr().cast(), s.len()) });
    let esc = String::from_utf8(esc).expect("escape is UTF-8");
    // Past the regex size limit the search code finds nothing; check compiled ones only.
    // Anchored: unanchored, a long repetitive literal is a quadratic search (73 KB: 14 s).
    let whole = format!(r"\A(?:{esc})\z");
    if let (false, Ok(re)) = (s.is_empty(), regex::Regex::new(&whole)) {
        assert!(re.is_match(&s), "escape");
    }
}

// ── Line tools ────────────────────────────────────────────

fn split_out(out: &str, lines_empty: bool) -> Vec<&str> {
    if lines_empty {
        assert!(out.is_empty());
        Vec::new()
    } else {
        out.split('\n').collect()
    }
}

pub fn text_ops(data: &[u8]) {
    let (opt, rest) = split1(data);
    let s = text(rest);
    let lines: Vec<&str> = s.lines().collect();
    let none = lines.is_empty();
    let mut sorted_in = lines.clone();
    sorted_in.sort_unstable();
    for mode in [-1, 0, 1, 2, 3, 4, 5, 6, i32::MIN, i32::MAX] {
        let out = text_ops::sort_lines(&s, mode);
        let mut got = split_out(&out, none);
        if mode == 4 {
            assert!(got.windows(2).all(|w| w[0].len() <= w[1].len()), "len sort");
        }
        got.sort_unstable();
        assert_eq!(got, sorted_in, "sort mode {mode} lost or made a line");
        let _ = text_ops::convert_case(&s, mode);
        let _ = text_ops::trim_lines(&s, mode);
        let _ = text_ops::remove_empty_lines(&s, mode);
        let _ = text_ops::remove_duplicates(&s, mode);
    }
    let uniq = text_ops::remove_duplicates(&s, 0);
    let mut u = split_out(&uniq, none);
    u.sort_unstable();
    let n = u.len();
    u.dedup();
    assert_eq!(n, u.len(), "duplicate left");
    let reversed = text_ops::reverse_lines(&s);
    let mut rev = split_out(&reversed, none);
    rev.reverse();
    assert_eq!(rev, lines, "reverse");
    let trimmed = text_ops::trim_lines(&s, 2);
    for (a, b) in split_out(&trimmed, none).iter().zip(&lines) {
        assert_eq!(*a, b.trim());
    }
    let sep: String = s.chars().take((opt % 4) as usize).collect();
    let joined = take_text(unsafe {
        let c = CString::new(sep.replace('\0', "")).unwrap();
        crate::npc_join_lines(s.as_ptr().cast(), s.len(), c.as_ptr())
    });
    assert!(std::str::from_utf8(&joined).is_ok());
    for tw in [-1, 0, 1, 2, 4, 8, i32::MAX] {
        let tabs =
            take_text(unsafe { crate::npc_convert_whitespace(s.as_ptr().cast(), s.len(), tw, 0) });
        assert!(!tabs.contains(&b'\t'), "tab left after tab_to_space");
        let spaces =
            take_text(unsafe { crate::npc_convert_whitespace(s.as_ptr().cast(), s.len(), tw, 1) });
        assert!(spaces.len() <= s.len(), "space_to_tab grew the text");
    }
    let up = take_text(unsafe { crate::npc_convert_case(s.as_ptr().cast(), s.len(), 3) });
    assert!(std::str::from_utf8(&up).is_ok());
}

// ── Search and replace ────────────────────────────────────

/// Spans in bounds, ordered, disjoint, and on char boundaries in UTF-8.
fn check_spans(hay: &[u8], spans: &[(usize, usize)], what: &str) {
    let utf8 = std::str::from_utf8(hay).ok();
    let mut prev: Option<(usize, usize)> = None;
    for &(s, e) in spans {
        assert!(
            s <= e && e <= hay.len(),
            "{what}: span {s}..{e} of {}",
            hay.len()
        );
        if let Some(t) = utf8 {
            assert!(
                t.is_char_boundary(s) && t.is_char_boundary(e),
                "{what}: {s}..{e} splits a char"
            );
        }
        if let Some((ps, pe)) = prev {
            assert!(
                pe <= s && (ps, pe) != (s, e),
                "{what}: {ps}..{pe} then {s}..{e}"
            );
        }
        prev = Some((s, e));
    }
}

pub fn search(data: &[u8]) {
    if data.len() < 4 {
        return;
    }
    let (flags, plen, from_b, to_b) = (data[0], data[1] as usize, data[2], data[3]);
    let rest = &data[4..];
    let plen = plen.min(rest.len());
    let pattern = text(&rest[..plen]).replace('\0', "");
    let raw = &rest[plen..];
    let hay = text(raw);
    let (is_regex, cs, ww) = (flags & 1 != 0, flags & 2 != 0, flags & 4 != 0);
    let pat_c = CString::new(pattern.clone()).unwrap();
    let flag = |b: bool| b as libc::c_int;

    let spans = take_spans(unsafe {
        crate::npc_find_all(
            hay.as_ptr().cast(),
            hay.len(),
            pat_c.as_ptr(),
            flag(is_regex),
            flag(cs),
            flag(ww),
        )
    });
    check_spans(hay.as_bytes(), &spans, "find_all");
    if !ww {
        assert_eq!(
            search::count_matches(&hay, &pattern, is_regex, cs),
            spans.len(),
            "count vs find_all"
        );
    }
    if !is_regex && cs && !ww {
        for &(s, e) in &spans {
            assert_eq!(&hay[s..e], pattern, "literal match text");
        }
    }

    // Find Next on the raw buffer, which may hold any bytes.
    let len = raw.len();
    let from = from_b as usize * len / 255;
    let to = from + (len - from) * to_b as usize / 255;
    let limit = match flags >> 4 {
        0 => usize::MAX,
        n => n as usize,
    };
    let ff = take_spans(unsafe {
        crate::npc_find_from(
            raw.as_ptr().cast(),
            len,
            pat_c.as_ptr(),
            flag(is_regex),
            flag(cs),
            from,
            to,
            limit,
        )
    });
    check_spans(raw, &ff, "find_from");
    assert!(ff.len() <= limit);
    // find_from moves `to` forward onto a char boundary.
    let mut to_b = to.min(len);
    while to_b < len && raw[to_b] & 0xC0 == 0x80 {
        to_b += 1;
    }
    assert!(ff
        .iter()
        .all(|&(s, _)| s >= from && (s < to_b || (s == to_b && to_b == len))));
    let str_regex_ok = (!is_regex && cs)
        || regex::RegexBuilder::new(&if is_regex {
            pattern.clone()
        } else {
            regex::escape(&pattern)
        })
        .case_insensitive(!cs)
        .build()
        .is_ok();
    if std::str::from_utf8(raw).is_ok() && !ww && str_regex_ok {
        let all = search::find_from(raw, &pattern, is_regex, cs, 0, len, usize::MAX);
        assert_eq!(all, spans, "find_from over the whole text vs find_all");
    }

    let repl = if flags & 8 != 0 { "$0[$1]$$" } else { "<>" };
    let replaced = search::replace_all(&hay, &pattern, repl, is_regex, cs);
    if !is_regex && cs && !pattern.is_empty() {
        assert_eq!(replaced, hay.replace(&pattern, repl), "literal replace");
    }
    if is_regex && str_regex_ok && !pattern.is_empty() {
        let all = take_spans(search::find_all(&hay, &pattern, true, cs, false));
        let by_spans = search::replace_spans(&hay, &pattern, cs, repl, &all);
        assert_eq!(by_spans.as_deref(), Some(replaced.as_str()), "spans vs all");
        let some: Vec<_> = all.iter().copied().step_by(2).collect();
        let _ = search::replace_spans(&hay, &pattern, cs, repl, &some);
    }
    let bogus = [(from, to), (to, from), (0, len), (len, usize::MAX)];
    let _ = search::replace_spans(&hay, &pattern, cs, repl, &bogus);

    // The linear literal search against the regex it stands in for, at the
    // pattern's length and repeated past LONG_NEEDLE. Kept to sizes where the
    // regex's own quadratic case stays fast.
    if !is_regex && !pattern.is_empty() {
        let long = pattern.repeat(crate::literal_search::LONG_NEEDLE / pattern.len() + 1);
        for needle in [pattern.as_str(), long.as_str()] {
            let lit = regex::escape(needle);
            if hay.len().saturating_mul(needle.len()) <= 2_000_000 {
                let pat = if ww {
                    format!(r"\b(?:{lit})\b")
                } else {
                    lit.clone()
                };
                if let Ok(re) = regex::RegexBuilder::new(&pat)
                    .case_insensitive(!cs)
                    .size_limit(1 << 26)
                    .build()
                {
                    let want: Vec<_> = re.find_iter(&hay).map(|m| (m.start(), m.end())).collect();
                    let got = crate::literal_search::spans(hay.as_bytes(), needle, !cs, ww);
                    assert_eq!(got, want, "linear literal vs regex");
                }
            }
            if raw.len().saturating_mul(needle.len()) <= 2_000_000 {
                if let Ok(re) = regex::bytes::RegexBuilder::new(&lit)
                    .case_insensitive(true)
                    .size_limit(1 << 26)
                    .build()
                {
                    let want: Vec<_> = re.find_iter(raw).map(|m| (m.start(), m.end())).collect();
                    let got = crate::literal_search::spans(raw, needle, true, false);
                    assert_eq!(got, want, "linear literal vs regex on raw bytes");
                }
            }
        }
    }
}

// ── Line diff ─────────────────────────────────────────────

pub fn diff(data: &[u8]) {
    let (cut, rest) = split1(data);
    let k = cut as usize * rest.len() / 255;
    let (l, r) = (text(&rest[..k]), text(&rest[k..]));
    let (lp, rp) = (l.as_ptr().cast(), r.as_ptr().cast());
    let exact = unsafe { crate::npc_diff(lp, l.len(), rp, r.len()) };
    assert_eq!(exact.cut_short, 0, "npc_diff has no time limit");
    diff_covers(exact, &l, &r);
    // Cut short or not, a limited diff still rebuilds both sides.
    diff_covers(
        unsafe { crate::npc_diff_limited(lp, l.len(), rp, r.len(), 1) },
        &l,
        &r,
    );
}

fn diff_covers(d: crate::DiffResult, l: &str, r: &str) {
    let lines = if d.count == 0 {
        &[][..]
    } else {
        unsafe { std::slice::from_raw_parts(d.lines, d.count) }
    };
    let (mut left, mut right) = (String::new(), String::new());
    let (mut ln, mut rn, mut added, mut removed) = (0, 0, 0, 0);
    for x in lines {
        let t = unsafe { CStr::from_ptr(x.text) }
            .to_str()
            .expect("diff text is UTF-8");
        match x.tag {
            0 => {
                ln += 1;
                rn += 1;
                assert_eq!((x.left_line, x.right_line), (ln, rn));
                left.push_str(t);
                right.push_str(t);
            }
            1 => {
                rn += 1;
                added += 1;
                assert_eq!((x.left_line, x.right_line), (0, rn));
                right.push_str(t);
            }
            2 => {
                ln += 1;
                removed += 1;
                assert_eq!((x.left_line, x.right_line), (ln, 0));
                left.push_str(t);
            }
            t => panic!("tag {t}"),
        }
    }
    assert_eq!(
        (d.added, d.removed, d.changed),
        (added, removed, added.min(removed))
    );
    if !l.contains('\0') && !r.contains('\0') {
        let strip = |s: &str| s.replace(['\n', '\r'], "");
        assert_eq!(strip(&left), strip(l), "left side not rebuilt");
        assert_eq!(strip(&right), strip(r), "right side not rebuilt");
    }
    unsafe { crate::npc_free_diff(d) };
}

// ── SQL formatter ─────────────────────────────────────────

const DIALECTS: [&str; 10] = [
    "ansi", "postgres", "mysql", "mssql", "sqlite", "plsql", "generic", "tsql", "", "bogus",
];

/// What formatting must keep, `AS` aside (the AST printer may add it).
fn sql_tokens(s: &str, dialect: &str) -> Vec<String> {
    // Trailing whitespace at the end of the text is not part of the SQL.
    let mut v = sql_fmt::token_signature(s.trim_end(), sql_fmt::lex_rules(dialect));
    v.retain(|t| t != "as");
    v
}

pub fn sql(data: &[u8]) {
    let (opt, rest) = split1(data);
    let s = text(rest);
    let dialect = DIALECTS[opt as usize % DIALECTS.len()];
    let indent = (opt >> 4) as usize;
    let upper = opt & 8 != 0;
    let want = sql_tokens(&s, dialect);
    for compact in [false, true] {
        let out = if compact {
            sql_fmt::format_sql_compact(&s, indent, upper, dialect)
        } else {
            sql_fmt::format_sql_dialect(&s, indent, upper, dialect)
        };
        sql_fmt::check_sig_tokens(&out, &s, sql_fmt::lex_rules(dialect));
        if s.contains(sql_fmt::FALLBACK_NOTE) || s.contains("__NP_") {
            continue;
        }
        let body = out.replace(sql_fmt::FALLBACK_NOTE, "");
        assert_eq!(
            sql_tokens(&body, dialect),
            want,
            "{dialect} compact={compact}: formatting changed the SQL\n{out}"
        );
    }
}

// ── JSON ──────────────────────────────────────────────────

pub fn json(data: &[u8]) {
    let (opt, rest) = split1(data);
    let indent = (opt % 17) as usize;
    let cap = [0u64, 1, 64, 4096, u64::MAX][(opt >> 5) as usize % 5];
    let mut ok: libc::c_int = -1;
    let capped = take_text(unsafe {
        crate::npc_format_json_capped(
            rest.as_ptr().cast(),
            rest.len(),
            indent as i32,
            cap,
            &mut ok,
        )
    });
    assert!(ok == 0 || ok == 1);
    assert!(std::str::from_utf8(&capped).is_ok());
    if ok == 1 {
        assert!(capped.len() as u64 <= cap, "capped output over the cap");
    }

    let s = text(rest);
    let err = json_fmt::json_parse_error(&s);
    let pretty = json_fmt::format_json(&s, indent);
    let mini = json_fmt::minify_json(&s);
    let (fixed, _) = json_fmt::fix_json_with_report(&s);
    if err.is_empty() {
        if json_fmt::format_refusal(&s, indent, false).is_empty() {
            assert!(
                json_fmt::json_parse_error(&pretty).is_empty(),
                "format broke JSON"
            );
            assert_eq!(
                json_fmt::format_json(&pretty, indent),
                pretty,
                "format not idempotent"
            );
            assert_eq!(
                json_fmt::minify_json(&pretty),
                mini,
                "minify(format) != minify"
            );
        }
        assert!(
            json_fmt::json_parse_error(&mini).is_empty(),
            "minify broke JSON"
        );
        assert_eq!(fixed, s, "repair touched valid JSON");
    } else {
        assert!(err.contains("line "), "error without a position: {err}");
        assert_eq!(pretty, s, "format changed invalid JSON");
        assert_eq!(mini, s, "minify changed invalid JSON");
        if fixed != s {
            assert!(
                json_fmt::json_parse_error(&fixed).is_empty(),
                "repair left invalid JSON"
            );
        }
    }
}

// ── HTML formatter ────────────────────────────────────────

fn skeleton(s: &str) -> Vec<u8> {
    s.bytes().filter(|&c| !html_fmt::is_ws(c)).collect()
}

pub fn html(data: &[u8]) {
    let (opt, rest) = split1(data);
    let s = text(rest);
    let indent = (opt % 9) as usize;
    let pretty = html_fmt::format_html_report(&s, indent);
    let mini = html_fmt::minify_html_report(&s);
    if let Some(msg) = &pretty.message {
        assert_eq!(pretty.text, s, "declined but changed");
        assert!(msg.contains("line "), "decline without a position: {msg}");
        assert!(mini.message.is_some() && mini.text == s, "minify disagrees");
        return;
    }
    assert!(mini.message.is_none(), "minify declined, format did not");
    for out in [&pretty.text, &mini.text] {
        assert_eq!(skeleton(out), skeleton(&s), "non-whitespace bytes changed");
    }
    let again = html_fmt::format_html_report(&pretty.text, indent);
    assert!(
        again.message.is_none() && again.text == pretty.text,
        "format not idempotent"
    );
    let again = html_fmt::minify_html_report(&mini.text);
    assert!(
        again.message.is_none() && again.text == mini.text,
        "minify not idempotent"
    );
    assert_eq!(html_fmt::minify_html_report(&pretty.text).text, mini.text);
}

// ── Bracket fixer ─────────────────────────────────────────

fn is_bracket(c: char) -> bool {
    matches!(c, '(' | ')' | '[' | ']' | '{' | '}')
}

/// The first broken invariant as (class, detail); shared with `fuzz::bracket_props`.
pub fn brackets_check(x: &str) -> Option<(String, String)> {
    let full = bracket_fix::fix_brackets_full(x);
    let out = full.text;
    let changed = out != x;
    if changed && !full.report.contains("line ") {
        return Some(("fix: report does not say where".into(), full.report));
    }
    let ok = |s: &str| {
        !bracket_fix::check_brackets(s)
            .lines()
            .any(|l| l.starts_with("line "))
    };
    if changed && !ok(&out) {
        return Some((
            "fix: result fails its own check".into(),
            bracket_fix::check_brackets(&out),
        ));
    }
    let strip = |s: &str| s.chars().filter(|&c| !is_bracket(c)).collect::<String>();
    if strip(&out) != strip(x) {
        return Some(("fix: changed/reordered a NON-bracket character".into(), out));
    }
    let again = bracket_fix::fix_brackets(&out);
    if again != out {
        return Some(("fix: not idempotent".into(), again));
    }
    None
}

pub fn brackets(data: &[u8]) {
    let s = text(data);
    let _ = bracket_fix::fix_brackets_report(&s);
    if let Some((class, detail)) = brackets_check(&s) {
        panic!("{class}: {detail}");
    }
}

// ── Word / Excel / OpenDocument ───────────────────────────

/// Zip parts that hold the XML the readers parse, by format.
const OFFICE_LAYOUTS: &[(&str, &[(&str, &str)])] = &[
    (
        "word/document.xml",
        &[
            (
                "[Content_Types].xml",
                r#"<?xml version="1.0"?><Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types"><Override PartName="/word/document.xml" ContentType="application/vnd.openxmlformats-officedocument.wordprocessingml.document.main+xml"/></Types>"#,
            ),
            (
                "_rels/.rels",
                r#"<?xml version="1.0"?><Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships"><Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument" Target="word/document.xml"/></Relationships>"#,
            ),
        ],
    ),
    (
        "xl/worksheets/sheet1.xml",
        &[
            (
                "[Content_Types].xml",
                r#"<?xml version="1.0"?><Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types"><Override PartName="/xl/workbook.xml" ContentType="application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml"/></Types>"#,
            ),
            (
                "_rels/.rels",
                r#"<?xml version="1.0"?><Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships"><Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument" Target="xl/workbook.xml"/></Relationships>"#,
            ),
            (
                "xl/workbook.xml",
                r#"<?xml version="1.0"?><workbook xmlns="http://schemas.openxmlformats.org/spreadsheetml/2006/main" xmlns:r="http://schemas.openxmlformats.org/officeDocument/2006/relationships"><sheets><sheet name="S" sheetId="1" r:id="rId1"/></sheets></workbook>"#,
            ),
            (
                "xl/_rels/workbook.xml.rels",
                r#"<?xml version="1.0"?><Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships"><Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet" Target="worksheets/sheet1.xml"/><Relationship Id="rId2" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/sharedStrings" Target="sharedStrings.xml"/></Relationships>"#,
            ),
            (
                "xl/sharedStrings.xml",
                r#"<?xml version="1.0"?><sst xmlns="http://schemas.openxmlformats.org/spreadsheetml/2006/main"><si><t>a</t></si><si><r><t>b</t></r></si></sst>"#,
            ),
        ],
    ),
    (
        "content.xml",
        &[
            ("mimetype", "application/vnd.oasis.opendocument.spreadsheet"),
            (
                "META-INF/manifest.xml",
                r#"<?xml version="1.0"?><manifest:manifest xmlns:manifest="urn:oasis:names:tc:opendocument:xmlns:manifest:1.0"><manifest:file-entry manifest:full-path="/" manifest:media-type="application/vnd.oasis.opendocument.spreadsheet"/></manifest:manifest>"#,
            ),
        ],
    ),
    (
        "content.xml",
        &[
            ("mimetype", "application/vnd.oasis.opendocument.text"),
            (
                "META-INF/manifest.xml",
                r#"<?xml version="1.0"?><manifest:manifest xmlns:manifest="urn:oasis:names:tc:opendocument:xmlns:manifest:1.0"><manifest:file-entry manifest:full-path="/" manifest:media-type="application/vnd.oasis.opendocument.text"/></manifest:manifest>"#,
            ),
        ],
    ),
];

/// A valid stored zip of `layout` around `xml`, so mutations hit the XML, not CRCs.
pub fn office_container(layout: usize, xml: &[u8]) -> Vec<u8> {
    let (main, parts) = OFFICE_LAYOUTS[layout % OFFICE_LAYOUTS.len()];
    let mut w = zip::ZipWriter::new(std::io::Cursor::new(Vec::new()));
    let opts =
        zip::write::SimpleFileOptions::default().compression_method(zip::CompressionMethod::Stored);
    for (name, body) in parts.iter().copied().chain([(main, "")]) {
        w.start_file(name, opts).expect("zip entry");
        let body = if name == main { xml } else { body.as_bytes() };
        w.write_all(body).expect("zip write");
    }
    w.finish().expect("zip finish").into_inner()
}

fn valid_json(s: &str, what: &str) {
    let e = json_fmt::json_parse_error(s);
    assert!(e.is_empty(), "{what}: not valid JSON: {e}");
}

pub fn office(data: &[u8]) {
    let (opt, rest) = split1(data);
    let kind = [0, 1, 2, -1, 7][opt as usize % 5];
    let max = [0, 1, 3, 1000][(opt as usize >> 3) % 4];
    let file = if opt & 0x20 != 0 {
        office_container(opt as usize >> 6, rest)
    } else {
        rest.to_vec()
    };
    let lim = office::Limits::default();
    let read =
        take_text(unsafe { crate::npc_office_read(file.as_ptr().cast(), file.len(), kind, max) });
    valid_json(std::str::from_utf8(&read).expect("UTF-8"), "read");
    let k = (opt as usize * 7) % (file.len() + 1);
    let other = if opt & 0x20 != 0 {
        office_container(opt as usize >> 6, &rest[..k.min(rest.len())])
    } else {
        file[..k].to_vec()
    };
    valid_json(&office::diff_json(&other, &file, kind, &lim), "diff");
    let same = take_text(unsafe {
        crate::npc_office_diff(
            file.as_ptr().cast(),
            file.len(),
            file.as_ptr().cast(),
            file.len(),
            kind,
        )
    });
    valid_json(
        std::str::from_utf8(&same).expect("UTF-8"),
        "diff with itself",
    );
}

// ── Phonetic typing ───────────────────────────────────────

pub fn translit(data: &[u8]) {
    let (opt, rest) = split1(data);
    let (flags, rest) = split1(rest);
    let schemes = translit::SCHEMES;
    let id = match schemes.get(opt as usize) {
        Some(sc) => sc.id,
        None => ["", "xx", "hi ", "HI"][opt as usize % 4],
    };
    let input = text(rest);
    let j = translit::convert_json(id, &input, u32::from(flags));
    valid_json(&j, "convert");
    let _ = translit::word_chars(id);
    let (idc, inc) = (
        CString::new(id).unwrap(),
        CString::new(input.replace('\0', "")).unwrap(),
    );
    let p = unsafe { crate::npc_translit_convert(idc.as_ptr(), inc.as_ptr(), u32::from(flags)) };
    let s = unsafe { CStr::from_ptr(p) }
        .to_str()
        .expect("UTF-8")
        .to_string();
    unsafe { crate::npc_free_string(p) };
    valid_json(&s, "ffi convert");
}

// ── SSH key comment and passphrase ────────────────────────

pub fn keygen(data: &[u8]) {
    let (opt, rest) = split1(data);
    let nul = rest.iter().position(|&b| b == 0).unwrap_or(rest.len());
    let comment = CString::new(&rest[..nul]).unwrap();
    let tail = rest.get(nul + 1..).unwrap_or(&[]);
    // Encryption costs a bcrypt run: only now and then.
    let pass = if opt == 0xA5 { tail } else { &[][..] };
    let pass_end = pass.iter().position(|&b| b == 0).unwrap_or(pass.len());
    let pass = CString::new(&pass[..pass_end]).unwrap();
    let alg = match opt % 8 {
        0..=4 => 0,
        5 => 3,
        6 => -1,
        _ => 99,
    };
    let bits = if alg == 3 { 1024 } else { opt as i32 };
    let r = unsafe { crate::npc_ssh_keygen(alg, bits, comment.as_ptr(), pass.as_ptr()) };
    let utf8 = std::str::from_utf8(comment.as_bytes()).is_ok();
    if alg == 0 && utf8 {
        assert_eq!(r.ok, 1, "Ed25519 key failed");
        let pem = unsafe { std::slice::from_raw_parts(r.private_pem as *const u8, r.private_len) };
        assert!(pem.starts_with(b"-----BEGIN OPENSSH PRIVATE KEY-----"));
        let line = unsafe { std::slice::from_raw_parts(r.public_line as *const u8, r.public_len) };
        assert!(line.starts_with(b"ssh-ed25519 ") && line.ends_with(b"\n"));
    } else {
        assert_eq!(r.ok, 0, "alg {alg} bits {bits} should fail");
        assert!(!r.error_msg.is_null());
    }
    let msg = r.error_msg;
    unsafe {
        crate::npc_free_ssh_key(r);
        crate::npc_free_string(msg);
    }
}
