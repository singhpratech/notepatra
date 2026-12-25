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
//     when set, else 8192 on /api/chat and /api/generate). With no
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
// digits, punctuation runs, random-looking runs, multi-byte characters). It
// is approximate. It is given what is sent: messages serialized as JSON, so
// a control byte in the text is counted as its \u00XX escape, about the one
// token the model sees. On the pinned samples
// (test_ai_context_budget) it stays at or above 0.90 of the largest of the
// Qwen3, cl100k and o200k counts, but on other content it can be far below
// the real count: in an offline comparison with those three and Gemma 4 it
// came to 0.37 of the largest count on random rare Cyrillic letters, 0.43
// on Latin-1 symbols, 0.45 on random Hangul, 0.62 on half-width katakana
// and 0.66 on Russian in capitals. No tokenizer, no per-model constants.
// Images count a fixed kImageTokens each.
// When a server counts a prompt higher than estimated, later requests to
// that model are planned with the estimate raised by that ratio (planRequest's
// factor, nextEstimateFactor): the factor only rises and is capped at 3, and
// the first request of a model has no such correction. It learns only from
// counts the app reads: on Ollama a prompt kept from the previous request is
// left out of the count, and many OpenAI-compatible servers report their
// count in a form the app does not read yet. A request that is
// still too long: Ollama cuts the prompt to the window itself, and the app
// shows a notice when the count Ollama reports shows the cut
// (promptLikelyTruncated); other OpenAI-compatible servers answer with their
// own error, which the app shows.
//
// Reply room: min(2048, window / 4), at least 256, is kept free for the
// reply. A request that is over that budget but still leaves kMinReply is
// sent with a smaller reply limit (num_predict / max_tokens = what is left).
// Earlier turns stay while the whole request leaves min(reserve, 1024) for
// the reply, and are dropped only down to that; this turn's older tool
// results are shortened first, toward the full reserve, and the steps after
// the drop aim at the full reserve only once no earlier turn is left.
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
#include <climits>
#include <algorithm>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QtGlobal>

#include <cmath>
#include <vector>

namespace AiContextBudget {

constexpr int kMinWindow = 2048;
constexpr int kMaxWindow = 1048576;          // the sane maximum of any window
constexpr int kMaxUserCap = kMaxWindow;
// Reported values above this are nonsense (overflow, wrong unit): unknown.
constexpr qint64 kAbsurdWindow = qint64(64) * 1024 * 1024;
// The default local Ollama window, for /api/chat and /api/generate alike.
constexpr int kOllamaChatDefault = 8192;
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

inline bool isVowel(uchar c) {
    switch (c | 0x20) {
    case 'a': case 'e': case 'i': case 'o': case 'u': case 'y': return true;
    default: return false;
    }
}

// One camel-case piece of a word, in hundredths of a token. A common word is
// one token. A piece with few vowels (random letters: base64, keys) costs
// about 1.6 letters a token. From 8 letters on, no piece counts less than
// 3.5 letters a token (compounds, words run together like hashtags), or 1.8
// letters a token when it does not read like words: under 30 % vowels, or
// many runs of 3 consonants (random letters, DNA, protein codes).
inline qint64 letterPieceCost(const uchar *w, int n) {
    if (n <= 3) return 100;
    int vowels = 0, clusters = 0, run = 0;
    for (int k = 0; k < n; ++k) {
        if (isVowel(w[k])) {
            ++vowels;
            run = 0;
        } else if (++run == 3) {
            ++clusters;
        }
    }
    if (vowels * 5 < n) return qint64(n) * 125 / 2;
    const qint64 words = 100 + qint64((n - 1) / 10) * 100;
    if (n < 8) return words;
    if (vowels * 10 < n * 3 || clusters * 6 > n) return qMax(words, qint64(n) * 500 / 9);
    return qMax(words, qint64(n) * 200 / 7);
}

// Cost of one character outside ASCII, in hundredths of a token, by Unicode
// block. Each value was measured on ordinary text in that script: what the
// estimate needs per character to reach the largest count of three published
// tokenizers (Qwen3, cl100k, o200k), rounded up; the samples and their counts
// are pinned in test_ai_context_budget. Other tokenizers (Gemma's among them)
// were not part of the fit and can count more on some scripts; other text in
// the same script (rarer letters, marks, capitals) can also count more.
// A character in a block nobody measured costs kUnmeasuredPerByte per UTF-8
// byte: the worst ratio measured (Armenian on cl100k, 1.08 tokens a byte), so
// a script nobody tested is overestimated rather than undercounted.
struct CharCost {
    uint lo, hi;
    int cost;
};
constexpr int kUnmeasuredPerByte = 110;
constexpr CharCost kCharCosts[] = {
    {0x0080, 0x00FF, 45},    // Latin-1 (French, German, Spanish)
    {0x0100, 0x024F, 120},   // Latin Extended A and B (Polish, Turkish, Czech)
    {0x0370, 0x03FF, 105},   // Greek
    {0x0400, 0x052F, 70},    // Cyrillic
    {0x0530, 0x058F, 220},   // Armenian
    {0x0590, 0x05FF, 120},   // Hebrew
    {0x0600, 0x06FF, 95},    // Arabic, Persian
    {0x0750, 0x077F, 95},    // Arabic supplement
    {0x08A0, 0x08FF, 95},    // Arabic extended
    {0x0900, 0x097F, 125},   // Devanagari
    {0x0980, 0x09FF, 150},   // Bengali
    {0x0A00, 0x0A7F, 205},   // Gurmukhi
    {0x0A80, 0x0AFF, 205},   // Gujarati
    {0x0B00, 0x0B7F, 300},   // Odia
    {0x0B80, 0x0BFF, 160},   // Tamil
    {0x0C00, 0x0C7F, 205},   // Telugu
    {0x0C80, 0x0CFF, 205},   // Kannada
    {0x0D00, 0x0D7F, 190},   // Malayalam
    {0x0D80, 0x0DFF, 220},   // Sinhala
    {0x0E00, 0x0E7F, 125},   // Thai
    {0x0E80, 0x0EFF, 225},   // Lao
    {0x0F00, 0x0FFF, 215},   // Tibetan
    {0x1000, 0x109F, 215},   // Myanmar
    {0x10A0, 0x10FF, 220},   // Georgian
    {0x1200, 0x139F, 300},   // Ethiopic
    {0x1780, 0x17FF, 165},   // Khmer
    {0x1E00, 0x1EFF, 125},   // Latin Extended Additional (Vietnamese)
    {0x2000, 0x206F, 125},   // punctuation, joiners
    {0x2070, 0x2BFF, 160},   // symbols, arrows, math, dingbats
    {0x3000, 0x30FF, 125},   // CJK punctuation, kana
    {0x3400, 0x4DBF, 140},   // CJK
    {0x4E00, 0x9FFF, 140},   // CJK
    {0xAC00, 0xD7AF, 125},   // Hangul
    {0xF900, 0xFAFF, 140},   // CJK compatibility
    {0xFE00, 0xFE0F, 125},   // variation selectors
    {0xFF00, 0xFFEF, 125},   // full-width forms
    {0x1F000, 0x1FAFF, 300}, // emoji
};

inline int charCost(uint cp, int bytes) {
    const CharCost *end = kCharCosts + sizeof(kCharCosts) / sizeof(kCharCosts[0]);
    const CharCost *it = std::upper_bound(kCharCosts, end, cp,
                                          [](uint v, const CharCost &c) { return v < c.lo; });
    if (it != kCharCosts && cp <= (it - 1)->hi) return (it - 1)->cost;
    return kUnmeasuredPerByte * bytes;
}

// A rough BPE imitation, approximate (see the top of this file): words and camel-case
// pieces ~1 token (long ones see letterPieceCost), every ASCII digit one
// token (some tokenizers split every digit), punctuation runs 2 characters
// a token (a long run of one repeated character, like "=====", 32 a
// token), a single space joins the next word but not a digit, long space
// runs 64 a token,
// a JSON escape is a token of its own (letters after it start a new word),
// long random-looking runs of [A-Za-z0-9+/=_-] (base64, hashes, UUIDs) 1.5
// bytes a token and their digits one each, every other character what its
// Unicode block costs (charCost). Linear in the input: every byte is looked
// at a bounded number of times.
inline int estimateTokens(const QByteArray &utf8) {
    const int n = int(utf8.size());
    if (n <= 0) return 0;
    const uchar *p = reinterpret_cast<const uchar *>(utf8.constData());
    qint64 t = 0;  // hundredths of a token: integer, so the result is exact
    // The [A-Za-z0-9+/=_-] run around i, scanned once: where it starts and
    // ends, and per position how many camel-case pieces and digits come
    // before it, so whether the rest of the run from any position looks
    // random is known without scanning it again.
    int runStart = 0, runEnd = 0;
    std::vector<int> pieceBefore, digitBefore;
    auto pieceStart = [p](int k, int start) {
        return isAsciiAlnum(p[k])
               && (k == start || !isAsciiAlnum(p[k - 1]) || isAsciiDigit(p[k - 1]) != isAsciiDigit(p[k])
                   || (isLower(p[k - 1]) && isUpper(p[k])));
    };
    int i = 0;
    while (i < n) {
        const uchar c = p[i];
        if (c >= 0x80) {
            const int len = c >= 0xF8 ? 0 : c >= 0xF0 ? 4 : c >= 0xE0 ? 3 : c >= 0xC0 ? 2 : 0;
            bool valid = len > 0 && i + len <= n;
            uint cp = valid ? uint(c & (0x7F >> len)) : 0;
            for (int k = 1; valid && k < len; ++k) {
                if ((p[i + k] & 0xC0) != 0x80) valid = false;
                cp = (cp << 6) | (p[i + k] & 0x3F);
            }
            if (!valid) {  // a byte that is not UTF-8: a token of its own at most
                t += kUnmeasuredPerByte;
                ++i;
                continue;
            }
            t += charCost(cp, len);
            i += len;
            continue;
        }
        if (isRunChar(c)) {
            if (i >= runEnd) {  // a new run: scan it once
                runStart = i;
                runEnd = i;
                while (runEnd < n && isRunChar(p[runEnd])) ++runEnd;
                if (runEnd - runStart >= 16) {
                    const int len = runEnd - runStart;
                    pieceBefore.assign(size_t(len) + 1, 0);
                    digitBefore.assign(size_t(len) + 1, 0);
                    for (int k = runStart; k < runEnd; ++k) {
                        pieceBefore[k - runStart + 1] = pieceBefore[k - runStart] + (pieceStart(k, runStart) ? 1 : 0);
                        digitBefore[k - runStart + 1] = digitBefore[k - runStart] + (isAsciiDigit(p[k]) ? 1 : 0);
                    }
                }
            }
            const int len = runEnd - i;
            if (runEnd - runStart >= 16 && len >= 16) {
                // The pieces of the run from i on: i itself starts one when
                // it is a letter or digit, the others as in the whole run.
                const int pieces = (isAsciiAlnum(c) ? 1 : 0)
                                   + pieceBefore[runEnd - runStart] - pieceBefore[i + 1 - runStart];
                if (double(len) / qMax(1, pieces) < 3.0) {  // random-looking
                    const int digits = digitBefore[runEnd - runStart] - digitBefore[i - runStart];
                    t += qint64(len - digits) * 200 / 3 + qint64(digits) * 100;
                    i = runEnd;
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
            t += qint64(j - i) * 100;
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
            // A single space joins the next word, but not a digit: " 7" is
            // two tokens in every tokenizer measured.
            if (!(len == 1 && c == ' ') || (j < n && isAsciiDigit(p[j])))
                t += qint64(qMax(1, newlines) + (len > 16 ? 1 : 0) + len / 64) * 100;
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
        int other = 0;
        for (int k = i; k < j;) {
            int m = k;
            while (m < j && p[m] == p[k]) ++m;
            if (m - k > 8) t += qint64((m - k + 31) / 32) * 100;  // "=====" etc.
            else other += m - k;
            k = m;
        }
        t += qint64((other + 1) / 2) * 100;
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
// None of the budgets has a floor: a request whose parts cannot fit gets a
// budget it cannot meet and is refused, never sent past the window.
inline int promptBudget(int window, int toolTokens) {
    return qMax(0, window - replyReserve(window) - toolTokens - 64);
}
// The most the messages may take before a request is not sendable: the
// budget with the reply room cut to kMinReply (or the reserve, if smaller).
inline int hardPromptBudget(int window, int toolTokens) {
    return qMax(0, window - toolTokens - qMin(kMinReply, replyReserve(window)));
}
// The prompt size a round aims for, so its reply gets room: a tool round
// keeps at least min(reserve, 1024) for the reply (a write_file call is
// written in the reply), the final round the full reserve. Between budget
// and hard budget; the hard budget is still what is sendable.
constexpr int kToolRoundReply = 1024;
// The newest round's call arguments longer than this may be left out when
// the reply needs the room (step a2); shorter ones, like a query, stay.
constexpr int kNewestArgKeepChars = 600;
inline int roomBudget(int window, int toolTokens, bool finalRound) {
    const int budget = promptBudget(window, toolTokens);
    if (finalRound) return budget;
    const int room = window - toolTokens - qMin(replyReserve(window), kToolRoundReply);
    return qBound(budget, room, hardPromptBudget(window, toolTokens));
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
// A result shrunk so far that it shows none of what it was cut from (a
// read_file line cut to nothing, or an empty first part).
inline bool showsNothing(const QString &content) {
    const QJsonObject root = QJsonDocument::fromJson(content.toUtf8()).object();
    if (root.contains(QStringLiteral("partial")))
        return root.value(QStringLiteral("partial")).toString().trimmed().isEmpty();
    const QJsonObject res = root.value(QStringLiteral("result")).toObject();
    if (!res.value(QStringLiteral("line_cut")).toBool()) return false;
    QString c = res.value(QStringLiteral("content")).toString();
    c.remove(lineCutMarker());
    return c.trimmed().isEmpty();
}

// Shrink one tool result (the JSON text the model receives) so it costs at
// most maxTokens as sent. A read_file result keeps its shape: its content is
// cut at a line boundary, at least the first line is kept (cut and marked
// when it alone is too long), and next_offset / hint say where to continue,
// always past what was shown. A project command's result keeps its shape
// too: lines go from the middle of its output (the end is kept longest) and
// the omitted-lines marker counts them. Any other result becomes a small
// object with the start of the original and a note on how to ask for less. Results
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
        // A result cut before: its line is cut again from what was kept.
        QString full = body.toString();
        const QString cutTail = lineCutMarker() + QLatin1Char('\n');
        if (res.value(QStringLiteral("line_cut")).toBool() && full.endsWith(cutTail))
            full.chop(cutTail.size());
        const QString text = keepablePrefix(full, maxTokens);
        const QVector<int> ends = lineEnds(text);
        auto build = [&](const QString &kept, int lines, bool lineCut) {
            QJsonObject r = res;
            r.remove(QStringLiteral("line_cut"));  // set again only when true now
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

    // A project command's result (run_project_command): lines go from the
    // middle of its output and are counted in the omitted-lines marker. The
    // end is kept longest: builds and test runs report their failure last.
    const QJsonValue output = res.value(QStringLiteral("output"));
    if (root.contains(QStringLiteral("ok")) && output.isString()
        && res.contains(QStringLiteral("output_lines"))) {
        static const QRegularExpression omittedLine(
            QStringLiteral("^\\[\\.\\.\\. \\d+ lines omitted \\.\\.\\.\\]$"));
        QStringList lines;
        int before = -1;  // output lines above the existing marker; -1: none
        if (!output.toString().isEmpty()) {
            for (const QString &l : output.toString().split(QLatin1Char('\n'))) {
                if (before < 0 && omittedLine.match(l).hasMatch()) {
                    before = int(lines.size());
                    continue;
                }
                lines << l;
            }
        }
        const int count = int(lines.size());
        const int headMax = before < 0 ? count : before;
        const int tailMax = before < 0 ? count : count - before;
        const int total = qMax(count, res.value(QStringLiteral("output_lines")).toInt());
        auto build = [&](int n) {
            int tail = qMin(n - n / 4, tailMax);
            const int head = qMin(n - tail, headMax);
            tail = qMin(n - head, tailMax);
            const int gap = total - head - tail;
            QStringList kept = lines.mid(0, head);
            if (gap > 0) kept << QStringLiteral("[... %1 lines omitted ...]").arg(gap);
            kept += lines.mid(count - tail);
            QJsonObject r = res;
            r[QStringLiteral("output")] = kept.join(QLatin1Char('\n'));
            if (gap > 0) r[QStringLiteral("lines_omitted")] = gap;
            else r.remove(QStringLiteral("lines_omitted"));
            QJsonObject o = root;
            o[QStringLiteral("result")] = r;
            return toCompact(o);
        };
        const int k = largestFitting(0, count, [&](int n) { return fits(build(n)); });
        if (k >= 0) return build(k);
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

// The sentence added to a round's note when some of its results are left
// out: in the final round, to say so; in a tool round, how to get them.
inline QString notShownSentence(int notShown, int of, bool answerNow) {
    return answerNow
        ? QStringLiteral("%1 of the %2 tool results above could not be shown: too large "
                         "for this model's window. Say so if they matter for the answer.")
              .arg(notShown).arg(of)
        : QStringLiteral("%1 of the %2 tool results above could not be shown: too large "
                         "for this model's window. If you need them, ask for less (a "
                         "narrower range, pattern or query).")
              .arg(notShown).arg(of);
}
inline const QString &notShownNote() {
    static const QString n = QStringLiteral("not shown: too large for this model's window");
    return n;
}

// What happened, for a tool message's content: "ok", "failed", or the words
// for a write that never happened ("rejected by the user", "queued for
// review, not written", ...), which must never read as "ok" or "failed".
inline QString resultStatus(const QString &content) {
    const QJsonObject o = QJsonDocument::fromJson(content.toUtf8()).object();
    if (o.value(QStringLiteral("host_enforced_dry_run")).toBool())
        return QStringLiteral("queued for review, not written");
    const QString kind = o.value(QStringLiteral("error_kind")).toString();
    if (kind == QLatin1String("user_rejected")) return QStringLiteral("rejected by the user");
    if (kind == QLatin1String("user_cancelled"))
        return QStringLiteral("cancelled before the user decided, not run");
    if (o.contains(QStringLiteral("ok"))) {
        if (!o.value(QStringLiteral("ok")).toBool()) return QStringLiteral("failed");
        if (o.value(QStringLiteral("dry_run")).toBool()
            || o.value(QStringLiteral("result")).toObject().value(QStringLiteral("dry_run")).toBool())
            return QStringLiteral("dry run, nothing written");
        return QStringLiteral("ok");
    }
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
// The summary lines ride at the start of an assistant message: the oldest
// remaining round's tool_calls message, or one of their own when no round is
// left (so two assistant messages never follow each other).
inline bool isSummary(const QJsonObject &m) {
    return m.value(QStringLiteral("role")).toString() == QLatin1String("assistant")
           && m.value(QStringLiteral("content")).toString().startsWith(summaryPrefix());
}
// The summary lines at the start of `content`; `rest` gets what follows.
inline QStringList summaryLines(const QString &content, QString *rest = nullptr) {
    QStringList lines;
    int pos = 0;
    while (pos < content.size() && content.midRef(pos).startsWith(summaryPrefix())) {
        int nl = content.indexOf(QLatin1Char('\n'), pos);
        if (nl < 0) nl = content.size();
        lines << content.mid(pos, nl - pos);
        pos = nl + 1;
    }
    if (rest) {
        QString r = lines.isEmpty() ? content : (pos < content.size() ? content.mid(pos) : QString());
        if (!lines.isEmpty() && r.startsWith(QLatin1Char('\n'))) r.remove(0, 1);
        *rest = r;
    }
    return lines;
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
    int notShown = 0;        // newest results left out (final round): too large
    int argsOmitted = 0;     // newest calls whose large arguments were left out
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
// newest round may collapse too (step e). keepTarget (< 0: the budget):
// earlier turns are dropped only down to it, and while one stays nothing
// after step (b) is cut.
inline FitReport fitMessages(QJsonArray &messages, int &currentUserIndex, int budget,
                             int hardBudget = -1, bool finalRound = false, int roomTarget = -1,
                             int keepTarget = -1) {
    if (hardBudget < 0) hardBudget = budget;
    hardBudget = qMax(hardBudget, budget);
    roomTarget = roomTarget < 0 ? hardBudget : qBound(budget, roomTarget, hardBudget);
    const int keep = keepTarget < 0 ? budget : qBound(budget, keepTarget, hardBudget);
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
        if (!status.isEmpty()) ph[QStringLiteral("status")] = status;
        ph[QStringLiteral("note")] = QStringLiteral(
            "result elided to save context; call the tool again if you need it");
        // QJsonDocument sorts keys; put "elided" first by hand so isElided()
        // is a cheap prefix test.
        m[kContent] = QStringLiteral("{\"elided\":true,") + toCompact(ph).mid(1);
        setMsg(msgIdx, m);
        reportCall(name, args);
        ++r.elided;
    };

    // The summary block: taken from / put at the start of the first
    // assistant message after the current user message.
    auto takeSummary = [&]() {
        const int at = currentUserIndex + 1;
        if (at >= messages.size() || roleOf(at) != QLatin1String("assistant")) return QStringList();
        QJsonObject m = messages.at(at).toObject();
        QString rest;
        const QStringList lines = summaryLines(m.value(kContent).toString(), &rest);
        if (lines.isEmpty()) return lines;
        if (rest.isEmpty() && !m.contains(kToolCalls)) {
            removeMsg(at);
        } else {
            m[kContent] = rest;
            setMsg(at, m);
        }
        return lines;
    };
    auto putSummary = [&](const QStringList &lines) {
        if (lines.isEmpty()) return;
        const int at = currentUserIndex + 1;
        const QString block = lines.join(QLatin1Char('\n'));
        if (at < messages.size() && roleOf(at) == QLatin1String("assistant")
            && messages.at(at).toObject().contains(kToolCalls)) {
            QJsonObject m = messages.at(at).toObject();
            const QString rest = m.value(kContent).toString();
            m[kContent] = rest.isEmpty() ? block : block + QStringLiteral("\n\n") + rest;
            setMsg(at, m);
        } else {
            insertMsg(at, QJsonObject{{kRole, QStringLiteral("assistant")}, {kContent, block}});
        }
    };

    // Collapse the oldest round of this turn into summary lines. Its system
    // notes go too, unless keepNotes (the newest round's notes, e.g.
    // "answer now").
    auto collapseOldest = [&](bool keepNotes) {
        QVector<Round> rs = rounds();
        if (rs.isEmpty()) return;
        Round rd = rs.first();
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
                status = ph.value(QStringLiteral("status")).toString();
                if (status.isEmpty() && ph.contains(QStringLiteral("ok")))
                    status = ph.value(QStringLiteral("ok")).toBool() ? QStringLiteral("ok")
                                                                     : QStringLiteral("failed");
            } else {
                status = resultStatus(content);
                reportCall(toolName(m, nc.first), nc.second);
            }
            lines << summaryLine(toolName(m, nc.first), nc.second, status);
        }
        const QStringList carried = takeSummary();  // may sit on this round's own message
        rs = rounds();
        if (rs.isEmpty()) return;
        rd = rs.first();
        for (int i = rd.end - 1; i >= rd.assistant; --i) {
            if (keepNotes && roleOf(i) == QLatin1String("system")) continue;
            removeMsg(i);
        }
        putSummary(carried + lines);
        ++r.collapsed;
    };
    auto fullyElided = [&](const Round &rd) {
        bool any = false;
        for (int i = rd.assistant + 1; i < rd.end; ++i) {
            if (roleOf(i) != QLatin1String("tool")) continue;
            if (!isElided(messages.at(i).toObject())) return false;
            any = true;
        }
        return any;
    };
    // Over the budget: older rounds already elided carry no content; one
    // summary line each costs far less than the call and its placeholder.
    auto collapseElided = [&]() {
        while (total > budget) {
            const QVector<Round> rs = rounds();
            if (rs.size() < 2 || !fullyElided(rs.first())) break;
            collapseOldest(false);
        }
    };
    collapseElided();

    // (a) the current turn's older tool results, oldest first.
    {
        const QVector<Round> rs = rounds();
        for (int ri = 0; ri + 1 < rs.size() && total > budget; ++ri) {
            int call = 0;
            for (int i = rs[ri].assistant + 1; i < rs[ri].end && total > budget; ++i)
                if (roleOf(i) == QLatin1String("tool")) elide(i, rs[ri].assistant, call++);
        }
    }
    collapseElided();

    // (b) earlier turns, oldest first, as whole user+assistant pairs: never
    // index 0 when it is the system prompt, never the current user message
    // or anything after it, and never leave a non-user message first.
    const int firstHistory =
        (!messages.isEmpty() && roleOf(0) == QLatin1String("system")) ? 1 : 0;
    while (total > keep && currentUserIndex > firstHistory) {
        removeMsg(firstHistory);
        --currentUserIndex;
        ++r.dropped;
        while (currentUserIndex > firstHistory && roleOf(firstHistory) != QLatin1String("user")) {
            removeMsg(firstHistory);
            --currentUserIndex;
            ++r.dropped;
        }
    }
    // An earlier turn is still there, so the request is within keep: the
    // newest round is not cut while history stays.
    if (currentUserIndex > firstHistory) {
        r.after = total;
        r.fits = total <= budget;
        r.fitsHard = total <= hardBudget;
        return r;
    }

    // (a2) still over the room the reply needs once no earlier turn is left
    // to drop: the newest round's calls lose their long arguments (a
    // write_file's content, already written and answered); their results and
    // other arguments stay, and the call says which argument was left out.
    // Short ones (a query's SQL) stay. After (b) and against the same budget
    // as (b) and (d), so a larger window never keeps less: history goes
    // first, then written content, then the newest results are cut.
    if (total > budget) {
        const QVector<Round> rs = rounds();
        if (!rs.isEmpty()) {
            const int a = rs.last().assistant;
            QJsonObject am = messages.at(a).toObject();
            QJsonArray calls = am.value(kToolCalls).toArray();
            int omitted = 0;
            for (int c = 0; c < calls.size(); ++c) {
                QJsonObject co = calls.at(c).toObject();
                QJsonObject fn = co.value(QStringLiteral("function")).toObject();
                const QJsonValue av = fn.value(QStringLiteral("arguments"));
                const QJsonObject args = av.isObject()
                    ? av.toObject() : QJsonDocument::fromJson(av.toString().toUtf8()).object();
                const QJsonObject shortA = omitLargeArgs(args, kNewestArgKeepChars);
                if (shortA == args) continue;
                fn[QStringLiteral("arguments")] =
                    av.isObject() ? QJsonValue(shortA) : QJsonValue(toCompact(shortA));
                co[QStringLiteral("function")] = fn;
                calls[c] = co;
                ++omitted;
            }
            if (omitted > 0) {
                am[kToolCalls] = calls;
                setMsg(a, am);
                r.argsOmitted += omitted;
            }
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

    // (c) over the room this round aims to leave for the reply (the hard
    // limit at most) even with the newest results at their floor: collapse
    // older rounds of this turn, oldest first.
    while (totalAtFloor() > roomTarget) {
        if (rounds().size() < 2) break;
        collapseOldest(false);
    }

    // (d) the newest batch: shrink, never remove. Share the space left
    // evenly, with a floor per result. Not in the final round: there (e)
    // lets summary lines go before any newest result is cut.
    if (!finalRound && total > budget) {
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

    // Drops summary lines, oldest first, until enough() (or none are left);
    // the count of steps not shown stays while the total is within
    // countLimit.
    auto trimSummary = [&](auto enough, int countLimit) {
        QStringList lines = takeSummary();
        int hidden = 0;
        const QString tail = QStringLiteral(" step(s) not shown");
        if (!lines.isEmpty() && lines.first().endsWith(tail)) {
            hidden = lines.first().mid(summaryPrefix().size()).section(QLatin1Char(' '), 0, 0).toInt();
            lines.removeFirst();
        }
        auto countLine = [&]() { return summaryPrefix() + QString::number(hidden) + tail; };
        while (true) {
            QStringList shown = lines;
            if (hidden > 0) shown.prepend(countLine());
            putSummary(shown);
            if (enough() || shown.isEmpty()) break;
            takeSummary();
            if (lines.isEmpty()) {
                putSummary(QStringList{countLine()});
                if (total > countLimit) takeSummary();  // not even the count fits
                break;
            }
            lines.removeFirst();
            ++hidden;
        }
    };

    // The newest batch (the only round left) against `limit`: keeps as many
    // of its results as fit, from the front, each cut evenly to at most
    // capEach and to no less than minEach (a result cut below that would
    // show next to nothing), and leaves the others out: their calls go from
    // the round, each is listed as one summary line "<call>, not shown: too
    // large for this model's window", and the round's note says how many.
    // At most maxKeep stay. Returns false, changing nothing, when not even
    // one fits.
    auto keepNewest = [&](int limit, int minEach, int maxKeep, int capEach, bool answerNow) {
        const QVector<Round> rs = rounds();
        const QVector<int> newest = newestTools();
        if (rs.size() != 1 || newest.isEmpty()) return false;
        const Round rd = rs.first();
        const int n = newest.size();
        const QJsonArray calls = messages.at(rd.assistant).toObject().value(kToolCalls).toArray();
        QVector<int> callIdx, lineCost, callCost;
        QStringList lines;
        int newestTokens = 0;
        for (int j = 0; j < n; ++j) {
            int c = 0;
            for (int t = rd.assistant + 1; t < newest[j]; ++t) c += roleOf(t) == QLatin1String("tool");
            callIdx.append(c);
            const auto nc = callOf(rd.assistant, c);
            lines << summaryLine(toolName(messages.at(newest[j]).toObject(), nc.first), nc.second,
                                 notShownNote());
            lineCost.append(estimateTokens(lines.last()) + 1);
            callCost.append(estimateTokens(QString::fromUtf8(
                QJsonDocument(calls.at(c).toObject()).toJson(QJsonDocument::Compact))));
            newestTokens += sizes[newest[j]];
        }
        const int rest = total - newestTokens;
        auto notShownSay = [answerNow](int notShown, int of) {
            return notShownSentence(notShown, of, answerNow);
        };
        // The sentence added to the note (+2: "\n\n").
        const int noteAllowance = estimateTokens(notShownSay(n, n)) + 2;
        // Room for the kept results when the first k are kept.
        auto roomFor = [&](int k) {
            int room = limit - rest - (k < n ? noteAllowance : 0);
            for (int j = k; j < n; ++j) room -= lineCost[j] - callCost[j];
            return room;
        };
        // k fit when each, cut to at most minEach, fits.
        auto fitsWith = [&](int k) {
            int need = 0;
            for (int j = 0; j < k; ++j) need += qMin(sizes[newest[j]], minEach);
            return need <= roomFor(k);
        };
        // The largest size every kept result may have so that all fit:
        // smaller ones stay whole, larger ones are cut to it, evenly.
        auto capFor = [&](int k) {
            QVector<int> sz;
            for (int j = 0; j < k; ++j) sz.append(sizes[newest[j]]);
            std::sort(sz.begin(), sz.end());
            int room = roomFor(k);
            for (int i = 0; i < sz.size(); ++i) {
                const int share = room / (sz.size() - i);
                if (sz[i] > share) return share;
                room -= sz[i];
            }
            return INT_MAX;
        };
        auto apply = [&](int keep) {
            const int each = qMin(capFor(keep), capEach);
            for (int j = 0; j < keep; ++j)
                if (sizes[newest[j]] > each && each < qMin(minEach, capEach)) return false;
            for (int j = n - 1; j >= keep; --j) {  // from the end: indices stay valid
                const auto nc = callOf(rd.assistant, callIdx[j]);
                reportCall(toolName(messages.at(newest[j]).toObject(), nc.first), nc.second);
                removeMsg(newest[j]);
                ++r.notShown;
            }
            if (keep < n) {
                QJsonObject a = messages.at(rd.assistant).toObject();
                QJsonArray left;
                for (int c = 0; c < calls.size(); ++c)
                    if (!callIdx.mid(keep).contains(c)) left.append(calls.at(c));
                a[kToolCalls] = left;
                setMsg(rd.assistant, a);
            }
            for (int j = 0; j < keep; ++j) {
                const int i = newest[j];
                if (sizes[i] <= each) continue;
                QJsonObject m = messages.at(i).toObject();
                const QString c = m.value(kContent).toString();
                const int wrapper = sizes[i] - resultTokens(c);
                const QString cut = shrinkToolResult(c, qMax(1, each - wrapper - 2));
                // Kept means shown: a result cut to nothing is not kept.
                if (showsNothing(cut) && !showsNothing(c)) return false;
                m[kContent] = cut;
                setMsg(i, m);
                ++r.shrunk;
            }
            if (keep == n) return true;
            putSummary(takeSummary() + lines.mid(keep));
            // The round's note (e.g. "answer from the tool results above")
            // must not promise what is not there.
            const QString say = notShownSay(n - keep, n);
            const Round last = rounds().last();
            int noteAt = -1;
            for (int i = last.end - 1; i > last.assistant; --i)
                if (roleOf(i) == QLatin1String("system")) { noteAt = i; break; }
            if (noteAt >= 0) {
                QJsonObject m = messages.at(noteAt).toObject();
                m[kContent] = m.value(kContent).toString() + QStringLiteral("\n\n") + say;
                setMsg(noteAt, m);
            } else {
                insertMsg(last.end, QJsonObject{{kRole, QStringLiteral("system")}, {kContent, say}});
            }
            return true;
        };
        // The estimate is checked, starting one above it: a k that does not
        // fit after all is undone and the next smaller one tried.
        const QJsonArray snapMessages = messages;
        const QVector<int> snapSizes = sizes;
        const int snapTotal = total;
        const FitReport snapR = r;
        int guess = 0;
        for (int k = qMin(n, maxKeep); k >= 1 && !guess; --k)
            if (fitsWith(k)) guess = k;
        for (int k = qMin(qMin(n, maxKeep), guess + 1); k >= 1; --k) {
            if (apply(k) && total <= limit) return true;
            messages = snapMessages;
            sizes = snapSizes;
            total = snapTotal;
            r = snapR;
        }
        return false;
    };

    // (e) final round still over the room it aims to leave for the reply
    // (the full reserve). Older rounds collapse first; then summary lines of
    // earlier steps go, oldest first (their count stays); then the newest
    // results shrink below their floor, evenly; then whole calls are left
    // out from the end of the batch (keepNewest), keeping as many results
    // as fit. When not even one fits that room, the first result alone is
    // kept, cut to its floor, within the hard limit. The newest round
    // collapses only when not even one result fits the hard limit; then
    // summary lines go, oldest first.
    if (finalRound && total > roomTarget) {
        const int minEach = kMinToolResultTokens / 2 + 24;
        while (total > roomTarget && rounds().size() >= 2) collapseOldest(false);
        if (total > roomTarget && rounds().size() == 1 && !newestTools().isEmpty()) {
            // Summary lines of earlier steps give way before any of the
            // newest results is cut or left out: those are what the answer
            // is built on.
            trimSummary([&]() { return total <= roomTarget; }, hardBudget);
            if (!keepNewest(roomTarget, minEach, INT_MAX, INT_MAX, true))
                keepNewest(hardBudget, minEach, 1, minEach, true);
        }
        if (total > hardBudget && !rounds().isEmpty()) {
            collapseOldest(true);
            // Its note stays; it must not promise results that are gone.
            const QString gone = QStringLiteral(
                "The results of these calls did not fit this model's window: only the calls "
                "are listed above.");
            int noteAt = -1;
            for (int i = messages.size() - 1; i > currentUserIndex; --i)
                if (roleOf(i) == QLatin1String("system")) { noteAt = i; break; }
            if (noteAt >= 0) {
                QJsonObject m = messages.at(noteAt).toObject();
                QString c = m.value(kContent).toString();
                const int was = c.indexOf(QStringLiteral(" tool results above could not be shown"));
                if (was >= 0) c = c.left(c.lastIndexOf(QStringLiteral("\n\n"), was));
                m[kContent] = c + QStringLiteral("\n\n") + gone;
                setMsg(noteAt, m);
            } else {
                insertMsg(messages.size(), QJsonObject{{kRole, QStringLiteral("system")}, {kContent, gone}});
            }
        }
        // What is still over the reply's room: summary lines give way.
        if (total > roomTarget) trimSummary([&]() { return total <= roomTarget; }, hardBudget);
    }

    // (f) a tool round still over the room it leaves for the reply
    // (min(reserve, 1024)) with the newest results at their floor: summary
    // lines of earlier steps go first, then whole results from the end of
    // the newest batch (keepNewest at the floor), each listed as "not shown"
    // so the model can ask for less; the count of earlier steps goes last.
    // At least one result stays; when even that does not fit, the caller
    // makes this the final round (planRequest).
    if (!finalRound && total > roomTarget) {
        while (total > roomTarget && rounds().size() >= 2) collapseOldest(false);
        if (rounds().size() == 1 && !newestTools().isEmpty()) {
            auto enough = [&]() { return total <= roomTarget; };
            trimSummary(enough, hardBudget);
            if (total > roomTarget && !keepNewest(roomTarget, floorMsg, INT_MAX, INT_MAX, false)) {
                trimSummary(enough, roomTarget);
                if (total > roomTarget) keepNewest(roomTarget, floorMsg, INT_MAX, INT_MAX, false);
            }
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

// The history in a wire's shape: tool_calls[].function.arguments is a
// JSON-encoded string on the OpenAI-compatible wire and an object on
// Ollama's. The conversation is kept in the shape of the wire it is sent on,
// so the size estimate is taken over what is actually sent.
inline QJsonArray wireShapedMessages(const QJsonArray &messages, bool stringArgs) {
    QJsonArray out;
    for (const QJsonValue &v : messages) {
        QJsonObject m = v.toObject();
        const QJsonValue tcv = m.value(QStringLiteral("tool_calls"));
        if (tcv.isArray()) {
            QJsonArray calls = tcv.toArray();
            for (int i = 0; i < calls.size(); ++i) {
                QJsonObject c = calls.at(i).toObject();
                QJsonObject fn = c.value(QStringLiteral("function")).toObject();
                const QJsonValue a = fn.value(QStringLiteral("arguments"));
                if (stringArgs && !a.isString())
                    fn[QStringLiteral("arguments")] = QString::fromUtf8(
                        QJsonDocument(a.toObject()).toJson(QJsonDocument::Compact));
                else if (!stringArgs && a.isString())
                    fn[QStringLiteral("arguments")] =
                        QJsonDocument::fromJson(a.toString().toUtf8()).object();
                c[QStringLiteral("function")] = fn;
                calls[i] = c;
            }
            m[QStringLiteral("tool_calls")] = calls;
        }
        out.append(m);
    }
    return out;
}

// ── Planning one request ────────────────────────────────────────────────
// What the server reports as the real prompt size, divided by the estimate,
// for one backend, server and model (requests estimated at kFactorMinTokens
// or more), within [1, 3]. Every estimate is multiplied by it, so a
// tokenizer that counts more than the estimate shrinks what is kept instead
// of overflowing the window. It only rises: a lower count is no evidence
// that the estimate is high, because Ollama's prompt_eval_count leaves out
// the part of the prompt it had cached from the previous request, so the
// continuations of a turn report far less than they carry. A count larger
// than the window the request was sent with (`window`, 0 = unknown) cannot
// be real and is ignored. What brings it down: Refresh next to the model
// list (that server's factors), and a model replaced under the same name.
constexpr int kFactorMinTokens = 200;
constexpr double kFactorMax = 3.0;
inline double nextEstimateFactor(double factor, int estimated, int reported, int window = 0) {
    factor = qBound(1.0, factor, kFactorMax);
    if (estimated < kFactorMinTokens || reported <= 0) return factor;
    if (window > 0 && reported > window) return factor;
    return qMax(factor, qBound(1.0, double(reported) / double(estimated), kFactorMax));
}
// Whether a request carries images (Ollama "images", OpenAI image parts).
inline bool hasImages(const QJsonArray &messages) {
    for (const QJsonValue &v : messages) {
        const QJsonObject m = v.toObject();
        if (!m.value(QStringLiteral("images")).toArray().isEmpty()) return true;
        for (const QJsonValue &part : m.value(QStringLiteral("content")).toArray()) {
            const QString type = part.toObject().value(QStringLiteral("type")).toString();
            if (type == QLatin1String("image_url") || type == QLatin1String("image")
                || type == QLatin1String("input_image"))
                return true;
        }
    }
    return false;
}
// A budget for estimated tokens when the real count is `factor` times the
// estimate: (budget + tool definitions) shrinks by the factor.
inline int scaledBudget(int budget, int toolTokens, double factor) {
    if (factor <= 1.0) return budget;
    return qMax(0, int(std::floor(double(budget + toolTokens) / factor)) - toolTokens);
}

struct RequestPlan {
    bool refused = false;     // not sendable: the parts never trimmed do not fit
    bool forced = false;      // a tool round became the final, tool-less round
    bool offerTools = false;  // whether the request offers tools after planning
    int toolTokens = 0;       // the tool definitions in the body (estimate)
    int essentials = 0;       // system prompt + user message (+ a note's room);
                              // refused mid-turn: all the request still needs
    int budget = 0, hard = 0, room = 0;  // what fitMessages was given
    int keep = 0;                        // earlier turns stay while within it
    int replyTokens = kMaxReply;         // num_predict / max_tokens
    FitReport report;
};

// Everything decided before a request is sent, for a known window (0 =
// unknown: nothing is trimmed). `defsOffered` / `defsFinal`: the estimate
// of the tool definitions in the body of a request that offers tools / of
// the final, tool-less one (the OpenAI-compatible wire keeps them, with
// tool_choice none). `mayForceFinal`: a continuation of a turn, which is
// never refused but ends as the final round instead.
//
// Reply room guarantee: a request that offers tools leaves at least
// min(reserve, kToolRoundReply) for the reply whenever the system prompt,
// the tool definitions, the user's message, the newest round's notes, the
// text the model sent with its calls, its first call with one result at its
// floor, and one "not shown" line (and
// the note's sentence) for each other result of that round fit with that
// room. Otherwise the first request of a turn is refused, and a
// continuation becomes the final round. Every request leaves at least
// min(512, reserve) for the reply: a continuation that cannot, even as the
// final round (the factor rose during the turn, so what fitted at its start
// no longer does), is refused too, so nothing is sent past the window.
inline RequestPlan planRequest(QJsonArray &messages, int &currentUserIndex, int window,
                               int defsOffered, int defsFinal, bool offerTools,
                               bool mayForceFinal, double factor = 1.0,
                               const QString &forcedNote = QString()) {
    RequestPlan p;
    p.offerTools = offerTools;
    if (window <= 0) return p;
    const double f = qBound(1.0, factor, kFactorMax);
    auto setBudgets = [&](int defs, bool finalRound) {
        p.toolTokens = defs;
        p.budget = scaledBudget(promptBudget(window, defs), defs, f);
        p.hard = scaledBudget(hardPromptBudget(window, defs), defs, f);
        p.room = scaledBudget(roomBudget(window, defs, finalRound), defs, f);
        // Earlier questions and answers stay while the reply keeps
        // min(reserve, kToolRoundReply), in every round.
        p.keep = scaledBudget(roomBudget(window, defs, false), defs, f);
    };
    setBudgets(offerTools ? defsOffered : defsFinal, !offerTools);
    if (!mayForceFinal) {
        // First request of a turn: the parts that are never trimmed must
        // fit; where the final round keeps the definitions, with room for
        // its notes too, so no later round can be refused.
        const bool finalKeepsTools = p.toolTokens > 0 && defsFinal > 0;
        p.essentials = essentialTokens(messages, currentUserIndex) +
                       (finalKeepsTools ? kNoteAllowance : 0);
        if (p.essentials > (offerTools ? p.room : p.hard)) {
            p.refused = true;
            return p;
        }
    }
    const QJsonArray untrimmed = messages;
    const int untrimmedUser = currentUserIndex;
    p.report = fitMessages(messages, currentUserIndex, p.budget, p.hard, !offerTools, p.room, p.keep);
    if (offerTools && mayForceFinal && (!p.report.fitsHard || p.report.after > p.room)) {
        // Another tool round cannot leave its reply the room: answer now
        // with what was gathered, from the untrimmed messages.
        p.forced = true;
        p.offerTools = false;
        messages = untrimmed;
        currentUserIndex = untrimmedUser;
        messages.append(QJsonObject{{QStringLiteral("role"), QStringLiteral("system")},
                                    {QStringLiteral("content"),
                                     forcedNote.isEmpty() ? contextFullNote() : forcedNote}});
        setBudgets(defsFinal, true);
        p.report = fitMessages(messages, currentUserIndex, p.budget, p.hard, true, p.room, p.keep);
    }
    if (!p.report.fitsHard) {
        // Everything the request still needs, shortened as far as it goes
        // (summary lines, the final round's note included): what a refusal
        // reports, never less than the room it says is missing.
        p.refused = true;
        p.essentials = qMax(essentialTokens(messages, currentUserIndex), p.report.after);
        return p;
    }
    p.replyTokens = replyTokens(window, int(std::ceil(f * (p.report.after + p.toolTokens))), 0);
    return p;
}

}  // namespace AiContextBudget

#endif  // NOTEPATRA_AI_CONTEXT_BUDGET_H
