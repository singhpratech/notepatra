// SPDX-License-Identifier: GPL-3.0-or-later

//! Stable driver for `crate::fuzz_api`: every target gets random bytes, byte
//! soup and mutated seeds, each input under a time and a memory bound.
//!
//! The quick run is part of `cargo test`. The timed run (CI: crash-hunt.yml)
//! gives each target `NP_FUZZ_SECS` seconds:
//!
//! ```text
//! NP_FUZZ_SECS=20 cargo test --release fuzz::targets -- --ignored --nocapture --test-threads=1
//! ```
//!
//! `NP_FUZZ_TARGET=sql` picks one target, `NP_FUZZ_SEED` the base seed and
//! `NP_FUZZ_THREADS` the workers. A failure prints the target, the seed and
//! the (minimized) input in hex; `NP_FUZZ_REPLAY=<hex>` or
//! `NP_FUZZ_REPLAY_FILE=<libFuzzer crash file>` with `NP_FUZZ_TARGET` and
//! `fuzz_replay` runs it again. `fuzz_corpus_dump` writes the seeds to
//! `NP_FUZZ_CORPUS/<target>/` as a starting corpus for `rust-core/fuzz`.

use super::{base_seed, case_seed, cases, random_soup, Rng};
use crate::fuzz_api::{office_container, Target, TARGETS};
use crate::office::tests::fuzz::{gen_case, peak_of};
use std::panic::{catch_unwind, AssertUnwindSafe};
use std::time::{Duration, Instant};

/// One input may take this long (release build).
const PER_INPUT: Duration = Duration::from_secs(5);
/// And hold this much at once: a runaway is gigabytes.
const MEM_BASE: usize = 256 << 20;
const MEM_PER_BYTE: usize = 4096;

const SQL: &[&str] = &[
    "SELECT a, b AS c FROM t WHERE x = 1 AND y IN (1, 2) ORDER BY a DESC LIMIT 5;",
    "with c as (select id, sum(v) s from t group by id having sum(v) > 2) select * from c join d on c.id = d.id;",
    "SELECT [Order Details].[Unit Price] FROM [my-db].[dbo].[t] WHERE #tmp.x = N'é'\nGO\nPRINT 'done'\nGO 2\n",
    "-- note\nSELECT 1 /* block /* nested */ */, 'it''s', \"q\" FROM dual; # mysql\n",
    "CREATE FUNCTION f() RETURNS int AS $$ BEGIN RETURN 1; END $$ LANGUAGE plpgsql; SELECT E'a\\'b', $tag$x$tag$;",
    "INSERT INTO t (a, b) VALUES (1, 'x'), (2, NULL) ON CONFLICT (a) DO UPDATE SET b = excluded.b;",
    "SELECT CASE WHEN a > 0 THEN 'p' ELSE 'n' END, COUNT(*) OVER (PARTITION BY b) FROM t LEFT JOIN u USING (id);",
    "UPDATE t SET a = a + 1 WHERE b LIKE '%x%' ESCAPE '\\'; DELETE FROM t WHERE a IS NULL;",
];

const JSON: &[&str] = &[
    "{\"a\":[1,2.5e3,-0,\"x\\u00e9\\n\"],\"b\":{\"c\":null,\"d\":true}}",
    "\u{FEFF}[1, 2, 3]",
    "{'a': 1, b: [1, 2,], // c\n \"d\": NaN}",
    "[1, 2",
    "{\"a\": \"x y\"",
    "[[[[[[[[[[[[[[[[[[[[]]]]]]]]]]]]]]]]]]]]",
];

const HTML: &[&str] = &[
    "<!DOCTYPE html><html><head><title>x</title><style>p{a:b}</style></head><body><p>a <b>b</b> c</p><pre> x\n y </pre><script>if(a<b){x()}</script></body></html>",
    "<table><tr><td>1<td>2<tr><td>3</table><ul><li>a<li>b</ul>",
    "<div><p>unclosed <i>italic</div><textarea> keep  </textarea>",
    "<svg viewBox=\"0 0 1 1\"><path d=\"M0 0\"/></svg><template><p>t</p></template><!-- c -->",
];

const BRACKETS: &[&str] = &[
    "fn f() { if (a[0]) { x(); } }",
    "def f(:\n    return [1, 2\n",
    "{(})] // ( in a comment\n\"[\" + '{'",
    "if [ -f x ]; then\n  echo $(( 1 + (2 ))\nfi\n",
];

const OFFICE_XML: &[&str] = &[
    r#"<w:document xmlns:w="http://schemas.openxmlformats.org/wordprocessingml/2006/main"><w:body><w:p><w:pPr><w:pStyle w:val="Heading1"/></w:pPr><w:r><w:t xml:space="preserve">Hi </w:t></w:r><w:r><w:tab/><w:t>there</w:t></w:r></w:p><w:tbl><w:tr><w:tc><w:p><w:r><w:t>x</w:t></w:r></w:p></w:tc></w:tr></w:tbl></w:body></w:document>"#,
    r#"<worksheet xmlns="http://schemas.openxmlformats.org/spreadsheetml/2006/main"><sheetData><row r="1"><c r="A1" t="s"><v>0</v></c><c r="B1"><f>A1+1</f><v>2</v></c><c r="C1" t="inlineStr"><is><t>z</t></is></c></row><row r="2"><c r="A2"><f t="shared" ref="A2:A9" si="0">B1*2</f><v>4</v></c></row></sheetData></worksheet>"#,
    r#"<office:document-content xmlns:office="urn:oasis:names:tc:opendocument:xmlns:office:1.0" xmlns:table="urn:oasis:names:tc:opendocument:xmlns:table:1.0" xmlns:text="urn:oasis:names:tc:opendocument:xmlns:text:1.0"><office:body><office:spreadsheet><table:table table:name="S"><table:table-row table:number-rows-repeated="2"><table:table-cell office:value-type="float" office:value="1" table:number-columns-repeated="3"><text:p>1</text:p></table:table-cell></table:table-row></table:table></office:spreadsheet></office:body></office:document-content>"#,
    r#"<office:document-content xmlns:office="urn:oasis:names:tc:opendocument:xmlns:office:1.0" xmlns:text="urn:oasis:names:tc:opendocument:xmlns:text:1.0"><office:body><office:text><text:h text:outline-level="1">T</text:h><text:p>Hello<text:s text:c="3"/>x<text:tab/>y</text:p><text:list><text:list-item><text:p>i</text:p></text:list-item></text:list></office:text></office:body></office:document-content>"#,
];

fn with(prefix: &[u8], body: &str) -> Vec<u8> {
    let mut v = prefix.to_vec();
    v.extend_from_slice(body.as_bytes());
    v
}

fn utf16(s: &str, le: bool, bom: bool) -> Vec<u8> {
    let mut v = Vec::new();
    if bom {
        v.extend_from_slice(if le { &[0xFF, 0xFE] } else { &[0xFE, 0xFF] });
    }
    for u in s.encode_utf16() {
        v.extend_from_slice(&if le { u.to_le_bytes() } else { u.to_be_bytes() });
    }
    v
}

/// Starting inputs per target, in the byte layout each target reads.
pub fn seeds(target: &str) -> Vec<Vec<u8>> {
    match target {
        "encoding" => {
            let mut straddle = "a".repeat(4095).into_bytes();
            straddle.extend_from_slice("é and more\r\n".as_bytes());
            let mut utf32 = vec![0xFF, 0xFE, 0, 0];
            for c in "hi\n".chars() {
                utf32.extend_from_slice(&(c as u32).to_le_bytes());
            }
            vec![
                b"hello\nworld\r\nlast".to_vec(),
                with(&[0xEF, 0xBB, 0xBF], "bom text\n"),
                utf16("utf-16 text\r\nline two\n", true, true),
                utf16("utf-16 big endian text\n", false, true),
                utf16("नमस्ते दुनिया, यह एक पंक्ति है\nदूसरी पंक्ति\n", true, false),
                utf16("plain ascii without a bom, long enough\n", false, false),
                utf32,
                b"caf\xe9 cr\xe8me\r".to_vec(),
                b"\x82\xa0\x82\xa2\x82\xa4 shift-jis\n".to_vec(),
                b"\x00\x01\x02binary\x00\x00\x00\x00\x00\x00\x00".to_vec(),
                straddle,
            ]
        }
        "codecs" => vec![
            b"hello".to_vec(),
            b"SGVsbG8gd29ybGQ=".to_vec(),
            b"a%20b%ZZ%e9%C3%A9+".to_vec(),
            (0..=255u8).collect(),
        ],
        "text_ops" => vec![
            with(&[0], "b\na\n\nc\r\n  x \t\n१२\n10\n-3\nB\na"),
            with(&[3], "hello WORLD. second ONE! नमस्ते। HELLO\n\u{0130}X"),
            with(&[1], "\tindent\n    four\n\t\tx  \t y"),
        ],
        "search" => {
            let s = |flags: u8, pat: &str, from: u8, to: u8, hay: &str| {
                let mut v = vec![flags, pat.len() as u8, from, to];
                v.extend_from_slice(pat.as_bytes());
                v.extend_from_slice(hay.as_bytes());
                v
            };
            let hay = "abc axc\nABC é É \u{0130}x \u{212A}elvin ab ab\n$100 ${HOME}";
            vec![
                s(1, "a.c", 0, 255, hay),
                s(2, "ab", 0, 255, hay),
                s(0, "é", 40, 200, hay),
                s(4, "ab", 0, 255, hay),
                s(1 | 8, r"(\w)(\d+)?", 10, 250, hay),
                s(1, r"\b", 0, 255, hay),
                s(1, r"x*", 3, 9, hay),
                s(3, r"(?m)^", 0, 255, hay),
                s(1 | 0x30, r"\p{Greek}|[[:alpha:]]+", 0, 255, hay),
                s(1, r"(?-u:\xFF)|.", 0, 255, hay),
                s(0, "$1", 0, 255, hay),
                s(1, r"(a|b)*c{2,5}?", 0, 128, hay),
            ]
        }
        "diff" => vec![
            with(&[6], "a\nb\nc\n\na\nc\nd\n"),
            with(&[128], "same\nline\r\nend\nsame\nlines\r\nend"),
            with(&[0], "x\ny\n"),
        ],
        "sql" => {
            let mut v = Vec::new();
            for (i, q) in SQL.iter().enumerate() {
                v.push(with(&[(i * 37) as u8], q));
            }
            v
        }
        "json" => JSON
            .iter()
            .enumerate()
            .map(|(i, j)| with(&[(i * 41) as u8], j))
            .collect(),
        "html" => HTML.iter().map(|h| with(&[2], h)).collect(),
        "brackets" => BRACKETS.iter().map(|b| b.as_bytes().to_vec()).collect(),
        "office" => {
            let mut v: Vec<Vec<u8>> = (0..4u64)
                .map(|i| {
                    let mut f = vec![(i * 5) as u8];
                    f.extend_from_slice(&gen_case(i + 1).base);
                    f
                })
                .collect();
            for (layout, xml) in OFFICE_XML.iter().enumerate() {
                v.push(with(&[0x20 | ((layout as u8) << 6)], xml));
            }
            v
        }
        "translit" => {
            let words = [
                "namaste",
                "kyaa haal hai",
                "annyeonghaseyo",
                "ni3 hao3",
                "privet",
                "konnichiha",
                "cafe'",
                "uber\"",
                "ma~nana",
                "dhanyavaad",
            ];
            let n = crate::translit::SCHEMES.len();
            (0..n + 2)
                .map(|i| with(&[i as u8, (i % 2) as u8], words[i % words.len()]))
                .collect()
        }
        "keygen" => vec![
            with(&[0], "user@host"),
            with(&[0], "é\ncomment with a newline"),
            with(&[0xA5], "c\0passphrase"),
            with(&[5], "rsa"),
            vec![0, 0xFF, 0xFE],
        ],
        _ => Vec::new(),
    }
}

const PIECES: &[&[u8]] = &[
    b"\0",
    b"\n",
    b"\r\n",
    b"\r",
    b"\t",
    b" ",
    b"\\",
    b"\"",
    b"'",
    b"<",
    b">",
    b"/>",
    b"</",
    b"{",
    b"}",
    b"[",
    b"]",
    b"(",
    b")",
    b"$",
    b"$$",
    b"*",
    b"+",
    b"?",
    b".",
    b"^",
    b"|",
    b"#",
    b"--",
    b"/*",
    b"*/",
    b";",
    b",",
    b":",
    b"=",
    b"&",
    b"&amp;",
    b"%",
    b"@",
    b"`",
    b"~",
    "é".as_bytes(),
    "क्ष".as_bytes(),
    "😀".as_bytes(),
    "\u{FEFF}".as_bytes(),
    b"\xff",
    b"\xfe",
    b"\x80",
    b"\xc3",
    b"\xed\xa0\x80",
    b"GO\n",
    b"PRINT ",
    b"<![CDATA[",
    b"<!--",
    b"\\u",
    b"\\ud800",
    b"1e999",
    b"-0",
    b"NaN",
    b"null",
    b"<w:p>",
    b"</w:p>",
    b"<c r=\"ZZZ999999\">",
    b"table:number-columns-repeated=\"99999999\"",
    b"<text:s text:c=\"99999999\"/>",
    b"PK\x03\x04",
];

fn mutate(r: &mut Rng, seed: &[u8]) -> Vec<u8> {
    let mut v = seed.to_vec();
    for _ in 0..1 + r.below(4) {
        let n = v.len();
        match r.below(8) {
            0 if n > 0 => {
                let i = r.below(n);
                v[i] ^= 1 << r.below(8);
            }
            1 | 2 => {
                let i = r.below(n + 1);
                let p = *r.pick(PIECES);
                v.splice(i..i, p.iter().copied());
            }
            3 if n > 0 => {
                let i = r.below(n);
                let k = 1 + r.below((n - i).min(16));
                v.drain(i..i + k);
            }
            4 if n > 0 => {
                // Repeat a chunk: floods and deep nesting.
                let i = r.below(n);
                let k = 1 + r.below((n - i).min(64));
                let chunk = v[i..i + k].to_vec();
                let most = if r.chance(1, 6) { 2000 } else { 8 };
                let reps = 1 + r.below(most);
                let rep: Vec<u8> = chunk.iter().copied().cycle().take(k * reps).collect();
                v.splice(i..i, rep);
            }
            5 if n > 1 => v.truncate(1 + r.below(n - 1)),
            6 if n > 0 => v[0] = r.next() as u8,
            _ => {
                let i = r.below(n + 1);
                let k = 1 + r.below(8);
                let bytes: Vec<u8> = (0..k).map(|_| r.next() as u8).collect();
                v.splice(i..i, bytes);
            }
        }
    }
    v
}

fn gen_input(r: &mut Rng, seeds: &[Vec<u8>]) -> Vec<u8> {
    match r.below(6) {
        0 => {
            let most = if r.chance(1, 8) { 4096 } else { 256 };
            let len = r.below(most);
            (0..len).map(|_| r.next() as u8).collect()
        }
        1 => {
            let mut v: Vec<u8> = (0..4).map(|_| r.next() as u8).collect();
            v.extend_from_slice(random_soup(r, 200).as_bytes());
            v
        }
        _ if seeds.is_empty() => Vec::new(),
        _ => {
            let s = &seeds[r.below(seeds.len())];
            mutate(r, s)
        }
    }
}

fn panic_text(e: Box<dyn std::any::Any + Send>) -> String {
    e.downcast_ref::<String>()
        .cloned()
        .or_else(|| e.downcast_ref::<&str>().map(|s| s.to_string()))
        .unwrap_or_else(|| "panic".into())
}

thread_local! {
    /// The input being run, in hex (empty while minimizing: no noise).
    static CURRENT: std::cell::RefCell<Option<String>> = const { std::cell::RefCell::new(None) };
    static MINIMIZING: std::cell::Cell<bool> = const { std::cell::Cell::new(false) };
}

struct Reset;
impl Drop for Reset {
    fn drop(&mut self) {
        MINIMIZING.with(|m| m.set(false));
    }
}

/// A panic inside an `extern "C"` function aborts the process before the
/// driver can report it, so the hook prints the input first.
fn install_hook() {
    static ONCE: std::sync::Once = std::sync::Once::new();
    ONCE.call_once(|| {
        let prev = std::panic::take_hook();
        std::panic::set_hook(Box::new(move |info| {
            let quiet = CURRENT.try_with(|c| match c.borrow().as_ref() {
                Some(h) if h.is_empty() => true,
                Some(h) => {
                    eprintln!("fuzz input at this panic: {h}");
                    false
                }
                None => false,
            });
            if !quiet.unwrap_or(false) {
                prev(info);
            }
        }));
    });
}

/// Err(class, detail) when `f` panics, runs too long or holds too much.
fn run_one(f: Target, input: &[u8]) -> Result<(), (String, String)> {
    install_hook();
    let shown = if MINIMIZING.with(|m| m.get()) {
        String::new()
    } else {
        hex(input)
    };
    CURRENT.with(|c| *c.borrow_mut() = Some(shown));
    let t0 = Instant::now();
    let (r, peak) = peak_of(|| catch_unwind(AssertUnwindSafe(|| f(input))));
    let took = t0.elapsed();
    if let Err(e) = r {
        let msg = panic_text(e);
        let class: String = msg.lines().next().unwrap_or("").chars().take(60).collect();
        return Err((format!("panic: {class}"), msg));
    }
    if took > PER_INPUT {
        return Err(("slow".into(), format!("{took:?}")));
    }
    if peak > MEM_BASE + MEM_PER_BYTE * input.len() {
        return Err(("memory".into(), format!("{peak} bytes held at once")));
    }
    Ok(())
}

/// Drop byte chunks while the same class of failure remains (panics only:
/// re-running slow inputs to shrink them costs too much).
fn minimize(f: Target, input: &[u8], class: &str) -> Vec<u8> {
    if !class.starts_with("panic") {
        return input.to_vec();
    }
    MINIMIZING.with(|m| m.set(true));
    let _reset = Reset;
    let mut cur = input.to_vec();
    let mut chunk = (cur.len() / 2).max(1);
    let mut budget = 4000;
    let stop = Instant::now() + Duration::from_secs(30);
    while budget > 0 && Instant::now() < stop {
        let mut i = 0;
        let mut progressed = false;
        while i < cur.len() && budget > 0 && Instant::now() < stop {
            budget -= 1;
            let mut cand = cur.clone();
            cand.drain(i..(i + chunk).min(cur.len()));
            if matches!(run_one(f, &cand), Err((c, _)) if c == class) {
                cur = cand;
                progressed = true;
            } else {
                i += chunk;
            }
        }
        if chunk == 1 && !progressed {
            break;
        }
        if !progressed {
            chunk = (chunk / 2).max(1);
        }
    }
    cur
}

fn hex(b: &[u8]) -> String {
    b.iter().map(|x| format!("{x:02x}")).collect()
}

fn unhex(s: &str) -> Vec<u8> {
    let s = s.trim();
    (0..s.len() / 2)
        .map(|i| u8::from_str_radix(&s[2 * i..2 * i + 2], 16).expect("hex"))
        .collect()
}

struct Outcome {
    cases: u64,
    failure: Option<String>,
}

/// Run `target` for `n` cases or until `deadline`, on `threads` workers.
fn run_target(name: &str, f: Target, n: u64, deadline: Option<Instant>, threads: u64) -> Outcome {
    let seeds = seeds(name);
    let base = base_seed()
        ^ name
            .bytes()
            .fold(0u64, |h, b| h.wrapping_mul(31) ^ u64::from(b));
    let seeds = &seeds;
    let results: Vec<Outcome> = std::thread::scope(|sc| {
        let hs: Vec<_> = (0..threads)
            .map(|t| {
                sc.spawn(move || {
                    let mut i = t;
                    let mut done = 0;
                    // Seeds first, unchanged.
                    if t == 0 {
                        for s in seeds {
                            if let Err((class, detail)) = run_one(f, s) {
                                let m = minimize(f, s, &class);
                                return Outcome {
                                    cases: done,
                                    failure: Some(format!(
                                        "{name}: {class}\n  seed input\n  input={}\n  {detail}",
                                        hex(&m)
                                    )),
                                };
                            }
                            done += 1;
                        }
                    }
                    while i < n && deadline.is_none_or(|d| Instant::now() < d) {
                        let seed = case_seed(base, i);
                        let input = gen_input(&mut Rng::new(seed), seeds);
                        if let Err((class, detail)) = run_one(f, &input) {
                            let m = minimize(f, &input, &class);
                            return Outcome {
                                cases: done,
                                failure: Some(format!(
                                    "{name}: {class}\n  case={i} base={base}\n  input={}\n  {detail}",
                                    hex(&m)
                                )),
                            };
                        }
                        done += 1;
                        i += threads;
                    }
                    Outcome {
                        cases: done,
                        failure: None,
                    }
                })
            })
            .collect();
        hs.into_iter().map(|h| h.join().expect("worker")).collect()
    });
    Outcome {
        cases: results.iter().map(|o| o.cases).sum(),
        failure: results.into_iter().find_map(|o| o.failure),
    }
}

fn env_u64(name: &str) -> Option<u64> {
    std::env::var(name).ok().and_then(|s| s.trim().parse().ok())
}

fn selected() -> Vec<(&'static str, Target)> {
    let only = std::env::var("NP_FUZZ_TARGET").unwrap_or_default();
    TARGETS
        .iter()
        .copied()
        .filter(|(n, _)| only.is_empty() || only.split(',').any(|o| o == *n))
        .collect()
}

fn run_all(n: u64, secs: Option<u64>, threads: u64) {
    let mut failures = Vec::new();
    for (name, f) in selected() {
        let started = Instant::now();
        let deadline = secs.map(|s| started + Duration::from_secs(s));
        let o = run_target(name, f, n, deadline, threads);
        println!(
            "fuzz {name}: {} cases in {:.1?}",
            o.cases,
            started.elapsed()
        );
        failures.extend(o.failure);
    }
    assert!(failures.is_empty(), "\n{}", failures.join("\n"));
}

#[test]
fn fuzz_targets_quick() {
    run_all(cases(120), None, 2);
}

#[test]
#[ignore]
fn fuzz_targets_timed() {
    let secs = env_u64("NP_FUZZ_SECS").unwrap_or(30);
    let threads = env_u64("NP_FUZZ_THREADS").unwrap_or(1).max(1);
    run_all(u64::MAX, Some(secs), threads);
}

#[test]
#[ignore]
fn fuzz_replay() {
    let input = match (
        std::env::var("NP_FUZZ_REPLAY"),
        std::env::var("NP_FUZZ_REPLAY_FILE"),
    ) {
        (Ok(h), _) => unhex(&h),
        (_, Ok(p)) => std::fs::read(p).expect("replay file"),
        _ => return,
    };
    for (name, f) in selected() {
        if let Err((class, detail)) = run_one(f, &input) {
            panic!("{name}: {class}\n{detail}");
        }
    }
}

#[test]
#[ignore]
fn fuzz_corpus_dump() {
    let Ok(dir) = std::env::var("NP_FUZZ_CORPUS") else {
        return;
    };
    for (name, _) in TARGETS {
        let d = std::path::Path::new(&dir).join(name);
        std::fs::create_dir_all(&d).expect("corpus dir");
        for (i, s) in seeds(name).iter().enumerate() {
            std::fs::write(d.join(format!("seed-{i:02}")), s).expect("seed");
        }
    }
}

/// The containers the office seeds build must be real files to the reader.
#[test]
fn office_containers_read() {
    for (layout, xml) in OFFICE_XML.iter().enumerate() {
        let f = office_container(layout, xml.as_bytes());
        let out = crate::office::read_json(&f, 0, 0, &crate::office::Limits::default());
        assert!(!out.contains("\"error\""), "layout {layout}: {out}");
    }
}
