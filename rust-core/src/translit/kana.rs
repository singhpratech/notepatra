// SPDX-License-Identifier: GPL-3.0-or-later

//! Japanese kana from wapuro romaji (Hepburn and Kunrei spellings plus the
//! usual IME conventions: nn / n' ん, doubled consonant っ, x/l small kana,
//! - ー). Candidates: hiragana, then katakana. Kanji need a dictionary pack.

use super::Output;
use std::collections::HashMap;
use std::sync::OnceLock;

const TABLE: &str = "\
a あ|i い|u う|e え|o お|\
ka か|ki き|ku く|ke け|ko こ|kya きゃ|kyu きゅ|kyo きょ|kye きぇ|kwa くぁ|\
ga が|gi ぎ|gu ぐ|ge げ|go ご|gya ぎゃ|gyu ぎゅ|gyo ぎょ|gwa ぐぁ|\
sa さ|si し|shi し|su す|se せ|so そ|sha しゃ|shu しゅ|sho しょ|she しぇ|sya しゃ|syu しゅ|syo しょ|\
za ざ|zi じ|ji じ|zu ず|ze ぜ|zo ぞ|ja じゃ|ju じゅ|jo じょ|je じぇ|zya じゃ|zyu じゅ|zyo じょ|jya じゃ|jyu じゅ|jyo じょ|\
ta た|ti ち|chi ち|tu つ|tsu つ|te て|to と|cha ちゃ|chu ちゅ|cho ちょ|che ちぇ|tya ちゃ|tyu ちゅ|tyo ちょ|\
cya ちゃ|cyu ちゅ|cyo ちょ|thi てぃ|thu てゅ|twu とぅ|tsa つぁ|tsi つぃ|tse つぇ|tso つぉ|\
da だ|di ぢ|du づ|de で|do ど|dya ぢゃ|dyu ぢゅ|dyo ぢょ|dhi でぃ|dhu でゅ|dwu どぅ|\
na な|ni に|nu ぬ|ne ね|no の|nya にゃ|nyu にゅ|nyo にょ|\
ha は|hi ひ|hu ふ|fu ふ|he へ|ho ほ|hya ひゃ|hyu ひゅ|hyo ひょ|fa ふぁ|fi ふぃ|fe ふぇ|fo ふぉ|fyu ふゅ|\
ba ば|bi び|bu ぶ|be べ|bo ぼ|bya びゃ|byu びゅ|byo びょ|\
pa ぱ|pi ぴ|pu ぷ|pe ぺ|po ぽ|pya ぴゃ|pyu ぴゅ|pyo ぴょ|\
ma ま|mi み|mu む|me め|mo も|mya みゃ|myu みゅ|myo みょ|\
ya や|yu ゆ|yo よ|ye いぇ|\
ra ら|ri り|ru る|re れ|ro ろ|rya りゃ|ryu りゅ|ryo りょ|\
wa わ|wo を|wi うぃ|we うぇ|wu う|\
va ゔぁ|vi ゔぃ|vu ゔ|ve ゔぇ|vo ゔぉ|\
xa ぁ|xi ぃ|xu ぅ|xe ぇ|xo ぉ|la ぁ|li ぃ|lu ぅ|le ぇ|lo ぉ|\
xya ゃ|xyu ゅ|xyo ょ|lya ゃ|lyu ゅ|lyo ょ|xtu っ|xtsu っ|ltu っ|ltsu っ|\
xwa ゎ|lwa ゎ|xka ゕ|lka ゕ|xke ゖ|lke ゖ|xn ん|nn ん|n' ん|\
- ー|. 。|, 、|[ 「|] 」";

fn table() -> &'static (HashMap<&'static str, &'static str>, usize) {
    static T: OnceLock<(HashMap<&'static str, &'static str>, usize)> = OnceLock::new();
    T.get_or_init(|| {
        let map: HashMap<&str, &str> = TABLE.split('|').filter_map(|e| e.split_once(' ')).collect();
        let max = map.keys().map(|k| k.len()).max().unwrap_or(1);
        (map, max)
    })
}

fn is_consonant(c: char) -> bool {
    c.is_ascii_lowercase() && !"aeiou".contains(c)
}

pub fn hiragana(input: &str) -> String {
    let (map, max) = table();
    let orig: Vec<char> = input.chars().collect();
    let s = input.to_ascii_lowercase();
    let b: Vec<char> = s.chars().collect();
    let mut out = String::new();
    let mut i = 0;
    while i < b.len() {
        let c = b[i];
        // っ: a doubled consonant (not n), or t before ch.
        if is_consonant(c)
            && c != 'n'
            && (b.get(i + 1) == Some(&c) || (c == 't' && b.get(i + 1) == Some(&'c')))
        {
            out.push('っ');
            i += 1;
            continue;
        }
        // "konnichiha": n n before a vowel is ん + な-row (Google IME style).
        if c == 'n'
            && b.get(i + 1) == Some(&'n')
            && b.get(i + 2).is_some_and(|&d| "aeiou".contains(d))
        {
            out.push('ん');
            i += 1;
            continue;
        }
        let mut hit = None;
        for len in (1..=(*max).min(b.len() - i)).rev() {
            let key: String = b[i..i + len].iter().collect();
            if let Some(k) = map.get(key.as_str()) {
                hit = Some((len, *k));
                break;
            }
        }
        if let Some((len, k)) = hit {
            out.push_str(k);
            i += len;
            continue;
        }
        // n before a consonant (other than y) or at the end is ん.
        if c == 'n' && b.get(i + 1).is_none_or(|&d| is_consonant(d) && d != 'y') {
            out.push('ん');
        } else {
            // Not kana: keep the letter as typed (PC stays PC).
            out.push(orig[i]);
        }
        i += 1;
    }
    out
}

pub fn katakana(hira: &str) -> String {
    hira.chars()
        .map(|c| match c {
            '\u{3041}'..='\u{3096}' => char::from_u32(c as u32 + 0x60).unwrap_or(c),
            c => c,
        })
        .collect()
}

/// Hepburn long vowels (macron or circumflex) spelled out for the kana
/// table: ā aa, ī ii, ū uu, ē ee, ō `o_long` (ou or oo); `bar` writes ー.
fn spell_long(input: &str, o_long: &str, bar: bool) -> String {
    let mut s = String::with_capacity(input.len() + 4);
    for c in input.chars() {
        let (v, long) = match c {
            'ā' | 'Ā' | 'â' | 'Â' => ('a', "a"),
            'ī' | 'Ī' | 'î' | 'Î' => ('i', "i"),
            'ū' | 'Ū' | 'û' | 'Û' => ('u', "u"),
            'ē' | 'Ē' | 'ê' | 'Ê' => ('e', "e"),
            'ō' | 'Ō' | 'ô' | 'Ô' => ('o', o_long),
            c => {
                s.push(c);
                continue;
            }
        };
        s.push(v);
        s.push_str(if bar { "-" } else { long });
    }
    s
}

pub fn convert(input: &str) -> Output {
    let long = input.chars().any(|c| "āĀâÂīĪîÎūŪûÛēĒêÊōŌôÔ".contains(c));
    if !long {
        let h = hiragana(input);
        let k = katakana(&h);
        return Output {
            candidates: vec![h.clone(), k],
            exact: h,
        };
    }
    // Tōkyō とうきょう, kōhī コーヒー, Ōsaka おおさか.
    let h = hiragana(&spell_long(input, "u", false));
    let k = katakana(&hiragana(&spell_long(input, "", true)));
    let h_oo = hiragana(&spell_long(input, "o", false));
    Output {
        candidates: vec![h.clone(), k, h_oo],
        exact: h,
    }
}
