// SPDX-License-Identifier: GPL-3.0-or-later

//! Russian Cyrillic from Latin "translit", the spelling Russian speakers
//! type without a Russian keyboard (translit.net / Google Input Tools
//! style, not ISO 9 diacritics). No dictionary: the first candidate is the
//! rule reading below, the others are the usual alternatives at each
//! ambiguous spot, cheapest first.
//!
//! | Cyrillic | Latin         | Cyrillic | Latin                     |
//! |----------|---------------|----------|---------------------------|
//! | а        | a             | р        | r                         |
//! | б        | b             | с        | s                         |
//! | в        | v, w          | т        | t                         |
//! | г        | g             | у        | u                         |
//! | д        | d             | ф        | f                         |
//! | е        | e, ye, je     | х        | h, kh                     |
//! | ё        | yo, jo        | ц        | c, ts                     |
//! | ж        | zh            | ч        | ch                        |
//! | з        | z             | ш        | sh                        |
//! | и        | i             | щ        | shh, shch, sch            |
//! | й        | j; y after a vowel | ъ | # or '' (after a letter) |
//! | к        | k, q          | ы        | y                         |
//! | л        | l             | ь        | ' (after a letter)        |
//! | м        | m             | э        | e'                        |
//! | н        | n             | ю        | yu, ju                    |
//! | о        | o             | я        | ya, ja                    |
//! | п        | p             | кс       | x                         |
//!
//! Rules where the spelling is ambiguous (alternatives offered in order):
//! - y is ы, except after a vowel, where it is й (moy мой, novyj and novyy
//!   новый). y or j before a, u, o, e is я, ю, ё, е (yolka ёлка, moya моя).
//! - After a consonant, ya / yu / yo are я ю ё (pyat' пять), then
//!   ья, ъя, ыа (obyasnenie: объяснение is the second choice; type
//!   ob#yasnenie or ob''yasnenie for it directly). ye after a consonant is
//!   ые (novye новые), then ье, ъе, е: a plain е is typed e.
//! - ts is ц (tsar царь, otets отец), but тс before k, before ya / yu / yo
//!   and before any other consonant except v (detskij детский, uchitsya
//!   учится, otsyuda отсюда, detstvo детство, tsvet цвет); the other
//!   reading is second.
//! - sch is щ (schuka щука), сч second (schitat': считать). sh is ш,
//!   сх second (shema: схема). x is кс (taksi / taxi такси), х second.
//! - e is е; at the start of a word э is second (eto: это). e' is always
//!   э (e'to это, poe't поэт).
//! - ' and # (and '') at the start of a word stay as typed.
//! - Case follows the first Latin letter of each sound (Zhurnal Журнал);
//!   in an all-capitals word everything, signs included, is capital
//!   (OB#YASNENIE ОБЪЯСНЕНИЕ). Digits, punctuation and anything else pass
//!   through unchanged.

use super::{kbest, Output, MAX_CANDIDATES};

#[derive(Clone, Copy, PartialEq, Eq)]
enum Prev {
    Start,
    Vowel,
    Consonant,
    Sign,
}

#[derive(Clone, Copy, PartialEq, Eq)]
enum Kind {
    Letter,
    Sign,
    Literal,
}

const VOWELS: &str = "аеёиоуыэюя";

fn single(c: char) -> Option<&'static str> {
    Some(match c {
        'a' => "а",
        'b' => "б",
        'v' | 'w' => "в",
        'g' => "г",
        'd' => "д",
        'z' => "з",
        'i' => "и",
        'k' | 'q' => "к",
        'l' => "л",
        'm' => "м",
        'n' => "н",
        'o' => "о",
        'p' => "п",
        'r' => "р",
        's' => "с",
        't' => "т",
        'u' => "у",
        'f' => "ф",
        'h' => "х",
        'c' => "ц",
        _ => return None,
    })
}

fn is_consonant_letter(c: char) -> bool {
    c.is_ascii_lowercase() && !"aeiouy".contains(c)
}

/// The sound at `i`: (Latin chars read, alternatives cheapest first, kind).
fn read(low: &[char], i: usize, prev: Prev) -> (usize, Vec<(&'static str, u16)>, Kind) {
    let at = |k: usize| low.get(i + k).copied().unwrap_or('\0');
    let c = low[i];
    let one = |s: &'static str| vec![(s, 0)];
    match c {
        '\'' | '#' => {
            let len = if c == '\'' && at(1) == '\'' { 2 } else { 1 };
            if prev == Prev::Start {
                return (len, Vec::new(), Kind::Literal);
            }
            let s = if c == '\'' && len == 1 { "ь" } else { "ъ" };
            (len, one(s), Kind::Sign)
        }
        's' if at(1) == 'h' && at(2) == 'c' && at(3) == 'h' => (4, one("щ"), Kind::Letter),
        's' if at(1) == 'h' && at(2) == 'h' => (3, one("щ"), Kind::Letter),
        's' if at(1) == 'c' && at(2) == 'h' => (3, vec![("щ", 0), ("сч", 1)], Kind::Letter),
        's' if at(1) == 'h' => (2, vec![("ш", 0), ("сх", 2)], Kind::Letter),
        'z' if at(1) == 'h' => (2, one("ж"), Kind::Letter),
        'k' if at(1) == 'h' => (2, one("х"), Kind::Letter),
        'c' if at(1) == 'h' => (2, one("ч"), Kind::Letter),
        't' if at(1) == 's' && at(2) != 'h' => {
            let (next, after) = (at(2), at(3));
            let ts = (next == 'y' && "auo".contains(after))
                || (is_consonant_letter(next) && next != 'v');
            let alts = if ts {
                vec![("тс", 0), ("ц", 1)]
            } else {
                vec![("ц", 0), ("тс", 1)]
            };
            (2, alts, Kind::Letter)
        }
        'y' | 'j' if "aueo".contains(at(1)) => {
            let alts: Vec<(&'static str, u16)> = match (prev, c, at(1)) {
                (Prev::Consonant, 'y', 'e') => vec![("ые", 0), ("ье", 1), ("ъе", 2), ("е", 3)],
                (Prev::Consonant, 'y', 'a') => vec![("я", 0), ("ья", 1), ("ъя", 2), ("ыа", 3)],
                (Prev::Consonant, 'y', 'u') => vec![("ю", 0), ("ью", 1), ("ъю", 2), ("ыу", 3)],
                (Prev::Consonant, 'y', _) => vec![("ё", 0), ("ьё", 1), ("ъё", 2), ("ыо", 3)],
                (Prev::Consonant, _, 'e') => vec![("е", 0), ("ье", 1), ("ъе", 2)],
                (Prev::Consonant, _, 'a') => vec![("я", 0), ("ья", 1), ("ъя", 2)],
                (Prev::Consonant, _, 'u') => vec![("ю", 0), ("ью", 1), ("ъю", 2)],
                (Prev::Consonant, _, _) => vec![("ё", 0), ("ьё", 1), ("ъё", 2)],
                (_, _, 'e') => one("е"),
                (_, _, 'a') => one("я"),
                (_, _, 'u') => one("ю"),
                _ => one("ё"),
            };
            (2, alts, Kind::Letter)
        }
        'j' => (1, one("й"), Kind::Letter),
        'y' => (
            1,
            one(if prev == Prev::Vowel { "й" } else { "ы" }),
            Kind::Letter,
        ),
        'e' if at(1) == '\'' && at(2) != '\'' => (2, one("э"), Kind::Letter),
        'e' if prev == Prev::Start => (1, vec![("е", 0), ("э", 1)], Kind::Letter),
        'e' => (1, one("е"), Kind::Letter),
        'x' => (1, vec![("кс", 0), ("х", 1)], Kind::Letter),
        _ => match single(c) {
            Some(s) => (1, one(s), Kind::Letter),
            None => (1, Vec::new(), Kind::Literal),
        },
    }
}

/// `s` in the case of the Latin it came from.
fn cased(s: &str, upper: bool, all_caps: bool, kind: Kind) -> String {
    if all_caps {
        return s.to_uppercase();
    }
    if !upper || kind == Kind::Sign {
        return s.to_string();
    }
    let mut it = s.chars();
    match it.next() {
        Some(f) => f.to_uppercase().chain(it).collect(),
        None => String::new(),
    }
}

pub fn convert(input: &str) -> Output {
    let orig: Vec<char> = input.chars().collect();
    let low: Vec<char> = orig.iter().map(|c| c.to_ascii_lowercase()).collect();
    let letters = orig.iter().filter(|c| c.is_ascii_alphabetic()).count();
    let all_caps = letters >= 2 && !orig.iter().any(|c| c.is_ascii_lowercase());

    let mut units: Vec<Vec<(String, u16)>> = Vec::new();
    let mut prev = Prev::Start;
    let mut i = 0;
    while i < low.len() {
        let (len, alts, kind) = read(&low, i, prev);
        let len = len.min(low.len() - i);
        let upper = orig[i].is_ascii_uppercase();
        if kind == Kind::Literal {
            units.push(vec![(orig[i..i + len].iter().collect(), 0)]);
            prev = Prev::Start;
        } else {
            let last = alts[0].0.chars().last().unwrap_or(' ');
            prev = match kind {
                Kind::Sign => Prev::Sign,
                _ if VOWELS.contains(last) => Prev::Vowel,
                _ => Prev::Consonant,
            };
            units.push(
                alts.into_iter()
                    .map(|(s, cost)| (cased(s, upper, all_caps, kind), cost))
                    .collect(),
            );
        }
        i += len;
    }

    let costs: Vec<Vec<u16>> = units
        .iter()
        .map(|u| u.iter().map(|a| a.1).collect())
        .collect();
    let mut candidates: Vec<String> = Vec::with_capacity(MAX_CANDIDATES);
    kbest::enumerate(&costs, 64, |pick| {
        let s: String = units
            .iter()
            .zip(pick)
            .map(|(u, &k)| u[k].0.as_str())
            .collect();
        if !candidates.contains(&s) {
            candidates.push(s);
        }
        candidates.len() >= MAX_CANDIDATES
    });
    let exact = candidates.first().cloned().unwrap_or_default();
    Output { candidates, exact }
}
