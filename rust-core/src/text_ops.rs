// SPDX-License-Identifier: GPL-3.0-or-later

//! Text operations — sort, dedupe, trim, reverse, case conversion.
//! All operations are allocation-safe and handle huge inputs via iterators.

use std::cmp::Reverse;

/// Sort lines. mode: 0=asc, 1=desc, 2=int_asc, 3=int_desc, 4=len_asc, 5=len_desc
pub fn sort_lines(text: &str, mode: i32) -> String {
    let mut lines: Vec<&str> = text.lines().collect();

    match mode {
        0 => lines.sort_unstable_by_key(|s| s.to_lowercase()),
        1 => lines.sort_unstable_by_key(|s| Reverse(s.to_lowercase())),
        2 => lines.sort_unstable_by_key(|s| parse_int(s)),
        3 => lines.sort_unstable_by_key(|s| Reverse(parse_int(s))),
        4 => lines.sort_unstable_by_key(|s| s.len()),
        5 => lines.sort_unstable_by_key(|s| Reverse(s.len())),
        _ => lines.sort_unstable(),
    }

    lines.join("\n")
}

/// Remove duplicates. mode: 0=all, 1=consecutive only
pub fn remove_duplicates(text: &str, mode: i32) -> String {
    let lines: Vec<&str> = text.lines().collect();

    if mode == 1 {
        // Consecutive only
        let mut result = Vec::with_capacity(lines.len());
        for line in &lines {
            if result.last().is_none_or(|last: &&str| *last != *line) {
                result.push(*line);
            }
        }
        result.join("\n")
    } else {
        // All duplicates
        let mut seen = std::collections::HashSet::with_capacity(lines.len());
        let mut result = Vec::with_capacity(lines.len());
        for line in &lines {
            if seen.insert(*line) {
                result.push(*line);
            }
        }
        result.join("\n")
    }
}

/// Remove empty lines. mode: 0=truly empty, 1=blank (whitespace-only too)
pub fn remove_empty_lines(text: &str, mode: i32) -> String {
    text.lines()
        .filter(|line| {
            if mode == 1 {
                !line.trim().is_empty()
            } else {
                !line.is_empty()
            }
        })
        .collect::<Vec<&str>>()
        .join("\n")
}

/// Trim lines. mode: 0=trailing, 1=leading, 2=both
pub fn trim_lines(text: &str, mode: i32) -> String {
    text.lines()
        .map(|line| match mode {
            0 => line.trim_end(),
            1 => line.trim_start(),
            _ => line.trim(),
        })
        .collect::<Vec<&str>>()
        .join("\n")
}

/// Reverse line order.
pub fn reverse_lines(text: &str) -> String {
    let mut lines: Vec<&str> = text.lines().collect();
    lines.reverse();
    lines.join("\n")
}

/// Join lines with separator.
pub fn join_lines(text: &str, separator: &str) -> String {
    text.lines().collect::<Vec<&str>>().join(separator)
}

/// Convert case. mode: 0=upper, 1=lower, 2=title, 3=sentence, 4=invert
pub fn convert_case(text: &str, mode: i32) -> String {
    match mode {
        0 => text.to_uppercase(),
        1 => text.to_lowercase(),
        2 => title_case(text),
        3 => sentence_case(text),
        4 => text
            .chars()
            .map(|c| {
                if c.is_uppercase() {
                    c.to_lowercase().collect::<String>()
                } else {
                    c.to_uppercase().collect::<String>()
                }
            })
            .collect(),
        _ => text.to_string(),
    }
}

/// Widest tab honoured: a width from a bad caller once asked for 2^64 spaces.
const MAX_TAB_WIDTH: usize = 256;

/// Convert whitespace. mode: 0=tab_to_space, 1=space_to_tab
pub fn convert_whitespace(text: &str, tab_width: usize, mode: i32) -> String {
    let spaces = " ".repeat(tab_width.clamp(1, MAX_TAB_WIDTH));
    if mode == 0 {
        text.replace('\t', &spaces)
    } else {
        text.replace(&spaces, "\t")
    }
}

fn title_case(text: &str) -> String {
    let mut result = String::with_capacity(text.len());
    let mut capitalize_next = true;
    for c in text.chars() {
        if capitalize_next && c.is_alphabetic() {
            result.extend(c.to_uppercase());
            capitalize_next = false;
        } else {
            result.push(if !capitalize_next && c.is_alphabetic() {
                c.to_lowercase().next().unwrap_or(c)
            } else {
                c
            });
            if c.is_whitespace() || c == '-' || c == '_' {
                capitalize_next = true;
            }
        }
    }
    result
}

/// Characters that end a sentence: Latin . ! ?, the Devanagari danda । and
/// double danda ॥, CJK full-width 。！？, Arabic ؟ and Urdu ۔, and a line break.
fn ends_sentence(c: char) -> bool {
    matches!(
        c,
        '.' | '!'
            | '?'
            | '\n'
            | '\u{0964}'
            | '\u{0965}'
            | '\u{3002}'
            | '\u{FF01}'
            | '\u{FF1F}'
            | '\u{061F}'
            | '\u{06D4}'
    )
}

fn sentence_case(text: &str) -> String {
    let mut result = String::with_capacity(text.len());
    let mut capitalize_next = true;
    for c in text.chars() {
        if capitalize_next && c.is_alphabetic() {
            result.extend(c.to_uppercase());
            capitalize_next = false;
        } else {
            // Every char of the lowercase form (İ lowercases to i + U+0307).
            result.extend(c.to_lowercase());
            if ends_sentence(c) {
                capitalize_next = true;
            }
        }
    }
    result
}

/// Line value for numeric sort. Devanagari digits (U+0966-U+096F) read as
/// 0-9, so "१२०" sorts as 120; a line that is not a number sorts last.
fn parse_int(s: &str) -> i64 {
    let t = s.trim();
    if t.is_ascii() {
        return t.parse::<i64>().unwrap_or(i64::MAX);
    }
    let mapped: String = t
        .chars()
        .map(|c| match c {
            '\u{0966}'..='\u{096F}' => char::from(b'0' + (c as u32 - 0x0966) as u8),
            _ => c,
        })
        .collect();
    mapped.parse::<i64>().unwrap_or(i64::MAX)
}

#[cfg(test)]
mod unicode_tests {
    use super::*;

    // Sentence case only ended sentences at . ! ? and a line break, so the
    // English after a Hindi danda (।) was lowercased like mid-sentence text.
    #[test]
    fn sentence_case_ends_at_danda() {
        assert_eq!(
            convert_case("नमस्ते। HELLO world। यह ठीक है॥ AND MORE", 3),
            "नमस्ते। Hello world। यह ठीक है॥ And more"
        );
        assert_eq!(
            convert_case("你好。HELLO！WORLD？OK", 3),
            "你好。Hello！World？Ok"
        );
        // ASCII unchanged.
        assert_eq!(
            convert_case("hello WORLD. second ONE! third? fourth\nfifth", 3),
            "Hello world. Second one! Third? Fourth\nFifth"
        );
        // A multi-char lowercase form is kept whole (İ -> i + U+0307).
        assert_eq!(convert_case("aBC \u{0130}X", 3), "Abc i\u{0307}x");
    }

    // Numeric sort read only ASCII digits: every Devanagari-numbered line
    // parsed as "not a number" and sank to the end in input order.
    #[test]
    fn numeric_sort_reads_devanagari_digits() {
        let input = "१२०\n९\n३५\n१००२\n";
        assert_eq!(sort_lines(input, 2), "९\n३५\n१२०\n१००२");
        assert_eq!(sort_lines(input, 3), "१००२\n१२०\n३५\n९");
        // Mixed scripts sort by value; ASCII unchanged.
        assert_eq!(sort_lines("10\n९\n-३\n2\n", 2), "-३\n2\n९\n10");
        assert_eq!(sort_lines("10\n9\n100\nx\n", 2), "9\n10\n100\nx");
    }
}

#[cfg(test)]
mod fuzz_found {
    use super::*;

    // Found by fuzz_api::text_ops: a negative tab width from the C side
    // became usize::MAX spaces, a capacity-overflow panic, and across the
    // FFI an abort of the whole editor.
    #[test]
    fn huge_or_zero_tab_width_is_clamped() {
        assert_eq!(
            convert_whitespace("a\tb", usize::MAX, 0).len(),
            3 + MAX_TAB_WIDTH - 1
        );
        assert_eq!(convert_whitespace("a\tb", 0, 0), "a b");
        assert_eq!(convert_whitespace("ab", 0, 1), "ab");
        let s = "x\ty";
        let r = unsafe { crate::npc_convert_whitespace(s.as_ptr().cast(), s.len(), -1, 0) };
        let out = unsafe { std::slice::from_raw_parts(r.text as *const u8, r.text_len) }.to_vec();
        unsafe { crate::npc_free_text_result(r) };
        assert_eq!(out, b"x y");
    }
}
