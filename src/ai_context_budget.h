// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_AI_CONTEXT_BUDGET_H
#define NOTEPATRA_AI_CONTEXT_BUDGET_H

// ═══════════════════════════════════════════════════════════════════════
// AiContextBudget — keep an AI request inside the model's context window.
//
// Pure, header-only helpers used by OllamaClient (request trimming, done-
// frame checks), AIPanel (read_file cap) and the tests.
//
// Window policy
//   • Local Ollama: num_ctx sizes the KV cache, i.e. local memory. By default
//     the window stays at today's fixed values (8192 on /api/chat, 4096 on
//     /api/generate), or the model's own smaller window. A Modelfile
//     `PARAMETER num_ctx` wins over the trained context_length. Only when the
//     user sets a Context limit in AI Settings does the window follow the
//     model up to that limit.
//   • Every other backend: the window the server reports in /v1/models
//     (context_length). When it reports none, requests are not trimmed at
//     all (the server decides, as before).
//
// Estimate: UTF-8 bytes / 3.5. Real tokenizers give roughly 3-4.5 bytes per
// token for English and code; 3.5 leans towards over-counting, the safe
// direction for a budget. Image payloads are not text: each image counts as
// a fixed kImageBytes.
//
// Trimming (fitMessages), in order, until the estimate fits:
//   (a) older tool results of the current turn become placeholders (tool
//       name, args, "result elided to save context");
//   (b) earlier turns are dropped, oldest first;
//   (c) the newest batch of tool results is SHRUNK, never removed: cut at a
//       line boundary to the space left, down to a floor, and the result says
//       so. If it still cannot fit, the report says so and the caller tells
//       the user instead of sending a request that cannot work.
// The system prompt and the current user message are never touched.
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
constexpr int kMinWindow = 2048;
constexpr int kMaxUserCap = 1048576;
// Today's fixed Ollama values: the default window.
constexpr int kOllamaChatDefault = 8192;
constexpr int kOllamaGenerateDefault = 4096;
// Tokens kept free for the reply (num_predict / max_tokens).
constexpr int kReplyReserve = 2048;
// One attached image, counted as this many bytes (≈ 768 tokens).
constexpr int kImageBytes = 2688;
// The newest tool result is never cut below this.
constexpr int kMinToolResultBytes = 1024;
// read_file's own ceiling.
constexpr int kReadFileMaxBytes = 32 * 1024;

inline int estimateTokens(int utf8Bytes) {
    if (utf8Bytes <= 0) return 0;
    return int((utf8Bytes + kBytesPerToken - 1) / kBytesPerToken);
}
inline int estimateTokens(const QByteArray &utf8) { return estimateTokens(int(utf8.size())); }
inline int estimateTokens(const QString &s) { return estimateTokens(s.toUtf8()); }

// Bytes a message costs, with image payloads (Ollama "images", OpenAI
// image_url content parts) counted as kImageBytes each instead of their
// base64 size.
inline int messageBytes(const QJsonObject &m) {
    QJsonObject copy = m;
    int extra = 0;
    const QJsonValue imgs = copy.value(QStringLiteral("images"));
    if (imgs.isArray()) {
        extra += kImageBytes * imgs.toArray().size();
        copy.remove(QStringLiteral("images"));
    }
    const QJsonValue content = copy.value(QStringLiteral("content"));
    if (content.isArray()) {
        QJsonArray parts;
        for (const QJsonValue &p : content.toArray()) {
            const QString type = p.toObject().value(QStringLiteral("type")).toString();
            if (type == QLatin1String("image_url") || type == QLatin1String("image")
                || type == QLatin1String("input_image"))
                extra += kImageBytes;
            else
                parts.append(p);
        }
        copy[QStringLiteral("content")] = parts;
    }
    return int(QJsonDocument(copy).toJson(QJsonDocument::Compact).size()) + extra;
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

// Ollama /api/show. A Modelfile "num_ctx N" (in `parameters`) is what the
// model is configured to run with and wins; else model_info
// "<arch>.context_length" (what it was trained for). 0 = unknown.
inline int contextWindowFromOllamaShow(const QJsonObject &show) {
    static const QRegularExpression re(QStringLiteral("(?:^|\\n)\\s*num_ctx\\s+(\\d+)"));
    const QRegularExpressionMatch m = re.match(show.value(QStringLiteral("parameters")).toString());
    if (m.hasMatch()) {
        const int n = m.captured(1).toInt();
        if (n > 0) return qMin(n, kMaxUserCap);
    }
    const QJsonObject info = show.value(QStringLiteral("model_info")).toObject();
    for (auto it = info.begin(); it != info.end(); ++it) {
        if (it.key().endsWith(QLatin1String(".context_length"))) {
            const qint64 n = qint64(it.value().toDouble());
            if (n > 0) return int(qMin<qint64>(n, kMaxUserCap));
        }
    }
    return 0;
}

// OpenAI-compatible /v1/models entry: "context_length" (OpenRouter and
// others), "max_context_length", "context_window", or
// top_provider.context_length. 0 = unknown.
inline int contextWindowFromOpenAiModel(const QJsonObject &entry) {
    for (const char *k : {"context_length", "max_context_length", "context_window"}) {
        const qint64 n = qint64(entry.value(QLatin1String(k)).toDouble());
        if (n > 0) return int(n);
    }
    const qint64 top = qint64(entry.value(QStringLiteral("top_provider")).toObject()
                                  .value(QStringLiteral("context_length")).toDouble());
    return top > 0 ? int(top) : 0;
}

// Local Ollama window (see the header comment). userCap <= 0 = not set.
inline int ollamaWindow(int reported, int userCap, int todayDefault) {
    if (userCap > 0) {
        const int cap = qBound(kMinWindow, userCap, kMaxUserCap);
        return reported > 0 ? qMin(reported, cap) : cap;
    }
    return reported > 0 ? qMin(reported, todayDefault) : todayDefault;
}

// Any other backend: the reported window; 0 = unknown, do not trim.
inline int remoteWindow(int reported) { return reported > 0 ? reported : 0; }

// Tokens the prompt (messages + tool schemas) may use.
inline int promptBudget(int window, int toolSchemaTokens) {
    return qMax(256, window - kReplyReserve - toolSchemaTokens - 64);
}

// The most the prompt may take before a request is refused: the budget with
// the reply room cut to a minimum (512 tokens). Between promptBudget and
// this, the request is sent with a shorter reply room rather than refused.
inline int hardPromptBudget(int window, int toolSchemaTokens) {
    return qMax(256, window - toolSchemaTokens - 512);
}

// Byte cap for one tool result: about a third of the prompt budget, within
// [4 KB, 48 KB]. 0 = no cap (window unknown).
inline int toolResultByteCap(int window) {
    if (window <= 0) return 0;
    const int third = int(promptBudget(window, 0) * kBytesPerToken / 3.0);
    return qBound(4 * 1024, third, 48 * 1024);
}

// read_file's output cap for a window, so its result already fits the
// tool-result cap after JSON escaping (tabs/newlines/quotes take 2 bytes).
inline int readFileByteCap(int window) {
    const int cap = toolResultByteCap(window);
    if (cap <= 0) return kReadFileMaxBytes;
    return qBound(kMinToolResultBytes, int((cap - 600) / 1.2), kReadFileMaxBytes);
}

// Cut `text` to at most maxBytes of UTF-8 without splitting a character.
inline QString leftUtf8(const QString &text, int maxBytes) {
    if (maxBytes <= 0) return QString();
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

// Same, but end at the last line break inside the limit when there is one.
inline QString leftUtf8Lines(const QString &text, int maxBytes) {
    const QString cut = leftUtf8(text, maxBytes);
    if (cut.size() == text.size()) return cut;
    const int nl = cut.lastIndexOf(QLatin1Char('\n'));
    return nl > 0 ? cut.left(nl + 1) : cut;
}

// Shrink one tool result (the JSON text the model receives) to about
// maxBytes. A read_file result keeps its shape: its content is cut at a line
// boundary and truncated / next_offset / hint say where to continue. Any
// other result becomes a small object with the start of the original, cut at
// a line boundary, and a note on how to ask for less. Results already within
// maxBytes are returned unchanged.
inline QString shrinkToolResult(const QString &content, int maxBytes) {
    if (maxBytes <= 0) return content;
    const int bytes = int(content.toUtf8().size());
    if (bytes <= maxBytes) return content;
    maxBytes = qMax(maxBytes, kMinToolResultBytes);

    QJsonObject root = QJsonDocument::fromJson(content.toUtf8()).object();
    QJsonObject res = root.value(QStringLiteral("result")).toObject();
    const QJsonValue body = res.value(QStringLiteral("content"));
    if (root.value(QStringLiteral("ok")).toBool() && body.isString()
        && res.contains(QStringLiteral("lines_emitted"))) {
        const QString text = body.toString();
        res[QStringLiteral("content")] = QString();
        root[QStringLiteral("result")] = res;
        const int shell = int(QJsonDocument(root).toJson(QJsonDocument::Compact).size()) + 200;
        // Escaping costs up to 2 bytes for \t, \n and quotes: leave room.
        const QString kept = leftUtf8Lines(text, int((maxBytes - shell) / 1.2));
        const int keptLines = kept.count(QLatin1Char('\n'));
        const int offset = qMax(1, res.value(QStringLiteral("offset")).toInt(1));
        const int next = offset + keptLines;
        res[QStringLiteral("content")] = kept;
        res[QStringLiteral("lines_emitted")] = keptLines;
        res[QStringLiteral("truncated")] = true;
        res[QStringLiteral("next_offset")] = next;
        res[QStringLiteral("hint")] = QStringLiteral(
            "Shortened to fit the model's context window; continue with offset=%1.").arg(next);
        root[QStringLiteral("result")] = res;
        return QString::fromUtf8(QJsonDocument(root).toJson(QJsonDocument::Compact));
    }

    QJsonObject o;
    o[QStringLiteral("truncated_by_host")] = true;
    o[QStringLiteral("original_bytes")] = bytes;
    o[QStringLiteral("note")] = QStringLiteral(
        "This tool result was too large for the model's context window and was cut "
        "to its first part (below). Ask for less: a narrower path or pattern, a "
        "smaller max_rows / LIMIT, or read_file with offset and limit.");
    o[QStringLiteral("partial")] = QString();
    const int shell = int(QJsonDocument(o).toJson(QJsonDocument::Compact).size()) + 64;
    const QString partial = leftUtf8Lines(content, int((maxBytes - shell) / 1.2));
    o[QStringLiteral("partial")] = partial;
    o[QStringLiteral("shown_bytes")] = int(partial.toUtf8().size());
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
                out[it.key()] = QString::fromUtf8(j.left(maxChars)) + QStringLiteral("…[elided]");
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
    int elided = 0;          // older tool results replaced by placeholders
    int dropped = 0;         // earlier-turn messages dropped
    int shrunk = 0;          // newest tool results cut to fit
    bool fits = true;        // after <= budget
    // {name, args} of each elided call (original args), so the caller can
    // let the model call it again.
    QJsonArray elidedCalls;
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
    auto setMsg = [&](int i, const QJsonObject &m) {
        messages[i] = m;
        const int nb = messageBytes(m);
        total += nb - sizes[i];
        sizes[i] = nb;
    };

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
                setMsg(t.assistant, a);
            }
        }
        QJsonObject ph;
        ph[QStringLiteral("tool")] = name;
        ph[QStringLiteral("args")] = shortArgs(args);
        ph[QStringLiteral("note")] = QStringLiteral(
            "result elided to save context; call the tool again if you need it");
        // QJsonDocument sorts keys; put "elided" first by hand so isElided()
        // is a cheap prefix test.
        m[QStringLiteral("content")] = QStringLiteral("{\"elided\":true,") +
            QString::fromUtf8(QJsonDocument(ph).toJson(QJsonDocument::Compact)).mid(1);
        setMsg(t.msg, m);
        r.elidedCalls.append(QJsonObject{{QStringLiteral("name"), name},
                                         {QStringLiteral("args"), args}});
        ++r.elided;
    };

    // (a) the current turn's older tool results, oldest first.
    QVector<ToolRef> refs = toolRefs();
    int lastAssistant = -1;
    for (const ToolRef &t : refs) lastAssistant = qMax(lastAssistant, t.assistant);
    for (const ToolRef &t : refs) {
        if (!over()) break;
        if (t.assistant == lastAssistant) continue;  // newest batch: (c)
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
    // (c) the newest batch: shrink, never remove. Share the space left
    // evenly, with a floor per result.
    if (over()) {
        refs = toolRefs();
        QVector<ToolRef> newest;
        for (const ToolRef &t : refs) {
            const int la = refs.isEmpty() ? -1 : refs.last().assistant;
            if (t.assistant == la && !isElided(messages.at(t.msg).toObject())) newest.append(t);
        }
        if (!newest.isEmpty()) {
            int newestContent = 0;
            for (const ToolRef &t : newest)
                newestContent += int(messages.at(t.msg).toObject()
                                         .value(QStringLiteral("content")).toString().toUtf8().size());
            const int room = int(budget * kBytesPerToken) - (total - newestContent);
            const int each = qMax(kMinToolResultBytes, room / newest.size());
            for (const ToolRef &t : newest) {
                QJsonObject m = messages.at(t.msg).toObject();
                const QString c = m.value(QStringLiteral("content")).toString();
                const QString s = shrinkToolResult(c, each);
                if (s != c) {
                    m[QStringLiteral("content")] = s;
                    setMsg(t.msg, m);
                    ++r.shrunk;
                }
            }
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
