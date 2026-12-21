// SPDX-License-Identifier: GPL-3.0-or-later

//! French, Spanish, German, Portuguese accents by postfix lookback:
//! e' é, e` è, e^ ê, e" ë, c, ç, n~ ñ, a~ ã. A doubled modifier gives the
//! literal (e'' -> e'). Elisions and contractions are never composed first:
//! qu' never composes, and an apostrophe followed by t/d/m/re/ve/ll (we're,
//! we'll) or a cedilla comma at the end of the word (donc,) keep the literal
//! as the first candidate, as does a final quote closing an opening one
//! ("Auto"). A word with no modifier comes back unchanged.

use super::Output;

fn compose(lang: &str, base: char, m: char) -> Option<char> {
    let table: &[(char, &str, &str)] = match lang {
        "fr" => &[
            ('\'', "eE", "éÉ"),
            ('`', "aeuAEU", "àèùÀÈÙ"),
            ('^', "aeiouAEIOU", "âêîôûÂÊÎÔÛ"),
            ('"', "eiuyEIUY", "ëïüÿËÏÜŸ"),
            (',', "cC", "çÇ"),
        ],
        "es" => &[
            ('\'', "aeiouAEIOU", "áéíóúÁÉÍÓÚ"),
            ('"', "uU", "üÜ"),
            ('~', "nN", "ñÑ"),
        ],
        "de" => &[('"', "aouAOU", "äöüÄÖÜ")],
        "pt" => &[
            ('\'', "aeiouAEIOU", "áéíóúÁÉÍÓÚ"),
            ('`', "aA", "àÀ"),
            ('^', "aeoAEO", "âêôÂÊÔ"),
            ('~', "aoAO", "ãõÃÕ"),
            (',', "cC", "çÇ"),
        ],
        _ => return None,
    };
    let (_, from, to) = table.iter().find(|t| t.0 == m)?;
    let pos = from.chars().position(|c| c == base)?;
    to.chars().nth(pos)
}

fn is_modifier(c: char) -> bool {
    matches!(c, '\'' | '`' | '^' | '"' | ',' | '~')
}

// No "s" (cafés, más) and, in Portuguese, no "m" (também, alguém).
const CONTRACTIONS: [&str; 6] = ["t", "d", "m", "re", "ve", "ll"];

/// (first choice, everything composed).
fn build(lang: &str, chars: &[char]) -> (String, String) {
    let mut first = String::new();
    let mut all = String::new();
    let n = chars.len();
    let mut i = 0;
    while i < n {
        let c = chars[i];
        // Paired punctuation: exactly two in a row.
        let run = chars[i..].iter().take_while(|&&d| d == c).count();
        let pair = match (lang, c) {
            ("fr", '<') => Some('«'),
            ("fr", '>') => Some('»'),
            ("es", '?') if i == 0 => Some('¿'),
            ("es", '!') if i == 0 => Some('¡'),
            _ => None,
        };
        if let Some(p) = pair {
            for s in [&mut first, &mut all] {
                if run == 2 {
                    s.push(p);
                } else {
                    s.extend(std::iter::repeat_n(c, run));
                }
            }
            i += run;
            continue;
        }
        let m = chars.get(i + 1).copied().filter(|&m| is_modifier(m));
        let composed = m.and_then(|m| compose(lang, c, m));
        let (m, composed) = match (m, composed) {
            (Some(m), Some(x)) => (m, x),
            _ => {
                first.push(c);
                all.push(c);
                i += 1;
                continue;
            }
        };
        if chars.get(i + 2) == Some(&m) {
            // Doubled modifier: the literal.
            for s in [&mut first, &mut all] {
                s.push(c);
                s.push(m);
            }
            i += 3;
            continue;
        }
        let elision =
            m == '\'' && (c == 'u' || c == 'U') && i > 0 && matches!(chars[i - 1], 'q' | 'Q');
        if elision {
            first.push(c);
            all.push(c);
            i += 1;
            continue;
        }
        let rest: String = chars[i + 2..]
            .iter()
            .collect::<String>()
            .to_ascii_lowercase();
        let contraction =
            m == '\'' && CONTRACTIONS.contains(&rest.as_str()) && !(lang == "pt" && rest == "m");
        let trailing_comma = m == ',' && i + 2 == n;
        // "Auto" / 'chose': a final quote that closes an opening one.
        let closing_quote = matches!(m, '"' | '\'') && i + 2 == n && i > 0 && chars[0] == m;
        all.push(composed);
        if contraction || trailing_comma || closing_quote {
            first.push(c);
            first.push(m);
        } else {
            first.push(composed);
        }
        i += 2;
    }
    (first, all)
}

pub fn convert(lang: &str, input: &str) -> Output {
    let chars: Vec<char> = input.chars().collect();
    let (first, all) = build(lang, &chars);
    let mut candidates = vec![first.clone(), all, input.to_string()];
    if lang == "de" {
        // ß only as a candidate: every ss, then each one alone.
        let at: Vec<usize> = first.match_indices("ss").map(|(i, _)| i).collect();
        if !at.is_empty() {
            candidates.insert(1, first.replace("ss", "ß"));
            if at.len() > 1 {
                for &i in &at {
                    candidates.push(format!("{}ß{}", &first[..i], &first[i + 2..]));
                }
            }
        }
    }
    Output {
        candidates,
        exact: first,
    }
}
