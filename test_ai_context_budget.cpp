// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_ai_context_budget — pure unit tests for src/ai_context_budget.h:
// window policy (local Ollama keeps today's num_ctx unless the user set a
// limit; other backends use what they report or are not trimmed), the
// bytes/3.5 estimate (images at a fixed cost), tool-result shrinking (a
// read_file result keeps next_offset), and fitMessages' order (older tool
// results, then earlier turns, then the newest batch is SHRUNK, never
// removed; the system prompt and current user message always stay).

#include "ai_context_budget.h"

#include <QCoreApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#include <cstdio>

static int g_pass = 0, g_fail = 0;
static void check(const char *label, bool ok) {
    if (ok) { ++g_pass; std::printf("  [PASS] %s\n", label); }
    else    { ++g_fail; std::printf("  [FAIL] %s\n", label); }
}

using namespace AiContextBudget;

static QJsonObject msg(const QString &role, const QString &content) {
    return QJsonObject{{"role", role}, {"content", content}};
}
static QJsonObject assistantCalls(const QStringList &names) {
    QJsonArray calls;
    int i = 0;
    for (const QString &n : names)
        calls.append(QJsonObject{{"id", QString("c%1").arg(++i)},
                                 {"type", "function"},
                                 {"function", QJsonObject{{"name", n},
                                                          {"arguments", QJsonObject{{"path", n + ".txt"}}}}}});
    return QJsonObject{{"role", "assistant"}, {"content", ""}, {"tool_calls", calls}};
}
static QJsonObject toolMsg(const QString &name, int bytes) {
    return QJsonObject{{"role", "tool"}, {"tool_name", name}, {"content", QString(bytes, QChar('x'))}};
}
// A read_file success result as AiTools builds it.
static QString readFileResult(int firstLine, int lines, int width) {
    QString content;
    for (int i = 0; i < lines; ++i)
        content += QString("%1\t%2\n").arg(firstLine + i, 6).arg(QString(width, QChar('r')));
    QJsonObject res{{"path", "big.txt"}, {"content", content}, {"lines_emitted", lines},
                    {"total_lines", 100000}, {"truncated", false}, {"offset", firstLine}};
    return QString::fromUtf8(QJsonDocument(QJsonObject{{"ok", true}, {"result", res}})
                                 .toJson(QJsonDocument::Compact));
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    std::printf("=== AI context budget ===\n");

    // ── Window derivation ──
    {
        QJsonObject show{{"model_info", QJsonObject{{"general.architecture", "llama"},
                                                    {"llama.context_length", 131072}}}};
        check("ollama show: <arch>.context_length", contextWindowFromOllamaShow(show) == 131072);
        QJsonObject params{{"parameters", "stop \"<|eot|>\"\nnum_ctx 32768\ntemperature 0.2"}};
        check("ollama show: num_ctx in parameters", contextWindowFromOllamaShow(params) == 32768);
        QJsonObject both = show;
        both["parameters"] = "num_ctx 12288";
        check("ollama show: Modelfile num_ctx wins over the trained length",
              contextWindowFromOllamaShow(both) == 12288);
        check("ollama show: nothing reported -> 0", contextWindowFromOllamaShow(QJsonObject()) == 0);
        check("openai entry: context_length (not clamped)",
              contextWindowFromOpenAiModel(QJsonObject{{"id", "m"}, {"context_length", 200000}}) == 200000);
        check("openai entry: top_provider.context_length",
              contextWindowFromOpenAiModel(QJsonObject{
                  {"top_provider", QJsonObject{{"context_length", 65536}}}}) == 65536);
        check("openai entry: unknown -> 0", contextWindowFromOpenAiModel(QJsonObject{{"id", "m"}}) == 0);

        // Local Ollama, default (no user limit): today's value, never more.
        check("ollama default: big model keeps today's 8192", ollamaWindow(131072, 0, 8192) == 8192);
        check("ollama default: smaller model gets its real window", ollamaWindow(4096, 0, 8192) == 4096);
        check("ollama default: unknown -> today's 8192", ollamaWindow(0, 0, 8192) == 8192);
        check("ollama default: /api/generate keeps 4096", ollamaWindow(131072, 0, 4096) == 4096);
        // User raised the limit: follow the model up to it.
        check("ollama limit: follows the model up to the limit", ollamaWindow(131072, 32768, 8192) == 32768);
        check("ollama limit: smaller model under the limit", ollamaWindow(16384, 32768, 8192) == 16384);
        check("ollama limit: tiny value floored", ollamaWindow(131072, 100, 8192) == kMinWindow);
        // Other backends: no user limit; unknown means no trimming.
        check("remote: the reported window as is", remoteWindow(200000) == 200000);
        check("remote: unknown -> 0 (do not trim)", remoteWindow(0) == 0);
        check("remote: unknown -> no tool-result cap", toolResultByteCap(0) == 0);
        check("remote: unknown -> read_file keeps its 32 KB", readFileByteCap(0) == 32 * 1024);
        check("read_file cap below the tool-result cap",
              readFileByteCap(8192) < toolResultByteCap(8192) && readFileByteCap(8192) >= 1024);
    }

    // ── Estimator: bytes / 3.5, rounded up; UTF-8 bytes; images fixed ──
    {
        check("estimate: empty is 0", estimateTokens(QString()) == 0);
        check("estimate: 7 bytes -> 2", estimateTokens(QByteArray("abcdefg")) == 2);
        check("estimate: 8 bytes -> 3 (rounds up)", estimateTokens(QByteArray("abcdefgh")) == 3);
        check("estimate: 3500 bytes -> 1000", estimateTokens(QByteArray(3500, 'a')) == 1000);
        check("estimate: counts UTF-8 bytes (é is 2)",
              estimateTokens(QString::fromUtf8("\xC3\xA9\xC3\xA9\xC3\xA9\xC3\xA9")) ==
                  estimateTokens(QByteArray(8, 'a')));
        const QString b64(400000, QChar('A'));  // a ~300 KB screenshot
        QJsonObject ollamaImg = msg("user", "what is this?");
        ollamaImg["images"] = QJsonArray{b64};
        check("image: Ollama images counted at a fixed cost, not their base64",
              messageBytes(ollamaImg) < 4000 && messageBytes(ollamaImg) >= kImageBytes);
        QJsonObject openAiImg{{"role", "user"}, {"content", QJsonArray{
            QJsonObject{{"type", "text"}, {"text", "what is this?"}},
            QJsonObject{{"type", "image_url"},
                        {"image_url", QJsonObject{{"url", "data:image/png;base64," + b64}}}}}}};
        check("image: OpenAI image_url part counted at a fixed cost",
              messageBytes(openAiImg) < 4000 && messageBytes(openAiImg) >= kImageBytes);
        // History survives a screenshot.
        QJsonArray m{msg("system", "S"), msg("user", "earlier"), msg("assistant", "reply"), ollamaImg};
        int cur = 3;
        const FitReport r = fitMessages(m, cur, promptBudget(8192, 0));
        check("image: attaching a screenshot drops no history", r.dropped == 0 && m.size() == 4);
    }

    // ── shrinkToolResult ──
    {
        const QString small = QStringLiteral("{\"ok\":true}");
        check("shrink: small result unchanged", shrinkToolResult(small, 4096) == small);
        check("shrink: no cap (0) leaves it alone",
              shrinkToolResult(QString(50000, 'z'), 0).size() == 50000);
        QString big;
        for (int i = 0; i < 4000; ++i) big += QString("row %1 of the output\n").arg(i);
        const QString capped = shrinkToolResult(big, 8192);
        check("shrink: generic result fits the cap", capped.toUtf8().size() <= 8192);
        const QJsonObject o = QJsonDocument::fromJson(capped.toUtf8()).object();
        check("shrink: generic result is valid JSON", !o.isEmpty());
        check("shrink: says it was truncated", o.value("truncated_by_host").toBool());
        check("shrink: hint says how to ask for less",
              o.value("note").toString().contains("offset") && o.value("note").toString().contains("LIMIT"));
        check("shrink: generic partial ends at a line boundary",
              o.value("partial").toString().endsWith("\n"));
        const QString emoji = QString::fromUtf8("\xF0\x9F\x98\x80").repeated(5000);
        const QString part = QJsonDocument::fromJson(shrinkToolResult(emoji, 4096).toUtf8())
                                 .object().value("partial").toString();
        check("shrink: never splits a surrogate pair",
              !part.isEmpty() && !part.at(part.size() - 1).isHighSurrogate());

        // read_file keeps its shape: line-boundary cut, next_offset, hint.
        const QString rf = readFileResult(101, 600, 60);
        const QString rfCut = shrinkToolResult(rf, 8192);
        const QJsonObject root = QJsonDocument::fromJson(rfCut.toUtf8()).object();
        const QJsonObject res = root.value("result").toObject();
        const QString content = res.value("content").toString();
        const int kept = res.value("lines_emitted").toInt();
        check("shrink read_file: fits the cap", rfCut.toUtf8().size() <= 8192);
        check("shrink read_file: still a read_file result (no wrapper, not double-escaped)",
              root.value("ok").toBool() && !root.contains("truncated_by_host"));
        check("shrink read_file: content ends at a line boundary", content.endsWith("\n"));
        check("shrink read_file: lines_emitted matches the content",
              kept > 0 && kept == content.count('\n'));
        check("shrink read_file: next_offset continues right after the last kept line",
              res.value("next_offset").toInt() == 101 + kept
                  && content.contains(QString("%1\t").arg(100 + kept, 6))
                  && !content.contains(QString("%1\t").arg(101 + kept, 6)));
        check("shrink read_file: truncated and the hint names the offset",
              res.value("truncated").toBool()
                  && res.value("hint").toString().contains(QString("offset=%1").arg(101 + kept)));
        check("shrink read_file: total_lines kept", res.value("total_lines").toInt() == 100000);
    }

    // ── fitMessages: under budget is a no-op ──
    {
        QJsonArray m{msg("system", "S"), msg("user", "hi")};
        int cur = 1;
        const FitReport r = fitMessages(m, cur, 1000);
        check("fit: under budget leaves messages alone", r.elided == 0 && r.dropped == 0 && m.size() == 2);
    }

    // ── fitMessages: elision order ──
    {
        const QString sys(2000, QChar('s'));
        QJsonArray m;
        m.append(msg("system", sys));                       // 0
        m.append(msg("user", "earlier question"));          // 1 (earlier turn)
        m.append(msg("assistant", QString(3000, 'a')));     // 2 (earlier turn)
        m.append(msg("user", "CURRENT QUESTION"));          // 3 current
        m.append(assistantCalls({"r1"}));                   // 4 round 1
        m.append(toolMsg("r1", 6000));                      // 5
        m.append(assistantCalls({"r2", "r3"}));             // 6 round 2
        m.append(toolMsg("r2", 6000));                      // 7
        m.append(toolMsg("r3", 6000));                      // 8
        m.append(assistantCalls({"r4"}));                   // 9 round 3 (newest)
        m.append(toolMsg("r4", 6000));                      // 10
        int cur = 3;
        const int total = estimateMessagesTokens(m);
        const int budget = total - estimateTokens(QByteArray(11000, 'x'));
        const FitReport r = fitMessages(m, cur, budget);
        check("fit: fits after elision", r.fits && estimateMessagesTokens(m) <= budget);
        check("fit: the oldest tool result went first", isElided(m.at(5).toObject()));
        check("fit: then the next oldest", isElided(m.at(7).toObject()));
        check("fit: no more than needed", !isElided(m.at(8).toObject()));
        check("fit: the newest batch kept whole", !isElided(m.at(10).toObject()) && r.shrunk == 0);
        check("fit: earlier turns kept while tool results suffice", r.dropped == 0 && cur == 3);
        const QJsonObject ph = QJsonDocument::fromJson(
            m.at(5).toObject().value("content").toString().toUtf8()).object();
        check("fit: placeholder names the tool", ph.value("tool").toString() == "r1");
        check("fit: placeholder keeps the args",
              ph.value("args").toObject().value("path").toString() == "r1.txt");
        check("fit: placeholder says the result was elided",
              ph.value("note").toString().contains("result elided to save context"));
        check("fit: elided calls are reported with their original args",
              r.elidedCalls.size() == 2
                  && r.elidedCalls.at(0).toObject().value("name").toString() == "r1"
                  && r.elidedCalls.at(0).toObject().value("args").toObject()
                         .value("path").toString() == "r1.txt");
        check("fit: system prompt untouched", m.at(0).toObject().value("content").toString() == sys);
        check("fit: current user message untouched",
              m.at(3).toObject().value("content").toString() == "CURRENT QUESTION");
    }

    // ── fitMessages: then earlier turns, then the newest batch is SHRUNK ──
    {
        QJsonArray m;
        m.append(msg("system", "SYSTEM"));
        m.append(msg("user", QString(4000, 'u')));
        m.append(msg("assistant", QString(4000, 'a')));
        m.append(msg("user", "CURRENT"));
        m.append(assistantCalls({"read_file"}));
        m.append(QJsonObject{{"role", "tool"}, {"tool_name", "read_file"},
                             {"content", readFileResult(1, 1500, 60)}});
        int cur = 3;
        const FitReport r = fitMessages(m, cur, 2000);
        check("fit: earlier turns dropped", r.dropped == 2);
        check("fit: current index follows the drop", cur == 1);
        check("fit: system prompt is still first",
              m.at(0).toObject().value("content").toString() == "SYSTEM");
        check("fit: current user message kept",
              m.at(cur).toObject().value("content").toString() == "CURRENT");
        const QJsonObject last = m.at(m.size() - 1).toObject();
        check("fit: the newest result is never elided", !isElided(last));
        const QJsonObject res = QJsonDocument::fromJson(last.value("content").toString().toUtf8())
                                    .object().value("result").toObject();
        check("fit: the newest result was shrunk, with content still there",
              r.shrunk == 1 && res.value("content").toString().size() > 500);
        check("fit: the shrunk result says where to continue",
              res.value("next_offset").toInt() == 1 + res.value("lines_emitted").toInt()
                  && res.value("hint").toString().contains("offset="));
        check("fit: fits", r.fits);
    }

    // ── fitMessages: 8192 window with big schemas still shows the newest ──
    {
        const int toolSchemaTokens = 3000;     // a full coding tool list
        const int budget = promptBudget(8192, toolSchemaTokens);
        QJsonArray m;
        m.append(msg("system", QString(9600, 's')));    // Data-mode-sized prompt
        m.append(msg("user", "CURRENT"));
        for (int i = 0; i < 3; ++i) {
            m.append(assistantCalls({QString("q%1").arg(i)}));
            m.append(toolMsg(QString("q%1").arg(i), 7000));
        }
        int cur = 1;
        const FitReport r = fitMessages(m, cur, budget);
        const QString newest = m.at(m.size() - 1).toObject().value("content").toString();
        check("fit 8192: sendable (within the hard budget)",
              r.after <= hardPromptBudget(8192, toolSchemaTokens));
        check("fit 8192: older results elided", r.elided == 2);
        check("fit 8192: the newest result is still readable (>= the floor)",
              !isElided(m.at(m.size() - 1).toObject())
                  && QJsonDocument::fromJson(newest.toUtf8()).object().value("partial")
                             .toString().size() >= 500);
    }

    // ── fitMessages: an impossible budget never removes the essentials ──
    {
        QJsonArray m{msg("system", QString(9000, 's')), msg("user", QString(9000, 'q'))};
        int cur = 1;
        const FitReport r = fitMessages(m, cur, 100);
        check("fit: impossible budget reports not fitting", !r.fits);
        check("fit: impossible budget keeps system + user", m.size() == 2 && cur == 1);
    }

    // ── Ollama prompt truncation signal ──
    {
        check("prompt cut: count at num_ctx", promptLikelyTruncated(8192, 8192));
        check("prompt cut: count just under num_ctx", promptLikelyTruncated(8150, 8192));
        check("prompt cut: normal prompt", !promptLikelyTruncated(3000, 8192));
        check("prompt cut: unknown count", !promptLikelyTruncated(-1, 8192));
    }

    std::printf("\n=== Summary: %d passed, %d failed ===\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
