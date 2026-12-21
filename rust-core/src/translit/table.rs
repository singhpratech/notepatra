// SPDX-License-Identifier: GPL-3.0-or-later

//! TSV word tables: `latin<TAB>output<TAB>output...`, `#` comments.

use std::collections::HashMap;

pub type WordTable = HashMap<String, Vec<String>>;

/// Later lines with the same key append their outputs after earlier ones.
pub fn parse_words(tsv: &str) -> WordTable {
    let mut map: WordTable = HashMap::new();
    for line in tsv.lines() {
        let line = line.trim_end_matches('\r');
        if line.trim().is_empty() || line.starts_with('#') {
            continue;
        }
        let mut cols = line.split('\t');
        let key = match cols.next() {
            Some(k) if !k.is_empty() => k.to_string(),
            _ => continue,
        };
        let entry = map.entry(key).or_default();
        for out in cols {
            let out = nfc_fix(out.trim());
            if !out.is_empty() && !entry.contains(&out) {
                entry.push(out);
            }
        }
    }
    map
}

/// Spell the Indic nukta letters that NFC excludes from composition as
/// base + nukta, so a precomposed form in a table can never leak out.
pub fn nfc_fix(s: &str) -> String {
    let mut out = String::with_capacity(s.len());
    for c in s.chars() {
        let (base, nukta) = match c as u32 {
            0x0958..=0x095F => (
                [
                    0x0915, 0x0916, 0x0917, 0x091C, 0x0921, 0x0922, 0x092B, 0x092F,
                ][(c as u32 - 0x0958) as usize],
                0x093C,
            ),
            0x09DC => (0x09A1, 0x09BC),
            0x09DD => (0x09A2, 0x09BC),
            0x09DF => (0x09AF, 0x09BC),
            0x0A33 => (0x0A32, 0x0A3C),
            0x0A36 => (0x0A38, 0x0A3C),
            0x0A59 => (0x0A16, 0x0A3C),
            0x0A5A => (0x0A17, 0x0A3C),
            0x0A5B => (0x0A1C, 0x0A3C),
            0x0A5E => (0x0A2B, 0x0A3C),
            _ => {
                out.push(c);
                continue;
            }
        };
        out.push(char::from_u32(base).unwrap_or(c));
        out.push(char::from_u32(nukta).unwrap_or(c));
    }
    out
}
