// SPDX-License-Identifier: GPL-3.0-or-later

//! File compare — line-by-line diff using the Myers diff algorithm.

use libc::c_char;
use similar::{ChangeTag, TextDiff};
use std::ffi::CString;
use std::time::{Duration, Instant};

/// A single diff hunk for FFI.
#[repr(C)]
pub struct DiffLine {
    /// 0=equal, 1=insert, 2=delete
    pub tag: i32,
    /// Line number in left file (0 if insert)
    pub left_line: i32,
    /// Line number in right file (0 if delete)
    pub right_line: i32,
    /// The text content (caller frees with npc_free_string)
    pub text: *mut c_char,
}

/// Result of a diff operation.
#[repr(C)]
pub struct DiffResult {
    pub lines: *mut DiffLine,
    pub count: usize,
    /// Summary stats
    pub added: i32,
    pub removed: i32,
    pub changed: i32,
    /// 1 when the time limit stopped the search: the changes may not be the smallest set.
    pub cut_short: i32,
}

/// Exact: the smallest set of changes, however long it takes.
pub fn compute_diff(left: &str, right: &str) -> DiffResult {
    compute_diff_limited(left, right, None)
}

/// With a limit, Myers settles for a coarser diff once it runs out (and says so in `cut_short`).
pub fn compute_diff_limited(left: &str, right: &str, limit: Option<Duration>) -> DiffResult {
    let deadline = limit.and_then(|l| Instant::now().checked_add(l));
    let diff = match deadline {
        Some(d) => TextDiff::configure().deadline(d).diff_lines(left, right),
        None => TextDiff::from_lines(left, right),
    };
    // similar reports no cut: past the deadline on return, its search may have stopped early.
    let cut_short = deadline.is_some_and(|d| Instant::now() > d);

    let mut result_lines: Vec<DiffLine> = Vec::new();
    let mut added = 0i32;
    let mut removed = 0i32;
    let mut left_line = 0i32;
    let mut right_line = 0i32;

    for change in diff.iter_all_changes() {
        let tag = match change.tag() {
            ChangeTag::Equal => {
                left_line += 1;
                right_line += 1;
                0
            }
            ChangeTag::Insert => {
                right_line += 1;
                added += 1;
                1
            }
            ChangeTag::Delete => {
                left_line += 1;
                removed += 1;
                2
            }
        };

        let text_str = change.as_str().unwrap_or("");
        let text_cstr = CString::new(text_str.trim_end_matches('\n'))
            .unwrap_or_default()
            .into_raw();

        result_lines.push(DiffLine {
            tag,
            left_line: if tag == 1 { 0 } else { left_line },
            right_line: if tag == 2 { 0 } else { right_line },
            text: text_cstr,
        });
    }

    let changed = added.min(removed);
    let count = result_lines.len();

    let mut boxed = result_lines.into_boxed_slice();
    let ptr = boxed.as_mut_ptr();
    std::mem::forget(boxed);

    DiffResult {
        lines: ptr,
        count,
        added,
        removed,
        changed,
        cut_short: i32::from(cut_short),
    }
}

#[cfg(test)]
mod tests {
    use super::*;

    fn summary(d: DiffResult) -> (i32, i32, usize, u64, i32) {
        let mut h = 1469598103934665603u64;
        for i in 0..d.count {
            let e = unsafe { &*d.lines.add(i) };
            for v in [e.tag, e.left_line, e.right_line] {
                h = (h ^ v as u64).wrapping_mul(1099511628211);
            }
        }
        let s = (d.added, d.removed, d.count, h, d.cut_short);
        unsafe { crate::npc_free_diff(d) };
        s
    }

    fn file(lines: usize, seed: u64) -> Vec<String> {
        let mut x = seed;
        let mut next = move || {
            x ^= x << 13;
            x ^= x >> 7;
            x ^= x << 17;
            x
        };
        (0..lines)
            .map(|i| {
                let a = next() % 1000;
                format!(
                    "    let value_{i} = compute({a}, \"{:016x}\"); // line {i}",
                    next()
                )
            })
            .collect()
    }

    // A 2 s cap once made these coarse (every=3: 33464 added, not 17775); numbers from the pre-cap build.
    #[test]
    fn default_diff_is_exact_on_large_inputs() {
        let base = file(80_000, 7);
        let left = base.join("\n") + "\n";
        let golden = [
            (5000, (11, 9, 80011, 0x6e70582a03d3e2c1)),
            (500, (109, 101, 80109, 0xf67427235efee796)),
            (100, (524, 547, 80524, 0x2e6643a509c038e6)),
            (20, (2659, 2673, 82659, 0x95b55df84196b565)),
            (10, (5320, 5372, 85320, 0x3e391aeb380e23b5)),
            (5, (10635, 10620, 90635, 0xc460b045d18223fc)),
            (3, (17775, 17907, 97775, 0xd260c6cfbb278e44)),
        ];
        for (every, (added, removed, count, hash)) in golden {
            let mut x = every as u64 + 11;
            let mut right: Vec<String> = Vec::new();
            for (i, line) in base.iter().enumerate() {
                if i % every != 0 {
                    right.push(line.clone());
                    continue;
                }
                x ^= x << 13;
                x ^= x >> 7;
                x ^= x << 17;
                match x % 3 {
                    0 => right.push(format!("{line} // edited")),
                    1 => {
                        right.push(line.clone());
                        right.push(format!("    inserted_{i}();"));
                    }
                    _ => {}
                }
            }
            let r = right.join("\n") + "\n";
            let got = summary(compute_diff(&left, &r));
            assert_eq!(got, (added, removed, count, hash, 0), "every={every}");
        }
        let base = file(40_000, 3);
        let l = base.join("\n") + "\n";
        let mut x = 99u64;
        let r: Vec<String> = base
            .iter()
            .enumerate()
            .map(|(i, s)| {
                if i % 2 != 0 {
                    return s.clone();
                }
                x ^= x << 13;
                x ^= x >> 7;
                x ^= x << 17;
                format!("x{x}")
            })
            .collect();
        let got = summary(compute_diff(&l, &(r.join("\n") + "\n")));
        assert_eq!(
            got,
            (20000, 20000, 60000, 0x888b6fb8c70591e3, 0),
            "half-changed"
        );
    }

    // Found by fuzzing: quadratic Myers on the GUI thread. Compare's limit ends it and says so.
    #[test]
    fn limited_diff_of_large_unrelated_files_is_cut_short() {
        let n = 60_000;
        let l: String = (0..n).map(|i| format!("left line {i}\n")).collect();
        let r: String = (0..n).map(|i| format!("other {i} text\n")).collect();
        let t = Instant::now();
        let d = compute_diff_limited(&l, &r, Some(Duration::from_millis(300)));
        let took = t.elapsed();
        assert!(took < Duration::from_secs(5), "took {took:?}");
        let (added, removed, _, _, cut) = summary(d);
        assert_eq!((added, removed, cut), (n, n, 1));
    }

    #[test]
    fn limited_diff_in_time_is_the_exact_one() {
        let l = "a\nb\nc\nd\ne\n";
        let r = "a\nx\nc\ne\nf\n";
        let exact = summary(compute_diff(l, r));
        assert_eq!(exact.4, 0);
        let limited = summary(compute_diff_limited(l, r, Some(Duration::from_secs(60))));
        assert_eq!(limited, exact);
        let huge = summary(compute_diff_limited(l, r, Some(Duration::MAX)));
        assert_eq!(huge, exact);
    }

    #[test]
    fn diff_cut_at_once_still_covers_every_line() {
        let l: String = (0..500).map(|i| format!("{}\n", i * 7 % 13)).collect();
        let r: String = (0..500).map(|i| format!("{}\n", i * 5 % 11)).collect();
        let d = compute_diff_limited(&l, &r, Some(Duration::ZERO));
        assert_eq!(d.cut_short, 1);
        let lines = unsafe { std::slice::from_raw_parts(d.lines, d.count) };
        let side = |tag: i32| -> String {
            lines
                .iter()
                .filter(|e| e.tag == 0 || e.tag == tag)
                .map(|e| {
                    unsafe { std::ffi::CStr::from_ptr(e.text) }
                        .to_str()
                        .unwrap()
                        .to_owned()
                        + "\n"
                })
                .collect()
        };
        assert_eq!((side(2), side(1)), (l.clone(), r.clone()));
        unsafe { crate::npc_free_diff(d) };
    }
}
