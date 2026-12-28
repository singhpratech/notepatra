// SPDX-License-Identifier: GPL-3.0-or-later

#include "rustbridge.h"
#include "transform_note.h"

#include <QCoreApplication>
#include <QStringList>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include <limits>
#include <vector>

namespace RustCore {

static QString fromRust(char *s) {
    if (!s) return QString();
    QString result = QString::fromUtf8(s);
    npc_free_string(s);
    return result;
}

static QString textFromResult(TextResult r) {
    if (!r.text) return QString();
    QString result = QString::fromUtf8(r.text, r.text_len);
    npc_free_text_result(r);
    return result;
}

// The decoded text of a file. QString::fromUtf8 drops a leading EF BB BF as
// if it were a byte-order mark, but the core has already taken the file's
// BOM off: one still at the start is a character of the text (a file saved
// with two BOMs, or one starting with U+FEFF), so it is kept.
static QString fileTextFromUtf8(const char *p, qint64 len) {
    qint64 i = 0;
    while (i + 3 <= len && uchar(p[i]) == 0xEF && uchar(p[i + 1]) == 0xBB &&
           uchar(p[i + 2]) == 0xBF)
        i += 3;
    if (i == 0) return QString::fromUtf8(p, int(len));
    return QString(int(i / 3), QChar(0xFEFF)) + QString::fromUtf8(p + i, int(len - i));
}

static QByteArray toUtf8(const QString &s) {
    return s.toUtf8();
}

// ── File I/O ──

LoadResult loadFile(const QString &path) {
    QByteArray pathBytes = path.toUtf8();
    FileLoadResult r = npc_load_file(pathBytes.constData());

    LoadResult result;
    result.text = r.text ? fileTextFromUtf8(r.text, qint64(r.text_len)) : QString();
    result.encoding = fromRust(r.encoding);
    result.eolMode = r.eol_mode;
    result.fileSize = r.file_size;
    result.status = r.status;
    result.errorMsg = fromRust(r.error_msg);
    result.truncated = r.truncated != 0;
    result.maxLineLen = r.max_line_len;

    // v0.1.87 — text is now a Box<[u8]> on the Rust side (no CString
    // round-trip). Must free with npc_free_file_text which reclaims the
    // boxed slice by length, NOT with npc_free_string which would try to
    // reconstruct a CString and miscompute the size.
    if (r.text) npc_free_file_text(r.text, r.text_len);
    return result;
}

FileBytes::FileBytes(const QString &path) {
    const QByteArray pathBytes = path.toUtf8();
    m_r = npc_load_file(pathBytes.constData());
    encoding = fromRust(m_r.encoding);
    m_r.encoding = nullptr;
    errorMsg = fromRust(m_r.error_msg);
    m_r.error_msg = nullptr;
    eolMode = m_r.eol_mode;
    fileSize = m_r.file_size;
    status = m_r.status;
    truncated = m_r.truncated != 0;
    maxLineLen = m_r.max_line_len;
}

FileBytes::~FileBytes() { release(); }

void FileBytes::release() {
    if (m_r.text) npc_free_file_text(m_r.text, m_r.text_len);
    m_r.text = nullptr;
    m_r.text_len = 0;
}

bool formatJsonCapped(const QByteArray &json, int indent, quint64 maxOut, QByteArray *out,
                      QString *why) {
    int ok = 0;
    TextResult r = npc_format_json_capped(json.constData(), size_t(json.size()), indent, maxOut, &ok);
    QByteArray bytes;
    if (r.text && r.text_len > 0) {
        if (r.text_len > size_t(std::numeric_limits<int>::max())) {
            npc_free_text_result(r);
            if (why) *why = QStringLiteral("formatted JSON is larger than 2 GB");
            return false;
        }
        bytes = QByteArray(r.text, int(r.text_len));
    }
    npc_free_text_result(r);
    if (ok) {
        if (out) *out = std::move(bytes);
        return true;
    }
    if (why) *why = QString::fromUtf8(bytes);
    return false;
}

bool saveFile(const QString &path, const QString &text, const QString &encoding) {
    QByteArray pathBytes = path.toUtf8();
    QByteArray textBytes = text.toUtf8();
    QByteArray encBytes = encoding.toUtf8();
    return npc_save_file(pathBytes.constData(), textBytes.constData(),
                         textBytes.size(), encBytes.constData()) == 0;
}

// ── Text operations ──

QString sortLines(const QString &text, int mode) {
    QByteArray b = toUtf8(text);
    return textFromResult(npc_sort_lines(b.constData(), b.size(), mode));
}

QString removeDuplicates(const QString &text, int mode) {
    QByteArray b = toUtf8(text);
    return textFromResult(npc_remove_duplicates(b.constData(), b.size(), mode));
}

QString removeEmptyLines(const QString &text, int mode) {
    QByteArray b = toUtf8(text);
    return textFromResult(npc_remove_empty_lines(b.constData(), b.size(), mode));
}

QString trimLines(const QString &text, int mode) {
    QByteArray b = toUtf8(text);
    return textFromResult(npc_trim_lines(b.constData(), b.size(), mode));
}

QString reverseLines(const QString &text) {
    QByteArray b = toUtf8(text);
    return textFromResult(npc_reverse_lines(b.constData(), b.size()));
}

QString joinLines(const QString &text, const QString &separator) {
    QByteArray b = toUtf8(text);
    QByteArray s = toUtf8(separator);
    return textFromResult(npc_join_lines(b.constData(), b.size(), s.constData()));
}

QString convertCase(const QString &text, int mode) {
    QByteArray b = toUtf8(text);
    return textFromResult(npc_convert_case(b.constData(), b.size(), mode));
}

QString convertWhitespace(const QString &text, int tabWidth, int mode) {
    QByteArray b = toUtf8(text);
    return textFromResult(npc_convert_whitespace(b.constData(), b.size(), tabWidth, mode));
}

// ── Search ──

QVector<Match> findAll(const QString &text, const QString &pattern,
                       bool isRegex, bool caseSensitive, bool wholeWord) {
    QByteArray t = toUtf8(text);
    QByteArray p = toUtf8(pattern);
    SearchResult r = npc_find_all(t.constData(), t.size(), p.constData(),
                                  isRegex ? 1 : 0, caseSensitive ? 1 : 0,
                                  wholeWord ? 1 : 0);
    QVector<Match> matches;
    if (r.positions && r.count > 0) {
        matches.reserve(r.count);
        for (size_t i = 0; i < r.count; i++) {
            matches.append(Match{ r.positions[i], r.lengths ? r.lengths[i] : 0 });
        }
        npc_free_matches(r);
    }
    return matches;
}

QVector<Match> findFrom(const char *data, qint64 len, const QByteArray &pattern,
                        bool isRegex, bool caseSensitive, qint64 from, qint64 to,
                        qint64 limit) {
    SearchResult r = npc_find_from(data, size_t(len), pattern.constData(), isRegex ? 1 : 0,
                                   caseSensitive ? 1 : 0, size_t(from), size_t(to),
                                   size_t(limit));
    QVector<Match> matches;
    if (r.positions && r.count > 0) {
        matches.reserve(int(r.count));
        for (size_t i = 0; i < r.count; i++)
            matches.append(Match{ r.positions[i], r.lengths ? r.lengths[i] : 0 });
        npc_free_matches(r);
    }
    return matches;
}

size_t countMatches(const QString &text, const QString &pattern,
                    bool isRegex, bool caseSensitive) {
    QByteArray t = toUtf8(text);
    QByteArray p = toUtf8(pattern);
    return npc_count_matches(t.constData(), t.size(), p.constData(),
                             isRegex ? 1 : 0, caseSensitive ? 1 : 0);
}

QString replaceAll(const QString &text, const QString &pattern,
                   const QString &replacement, bool isRegex, bool caseSensitive) {
    QByteArray t = toUtf8(text);
    QByteArray p = toUtf8(pattern);
    QByteArray r = toUtf8(replacement);
    return textFromResult(npc_replace_all(t.constData(), t.size(), p.constData(),
                                          r.constData(), isRegex ? 1 : 0,
                                          caseSensitive ? 1 : 0));
}

QString replaceSpans(const QString &text, const QString &pattern, bool caseSensitive,
                     const QString &replacement, const QVector<Match> &spans) {
    QByteArray t = toUtf8(text);
    QByteArray p = toUtf8(pattern);
    QByteArray r = toUtf8(replacement);
    std::vector<size_t> starts, lengths;
    starts.reserve(size_t(spans.size()));
    lengths.reserve(size_t(spans.size()));
    for (const Match &m : spans) {
        starts.push_back(m.start);
        lengths.push_back(m.length);
    }
    return textFromResult(npc_replace_spans(t.constData(), size_t(t.size()), p.constData(),
                                            caseSensitive ? 1 : 0, r.constData(),
                                            starts.data(), lengths.data(), starts.size()));
}

QString regexEscape(const QString &literal) {
    QByteArray b = toUtf8(literal);
    return textFromResult(npc_regex_escape(b.constData(), b.size()));
}

// ── Hashing ──

QString computeHash(const QByteArray &data, int algo) {
    HashResult r = npc_hash(data.constData(), data.size(), algo);
    return fromRust(r.hex);
}

QString base64Encode(const QByteArray &data) {
    return textFromResult(npc_base64_encode(data.constData(), data.size()));
}

QString base64Decode(const QByteArray &data) {
    return textFromResult(npc_base64_decode(data.constData(), data.size()));
}

QString urlEncode(const QString &text) {
    QByteArray b = toUtf8(text);
    return textFromResult(npc_url_encode(b.constData(), b.size()));
}

QString urlDecode(const QString &text) {
    QByteArray b = toUtf8(text);
    return textFromResult(npc_url_decode(b.constData(), b.size()));
}

// ── Diff ──

DiffInfo computeDiff(const QString &left, const QString &right, int timeLimitMs) {
    QByteArray l = left.toUtf8();
    QByteArray r = right.toUtf8();
    ::DiffResult dr =
        timeLimitMs > 0
            ? npc_diff_limited(l.constData(), l.size(), r.constData(), r.size(), timeLimitMs)
            : npc_diff(l.constData(), l.size(), r.constData(), r.size());

    DiffInfo info;
    info.added = dr.added;
    info.removed = dr.removed;
    info.changed = dr.changed;
    info.cutShort = dr.cut_short != 0;

    if (dr.lines && dr.count > 0) {
        info.entries.reserve(dr.count);
        for (size_t i = 0; i < dr.count; i++) {
            DiffEntry entry;
            entry.tag = dr.lines[i].tag;
            entry.leftLine = dr.lines[i].left_line;
            entry.rightLine = dr.lines[i].right_line;
            entry.text = dr.lines[i].text ? QString::fromUtf8(dr.lines[i].text) : QString();
            info.entries.append(entry);
        }
        npc_free_diff(dr);
    }
    return info;
}

// ── SQL Formatter ──

// Map dialect combo-box labels (or short names) to the tags the Rust side
// understands. Centralising this keeps every caller from duplicating the
// same switch statement and means the SQL panel can forward its combo text
// verbatim.
static QByteArray normaliseDialect(const QString &raw) {
    QString s = raw.trimmed().toLower();
    if (s.isEmpty() || s.contains("ansi"))        return "ansi";
    if (s.contains("postgres"))                   return "postgres";
    if (s.contains("mysql"))                      return "mysql";
    if (s.contains("t-sql") || s.contains("tsql") ||
        s.contains("sql server") || s.contains("mssql"))
                                                  return "mssql";
    if (s.contains("sqlite"))                     return "sqlite";
    if (s.contains("pl/sql") || s.contains("plsql") || s.contains("oracle"))
                                                  return "plsql";
    return "ansi";
}

QString formatSql(const QString &text, int indentWidth, bool uppercase,
                  const QString &dialect) {
    QByteArray b = text.toUtf8();
    QByteArray d = normaliseDialect(dialect);
    return textFromResult(npc_format_sql(b.constData(), b.size(),
                                         indentWidth, uppercase ? 1 : 0,
                                         d.constData()));
}

QString formatSqlCompact(const QString &text, int indentWidth, bool uppercase,
                         const QString &dialect) {
    QByteArray b = text.toUtf8();
    QByteArray d = normaliseDialect(dialect);
    return textFromResult(npc_format_sql_compact(b.constData(), b.size(),
                                                 indentWidth, uppercase ? 1 : 0,
                                                 d.constData()));
}

// ── JSON ──
// Report text from Rust is multi-line: the banner gets a one-line summary
// (TransformNote::summarize), the tooltip the whole report. Positions in a
// fix report are in the text BEFORE the fix, which the output pane no longer
// shows, so say so.
static QString fixDetails(const QString &report) {
    // The report itself comes from the Rust core in English; only this
    // closing note about the panel is translated.
    return report.trimmed() + QStringLiteral("\n\n") +
           QCoreApplication::translate("RustCore",
                                       "Line and column numbers refer to the text before the "
                                       "fix; Show Diff shows both sides.");
}

QString jsonFormatRefusal(const QString &text, int indent, bool minify) {
    QByteArray b = text.toUtf8();
    return textFromResult(
        npc_json_format_refusal(b.constData(), b.size(), indent, minify ? 1 : 0));
}
QString formatJson(const QString &text, int indent) {
    // A parse error or a size limit: say which (a valid document is never
    // called invalid, and a refusal is never a silent "Done").
    const QString why = jsonFormatRefusal(text, indent, false);
    if (!why.isEmpty()) {
        TransformNote::post(TransformNote::Kind::Error, why);
        return text;
    }
    QByteArray b = text.toUtf8();
    return textFromResult(npc_format_json(b.constData(), b.size(), indent));
}
QString jsonParseError(const QString &text) {
    QByteArray b = text.toUtf8();
    return textFromResult(npc_json_parse_error(b.constData(), b.size()));
}
QString minifyJson(const QString &text) {
    const QString why = jsonFormatRefusal(text, 0, true);
    if (!why.isEmpty()) {
        TransformNote::post(TransformNote::Kind::Error, why);
        return text;
    }
    QByteArray b = text.toUtf8();
    return textFromResult(npc_minify_json(b.constData(), b.size()));
}
QString fixJson(const QString &text) {
    QByteArray b = text.toUtf8();
    const QString out = textFromResult(npc_fix_json(b.constData(), b.size()));
    const QString report = textFromResult(npc_fix_json_report(b.constData(), b.size()));
    if (report.startsWith(QLatin1String("Repaired")))
        TransformNote::post(TransformNote::Kind::Info, TransformNote::summarize(report),
                            fixDetails(report));
    else if (report.startsWith(QLatin1String("JSON is already valid")))
        TransformNote::post(TransformNote::Kind::Info, report.trimmed());
    else if (out == text)
        // "No changes made: ...", "input too large ... No changes made."
        TransformNote::post(TransformNote::Kind::Error, TransformNote::summarize(report),
                            report.trimmed());
    return out;
}
QString fixJsonReport(const QString &text) {
    QByteArray b = text.toUtf8();
    return textFromResult(npc_fix_json_report(b.constData(), b.size()));
}

// ── HTML ──
QString formatHtml(const QString &text, int indent) {
    QByteArray b = text.toUtf8();
    return textFromResult(npc_format_html(b.constData(), b.size(), indent));
}
QString formatHtml(const QString &text, int indent, QString *message) {
    QByteArray b = text.toUtf8();
    TextResult msg{nullptr, 0};
    QString out = textFromResult(npc_format_html_ex(b.constData(), b.size(), indent, &msg));
    QString m = textFromResult(msg);
    if (message) *message = m;
    return out;
}
QString minifyHtml(const QString &text, QString *message) {
    QByteArray b = text.toUtf8();
    TextResult msg{nullptr, 0};
    QString out = textFromResult(npc_minify_html_ex(b.constData(), b.size(), &msg));
    QString m = textFromResult(msg);
    if (message) *message = m;
    return out;
}

// ── Brackets ──
QString fixBrackets(const QString &text) {
    QByteArray b = text.toUtf8();
    const QString out = textFromResult(npc_fix_brackets(b.constData(), b.size()));
    const QString report = textFromResult(npc_fix_brackets_report(b.constData(), b.size()));
    if (report.startsWith(QLatin1String("Fixed")))
        TransformNote::post(TransformNote::Kind::Info, TransformNote::summarize(report),
                            fixDetails(report));
    else if (report.startsWith(QLatin1String("All brackets matched")))
        TransformNote::post(TransformNote::Kind::Info, report.trimmed());
    else
        TransformNote::post(TransformNote::Kind::Error, TransformNote::summarize(report),
                            report.trimmed());
    return out;
}
QString fixBracketsReport(const QString &text) {
    QByteArray b = text.toUtf8();
    return textFromResult(npc_fix_brackets_report(b.constData(), b.size()));
}
QString checkBrackets(const QString &text) {
    QByteArray b = text.toUtf8();
    return textFromResult(npc_check_brackets(b.constData(), b.size()));
}

// ── Phonetic typing ──

QVector<TranslitScheme> translitSchemes() {
    QVector<TranslitScheme> out;
    const QJsonArray arr = QJsonDocument::fromJson(fromRust(npc_translit_schemes()).toUtf8()).array();
    for (const QJsonValue &v : arr) {
        const QJsonObject o = v.toObject();
        out.append({o.value(QStringLiteral("id")).toString(),
                    o.value(QStringLiteral("name")).toString(),
                    o.value(QStringLiteral("native")).toString(),
                    o.value(QStringLiteral("script")).toString(),
                    o.value(QStringLiteral("kind")).toString(),
                    o.value(QStringLiteral("native_digits")).toBool(),
                    o.value(QStringLiteral("word_chars")).toString()});
    }
    return out;
}

QStringList translitConvert(const QString &scheme, const QString &input, bool nativeDigits,
                            QString *exact) {
    const QByteArray id = scheme.toUtf8();
    const QByteArray in = input.toUtf8();
    const QJsonObject o = QJsonDocument::fromJson(
        fromRust(npc_translit_convert(id.constData(), in.constData(), nativeDigits ? 1u : 0u))
            .toUtf8()).object();
    QStringList out;
    for (const QJsonValue &v : o.value(QStringLiteral("candidates")).toArray())
        out << v.toString();
    if (exact) *exact = o.value(QStringLiteral("exact")).toString();
    return out;
}

// ── Word / Excel / OpenDocument compare ──

static QJsonObject officeError(const QString &code, const QString &message) {
    QJsonObject o;
    o.insert(QStringLiteral("ok"), false);
    o.insert(QStringLiteral("code"), code);
    o.insert(QStringLiteral("error"), message);
    return o;
}

// Parse the core's JSON straight from its buffer (no QString round trip),
// then free it.
static QJsonObject officeJson(TextResult r) {
    if (!r.text || r.text_len == 0)
        return officeError(QStringLiteral("internal"), QStringLiteral("no result"));
    if (r.text_len > size_t(std::numeric_limits<int>::max())) {
        npc_free_text_result(r);
        return officeError(QStringLiteral("too_large"), QStringLiteral("result too large"));
    }
    QJsonParseError err{};
    const QJsonDocument doc =
        QJsonDocument::fromJson(QByteArray::fromRawData(r.text, int(r.text_len)), &err);
    npc_free_text_result(r);
    if (err.error != QJsonParseError::NoError || !doc.isObject())
        return officeError(QStringLiteral("internal"), err.errorString());
    return doc.object();
}

QJsonObject officeDiff(const QByteArray &oldBytes, const QByteArray &newBytes, OfficeKind kind) {
    return officeJson(npc_office_diff(oldBytes.constData(), size_t(oldBytes.size()),
                                      newBytes.constData(), size_t(newBytes.size()),
                                      int(kind)));
}

QJsonObject officeRead(const QByteArray &bytes, OfficeKind kind, int maxItems) {
    return officeJson(npc_office_read(bytes.constData(), size_t(bytes.size()), int(kind),
                                      size_t(qMax(0, maxItems))));
}

bool officeKindForPath(const QString &path, OfficeKind *kind) {
    const int dot = path.lastIndexOf(QLatin1Char('.'));
    const int slash = qMax(path.lastIndexOf(QLatin1Char('/')), path.lastIndexOf(QLatin1Char('\\')));
    if (dot <= slash + 1) return false;
    const QString ext = path.mid(dot + 1).toLower();
    OfficeKind k;
    if (ext == QLatin1String("xlsx") || ext == QLatin1String("xlsm") ||
        ext == QLatin1String("ods"))
        k = OfficeKind::Spreadsheet;
    else if (ext == QLatin1String("docx") || ext == QLatin1String("docm") ||
             ext == QLatin1String("odt"))
        k = OfficeKind::Document;
    else
        return false;
    if (kind) *kind = k;
    return true;
}

int sshKeyUnlocks(const QByteArray &keyFile, const QByteArray &passphrase) {
    return npc_ssh_key_unlocks(reinterpret_cast<const unsigned char *>(keyFile.constData()),
                               size_t(keyFile.size()),
                               reinterpret_cast<const unsigned char *>(passphrase.constData()),
                               size_t(passphrase.size()));
}

} // namespace RustCore
