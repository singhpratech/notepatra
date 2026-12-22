// SPDX-License-Identifier: GPL-3.0-or-later

//! Phonetic typing: the pending Latin word -> ranked native-script candidates.
//!
//! Stateless: the caller passes the whole pending word on every keystroke.
//! Output is NFC by construction (precomposed Latin/Hangul/kana, decomposed
//! Indic nukta letters, which are NFC composition exclusions). Input outside
//! printable ASCII and the precomposed Latin letters U+00C0..U+024F gives an
//! empty result, so arbitrary text can never leak a non-NFC sequence through.

mod accents;
mod indic;
mod kana;
mod kbest;
mod korean;
mod lexicon;
mod pinyin;
mod russian;
mod table;
#[cfg(test)]
mod tests;

use std::sync::OnceLock;

/// Most candidates returned for one word.
pub const MAX_CANDIDATES: usize = 8;
/// Longer pending words are not transliterated (the caller commits as typed).
pub const MAX_INPUT_CHARS: usize = 256;
/// `flags` bit 0: native digits (Hindi only).
pub const FLAG_NATIVE_DIGITS: u32 = 1;

#[derive(Debug, Default, Clone, PartialEq, Eq)]
pub struct Output {
    pub candidates: Vec<String>,
    pub exact: String,
}

pub struct SchemeInfo {
    pub id: &'static str,
    pub name: &'static str,
    pub native: &'static str,
    pub script: &'static str,
    /// "phonetic", "keyboard" (key positions), "accents" or "tones".
    pub kind: &'static str,
    pub native_digits: bool,
}

/// Priority order (UI order).
pub const SCHEMES: &[SchemeInfo] = &[
    s("hi", "Hindi", "हिन्दी", "Deva", "phonetic", true),
    s("mr", "Marathi", "मराठी", "Deva", "phonetic", false),
    s("bn", "Bengali", "বাংলা", "Beng", "phonetic", false),
    s("gu", "Gujarati", "ગુજરાતી", "Gujr", "phonetic", false),
    s("pa", "Punjabi", "ਪੰਜਾਬੀ", "Guru", "phonetic", false),
    s("ta", "Tamil", "தமிழ்", "Taml", "phonetic", false),
    s("te", "Telugu", "తెలుగు", "Telu", "phonetic", false),
    s("kn", "Kannada", "ಕನ್ನಡ", "Knda", "phonetic", false),
    s("ml", "Malayalam", "മലയാളം", "Mlym", "phonetic", false),
    s("fr", "French", "Français", "Latn", "accents", false),
    s("es", "Spanish", "Español", "Latn", "accents", false),
    s("de", "German", "Deutsch", "Latn", "accents", false),
    s("pt", "Portuguese", "Português", "Latn", "accents", false),
    s(
        "ko-2set",
        "Korean (2-set keyboard)",
        "한국어 (두벌식)",
        "Hang",
        "keyboard",
        false,
    ),
    s(
        "ko-rr",
        "Korean (romanization)",
        "한국어 (로마자)",
        "Hang",
        "phonetic",
        false,
    ),
    s(
        "ja-kana",
        "Japanese (kana)",
        "日本語 (かな)",
        "Hira",
        "phonetic",
        false,
    ),
    s(
        "zh-pinyin",
        "Chinese (pinyin tones)",
        "汉语拼音",
        "Latn",
        "tones",
        false,
    ),
    s("ru", "Russian", "русский", "Cyrl", "phonetic", false),
];

const fn s(
    id: &'static str,
    name: &'static str,
    native: &'static str,
    script: &'static str,
    kind: &'static str,
    native_digits: bool,
) -> SchemeInfo {
    SchemeInfo {
        id,
        name,
        native,
        script,
        kind,
        native_digits,
    }
}

/// Non-alphanumeric characters the scheme reads as part of a word, so the
/// caller keeps them in the pending buffer instead of committing on them.
pub fn word_chars(id: &str) -> String {
    match id {
        "fr" => "'`^\",<>".into(),
        "es" => "'\"~?!".into(),
        "de" => "\"".into(),
        "pt" => "'`^~,".into(),
        "ko-rr" => "-'".into(),
        "ja-kana" => "-'.,[]".into(),
        "zh-pinyin" => "012345:".into(),
        "ru" => "'#".into(),
        _ => match indic::scheme(id) {
            Some(sc) => {
                let mut w = sc.table().word_chars.clone();
                if sc.native_digits {
                    w.push_str("0123456789");
                }
                w
            }
            None => String::new(),
        },
    }
}

pub fn schemes_json() -> String {
    let mut out = String::from("[");
    for (i, sc) in SCHEMES.iter().enumerate() {
        if i > 0 {
            out.push(',');
        }
        out.push_str("{\"id\":");
        json_str(&mut out, sc.id);
        out.push_str(",\"name\":");
        json_str(&mut out, sc.name);
        out.push_str(",\"native\":");
        json_str(&mut out, sc.native);
        out.push_str(",\"script\":");
        json_str(&mut out, sc.script);
        out.push_str(",\"kind\":");
        json_str(&mut out, sc.kind);
        out.push_str(",\"native_digits\":");
        out.push_str(if sc.native_digits { "true" } else { "false" });
        out.push_str(",\"word_chars\":");
        json_str(&mut out, &word_chars(sc.id));
        out.push('}');
    }
    out.push(']');
    out
}

fn input_ok(input: &str) -> bool {
    input.chars().count() <= MAX_INPUT_CHARS
        && input
            .chars()
            .all(|c| (' '..='~').contains(&c) || ('\u{C0}'..='\u{24F}').contains(&c))
}

pub fn convert(scheme: &str, input: &str, flags: u32) -> Output {
    if input.is_empty() || !input_ok(input) || !SCHEMES.iter().any(|s| s.id == scheme) {
        return Output::default();
    }
    let mut out = match scheme {
        "fr" | "es" | "de" | "pt" => accents::convert(scheme, input),
        "ko-2set" => korean::convert_2set(input),
        "ko-rr" => korean::convert_rr(input),
        "ja-kana" => kana::convert(input),
        "zh-pinyin" => pinyin::convert(input),
        "ru" => russian::convert(input),
        _ => match indic::scheme(scheme) {
            Some(sc) => sc.convert(input, flags & FLAG_NATIVE_DIGITS != 0 && sc.native_digits),
            None => return Output::default(),
        },
    };
    finish(&mut out);
    demote_offensive(scheme, &mut out);
    out
}

struct Pattern {
    scheme: String,
    text: String,
    prefix: bool,
    part: bool,
    exception: bool,
}

/// data/translit/offensive.tsv: `scheme<TAB>[!]word | stem* | *part*`
/// (`!` marks a clean word the other patterns would catch).
fn offensive_list() -> &'static [Pattern] {
    static LIST: OnceLock<Vec<Pattern>> = OnceLock::new();
    LIST.get_or_init(|| {
        include_str!("../../data/translit/offensive.tsv")
            .lines()
            .filter(|l| !l.starts_with('#'))
            .filter_map(|l| l.split_once('\t'))
            .filter_map(|(sc, pat)| {
                let pat = pat.trim();
                let (exception, pat) = match pat.strip_prefix('!') {
                    Some(p) => (true, p),
                    None => (false, pat),
                };
                let part = pat.starts_with('*');
                let core = pat.trim_start_matches('*');
                let prefix = !part && core.ends_with('*');
                let text = fold(&table::nfc_fix(core.trim_end_matches('*')));
                (!text.is_empty()).then(|| Pattern {
                    scheme: sc.to_string(),
                    text,
                    prefix,
                    part,
                    exception,
                })
            })
            .collect()
    })
}

/// Spelling-insensitive form for matching: no nukta, candrabindu and tippi
/// as anusvara, a nasal + virama before a consonant as anusvara, no virama.
fn fold(s: &str) -> String {
    let cps: Vec<u32> = s.chars().map(|c| c as u32).collect();
    let mut out = String::with_capacity(s.len());
    let rel = |cp: u32| {
        (0x900..0xD80)
            .contains(&cp)
            .then_some((cp & !0x7F, cp & 0x7F))
    };
    for (i, &cp) in cps.iter().enumerate() {
        let Some((block, r)) = rel(cp) else {
            out.push(char::from_u32(cp).unwrap_or(' '));
            continue;
        };
        let mapped = match r {
            0x3C => None,
            0x01 => Some(block + 0x02),
            0x70 if block == 0xA00 => Some(0xA02),
            0x4D => {
                let prev_nasal = i > 0
                    && rel(cps[i - 1]).is_some_and(|(b, pr)| {
                        b == block && matches!(pr, 0x19 | 0x1E | 0x23 | 0x28 | 0x2E)
                    });
                let next_cons = cps
                    .get(i + 1)
                    .and_then(|&n| rel(n))
                    .is_some_and(|(b, nr)| b == block && (0x15..=0x39).contains(&nr));
                if prev_nasal && next_cons {
                    out.pop();
                    Some(block + 0x02)
                } else {
                    None
                }
            }
            _ => Some(cp),
        };
        if let Some(c) = mapped.and_then(char::from_u32) {
            out.push(c);
        }
    }
    out
}

fn is_offensive(scheme: &str, word: &str) -> bool {
    let w = fold(word);
    let hit = |p: &Pattern| {
        p.scheme == scheme
            && if p.part {
                w.contains(&p.text)
            } else if p.prefix {
                w.starts_with(&p.text)
            } else {
                w == p.text
            }
    };
    let list = offensive_list();
    list.iter().any(|p| !p.exception && hit(p)) && !list.iter().any(|p| p.exception && hit(p))
}

/// Offensive words never fill one of the first three places: they move to
/// the end, and one that would still be in the top three is dropped, except
/// `exact`, which always stays.
fn demote_offensive(scheme: &str, out: &mut Output) {
    if !out.candidates.iter().any(|c| is_offensive(scheme, c)) {
        return;
    }
    let (bad, mut good): (Vec<String>, Vec<String>) = out
        .candidates
        .drain(..)
        .partition(|c| is_offensive(scheme, c));
    let has_exact = bad.contains(&out.exact);
    for b in bad {
        if good.len() >= 3 && b != out.exact {
            good.push(b);
        }
    }
    if has_exact {
        good.push(out.exact.clone());
    }
    out.candidates = good;
}

/// Dedupe, drop empties, cap, and keep `exact` reachable.
fn finish(out: &mut Output) {
    let mut seen: Vec<String> = Vec::with_capacity(MAX_CANDIDATES);
    for c in out.candidates.drain(..) {
        if !c.is_empty() && !seen.contains(&c) {
            seen.push(c);
        }
    }
    seen.truncate(MAX_CANDIDATES);
    if out.exact.is_empty() {
        if let Some(first) = seen.first() {
            out.exact = first.clone();
        }
    } else if !seen.contains(&out.exact) {
        if seen.len() == MAX_CANDIDATES {
            seen.pop();
        }
        seen.push(out.exact.clone());
    }
    out.candidates = seen;
}

pub fn convert_json(scheme: &str, input: &str, flags: u32) -> String {
    let o = convert(scheme, input, flags);
    let mut s = String::from("{\"candidates\":[");
    for (i, c) in o.candidates.iter().enumerate() {
        if i > 0 {
            s.push(',');
        }
        json_str(&mut s, c);
    }
    s.push_str("],\"exact\":");
    json_str(&mut s, &o.exact);
    s.push('}');
    s
}

/// Reserved for dictionary packs (kanji, hanzi, lexicons). None exist yet.
pub fn load_pack(_scheme: &str, _path: &str) -> i32 {
    0
}

pub(crate) fn json_str(out: &mut String, s: &str) {
    out.push('"');
    for c in s.chars() {
        match c {
            '"' => out.push_str("\\\""),
            '\\' => out.push_str("\\\\"),
            '\n' => out.push_str("\\n"),
            '\r' => out.push_str("\\r"),
            '\t' => out.push_str("\\t"),
            c if (c as u32) < 0x20 || c == '\u{7f}' => {
                out.push_str(&format!("\\u{:04x}", c as u32));
            }
            c => out.push(c),
        }
    }
    out.push('"');
}

/// "Kaam": first letter upper, at least one more letter, no other uppercase.
pub(crate) fn is_title_case(s: &str) -> bool {
    let mut it = s.chars();
    match it.next() {
        Some(c) if c.is_ascii_uppercase() => {
            let rest: Vec<char> = it.collect();
            rest.iter().any(|c| c.is_ascii_lowercase())
                && !rest.iter().any(|c| c.is_ascii_uppercase())
        }
        _ => false,
    }
}
