// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef RUSTBRIDGE_H
#define RUSTBRIDGE_H

#include <QString>
#include <QByteArray>
#include <QVector>
#include <QStringList>
#include <QJsonObject>
#include <notepad_core.h>

/**
 * C++ wrapper around the Rust core library.
 * Handles memory management automatically via RAII.
 */
namespace RustCore {

struct LoadResult {
    QString text;
    QString encoding;
    int eolMode;       // 0=LF, 1=CRLF, 2=CR
    quint64 fileSize;
    int status;        // 0=ok, 1=binary, 2=too_large, 3=error
    QString errorMsg;
    bool truncated;
    quint64 maxLineLen = 0;  // longest line, in bytes
};

LoadResult loadFile(const QString &path);

// A loaded file whose UTF-8 text stays in the core's buffer: no QString is
// made, so a large file goes to the editor as bytes in one copy. The
// buffer is freed with this object (or by release()).
class FileBytes {
public:
    explicit FileBytes(const QString &path);
    ~FileBytes();
    FileBytes(const FileBytes &) = delete;
    FileBytes &operator=(const FileBytes &) = delete;

    const char *data() const { return m_r.text; }
    qint64 size() const { return m_r.text ? qint64(m_r.text_len) : 0; }
    void release();  // free the text early (the other fields stay)

    QString encoding;
    int eolMode = 0;      // 0=LF, 1=CRLF, 2=CR
    quint64 fileSize = 0;
    int status = 3;       // 0=ok, 1=binary, 2=too_large, 3=error, 4=out of memory
    QString errorMsg;
    bool truncated = false;
    quint64 maxLineLen = 0;

private:
    FileLoadResult m_r;
};

// Pretty-print JSON bytes with no input limit and `maxOut` bytes of output
// at most (the long-line view's Format JSON; run it off the GUI thread).
// True with the formatted bytes in *out, or false with the reason in *why.
bool formatJsonCapped(const QByteArray &json, int indent, quint64 maxOut, QByteArray *out,
                      QString *why);
bool saveFile(const QString &path, const QString &text, const QString &encoding);

// Text operations
QString sortLines(const QString &text, int mode);
QString removeDuplicates(const QString &text, int mode);
QString removeEmptyLines(const QString &text, int mode);
QString trimLines(const QString &text, int mode);
QString reverseLines(const QString &text);
QString joinLines(const QString &text, const QString &separator);
QString convertCase(const QString &text, int mode);
QString convertWhitespace(const QString &text, int tabWidth, int mode);

// Search
//
// A match is a RANGE, not a point. Callers used to highlight
// pattern.toUtf8().size() bytes at each offset, which is wrong for every regex
// (`\d+` is three pattern bytes and matches any number of digits) and wrong for
// case-insensitive hits whose matched text differs in byte length from the
// needle. Both offsets and lengths are UTF-8 byte counts into the original text.
struct Match {
    size_t start;
    size_t length;
};

QVector<Match> findAll(const QString &text, const QString &pattern,
                       bool isRegex, bool caseSensitive, bool wholeWord);
// Matches starting in [from, to) of UTF-8 bytes searched in place (no copy;
// the whole buffer is the context for ^ and \b), at most `limit` of them.
// `text` with the regex matches `spans` (byte ranges into its UTF-8, in
// order) replaced by `replacement` expanded per match, one compiled regex.
QString replaceSpans(const QString &text, const QString &pattern, bool caseSensitive,
                     const QString &replacement, const QVector<Match> &spans);
QVector<Match> findFrom(const char *data, qint64 len, const QByteArray &pattern,
                        bool isRegex, bool caseSensitive, qint64 from, qint64 to,
                        qint64 limit);
size_t countMatches(const QString &text, const QString &pattern,
                    bool isRegex, bool caseSensitive);
QString replaceAll(const QString &text, const QString &pattern,
                   const QString &replacement, bool isRegex, bool caseSensitive);
// Escape a literal for the patterns above. Use this, never
// QRegularExpression::escape: Qt escapes every non-ASCII character and the
// Rust regex engine rejects those escapes, so a whole-word search for
// "café" or a Hindi/CJK word silently matched nothing.
QString regexEscape(const QString &literal);

// Hashing
QString computeHash(const QByteArray &data, int algo);
QString base64Encode(const QByteArray &data);
QString base64Decode(const QByteArray &data);
QString urlEncode(const QString &text);
QString urlDecode(const QString &text);

// Diff / Compare
struct DiffEntry {
    int tag;          // 0=equal, 1=insert, 2=delete
    int leftLine;
    int rightLine;
    QString text;
};

struct DiffInfo {
    QVector<DiffEntry> entries;
    int added, removed, changed;
    bool cutShort = false;  // the time limit stopped it: the changes may not be the smallest set
};

// Exact line diff; with timeLimitMs > 0 it settles for a coarser one after that long (cutShort).
DiffInfo computeDiff(const QString &left, const QString &right, int timeLimitMs = 0);

// SQL Formatter
// dialect: "ansi" | "postgres" | "mysql" | "mssql" | "sqlite" | "plsql"
// (empty == ansi). Also accepts combo-box labels like "T-SQL (SQL Server)".
QString formatSql(const QString &text, int indentWidth = 4, bool uppercase = true,
                  const QString &dialect = QStringLiteral("ansi"));

// v0.1.49 — compact / one-line-where-possible SQL formatter.
QString formatSqlCompact(const QString &text, int indentWidth = 4, bool uppercase = true,
                         const QString &dialect = QStringLiteral("ansi"));

// JSON
// formatJson / minifyJson change whitespace only and never repair: invalid
// or over-limit input comes back unchanged and a TransformNote Error
// (transform_note.h) carries jsonFormatRefusal's text for the formatter panel.
QString formatJson(const QString &text, int indent = 4);
// Strict validation — "" when the text is valid JSON, otherwise
// "line L, column C: <found / expected>" (or "left unchanged: input larger
// than 50 MB ..." past the size limit, which is not a parse error).
QString jsonParseError(const QString &text);
// Why formatJson (minify = false) / minifyJson would leave `text` unchanged,
// "" when it will transform it: "not valid JSON: line L, column C: ..." or
// "left unchanged: <size limit>". Callers show it verbatim, unprefixed.
QString jsonFormatRefusal(const QString &text, int indent, bool minify);
QString minifyJson(const QString &text);
// Conservative repair. Unchanged text + a TransformNote Error when the
// repair would be a guess; an Info note summarising the changes otherwise.
QString fixJson(const QString &text);
QString fixJsonReport(const QString &text);

// HTML — whitespace-only re-indentation that never changes the DOM. When
// the formatter cannot prove a document safe it returns it unchanged and,
// through `message`, says what it found and where (line, column).
QString formatHtml(const QString &text, int indent = 2);
QString formatHtml(const QString &text, int indent, QString *message);
// Removes only whitespace the browser does not render; same contract.
QString minifyHtml(const QString &text, QString *message = nullptr);

// Brackets. fixBrackets posts a TransformNote: Info listing each inserted /
// removed bracket with line and column, or Error when it declined.
QString fixBrackets(const QString &text);
QString fixBracketsReport(const QString &text);
QString checkBrackets(const QString &text);

// Phonetic typing. Schemes in priority order; candidates best first (at most
// 8), empty for an unknown scheme, empty input or non-Latin input. `exact`
// (optional) receives the rule-only reading, always one of the candidates.
struct TranslitScheme {
    QString id;         // "hi", "ko-2set", ...
    QString name;       // English name
    QString native;     // name in its own script
    QString script;     // ISO 15924 code ("Deva", "Hang", ...)
    QString kind;       // "phonetic", "keyboard", "accents" or "tones"
    bool nativeDigits;  // flags bit 0 applies (Hindi)
    QString wordChars;  // punctuation the scheme reads inside a word
};

QVector<TranslitScheme> translitSchemes();
QStringList translitConvert(const QString &scheme, const QString &input, bool nativeDigits,
                            QString *exact = nullptr);

// Word / Excel / OpenDocument compare (rust-core office.rs). The JSON shapes
// are documented in notepad_core.h above npc_office_diff. Never fails hard:
// problems come back as {"ok":false,"code":"...","error":"..."} (codes:
// empty, encrypted, legacy_format, not_office, unsupported, too_large,
// malformed, kind_mismatch, internal). Either diff side may be empty (the
// file did not exist in that version). Pass the raw file bytes, e.g. the
// stdout of `git show <rev>:<path>`.
enum class OfficeKind { Auto = 0, Spreadsheet = 1, Document = 2 };
QJsonObject officeDiff(const QByteArray &oldBytes, const QByteArray &newBytes,
                       OfficeKind kind = OfficeKind::Auto);
// One version: every sheet with its cells, or every paragraph. maxItems caps
// the cells/items listed (0 = 200000; "truncated" says when it cut).
QJsonObject officeRead(const QByteArray &bytes, OfficeKind kind = OfficeKind::Auto,
                       int maxItems = 0);
// True for .xlsx/.xlsm/.ods (Spreadsheet) and .docx/.docm/.odt (Document).
bool officeKindForPath(const QString &path, OfficeKind *kind = nullptr);

// Does `passphrase` unlock this OpenSSH private key file? 1 yes (or not
// locked), 0 wrong, -1 can't tell here (other format): ssh decides.
int sshKeyUnlocks(const QByteArray &keyFile, const QByteArray &passphrase);

} // namespace RustCore

#endif // RUSTBRIDGE_H
