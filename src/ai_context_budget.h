// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_AI_CONTEXT_BUDGET_H
#define NOTEPATRA_AI_CONTEXT_BUDGET_H

// ═══════════════════════════════════════════════════════════════════════
// AiContextBudget — keep an AI request inside the model's context window.
//
// Pure, header-only helpers used by OllamaClient (request trimming, done-
// frame checks), AIPanel (tool-result caps, window choice) and the tests:
//
//   • contextWindowFromOllamaShow / contextWindowFromOpenAiModel read the
//     window a backend reports (Ollama /api/show, OpenAI-compatible
//     /v1/models entries); effectiveWindow bounds it by the user's cap.
//   • estimateTokens: a cheap estimate, UTF-8 bytes / 3.5. Real tokenizers
//     give roughly 3-4.5 bytes per token for English and code; 3.5 leans
//     towards over-counting, which is the safe direction for a budget. It is
//     only used to decide when to trim, never shown as a count.
//   • fitMessages: when the estimate is over budget, replace the oldest tool
//     results of the current turn with short placeholders (tool name, args,
//     "result elided to save context"), then drop earlier turns oldest
//     first, then elide the newest tool results. The system prompt and the
//     current user message are never touched.
//   • capToolResult: a byte cap on any tool result handed to the model, with
//     a hint on how to ask for less.
//   • promptLikelyTruncated: Ollama reports prompt_eval_count; when it
//     reaches the num_ctx that was sent, the backend cut the prompt.
//
// Model-agnostic: no model names, only numbers the backend reports.
// ═══════════════════════════════════════════════════════════════════════

#include <QByteArray>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QString>
#include <QVector>
#include <QtGlobal>

namespace AiContextBudget {

constexpr double kBytesPerToken = 3.5;
// Default for the user's cap (AI Settings): large enough for tool loops,
// small enough that a local model's KV cache stays modest.
constexpr int kDefaultUserCap = 16384;
constexpr int kMinWindow = 2048;
constexpr int kMaxUserCap = 1048576;
// Today's fixed values, used when the backend reports nothing.
constexpr int kFallbackOllamaChat = 8192;
constexpr int kFallbackOllamaGenerate = 4096;
// Tokens kept free for the reply (num_predict / max_tokens).
constexpr int kReplyReserve = 2048;

inline int estimateTokens(int utf8Bytes) {
    if (utf8Bytes <= 0) return 0;
    return int((utf8Bytes + kBytesPerToken - 1) / kBytesPerToken);
}
inline int estimateTokens(const QByteArray &utf8) { return estimateTokens(int(utf8.size())); }
inline int estimateTokens(const QString &s) { return estimateTokens(s.toUtf8()); }

inline int messageBytes(const QJsonObject &m) {
    return int(QJsonDocument(m).toJson(QJsonDocument::Compact).size());
}

inline int estimateMessagesTokens(const QJsonArray &messages) {
    int bytes = 0;
    for (const QJsonValue &v : messages) bytes += messageBytes(v.toObject());
    return estimateTokens(bytes);
}

inline int estimateJsonTokens(const QJsonArray &arr) {
    return arr.isEmpty() ? 0
                         : estimateTokens(QJsonDocument(arr).toJson(QJsonDocument::Compact));
}

// Ollama /api/show: model_info "<arch>.context_length" (what the model was
// trained for); else "num_ctx N" in the parameters string. 0 = unknown.
inline int contextWindowFromOllamaShow(const QJsonObject &show) {
    const QJsonObject info = show.value(QStringLiteral("model_info")).toObject();
    for (auto it = info.begin(); it != info.end(); ++it) {
        if (it.key().endsWith(QLatin1String(".context_length"))) {
            const qint64 n = qint64(it.value().toDouble());
            if (n > 0) return int(qMin<qint64>(n, kMaxUserCap));
        }
    }
    static const QRegularExpression re(QStringLiteral("(?:^|\\n)\\s*num_ctx\\s+(\\d+)"));
    const QRegularExpressionMatch m = re.match(show.value(QStringLiteral("parameters")).toString());
    if (m.hasMatch()) return qMin(m.captured(1).toInt(), kMaxUserCap);
    return 0;
}

// OpenAI-compatible /v1/models entry: "context_length" (OpenRouter and
// others), "max_context_length" or "context_window". 0 = unknown.
inline int contextWindowFromOpenAiModel(const QJsonObject &entry) {
    for (const char *k : {"context_length", "max_context_length", "context_window"}) {
        const qint64 n = qint64(entry.value(QLatin1String(k)).toDouble());
        if (n > 0) return int(qMin<qint64>(n, kMaxUserCap));
    }
    const qint64 top = qint64(entry.value(QStringLiteral("top_provider")).toObject()
                                  .value(QStringLiteral("context_length")).toDouble());
    if (top > 0) return int(qMin<qint64>(top, kMaxUserCap));
    return 0;
}

// The window to use: what the backend reports, bounded by the user's cap;
// `fallback` (also bounded by the cap) when nothing is reported.
inline int effectiveWindow(int reported, int userCap, int fallback) {
    const int cap = qBound(kMinWindow, userCap > 0 ? userCap : kDefaultUserCap, kMaxUserCap);
    const int w = reported > 0 ? reported : (fallback > 0 ? fallback : cap);
    return qMax(512, qMin(w, cap));
}

// Tokens the prompt (messages + tool schemas) may use.
inline int promptBudget(int window, int toolSchemaTokens) {
    return qMax(512, window - kReplyReserve - toolSchemaTokens - 64);
}

// The byte cap for one tool result handed to the model: about a third of
// the prompt budget, within [4 KB, 48 KB].
inline int toolResultByteCap(int window) {
    const int third = int(promptBudget(window, 0) * kBytesPerToken / 3.0);
    return qBound(4 * 1024, third, 48 * 1024);
}

// Cut `text` to at most maxBytes of UTF-8 without splitting a character.
inline QString leftUtf8(const QString &text, int maxBytes) {
    if (text.toUtf8().size() <= maxBytes) return text;
    int lo = 0, hi = text.size();
    while (lo < hi) {  // largest prefix whose UTF-8 fits
        const int mid = (lo + hi + 1) / 2;
        if (text.left(mid).toUtf8().size() <= maxBytes) lo = mid;
        else hi = mid - 1;
    }
    if (lo > 0 && text.at(lo - 1).isHighSurrogate()) --lo;
    return text.left(lo);
}

// A tool result over maxBytes becomes a small JSON object holding the start
// of the original text and a hint to ask for less.
inline QString capToolResult(const QString &content, int maxBytes) {
    const int bytes = int(content.toUtf8().size());
    if (bytes <= maxBytes) return content;
    const QString partial = leftUtf8(content, qMax(256, maxBytes - 512));
    QJsonObject o;
    o[QStringLiteral("truncated_by_host")] = true;
    o[QStringLiteral("original_bytes")] = bytes;
    o[QStringLiteral("shown_bytes")] = int(partial.toUtf8().size());
    o[QStringLiteral("note")] = QStringLiteral(
        "This tool result was too large for the model's context window and was cut "
        "to its first part (below). Ask for less: a narrower path or pattern, a "
        "smaller max_rows / LIMIT, or read_file with offset and limit.");
    o[QStringLiteral("partial")] = partial;
    return QString::fromUtf8(QJsonDocument(o).toJson(QJsonDocument::Compact));
}

inline bool isElided(const QJsonObject &toolMsg) {
    return toolMsg.value(QStringLiteral("content")).toString().startsWith(
        QLatin1String("{\"elided\":true"));
}

// Shorten long string values (write_file content, SQL) for a placeholder.
inline QJsonObject shortArgs(const QJsonObject &args, int maxChars = 160) {
    QJsonObject out;
    for (auto it = args.begin(); it != args.end(); ++it) {
        if (it.value().isString() && it.value().toString().size() > maxChars) {
            const QString s = it.value().toString();
            out[it.key()] = s.left(maxChars) + QStringLiteral("…[%1 more chars elided]")
                                                     .arg(s.size() - maxChars);
        } else if (it.value().isObject() || it.value().isArray()) {
            const QByteArray j = it.value().isObject()
                ? QJsonDocument(it.value().toObject()).toJson(QJsonDocument::Compact)
                : QJsonDocument(it.value().toArray()).toJson(QJsonDocument::Compact);
            if (j.size() > maxChars)
                out[it.key()] = QString::fromUtf8(j.left(maxChars)) +
                                QStringLiteral("…[elided]");
            else
                out[it.key()] = it.value();
        } else {
            out[it.key()] = it.value();
        }
    }
    return out;
}

struct FitReport {
    int before = 0;          // estimated tokens before
    int after = 0;           // estimated tokens after
    int elided = 0;          // tool results replaced by placeholders
    int dropped = 0;         // earlier-turn messages dropped
    bool fits = true;        // after <= budget
};

// See the header comment. `currentUserIndex` is the index of the current
// turn's user message in `messages` (updated when earlier messages are
// dropped). Index 0 is kept when it is the system prompt.
inline FitReport fitMessages(QJsonArray &messages, int &currentUserIndex, int budget) {
    FitReport r;
    QVector<int> sizes;
    sizes.reserve(messages.size());
    int total = 0;
    for (const QJsonValue &v : messages) {
        const int b = messageBytes(v.toObject());
        sizes.append(b);
        total += b;
    }
    r.before = estimateTokens(total);
    r.after = r.before;
    if (r.before <= budget) return r;

    auto over = [&]() { return estimateTokens(total) > budget; };

    // Map each tool message to (name, args, assistant index, call index).
    struct ToolRef { int msg; int assistant; int call; };
    auto toolRefs = [&]() {
        QVector<ToolRef> refs;
        int assistant = -1, nextCall = 0;
        for (int i = qMax(0, currentUserIndex + 1); i < messages.size(); ++i) {
            const QJsonObject m = messages.at(i).toObject();
            const QString role = m.value(QStringLiteral("role")).toString();
            if (role == QLatin1String("assistant")) {
                assistant = i;
                nextCall = 0;
            } else if (role == QLatin1String("tool")) {
                refs.append(ToolRef{i, assistant, nextCall++});
            }
        }
        return refs;
    };
    auto elide = [&](const ToolRef &t) {
        QJsonObject m = messages.at(t.msg).toObject();
        if (isElided(m)) return;
        QString name = m.value(QStringLiteral("tool_name")).toString();
        if (name.isEmpty()) name = m.value(QStringLiteral("name")).toString();
        QJsonObject args;
        if (t.assistant >= 0) {
            QJsonObject a = messages.at(t.assistant).toObject();
            QJsonArray calls = a.value(QStringLiteral("tool_calls")).toArray();
            if (t.call < calls.size()) {
                QJsonObject c = calls.at(t.call).toObject();
                QJsonObject fn = c.value(QStringLiteral("function")).toObject();
                if (name.isEmpty()) name = fn.value(QStringLiteral("name")).toString();
                const QJsonValue av = fn.value(QStringLiteral("arguments"));
                args = av.isObject() ? av.toObject()
                                     : QJsonDocument::fromJson(av.toString().toUtf8()).object();
                // The call's own large arguments (write_file content) go too.
                const QJsonObject shortA = shortArgs(args);
                if (av.isObject()) fn[QStringLiteral("arguments")] = shortA;
                else fn[QStringLiteral("arguments")] =
                         QString::fromUtf8(QJsonDocument(shortA).toJson(QJsonDocument::Compact));
                c[QStringLiteral("function")] = fn;
                calls[t.call] = c;
                a[QStringLiteral("tool_calls")] = calls;
                messages[t.assistant] = a;
                const int nb = messageBytes(a);
                total += nb - sizes[t.assistant];
                sizes[t.assistant] = nb;
            }
        }
        QJsonObject ph;
        ph[QStringLiteral("tool")] = name;
        ph[QStringLiteral("args")] = shortArgs(args);
        ph[QStringLiteral("note")] = QStringLiteral(
            "result elided to save context; call the tool again if you need it");
        // QJsonDocument sorts keys; put "elided" first by hand so isElided()
        // is a cheap prefix test.
        const QString text = QStringLiteral("{\"elided\":true,") +
            QString::fromUtf8(QJsonDocument(ph).toJson(QJsonDocument::Compact)).mid(1);
        m[QStringLiteral("content")] = text;
        messages[t.msg] = m;
        const int nb = messageBytes(m);
        total += nb - sizes[t.msg];
        sizes[t.msg] = nb;
        ++r.elided;
    };

    // (a) the current turn's tool results, oldest first, except the newest batch.
    QVector<ToolRef> refs = toolRefs();
    int lastAssistant = -1;
    for (const ToolRef &t : refs) lastAssistant = qMax(lastAssistant, t.assistant);
    for (const ToolRef &t : refs) {
        if (!over()) break;
        if (t.assistant == lastAssistant) continue;  // newest batch: phase (c)
        elide(t);
    }
    // (b) earlier turns, oldest first. Never index 0 when it is the system
    // prompt, never the current user message or anything after it.
    const int firstHistory =
        (!messages.isEmpty() &&
         messages.at(0).toObject().value(QStringLiteral("role")).toString() ==
             QLatin1String("system"))
            ? 1 : 0;
    while (over() && currentUserIndex > firstHistory) {
        total -= sizes[firstHistory];
        sizes.remove(firstHistory);
        messages.removeAt(firstHistory);
        --currentUserIndex;
        ++r.dropped;
    }
    // (c) the newest batch, oldest first.
    if (over()) {
        refs = toolRefs();
        for (const ToolRef &t : refs) {
            if (!over()) break;
            elide(t);
        }
    }
    r.after = estimateTokens(total);
    r.fits = r.after <= budget;
    return r;
}

// Ollama trims a prompt longer than num_ctx; prompt_eval_count then sits at
// the window. (A cached prefix lowers the count, so this never fires falsely
// on a reused cache; it can miss a truncation, never invent one.)
inline bool promptLikelyTruncated(int promptEvalCount, int numCtx) {
    if (promptEvalCount <= 0 || numCtx <= 0) return false;
    return promptEvalCount >= numCtx - qMax(32, numCtx / 64);
}

}  // namespace AiContextBudget

#endif  // NOTEPATRA_AI_CONTEXT_BUDGET_H
