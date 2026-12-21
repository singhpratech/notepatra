// SPDX-License-Identifier: GPL-3.0-or-later

//! Frequency-ranked word list of one script, built by build.rs from
//! data/translit/lexicon_<id>.txt (one word per line, most frequent first).
//!
//! Blob: u32 LE script block, u32 LE count, then per word in byte order:
//! shared-prefix length, suffix bytes (code point minus block, last one with
//! bit 7 set), frequency bucket (16 * log2(rank + 1)).

pub struct Lexicon {
    block: u32,
    bytes: Vec<u8>,
    offs: Vec<u32>,
    bucket: Vec<u8>,
}

impl Lexicon {
    pub fn decode(blob: &[u8]) -> Option<Lexicon> {
        let u32_at = |i: usize| -> Option<u32> {
            Some(u32::from_le_bytes(blob.get(i..i + 4)?.try_into().ok()?))
        };
        let block = u32_at(0)?;
        let count = u32_at(4)? as usize;
        let mut lex = Lexicon {
            block,
            bytes: Vec::with_capacity(blob.len() * 2),
            // `count` comes from the blob: never trust it for an allocation.
            offs: Vec::with_capacity(count.min(blob.len()) + 1),
            bucket: Vec::with_capacity(count.min(blob.len())),
        };
        lex.offs.push(0);
        let mut prev: Vec<u8> = Vec::new();
        let mut i = 8;
        for _ in 0..count {
            let keep = *blob.get(i)? as usize;
            i += 1;
            if keep > prev.len() {
                return None;
            }
            prev.truncate(keep);
            loop {
                let b = *blob.get(i)?;
                i += 1;
                prev.push(b & 0x7F);
                if b & 0x80 != 0 {
                    break;
                }
            }
            lex.bucket.push(*blob.get(i)?);
            i += 1;
            lex.bytes.extend_from_slice(&prev);
            lex.offs.push(lex.bytes.len() as u32);
        }
        Some(lex)
    }

    pub fn len(&self) -> usize {
        self.bucket.len()
    }

    #[cfg(test)]
    pub fn words(&self) -> impl Iterator<Item = String> + '_ {
        (0..self.len()).map(|i| {
            self.word(i)
                .iter()
                .map(|&b| char::from_u32(self.block + b as u32).unwrap_or('?'))
                .collect()
        })
    }

    fn word(&self, i: usize) -> &[u8] {
        &self.bytes[self.offs[i] as usize..self.offs[i + 1] as usize]
    }

    /// The word as lexicon bytes into `buf`; false if a character is outside the block.
    pub fn encode(&self, s: &str, buf: &mut Vec<u8>) -> bool {
        buf.clear();
        for c in s.chars() {
            match (c as u32).checked_sub(self.block) {
                Some(d) if d < 0x80 => buf.push(d as u8),
                _ => return false,
            }
        }
        true
    }

    fn lower_bound(&self, key: &[u8]) -> usize {
        let (mut lo, mut hi) = (0, self.len());
        while lo < hi {
            let mid = (lo + hi) / 2;
            if self.word(mid) < key {
                lo = mid + 1;
            } else {
                hi = mid;
            }
        }
        lo
    }

    /// Frequency bucket of an encoded word (lower is more frequent).
    pub fn bucket(&self, key: &[u8]) -> Option<u8> {
        let i = self.lower_bound(key);
        (i < self.len() && self.word(i) == key).then(|| self.bucket[i])
    }

    /// Some word starts with the encoded `key`.
    pub fn has_prefix(&self, key: &[u8]) -> bool {
        let i = self.lower_bound(key);
        i < self.len() && self.word(i).starts_with(key)
    }
}

#[cfg(test)]
mod t {
    use super::*;

    fn blob(block: u32, words: &[(&[u8], u8)]) -> Vec<u8> {
        let mut b = block.to_le_bytes().to_vec();
        b.extend_from_slice(&(words.len() as u32).to_le_bytes());
        let mut prev: &[u8] = &[];
        for (w, r) in words {
            let keep = prev
                .iter()
                .zip(w.iter())
                .take_while(|(a, b)| a == b)
                .count();
            b.push(keep as u8);
            let suf = &w[keep..];
            for (j, &x) in suf.iter().enumerate() {
                b.push(if j + 1 == suf.len() { x | 0x80 } else { x });
            }
            b.push(*r);
            prev = w;
        }
        b
    }

    #[test]
    fn lookup_and_prefix() {
        let lex = Lexicon::decode(&blob(
            0x900,
            &[(&[0x15], 5), (&[0x15, 0x3E], 9), (&[0x16], 1)],
        ))
        .unwrap();
        let mut k = Vec::new();
        assert!(lex.encode("का", &mut k));
        assert_eq!(lex.bucket(&k), Some(9));
        assert!(lex.encode("क", &mut k));
        assert_eq!(lex.bucket(&k), Some(5));
        assert!(lex.has_prefix(&k));
        assert!(lex.encode("ग", &mut k));
        assert_eq!(lex.bucket(&k), None);
        assert!(!lex.has_prefix(&k));
        assert!(!lex.encode("a", &mut k));
    }

    #[test]
    fn truncated_blob_is_rejected() {
        let b = blob(0x900, &[(&[0x15], 5), (&[0x15, 0x3E], 9)]);
        assert!(Lexicon::decode(&b[..b.len() - 1]).is_none());
        assert!(Lexicon::decode(&[]).is_none());
    }
}
