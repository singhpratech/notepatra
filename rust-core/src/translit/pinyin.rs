// SPDX-License-Identifier: GPL-3.0-or-later

//! Hanyu Pinyin tone marks from tone numbers: ni3 nǐ, lv4 / lu:4 / lü4 lǜ,
//! 5 or 0 neutral. The mark goes on a or e, else on the o of ou, else on the
//! last vowel (liù, guì). Hanzi need a dictionary pack.

use super::Output;

fn marked(v: char, tone: u32) -> Option<char> {
    let set = match v {
        'a' => "āáǎà",
        'e' => "ēéěè",
        'i' => "īíǐì",
        'o' => "ōóǒò",
        'u' => "ūúǔù",
        'ü' => "ǖǘǚǜ",
        'A' => "ĀÁǍÀ",
        'E' => "ĒÉĚÈ",
        'I' => "ĪÍǏÌ",
        'O' => "ŌÓǑÒ",
        'U' => "ŪÚǓÙ",
        'Ü' => "ǕǗǙǛ",
        'n' => "\0ńňǹ",
        'N' => "\0ŃŇǸ",
        'm' => "\0ḿ\0\0",
        'M' => "\0Ḿ\0\0",
        _ => return None,
    };
    set.chars().nth(tone as usize - 1).filter(|&c| c != '\0')
}

fn is_vowel(c: char) -> bool {
    "aeiouüAEIOUÜ".contains(c)
}

/// v and u: are ü (always inside a toned syllable, after n/l otherwise).
fn umlauts(seg: &str, toned: bool) -> String {
    let chars: Vec<char> = seg.chars().collect();
    let mut out = String::new();
    let mut i = 0;
    while i < chars.len() {
        let c = chars[i];
        // Toned: after any n/l. Untoned: only a word-initial nü/lü, so English
        // words (solve, envy, invite) are never touched.
        let prev_nl = i > 0 && "nlNL".contains(chars[i - 1]) && (toned || i == 1);
        if (c == 'u' || c == 'U') && chars.get(i + 1) == Some(&':') {
            out.push(if c == 'u' { 'ü' } else { 'Ü' });
            i += 2;
            continue;
        }
        if (c == 'v' || c == 'V') && prev_nl {
            out.push(if c == 'v' { 'ü' } else { 'Ü' });
        } else {
            out.push(c);
        }
        i += 1;
    }
    out
}

fn apply_tone(seg: &str, tone: u32) -> Option<String> {
    let chars: Vec<char> = seg.chars().collect();
    if tone == 0 || tone == 5 {
        return Some(seg.to_string());
    }
    // The last vowel cluster belongs to the last syllable.
    let end = chars.iter().rposition(|&c| is_vowel(c));
    let pos = match end {
        Some(end) => {
            let start = chars[..end]
                .iter()
                .rposition(|&c| !is_vowel(c))
                .map_or(0, |p| p + 1);
            let cluster: String = chars[start..=end].iter().collect::<String>().to_lowercase();
            let off = if let Some(p) = cluster.chars().position(|c| c == 'a' || c == 'e') {
                p
            } else if let Some(p) = cluster.find("ou") {
                cluster[..p].chars().count()
            } else {
                end - start
            };
            start + off
        }
        // Syllabic nasals: ń ň ǹ ḿ.
        None => match chars.as_slice() {
            [n] | [n, 'g'] if "nNmM".contains(*n) => 0,
            _ => return None,
        },
    };
    let m = marked(chars[pos], tone)?;
    let mut out: String = chars[..pos].iter().collect();
    out.push(m);
    out.extend(&chars[pos + 1..]);
    Some(out)
}

/// A syllable can carry a tone only if it ends like pinyin: a vowel, n, ng,
/// r (er, erhua) or a ü spelling. Keeps covid1, step2, level3 as typed.
fn toneable(seg: &str) -> bool {
    let l = seg.to_lowercase();
    l.ends_with(['a', 'e', 'i', 'o', 'u', 'ü', 'v', 'n', 'r', ':']) || l.ends_with("ng") || l == "m"
}

pub fn convert(input: &str) -> Output {
    let mut out = String::new();
    let mut seg = String::new();
    let chars: Vec<char> = input.chars().collect();
    for (i, &c) in chars.iter().enumerate() {
        if c.is_ascii_alphabetic()
            || c == 'ü'
            || c == 'Ü'
            || (c == ':' && seg.ends_with(['u', 'U']))
        {
            seg.push(c);
            continue;
        }
        if let Some(t @ 0..=5) = c.to_digit(10) {
            // A tone is one digit: win10, iphone12 are numbers.
            let lone = !chars.get(i + 1).is_some_and(|d| d.is_ascii_digit());
            if !seg.is_empty() && lone && toneable(&seg) {
                let u = umlauts(&seg, true);
                match apply_tone(&u, t) {
                    Some(m) => out.push_str(&m),
                    None => {
                        out.push_str(&u);
                        out.push(c);
                    }
                }
                seg.clear();
                continue;
            }
        }
        out.push_str(&umlauts(&seg, false));
        seg.clear();
        out.push(c);
    }
    out.push_str(&umlauts(&seg, false));
    Output {
        candidates: vec![out.clone(), input.to_string()],
        exact: out,
    }
}
