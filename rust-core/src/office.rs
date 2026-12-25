// SPDX-License-Identifier: GPL-3.0-or-later

//! Word / Excel / OpenDocument reading and comparison (v0.1.141).
//!
//! Reads .xlsx/.xlsm, .ods, .docx/.docm and .odt from bytes in memory (for
//! example two `git show <rev>:path` outputs) and compares two versions:
//!
//! - spreadsheets: sheets in order, cell changes {ref, old/new value, old/new
//!   formula}, added and removed sheets;
//! - documents: paragraphs, headings, list items and table rows (cells joined
//!   with " | "), compared paragraph by paragraph with word changes inside an
//!   edited paragraph.
//!
//! Everything is streamed: the zip entry is inflated through a byte budget
//! straight into quick-xml, so no XML part is ever held whole. Hostile input
//! (zip bombs, deep nesting, huge entry counts, encrypted or legacy files,
//! garbage) gives an error object, never a panic. The C ABI is
//! `npc_office_diff` / `npc_office_read` in lib.rs; the JSON shapes are
//! documented in rust-core/include/notepad_core.h.

use quick_xml::escape::resolve_predefined_entity;
use quick_xml::events::{BytesStart, Event};
use quick_xml::{Reader, XmlVersion};
use similar::{capture_diff_slices_deadline, Algorithm, DiffTag};
use std::borrow::Cow;
use std::cell::Cell as StdCell;
use std::collections::HashMap;
use std::fmt::Write as _;
use std::io::{self, BufRead, BufReader, Cursor, Read};
use std::ops::Range;
use std::time::{Duration, Instant};
use zip::result::ZipError;
use zip::ZipArchive;

// ═══════════════════════════════════════════════════════════
// Limits
// ═══════════════════════════════════════════════════════════

/// Every bound the reader enforces. `Limits::default()` is what the app
/// uses; tests shrink them to exercise the guards cheaply.
#[derive(Clone, Copy, Debug)]
pub struct Limits {
    /// Largest file accepted (the compressed .xlsx/.docx itself).
    pub max_input: usize,
    /// Bytes inflated across all parts of one file. Counted on the real
    /// output of the decompressor, so a lying size header does not help.
    pub max_total: u64,
    /// Zip entries (checked from the end-of-central-directory record before
    /// the central directory is parsed).
    pub max_entries: usize,
    /// XML element nesting.
    pub max_depth: usize,
    /// Sheets in one workbook.
    pub max_sheets: usize,
    /// Cells in one workbook.
    pub max_cells: usize,
    /// Paragraphs / rows in one document.
    pub max_items: usize,
    /// Cell changes listed in a spreadsheet diff (all are still counted).
    pub max_changes: usize,
    /// Entries listed in a document diff (all are still counted).
    pub max_doc_entries: usize,
    /// Wall-clock budget for the paragraph-level and word-level diffs.
    pub diff_time: Duration,
    /// Text kept for one file after expansion: cell values and formulas
    /// (a shared formula is copied into every cell it covers, a repeated
    /// ODS cell into every position) and ODF space runs. A few bytes of
    /// XML can otherwise expand into gigabytes.
    pub max_text: u64,
    /// JSON size at which listing stops (the result says truncated; all
    /// counts stay complete). One long string referenced by many cells
    /// would otherwise be written out once per cell.
    pub max_output: usize,
}

impl Default for Limits {
    fn default() -> Self {
        Limits {
            max_input: 256 << 20,
            max_total: 256 << 20,
            max_entries: 20_000,
            max_depth: 256,
            max_sheets: 65_535,
            max_cells: 4_000_000,
            max_items: 1_000_000,
            max_changes: 5_000,
            max_doc_entries: 50_000,
            diff_time: Duration::from_secs(5),
            max_text: 256 << 20,
            max_output: 32 << 20,
        }
    }
}

/// Styles one document may define (Word documents hold a few hundred;
/// each one is walked through its w:basedOn / parent chain).
pub const MAX_STYLES: usize = 65_536;

fn too_many_styles() -> OfficeError {
    too_large(format!(
        "more than {MAX_STYLES} styles; too large to compare"
    ))
}

/// Default number of cells / items `read_json` returns when the caller
/// passes 0.
pub const DEFAULT_READ_LIMIT: usize = 200_000;

/// `kind` argument of the FFI: what the caller expects (0 = detect).
pub const KIND_SPREADSHEET: i32 = 1;
pub const KIND_DOCUMENT: i32 = 2;

// ═══════════════════════════════════════════════════════════
// Errors
// ═══════════════════════════════════════════════════════════

#[derive(Debug)]
pub struct OfficeError {
    /// Stable machine code: empty, encrypted, legacy_format, not_office,
    /// unsupported, too_large, malformed, kind_mismatch, internal.
    pub code: &'static str,
    pub message: String,
}

fn fail(code: &'static str, message: impl Into<String>) -> OfficeError {
    OfficeError {
        code,
        message: message.into(),
    }
}

fn too_large(what: impl Into<String>) -> OfficeError {
    fail("too_large", what)
}

fn too_many_sheets(lim: &Limits) -> OfficeError {
    too_large(format!(
        "more than {} sheets; too large to compare",
        lim.max_sheets
    ))
}

pub fn error_json(code: &str, message: &str) -> String {
    let mut out = String::from("{\"ok\":false,\"code\":");
    jstr(&mut out, code);
    out.push_str(",\"error\":");
    jstr(&mut out, message);
    out.push('}');
    out
}

// ═══════════════════════════════════════════════════════════
// Model
// ═══════════════════════════════════════════════════════════

#[derive(Clone, Copy, Debug, PartialEq, Eq)]
pub enum Format {
    Xlsx,
    Ods,
    Docx,
    Odt,
}

impl Format {
    fn name(self) -> &'static str {
        match self {
            Format::Xlsx => "xlsx",
            Format::Ods => "ods",
            Format::Docx => "docx",
            Format::Odt => "odt",
        }
    }
    fn is_sheet(self) -> bool {
        matches!(self, Format::Xlsx | Format::Ods)
    }
}

const F_SHARED: u8 = 1;
const F_FORMULA: u8 = 2;

/// One non-empty cell. Text lives in the sheet's arena (or the shared
/// string table), so a cell costs 28 bytes and no allocation of its own.
#[derive(Clone, Copy, Debug)]
struct CellRec {
    row: u32,
    col: u32,
    /// Arena offset, or the shared-string index when F_SHARED is set.
    v_off: u32,
    v_len: u32,
    f_off: u32,
    f_len: u32,
    flags: u8,
}

#[derive(Default)]
struct Sheet {
    name: String,
    cells: Vec<CellRec>,
    arena: String,
}

enum Val<'a> {
    Shared(u32),
    Text(&'a str),
}

impl Sheet {
    fn new(name: String) -> Self {
        Sheet {
            name,
            ..Default::default()
        }
    }

    fn put(&mut self, s: &str) -> Result<(u32, u32), OfficeError> {
        let off = u32::try_from(self.arena.len()).map_err(|_| too_large("sheet text over 4 GB"))?;
        let len = u32::try_from(s.len()).map_err(|_| too_large("cell text over 4 GB"))?;
        self.arena.push_str(s);
        Ok((off, len))
    }

    /// Store a cell; `admit_cell` must have accepted it first.
    fn push(
        &mut self,
        row: u32,
        col: u32,
        val: Val<'_>,
        formula: Option<&str>,
    ) -> Result<(), OfficeError> {
        let mut flags = 0u8;
        let (v_off, v_len) = match val {
            Val::Shared(i) => {
                flags |= F_SHARED;
                (i, 0)
            }
            Val::Text(s) => self.put(s)?,
        };
        let (f_off, f_len) = match formula {
            Some(f) => {
                flags |= F_FORMULA;
                self.put(f)?
            }
            None => (0, 0),
        };
        self.cells.push(CellRec {
            row,
            col,
            v_off,
            v_len,
            f_off,
            f_len,
            flags,
        });
        Ok(())
    }

    /// Cells sorted by (row, col), one per position.
    fn finish(&mut self) {
        let sorted = self
            .cells
            .windows(2)
            .all(|w| (w[0].row, w[0].col) < (w[1].row, w[1].col));
        if !sorted {
            self.cells.sort_by_key(|c| (c.row, c.col));
            self.cells.dedup_by_key(|c| (c.row, c.col));
        }
    }

    fn formula(&self, c: &CellRec) -> Option<&str> {
        if c.flags & F_FORMULA == 0 {
            return None;
        }
        let a = c.f_off as usize;
        self.arena.get(a..a + c.f_len as usize)
    }
}

/// Count one more cell and charge the text it will keep (value and formula,
/// shared strings excluded: they are stored once). Fails past the limits.
fn admit_cell(
    count: &mut usize,
    lim: &Limits,
    budget: &Budget,
    val: &Val<'_>,
    formula: Option<&str>,
) -> Result<(), OfficeError> {
    *count += 1;
    if *count > lim.max_cells {
        return Err(too_large(format!(
            "more than {} cells; too large to compare",
            lim.max_cells
        )));
    }
    let text = match val {
        Val::Text(s) => s.len(),
        Val::Shared(_) => 0,
    };
    budget.charge_text(text + formula.map_or(0, str::len))
}

#[derive(Default)]
struct SharedStrings {
    text: String,
    spans: Vec<(u32, u32)>,
}

impl SharedStrings {
    fn get(&self, i: u32) -> &str {
        match self.spans.get(i as usize) {
            Some(&(o, l)) => self
                .text
                .get(o as usize..(o as usize + l as usize))
                .unwrap_or(""),
            None => "",
        }
    }
}

struct Workbook {
    format: Format,
    sheets: Vec<Sheet>,
    sst: SharedStrings,
}

impl Workbook {
    fn value<'a>(&'a self, sh: &'a Sheet, c: &CellRec) -> &'a str {
        if c.flags & F_SHARED != 0 {
            self.sst.get(c.v_off)
        } else {
            let a = c.v_off as usize;
            sh.arena.get(a..a + c.v_len as usize).unwrap_or("")
        }
    }
}

#[derive(Clone, Copy, Debug, PartialEq, Eq, PartialOrd, Ord, Hash)]
enum ItemKind {
    Para,
    Heading(u8),
    ListItem,
    Row,
}

impl ItemKind {
    fn name(self) -> &'static str {
        match self {
            ItemKind::Para => "p",
            ItemKind::Heading(_) => "h",
            ItemKind::ListItem => "li",
            ItemKind::Row => "row",
        }
    }
    fn level(self) -> u8 {
        match self {
            ItemKind::Heading(l) => l,
            _ => 0,
        }
    }
}

#[derive(Clone, Debug)]
struct Item {
    kind: ItemKind,
    text: String,
}

struct Document {
    format: Format,
    items: Vec<Item>,
}

enum Parsed {
    Book(Workbook),
    Doc(Document),
}

impl Parsed {
    fn format(&self) -> Format {
        match self {
            Parsed::Book(b) => b.format,
            Parsed::Doc(d) => d.format,
        }
    }
}

// ═══════════════════════════════════════════════════════════
// Zip access with a decompression budget
// ═══════════════════════════════════════════════════════════

struct Budget {
    left: StdCell<u64>,
    exceeded: StdCell<bool>,
    total: u64,
    /// Expanded text still allowed (Limits::max_text).
    text_left: StdCell<u64>,
    text_total: u64,
}

impl Budget {
    fn new(total: u64) -> Self {
        Budget {
            left: StdCell::new(total),
            exceeded: StdCell::new(false),
            total,
            text_left: StdCell::new(u64::MAX),
            text_total: u64::MAX,
        }
    }
    fn with_text(mut self, max_text: u64) -> Self {
        self.text_left.set(max_text);
        self.text_total = max_text;
        self
    }
    /// Charge `n` bytes of text about to be kept in memory.
    fn charge_text(&self, n: usize) -> Result<(), OfficeError> {
        let left = self.text_left.get();
        if n as u64 > left {
            return Err(too_large(format!(
                "more than {} MB of text once repeated cells and formulas are expanded; too large to compare",
                self.text_total >> 20
            )));
        }
        self.text_left.set(left - n as u64);
        Ok(())
    }
    fn error(&self) -> OfficeError {
        too_large(format!(
            "more than {} MB of content after decompression; too large to compare",
            self.total >> 20
        ))
    }
}

/// Counts the bytes the decompressor really produces against the budget.
struct Limited<'b, R> {
    inner: R,
    budget: &'b Budget,
}

impl<R: Read> Read for Limited<'_, R> {
    fn read(&mut self, buf: &mut [u8]) -> io::Result<usize> {
        let n = self.inner.read(buf)?;
        let left = self.budget.left.get();
        if n as u64 > left {
            self.budget.exceeded.set(true);
            return Err(io::Error::other("decompressed size limit reached"));
        }
        self.budget.left.set(left - n as u64);
        Ok(n)
    }
}

type Zip<'d> = ZipArchive<Cursor<&'d [u8]>>;

const CFB_MAGIC: [u8; 8] = [0xD0, 0xCF, 0x11, 0xE0, 0xA1, 0xB1, 0x1A, 0xE1];

fn contains_utf16(data: &[u8], word: &str) -> bool {
    let pat: Vec<u8> = word.bytes().flat_map(|b| [b, 0]).collect();
    data.windows(pat.len()).any(|w| w == pat.as_slice())
}

/// Entry count from the end-of-central-directory record, read before the
/// zip crate parses (and allocates for) the central directory. A plain
/// count of 0xFFFF means "see the zip64 record": its count is used when the
/// zip64 locator just before the record points at one.
fn eocd_entries(data: &[u8]) -> Option<u64> {
    if data.len() < 22 {
        return None;
    }
    let start = data.len().saturating_sub(22 + 0xFFFF);
    let mut i = data.len() - 22;
    loop {
        if data[i..i + 4] == [0x50, 0x4B, 0x05, 0x06] {
            let n = u16::from_le_bytes([data[i + 10], data[i + 11]]);
            if n == 0xFFFF {
                if let Some(n64) = zip64_entries(data, i) {
                    return Some(n64);
                }
            }
            return Some(u64::from(n));
        }
        if i == start {
            return None;
        }
        i -= 1;
    }
}

/// Total entries from the zip64 end record, found through the 20-byte
/// locator that precedes the plain end record at `eocd`.
fn zip64_entries(data: &[u8], eocd: usize) -> Option<u64> {
    let loc = data.get(eocd.checked_sub(20)?..eocd)?;
    if loc[..4] != [0x50, 0x4B, 0x06, 0x07] {
        return None;
    }
    let at = usize::try_from(u64::from_le_bytes(loc[8..16].try_into().ok()?)).ok()?;
    let rec = data.get(at..at.checked_add(56)?)?;
    if rec[..4] != [0x50, 0x4B, 0x06, 0x06] {
        return None;
    }
    Some(u64::from_le_bytes(rec[32..40].try_into().ok()?))
}

fn map_zip_err(e: ZipError, what: &str) -> OfficeError {
    match e {
        ZipError::UnsupportedArchive(m) if m == ZipError::PASSWORD_REQUIRED => fail(
            "encrypted",
            "this file is password-protected; remove the password and save it again to compare",
        ),
        ZipError::InvalidPassword => fail("encrypted", "this file is password-protected"),
        ZipError::CompressionMethodNotSupported(m) => fail(
            "unsupported",
            format!("{what}: compression method {m} is not supported"),
        ),
        other => fail("malformed", format!("{what}: damaged file ({other})")),
    }
}

fn open_zip<'d>(data: &'d [u8], lim: &Limits) -> Result<Zip<'d>, OfficeError> {
    if data.is_empty() {
        return Err(fail("empty", "the file is empty"));
    }
    if data.len() > lim.max_input {
        return Err(too_large(format!(
            "the file is larger than {} MB; too large to compare",
            lim.max_input >> 20
        )));
    }
    if data.starts_with(&CFB_MAGIC) {
        if contains_utf16(data, "EncryptionInfo") || contains_utf16(data, "EncryptedPackage") {
            return Err(fail(
                "encrypted",
                "this file is password-protected; remove the password and save it again to compare",
            ));
        }
        return Err(fail(
            "legacy_format",
            "this is an old binary Office file (.xls/.doc); save it as .xlsx/.docx to compare",
        ));
    }
    if !data.starts_with(b"PK\x03\x04") && !data.starts_with(b"PK\x05\x06") {
        return Err(fail("not_office", "not a Word, Excel or OpenDocument file"));
    }
    if let Some(n) = eocd_entries(data) {
        if n != 0xFFFF && n > lim.max_entries as u64 {
            return Err(too_large(format!(
                "the archive lists {n} entries (limit {})",
                lim.max_entries
            )));
        }
    }
    let zip = ZipArchive::new(Cursor::new(data)).map_err(|e| map_zip_err(e, "zip"))?;
    if zip.len() > lim.max_entries {
        return Err(too_large(format!(
            "the archive lists {} entries (limit {})",
            zip.len(),
            lim.max_entries
        )));
    }
    Ok(zip)
}

/// Index of an entry. OPC part names are case-insensitive, so fall back to
/// a case-insensitive match.
fn find_entry(zip: &Zip<'_>, name: &str) -> Option<usize> {
    let name = name.trim_start_matches('/');
    if let Some(i) = zip.index_for_name(name) {
        return Some(i);
    }
    let want = name.as_bytes();
    zip.file_names_raw()
        .position(|n| n.eq_ignore_ascii_case(want))
}

/// Streaming XML over one zip entry.
struct XmlIn<'a> {
    r: Reader<Box<dyn BufRead + 'a>>,
    buf: Vec<u8>,
    depth: usize,
    max_depth: usize,
    budget: &'a Budget,
    part: String,
    /// Start / empty-element tags read so far.
    elements: u64,
}

impl<'a> XmlIn<'a> {
    /// Next event plus the depth of the element it concerns (Start/Empty:
    /// the element's own depth; End: the depth being closed; other: the
    /// current depth).
    fn next(&mut self) -> Result<(Event<'_>, usize), OfficeError> {
        self.buf.clear();
        let ev = match self.r.read_event_into(&mut self.buf) {
            Ok(ev) => ev,
            Err(e) => {
                if self.budget.exceeded.get() {
                    return Err(self.budget.error());
                }
                return Err(fail(
                    "malformed",
                    format!(
                        "{}: damaged XML at byte {}: {e}",
                        self.part,
                        self.r.error_position()
                    ),
                ));
            }
        };
        let d = match &ev {
            Event::Start(_) => {
                self.elements += 1;
                self.depth += 1;
                if self.depth > self.max_depth {
                    return Err(fail(
                        "malformed",
                        format!(
                            "{}: elements nested more than {} deep",
                            self.part, self.max_depth
                        ),
                    ));
                }
                self.depth
            }
            Event::End(_) => {
                let d = self.depth;
                self.depth = self.depth.saturating_sub(1);
                d
            }
            Event::Empty(_) => {
                self.elements += 1;
                self.depth + 1
            }
            _ => self.depth,
        };
        Ok((ev, d))
    }
}

/// Run `f` over the XML of entry `name`. Ok(None) when the entry is absent.
fn with_part<T>(
    zip: &mut Zip<'_>,
    name: &str,
    budget: &Budget,
    lim: &Limits,
    f: impl FnOnce(&mut XmlIn<'_>) -> Result<T, OfficeError>,
) -> Result<Option<T>, OfficeError> {
    let Some(idx) = find_entry(zip, name) else {
        return Ok(None);
    };
    let file = zip.by_index(idx).map_err(|e| map_zip_err(e, name))?;
    if file.size() > budget.left.get() {
        return Err(budget.error());
    }
    let mut raw = BufReader::with_capacity(
        64 * 1024,
        Limited {
            inner: file,
            budget,
        },
    );
    // XML parts may be UTF-16 (ECMA-376 Part 2, 8.1.4); quick-xml reads
    // UTF-8, so a UTF-16 part (it must start with a BOM) is transcoded.
    let utf16 = match raw.fill_buf() {
        Ok(b) if b.starts_with(&[0xFF, 0xFE]) => Some(encoding_rs::UTF_16LE),
        Ok(b) if b.starts_with(&[0xFE, 0xFF]) => Some(encoding_rs::UTF_16BE),
        _ => None,
    };
    let source: Box<dyn BufRead + '_> = match utf16 {
        Some(enc) => Box::new(BufReader::with_capacity(
            64 * 1024,
            encoding_rs_io::DecodeReaderBytesBuilder::new()
                .encoding(Some(enc))
                .build(raw),
        )),
        None => Box::new(raw),
    };
    let mut x = XmlIn {
        r: Reader::from_reader(source),
        buf: Vec::with_capacity(4096),
        depth: 0,
        max_depth: lim.max_depth,
        budget,
        part: name.trim_start_matches('/').to_string(),
        elements: 0,
    };
    f(&mut x).map(Some)
}

/// `with_part` for the part that holds the content (document.xml,
/// workbook.xml, content.xml): one with no element at all (zero bytes, a
/// lone declaration) is damaged, not an empty document.
fn with_main_part<T>(
    zip: &mut Zip<'_>,
    name: &str,
    budget: &Budget,
    lim: &Limits,
    f: impl FnOnce(&mut XmlIn<'_>) -> Result<T, OfficeError>,
) -> Result<Option<T>, OfficeError> {
    with_part(zip, name, budget, lim, |x| {
        let out = f(x)?;
        if x.elements == 0 {
            return Err(fail(
                "malformed",
                format!("{}: the part is empty (no XML content)", x.part),
            ));
        }
        Ok(out)
    })
}

/// Raw bytes of a small entry (mimetype), at most `max` bytes.
fn small_entry(zip: &mut Zip<'_>, name: &str, max: u64) -> Result<Option<Vec<u8>>, OfficeError> {
    let Some(idx) = find_entry(zip, name) else {
        return Ok(None);
    };
    let file = zip.by_index(idx).map_err(|e| map_zip_err(e, name))?;
    let mut out = Vec::new();
    file.take(max)
        .read_to_end(&mut out)
        .map_err(|e| fail("malformed", format!("{name}: {e}")))?;
    Ok(Some(out))
}

// ═══════════════════════════════════════════════════════════
// XML helpers
// ═══════════════════════════════════════════════════════════

/// Attribute value by local name; borrowed unless it holds escapes.
fn attr_cow<'e>(e: &'e BytesStart<'_>, local: &str) -> Option<Cow<'e, str>> {
    let mut it = e.attributes();
    it.with_checks(false);
    for a in it.flatten() {
        if a.key.local_name().as_ref() == local {
            return a.normalized_value(XmlVersion::Implicit1_0).ok();
        }
    }
    None
}

fn attr(e: &BytesStart<'_>, local: &str) -> Option<String> {
    attr_cow(e, local).map(Cow::into_owned)
}

/// Attribute value by its full qualified name ("calcext:value-type"), for
/// the few places where two namespaces use the same local name.
fn attr_q(e: &BytesStart<'_>, qname: &str) -> Option<String> {
    let mut it = e.attributes();
    it.with_checks(false);
    for a in it.flatten() {
        if a.key.as_ref() == qname {
            return a
                .normalized_value(XmlVersion::Implicit1_0)
                .ok()
                .map(Cow::into_owned);
        }
    }
    None
}

/// Local name when the element is in the `prefix` namespace by its usual
/// prefix (or unprefixed). DrawingML's a:p / a:t must not read as w:p / w:t.
fn local_if<'n>(qname: &'n str, prefix: &str) -> Option<&'n str> {
    match qname.split_once(':') {
        Some((p, l)) if p == prefix => Some(l),
        Some(_) => None,
        None => Some(qname),
    }
}

/// WordprocessingML namespaces (transitional and strict).
const W_NAMESPACES: [&str; 2] = [
    "http://schemas.openxmlformats.org/wordprocessingml/2006/main",
    "http://purl.oclc.org/ooxml/wordprocessingml/main",
];

/// The prefix the root element binds to WordprocessingML: "w" as Word
/// writes it, "ns0" from ElementTree, "" for a default namespace. Falls
/// back to "w" when the root declares neither.
fn w_prefix(root: &BytesStart<'_>) -> String {
    let mut it = root.attributes();
    it.with_checks(false);
    for a in it.flatten() {
        let key: &str = a.key.as_ref();
        let ns = a.normalized_value(XmlVersion::Implicit1_0);
        let is_w = ns
            .as_deref()
            .is_ok_and(|v| W_NAMESPACES.contains(&v.trim()));
        if !is_w {
            continue;
        }
        if key == "xmlns" {
            return String::new();
        }
        if let Some(p) = key.strip_prefix("xmlns:") {
            return p.to_string();
        }
    }
    "w".to_string()
}

fn split_local(qname: &str) -> &str {
    qname.rsplit_once(':').map_or(qname, |(_, l)| l)
}

/// Append the character data of a text-like event. Returns false for other
/// events.
fn push_text(ev: &Event<'_>, out: &mut String) -> bool {
    match ev {
        Event::Text(t) => out.push_str(&t.xml10_content()),
        Event::CData(c) => out.push_str(&c.xml10_content()),
        Event::GeneralRef(r) => match r.resolve_char_ref() {
            Ok(Some(ch)) => out.push(ch),
            Ok(None) => match resolve_predefined_entity(r) {
                Some(s) => out.push_str(s),
                None => {
                    // Undeclared entity: keep it visible rather than drop it.
                    out.push('&');
                    out.push_str(r);
                    out.push(';');
                }
            },
            Err(_) => out.push('\u{FFFD}'),
        },
        _ => return false,
    }
    true
}

/// Resolve a relationship target against the directory of its source part.
fn resolve_target(base_dir: &str, target: &str) -> String {
    let joined = if let Some(abs) = target.strip_prefix('/') {
        abs.to_string()
    } else if base_dir.is_empty() {
        target.to_string()
    } else {
        format!("{base_dir}/{target}")
    };
    let mut parts: Vec<&str> = Vec::new();
    for seg in joined.split('/') {
        match seg {
            "" | "." => {}
            ".." => {
                parts.pop();
            }
            s => parts.push(s),
        }
    }
    parts.join("/")
}

fn dir_of(path: &str) -> &str {
    path.rsplit_once('/').map_or("", |(d, _)| d)
}

struct Rel {
    id: String,
    kind: String,
    target: String,
}

/// Internal relationships of one part. Each points at a part of the
/// package, so more than four per allowed zip entry is refused.
fn parse_rels(x: &mut XmlIn<'_>, lim: &Limits) -> Result<Vec<Rel>, OfficeError> {
    let max = lim.max_entries.saturating_mul(4);
    let mut rels = Vec::new();
    loop {
        let (ev, _) = x.next()?;
        match ev {
            Event::Start(e) | Event::Empty(e) => {
                if e.local_name().as_ref() == "Relationship" {
                    if attr(&e, "TargetMode").is_some_and(|m| m.eq_ignore_ascii_case("External")) {
                        continue;
                    }
                    if rels.len() >= max {
                        return Err(too_large(format!(
                            "{}: more than {max} relationships; too large to compare",
                            x.part
                        )));
                    }
                    rels.push(Rel {
                        id: attr(&e, "Id").unwrap_or_default(),
                        kind: attr(&e, "Type").unwrap_or_default(),
                        target: attr(&e, "Target").unwrap_or_default(),
                    });
                }
            }
            Event::Eof => break,
            _ => {}
        }
    }
    Ok(rels)
}

fn rels_path(part: &str) -> String {
    let (dir, file) = part.rsplit_once('/').unwrap_or(("", part));
    if dir.is_empty() {
        format!("_rels/{file}.rels")
    } else {
        format!("{dir}/_rels/{file}.rels")
    }
}

// ═══════════════════════════════════════════════════════════
// Detection + parse entry point
// ═══════════════════════════════════════════════════════════

fn parse(data: &[u8], lim: &Limits) -> Result<Parsed, OfficeError> {
    let mut zip = open_zip(data, lim)?;
    let budget = Budget::new(lim.max_total).with_text(lim.max_text);

    if let Some(mime) = small_entry(&mut zip, "mimetype", 256)? {
        let mime = String::from_utf8_lossy(&mime);
        let mime = mime.trim();
        if mime.starts_with("application/vnd.oasis.opendocument.spreadsheet") {
            return parse_ods(&mut zip, &budget, lim).map(Parsed::Book);
        }
        if mime.starts_with("application/vnd.oasis.opendocument.text") {
            return parse_odt(&mut zip, &budget, lim).map(Parsed::Doc);
        }
        if mime.starts_with("application/vnd.oasis.opendocument") {
            return Err(fail(
                "unsupported",
                "only OpenDocument spreadsheets (.ods) and text documents (.odt) can be compared",
            ));
        }
    }
    if find_entry(&zip, "META-INF/manifest.xml").is_some()
        && find_entry(&zip, "content.xml").is_some()
    {
        // An ODF file without a usable mimetype entry: decide by content.
        return Err(fail(
            "unsupported",
            "an OpenDocument file without a recognised type",
        ));
    }

    // OOXML: the main part comes from the package relationships.
    let mut main: Option<String> = None;
    if let Some(rels) = with_part(&mut zip, "_rels/.rels", &budget, lim, |x| {
        parse_rels(x, lim)
    })? {
        main = rels
            .iter()
            .find(|r| r.kind.ends_with("/officeDocument"))
            .map(|r| resolve_target("", &r.target));
    }
    let main = match main {
        Some(m) if find_entry(&zip, &m).is_some() => m,
        _ => {
            if find_entry(&zip, "xl/workbook.xml").is_some() {
                "xl/workbook.xml".to_string()
            } else if find_entry(&zip, "word/document.xml").is_some() {
                "word/document.xml".to_string()
            } else if find_entry(&zip, "ppt/presentation.xml").is_some() {
                return Err(fail(
                    "unsupported",
                    "PowerPoint files cannot be compared; Word and Excel files can",
                ));
            } else {
                return Err(fail("not_office", "not a Word, Excel or OpenDocument file"));
            }
        }
    };
    let lower = main.to_ascii_lowercase();
    if lower.ends_with(".bin") {
        return Err(fail(
            "unsupported",
            "binary Excel workbooks (.xlsb) cannot be compared; save as .xlsx",
        ));
    }
    if lower.contains("workbook") || lower.starts_with("xl/") {
        parse_xlsx(&mut zip, &main, &budget, lim).map(Parsed::Book)
    } else if lower.contains("presentation") || lower.starts_with("ppt/") {
        Err(fail(
            "unsupported",
            "PowerPoint files cannot be compared; Word and Excel files can",
        ))
    } else {
        parse_docx(&mut zip, &main, &budget, lim).map(Parsed::Doc)
    }
}

// ═══════════════════════════════════════════════════════════
// XLSX
// ═══════════════════════════════════════════════════════════

fn parse_xlsx(
    zip: &mut Zip<'_>,
    main: &str,
    budget: &Budget,
    lim: &Limits,
) -> Result<Workbook, OfficeError> {
    // Workbook: sheet names and relationship ids, in tab order.
    let listed = with_main_part(zip, main, budget, lim, |x| {
        let mut out: Vec<(String, String)> = Vec::new();
        loop {
            let (ev, _) = x.next()?;
            match ev {
                Event::Start(e) | Event::Empty(e) if e.local_name().as_ref() == "sheet" => {
                    if out.len() >= lim.max_sheets {
                        return Err(too_many_sheets(lim));
                    }
                    out.push((
                        attr(&e, "name").unwrap_or_default(),
                        attr(&e, "id").unwrap_or_default(),
                    ));
                }
                Event::Eof => break,
                _ => {}
            }
        }
        Ok(out)
    })?
    .ok_or_else(|| fail("malformed", "the workbook part is missing"))?;

    let base = dir_of(main).to_string();
    let rels =
        with_part(zip, &rels_path(main), budget, lim, |x| parse_rels(x, lim))?.unwrap_or_default();
    let by_id: HashMap<&str, &Rel> = rels.iter().map(|r| (r.id.as_str(), r)).collect();

    let sst_path = rels
        .iter()
        .find(|r| r.kind.ends_with("/sharedStrings"))
        .map(|r| resolve_target(&base, &r.target))
        .unwrap_or_else(|| resolve_target(&base, "sharedStrings.xml"));
    let sst = with_part(zip, &sst_path, budget, lim, parse_sst)?.unwrap_or_default();

    let mut count = 0usize;
    let mut sheets = Vec::with_capacity(listed.len());
    for (i, (name, rid)) in listed.into_iter().enumerate() {
        let path = match by_id.get(rid.as_str()) {
            Some(r) => resolve_target(&base, &r.target),
            None => resolve_target(&base, &format!("worksheets/sheet{}.xml", i + 1)),
        };
        let mut sheet = Sheet::new(name);
        with_part(zip, &path, budget, lim, |x| {
            parse_xlsx_sheet(x, &mut sheet, &sst, &mut count, lim)
        })?;
        sheet.finish();
        sheets.push(sheet);
    }
    Ok(Workbook {
        format: Format::Xlsx,
        sheets,
        sst,
    })
}

fn parse_sst(x: &mut XmlIn<'_>) -> Result<SharedStrings, OfficeError> {
    let mut sst = SharedStrings::default();
    let mut in_si = false;
    let mut start = 0usize;
    let mut in_t = false;
    let mut rph = 0usize;
    loop {
        let (ev, _) = x.next()?;
        match ev {
            Event::Start(e) => match e.local_name().as_ref() {
                "si" => {
                    in_si = true;
                    start = sst.text.len();
                }
                "t" if in_si && rph == 0 => in_t = true,
                "rPh" if in_si => rph += 1,
                _ => {}
            },
            Event::Empty(e) if e.local_name().as_ref() == "si" => {
                let o = u32::try_from(sst.text.len()).map_err(|_| too_large("shared strings"))?;
                sst.spans.push((o, 0));
            }
            Event::End(e) => match e.local_name().as_ref() {
                "si" => {
                    in_si = false;
                    in_t = false;
                    rph = 0;
                    if let Cow::Owned(d) = decode_xstring(&sst.text[start..]) {
                        sst.text.truncate(start);
                        sst.text.push_str(&d);
                    }
                    let o = u32::try_from(start).map_err(|_| too_large("shared strings"))?;
                    let l = u32::try_from(sst.text.len() - start)
                        .map_err(|_| too_large("shared strings"))?;
                    sst.spans.push((o, l));
                }
                "t" => in_t = false,
                "rPh" => rph = rph.saturating_sub(1),
                _ => {}
            },
            Event::Eof => break,
            ref other => {
                if in_t {
                    push_text(other, &mut sst.text);
                }
            }
        }
    }
    Ok(sst)
}

fn hex4(b: &[u8]) -> Option<u32> {
    if b.len() != 4 || !b.iter().all(u8::is_ascii_hexdigit) {
        return None;
    }
    u32::from_str_radix(std::str::from_utf8(b).ok()?, 16).ok()
}

/// Decode the `_xHHHH_` escapes Excel writes in strings and formulas
/// (ECMA-376 ST_Xstring): control characters such as `_x000D_`, and a
/// literal "_xHHHH_" written as "_x005F_xHHHH_". Anything else is kept.
pub(crate) fn decode_xstring(s: &str) -> Cow<'_, str> {
    if !s.contains("_x") {
        return Cow::Borrowed(s);
    }
    let b = s.as_bytes();
    let mut out = String::with_capacity(s.len());
    let (mut i, mut last) = (0usize, 0usize);
    while i + 7 <= b.len() {
        if b[i] == b'_' && b[i + 1] == b'x' && b[i + 6] == b'_' {
            if let Some(cp) = hex4(&b[i + 2..i + 6]) {
                let low = if (0xD800..0xDC00).contains(&cp)
                    && i + 14 <= b.len()
                    && b[i + 7] == b'_'
                    && b[i + 8] == b'x'
                    && b[i + 13] == b'_'
                {
                    hex4(&b[i + 9..i + 13]).filter(|l| (0xDC00..0xE000).contains(l))
                } else {
                    None
                };
                let decoded = match low {
                    Some(l) => char::from_u32(0x10000 + ((cp - 0xD800) << 10) + (l - 0xDC00))
                        .map(|c| (c, 14)),
                    None => char::from_u32(cp).map(|c| (c, 7)),
                };
                if let Some((c, n)) = decoded {
                    out.push_str(&s[last..i]);
                    out.push(c);
                    i += n;
                    last = i;
                    continue;
                }
            }
        }
        i += 1;
    }
    out.push_str(&s[last..]);
    Cow::Owned(out)
}

/// "AB12" → (row 12, col 28). Columns A..XFD, rows 1..1048576.
pub(crate) fn parse_ref(s: &str) -> Option<(u32, u32)> {
    let b = s.as_bytes();
    let mut i = 0;
    let mut col: u32 = 0;
    while i < b.len() && b[i].is_ascii_alphabetic() {
        if i >= 3 {
            return None;
        }
        col = col * 26 + u32::from(b[i].to_ascii_uppercase() - b'A' + 1);
        i += 1;
    }
    if i == 0 || i == b.len() || col > 16_384 {
        return None;
    }
    let row: u32 = s[i..].parse().ok()?;
    if row == 0 || row > 1_048_576 || !b[i..].iter().all(u8::is_ascii_digit) {
        return None;
    }
    Some((row, col))
}

pub(crate) fn col_name(mut col: u32) -> String {
    let mut out = Vec::new();
    while col > 0 {
        let r = (col - 1) % 26;
        out.push(b'A' + r as u8);
        col = (col - 1) / 26;
    }
    out.reverse();
    String::from_utf8(out).unwrap_or_default()
}

pub(crate) fn cell_ref(row: u32, col: u32) -> String {
    format!("{}{}", col_name(col), row)
}

#[derive(Default)]
struct CellBuild {
    row: u32,
    col: u32,
    t: String,
    v: String,
    f: String,
    is_text: String,
    shared_si: Option<u32>,
}

fn parse_xlsx_sheet(
    x: &mut XmlIn<'_>,
    sheet: &mut Sheet,
    sst: &SharedStrings,
    count: &mut usize,
    lim: &Limits,
) -> Result<(), OfficeError> {
    let mut cur_row: u32 = 0;
    let mut col_cursor: u32 = 0;
    // One reusable builder: no per-cell allocation once its strings have grown.
    let mut cb = CellBuild::default();
    let mut active = false;
    let (mut in_v, mut in_f, mut in_is, mut in_t) = (false, false, false, false);
    let mut rph = 0usize;
    // Shared formulas: si → (row, col, formula text of the master cell).
    let mut masters: HashMap<u32, (u32, u32, String)> = HashMap::new();
    let budget = x.budget;

    loop {
        let (ev, _) = x.next()?;
        match ev {
            Event::Start(ref e) | Event::Empty(ref e) => {
                let empty = matches!(ev, Event::Empty(_));
                match e.local_name().as_ref() {
                    "row" => {
                        cur_row = attr(e, "r")
                            .and_then(|r| r.trim().parse().ok())
                            .unwrap_or(cur_row.saturating_add(1));
                        col_cursor = 0;
                    }
                    "c" => {
                        let (row, col) = match attr_cow(e, "r").as_deref().and_then(parse_ref) {
                            Some(rc) => rc,
                            None => (cur_row.max(1), col_cursor.saturating_add(1)),
                        };
                        col_cursor = col;
                        if !empty {
                            cb.clear();
                            cb.row = row;
                            cb.col = col;
                            if let Some(t) = attr_cow(e, "t") {
                                cb.t.push_str(&t);
                            }
                            active = true;
                        }
                    }
                    "v" if !empty => in_v = active,
                    "f" if active => {
                        if attr_cow(e, "t").as_deref() == Some("shared") {
                            cb.shared_si = attr_cow(e, "si").and_then(|s| s.trim().parse().ok());
                        }
                        in_f = !empty;
                    }
                    "is" if !empty => in_is = active,
                    "rPh" if in_is && !empty => rph += 1,
                    "t" if in_is && rph == 0 && !empty => in_t = true,
                    _ => {}
                }
            }
            Event::End(e) => match e.local_name().as_ref() {
                "v" => in_v = false,
                "f" => in_f = false,
                "is" => in_is = false,
                "t" => in_t = false,
                "rPh" => rph = rph.saturating_sub(1),
                "c" => {
                    in_v = false;
                    in_f = false;
                    in_is = false;
                    in_t = false;
                    rph = 0;
                    if active {
                        active = false;
                        finish_xlsx_cell(&cb, sheet, sst, &mut masters, count, lim, budget)?;
                    }
                }
                _ => {}
            },
            Event::Eof => break,
            ref other => {
                if active {
                    if in_v {
                        push_text(other, &mut cb.v);
                    } else if in_f {
                        push_text(other, &mut cb.f);
                    } else if in_t {
                        push_text(other, &mut cb.is_text);
                    }
                }
            }
        }
    }
    Ok(())
}

impl CellBuild {
    fn clear(&mut self) {
        self.t.clear();
        self.v.clear();
        self.f.clear();
        self.is_text.clear();
        self.shared_si = None;
    }
}

fn finish_xlsx_cell(
    c: &CellBuild,
    sheet: &mut Sheet,
    sst: &SharedStrings,
    masters: &mut HashMap<u32, (u32, u32, String)>,
    count: &mut usize,
    lim: &Limits,
    budget: &Budget,
) -> Result<(), OfficeError> {
    let bool_text;
    let (is_text, v_text, f_text) = (
        decode_xstring(&c.is_text),
        decode_xstring(&c.v),
        decode_xstring(&c.f),
    );
    let val = match c.t.as_str() {
        "s" => match c.v.trim().parse::<u32>() {
            Ok(i) => Val::Shared(i),
            Err(_) => Val::Text(&c.v),
        },
        "b" => {
            bool_text = match c.v.trim() {
                "1" => "TRUE",
                "0" => "FALSE",
                other => other,
            };
            Val::Text(bool_text)
        }
        "inlineStr" => Val::Text(&is_text),
        "str" => Val::Text(&v_text),
        _ => Val::Text(&c.v),
    };
    let shifted;
    let formula: Option<&str> = if !f_text.is_empty() {
        if let Some(si) = c.shared_si {
            masters.insert(si, (c.row, c.col, f_text.to_string()));
        }
        Some(&f_text)
    } else if let Some((mr, mc, mf)) = c.shared_si.and_then(|si| masters.get(&si)) {
        shifted = shift_formula(
            mf,
            i64::from(c.row) - i64::from(*mr),
            i64::from(c.col) - i64::from(*mc),
        );
        Some(&shifted)
    } else {
        None
    };
    // An empty (or missing) shared string is an empty cell, as an empty
    // inline string is.
    let empty_val = match val {
        Val::Text(s) => s.is_empty(),
        Val::Shared(i) => sst.get(i).is_empty(),
    };
    if empty_val && formula.is_none() {
        return Ok(());
    }
    admit_cell(count, lim, budget, &val, formula)?;
    sheet.push(c.row, c.col, val, formula)
}

/// Rewrite the relative references of a shared formula for a cell `dr`
/// rows and `dc` columns away from the master cell, the way Excel does.
/// String literals, quoted sheet names, structured references and function
/// names are left alone; `$`-anchored parts do not move.
pub(crate) fn shift_formula(f: &str, dr: i64, dc: i64) -> String {
    if dr == 0 && dc == 0 {
        return f.to_string();
    }
    let b = f.as_bytes();
    let n = b.len();
    let mut out = String::with_capacity(n + 8);
    let mut i = 0;
    let is_tok = |c: u8| c.is_ascii_alphanumeric() || c == b'_' || c == b'.' || c == b'$';
    // Kind of the previous reference-like token when it ended right before
    // a ':' (so "A:C" and "1:3" ranges are recognised from either side).
    let mut prev_kind: Option<u8> = None;
    while i < n {
        let c = b[i];
        if c == b'"' || c == b'\'' {
            let q = c;
            let s = i;
            i += 1;
            while i < n {
                if b[i] == q {
                    if i + 1 < n && b[i + 1] == q {
                        i += 2;
                        continue;
                    }
                    i += 1;
                    break;
                }
                i += 1;
            }
            out.push_str(&f[s..i]);
            prev_kind = None;
            continue;
        }
        if c == b'[' {
            let s = i;
            let mut depth = 0usize;
            while i < n {
                if b[i] == b'[' {
                    depth += 1;
                } else if b[i] == b']' {
                    depth -= 1;
                    if depth == 0 {
                        i += 1;
                        break;
                    }
                }
                i += 1;
            }
            out.push_str(&f[s..i]);
            prev_kind = None;
            continue;
        }
        if is_tok(c) {
            let s = i;
            while i < n && is_tok(b[i]) {
                i += 1;
            }
            let tok = &f[s..i];
            let next = b.get(i).copied();
            let after_colon = s > 0 && b[s - 1] == b':';
            let shifted = if next == Some(b'(') || next == Some(b'!') {
                None
            } else if let Some(r) = shift_cell_token(tok, dr, dc) {
                Some(r)
            } else {
                // Whole-column / whole-row range halves.
                let kind = ref_only_kind(tok);
                let pair_next = next == Some(b':')
                    && kind.is_some()
                    && ref_only_kind(next_token(f, i + 1)) == kind;
                let pair_prev = after_colon && kind.is_some() && prev_kind == kind;
                if pair_next || pair_prev {
                    shift_line_token(tok, kind.unwrap_or(0), dr, dc)
                } else {
                    None
                }
            };
            prev_kind = if next == Some(b':') {
                ref_only_kind(tok)
            } else {
                None
            };
            match shifted {
                Some(t) => out.push_str(&t),
                None => out.push_str(tok),
            }
            continue;
        }
        // Copy one character (may be multi-byte).
        let ch_len = f[i..].chars().next().map_or(1, char::len_utf8);
        out.push_str(&f[i..i + ch_len]);
        if c != b':' {
            prev_kind = None;
        }
        i += ch_len;
    }
    out
}

fn next_token(f: &str, from: usize) -> &str {
    let b = f.as_bytes();
    let mut j = from;
    while j < b.len() && (b[j].is_ascii_alphanumeric() || b[j] == b'$') {
        j += 1;
    }
    f.get(from..j).unwrap_or("")
}

/// b'c' for "$?LETTERS" (a column), b'r' for "$?DIGITS" (a row).
fn ref_only_kind(tok: &str) -> Option<u8> {
    let body = tok.strip_prefix('$').unwrap_or(tok);
    if body.is_empty() {
        return None;
    }
    if body.len() <= 3 && body.bytes().all(|c| c.is_ascii_alphabetic()) {
        return Some(b'c');
    }
    if body.bytes().all(|c| c.is_ascii_digit()) {
        return Some(b'r');
    }
    None
}

fn shift_line_token(tok: &str, kind: u8, dr: i64, dc: i64) -> Option<String> {
    let (abs, body) = match tok.strip_prefix('$') {
        Some(b) => (true, b),
        None => (false, tok),
    };
    if abs {
        return Some(tok.to_string());
    }
    if kind == b'c' {
        let (_, col) = parse_ref(&format!("{body}1"))?;
        let nc = i64::from(col) + dc;
        if !(1..=16_384).contains(&nc) {
            return Some("#REF!".into());
        }
        Some(col_name(nc as u32))
    } else {
        let row: i64 = body.parse().ok()?;
        let nr = row + dr;
        if !(1..=1_048_576).contains(&nr) {
            return Some("#REF!".into());
        }
        Some(nr.to_string())
    }
}

fn shift_cell_token(tok: &str, dr: i64, dc: i64) -> Option<String> {
    let b = tok.as_bytes();
    let mut i = 0;
    let col_abs = b.first() == Some(&b'$');
    if col_abs {
        i += 1;
    }
    let cs = i;
    while i < b.len() && b[i].is_ascii_alphabetic() {
        i += 1;
    }
    let letters = &tok[cs..i];
    if letters.is_empty() || letters.len() > 3 {
        return None;
    }
    let row_abs = b.get(i) == Some(&b'$');
    if row_abs {
        i += 1;
    }
    let digits = &tok[i..];
    if digits.is_empty() || !digits.bytes().all(|c| c.is_ascii_digit()) {
        return None;
    }
    let (row, col) = parse_ref(&format!("{letters}{digits}"))?;
    let nc = if col_abs {
        i64::from(col)
    } else {
        i64::from(col) + dc
    };
    let nr = if row_abs {
        i64::from(row)
    } else {
        i64::from(row) + dr
    };
    if !(1..=16_384).contains(&nc) || !(1..=1_048_576).contains(&nr) {
        return Some("#REF!".into());
    }
    Some(format!(
        "{}{}{}{}",
        if col_abs { "$" } else { "" },
        col_name(nc as u32),
        if row_abs { "$" } else { "" },
        nr
    ))
}

// ═══════════════════════════════════════════════════════════
// DOCX
// ═══════════════════════════════════════════════════════════

/// What one paragraph style sets itself, before inheritance.
#[derive(Default)]
struct StyleDef {
    based_on: Option<String>,
    /// Built-in "heading N" (the English name stays in localised Word).
    by_name: Option<u8>,
    /// Outline level: Some(None) is level 9, explicitly body text.
    outline: Option<Option<u8>>,
    /// Numbering: Some(false) is numId 0, numbering explicitly removed.
    numbered: Option<bool>,
}

/// Paragraph styles from word/styles.xml, resolved through w:basedOn:
/// styleId → heading level, and the styles that number their paragraphs
/// ("List Bullet").
#[derive(Default)]
struct DocxStyles {
    heading: HashMap<String, u8>,
    list: HashMap<String, bool>,
}

impl DocxStyles {
    fn resolve(defs: HashMap<String, StyleDef>) -> Self {
        let mut out = DocxStyles::default();
        for id in defs.keys() {
            let mut heading = None;
            let mut list = None;
            let mut cur = Some(id);
            // Bounded walk: Word stops at a cycle too.
            for _ in 0..16 {
                let Some(d) = cur.and_then(|c| defs.get(c)) else {
                    break;
                };
                if heading.is_none() {
                    heading = d.outline.or(d.by_name.map(Some));
                }
                if list.is_none() {
                    list = d.numbered;
                }
                if heading.is_some() && list.is_some() {
                    break;
                }
                cur = d.based_on.as_ref();
            }
            if let Some(Some(l)) = heading {
                out.heading.insert(id.clone(), l);
            }
            if list == Some(true) {
                out.list.insert(id.clone(), true);
            }
        }
        out
    }
}

fn parse_docx_styles(x: &mut XmlIn<'_>) -> Result<DocxStyles, OfficeError> {
    let mut defs: HashMap<String, StyleDef> = HashMap::new();
    let mut seen = 0usize;
    let mut cur: Option<(String, StyleDef)> = None;
    let mut wp: Option<String> = None;
    loop {
        let (ev, _) = x.next()?;
        match ev {
            Event::Start(ref e) | Event::Empty(ref e) => {
                let w = wp.get_or_insert_with(|| w_prefix(e));
                let qn = e.name();
                let Some(n) = local_if(qn.as_ref(), w) else {
                    continue;
                };
                if n == "style" {
                    if matches!(ev, Event::Start(_)) {
                        seen += 1;
                        if seen > MAX_STYLES {
                            return Err(too_many_styles());
                        }
                        let id = attr(e, "styleId").unwrap_or_default();
                        cur = Some((id, StyleDef::default()));
                    }
                    continue;
                }
                let Some((_, d)) = cur.as_mut() else {
                    continue;
                };
                match n {
                    "name" => d.by_name = heading_from_name(&attr(e, "val").unwrap_or_default()),
                    "basedOn" => d.based_on = attr(e, "val"),
                    "outlineLvl" => d.outline = outline_setting(e).or(d.outline),
                    "numPr" => d.numbered = d.numbered.or(Some(true)),
                    "numId" => d.numbered = Some(!num_id_is_zero(e)),
                    _ => {}
                }
            }
            Event::End(ref e) => {
                if local_if(e.name().as_ref(), wp.as_deref().unwrap_or("w")) == Some("style") {
                    if let Some((id, d)) = cur.take() {
                        defs.insert(id, d);
                    }
                }
            }
            Event::Eof => break,
            _ => {}
        }
    }
    Ok(DocxStyles::resolve(defs))
}

/// `<w:numId w:val="0"/>`: numbering removed (from the style, say).
fn num_id_is_zero(e: &BytesStart<'_>) -> bool {
    attr(e, "val").is_some_and(|v| v.trim() == "0")
}

fn heading_from_name(name: &str) -> Option<u8> {
    let l = name.trim().to_ascii_lowercase();
    if l == "title" {
        return Some(1);
    }
    let rest = l.strip_prefix("heading")?.trim();
    match rest.parse::<u8>() {
        Ok(n) if (1..=9).contains(&n) => Some(n),
        _ => None,
    }
}

/// `<w:outlineLvl>` as a setting: Some(Some(level)) for 0..8, Some(None)
/// for 9 and above (body text), None when the value is unreadable.
fn outline_setting(e: &BytesStart<'_>) -> Option<Option<u8>> {
    let n = attr(e, "val")?.trim().parse::<u8>().ok()?;
    Some((n < 9).then_some(n + 1))
}

#[derive(Default)]
struct Para {
    text: String,
    heading: Option<u8>,
    list: bool,
    /// ODF whitespace collapsing: last pushed char was a collapsed space.
    last_space: bool,
    /// A nested paragraph (text box) was just appended: separate what follows.
    need_space: bool,
}

impl Para {
    /// After a text box's words, one space before `next` unless either
    /// side already has white space there.
    fn sep_before(&mut self, next: &str) {
        if self.need_space {
            self.need_space = false;
            if !self.text.is_empty()
                && !self.text.ends_with(char::is_whitespace)
                && !next.starts_with(char::is_whitespace)
            {
                self.text.push(' ');
                self.last_space = true;
            }
        }
    }
}

impl Para {
    fn kind(&self) -> ItemKind {
        match self.heading {
            Some(l) => ItemKind::Heading(l),
            None if self.list => ItemKind::ListItem,
            None => ItemKind::Para,
        }
    }
}

/// One open table: the row text so far (cells joined with " | " as they
/// end, so an empty cell costs three bytes, not a String) and the cell
/// being read.
#[derive(Default)]
struct TableState {
    row: String,
    cells: usize,
    /// Some cell of the row has text.
    any_text: bool,
    cell: String,
}

/// Shared paragraph / table-row assembly for DOCX and ODT.
struct DocBuilder<'l> {
    items: Vec<Item>,
    paras: Vec<Para>,
    tables: Vec<TableState>,
    lim: &'l Limits,
    /// ODF text: white space collapses (Para::last_space is tracked).
    odf: bool,
}

impl<'l> DocBuilder<'l> {
    fn new(lim: &'l Limits) -> Self {
        DocBuilder {
            items: Vec::new(),
            paras: Vec::new(),
            tables: Vec::new(),
            lim,
            odf: false,
        }
    }

    fn emit(&mut self, kind: ItemKind, text: String) -> Result<(), OfficeError> {
        if self.items.len() >= self.lim.max_items {
            return Err(too_large(format!(
                "more than {} paragraphs; too large to compare",
                self.lim.max_items
            )));
        }
        self.items.push(Item { kind, text });
        Ok(())
    }

    fn end_para(&mut self) -> Result<(), OfficeError> {
        let Some(mut p) = self.paras.pop() else {
            return Ok(());
        };
        if p.last_space && p.text.ends_with(' ') {
            p.text.pop();
        }
        if let Some(parent) = self.paras.last_mut() {
            // A text box inside a paragraph: keep its words with the paragraph.
            if !p.text.trim().is_empty() {
                parent.need_space = true;
                parent.sep_before(&p.text);
                parent.text.push_str(&p.text);
                parent.last_space = self.odf && p.text.ends_with(' ');
                parent.need_space = true;
            }
        } else if let Some(t) = self.tables.last_mut() {
            // Blank paragraphs are left out in cells as in the body (Word
            // ends a cell that holds a nested table with an empty one).
            if !p.text.trim().is_empty() {
                if !t.cell.is_empty() {
                    t.cell.push('\n');
                }
                t.cell.push_str(&p.text);
            }
        } else if !p.text.trim().is_empty() {
            let kind = p.kind();
            self.emit(kind, p.text)?;
        }
        Ok(())
    }

    fn start_row(&mut self) {
        if let Some(t) = self.tables.last_mut() {
            t.row.clear();
            t.cells = 0;
            t.any_text = false;
            t.cell.clear();
        }
    }

    fn start_cell(&mut self) {
        if let Some(t) = self.tables.last_mut() {
            t.cell.clear();
        }
    }

    fn end_cell(&mut self) {
        if let Some(t) = self.tables.last_mut() {
            if t.cells > 0 {
                t.row.push_str(" | ");
            }
            t.cells += 1;
            t.any_text |= !t.cell.trim().is_empty();
            // Paragraphs inside a cell read as " / ".
            for (i, part) in t.cell.split('\n').enumerate() {
                if i > 0 {
                    t.row.push_str(" / ");
                }
                t.row.push_str(part);
            }
            t.cell.clear();
        }
    }

    fn end_row(&mut self) -> Result<(), OfficeError> {
        let n = self.tables.len();
        if n == 0 {
            return Ok(());
        }
        let t = &mut self.tables[n - 1];
        let row = std::mem::take(&mut t.row);
        let any_text = t.any_text;
        t.cells = 0;
        t.any_text = false;
        if !any_text {
            return Ok(());
        }
        if n == 1 {
            if let Some(p) = self.paras.last_mut() {
                // A table inside a text box: part of that paragraph.
                p.text.push(' ');
                p.text.push_str(&row);
                Ok(())
            } else {
                self.emit(ItemKind::Row, row)
            }
        } else {
            let parent = &mut self.tables[n - 2];
            if !parent.cell.is_empty() {
                parent.cell.push('\n');
            }
            parent.cell.push_str(&row);
            Ok(())
        }
    }

    fn text(&mut self) -> Option<&mut String> {
        self.paras.last_mut().map(|p| &mut p.text)
    }
}

fn parse_docx(
    zip: &mut Zip<'_>,
    main: &str,
    budget: &Budget,
    lim: &Limits,
) -> Result<Document, OfficeError> {
    let base = dir_of(main).to_string();
    let rels =
        with_part(zip, &rels_path(main), budget, lim, |x| parse_rels(x, lim))?.unwrap_or_default();
    let styles_path = rels
        .iter()
        .find(|r| r.kind.ends_with("/styles"))
        .map(|r| resolve_target(&base, &r.target))
        .unwrap_or_else(|| resolve_target(&base, "styles.xml"));
    let styles = with_part(zip, &styles_path, budget, lim, parse_docx_styles)?.unwrap_or_default();

    let items = with_main_part(zip, main, budget, lim, |x| parse_docx_body(x, &styles, lim))?
        .ok_or_else(|| fail("malformed", "the document part is missing"))?;
    Ok(Document {
        format: Format::Docx,
        items,
    })
}

fn parse_docx_body(
    x: &mut XmlIn<'_>,
    styles: &DocxStyles,
    lim: &Limits,
) -> Result<Vec<Item>, OfficeError> {
    let mut b = DocBuilder::new(lim);
    let mut in_t = false;
    let mut run_depth = 0usize;
    // Runs never span paragraphs: a text box's paragraphs (inside a run of
    // the anchor paragraph) start with no open run of their own.
    let mut outer_runs: Vec<usize> = Vec::new();
    let mut skip: Option<usize> = None;
    let mut wp: Option<String> = None;
    loop {
        let (ev, d) = x.next()?;
        if let Some(sd) = skip {
            if matches!(ev, Event::End(_)) && d == sd {
                skip = None;
            }
            if matches!(ev, Event::Eof) {
                break;
            }
            continue;
        }
        match ev {
            Event::Start(ref e) | Event::Empty(ref e) => {
                let empty = matches!(ev, Event::Empty(_));
                let w = wp.get_or_insert_with(|| w_prefix(e));
                let qn = e.name();
                let qn = qn.as_ref();
                // Alternate-content fallbacks repeat the Choice; deleted and
                // moved-away text is not in the document any more.
                if split_local(qn) == "Fallback" {
                    if !empty {
                        skip = Some(d);
                    }
                    continue;
                }
                let Some(n) = local_if(qn, w) else {
                    continue;
                };
                match n {
                    // Tracked deletions, and the previous properties kept by
                    // tracked formatting changes (w:pPrChange and friends).
                    "del" | "moveFrom" | "pPrChange" | "rPrChange" | "sectPrChange"
                    | "tblPrChange" | "tblPrExChange" | "tblGridChange" | "trPrChange"
                    | "tcPrChange"
                        if !empty =>
                    {
                        skip = Some(d)
                    }
                    "p" if !empty => {
                        outer_runs.push(run_depth);
                        run_depth = 0;
                        b.paras.push(Para::default());
                    }
                    "r" if !empty => run_depth += 1,
                    "t" if !empty && run_depth > 0 => in_t = true,
                    "tab" | "ptab" if run_depth > 0 => {
                        if let Some(t) = b.text() {
                            t.push('\t');
                        }
                    }
                    "br" | "cr" if run_depth > 0 => {
                        if let Some(t) = b.text() {
                            t.push('\n');
                        }
                    }
                    "noBreakHyphen" if run_depth > 0 => {
                        if let Some(t) = b.text() {
                            t.push('-');
                        }
                    }
                    "pStyle" => {
                        if let (Some(p), Some(v)) = (b.paras.last_mut(), attr(e, "val")) {
                            if let Some(&l) = styles.heading.get(&v) {
                                p.heading = p.heading.or(Some(l));
                            }
                            p.list |= styles.list.contains_key(&v);
                        }
                    }
                    // Direct formatting wins over the style; level 9 is body text.
                    "outlineLvl" => {
                        if let (Some(p), Some(l)) = (b.paras.last_mut(), outline_setting(e)) {
                            p.heading = l;
                        }
                    }
                    "numPr" => {
                        if let Some(p) = b.paras.last_mut() {
                            p.list = true;
                        }
                    }
                    "numId" if num_id_is_zero(e) => {
                        if let Some(p) = b.paras.last_mut() {
                            p.list = false;
                        }
                    }
                    "tbl" if !empty => b.tables.push(TableState::default()),
                    "tr" if !empty => b.start_row(),
                    "tc" => {
                        b.start_cell();
                        if empty {
                            b.end_cell();
                        }
                    }
                    _ => {}
                }
            }
            Event::End(ref e) => {
                let qn = e.name();
                let Some(n) = local_if(qn.as_ref(), wp.as_deref().unwrap_or("w")) else {
                    continue;
                };
                match n {
                    "t" => in_t = false,
                    "r" => run_depth = run_depth.saturating_sub(1),
                    "p" => {
                        in_t = false;
                        run_depth = outer_runs.pop().unwrap_or(0);
                        b.end_para()?;
                    }
                    "tc" => b.end_cell(),
                    "tr" => b.end_row()?,
                    "tbl" => {
                        b.tables.pop();
                    }
                    _ => {}
                }
            }
            Event::Eof => break,
            ref other => {
                if in_t {
                    if let Some(p) = b.paras.last_mut() {
                        if p.need_space {
                            let mut t = String::new();
                            push_text(other, &mut t);
                            p.sep_before(&t);
                            p.text.push_str(&t);
                            p.last_space = false;
                        } else {
                            push_text(other, &mut p.text);
                        }
                    }
                }
            }
        }
    }
    Ok(b.items)
}

// ═══════════════════════════════════════════════════════════
// OpenDocument (ODT / ODS)
// ═══════════════════════════════════════════════════════════

fn check_odf_encryption(
    zip: &mut Zip<'_>,
    budget: &Budget,
    lim: &Limits,
) -> Result<(), OfficeError> {
    let encrypted = with_part(zip, "META-INF/manifest.xml", budget, lim, |x| loop {
        let (ev, _) = x.next()?;
        match ev {
            Event::Start(e) | Event::Empty(e) if e.local_name().as_ref() == "encryption-data" => {
                return Ok(true);
            }
            Event::Eof => return Ok(false),
            _ => {}
        }
    })?
    .unwrap_or(false);
    if encrypted {
        return Err(fail(
            "encrypted",
            "this file is password-protected; remove the password and save it again to compare",
        ));
    }
    Ok(())
}

/// ODF collapses runs of white space inside a paragraph into one space;
/// <text:s/>, <text:tab/> and <text:line-break/> are the literal forms.
fn push_odf_text(p: &mut Para, s: &str) {
    p.sep_before(s);
    for ch in s.chars() {
        if matches!(ch, ' ' | '\t' | '\n' | '\r') {
            if !p.text.is_empty() && !p.last_space {
                p.text.push(' ');
                p.last_space = true;
            }
        } else {
            p.text.push(ch);
            p.last_space = false;
        }
    }
}

/// Handle the inline ODF elements shared by ODT paragraphs and ODS cells.
fn odf_inline(
    p: &mut Para,
    name: &str,
    e: &BytesStart<'_>,
    budget: &Budget,
) -> Result<(), OfficeError> {
    match name {
        "s" => {
            let n = attr(e, "c")
                .and_then(|c| c.trim().parse::<usize>().ok())
                .unwrap_or(1)
                .min(1024);
            budget.charge_text(n)?;
            p.text.extend(std::iter::repeat_n(' ', n));
            p.last_space = false;
        }
        "tab" => {
            p.text.push('\t');
            p.last_space = false;
        }
        "line-break" => {
            p.text.push('\n');
            p.last_space = false;
        }
        _ => {}
    }
    Ok(())
}

/// Elements whose text is not part of the visible body: by local name, or
/// by qualified name where the local name is shared with visible content
/// (svg:title / svg:desc are a frame's alt text; text:title is a field).
fn odf_skipped(qname: &str) -> bool {
    matches!(qname, "svg:title" | "svg:desc")
        || matches!(
            split_local(qname),
            "annotation"
                | "note"
                | "tracked-changes"
                | "sequence-decls"
                | "variable-decls"
                | "binary-data"
        )
}

/// ODF paragraph styles: name → (parent, heading level of its own).
type OdfStyles = HashMap<String, (Option<String>, Option<u8>)>;

/// Record a <style:style> element (from styles.xml or the automatic styles
/// of content.xml). A heading style is one with a default outline level or
/// a "Heading N" name ("Heading_20_1" is how ODF spells "Heading 1").
fn record_odf_style(e: &BytesStart<'_>, styles: &mut OdfStyles) -> Result<(), OfficeError> {
    let Some(name) = attr(e, "name") else {
        return Ok(());
    };
    if styles.len() >= MAX_STYLES && !styles.contains_key(&name) {
        return Err(too_many_styles());
    }
    let level = attr(e, "default-outline-level")
        .and_then(|v| v.trim().parse::<u8>().ok())
        .filter(|l| (1..=9).contains(l))
        .or_else(|| heading_from_name(&name.replace("_20_", " ")))
        .or_else(|| attr(e, "display-name").and_then(|d| heading_from_name(&d)));
    styles.insert(name, (attr(e, "parent-style-name"), level));
    Ok(())
}

fn odf_style_level(styles: &OdfStyles, name: &str) -> Option<u8> {
    let mut cur = name;
    for _ in 0..16 {
        let (parent, level) = styles.get(cur)?;
        if level.is_some() {
            return *level;
        }
        cur = parent.as_deref()?;
    }
    None
}

fn parse_odt(zip: &mut Zip<'_>, budget: &Budget, lim: &Limits) -> Result<Document, OfficeError> {
    check_odf_encryption(zip, budget, lim)?;
    let mut styles: OdfStyles = with_part(zip, "styles.xml", budget, lim, |x| {
        let mut st = OdfStyles::new();
        loop {
            let (ev, _) = x.next()?;
            match ev {
                Event::Start(ref e) | Event::Empty(ref e)
                    if split_local(e.name().as_ref()) == "style" =>
                {
                    record_odf_style(e, &mut st)?;
                }
                Event::Eof => break,
                _ => {}
            }
        }
        Ok(st)
    })?
    .unwrap_or_default();
    let items = with_main_part(zip, "content.xml", budget, lim, |x| {
        let budget = x.budget;
        let mut b = DocBuilder::new(lim);
        b.odf = true;
        let mut list_depth = 0usize;
        let mut skip: Option<usize> = None;
        let mut in_body = false;
        loop {
            let (ev, d) = x.next()?;
            if let Some(sd) = skip {
                if matches!(ev, Event::End(_)) && d == sd {
                    skip = None;
                }
                if matches!(ev, Event::Eof) {
                    break;
                }
                continue;
            }
            match ev {
                Event::Start(ref e) | Event::Empty(ref e) => {
                    let empty = matches!(ev, Event::Empty(_));
                    let qn = e.name();
                    let n = split_local(qn.as_ref());
                    if n == "body" {
                        in_body = !empty;
                        continue;
                    }
                    if !in_body {
                        if n == "style" {
                            record_odf_style(e, &mut styles)?;
                        }
                        continue;
                    }
                    if odf_skipped(qn.as_ref()) {
                        if !empty {
                            skip = Some(d);
                        }
                        continue;
                    }
                    match n {
                        "p" | "h" if !empty => {
                            let mut p = Para::default();
                            if n == "h" {
                                let l = attr(e, "outline-level")
                                    .and_then(|v| v.trim().parse::<u8>().ok())
                                    .unwrap_or(1)
                                    .clamp(1, 9);
                                p.heading = Some(l);
                            } else {
                                p.heading = attr_cow(e, "style-name")
                                    .and_then(|st| odf_style_level(&styles, &st));
                                p.list = list_depth > 0;
                            }
                            b.paras.push(p);
                        }
                        "list-item" | "list-header" if !empty => list_depth += 1,
                        "table" if !empty => b.tables.push(TableState::default()),
                        "table-row" if !empty => b.start_row(),
                        "table-cell" | "covered-table-cell" => {
                            b.start_cell();
                            if empty {
                                b.end_cell();
                            }
                        }
                        other => {
                            if let Some(p) = b.paras.last_mut() {
                                odf_inline(p, other, e, budget)?;
                            }
                        }
                    }
                }
                Event::End(ref e) => match split_local(e.name().as_ref()) {
                    "body" => in_body = false,
                    "p" | "h" => b.end_para()?,
                    "list-item" | "list-header" => list_depth = list_depth.saturating_sub(1),
                    "table-cell" | "covered-table-cell" => b.end_cell(),
                    "table-row" => b.end_row()?,
                    "table" => {
                        b.tables.pop();
                    }
                    _ => {}
                },
                Event::Eof => break,
                ref other => {
                    if let Some(p) = b.paras.last_mut() {
                        let mut s = String::new();
                        if push_text(other, &mut s) {
                            push_odf_text(p, &s);
                        }
                    }
                }
            }
        }
        Ok(b.items)
    })?
    .ok_or_else(|| fail("malformed", "content.xml is missing"))?;
    Ok(Document {
        format: Format::Odt,
        items,
    })
}

/// One ended .ods cell with a value or a formula; `repeat` columns wide.
struct OdsCell {
    col: u64,
    repeat: u64,
    value: String,
    formula: Option<String>,
}

fn ods_formula(f: &str) -> String {
    // "of:=SUM([.A1:.A3])" / "msoxl:=..." → "SUM([.A1:.A3])"
    let f = f.trim();
    if let Some((ns, rest)) = f.split_once(":=") {
        if !ns.is_empty() && ns.bytes().all(|c| c.is_ascii_alphanumeric()) {
            return rest.to_string();
        }
    }
    f.strip_prefix('=').unwrap_or(f).to_string()
}

fn ods_repeat(e: &BytesStart<'_>, name: &str) -> u64 {
    attr(e, name)
        .and_then(|v| v.trim().parse::<u64>().ok())
        .unwrap_or(1)
        .max(1)
}

fn parse_ods(zip: &mut Zip<'_>, budget: &Budget, lim: &Limits) -> Result<Workbook, OfficeError> {
    check_odf_encryption(zip, budget, lim)?;
    let sheets = with_main_part(zip, "content.xml", budget, lim, |x| {
        let budget = x.budget;
        let mut sheets: Vec<Sheet> = Vec::new();
        let mut cur: Option<Sheet> = None;
        let mut table_depth = 0usize; // > 1: a table nested in a cell, ignored
        let mut row: u64 = 0;
        let mut col: u64 = 0;
        let mut row_repeat: u64 = 1;
        // The open cell: its attributes, and its text with paragraphs
        // joined by "\n" as they end (count kept for the separator).
        let mut cell: Option<(BytesStartAttrs, String, usize)> = None;
        let mut para: Option<Para> = None;
        let mut skip: Option<usize> = None;
        let mut count = 0usize;
        loop {
            let (ev, d) = x.next()?;
            if let Some(sd) = skip {
                if matches!(ev, Event::End(_)) && d == sd {
                    skip = None;
                }
                if matches!(ev, Event::Eof) {
                    break;
                }
                continue;
            }
            match ev {
                Event::Start(ref e) | Event::Empty(ref e) => {
                    let empty = matches!(ev, Event::Empty(_));
                    let qn = e.name();
                    let n = split_local(qn.as_ref());
                    if odf_skipped(qn.as_ref()) {
                        if !empty {
                            skip = Some(d);
                        }
                        continue;
                    }
                    match n {
                        "table" if !empty => {
                            table_depth += 1;
                            if table_depth == 1 {
                                if sheets.len() >= lim.max_sheets {
                                    return Err(too_many_sheets(lim));
                                }
                                cur = Some(Sheet::new(attr(e, "name").unwrap_or_default()));
                                row = 0;
                            } else {
                                skip = Some(d);
                                table_depth -= 1;
                            }
                        }
                        "table" if table_depth == 0 => {
                            if sheets.len() >= lim.max_sheets {
                                return Err(too_many_sheets(lim));
                            }
                            sheets.push(Sheet::new(attr(e, "name").unwrap_or_default()));
                        }
                        "table-row" if cur.is_some() => {
                            row_repeat = ods_repeat(e, "number-rows-repeated");
                            col = 0;
                            if empty {
                                row = row.saturating_add(row_repeat);
                            }
                        }
                        "table-cell" | "covered-table-cell" if cur.is_some() => {
                            let a = BytesStartAttrs::read(e);
                            if empty {
                                if let (Some(c), Some(sh)) =
                                    (finish_ods_cell(a, String::new(), &mut col), cur.as_mut())
                                {
                                    emit_ods_cell(
                                        sh, row, row_repeat, &c, &mut count, lim, budget,
                                    )?;
                                }
                            } else {
                                cell = Some((a, String::new(), 0));
                            }
                        }
                        "p" | "h" if cell.is_some() && !empty => para = Some(Para::default()),
                        "p" | "h" if cell.is_some() => {
                            if let Some((_, text, paras)) = cell.as_mut() {
                                push_cell_para(text, paras, "");
                            }
                        }
                        other => {
                            if let Some(p) = para.as_mut() {
                                odf_inline(p, other, e, budget)?;
                            }
                        }
                    }
                }
                Event::End(ref e) => match split_local(e.name().as_ref()) {
                    "p" | "h" => {
                        if let (Some(mut p), Some((_, text, paras))) = (para.take(), cell.as_mut())
                        {
                            if p.last_space && p.text.ends_with(' ') {
                                p.text.pop();
                            }
                            push_cell_para(text, paras, &p.text);
                        }
                    }
                    "table-cell" | "covered-table-cell" => {
                        if let Some((a, text, _)) = cell.take() {
                            if let (Some(c), Some(sh)) =
                                (finish_ods_cell(a, text, &mut col), cur.as_mut())
                            {
                                emit_ods_cell(sh, row, row_repeat, &c, &mut count, lim, budget)?;
                            }
                        }
                    }
                    "table-row" => {
                        if cur.is_some() {
                            row = row.saturating_add(row_repeat);
                        }
                    }
                    "table" => {
                        if table_depth == 1 {
                            if let Some(mut sh) = cur.take() {
                                sh.finish();
                                sheets.push(sh);
                            }
                        }
                        table_depth = table_depth.saturating_sub(1);
                    }
                    _ => {}
                },
                Event::Eof => break,
                ref other => {
                    if let Some(p) = para.as_mut() {
                        let mut s = String::new();
                        if push_text(other, &mut s) {
                            push_odf_text(p, &s);
                        }
                    }
                }
            }
        }
        Ok(sheets)
    })?
    .ok_or_else(|| fail("malformed", "content.xml is missing"))?;
    Ok(Workbook {
        format: Format::Ods,
        sheets,
        sst: SharedStrings::default(),
    })
}

/// The attributes of an ODS cell that decide its stored value.
struct BytesStartAttrs {
    repeat: u64,
    value_type: Option<String>,
    /// LibreOffice's calcext:value-type: "error" for an error result,
    /// which office:value-type gives as an empty string.
    calc_type: Option<String>,
    value: Option<String>,
    date: Option<String>,
    time: Option<String>,
    boolean: Option<String>,
    string: Option<String>,
    formula: Option<String>,
}

impl BytesStartAttrs {
    fn read(e: &BytesStart<'_>) -> Self {
        BytesStartAttrs {
            repeat: ods_repeat(e, "number-columns-repeated"),
            value_type: attr(e, "value-type"),
            calc_type: attr_q(e, "calcext:value-type"),
            value: attr(e, "value"),
            date: attr(e, "date-value"),
            time: attr(e, "time-value"),
            boolean: attr(e, "boolean-value"),
            string: attr(e, "string-value"),
            formula: attr(e, "formula"),
        }
    }
}

/// Add one paragraph of an ODS cell: paragraphs read joined with "\n".
fn push_cell_para(text: &mut String, paras: &mut usize, para: &str) {
    if *paras > 0 {
        text.push('\n');
    }
    *paras += 1;
    text.push_str(para);
}

/// The value of an ended cell (None when it has neither value nor
/// formula); moves `col` past it either way.
fn finish_ods_cell(a: BytesStartAttrs, text: String, col: &mut u64) -> Option<OdsCell> {
    let value = match a.value_type.as_deref() {
        _ if a.calc_type.as_deref() == Some("error") => text,
        Some("float" | "percentage" | "currency") => a.value.unwrap_or(text),
        Some("date") => a.date.unwrap_or(text),
        Some("time") => a.time.unwrap_or(text),
        Some("boolean") => match a.boolean.as_deref().map(str::trim) {
            Some("true") => "TRUE".to_string(),
            Some("false") => "FALSE".to_string(),
            _ => text,
        },
        Some("string") => a.string.unwrap_or(text),
        _ => text,
    };
    let formula = a.formula.as_deref().map(ods_formula);
    let start = *col;
    *col = col.saturating_add(a.repeat);
    if value.is_empty() && formula.is_none() {
        return None;
    }
    Some(OdsCell {
        col: start,
        repeat: a.repeat,
        value,
        formula,
    })
}

/// Store an ended cell at once, at every position its column and row
/// repeats cover (rows `row`..`row + row_repeat`); the cell limit is
/// checked before anything is expanded. Cells of repeated rows arrive out
/// of order; Sheet::finish sorts them.
fn emit_ods_cell(
    sh: &mut Sheet,
    row: u64,
    row_repeat: u64,
    c: &OdsCell,
    count: &mut usize,
    lim: &Limits,
    budget: &Budget,
) -> Result<(), OfficeError> {
    let total = c.repeat.saturating_mul(row_repeat);
    if total.saturating_add(*count as u64) > lim.max_cells as u64 {
        return Err(too_large(format!(
            "more than {} cells; too large to compare",
            lim.max_cells
        )));
    }
    // Positions are 1-based u32; past that (or past u64 after huge
    // repeats) the cell is dropped.
    let at = |base: u64, i: u64| base.checked_add(i + 1).and_then(|v| u32::try_from(v).ok());
    for r in 0..row_repeat {
        let Some(rr) = at(row, r) else {
            break;
        };
        for k in 0..c.repeat {
            let Some(cc) = at(c.col, k) else {
                break;
            };
            let val = Val::Text(&c.value);
            admit_cell(count, lim, budget, &val, c.formula.as_deref())?;
            sh.push(rr, cc, val, c.formula.as_deref())?;
        }
    }
    Ok(())
}

// ═══════════════════════════════════════════════════════════
// JSON output
// ═══════════════════════════════════════════════════════════

fn jstr(out: &mut String, s: &str) {
    crate::translit::json_str(out, s);
}

fn jopt(out: &mut String, s: Option<&str>) {
    match s {
        Some(s) => jstr(out, s),
        None => out.push_str("null"),
    }
}

fn kind_name(p: &Parsed) -> &'static str {
    match p {
        Parsed::Book(_) => "spreadsheet",
        Parsed::Doc(_) => "document",
    }
}

fn check_kind(p: &Parsed, kind: i32) -> Result<(), OfficeError> {
    let want_sheet = match kind {
        KIND_SPREADSHEET => true,
        KIND_DOCUMENT => false,
        _ => return Ok(()),
    };
    if p.format().is_sheet() != want_sheet {
        return Err(fail(
            "kind_mismatch",
            format!(
                "expected a {} but this is a {}",
                if want_sheet {
                    "spreadsheet"
                } else {
                    "document"
                },
                kind_name(p)
            ),
        ));
    }
    Ok(())
}

// ═══════════════════════════════════════════════════════════
// Read one version
// ═══════════════════════════════════════════════════════════

/// JSON of one file: every sheet with its cells, or every paragraph.
/// `max` caps the cells (or items) listed; 0 means DEFAULT_READ_LIMIT.
pub fn read_json(data: &[u8], kind: i32, max: usize, lim: &Limits) -> String {
    match read_json_inner(data, kind, max, lim) {
        Ok(s) => s,
        Err(e) => error_json(e.code, &e.message),
    }
}

fn read_json_inner(
    data: &[u8],
    kind: i32,
    max: usize,
    lim: &Limits,
) -> Result<String, OfficeError> {
    let parsed = parse(data, lim)?;
    check_kind(&parsed, kind)?;
    let max = if max == 0 { DEFAULT_READ_LIMIT } else { max };
    let mut out = String::with_capacity(1024);
    out.push_str("{\"ok\":true,\"kind\":");
    jstr(&mut out, kind_name(&parsed));
    out.push_str(",\"format\":");
    jstr(&mut out, parsed.format().name());
    let mut listed = 0usize;
    let mut truncated = false;
    match &parsed {
        Parsed::Book(wb) => {
            let total: usize = wb.sheets.iter().map(|s| s.cells.len()).sum();
            let _ = write!(out, ",\"cell_count\":{total},\"sheets\":[");
            for (si, sh) in wb.sheets.iter().enumerate() {
                if si > 0 {
                    out.push(',');
                }
                let rows = sh.cells.iter().map(|c| c.row).max().unwrap_or(0);
                let cols = sh.cells.iter().map(|c| c.col).max().unwrap_or(0);
                out.push_str("{\"name\":");
                jstr(&mut out, &sh.name);
                let _ = write!(
                    out,
                    ",\"index\":{si},\"rows\":{rows},\"cols\":{cols},\"cell_count\":{},\"cells\":[",
                    sh.cells.len()
                );
                let mut first = true;
                for c in &sh.cells {
                    if listed >= max || out.len() >= lim.max_output {
                        truncated = true;
                        break;
                    }
                    listed += 1;
                    if !first {
                        out.push(',');
                    }
                    first = false;
                    out.push_str("{\"ref\":");
                    jstr(&mut out, &cell_ref(c.row, c.col));
                    let _ = write!(out, ",\"row\":{},\"col\":{},\"value\":", c.row, c.col);
                    jstr(&mut out, wb.value(sh, c));
                    if let Some(f) = sh.formula(c) {
                        out.push_str(",\"formula\":");
                        jstr(&mut out, f);
                    }
                    out.push('}');
                }
                out.push_str("]}");
            }
            out.push(']');
        }
        Parsed::Doc(doc) => {
            let _ = write!(out, ",\"item_count\":{},\"items\":[", doc.items.len());
            for (i, it) in doc.items.iter().enumerate() {
                if listed >= max || out.len() >= lim.max_output {
                    truncated = true;
                    break;
                }
                listed += 1;
                if i > 0 {
                    out.push(',');
                }
                write_item_head(&mut out, it.kind);
                out.push_str(",\"text\":");
                jstr(&mut out, &it.text);
                out.push('}');
            }
            out.push(']');
        }
    }
    let _ = write!(out, ",\"truncated\":{truncated}}}");
    Ok(out)
}

fn write_item_head(out: &mut String, k: ItemKind) {
    out.push_str("{\"type\":");
    jstr(out, k.name());
    if let ItemKind::Heading(l) = k {
        let _ = write!(out, ",\"level\":{l}");
    }
}

// ═══════════════════════════════════════════════════════════
// Diff
// ═══════════════════════════════════════════════════════════

/// Compare two versions. Either side may be empty (the file did not exist
/// in that version): everything on the other side is then added/removed.
pub fn diff_json(old: &[u8], new: &[u8], kind: i32, lim: &Limits) -> String {
    match diff_json_inner(old, new, kind, lim) {
        Ok(s) => s,
        Err(e) => error_json(e.code, &e.message),
    }
}

fn side_error(e: OfficeError, side: &str) -> OfficeError {
    OfficeError {
        code: e.code,
        message: format!("{side} version: {}", e.message),
    }
}

fn diff_json_inner(old: &[u8], new: &[u8], kind: i32, lim: &Limits) -> Result<String, OfficeError> {
    if old.is_empty() && new.is_empty() {
        return Err(fail("empty", "both versions are empty"));
    }
    let po = if old.is_empty() {
        None
    } else {
        Some(parse(old, lim).map_err(|e| side_error(e, "old"))?)
    };
    let pn = if new.is_empty() {
        None
    } else {
        Some(parse(new, lim).map_err(|e| side_error(e, "new"))?)
    };
    if let Some(p) = &po {
        check_kind(p, kind).map_err(|e| side_error(e, "old"))?;
    }
    if let Some(p) = &pn {
        check_kind(p, kind).map_err(|e| side_error(e, "new"))?;
    }
    let fo = po.as_ref().map(Parsed::format);
    let fnew = pn.as_ref().map(Parsed::format);
    if let (Some(a), Some(b)) = (fo, fnew) {
        if a.is_sheet() != b.is_sheet() {
            return Err(fail(
                "kind_mismatch",
                "one version is a spreadsheet and the other a document",
            ));
        }
    }
    let mut out = String::with_capacity(4096);
    let is_sheet = fo.or(fnew).is_some_and(Format::is_sheet);
    out.push_str("{\"ok\":true,\"kind\":");
    jstr(&mut out, if is_sheet { "spreadsheet" } else { "document" });
    out.push_str(",\"old_format\":");
    jopt(&mut out, fo.map(Format::name));
    out.push_str(",\"new_format\":");
    jopt(&mut out, fnew.map(Format::name));
    if is_sheet {
        let empty_o = Workbook {
            format: Format::Xlsx,
            sheets: Vec::new(),
            sst: SharedStrings::default(),
        };
        let empty_n = Workbook {
            format: Format::Xlsx,
            sheets: Vec::new(),
            sst: SharedStrings::default(),
        };
        let wo = match &po {
            Some(Parsed::Book(b)) => b,
            _ => &empty_o,
        };
        let wn = match &pn {
            Some(Parsed::Book(b)) => b,
            _ => &empty_n,
        };
        diff_books(wo, wn, lim, &mut out);
    } else {
        let empty: Vec<Item> = Vec::new();
        let io = match &po {
            Some(Parsed::Doc(d)) => &d.items,
            _ => &empty,
        };
        let inew = match &pn {
            Some(Parsed::Doc(d)) => &d.items,
            _ => &empty,
        };
        diff_docs(io, inew, lim, &mut out);
    }
    out.push('}');
    Ok(out)
}

struct ChangeSink<'o> {
    out: &'o mut String,
    listed: usize,
    max: usize,
    /// Stop listing once the JSON is this long (Limits::max_output).
    max_out: usize,
    truncated: bool,
    first_in_sheet: bool,
}

#[derive(Default, Clone, Copy)]
struct SheetStats {
    added: usize,
    removed: usize,
    modified: usize,
}

impl SheetStats {
    fn total(&self) -> usize {
        self.added + self.removed + self.modified
    }
}

struct CellView<'a> {
    row: u32,
    col: u32,
    value: &'a str,
    formula: Option<&'a str>,
}

impl ChangeSink<'_> {
    fn change(&mut self, kind: &str, old: Option<&CellView<'_>>, new: Option<&CellView<'_>>) {
        if self.listed >= self.max || self.out.len() >= self.max_out {
            self.truncated = true;
            return;
        }
        self.listed += 1;
        let at = new.or(old).map_or((0, 0), |c| (c.row, c.col));
        if !self.first_in_sheet {
            self.out.push(',');
        }
        self.first_in_sheet = false;
        self.out.push_str("{\"ref\":");
        jstr(self.out, &cell_ref(at.0, at.1));
        let _ = write!(self.out, ",\"row\":{},\"col\":{},\"type\":", at.0, at.1);
        jstr(self.out, kind);
        self.out.push_str(",\"old\":");
        jopt(self.out, old.map(|c| c.value));
        self.out.push_str(",\"new\":");
        jopt(self.out, new.map(|c| c.value));
        self.out.push_str(",\"old_formula\":");
        jopt(self.out, old.and_then(|c| c.formula));
        self.out.push_str(",\"new_formula\":");
        jopt(self.out, new.and_then(|c| c.formula));
        self.out.push('}');
    }
}

fn view<'a>(wb: &'a Workbook, sh: &'a Sheet, c: &CellRec) -> CellView<'a> {
    CellView {
        row: c.row,
        col: c.col,
        value: wb.value(sh, c),
        formula: sh.formula(c),
    }
}

/// Merge-walk two sorted cell lists.
fn diff_sheet(
    wo: &Workbook,
    so: Option<&Sheet>,
    wn: &Workbook,
    sn: Option<&Sheet>,
    sink: &mut ChangeSink<'_>,
) -> SheetStats {
    let mut st = SheetStats::default();
    let empty: &[CellRec] = &[];
    let a = so.map_or(empty, |s| s.cells.as_slice());
    let b = sn.map_or(empty, |s| s.cells.as_slice());
    let (mut i, mut j) = (0, 0);
    while i < a.len() || j < b.len() {
        let ka = a.get(i).map(|c| (c.row, c.col));
        let kb = b.get(j).map(|c| (c.row, c.col));
        match (ka, kb) {
            (Some(x), Some(y)) if x == y => {
                let (Some(so), Some(sn)) = (so, sn) else {
                    break;
                };
                let co = view(wo, so, &a[i]);
                let cn = view(wn, sn, &b[j]);
                if co.value != cn.value || co.formula != cn.formula {
                    st.modified += 1;
                    sink.change("modified", Some(&co), Some(&cn));
                }
                i += 1;
                j += 1;
            }
            (Some(x), Some(y)) if x < y => {
                if let Some(so) = so {
                    st.removed += 1;
                    sink.change("removed", Some(&view(wo, so, &a[i])), None);
                }
                i += 1;
            }
            (Some(_), None) => {
                if let Some(so) = so {
                    st.removed += 1;
                    sink.change("removed", Some(&view(wo, so, &a[i])), None);
                }
                i += 1;
            }
            _ => {
                if let Some(sn) = sn {
                    st.added += 1;
                    sink.change("added", None, Some(&view(wn, sn, &b[j])));
                }
                j += 1;
            }
        }
    }
    st
}

/// Share of cells (same position, value and formula) two sheets have in
/// common: 1.0 for identical or both empty.
fn sheet_similarity(wo: &Workbook, a: &Sheet, wn: &Workbook, b: &Sheet) -> f64 {
    let total = a.cells.len() + b.cells.len();
    if total == 0 {
        return 1.0;
    }
    let (mut i, mut j, mut same) = (0, 0, 0usize);
    while i < a.cells.len() && j < b.cells.len() {
        let (x, y) = (&a.cells[i], &b.cells[j]);
        match (x.row, x.col).cmp(&(y.row, y.col)) {
            std::cmp::Ordering::Less => i += 1,
            std::cmp::Ordering::Greater => j += 1,
            std::cmp::Ordering::Equal => {
                if wo.value(a, x) == wn.value(b, y) && a.formula(x) == b.formula(y) {
                    same += 1;
                }
                i += 1;
                j += 1;
            }
        }
    }
    (2 * same) as f64 / total as f64
}

fn diff_books(wo: &Workbook, wn: &Workbook, lim: &Limits, out: &mut String) {
    let old_by_name: HashMap<&str, usize> = wo
        .sheets
        .iter()
        .enumerate()
        .map(|(i, s)| (s.name.as_str(), i))
        .collect();
    // Match sheets by name; then treat an unmatched pair at the same tab
    // position, or the only unmatched pair, as a rename.
    let mut old_used = vec![false; wo.sheets.len()];
    let mut pair: Vec<Option<usize>> = vec![None; wn.sheets.len()];
    for (j, s) in wn.sheets.iter().enumerate() {
        if let Some(&i) = old_by_name.get(s.name.as_str()) {
            if !old_used[i] {
                old_used[i] = true;
                pair[j] = Some(i);
            }
        }
    }
    let alike = |i: usize, j: usize| sheet_similarity(wo, &wo.sheets[i], wn, &wn.sheets[j]) >= 0.5;
    for (j, p) in pair.iter_mut().enumerate() {
        if p.is_none() && j < old_used.len() && !old_used[j] && alike(j, j) {
            old_used[j] = true;
            *p = Some(j);
        }
    }
    let un_new: Vec<usize> = (0..pair.len()).filter(|&j| pair[j].is_none()).collect();
    let un_old: Vec<usize> = (0..old_used.len()).filter(|&i| !old_used[i]).collect();
    if un_new.len() == 1 && un_old.len() == 1 && alike(un_old[0], un_new[0]) {
        pair[un_new[0]] = Some(un_old[0]);
        old_used[un_old[0]] = true;
    }

    // New tab order first, then the sheets that are gone.
    let mut order: Vec<(Option<usize>, Option<usize>)> = Vec::new();
    for (j, p) in pair.iter().enumerate() {
        order.push((*p, Some(j)));
    }
    for (i, used) in old_used.iter().enumerate() {
        if !used {
            order.push((Some(i), None));
        }
    }

    out.push_str(",\"sheets\":[");
    let mut sink = ChangeSink {
        out,
        listed: 0,
        max: lim.max_changes,
        max_out: lim.max_output,
        truncated: false,
        first_in_sheet: true,
    };
    let mut totals = SheetStats::default();
    let (mut s_added, mut s_removed, mut s_changed, mut s_renamed) = (0usize, 0, 0, 0);
    for (k, (oi, ni)) in order.iter().enumerate() {
        let so = oi.map(|i| &wo.sheets[i]);
        let sn = ni.map(|j| &wn.sheets[j]);
        let name = sn.or(so).map_or("", |s| s.name.as_str());
        if k > 0 {
            sink.out.push(',');
        }
        sink.out.push_str("{\"name\":");
        jstr(sink.out, name);
        let renamed = matches!((so, sn), (Some(a), Some(b)) if a.name != b.name);
        if let (true, Some(a)) = (renamed, so) {
            sink.out.push_str(",\"old_name\":");
            jstr(sink.out, &a.name);
        }
        sink.out.push_str(",\"old_index\":");
        match oi {
            Some(i) => {
                let _ = write!(sink.out, "{i}");
            }
            None => sink.out.push_str("null"),
        }
        sink.out.push_str(",\"new_index\":");
        match ni {
            Some(j) => {
                let _ = write!(sink.out, "{j}");
            }
            None => sink.out.push_str("null"),
        }
        sink.out.push_str(",\"changes\":[");
        sink.first_in_sheet = true;
        let st = diff_sheet(wo, so, wn, sn, &mut sink);
        let status = match (so, sn) {
            (None, Some(_)) => {
                s_added += 1;
                "added"
            }
            (Some(_), None) => {
                s_removed += 1;
                "removed"
            }
            _ if renamed => {
                s_renamed += 1;
                "renamed"
            }
            _ if st.total() > 0 => {
                s_changed += 1;
                "changed"
            }
            _ => "unchanged",
        };
        let _ = write!(
            sink.out,
            "],\"status\":\"{status}\",\"change_count\":{},\"added\":{},\"removed\":{},\"modified\":{}}}",
            st.total(),
            st.added,
            st.removed,
            st.modified
        );
        totals.added += st.added;
        totals.removed += st.removed;
        totals.modified += st.modified;
    }
    let truncated = sink.truncated;
    let listed = sink.listed;
    out.push(']');
    let _ = write!(
        out,
        ",\"change_count\":{},\"listed\":{listed},\"max_changes\":{},\"truncated\":{truncated},\"added\":{},\"removed\":{},\"modified\":{},\"sheets_added\":{s_added},\"sheets_removed\":{s_removed},\"sheets_changed\":{s_changed},\"sheets_renamed\":{s_renamed}",
        totals.total(),
        lim.max_changes,
        totals.added,
        totals.removed,
        totals.modified
    );
}

// ── Documents ──────────────────────────────────────────────

fn is_single_token(ch: char) -> bool {
    ch.is_ascii_punctuation()
        || matches!(ch as u32,
            0x3000..=0x30FF      // CJK punctuation, Hiragana, Katakana
            | 0x3400..=0x4DBF    // CJK Ext A
            | 0x4E00..=0x9FFF    // CJK Unified
            | 0xF900..=0xFAFF    // CJK Compatibility
            | 0xFF00..=0xFFEF    // full-width forms
            | 0x20000..=0x2FA1F) // CJK Ext B..
}

/// Words, white-space runs, and single punctuation / ideographs. Combining
/// marks stay inside their word (Devanagari matras, viramas).
fn tokens(s: &str) -> Vec<&str> {
    let mut out = Vec::new();
    let mut start = 0usize;
    let mut cls = 0u8; // 0 none, 1 word, 2 space
    for (i, ch) in s.char_indices() {
        if is_single_token(ch) {
            if cls != 0 {
                out.push(&s[start..i]);
            }
            out.push(&s[i..i + ch.len_utf8()]);
            cls = 0;
            continue;
        }
        let c = if ch.is_whitespace() { 2 } else { 1 };
        if c != cls {
            if cls != 0 {
                out.push(&s[start..i]);
            }
            start = i;
            cls = c;
        }
    }
    if cls != 0 {
        out.push(&s[start..]);
    }
    out
}

const WORD_DIFF_MAX_BYTES: usize = 64 * 1024;

/// Word-level segments and a similarity ratio (0..1) for an edited paragraph.
fn word_diff(old: &str, new: &str, deadline: Instant) -> (f64, Vec<(&'static str, String)>) {
    let ot = tokens(old);
    let nt = tokens(new);
    let ops = capture_diff_slices_deadline(Algorithm::Myers, &ot, &nt, Some(deadline));
    let mut segs: Vec<(&'static str, String)> = Vec::new();
    let mut equal = 0usize;
    let mut push = |tag: &'static str, s: String| {
        if s.is_empty() {
            return;
        }
        match segs.last_mut() {
            Some((t, prev)) if *t == tag => prev.push_str(&s),
            _ => segs.push((tag, s)),
        }
    };
    for op in ops {
        let (tag, or, nr) = op.as_tag_tuple();
        match tag {
            DiffTag::Equal => {
                let s: String = ot[or].concat();
                equal += s.len();
                push("equal", s);
            }
            DiffTag::Delete => push("removed", ot[or].concat()),
            DiffTag::Insert => push("added", nt[nr].concat()),
            DiffTag::Replace => {
                push("removed", ot[or].concat());
                push("added", nt[nr].concat());
            }
        }
    }
    let denom = old.len() + new.len();
    let ratio = if denom == 0 {
        1.0
    } else {
        (2 * equal) as f64 / denom as f64
    };
    (ratio, segs)
}

struct DocSink<'o> {
    out: &'o mut String,
    listed: usize,
    max: usize,
    /// Stop listing once the JSON is this long (Limits::max_output).
    max_out: usize,
    truncated: bool,
    added: usize,
    removed: usize,
    modified: usize,
    unchanged: usize,
}

impl DocSink<'_> {
    fn begin(&mut self) -> bool {
        if self.listed >= self.max || self.out.len() >= self.max_out {
            self.truncated = true;
            return false;
        }
        if self.listed > 0 {
            self.out.push(',');
        }
        self.listed += 1;
        true
    }

    fn single(&mut self, op: &str, old_i: Option<usize>, new_i: Option<usize>, it: &Item) {
        match op {
            "equal" => self.unchanged += 1,
            "added" => self.added += 1,
            _ => self.removed += 1,
        }
        if !self.begin() {
            return;
        }
        write_item_head(self.out, it.kind);
        self.out.push_str(",\"op\":");
        jstr(self.out, op);
        write_indices(self.out, old_i, new_i);
        self.out.push_str(",\"text\":");
        jstr(self.out, &it.text);
        self.out.push('}');
    }

    fn modified(
        &mut self,
        oi: usize,
        ni: usize,
        o: &Item,
        n: &Item,
        segs: &[(&'static str, String)],
    ) {
        self.modified += 1;
        if !self.begin() {
            return;
        }
        write_item_head(self.out, n.kind);
        self.out.push_str(",\"op\":\"modified\"");
        if o.kind != n.kind {
            self.out.push_str(",\"old_type\":");
            jstr(self.out, o.kind.name());
            if o.kind.level() > 0 {
                let _ = write!(self.out, ",\"old_level\":{}", o.kind.level());
            }
        }
        write_indices(self.out, Some(oi), Some(ni));
        self.out.push_str(",\"old_text\":");
        jstr(self.out, &o.text);
        self.out.push_str(",\"text\":");
        jstr(self.out, &n.text);
        self.out.push_str(",\"segments\":[");
        for (k, (tag, s)) in segs.iter().enumerate() {
            if k > 0 {
                self.out.push(',');
            }
            self.out.push_str("{\"op\":");
            jstr(self.out, tag);
            self.out.push_str(",\"text\":");
            jstr(self.out, s);
            self.out.push('}');
        }
        self.out.push_str("]}");
    }
}

fn write_indices(out: &mut String, old_i: Option<usize>, new_i: Option<usize>) {
    if let Some(i) = old_i {
        let _ = write!(out, ",\"old_index\":{i}");
    }
    if let Some(j) = new_i {
        let _ = write!(out, ",\"new_index\":{j}");
    }
}

/// How far ahead in the added items an edited paragraph is looked for.
const PAIR_WINDOW: usize = 32;

/// Within a block of removed + added items, pair each removed item with the
/// next added item similar enough to read as an edit (order kept, at most
/// PAIR_WINDOW items ahead); the rest are plain removals and additions.
fn flush_replace(
    old: &[Item],
    new: &[Item],
    or: Range<usize>,
    nr: Range<usize>,
    deadline: Instant,
    sink: &mut DocSink<'_>,
) {
    let mut j = nr.start;
    for oi in or {
        let a = &old[oi];
        let mut found = None;
        if Instant::now() < deadline {
            let end = nr.end.min(j + PAIR_WINDOW);
            for (nj, b) in new[j..end].iter().enumerate().map(|(k, b)| (j + k, b)) {
                let (la, lb) = (a.text.len(), b.text.len());
                // ratio <= 2*min/(la+lb): skip pairs that cannot reach 0.5.
                if la + lb > WORD_DIFF_MAX_BYTES || 4 * la.min(lb) < la + lb {
                    continue;
                }
                let (ratio, segs) = word_diff(&a.text, &b.text, deadline);
                if ratio >= 0.5 {
                    found = Some((nj, segs));
                    break;
                }
            }
        }
        match found {
            Some((nj, segs)) => {
                for (k, it) in new[j..nj].iter().enumerate() {
                    sink.single("added", None, Some(j + k), it);
                }
                sink.modified(oi, nj, a, &new[nj], &segs);
                j = nj + 1;
            }
            None => sink.single("removed", Some(oi), None, a),
        }
    }
    for (k, it) in new[j..nr.end].iter().enumerate() {
        sink.single("added", None, Some(j + k), it);
    }
}

fn diff_docs(old: &[Item], new: &[Item], lim: &Limits, out: &mut String) {
    let deadline = Instant::now() + lim.diff_time;
    let ko: Vec<(ItemKind, &str)> = old.iter().map(|i| (i.kind, i.text.as_str())).collect();
    let kn: Vec<(ItemKind, &str)> = new.iter().map(|i| (i.kind, i.text.as_str())).collect();
    let ops = capture_diff_slices_deadline(Algorithm::Myers, &ko, &kn, Some(deadline));

    out.push_str(",\"entries\":[");
    let mut sink = DocSink {
        out,
        listed: 0,
        max: lim.max_doc_entries,
        max_out: lim.max_output,
        truncated: false,
        added: 0,
        removed: 0,
        modified: 0,
        unchanged: 0,
    };

    // Coalesce Delete+Insert runs into one replace block so edited
    // paragraphs pair up.
    let mut pending: Option<(Range<usize>, Range<usize>)> = None;
    let flush = |p: Option<(Range<usize>, Range<usize>)>, sink: &mut DocSink<'_>| {
        if let Some((or, nr)) = p {
            flush_replace(old, new, or, nr, deadline, sink);
        }
    };
    for op in ops {
        let (tag, or, nr) = op.as_tag_tuple();
        match tag {
            DiffTag::Equal => {
                flush(pending.take(), &mut sink);
                for (k, oi) in or.clone().enumerate() {
                    sink.single("equal", Some(oi), Some(nr.start + k), &new[nr.start + k]);
                }
            }
            DiffTag::Delete | DiffTag::Insert | DiffTag::Replace => {
                pending = Some(match pending.take() {
                    Some((po, pn)) => (
                        po.start.min(or.start)..po.end.max(or.end),
                        pn.start.min(nr.start)..pn.end.max(nr.end),
                    ),
                    None => (or, nr),
                });
            }
        }
    }
    flush(pending.take(), &mut sink);
    let truncated = sink.truncated;
    let (a, r, m, u, listed) = (
        sink.added,
        sink.removed,
        sink.modified,
        sink.unchanged,
        sink.listed,
    );
    out.push(']');
    let _ = write!(
        out,
        ",\"change_count\":{},\"added\":{a},\"removed\":{r},\"modified\":{m},\"unchanged\":{u},\"listed\":{listed},\"max_entries\":{},\"truncated\":{truncated},\"old_count\":{},\"new_count\":{}",
        a + r + m,
        lim.max_doc_entries,
        old.len(),
        new.len()
    );
}

#[cfg(test)]
#[path = "office_tests.rs"]
mod tests;
