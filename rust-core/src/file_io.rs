// SPDX-License-Identifier: GPL-3.0-or-later

//! File I/O — memory-mapped loading, encoding detection, safe saving.

use crate::FileLoadResult;
use encoding_rs::*;
use libc::{c_char, c_int};
use memmap2::Mmap;
use std::ffi::CString;
use std::fs::{self, File};
use std::ptr;

const MAX_EDITOR_BUFFER: u64 = 2_000_000_000; // 2 GB — full file visibility, no truncation
const MAX_FILE_SUPPORTED: u64 = 10 * 1024 * 1024 * 1024; // 10 GB

// v0.1.78 — encoding detection rebuilt; the order of the checks is the design:
//   - BOM detection runs BEFORE the null-byte binary heuristic so UTF-16 text
//     (50% nulls by design) is no longer flagged as binary.
//   - UTF-32 LE/BE BOM is detected first (its 4-byte BOM 'FF FE 00 00' would
//     otherwise be mis-matched against UTF-16 LE BOM 'FF FE').
//   - No-BOM UTF-16 is sniffed via even/odd null-column ratio (PowerShell
//     Out-File and some Java exports produce BOM-less UTF-16).
//   - Encoding labels round-trip through the C++ save path with BOM intact
//     ("UTF-16 LE BOM" / "UTF-16 BE BOM" / "UTF-32 LE BOM" / "UTF-32 BE BOM").
#[derive(Clone, Copy, PartialEq, Eq, Debug)]
pub(crate) enum DetectedEnc {
    Utf8,
    Utf8Bom,
    Utf16LeBom,
    Utf16BeBom,
    Utf16LeNoBom,
    Utf16BeNoBom,
    Utf32LeBom,
    Utf32BeBom,
    Other(&'static Encoding),
}

impl DetectedEnc {
    pub(crate) fn label(self) -> &'static str {
        match self {
            DetectedEnc::Utf8 => "UTF-8",
            DetectedEnc::Utf8Bom => "UTF-8 BOM",
            DetectedEnc::Utf16LeBom => "UTF-16 LE BOM",
            DetectedEnc::Utf16BeBom => "UTF-16 BE BOM",
            DetectedEnc::Utf16LeNoBom => "UTF-16 LE",
            DetectedEnc::Utf16BeNoBom => "UTF-16 BE",
            DetectedEnc::Utf32LeBom => "UTF-32 LE BOM",
            DetectedEnc::Utf32BeBom => "UTF-32 BE BOM",
            DetectedEnc::Other(e) => e.name(),
        }
    }
}

pub fn load_file(path: &str) -> FileLoadResult {
    let metadata = match fs::metadata(path) {
        Ok(m) => m,
        Err(e) => return error(3, &format!("Cannot open: {}", e)),
    };

    let file_size = metadata.len();
    if file_size > MAX_FILE_SUPPORTED {
        return error(2, "File is larger than the 10 GB safety limit.");
    }

    // Open and memory-map the file (mmap is lazy — doesn't use RAM until read)
    let file = match File::open(path) {
        Ok(f) => f,
        Err(e) => return error(3, &format!("Cannot open: {}", e)),
    };

    // Zero-byte file: mmap of length 0 fails on some platforms. Short-circuit
    // with an empty buffer so empty files open cleanly.
    if file_size == 0 {
        return make_result("", "UTF-8", 0, 0, 0, 0);
    }

    let mmap = match unsafe { Mmap::map(&file) } {
        Ok(m) => m,
        Err(e) => return error(3, &format!("Cannot mmap: {}", e)),
    };

    // Cap what we send to the editor at MAX_EDITOR_BUFFER (QScintilla limit)
    // Files of ANY size can be opened — we just show the first 2GB
    let truncated;
    let data: &[u8] = if file_size > MAX_EDITOR_BUFFER {
        truncated = 1;
        &mmap[..MAX_EDITOR_BUFFER as usize]
    } else {
        truncated = 0;
        &mmap[..]
    };
    load_bytes(data, file_size, truncated)
}

/// Detect, decode and package the bytes of a file (`data` is what the editor
/// gets, `file_size` the size on disk). Split from `load_file` for the fuzzers.
pub(crate) fn load_bytes(data: &[u8], file_size: u64, truncated: c_int) -> FileLoadResult {
    let sample = &data[..data.len().min(4096)];

    // Detect encoding FIRST so the binary check can respect text-file BOMs
    // and UTF-16/32 column-of-nulls patterns. Pre-v0.1.78 the null-byte
    // heuristic ran first and mis-flagged every UTF-16 text file as binary.
    let following = &data[sample.len()..data.len().min(sample.len() + 3)];
    let detected = detect_encoding(sample, following);

    // Binary detection — skipped for UTF-16 / UTF-32 because their text legitimately
    // contains 0x00 in every-other / three-of-four bytes for ASCII content.
    let is_text_with_nulls = matches!(
        detected,
        DetectedEnc::Utf16LeBom
            | DetectedEnc::Utf16BeBom
            | DetectedEnc::Utf16LeNoBom
            | DetectedEnc::Utf16BeNoBom
            | DetectedEnc::Utf32LeBom
            | DetectedEnc::Utf32BeBom
    );
    if !is_text_with_nulls {
        let null_count = sample.iter().filter(|&&b| b == 0).count();
        if null_count > sample.len() / 10 {
            let msg = format!(
                "[Binary file — {} bytes]\n\nThis file appears to be binary.",
                file_size
            );
            return make_result(&msg, "BINARY", 0, file_size, 1, 0);
        }
    }

    // v0.1.87 — UTF-8 fast path. The hot case (default Linux/macOS encoding,
    // most modern files) is BOM-less UTF-8 that's already valid as-is in the
    // mmap. Pre-v0.1.87 we always called `UTF_8.decode(data)` even for already-
    // valid UTF-8, which allocates a fresh 118 MB String for a 118 MB file.
    // Now we validate via `std::str::from_utf8` (cheap, SIMD-accelerated in
    // libcore) and pass the mmap bytes directly to make_result_bytes — one
    // copy instead of two. For UTF-8 BOM we strip the 3-byte BOM up front.
    //
    // EOL detection: bounded to first 64 KB. Two scans of 118 MB pre-fix
    // (`contains("\r\n")` then `contains('\r')`) cost ~300 ms. Real files
    // have consistent line endings; 64 KB is enough to classify.
    const EOL_SAMPLE_BYTES: usize = 65536;

    let (text_bytes, eol_mode) = match detected {
        DetectedEnc::Utf8 if std::str::from_utf8(data).is_ok() => {
            let sample_end = data.len().min(EOL_SAMPLE_BYTES);
            let sample = &data[..sample_end];
            let eol = detect_eol_in_bytes(sample);
            (data.to_vec(), eol)
        }
        DetectedEnc::Utf8Bom if data.len() >= 3 && std::str::from_utf8(&data[3..]).is_ok() => {
            // Strip BOM up front and pass the rest verbatim.
            let body = &data[3..];
            let sample_end = body.len().min(EOL_SAMPLE_BYTES);
            let eol = detect_eol_in_bytes(&body[..sample_end]);
            (body.to_vec(), eol)
        }
        _ => {
            // Fall back to full decode for UTF-16 / UTF-32 / Windows-1252 /
            // mis-detected UTF-8. EOL detection here works on the decoded
            // text because the byte-level sniff doesn't apply to UTF-16 etc.
            let mut result_text = decode_with(detected, data);
            if truncated != 0 {
                result_text.push_str(&format!(
                    "\n\n{}\n[TRUNCATED — showing first {} MB of {:.0} MB]\n{}\n",
                    "=".repeat(60),
                    MAX_EDITOR_BUFFER / (1024 * 1024),
                    file_size as f64 / (1024.0 * 1024.0),
                    "=".repeat(60),
                ));
            }
            let sample: &str = if result_text.len() <= EOL_SAMPLE_BYTES {
                &result_text
            } else {
                // Slice at a char boundary near 64 KB to keep is_char_boundary safe.
                let mut cutoff = EOL_SAMPLE_BYTES;
                while cutoff > 0 && !result_text.is_char_boundary(cutoff) {
                    cutoff -= 1;
                }
                &result_text[..cutoff]
            };
            let eol = if sample.contains("\r\n") {
                1
            } else if sample.contains('\r') {
                2
            } else {
                0
            };
            return make_result_bytes(
                result_text.into_bytes(),
                detected.label(),
                eol,
                file_size,
                0,
                truncated,
            );
        }
    };

    // UTF-8 / UTF-8 BOM fast path: append truncation notice if needed and ship.
    let mut text_bytes = text_bytes;
    if truncated != 0 {
        let notice = format!(
            "\n\n{}\n[TRUNCATED — showing first {} MB of {:.0} MB]\n{}\n",
            "=".repeat(60),
            MAX_EDITOR_BUFFER / (1024 * 1024),
            file_size as f64 / (1024.0 * 1024.0),
            "=".repeat(60),
        );
        text_bytes.extend_from_slice(notice.as_bytes());
    }

    make_result_bytes(
        text_bytes,
        detected.label(),
        eol_mode,
        file_size,
        0,
        truncated,
    )
}

/// Byte-level EOL detection — fast scan for CRLF / CR / LF over an ASCII-ish
/// sample. Safe to call on UTF-8 bytes; matches the previous String-level
/// detection for any reasonable input.
fn detect_eol_in_bytes(sample: &[u8]) -> c_int {
    let mut had_cr = false;
    for (i, &b) in sample.iter().enumerate() {
        if b == b'\r' {
            if sample.get(i + 1) == Some(&b'\n') {
                return 1; // CRLF
            }
            had_cr = true;
        }
    }
    if had_cr {
        2 // CR (lone, no LF follower)
    } else {
        0 // LF or no EOL in sample
    }
}

pub fn save_file(path: &str, text: &[u8], enc_name: &str) -> c_int {
    // v0.1.78 — the C++ saveFile in editor.cpp now handles every encoding
    // including BOM-prefixed UTF-16 / UTF-32 directly, so this Rust path is
    // only kept as the UTF-8 fast path / fallback.
    let text_str = match std::str::from_utf8(text) {
        Ok(s) => s,
        Err(_) => {
            // Write raw bytes
            return match fs::write(path, text) {
                Ok(_) => 0,
                Err(_) => -1,
            };
        }
    };

    let encoding = Encoding::for_label(enc_name.as_bytes()).unwrap_or(UTF_8);

    if encoding == UTF_8 {
        match fs::write(path, text_str.as_bytes()) {
            Ok(_) => 0,
            Err(_) => -1,
        }
    } else {
        let (encoded, _, _) = encoding.encode(text_str);
        match fs::write(path, &*encoded) {
            Ok(_) => 0,
            Err(_) => -1,
        }
    }
}

/// True when `sample` is UTF-8. `following` holds the (up to 3) bytes of the
/// file right after the sample. The 4096-byte cut can land inside a multi-byte
/// character; an incomplete sequence at the very end (`error_len() == None`)
/// still counts as UTF-8 when the following bytes complete it. Before this, a
/// BOM-less Hindi/CJK file over 4 KB was labelled windows-1252 whenever the
/// cut split a character. A cp1252 file whose sample happens to end on a
/// lead-looking byte (é = 0xE9) stays non-UTF-8: the next byte does not
/// continue the sequence.
pub(crate) fn sample_is_utf8(sample: &[u8], following: &[u8]) -> bool {
    match std::str::from_utf8(sample) {
        Ok(_) => true,
        Err(e) if e.error_len().is_none() && !following.is_empty() => {
            let mut tail = sample[e.valid_up_to()..].to_vec();
            tail.extend_from_slice(following);
            match std::str::from_utf8(&tail) {
                Ok(_) => true,
                // The straddling char decoded; anything after it belongs to
                // the rest of the file, which load_file validates in full.
                Err(e2) => e2.valid_up_to() > 0,
            }
        }
        Err(_) => false,
    }
}

/// BOM-less UTF-16 by decoding, for text the column-of-nulls ratio misses
/// (Hindi, CJK, emoji). Plain 8-bit or UTF-8 text with a few stray NUL bytes
/// must NOT land here: decoding it as UTF-16 shows garbage and a save
/// rewrites every byte. So the sample must look like UTF-16 on every count:
///
/// * it is not the whole of an odd-length file;
/// * NUL bytes are at least 1% of its 16-bit units (and at least two);
/// * it is not valid UTF-8 with multi-byte characters in it;
/// * in the chosen byte order it decodes with no U+0000, no unpaired
///   surrogate (one cut by the sample's end aside), no C0/C1 control but
///   tab, LF, FF and CR, and no noncharacter;
/// * it is at least 32 bytes;
/// * at least a quarter of its NULs are the high byte of an ASCII unit in
///   that order (spaces, digits, newlines of real UTF-16 text) or the low
///   byte of a common character ending in 00 (U+3000 ideographic space,
///   U+4E00, U+AC00, a low surrogate);
/// * under 1% of its non-ASCII characters are unassigned or private use
///   (decoded random bytes have many);
/// * a whole file under 128 bytes has no unit ending in a 00 byte but the
///   common U+3000, U+4E00, U+AC00 and low surrogates (ASCII with stray NULs
///   has them);
/// * when it holds a 0x0A byte, at least one unit is a real line break
///   (8-bit text has its 0x0A bytes paired with letters);
/// * under 60% of its units are two printable ASCII bytes (8-bit text is
///   close to 100%; CJK UTF-16 about 25%, kana about 50%, Hindi, Korean,
///   Cyrillic and emoji about 0%).
///
/// When both orders pass, the one with more line breaks, then more ASCII
/// units, wins.
fn unassigned_re() -> &'static regex::Regex {
    static RE: std::sync::OnceLock<regex::Regex> = std::sync::OnceLock::new();
    RE.get_or_init(|| regex::Regex::new(r"[\p{Cn}\p{Co}]").expect("valid class"))
}

fn sniff_utf16_by_decoding(sample: &[u8], following: &[u8]) -> Option<DetectedEnc> {
    // Under 32 bytes there is too little to tell (and the column-of-nulls
    // check above never looked at so little either).
    if sample.len() < 32 {
        return None;
    }
    let whole_file = following.is_empty() && sample.len() < 4096;
    if whole_file && sample.len() % 2 == 1 {
        return None; // the whole file, odd length: not UTF-16
    }
    let units = sample.len() / 2;
    let nuls = sample[..units * 2].iter().filter(|&&b| b == 0).count();
    if nuls < 2 || nuls * 100 < units {
        return None;
    }
    if sample.iter().any(|&b| b >= 0x80) && sample_is_utf8(sample, following) {
        return None;
    }
    let has_lf_byte = sample.contains(&0x0A);
    // (line breaks, ASCII units) for one byte order, None when implausible.
    let score = |le: bool| -> Option<(usize, usize)> {
        let unit = |i: usize| {
            let (a, b) = (sample[2 * i], sample[2 * i + 1]);
            if le {
                u16::from_le_bytes([a, b])
            } else {
                u16::from_be_bytes([a, b])
            }
        };
        let (mut ascii, mut breaks, mut printable_pairs) = (0usize, 0usize, 0usize);
        // Units ending in a 00 byte that are not one of the common such
        // characters (ideographic space, 一, 가, a low surrogate).
        let (mut odd_nul_units, mut common_nul_units) = (0usize, 0usize);
        // The non-ASCII characters, to look for unassigned code points.
        let mut non_ascii = String::new();
        let mut i = 0;
        while i < units {
            let u = unit(i);
            let (lo, hi) = ((u & 0xFF) as u8, (u >> 8) as u8);
            if (0x20..=0x7E).contains(&lo) && (0x20..=0x7E).contains(&hi) {
                printable_pairs += 1;
            }
            if hi != 0 && lo == 0 {
                if matches!(
                    u,
                    0x3000 | 0x4E00 | 0xAC00 | 0xDC00 | 0xDD00 | 0xDE00 | 0xDF00
                ) {
                    common_nul_units += 1;
                } else {
                    odd_nul_units += 1;
                }
            }
            match u {
                0xD800..=0xDBFF => {
                    if i + 1 == units {
                        break; // pair cut by the sample's end
                    }
                    let low = unit(i + 1);
                    if !(0xDC00..=0xDFFF).contains(&low) {
                        return None;
                    }
                    let cp = 0x10000 + ((u32::from(u) - 0xD800) << 10) + (u32::from(low) - 0xDC00);
                    non_ascii.extend(char::from_u32(cp));
                    i += 2;
                    continue;
                }
                0xDC00..=0xDFFF | 0xFFFE | 0xFFFF => return None,
                0x0A | 0x0D => {
                    breaks += 1;
                    ascii += 1;
                }
                0x09 | 0x0C => ascii += 1,
                0x00..=0x1F | 0x7F..=0x9F => return None,
                0x20..=0x7E => ascii += 1,
                _ => non_ascii.extend(char::from_u32(u32::from(u))),
            }
            i += 1;
        }
        if (ascii + common_nul_units) * 4 < nuls
            || (has_lf_byte && breaks == 0)
            || printable_pairs * 10 >= units * 6
            || (whole_file && sample.len() < 128 && odd_nul_units > 0)
        {
            return None;
        }
        // Random bytes decode to unassigned and private-use code points;
        // text does not (none in any real sample measured).
        let chars = non_ascii.chars().count();
        let unassigned = unassigned_re().find_iter(&non_ascii).count();
        if unassigned > 0 && unassigned * 100 >= chars {
            return None;
        }
        Some((breaks, ascii))
    };
    match (score(true), score(false)) {
        (Some(le), Some(be)) if le >= be => Some(DetectedEnc::Utf16LeNoBom),
        (Some(_), Some(_)) => Some(DetectedEnc::Utf16BeNoBom),
        (Some(_), None) => Some(DetectedEnc::Utf16LeNoBom),
        (None, Some(_)) => Some(DetectedEnc::Utf16BeNoBom),
        (None, None) => None,
    }
}

pub(crate) fn detect_encoding(sample: &[u8], following: &[u8]) -> DetectedEnc {
    // UTF-32 BOMs are 4 bytes — must be checked FIRST because UTF-32 LE BOM
    // (FF FE 00 00) shares its first 2 bytes with UTF-16 LE BOM (FF FE).
    if sample.starts_with(&[0xFF, 0xFE, 0x00, 0x00]) {
        return DetectedEnc::Utf32LeBom;
    }
    if sample.starts_with(&[0x00, 0x00, 0xFE, 0xFF]) {
        return DetectedEnc::Utf32BeBom;
    }

    // 3-byte and 2-byte BOMs
    if sample.starts_with(&[0xEF, 0xBB, 0xBF]) {
        return DetectedEnc::Utf8Bom;
    }
    if sample.starts_with(&[0xFF, 0xFE]) {
        return DetectedEnc::Utf16LeBom;
    }
    if sample.starts_with(&[0xFE, 0xFF]) {
        return DetectedEnc::Utf16BeBom;
    }

    // No-BOM UTF-16 sniff runs BEFORE the UTF-8 fast path because UTF-16 LE
    // ASCII bytes (e.g. 0x53 0x00 0x45 0x00 …) accidentally parse as valid
    // UTF-8 (NUL is a legal UTF-8 byte), which would mis-classify them as
    // UTF-8 with embedded NULs and then trip the binary check downstream.
    //
    // ASCII-dominant UTF-16 LE has 0x00 at every odd byte (positions 1,3,5,…)
    // and non-zero at every even byte; UTF-16 BE is the mirror. This is
    // what BOM-less PowerShell / Java -Dfile.encoding=UTF-16 output looks
    // like.
    if sample.len() >= 32 {
        let (mut even_nulls, mut odd_nulls) = (0usize, 0usize);
        for (i, &b) in sample.iter().enumerate() {
            if b == 0 {
                if i % 2 == 0 {
                    even_nulls += 1;
                } else {
                    odd_nulls += 1;
                }
            }
        }
        let half = sample.len() / 2;
        if half > 0 {
            let odd_ratio = odd_nulls as f64 / half as f64;
            let even_ratio = even_nulls as f64 / half as f64;
            if odd_ratio > 0.8 && even_ratio < 0.1 {
                return DetectedEnc::Utf16LeNoBom;
            }
            if even_ratio > 0.8 && odd_ratio < 0.1 {
                return DetectedEnc::Utf16BeNoBom;
            }
        }
    }

    // BOM-less UTF-16 whose text is not mostly ASCII (Hindi, CJK, emoji):
    // the column-of-nulls ratio above misses it, and the NUL bytes of its
    // spaces and newlines then flagged the file as binary.
    if let Some(det) = sniff_utf16_by_decoding(sample, following) {
        return det;
    }

    // Pure UTF-8 (no BOM). Runs AFTER the UTF-16 sniff so that UTF-16 LE
    // ASCII bytes (which happen to satisfy from_utf8) don't get mis-claimed.
    if sample_is_utf8(sample, following) {
        return DetectedEnc::Utf8;
    }

    // Fallback: try common 8-bit encodings
    for enc in &[WINDOWS_1252, SHIFT_JIS, EUC_JP, GB18030] {
        let (_, _, had_errors) = enc.decode(sample);
        if !had_errors {
            return DetectedEnc::Other(enc);
        }
    }

    DetectedEnc::Other(UTF_8)
}

fn decode_with(det: DetectedEnc, data: &[u8]) -> String {
    match det {
        DetectedEnc::Utf8 | DetectedEnc::Utf8Bom => {
            // encoding_rs UTF_8.decode strips the BOM automatically.
            let (text, _, _) = UTF_8.decode(data);
            text.into_owned()
        }
        DetectedEnc::Utf16LeBom => {
            let (text, _, _) = UTF_16LE.decode(data);
            text.into_owned()
        }
        DetectedEnc::Utf16BeBom => {
            let (text, _, _) = UTF_16BE.decode(data);
            text.into_owned()
        }
        // No BOM: decode() would still sniff one, and a file whose text
        // starts with U+FEFF / U+FFFE bytes would switch byte order or lose it.
        DetectedEnc::Utf16LeNoBom => {
            let (text, _) = UTF_16LE.decode_without_bom_handling(data);
            text.into_owned()
        }
        DetectedEnc::Utf16BeNoBom => {
            let (text, _) = UTF_16BE.decode_without_bom_handling(data);
            text.into_owned()
        }
        DetectedEnc::Utf32LeBom => decode_utf32_le(&data[4..]),
        DetectedEnc::Utf32BeBom => decode_utf32_be(&data[4..]),
        DetectedEnc::Other(enc) => {
            let (text, _, _) = enc.decode(data);
            text.into_owned()
        }
    }
}

fn decode_utf32_le(data: &[u8]) -> String {
    // as_chunks over chunks_exact: same full-4-byte chunks, trailing
    // remainder still dropped, but the array type removes the manual
    // indexing. clippy::chunks_exact_to_as_chunks (Rust 1.98) requires it.
    data.as_chunks::<4>()
        .0
        .iter()
        .filter_map(|c| char::from_u32(u32::from_le_bytes(*c)))
        .collect()
}

fn decode_utf32_be(data: &[u8]) -> String {
    // as_chunks over chunks_exact: same full-4-byte chunks, trailing
    // remainder still dropped, but the array type removes the manual
    // indexing. clippy::chunks_exact_to_as_chunks (Rust 1.98) requires it.
    data.as_chunks::<4>()
        .0
        .iter()
        .filter_map(|c| char::from_u32(u32::from_be_bytes(*c)))
        .collect()
}

fn make_result(
    text: &str,
    enc: &str,
    eol: c_int,
    size: u64,
    status: c_int,
    truncated: c_int,
) -> FileLoadResult {
    make_result_bytes(text.as_bytes().to_vec(), enc, eol, size, status, truncated)
}

// v0.1.87 — fast path for the common case where the file IS valid UTF-8 and
// we can hand its bytes directly through FFI without round-tripping through
// a String. Caller supplies an owned Vec<u8> so make_result_bytes can convert
// to a Box<[u8]> with no extra copy. For a 118 MB UTF-8 file this saves the
// `String::from_utf8_lossy` / `Utf8.decode` allocation entirely (was: mmap →
// String → CString → QString = 3 copies; now: mmap → Vec → QString = 2).
fn make_result_bytes(
    text: Vec<u8>,
    enc: &str,
    eol: c_int,
    size: u64,
    status: c_int,
    truncated: c_int,
) -> FileLoadResult {
    let max_line_len = longest_line(&text);
    let text_bytes = text.into_boxed_slice();
    let text_len = text_bytes.len();
    let text_ptr = Box::into_raw(text_bytes) as *mut c_char;
    FileLoadResult {
        text: text_ptr,
        text_len,
        encoding: CString::new(enc).unwrap_or_default().into_raw(),
        eol_mode: eol,
        file_size: size,
        status,
        error_msg: ptr::null_mut(),
        truncated,
        max_line_len,
    }
}

/// Length of the longest line in `text`, in bytes. `\n`, `\r\n` and a lone
/// `\r` end a line and are not counted. Eight bytes are checked at a time,
/// so a typical text file (a break every few hundred bytes) costs little
/// more than reading it.
pub fn longest_line(text: &[u8]) -> u64 {
    const ONES: u64 = 0x0101_0101_0101_0101;
    const HIGHS: u64 = 0x8080_8080_8080_8080;
    // Nonzero when some byte of `v` equals `b` (the classic zero-byte test).
    let has = |v: u64, b: u8| {
        let x = v ^ (ONES * u64::from(b));
        x.wrapping_sub(ONES) & !x & HIGHS
    };
    let mut longest = 0usize;
    let mut start = 0usize;
    let mut i = 0usize;
    let n = text.len();
    while i < n {
        if i + 8 <= n {
            let mut w = [0u8; 8];
            w.copy_from_slice(&text[i..i + 8]);
            let v = u64::from_le_bytes(w);
            if has(v, b'\n') == 0 && has(v, b'\r') == 0 {
                i += 8;
                continue;
            }
        }
        let b = text[i];
        if b == b'\n' || b == b'\r' {
            longest = longest.max(i - start);
            // A CR LF pair is one break.
            if b == b'\r' && i + 1 < n && text[i + 1] == b'\n' {
                i += 1;
            }
            start = i + 1;
        }
        i += 1;
    }
    longest = longest.max(n - start);
    longest as u64
}

fn error(status: c_int, msg: &str) -> FileLoadResult {
    FileLoadResult {
        text: ptr::null_mut(),
        text_len: 0,
        encoding: ptr::null_mut(),
        eol_mode: 0,
        file_size: 0,
        status,
        error_msg: CString::new(msg).unwrap_or_default().into_raw(),
        truncated: 0,
        max_line_len: 0,
    }
}

#[cfg(test)]
mod tests {
    use super::*;
    use std::io::Write;
    use tempfile::NamedTempFile;

    fn write_tmp(bytes: &[u8]) -> NamedTempFile {
        let mut f = NamedTempFile::new().unwrap();
        f.write_all(bytes).unwrap();
        f.flush().unwrap();
        f
    }

    fn label_of(text_bytes: &[u8]) -> String {
        let f = write_tmp(text_bytes);
        let r = load_file(f.path().to_str().unwrap());
        unsafe {
            std::ffi::CStr::from_ptr(r.encoding)
                .to_string_lossy()
                .into_owned()
        }
    }

    fn text_of(text_bytes: &[u8]) -> String {
        let f = write_tmp(text_bytes);
        let r = load_file(f.path().to_str().unwrap());
        // v0.1.87 — FileLoadResult.text is now a length-prefixed Box<[u8]>
        // (NOT a CString). Read via (ptr, len) like the C++ side does.
        if r.text.is_null() || r.text_len == 0 {
            return String::new();
        }
        unsafe {
            let slice = std::slice::from_raw_parts(r.text as *const u8, r.text_len);
            String::from_utf8_lossy(slice).into_owned()
        }
    }

    fn status_of(text_bytes: &[u8]) -> c_int {
        let f = write_tmp(text_bytes);
        load_file(f.path().to_str().unwrap()).status
    }

    #[test]
    fn utf8_plain() {
        assert_eq!(label_of(b"hello\nworld\n"), "UTF-8");
        assert_eq!(text_of(b"hello\nworld\n"), "hello\nworld\n");
    }

    #[test]
    fn utf8_with_bom() {
        let mut bytes = b"\xEF\xBB\xBF".to_vec();
        bytes.extend_from_slice(b"USE [master]\nGO\n");
        assert_eq!(label_of(&bytes), "UTF-8 BOM");
        assert_eq!(text_of(&bytes), "USE [master]\nGO\n");
    }

    #[test]
    fn utf16_without_bom_non_ascii_is_text_not_binary() {
        let samples = [
            "A😀B🇮🇳C❤️D👍🏽E hello there friend\n",
            "नमस्ते दुनिया यह हिन्दी पाठ है और लंबा है\n",
            "文件名 和 文件夹\r\n第二行\r\n",
        ];
        for text in samples {
            let le: Vec<u8> = text.encode_utf16().flat_map(|u| u.to_le_bytes()).collect();
            let be: Vec<u8> = text.encode_utf16().flat_map(|u| u.to_be_bytes()).collect();
            assert_eq!(label_of(&le), "UTF-16 LE", "{text}");
            assert_eq!(text_of(&le), text);
            assert_eq!(status_of(&le), 0);
            assert_eq!(label_of(&be), "UTF-16 BE", "{text}");
            assert_eq!(text_of(&be), text);
        }
        // Binary data with NUL pairs and control bytes is still binary.
        let mut bin = vec![0u8; 64];
        bin.extend_from_slice(&[1, 2, 3, 4, 0x7F, 0x80, 0xFF, 0x10]);
        assert_eq!(label_of(&bin), "BINARY");
    }

    // Text with a few stray NUL bytes is not UTF-16: it must open in the
    // encoding it opened in before the decoding sniff existed.
    #[test]
    fn stray_nul_bytes_do_not_make_text_utf16() {
        let mut cases: Vec<(&str, Vec<u8>, &str)> = Vec::new();
        cases.push((
            "ASCII + one NUL",
            b"hello world this is plain text\0 more text here\nsecond line of text, ok\n".to_vec(),
            "UTF-8",
        ));
        cases.push((
            "odd-length ASCII with NULs",
            b"ab\0cd\nline two\0 x\nline three\0 and more text\n".to_vec(),
            "UTF-8",
        ));
        let mut csv = b"id,name,amount\n".to_vec();
        for i in 0..60 {
            csv.extend_from_slice(format!("{i},Asha Kumar,{}\n", i * 17).as_bytes());
            if i == 30 {
                csv.push(0);
            }
        }
        cases.push(("CSV with one NUL", csv, "UTF-8"));
        let mut hindi = Vec::new();
        for _ in 0..10 {
            hindi.extend_from_slice("नमस्ते दुनिया".as_bytes());
            hindi.push(0);
            hindi.extend_from_slice(" हिन्दी पाठ\n".as_bytes());
        }
        cases.push(("UTF-8 Hindi with NULs", hindi, "UTF-8"));
        for line in [
            &b"caf\xe9 cr\xe8me\0 br\xfbl\xe9e\n"[..],
            b"caf\xe9 cr\xe8me\0 br\xfbl\xe9es\n",
        ] {
            cases.push(("cp1252 with NULs", line.repeat(20), "windows-1252"));
        }
        for (name, bytes, want) in &cases {
            assert_eq!(label_of(bytes), *want, "{name}");
            assert_eq!(status_of(bytes), 0, "{name}");
        }
    }

    #[test]
    fn utf16_sniff_leaves_binaries_alone() {
        let mut seed = 0x1234_5678u32;
        let mut noise = |n: usize| -> Vec<u8> {
            (0..n)
                .map(|_| {
                    seed = seed.wrapping_mul(1_103_515_245).wrapping_add(12345);
                    (seed >> 16) as u8
                })
                .collect()
        };
        let mut png = b"\x89PNG\r\n\x1a\n\0\0\0\rIHDR\0\0\x01\0\0\0\x01\0\x08\x06\0\0\0".to_vec();
        png.extend(noise(1200));
        let mut zip = b"PK\x03\x04\x14\0\0\0\x08\0".to_vec();
        zip.extend(noise(2000));
        let mut pdf = b"%PDF-1.7\n%\xe2\xe3\xcf\xd3\n1 0 obj\n<< /Length 900 /Filter /FlateDecode >>\nstream\n".to_vec();
        pdf.extend(noise(900));
        let mut elf = b"\x7fELF\x02\x01\x01\0\0\0\0\0\0\0\0\0\x03\0>\0\x01\0\0\0".to_vec();
        elf.extend(vec![0u8; 200]);
        elf.extend(noise(800));
        let mut sqlite = b"SQLite format 3\0\x10\0\x01\x01\0@  ".to_vec();
        sqlite.extend(vec![0u8; 4000]);
        let utf32: Vec<u8> = "hello, world\nनमस्ते\n"
            .chars()
            .flat_map(|c| (c as u32).to_le_bytes())
            .collect();
        for (name, bytes) in [
            ("PNG", png),
            ("ZIP", zip),
            ("PDF", pdf),
            ("ELF", elf),
            ("SQLite", sqlite),
            ("UTF-32 LE", utf32),
        ] {
            let label = label_of(&bytes);
            assert!(!label.starts_with("UTF-16"), "{name} opened as {label}");
        }
    }

    // Small fuzz blobs and ASCII with dense NULs decoded as plausible UTF-16
    // (mostly CJK-range units); they keep the label they had before the
    // decoding sniff existed.
    #[test]
    fn small_blobs_and_nul_dense_ascii_are_not_utf16() {
        let cases: [(&[u8], &str); 5] = [
            (b"1\x002 the \x002024\x00-01-0\x001\x0d\x0aWARN \x0012 \x00] 12\x0d\x00\x0a\x22 \x22\x0a\x22 \x00INF\x00O qu\x00ick\x00 value [ ;\x0d\x00\x0a\x00", "BINARY"),
            (b":\x0d\x0a\x22 345\x0aINF\x00O\x0a[ ] [ 12\x0d\x0a{ name t\x00he ;\x00 0\x00.5 { name ]\x0d\x0a\x00", "UTF-8"),
            (b"\x04\x00\x00$", "BINARY"),
            (b"J\xd4\x1f\x00=\xe5\x08\x0a=\x00\x0a\x08\x08=\x00\x0a\xbb=\x1f\x08", "BINARY"),
            (b"d\x1bmred\x1b\x00s\x00\x00G5m", "BINARY"),
        ];
        for (bytes, want) in cases {
            assert_eq!(label_of(bytes), want, "{bytes:?}");
        }
        // Real UTF-16 whose NULs are not all from ASCII: ideographic spaces,
        // 一, 가, and emoji whose low surrogate ends in 00.
        for text in [
            "\u{3000}これは\u{3000}テスト\u{3000}です\u{3000}\n",
            "一一 一二三\n",
            "가가 가나다\n",
            "😀😀 😀\n",
        ] {
            let text = text.repeat(3);
            let le: Vec<u8> = text.encode_utf16().flat_map(|u| u.to_le_bytes()).collect();
            assert_eq!(label_of(&le), "UTF-16 LE", "{text}");
            assert_eq!(text_of(&le), text);
        }
    }

    #[test]
    fn utf16_without_bom_real_text_samples() {
        let samples = [
            "文件名和文件夹在这个目录里面，我们需要整理它们。中华人民共和国成立于一九四九年。\n",
            "これはテストです。ひらがなとカタカナのテキストをたくさん書きます。\n",
            "안녕하세요 세계 이것은 한국어 텍스트입니다\n",
            "Привет мир это русский текст\n",
            "😀🇮🇳❤️👍🏽 hello 👨‍👩‍👧\n",
            "નમસ્તે દુનિયા આ ગુજરાતી લખાણ છે\n",
        ];
        for line in samples {
            // Long enough that the 4 KiB sample is cut mid-file.
            let text = line.repeat(80);
            let le: Vec<u8> = text.encode_utf16().flat_map(|u| u.to_le_bytes()).collect();
            let be: Vec<u8> = text.encode_utf16().flat_map(|u| u.to_be_bytes()).collect();
            assert_eq!(label_of(&le), "UTF-16 LE", "{line}");
            assert_eq!(text_of(&le), text);
            assert_eq!(label_of(&be), "UTF-16 BE", "{line}");
        }
    }

    #[test]
    fn utf16_le_bom_sql_export() {
        // Mirror of SQL Server Generate-Scripts default: UTF-16 LE BOM + CRLF.
        let mut bytes = vec![0xFF, 0xFE];
        for ch in "USE [master]\r\nGO\r\n".chars() {
            let code = ch as u32 as u16;
            bytes.push((code & 0xFF) as u8);
            bytes.push((code >> 8) as u8);
        }
        assert_eq!(label_of(&bytes), "UTF-16 LE BOM");
        assert_eq!(text_of(&bytes), "USE [master]\r\nGO\r\n");
        assert_eq!(status_of(&bytes), 0, "must NOT be flagged as binary");
    }

    #[test]
    fn utf16_be_bom() {
        let mut bytes = vec![0xFE, 0xFF];
        for ch in "hello".chars() {
            let code = ch as u32 as u16;
            bytes.push((code >> 8) as u8);
            bytes.push((code & 0xFF) as u8);
        }
        assert_eq!(label_of(&bytes), "UTF-16 BE BOM");
        assert_eq!(text_of(&bytes), "hello");
    }

    #[test]
    fn utf16_le_no_bom_sniffed() {
        // 32+ bytes of ASCII text encoded UTF-16 LE without a BOM.
        let mut bytes = Vec::new();
        for ch in "SELECT * FROM users WHERE id = 1;".chars() {
            let code = ch as u32 as u16;
            bytes.push((code & 0xFF) as u8);
            bytes.push((code >> 8) as u8);
        }
        assert_eq!(label_of(&bytes), "UTF-16 LE");
        assert!(text_of(&bytes).contains("SELECT"));
    }

    #[test]
    fn utf16_be_no_bom_sniffed() {
        let mut bytes = Vec::new();
        for ch in "SELECT * FROM users WHERE id = 1;".chars() {
            let code = ch as u32 as u16;
            bytes.push((code >> 8) as u8);
            bytes.push((code & 0xFF) as u8);
        }
        assert_eq!(label_of(&bytes), "UTF-16 BE");
    }

    #[test]
    fn utf32_le_bom() {
        let mut bytes = vec![0xFF, 0xFE, 0x00, 0x00];
        for ch in "abc".chars() {
            let cp = ch as u32;
            bytes.extend_from_slice(&cp.to_le_bytes());
        }
        assert_eq!(label_of(&bytes), "UTF-32 LE BOM");
        assert_eq!(text_of(&bytes), "abc");
    }

    #[test]
    fn utf32_be_bom() {
        let mut bytes = vec![0x00, 0x00, 0xFE, 0xFF];
        for ch in "abc".chars() {
            let cp = ch as u32;
            bytes.extend_from_slice(&cp.to_be_bytes());
        }
        assert_eq!(label_of(&bytes), "UTF-32 BE BOM");
        assert_eq!(text_of(&bytes), "abc");
    }

    #[test]
    fn real_binary_still_refused() {
        // PNG magic + IHDR-style bytes — well above 10% nulls, no text BOM.
        let png_sig = [
            0x89, 0x50, 0x4E, 0x47, 0x0D, 0x0A, 0x1A, 0x0A, 0x00, 0x00, 0x00, 0x0D, 0x49, 0x48,
            0x44, 0x52, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x08, 0x06, 0x00, 0x00,
            0x00, 0x1F, 0x15, 0xC4,
        ];
        let mut bytes = Vec::new();
        for _ in 0..40 {
            bytes.extend_from_slice(&png_sig);
        }
        assert_eq!(status_of(&bytes), 1, "real binary must still be flagged");
        assert_eq!(label_of(&bytes), "BINARY");
    }

    #[test]
    fn empty_file_opens_clean() {
        assert_eq!(status_of(b""), 0);
        assert_eq!(label_of(b""), "UTF-8");
        assert_eq!(text_of(b""), "");
    }

    #[test]
    fn windows_1252_fallback() {
        // Latin-1 / Windows-1252 bytes that are not valid UTF-8 (0xE9 = é).
        let bytes = b"caf\xE9 menu\n";
        let label = label_of(bytes);
        assert!(
            label == "windows-1252" || label == "Windows-1252",
            "got {}",
            label
        );
    }

    /// A BOM-less UTF-8 file larger than the 4096-byte sniff window, built so
    /// that a `width`-byte character straddles byte 4096 at every offset.
    fn straddling_file(ch: &str, pad: usize) -> Vec<u8> {
        let mut bytes = vec![b'a'; pad];
        while bytes.len() < 4096 + 64 {
            bytes.extend_from_slice(ch.as_bytes());
        }
        bytes.extend_from_slice(b"\nend\n");
        bytes
    }

    #[test]
    fn utf8_sample_cut_inside_multibyte_char_is_still_utf8() {
        // 3-byte chars (Devanagari, CJK) and a 2-byte char (é): every padding
        // offset puts the cut at a different position inside a character.
        for ch in ["\u{0915}", "\u{6587}", "\u{00E9}"] {
            for pad in 0..4 {
                let bytes = straddling_file(ch, pad);
                assert!(std::str::from_utf8(&bytes).is_ok());
                assert_eq!(
                    label_of(&bytes),
                    "UTF-8",
                    "char U+{:04X}, pad {}",
                    ch.chars().next().unwrap() as u32,
                    pad
                );
                assert_eq!(text_of(&bytes).as_bytes(), &bytes[..]);
            }
        }
    }

    #[test]
    fn mixed_hindi_text_over_4k_is_utf8() {
        let line = "पृष्ठ १२ — हिन्दी कर्म, 文件, café\n";
        let mut s = String::new();
        while s.len() < 10_000 {
            s.push_str(line);
        }
        for pad in 0..4 {
            let mut bytes = vec![b' '; pad];
            bytes.extend_from_slice(s.as_bytes());
            assert_eq!(label_of(&bytes), "UTF-8", "pad {}", pad);
        }
    }

    #[test]
    fn windows_1252_over_4k_still_detected() {
        // Real cp1252: lone 0xE9 bytes are invalid UTF-8 in the middle of the
        // sample, so the incomplete-tail allowance must not apply.
        let mut bytes = Vec::new();
        while bytes.len() < 9000 {
            bytes.extend_from_slice(b"caf\xE9 cr\xE8me br\xFBl\xE9e\n");
        }
        let label = label_of(&bytes);
        assert!(label.eq_ignore_ascii_case("windows-1252"), "got {}", label);
        // A cp1252 file whose 4096-byte cut lands right after a lead-looking byte.
        let mut tail = vec![b'a'; 4095];
        tail.push(0xE9);
        tail.extend_from_slice(b" x \xE9 y\n");
        let label = label_of(&tail);
        assert!(label.eq_ignore_ascii_case("windows-1252"), "got {}", label);
    }

    #[test]
    fn incomplete_tail_needs_following_continuation_bytes() {
        // The whole file is in the sample: a dangling lead byte is not a cut.
        assert!(!sample_is_utf8(b"abc\xE0\xA4", b""));
        assert!(sample_is_utf8(b"abc\xE0\xA4", b"\x95xy"));
        assert!(!sample_is_utf8(b"abc\xE0\xA4", b" xy"));
        assert!(!sample_is_utf8(b"abc\xE9 x", b"\x80"));
    }

    #[test]
    fn utf16_sniff_still_wins_over_utf8_over_4k() {
        let mut bytes = Vec::new();
        while bytes.len() < 9000 {
            for u in "SELECT 1;\r\n".encode_utf16() {
                bytes.extend_from_slice(&u.to_le_bytes());
            }
        }
        assert_eq!(label_of(&bytes), "UTF-16 LE");
    }

    #[test]
    fn longest_line_counts_bytes_between_breaks() {
        assert_eq!(longest_line(b""), 0);
        assert_eq!(longest_line(b"abc"), 3);
        assert_eq!(longest_line(b"ab\ncdef\ng"), 4);
        // CR LF is one break, a lone CR is a break too.
        assert_eq!(longest_line(b"abcde\r\nxy\rz"), 5);
        assert_eq!(longest_line(b"\r\n\r\n"), 0);
        // Breaks on both sides of an 8-byte block boundary.
        let mut v = vec![b'x'; 37];
        v[7] = b'\n';
        v[8] = b'\r';
        v[16] = b'\n';
        // The longest run is bytes 17..37.
        assert_eq!(longest_line(&v), 20);
        // Multi-byte UTF-8 counts bytes, not characters.
        assert_eq!(longest_line("\u{0928}\u{092e}\nab".as_bytes()), 6);
    }

    #[test]
    fn load_reports_the_longest_line() {
        let mut big = "short\n".to_string();
        big.push_str(&"j".repeat(3 * 1024 * 1024));
        big.push_str("\r\nend");
        let f = write_tmp(big.as_bytes());
        let r = load_file(f.path().to_str().unwrap());
        assert_eq!(r.status, 0);
        assert_eq!(r.max_line_len, 3 * 1024 * 1024);
        unsafe { crate::npc_free_file_text(r.text, r.text_len) };
        // Non-UTF-8 input is measured on the decoded text.
        let f = write_tmp(b"caf\xe9\ncr\xe8me br\xfbl\xe9e\n");
        let r = load_file(f.path().to_str().unwrap());
        assert_eq!(r.status, 0);
        assert_eq!(r.max_line_len, "crème brûlée".len() as u64);
        unsafe { crate::npc_free_file_text(r.text, r.text_len) };
    }
}
