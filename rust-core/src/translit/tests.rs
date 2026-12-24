// SPDX-License-Identifier: GPL-3.0-or-later

//! Corpus, property and speed tests for the phonetic-typing engine.
//!
//! Corpus lines: `input<TAB>expected[<TAB>mode]`, mode one of
//! `top` (candidates[0], default), `in` (any candidate), `exact` (the exact
//! field), `nottop` (must not be candidates[0]), `none` (no candidate at all),
//! `digits` (top with native digits on).

use super::*;
use crate::fuzz::Rng;
use std::time::Instant;
use unicode_normalization::UnicodeNormalization;

fn corpus(scheme: &str, text: &str) -> usize {
    let mut failures = Vec::new();
    let mut n = 0;
    for (lineno, line) in text.lines().enumerate() {
        if line.trim().is_empty() || line.starts_with('#') {
            continue;
        }
        let cols: Vec<&str> = line.split('\t').collect();
        let (input, expected) = (cols[0], cols.get(1).copied().unwrap_or(""));
        let mode = cols.get(2).copied().unwrap_or("top");
        let flags = if mode == "digits" {
            FLAG_NATIVE_DIGITS
        } else {
            0
        };
        let out = convert(scheme, input, flags);
        let top = out.candidates.first().map(String::as_str).unwrap_or("");
        let ok = match mode {
            "top" | "digits" => top == expected,
            "in" => out.candidates.iter().any(|c| c == expected),
            "exact" => out.exact == expected,
            "nottop" => top != expected,
            "none" => !out.candidates.iter().any(|c| c == expected),
            m => panic!("{scheme} corpus line {}: unknown mode {m}", lineno + 1),
        };
        n += 1;
        if !ok {
            failures.push(format!(
                "  line {}: {input:?} [{mode}] want {expected:?}, got {:?} exact {:?}",
                lineno + 1,
                out.candidates,
                out.exact
            ));
        }
    }
    assert!(
        failures.is_empty(),
        "{scheme}: {} of {n} corpus cases failed:\n{}",
        failures.len(),
        failures.join("\n")
    );
    n
}

macro_rules! corpus_test {
    ($name:ident, $scheme:expr, $file:expr, $min:expr) => {
        #[test]
        fn $name() {
            let n = corpus(
                $scheme,
                include_str!(concat!("../../data/translit/corpus/", $file)),
            );
            assert!(
                n >= $min,
                "{}: only {n} corpus cases (want {})",
                $scheme,
                $min
            );
        }
    };
}

corpus_test!(corpus_hi, "hi", "hi.tsv", 200);
corpus_test!(corpus_mr, "mr", "mr.tsv", 50);
corpus_test!(corpus_bn, "bn", "bn.tsv", 50);
corpus_test!(corpus_gu, "gu", "gu.tsv", 50);
corpus_test!(corpus_pa, "pa", "pa.tsv", 50);
corpus_test!(corpus_ta, "ta", "ta.tsv", 50);
corpus_test!(corpus_te, "te", "te.tsv", 50);
corpus_test!(corpus_kn, "kn", "kn.tsv", 50);
corpus_test!(corpus_ml, "ml", "ml.tsv", 50);
corpus_test!(corpus_fr, "fr", "fr.tsv", 60);
corpus_test!(corpus_es, "es", "es.tsv", 60);
corpus_test!(corpus_de, "de", "de.tsv", 60);
corpus_test!(corpus_pt, "pt", "pt.tsv", 60);
corpus_test!(corpus_ko_2set, "ko-2set", "ko-2set.tsv", 40);
corpus_test!(corpus_ko_rr, "ko-rr", "ko-rr.tsv", 40);
corpus_test!(corpus_ja, "ja-kana", "ja-kana.tsv", 80);
corpus_test!(corpus_zh, "zh-pinyin", "zh-pinyin.tsv", 60);
corpus_test!(corpus_ru, "ru", "ru.tsv", 150);

#[test]
fn debug_dump() {
    if let Ok(words) = std::env::var("NP_TRANSLIT_DUMP") {
        let (scheme, words) = words.split_once(':').unwrap_or(("hi", &words));
        for w in words.split(',') {
            let o = convert(scheme, w, 0);
            println!("{w}\t{:?}\texact={:?}", o.candidates, o.exact);
        }
    }
}

#[test]
fn empty_and_unknown() {
    assert_eq!(convert("hi", "", 0), Output::default());
    assert_eq!(convert("xx", "kaam", 0), Output::default());
    assert_eq!(
        convert_json("xx", "kaam", 0),
        r#"{"candidates":[],"exact":""}"#
    );
    assert_eq!(convert("hi", "क", 0), Output::default());
    assert_eq!(load_pack("ja-kana", "/nonexistent"), 0);
}

#[test]
fn json_shapes() {
    let j = convert_json("hi", "kaam", 0);
    assert!(j.starts_with(r#"{"candidates":["काम""#), "{j}");
    assert!(j.ends_with(r#""exact":"काम"}"#), "{j}");
    let s = schemes_json();
    assert!(s.starts_with(r#"[{"id":"hi","name":"Hindi","native":"हिन्दी","script":"Deva","kind":"phonetic","native_digits":true"#), "{s}");
    for sc in SCHEMES {
        assert!(s.contains(&format!("\"id\":\"{}\"", sc.id)));
    }
    let back: serde_json::Value = serde_json::from_str(&s).expect("schemes JSON parses");
    assert_eq!(back.as_array().map(|a| a.len()), Some(SCHEMES.len()));
}

#[test]
fn json_escapes_quotes_and_backslash() {
    let j = convert_json("fr", "a\"\\", 0);
    let v: serde_json::Value = serde_json::from_str(&j).expect("valid JSON");
    assert!(v["candidates"].is_array());
}

#[test]
fn digits_only_for_hindi() {
    assert_eq!(
        convert("hi", "2024", FLAG_NATIVE_DIGITS).candidates[0],
        "२०२४"
    );
    assert_eq!(convert("hi", "2024", 0).candidates[0], "2024");
    assert_eq!(
        convert("mr", "2024", FLAG_NATIVE_DIGITS).candidates[0],
        "2024"
    );
    assert_eq!(convert("bn", "12", FLAG_NATIVE_DIGITS).candidates[0], "12");
}

#[test]
fn word_tables_are_nfc_and_keys_lowercase() {
    for id in indic::all_ids() {
        let sc = indic::scheme(id).unwrap();
        for (k, outs) in sc.words_for_test() {
            assert_eq!(*k, k.to_ascii_lowercase(), "{id}: key {k:?} not lowercase");
            for o in outs {
                let nfc: String = o.nfc().collect();
                assert_eq!(*o, nfc, "{id}: {k} -> {o:?} not NFC");
            }
        }
    }
}

#[test]
fn hindi_lexicon_is_nfc_and_ranked() {
    let lex = indic::scheme("hi")
        .unwrap()
        .lexicon_for_test()
        .expect("hi lexicon");
    assert!(lex.len() >= 15_000, "hi lexicon has {} words", lex.len());
    let mut n = 0;
    for w in lex.words() {
        let nfc: String = w.nfc().collect();
        assert_eq!(w, nfc, "lexicon word {w:?} not NFC");
        assert!(
            w.chars().all(|c| ('\u{900}'..='\u{97F}').contains(&c)),
            "{w:?}"
        );
        n += 1;
    }
    assert_eq!(n, lex.len());
    for id in indic::all_ids().filter(|id| *id != "hi") {
        assert!(
            indic::scheme(id).unwrap().lexicon_for_test().is_none(),
            "{id}"
        );
    }
}

/// Lexicon words are offered for ambiguous letters; the rule reading stays.
#[test]
fn lexicon_reranks_and_keeps_rule_reading() {
    for (input, want) in [
        ("nirikshan", "निरीक्षण"),
        ("aakarshan", "आकर्षण"),
        ("kathin", "कठिन"),
        ("ladkiyon", "लड़कियों"),
        ("padhaai", "पढ़ाई"),
    ] {
        let out = convert("hi", input, 0);
        assert_eq!(
            out.candidates.first().map(String::as_str),
            Some(want),
            "{input}: {out:?}"
        );
        assert!(
            out.candidates.contains(&out.exact),
            "{input}: exact missing"
        );
    }
    // A word reached only through an English vowel (Kenya) follows the rule reading.
    let out = convert("hi", "kanya", 0);
    assert_eq!(out.candidates[0], "कन्या", "{out:?}");
    assert!(out.candidates.iter().any(|c| c == "केन्या"), "{out:?}");
    // An English spelling (c, -tion) puts the English reading first.
    assert_eq!(convert("hi", "location", 0).candidates[0], "लोकेशन");
}

/// No 64-character lowercase word, however ambiguous, makes the lexicon
/// search slow (release; best of 3 per input against a loaded machine).
#[test]
fn lexicon_speed_worst_case() {
    let mut rng = Rng::new(crate::fuzz::base_seed() ^ 0x6c65_7869);
    let mut inputs: Vec<String> = [
        "a",
        "aa",
        "ka",
        "kaa",
        "ra",
        "ana",
        "ta",
        "dha",
        "shi",
        "nu",
        "pra",
        "sansthaan",
        "kar",
        "karne",
        "uthao",
        "vidyalay",
        "aadmiyon",
    ]
    .iter()
    .map(|p| p.repeat(64)[..64].to_string())
    .collect();
    const L: &[u8] = b"aaaaeeiioouuknmtdrshlpbgyvcjzfw";
    for _ in 0..300 {
        inputs.push((0..64).map(|_| *rng.pick(L) as char).collect());
    }
    let mut worst = (std::time::Duration::ZERO, String::new());
    for input in &inputs {
        convert("hi", input, 0);
        let mut best = std::time::Duration::MAX;
        for _ in 0..3 {
            let t = Instant::now();
            let out = convert("hi", input, 0);
            best = best.min(t.elapsed());
            assert!(out.candidates.contains(&out.exact));
        }
        if best > worst.0 {
            worst = (best, input.clone());
        }
    }
    eprintln!(
        "slowest 64-char Hindi conversion: {:?} for {:?}",
        worst.0, worst.1
    );
    let limit = if cfg!(debug_assertions) { 40 } else { 2 };
    assert!(
        worst.0.as_millis() < limit,
        "{:?} for {:?}",
        worst.0,
        worst.1
    );
}

/// A listed word is in the top three only as the last, `exact` candidate.
fn assert_guarded(scheme: &str, input: &str, out: &Output) {
    for (j, c) in out.candidates.iter().enumerate().take(3) {
        assert!(
            !is_offensive(scheme, c) || (*c == out.exact && j + 1 == out.candidates.len()),
            "{scheme} {input:?}: offensive {c:?} at {j}: {out:?}"
        );
    }
}

/// Common Latin spellings of a Devanagari word (long vowels typed long or
/// short, final schwa typed or not), at most 16.
fn romanisations(word: &str) -> Vec<String> {
    let chars: Vec<char> = word.chars().collect();
    let cons = |c: char| -> Option<&'static str> {
        Some(match c {
            'क' => "k",
            'ख' => "kh",
            'ग' => "g",
            'घ' => "gh",
            'च' => "ch",
            'छ' => "chh",
            'ज' => "j",
            'झ' => "jh",
            'ट' => "t",
            'ठ' => "th",
            'ड' => "d",
            'ढ' => "dh",
            'ण' => "n",
            'त' => "t",
            'थ' => "th",
            'द' => "d",
            'ध' => "dh",
            'न' => "n",
            'प' => "p",
            'फ' => "ph",
            'ब' => "b",
            'भ' => "bh",
            'म' => "m",
            'य' => "y",
            'र' => "r",
            'ल' => "l",
            'व' => "v",
            'श' => "sh",
            'ष' => "sh",
            'स' => "s",
            'ह' => "h",
            _ => return None,
        })
    };
    let vowel = |c: char| -> Option<&'static [&'static str]> {
        Some(match c {
            'ा' | 'आ' => &["aa", "a"],
            'ि' | 'इ' => &["i"],
            'ी' | 'ई' => &["ee", "i"],
            'ु' | 'उ' => &["u"],
            'ू' | 'ऊ' => &["oo", "u"],
            'े' | 'ए' => &["e"],
            'ै' | 'ऐ' => &["ai"],
            'ो' | 'ओ' => &["o"],
            'ौ' | 'औ' => &["au"],
            'अ' => &["a"],
            'ं' | 'ँ' => &["n"],
            _ => return None,
        })
    };
    let mut opts: Vec<Vec<&str>> = Vec::new();
    for (i, &c) in chars.iter().enumerate() {
        if let Some(l) = cons(c) {
            opts.push(vec![l]);
            match chars.get(i + 1) {
                Some(n) if vowel(*n).is_some() && !matches!(n, 'ं' | 'ँ') => {}
                Some('\u{94D}') => {}
                Some(_) => opts.push(vec!["a"]),
                None => opts.push(vec!["", "a"]),
            }
        } else if let Some(v) = vowel(c) {
            opts.push(v.to_vec());
        }
    }
    let mut out = vec![String::new()];
    for o in opts {
        out = out
            .iter()
            .flat_map(|p| o.iter().map(move |x| format!("{p}{x}")))
            .take(16)
            .collect();
    }
    out
}

/// Vulgar words never fill the first three places; the innocent reading leads.
#[test]
fn offensive_words_are_never_in_the_top_three() {
    for (input, want) in [
        ("chod", "छोड़"),
        ("chodo", "छोड़ो"),
        ("chodna", "छोड़ना"),
        ("chudi", "चूड़ी"),
        ("kutiya", "कुटिया"),
    ] {
        let out = convert("hi", input, 0);
        assert_eq!(out.candidates[0], want, "{out:?}");
    }
    let mut inputs: Vec<String> = [
        "chod",
        "chodo",
        "chodna",
        "chudi",
        "chut",
        "lund",
        "gaand",
        "randi",
        "bhosdi",
        "chutiya",
        "madarchod",
        "kutiya",
        "tatti",
        "chodenge",
        "chudai",
        "lauda",
        "laude",
        "randee",
        "bhosda",
    ]
    .iter()
    .map(|s| s.to_string())
    .collect();
    // Every listed Hindi pattern, romanised the ways people type it.
    for p in offensive_list()
        .iter()
        .filter(|p| p.scheme == "hi" && !p.exception)
    {
        for r in romanisations(&p.text) {
            inputs.push(r.clone());
            if p.prefix || p.part {
                for end in ["a", "i", "e", "on"] {
                    inputs.push(format!("{r}{end}"));
                }
            }
        }
    }
    assert!(inputs.len() > 100, "{}", inputs.len());
    for input in &inputs {
        let out = convert("hi", input, 0);
        assert!(
            out.candidates.contains(&out.exact),
            "{input}: exact missing"
        );
        assert_guarded("hi", input, &out);
    }
    assert_eq!(convert("hi", "prachodayat", 0).candidates[0], "प्रचोदयात्");
    assert!(!is_offensive("hi", "प्रचोदयात्"));
    let out = convert("bn", "choddo", 0);
    assert!(out.candidates[..2].contains(&"চোদ্দ".to_string()), "{out:?}");
    // Spelling variants match: nukta, candrabindu, nasal + virama.
    for w in ["लौडा", "भोस्डी", "रन्डी", "गांड़", "गान्ड", "गाँड"]
    {
        assert!(is_offensive("hi", w), "{w}");
    }
    // The user can still pick the word when it is the strict reading.
    let out = convert("hi", "chod", 0);
    assert_eq!(out.candidates.last(), Some(&out.exact));
    for w in [
        "पागल",
        "गधा",
        "कुत्ता",
        "मूर्ख",
        "लिंग",
        "छक्का",
        "ब्रांड",
        "कुटिया",
        "चौदह",
        "छोड़",
    ] {
        assert!(!is_offensive("hi", w), "{w} must not be listed");
    }
    assert!(is_offensive("hi", "मादरचोद") && is_offensive("mr", "चोद"));
    assert!(!is_offensive("ta", "चोद"));
}

/// No Devanagari code point leaks into another script's output.
#[test]
fn no_devanagari_leak() {
    let words = [
        "kaam",
        "vadhiya",
        "aaya",
        "kuttikal",
        "namaskaram",
        "bhalo",
        "kem",
        "pyaar",
        "ente",
    ];
    for id in indic::all_ids().filter(|id| !matches!(*id, "hi" | "mr")) {
        for w in words {
            for c in convert(id, w, 0).candidates {
                assert!(
                    !c.chars().any(|ch| ('\u{900}'..='\u{97F}').contains(&ch)
                        && !matches!(ch, '\u{964}' | '\u{965}')),
                    "{id} {w}: {c:?}"
                );
            }
        }
    }
}

fn random_input(rng: &mut Rng) -> String {
    const ALPHA: &[u8] =
        b"aaeiouknmtdrshlpbgyvcjzfqxwAEIOUTDNSRLMHKGJCZ.~_|^'`\",-?!<>:=0123456789 ";
    let len = rng.below(14);
    let mut s = String::new();
    for _ in 0..len {
        match rng.below(20) {
            0 => s.push(char::from_u32(rng.below(0x3000) as u32 + 0x80).unwrap_or('é')),
            1 => s.push(char::from_u32(rng.below(0x60) as u32 + 0x20).unwrap_or(' ')),
            _ => s.push(*rng.pick(ALPHA) as char),
        }
    }
    s
}

/// Never panics, output always NFC, JSON always parses, for any input.
#[test]
fn fuzz_translit_nfc_no_panic() {
    let cases = crate::fuzz::cases(if cfg!(debug_assertions) {
        100_000
    } else {
        1_000_000
    });
    let mut rng = Rng::new(crate::fuzz::base_seed() ^ 0x7472_616E);
    let ids: Vec<&str> = SCHEMES.iter().map(|s| s.id).collect();
    for i in 0..cases {
        let input = random_input(&mut rng);
        let id = ids[(i as usize) % ids.len()];
        let flags = (i & 1) as u32;
        let out = std::panic::catch_unwind(|| convert(id, &input, flags))
            .unwrap_or_else(|_| panic!("panic: {id} {input:?}"));
        assert!(out.candidates.len() <= MAX_CANDIDATES);
        for c in out.candidates.iter().chain([&out.exact]) {
            let nfc: String = c.nfc().collect();
            assert_eq!(*c, nfc, "{id} {input:?} -> {c:?} not NFC");
        }
        if !out.candidates.is_empty() {
            assert!(
                out.candidates.contains(&out.exact),
                "{id} {input:?}: exact missing"
            );
        }
        assert_guarded(id, &input, &out);
        if i % 997 == 0 {
            let j = convert_json(id, &input, flags);
            serde_json::from_str::<serde_json::Value>(&j)
                .unwrap_or_else(|e| panic!("{id} {input:?}: {e} in {j}"));
        }
    }
}

/// A 64-character word converts in well under a millisecond (release).
#[test]
fn speed_64_chars() {
    let word = "namastekaambahutacchhahaiaapkaisehainkyonnahinmaimkahansunderkri";
    assert_eq!(word.len(), 64);
    let mut worst = std::time::Duration::ZERO;
    for sc in SCHEMES {
        let input = match sc.id {
            "ko-2set" => "dkssudgktpdywkdsksgmsrnrdjdlqslekrhaktmqslekdkssudgktpdywkdsksgm",
            "zh-pinyin" => "ni3hao3zhong1guo2ren2wo3ai4ni3lv4se4de5shu1ni3hao3zhong1guo2ren2",
            _ => word,
        };
        convert(sc.id, &input[..64], 1);
        // Best of 5, so one preempted run on a busy machine does not fail the test.
        let mut best = std::time::Duration::MAX;
        for _ in 0..5 {
            let t = Instant::now();
            let out = convert(sc.id, &input[..64], 1);
            best = best.min(t.elapsed());
            assert!(!out.candidates.is_empty(), "{}: no candidates", sc.id);
        }
        worst = worst.max(best);
    }
    eprintln!("slowest 64-char conversion: {worst:?}");
    let limit = if cfg!(debug_assertions) { 40 } else { 2 };
    assert!(
        worst.as_millis() < limit,
        "slowest 64-char conversion took {worst:?}"
    );
}

#[test]
fn print_schemes_json() {
    if std::env::var("NP_TRANSLIT_DUMP").is_ok() {
        println!("{}", schemes_json());
    }
}
