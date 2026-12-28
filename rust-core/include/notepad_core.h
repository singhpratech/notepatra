/**
 * notepad_core.h — C API for the Rust core library.
 * Memory-safe file I/O, text processing, search, hashing.
 */

#ifndef NOTEPAD_CORE_H
#define NOTEPAD_CORE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ═══════════ Result types ═══════════ */

typedef struct {
    char *text;         /* UTF-8 text (free with npc_free_string) */
    size_t text_len;
    char *encoding;     /* Detected encoding name */
    int eol_mode;       /* 0=LF, 1=CRLF, 2=CR */
    uint64_t file_size;
    int status;         /* 0=ok, 1=binary, 2=too_large, 3=error, 4=oom */
    char *error_msg;    /* Error message if status != 0 */
    int truncated;      /* 1 if file was truncated */
    uint64_t max_line_len; /* longest line of text, in bytes (breaks not counted) */
} FileLoadResult;

typedef struct {
    size_t *positions;  /* Array of byte offsets */
    size_t *lengths;    /* Byte length of each match, parallel to positions.
                         * Under a regex the match length is unrelated to the
                         * pattern length, so callers must not infer it. */
    size_t count;
} SearchResult;

typedef struct {
    char *text;
    size_t text_len;
} TextResult;

typedef struct {
    char *hex;
} HashResult;

/* ═══════════ File I/O ═══════════ */

FileLoadResult npc_load_file(const char *path);
int npc_save_file(const char *path, const char *text, size_t text_len, const char *encoding);

/* ═══════════ Text operations ═══════════ */

/* Sort: 0=asc, 1=desc, 2=int_asc, 3=int_desc, 4=len_asc, 5=len_desc */
TextResult npc_sort_lines(const char *text, size_t len, int mode);

/* Remove dupes: 0=all, 1=consecutive */
TextResult npc_remove_duplicates(const char *text, size_t len, int mode);

/* Remove empty: 0=empty, 1=blank */
TextResult npc_remove_empty_lines(const char *text, size_t len, int mode);

/* Trim: 0=trailing, 1=leading, 2=both */
TextResult npc_trim_lines(const char *text, size_t len, int mode);

TextResult npc_reverse_lines(const char *text, size_t len);
TextResult npc_join_lines(const char *text, size_t len, const char *separator);

/* Case: 0=upper, 1=lower, 2=title, 3=sentence, 4=invert */
TextResult npc_convert_case(const char *text, size_t len, int mode);

/* Whitespace: 0=tab_to_space, 1=space_to_tab */
TextResult npc_convert_whitespace(const char *text, size_t len, int tab_width, int mode);

/* ═══════════ Search ═══════════ */

SearchResult npc_find_all(const char *text, size_t len, const char *pattern,
                          int is_regex, int case_sensitive, int whole_word);
/* Matches starting in [from, to) (byte offsets; a match may run past `to`;
   an empty match at the very end counts when to == len),
   at most `limit`, searched with the whole text as context (regex ^ and \b
   see the text before `from`). An empty match where the previous match
   ended is skipped, as in Count / Replace All. The text is not validated:
   bytes that are not UTF-8 match nothing. */
SearchResult npc_find_from(const char *text, size_t len, const char *pattern,
                           int is_regex, int case_sensitive, size_t from, size_t to,
                           size_t limit);
/* `text` with the regex matches at starts[i]/lengths[i] (byte ranges, in
   order) replaced by `replacement` expanded per match ($1, ${name}), one
   compiled regex. The text unchanged when the pattern does not compile. */
TextResult npc_replace_spans(const char *text, size_t len, const char *pattern,
                             int case_sensitive, const char *replacement,
                             const size_t *starts, const size_t *lengths, size_t count);
size_t npc_count_matches(const char *text, size_t len, const char *pattern,
                         int is_regex, int case_sensitive);
TextResult npc_replace_all(const char *text, size_t len, const char *pattern,
                           const char *replacement, int is_regex, int case_sensitive);
/* Escape regex metacharacters only; non-ASCII passes through unchanged. */
TextResult npc_regex_escape(const char *text, size_t len);

/* ═══════════ Hashing ═══════════ */

/* algo: 0=md5, 1=sha1, 2=sha256, 3=sha512 */
HashResult npc_hash(const char *data, size_t len, int algo);
TextResult npc_base64_encode(const char *data, size_t len);
TextResult npc_base64_decode(const char *data, size_t len);
TextResult npc_url_encode(const char *text, size_t len);
TextResult npc_url_decode(const char *text, size_t len);

/* ═══════════ Diff / Compare ═══════════ */

typedef struct {
    int tag;          /* 0=equal, 1=insert, 2=delete */
    int left_line;    /* line in left file (0 if insert) */
    int right_line;   /* line in right file (0 if delete) */
    char *text;       /* line content */
} DiffLine;

typedef struct {
    DiffLine *lines;
    size_t count;
    int added, removed, changed;
    int cut_short;    /* 1: the time limit stopped it; the changes may not be the smallest set */
} DiffResult;

/* Exact: the smallest set of changes, however long it takes. */
DiffResult npc_diff(const char *left, size_t left_len, const char *right, size_t right_len);
/* Like npc_diff; with limit_ms > 0 it settles for a coarser diff after that long (cut_short). */
DiffResult npc_diff_limited(const char *left, size_t left_len, const char *right, size_t right_len,
                            int limit_ms);
void npc_free_diff(DiffResult result);

/* ═══════════ SQL Formatter ═══════════ */

/* dialect: "ansi" | "postgres" | "mysql" | "mssql" | "sqlite" | "plsql"
 *          (NULL or empty = "ansi"). */
TextResult npc_format_sql(const char *text, size_t len, int indent_width,
                          int uppercase, const char *dialect);

/* v0.1.49 — compact one-line-where-possible SQL formatter. Same dialect
 * support as npc_format_sql; only the line-break policy differs. */
TextResult npc_format_sql_compact(const char *text, size_t len, int indent_width,
                                  int uppercase, const char *dialect);

/* ═══════════ JSON Formatter + Fixer ═══════════ */

/* Format / minify change whitespace only: every token (key order, duplicate
 * keys, number text, string escapes) is copied byte for byte. Invalid input
 * is returned UNCHANGED; npc_json_parse_error says why. indent is clamped to
 * 0..16. */
TextResult npc_format_json(const char *text, size_t len, int indent);
/* Format for the long-line view: no 50 MB input limit, output capped at
 * max_out bytes. *ok = 1: the result is the formatted text; *ok = 0: the
 * result says why not (parse error or size). Free with npc_free_text_result. */
TextResult npc_format_json_capped(const char *text, size_t len, int indent, uint64_t max_out,
                                  int *ok);
TextResult npc_minify_json(const char *text, size_t len);
/* Strict validation: empty text = valid JSON, otherwise
 * "line L, column C: <what was found, what was expected>". */
TextResult npc_json_parse_error(const char *text, size_t len);
/* Why npc_format_json (minify = 0) / npc_minify_json (minify != 0) would
 * return the input unchanged, or empty text when it will transform it:
 * "not valid JSON: line L, column C: ..." or "left unchanged: <size limit>"
 * (a size limit never calls a valid document invalid). */
TextResult npc_json_format_refusal(const char *text, size_t len, int indent, int minify);
/* Conservative repair: valid JSON with the same content, or the input
 * unchanged when the right repair would be a guess. */
TextResult npc_fix_json(const char *text, size_t len);
/* What npc_fix_json did (every change with line/column), or why it changed
 * nothing ("No changes made: ..."). */
TextResult npc_fix_json_report(const char *text, size_t len);

/* ═══════════ HTML Formatter ═══════════ */

/* Re-indents HTML without changing its DOM. When it cannot prove that, it
 * returns the text unchanged. */
TextResult npc_format_html(const char *text, size_t len, int indent);
/* Same, and `message` (may be NULL; free it with npc_free_text_result) is
 * set to "" on success or to why the text was left unchanged (with line and
 * column). npc_minify_html_ex removes only unrendered whitespace. */
TextResult npc_format_html_ex(const char *text, size_t len, int indent, TextResult *message);
TextResult npc_minify_html_ex(const char *text, size_t len, TextResult *message);

/* ═══════════ Bracket Fixer ═══════════ */

/* Inserts missing closers / removes stray closers, nothing else; balanced
 * input (under any reading) is returned unchanged. */
TextResult npc_fix_brackets(const char *text, size_t len);
/* What npc_fix_brackets changes, each with line/column, or why nothing. */
TextResult npc_fix_brackets_report(const char *text, size_t len);
TextResult npc_check_brackets(const char *text, size_t len);

/* ═══════════ Phonetic typing (translit/) ═══════════ */

/* JSON array, priority order:
 *   [{"id":"hi","name":"Hindi","native":"हिन्दी","script":"Deva",
 *     "kind":"phonetic","native_digits":true,"word_chars":".=^_|~0123456789"}, ...]
 * kind: "phonetic", "keyboard" (key positions, ko-2set), "accents" or "tones".
 * word_chars: non-alphanumeric characters the scheme reads inside a word
 * (keep them in the pending buffer). Free with npc_free_string. */
char *npc_translit_schemes(void);

/* Candidates for the whole pending Latin word (stateless; call again on every
 * keystroke with the full buffer):
 *   {"candidates":["काम","कम",...],"exact":"काम"}
 * At most 8, best first. "exact" is the rule-only reading (ITRANS-strict for
 * Indic, no word table) and is always one of the candidates. flags bit 0:
 * native digits (Hindi only; ignored elsewhere). Unknown scheme, empty input,
 * input over 256 characters or holding anything but printable ASCII and Latin
 * letters U+00C0..U+024F: {"candidates":[],"exact":""}. Output is NFC.
 * Never panics. Free with npc_free_string. */
char *npc_translit_convert(const char *scheme_id, const char *input_utf8, uint32_t flags);

/* Reserved: load a dictionary pack (kanji, hanzi, lexicon) for a scheme from
 * `path`. Returns 1 when loaded, 0 when not available. No packs exist yet,
 * so this always returns 0. */
int npc_translit_load_pack(const char *scheme_id, const char *path);

/* ═══════════ Word / Excel / OpenDocument compare (office.rs) ═══════════
 *
 * Reads .xlsx/.xlsm, .ods, .docx/.docm and .odt from bytes in memory (e.g.
 * `git show <rev>:path`). Both functions return UTF-8 JSON in a TextResult;
 * free it with npc_free_text_result. They never panic or abort: any failure
 * is an error object
 *   {"ok":false,"code":"...","error":"plain-English message"}
 * code: empty | encrypted (password-protected) | legacy_format (.xls/.doc)
 *       | not_office | unsupported (pptx, xlsb, odp...) | too_large
 *       | malformed | kind_mismatch | internal
 * In a diff the message starts with "old version: " or "new version: ".
 *
 * kind: 0 = detect, 1 = expect a spreadsheet, 2 = expect a document
 * (a mismatch gives code "kind_mismatch").
 * Limits: input 256 MB, 256 MB inflated per file (counted on the real
 * decompressor output), 20000 zip entries, XML nesting 256, 65535 sheets,
 * 4 000 000 cells, 1 000 000 paragraphs, 256 MB of text once shared
 * formulas, repeated ODS cells and ODF space runs are expanded. Listing
 * stops (truncated:true) once the JSON reaches 32 MB; every count stays
 * complete.
 *
 * Values are as stored: numbers and date serials as written in the file,
 * booleans TRUE/FALSE, errors like #DIV/0!; Excel's _xHHHH_ string escapes
 * are decoded (_x000D_ is a carriage return). Formulas have no leading '='
 * (xlsx: "SUM(A1:A3)", ods: "SUM([.A1:.A3])"); shared formulas are expanded
 * per cell. Document items: "p" paragraph, "h" heading (+ "level" 1..9),
 * "li" list item, "row" table row (cells joined with " | ", paragraphs in
 * a cell with " / "). Blank paragraphs are left out.
 *
 * npc_office_diff — either side may be empty (file added / deleted).
 * Spreadsheet:
 *   {"ok":true,"kind":"spreadsheet","old_format":"xlsx"|null,"new_format":"xlsx"|null,
 *    "sheets":[{"name":"Sales","old_name":"Sheet1"(only when renamed),
 *               "old_index":0|null,"new_index":0|null,
 *               "status":"unchanged"|"changed"|"added"|"removed"|"renamed",
 *               "change_count":N,"added":N,"removed":N,"modified":N,
 *               "changes":[{"ref":"C4","row":4,"col":3,
 *                           "type":"modified"|"added"|"removed",
 *                           "old":"1"|null,"new":"2"|null,
 *                           "old_formula":"A1+1"|null,"new_formula":null}]}],
 *    "change_count":N,"listed":N,"max_changes":5000,"truncated":bool,
 *    "added":N,"removed":N,"modified":N,
 *    "sheets_added":N,"sheets_removed":N,"sheets_changed":N,"sheets_renamed":N}
 *   Sheets: new tab order, then removed sheets. A renamed sheet is paired
 *   only when at least half its cells are the same. At most max_changes
 *   cells are listed across all sheets; every count is complete.
 * Document:
 *   {"ok":true,"kind":"document","old_format":"docx"|null,"new_format":...,
 *    "entries":[{"type":"p","level":2(h only),"op":"equal"|"added"|"removed",
 *                "old_index":0(not for added),"new_index":0(not for removed),"text":"..."},
 *               {"type":"p","op":"modified","old_index":3,"new_index":4,
 *                "old_type":"h","old_level":1 (only when the type changed),
 *                "old_text":"...","text":"...",
 *                "segments":[{"op":"equal"|"removed"|"added","text":"..."}]}],
 *    "change_count":N,"added":N,"removed":N,"modified":N,"unchanged":N,
 *    "listed":N,"max_entries":50000,"truncated":bool,"old_count":N,"new_count":N}
 *   Entries run in document order, unchanged paragraphs included, so the
 *   list can be shown as is. Word segments concatenate to old_text (equal +
 *   removed) and text (equal + added); ideographs compare one by one. */
TextResult npc_office_diff(const char *old_data, size_t old_len, const char *new_data,
                           size_t new_len, int kind);

/* npc_office_read — one version, for showing a whole sheet or document.
 * max_items caps the cells (or items) listed; 0 = 200000.
 *   {"ok":true,"kind":"spreadsheet","format":"xlsx","cell_count":N,"truncated":bool,
 *    "sheets":[{"name":"S","index":0,"rows":R,"cols":C,"cell_count":N,
 *               "cells":[{"ref":"A1","row":1,"col":1,"value":"x","formula":"..."(if any)}]}]}
 *   {"ok":true,"kind":"document","format":"docx","item_count":N,"truncated":bool,
 *    "items":[{"type":"h","level":1,"text":"..."}]} */
TextResult npc_office_read(const char *data, size_t len, int kind, size_t max_items);

/* ═══════════ Memory management ═══════════ */

void npc_free_string(char *s);
void npc_free_matches(SearchResult result);
void npc_free_text_result(TextResult result);

/* v0.1.87 — file-text buffer free (NOT a CString — boxed byte slice).
 * Use this for FileLoadResult.text. Other char* fields (encoding,
 * error_msg) remain CStrings and use npc_free_string. */
void npc_free_file_text(char *text, size_t text_len);

/* ═══════════ SSH Key Generator ═══════════ */

/* ── v0.1.129 — SSH key generation + OS-entropy bytes (keygen.rs) ──────────
 * All randomness: rand_core::OsRng (getrandom) — the OS CSPRNG, NOT RDRAND-
 * first like QRandomGenerator::system(). Pure Rust (RustCrypto ssh-key).     */

/* alg: 0 = Ed25519, 1 = ECDSA P-256, 2 = ECDSA P-384, 3 = RSA.
 * bits: RSA only (2048 | 3072 | 4096); ignored otherwise.
 * comment / passphrase: UTF-8, may be NULL or "". A non-empty passphrase
 * encrypts the private key (OpenSSH format, aes256-ctr + bcrypt-pbkdf, 16 rounds,
 * same as `ssh-keygen`). */
typedef struct {
    int    ok;                 /* 1 on success */
    char  *private_pem;        /* "-----BEGIN OPENSSH PRIVATE KEY-----…", trailing \n */
    size_t private_len;
    char  *public_line;        /* "ssh-ed25519 AAAA… comment\n" (authorized_keys line) */
    size_t public_len;
    char  *fingerprint;        /* "SHA256:…" (base64, no padding) — same as ssh-keygen -l */
    size_t fingerprint_len;
    char  *error_msg;          /* CString, or NULL; free with npc_free_string */
} SshKeyResult;
SshKeyResult npc_ssh_keygen(int alg, int bits, const char *comment, const char *passphrase);
/* Zero-fills every buffer before freeing (best effort — the C++ copies can't be). */
void npc_free_ssh_key(SshKeyResult r);

/* Fill `buf[0..len)` from the OS CSPRNG. Returns 1 on success, 0 on failure
 * (buf untouched). For the password generator's draws. */
int npc_random_bytes(unsigned char *buf, size_t len);

/* v0.1.142: does `pass` unlock this OpenSSH private key file's bytes?
 * 1 = yes (or the key isn't locked), 0 = wrong passphrase, -1 = can't tell
 * (not the OpenSSH format, or an unsupported key type): let ssh decide. */
int npc_ssh_key_unlocks(const unsigned char *data, size_t len,
                        const unsigned char *pass, size_t pass_len);

#ifdef __cplusplus
}
#endif

#endif /* NOTEPAD_CORE_H */
