// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_ai_context_budget — pure unit tests for src/ai_context_budget.h:
// window derivation from backend replies, the bytes/3.5 token estimate,
// the tool-result byte cap, and the elision order of fitMessages (oldest
// tool results of this turn first, then earlier turns, then the newest
// batch; never the system prompt or the current user message).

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
        check("ollama show: nothing reported -> 0", contextWindowFromOllamaShow(QJsonObject()) == 0);
        check("openai entry: context_length",
              contextWindowFromOpenAiModel(QJsonObject{{"id", "m"}, {"context_length", 200000}}) == 200000);
        check("openai entry: top_provider.context_length",
              contextWindowFromOpenAiModel(QJsonObject{
                  {"top_provider", QJsonObject{{"context_length", 65536}}}}) == 65536);
        check("openai entry: unknown -> 0", contextWindowFromOpenAiModel(QJsonObject{{"id", "m"}}) == 0);

        check("effective: reported, under the cap", effectiveWindow(8192, 16384, 4096) == 8192);
        check("effective: reported, bounded by the cap", effectiveWindow(131072, 16384, 8192) == 16384);
        check("effective: unknown -> today's fallback", effectiveWindow(0, 16384, 8192) == 8192);
        check("effective: fallback also bounded by the cap", effectiveWindow(0, 4096, 8192) == 4096);
        check("effective: no fallback -> the cap", effectiveWindow(0, 32768, 0) == 32768);
        check("effective: unset cap uses the default", effectiveWindow(1 << 20, 0, 0) == kDefaultUserCap);
        check("effective: tiny cap floored", effectiveWindow(1 << 20, 100, 0) == kMinWindow);
    }

    // ── Estimator: bytes / 3.5, rounded up; UTF-8 bytes, not chars ──
    {
        check("estimate: empty is 0", estimateTokens(QString()) == 0);
        check("estimate: 7 bytes -> 2", estimateTokens(QByteArray("abcdefg")) == 2);
        check("estimate: 8 bytes -> 3 (rounds up)", estimateTokens(QByteArray("abcdefgh")) == 3);
        check("estimate: 3500 bytes -> 1000", estimateTokens(QByteArray(3500, 'a')) == 1000);
        check("estimate: counts UTF-8 bytes (é is 2)",
              estimateTokens(QString::fromUtf8("\xC3\xA9\xC3\xA9\xC3\xA9\xC3\xA9")) ==
                  estimateTokens(QByteArray(8, 'a')));
    }

    // ── Tool-result cap ──
    {
        const QString small = QStringLiteral("{\"ok\":true}");
        check("cap: small result unchanged", capToolResult(small, 4096) == small);
        const QString big(100000, QChar('y'));
        const QString capped = capToolResult(big, 8192);
        check("cap: big result fits the cap", capped.toUtf8().size() <= 8192 + 512);
        const QJsonObject o = QJsonDocument::fromJson(capped.toUtf8()).object();
        check("cap: capped result is valid JSON", !o.isEmpty());
        check("cap: says it was truncated", o.value("truncated_by_host").toBool());
        check("cap: reports the original size", o.value("original_bytes").toInt() == 100000);
        check("cap: hint says how to ask for less",
              o.value("note").toString().contains("offset") && o.value("note").toString().contains("LIMIT"));
        check("cap: keeps the start of the result", o.value("partial").toString().startsWith("yyyy"));
        const QString emoji = QString::fromUtf8("\xF0\x9F\x98\x80").repeated(5000);
        const QString part = QJsonDocument::fromJson(capToolResult(emoji, 4096).toUtf8())
                                 .object().value("partial").toString();
        check("cap: never splits a surrogate pair",
              !part.isEmpty() && !part.at(part.size() - 1).isHighSurrogate());
        check("cap: byte cap within [4 KB, 48 KB]",
              toolResultByteCap(2048) == 4096 && toolResultByteCap(1 << 20) == 48 * 1024);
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
        // Budget that needs about two results gone.
        const int budget = total - estimateTokens(QByteArray(11000, 'x'));
        const FitReport r = fitMessages(m, cur, budget);
        check("fit: fits after elision", r.fits && estimateMessagesTokens(m) <= budget);
        check("fit: the oldest tool result went first", isElided(m.at(5).toObject()));
        check("fit: then the next oldest", isElided(m.at(7).toObject()));
        check("fit: no more than needed", !isElided(m.at(8).toObject()));
        check("fit: the newest batch kept", !isElided(m.at(10).toObject()));
        check("fit: earlier turns kept while tool results suffice", r.dropped == 0 && cur == 3);
        const QJsonObject ph = QJsonDocument::fromJson(
            m.at(5).toObject().value("content").toString().toUtf8()).object();
        check("fit: placeholder names the tool", ph.value("tool").toString() == "r1");
        check("fit: placeholder keeps the args",
              ph.value("args").toObject().value("path").toString() == "r1.txt");
        check("fit: placeholder says the result was elided",
              ph.value("note").toString().contains("result elided to save context"));
        check("fit: system prompt untouched", m.at(0).toObject().value("content").toString() == sys);
        check("fit: current user message untouched",
              m.at(3).toObject().value("content").toString() == "CURRENT QUESTION");
    }

    // ── fitMessages: then earlier turns, then the newest batch ──
    {
        QJsonArray m;
        m.append(msg("system", "SYSTEM"));
        m.append(msg("user", QString(4000, 'u')));
        m.append(msg("assistant", QString(4000, 'a')));
        m.append(msg("user", "CURRENT"));
        m.append(assistantCalls({"only"}));
        m.append(toolMsg("only", 20000));
        int cur = 3;
        const FitReport r = fitMessages(m, cur, 400);
        check("fit: earlier turns dropped", r.dropped == 2);
        check("fit: current index follows the drop", cur == 1);
        check("fit: system prompt is still first",
              m.at(0).toObject().value("content").toString() == "SYSTEM");
        check("fit: current user message kept",
              m.at(cur).toObject().value("content").toString() == "CURRENT");
        check("fit: newest batch elided as the last resort", isElided(m.at(m.size() - 1).toObject()));
        check("fit: fits", r.fits);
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
