// SPDX-License-Identifier: GPL-3.0-or-later

//! Packs data/translit/lexicon_<id>.txt (one word per line, most frequent
//! first) into the front-coded blob that src/translit/lexicon.rs reads.

use std::path::Path;

fn main() {
    let dir = Path::new("data/translit");
    println!("cargo:rerun-if-changed={}", dir.display());
    let out = std::env::var("OUT_DIR").expect("OUT_DIR");
    let mut files: Vec<_> = std::fs::read_dir(dir)
        .expect("data/translit")
        .filter_map(|e| e.ok().map(|e| e.path()))
        .filter(|p| {
            let n = p.file_name().and_then(|n| n.to_str()).unwrap_or("");
            n.starts_with("lexicon_") && n.ends_with(".txt")
        })
        .collect();
    files.sort();
    for path in files {
        println!("cargo:rerun-if-changed={}", path.display());
        let text = std::fs::read_to_string(&path).expect("lexicon text");
        let blob = pack(&text).unwrap_or_else(|e| panic!("{}: {e}", path.display()));
        let name = path.file_stem().and_then(|n| n.to_str()).expect("name");
        std::fs::write(Path::new(&out).join(format!("{name}.bin")), blob).expect("write blob");
    }
}

fn pack(text: &str) -> Result<Vec<u8>, String> {
    let mut block: Option<u32> = None;
    let mut words: Vec<(Vec<u8>, u8)> = Vec::new();
    let mut rank = 0u32;
    for (no, line) in text.lines().enumerate() {
        let w = line.trim();
        if w.is_empty() || w.starts_with('#') {
            continue;
        }
        let first = w.chars().next().map(|c| c as u32 & !0x7F).unwrap_or(0);
        let block = *block.get_or_insert(first);
        let mut enc = Vec::with_capacity(w.len());
        for c in w.chars() {
            let d = (c as u32).wrapping_sub(block);
            if d >= 0x80 {
                return Err(format!(
                    "line {}: {c:?} is outside the script block",
                    no + 1
                ));
            }
            enc.push(d as u8);
        }
        if enc.len() > 255 {
            return Err(format!("line {}: word too long", no + 1));
        }
        let bucket = (16.0 * f64::from(rank + 1).log2()).round().min(255.0) as u8;
        words.push((enc, bucket));
        rank += 1;
    }
    // Stable sort keeps the first (most frequent) copy of a duplicate first.
    words.sort_by(|a, b| a.0.cmp(&b.0));
    words.dedup_by(|later, first| later.0 == first.0);
    let mut blob = block.unwrap_or(0).to_le_bytes().to_vec();
    blob.extend_from_slice(&(words.len() as u32).to_le_bytes());
    let mut prev: &[u8] = &[];
    for (w, bucket) in &words {
        let keep = prev.iter().zip(w).take_while(|(a, b)| a == b).count();
        blob.push(keep as u8);
        let suffix = &w[keep..];
        for (j, &b) in suffix.iter().enumerate() {
            blob.push(if j + 1 == suffix.len() { b | 0x80 } else { b });
        }
        blob.push(*bucket);
        prev = w;
    }
    Ok(blob)
}
