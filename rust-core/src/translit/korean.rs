// SPDX-License-Identifier: GPL-3.0-or-later

//! Korean: Dubeolsik (2-set) key positions -> Hangul, and Revised
//! Romanization -> Hangul with ranked syllable splits (RR is lossy:
//! 한국어 is "hangugeo", so "hangugeo" also reads 한구거 and 항우거).

use super::{kbest, table, Output, MAX_CANDIDATES};
use std::sync::OnceLock;

const L: &str = "ㄱㄲㄴㄷㄸㄹㅁㅂㅃㅅㅆㅇㅈㅉㅊㅋㅌㅍㅎ";
const V: &str = "ㅏㅐㅑㅒㅓㅔㅕㅖㅗㅘㅙㅚㅛㅜㅝㅞㅟㅠㅡㅢㅣ";
const T: &str = "ㄱㄲㄳㄴㄵㄶㄷㄹㄺㄻㄼㄽㄾㄿㅀㅁㅂㅄㅅㅆㅇㅈㅊㅋㅌㅍㅎ";

fn idx(set: &str, c: char) -> Option<u32> {
    set.chars().position(|x| x == c).map(|p| p as u32)
}

fn is_vowel(c: char) -> bool {
    idx(V, c).is_some()
}

/// Precomposed syllable; `t` None for an open syllable.
fn syllable(l: char, v: char, t: Option<char>) -> Option<char> {
    let li = idx(L, l)?;
    let vi = idx(V, v)?;
    let ti = match t {
        Some(t) => idx(T, t)? + 1,
        None => 0,
    };
    char::from_u32(0xAC00 + (li * 21 + vi) * 28 + ti)
}

fn compound_vowel(a: char, b: char) -> Option<char> {
    Some(match (a, b) {
        ('ㅗ', 'ㅏ') => 'ㅘ',
        ('ㅗ', 'ㅐ') => 'ㅙ',
        ('ㅗ', 'ㅣ') => 'ㅚ',
        ('ㅜ', 'ㅓ') => 'ㅝ',
        ('ㅜ', 'ㅔ') => 'ㅞ',
        ('ㅜ', 'ㅣ') => 'ㅟ',
        ('ㅡ', 'ㅣ') => 'ㅢ',
        _ => return None,
    })
}

const FINAL_PAIRS: [(char, char, char); 11] = [
    ('ㄱ', 'ㅅ', 'ㄳ'),
    ('ㄴ', 'ㅈ', 'ㄵ'),
    ('ㄴ', 'ㅎ', 'ㄶ'),
    ('ㄹ', 'ㄱ', 'ㄺ'),
    ('ㄹ', 'ㅁ', 'ㄻ'),
    ('ㄹ', 'ㅂ', 'ㄼ'),
    ('ㄹ', 'ㅅ', 'ㄽ'),
    ('ㄹ', 'ㅌ', 'ㄾ'),
    ('ㄹ', 'ㅍ', 'ㄿ'),
    ('ㄹ', 'ㅎ', 'ㅀ'),
    ('ㅂ', 'ㅅ', 'ㅄ'),
];

fn compound_final(a: char, b: char) -> Option<char> {
    FINAL_PAIRS
        .iter()
        .find(|p| p.0 == a && p.1 == b)
        .map(|p| p.2)
}

fn split_final(t: char) -> Option<(char, char)> {
    FINAL_PAIRS.iter().find(|p| p.2 == t).map(|p| (p.0, p.1))
}

// ───────────────────────────── 2-set ─────────────────────────────

fn key_jamo(c: char) -> Option<char> {
    const LOWER: &str = "ㅁㅠㅊㅇㄷㄹㅎㅗㅑㅓㅏㅣㅡㅜㅐㅔㅂㄱㄴㅅㅕㅍㅈㅌㅛㅋ";
    let shifted = match c {
        'Q' => Some('ㅃ'),
        'W' => Some('ㅉ'),
        'E' => Some('ㄸ'),
        'R' => Some('ㄲ'),
        'T' => Some('ㅆ'),
        'O' => Some('ㅒ'),
        'P' => Some('ㅖ'),
        _ => None,
    };
    if shifted.is_some() {
        return shifted;
    }
    let l = c.to_ascii_lowercase();
    if l.is_ascii_lowercase() {
        LOWER.chars().nth((l as u8 - b'a') as usize)
    } else {
        None
    }
}

#[derive(Default)]
struct Syl {
    l: Option<char>,
    v: Option<char>,
    t: Option<char>,
}

impl Syl {
    fn flush(&mut self, out: &mut String) {
        match (self.l, self.v) {
            (Some(l), Some(v)) => out.extend(syllable(l, v, self.t)),
            (Some(l), None) => out.push(l),
            (None, Some(v)) => out.push(v),
            (None, None) => {}
        }
        *self = Syl::default();
    }
}

pub fn compose_jamo(jamo: impl Iterator<Item = Result<char, char>>) -> String {
    let mut out = String::new();
    let mut s = Syl::default();
    for j in jamo {
        let j = match j {
            Ok(j) => j,
            Err(lit) => {
                s.flush(&mut out);
                out.push(lit);
                continue;
            }
        };
        if is_vowel(j) {
            match (s.l, s.v, s.t) {
                (_, None, _) => s.v = Some(j),
                (Some(_), Some(v), None) | (None, Some(v), None) => match compound_vowel(v, j) {
                    Some(cv) => s.v = Some(cv),
                    None => {
                        s.flush(&mut out);
                        s.v = Some(j);
                    }
                },
                (_, Some(_), Some(t)) => {
                    // The final consonant moves to the new syllable.
                    let (keep, moved) = match split_final(t) {
                        Some((a, b)) => (Some(a), b),
                        None => (None, t),
                    };
                    s.t = keep;
                    s.flush(&mut out);
                    s.l = Some(moved);
                    s.v = Some(j);
                }
            }
        } else {
            match (s.l, s.v, s.t) {
                (None, None, _) => s.l = Some(j),
                (Some(_), None, _) | (None, Some(_), _) => {
                    s.flush(&mut out);
                    s.l = Some(j);
                }
                (Some(_), Some(_), None) => {
                    if idx(T, j).is_some() {
                        s.t = Some(j);
                    } else {
                        s.flush(&mut out);
                        s.l = Some(j);
                    }
                }
                (Some(_), Some(_), Some(t)) => match compound_final(t, j) {
                    Some(ct) => s.t = Some(ct),
                    None => {
                        s.flush(&mut out);
                        s.l = Some(j);
                    }
                },
            }
        }
    }
    s.flush(&mut out);
    out
}

pub fn convert_2set(input: &str) -> Output {
    let s = compose_jamo(input.chars().map(|c| key_jamo(c).ok_or(c)));
    Output {
        candidates: vec![s.clone()],
        exact: s,
    }
}

// ─────────────────────────── romanization ───────────────────────────

const VOWELS: [(&str, char); 21] = [
    ("yeo", 'ㅕ'),
    ("yae", 'ㅒ'),
    ("wae", 'ㅙ'),
    ("eo", 'ㅓ'),
    ("eu", 'ㅡ'),
    ("ae", 'ㅐ'),
    ("oe", 'ㅚ'),
    ("wi", 'ㅟ'),
    ("ya", 'ㅑ'),
    ("yo", 'ㅛ'),
    ("yu", 'ㅠ'),
    ("ye", 'ㅖ'),
    ("wa", 'ㅘ'),
    ("wo", 'ㅝ'),
    ("we", 'ㅞ'),
    ("ui", 'ㅢ'),
    ("a", 'ㅏ'),
    ("e", 'ㅔ'),
    ("i", 'ㅣ'),
    ("o", 'ㅗ'),
    ("u", 'ㅜ'),
];

fn onsets(s: &str) -> &'static [(char, u16)] {
    match s {
        "" => &[('ㅇ', 0)],
        "g" => &[('ㄱ', 0)],
        "k" => &[('ㅋ', 0), ('ㄱ', 1)],
        "kk" => &[('ㄲ', 0)],
        "n" => &[('ㄴ', 0)],
        "d" => &[('ㄷ', 0)],
        "t" => &[('ㅌ', 0), ('ㄷ', 1)],
        "tt" => &[('ㄸ', 0)],
        "r" | "l" => &[('ㄹ', 0)],
        "m" => &[('ㅁ', 0)],
        "b" => &[('ㅂ', 0)],
        "p" => &[('ㅍ', 0), ('ㅂ', 1)],
        "pp" => &[('ㅃ', 0)],
        "s" => &[('ㅅ', 0)],
        "ss" => &[('ㅆ', 0)],
        "j" => &[('ㅈ', 0)],
        "jj" => &[('ㅉ', 0)],
        "ch" => &[('ㅊ', 0)],
        "h" => &[('ㅎ', 0)],
        "f" => &[('ㅍ', 2)],
        "v" => &[('ㅂ', 2)],
        "z" => &[('ㅈ', 2)],
        _ => &[],
    }
}

fn codas(s: &str) -> &'static [(char, u16)] {
    match s {
        "k" => &[('ㄱ', 0), ('ㅋ', 2), ('ㄲ', 2)],
        "g" => &[('ㄱ', 0)],
        "kk" => &[('ㄲ', 0)],
        "n" => &[('ㄴ', 0)],
        "t" => &[
            ('ㅅ', 0),
            ('ㅆ', 1),
            ('ㄷ', 1),
            ('ㅈ', 2),
            ('ㅊ', 2),
            ('ㅌ', 2),
            ('ㅎ', 3),
        ],
        "d" => &[('ㄷ', 0)],
        "s" => &[('ㅅ', 0)],
        "ss" => &[('ㅆ', 0)],
        "j" => &[('ㅈ', 0)],
        "ch" => &[('ㅊ', 0)],
        "h" => &[('ㅎ', 0)],
        "l" => &[('ㄹ', 0)],
        "r" => &[('ㄹ', 1)],
        "m" => &[('ㅁ', 0)],
        "p" => &[('ㅂ', 0), ('ㅍ', 2)],
        "b" => &[('ㅂ', 0)],
        "ng" => &[('ㅇ', 0)],
        "lk" | "lg" => &[('ㄺ', 1)],
        "lm" => &[('ㄻ', 1)],
        "lb" => &[('ㄼ', 1)],
        "lp" => &[('ㄼ', 1), ('ㄿ', 2)],
        "ls" => &[('ㄽ', 2)],
        "lt" => &[('ㄾ', 2)],
        "lh" => &[('ㅀ', 2)],
        "ks" | "gs" => &[('ㄳ', 2)],
        "nj" => &[('ㄵ', 2)],
        "nh" => &[('ㄶ', 2)],
        "ps" | "bs" => &[('ㅄ', 2)],
        _ => &[],
    }
}

/// One choice point: (coda of the syllable before, onset or leftover after).
type Split = (Option<char>, Option<char>);

enum Piece {
    Vowel(char),
    Gap(Vec<(Split, u16)>),
    Lit(char),
}

/// Splits of a consonant run between two vowels (or at an edge).
fn gap_splits(
    run: &str,
    before_vowel: bool,
    next_vowel: Option<char>,
    nida: bool,
) -> Vec<(Split, u16)> {
    let after_vowel = next_vowel.is_some();
    let mut out: Vec<(Split, u16)> = Vec::new();
    for cut in 0..=run.len() {
        let (coda, onset) = run.split_at(cut);
        let coda_alts: Vec<(Option<char>, u16)> = if coda.is_empty() {
            vec![(None, 0)]
        } else if before_vowel {
            codas(coda).iter().map(|&(c, k)| (Some(c), k + 1)).collect()
        } else {
            continue;
        };
        let onset_alts: Vec<(Option<char>, u16)> = if after_vowel {
            onsets(onset).iter().map(|&(c, k)| (Some(c), k)).collect()
        } else if onset.is_empty() {
            vec![(None, 0)]
        } else {
            // Typed ahead of the next vowel: shown as a bare jamo.
            onsets(onset)
                .iter()
                .map(|&(c, k)| (Some(c), k + 2))
                .collect()
        };
        for &(c, kc) in &coda_alts {
            for &(o, ko) in &onset_alts {
                let mut cost = kc + ko;
                // m/ng before n or m: the spelling of 합니다, 한국말.
                if let (Some(cc), Some(oc)) = (c, o) {
                    if matches!(oc, 'ㄴ' | 'ㅁ') && after_vowel {
                        if cc == 'ㅁ' && oc == 'ㄴ' {
                            out.push(((Some('ㅂ'), o), if nida { cost } else { cost + 1 }));
                            if nida {
                                cost += 1;
                            }
                        } else if cc == 'ㅇ' {
                            out.push(((Some('ㄱ'), o), cost + 2));
                        }
                    }
                }
                out.push(((c, o), cost));
            }
        }
    }
    out.sort_by_key(|s| s.1);
    // "ss" before eo/eu is usually a past or existence stem (있어, 했어요,
    // 알겠습니다), not a ㅆ onset: ㅆ coda first, and before -seumnida ㅆ+ㅅ.
    if run == "ss" && before_vowel && matches!(next_vowel, Some('ㅓ' | 'ㅡ')) {
        let mut front = vec![((Some('ㅆ'), Some('ㅇ')), 0)];
        if nida && next_vowel == Some('ㅡ') {
            front.insert(0, ((Some('ㅆ'), Some('ㅅ')), 0));
        }
        out.retain(|s| !front.iter().any(|f| f.0 == s.0));
        front.append(&mut out);
        out = front;
    }
    out
}

fn rr_words() -> &'static table::WordTable {
    static W: OnceLock<table::WordTable> = OnceLock::new();
    W.get_or_init(|| table::parse_words(include_str!("../../data/translit/words_ko.tsv")))
}

pub fn convert_rr(input: &str) -> Output {
    let lower = input.to_ascii_lowercase();
    let mut cands: Vec<String> = rr_words().get(lower.as_str()).cloned().unwrap_or_default();
    let nida = lower.ends_with("mnida") || lower.ends_with("mnikka");
    // Tokenise: vowels, consonant runs (split at '-'), literals.
    let chars: Vec<char> = lower.chars().collect();
    let mut pieces: Vec<Piece> = Vec::new();
    let mut run = String::new();
    let mut i = 0;
    let mut runs: Vec<(usize, String)> = Vec::new(); // index in pieces, text
    let flush_run = |run: &mut String, pieces: &mut Vec<Piece>, runs: &mut Vec<(usize, String)>| {
        runs.push((pieces.len(), std::mem::take(run)));
        pieces.push(Piece::Gap(Vec::new()));
    };
    while i < chars.len() {
        let rest: String = chars[i..].iter().take(3).collect();
        if let Some(&(lat, v)) = VOWELS.iter().find(|(lat, _)| rest.starts_with(lat)) {
            flush_run(&mut run, &mut pieces, &mut runs);
            pieces.push(Piece::Vowel(v));
            i += lat.len();
            continue;
        }
        let c = chars[i];
        i += 1;
        if c.is_ascii_lowercase() {
            run.push(c);
        } else if c == '-' || c == '\'' {
            // Explicit syllable break inside a run.
            flush_run(&mut run, &mut pieces, &mut runs);
        } else {
            flush_run(&mut run, &mut pieces, &mut runs);
            pieces.push(Piece::Lit(c));
        }
    }
    flush_run(&mut run, &mut pieces, &mut runs);
    // Reverse order: inserting literals must not shift runs still to come.
    for (at, text) in runs.into_iter().rev() {
        let before_vowel = at > 0 && matches!(pieces[at - 1], Piece::Vowel(_));
        let next_vowel = match pieces.get(at + 1) {
            Some(Piece::Vowel(v)) => Some(*v),
            _ => None,
        };
        let mut splits = gap_splits(&text, before_vowel, next_vowel, nida);
        if splits.is_empty() {
            // Not Korean: keep the letters.
            for c in text.chars().rev() {
                pieces.insert(at + 1, Piece::Lit(c));
            }
            splits = vec![((None, None), 0)];
        }
        pieces[at] = Piece::Gap(splits);
    }
    let gaps: Vec<usize> = (0..pieces.len())
        .filter(|&p| matches!(pieces[p], Piece::Gap(_)))
        .collect();
    let costs: Vec<Vec<u16>> = gaps
        .iter()
        .map(|&g| match &pieces[g] {
            Piece::Gap(s) => s.iter().map(|x| x.1).collect(),
            _ => vec![0],
        })
        .collect();
    let mut rendered: Vec<String> = Vec::new();
    kbest::enumerate(&costs, 64, |pick| {
        // Gap choices into a jamo stream with syllable boundaries.
        let mut out = String::new();
        let mut cur: Option<(char, char)> = None; // onset, vowel
        let mut gi = 0;
        for p in &pieces {
            match p {
                Piece::Gap(splits) => {
                    let ((coda, onset), _) = splits[pick[gi]];
                    gi += 1;
                    match cur.take() {
                        Some((l, '\0')) => out.push(l),
                        Some((l, v)) => out.extend(syllable(l, v, coda)),
                        None => {}
                    }
                    if let Some(o) = onset {
                        cur = Some((o, '\0'));
                    }
                }
                Piece::Vowel(v) => match cur {
                    Some((l, '\0')) => cur = Some((l, *v)),
                    _ => {
                        if let Some((l, v0)) = cur.take() {
                            out.extend(syllable(l, v0, None));
                        }
                        cur = Some(('ㅇ', *v));
                    }
                },
                Piece::Lit(c) => {
                    if let Some((l, v)) = cur.take() {
                        if v == '\0' {
                            out.push(l);
                        } else {
                            out.extend(syllable(l, v, None));
                        }
                    }
                    out.push(*c);
                }
            }
        }
        if let Some((l, v)) = cur {
            if v == '\0' {
                out.push(l);
            } else {
                out.extend(syllable(l, v, None));
            }
        }
        if !rendered.contains(&out) {
            rendered.push(out);
        }
        rendered.len() >= MAX_CANDIDATES
    });
    let exact = rendered.first().cloned().unwrap_or_default();
    for r in rendered {
        if !cands.contains(&r) {
            cands.push(r);
        }
    }
    Output {
        candidates: cands,
        exact,
    }
}
