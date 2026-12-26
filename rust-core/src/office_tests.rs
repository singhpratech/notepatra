// SPDX-License-Identifier: GPL-3.0-or-later

//! Tests for office.rs. Every fixture is built here in code (a tiny zip
//! writer over flate2), so no binary files are committed.

use super::*;
use serde_json::Value;
use std::io::Write as _;

#[path = "office_fuzz.rs"]
pub(crate) mod fuzz;

// ── Fixture builders ───────────────────────────────────────

struct Entry {
    name: String,
    data: Vec<u8>,
    deflate: bool,
    /// Uncompressed size written into the headers instead of the real one.
    declared: Option<u32>,
    /// Set the "encrypted" flag bit.
    encrypted: bool,
}

fn entry(name: &str, data: impl Into<Vec<u8>>) -> Entry {
    Entry {
        name: name.to_string(),
        data: data.into(),
        deflate: true,
        declared: None,
        encrypted: false,
    }
}

fn zip_of(entries: &[Entry]) -> Vec<u8> {
    let mut out = Vec::new();
    let mut central = Vec::new();
    for e in entries {
        let mut crc = flate2::Crc::new();
        crc.update(&e.data);
        let crc = crc.sum();
        let body = if e.deflate {
            let mut enc =
                flate2::write::DeflateEncoder::new(Vec::new(), flate2::Compression::default());
            enc.write_all(&e.data).unwrap();
            enc.finish().unwrap()
        } else {
            e.data.clone()
        };
        let method: u16 = if e.deflate { 8 } else { 0 };
        let flags: u16 = 0x0800 | u16::from(e.encrypted);
        let usize_ = e.declared.unwrap_or(e.data.len() as u32);
        let offset = out.len() as u32;
        let name = e.name.as_bytes();
        // Local file header.
        out.extend_from_slice(&0x0403_4b50u32.to_le_bytes());
        out.extend_from_slice(&20u16.to_le_bytes());
        out.extend_from_slice(&flags.to_le_bytes());
        out.extend_from_slice(&method.to_le_bytes());
        out.extend_from_slice(&0u16.to_le_bytes()); // time
        out.extend_from_slice(&0x21u16.to_le_bytes()); // date
        out.extend_from_slice(&crc.to_le_bytes());
        out.extend_from_slice(&(body.len() as u32).to_le_bytes());
        out.extend_from_slice(&usize_.to_le_bytes());
        out.extend_from_slice(&(name.len() as u16).to_le_bytes());
        out.extend_from_slice(&0u16.to_le_bytes());
        out.extend_from_slice(name);
        out.extend_from_slice(&body);
        // Central directory record.
        central.extend_from_slice(&0x0201_4b50u32.to_le_bytes());
        central.extend_from_slice(&20u16.to_le_bytes());
        central.extend_from_slice(&20u16.to_le_bytes());
        central.extend_from_slice(&flags.to_le_bytes());
        central.extend_from_slice(&method.to_le_bytes());
        central.extend_from_slice(&0u16.to_le_bytes());
        central.extend_from_slice(&0x21u16.to_le_bytes());
        central.extend_from_slice(&crc.to_le_bytes());
        central.extend_from_slice(&(body.len() as u32).to_le_bytes());
        central.extend_from_slice(&usize_.to_le_bytes());
        central.extend_from_slice(&(name.len() as u16).to_le_bytes());
        central.extend_from_slice(&[0u8; 8]); // extra, comment, disk, int attr
        central.extend_from_slice(&0u32.to_le_bytes()); // ext attr
        central.extend_from_slice(&offset.to_le_bytes());
        central.extend_from_slice(name);
    }
    let cd_off = out.len() as u32;
    out.extend_from_slice(&central);
    out.extend_from_slice(&0x0605_4b50u32.to_le_bytes());
    out.extend_from_slice(&[0u8; 4]);
    out.extend_from_slice(&(entries.len() as u16).to_le_bytes());
    out.extend_from_slice(&(entries.len() as u16).to_le_bytes());
    out.extend_from_slice(&(central.len() as u32).to_le_bytes());
    out.extend_from_slice(&cd_off.to_le_bytes());
    out.extend_from_slice(&0u16.to_le_bytes());
    out
}

fn esc(s: &str) -> String {
    s.replace('&', "&amp;")
        .replace('<', "&lt;")
        .replace('>', "&gt;")
        .replace('"', "&quot;")
}

const NS_MAIN: &str = "http://schemas.openxmlformats.org/spreadsheetml/2006/main";
const NS_REL: &str = "http://schemas.openxmlformats.org/officeDocument/2006/relationships";
const NS_W: &str = "http://schemas.openxmlformats.org/wordprocessingml/2006/main";

fn package_rels(target: &str) -> String {
    format!(
        "<?xml version=\"1.0\" encoding=\"UTF-8\"?><Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\"><Relationship Id=\"rId1\" Type=\"{NS_REL}/officeDocument\" Target=\"{target}\"/></Relationships>"
    )
}

/// Shared string item with plain text.
fn si(s: &str) -> String {
    format!("<t>{}</t>", esc(s))
}

/// An .xlsx: sheets are (name, <sheetData> inner XML); sst holds raw <si>
/// inner XML.
fn xlsx_entries(sheets: &[(&str, &str)], sst: &[String]) -> Vec<Entry> {
    let mut wb = format!(
        "<?xml version=\"1.0\"?><workbook xmlns=\"{NS_MAIN}\" xmlns:r=\"{NS_REL}\"><sheets>"
    );
    let mut rels = String::from("<?xml version=\"1.0\"?><Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">");
    let mut entries = vec![
        entry("[Content_Types].xml", "<Types/>"),
        entry("_rels/.rels", package_rels("xl/workbook.xml")),
    ];
    for (i, (name, data)) in sheets.iter().enumerate() {
        let n = i + 1;
        wb.push_str(&format!(
            "<sheet name=\"{}\" sheetId=\"{n}\" r:id=\"rId{n}\"/>",
            esc(name)
        ));
        rels.push_str(&format!(
            "<Relationship Id=\"rId{n}\" Type=\"{NS_REL}/worksheet\" Target=\"worksheets/sheet{n}.xml\"/>"
        ));
        entries.push(entry(
            &format!("xl/worksheets/sheet{n}.xml"),
            format!("<?xml version=\"1.0\"?><worksheet xmlns=\"{NS_MAIN}\"><sheetData>{data}</sheetData></worksheet>"),
        ));
    }
    wb.push_str("</sheets></workbook>");
    rels.push_str(&format!(
        "<Relationship Id=\"rIdS\" Type=\"{NS_REL}/sharedStrings\" Target=\"sharedStrings.xml\"/></Relationships>"
    ));
    let mut sx = format!(
        "<?xml version=\"1.0\"?><sst xmlns=\"{NS_MAIN}\" count=\"{0}\" uniqueCount=\"{0}\">",
        sst.len()
    );
    for s in sst {
        sx.push_str(&format!("<si>{s}</si>"));
    }
    sx.push_str("</sst>");
    entries.push(entry("xl/workbook.xml", wb));
    entries.push(entry("xl/_rels/workbook.xml.rels", rels));
    entries.push(entry("xl/sharedStrings.xml", sx));
    entries
}

fn xlsx(sheets: &[(&str, &str)], sst: &[String]) -> Vec<u8> {
    zip_of(&xlsx_entries(sheets, sst))
}

/// A row of numeric cells: (ref, value).
fn num_row(r: u32, cells: &[(&str, &str)]) -> String {
    let mut s = format!("<row r=\"{r}\">");
    for (rf, v) in cells {
        s.push_str(&format!("<c r=\"{rf}\"><v>{v}</v></c>"));
    }
    s.push_str("</row>");
    s
}

fn docx_with(body: &str, styles: Option<&str>) -> Vec<u8> {
    let mut entries = vec![
        entry("[Content_Types].xml", "<Types/>"),
        entry("_rels/.rels", package_rels("word/document.xml")),
        entry(
            "word/document.xml",
            format!(
                "<?xml version=\"1.0\"?><w:document xmlns:w=\"{NS_W}\" xmlns:mc=\"http://schemas.openxmlformats.org/markup-compatibility/2006\" xmlns:a=\"http://schemas.openxmlformats.org/drawingml/2006/main\"><w:body>{body}<w:sectPr/></w:body></w:document>"
            ),
        ),
    ];
    if let Some(st) = styles {
        entries.push(entry(
            "word/styles.xml",
            format!("<?xml version=\"1.0\"?><w:styles xmlns:w=\"{NS_W}\">{st}</w:styles>"),
        ));
    }
    zip_of(&entries)
}

fn docx(body: &str) -> Vec<u8> {
    docx_with(body, None)
}

fn wp(text: &str) -> String {
    format!(
        "<w:p><w:r><w:t xml:space=\"preserve\">{}</w:t></w:r></w:p>",
        esc(text)
    )
}

fn docx_paras(paras: &[&str]) -> Vec<u8> {
    docx(&paras.iter().map(|p| wp(p)).collect::<String>())
}

const ODF_NS: &str = "xmlns:office=\"urn:oasis:names:tc:opendocument:xmlns:office:1.0\" xmlns:table=\"urn:oasis:names:tc:opendocument:xmlns:table:1.0\" xmlns:text=\"urn:oasis:names:tc:opendocument:xmlns:text:1.0\" xmlns:calcext=\"urn:org:documentfoundation:names:experimental:calc:xmlns:calcext:1.0\"";

fn odf(mime: &str, body: &str, manifest_extra: &str) -> Vec<u8> {
    let mut m = entry("mimetype", mime);
    m.deflate = false;
    zip_of(&[
        m,
        entry(
            "content.xml",
            format!("<?xml version=\"1.0\"?><office:document-content {ODF_NS}><office:automatic-styles><text:p>not body</text:p></office:automatic-styles><office:body>{body}</office:body></office:document-content>"),
        ),
        entry(
            "META-INF/manifest.xml",
            format!("<?xml version=\"1.0\"?><manifest:manifest xmlns:manifest=\"urn:oasis:names:tc:opendocument:xmlns:manifest:1.0\"><manifest:file-entry manifest:full-path=\"content.xml\">{manifest_extra}</manifest:file-entry></manifest:manifest>"),
        ),
    ])
}

fn ods(tables: &str) -> Vec<u8> {
    odf(
        "application/vnd.oasis.opendocument.spreadsheet",
        &format!("<office:spreadsheet>{tables}</office:spreadsheet>"),
        "",
    )
}

fn odt(body: &str) -> Vec<u8> {
    odf(
        "application/vnd.oasis.opendocument.text",
        &format!("<office:text>{body}</office:text>"),
        "",
    )
}

// ── Helpers ────────────────────────────────────────────────

fn parse_out(s: &str) -> Value {
    serde_json::from_str(s).unwrap_or_else(|e| panic!("invalid JSON ({e}): {s}"))
}

fn diff_with(a: &[u8], b: &[u8], lim: &Limits) -> Value {
    parse_out(&diff_json(a, b, 0, lim))
}

fn diff(a: &[u8], b: &[u8]) -> Value {
    diff_with(a, b, &Limits::default())
}

fn read_with(a: &[u8], kind: i32, max: usize, lim: &Limits) -> Value {
    parse_out(&read_json(a, kind, max, lim))
}

fn read(a: &[u8]) -> Value {
    read_with(a, 0, 0, &Limits::default())
}

fn ok(v: &Value) -> &Value {
    assert_eq!(v["ok"], true, "expected ok: {v}");
    v
}

fn code(v: &Value) -> &str {
    assert_eq!(v["ok"], false, "expected an error: {v}");
    assert!(
        !v["error"].as_str().unwrap_or("").is_empty(),
        "error message must be set: {v}"
    );
    v["code"].as_str().unwrap()
}

/// (ref → (value, formula)) of the first sheet of a read result.
fn cells_of(v: &Value, sheet: usize) -> Vec<(String, String, Option<String>)> {
    v["sheets"][sheet]["cells"]
        .as_array()
        .unwrap()
        .iter()
        .map(|c| {
            (
                c["ref"].as_str().unwrap().to_string(),
                c["value"].as_str().unwrap().to_string(),
                c["formula"].as_str().map(str::to_string),
            )
        })
        .collect()
}

fn cell<'a>(
    cells: &'a [(String, String, Option<String>)],
    r: &str,
) -> Option<&'a (String, String, Option<String>)> {
    cells.iter().find(|c| c.0 == r)
}

fn items_of(v: &Value) -> Vec<(String, String)> {
    v["items"]
        .as_array()
        .unwrap()
        .iter()
        .map(|i| {
            (
                i["type"].as_str().unwrap().to_string(),
                i["text"].as_str().unwrap().to_string(),
            )
        })
        .collect()
}

// ── References and formulas ────────────────────────────────

#[test]
fn cell_refs_round_trip() {
    assert_eq!(col_name(1), "A");
    assert_eq!(col_name(26), "Z");
    assert_eq!(col_name(27), "AA");
    assert_eq!(col_name(702), "ZZ");
    assert_eq!(col_name(703), "AAA");
    assert_eq!(col_name(16_384), "XFD");
    assert_eq!(parse_ref("A1"), Some((1, 1)));
    assert_eq!(parse_ref("c4"), Some((4, 3)));
    assert_eq!(parse_ref("XFD1048576"), Some((1_048_576, 16_384)));
    for bad in [
        "XFE1", "A0", "A1048577", "ABCD1", "1A", "A", "", "A1B", "$A$1",
    ] {
        assert_eq!(parse_ref(bad), None, "{bad}");
    }
    for c in 1..=16_384u32 {
        assert_eq!(parse_ref(&cell_ref(7, c)), Some((7, c)));
    }
}

#[test]
fn shared_formulas_shift_like_excel() {
    let cases = [
        ("A1*2", 1, 0, "A2*2"),
        ("SUM($A$1:A1)", 2, 0, "SUM($A$1:A3)"),
        ("$A1+A$1", 1, 1, "$A2+B$1"),
        ("Sheet2!B3+'My Sheet'!C1", 1, 1, "Sheet2!C4+'My Sheet'!D2"),
        ("\"A1\"&A1", 1, 0, "\"A1\"&A2"),
        ("LOG10(A1)", 1, 0, "LOG10(A2)"),
        ("SUM(A:A)", 0, 1, "SUM(B:B)"),
        ("SUM($A:C)", 0, 1, "SUM($A:D)"),
        ("SUM(1:1)", 1, 0, "SUM(2:2)"),
        ("Table1[Col1]+A1", 1, 0, "Table1[Col1]+A2"),
        ("A1", -1, 0, "#REF!"),
        ("Z1", 0, 16_384, "#REF!"),
        ("TRUE+A1*1.5E+3", 2, 0, "TRUE+A3*1.5E+3"),
        ("'it''s'!A1&\"q\"\"A1\"", 1, 0, "'it''s'!A2&\"q\"\"A1\""),
        ("A1+ä", 1, 0, "A2+ä"),
        ("A1", 0, 0, "A1"),
    ];
    for (f, dr, dc, want) in cases {
        assert_eq!(shift_formula(f, dr, dc), want, "{f} by ({dr},{dc})");
    }
}

// ── Spreadsheets ───────────────────────────────────────────

#[test]
fn xlsx_reads_values_types_and_formulas() {
    let rich = "<r><t>Bold</t></r><r><t xml:space=\"preserve\"> text</t></r><rPh sb=\"0\" eb=\"1\"><t>ignored</t></rPh>".to_string();
    let data = r#"<row r="1"><c r="A1" t="s"><v>0</v></c><c r="B1"><v>3.5</v></c><c r="C1" t="b"><v>1</v></c><c r="D1" t="inlineStr"><is><t>in&amp;line</t></is></c><c r="E1" t="e"><v>#DIV/0!</v></c><c r="F1"><f>B1*2</f><v>7</v></c><c r="G1" t="str"><f>A1&amp;"x"</f><v>hellox</v></c><c r="H1" s="3"/><c r="I1" s="2"></c></row><row><c t="s"><v>1</v></c><c><v>5</v></c><c t="b"><v>0</v></c></row>"#;
    let v = read(&xlsx(&[("Data", data)], &[si("hello"), rich]));
    ok(&v);
    assert_eq!(v["kind"], "spreadsheet");
    assert_eq!(v["format"], "xlsx");
    assert_eq!(v["sheets"][0]["name"], "Data");
    let c = cells_of(&v, 0);
    let want: &[(&str, &str, Option<&str>)] = &[
        ("A1", "hello", None),
        ("B1", "3.5", None),
        ("C1", "TRUE", None),
        ("D1", "in&line", None),
        ("E1", "#DIV/0!", None),
        ("F1", "7", Some("B1*2")),
        ("G1", "hellox", Some("A1&\"x\"")),
        ("A2", "Bold text", None),
        ("B2", "5", None),
        ("C2", "FALSE", None),
    ];
    assert_eq!(c.len(), want.len(), "{c:?}");
    for (r, val, f) in want {
        let got = cell(&c, r).unwrap_or_else(|| panic!("missing {r}: {c:?}"));
        assert_eq!(got.1, *val, "{r}");
        assert_eq!(got.2.as_deref(), *f, "{r}");
    }
    assert_eq!(v["sheets"][0]["rows"], 2);
    assert_eq!(v["sheets"][0]["cols"], 7);
    assert_eq!(v["cell_count"], 10);
    assert_eq!(v["truncated"], false);
}

#[test]
fn xlsx_shared_formula_children_get_shifted_formulas() {
    let data = r#"<row r="1"><c r="A1"><v>1</v></c><c r="B1"><f t="shared" ref="B1:B3" si="0">A1*2</f><v>2</v></c></row><row r="2"><c r="A2"><v>2</v></c><c r="B2"><f t="shared" si="0"/><v>4</v></c></row><row r="3"><c r="A3"><v>3</v></c><c r="B3"><f t="shared" si="0"></f><v>6</v></c></row>"#;
    let v = read(&xlsx(&[("S", data)], &[]));
    let c = cells_of(ok(&v), 0);
    assert_eq!(cell(&c, "B1").unwrap().2.as_deref(), Some("A1*2"));
    assert_eq!(cell(&c, "B2").unwrap().2.as_deref(), Some("A2*2"));
    assert_eq!(cell(&c, "B3").unwrap().2.as_deref(), Some("A3*2"));
}

#[test]
fn xlsx_unsorted_and_duplicate_cells_are_normalised() {
    let data = r#"<row r="2"><c r="B2"><v>b</v></c></row><row r="1"><c r="A1"><v>a</v></c><c r="A1"><v>dup</v></c></row>"#;
    let v = read(&xlsx(&[("S", data)], &[]));
    let c = cells_of(ok(&v), 0);
    assert_eq!(c.len(), 2);
    assert_eq!(c[0].0, "A1");
    assert_eq!(c[1].0, "B2");
}

#[test]
fn xlsx_diff_lists_cell_changes_and_sheet_changes() {
    let old = xlsx(
        &[
            (
                "Data",
                r#"<row r="1"><c r="A1"><v>1</v></c><c r="B1"><v>2</v></c><c r="C1" t="s"><v>0</v></c><c r="D1"><f>A1+B1</f><v>3</v></c></row>"#,
            ),
            ("Old", &num_row(1, &[("A1", "9")])),
            ("Same", &num_row(1, &[("A1", "5")])),
        ],
        &[si("x")],
    );
    let new = xlsx(
        &[
            ("Same", &num_row(1, &[("A1", "5")])),
            (
                "Data",
                r#"<row r="1"><c r="A1"><v>1</v></c><c r="B1"><v>3</v></c><c r="D1"><f>A1*B1</f><v>3</v></c><c r="E1" t="s"><v>0</v></c></row>"#,
            ),
            ("New", &num_row(2, &[("B2", "7")])),
        ],
        &[si("added text")],
    );
    let v = diff(&old, &new);
    ok(&v);
    assert_eq!(v["kind"], "spreadsheet");
    assert_eq!(v["old_format"], "xlsx");
    let sheets = v["sheets"].as_array().unwrap();
    let names: Vec<&str> = sheets.iter().map(|s| s["name"].as_str().unwrap()).collect();
    assert_eq!(names, ["Same", "Data", "New", "Old"]);
    let st: Vec<&str> = sheets
        .iter()
        .map(|s| s["status"].as_str().unwrap())
        .collect();
    assert_eq!(st, ["unchanged", "changed", "added", "removed"]);
    assert_eq!(sheets[0]["old_index"], 2);
    assert_eq!(sheets[0]["new_index"], 0);
    assert!(sheets[2]["old_index"].is_null());
    assert!(sheets[3]["new_index"].is_null());

    let ch = sheets[1]["changes"].as_array().unwrap();
    let refs: Vec<&str> = ch.iter().map(|c| c["ref"].as_str().unwrap()).collect();
    assert_eq!(refs, ["B1", "C1", "D1", "E1"]);
    assert_eq!(ch[0]["type"], "modified");
    assert_eq!(ch[0]["old"], "2");
    assert_eq!(ch[0]["new"], "3");
    assert!(ch[0]["old_formula"].is_null());
    assert_eq!(ch[1]["type"], "removed");
    assert_eq!(ch[1]["old"], "x");
    assert!(ch[1]["new"].is_null());
    assert_eq!(
        ch[2]["type"], "modified",
        "formula change with the same value"
    );
    assert_eq!(ch[2]["old_formula"], "A1+B1");
    assert_eq!(ch[2]["new_formula"], "A1*B1");
    assert_eq!(ch[2]["old"], ch[2]["new"]);
    assert_eq!(ch[3]["type"], "added");
    assert_eq!(ch[3]["new"], "added text");
    assert_eq!(ch[3]["row"], 1);
    assert_eq!(ch[3]["col"], 5);

    assert_eq!(sheets[2]["changes"][0]["ref"], "B2");
    assert_eq!(sheets[2]["changes"][0]["type"], "added");
    assert_eq!(sheets[3]["changes"][0]["type"], "removed");
    assert_eq!(v["change_count"], 6);
    assert_eq!(v["sheets_added"], 1);
    assert_eq!(v["sheets_removed"], 1);
    assert_eq!(v["sheets_changed"], 1);
    assert_eq!(v["truncated"], false);
}

#[test]
fn xlsx_diff_identical_files_has_no_changes() {
    let a = xlsx(&[("S", &num_row(1, &[("A1", "1"), ("B1", "2")]))], &[]);
    let v = diff(&a, &a);
    ok(&v);
    assert_eq!(v["change_count"], 0);
    assert_eq!(v["sheets"][0]["status"], "unchanged");
}

#[test]
fn xlsx_diff_is_capped_but_counts_everything() {
    let mk = |delta: u32| {
        let mut rows = String::new();
        for r in 1..=6000u32 {
            rows.push_str(&num_row(r, &[(&format!("A{r}"), &(r + delta).to_string())]));
        }
        xlsx(&[("S", &rows)], &[])
    };
    let v = diff(&mk(0), &mk(1));
    ok(&v);
    assert_eq!(v["change_count"], 6000);
    assert_eq!(v["listed"], 5000);
    assert_eq!(v["max_changes"], 5000);
    assert_eq!(v["truncated"], true);
    assert_eq!(v["sheets"][0]["changes"].as_array().unwrap().len(), 5000);
    assert_eq!(v["sheets"][0]["change_count"], 6000);
    assert_eq!(v["sheets"][0]["modified"], 6000);
}

#[test]
fn xlsx_with_absolute_and_odd_relationship_targets() {
    let mut e = xlsx_entries(&[("S", &num_row(1, &[("A1", "1")]))], &[]);
    // Absolute target, and the sheet file renamed.
    for x in e.iter_mut() {
        if x.name == "xl/_rels/workbook.xml.rels" {
            x.data = String::from_utf8(x.data.clone())
                .unwrap()
                .replace(
                    "worksheets/sheet1.xml",
                    "/xl/worksheets/../worksheets/Data.xml",
                )
                .into_bytes();
        }
        if x.name == "xl/worksheets/sheet1.xml" {
            x.name = "xl/worksheets/data.XML".into();
        }
    }
    let v = read(&zip_of(&e));
    let c = cells_of(ok(&v), 0);
    assert_eq!(c.len(), 1, "case-insensitive part lookup: {v}");
}

#[test]
fn non_ascii_sheet_names_strings_and_word_changes() {
    let old = xlsx(
        &[(
            "बिक्री",
            r#"<row r="1"><c r="A1" t="s"><v>0</v></c><c r="B1" t="s"><v>1</v></c></row>"#,
        )],
        &[si("नमस्ते दुनिया"), si("你好世界")],
    );
    let new = xlsx(
        &[(
            "बिक्री",
            r#"<row r="1"><c r="A1" t="s"><v>0</v></c><c r="B1" t="s"><v>1</v></c></row>"#,
        )],
        &[si("नमस्ते भारत"), si("你好世界")],
    );
    let v = diff(&old, &new);
    ok(&v);
    assert_eq!(v["sheets"][0]["name"], "बिक्री");
    let ch = &v["sheets"][0]["changes"];
    assert_eq!(ch.as_array().unwrap().len(), 1);
    assert_eq!(ch[0]["old"], "नमस्ते दुनिया");
    assert_eq!(ch[0]["new"], "नमस्ते भारत");

    let d = diff(
        &docx_paras(&["नमस्ते दुनिया", "我喜欢苹果"]),
        &docx_paras(&["नमस्ते भारत", "我喜欢香蕉"]),
    );
    ok(&d);
    let e = d["entries"].as_array().unwrap();
    assert_eq!(e.len(), 2, "{d}");
    assert_eq!(e[0]["op"], "modified");
    let segs: Vec<(&str, &str)> = e[0]["segments"]
        .as_array()
        .unwrap()
        .iter()
        .map(|s| (s["op"].as_str().unwrap(), s["text"].as_str().unwrap()))
        .collect();
    assert_eq!(
        segs,
        [("equal", "नमस्ते "), ("removed", "दुनिया"), ("added", "भारत")],
        "combining marks stay inside their word"
    );
    assert_eq!(e[1]["op"], "modified");
    let segs: Vec<(&str, &str)> = e[1]["segments"]
        .as_array()
        .unwrap()
        .iter()
        .map(|s| (s["op"].as_str().unwrap(), s["text"].as_str().unwrap()))
        .collect();
    assert_eq!(
        segs,
        [("equal", "我喜欢"), ("removed", "苹果"), ("added", "香蕉")],
        "ideographs diff one by one"
    );
}

// ── Documents ──────────────────────────────────────────────

#[test]
fn docx_reads_paragraphs_headings_tables_lists() {
    let styles = r#"<w:style w:type="paragraph" w:styleId="Heading1"><w:name w:val="heading 1"/></w:style><w:style w:type="paragraph" w:styleId="berschrift2"><w:name w:val="heading 2"/><w:pPr><w:outlineLvl w:val="1"/></w:pPr></w:style><w:style w:type="paragraph" w:styleId="Normal"><w:name w:val="Normal"/><w:pPr><w:tabs><w:tab w:val="left" w:pos="720"/></w:tabs></w:pPr></w:style>"#;
    let body = r#"
<w:p><w:pPr><w:pStyle w:val="Heading1"/></w:pPr><w:r><w:t>Intro</w:t></w:r></w:p>
<w:p><w:pPr><w:pStyle w:val="berschrift2"/></w:pPr><w:r><w:t>Teil</w:t></w:r></w:p>
<w:p><w:pPr><w:outlineLvl w:val="2"/><w:tabs><w:tab w:val="left" w:pos="720"/></w:tabs></w:pPr><w:r><w:t>Direct</w:t></w:r></w:p>
<w:p><w:pPr><w:pStyle w:val="Normal"/></w:pPr><w:r><w:t xml:space="preserve">Hello </w:t></w:r><w:ins><w:r><w:t>new</w:t></w:r></w:ins><w:del><w:r><w:delText>old</w:delText></w:r></w:del><w:r><w:tab/><w:t>world</w:t><w:br/><w:t>x&lt;y</w:t></w:r><w:r><w:instrText>PAGE</w:instrText></w:r></w:p>
<w:p/>
<w:p><w:r><w:t xml:space="preserve">   </w:t></w:r></w:p>
<w:tbl><w:tr><w:tc><w:p><w:r><w:t>a</w:t></w:r></w:p><w:p><w:r><w:t>a2</w:t></w:r></w:p></w:tc><w:tc><w:p><w:r><w:t>b</w:t></w:r></w:p></w:tc><w:tc/></w:tr>
<w:tr><w:tc><w:p/></w:tc></w:tr>
<w:tr><w:tc><w:tbl><w:tr><w:tc><w:p><w:r><w:t>in1</w:t></w:r></w:p></w:tc><w:tc><w:p><w:r><w:t>in2</w:t></w:r></w:p></w:tc></w:tr></w:tbl></w:tc><w:tc><w:p><w:r><w:t>c</w:t></w:r></w:p></w:tc></w:tr></w:tbl>
<w:p><w:pPr><w:numPr><w:ilvl w:val="0"/><w:numId w:val="1"/></w:numPr></w:pPr><w:r><w:t>item</w:t></w:r></w:p>
<w:p><w:r><mc:AlternateContent><mc:Choice Requires="wps"><w:drawing><w:txbxContent><w:p><w:r><w:t>box</w:t></w:r></w:p></w:txbxContent><a:p><a:r><a:t>drawingml</a:t></a:r></a:p></w:drawing></mc:Choice><mc:Fallback><w:pict><w:txbxContent><w:p><w:r><w:t>box</w:t></w:r></w:p></w:txbxContent></w:pict></mc:Fallback></mc:AlternateContent></w:r><w:r><w:t>after</w:t></w:r></w:p>
<w:sdt><w:sdtContent><w:p><w:r><w:t>in sdt</w:t></w:r></w:p></w:sdtContent></w:sdt>
<w:p><w:moveFrom><w:r><w:t>moved away</w:t></w:r></w:moveFrom><w:r><w:t>kept</w:t></w:r></w:p>
"#;
    let v = read(&docx_with(body, Some(styles)));
    ok(&v);
    assert_eq!(v["kind"], "document");
    assert_eq!(v["format"], "docx");
    let items = items_of(&v);
    let want = [
        ("h", "Intro"),
        ("h", "Teil"),
        ("h", "Direct"),
        ("p", "Hello new\tworld\nx<y"),
        ("row", "a / a2 | b | "),
        ("row", "in1 | in2 | c"),
        ("li", "item"),
        ("p", "box after"),
        ("p", "in sdt"),
        ("p", "kept"),
    ];
    let got: Vec<(&str, &str)> = items
        .iter()
        .map(|(a, b)| (a.as_str(), b.as_str()))
        .collect();
    assert_eq!(got, want);
    assert_eq!(v["items"][0]["level"], 1);
    assert_eq!(v["items"][1]["level"], 2);
    assert_eq!(v["items"][2]["level"], 3);
    assert!(v["items"][3]["level"].is_null());
}

#[test]
fn docx_diff_add_remove_edit() {
    let old = docx(&format!(
        "<w:p><w:pPr><w:outlineLvl w:val=\"0\"/></w:pPr><w:r><w:t>Intro</w:t></w:r></w:p>{}{}{}",
        wp("The quick brown fox jumps"),
        wp("Delete me entirely"),
        wp("Same")
    ));
    let new = docx(&format!(
        "<w:p><w:pPr><w:outlineLvl w:val=\"0\"/></w:pPr><w:r><w:t>Intro</w:t></w:r></w:p>{}{}{}",
        wp("The quick red fox jumps"),
        wp("Same"),
        wp("Added paragraph")
    ));
    let v = diff(&old, &new);
    ok(&v);
    assert_eq!(v["kind"], "document");
    let e = v["entries"].as_array().unwrap();
    let ops: Vec<&str> = e.iter().map(|x| x["op"].as_str().unwrap()).collect();
    assert_eq!(
        ops,
        ["equal", "modified", "removed", "equal", "added"],
        "{v}"
    );
    assert_eq!(e[0]["type"], "h");
    assert_eq!(e[0]["level"], 1);
    assert_eq!(e[1]["old_text"], "The quick brown fox jumps");
    assert_eq!(e[1]["text"], "The quick red fox jumps");
    assert_eq!(e[1]["old_index"], 1);
    assert_eq!(e[1]["new_index"], 1);
    let segs: Vec<(&str, &str)> = e[1]["segments"]
        .as_array()
        .unwrap()
        .iter()
        .map(|s| (s["op"].as_str().unwrap(), s["text"].as_str().unwrap()))
        .collect();
    assert_eq!(
        segs,
        [
            ("equal", "The quick "),
            ("removed", "brown"),
            ("added", "red"),
            ("equal", " fox jumps")
        ]
    );
    assert_eq!(e[2]["text"], "Delete me entirely");
    assert_eq!(e[2]["old_index"], 2);
    assert!(e[2]["new_index"].is_null());
    assert_eq!(e[4]["text"], "Added paragraph");
    assert_eq!(e[4]["new_index"], 3);
    assert_eq!(v["added"], 1);
    assert_eq!(v["removed"], 1);
    assert_eq!(v["modified"], 1);
    assert_eq!(v["unchanged"], 2);
    assert_eq!(v["change_count"], 3);
}

#[test]
fn docx_diff_unrelated_rewrite_is_remove_plus_add() {
    let v = diff(
        &docx_paras(&["alpha beta gamma"]),
        &docx_paras(&["completely different words here"]),
    );
    let ops: Vec<&str> = v["entries"]
        .as_array()
        .unwrap()
        .iter()
        .map(|x| x["op"].as_str().unwrap())
        .collect();
    assert_eq!(ops, ["removed", "added"]);
}

#[test]
fn docx_heading_change_with_same_text_is_modified() {
    let old = docx(&wp("Title text"));
    let new = docx(
        "<w:p><w:pPr><w:outlineLvl w:val=\"0\"/></w:pPr><w:r><w:t>Title text</w:t></w:r></w:p>",
    );
    let v = diff(&old, &new);
    let e = &v["entries"][0];
    assert_eq!(e["op"], "modified");
    assert_eq!(e["type"], "h");
    assert_eq!(e["old_type"], "p");
}

#[test]
fn doc_diff_is_capped_but_counts_everything() {
    let a: Vec<String> = (0..300).map(|i| format!("para {i}")).collect();
    let refs: Vec<&str> = a.iter().map(String::as_str).collect();
    let lim = Limits {
        max_doc_entries: 100,
        ..Limits::default()
    };
    let v = diff_with(&[], &docx_paras(&refs), &lim);
    ok(&v);
    assert!(v["old_format"].is_null());
    assert_eq!(v["new_format"], "docx");
    assert_eq!(v["entries"].as_array().unwrap().len(), 100);
    assert_eq!(v["added"], 300);
    assert_eq!(v["truncated"], true);
}

// ── OpenDocument ───────────────────────────────────────────

const ODS_TABLE: &str = r#"<table:table table:name="Sheet1"><table:table-column table:number-columns-repeated="3"/>
<table:table-row><table:table-cell office:value-type="float" office:value="1" calcext:value-type="float"><text:p>1</text:p></table:table-cell><table:table-cell office:value-type="string"><text:p>héllo  <text:s text:c="2"/>world</text:p><text:p>line2</text:p></table:table-cell><table:table-cell table:formula="of:=[.A1]*2" office:value-type="float" office:value="2"><text:p>2</text:p></table:table-cell></table:table-row>
<table:table-row table:number-rows-repeated="2"><table:table-cell table:number-columns-repeated="2" office:value-type="boolean" office:boolean-value="true"><text:p>TRUE</text:p></table:table-cell><table:covered-table-cell/><table:table-cell><office:annotation><text:p>a comment</text:p></office:annotation></table:table-cell></table:table-row>
<table:table-row table:number-rows-repeated="1048570"><table:table-cell table:number-columns-repeated="1024"/></table:table-row>
</table:table><table:table table:name="Empty"/>"#;

#[test]
fn ods_reads_values_repeats_and_formulas() {
    let v = read(&ods(&ODS_TABLE.replace("calcext:value-type=\"float\"", "")));
    ok(&v);
    assert_eq!(v["format"], "ods");
    let c = cells_of(&v, 0);
    assert_eq!(c.len(), 7, "{c:?}");
    assert_eq!(cell(&c, "A1").unwrap().1, "1");
    assert_eq!(cell(&c, "B1").unwrap().1, "héllo   world\nline2");
    assert_eq!(cell(&c, "C1").unwrap().1, "2");
    assert_eq!(cell(&c, "C1").unwrap().2.as_deref(), Some("[.A1]*2"));
    for r in ["A2", "B2", "A3", "B3"] {
        assert_eq!(cell(&c, r).unwrap().1, "TRUE", "{r}");
    }
    assert_eq!(v["sheets"][1]["name"], "Empty");
    assert_eq!(v["sheets"][1]["cell_count"], 0);
}

#[test]
fn ods_diff_and_repeat_bomb_guard() {
    let a = ods(
        r#"<table:table table:name="S"><table:table-row><table:table-cell office:value-type="float" office:value="1"/></table:table-row></table:table>"#,
    );
    let b = ods(
        r#"<table:table table:name="S"><table:table-row><table:table-cell office:value-type="float" office:value="2"/></table:table-row></table:table>"#,
    );
    let v = diff(&a, &b);
    ok(&v);
    assert_eq!(v["sheets"][0]["changes"][0]["ref"], "A1");
    assert_eq!(v["sheets"][0]["changes"][0]["old"], "1");
    assert_eq!(v["sheets"][0]["changes"][0]["new"], "2");

    // A non-empty cell repeated over a million rows must be refused, not expanded.
    let bomb = ods(
        r#"<table:table table:name="S"><table:table-row table:number-rows-repeated="1000000"><table:table-cell table:number-columns-repeated="16384" office:value-type="float" office:value="1"/></table:table-row></table:table>"#,
    );
    let t = Instant::now();
    assert_eq!(code(&read(&bomb)), "too_large");
    assert!(t.elapsed() < Duration::from_secs(2));
}

#[test]
fn odt_reads_headings_lists_tables_and_skips_notes() {
    let body = r#"<text:sequence-decls><text:sequence-decl text:name="x"/></text:sequence-decls>
<text:h text:outline-level="2">Chapter   one</text:h>
<text:p>Some<text:s text:c="2"/>spaced <text:span>text</text:span><text:note><text:note-citation>1</text:note-citation><text:note-body><text:p>footnote</text:p></text:note-body></text:note><office:annotation><text:p>comment</text:p></office:annotation>.</text:p>
<text:p/>
<text:list><text:list-item><text:p>first</text:p></text:list-item><text:list-item><text:list><text:list-item><text:p>nested</text:p></text:list-item></text:list></text:list-item></text:list>
<table:table><table:table-row><table:table-cell><text:p>x</text:p></table:table-cell><table:table-cell><text:p>y</text:p></table:table-cell></table:table-row></table:table>
<text:p>tab<text:tab/>and<text:line-break/>break</text:p>"#;
    let v = read(&odt(body));
    ok(&v);
    assert_eq!(v["format"], "odt");
    let got = items_of(&v);
    let got: Vec<(&str, &str)> = got.iter().map(|(a, b)| (a.as_str(), b.as_str())).collect();
    assert_eq!(
        got,
        [
            ("h", "Chapter one"),
            ("p", "Some  spaced text."),
            ("li", "first"),
            ("li", "nested"),
            ("row", "x | y"),
            ("p", "tab\tand\nbreak"),
        ]
    );
    assert_eq!(v["items"][0]["level"], 2);
}

#[test]
fn odt_diff_works() {
    let v = diff(
        &odt("<text:p>one</text:p><text:p>two</text:p>"),
        &odt("<text:p>one</text:p><text:p>three</text:p><text:p>four</text:p>"),
    );
    ok(&v);
    assert_eq!(v["old_format"], "odt");
    assert_eq!(v["added"], 2);
    assert_eq!(v["removed"], 1);
}

// ── Errors and hostile input ───────────────────────────────

#[test]
fn empty_inputs() {
    assert_eq!(code(&diff(&[], &[])), "empty");
    assert_eq!(code(&read(&[])), "empty");
    let a = xlsx(&[("S", &num_row(1, &[("A1", "1")]))], &[]);
    let v = diff(&[], &a);
    ok(&v);
    assert_eq!(v["sheets"][0]["status"], "added");
    assert_eq!(v["sheets"][0]["changes"][0]["type"], "added");
    let v = diff(&a, &[]);
    ok(&v);
    assert_eq!(v["sheets"][0]["status"], "removed");
    assert!(v["new_format"].is_null());
}

#[test]
fn not_office_and_damaged_files() {
    assert_eq!(code(&read(b"hello world")), "not_office");
    assert_eq!(code(&read(b"PK")), "not_office");
    let plain = zip_of(&[entry("hello.txt", "hi")]);
    assert_eq!(code(&read(&plain)), "not_office");

    let good = xlsx(&[("S", &num_row(1, &[("A1", "1")]))], &[]);
    let half = &good[..good.len() / 2];
    assert_eq!(code(&read(half)), "malformed");

    let broken = xlsx(&[("S", "<row r=\"1\"><c r=\"A1\"><v>1</v></row>")], &[]);
    let v = read(&broken);
    assert_eq!(code(&v), "malformed");
    assert!(v["error"].as_str().unwrap().contains("sheet1.xml"), "{v}");

    let no_wb = zip_of(&[entry("_rels/.rels", package_rels("xl/workbook.xml"))]);
    assert_eq!(code(&read(&no_wb)), "not_office");

    let pptx = zip_of(&[
        entry("_rels/.rels", package_rels("ppt/presentation.xml")),
        entry("ppt/presentation.xml", "<p:presentation xmlns:p=\"x\"/>"),
    ]);
    assert_eq!(code(&read(&pptx)), "unsupported");

    let odp = odf("application/vnd.oasis.opendocument.presentation", "", "");
    assert_eq!(code(&read(&odp)), "unsupported");

    // Old error side is reported with its side.
    let v = diff(b"garbage", &good);
    assert_eq!(code(&v), "not_office");
    assert!(v["error"].as_str().unwrap().starts_with("old version"));
}

#[test]
fn encrypted_and_legacy_files() {
    let mut cfb = CFB_MAGIC.to_vec();
    cfb.extend_from_slice(&[0u8; 600]);
    assert_eq!(code(&read(&cfb)), "legacy_format");
    for w in "EncryptionInfo".bytes() {
        cfb.extend_from_slice(&[w, 0]);
    }
    assert_eq!(code(&read(&cfb)), "encrypted");

    let mut e = xlsx_entries(&[("S", &num_row(1, &[("A1", "1")]))], &[]);
    for x in e.iter_mut() {
        if x.name.starts_with("xl/") {
            x.encrypted = true;
        }
    }
    assert_eq!(code(&read(&zip_of(&e))), "encrypted");

    let odf_enc = odf(
        "application/vnd.oasis.opendocument.text",
        "<office:text/>",
        "<manifest:encryption-data manifest:checksum-type=\"SHA1\"/>",
    );
    assert_eq!(code(&read(&odf_enc)), "encrypted");
}

#[test]
fn kind_mismatch_is_reported() {
    let x = xlsx(&[("S", &num_row(1, &[("A1", "1")]))], &[]);
    let d = docx_paras(&["a"]);
    assert_eq!(code(&diff(&x, &d)), "kind_mismatch");
    assert_eq!(
        code(&read_with(&x, KIND_DOCUMENT, 0, &Limits::default())),
        "kind_mismatch"
    );
    assert_eq!(
        code(&read_with(&d, KIND_SPREADSHEET, 0, &Limits::default())),
        "kind_mismatch"
    );
    ok(&read_with(&x, KIND_SPREADSHEET, 0, &Limits::default()));
    ok(&read_with(&d, KIND_DOCUMENT, 0, &Limits::default()));
}

#[test]
fn zip_bomb_is_refused_by_the_budget() {
    let lim = Limits {
        max_total: 1 << 20,
        ..Limits::default()
    };
    // ~3 MB of XML that compresses to a few KB.
    let filler = "<row/>".repeat(500_000);
    let bomb = xlsx(&[("S", &filler)], &[]);
    assert!(bomb.len() < 64 * 1024, "fixture should compress well");
    let v = read_with(&bomb, 0, 0, &lim);
    assert_eq!(code(&v), "too_large", "{v}");

    // Headers that understate the size: the real output is still counted.
    let mut e = xlsx_entries(&[("S", &filler)], &[]);
    for x in e.iter_mut() {
        if x.name.ends_with("sheet1.xml") {
            x.declared = Some(100);
        }
    }
    let v = read_with(&zip_of(&e), 0, 0, &lim);
    assert_eq!(v["ok"], false, "{v}");
    // Same with the default limits: an error, never a hang or a panic.
    let v = read(&zip_of(&e));
    assert_eq!(v["ok"], false, "{v}");
}

#[test]
fn entry_count_and_input_size_limits() {
    let mut z = xlsx(&[("S", &num_row(1, &[("A1", "1")]))], &[]);
    let n = z.len();
    // Claim 60000 entries in the end-of-central-directory record.
    z[n - 12..n - 10].copy_from_slice(&60_000u16.to_le_bytes());
    z[n - 14..n - 12].copy_from_slice(&60_000u16.to_le_bytes());
    assert_eq!(code(&read(&z)), "too_large");

    let small = Limits {
        max_input: 100,
        ..Limits::default()
    };
    let a = xlsx(&[("S", &num_row(1, &[("A1", "1")]))], &[]);
    assert_eq!(code(&read_with(&a, 0, 0, &small)), "too_large");
}

#[test]
fn deep_nesting_and_cell_limits() {
    let deep = format!("{}{}", "<x>".repeat(400), "</x>".repeat(400));
    let v = read(&xlsx(&[("S", &deep)], &[]));
    assert_eq!(code(&v), "malformed");
    assert!(v["error"].as_str().unwrap().contains("nested"), "{v}");

    let deep_doc = format!(
        "{}{}",
        "<w:sdt><w:sdtContent>".repeat(200),
        "</w:sdtContent></w:sdt>".repeat(200)
    );
    assert_eq!(code(&read(&docx(&deep_doc))), "malformed");

    let lim = Limits {
        max_cells: 10,
        ..Limits::default()
    };
    let mut rows = String::new();
    for r in 1..=20 {
        rows.push_str(&num_row(r, &[(&format!("A{r}"), "1")]));
    }
    assert_eq!(
        code(&read_with(&xlsx(&[("S", &rows)], &[]), 0, 0, &lim)),
        "too_large"
    );
    let lim = Limits {
        max_items: 5,
        ..Limits::default()
    };
    let paras: Vec<String> = (0..10).map(|i| format!("p{i}")).collect();
    let refs: Vec<&str> = paras.iter().map(String::as_str).collect();
    assert_eq!(
        code(&read_with(&docx_paras(&refs), 0, 0, &lim)),
        "too_large"
    );
}

#[test]
fn read_limit_truncates() {
    let mut rows = String::new();
    for r in 1..=10 {
        rows.push_str(&num_row(r, &[(&format!("A{r}"), "1")]));
    }
    let v = read_with(&xlsx(&[("S", &rows)], &[]), 0, 3, &Limits::default());
    ok(&v);
    assert_eq!(v["truncated"], true);
    assert_eq!(v["cell_count"], 10);
    assert_eq!(v["sheets"][0]["cells"].as_array().unwrap().len(), 3);
}

#[test]
fn xml_entities_and_cdata() {
    let data = r#"<row r="1"><c r="A1" t="inlineStr"><is><t>&#x928;&#2350; &lt;&amp;&gt; &unknown; <![CDATA[<raw>]]></t></is></c></row>"#;
    let v = read(&xlsx(&[("S", data)], &[]));
    let c = cells_of(ok(&v), 0);
    assert_eq!(c[0].1, "नम <&> &unknown; <raw>");
}

/// Mutated files must give an answer (ok or error), never a panic.
#[test]
fn mutations_never_panic() {
    let x = xlsx(
        &[(
            "S",
            r#"<row r="1"><c r="A1" t="s"><v>0</v></c><c r="B1"><f t="shared" ref="B1:B2" si="0">A1*2</f><v>2</v></c></row><row r="2"><c r="B2"><f t="shared" si="0"/></c></row>"#,
        )],
        &[si("héllo")],
    );
    let d = docx_with(
        "<w:p><w:r><w:t>a</w:t></w:r></w:p><w:tbl><w:tr><w:tc><w:p><w:r><w:t>b</w:t></w:r></w:p></w:tc></w:tr></w:tbl>",
        Some("<w:style w:styleId=\"H\"><w:name w:val=\"heading 1\"/></w:style>"),
    );
    let o = ods(ODS_TABLE);
    let mut seed: u64 = 0x2545_F491_4F6C_DD1D;
    let mut rnd = move || {
        seed ^= seed << 13;
        seed ^= seed >> 7;
        seed ^= seed << 17;
        seed
    };
    let lim = Limits::default();
    for base in [&x, &d, &o] {
        for _ in 0..300 {
            let mut m = base.clone();
            for _ in 0..(1 + rnd() % 4) {
                let i = (rnd() % m.len() as u64) as usize;
                m[i] = rnd() as u8;
            }
            let _ = parse_out(&read_json(&m, 0, 0, &lim));
            let _ = parse_out(&diff_json(base, &m, 0, &lim));
        }
    }
    // XML-level damage inside valid zips (CRC correct, so the parser sees it).
    let pieces = [
        "<", ">", "&", "\"", "/", "</c>", "<c>", "\u{0}", "]]>", "&#0;",
    ];
    for _ in 0..400 {
        let mut e = xlsx_entries(
            &[(
                "S",
                r#"<row r="1"><c r="A1" t="s"><v>0</v></c><c r="B1"><f>A1</f><v>1</v></c></row>"#,
            )],
            &[si("x")],
        );
        for ent in e.iter_mut() {
            if rnd() % 2 == 0 && !ent.data.is_empty() {
                let mut s = String::from_utf8(ent.data.clone()).unwrap();
                let mut at = (rnd() % s.len() as u64) as usize;
                while !s.is_char_boundary(at) {
                    at -= 1;
                }
                s.insert_str(at, pieces[(rnd() % pieces.len() as u64) as usize]);
                ent.data = s.into_bytes();
            }
        }
        let _ = parse_out(&read_json(&zip_of(&e), 0, 0, &lim));
    }
}

#[test]
fn ffi_round_trip_and_null_pointers() {
    let a = xlsx(&[("S", &num_row(1, &[("A1", "1")]))], &[]);
    let b = xlsx(&[("S", &num_row(1, &[("A1", "2")]))], &[]);
    let r = unsafe {
        crate::npc_office_diff(
            a.as_ptr() as *const libc::c_char,
            a.len(),
            b.as_ptr() as *const libc::c_char,
            b.len(),
            KIND_SPREADSHEET,
        )
    };
    let s = unsafe { std::slice::from_raw_parts(r.text as *const u8, r.text_len) }.to_vec();
    unsafe { crate::npc_free_text_result(r) };
    let v = parse_out(std::str::from_utf8(&s).unwrap());
    assert_eq!(v["sheets"][0]["changes"][0]["new"], "2");

    let r = unsafe { crate::npc_office_diff(std::ptr::null(), 0, std::ptr::null(), 0, 0) };
    let s = unsafe { std::slice::from_raw_parts(r.text as *const u8, r.text_len) }.to_vec();
    unsafe { crate::npc_free_text_result(r) };
    assert_eq!(code(&parse_out(std::str::from_utf8(&s).unwrap())), "empty");

    let r = unsafe { crate::npc_office_read(a.as_ptr() as *const libc::c_char, a.len(), 0, 0) };
    let s = unsafe { std::slice::from_raw_parts(r.text as *const u8, r.text_len) }.to_vec();
    unsafe { crate::npc_free_text_result(r) };
    ok(&parse_out(std::str::from_utf8(&s).unwrap()));
}

/// A 100k-cell workbook compares in well under a second in release; the
/// bound here only catches a hang or a quadratic path.
#[test]
fn large_workbook_is_fast() {
    let mk = |bump: u32| {
        let mut rows = String::with_capacity(6 << 20);
        for r in 1..=10_000u32 {
            rows.push_str(&format!("<row r=\"{r}\">"));
            for c in 1..=10u32 {
                let v = if c == 3 && r % 10 == 0 {
                    r + bump
                } else {
                    r * c
                };
                rows.push_str(&format!("<c r=\"{}\"><v>{v}</v></c>", cell_ref(r, c)));
            }
            rows.push_str("</row>");
        }
        xlsx(&[("S", &rows)], &[])
    };
    let (a, b) = (mk(0), mk(7));
    let t = Instant::now();
    let v = diff(&a, &b);
    ok(&v);
    assert_eq!(v["change_count"], 1000);
    assert!(t.elapsed() < Duration::from_secs(20), "{:?}", t.elapsed());
}

/// The byte counter itself: real decompressed output is charged, whatever
/// the headers claim, and the overrun is reported as a size error.
#[test]
fn limited_reader_counts_real_output() {
    let budget = Budget::new(1000);
    let mut r = Limited {
        inner: Cursor::new(vec![b'x'; 1500]),
        budget: &budget,
    };
    let mut sink = Vec::new();
    assert!(r.read_to_end(&mut sink).is_err());
    assert!(budget.exceeded.get());
    assert_eq!(budget.error().code, "too_large");

    let budget = Budget::new(1000);
    let mut r = Limited {
        inner: Cursor::new(vec![b'x'; 1000]),
        budget: &budget,
    };
    let mut sink = Vec::new();
    assert_eq!(r.read_to_end(&mut sink).unwrap(), 1000);
    assert!(!budget.exceeded.get());
    assert_eq!(budget.left.get(), 0);
}

/// Parts that each fit but together exceed the budget.
#[test]
fn budget_spans_all_parts() {
    let lim = Limits {
        max_total: 1 << 20,
        ..Limits::default()
    };
    let filler = "<row/>".repeat(100_000); // 600 KB each
    let two = xlsx(&[("A", &filler), ("B", &filler)], &[]);
    assert_eq!(code(&read_with(&two, 0, 0, &lim)), "too_large");
    let one = xlsx(&[("A", &filler)], &[]);
    ok(&read_with(&one, 0, 0, &lim));
}

#[test]
fn renamed_sheets_are_paired_only_when_alike() {
    let body = num_row(1, &[("A1", "1"), ("B1", "2"), ("C1", "3")]);
    let body2 = num_row(1, &[("A1", "1"), ("B1", "2"), ("C1", "4")]);
    let v = diff(
        &xlsx(&[("Sheet1", &body), ("Keep", "")], &[]),
        &xlsx(&[("Sales", &body2), ("Keep", "")], &[]),
    );
    let s0 = &v["sheets"][0];
    assert_eq!(s0["status"], "renamed", "{v}");
    assert_eq!(s0["name"], "Sales");
    assert_eq!(s0["old_name"], "Sheet1");
    assert_eq!(s0["change_count"], 1);
    assert_eq!(s0["changes"][0]["ref"], "C1");
    assert_eq!(v["sheets_renamed"], 1);
    assert_eq!(v["sheets"].as_array().unwrap().len(), 2);

    // Different content at the same position: removed + added, not renamed.
    let other = num_row(5, &[("E5", "x"), ("F5", "y")]);
    let v = diff(&xlsx(&[("A", &body)], &[]), &xlsx(&[("B", &other)], &[]));
    let st: Vec<&str> = v["sheets"]
        .as_array()
        .unwrap()
        .iter()
        .map(|s| s["status"].as_str().unwrap())
        .collect();
    assert_eq!(st, ["added", "removed"]);
    assert!(v["sheets"][0].get("old_name").is_none());
}

#[test]
fn odt_paragraph_styles_resolve_to_headings() {
    let mut m = entry("mimetype", "application/vnd.oasis.opendocument.text");
    m.deflate = false;
    let content = format!(
        "<?xml version=\"1.0\"?><office:document-content {ODF_NS} xmlns:style=\"urn:oasis:names:tc:opendocument:xmlns:style:1.0\"><office:automatic-styles><style:style style:name=\"P1\" style:family=\"paragraph\" style:parent-style-name=\"Heading_20_1\"/><style:style style:name=\"P2\" style:family=\"paragraph\" style:parent-style-name=\"Mine\"/></office:automatic-styles><office:body><office:text><text:p text:style-name=\"P1\">Big</text:p><text:p text:style-name=\"P2\">Custom</text:p><text:p text:style-name=\"Standard\">Body</text:p></office:text></office:body></office:document-content>"
    );
    let styles = "<?xml version=\"1.0\"?><office:document-styles xmlns:office=\"urn:oasis:names:tc:opendocument:xmlns:office:1.0\" xmlns:style=\"urn:oasis:names:tc:opendocument:xmlns:style:1.0\"><office:styles><style:style style:name=\"Heading_20_1\" style:display-name=\"Heading 1\" style:family=\"paragraph\"/><style:style style:name=\"Mine\" style:family=\"paragraph\" style:default-outline-level=\"3\"/><style:style style:name=\"Standard\" style:family=\"paragraph\"/></office:styles></office:document-styles>";
    let z = zip_of(&[
        m,
        entry("content.xml", content),
        entry("styles.xml", styles),
    ]);
    let v = read(&z);
    ok(&v);
    assert_eq!(v["items"][0]["type"], "h");
    assert_eq!(v["items"][0]["level"], 1);
    assert_eq!(v["items"][1]["type"], "h");
    assert_eq!(v["items"][1]["level"], 3);
    assert_eq!(v["items"][2]["type"], "p");
}

/// A paragraph removed in the middle of a block of edits must not shift the
/// pairing of the edits after it.
#[test]
fn doc_edits_pair_across_a_removal() {
    let v = diff(
        &docx_paras(&["Title", "नमस्ते दुनिया", "Remove me please", "我喜欢苹果"]),
        &docx_paras(&["Title", "नमस्ते भारत", "我喜欢香蕉", "Brand new paragraph"]),
    );
    let ops: Vec<&str> = v["entries"]
        .as_array()
        .unwrap()
        .iter()
        .map(|x| x["op"].as_str().unwrap())
        .collect();
    assert_eq!(
        ops,
        ["equal", "modified", "removed", "modified", "added"],
        "{v}"
    );
    assert_eq!(v["entries"][3]["old_index"], 3);
    assert_eq!(v["entries"][3]["new_index"], 2);
    assert_eq!(v["entries"][4]["new_index"], 3);
}

/// Segments always rebuild both texts exactly.
#[test]
fn word_segments_rebuild_both_texts() {
    let words = [
        "a",
        "bb",
        " ",
        "  ",
        "नमस्ते",
        "你",
        "好",
        ",",
        "\t",
        "é",
        "x1",
    ];
    let mut seed: u64 = 7;
    let mut rnd = move || {
        seed = seed
            .wrapping_mul(6364136223846793005)
            .wrapping_add(1442695040888963407);
        (seed >> 33) as usize
    };
    let far = Instant::now() + Duration::from_secs(10);
    for _ in 0..500 {
        let mk = |n: usize, r: &mut dyn FnMut() -> usize| -> String {
            (0..n).map(|_| words[r() % words.len()]).collect()
        };
        let a = mk(rnd() % 12, &mut rnd);
        let b = mk(rnd() % 12, &mut rnd);
        let (_, segs) = word_diff(&a, &b, far);
        let old: String = segs
            .iter()
            .filter(|s| s.0 != "added")
            .map(|s| s.1.as_str())
            .collect();
        let new: String = segs
            .iter()
            .filter(|s| s.0 != "removed")
            .map(|s| s.1.as_str())
            .collect();
        assert_eq!(old, a);
        assert_eq!(new, b);
    }
}

#[test]
fn large_document_is_fast() {
    let a: Vec<String> = (0..20_000)
        .map(|i| format!("Paragraph number {i} with some words."))
        .collect();
    let b: Vec<String> = a
        .iter()
        .enumerate()
        .map(|(i, p)| {
            if i % 100 == 0 {
                p.replace("some", "other")
            } else {
                p.clone()
            }
        })
        .collect();
    let ra: Vec<&str> = a.iter().map(String::as_str).collect();
    let rb: Vec<&str> = b.iter().map(String::as_str).collect();
    let (da, db) = (docx_paras(&ra), docx_paras(&rb));
    let t = Instant::now();
    let v = diff(&da, &db);
    ok(&v);
    assert_eq!(v["modified"], 200);
    assert_eq!(v["unchanged"], 19_800);
    assert!(t.elapsed() < Duration::from_secs(20), "{:?}", t.elapsed());
}

// ── Expansion and output bounds ────────────────────────────

/// Repeated ODS cells, ODF space runs and shared formulas multiply a few
/// bytes of XML into far more text than the file holds. That text is
/// charged against `max_text`, so a tiny file cannot make the reader
/// allocate gigabytes (an allocation failure aborts the whole app, it is
/// not a catchable panic).
#[test]
fn expanded_text_is_bounded() {
    let lim = Limits::default();
    // 1 KB string repeated over 400 000 cells: 400 MB of text from 2 KB of XML.
    let ods_rep = ods(&format!(
        r#"<table:table table:name="A"><table:table-row table:number-rows-repeated="100"><table:table-cell office:value-type="string" table:number-columns-repeated="4000"><text:p>{}</text:p></table:table-cell></table:table-row></table:table>"#,
        "q".repeat(1000)
    ));
    let t = Instant::now();
    assert_eq!(code(&read_with(&ods_rep, 0, 0, &lim)), "too_large");
    assert!(t.elapsed() < Duration::from_secs(10), "{:?}", t.elapsed());

    // <text:s text:c="1024"/> x 400 000: 400 MB of spaces.
    let odt_s = odt(&format!(
        "<text:p>{}</text:p>",
        r#"<text:s text:c="1024"/>"#.repeat(400_000)
    ));
    assert_eq!(code(&read_with(&odt_s, 0, 0, &lim)), "too_large");

    // A 1 KB shared formula copied into 400 000 follower cells.
    let f = vec!["A1"; 333].join("+");
    let mut rows = format!(
        r#"<row r="1"><c r="B1"><f t="shared" ref="B1:B400000" si="0">{f}</f><v>0</v></c></row>"#
    );
    for r in 2..=400_000 {
        rows.push_str(&format!(
            r#"<row r="{r}"><c r="B{r}"><f t="shared" si="0"/></c></row>"#
        ));
    }
    let shared = xlsx(&[("S", &rows)], &[]);
    assert_eq!(code(&read_with(&shared, 0, 0, &lim)), "too_large");

    // Ordinary repeats stay well inside the budget.
    let small = ods(
        r#"<table:table table:name="A"><table:table-row table:number-rows-repeated="1000"><table:table-cell office:value-type="string" table:number-columns-repeated="100"><text:p>n/a</text:p></table:table-cell></table:table-row></table:table>"#,
    );
    let v = read_with(&small, 0, 0, &lim);
    ok(&v);
    assert_eq!(v["cell_count"], 100_000);
}

/// One long shared string referenced by many cells is stored once, but the
/// JSON would repeat it per cell: listing stops at `max_output` bytes.
#[test]
fn output_is_bounded_by_bytes() {
    let lim = Limits::default();
    let long = "w".repeat(64 * 1024);
    let rows = |t: &str| {
        let mut s = String::new();
        for r in 1..=1000 {
            s.push_str(&format!(
                r#"<row r="{r}"><c r="A{r}" t="{t}"><v>0</v></c></row>"#
            ));
        }
        s
    };
    let a = xlsx(&[("S", &rows("s"))], &[si(&long)]);
    let raw = read_json(&a, 0, 0, &lim);
    assert!(
        raw.len() <= lim.max_output + 2 * long.len() + 4096,
        "{} bytes",
        raw.len()
    );
    let v = parse_out(&raw);
    ok(&v);
    assert_eq!(v["truncated"], true);
    assert_eq!(v["cell_count"], 1000);

    // Every cell changes from the long string to a number.
    let b = xlsx(&[("S", &rows("n"))], &[]);
    let raw = diff_json(&a, &b, 0, &lim);
    assert!(
        raw.len() <= lim.max_output + 2 * long.len() + 4096,
        "{} bytes",
        raw.len()
    );
    let v = parse_out(&raw);
    ok(&v);
    assert_eq!(v["truncated"], true);
    assert_eq!(v["change_count"], 1000);
    assert!(v["listed"].as_u64().unwrap() < 1000);

    // Documents: 1000 paragraphs of 64 KB.
    let paras: Vec<String> = (0..1000).map(|i| format!("{i} {long}")).collect();
    let refs: Vec<&str> = paras.iter().map(String::as_str).collect();
    let d = docx_paras(&refs);
    let raw = diff_json(&[], &d, 0, &lim);
    assert!(
        raw.len() <= lim.max_output + 2 * long.len() + 4096,
        "{} bytes",
        raw.len()
    );
    let v = parse_out(&raw);
    assert_eq!(v["truncated"], true);
    assert_eq!(v["added"], 1000);
}

/// LibreOffice writes a formula's error result as an empty string value
/// plus calcext:value-type="error"; the error text is the cell's paragraph.
#[test]
fn ods_error_results_read_as_the_error() {
    let sheet = |a1: &str, err: &str| {
        ods(&format!(
            r#"<table:table table:name="S"><table:table-row><table:table-cell office:value-type="float" office:value="{a1}" calcext:value-type="float"><text:p>{a1}</text:p></table:table-cell><table:table-cell table:formula="of:=1/[.A1]" office:value-type="string" office:string-value="" calcext:value-type="error"><text:p>{err}</text:p></table:table-cell><table:table-cell table:formula="of:=&quot;&quot;" office:value-type="string" office:string-value="" calcext:value-type="string"><text:p/></table:table-cell></table:table-row></table:table>"#
        ))
    };
    let a = sheet("0", "#DIV/0!");
    let v = read(&a);
    ok(&v);
    let cells = cells_of(&v, 0);
    assert_eq!(cell(&cells, "B1").unwrap().1, "#DIV/0!", "{v}");
    // A formula returning "" stays an empty string.
    assert_eq!(cell(&cells, "C1").unwrap().1, "");

    // Only the error changes (same formula): the change must be reported.
    let b = sheet("0", "#VALUE!");
    let d = diff(&a, &b);
    ok(&d);
    assert_eq!(d["change_count"], 1, "{d}");
    let ch = &d["sheets"][0]["changes"][0];
    assert_eq!(ch["ref"], "B1");
    assert_eq!(ch["old"], "#DIV/0!");
    assert_eq!(ch["new"], "#VALUE!");
}

/// Excel stores control characters in strings as _xHHHH_ and a literal
/// "_xHHHH_" as "_x005F_xHHHH_" (ECMA-376 ST_Xstring). Values must read
/// decoded, and the same text written another way must compare equal.
#[test]
fn xlsx_xstring_escapes_are_decoded() {
    let rows = r#"<row r="1"><c r="A1" t="s"><v>0</v></c><c r="B1" t="s"><v>1</v></c><c r="C1" t="s"><v>2</v></c><c r="D1" t="inlineStr"><is><t>tab_x0009_in</t></is></c><c r="E1" t="str"><f>A1&amp;""</f><v>line1_x000D_
line2</v></c><c r="F1" t="s"><v>3</v></c><c r="G1" t="s"><v>4</v></c></row>"#;
    let a = xlsx(
        &[("S", rows)],
        &[
            "<t xml:space=\"preserve\">line1_x000D_\nline2</t>".to_string(),
            si("literal _x005F_x0041_ text"),
            si("ctl_x0001_char"),
            si("not escapes: _x12_ _xZZZZ_ _x0041"),
            si("emoji _xD83D__xDE00_ pair"),
        ],
    );
    let v = read(&a);
    ok(&v);
    let cells = cells_of(&v, 0);
    let val = |r: &str| cell(&cells, r).unwrap().1.clone();
    assert_eq!(val("A1"), "line1\r\nline2");
    assert_eq!(val("B1"), "literal _x0041_ text");
    assert_eq!(val("C1"), "ctl\u{1}char");
    assert_eq!(val("D1"), "tab\tin");
    assert_eq!(val("E1"), "line1\r\nline2");
    assert_eq!(val("F1"), "not escapes: _x12_ _xZZZZ_ _x0041");
    assert_eq!(val("G1"), "emoji \u{1F600} pair");

    // The same text with a character reference instead of the escape
    // (another tool's way of writing it): no change.
    let b = xlsx(
        &[("S", rows)],
        &[
            "<t xml:space=\"preserve\">line1&#13;\nline2</t>".to_string(),
            si("literal _x005F_x0041_ text"),
            "<t>ctl&#1;char</t>".to_string(),
            si("not escapes: _x12_ _xZZZZ_ _x0041"),
            si("emoji \u{1F600} pair"),
        ],
    );
    let d = diff(&a, &b);
    ok(&d);
    assert_eq!(d["change_count"], 0, "{d}");
}

const HEADING_STYLES: &str = r#"<w:style w:type="paragraph" w:styleId="Heading2"><w:name w:val="heading 2"/><w:pPr><w:outlineLvl w:val="1"/></w:pPr></w:style>"#;

/// With Track Changes on, Word keeps the paragraph's PREVIOUS properties
/// inside w:pPrChange. They describe the old formatting, not the current.
#[test]
fn docx_tracked_formatting_change_uses_current_properties() {
    let change = |old_ppr: &str| {
        format!(
            r#"<w:p><w:pPr><w:pPrChange w:id="1" w:author="R" w:date="2026-12-01T00:00:00Z"><w:pPr>{old_ppr}</w:pPr></w:pPrChange></w:pPr><w:r><w:t>Revenue</w:t></w:r></w:p>"#
        )
    };
    // Heading 2 turned into body text, and a list item turned into body text.
    let body = format!(
        "{}{}",
        change(r#"<w:pStyle w:val="Heading2"/>"#),
        change(r#"<w:numPr><w:ilvl w:val="0"/><w:numId w:val="1"/></w:numPr>"#)
    );
    let v = read(&docx_with(&body, Some(HEADING_STYLES)));
    ok(&v);
    assert_eq!(
        items_of(&v),
        [
            ("p".to_string(), "Revenue".to_string()),
            ("p".to_string(), "Revenue".to_string())
        ],
        "{v}"
    );
    // So the type change shows up against the version before it.
    let before = format!(
        "{}{}",
        r#"<w:p><w:pPr><w:pStyle w:val="Heading2"/></w:pPr><w:r><w:t>Revenue</w:t></w:r></w:p>"#,
        r#"<w:p><w:pPr><w:numPr><w:ilvl w:val="0"/><w:numId w:val="1"/></w:numPr></w:pPr><w:r><w:t>Revenue</w:t></w:r></w:p>"#
    );
    let d = diff(
        &docx_with(&before, Some(HEADING_STYLES)),
        &docx_with(&body, Some(HEADING_STYLES)),
    );
    ok(&d);
    assert_eq!(d["modified"], 2, "{d}");
    assert_eq!(d["entries"][0]["old_type"], "h");
    assert_eq!(d["entries"][1]["old_type"], "li");
}

/// Word ends every cell that holds a nested table with an empty paragraph,
/// and Enter in a cell leaves one: blank paragraphs are left out in cells
/// too, as they are in the body.
#[test]
fn docx_blank_paragraphs_in_cells_are_left_out() {
    let cell = |inner: &str| format!("<w:tc><w:tcPr/>{inner}</w:tc>");
    let blank = r#"<w:p><w:pPr><w:spacing w:after="0"/></w:pPr></w:p>"#;
    let ws = r#"<w:p><w:r><w:t xml:space="preserve">   </w:t></w:r></w:p>"#;
    let nested = format!(
        "<w:tbl><w:tr>{}{}</w:tr></w:tbl>",
        cell(&wp("in1")),
        cell(&wp("in2"))
    );
    let with_blanks = format!(
        "<w:tbl><w:tr>{}{}{}</w:tr></w:tbl>",
        cell(&format!("{}{blank}", wp("a"))),
        cell(&format!("{nested}{blank}")),
        cell(&format!("{blank}{}{ws}{}", wp("b1"), wp("b2")))
    );
    let v = read(&docx(&with_blanks));
    ok(&v);
    assert_eq!(
        items_of(&v),
        [("row".to_string(), "a | in1 | in2 | b1 / b2".to_string())],
        "{v}"
    );
    // Adding or removing a blank paragraph in a cell is not a change.
    let without = format!(
        "<w:tbl><w:tr>{}{}{}</w:tr></w:tbl>",
        cell(&wp("a")),
        cell(&nested),
        cell(&format!("{}{}", wp("b1"), wp("b2")))
    );
    let d = diff(&docx(&without), &docx(&with_blanks));
    ok(&d);
    assert_eq!(d["change_count"], 0, "{d}");
}

/// A text box sits inside a run of its anchor paragraph. Its own
/// paragraphs' properties (tab stops <w:tabs><w:tab/>) are not text, even
/// though a run is open further out.
#[test]
fn docx_text_box_tab_stops_are_not_tabs() {
    let tb = |tabs: &str| {
        format!(
            r#"<w:p><w:r><w:t xml:space="preserve">Covers </w:t></w:r><w:r><mc:AlternateContent><mc:Choice Requires="wps"><w:drawing><wp:anchor xmlns:wp="http://schemas.openxmlformats.org/drawingml/2006/wordprocessingDrawing"><a:graphic><a:graphicData><wps:wsp xmlns:wps="http://schemas.microsoft.com/office/word/2010/wordprocessingShape"><wps:txbx><w:txbxContent><w:p><w:pPr>{tabs}</w:pPr><w:r><w:t>Boxed</w:t></w:r><w:r><w:tab/><w:t>note</w:t></w:r></w:p></w:txbxContent></wps:txbx></wps:wsp></a:graphicData></a:graphic></wp:anchor></w:drawing></mc:Choice><mc:Fallback><w:pict/></mc:Fallback></mc:AlternateContent></w:r><w:r><w:t>the quarter.</w:t></w:r></w:p>"#
        )
    };
    let plain = docx(&tb(""));
    let stops = docx(&tb(
        r#"<w:tabs><w:tab w:val="left" w:pos="720"/><w:tab w:val="right" w:pos="4320"/></w:tabs>"#,
    ));
    let v = read(&stops);
    ok(&v);
    assert_eq!(
        items_of(&v),
        [(
            "p".to_string(),
            "Covers Boxed\tnote the quarter.".to_string()
        )],
        "{v}"
    );
    let d = diff(&plain, &stops);
    ok(&d);
    assert_eq!(d["change_count"], 0, "{d}");
}

/// The WordprocessingML prefix is whatever the root binds to its
/// namespace: tools built on ElementTree write ns0:, others a default
/// namespace. The document must read the same as with w:.
#[test]
fn docx_any_namespace_prefix_reads_the_same() {
    let body = format!(
        r#"<w:p><w:pPr><w:pStyle w:val="Heading2"/></w:pPr><w:r><w:t>Title</w:t></w:r></w:p>{}<w:tbl><w:tr><w:tc>{}</w:tc><w:tc>{}</w:tc></w:tr></w:tbl><w:p><w:del><w:r><w:delText>gone</w:delText></w:r></w:del><w:r><w:t>kept</w:t></w:r></w:p>"#,
        wp("Body text"),
        wp("x"),
        wp("y")
    );
    let with_prefix = |prefix: &str| {
        let decl = if prefix.is_empty() {
            format!("xmlns=\"{NS_W}\"")
        } else {
            format!("xmlns:{prefix}=\"{NS_W}\"")
        };
        let p = if prefix.is_empty() {
            String::new()
        } else {
            format!("{prefix}:")
        };
        let doc = format!(
            "<?xml version=\"1.0\"?><{p}document {decl}><{p}body>{}<{p}sectPr/></{p}body></{p}document>",
            body.replace("w:", &p)
        );
        let styles = format!(
            "<?xml version=\"1.0\"?><{p}styles {decl}>{}</{p}styles>",
            HEADING_STYLES.replace("w:", &p)
        );
        zip_of(&[
            entry("_rels/.rels", package_rels("word/document.xml")),
            entry("word/document.xml", doc),
            entry("word/styles.xml", styles),
        ])
    };
    let reference = read(&with_prefix("w"));
    ok(&reference);
    assert_eq!(reference["item_count"], 4, "{reference}");
    for prefix in ["ns0", ""] {
        let v = read(&with_prefix(prefix));
        ok(&v);
        assert_eq!(v["items"], reference["items"], "prefix {prefix:?}: {v}");
        let d = diff(&with_prefix("w"), &with_prefix(prefix));
        assert_eq!(d["change_count"], 0, "prefix {prefix:?}: {d}");
    }
}

/// A frame's or shape's svg:title / svg:desc is its alt text, not visible
/// text (LibreOffice writes Word's text-box description there). The
/// text:title field, which shows the document title, is visible.
#[test]
fn odf_alt_text_is_not_body_text() {
    let svg = "xmlns:svg=\"urn:oasis:names:tc:opendocument:xmlns:svg-compatible:1.0\" xmlns:draw=\"urn:oasis:names:tc:opendocument:xmlns:drawing:1.0\"";
    let shape = |alt: &str| {
        format!(
            r#"<draw:custom-shape {svg} draw:name="Text Box 1"><svg:title>{alt} title</svg:title><svg:desc>{alt} description</svg:desc><text:p>Boxed note</text:p></draw:custom-shape>"#
        )
    };
    let doc = |alt: &str| {
        odt(&format!(
            "<text:p>Covers {}the quarter of <text:title>Report</text:title>.</text:p>",
            shape(alt)
        ))
    };
    let v = read(&doc("Alt"));
    ok(&v);
    assert_eq!(
        items_of(&v),
        [(
            "p".to_string(),
            "Covers Boxed note the quarter of Report.".to_string()
        )],
        "{v}"
    );
    // Changing only the alt text is not a text change.
    let d = diff(&doc("Alt"), &doc("Other"));
    assert_eq!(d["change_count"], 0, "{d}");

    let sheet = ods(&format!(
        r#"<table:table table:name="S"><table:table-row><table:table-cell office:value-type="string"><text:p>cell</text:p>{}</table:table-cell></table:table-row></table:table>"#,
        shape("Alt")
    ));
    let v = read(&sheet);
    ok(&v);
    assert_eq!(cells_of(&v, 0)[0].1, "cell\nBoxed note", "{v}");
}

/// A text box's words are joined to its anchor paragraph with one space,
/// not two when the following text already starts with a space.
#[test]
fn text_box_join_uses_one_space() {
    let box_docx = |after: &str| {
        docx(&format!(
            r#"<w:p><w:r><w:t xml:space="preserve">Covers </w:t></w:r><w:r><w:pict><v:textbox xmlns:v="urn:schemas-microsoft-com:vml"><w:txbxContent>{}</w:txbxContent></v:textbox></w:pict></w:r><w:r><w:t xml:space="preserve">{after}</w:t></w:r></w:p>"#,
            wp("Boxed note")
        ))
    };
    let box_odt = |after: &str| {
        odt(&format!(
            r#"<text:p>Covers <draw:frame xmlns:draw="urn:oasis:names:tc:opendocument:xmlns:drawing:1.0"><draw:text-box><text:p>Boxed note</text:p></draw:text-box></draw:frame>{after}</text:p>"#
        ))
    };
    for (after, want) in [
        (" the quarter.", "Covers Boxed note the quarter."),
        ("the quarter.", "Covers Boxed note the quarter."),
    ] {
        for v in [read(&box_docx(after)), read(&box_odt(after))] {
            ok(&v);
            assert_eq!(v["items"][0]["text"], want, "{v}");
        }
    }
}

/// DOCX keeps a paragraph's trailing space after a text box join.
#[test]
fn docx_trailing_space_after_text_box_is_kept() {
    let d = docx(&format!(
        r#"<w:p><w:r><w:t>Covers</w:t></w:r><w:r><w:pict><v:textbox xmlns:v="urn:schemas-microsoft-com:vml"><w:txbxContent>{}</w:txbxContent></v:textbox></w:pict></w:r><w:r><w:t xml:space="preserve">end </w:t></w:r></w:p>"#,
        wp("Box ")
    ));
    let v = read(&d);
    ok(&v);
    assert_eq!(v["items"][0]["text"], "Covers Box end ", "{v}");
}

/// Paragraph type through style inheritance: a style based on a heading
/// style is a heading (Word inherits the outline level), and numbering
/// defined in a style ("List Bullet") makes a list item. Re-saving with
/// the numbering written on the paragraph instead is not a change.
#[test]
fn docx_heading_and_list_types_follow_style_inheritance() {
    let styles = r#"<w:style w:type="paragraph" w:styleId="Heading1"><w:name w:val="heading 1"/><w:pPr><w:outlineLvl w:val="0"/></w:pPr></w:style>
<w:style w:type="paragraph" w:styleId="MyHeading"><w:name w:val="My Heading"/><w:basedOn w:val="Heading1"/></w:style>
<w:style w:type="paragraph" w:styleId="NotHeading"><w:name w:val="Not Heading"/><w:basedOn w:val="Heading1"/><w:pPr><w:outlineLvl w:val="9"/></w:pPr></w:style>
<w:style w:type="paragraph" w:styleId="ListBullet"><w:name w:val="List Bullet"/><w:pPr><w:numPr><w:numId w:val="3"/></w:numPr></w:pPr></w:style>
<w:style w:type="paragraph" w:styleId="ListBullet2"><w:name w:val="List Bullet 2"/><w:basedOn w:val="ListBullet"/></w:style>
<w:style w:type="paragraph" w:styleId="Loop1"><w:name w:val="Loop"/><w:basedOn w:val="Loop2"/></w:style>
<w:style w:type="paragraph" w:styleId="Loop2"><w:name w:val="Loop"/><w:basedOn w:val="Loop1"/></w:style>"#;
    let styled = |id: &str, extra: &str, text: &str| {
        format!(
            r#"<w:p><w:pPr><w:pStyle w:val="{id}"/>{extra}</w:pPr><w:r><w:t>{text}</w:t></w:r></w:p>"#
        )
    };
    let body = [
        styled("MyHeading", "", "Custom heading"),
        styled("NotHeading", "", "Body via outline 9"),
        styled("ListBullet", "", "Bullet"),
        styled("ListBullet2", "", "Bullet two"),
        styled(
            "ListBullet",
            r#"<w:numPr><w:numId w:val="0"/></w:numPr>"#,
            "Numbering off",
        ),
        styled("Loop1", "", "Cycle"),
    ]
    .concat();
    let v = read(&docx_with(&body, Some(styles)));
    ok(&v);
    let got = items_of(&v);
    let got: Vec<(&str, &str)> = got.iter().map(|(a, b)| (a.as_str(), b.as_str())).collect();
    assert_eq!(
        got,
        [
            ("h", "Custom heading"),
            ("p", "Body via outline 9"),
            ("li", "Bullet"),
            ("li", "Bullet two"),
            ("p", "Numbering off"),
            ("p", "Cycle"),
        ],
        "{v}"
    );
    assert_eq!(v["items"][0]["level"], 1);

    // The way LibreOffice re-saves a style-based list: numbering on the
    // paragraph itself.
    let resaved = styled(
        "ListBullet",
        r#"<w:numPr><w:ilvl w:val="0"/><w:numId w:val="3"/></w:numPr>"#,
        "Bullet",
    );
    let d = diff(
        &docx_with(&styled("ListBullet", "", "Bullet"), Some(styles)),
        &docx_with(&resaved, Some(styles)),
    );
    assert_eq!(d["change_count"], 0, "{d}");
}

/// Direct paragraph formatting: outline level 9 is body text even in a
/// heading style; an unreadable level changes nothing.
#[test]
fn docx_direct_outline_level_overrides_the_style() {
    let p = |extra: &str| {
        format!(
            r#"<w:p><w:pPr><w:pStyle w:val="Heading2"/>{extra}</w:pPr><w:r><w:t>T</w:t></w:r></w:p>"#
        )
    };
    let body = [
        p(r#"<w:outlineLvl w:val="9"/>"#),
        p(r#"<w:outlineLvl w:val="x"/>"#),
        p(r#"<w:outlineLvl w:val="0"/>"#),
    ]
    .concat();
    let v = read(&docx_with(&body, Some(HEADING_STYLES)));
    ok(&v);
    let kinds: Vec<(String, Value)> = v["items"]
        .as_array()
        .unwrap()
        .iter()
        .map(|i| (i["type"].as_str().unwrap().to_string(), i["level"].clone()))
        .collect();
    assert_eq!(
        kinds,
        [
            ("p".to_string(), Value::Null),
            ("h".to_string(), Value::from(2)),
            ("h".to_string(), Value::from(1)),
        ],
        "{v}"
    );
}

/// F13: an empty shared string is an empty cell, like an empty inline
/// string: no blank "added" cell when one tool writes it and another
/// leaves the cell out. An out-of-range index reads as empty too. With a
/// formula the cell is kept.
#[test]
fn xlsx_empty_shared_string_is_an_empty_cell() {
    let with_blank = xlsx(
        &[(
            "S",
            r#"<row r="1"><c r="A1" t="s"><v>0</v></c><c r="B1" t="s"><v>1</v></c><c r="C1" t="s"><v>7</v></c><c r="D1" t="s"><f>""</f><v>0</v></c></row>"#,
        )],
        &[si(""), si("kept")],
    );
    let v = read(&with_blank);
    ok(&v);
    let cells = cells_of(&v, 0);
    let refs: Vec<&str> = cells.iter().map(|c| c.0.as_str()).collect();
    assert_eq!(refs, ["B1", "D1"], "{v}");
    assert_eq!(cell(&cells, "D1").unwrap().2.as_deref(), Some("\"\""));
    assert_eq!(v["sheets"][0]["cell_count"], 2, "{v}");

    let without = xlsx(
        &[(
            "S",
            r#"<row r="1"><c r="A1" t="inlineStr"><is><t></t></is></c><c r="B1" t="s"><v>0</v></c><c r="D1" t="str"><f>""</f><v></v></c></row>"#,
        )],
        &[si("kept")],
    );
    let d = diff(&with_blank, &without);
    ok(&d);
    assert_eq!(d["change_count"], 0, "{d}");
}

/// F21: row and column counters saturate at u64::MAX after huge repeats;
/// the next cell's position then overflowed (a panic in debug builds, a
/// cell at row or column 0 in release). Positions past u32 are dropped.
#[test]
fn ods_repeat_overflow_drops_the_cell() {
    let max = u64::MAX;
    let rows = ods(&format!(
        "<table:table table:name=\"A\"><table:table-row table:number-rows-repeated=\"{max}\"/><table:table-row table:number-rows-repeated=\"{max}\"/><table:table-row><table:table-cell office:value-type=\"float\" office:value=\"1\"/></table:table-row><table:table-row><table:table-cell table:number-columns-repeated=\"{max}\"/><table:table-cell table:number-columns-repeated=\"{max}\"/><table:table-cell office:value-type=\"float\" office:value=\"2\"/></table:table-row></table:table>"
    ));
    let r = std::panic::catch_unwind(|| read_json(&rows, 0, 0, &Limits::default()));
    let v = parse_out(&r.expect("must not panic"));
    ok(&v);
    assert_eq!(v["sheets"][0]["cell_count"], 0, "{v}");
    let cols = ods(&format!(
        "<table:table table:name=\"A\"><table:table-row><table:table-cell table:number-columns-repeated=\"{max}\"/><table:table-cell table:number-columns-repeated=\"{max}\"/><table:table-cell office:value-type=\"float\" office:value=\"2\"/></table:table-row></table:table>"
    ));
    let r = std::panic::catch_unwind(|| read_json(&cols, 0, 0, &Limits::default()));
    let v = parse_out(&r.expect("must not panic"));
    ok(&v);
    assert_eq!(v["sheets"][0]["cell_count"], 0, "{v}");
}

/// F22: OPC allows XML parts in UTF-16 (ECMA-376 Part 2, 8.1.4), but a
/// UTF-16 part read as "damaged XML". It is now decoded (BOM sniffed).
#[test]
fn utf16_parts_read_like_utf8() {
    let xml = format!(
        "<?xml version=\"1.0\" encoding=\"UTF-16\"?><w:document xmlns:w=\"{NS_W}\"><w:body>{}{}</w:body></w:document>",
        wp("héllo 日本語"),
        wp("second")
    );
    let utf8 = read(&docx_paras(&["héllo 日本語", "second"]));
    for be in [false, true] {
        let mut bytes: Vec<u8> = if be {
            vec![0xFE, 0xFF]
        } else {
            vec![0xFF, 0xFE]
        };
        for u in xml.encode_utf16() {
            bytes.extend_from_slice(&if be { u.to_be_bytes() } else { u.to_le_bytes() });
        }
        let d = zip_of(&[
            entry("_rels/.rels", package_rels("word/document.xml")),
            entry("word/document.xml", bytes),
        ]);
        let v = read(&d);
        ok(&v);
        assert_eq!(items_of(&v), items_of(&utf8), "be={be}: {v}");
    }
}

/// F23: a zero-length (or element-free) main part read as an empty
/// document, so a damaged file compared as "everything removed". The main
/// part (document.xml, workbook.xml, content.xml) must hold an element.
#[test]
fn empty_main_part_is_damaged() {
    let docx_empty = zip_of(&[
        entry("_rels/.rels", package_rels("word/document.xml")),
        entry("word/document.xml", ""),
    ]);
    let xlsx_empty = zip_of(&[
        entry("_rels/.rels", package_rels("xl/workbook.xml")),
        entry("xl/workbook.xml", "<?xml version=\"1.0\"?>  "),
    ]);
    let mut m = entry("mimetype", "application/vnd.oasis.opendocument.text");
    m.deflate = false;
    let odt_empty = zip_of(&[m, entry("content.xml", "")]);
    let mut m = entry("mimetype", "application/vnd.oasis.opendocument.spreadsheet");
    m.deflate = false;
    let ods_empty = zip_of(&[m, entry("content.xml", "<!-- nothing -->")]);
    for (name, f) in [
        ("document.xml", &docx_empty),
        ("workbook.xml", &xlsx_empty),
        ("content.xml", &odt_empty),
        ("content.xml", &ods_empty),
    ] {
        let v = read(f);
        assert_eq!(code(&v), "malformed", "{name}: {v}");
        assert!(v["error"].as_str().unwrap().contains(name), "{v}");
    }
    // An empty but well-formed document is still fine.
    let v = read(&docx(""));
    ok(&v);
    assert_eq!(v["item_count"], 0);
}
