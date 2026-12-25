/**
 * Word / Excel / OpenDocument compare through the C++ bridge
 * (RustCore::officeDiff / officeRead, rust-core/src/office.rs). Parsing
 * detail, zip-bomb and fuzz coverage live in the Rust tests
 * (office_tests.rs); this pins the wrapper contract the UI builds on: the
 * JSON shapes, error codes, empty sides, non-ASCII text and speed, and the
 * compare page GitOfficeDiff builds from them.
 * Fixtures are built here as stored zips, so no binary files are committed.
 */

#include "src/git_office_diff.h"
#include "src/rustbridge.h"

#include <QByteArray>
#include <QCoreApplication>
#include <QElapsedTimer>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QString>
#include <QStringList>
#include <QVector>

#include <cstdio>
#include <utility>

static int g_pass = 0, g_fail = 0;

static void check(const char *what, bool ok, const QString &detail = {}) {
    if (ok) {
        std::printf("  [PASS] %s\n", what);
        ++g_pass;
    } else {
        std::printf("  [FAIL] %s%s%s\n", what, detail.isEmpty() ? "" : " — ",
                    detail.toUtf8().constData());
        ++g_fail;
    }
}

static QString dump(const QJsonObject &o) {
    return QString::fromUtf8(QJsonDocument(o).toJson(QJsonDocument::Compact)).left(600);
}

// ── Minimal stored-zip writer ──

static quint32 crc32(const QByteArray &d) {
    quint32 c = 0xFFFFFFFFu;
    for (char ch : d) {
        c ^= quint8(ch);
        for (int k = 0; k < 8; ++k) c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
    }
    return ~c;
}

static void put16(QByteArray &b, quint16 v) {
    b.append(char(v & 0xFF));
    b.append(char(v >> 8));
}
static void put32(QByteArray &b, quint32 v) {
    put16(b, quint16(v & 0xFFFF));
    put16(b, quint16(v >> 16));
}

static QByteArray zipOf(const QVector<std::pair<QString, QByteArray>> &entries) {
    QByteArray out, central;
    for (const auto &e : entries) {
        const QByteArray name = e.first.toUtf8();
        const quint32 crc = crc32(e.second);
        const quint32 off = quint32(out.size());
        put32(out, 0x04034b50u);
        put16(out, 20);
        put16(out, 0x0800);
        put16(out, 0); // stored
        put16(out, 0);
        put16(out, 0x21);
        put32(out, crc);
        put32(out, quint32(e.second.size()));
        put32(out, quint32(e.second.size()));
        put16(out, quint16(name.size()));
        put16(out, 0);
        out.append(name);
        out.append(e.second);

        put32(central, 0x02014b50u);
        put16(central, 20);
        put16(central, 20);
        put16(central, 0x0800);
        put16(central, 0);
        put16(central, 0);
        put16(central, 0x21);
        put32(central, crc);
        put32(central, quint32(e.second.size()));
        put32(central, quint32(e.second.size()));
        put16(central, quint16(name.size()));
        put16(central, 0); // extra
        put16(central, 0); // comment
        put16(central, 0); // disk
        put16(central, 0); // internal attrs
        put32(central, 0); // external attrs
        put32(central, off);
        central.append(name);
    }
    const quint32 cdOff = quint32(out.size());
    out.append(central);
    put32(out, 0x06054b50u);
    put16(out, 0);
    put16(out, 0);
    put16(out, quint16(entries.size()));
    put16(out, quint16(entries.size()));
    put32(out, quint32(central.size()));
    put32(out, cdOff);
    put16(out, 0);
    return out;
}

static QString esc(QString s) {
    return s.replace(QLatin1Char('&'), QLatin1String("&amp;"))
        .replace(QLatin1Char('<'), QLatin1String("&lt;"))
        .replace(QLatin1Char('>'), QLatin1String("&gt;"));
}

static const char *kRelNs = "http://schemas.openxmlformats.org/officeDocument/2006/relationships";

static QByteArray packageRels(const QString &target) {
    return QStringLiteral("<?xml version=\"1.0\"?><Relationships "
                          "xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">"
                          "<Relationship Id=\"rId1\" Type=\"%1/officeDocument\" Target=\"%2\"/>"
                          "</Relationships>")
        .arg(QLatin1String(kRelNs), target)
        .toUtf8();
}

// sheets: (name, <sheetData> inner XML); sst: plain shared strings.
static QByteArray xlsx(const QVector<std::pair<QString, QString>> &sheets,
                       const QStringList &sst = {}) {
    QVector<std::pair<QString, QByteArray>> e;
    e.append({QStringLiteral("_rels/.rels"), packageRels(QStringLiteral("xl/workbook.xml"))});
    QString wb = QStringLiteral("<workbook xmlns:r=\"%1\"><sheets>").arg(QLatin1String(kRelNs));
    QString rels = QStringLiteral(
        "<Relationships xmlns=\"http://schemas.openxmlformats.org/package/2006/relationships\">");
    for (int i = 0; i < sheets.size(); ++i) {
        const int n = i + 1;
        wb += QStringLiteral("<sheet name=\"%1\" sheetId=\"%2\" r:id=\"rId%2\"/>")
                  .arg(esc(sheets[i].first))
                  .arg(n);
        rels += QStringLiteral("<Relationship Id=\"rId%1\" Type=\"%2/worksheet\" "
                               "Target=\"worksheets/sheet%1.xml\"/>")
                    .arg(n)
                    .arg(QLatin1String(kRelNs));
        e.append({QStringLiteral("xl/worksheets/sheet%1.xml").arg(n),
                  QStringLiteral("<worksheet><sheetData>%1</sheetData></worksheet>")
                      .arg(sheets[i].second)
                      .toUtf8()});
    }
    wb += QStringLiteral("</sheets></workbook>");
    rels += QStringLiteral("<Relationship Id=\"rIdS\" Type=\"%1/sharedStrings\" "
                           "Target=\"sharedStrings.xml\"/></Relationships>")
                .arg(QLatin1String(kRelNs));
    QString sx = QStringLiteral("<sst>");
    for (const QString &s : sst) sx += QStringLiteral("<si><t>%1</t></si>").arg(esc(s));
    sx += QStringLiteral("</sst>");
    e.append({QStringLiteral("xl/workbook.xml"), wb.toUtf8()});
    e.append({QStringLiteral("xl/_rels/workbook.xml.rels"), rels.toUtf8()});
    e.append({QStringLiteral("xl/sharedStrings.xml"), sx.toUtf8()});
    return zipOf(e);
}

static QByteArray docx(const QStringList &paras) {
    QString body;
    for (const QString &p : paras)
        body += QStringLiteral("<w:p><w:r><w:t xml:space=\"preserve\">%1</w:t></w:r></w:p>")
                    .arg(esc(p));
    const QString doc = QStringLiteral(
                            "<w:document xmlns:w=\"http://schemas.openxmlformats.org/"
                            "wordprocessingml/2006/main\"><w:body>%1</w:body></w:document>")
                            .arg(body);
    return zipOf({{QStringLiteral("_rels/.rels"), packageRels(QStringLiteral("word/document.xml"))},
                  {QStringLiteral("word/document.xml"), doc.toUtf8()}});
}

static QJsonObject firstWhere(const QJsonArray &a, const QString &key, const QString &val) {
    for (const QJsonValue &v : a)
        if (v.toObject().value(key).toString() == val) return v.toObject();
    return {};
}

// ── Compare page helpers ──

static GitOfficeDiff::Colors pageColors() {
    GitOfficeDiff::Colors c;
    c.text = QStringLiteral("#111111");
    c.muted = QStringLiteral("#777777");
    c.border = QStringLiteral("#dddddd");
    c.card = QStringLiteral("#ffffff");
    c.head = QStringLiteral("#eeeeee");
    c.addBg = QStringLiteral("#e6ffec");
    c.addFg = QStringLiteral("#116329");
    c.delBg = QStringLiteral("#ffebe9");
    c.delFg = QStringLiteral("#82071e");
    c.modBg = QStringLiteral("#fff8c5");
    c.modFg = QStringLiteral("#6e5400");
    return c;
}

// The page as the reader sees it: tags dropped, entities decoded.
static QString pageText(const QString &html) {
    QString t = html;
    t.replace(QRegularExpression(QStringLiteral("<br>|</p>|</tr>")), QStringLiteral("\n"));
    t.remove(QRegularExpression(QStringLiteral("<[^>]*>")));
    t.replace(QLatin1String("&nbsp;"), QLatin1String(" "));
    t.replace(QLatin1String("&rarr;"), QLatin1String("->"));
    t.replace(QLatin1String("&middot;"), QLatin1String("|"));
    t.replace(QLatin1String("&lt;"), QLatin1String("<"));
    t.replace(QLatin1String("&gt;"), QLatin1String(">"));
    t.replace(QLatin1String("&quot;"), QLatin1String("\""));
    t.replace(QLatin1String("&#39;"), QLatin1String("'"));
    t.replace(QLatin1String("&amp;"), QLatin1String("&"));
    return t;
}

// Rows QTextBrowser has to lay out: table rows and paragraphs.
static int pageRows(const QString &html) {
    return html.count(QLatin1String("<tr")) + html.count(QLatin1String("<p "));
}

static QJsonObject parseJson(const QString &s) {
    return QJsonDocument::fromJson(s.toUtf8()).object();
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);

    // ── Spreadsheet diff ──
    {
        const QByteArray oldX = xlsx(
            {{QStringLiteral("Data"),
              QStringLiteral("<row r=\"1\"><c r=\"A1\"><v>1</v></c><c r=\"B1\"><v>2</v></c>"
                             "<c r=\"C1\" t=\"s\"><v>0</v></c><c r=\"D1\"><f>A1+B1</f><v>3</v></c></row>")},
             {QStringLiteral("Gone"), QStringLiteral("<row r=\"1\"><c r=\"Z9\"><v>9</v></c></row>")}},
            {QStringLiteral("old text")});
        const QByteArray newX = xlsx(
            {{QStringLiteral("Data"),
              QStringLiteral("<row r=\"1\"><c r=\"A1\"><v>1</v></c><c r=\"B1\"><v>5</v></c>"
                             "<c r=\"D1\"><f>A1*B1</f><v>5</v></c><c r=\"E1\" t=\"s\"><v>0</v></c></row>")},
             {QStringLiteral("बिक्री"), QStringLiteral("<row r=\"2\"><c r=\"B2\" t=\"s\"><v>0</v></c></row>")}},
            {QStringLiteral("नमस्ते 你好")});
        const QJsonObject d = RustCore::officeDiff(oldX, newX);
        check("xlsx diff ok", d.value(QStringLiteral("ok")).toBool(), dump(d));
        check("kind spreadsheet", d.value(QStringLiteral("kind")).toString() == QLatin1String("spreadsheet"));
        check("formats", d.value(QStringLiteral("old_format")).toString() == QLatin1String("xlsx") &&
                             d.value(QStringLiteral("new_format")).toString() == QLatin1String("xlsx"));
        const QJsonArray sheets = d.value(QStringLiteral("sheets")).toArray();
        check("three sheet entries (Data, new, removed)", sheets.size() == 3, dump(d));
        const QJsonObject data = firstWhere(sheets, QStringLiteral("name"), QStringLiteral("Data"));
        check("Data changed", data.value(QStringLiteral("status")).toString() == QLatin1String("changed"));
        const QJsonArray ch = data.value(QStringLiteral("changes")).toArray();
        QStringList refs;
        for (const QJsonValue &c : ch) refs << c.toObject().value(QStringLiteral("ref")).toString();
        check("changed refs in order", refs == QStringList({"B1", "C1", "D1", "E1"}), refs.join(','));
        const QJsonObject b1 = firstWhere(ch, QStringLiteral("ref"), QStringLiteral("B1"));
        check("B1 old/new", b1.value(QStringLiteral("old")).toString() == QLatin1String("2") &&
                                b1.value(QStringLiteral("new")).toString() == QLatin1String("5") &&
                                b1.value(QStringLiteral("type")).toString() == QLatin1String("modified"));
        check("B1 row/col numbers", b1.value(QStringLiteral("row")).toInt() == 1 &&
                                        b1.value(QStringLiteral("col")).toInt() == 2);
        const QJsonObject c1 = firstWhere(ch, QStringLiteral("ref"), QStringLiteral("C1"));
        check("C1 removed, new is null", c1.value(QStringLiteral("type")).toString() == QLatin1String("removed") &&
                                             c1.value(QStringLiteral("new")).isNull() &&
                                             c1.value(QStringLiteral("old")).toString() == QLatin1String("old text"));
        const QJsonObject d1 = firstWhere(ch, QStringLiteral("ref"), QStringLiteral("D1"));
        check("D1 formula change", d1.value(QStringLiteral("old_formula")).toString() == QLatin1String("A1+B1") &&
                                       d1.value(QStringLiteral("new_formula")).toString() == QLatin1String("A1*B1"));
        const QJsonObject e1 = firstWhere(ch, QStringLiteral("ref"), QStringLiteral("E1"));
        check("E1 added with non-ASCII shared string",
              e1.value(QStringLiteral("new")).toString() == QStringLiteral("नमस्ते 你好"), dump(e1));
        const QJsonObject added = firstWhere(sheets, QStringLiteral("name"), QStringLiteral("बिक्री"));
        check("Devanagari sheet added", added.value(QStringLiteral("status")).toString() == QLatin1String("added") &&
                                            added.value(QStringLiteral("old_index")).isNull());
        const QJsonObject gone = firstWhere(sheets, QStringLiteral("name"), QStringLiteral("Gone"));
        check("sheet removed", gone.value(QStringLiteral("status")).toString() == QLatin1String("removed") &&
                                   gone.value(QStringLiteral("new_index")).isNull());
        check("totals", d.value(QStringLiteral("change_count")).toInt() == 6 &&
                            d.value(QStringLiteral("sheets_added")).toInt() == 1 &&
                            d.value(QStringLiteral("sheets_removed")).toInt() == 1 &&
                            !d.value(QStringLiteral("truncated")).toBool(),
              dump(d));
    }

    // ── Read one version ──
    {
        const QByteArray x = xlsx({{QStringLiteral("S"),
                                    QStringLiteral("<row r=\"1\"><c r=\"A1\" t=\"s\"><v>0</v></c>"
                                                   "<c r=\"B1\"><f>LEN(A1)</f><v>4</v></c></row>"
                                                   "<row r=\"3\"><c r=\"C3\" t=\"b\"><v>1</v></c></row>")}},
                                  {QStringLiteral("日本語")});
        const QJsonObject r = RustCore::officeRead(x);
        check("read ok", r.value(QStringLiteral("ok")).toBool(), dump(r));
        const QJsonObject s = r.value(QStringLiteral("sheets")).toArray().at(0).toObject();
        const QJsonArray cells = s.value(QStringLiteral("cells")).toArray();
        check("three cells", cells.size() == 3, dump(r));
        check("rows/cols extent", s.value(QStringLiteral("rows")).toInt() == 3 &&
                                      s.value(QStringLiteral("cols")).toInt() == 3);
        check("A1 CJK value", cells.at(0).toObject().value(QStringLiteral("value")).toString() == QStringLiteral("日本語"));
        check("B1 formula", cells.at(1).toObject().value(QStringLiteral("formula")).toString() == QLatin1String("LEN(A1)"));
        check("A1 has no formula key", !cells.at(0).toObject().contains(QStringLiteral("formula")));
        check("C3 boolean", cells.at(2).toObject().value(QStringLiteral("value")).toString() == QLatin1String("TRUE"));
        const QJsonObject capped = RustCore::officeRead(x, RustCore::OfficeKind::Spreadsheet, 1);
        check("maxItems truncates", capped.value(QStringLiteral("truncated")).toBool() &&
                                        capped.value(QStringLiteral("cell_count")).toInt() == 3);
    }

    // ── Document diff ──
    {
        const QJsonObject d = RustCore::officeDiff(
            docx({QStringLiteral("Title"), QStringLiteral("नमस्ते दुनिया"), QStringLiteral("Remove me please"),
                  QStringLiteral("我喜欢苹果")}),
            docx({QStringLiteral("Title"), QStringLiteral("नमस्ते भारत"), QStringLiteral("我喜欢香蕉"),
                  QStringLiteral("Brand new paragraph")}),
            RustCore::OfficeKind::Document);
        check("docx diff ok", d.value(QStringLiteral("ok")).toBool(), dump(d));
        const QJsonArray e = d.value(QStringLiteral("entries")).toArray();
        QStringList ops;
        for (const QJsonValue &v : e) ops << v.toObject().value(QStringLiteral("op")).toString();
        check("ops", ops == QStringList({"equal", "modified", "removed", "modified", "added"}), ops.join(','));
        const QJsonObject m = e.at(1).toObject();
        check("modified texts", m.value(QStringLiteral("old_text")).toString() == QStringLiteral("नमस्ते दुनिया") &&
                                    m.value(QStringLiteral("text")).toString() == QStringLiteral("नमस्ते भारत"));
        QString oldJoin, newJoin;
        for (const QJsonValue &sv : m.value(QStringLiteral("segments")).toArray()) {
            const QJsonObject s = sv.toObject();
            const QString op = s.value(QStringLiteral("op")).toString();
            if (op != QLatin1String("added")) oldJoin += s.value(QStringLiteral("text")).toString();
            if (op != QLatin1String("removed")) newJoin += s.value(QStringLiteral("text")).toString();
        }
        check("segments rebuild both texts", oldJoin == m.value(QStringLiteral("old_text")).toString() &&
                                                 newJoin == m.value(QStringLiteral("text")).toString());
        const QJsonArray cjk = e.at(3).toObject().value(QStringLiteral("segments")).toArray();
        check("CJK word change is per character",
              cjk.size() == 3 && cjk.at(1).toObject().value(QStringLiteral("text")).toString() == QStringLiteral("苹果"),
              dump(e.at(3).toObject()));
        check("doc counts", d.value(QStringLiteral("added")).toInt() == 1 &&
                                d.value(QStringLiteral("removed")).toInt() == 1 &&
                                d.value(QStringLiteral("modified")).toInt() == 2 &&
                                d.value(QStringLiteral("unchanged")).toInt() == 1);
        const QJsonObject r = RustCore::officeRead(docx({QStringLiteral("only")}));
        check("read document", r.value(QStringLiteral("kind")).toString() == QLatin1String("document") &&
                                   r.value(QStringLiteral("items")).toArray().at(0).toObject().value(QStringLiteral("text")).toString() == QLatin1String("only"));
    }

    // ── Empty sides and errors ──
    {
        const QByteArray x = xlsx({{QStringLiteral("S"), QStringLiteral("<row r=\"1\"><c r=\"A1\"><v>1</v></c></row>")}});
        const QJsonObject added = RustCore::officeDiff(QByteArray(), x);
        check("old side empty: whole file added",
              added.value(QStringLiteral("ok")).toBool() && added.value(QStringLiteral("old_format")).isNull() &&
                  added.value(QStringLiteral("sheets")).toArray().at(0).toObject().value(QStringLiteral("status")).toString() == QLatin1String("added"),
              dump(added));
        auto codeOf = [](const QJsonObject &o) {
            return o.value(QStringLiteral("ok")).toBool() ? QStringLiteral("<ok>")
                                                          : o.value(QStringLiteral("code")).toString();
        };
        check("both empty", codeOf(RustCore::officeDiff({}, {})) == QLatin1String("empty"));
        check("garbage", codeOf(RustCore::officeRead("not a zip at all")) == QLatin1String("not_office"));
        QByteArray cfb = QByteArray::fromHex("D0CF11E0A1B11AE1");
        cfb.append(QByteArray(512, '\0'));
        check("legacy .xls/.doc", codeOf(RustCore::officeRead(cfb)) == QLatin1String("legacy_format"));
        cfb.append(QByteArray::fromRawData("E\0n\0c\0r\0y\0p\0t\0i\0o\0n\0I\0n\0f\0o\0", 28));
        check("password-protected", codeOf(RustCore::officeRead(cfb)) == QLatin1String("encrypted"));
        check("kind mismatch", codeOf(RustCore::officeDiff(x, docx({QStringLiteral("a")}))) == QLatin1String("kind_mismatch"));
        check("kind mismatch on read",
              codeOf(RustCore::officeRead(x, RustCore::OfficeKind::Document)) == QLatin1String("kind_mismatch"));
        const QJsonObject trunc = RustCore::officeRead(x.left(x.size() / 2));
        check("damaged zip", codeOf(trunc) == QLatin1String("malformed") &&
                                 !trunc.value(QStringLiteral("error")).toString().isEmpty());
        const QJsonObject side = RustCore::officeDiff("junk", x);
        check("error names the side", side.value(QStringLiteral("error")).toString().startsWith(QLatin1String("old version")),
              dump(side));
    }

    // ── File-name routing ──
    {
        RustCore::OfficeKind k = RustCore::OfficeKind::Auto;
        check("xlsx is a spreadsheet", RustCore::officeKindForPath(QStringLiteral("/a/b/Report.XLSX"), &k) &&
                                           k == RustCore::OfficeKind::Spreadsheet);
        check("odt is a document", RustCore::officeKindForPath(QStringLiteral("notes.odt"), &k) &&
                                       k == RustCore::OfficeKind::Document);
        check("ods / docm", RustCore::officeKindForPath(QStringLiteral("x.ods")) &&
                                RustCore::officeKindForPath(QStringLiteral("C:\\dir\\y.docm")));
        check("not office", !RustCore::officeKindForPath(QStringLiteral("a.csv")) &&
                                !RustCore::officeKindForPath(QStringLiteral("dir.xlsx/file")) &&
                                !RustCore::officeKindForPath(QStringLiteral(".docx")) &&
                                !RustCore::officeKindForPath(QStringLiteral("README")));
    }


    // ── The compare page (GitOfficeDiff) ──
    {
        const GitOfficeDiff::Colors c = pageColors();
        const auto row = [](int r, const QString &v) {
            return QStringLiteral("<row r=\"%1\"><c r=\"A%1\"><v>%2</v></c></row>").arg(r).arg(v);
        };
        const QByteArray abc = xlsx({{QStringLiteral("Alpha"), row(1, "1")},
                                     {QStringLiteral("Beta"), row(1, "2")},
                                     {QStringLiteral("Gamma"), row(1, "3")}});
        const QByteArray bca = xlsx({{QStringLiteral("Beta"), row(1, "2")},
                                     {QStringLiteral("Gamma"), row(1, "3")},
                                     {QStringLiteral("Alpha"), row(1, "1")}});
        const QString moved = pageText(GitOfficeDiff::toHtml(RustCore::officeDiff(abc, bca), c));
        check("page: a moved sheet tab is shown, on that sheet only",
              moved.count(QLatin1String("tab moved")) == 1 &&
                  moved.contains(QLatin1String("Alpha | tab moved")) &&
                  moved.contains(QLatin1String("reordered")),
              moved.left(600));
        const QString same = pageText(GitOfficeDiff::toHtml(RustCore::officeDiff(abc, abc), c));
        check("page: sheets in the same order are not 'moved'",
              !same.contains(QLatin1String("moved")) && !same.contains(QLatin1String("reordered")),
              same.left(400));

        const QString retyped = pageText(GitOfficeDiff::toHtml(
            parseJson(QStringLiteral(
                "{\"ok\":true,\"kind\":\"document\",\"change_count\":2,\"entries\":["
                "{\"type\":\"h\",\"level\":1,\"op\":\"modified\",\"old_type\":\"h\","
                "\"old_level\":2,\"old_text\":\"Outlook\",\"text\":\"Outlook\","
                "\"segments\":[{\"op\":\"equal\",\"text\":\"Outlook\"}]},"
                "{\"type\":\"h\",\"level\":2,\"op\":\"modified\",\"old_type\":\"p\","
                "\"old_text\":\"Costs\",\"text\":\"Costs\","
                "\"segments\":[{\"op\":\"equal\",\"text\":\"Costs\"}]}]}")),
            c));
        check("page: a heading-level change says what it was",
              retyped.contains(QLatin1String("Outlook (was heading 2)")), retyped.left(600));
        check("page: body text made a heading says so",
              retyped.contains(QLatin1String("Costs (was body text)")), retyped.left(600));

        // Rust stopped listing at its output cap (3 listed), below max_changes.
        const QString capped = pageText(GitOfficeDiff::toHtml(
            parseJson(QStringLiteral(
                "{\"ok\":true,\"kind\":\"spreadsheet\",\"change_count\":9000,\"listed\":3,"
                "\"max_changes\":5000,\"truncated\":true,\"sheets\":[{\"name\":\"S\","
                "\"old_index\":0,\"new_index\":0,\"status\":\"changed\",\"change_count\":9000,"
                "\"changes\":[{\"ref\":\"A1\",\"type\":\"added\",\"old\":null,\"new\":\"1\"},"
                "{\"ref\":\"A2\",\"type\":\"added\",\"old\":null,\"new\":\"50%1 off %2\"},"
                "{\"ref\":\"A3\",\"type\":\"added\",\"old\":null,\"new\":\"3\"}]}]}")),
            c));
        check("page: the 'not all shown' note counts the cells listed, not max_changes",
              capped.contains(QLatin1String("Showing 3 of ")) &&
                  !capped.contains(QLatin1String("5000")) && !capped.contains(QLatin1String("5,000")),
              capped.left(600));
        check("page: %N in a cell is shown as typed", capped.contains(QLatin1String("50%1 off %2")),
              capped.left(600));

        const QJsonObject mixed = RustCore::officeDiff(abc, docx({QStringLiteral("x")}));
        const QString mixedMsg = GitOfficeDiff::errorMessage(mixed);
        check("page: a spreadsheet against a document is explained as such",
              mixed.value(QStringLiteral("code")).toString() == QLatin1String("kind_mismatch") &&
                  mixedMsg.contains(QLatin1String("spreadsheet")) &&
                  !mixedMsg.contains(QLatin1String("isn't a Word")),
              mixedMsg + QStringLiteral(" | ") + dump(mixed));

        const QString docPage = pageText(GitOfficeDiff::toHtml(
            RustCore::officeDiff(docx({QStringLiteral("a")}), docx({QStringLiteral("b")})), c));
        check("page: a document compare says headers, footnotes and comments are not compared",
              docPage.contains(QLatin1String("Headers, footers, footnotes, endnotes, comments")) &&
                  docPage.contains(QLatin1String("not compared")),
              docPage.left(600));
        check("page: a spreadsheet compare says formatting and merged cells are not compared",
              moved.contains(QLatin1String("merged cells")) &&
                  moved.contains(QLatin1String("not compared")),
              moved.left(600));

        // A huge result must not reach QTextBrowser whole (it lays the page out
        // on the GUI thread: 5000 table rows froze the window for 3-4 s).
        QString cells;
        for (int i = 1; i <= 5000; ++i)
            cells += QStringLiteral("%1{\"ref\":\"A%2\",\"type\":\"modified\",\"old\":\"%2\","
                                    "\"new\":\"x%2\"}")
                         .arg(i > 1 ? QStringLiteral(",") : QString())
                         .arg(i);
        const QString bigSheet = GitOfficeDiff::toHtml(
            parseJson(QStringLiteral("{\"ok\":true,\"kind\":\"spreadsheet\",\"change_count\":5000,"
                                     "\"listed\":5000,\"sheets\":[{\"name\":\"S\",\"status\":"
                                     "\"changed\",\"old_index\":0,\"new_index\":0,"
                                     "\"change_count\":5000,\"changes\":[%1]}]}")
                          .arg(cells)),
            c);
        check("page: 5000 changed cells draw at most kMaxRows rows",
              pageRows(bigSheet) <= GitOfficeDiff::kMaxRows + 8 &&
                  pageText(bigSheet).contains(QLatin1String("not shown")),
              QString::number(pageRows(bigSheet)));
        QString paras;
        for (int i = 0; i < 20000; ++i)
            paras += QStringLiteral("%1{\"type\":\"p\",\"op\":\"added\",\"new_index\":%2,"
                                    "\"text\":\"para %2\"}")
                         .arg(i > 0 ? QStringLiteral(",") : QString())
                         .arg(i);
        const QString bigDoc = GitOfficeDiff::toHtml(
            parseJson(QStringLiteral("{\"ok\":true,\"kind\":\"document\",\"change_count\":20000,"
                                     "\"entries\":[%1]}")
                          .arg(paras)),
            c);
        check("page: 20000 changed paragraphs draw at most kMaxRows rows",
              pageRows(bigDoc) <= GitOfficeDiff::kMaxRows + 8 &&
                  pageText(bigDoc).contains(QLatin1String("Showing ")),
              QString::number(pageRows(bigDoc)));
        QString wordy;
        const QString words = QString(GitOfficeDiff::kMaxChars, QLatin1Char('v'));
        for (int i = 0; i < 900; ++i)
            wordy += QStringLiteral("%1{\"type\":\"p\",\"op\":\"added\",\"new_index\":%2,"
                                    "\"text\":\"%3\"}")
                         .arg(i > 0 ? QStringLiteral(",") : QString())
                         .arg(i)
                         .arg(words);
        const QString wordyDoc = pageText(GitOfficeDiff::toHtml(
            parseJson(QStringLiteral("{\"ok\":true,\"kind\":\"document\",\"change_count\":900,"
                                     "\"entries\":[%1]}")
                          .arg(wordy)),
            c));
        check("page: 900 long paragraphs stop at kMaxPageChars characters",
              wordyDoc.size() < GitOfficeDiff::kMaxPageChars + 2 * GitOfficeDiff::kMaxChars + 2000 &&
                  wordyDoc.contains(QLatin1String("Showing ")),
              QString::number(wordyDoc.size()));
        const QString longText(1000000, QLatin1Char('w'));
        const QString oneLong = GitOfficeDiff::toHtml(
            parseJson(QStringLiteral("{\"ok\":true,\"kind\":\"document\",\"change_count\":1,"
                                     "\"entries\":[{\"type\":\"p\",\"op\":\"added\","
                                     "\"new_index\":0,\"text\":\"%1\"}]}")
                          .arg(longText)),
            c);
        check("page: a 1,000,000-character paragraph is cut to kMaxChars",
              oneLong.size() < GitOfficeDiff::kMaxChars + 4000 &&
                  pageText(oneLong).contains(QLatin1String("not shown")),
              QString::number(oneLong.size()));
        const QString emoji = QString(GitOfficeDiff::kMaxChars - 1, QLatin1Char('a')) +
                              QString::fromUtf8("\xF0\x9F\x98\x80 tail");
        QJsonObject e;
        e.insert(QStringLiteral("type"), QStringLiteral("p"));
        e.insert(QStringLiteral("op"), QStringLiteral("added"));
        e.insert(QStringLiteral("text"), emoji);
        QJsonObject doc;
        doc.insert(QStringLiteral("ok"), true);
        doc.insert(QStringLiteral("kind"), QStringLiteral("document"));
        doc.insert(QStringLiteral("change_count"), 1);
        doc.insert(QStringLiteral("entries"), QJsonArray{e});
        const QString cut = GitOfficeDiff::toHtml(doc, c);
        bool lone = false;
        for (int i = 0; i < cut.size(); ++i)
            if (cut.at(i).isHighSurrogate() &&
                (i + 1 >= cut.size() || !cut.at(i + 1).isLowSurrogate()))
                lone = true;
        check("page: the cut never splits a surrogate pair", !lone);
    }

    // ── Speed: 100k cells each side, 1000 changes, through the bridge ──
    {
        auto big = [](int bump) {
            QString rows;
            rows.reserve(8 << 20);
            for (int r = 1; r <= 10000; ++r) {
                rows += QStringLiteral("<row r=\"%1\">").arg(r);
                for (int c = 0; c < 10; ++c) {
                    const int v = (c == 2 && r % 10 == 0) ? r + bump : r * (c + 1);
                    rows += QStringLiteral("<c r=\"%1%2\"><v>%3</v></c>").arg(QChar('A' + c)).arg(r).arg(v);
                }
                rows += QStringLiteral("</row>");
            }
            return xlsx({{QStringLiteral("S"), rows}});
        };
        const QByteArray a = big(0), b = big(3);
        QElapsedTimer t;
        t.start();
        const QJsonObject d = RustCore::officeDiff(a, b);
        const qint64 ms = t.elapsed();
        check("100k-cell diff finds 1000 changes", d.value(QStringLiteral("change_count")).toInt() == 1000, dump(d));
        check("100k-cell diff under 5 s", ms < 5000, QString::number(ms) + QStringLiteral(" ms"));
        std::printf("  (100k-cell diff: %lld ms)\n", static_cast<long long>(ms));
    }

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
