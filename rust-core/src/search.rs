// SPDX-License-Identifier: GPL-3.0-or-later

//! Search engine — literal and regex search, parallel for large texts.

use crate::literal_search::{self, LONG_NEEDLE};
use crate::SearchResult;
use aho_corasick::AhoCorasick;
use regex::RegexBuilder;
use std::ptr;

pub fn find_all(
    haystack: &str,
    needle: &str,
    is_regex: bool,
    case_sensitive: bool,
    whole_word: bool,
) -> SearchResult {
    if needle.is_empty() {
        return SearchResult {
            positions: ptr::null_mut(),
            lengths: ptr::null_mut(),
            count: 0,
        };
    }

    // Spans, not bare starts. Callers highlight a RANGE, and with a regex the
    // match length has nothing to do with the pattern length — Mark All used to
    // assume they were equal and painted `\d+` as three characters every time.
    let spans: Vec<(usize, usize)> = if is_regex {
        match RegexBuilder::new(needle)
            .case_insensitive(!case_sensitive)
            .build()
        {
            Ok(re) => re
                .find_iter(haystack)
                .map(|m| (m.start(), m.end()))
                .collect(),
            Err(_) => Vec::new(),
        }
    } else if whole_word && needle.len() >= LONG_NEEDLE {
        literal_search::spans(haystack.as_bytes(), needle, !case_sensitive, true)
    } else if whole_word {
        let pattern = format!(r"\b{}\b", regex::escape(needle));
        match RegexBuilder::new(&pattern)
            .case_insensitive(!case_sensitive)
            .build()
        {
            Ok(re) => re
                .find_iter(haystack)
                .map(|m| (m.start(), m.end()))
                .collect(),
            Err(_) => Vec::new(),
        }
    } else if case_sensitive {
        // Aho-Corasick for fast literal search
        match AhoCorasick::new([needle]) {
            Ok(ac) => ac
                .find_iter(haystack)
                .map(|m| (m.start(), m.end()))
                .collect(),
            Err(_) => Vec::new(),
        }
    } else if needle.len() >= LONG_NEEDLE {
        // Long needles: the regex below is quadratic on repetitive text.
        literal_search::spans(haystack.as_bytes(), needle, true, false)
    } else {
        // Searches the ORIGINAL haystack with a case-insensitive regex over the
        // escaped needle. The previous implementation lowercased the whole
        // haystack and returned offsets into that copy — but str::to_lowercase
        // is not length-preserving in UTF-8 (U+0130 grows 2->3 bytes, U+212A
        // shrinks 3->1, U+212B 3->2, U+1E9E 3->2), so a single such character
        // anywhere earlier in the file shifted every subsequent highlight, and
        // the error accumulated.
        match RegexBuilder::new(&regex::escape(needle))
            .case_insensitive(true)
            .build()
        {
            Ok(re) => re
                .find_iter(haystack)
                .map(|m| (m.start(), m.end()))
                .collect(),
            Err(_) => Vec::new(),
        }
    };

    spans_to_result(spans)
}

/// Matches that start in `from..to` (byte offsets, moved forward onto
/// character boundaries), at most `limit` of them, in order. The whole
/// haystack is the context: a regex sees what precedes `from` (`^`, `\b`),
/// and a match may run past `to`. After each match the search resumes at its
/// end (one character on for an empty match), so from a caret this finds
/// what Find Next from that caret finds. As in `find_iter` (and so as Count
/// and Replace All on the whole text), an empty match right where the
/// previous match ended is not a match of its own: `.*` on "ab" is one match.
///
/// Works on bytes: the editor's buffer is searched in place, without the
/// cost of validating tens of megabytes of UTF-8 on every Find Next.
/// Invalid sequences simply match nothing; an empty match never lands
/// inside a character.
pub fn find_from(
    haystack: &[u8],
    needle: &str,
    is_regex: bool,
    case_sensitive: bool,
    from: usize,
    to: usize,
    limit: usize,
) -> Vec<(usize, usize)> {
    let mut out = Vec::new();
    if needle.is_empty() || limit == 0 {
        return out;
    }
    let len = haystack.len();
    let is_boundary = |p: usize| p >= len || (haystack[p] & 0xC0) != 0x80;
    let boundary = |mut p: usize| {
        p = p.min(len);
        while !is_boundary(p) {
            p += 1;
        }
        p
    };
    let (from, to) = (boundary(from), boundary(to));
    if from > to || (from == to && to < len) {
        return out;
    }
    let in_range = |start: usize| start < to || (start == to && to == len);
    if !is_regex && case_sensitive {
        let Ok(ac) = AhoCorasick::new([needle]) else {
            return out;
        };
        let mut pos = from;
        while pos <= len && out.len() < limit {
            let input = aho_corasick::Input::new(haystack).span(pos..len);
            match ac.find(input) {
                Some(m) if in_range(m.start()) => {
                    out.push((m.start(), m.end()));
                    pos = m.end();
                }
                _ => break,
            }
        }
        return out;
    }
    if !is_regex && needle.len() >= LONG_NEEDLE {
        literal_search::for_each_match(haystack, needle, true, false, from, |s, e| {
            if !in_range(s) {
                return false;
            }
            out.push((s, e));
            out.len() < limit
        });
        return out;
    }
    let pattern = if is_regex {
        needle.to_string()
    } else {
        regex::escape(needle)
    };
    let Ok(re) = regex::bytes::RegexBuilder::new(&pattern)
        .case_insensitive(!case_sensitive)
        .build()
    else {
        return out;
    };
    if from == 0 {
        // The whole text from its start (Count, Replace All): the engine's
        // own iterator, much cheaper per match than restarting a search.
        for m in re.find_iter(haystack) {
            if out.len() >= limit || !in_range(m.start()) {
                break;
            }
            if m.start() == m.end() && !is_boundary(m.start()) {
                continue;
            }
            out.push((m.start(), m.end()));
        }
        return out;
    }
    let mut pos = from;
    let mut last_end: Option<usize> = None;
    while out.len() < limit && pos <= len {
        let Some(m) = re.find_at(haystack, pos) else {
            break;
        };
        if !in_range(m.start()) {
            break;
        }
        let empty = m.end() == m.start();
        if !(empty && (!is_boundary(m.start()) || last_end == Some(m.start()))) {
            out.push((m.start(), m.end()));
            last_end = Some(m.end());
        }
        pos = if empty {
            boundary(m.end() + 1)
        } else {
            m.end()
        };
        if empty && m.end() >= len {
            break;
        }
    }
    out
}

/// `find_from` for the FFI.
pub fn find_from_result(
    bytes: &[u8],
    needle: &str,
    is_regex: bool,
    case_sensitive: bool,
    from: usize,
    to: usize,
    limit: usize,
) -> SearchResult {
    spans_to_result(find_from(
        bytes,
        needle,
        is_regex,
        case_sensitive,
        from,
        to,
        limit,
    ))
}

/// `haystack` with each span (byte ranges of regex matches, in order, as
/// `find_from` reports them from the start) replaced by `replacement`
/// expanded against that match: one compiled regex and one pass over the
/// text, so each match has the context that found it. A span that is not one
/// of the engine's matches is left as it is. None when the pattern does not
/// compile.
pub fn replace_spans(
    haystack: &str,
    pattern: &str,
    case_sensitive: bool,
    replacement: &str,
    spans: &[(usize, usize)],
) -> Option<String> {
    let re = RegexBuilder::new(pattern)
        .case_insensitive(!case_sensitive)
        .build()
        .ok()?;
    let expands = replacement.contains('$');
    let mut out = String::with_capacity(haystack.len());
    let mut at = 0;
    let mut wanted = spans.iter().peekable();
    // Walk the engine's matches and the spans together (both in order): a
    // match that is the next span is replaced, any other is left alone.
    let mut replace = |start: usize, end: usize, out: &mut String, with: &dyn Fn(&mut String)| {
        while wanted.peek().is_some_and(|&&(s, _)| s < start) {
            wanted.next();
        }
        if wanted.peek() == Some(&&(start, end)) {
            wanted.next();
            out.push_str(&haystack[at..start]);
            with(out);
            at = end;
        }
        wanted.peek().is_some()
    };
    if expands {
        for caps in re.captures_iter(haystack) {
            let Some(m) = caps.get(0) else { continue };
            let more = replace(m.start(), m.end(), &mut out, &|o: &mut String| {
                caps.expand(replacement, o)
            });
            if !more {
                break;
            }
        }
    } else {
        for m in re.find_iter(haystack) {
            let more = replace(m.start(), m.end(), &mut out, &|o: &mut String| {
                o.push_str(replacement)
            });
            if !more {
                break;
            }
        }
    }
    out.push_str(&haystack[at..]);
    Some(out)
}

/// Hand the spans across the FFI as two parallel arrays. Both are reclaimed by
/// `npc_free_matches`, which must free exactly as many as this allocates.
fn spans_to_result(spans: Vec<(usize, usize)>) -> SearchResult {
    let count = spans.len();
    if count == 0 {
        return SearchResult {
            positions: ptr::null_mut(),
            lengths: ptr::null_mut(),
            count: 0,
        };
    }

    let mut starts: Vec<usize> = Vec::with_capacity(count);
    let mut lengths: Vec<usize> = Vec::with_capacity(count);
    for (start, end) in spans {
        starts.push(start);
        lengths.push(end - start);
    }

    let mut boxed_starts = starts.into_boxed_slice();
    let mut boxed_lengths = lengths.into_boxed_slice();
    let starts_ptr = boxed_starts.as_mut_ptr();
    let lengths_ptr = boxed_lengths.as_mut_ptr();
    std::mem::forget(boxed_starts);
    std::mem::forget(boxed_lengths);

    SearchResult {
        positions: starts_ptr,
        lengths: lengths_ptr,
        count,
    }
}

pub fn count_matches(haystack: &str, needle: &str, is_regex: bool, case_sensitive: bool) -> usize {
    if needle.is_empty() {
        return 0;
    }

    if is_regex {
        match RegexBuilder::new(needle)
            .case_insensitive(!case_sensitive)
            .build()
        {
            Ok(re) => re.find_iter(haystack).count(),
            Err(_) => 0,
        }
    } else if case_sensitive {
        let Ok(ac) = AhoCorasick::new([needle]) else {
            return 0;
        };
        ac.find_iter(haystack).count()
    } else if needle.len() >= LONG_NEEDLE {
        literal_search::spans(haystack.as_bytes(), needle, true, false).len()
    } else {
        // Same engine as find_all's case-insensitive branch. Counting a
        // lowercased copy usually agreed, but "usually" means the count and the
        // highlights could disagree on exactly the inputs where it matters.
        match RegexBuilder::new(&regex::escape(needle))
            .case_insensitive(true)
            .build()
        {
            Ok(re) => re.find_iter(haystack).count(),
            Err(_) => 0,
        }
    }
}

pub fn replace_all(
    haystack: &str,
    needle: &str,
    replacement: &str,
    is_regex: bool,
    case_sensitive: bool,
) -> String {
    if needle.is_empty() {
        return haystack.to_string();
    }

    if is_regex {
        match RegexBuilder::new(needle)
            .case_insensitive(!case_sensitive)
            .build()
        {
            Ok(re) => re.replace_all(haystack, replacement).into_owned(),
            Err(_) => haystack.to_string(),
        }
    } else if case_sensitive {
        haystack.replace(needle, replacement)
    } else if needle.len() >= LONG_NEEDLE {
        let mut out = String::with_capacity(haystack.len());
        let mut at = 0;
        for (s, e) in literal_search::spans(haystack.as_bytes(), needle, true, false) {
            out.push_str(&haystack[at..s]);
            out.push_str(replacement);
            at = e;
        }
        out.push_str(&haystack[at..]);
        out
    } else {
        // NoExpand is load-bearing, not decoration.
        //
        // This is a LITERAL replace that happens to be implemented with the
        // regex engine. Passing `&str` as the replacement makes the engine read
        // it as a substitution TEMPLATE, so `$100` parsed as capture group 100
        // and expanded to nothing — silently deleting the user's replacement.
        // `$var`, `${HOME}` and even `a$b` all lost text the same way. And
        // because Match case defaults to OFF, this was the branch that ran out
        // of the box, across every open tab.
        //
        // NoExpand disables template parsing entirely. Escaping `$` to `$$`
        // would also work but is one more rule to get right at every call site;
        // this makes expansion impossible rather than merely unlikely.
        // Past the regex size limit: nothing found, as in find_all (this panicked).
        let Ok(re) = RegexBuilder::new(&regex::escape(needle))
            .case_insensitive(true)
            .build()
        else {
            return haystack.to_string();
        };
        re.replace_all(haystack, regex::NoExpand(replacement))
            .into_owned()
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    // Copy the positions out, then release them exactly the way the FFI
    // consumer would (Vec::from_raw_parts — the mirror of find_all's
    // into_boxed_slice + forget).
    fn positions_of(result: SearchResult) -> Vec<usize> {
        if result.positions.is_null() || result.count == 0 {
            return Vec::new();
        }
        let starts = unsafe { Vec::from_raw_parts(result.positions, result.count, result.count) };
        if !result.lengths.is_null() {
            drop(unsafe { Vec::from_raw_parts(result.lengths, result.count, result.count) });
        }
        starts
    }

    /// (start, length) pairs — what a caller needs to highlight a range.
    fn spans_of(result: SearchResult) -> Vec<(usize, usize)> {
        if result.positions.is_null() || result.count == 0 {
            return Vec::new();
        }
        let starts = unsafe { Vec::from_raw_parts(result.positions, result.count, result.count) };
        let lengths = unsafe { Vec::from_raw_parts(result.lengths, result.count, result.count) };
        starts.into_iter().zip(lengths).collect()
    }

    // Count and Replace All compare find_from with find_iter (find_all): they
    // must agree, empty matches included, or every count doubles and Replace
    // All falls back to expanding match by match.
    // Case-insensitive literal search: an ASCII needle in ASCII text finds
    // exactly what it found before (Count's find_all, unchanged), from the
    // start and from any offset.
    #[test]
    fn ascii_case_insensitive_literal_is_unchanged() {
        let mut seed = 0x9E37_79B9u32;
        let mut next = |n: u32| {
            seed = seed.wrapping_mul(1_103_515_245).wrapping_add(12345);
            (seed >> 16) % n
        };
        const ALPHABET: &[u8] = b"aAbBkKsS _-.\n";
        for _ in 0..200 {
            let doc: String = (0..300)
                .map(|_| ALPHABET[next(ALPHABET.len() as u32) as usize] as char)
                .collect();
            let needle: String = (0..1 + next(3))
                .map(|_| ALPHABET[next(8) as usize] as char)
                .collect();
            let want: Vec<(usize, usize)> = spans_of(find_all(&doc, &needle, false, false, false))
                .into_iter()
                .map(|(st, len)| (st, st + len))
                .collect();
            let got = find_from(
                doc.as_bytes(),
                &needle,
                false,
                false,
                0,
                doc.len(),
                usize::MAX,
            );
            assert_eq!(got, want, "{needle:?} in {doc:?}");
            let from = next(doc.len() as u32) as usize;
            let tail: Vec<_> = want.iter().copied().filter(|&(st, _)| st >= from).collect();
            let got = find_from(
                doc.as_bytes(),
                &needle,
                false,
                false,
                from,
                doc.len(),
                usize::MAX,
            );
            assert_eq!(got, tail, "{needle:?} from {from} in {doc:?}");
        }
    }

    #[test]
    fn find_from_agrees_with_find_all() {
        let docs = [
            "ab\ncd\n",
            "line one  \nline two\t\n\n  \nend",
            "foo bar\r\nbaz\r\n",
            "xxoxoo o",
            "Kelvin k K kk Straße STRASSE",
            "",
            "a",
            "naïve café — naïve",
        ];
        let patterns = [
            (".*", true),
            ("[ \t]*$", true),
            ("(?m)[ \t]*$", true),
            ("(?m)^", true),
            ("o*", true),
            ("x?", true),
            ("\\b", true),
            ("(?m)$", true),
            ("\\w+", true),
            ("k", false),
            ("ss", false),
            ("ab", false),
            ("é", false),
        ];
        for doc in docs {
            for (pat, regex) in patterns {
                for cs in [true, false] {
                    let want = spans_of(find_all(doc, pat, regex, cs, false));
                    let got: Vec<(usize, usize)> =
                        find_from(doc.as_bytes(), pat, regex, cs, 0, doc.len(), usize::MAX)
                            .into_iter()
                            .map(|(a, b)| (a, b - a))
                            .collect();
                    assert_eq!(got, want, "{pat:?} (regex {regex}, cs {cs}) in {doc:?}");
                }
            }
        }
    }

    #[test]
    fn replace_spans_expands_each_match_with_one_regex() {
        let doc = "ab\ncd\n";
        let spans = find_from(doc.as_bytes(), ".*", true, true, 0, doc.len(), usize::MAX);
        assert_eq!(
            replace_spans(doc, ".*", true, "X", &spans).unwrap(),
            "X\nX\nX"
        );
        let doc = "one two\nthree four\n";
        let spans: Vec<(usize, usize)> = find_from(
            doc.as_bytes(),
            r"(\w+) (\w+)",
            true,
            true,
            0,
            doc.len(),
            usize::MAX,
        )
        .into_iter()
        .filter(|&(a, _)| a > 0)
        .collect();
        assert_eq!(
            replace_spans(doc, r"(\w+) (\w+)", true, "${2} ${1}", &spans).unwrap(),
            "one two\nfour three\n"
        );
        // Context is the whole text: ^ only matches at line starts.
        let doc = "a a\na";
        let spans = vec![(0, 1), (4, 5)];
        assert_eq!(
            replace_spans(doc, "(?m)^a", true, "B", &spans).unwrap(),
            "B a\nB"
        );
        assert!(replace_spans(doc, "(", true, "B", &spans).is_none());
    }

    #[test]
    fn find_from_searches_on_from_the_offset_with_full_context() {
        let hay = "aaa needle x needle\nneedle".as_bytes();
        let all = find_from(hay, "needle", false, true, 0, hay.len(), usize::MAX);
        assert_eq!(all, vec![(4, 10), (13, 19), (20, 26)]);
        assert_eq!(
            find_from(hay, "needle", false, true, 5, hay.len(), 1),
            vec![(13, 19)]
        );
        assert_eq!(
            find_from(hay, "needle", false, true, 0, 13, usize::MAX),
            vec![(4, 10)]
        );
        assert_eq!(
            find_from(hay, "needle", false, true, 0, 14, usize::MAX),
            vec![(4, 10), (13, 19)]
        );
        assert_eq!(
            find_from(hay, "NEEDLE", false, false, 14, hay.len(), 9),
            vec![(20, 26)]
        );
        // A regex sees the text before `from`: ^ does not fire mid-line.
        assert_eq!(
            find_from(hay, "(?m)^needle", true, true, 5, hay.len(), 9),
            vec![(20, 26)]
        );
        assert_eq!(
            find_from(hay, r"\bneedle", true, true, 15, hay.len(), 9),
            vec![(20, 26)]
        );
        // Overlapping start, as Find Next from a caret inside a match.
        assert_eq!(find_from(b"aaa", "aa", false, true, 1, 3, 9), vec![(1, 3)]);
        assert_eq!(find_from(b"aaa", "aa", true, true, 1, 3, 9), vec![(1, 3)]);
        // Empty matches step one character, never splitting UTF-8.
        assert_eq!(find_from("éé".as_bytes(), "", true, true, 0, 4, 9), vec![]);
        assert_eq!(
            find_from("éé".as_bytes(), "x*", true, true, 1, 4, 9),
            vec![(2, 2), (4, 4)]
        );
        // Invalid UTF-8 is searched all the same.
        assert_eq!(
            find_from(b"a\xffb", "b", false, true, 0, 3, 9),
            vec![(2, 3)]
        );
        assert_eq!(
            find_from(b"a\xffb", "B", false, false, 0, 3, 9),
            vec![(2, 3)]
        );
    }

    #[test]
    fn find_all_literal_case_sensitive() {
        let r = find_all("foo bar foo Foo", "foo", false, true, false);
        assert_eq!(positions_of(r), vec![0, 8]);
    }

    #[test]
    fn find_all_literal_case_insensitive() {
        let r = find_all("foo bar foo Foo", "foo", false, false, false);
        assert_eq!(positions_of(r), vec![0, 8, 12]);
    }

    #[test]
    fn find_all_regex() {
        let r = find_all("a1 b22 c333", r"\d+", true, true, false);
        assert_eq!(positions_of(r), vec![1, 4, 8]);
    }

    #[test]
    fn find_all_whole_word() {
        // "cat" must not match inside "catalog" / "concat".
        let r = find_all("cat catalog concat cat", "cat", false, true, true);
        assert_eq!(positions_of(r), vec![0, 19]);
    }

    #[test]
    fn find_all_empty_needle_returns_null() {
        let r = find_all("anything", "", false, true, false);
        assert!(r.positions.is_null());
        assert_eq!(r.count, 0);
    }

    #[test]
    fn find_all_invalid_regex_is_no_match() {
        let r = find_all("abc", "[unclosed", true, true, false);
        assert!(r.positions.is_null());
        assert_eq!(r.count, 0);
    }

    #[test]
    fn count_and_replace_agree() {
        assert_eq!(count_matches("x y x y x", "x", false, true), 3);
        assert_eq!(replace_all("x y x y x", "x", "z", false, true), "z y z y z");
        // Case-insensitive literal replace hits every casing.
        assert_eq!(replace_all("Ab ab AB", "ab", "-", false, false), "- - -");
    }

    // ── a literal replacement is literal, even when it contains `$` ────────
    //
    // These all silently LOST TEXT. The case-insensitive literal branch runs
    // through the regex engine, which read the replacement as a substitution
    // template: `$100` parsed as capture group 100 and expanded to nothing.
    // Match case defaults to OFF in the dialog, so this was the branch that ran
    // out of the box, and Replace All in All Open Documents repeated it across
    // every tab.
    #[test]
    fn case_insensitive_literal_replace_keeps_dollar_signs() {
        // The headline case: a price.
        assert_eq!(
            replace_all("cost = X", "X", "$100", false, false),
            "cost = $100"
        );
        // A shell/PHP variable.
        assert_eq!(replace_all("X", "X", "$var", false, false), "$var");
        // Braced form — parses as a named group.
        assert_eq!(replace_all("X", "X", "${HOME}", false, false), "${HOME}");
        // A lone trailing `$` and a doubled one.
        assert_eq!(replace_all("X", "X", "a$b", false, false), "a$b");
        assert_eq!(replace_all("X", "X", "$$", false, false), "$$");
    }

    // The case-sensitive path already used str::replace and was always literal.
    // Pinning it means the two paths can never silently diverge again.
    #[test]
    fn both_literal_replace_paths_agree_on_dollars() {
        let sensitive = replace_all("tag", "tag", "$5", false, true);
        let insensitive = replace_all("tag", "tag", "$5", false, false);
        assert_eq!(sensitive, "$5");
        assert_eq!(sensitive, insensitive);
    }

    // Regex mode is the one place `$1` SHOULD expand — that is the feature.
    #[test]
    fn regex_replace_still_expands_capture_groups() {
        assert_eq!(
            replace_all("john smith", r"(\w+) (\w+)", "$2 $1", true, true),
            "smith john"
        );
    }

    // ── offsets must index the ORIGINAL text ──────────────────────────────
    //
    // The old case-insensitive literal search lowercased the whole haystack and
    // returned offsets into that copy. str::to_lowercase is not
    // length-preserving in UTF-8, so every such character shifted every later
    // highlight. U+212A KELVIN SIGN is 3 bytes and lowercases to 'k', 1 byte.
    #[test]
    fn case_insensitive_offsets_index_the_original_string() {
        let haystack = "\u{212A}test";
        assert_eq!(haystack.len(), 3 + 4);
        let r = find_all(haystack, "test", false, false, false);
        // 3, not 1: "test" begins after the three bytes of U+212A.
        assert_eq!(positions_of(r), vec![3]);
    }

    #[test]
    fn case_insensitive_offsets_survive_a_growing_lowercase() {
        // U+0130 is 2 bytes and lowercases to 3 ("i" + U+0307), shifting the
        // other way.
        let haystack = "\u{0130}xy";
        let r = find_all(haystack, "xy", false, false, false);
        assert_eq!(positions_of(r), vec![2]);
    }

    // ── match LENGTHS, not pattern lengths ────────────────────────────────
    //
    // Mark All highlighted `needle.len()` bytes per hit. Under a regex the
    // match length has nothing to do with the pattern length, so `\d+`
    // (3 pattern bytes) painted 3 characters over a 4-digit number.
    #[test]
    fn regex_matches_report_their_own_length() {
        let r = find_all("a1234b 56 c", r"\d+", true, true, false);
        assert_eq!(spans_of(r), vec![(1, 4), (7, 2)]);
    }

    #[test]
    fn literal_matches_report_their_length() {
        let r = find_all("one two one", "one", false, true, false);
        assert_eq!(spans_of(r), vec![(0, 3), (8, 3)]);
    }

    // Case-insensitive hits can differ in byte length from the needle when the
    // matched text is a different case form, so the length must come from the
    // match itself.
    #[test]
    fn whole_word_matches_report_their_length() {
        let r = find_all("cat cathode cat", "cat", false, true, true);
        assert_eq!(spans_of(r), vec![(0, 3), (12, 3)]);
    }
}

#[cfg(test)]
mod fuzz_found {
    use super::*;

    // Found by fuzzing: a 200 KB case-insensitive literal aborted the app across
    // the FFI, then found nothing (past the regex size limit). It is found now.
    #[test]
    fn huge_case_insensitive_literal_is_found() {
        let needle = "ab".repeat(100_000);
        let hay = format!("xx{}yy", needle.to_uppercase());
        assert_eq!(count_matches(&hay, &needle, false, false), 1);
        assert_eq!(replace_all(&hay, &needle, "Z", false, false), "xxZyy");
        assert_eq!(replace_all("xAbx", "ab", "Z", false, false), "xZx");
    }

    // Found by fuzzing: a 4 KB needle in 1 MB of repeated text took 13 s.
    #[test]
    fn long_needles_on_repetitive_text_are_linear() {
        let hay = "a".repeat(1 << 20);
        let needle = "A".repeat(4096);
        let t = std::time::Instant::now();
        assert_eq!(count_matches(&hay, &needle, false, false), 256);
        assert_eq!(
            positions_count(find_all(&hay, &needle, false, false, false)),
            256
        );
        assert_eq!(
            find_from(
                hay.as_bytes(),
                &needle,
                false,
                false,
                0,
                hay.len(),
                usize::MAX
            )
            .len(),
            256
        );
        assert_eq!(replace_all(&hay, &needle, "", false, false), "");
        let word = format!(" {} ", "ab".repeat(2048));
        assert_eq!(
            positions_count(find_all(&word.repeat(64), word.trim(), false, true, true)),
            64
        );
        assert!(t.elapsed().as_secs() < 2, "{:?}", t.elapsed());
    }

    // find_from on the long-needle path: start, end and limit as on the regex path.
    #[test]
    fn long_needle_find_from_keeps_its_range_and_limit() {
        let unit = format!("{}Ab", "ab".repeat(150));
        let hay = format!("x{}", unit.repeat(9));
        let needle = unit.to_lowercase();
        let re = regex::bytes::RegexBuilder::new(&regex::escape(&needle))
            .case_insensitive(true)
            .build()
            .unwrap();
        let expect = |from: usize, to: usize, limit: usize| {
            let mut out = Vec::new();
            let mut pos = from;
            while out.len() < limit {
                let Some(m) = re.find_at(hay.as_bytes(), pos) else {
                    break;
                };
                if m.start() >= to {
                    break;
                }
                out.push((m.start(), m.end()));
                pos = m.end();
            }
            out
        };
        for (from, to, limit) in [
            (0, hay.len(), 100),
            (1, hay.len(), 3),
            (5, 900, 100),
            (303, 304, 1),
        ] {
            assert_eq!(
                find_from(hay.as_bytes(), &needle, false, false, from, to, limit),
                expect(from, to, limit),
                "{from}..{to} limit {limit}"
            );
        }
    }

    fn positions_count(r: SearchResult) -> usize {
        let n = r.count;
        if n > 0 {
            drop(unsafe { Vec::from_raw_parts(r.positions, n, n) });
            drop(unsafe { Vec::from_raw_parts(r.lengths, n, n) });
        }
        n
    }
}
