// SPDX-License-Identifier: GPL-3.0-or-later

//! Literal search in time linear in the text and the needle, for long needles.
//!
//! A case-insensitive (or whole-word) literal is otherwise searched as a regex
//! over the escaped needle. On a long needle that overlaps itself the regex
//! engine's lazy DFA runs out of room and its fallback is quadratic: a 4 KB
//! needle in 1 MB of repeated text took 13 s. Here the needle is matched with
//! KMP over characters compared by their simple case-folding class, the class
//! the regex engine itself builds for a case-insensitive literal, so the
//! matches are the ones the regex would report. Between candidates the regex
//! engine finds the next place the needle's first characters occur: a short
//! pattern it searches fast, so ordinary text is searched at its speed.

use regex_syntax::hir::{ClassUnicode, ClassUnicodeRange};
use std::collections::HashMap;

/// Needles from this many bytes on take the linear path.
pub const LONG_NEEDLE: usize = 256;

/// Characters of the needle the regex engine looks for between candidates.
const PREFIX_CHARS: usize = 64;

/// The key of a byte that does not start a valid UTF-8 sequence: no needle
/// character has it, so it matches nothing (as in the regex engine).
const NO_CHAR: u32 = u32::MAX;

/// The character starting at `i` and its length in bytes; `None` (length 1)
/// where no valid UTF-8 sequence starts.
#[inline]
fn decode(h: &[u8], i: usize) -> (Option<char>, usize) {
    let b0 = h[i];
    if b0 < 0x80 {
        return (Some(char::from(b0)), 1);
    }
    let (len, min, mut cp) = match b0 {
        0xC2..=0xDF => (2, 0x80, u32::from(b0 & 0x1F)),
        0xE0..=0xEF => (3, 0x800, u32::from(b0 & 0x0F)),
        0xF0..=0xF4 => (4, 0x1_0000, u32::from(b0 & 0x07)),
        _ => return (None, 1),
    };
    if i + len > h.len() {
        return (None, 1);
    }
    for &b in &h[i + 1..i + len] {
        if b & 0xC0 != 0x80 {
            return (None, 1);
        }
        cp = (cp << 6) | u32::from(b & 0x3F);
    }
    match char::from_u32(cp) {
        Some(c) if cp >= min => (Some(c), len),
        _ => (None, 1),
    }
}

/// Every character that matches `c` case-insensitively: its simple
/// case-folding class, built the way the regex engine builds it.
fn class_of(c: char) -> Vec<char> {
    let mut cls = ClassUnicode::new([ClassUnicodeRange::new(c, c)]);
    if cls.try_case_fold_simple().is_err() {
        return vec![c];
    }
    cls.iter().flat_map(|r| r.start()..=r.end()).collect()
}

/// Characters to keys: equal keys, equal characters (case-insensitively, the
/// smallest character of the class).
struct Keys {
    fold: bool,
    bmp: Vec<u32>,
    rest: HashMap<char, u32>,
}

impl Keys {
    fn new(fold: bool) -> Self {
        Keys {
            fold,
            bmp: Vec::new(),
            rest: HashMap::new(),
        }
    }

    #[inline]
    fn of(&mut self, c: char) -> u32 {
        if !self.fold {
            return u32::from(c);
        }
        if c.is_ascii() {
            // Classes with an ASCII letter hold its other case and at most
            // K (U+212A) or ſ (U+017F): the smallest is the capital.
            return u32::from(c.to_ascii_uppercase());
        }
        let cp = u32::from(c);
        if cp < 0x1_0000 {
            if self.bmp.is_empty() {
                self.bmp = vec![0; 0x1_0000];
            }
            let slot = &mut self.bmp[cp as usize];
            if *slot == 0 {
                *slot = smallest(c) + 1;
            }
            return *slot - 1;
        }
        *self.rest.entry(c).or_insert_with(|| smallest(c))
    }
}

fn smallest(c: char) -> u32 {
    class_of(c)
        .into_iter()
        .map(u32::from)
        .min()
        .unwrap_or(u32::from(c))
}

fn is_word(c: Option<char>) -> bool {
    c.is_some_and(regex_syntax::is_word_character)
}

/// The character that ends just before `i`, if a valid one does.
fn char_before(h: &[u8], i: usize) -> Option<char> {
    if i == 0 {
        return None;
    }
    let mut k = i - 1;
    while k > 0 && i - k < 4 && h[k] & 0xC0 == 0x80 {
        k -= 1;
    }
    match decode(h, k) {
        (Some(c), len) if k + len == i => Some(c),
        _ => None,
    }
}

/// Calls `found(start, end)` for each match of `needle` in `hay` that starts
/// at or after `from` (a character boundary), left to right and not
/// overlapping: what the regex engine's `find_iter` over the escaped needle
/// reports, case-insensitively when `fold`, and within `\b...\b` when
/// `whole_word`. Stops when `found` returns false.
pub fn for_each_match(
    hay: &[u8],
    needle: &str,
    fold: bool,
    whole_word: bool,
    from: usize,
    mut found: impl FnMut(usize, usize) -> bool,
) {
    if needle.is_empty() {
        return;
    }
    let mut keys = Keys::new(fold);
    let pat: Vec<u32> = needle.chars().map(|c| keys.of(c)).collect();
    let m = pat.len();
    // fail[i]: the longest proper border of pat[..=i].
    let mut fail = vec![0usize; m];
    let mut k = 0;
    for i in 1..m {
        while k > 0 && pat[i] != pat[k] {
            k = fail[k - 1];
        }
        if pat[i] == pat[k] {
            k += 1;
        }
        fail[i] = k;
    }
    // Every match starts where the needle's first characters do.
    let prefix: String = needle.chars().take(PREFIX_CHARS).collect();
    let next_start = regex::bytes::RegexBuilder::new(&regex::escape(&prefix))
        .case_insensitive(fold)
        .build()
        .ok();
    // Start offsets of the last m characters read.
    let mut starts = vec![0usize; m];
    let mut read = 0usize;
    let mut q = 0usize;
    let mut i = from;
    while i < hay.len() {
        if q == 0 {
            if let Some(re) = &next_start {
                match re.find_at(hay, i) {
                    Some(m) => i = m.start(),
                    None => return,
                }
            }
        }
        let (c, len) = decode(hay, i);
        let key = c.map_or(NO_CHAR, |c| keys.of(c));
        while q > 0 && pat[q] != key {
            q = fail[q - 1];
        }
        if pat[q] == key {
            q += 1;
        }
        starts[read % m] = i;
        read += 1;
        i += len;
        if q == m {
            let start = starts[(read - m) % m];
            let ok = !whole_word || {
                let next = if i < hay.len() {
                    decode(hay, i).0
                } else {
                    None
                };
                is_word(char_before(hay, start)) != is_word(decode(hay, start).0)
                    && is_word(char_before(hay, i)) != is_word(next)
            };
            if ok {
                if !found(start, i) {
                    return;
                }
                q = 0;
            } else {
                q = fail[m - 1];
            }
        }
    }
}

/// All matches, as `for_each_match` reports them from the start.
pub fn spans(hay: &[u8], needle: &str, fold: bool, whole_word: bool) -> Vec<(usize, usize)> {
    let mut out = Vec::new();
    for_each_match(hay, needle, fold, whole_word, 0, |s, e| {
        out.push((s, e));
        true
    });
    out
}

#[cfg(test)]
mod tests {
    use super::*;
    use regex::RegexBuilder;

    fn by_regex(hay: &str, needle: &str, fold: bool, whole_word: bool) -> Vec<(usize, usize)> {
        let lit = regex::escape(needle);
        let pat = if whole_word {
            format!(r"\b(?:{lit})\b")
        } else {
            lit
        };
        let re = RegexBuilder::new(&pat)
            .case_insensitive(fold)
            .size_limit(1 << 30)
            .build()
            .expect("compiles");
        re.find_iter(hay).map(|m| (m.start(), m.end())).collect()
    }

    fn by_regex_bytes(hay: &[u8], needle: &str) -> Vec<(usize, usize)> {
        let re = regex::bytes::RegexBuilder::new(&regex::escape(needle))
            .case_insensitive(true)
            .build()
            .expect("compiles");
        re.find_iter(hay).map(|m| (m.start(), m.end())).collect()
    }

    #[test]
    fn keys_agree_with_the_regex_case_classes() {
        // Every member of a class has the class's key.
        let mut keys = Keys::new(true);
        for cp in 0..=0x10_FFFFu32 {
            let Some(c) = char::from_u32(cp) else {
                continue;
            };
            let class = class_of(c);
            if class.len() < 2 {
                continue;
            }
            let k = keys.of(c);
            for &other in &class {
                assert_eq!(keys.of(other), k, "{c:?} and {other:?}");
            }
        }
    }

    #[test]
    fn same_matches_as_the_regex_on_case_classes() {
        let cases: &[(&str, &str)] = &[
            ("Kelvin \u{212A} k K", "k"),
            ("long \u{017F} s S", "s"),
            ("ΣΑΣ σας ςσΣ", "σας"),
            ("Straße STRASSE strasse \u{1E9E}", "straße"),
            ("İstanbul ıi I i", "i"),
            ("नमस्ते नमस्ते", "नमस्ते"),
            ("aaaaaaaaaa", "aaa"),
            ("abababab", "abab"),
            ("", "x"),
            ("x", "xx"),
        ];
        for &(hay, needle) in cases {
            for ww in [false, true] {
                for fold in [true, false] {
                    assert_eq!(
                        spans(hay.as_bytes(), needle, fold, ww),
                        by_regex(hay, needle, fold, ww),
                        "{hay:?} / {needle:?} fold={fold} ww={ww}"
                    );
                }
            }
        }
    }

    #[test]
    fn whole_word_next_to_punctuation_and_overlaps() {
        for (hay, needle) in [
            ("aa aaa aa", "aa"),
            ("x+y +y y+", "+y"),
            ("_ab ab_ ab", "ab"),
            ("abab ab", "ab"),
            ("ab ab", "ab ab"),
            ("ab abab ab ab", "ab ab"),
        ] {
            assert_eq!(
                spans(hay.as_bytes(), needle, true, true),
                by_regex(hay, needle, true, true),
                "{hay:?} / {needle:?}"
            );
        }
    }

    #[test]
    fn invalid_utf8_matches_nothing_as_in_the_regex() {
        let hay: &[u8] = b"ab\xffAB\xe2\x84ab\xc5\xbf\xed\xa0\x80aB\xf0\x9f\x98";
        for needle in ["ab", "b", "s", "\u{017F}"] {
            assert_eq!(
                spans(hay, needle, true, false),
                by_regex_bytes(hay, needle),
                "{needle:?}"
            );
        }
    }

    #[test]
    fn random_texts_agree_with_the_regex() {
        // Letters with case partners outside ASCII, so a wrong key shows.
        let alphabet: Vec<char> = "aAkK\u{212A}sS\u{017F}σΣς ß\u{1E9E}.-_1नम"
            .chars()
            .collect();
        let mut seed = 0x9E37_79B9_7F4A_7C15u64;
        let mut next = |n: usize| {
            seed ^= seed << 13;
            seed ^= seed >> 7;
            seed ^= seed << 17;
            (seed % n as u64) as usize
        };
        // Half the time three letters, so needles overlap themselves.
        let tiny: Vec<char> = "aAb".chars().collect();
        for round in 0..8000 {
            let abc = if round % 2 == 0 { &alphabet } else { &tiny };
            let hay: String = (0..next(60)).map(|_| abc[next(abc.len())]).collect();
            let needle: String = (0..1 + next(6)).map(|_| abc[next(abc.len())]).collect();
            for ww in [false, true] {
                for fold in [true, false] {
                    assert_eq!(
                        spans(hay.as_bytes(), &needle, fold, ww),
                        by_regex(&hay, &needle, fold, ww),
                        "{hay:?} / {needle:?} fold={fold} ww={ww}"
                    );
                }
            }
        }
    }

    #[test]
    fn long_needles_past_the_prefix_agree_with_the_regex() {
        // Needles longer than the prefix the regex engine looks for, in texts
        // made of mutated pieces of them: many candidates that fail late.
        let alphabet: Vec<char> = "aAbB kK\u{212A}".chars().collect();
        let mut seed = 0x2545_F491_4F6C_DD1Du64;
        let mut next = |n: usize| {
            seed ^= seed << 13;
            seed ^= seed >> 7;
            seed ^= seed << 17;
            (seed % n as u64) as usize
        };
        for round in 0..600 {
            // Half the needles repeat a short unit and end differently, so a
            // long partial match fails and a later one, overlapping it, holds.
            let needle: Vec<char> = if round % 2 == 0 {
                (0..PREFIX_CHARS + 1 + next(90))
                    .map(|_| alphabet[next(alphabet.len())])
                    .collect()
            } else {
                let unit: Vec<char> = (0..1 + next(4)).map(|_| alphabet[next(3)]).collect();
                let mut v: Vec<char> = unit
                    .iter()
                    .copied()
                    .cycle()
                    .take(PREFIX_CHARS + 1 + next(60))
                    .collect();
                v.extend((0..next(3)).map(|_| alphabet[next(alphabet.len())]));
                v
            };
            let mut hay = String::new();
            while hay.chars().count() < 1500 {
                match next(4) {
                    0 => hay.push(alphabet[next(alphabet.len())]),
                    1 => hay.extend(needle.iter()),
                    _ => {
                        let cut = next(needle.len());
                        hay.extend(needle[..cut].iter().map(|c| {
                            if next(9) == 0 {
                                alphabet[next(alphabet.len())]
                            } else {
                                *c
                            }
                        }));
                    }
                }
            }
            let needle: String = needle.into_iter().collect();
            for ww in [false, true] {
                for fold in [true, false] {
                    assert_eq!(
                        spans(hay.as_bytes(), &needle, fold, ww),
                        by_regex(&hay, &needle, fold, ww),
                        "{hay:?} / {needle:?} fold={fold} ww={ww}"
                    );
                }
            }
        }
    }

    #[test]
    fn long_repetitive_needles_take_linear_time() {
        let hay = "a".repeat(1 << 20);
        for n in [4096, 73_171] {
            let needle = "a".repeat(n);
            let t = std::time::Instant::now();
            let got = spans(hay.as_bytes(), &needle, true, false).len();
            assert_eq!(got, (1 << 20) / n);
            assert!(t.elapsed().as_millis() < 500, "{n}: {:?}", t.elapsed());
        }
    }

    #[test]
    fn from_starts_the_search_there() {
        let hay = "Ab ab AB";
        let mut got = Vec::new();
        for_each_match(hay.as_bytes(), "ab", true, false, 1, |s, e| {
            got.push((s, e));
            true
        });
        assert_eq!(got, vec![(3, 5), (6, 8)]);
    }
}
