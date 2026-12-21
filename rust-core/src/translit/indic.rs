// SPDX-License-Identifier: GPL-3.0-or-later

//! One phonetic engine for the Indic scripts. Rules map Latin to phonemes
//! written as Devanagari code points; a per-script renderer maps those to
//! Bengali, Gurmukhi, Gujarati, Tamil, Telugu, Kannada or Malayalam (the
//! Unicode blocks share the ISCII layout, so most letters are an offset).

use super::lexicon::Lexicon;
use super::{is_title_case, kbest, table, Output, MAX_CANDIDATES};
use std::collections::HashMap;
use std::sync::OnceLock;

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub enum Ph {
    /// Devanagari consonant code point, nukta.
    C(u16, bool),
    /// Devanagari independent vowel code point (अ = inherent).
    V(u16),
    Anu,
    Candra,
    Visarga,
    Halant,
    Zwnj,
    Zwj,
    Avagraha,
    Om,
    Danda,
    DDanda,
    /// Malayalam: the consonant before it takes its chillu form.
    Chillu,
    /// Bengali ৎ.
    KhandaTa,
    /// Between two consonants: conjunct (the default; a no-op marker).
    Join,
    /// Between two consonants: keep the inherent vowel of the first.
    Schwa,
    Lit(char),
    Digit(u8),
}

const INHERENT: u16 = 0x0905;

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
enum Script {
    Deva,
    Beng,
    Guru,
    Gujr,
    Taml,
    Telu,
    Knda,
    Mlym,
}

#[derive(Clone, Copy, PartialEq, Eq)]
enum Junction {
    /// Hindi-style: weak medial clusters keep the inherent vowel by default.
    Schwa,
    /// Dravidian: every consonant cluster is written as typed.
    Always,
}

pub struct Scheme {
    pub id: &'static str,
    script: Script,
    pub native_digits: bool,
    junction: Junction,
    final_virama: bool,
    layers: &'static [&'static str],
    words_tsv: &'static str,
    /// Packed `lexicon_<id>.txt` (build.rs), empty when the scheme has none.
    lexicon_bin: &'static [u8],
    rules: OnceLock<RuleTable>,
    words: OnceLock<table::WordTable>,
    lexicon: OnceLock<Option<Lexicon>>,
}

const BASE: &str = include_str!("../../data/translit/indic_base.tsv");
const DRAV: &str = include_str!("../../data/translit/indic_dravidian.tsv");

static INDIC: [Scheme; 9] = [
    sch(
        "hi",
        Script::Deva,
        true,
        Junction::Schwa,
        false,
        &[BASE, include_str!("../../data/translit/indic_hi.tsv")],
        include_str!("../../data/translit/words_hi.tsv"),
    )
    .with_lexicon(include_bytes!(concat!(env!("OUT_DIR"), "/lexicon_hi.bin"))),
    sch(
        "mr",
        Script::Deva,
        false,
        Junction::Schwa,
        false,
        &[BASE, include_str!("../../data/translit/indic_mr.tsv")],
        include_str!("../../data/translit/words_mr.tsv"),
    ),
    sch(
        "bn",
        Script::Beng,
        false,
        Junction::Schwa,
        false,
        &[BASE, include_str!("../../data/translit/indic_bn.tsv")],
        include_str!("../../data/translit/words_bn.tsv"),
    ),
    sch(
        "gu",
        Script::Gujr,
        false,
        Junction::Schwa,
        false,
        &[BASE, include_str!("../../data/translit/indic_gu.tsv")],
        include_str!("../../data/translit/words_gu.tsv"),
    ),
    sch(
        "pa",
        Script::Guru,
        false,
        Junction::Schwa,
        false,
        &[BASE, include_str!("../../data/translit/indic_pa.tsv")],
        include_str!("../../data/translit/words_pa.tsv"),
    ),
    sch(
        "ta",
        Script::Taml,
        false,
        Junction::Always,
        true,
        &[BASE, DRAV, include_str!("../../data/translit/indic_ta.tsv")],
        include_str!("../../data/translit/words_ta.tsv"),
    ),
    sch(
        "te",
        Script::Telu,
        false,
        Junction::Always,
        true,
        &[BASE, DRAV, include_str!("../../data/translit/indic_te.tsv")],
        include_str!("../../data/translit/words_te.tsv"),
    ),
    sch(
        "kn",
        Script::Knda,
        false,
        Junction::Always,
        true,
        &[BASE, DRAV, include_str!("../../data/translit/indic_kn.tsv")],
        include_str!("../../data/translit/words_kn.tsv"),
    ),
    sch(
        "ml",
        Script::Mlym,
        false,
        Junction::Always,
        true,
        &[BASE, DRAV, include_str!("../../data/translit/indic_ml.tsv")],
        include_str!("../../data/translit/words_ml.tsv"),
    ),
];

const fn sch(
    id: &'static str,
    script: Script,
    native_digits: bool,
    junction: Junction,
    final_virama: bool,
    layers: &'static [&'static str],
    words_tsv: &'static str,
) -> Scheme {
    Scheme {
        id,
        script,
        native_digits,
        junction,
        final_virama,
        layers,
        words_tsv,
        lexicon_bin: &[],
        rules: OnceLock::new(),
        words: OnceLock::new(),
        lexicon: OnceLock::new(),
    }
}

impl Scheme {
    const fn with_lexicon(mut self, bin: &'static [u8]) -> Scheme {
        self.lexicon_bin = bin;
        self
    }
}

pub fn scheme(id: &str) -> Option<&'static Scheme> {
    INDIC.iter().find(|s| s.id == id)
}

#[cfg(test)]
pub fn all_ids() -> impl Iterator<Item = &'static str> {
    INDIC.iter().map(|s| s.id)
}

// ─────────────────────────── rule tables ───────────────────────────

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
enum Pre {
    Any,
    Initial,
    AfterC,
    AfterV,
}

#[derive(Clone, Copy, PartialEq, Eq, Debug)]
enum Post {
    Any,
    Final,
    Next(u8),
}

#[derive(Clone, Debug)]
struct Rule {
    full: String,
    pre: Pre,
    post: Post,
    alts: Vec<(Vec<Ph>, u16)>,
}

pub struct RuleTable {
    map: HashMap<String, Vec<Rule>>,
    max_key: usize,
    pub word_chars: String,
    /// `@` lines: extra readings of one phoneme, tried only against the lexicon.
    variants: Vec<(Ph, Vec<(Ph, u16)>)>,
    /// `=` lines: English-spelling respellings of the typed word.
    respell: Vec<Respell>,
}

struct Respell {
    from: String,
    at_end: bool,
    to: String,
    /// Applied only when another rewrite applies too.
    weak: bool,
}

fn parse_key(full: &str) -> (Pre, &str, Post) {
    let (pre, rest) = if full.len() > 2 && full.starts_with("<C") {
        (Pre::AfterC, &full[2..])
    } else if full.len() > 2 && full.starts_with("<V") {
        (Pre::AfterV, &full[2..])
    } else if full.len() > 1 && full.starts_with('^') {
        (Pre::Initial, &full[1..])
    } else {
        (Pre::Any, full)
    };
    let b = rest.as_bytes();
    if b.len() > 1 && b[b.len() - 1] == b'$' {
        return (pre, &rest[..rest.len() - 1], Post::Final);
    }
    if b.len() > 2 && b[b.len() - 2] == b'>' && b"CKJRTPNSV".contains(&b[b.len() - 1]) {
        return (pre, &rest[..rest.len() - 2], Post::Next(b[b.len() - 1]));
    }
    (pre, rest, Post::Any)
}

fn parse_phonemes(s: &str) -> Vec<Ph> {
    let mut out: Vec<Ph> = Vec::new();
    let mut it = s.chars().peekable();
    while let Some(c) = it.next() {
        if c == '{' {
            let mut name = String::new();
            for d in it.by_ref() {
                if d == '}' {
                    break;
                }
                name.push(d);
            }
            out.push(match name.as_str() {
                "zwnj" => Ph::Zwnj,
                "zwj" => Ph::Zwj,
                "chillu" => Ph::Chillu,
                "khandata" => Ph::KhandaTa,
                "join" => Ph::Join,
                "schwa" => Ph::Schwa,
                _ => continue,
            });
            continue;
        }
        let u = c as u32;
        let ph = match u {
            0x093C => {
                if let Some(Ph::C(cp, _)) = out.last().copied() {
                    *out.last_mut().unwrap() = Ph::C(cp, true);
                }
                continue;
            }
            0x0915..=0x0939 => Ph::C(u as u16, false),
            0x0958..=0x095F => {
                const B: [u16; 8] = [0x915, 0x916, 0x917, 0x91C, 0x921, 0x922, 0x92B, 0x92F];
                Ph::C(B[(u - 0x958) as usize], true)
            }
            0x0904..=0x0914 | 0x0960 | 0x0961 => Ph::V(u as u16),
            // A vowel sign in a rule is the vowel: never leak a Devanagari
            // matra into another script.
            0x093E..=0x094C | 0x0962 | 0x0963 => {
                match (0x0904..=0x0961).find(|&v| deva_matra(v) == Some(u as u16)) {
                    Some(v) => Ph::V(v),
                    None => Ph::Lit(c),
                }
            }
            0x0901 => Ph::Candra,
            0x0902 => Ph::Anu,
            0x0903 => Ph::Visarga,
            0x094D => Ph::Halant,
            0x093D => Ph::Avagraha,
            0x0950 => Ph::Om,
            0x0964 => Ph::Danda,
            0x0965 => Ph::DDanda,
            0x200C => Ph::Zwnj,
            0x200D => Ph::Zwj,
            _ => Ph::Lit(c),
        };
        out.push(ph);
    }
    out
}

fn parse_alt(a: &str, pos: usize) -> (Vec<Ph>, u16) {
    let default = (pos * 2) as u16;
    if let Some((body, cost)) = a.rsplit_once(':') {
        if let Ok(n) = cost.parse::<u16>() {
            return (parse_phonemes(body), n);
        }
    }
    (parse_phonemes(a), default)
}

fn build_rules(layers: &[&str]) -> RuleTable {
    let mut map: HashMap<String, Vec<Rule>> = HashMap::new();
    let mut variants: Vec<(Ph, Vec<(Ph, u16)>)> = Vec::new();
    let mut respell: Vec<Respell> = Vec::new();
    for text in layers {
        for line in text.lines() {
            let line = line.trim_end_matches('\r');
            if line.trim().is_empty() || line.starts_with('#') {
                continue;
            }
            let mut cols = line.split('\t');
            let full = match cols.next() {
                Some(k) if !k.is_empty() => k,
                _ => continue,
            };
            let raw: Vec<&str> = cols.collect();
            let alts: Vec<&str> = raw.iter().copied().filter(|a| !a.is_empty()).collect();
            if let Some(ph) = full.strip_prefix('@') {
                let from = parse_phonemes(ph);
                variants.retain(|v: &(Ph, Vec<(Ph, u16)>)| Some(&v.0) != from.first());
                if let ([from], false) = (from.as_slice(), alts.is_empty() || alts == ["-"]) {
                    let to = alts
                        .iter()
                        .enumerate()
                        .filter_map(|(i, a)| match parse_alt(a, i + 1) {
                            (p, c) if p.len() == 1 => Some((p[0], c)),
                            _ => None,
                        })
                        .collect();
                    variants.push((*from, to));
                }
                continue;
            }
            if let Some(from) = full.strip_prefix('=') {
                let (from, at_end) = match from.strip_suffix('$') {
                    Some(f) => (f, true),
                    None => (from, false),
                };
                respell.retain(|r: &Respell| r.from != from || r.at_end != at_end);
                let to = raw.first().copied().unwrap_or("");
                if !from.is_empty() && to != "-" {
                    respell.push(Respell {
                        from: from.to_string(),
                        at_end,
                        to: to.to_string(),
                        weak: raw.get(1) == Some(&"weak"),
                    });
                }
                continue;
            }
            let (pre, key, post) = parse_key(full);
            let list = map.entry(key.to_string()).or_default();
            list.retain(|r| r.full != full);
            if alts.is_empty() || alts == ["-"] {
                continue;
            }
            let mut parsed: Vec<(Vec<Ph>, u16)> = alts
                .iter()
                .enumerate()
                .map(|(i, a)| parse_alt(a, i))
                .collect();
            parsed.sort_by_key(|a| a.1);
            list.push(Rule {
                full: full.to_string(),
                pre,
                post,
                alts: parsed,
            });
        }
    }
    map.retain(|_, v| !v.is_empty());
    let max_key = map.keys().map(|k| k.chars().count()).max().unwrap_or(1);
    let mut wc: Vec<char> = map
        .keys()
        .flat_map(|k| k.chars())
        .filter(|c| c.is_ascii() && !c.is_ascii_alphanumeric())
        .collect();
    wc.sort_unstable();
    wc.dedup();
    RuleTable {
        map,
        max_key,
        word_chars: wc.into_iter().collect(),
        variants,
        respell,
    }
}

// ─────────────────────────── classes ───────────────────────────

fn is_class(cp: u16, class: u8) -> bool {
    match class {
        b'K' => (0x915..=0x918).contains(&cp),
        b'J' => (0x91A..=0x91D).contains(&cp),
        b'R' => (0x91F..=0x922).contains(&cp),
        b'T' => (0x924..=0x927).contains(&cp),
        b'P' => (0x92A..=0x92D).contains(&cp),
        b'N' => matches!(cp, 0x919 | 0x91E | 0x923 | 0x928 | 0x929 | 0x92E),
        b'S' => {
            ["K", "J", "R", "T", "P"]
                .iter()
                .any(|c| is_class(cp, c.as_bytes()[0]))
                || (0x936..=0x938).contains(&cp)
        }
        b'C' => true,
        _ => false,
    }
}

fn class_spec(class: u8) -> u8 {
    match class {
        b'C' | b'V' => 1,
        b'S' => 2,
        _ => 3,
    }
}

fn is_aspirate_pair(c1: u16) -> bool {
    matches!(
        c1,
        0x915 | 0x917 | 0x91A | 0x91C | 0x91F | 0x921 | 0x924 | 0x926 | 0x92A | 0x92C
    )
}

fn strong_cluster(c1: u16, c2: u16) -> bool {
    c1 == c2
        || (c2 == c1 + 1 && is_aspirate_pair(c1))
        || matches!(c2, 0x92F | 0x930 | 0x935 | 0x939)
        || (0x936..=0x938).contains(&c1)
        // homorganic nasal + stop: न्द म्ब ण्ड ञ्ज ङ्क
        || (c1 == 0x928 && is_class(c2, b'T'))
        || (c1 == 0x92E && is_class(c2, b'P'))
        || (c1 == 0x923 && is_class(c2, b'R'))
        || (c1 == 0x91E && is_class(c2, b'J'))
        || (c1 == 0x919 && is_class(c2, b'K'))
}

// ─────────────────────────── conversion ───────────────────────────

enum Tok<'a> {
    Rules(&'a [Rule]),
    Lit(char),
    Digit(u8),
}

impl Scheme {
    pub fn table(&self) -> &RuleTable {
        self.rules.get_or_init(|| build_rules(self.layers))
    }

    fn word_table(&self) -> &table::WordTable {
        self.words
            .get_or_init(|| table::parse_words(self.words_tsv))
    }

    #[cfg(test)]
    pub fn lexicon_for_test(&self) -> Option<&Lexicon> {
        self.lexicon()
    }

    #[cfg(test)]
    pub fn words_for_test(&self) -> &table::WordTable {
        self.word_table()
    }

    fn lexicon(&self) -> Option<&Lexicon> {
        self.lexicon
            .get_or_init(|| Lexicon::decode(self.lexicon_bin))
            .as_ref()
            .filter(|l| l.len() > 0)
    }

    /// Word table first, then lexicon words found among the alternative
    /// readings (confident ones before the rule output), then the rules.
    pub fn convert(&self, input: &str, native_digits: bool) -> Output {
        let words = self.word_table();
        let mut cands: Vec<String> = Vec::new();
        let push = |list: &[String], cands: &mut Vec<String>| {
            for w in list {
                if !cands.contains(w) {
                    cands.push(w.clone());
                }
            }
        };
        let push_words = |key: &str, cands: &mut Vec<String>| {
            if let Some(v) = words.get(key) {
                push(v, cands);
            }
        };
        push_words(input, &mut cands);
        // "Kaam" at a sentence start is capitalised, not ITRANS uppercase.
        let lower = input.to_ascii_lowercase();
        let title = is_title_case(input);
        let key = if title { &lower } else { input };
        if title {
            push_words(&lower, &mut cands);
        }
        let mut rules = Vec::new();
        if title {
            self.rule_candidates(&lower, native_digits, &mut rules);
        }
        self.rule_candidates(input, native_digits, &mut rules);
        let (sure, unsure) = self.lexicon_candidates(key);
        push(&sure, &mut cands);
        push(&rules[..rules.len().min(1)], &mut cands);
        push(&unsure, &mut cands);
        push(&rules, &mut cands);
        Output {
            candidates: cands,
            exact: self.strict(key, native_digits),
        }
    }

    /// Lexicon words reachable from the typed word, best first, split into
    /// those that outrank the rule reading and those that follow it.
    fn lexicon_candidates(&self, key: &str) -> (Vec<String>, Vec<String>) {
        let lex = match self.lexicon() {
            Some(l) if key.bytes().all(|b| b.is_ascii_lowercase()) => l,
            _ => return Default::default(),
        };
        let score = |h: &Hit| (h.cost as u32 * LEX_COST_WEIGHT + h.bucket as u32, h.cost);
        let mut hits: Vec<Hit> = Vec::new();
        // A spelling Hindi romanisation never uses (c without h, -tion):
        // the English reading's words come first, all of them confident.
        let english = self.respelled(key);
        if let Some(alt) = &english {
            self.lexicon_search(lex, alt, &mut hits);
            hits.sort_by_key(score);
        }
        let n_english = hits.len();
        self.lexicon_search(lex, key, &mut hits);
        hits[n_english..].sort_by_key(score);
        let mut seen: Vec<&str> = Vec::new();
        let (mut sure, mut unsure) = (Vec::new(), Vec::new());
        for (i, h) in hits.iter().enumerate() {
            if seen.contains(&h.word.as_str()) || seen.len() >= LEX_MAX_HITS {
                continue;
            }
            seen.push(&h.word);
            let confident = if english.is_some() {
                i < n_english
            } else {
                h.cost <= LEX_SURE_COST && !h.weak
            };
            if confident {
                sure.push(h.word.clone());
            } else {
                unsure.push(h.word.clone());
            }
        }
        (sure, unsure)
    }

    /// The typed word with its English spellings rewritten (`=` lines), if any applied.
    fn respelled(&self, key: &str) -> Option<String> {
        let rs = &self.table().respell;
        if rs.is_empty() {
            return None;
        }
        let mut out = String::with_capacity(key.len() + 4);
        let mut changed = false;
        let mut i = 0;
        while i < key.len() {
            let rest = &key[i..];
            let best = rs
                .iter()
                .filter(|r| rest.starts_with(&r.from) && (!r.at_end || rest.len() == r.from.len()))
                .max_by_key(|r| (r.from.len(), r.at_end));
            match best {
                Some(r) => {
                    changed |= !r.weak && r.to != r.from;
                    out.push_str(&r.to);
                    i += r.from.len();
                }
                None => {
                    out.push_str(&rest[..1]);
                    i += 1;
                }
            }
        }
        (changed && !out.is_empty()).then_some(out)
    }

    /// Beam search over the alternative readings of each unit (rule
    /// alternatives plus `@` phoneme variants), pruned to lexicon prefixes.
    fn lexicon_search(&self, lex: &Lexicon, key: &str, hits: &mut Vec<Hit>) {
        let toks = self.lex(key);
        if toks.iter().any(|t| !matches!(t, Tok::Rules(_))) {
            return;
        }
        let chosen = self.choose(&toks, false);
        let units = self.units(&toks, &chosen, false);
        let variants = &self.table().variants;
        let mut buf = Vec::new();
        // Gurmukhi addak and Malayalam chillu rewrite earlier output, so a
        // partial reading is not a prefix of the word there: no pruning.
        let prune = !matches!(self.script, Script::Guru | Script::Mlym);
        // (phonemes, cost, used an English-only step)
        let mut beam: Vec<(Vec<Ph>, u16, bool)> = vec![(Vec::new(), 0, false)];
        let mut next: Vec<(Vec<Ph>, u16, bool)> = Vec::new();
        for unit in &units {
            let alts = with_variants(unit, variants);
            next.clear();
            for (seq, cost, weak) in &beam {
                for (alt, c) in &alts {
                    let weak = *weak || *c >= LEX_WEAK_STEP;
                    let c = cost + c;
                    if c > LEX_MAX_COST {
                        continue;
                    }
                    let mut s = seq.clone();
                    s.extend_from_slice(alt);
                    if !prune || {
                        let text = self.render(&s, false);
                        lex.encode(&text, &mut buf) && lex.has_prefix(&buf)
                    } {
                        next.push((s, c, weak));
                    }
                }
            }
            if next.is_empty() {
                return;
            }
            next.sort_by_key(|n| n.1);
            next.truncate(LEX_BEAM);
            std::mem::swap(&mut beam, &mut next);
        }
        for (seq, cost, weak) in beam {
            let text = self.render(&seq, false);
            if lex.encode(&text, &mut buf) {
                if let Some(bucket) = lex.bucket(&buf) {
                    hits.push(Hit {
                        word: text,
                        cost,
                        bucket,
                        weak,
                    });
                }
            }
        }
    }

    fn lex<'a>(&'a self, input: &str) -> Vec<Tok<'a>> {
        let t = self.table();
        let lower = input.to_ascii_lowercase();
        let starts: Vec<usize> = input
            .char_indices()
            .map(|(i, _)| i)
            .chain([input.len()])
            .collect();
        let n = starts.len() - 1;
        let mut toks = Vec::with_capacity(n);
        let mut i = 0;
        while i < n {
            let mut found: Option<(usize, &'a [Rule])> = None;
            'outer: for src in [input, lower.as_str()] {
                for len in (1..=t.max_key.min(n - i)).rev() {
                    let key = &src[starts[i]..starts[i + len]];
                    if let Some(r) = t.map.get(key) {
                        found = Some((len, r.as_slice()));
                        break 'outer;
                    }
                }
            }
            match found {
                Some((len, rules)) => {
                    toks.push(Tok::Rules(rules));
                    i += len;
                }
                None => {
                    let c = input[starts[i]..].chars().next().unwrap_or(' ');
                    toks.push(match c.to_digit(10) {
                        Some(d) => Tok::Digit(d as u8),
                        None => Tok::Lit(c),
                    });
                    i += 1;
                }
            }
        }
        toks
    }

    /// Picks the most specific rule of each token for its neighbours.
    fn choose<'a>(&self, toks: &[Tok<'a>], strict: bool) -> Vec<Option<&'a Rule>> {
        let plain = |rules: &'a [Rule]| -> &'a Rule {
            rules
                .iter()
                .find(|r| r.pre == Pre::Any && r.post == Post::Any)
                .unwrap_or(&rules[0])
        };
        let primary = |i: usize| -> Option<&'a [Ph]> {
            match toks.get(i) {
                Some(Tok::Rules(r)) => Some(plain(r).alts[0].0.as_slice()),
                _ => None,
            }
        };
        let mut out = Vec::with_capacity(toks.len());
        for (i, tok) in toks.iter().enumerate() {
            let rules = match tok {
                Tok::Rules(r) => *r,
                _ => {
                    out.push(None);
                    continue;
                }
            };
            if strict {
                out.push(Some(plain(rules)));
                continue;
            }
            let prev = if i == 0 {
                None
            } else {
                primary(i - 1).and_then(|p| p.last().copied())
            };
            let next = primary(i + 1).and_then(|p| p.first().copied());
            let mut best: Option<(u8, &Rule)> = None;
            for r in rules {
                let pre = match r.pre {
                    Pre::Any => Some(0),
                    Pre::Initial => prev.is_none().then_some(2),
                    Pre::AfterC => matches!(prev, Some(Ph::C(..))).then_some(2),
                    Pre::AfterV => matches!(prev, Some(Ph::V(_))).then_some(2),
                };
                let post = match r.post {
                    Post::Any => Some(0),
                    Post::Final => next.is_none().then_some(3),
                    Post::Next(b'V') => matches!(next, Some(Ph::V(_))).then_some(1),
                    Post::Next(c) => match next {
                        Some(Ph::C(cp, _)) if is_class(cp, c) => Some(class_spec(c)),
                        _ => None,
                    },
                };
                if let (Some(a), Some(b)) = (pre, post) {
                    if best.is_none_or(|(s, _)| a + b >= s) {
                        best = Some((a + b, r));
                    }
                }
            }
            out.push(Some(best.map(|b| b.1).unwrap_or_else(|| plain(rules))));
        }
        out
    }

    fn units(
        &self,
        toks: &[Tok],
        chosen: &[Option<&Rule>],
        strict: bool,
    ) -> Vec<Vec<(Vec<Ph>, u16)>> {
        let mut units: Vec<Vec<(Vec<Ph>, u16)>> = Vec::with_capacity(toks.len() * 2);
        let has_vowel =
            |r: Option<&Rule>| r.is_some_and(|r| r.alts[0].0.iter().any(|p| matches!(p, Ph::V(_))));
        // vowel_after[i]: a vowel follows token i within the same word.
        let mut vowel_after = vec![false; toks.len() + 1];
        for i in (0..toks.len()).rev() {
            vowel_after[i] = match toks[i] {
                Tok::Rules(_) => has_vowel(chosen[i]) || vowel_after[i + 1],
                _ => false,
            };
        }
        let mut seen_vowel = false;
        for (i, tok) in toks.iter().enumerate() {
            match tok {
                Tok::Lit(c) => {
                    seen_vowel = false;
                    units.push(vec![(vec![Ph::Lit(*c)], 0)]);
                    continue;
                }
                Tok::Digit(d) => {
                    seen_vowel = false;
                    units.push(vec![(vec![Ph::Digit(*d)], 0)]);
                    continue;
                }
                Tok::Rules(_) => {}
            }
            let rule = chosen[i].expect("rule token");
            if strict {
                units.push(vec![rule.alts[0].clone()]);
            } else {
                units.push(rule.alts.clone());
            }
            seen_vowel |= has_vowel(Some(rule));
            if strict || self.junction != Junction::Schwa || !seen_vowel {
                continue;
            }
            let next = match chosen.get(i + 1) {
                Some(Some(r)) => *r,
                _ => continue,
            };
            let c1 = rule.alts.iter().find_map(|a| match a.0.last() {
                Some(Ph::C(cp, nk)) => Some((*cp, *nk)),
                _ => None,
            });
            let c2 = next.alts.iter().find_map(|a| match a.0.first() {
                Some(Ph::C(cp, _)) => Some(*cp),
                _ => None,
            });
            if let (Some((c1, nk1)), Some(c2)) = (c1, c2) {
                // ड़ ढ़ never start a conjunct
                let flap = nk1 && matches!(c1, 0x921 | 0x922);
                if !flap && (!vowel_after[i + 1] || strong_cluster(c1, c2)) {
                    units.push(vec![(vec![Ph::Join], 0), (vec![Ph::Schwa], 3)]);
                } else {
                    units.push(vec![(vec![Ph::Schwa], 0), (vec![Ph::Join], 2)]);
                }
            }
        }
        units
    }

    fn rule_candidates(&self, input: &str, digits: bool, cands: &mut Vec<String>) {
        if cands.len() >= MAX_CANDIDATES {
            return;
        }
        let toks = self.lex(input);
        let chosen = self.choose(&toks, false);
        let units = self.units(&toks, &chosen, false);
        let costs: Vec<Vec<u16>> = units
            .iter()
            .map(|u| u.iter().map(|a| a.1).collect())
            .collect();
        let mut seq: Vec<Ph> = Vec::with_capacity(units.len() * 2);
        kbest::enumerate(&costs, 48, |pick| {
            seq.clear();
            for (u, &j) in units.iter().zip(pick) {
                seq.extend_from_slice(&u[j].0);
            }
            let s = self.render(&seq, digits);
            if !cands.contains(&s) {
                cands.push(s);
            }
            cands.len() >= MAX_CANDIDATES
        });
    }

    /// ITRANS-style reading: first alternative of each context-free rule,
    /// every consonant cluster a conjunct, no word table.
    fn strict(&self, input: &str, digits: bool) -> String {
        let toks = self.lex(input);
        let chosen = self.choose(&toks, true);
        let units = self.units(&toks, &chosen, true);
        let seq: Vec<Ph> = units
            .into_iter()
            .flat_map(|mut u| u.swap_remove(0).0)
            .collect();
        self.render(&seq, digits)
    }

    // ─────────────────────────── rendering ───────────────────────────

    fn render(&self, seq: &[Ph], native_digits: bool) -> String {
        let sc = self.script;
        let mut out = String::with_capacity(seq.len() * 4);
        let mut pending: Option<(u16, bool, usize)> = None; // consonant, nukta, byte start
        let mut last_v: u16 = INHERENT;
        let mut i = 0;
        while i < seq.len() {
            let ph = seq[i];
            i += 1;
            match ph {
                Ph::C(cp, nk) => {
                    if let Some((p, pnk, pstart)) = pending {
                        if sc != Script::Guru {
                            push_cp(&mut out, virama(sc));
                        } else if (p == cp && pnk == nk) || (cp == p + 1 && is_aspirate_pair(p)) {
                            // Gurmukhi gemination: addak replaces the first consonant.
                            out.truncate(pstart);
                            push_cp(&mut out, 0x0A71);
                        } else if matches!(cp, 0x930 | 0x935 | 0x939) {
                            push_cp(&mut out, 0x0A4D);
                        }
                    }
                    let start = out.len();
                    // Malayalam chillu: the consonant ends the syllable visibly.
                    let chillu = seq[i..].iter().find(|p| **p != Ph::Join) == Some(&Ph::Chillu);
                    if chillu && sc == Script::Mlym {
                        if let Some(ch) = chillu_of(cp) {
                            push_cp(&mut out, ch);
                            while i < seq.len() && seq[i] != Ph::Chillu {
                                i += 1;
                            }
                            i += 1;
                            pending = None;
                            last_v = INHERENT;
                            continue;
                        }
                    }
                    emit_cons(sc, cp, nk, &mut out);
                    pending = Some((cp, nk, start));
                    last_v = INHERENT;
                }
                Ph::Join | Ph::Chillu => {}
                Ph::Schwa => pending = None,
                Ph::V(v) => {
                    if pending.take().is_some() {
                        emit_matra(sc, v, &mut out);
                    } else {
                        emit_indep(sc, v, &mut out);
                    }
                    last_v = v;
                }
                Ph::Anu | Ph::Candra => {
                    pending = None;
                    emit_nasal(sc, ph == Ph::Candra, last_v, &mut out);
                }
                Ph::Visarga => {
                    pending = None;
                    push_cp(&mut out, block(sc) + 0x03);
                }
                Ph::Halant => {
                    if pending.take().is_some() {
                        push_cp(&mut out, virama(sc));
                    }
                }
                Ph::Zwnj | Ph::Zwj => {
                    pending = None;
                    push_cp(&mut out, if ph == Ph::Zwnj { 0x200C } else { 0x200D });
                }
                Ph::Avagraha => {
                    self.word_end(&mut pending, &mut out);
                    if !matches!(sc, Script::Guru | Script::Taml) {
                        push_cp(&mut out, block(sc) + 0x3D);
                    }
                }
                Ph::Om => {
                    self.word_end(&mut pending, &mut out);
                    out.push_str(match sc {
                        Script::Deva => "ॐ",
                        Script::Beng => "ওঁ",
                        Script::Guru => "ਓਮ",
                        Script::Gujr => "ૐ",
                        Script::Taml => "ௐ",
                        Script::Telu => "ఓం",
                        Script::Knda => "ಓಂ",
                        Script::Mlym => "ഓം",
                    });
                }
                Ph::KhandaTa => {
                    self.word_end(&mut pending, &mut out);
                    if sc == Script::Beng {
                        push_cp(&mut out, 0x09CE);
                    } else {
                        emit_cons(sc, 0x924, false, &mut out);
                        push_cp(&mut out, virama(sc));
                    }
                }
                Ph::Danda | Ph::DDanda => {
                    self.word_end(&mut pending, &mut out);
                    push_cp(&mut out, if ph == Ph::Danda { 0x0964 } else { 0x0965 });
                }
                Ph::Lit(c) => {
                    self.word_end(&mut pending, &mut out);
                    out.push(c);
                }
                Ph::Digit(d) => {
                    self.word_end(&mut pending, &mut out);
                    if native_digits {
                        push_cp(&mut out, 0x0966 + d as u32);
                    } else {
                        out.push((b'0' + d) as char);
                    }
                }
            }
        }
        self.word_end(&mut pending, &mut out);
        out
    }

    fn word_end(&self, pending: &mut Option<(u16, bool, usize)>, out: &mut String) {
        if pending.take().is_some() && self.final_virama {
            push_cp(out, virama(self.script));
        }
    }
}

/// Lexicon search: most partial readings kept per unit.
const LEX_BEAM: usize = 64;
/// Lexicon search: readings costlier than this are not tried.
const LEX_MAX_COST: u16 = 16;
/// Score = cost * weight + frequency bucket (16 per doubling of rank).
const LEX_COST_WEIGHT: u32 = 24;
/// Lexicon words up to this cost go before the rule reading.
const LEX_SURE_COST: u16 = 12;
/// A reading with a step this costly (an English vowel) is never confident.
const LEX_WEAK_STEP: u16 = 7;

struct Hit {
    word: String,
    cost: u16,
    bucket: u8,
    weak: bool,
}
/// Most lexicon words offered for one input.
const LEX_MAX_HITS: usize = 5;

/// A unit's alternatives plus every single-phoneme variant, cheapest first.
fn with_variants(
    unit: &[(Vec<Ph>, u16)],
    variants: &[(Ph, Vec<(Ph, u16)>)],
) -> Vec<(Vec<Ph>, u16)> {
    let mut out: Vec<(Vec<Ph>, u16)> = unit.to_vec();
    for (seq, cost) in unit {
        for (j, ph) in seq.iter().enumerate() {
            let Some((_, to)) = variants.iter().find(|v| v.0 == *ph) else {
                continue;
            };
            for &(p, c) in to {
                let mut s = seq.clone();
                s[j] = p;
                let c = cost + c;
                match out.iter_mut().find(|o| o.0 == s) {
                    Some(o) => o.1 = o.1.min(c),
                    None => out.push((s, c)),
                }
            }
        }
    }
    out.sort_by_key(|o| o.1);
    out
}

fn push_cp(out: &mut String, cp: u32) {
    if let Some(c) = char::from_u32(cp) {
        out.push(c);
    }
}

fn block(sc: Script) -> u32 {
    match sc {
        Script::Deva => 0x0900,
        Script::Beng => 0x0980,
        Script::Guru => 0x0A00,
        Script::Gujr => 0x0A80,
        Script::Taml => 0x0B80,
        Script::Telu => 0x0C00,
        Script::Knda => 0x0C80,
        Script::Mlym => 0x0D00,
    }
}

fn virama(sc: Script) -> u32 {
    block(sc) + 0x4D
}

fn chillu_of(cp: u16) -> Option<u32> {
    Some(match cp {
        0x923 => 0x0D7A,
        0x928 | 0x929 => 0x0D7B,
        0x930 => 0x0D7C,
        0x932 => 0x0D7D,
        0x933 => 0x0D7E,
        0x915 => 0x0D7F,
        _ => return None,
    })
}

fn emit_cons(sc: Script, cp: u16, nk: bool, out: &mut String) {
    let cp32 = cp as u32;
    match sc {
        Script::Deva => {
            push_cp(out, cp32);
            if nk && !matches!(cp, 0x928 | 0x930 | 0x933) {
                push_cp(out, 0x093C);
            }
        }
        Script::Beng => {
            let m = match cp {
                0x935 => 0x09AC,
                0x933 | 0x934 => 0x09B2,
                0x931 => 0x09B0,
                0x929 => 0x09A8,
                c => c as u32 + 0x80,
            };
            push_cp(out, m);
            if nk && matches!(cp, 0x921 | 0x922 | 0x92F) {
                push_cp(out, 0x09BC);
            }
        }
        Script::Guru => match cp {
            0x921 | 0x922 if nk => push_cp(out, 0x0A5C),
            0x936 | 0x937 => {
                push_cp(out, 0x0A38);
                push_cp(out, 0x0A3C);
            }
            0x933 | 0x934 => {
                push_cp(out, 0x0A32);
                push_cp(out, 0x0A3C);
            }
            0x931 => push_cp(out, 0x0A30),
            0x929 => push_cp(out, 0x0A28),
            c => {
                push_cp(out, c as u32 + 0x100);
                if nk && matches!(c, 0x915 | 0x916 | 0x917 | 0x91C | 0x92B) {
                    push_cp(out, 0x0A3C);
                }
            }
        },
        Script::Gujr => {
            let m = match cp {
                0x934 => 0x0AB3,
                0x931 => 0x0AB0,
                0x929 => 0x0AA8,
                c => c as u32 + 0x180,
            };
            push_cp(out, m);
            if nk {
                push_cp(out, 0x0ABC);
            }
        }
        Script::Taml => {
            if cp == 0x92B && nk {
                push_cp(out, 0x0B83);
            }
            push_cp(
                out,
                match cp {
                    0x915..=0x918 => 0x0B95,
                    0x919 => 0x0B99,
                    0x91A | 0x91B => 0x0B9A,
                    0x91C | 0x91D => 0x0B9C,
                    0x91E => 0x0B9E,
                    0x91F..=0x922 => 0x0B9F,
                    0x923 => 0x0BA3,
                    0x924..=0x927 => 0x0BA4,
                    0x92A..=0x92D => 0x0BAA,
                    c => c as u32 + 0x280,
                },
            );
        }
        Script::Telu => push_cp(out, if cp == 0x929 { 0x0C28 } else { cp32 + 0x300 }),
        Script::Knda => push_cp(
            out,
            match cp {
                0x929 => 0x0CA8,
                0x934 => 0x0CB3,
                c => c as u32 + 0x380,
            },
        ),
        Script::Mlym => push_cp(out, if cp == 0x929 { 0x0D28 } else { cp32 + 0x400 }),
    }
}

fn emit_indep(sc: Script, v: u16, out: &mut String) {
    let special: Option<&str> = match (sc, v) {
        (Script::Guru, 0x90B) => Some("ਰਿ"),
        (Script::Guru, 0x960) => Some("ਰੀ"),
        (Script::Guru, 0x90C) => Some("ਲਿ"),
        (Script::Guru, 0x961) => Some("ਲੀ"),
        (Script::Taml, 0x90B) => Some("ரு"),
        (Script::Taml, 0x960) => Some("ரூ"),
        (Script::Taml, 0x90C) => Some("லு"),
        (Script::Taml, 0x961) => Some("லூ"),
        _ => None,
    };
    if let Some(s) = special {
        out.push_str(s);
        return;
    }
    let v = match sc {
        Script::Deva => v,
        Script::Beng => match v {
            0x90D | 0x90E => 0x90F,
            0x911 | 0x912 => 0x913,
            v => v,
        },
        Script::Guru => match v {
            0x90D => 0x910,
            0x90E => 0x90F,
            0x911 => 0x914,
            0x912 => 0x913,
            v => v,
        },
        Script::Gujr => match v {
            0x90E => 0x90F,
            0x912 => 0x913,
            v => v,
        },
        _ => match v {
            0x90D => 0x90E,
            0x911 => 0x912,
            v => v,
        },
    };
    push_cp(out, v as u32 - 0x900 + block(sc));
}

fn deva_matra(v: u16) -> Option<u16> {
    Some(match v {
        0x906 => 0x93E,
        0x907 => 0x93F,
        0x908 => 0x940,
        0x909 => 0x941,
        0x90A => 0x942,
        0x90B => 0x943,
        0x960 => 0x944,
        0x90C => 0x962,
        0x961 => 0x963,
        0x90D => 0x945,
        0x90E => 0x946,
        0x90F => 0x947,
        0x910 => 0x948,
        0x911 => 0x949,
        0x912 => 0x94A,
        0x913 => 0x94B,
        0x914 => 0x94C,
        _ => return None,
    })
}

fn emit_matra(sc: Script, v: u16, out: &mut String) {
    let m = match deva_matra(v) {
        Some(m) => m,
        None => return, // inherent
    };
    let special: Option<&str> = match (sc, m) {
        (Script::Guru, 0x943) => Some("\u{A4D}ਰਿ"),
        (Script::Guru, 0x944) => Some("\u{A4D}ਰੀ"),
        (Script::Guru, 0x962) => Some("\u{A4D}ਲਿ"),
        (Script::Guru, 0x963) => Some("\u{A4D}ਲੀ"),
        (Script::Taml, 0x943) => Some("\u{BCD}ரு"),
        (Script::Taml, 0x944) => Some("\u{BCD}ரூ"),
        (Script::Taml, 0x962) => Some("\u{BCD}லு"),
        (Script::Taml, 0x963) => Some("\u{BCD}லூ"),
        _ => None,
    };
    if let Some(s) = special {
        out.push_str(s);
        return;
    }
    let m = match sc {
        Script::Deva => m,
        Script::Beng => match m {
            0x945 | 0x946 => 0x947,
            0x949 | 0x94A => 0x94B,
            m => m,
        },
        Script::Guru => match m {
            0x945 => 0x948,
            0x946 => 0x947,
            0x949 => 0x94C,
            0x94A => 0x94B,
            m => m,
        },
        Script::Gujr => match m {
            0x946 => 0x947,
            0x94A => 0x94B,
            m => m,
        },
        _ => match m {
            0x945 => 0x946,
            0x949 => 0x94A,
            m => m,
        },
    };
    push_cp(out, m as u32 - 0x900 + block(sc));
}

fn emit_nasal(sc: Script, candra: bool, last_v: u16, out: &mut String) {
    match sc {
        Script::Deva | Script::Beng | Script::Gujr if candra => push_cp(out, block(sc) + 0x01),
        Script::Guru => {
            // Tippi after a short vowel (or the inherent one), bindi otherwise.
            let tippi = matches!(last_v, 0x905 | 0x907 | 0x909 | 0x90A);
            push_cp(out, if tippi { 0x0A70 } else { 0x0A02 });
        }
        Script::Taml => out.push_str("ம்"),
        _ => push_cp(out, block(sc) + 0x02),
    }
}

#[cfg(test)]
mod t {
    use super::*;

    #[test]
    fn matra_in_rule_is_a_vowel() {
        assert_eq!(
            parse_phonemes("इया"),
            vec![Ph::V(0x907), Ph::C(0x92F, false), Ph::V(0x906)]
        );
        assert_eq!(
            parse_phonemes("कि"),
            vec![Ph::C(0x915, false), Ph::V(0x907)]
        );
    }
}
