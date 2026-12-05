// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_AI_CONTEXT_BUDGET_H
#define NOTEPATRA_AI_CONTEXT_BUDGET_H

// ═══════════════════════════════════════════════════════════════════════
// AiContextBudget — keep an AI request inside the model's context window.
//
// Pure, header-only helpers used by OllamaClient (request trimming, done-
// frame checks), AIPanel / AiTools (read_file cap) and the tests.
//
// Window policy
//   • Local Ollama: num_ctx sizes the KV cache, i.e. local memory. The window
//     is min(trained context_length when known, the user's Context limit
//     when set, else 8192 on /api/chat / 4096 on /api/generate). With no
//     user limit, a Modelfile `PARAMETER num_ctx` larger than that default is
//     honoured (still capped at the trained length); a smaller one does not
//     lower the default (the app's Context limit is the knob for that). When
//     several num_ctx lines exist the last one counts, as in Ollama. Before
//     /api/show has answered, or when it failed, the window is unknown and
//     min(user limit, default) is used, never the bare user limit.
//   • Every other backend: the window the server reports in /v1/models
//     (context_length). When it reports none, requests are not trimmed at
//     all (the server decides, as before).
//   • Every reported or parsed window is clamped to [kMinWindow, kMaxWindow];
//     0, negative, non-numeric or absurd values mean unknown.
//
// Estimate (estimateTokens): a rough imitation of a BPE tokenizer (words,
// digit groups, punctuation runs, random-looking runs, multi-byte
// characters), calibrated against cl100k counts of typical content and kept
// within [0.85, 1.5] of them (test_ai_context_budget). No tokenizer, no
// per-model constants. Images count a fixed kImageTokens each.
//
// Reply room: min(2048, window / 4), at least 256, is kept free for the
// reply. A request that is over that budget but still leaves kMinReply is
// sent with a smaller reply limit (num_predict / max_tokens = what is left).
//
// Trimming (fitMessages), in order, until the estimate fits:
//   (a) older tool results of the current turn become placeholders (tool
//       name, short args, ok/failed, "result elided");
//   (b) earlier turns are dropped, oldest first, as whole user+assistant
//       pairs, so the first message after the system prompt is a user one;
//   (c) when even that cannot get under the hard limit, older ROUNDS of the
//       current turn (an assistant tool_calls message together with its
//       results) collapse, oldest first, into one short line each
//       ("earlier in this turn: read_file path=src/x.cpp, ok");
//   (d) the newest batch of tool results is SHRUNK, never removed: cut to the
//       space left, down to a floor, and the result says so;
//   (e) final (tool-less) round only: the newest round collapses too, then
//       the summary lines, oldest first.
// The system prompt, the current user message and the newest round's system
// notes are never touched. When the request still cannot fit, the caller
// switches to the final tool-less round; it refuses only when the system
// prompt, the tool definitions and the user's message alone cannot fit.
//
// Model-agnostic: no model names, only numbers the backend reports.
// ═══════════════════════════════════════════════════════════════════════

#include <QByteArray>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QtGlobal>

#include <cmath>

namespace AiContextBudget {

constexpr int kMinWindow = 2048;
constexpr int kMaxWindow = 1048576;          // the sane maximum of any window
constexpr int kMaxUserCap = kMaxWindow;
// Reported values above this are nonsense (overflow, wrong unit): unknown.
constexpr qint64 kAbsurdWindow = qint64(64) * 1024 * 1024;
// Today's fixed Ollama values: the default window.
constexpr int kOllamaChatDefault = 8192;
constexpr int kOllamaGenerateDefault = 4096;
// Reply room: the most kept free / requested, the least reserved, and the
// least a request is ever sent with.
constexpr int kMaxReply = 2048;
constexpr int kMinReplyReserve = 256;
constexpr int kMinReply = 512;
// One attached image.
constexpr int kImageTokens = 768;
// Bounds of the cap on one tool result.
constexpr int kMinToolResultTokens = 256;
constexpr int kMaxToolResultTokens = 14000;
// read_file's own ceiling (raw content bytes).
constexpr int kReadFileMaxBytes = 32 * 1024;
// Room kept, when tools are offered, for the system notes of a final round.
constexpr int kNoteAllowance = 256;

// ── Estimate ────────────────────────────────────────────────────────────
inline bool isAsciiAlnum(uchar c) {
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

inline bool isAsciiLetter(uchar c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'); }
inline bool isAsciiDigit(uchar c) { return c >= '0' && c <= '9'; }
inline bool isAsciiSpace(uchar c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }
inline bool isRunChar(uchar c) {  // base64 / id alphabet
    return isAsciiAlnum(c) || c == '+' || c == '/' || c == '=' || c == '_' || c == '-';
}
inline bool isLower(uchar c) { return c >= 'a' && c <= 'z'; }
inline bool isUpper(uchar c) { return c >= 'A' && c <= 'Z'; }

// One camel-case piece of a word, in hundredths of a token: a common word is
// one token; a piece with few vowels (random letters: base64, keys) costs
// about 1.6 letters a token.
inline qint64 letterPieceCost(const uchar *w, int n) {
    if (n <= 3) return 100;
    int vowels = 0;
    for (int k = 0; k < n; ++k) {
        switch (w[k] | 0x20) {
        case 'a': case 'e': case 'i': case 'o': case 'u': case 'y': ++vowels; break;
        default: break;
        }
    }
    if (vowels * 5 < n) return qint64(n) * 125 / 2;
    return 100 + qint64((n - 1) / 10) * 100;
}

// A rough BPE imitation, calibrated on cl100k counts of typical content
// (see test_ai_context_budget): words and camel-case pieces ~1 token, digit
// runs 3 digits a token, punctuation runs 2 characters a token, a single
// space joins the next word, a JSON escape is a token of its own (letters
// after it start a new word), long random-looking runs of
// [A-Za-z0-9+/=_-] (base64, hashes, UUIDs) 1.5 bytes a token, 2-byte
// characters (accented Latin, Cyrillic) 0.45, 3-byte characters (CJK,
// Indic) 1.25, 4-byte characters (emoji) 2.
inline int estimateTokens(const QByteArray &utf8) {
    const int n = int(utf8.size());
    if (n <= 0) return 0;
    const uchar *p = reinterpret_cast<const uchar *>(utf8.constData());
    qint64 t = 0;  // hundredths of a token: integer, so the result is exact
    int i = 0;
    while (i < n) {
        const uchar c = p[i];
        if (c >= 0x80) {
            if (c >= 0xF0) { t += 200; i += 4; }
            else if (c >= 0xE0) { t += 125; i += 3; }
            else if (c >= 0xC0) { t += 45; i += 2; }
            else ++i;  // stray continuation byte
            continue;
        }
        if (isRunChar(c)) {
            int j = i;
            while (j < n && isRunChar(p[j])) ++j;
            if (j - i >= 16) {
                int pieces = 0;
                for (int k = i; k < j; ++k) {
                    if (!isAsciiAlnum(p[k])) continue;
                    if (k == i || !isAsciiAlnum(p[k - 1])
                        || isAsciiDigit(p[k - 1]) != isAsciiDigit(p[k])
                        || (isLower(p[k - 1]) && isUpper(p[k])))
                        ++pieces;
                }
                if (double(j - i) / qMax(1, pieces) < 3.0) {  // random-looking
                    t += qint64(j - i) * 200 / 3;
                    i = j;
                    continue;
                }
            }
        }
        if (isAsciiLetter(c)) {
            int j = i;
            while (j < n && isAsciiLetter(p[j])) ++j;
            int start = i;
            for (int k = i + 1; k < j; ++k) {
                const bool split = (isLower(p[k - 1]) && isUpper(p[k]))
                                   || (isUpper(p[k - 1]) && isUpper(p[k]) && k + 1 < j
                                       && isLower(p[k + 1]));
                if (split) {
                    t += letterPieceCost(p + start, k - start);
                    start = k;
                }
            }
            t += letterPieceCost(p + start, j - start);
            i = j;
            continue;
        }
        if (isAsciiDigit(c)) {
            int j = i;
            while (j < n && isAsciiDigit(p[j])) ++j;
            t += qint64((j - i + 2) / 3) * 100;
            i = j;
            continue;
        }
        if (isAsciiSpace(c)) {
            int j = i, newlines = 0;
            while (j < n && isAsciiSpace(p[j])) {
                if (p[j] == '\n') ++newlines;
                ++j;
            }
            const int len = j - i;
            if (!(len == 1 && c == ' '))
                t += qint64(qMax(1, newlines) + (len > 16 ? 1 : 0)) * 100;
            i = j;
            continue;
        }
        if (c == '\\') {  // a JSON escape
            t += 100;
            i += (i + 1 < n && p[i + 1] == 'u') ? 6 : 2;
            continue;
        }
        int j = i;
        while (j < n && p[j] < 0x80 && !isAsciiAlnum(p[j]) && !isAsciiSpace(p[j]) && p[j] != '\\')
            ++j;
        t += qint64((j - i + 1) / 2) * 100;
        i = j;
    }
    return int((t + 99) / 100);
}
inline int estimateTokens(const QString &s) { return estimateTokens(s.toUtf8()); }

// The JSON string literal `s` becomes inside a message (quotes, escapes).
inline QByteArray jsonEscaped(const QString &s) {
    const QByteArray a = QJsonDocument(QJsonArray{s}).toJson(QJsonDocument::Compact);
    return a.mid(1, a.size() - 2);
}
// What a tool result costs as sent: its text embedded in the message JSON.
inline int resultTokens(const QString &content) { return estimateTokens(jsonEscaped(content)); }

// Tokens one message costs, with image payloads (Ollama "images", OpenAI
// image_url content parts) counted as kImageTokens each instead of their
// base64 size.
inline int messageTokens(const QJsonObject &m) {
    QJsonObject copy = m;
    int extra = 0;
    const QJsonValue imgs = copy.value(QStringLiteral("images"));
    if (imgs.isArray()) {
        extra += kImageTokens * imgs.toArray().size();
        copy.remove(QStringLiteral("images"));
    }
    const QJsonValue content = copy.value(QStringLiteral("content"));
    if (content.isArray()) {
        QJsonArray parts;
        for (const QJsonValue &p : content.toArray()) {
            const QString type = p.toObject().value(QStringLiteral("type")).toString();
            if (type == QLatin1String("image_url") || type == QLatin1String("image")
                || type == QLatin1String("input_image"))
                extra += kImageTokens;
            else
                parts.append(p);
        }
        copy[QStringLiteral("content")] = parts;
    }
    return estimateTokens(QJsonDocument(copy).toJson(QJsonDocument::Compact)) + extra;
}

inline int estimateMessagesTokens(const QJsonArray &messages) {
    int t = 0;
    for (const QJsonValue &v : messages) t += messageTokens(v.toObject());
    return t;
}

inline int estimateJsonTokens(const QJsonArray &arr) {
    return arr.isEmpty() ? 0
                         : estimateTokens(QJsonDocument(arr).toJson(QJsonDocument::Compact));
}

// ── Window discovery ────────────────────────────────────────────────────
// 0, negative, absurd -> 0 (unknown); otherwise [kMinWindow, kMaxWindow].
inline int clampWindow(qint64 n) {
    if (n <= 0 || n > kAbsurdWindow) return 0;
    return int(qBound<qint64>(kMinWindow, n, kMaxWindow));
}
// 64-bit read of a JSON number or numeric string; 0 when it is neither.
inline qint64 jsonInt64(const QJsonValue &v) {
    if (v.isDouble()) {
        const double d = v.toDouble();
        if (!std::isfinite(d) || d <= 0 || d > double(kAbsurdWindow) * 2) return d > 0 ? -1 : 0;
        return qint64(d);
    }
    if (v.isString()) {
        bool ok = false;
        const qint64 n = v.toString().trimmed().toLongLong(&ok);
        return ok ? n : 0;
    }
    return 0;
}

// What a backend told us about a model's window. Ollama /api/show gives the
// trained length and the Modelfile num_ctx; other backends one number,
// stored as `trained`.
struct ReportedWindow {
    int trained = 0;  // model_info <arch>.context_length / context_length
    int numCtx = 0;   // Modelfile PARAMETER num_ctx (Ollama)
    bool known() const { return trained > 0 || numCtx > 0; }
};

// Ollama /api/show: the LAST num_ctx line of `parameters` (as Ollama uses
// it) and model_info "<arch>.context_length".
inline ReportedWindow windowFromOllamaShow(const QJsonObject &show) {
    ReportedWindow w;
    static const QRegularExpression re(QStringLiteral("(?:^|\\n)\\s*num_ctx\\s+(-?\\d+)"));
    QRegularExpressionMatchIterator it =
        re.globalMatch(show.value(QStringLiteral("parameters")).toString());
    qint64 last = 0;
    bool any = false;
    while (it.hasNext()) {
        bool ok = false;
        const qint64 n = it.next().captured(1).toLongLong(&ok);
        last = ok ? n : 0;
        any = true;
    }
    if (any) w.numCtx = clampWindow(last);
    const QJsonObject info = show.value(QStringLiteral("model_info")).toObject();
    for (auto i = info.begin(); i != info.end(); ++i) {
        if (!i.key().endsWith(QLatin1String(".context_length"))) continue;
        const int n = clampWindow(jsonInt64(i.value()));
        if (n > 0) {
            w.trained = n;
            break;
        }
    }
    return w;
}

// OpenAI-compatible /v1/models entry: "context_length" (OpenRouter and
// others), "max_context_length", "context_window", or
// top_provider.context_length. 0 = unknown.
inline int contextWindowFromOpenAiModel(const QJsonObject &entry) {
    for (const char *k : {"context_length", "max_context_length", "context_window"}) {
        const int n = clampWindow(jsonInt64(entry.value(QLatin1String(k))));
        if (n > 0) return n;
    }
    return clampWindow(jsonInt64(entry.value(QStringLiteral("top_provider")).toObject()
                                     .value(QStringLiteral("context_length"))));
}

// Local Ollama window (see the header comment). userCap <= 0 = not set.
inline int ollamaWindow(const ReportedWindow &w, int userCap, int todayDefault) {
    const int def = qMax(todayDefault, w.numCtx);  // a larger Modelfile num_ctx counts
    const int wanted = userCap > 0 ? qBound(kMinWindow, userCap, kMaxWindow) : def;
    const int limit = w.trained > 0 ? w.trained : def;  // unknown: never above the default
    return qMax(kMinWindow, qMin(wanted, limit));
}

// Any other backend: the reported window; 0 = unknown, do not trim.
inline int remoteWindow(const ReportedWindow &w) { return w.trained > 0 ? w.trained : 0; }

// ── Budgets ─────────────────────────────────────────────────────────────
// Tokens kept free for the reply.
inline int replyReserve(int window) {
    return qMax(kMinReplyReserve, qMin(kMaxReply, window / 4));
}
// Tokens the messages may use, tool definitions already taken off.
inline int promptBudget(int window, int toolTokens) {
    return qMax(256, window - replyReserve(window) - toolTokens - 64);
}
// The most the messages may take before a request is not sendable: the
// budget with the reply room cut to kMinReply (or the reserve, if smaller).
inline int hardPromptBudget(int window, int toolTokens) {
    return qMax(256, window - toolTokens - qMin(kMinReply, replyReserve(window)));
}
// num_predict / max_tokens: what is actually left, within
// [min(kMinReply, reserve), kMaxReply]; kMaxReply when the window is unknown.
inline int replyTokens(int window, int promptTokens, int toolTokens) {
    if (window <= 0) return kMaxReply;
    const int left = window - promptTokens - toolTokens;
    return qBound(qMin(kMinReply, replyReserve(window)), left, kMaxReply);
}

// Cap on one tool result (tokens, as sent): about a third of the prompt
// budget. 0 = no cap (window unknown).
inline int toolResultTokenCap(int window) {
    if (window <= 0) return 0;
    return qBound(kMinToolResultTokens, promptBudget(window, 0) / 3, kMaxToolResultTokens);
}
// read_file's own cap: a little under the tool-result cap, so a result at
// read_file's cap is never cut again when it is inserted (credential
// redaction may add a few bytes). 0 = none.
inline int readFileTokenCap(int window) {
    const int cap = toolResultTokenCap(window);
    return cap > 0 ? qMax(kMinToolResultTokens / 2, cap - 32) : 0;
}

// ── Shrinking one tool result ───────────────────────────────────────────
// Largest k in [lo, hi] for which ok(k) holds (lo - 1 when none). `ok` is
// monotone; only values it accepted are returned.
template <typename F>
inline int largestFitting(int lo, int hi, F ok) {
    int best = lo - 1;
    while (lo <= hi) {
        const int mid = lo + (hi - lo) / 2;
        if (ok(mid)) {
            best = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return best;
}
// `n` characters of `s`, never ending inside a surrogate pair.
inline QString safeLeft(const QString &s, int n) {
    n = qBound(0, n, int(s.size()));
    if (n > 0 && n < s.size() && s.at(n - 1).isHighSurrogate()) --n;
    return s.left(n);
}
// The part of `text` that can matter for a result of maxTokens: every token
// covers at most a few characters, so nothing past this can be kept.
inline QString keepablePrefix(const QString &text, int maxTokens) {
    const qint64 bound = qint64(qMax(0, maxTokens)) * 4 + 64;
    return bound >= text.size() ? text : safeLeft(text, int(bound));
}
inline QVector<int> lineEnds(const QString &s) {  // index just after each '\n'
    QVector<int> ends;
    for (int i = s.indexOf(QLatin1Char('\n')); i >= 0; i = s.indexOf(QLatin1Char('\n'), i + 1))
        ends.append(i + 1);
    return ends;
}

inline QString toCompact(const QJsonObject &o) {
    return QString::fromUtf8(QJsonDocument(o).toJson(QJsonDocument::Compact));
}

inline const QString &lineCutMarker() {
    static const QString m = QStringLiteral("  ⟪line cut: too long to show here⟫");
    return m;
}

// Shrink one tool result (the JSON text the model receives) so it costs at
// most maxTokens as sent. A read_file result keeps its shape: its content is
// cut at a line boundary, at least the first line is kept (cut and marked
// when it alone is too long), and next_offset / hint say where to continue,
// always past what was shown. Any other result becomes a small object with
// the start of the original and a note on how to ask for less. Results
// already within maxTokens are returned unchanged; maxTokens <= 0 = no cap.
inline QString shrinkToolResult(const QString &content, int maxTokens) {
    if (maxTokens <= 0) return content;
    if (resultTokens(content) <= maxTokens) return content;
    const auto fits = [maxTokens](const QString &s) { return resultTokens(s) <= maxTokens; };

    QJsonObject root = QJsonDocument::fromJson(content.toUtf8()).object();
    QJsonObject res = root.value(QStringLiteral("result")).toObject();
    const QJsonValue body = res.value(QStringLiteral("content"));
    if (root.value(QStringLiteral("ok")).toBool() && body.isString()
        && res.contains(QStringLiteral("lines_emitted"))) {
        const int offset = qMax(1, res.value(QStringLiteral("offset")).toInt(1));
        const QString text = keepablePrefix(body.toString(), maxTokens);
        const QVector<int> ends = lineEnds(text);
        auto build = [&](const QString &kept, int lines, bool lineCut) {
            QJsonObject r = res;
            const int next = offset + qMax(1, lines);
            r[QStringLiteral("content")] = kept;
            r[QStringLiteral("lines_emitted")] = qMax(lines, lineCut ? 1 : 0);
            r[QStringLiteral("truncated")] = true;
            r[QStringLiteral("next_offset")] = next;
            if (lineCut) {
                r[QStringLiteral("line_cut")] = true;
                r[QStringLiteral("hint")] = QStringLiteral(
                    "Line %1 is too long to show in full here; it was cut. The rest of that "
                    "line cannot be shown. Continue with offset=%2.").arg(offset).arg(next);
            } else {
                r[QStringLiteral("hint")] = QStringLiteral(
                    "Shortened to fit the model's context window; continue with offset=%1.")
                                                .arg(next);
            }
            QJsonObject o = root;
            o[QStringLiteral("result")] = r;
            return toCompact(o);
        };
        const int k = largestFitting(1, ends.size(), [&](int n) {
            return fits(build(text.left(ends.at(n - 1)), n, false));
        });
        if (k >= 1) return build(text.left(ends.at(k - 1)), k, false);
        // Not even one whole line: keep the start of the first, marked.
        const QString first = ends.isEmpty() ? text : text.left(ends.first() - 1);
        const int c = largestFitting(0, first.size(), [&](int n) {
            return fits(build(safeLeft(first, n) + lineCutMarker() + QLatin1Char('\n'), 1, true));
        });
        return build(safeLeft(first, qMax(0, c)) + lineCutMarker() + QLatin1Char('\n'), 1, true);
    }

    QJsonObject o;
    o[QStringLiteral("truncated_by_host")] = true;
    o[QStringLiteral("original_bytes")] = int(content.toUtf8().size());
    o[QStringLiteral("note")] = QStringLiteral(
        "This tool result was too large for the model's context window and was cut "
        "to its first part (below). Ask for less: a narrower path or pattern, a "
        "smaller max_rows / LIMIT, or read_file with offset and limit.");
    const QString text = keepablePrefix(content, maxTokens);
    auto build = [&](const QString &partial) {
        QJsonObject x = o;
        x[QStringLiteral("partial")] = partial;
        x[QStringLiteral("shown_bytes")] = int(partial.toUtf8().size());
        return toCompact(x);
    };
    const QVector<int> ends = lineEnds(text);
    const int k = largestFitting(1, ends.size(), [&](int n) {
        return fits(build(text.left(ends.at(n - 1))));
    });
    if (k >= 1) return build(text.left(ends.at(k - 1)));
    const int c = largestFitting(0, text.size(), [&](int n) { return fits(build(safeLeft(text, n))); });
    return build(safeLeft(text, qMax(0, c)));
}

// ── Placeholders and summaries ──────────────────────────────────────────
inline bool isElided(const QJsonObject &toolMsg) {
    return toolMsg.value(QStringLiteral("content")).toString().startsWith(
        QLatin1String("{\"elided\":true"));
}

// Arguments for a placeholder / a shortened tool call: large values (write
// content, long SQL, objects) are REMOVED, not cut, and one separate field
// says what was left out ("_omitted": "content, 3000 chars"), so the model
// never sees a half value with a marker inside it that it could copy into a
// later call.
inline QJsonObject omitLargeArgs(const QJsonObject &args, int maxChars = 160) {
    QJsonObject out;
    QStringList omitted;
    for (auto it = args.begin(); it != args.end(); ++it) {
        int size = -1;
        if (it.value().isString()) {
            size = int(it.value().toString().size());
        } else if (it.value().isObject()) {
            size = int(QJsonDocument(it.value().toObject()).toJson(QJsonDocument::Compact).size());
        } else if (it.value().isArray()) {
            size = int(QJsonDocument(it.value().toArray()).toJson(QJsonDocument::Compact).size());
        }
        if (size > maxChars)
            omitted << QStringLiteral("%1, %2 chars").arg(it.key()).arg(size);
        else
            out[it.key()] = it.value();
    }
    if (!omitted.isEmpty()) out[QStringLiteral("_omitted")] = omitted.join(QStringLiteral("; "));
    return out;
}

// "ok" / "failed" / "" for a tool message's content.
inline QString resultStatus(const QString &content) {
    const QJsonObject o = QJsonDocument::fromJson(content.toUtf8()).object();
    if (o.contains(QStringLiteral("ok")))
        return o.value(QStringLiteral("ok")).toBool() ? QStringLiteral("ok") : QStringLiteral("failed");
    if (o.value(QStringLiteral("truncated_by_host")).toBool()) return QStringLiteral("ok, shortened");
    return QString();
}

inline const QString &summaryPrefix() {
    static const QString p = QStringLiteral("earlier in this turn: ");
    return p;
}
// One line for a collapsed call: name, short scalar args, status.
inline QString summaryLine(const QString &name, const QJsonObject &args, const QString &status) {
    QStringList bits;
    for (auto it = args.begin(); it != args.end(); ++it) {
        if (it.key().startsWith(QLatin1Char('_'))) continue;
        QString v;
        if (it.value().isString()) {
            v = it.value().toString();
            if (v.size() > 80) continue;
            v.replace(QLatin1Char('\n'), QLatin1Char(' '));
        } else if (it.value().isDouble()) {
            v = QString::number(it.value().toDouble());
        } else if (it.value().isBool()) {
            v = it.value().toBool() ? QStringLiteral("true") : QStringLiteral("false");
        } else {
            continue;
        }
        bits << it.key() + QLatin1Char('=') + v;
    }
    QString line = summaryPrefix() + name;
    if (!bits.isEmpty()) line += QLatin1Char(' ') + bits.join(QLatin1Char(' '));
    return line + QStringLiteral(", ") + (status.isEmpty() ? QStringLiteral("done") : status);
}
inline bool isSummary(const QJsonObject &m) {
    return m.value(QStringLiteral("role")).toString() == QLatin1String("assistant")
           && !m.contains(QStringLiteral("tool_calls"))
           && m.value(QStringLiteral("content")).toString().startsWith(summaryPrefix());
}

// Tokens of what is never trimmed: the system prompt (index 0) and the
// current user message.
inline int essentialTokens(const QJsonArray &messages, int currentUserIndex) {
    int t = 0;
    if (!messages.isEmpty()
        && messages.at(0).toObject().value(QStringLiteral("role")).toString()
               == QLatin1String("system"))
        t += messageTokens(messages.at(0).toObject());
    if (currentUserIndex > 0 && currentUserIndex < messages.size())
        t += messageTokens(messages.at(currentUserIndex).toObject());
    return t;
}

// ── Fitting a conversation ──────────────────────────────────────────────
struct FitReport {
    int before = 0;          // estimated tokens before
    int after = 0;           // estimated tokens after
    int elided = 0;          // older tool results replaced by placeholders
    int dropped = 0;         // earlier-turn messages dropped (whole pairs)
    int shrunk = 0;          // newest tool results cut to fit
    int collapsed = 0;       // rounds of this turn reduced to summary lines
    bool fits = true;        // after <= budget
    bool fitsHard = true;    // after <= hard budget: sendable
    // {name, args} of each call whose result the model no longer sees
    // (original args), so the caller can let the model call it again.
    QJsonArray elidedCalls;
};

// See the header comment. `currentUserIndex` is the index of the current
// turn's user message in `messages` (updated when messages before it are
// dropped). Index 0 is kept when it is the system prompt. hardBudget < 0
// means the same as budget. finalRound: the request offers no tools, so the
// newest round may collapse too (step e).
inline FitReport fitMessages(QJsonArray &messages, int &currentUserIndex, int budget,
                             int hardBudget = -1, bool finalRound = false) {
    if (hardBudget < 0) hardBudget = budget;
    hardBudget = qMax(hardBudget, budget);
    FitReport r;
    QVector<int> sizes;
    sizes.reserve(messages.size());
    int total = 0;
    for (const QJsonValue &v : messages) {
        const int t = messageTokens(v.toObject());
        sizes.append(t);
        total += t;
    }
    r.before = total;
    r.after = total;
    if (total <= budget) return r;

    const QString kRole = QStringLiteral("role");
    const QString kContent = QStringLiteral("content");
    const QString kToolCalls = QStringLiteral("tool_calls");
    auto roleOf = [&](int i) { return messages.at(i).toObject().value(kRole).toString(); };
    auto setMsg = [&](int i, const QJsonObject &m) {
        messages[i] = m;
        const int t = messageTokens(m);
        total += t - sizes[i];
        sizes[i] = t;
    };
    auto removeMsg = [&](int i) {
        total -= sizes[i];
        sizes.remove(i);
        messages.removeAt(i);
    };
    auto insertMsg = [&](int i, const QJsonObject &m) {
        const int t = messageTokens(m);
        messages.insert(i, m);
        sizes.insert(i, t);
        total += t;
    };

    // Rounds of the current turn: an assistant message with tool_calls, then
    // its tool results and any system notes, up to the next such message.
    struct Round { int assistant; int end; };
    auto rounds = [&]() {
        QVector<Round> out;
        for (int i = qMax(0, currentUserIndex + 1); i < messages.size(); ++i) {
            const QJsonObject m = messages.at(i).toObject();
            if (m.value(kRole).toString() == QLatin1String("assistant") && m.contains(kToolCalls))
                out.append(Round{i, i + 1});
            else if (!out.isEmpty())
                out.last().end = i + 1;
        }
        return out;
    };
    auto callOf = [&](int assistant, int call) {
        const QJsonArray calls = messages.at(assistant).toObject().value(kToolCalls).toArray();
        QJsonObject fn = calls.at(call).toObject().value(QStringLiteral("function")).toObject();
        const QJsonValue av = fn.value(QStringLiteral("arguments"));
        const QJsonObject args = av.isObject()
            ? av.toObject() : QJsonDocument::fromJson(av.toString().toUtf8()).object();
        return qMakePair(fn.value(QStringLiteral("name")).toString(), args);
    };
    auto toolName = [&](const QJsonObject &m, const QString &fallback) {
        QString n = m.value(QStringLiteral("tool_name")).toString();
        if (n.isEmpty()) n = m.value(QStringLiteral("name")).toString();
        return n.isEmpty() ? fallback : n;
    };
    auto reportCall = [&](const QString &name, const QJsonObject &args) {
        r.elidedCalls.append(QJsonObject{{QStringLiteral("name"), name},
                                         {QStringLiteral("args"), args}});
    };

    auto elide = [&](int msgIdx, int assistant, int call) {
        QJsonObject m = messages.at(msgIdx).toObject();
        if (isElided(m)) return;
        QString name;
        QJsonObject args;
        if (assistant >= 0) {
            QJsonObject a = messages.at(assistant).toObject();
            QJsonArray calls = a.value(kToolCalls).toArray();
            if (call < calls.size()) {
                const auto nc = callOf(assistant, call);
                name = nc.first;
                args = nc.second;
                // The call's own large arguments (write_file content) go too.
                QJsonObject c = calls.at(call).toObject();
                QJsonObject fn = c.value(QStringLiteral("function")).toObject();
                const QJsonObject shortA = omitLargeArgs(args);
                if (fn.value(QStringLiteral("arguments")).isObject())
                    fn[QStringLiteral("arguments")] = shortA;
                else
                    fn[QStringLiteral("arguments")] = toCompact(shortA);
                c[QStringLiteral("function")] = fn;
                calls[call] = c;
                a[kToolCalls] = calls;
                setMsg(assistant, a);
            }
        }
        name = toolName(m, name);
        const QString status = resultStatus(m.value(kContent).toString());
        QJsonObject ph;
        ph[QStringLiteral("tool")] = name;
        ph[QStringLiteral("args")] = omitLargeArgs(args);
        if (!status.isEmpty()) ph[QStringLiteral("ok")] = status.startsWith(QLatin1String("ok"));
        ph[QStringLiteral("note")] = QStringLiteral(
            "result elided to save context; call the tool again if you need it");
        // QJsonDocument sorts keys; put "elided" first by hand so isElided()
        // is a cheap prefix test.
        m[kContent] = QStringLiteral("{\"elided\":true,") + toCompact(ph).mid(1);
        setMsg(msgIdx, m);
        reportCall(name, args);
        ++r.elided;
    };

    // Collapse one round into summary lines in the summary message right
    // after the current user message. Its system notes go too, unless
    // keepNotes (the newest round's notes, e.g. "answer now").
    auto collapse = [&](const Round &rd, bool keepNotes) {
        QStringList lines;
        int call = 0;
        for (int i = rd.assistant + 1; i < rd.end; ++i) {
            if (roleOf(i) != QLatin1String("tool")) continue;
            const QJsonObject m = messages.at(i).toObject();
            const auto nc = callOf(rd.assistant, call++);
            const QString content = m.value(kContent).toString();
            QString status;
            if (isElided(m)) {
                const QJsonObject ph = QJsonDocument::fromJson(content.toUtf8()).object();
                if (ph.contains(QStringLiteral("ok")))
                    status = ph.value(QStringLiteral("ok")).toBool() ? QStringLiteral("ok")
                                                                     : QStringLiteral("failed");
            } else {
                status = resultStatus(content);
                reportCall(toolName(m, nc.first), nc.second);
            }
            lines << summaryLine(toolName(m, nc.first), nc.second, status);
        }
        for (int i = rd.end - 1; i >= rd.assistant; --i) {
            if (keepNotes && roleOf(i) == QLatin1String("system")) continue;
            removeMsg(i);
        }
        const int at = currentUserIndex + 1;
        if (at < messages.size() && isSummary(messages.at(at).toObject())) {
            QJsonObject s = messages.at(at).toObject();
            s[kContent] = s.value(kContent).toString() + QLatin1Char('\n') + lines.join(QLatin1Char('\n'));
            setMsg(at, s);
        } else if (!lines.isEmpty()) {
            insertMsg(at, QJsonObject{{kRole, QStringLiteral("assistant")},
                                      {kContent, lines.join(QLatin1Char('\n'))}});
        }
        ++r.collapsed;
    };

    // (a) the current turn's older tool results, oldest first.
    {
        const QVector<Round> rs = rounds();
        for (int ri = 0; ri + 1 < rs.size() && total > budget; ++ri) {
            int call = 0;
            for (int i = rs[ri].assistant + 1; i < rs[ri].end && total > budget; ++i)
                if (roleOf(i) == QLatin1String("tool")) elide(i, rs[ri].assistant, call++);
        }
    }

    // (b) earlier turns, oldest first, as whole user+assistant pairs: never
    // index 0 when it is the system prompt, never the current user message
    // or anything after it, and never leave a non-user message first.
    const int firstHistory =
        (!messages.isEmpty() && roleOf(0) == QLatin1String("system")) ? 1 : 0;
    while (total > budget && currentUserIndex > firstHistory) {
        removeMsg(firstHistory);
        --currentUserIndex;
        ++r.dropped;
        while (currentUserIndex > firstHistory && roleOf(firstHistory) != QLatin1String("user")) {
            removeMsg(firstHistory);
            --currentUserIndex;
            ++r.dropped;
        }
    }

    // The newest round's results, and what the request would cost if they
    // were all cut to the floor.
    auto newestTools = [&]() {
        QVector<int> idx;
        const QVector<Round> rs = rounds();
        if (rs.isEmpty()) return idx;
        for (int i = rs.last().assistant + 1; i < rs.last().end; ++i)
            if (roleOf(i) == QLatin1String("tool") && !isElided(messages.at(i).toObject()))
                idx.append(i);
        return idx;
    };
    const int floorMsg = kMinToolResultTokens + 24;
    auto totalAtFloor = [&]() {
        int t = total;
        for (int i : newestTools()) t -= qMax(0, sizes[i] - floorMsg);
        return t;
    };

    // (c) still over the hard limit even with the newest results at their
    // floor: collapse older rounds of this turn, oldest first.
    while (totalAtFloor() > hardBudget) {
        const QVector<Round> rs = rounds();
        if (rs.size() < 2) break;
        collapse(rs.first(), false);
    }

    // (d) the newest batch: shrink, never remove. Share the space left
    // evenly, with a floor per result.
    if (total > budget) {
        const QVector<int> newest = newestTools();
        if (!newest.isEmpty()) {
            int newestTokens = 0;
            for (int i : newest) newestTokens += sizes[i];
            const int room = budget - (total - newestTokens);
            const int each = qMax(floorMsg, room / newest.size());
            for (int i : newest) {
                if (sizes[i] <= each) continue;
                QJsonObject m = messages.at(i).toObject();
                const QString c = m.value(kContent).toString();
                const int wrapper = sizes[i] - resultTokens(c);
                const QString s = shrinkToolResult(c, qMax(kMinToolResultTokens / 2, each - wrapper));
                if (s != c) {
                    m[kContent] = s;
                    setMsg(i, m);
                    ++r.shrunk;
                }
            }
        }
    }

    // (e) final round still over the hard limit: the newest round collapses
    // too (its notes stay), then summary lines go, oldest first.
    if (finalRound && total > hardBudget) {
        const QVector<Round> rs = rounds();
        for (int i = 0; i < rs.size() && total > hardBudget; ++i) {
            const QVector<Round> now = rounds();
            if (now.isEmpty()) break;
            collapse(now.first(), now.size() == 1);
        }
        const int at = currentUserIndex + 1;
        if (total > hardBudget && at < messages.size() && isSummary(messages.at(at).toObject())) {
            QJsonObject s = messages.at(at).toObject();
            QStringList lines = s.value(kContent).toString().split(QLatin1Char('\n'));
            int hidden = 0;
            while (total > hardBudget && !lines.isEmpty()) {
                lines.removeFirst();
                ++hidden;
                QStringList shown = lines;
                shown.prepend(summaryPrefix() + QStringLiteral("%1 step(s) not shown").arg(hidden));
                s[kContent] = shown.join(QLatin1Char('\n'));
                setMsg(at, s);
            }
            if (total > hardBudget) removeMsg(at);
        }
    }

    r.after = total;
    r.fits = total <= budget;
    r.fitsHard = total <= hardBudget;
    return r;
}

// Ollama trims a prompt longer than num_ctx; prompt_eval_count then sits at
// the window. (A cached prefix lowers the count, so this never fires falsely
// on a reused cache; it can miss a truncation, never invent one.)
inline bool promptLikelyTruncated(int promptEvalCount, int numCtx) {
    if (promptEvalCount <= 0 || numCtx <= 0) return false;
    return promptEvalCount >= numCtx - qMax(32, numCtx / 64);
}

// System note for a final round the host forced because the conversation
// no longer fits the window with tools.
inline QString contextFullNote() {
    return QStringLiteral(
        "This turn has grown too long for the model's context window, so no tools are "
        "available for this reply. Answer the user's request now from the tool results "
        "above. If something is still unknown, say what it is and what you would check next.");
}

}  // namespace AiContextBudget

#endif  // NOTEPATRA_AI_CONTEXT_BUDGET_H
