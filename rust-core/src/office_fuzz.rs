// SPDX-License-Identifier: GPL-3.0-or-later

//! Hostile-input harness for office.rs (test-only, no new dependency).
//!
//! 1. A counting global allocator for the test binary: `peak_of` reports the
//!    most bytes this thread held at once while a closure ran, so a test can
//!    say "parsing N bytes of XML never holds more than k*N bytes".
//! 2. Flood regressions: tiny files made of millions of small elements, each
//!    of which the parser once kept as a struct, a vector slot or a string.
//! 3. A seeded, structure-aware fuzzer (`fuzz_office_*`): valid .xlsx, .docx,
//!    .ods and .odt built from random content, then damaged at the XML level
//!    (repeat an element thousands of times, nest it, cut it, splice tags,
//!    huge numbers in attributes) and at the zip level (byte flips, cut
//!    tails, lying sizes). Every case must return valid JSON, within a time
//!    budget, holding at most `MEM_FACTOR` times the inflated XML (plus a
//!    constant). Failures print the seed; `NP_OFFICE_FUZZ_SEED=<seed>
//!    NP_OFFICE_FUZZ_CASES=1` replays one case.
//!
//! Default runs keep `cargo test` quick; the long run is
//!
//! ```text
//! NP_OFFICE_FUZZ_SECS=600 nice -n 19 cargo test --release office::tests::fuzz:: \
//!   -- --ignored --nocapture --test-threads=1
//! ```

use super::*;
use crate::fuzz::Rng;
use std::alloc::{GlobalAlloc, Layout, System};
use std::cell::Cell;
use std::time::{Duration, Instant};

// ── Counting allocator ─────────────────────────────────────

struct Counting;

thread_local! {
    static LIVE: Cell<isize> = const { Cell::new(0) };
    static PEAK: Cell<isize> = const { Cell::new(0) };
}

fn track(delta: isize) {
    let _ = LIVE.try_with(|l| {
        let v = l.get() + delta;
        l.set(v);
        let _ = PEAK.try_with(|p| {
            if v > p.get() {
                p.set(v);
            }
        });
    });
}

// SAFETY: forwards every call to the system allocator unchanged; only
// counts sizes in thread-locals that need no allocation themselves.
unsafe impl GlobalAlloc for Counting {
    unsafe fn alloc(&self, l: Layout) -> *mut u8 {
        let p = System.alloc(l);
        if !p.is_null() {
            track(l.size() as isize);
        }
        p
    }
    unsafe fn alloc_zeroed(&self, l: Layout) -> *mut u8 {
        let p = System.alloc_zeroed(l);
        if !p.is_null() {
            track(l.size() as isize);
        }
        p
    }
    unsafe fn dealloc(&self, p: *mut u8, l: Layout) {
        System.dealloc(p, l);
        track(-(l.size() as isize));
    }
    unsafe fn realloc(&self, p: *mut u8, l: Layout, new: usize) -> *mut u8 {
        let q = System.realloc(p, l, new);
        if !q.is_null() {
            track(new as isize - l.size() as isize);
        }
        q
    }
}

#[global_allocator]
static COUNTING: Counting = Counting;

/// Run `f`; also return the most bytes held at once (above the level at
/// the start) by this thread while it ran.
pub(crate) fn peak_of<T>(f: impl FnOnce() -> T) -> (T, usize) {
    let start = LIVE.with(Cell::get);
    PEAK.with(|p| p.set(start));
    let out = f();
    let peak = PEAK.with(Cell::get);
    (out, (peak - start).max(0) as usize)
}

fn err_code<T>(r: Result<T, OfficeError>) -> &'static str {
    match r {
        Ok(_) => "ok",
        Err(e) => e.code,
    }
}

// ── Flood regressions ──────────────────────────────────────

/// F14: every <table:table/> of an .ods was a sheet, without a limit: a
/// 300 KB file of them (8 bytes of XML each) asked for gigabytes and
/// aborted. Sheets are capped as in .xlsx.
#[test]
fn flood_ods_sheet_count_is_capped() {
    let lim = Limits::default();
    let at_cap = ods(&"<table:table/>".repeat(lim.max_sheets));
    match parse(&at_cap, &lim) {
        Ok(Parsed::Book(b)) => assert_eq!(b.sheets.len(), lim.max_sheets),
        other => panic!("at the cap: {:?}", err_code(other)),
    }
    for one in ["<table:table/>", "<table:table></table:table>"] {
        let over = ods(&one.repeat(lim.max_sheets + 1));
        assert_eq!(err_code(parse(&over, &lim)), "too_large", "{one}");
    }
    let v = read(&ods(&"<table:table/>".repeat(lim.max_sheets + 1)));
    assert_eq!(code(&v), "too_large");
}

/// Peak bytes held while parsing `data` (the JSON output is not included).
fn parse_peak(data: &[u8]) -> (Result<Parsed, OfficeError>, usize) {
    peak_of(|| parse(data, &Limits::default()))
}

/// F15: a table row kept every cell as its own String until the row ended,
/// 24 bytes per <w:tc/> (7 bytes of XML): 1.4 GB from a 300 KB .docx.
/// The row text is now built as the cells end.
#[test]
fn flood_docx_empty_table_cells_stay_small() {
    let n = 100_000;
    let body = format!(
        "<w:tbl><w:tr>{}<w:tc><w:p><w:r><w:t>x</w:t></w:r></w:p></w:tc></w:tr></w:tbl>",
        "<w:tc/>".repeat(n)
    );
    let (r, peak) = parse_peak(&docx(&body));
    let Ok(Parsed::Doc(d)) = r else {
        panic!("{:?}", err_code(r));
    };
    assert_eq!(d.items.len(), 1);
    assert_eq!(d.items[0].text.len(), 3 * n + 1);
    assert!(d.items[0].text.ends_with(" | x"));
    assert!(
        peak < 2 * body.len(),
        "{peak} bytes held for {} bytes of XML",
        body.len()
    );
}

/// F15, ODT: the same for <table:table-cell/>.
#[test]
fn flood_odt_empty_table_cells_stay_small() {
    let n = 100_000;
    let body = format!(
        "<table:table><table:table-row>{}<table:table-cell><text:p>x</text:p></table:table-cell></table:table-row></table:table>",
        "<table:table-cell/>".repeat(n)
    );
    let (r, peak) = parse_peak(&odt(&body));
    let Ok(Parsed::Doc(d)) = r else {
        panic!("{:?}", err_code(r));
    };
    assert_eq!(d.items.len(), 1);
    assert_eq!(d.items[0].text.len(), 3 * n + 1);
    assert!(
        peak < body.len(),
        "{peak} bytes held for {} bytes of XML",
        body.len()
    );
}

/// F16: each paragraph of an .ods cell was kept as a String until the cell
/// ended, 24 bytes per <text:p/> (9 bytes of XML): 1.25 GB from a 200 KB
/// file. The cell text is now built as the paragraphs end.
#[test]
fn flood_ods_empty_cell_paragraphs_stay_small() {
    let n = 200_000;
    let table = format!(
        "<table:table table:name=\"A\"><table:table-row><table:table-cell>{}<text:p>x</text:p></table:table-cell></table:table-row></table:table>",
        "<text:p/>".repeat(n)
    );
    let (r, peak) = parse_peak(&ods(&table));
    let Ok(Parsed::Book(b)) = r else {
        panic!("{:?}", err_code(r));
    };
    let sh = &b.sheets[0];
    assert_eq!(sh.cells.len(), 1);
    let v = b.value(sh, &sh.cells[0]);
    assert_eq!(v.len(), n + 1);
    assert!(v.ends_with("\nx") && v.starts_with('\n'));
    assert!(
        peak < table.len(),
        "{peak} bytes held for {} bytes of XML",
        table.len()
    );
    // Same text as before the change: paragraphs joined with "\n".
    let two = ods("<table:table table:name=\"A\"><table:table-row><table:table-cell><text:p>a</text:p><text:p/><text:p>b</text:p></table:table-cell></table:table-row></table:table>");
    let cells = cells_of(&read(&two), 0);
    assert_eq!(cells[0].1, "a\n\nb");
}

/// F19: an .ods row held all its cells (64 bytes each, plus the value)
/// before the cell limit was checked at the end of the row: 580 MB before
/// "too large" from a 600 KB file. Cells now go to the sheet as they end.
#[test]
fn flood_ods_row_cells_go_straight_to_the_sheet() {
    let n = 100_000;
    let table = format!(
        "<table:table table:name=\"A\"><table:table-row>{}</table:table-row></table:table>",
        "<table:table-cell><text:p>1</text:p></table:table-cell>".repeat(n)
    );
    let (r, peak) = parse_peak(&ods(&table));
    let Ok(Parsed::Book(b)) = r else {
        panic!("{:?}", err_code(r));
    };
    assert_eq!(b.sheets[0].cells.len(), n);
    assert!(
        peak < table.len(),
        "{peak} bytes held for {} bytes of XML",
        table.len()
    );
    // The cell limit still holds inside one row, and with repeated rows.
    let lim = Limits {
        max_cells: 1000,
        ..Limits::default()
    };
    let row = |cells: usize, rows: u32| {
        ods(&format!(
            "<table:table table:name=\"A\"><table:table-row table:number-rows-repeated=\"{rows}\">{}</table:table-row></table:table>",
            "<table:table-cell><text:p>1</text:p></table:table-cell>".repeat(cells)
        ))
    };
    assert_eq!(err_code(parse(&row(1001, 1), &lim)), "too_large");
    assert_eq!(err_code(parse(&row(11, 100), &lim)), "too_large");
    match parse(&row(10, 100), &lim) {
        Ok(Parsed::Book(b)) => {
            let c = &b.sheets[0].cells;
            assert_eq!(c.len(), 1000);
            assert!(c
                .windows(2)
                .all(|w| (w[0].row, w[0].col) < (w[1].row, w[1].col)));
            assert_eq!((c[999].row, c[999].col), (100, 10));
        }
        other => panic!("{:?}", err_code(other)),
    }
}

/// F17: every <Relationship/> was kept (72 bytes for 15 bytes of XML), with
/// no limit: 960 MB from a 400 KB file. A part may list at most four
/// relationships per allowed zip entry.
#[test]
fn flood_relationships_are_capped() {
    let lim = Limits::default();
    let cap = 4 * lim.max_entries;
    let rels = |n: usize| {
        format!(
            "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\"><Relationship Id=\"rId1\" Type=\"{NS_REL}/officeDocument\" Target=\"word/document.xml\"/>{}</Relationships>",
            "<Relationship/>".repeat(n)
        )
    };
    let build = |n: usize| {
        zip_of(&[
            entry("_rels/.rels", rels(n)),
            entry(
                "word/document.xml",
                format!(
                    "<w:document xmlns:w=\"{NS_W}\"><w:body>{}</w:body></w:document>",
                    wp("hi")
                ),
            ),
        ])
    };
    assert_eq!(err_code(parse(&build(cap - 1), &lim)), "ok");
    assert_eq!(err_code(parse(&build(cap), &lim)), "too_large");
}

/// F18: styles had no limit, and each one walked its whole w:basedOn
/// chain: 2 million chained styles (10 MB file) took 13 s. More than
/// 65536 paragraph styles is refused, in .docx and ODF alike.
#[test]
fn flood_styles_are_capped() {
    let styles = |n: usize| {
        (0..n)
            .map(|k| {
                format!(
                    "<w:style w:styleId=\"s{k}\"><w:basedOn w:val=\"s{}\"/></w:style>",
                    k + 1
                )
            })
            .collect::<String>()
    };
    let doc = |n: usize| docx_with(&wp("x"), Some(&styles(n)));
    let lim = Limits::default();
    assert_eq!(err_code(parse(&doc(MAX_STYLES), &lim)), "ok");
    assert_eq!(err_code(parse(&doc(MAX_STYLES + 1), &lim)), "too_large");

    let odf_styles = |n: usize| {
        let mut m = entry("mimetype", "application/vnd.oasis.opendocument.text");
        m.deflate = false;
        let st: String = (0..n)
            .map(|k| {
                format!(
                    "<style:style style:name=\"s{k}\" style:parent-style-name=\"s{}\"/>",
                    k + 1
                )
            })
            .collect();
        zip_of(&[
            m,
            entry(
                "styles.xml",
                format!("<office:document-styles {ODF_NS} xmlns:style=\"urn:oasis:names:tc:opendocument:xmlns:style:1.0\"><office:styles>{st}</office:styles></office:document-styles>"),
            ),
            entry(
                "content.xml",
                format!("<office:document-content {ODF_NS}><office:body><office:text><text:p text:style-name=\"s0\">x</text:p></office:text></office:body></office:document-content>"),
            ),
        ])
    };
    assert_eq!(err_code(parse(&odf_styles(MAX_STYLES), &lim)), "ok");
    assert_eq!(
        err_code(parse(&odf_styles(MAX_STYLES + 1), &lim)),
        "too_large"
    );
}

/// A zip64 end record: the entry count it gives (not the 0xFFFF of the
/// plain record) is checked before the zip crate reads the directory.
fn zip64_of(entries: &[Entry]) -> Vec<u8> {
    let mut z = zip_of(entries);
    let eocd = z.split_off(z.len() - 22);
    let n = u64::from(u16::from_le_bytes([eocd[10], eocd[11]]));
    let cd_size = u64::from(u32::from_le_bytes(eocd[12..16].try_into().unwrap()));
    let cd_off = u64::from(u32::from_le_bytes(eocd[16..20].try_into().unwrap()));
    let z64_at = z.len() as u64;
    z.extend_from_slice(&0x0606_4b50u32.to_le_bytes());
    z.extend_from_slice(&44u64.to_le_bytes());
    z.extend_from_slice(&45u16.to_le_bytes());
    z.extend_from_slice(&45u16.to_le_bytes());
    z.extend_from_slice(&0u32.to_le_bytes());
    z.extend_from_slice(&0u32.to_le_bytes());
    z.extend_from_slice(&n.to_le_bytes());
    z.extend_from_slice(&n.to_le_bytes());
    z.extend_from_slice(&cd_size.to_le_bytes());
    z.extend_from_slice(&cd_off.to_le_bytes());
    z.extend_from_slice(&0x0706_4b50u32.to_le_bytes());
    z.extend_from_slice(&0u32.to_le_bytes());
    z.extend_from_slice(&z64_at.to_le_bytes());
    z.extend_from_slice(&1u32.to_le_bytes());
    z.extend_from_slice(&0x0605_4b50u32.to_le_bytes());
    z.extend_from_slice(&[0u8; 4]);
    z.extend_from_slice(&0xFFFFu16.to_le_bytes());
    z.extend_from_slice(&0xFFFFu16.to_le_bytes());
    z.extend_from_slice(&0xFFFF_FFFFu32.to_le_bytes());
    z.extend_from_slice(&0xFFFF_FFFFu32.to_le_bytes());
    z.extend_from_slice(&0u16.to_le_bytes());
    z
}

/// F20: with a zip64 end record the plain count reads 0xFFFF, so the entry
/// limit was only checked after the zip crate had read (and allocated for)
/// the whole central directory: about 300 bytes per entry, 1.5 GB for a
/// 256 MB file. The zip64 count is now checked first.
#[test]
fn zip64_entry_count_is_checked_before_the_directory() {
    let lim = Limits {
        max_entries: 2_000,
        ..Limits::default()
    };
    let mut e = xlsx_entries(&[("S", &num_row(1, &[("A1", "1")]))], &[]);
    let small = zip64_of(&e);
    assert_eq!(
        err_code(parse(&small, &lim)),
        "ok",
        "zip64 archive must open"
    );
    for i in 0..lim.max_entries {
        let mut x = entry(&format!("pad/{i:05}"), "");
        x.deflate = false;
        e.push(x);
    }
    let big = zip64_of(&e);
    let (r, peak) = peak_of(|| parse(&big, &lim));
    assert_eq!(err_code(r), "too_large");
    assert!(peak < 64 * 1024, "{peak} bytes held to refuse the file");
}

// ── Fuzzer ─────────────────────────────────────────────────

/// Peak bytes held by one parse may not pass MEM_FACTOR times the XML it
/// inflated, plus MEM_SLACK (zip, inflater and reader buffers). The worst
/// honest shape is a cell with a one-byte value: a 28-byte record for 15
/// bytes of XML, doubled by vector growth.
const MEM_FACTOR: usize = 5;
const MEM_SLACK: usize = 2 << 20;
/// ODF repeat attributes expand one cell into many on purpose (each one
/// is counted against max_cells), so an .ods with repeats may also hold
/// this much per allowed cell.
const MEM_PER_REPEATED_CELL: usize = 48;
/// A part may list 4 * max_entries relationships (Id, Type, Target each).
const MEM_PER_RELATIONSHIP: usize = 128;

/// What in a case may legitimately outgrow its XML.
#[derive(Default)]
struct Shape {
    /// ODF table:number-*-repeated (cells count against max_cells).
    repeats: bool,
    /// A .rels part past 64 KB (capped at 4 * max_entries records).
    big_rels: bool,
    /// ODF <text:s text:c="N"/> runs and xlsx shared formulas, expanded
    /// against the max_text budget.
    expands_text: bool,
}

/// The memory a case may use: MEM_FACTOR times its XML, plus the cap that
/// bounds each designed expansion the case contains.
fn mem_bound(c: &Case, lim: &Limits) -> usize {
    let sh = zip_shape(&c.mutated);
    let mut bound = MEM_FACTOR * c.xml_bytes + MEM_SLACK;
    if sh.repeats {
        bound += MEM_PER_REPEATED_CELL * lim.max_cells;
    }
    if sh.big_rels {
        bound += MEM_PER_RELATIONSHIP * 4 * lim.max_entries;
    }
    if sh.expands_text {
        // The text once, doubled by string growth.
        bound += 2 * usize::try_from(lim.max_text).unwrap_or(usize::MAX / 4);
    }
    bound
}

fn scan_shape(sh: &mut Shape, xml: &[u8]) {
    let has = |pat: &[u8]| xml.windows(pat.len()).any(|w| w == pat);
    sh.repeats |= has(b"-repeated=");
    sh.expands_text |= has(b"text:c=") || has(b"t=\"shared\"");
}

/// Reads the zip with the zip crate directly (not the code under test).
fn zip_shape(data: &[u8]) -> Shape {
    let mut sh = Shape::default();
    scan_shape(&mut sh, data);
    let Ok(mut z) = zip::ZipArchive::new(std::io::Cursor::new(data)) else {
        return sh;
    };
    for i in 0..z.len().min(64) {
        let Ok(f) = z.by_index(i) else { continue };
        let rels = f.name().is_ok_and(|n| n.ends_with(".rels"));
        let mut buf = Vec::new();
        if std::io::Read::take(f, 64 << 20)
            .read_to_end(&mut buf)
            .is_err()
        {
            continue;
        }
        scan_shape(&mut sh, &buf);
        sh.big_rels |= rels && buf.len() > 64 << 10;
    }
    sh
}

fn env_u64(name: &str) -> Option<u64> {
    std::env::var(name)
        .ok()
        .and_then(|s| s.trim().replace('_', "").parse().ok())
}

fn words(r: &mut Rng) -> String {
    const W: &[&str] = &[
        "alpha",
        "beta",
        "Gamma",
        "δέλτα",
        "नमस्ते",
        "日本語",
        "中文",
        "مرحبا",
        "שלום",
        "x",
        "",
        " ",
        "  ",
        "\t",
        "a&b",
        "<tag>",
        "\"q\"",
        "_x000D_",
        "1",
        "-2.5",
        "1e308",
        "#DIV/0!",
        "TRUE",
        "\u{200F}",
        "\u{1F600}",
        "e\u{301}",
    ];
    let n = r.below(5);
    (0..n).map(|_| *r.pick(W)).collect::<Vec<_>>().join(" ")
}

fn x(s: &str) -> String {
    esc(s)
}

fn gen_xlsx(r: &mut Rng) -> Vec<Entry> {
    let mut sst: Vec<String> = Vec::new();
    let mut sheets: Vec<(String, String)> = Vec::new();
    for s in 0..1 + r.below(3) {
        let mut data = String::new();
        for row in 1..=1 + r.below(8) {
            let rr = if r.chance(1, 8) {
                String::new()
            } else {
                format!(" r=\"{row}\"")
            };
            data.push_str(&format!("<row{rr}>"));
            for col in 1..=1 + r.below(6) as u32 {
                let rf = if r.chance(1, 8) {
                    String::new()
                } else {
                    format!(" r=\"{}\"", cell_ref(row as u32, col))
                };
                let c = match r.below(9) {
                    0 => format!("<c{rf}><v>{}</v></c>", r.below(1000)),
                    1 => {
                        sst.push(si(&words(r)));
                        format!("<c{rf} t=\"s\"><v>{}</v></c>", sst.len() - 1 + r.below(2))
                    }
                    2 => format!("<c{rf} t=\"inlineStr\"><is><t>{}</t></is></c>", x(&words(r))),
                    3 => format!("<c{rf} t=\"b\"><v>{}</v></c>", r.below(2)),
                    4 => format!("<c{rf} t=\"e\"><v>#N/A</v></c>"),
                    5 => format!("<c{rf}><f>SUM(A1:B{row})</f><v>{}</v></c>", r.below(99)),
                    6 => format!(
                        "<c{rf}><f t=\"shared\" ref=\"A1:F9\" si=\"{}\">A{row}*$B$1+C:C</f><v>1</v></c>",
                        r.below(3)
                    ),
                    7 => format!("<c{rf}><f t=\"shared\" si=\"{}\"/><v>2</v></c>", r.below(3)),
                    _ => format!("<c{rf} t=\"str\"><f>\"a\"&amp;\"b\"</f><v>ab</v></c>"),
                };
                data.push_str(&c);
            }
            data.push_str("</row>");
        }
        sheets.push((format!("S{s} {}", words(r)), data));
    }
    let refs: Vec<(&str, &str)> = sheets
        .iter()
        .map(|(a, b)| (a.as_str(), b.as_str()))
        .collect();
    xlsx_entries(&refs, &sst)
}

fn docx_run(r: &mut Rng) -> String {
    match r.below(8) {
        0 => "<w:r><w:tab/></w:r>".to_string(),
        1 => "<w:r><w:br/></w:r>".to_string(),
        2 => format!("<w:ins w:id=\"1\"><w:r><w:t>{}</w:t></w:r></w:ins>", x(&words(r))),
        3 => format!("<w:del w:id=\"2\"><w:r><w:delText>{}</w:delText></w:r></w:del>", x(&words(r))),
        4 => format!(
            "<w:r><w:pict><v:shape><v:textbox><w:txbxContent>{}</w:txbxContent></v:textbox></v:shape></w:pict></w:r>",
            wp(&words(r))
        ),
        5 => format!(
            "<w:r><mc:AlternateContent><mc:Choice><w:t>{0}</w:t></mc:Choice><mc:Fallback><w:t>{0}</w:t></mc:Fallback></mc:AlternateContent></w:r>",
            x(&words(r))
        ),
        _ => format!("<w:r><w:t xml:space=\"preserve\">{}</w:t></w:r>", x(&words(r))),
    }
}

fn docx_para(r: &mut Rng) -> String {
    let ppr = match r.below(5) {
        0 => "<w:pPr><w:pStyle w:val=\"Heading1\"/></w:pPr>".to_string(),
        1 => "<w:pPr><w:numPr><w:numId w:val=\"1\"/></w:numPr></w:pPr>".to_string(),
        2 => "<w:pPr><w:pStyle w:val=\"Sub\"/><w:outlineLvl w:val=\"3\"/></w:pPr>".to_string(),
        _ => String::new(),
    };
    let runs: String = (0..1 + r.below(4)).map(|_| docx_run(r)).collect();
    format!("<w:p>{ppr}{runs}</w:p>")
}

fn docx_table(r: &mut Rng, depth: usize) -> String {
    let mut t = String::from("<w:tbl>");
    for _ in 0..1 + r.below(3) {
        t.push_str("<w:tr>");
        for _ in 0..1 + r.below(3) {
            t.push_str("<w:tc>");
            if depth < 2 && r.chance(1, 5) {
                t.push_str(&docx_table(r, depth + 1));
            }
            t.push_str(&docx_para(r));
            t.push_str("</w:tc>");
        }
        t.push_str("</w:tr>");
    }
    t.push_str("</w:tbl>");
    t
}

fn gen_docx(r: &mut Rng) -> Vec<Entry> {
    let mut body = String::new();
    for _ in 0..1 + r.below(10) {
        if r.chance(1, 5) {
            body.push_str(&docx_table(r, 0));
        } else {
            body.push_str(&docx_para(r));
        }
    }
    let styles = "<w:style w:type=\"paragraph\" w:styleId=\"Heading1\"><w:name w:val=\"heading 1\"/></w:style><w:style w:styleId=\"Sub\"><w:basedOn w:val=\"Heading1\"/></w:style><w:style w:styleId=\"Loop\"><w:basedOn w:val=\"Loop\"/></w:style>";
    vec![
        entry("[Content_Types].xml", "<Types/>"),
        entry("_rels/.rels", package_rels("word/document.xml")),
        entry(
            "word/document.xml",
            format!(
                "<?xml version=\"1.0\"?><w:document xmlns:w=\"{NS_W}\" xmlns:mc=\"http://schemas.openxmlformats.org/markup-compatibility/2006\" xmlns:v=\"urn:schemas-microsoft-com:vml\"><w:body>{body}<w:sectPr/></w:body></w:document>"
            ),
        ),
        entry(
            "word/styles.xml",
            format!("<?xml version=\"1.0\"?><w:styles xmlns:w=\"{NS_W}\">{styles}</w:styles>"),
        ),
    ]
}

fn odf_entries(mime: &str, body: &str) -> Vec<Entry> {
    let mut m = entry("mimetype", mime);
    m.deflate = false;
    vec![
        m,
        entry(
            "content.xml",
            format!("<?xml version=\"1.0\"?><office:document-content {ODF_NS} xmlns:style=\"urn:oasis:names:tc:opendocument:xmlns:style:1.0\"><office:automatic-styles><style:style style:name=\"P1\" style:parent-style-name=\"Heading_20_2\"/></office:automatic-styles><office:body>{body}</office:body></office:document-content>"),
        ),
        entry(
            "styles.xml",
            format!("<?xml version=\"1.0\"?><office:document-styles {ODF_NS} xmlns:style=\"urn:oasis:names:tc:opendocument:xmlns:style:1.0\"><office:styles><style:style style:name=\"Heading_20_2\" style:default-outline-level=\"2\"/></office:styles></office:document-styles>"),
        ),
        entry(
            "META-INF/manifest.xml",
            "<manifest:manifest xmlns:manifest=\"urn:oasis:names:tc:opendocument:xmlns:manifest:1.0\"><manifest:file-entry manifest:full-path=\"/\"/></manifest:manifest>",
        ),
    ]
}

fn odf_para(r: &mut Rng) -> String {
    let inner = match r.below(6) {
        0 => format!(
            "{}<text:s text:c=\"{}\"/>{}",
            x(&words(r)),
            r.below(5),
            x(&words(r))
        ),
        1 => format!("{}<text:tab/><text:line-break/>", x(&words(r))),
        2 => format!(
            "<text:span>{}</text:span><office:annotation><text:p>note</text:p></office:annotation>",
            x(&words(r))
        ),
        _ => x(&words(r)),
    };
    match r.below(5) {
        0 => format!(
            "<text:h text:outline-level=\"{}\">{inner}</text:h>",
            1 + r.below(3)
        ),
        1 => format!("<text:p text:style-name=\"P1\">{inner}</text:p>"),
        2 => format!(
            "<text:list><text:list-item><text:p>{inner}</text:p></text:list-item></text:list>"
        ),
        _ => format!("<text:p>{inner}</text:p>"),
    }
}

fn gen_odt(r: &mut Rng) -> Vec<Entry> {
    let mut body = String::from("<office:text>");
    for _ in 0..1 + r.below(10) {
        if r.chance(1, 5) {
            body.push_str("<table:table>");
            for _ in 0..1 + r.below(3) {
                body.push_str("<table:table-row>");
                for _ in 0..1 + r.below(3) {
                    if r.chance(1, 4) {
                        body.push_str("<table:covered-table-cell/>");
                    } else {
                        body.push_str(&format!(
                            "<table:table-cell>{}</table:table-cell>",
                            odf_para(r)
                        ));
                    }
                }
                body.push_str("</table:table-row>");
            }
            body.push_str("</table:table>");
        } else {
            body.push_str(&odf_para(r));
        }
    }
    body.push_str("</office:text>");
    odf_entries("application/vnd.oasis.opendocument.text", &body)
}

fn gen_ods(r: &mut Rng) -> Vec<Entry> {
    let mut body = String::from("<office:spreadsheet>");
    for s in 0..1 + r.below(3) {
        body.push_str(&format!("<table:table table:name=\"T{s}\">"));
        for _ in 0..1 + r.below(6) {
            let rep = if r.chance(1, 4) {
                format!(" table:number-rows-repeated=\"{}\"", 1 + r.below(4))
            } else {
                String::new()
            };
            body.push_str(&format!("<table:table-row{rep}>"));
            for _ in 0..1 + r.below(5) {
                let crep = if r.chance(1, 4) {
                    format!(" table:number-columns-repeated=\"{}\"", 1 + r.below(4))
                } else {
                    String::new()
                };
                let c = match r.below(7) {
                    0 => format!("<table:table-cell{crep} office:value-type=\"float\" office:value=\"{}\"><text:p>{0}</text:p></table:table-cell>", r.below(100)),
                    1 => format!("<table:table-cell{crep} office:value-type=\"string\">{}</table:table-cell>", odf_para(r)),
                    2 => format!("<table:table-cell{crep} table:formula=\"of:=[.A1]+1\" office:value-type=\"float\" office:value=\"2\"/>"),
                    3 => "<table:covered-table-cell/>".to_string(),
                    4 => format!("<table:table-cell{crep} office:value-type=\"date\" office:date-value=\"2026-12-25\"/>"),
                    5 => format!("<table:table-cell{crep}/>"),
                    _ => "<table:table-cell table:formula=\"of:=1/0\" office:value-type=\"\" calcext:value-type=\"error\"><text:p>#DIV/0!</text:p></table:table-cell>".to_string(),
                };
                body.push_str(&c);
            }
            body.push_str("</table:table-row>");
        }
        body.push_str("</table:table>");
    }
    body.push_str("</office:spreadsheet>");
    odf_entries("application/vnd.oasis.opendocument.spreadsheet", &body)
}

/// Element names worth repeating, nesting and splicing, per format.
const TAGS_X: &[&str] = &[
    "<c><v>1</v></c>",
    "<c/>",
    "<row/>",
    "<row>",
    "</row>",
    "<c t=\"s\"><v>0</v></c>",
    "<si/>",
    "<si><t>a</t></si>",
    "<f t=\"shared\" si=\"0\"/>",
    "<is><t>x</t></is>",
    "<sheet name=\"n\" r:id=\"rId1\"/>",
    "<Relationship/>",
    "<Relationship Id=\"rId1\" Type=\"x/worksheet\" Target=\"worksheets/sheet1.xml\"/>",
    "<rPh><t>p</t></rPh>",
    "<c r=\"XFD1048576\"><v>9</v></c>",
    "<c r=\"A1\"><f>A1</f></c>",
];
const TAGS_W: &[&str] = &[
    "<w:p/>",
    "<w:p>",
    "</w:p>",
    "<w:tc/>",
    "<w:tc>",
    "</w:tc>",
    "<w:tr>",
    "</w:tr>",
    "<w:tbl>",
    "</w:tbl>",
    "<w:r><w:t>a</w:t></w:r>",
    "<w:tab/>",
    "<w:br/>",
    "<w:r>",
    "<w:t>",
    "<w:txbxContent>",
    "<w:del>",
    "<mc:Fallback>",
    "<w:style w:styleId=\"Z\"><w:basedOn w:val=\"Z\"/></w:style>",
    "<w:pStyle w:val=\"Heading1\"/>",
    "<w:numPr/>",
];
const TAGS_O: &[&str] = &[
    "<table:table/>", "<table:table>", "</table:table>", "<table:table-row>", "</table:table-row>",
    "<table:table-cell/>", "<table:table-cell>", "</table:table-cell>", "<text:p/>", "<text:p>x</text:p>",
    "<text:s text:c=\"1024\"/>", "<table:table-cell table:number-columns-repeated=\"1000\"><text:p>z</text:p></table:table-cell>",
    "<table:table-row table:number-rows-repeated=\"1000000\">", "<text:h>", "<text:list-item>",
    "<office:annotation>", "<style:style style:name=\"Q\" style:parent-style-name=\"Q\"/>",
    "<table:covered-table-cell/>", "<text:line-break/>",
];
const PIECES: &[&str] = &[
    "<",
    ">",
    "&",
    "&amp;",
    "&#0;",
    "&#xD800;",
    "&bogus;",
    "\"",
    "'",
    "/",
    "]]>",
    "<![CDATA[x]]>",
    "<!DOCTYPE x [<!ENTITY a \"aaaa\">]>",
    "&a;",
    "<?pi x?>",
    "<!-- c -->",
    "\u{0}",
    "\u{FFFE}",
    " r=\"A0\"",
    " si=\"4294967296\"",
    " c=\"-1\"",
    " table:number-columns-repeated=\"18446744073709551615\"",
];

/// Byte offset of a random char boundary in `s`.
fn boundary(r: &mut Rng, s: &str) -> usize {
    if s.is_empty() {
        return 0;
    }
    let mut at = r.below(s.len() + 1);
    while !s.is_char_boundary(at) {
        at -= 1;
    }
    at
}

/// Repetition count with a long tail: mostly small, sometimes 10^4..10^5.
fn reps(r: &mut Rng) -> usize {
    match r.below(10) {
        0..=5 => 1 + r.below(8),
        6 | 7 => 10 + r.below(300),
        8 => 1000 + r.below(9000),
        _ => 10_000 + r.below(90_000),
    }
}

fn mutate_xml(r: &mut Rng, s: &mut String, tags: &[&str]) {
    let at = boundary(r, s);
    match r.below(9) {
        0 | 1 => {
            let t = *r.pick(tags);
            let n = reps(r);
            s.insert_str(at, &t.repeat(n));
        }
        2 => {
            // Nest one element n deep.
            let t = *r.pick(tags);
            if let Some(name) = t
                .strip_prefix('<')
                .and_then(|t| t.split([' ', '>', '/']).next())
            {
                if !name.is_empty() {
                    let n = 1 + r.below(400);
                    let open = format!("<{name}>").repeat(n);
                    let close = format!("</{name}>").repeat(n);
                    s.insert_str(at, &format!("{open}{close}"));
                }
            }
        }
        3 => s.truncate(at),
        4 => {
            let p = *r.pick(PIECES);
            s.insert_str(at, p);
        }
        5 => {
            let end = (at + 1 + r.below(64)).min(s.len());
            let mut end = end;
            while !s.is_char_boundary(end) {
                end -= 1;
            }
            s.replace_range(at..end, "");
        }
        6 => {
            // A huge or odd number where a number was.
            if let Some(i) = s[at..].find(|c: char| c.is_ascii_digit()).map(|i| i + at) {
                let j = s[i..]
                    .find(|c: char| !c.is_ascii_digit())
                    .map_or(s.len(), |j| j + i);
                let v = *r.pick(&[
                    "0",
                    "4294967295",
                    "4294967296",
                    "18446744073709551616",
                    "-1",
                    "99999999999999999999",
                    "1e9",
                ]);
                s.replace_range(i..j, v);
            }
        }
        7 => {
            // Copy a chunk of the part somewhere else.
            let a = boundary(r, s);
            let mut b = (a + r.below(200)).min(s.len());
            while !s.is_char_boundary(b) {
                b -= 1;
            }
            let chunk = s[a..b].to_string();
            let at = boundary(r, s);
            s.insert_str(at, &chunk.repeat(1 + r.below(50)));
        }
        _ => {
            let t = *r.pick(tags);
            s.insert_str(at, t);
        }
    }
}

pub(crate) struct Case {
    pub(crate) base: Vec<u8>,
    pub(crate) mutated: Vec<u8>,
    xml_bytes: usize,
    what: String,
}

pub(crate) fn gen_case(seed: u64) -> Case {
    let mut r = Rng::new(seed);
    let fmt = r.below(4);
    let mut e = match fmt {
        0 => gen_xlsx(&mut r),
        1 => gen_docx(&mut r),
        2 => gen_ods(&mut r),
        _ => gen_odt(&mut r),
    };
    let tags = match fmt {
        0 => TAGS_X,
        1 => TAGS_W,
        _ => TAGS_O,
    };
    let base = zip_of(&e);
    let mut what = format!("fmt={fmt}");
    for _ in 0..1 + r.below(3) {
        let k = r.below(e.len());
        if e[k].name == "mimetype" && !r.chance(1, 10) {
            continue;
        }
        let mut s = String::from_utf8_lossy(&e[k].data).into_owned();
        mutate_xml(&mut r, &mut s, tags);
        what.push_str(&format!(" {}:{}", e[k].name, s.len()));
        e[k].data = s.into_bytes();
    }
    if r.chance(1, 20) {
        let k = r.below(e.len());
        e[k].declared = Some(r.next() as u32);
        what.push_str(" declared");
    }
    if r.chance(1, 40) {
        let k = r.below(e.len());
        e[k].encrypted = true;
        what.push_str(" encrypted");
    }
    if r.chance(1, 20) {
        let k = r.below(e.len());
        e[k].name = e[k].name.to_ascii_uppercase();
        what.push_str(" upper");
    }
    if r.chance(1, 20) {
        let k = r.below(e.len());
        let dup = Entry {
            name: e[k].name.clone(),
            data: e[k].data.clone(),
            deflate: e[k].deflate,
            declared: None,
            encrypted: false,
        };
        e.push(dup);
        what.push_str(" dup");
    }
    let xml_bytes: usize = e.iter().map(|x| x.data.len()).sum();
    let mut mutated = zip_of(&e);
    if r.chance(1, 8) {
        for _ in 0..1 + r.below(4) {
            let i = r.below(mutated.len());
            mutated[i] = r.next() as u8;
        }
        what.push_str(" flipped");
    }
    if r.chance(1, 20) {
        let n = r.below(mutated.len());
        mutated.truncate(n);
        what.push_str(" cut");
    }
    Case {
        base,
        mutated,
        xml_bytes,
        what,
    }
}

fn check_json(s: &str) -> Result<Value, String> {
    let v: Value = serde_json::from_str(s).map_err(|e| format!("invalid JSON: {e}"))?;
    match v["ok"].as_bool() {
        Some(true) => {}
        Some(false) => {
            let c = v["code"].as_str().unwrap_or("");
            const CODES: &[&str] = &[
                "empty",
                "encrypted",
                "legacy_format",
                "not_office",
                "unsupported",
                "too_large",
                "malformed",
                "kind_mismatch",
            ];
            if !CODES.contains(&c) || v["error"].as_str().unwrap_or("").is_empty() {
                return Err(format!("bad error object: {}", &s[..s.len().min(300)]));
            }
        }
        None => return Err("no ok field".into()),
    }
    Ok(v)
}

/// Counts and segments of an ok diff must agree with the listing.
fn check_diff(v: &Value) -> Result<(), String> {
    if v["ok"] != true {
        return Ok(());
    }
    let n = v["change_count"].as_u64().unwrap_or(u64::MAX);
    let listed = v["listed"].as_u64().unwrap_or(u64::MAX);
    if listed > n.max(listed)
        || (v["truncated"] == false && v["kind"] == "spreadsheet" && listed != n)
    {
        return Err(format!("listed {listed} vs change_count {n}"));
    }
    if v["kind"] == "spreadsheet" {
        let sum: u64 = v["sheets"].as_array().map_or(0, |a| {
            a.iter()
                .map(|s| s["change_count"].as_u64().unwrap_or(0))
                .sum()
        });
        if sum != n {
            return Err(format!("sheet counts {sum} != {n}"));
        }
    } else {
        let a = v["added"].as_u64().unwrap_or(0)
            + v["removed"].as_u64().unwrap_or(0)
            + v["modified"].as_u64().unwrap_or(0);
        if a != n {
            return Err(format!("added+removed+modified {a} != {n}"));
        }
        for e in v["entries"].as_array().into_iter().flatten() {
            if e["op"] == "modified" {
                let segs = e["segments"].as_array().cloned().unwrap_or_default();
                let o: String = segs
                    .iter()
                    .filter(|s| s["op"] != "added")
                    .map(|s| s["text"].as_str().unwrap_or(""))
                    .collect();
                let nn: String = segs
                    .iter()
                    .filter(|s| s["op"] != "removed")
                    .map(|s| s["text"].as_str().unwrap_or(""))
                    .collect();
                if o != e["old_text"].as_str().unwrap_or("")
                    || nn != e["text"].as_str().unwrap_or("")
                {
                    return Err("segments do not rebuild the texts".into());
                }
            }
        }
    }
    Ok(())
}

/// One case: parse peak, read JSON, diff JSON both ways, time.
fn run_case(seed: u64, lim: &Limits, case_time: Duration, t: &mut crate::fuzz::Tally) {
    let c = gen_case(seed);
    let started = Instant::now();
    let res = std::panic::catch_unwind(std::panic::AssertUnwindSafe(|| {
        let (_, peak) = peak_of(|| parse(&c.mutated, lim));
        let read = read_json(&c.mutated, 0, 0, lim);
        let d1 = diff_json(&c.base, &c.mutated, 0, lim);
        let d2 = diff_json(&c.mutated, &c.base, 0, lim);
        (peak, read, d1, d2)
    }));
    let el = started.elapsed();
    let label = format!("{} xml={}", c.what, c.xml_bytes);
    match res {
        Err(_) => t.fail("panic", seed, &label, String::new()),
        Ok((peak, read, d1, d2)) => {
            if peak > mem_bound(&c, lim) {
                t.fail(
                    "memory",
                    seed,
                    &label,
                    format!("peak {peak} bytes for {} bytes of XML", c.xml_bytes),
                );
            }
            for (which, s) in [("read", &read), ("diff", &d1), ("diff-rev", &d2)] {
                match check_json(s) {
                    Err(e) => t.fail(&format!("{which} json"), seed, &label, e),
                    Ok(v) if which != "read" => {
                        if let Err(e) = check_diff(&v) {
                            t.fail(&format!("{which} counts"), seed, &label, e);
                        }
                        t.note(&format!("{which} {}", v["code"].as_str().unwrap_or("ok")));
                    }
                    Ok(v) => t.note(&format!("read {}", v["code"].as_str().unwrap_or("ok"))),
                }
            }
            if el > case_time {
                t.fail("slow", seed, &label, format!("{el:.2?}"));
            }
        }
    }
    t.cases += 1;
}

fn fuzz_limits() -> Limits {
    // Small enough that every guard is reachable from a few MB of XML.
    Limits {
        max_total: 16 << 20,
        max_text: 16 << 20,
        max_cells: 400_000,
        max_items: 200_000,
        diff_time: Duration::from_secs(1),
        max_output: 8 << 20,
        ..Limits::default()
    }
}

fn run_fuzz(cases: u64, secs: Option<u64>, case_time: Duration) -> crate::fuzz::Tally {
    let base = env_u64("NP_OFFICE_FUZZ_SEED").unwrap_or(0x0FF1_CE00);
    let lim = fuzz_limits();
    let mut t = crate::fuzz::Tally::default();
    let deadline = secs.map(|s| Instant::now() + Duration::from_secs(s));
    let prev = std::panic::take_hook();
    std::panic::set_hook(Box::new(|_| {}));
    for i in 0..cases {
        if deadline.is_some_and(|d| Instant::now() > d) {
            break;
        }
        let seed = if cases == 1 {
            base
        } else {
            crate::fuzz::case_seed(base, i)
        };
        run_case(seed, &lim, case_time, &mut t);
    }
    std::panic::set_hook(prev);
    t
}

/// Quick run inside `cargo test`.
#[test]
fn fuzz_office_quick() {
    let started = Instant::now();
    let n = env_u64("NP_OFFICE_FUZZ_CASES").unwrap_or(300);
    let t = run_fuzz(n, None, Duration::from_secs(20));
    let report = t.report("office fuzz (quick)", started);
    println!("{report}");
    assert!(t.examples.is_empty(), "{report}");
}

/// Long run: NP_OFFICE_FUZZ_SECS (default 600) of cases, release build.
#[test]
#[ignore]
fn fuzz_office_long() {
    let started = Instant::now();
    let secs = env_u64("NP_OFFICE_FUZZ_SECS").unwrap_or(600);
    let t = run_fuzz(u64::MAX, Some(secs), Duration::from_secs(5));
    let report = t.report("office fuzz (long)", started);
    println!("{report}");
    assert!(t.examples.is_empty(), "{report}");
}

/// Writes one case (NP_OFFICE_FUZZ_SEED) as base.zip and mutated.zip into
/// NP_OFFICE_FUZZ_DUMP, to minimize a failure by hand.
#[test]
#[ignore]
fn fuzz_office_dump() {
    let (Some(seed), Ok(dir)) = (
        env_u64("NP_OFFICE_FUZZ_SEED"),
        std::env::var("NP_OFFICE_FUZZ_DUMP"),
    ) else {
        return;
    };
    let c = gen_case(seed);
    let dir = std::path::Path::new(&dir);
    std::fs::write(dir.join("base.zip"), &c.base).unwrap();
    std::fs::write(dir.join("mutated.zip"), &c.mutated).unwrap();
    let (_, peak) = peak_of(|| parse(&c.mutated, &fuzz_limits()));
    println!("{} xml={} peak={peak}", c.what, c.xml_bytes);
}
