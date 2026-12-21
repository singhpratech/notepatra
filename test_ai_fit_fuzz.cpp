// SPDX-License-Identifier: GPL-3.0-or-later
//
// Property test of the request fitting (AiContextBudget::planRequest, the
// code OllamaClient::fitConversation runs before every request). Random
// conversations and tool turns from fixed seeds (deterministic: a plain
// 64-bit generator, no std distributions, so every platform draws the same
// cases), checked after every fit for:
//   1 protocol: every tool message answers a call of the assistant message
//     before it, ids / names match exactly once, no empty tool_calls;
//   2 argument shape per wire (OpenAI: a JSON-object string, Ollama: an
//     object);
//   3 structure: no two assistant messages in a row, no empty assistant
//     message, the first non-system message is a user one, the system
//     prompt and the current user message are untouched;
//   4 overflow: estimate x factor + tool definitions + reply <= window;
//   5 tool-round room: a request that offers tools leaves at least
//     min(reserve, 1024) for the reply (otherwise it is refused or becomes
//     the final round);
//   6 idempotent: fitting the result again changes nothing;
//   7 monotonic: the same conversation in a larger window never keeps
//     fewer tool messages, results, history messages or result text;
//   8 summary lines only on assistant messages, `_omitted` only in
//     placeholders;
//   9 a round becomes the final one only when not even one result at its
//     floor leaves the reply its room;
//  10 the factor may rise during a turn (the server reports more than was
//     estimated): a continuation is then trimmed, made the final round or
//     refused, never sent past the window; it is refused only after such a
//     rise;
//  11 in a round that offers tools, a result of the newest batch that is
//     shown shows at least what it would cut to its floor
//     (kMinToolResultTokens: cuts keep whole lines, so the text shown is
//     compared, not the tokens).
// Seeds are bounded so the test stays fast; the generator follows a fuzzer
// written in a review of this code (the monotonic seed 2617 is its
// counterexample).

#include "ai_context_budget.h"

#include <QCoreApplication>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSet>
#include <QString>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>

using namespace AiContextBudget;

static int g_pass = 0, g_fail = 0;
static std::map<std::string, int> g_violations;
static QString g_shape;

static void check(const QString &name, bool ok) {
    if (ok) {
        ++g_pass;
    } else {
        ++g_fail;
        std::printf("  [FAIL] %s\n", qPrintable(name));
    }
}

// splitmix64: fixed, portable.
static quint64 g_state = 1;
static quint64 next64() {
    quint64 z = (g_state += 0x9E3779B97F4A7C15ULL);
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
    return z ^ (z >> 31);
}
static void seed(quint64 s) { g_state = s; }
static int rnd(int lo, int hi) { return lo + int(next64() % quint64(hi - lo + 1)); }
static bool chance(double p) { return double(next64() >> 11) / double(1ULL << 53) < p; }

static const char *kWords[] = {"the", "function", "return", "value", "config", "window", "token",
    "model", "query", "result", "file", "path", "editor", "panel", "context", "budget", "error",
    "string", "int", "void", "class", "struct", "const", "auto", "for", "while", "if", "else",
    "SELECT", "FROM", "WHERE", "user", "assistant", "data", "row", "column", "size", "count",
    "\xD0\x9F\xD1\x80\xD0\xB8\xD0\xB2\xD0\xB5\xD1\x82", "\xE6\x95\xB0\xE6\x8D\xAE",
    "\xF0\x9F\x99\x82", "na\xC3\xAFve", "3.14159", "20241231"};
static const int kWordCount = int(sizeof(kWords) / sizeof(*kWords));
static const char kB64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

static QString text(int bytes) {
    QString s;
    const int kind = rnd(0, 3);
    int size = 0;
    while (size < bytes) {
        QString w;
        if (kind == 3 && chance(0.3)) {
            for (int i = 0; i < 60; ++i) w += QLatin1Char(kB64[rnd(0, 63)]);
        } else {
            w = QString::fromUtf8(kWords[rnd(0, kWordCount - 1)]);
        }
        w += chance(0.12) ? QStringLiteral("\n") : (chance(0.05) ? QStringLiteral("    ") : QStringLiteral(" "));
        s += w;
        size += w.toUtf8().size();
    }
    return s;
}
static QString fakeB64(int bytes) {
    QByteArray b(bytes, 'A');
    for (char &c : b) c = kB64[rnd(0, 63)];
    return QString::fromLatin1(b);
}
static int sizePick() {
    switch (rnd(0, 9)) {
    case 0: return rnd(0, 40);
    case 1: case 2: case 3: return rnd(40, 600);
    case 4: case 5: return rnd(600, 4000);
    case 6: case 7: return rnd(4000, 20000);
    case 8: return rnd(20000, 60000);
    default: return rnd(60000, 140000);
    }
}
static QString compact(const QJsonObject &o) {
    return QString::fromUtf8(QJsonDocument(o).toJson(QJsonDocument::Compact));
}

// Tool definitions of a given size: the fit only sees their estimate.
static QJsonArray toolDefs(int count, int descBytes) {
    QJsonArray out;
    for (int i = 0; i < count; ++i)
        out.append(QJsonObject{{"type", "function"},
                               {"function", QJsonObject{{"name", QStringLiteral("tool_%1").arg(i)},
                                                        {"description", text(descBytes)},
                                                        {"parameters", QJsonObject{{"type", "object"}}}}}});
    return out;
}
static QJsonArray g_toolsRead, g_toolsFull;

struct Sim {
    bool openai = false;
    int window = 8192;
    QJsonArray tools;
    QJsonArray msgs;
    int cur = -1;
    double factor = 1.0;
    bool factorRose = false;  // during this turn
    RequestPlan plan;
    bool offerSent = false;
};

static int defTokens(const Sim &s, bool offer) {
    if (s.tools.isEmpty()) return 0;
    return (s.openai || offer) ? estimateJsonTokens(s.tools) : 0;
}

static RequestPlan fit(Sim &s, bool &offer, bool mayForce) {
    s.msgs = wireShapedMessages(s.msgs, s.openai);
    RequestPlan p = planRequest(s.msgs, s.cur, s.window, defTokens(s, true), defTokens(s, false),
                                offer && !s.tools.isEmpty(), mayForce, s.factor);
    if (!p.refused) offer = p.offerTools;
    s.plan = p;
    s.offerSent = offer;
    return p;
}

static void violation(const std::string &inv, const QString &what) {
    if (g_violations[inv]++ < 3)
        std::printf("  [VIOLATION %s] %s | %s\n", inv.c_str(), qPrintable(what),
                    qPrintable(g_shape.left(200)));
}

// What a tool round needs at the least: the system prompt, the user's
// message, the notes after it, the newest round's first call (and its text) with
// one result at its floor, a "not shown" line for each other result and the
// note's sentence, with the tool definitions and `want` for the reply.
static int floorNeedOf(const QJsonArray &m, int cur, double factor, int defs, int want) {
    auto role = [&](int i) { return m.at(i).toObject().value("role").toString(); };
    int fixed = essentialTokens(m, cur);
    int a = -1;
    for (int i = cur + 1; i < m.size(); ++i) {
        if (role(i) == "system") fixed += messageTokens(m.at(i).toObject());
        if (role(i) == "assistant" && m.at(i).toObject().contains("tool_calls")) a = i;
    }
    bool hasResult = false;
    if (a >= 0) {
        QJsonObject am = m.at(a).toObject();
        const QJsonArray calls = am.value("tool_calls").toArray();
        am["tool_calls"] = QJsonArray{calls.first()};
        // Its text (sent with the calls) is kept; only summary lines of
        // earlier steps in it can go.
        QStringList kept;
        for (const QString &l : am.value("content").toString().split('\n'))
            if (!l.startsWith(summaryPrefix())) kept << l;
        am["content"] = kept.join('\n');
        fixed += messageTokens(am);
        int results = 0;
        for (int i = a + 1; i < m.size() && role(i) != "assistant"; ++i) {
            if (role(i) != "tool") continue;
            hasResult = true;
            if (results > 0 && results < calls.size()) {
                const QJsonObject fn = calls.at(results).toObject().value("function").toObject();
                const QJsonValue av = fn.value("arguments");
                const QJsonObject args = av.isObject() ? av.toObject()
                                                       : QJsonDocument::fromJson(av.toString().toUtf8()).object();
                fixed += estimateTokens(summaryLine(fn.value("name").toString(), args, notShownNote())) + 1;
            }
            ++results;
        }
        if (results > 1) fixed += estimateTokens(notShownSentence(results, results, false)) + 2 + 8;
    }
    if (hasResult) fixed += kMinToolResultTokens + 24;
    return int(std::ceil(factor * (fixed + defs))) + want;
}

static void checkAll(const Sim &s, const QJsonObject &sysOrig, const QJsonObject &userOrig) {
    const QJsonArray &m = s.msgs;
    auto role = [&](int i) { return m.at(i).toObject().value("role").toString(); };
    for (int i = 0; i < m.size(); ++i) {
        const QJsonObject o = m.at(i).toObject();
        if (role(i) == "tool") {
            int j = i - 1;
            while (j >= 0 && role(j) == "tool") --j;
            if (j < 0 || role(j) != "assistant" || !m.at(j).toObject().contains("tool_calls"))
                violation("1-protocol", QStringLiteral("orphan tool message at %1").arg(i));
        }
        if (role(i) == "assistant" && o.contains("tool_calls")) {
            const QJsonArray calls = o.value("tool_calls").toArray();
            if (calls.isEmpty()) violation("1-protocol", QStringLiteral("empty tool_calls at %1").arg(i));
            QSet<QString> ids;
            for (const auto &c : calls) {
                ids.insert(c.toObject().value("id").toString());
                const QJsonValue a = c.toObject().value("function").toObject().value("arguments");
                if (s.openai) {
                    QJsonParseError pe{};
                    const QJsonDocument d = QJsonDocument::fromJson(a.toString().toUtf8(), &pe);
                    if (!a.isString() || pe.error != QJsonParseError::NoError || !d.isObject())
                        violation("2-argshape", QStringLiteral("OpenAI arguments not an object string at %1").arg(i));
                } else if (!a.isObject()) {
                    violation("2-argshape", QStringLiteral("Ollama arguments not an object at %1").arg(i));
                }
            }
            int k = 0;
            QSet<QString> seen;
            while (i + 1 + k < m.size() && role(i + 1 + k) == "tool") {
                const QJsonObject t = m.at(i + 1 + k).toObject();
                if (s.openai) {
                    const QString id = t.value("tool_call_id").toString();
                    if (!ids.contains(id) || seen.contains(id))
                        violation("1-protocol", QStringLiteral("tool_call_id not matched once at %1").arg(i + 1 + k));
                    seen.insert(id);
                } else if (k < calls.size()) {
                    const QString want = calls.at(k).toObject().value("function").toObject().value("name").toString();
                    if (t.value("tool_name").toString() != want)
                        violation("1-protocol", QStringLiteral("tool_name does not match its call at %1").arg(i + 1 + k));
                }
                ++k;
            }
            if (k != calls.size())
                violation("1-protocol", QStringLiteral("%1 calls but %2 results at %3").arg(calls.size()).arg(k).arg(i));
        }
    }
    for (int i = 1; i < m.size(); ++i)
        if (role(i) == "assistant" && role(i - 1) == "assistant")
            violation("3-structure", QStringLiteral("two assistant messages in a row at %1").arg(i));
    for (int i = 0; i < m.size(); ++i) {
        const QJsonObject o = m.at(i).toObject();
        if (role(i) == "assistant" && !o.contains("tool_calls") && o.value("content").toString().isEmpty())
            violation("3-structure", QStringLiteral("empty assistant message at %1").arg(i));
    }
    for (int i = 0; i < m.size(); ++i) {
        if (role(i) == "system") continue;
        if (role(i) != "user") violation("3-structure", QStringLiteral("first message is %1").arg(role(i)));
        break;
    }
    if (s.cur < 0 || s.cur >= m.size() || m.at(s.cur).toObject() != userOrig)
        violation("3-structure", "the current user message changed");
    if (m.isEmpty() || m.at(0).toObject() != sysOrig) violation("3-structure", "the system prompt changed");

    const int est = estimateMessagesTokens(m);
    if (est != s.plan.report.after) violation("4-overflow", "the report's size is not the estimate");
    const int sent = int(std::ceil(s.factor * (est + s.plan.toolTokens)));
    if (sent + s.plan.replyTokens > s.window)
        violation("4-overflow", QStringLiteral("%1 + reply %2 > window %3").arg(sent).arg(s.plan.replyTokens).arg(s.window));
    if (s.offerSent) {
        const int want = qMin(replyReserve(s.window), kToolRoundReply);
        const int free = s.window - sent;
        if (free < want)
            violation("5-toolroom", QStringLiteral("tool round leaves %1 < %2 (window %3)")
                                        .arg(free).arg(want).arg(s.window));
    }
    for (int i = 0; i < m.size(); ++i) {
        const QJsonObject o = m.at(i).toObject();
        const QString c = o.value("content").isString() ? o.value("content").toString() : QString();
        if (c.startsWith(summaryPrefix()) && role(i) != "assistant")
            violation("8-summary", QStringLiteral("summary line on a %1 message").arg(role(i)));
        if (c.contains("_omitted") && role(i) == "tool" && !isElided(o))
            violation("8-summary", "_omitted in a result that is not a placeholder");
    }
}

static void idempotent(const Sim &s) {
    QJsonArray m2 = s.msgs;
    int cur2 = s.cur;
    const RequestPlan &p = s.plan;
    fitMessages(m2, cur2, p.budget, p.hard, !p.offerTools, p.room, p.keep);
    if (m2 != s.msgs || cur2 != s.cur) violation("6-idempotent", "a second fit changes the request");
}

struct Call { QString id, name; QJsonObject args; QString content; };

static Call genCall(bool openai, int &seq, bool writes) {
    Call c;
    c.id = openai ? QStringLiteral("call_%1").arg(next64() % 100000000) : QStringLiteral("call_n%1").arg(++seq);
    const int k = rnd(0, writes ? 9 : 5);
    const QString path = QStringLiteral("src/%1_%2.cpp").arg(QString::fromUtf8(kWords[rnd(0, 20)])).arg(rnd(0, 99));
    if (k <= 2) {
        c.name = "read_file";
        c.args = QJsonObject{{"path", path}};
        const QString body = text(sizePick());
        const int lines = body.count('\n') + 1;
        c.content = compact(QJsonObject{{"ok", true}, {"result", QJsonObject{{"path", path}, {"content", body},
                        {"lines_emitted", lines}, {"total_lines", lines + rnd(0, 200)}, {"truncated", false}, {"offset", 1}}}});
    } else if (k == 3) {
        c.name = "query_sql";
        c.args = QJsonObject{{"connection_name", "db"},
                             {"sql", chance(0.2) ? QStringLiteral("SELECT ") + text(rnd(600, 3000)) : QStringLiteral("SELECT * FROM t LIMIT 50")}};
        QJsonArray rows;
        const int nr = rnd(0, 300);
        for (int i = 0; i < nr; ++i) rows.append(QJsonArray{i, text(rnd(5, 60)), double(rnd(0, 100000)) / 7.0});
        c.content = compact(QJsonObject{{"ok", true}, {"result", QJsonObject{{"columns", QJsonArray{"id", "name", "v"}},
                        {"rows", rows}, {"rows_returned", nr}, {"truncated", false}}}});
    } else if (k == 4) {
        c.name = "search";
        c.args = QJsonObject{{"pattern", QString::fromUtf8(kWords[rnd(0, 30)])}};
        c.content = compact(QJsonObject{{"ok", true}, {"result", QJsonObject{{"matches", text(sizePick())}}}});
    } else if (k == 5) {
        c.name = "list_dir";
        c.args = QJsonObject{{"path", "."}};
        c.content = chance(0.5) ? QStringLiteral("{\"ok\":true}")
                                : compact(QJsonObject{{"ok", true}, {"result", QJsonObject{{"entries", text(rnd(10, 3000))}}}});
    } else if (k <= 8) {
        c.name = "write_file";
        c.args = QJsonObject{{"path", path}, {"content", text(rnd(0, 20000))}};
        const int outcome = rnd(0, 5);
        if (outcome == 0)
            c.content = QStringLiteral("{\"ok\":false,\"error_kind\":\"user_rejected\",\"message\":\"The user rejected this write.\"}");
        else if (outcome == 1)
            c.content = QStringLiteral("{\"ok\":false,\"error_kind\":\"user_cancelled\",\"message\":\"Cancelled. It was NOT executed.\"}");
        else
            c.content = compact(QJsonObject{{"ok", true}, {"result", QJsonObject{{"path", path}, {"bytes_written", rnd(0, 20000)}}}});
    } else {
        c.name = "apply_diff";
        c.args = QJsonObject{{"path", path}, {"diff", text(rnd(100, 6000))}};
        c.content = compact(QJsonObject{{"ok", true}, {"result", QJsonObject{{"path", path}, {"hunks_applied", rnd(1, 5)}}}});
    }
    return c;
}

static QJsonObject userMsg(bool openai, const QString &t, int images) {
    QJsonObject u{{"role", "user"}};
    if (images == 0) {
        u["content"] = t;
        return u;
    }
    if (!openai) {
        u["content"] = t;
        QJsonArray im;
        for (int i = 0; i < images; ++i) im.append(fakeB64(rnd(2000, 30000)));
        u["images"] = im;
    } else {
        QJsonArray parts{QJsonObject{{"type", "text"}, {"text", t}}};
        for (int i = 0; i < images; ++i)
            parts.append(QJsonObject{{"type", "image_url"},
                                     {"image_url", QJsonObject{{"url", "data:image/jpeg;base64," + fakeB64(rnd(2000, 30000))}}}});
        u["content"] = parts;
    }
    return u;
}

static const int kWindows[] = {2048, 3072, 4096, 6144, 8192, 12288, 16384, 32768, 65536, 131072};
static int g_fits = 0, g_refused = 0, g_forced = 0, g_refusedMid = 0, g_sentAfterRise = 0;
static std::map<int, int> g_minToolRoom;
// Final (tool-less) rounds of a turn: the smallest reply room, and how often
// it was below the full reserve.
static std::map<int, int> g_minFinalRoom, g_finalBelowReserve;

static void appendRound(Sim &s, const QVector<Call> &calls, const QString &prior, const QString &note) {
    QJsonObject a{{"role", "assistant"}, {"content", prior}};
    QJsonArray tc;
    for (const Call &c : calls)
        tc.append(QJsonObject{{"id", c.id}, {"type", "function"},
                              {"function", QJsonObject{{"name", c.name}, {"arguments", c.args}}}});
    a["tool_calls"] = tc;
    s.msgs.append(a);
    const int cap = toolResultTokenCap(s.window);
    for (const Call &c : calls) {
        QJsonObject t{{"role", "tool"}, {"content", shrinkToolResult(c.content, cap)}};
        if (!s.openai) t["tool_name"] = c.name;
        else { t["tool_call_id"] = c.id; t["name"] = c.name; }
        s.msgs.append(t);
    }
    if (!note.isEmpty()) s.msgs.append(QJsonObject{{"role", "system"}, {"content", note}});
}

static int shownChars(const QString &content);
static void doFit(Sim &s, bool &offer, bool mayForce, const QJsonObject &sys, const QJsonObject &user) {
    const QJsonArray before = wireShapedMessages(s.msgs, s.openai);
    const int beforeCur = s.cur;
    const RequestPlan p = fit(s, offer, mayForce);
    ++g_fits;
    if (p.refused) {
        ++g_refused;
        if (mayForce) {
            ++g_refusedMid;
            if (!s.factorRose)
                violation("10-factor", "a continuation refused though the factor did not rise");
        }
        return;
    }
    if (mayForce && s.factorRose) ++g_sentAfterRise;
    // 11: the newest batch's results that are shown, against what they were
    // (the kept ones are the first of the batch, in order).
    if (s.offerSent && mayForce) {
        auto newest = [](const QJsonArray &m, int cur) {
            QVector<QJsonObject> out;
            int a = -1;
            for (int i = cur + 1; i < m.size(); ++i) {
                const QJsonObject o = m.at(i).toObject();
                if (o.value("role") == "assistant" && o.contains("tool_calls")) a = i;
            }
            for (int i = a + 1; a >= 0 && i < m.size(); ++i) {
                const QJsonObject o = m.at(i).toObject();
                if (o.value("role") == "assistant") break;
                if (o.value("role") == "tool") out.append(o);
            }
            return out;
        };
        const QVector<QJsonObject> was = newest(before, beforeCur), now = newest(s.msgs, s.cur);
        for (int j = 0; j < now.size() && j < was.size(); ++j) {
            if (isElided(now[j])) continue;
            const QString c = was[j].value("content").toString();
            const int wrapper = messageTokens(was[j]) - resultTokens(c);
            const int atFloor = shownChars(shrinkToolResult(c, qMax(1, kMinToolResultTokens - wrapper)));
            const int shown = shownChars(now[j].value("content").toString());
            if (shown < atFloor)
                violation("11-floor", QStringLiteral("a shown result of the newest batch shows %1 characters, "
                                                     "less than its floor's %2")
                                          .arg(shown).arg(atFloor));
        }
    }
    if (p.forced) {
        ++g_forced;
        // A round becomes the final one only when not even one result at
        // its floor leaves the reply its room (otherwise results are left
        // out instead, step f).
        const int want = qMin(replyReserve(s.window), kToolRoundReply);
        const int need = floorNeedOf(before, beforeCur, s.factor, defTokens(s, true), want);
        if (need <= s.window)
            violation("9-forced", QStringLiteral("forced to the final round, yet one result at its floor "
                                                 "fits with the reply (need %1 <= window %2)")
                                      .arg(need).arg(s.window));
    }
    checkAll(s, sys, user);
    idempotent(s);
    if (s.offerSent && mayForce) {
        const int free = s.window - int(std::ceil(s.factor * (estimateMessagesTokens(s.msgs) + p.toolTokens)));
        auto it = g_minToolRoom.find(s.window);
        if (it == g_minToolRoom.end() || free < it->second) g_minToolRoom[s.window] = free;
    }
    if (!s.offerSent && mayForce && !p.refused) {
        const int free = s.window - int(std::ceil(s.factor * (estimateMessagesTokens(s.msgs) + p.toolTokens)));
        auto it = g_minFinalRoom.find(s.window);
        if (it == g_minFinalRoom.end() || free < it->second) g_minFinalRoom[s.window] = free;
        if (free < replyReserve(s.window)) ++g_finalBelowReserve[s.window];
    }
    if (s.offerSent && !mayForce) {
        // The first request of a turn is sent with tools only when it leaves
        // the tool round's reply room; otherwise it is refused.
        const int want = qMin(replyReserve(s.window), kToolRoundReply);
        const int free = s.window - int(std::ceil(s.factor * (estimateMessagesTokens(s.msgs) + p.toolTokens)));
        if (free < want)
            violation("5-toolroom", QStringLiteral("first request leaves %1 < %2 (window %3)")
                                        .arg(free).arg(want).arg(s.window));
    }
}

static void buildPrefix(Sim &s, QJsonObject &sys, QJsonObject &user, int nPrior, int userBytes, int userImgs) {
    s.msgs = QJsonArray();
    sys = QJsonObject{{"role", "system"}, {"content", text(rnd(2000, 9000))}};
    s.msgs.append(sys);
    for (int p = 0; p < nPrior; ++p) {
        s.msgs.append(userMsg(s.openai, text(sizePick() / 3 + 1), chance(0.1) ? rnd(1, 2) : 0));
        s.msgs.append(QJsonObject{{"role", "assistant"}, {"content", text(rnd(1, 8000))}});
    }
    user = userMsg(s.openai, text(userBytes), userImgs);
    s.msgs.append(user);
    s.cur = s.msgs.size() - 1;
}

static void runTurn(quint64 sd) {
    seed(sd);
    Sim s;
    s.openai = chance(0.5);
    s.window = kWindows[rnd(0, 9)];
    s.factor = chance(0.3) ? 1.0 + double(rnd(0, 100)) / 100.0 : 1.0;
    const int tmode = rnd(0, 3);
    s.tools = tmode == 0 ? QJsonArray() : (tmode == 1 ? g_toolsRead : g_toolsFull);
    QJsonObject sys, user;
    const int nPrior = rnd(0, 6);
    const int ub = chance(0.15) ? rnd(4000, 40000) : rnd(5, 1500);
    const int uimg = chance(0.1) ? rnd(1, 3) : 0;
    buildPrefix(s, sys, user, nPrior, ub, uimg);
    const int rounds = s.tools.isEmpty() ? 0 : rnd(0, 25);
    g_shape = QStringLiteral("turn seed=%1 %2 window=%3 factor=%4 tools=%5 prior=%6 user=%7B rounds=%8")
                  .arg(sd).arg(s.openai ? "openai" : "ollama").arg(s.window).arg(s.factor).arg(tmode)
                  .arg(nPrior).arg(ub).arg(rounds);
    bool offer = !s.tools.isEmpty();
    doFit(s, offer, false, sys, user);
    if (s.plan.refused) return;
    int seq = 0;
    for (int r = 0; r < rounds; ++r) {
        if (!offer) break;
        const int n = chance(0.6) ? rnd(1, 3) : rnd(1, 25);
        QVector<Call> calls;
        for (int i = 0; i < n; ++i) calls.append(genCall(s.openai, seq, tmode >= 2));
        const QString note = chance(0.1) ? QStringLiteral("You called the same tool twice and it failed both times.") : QString();
        appendRound(s, calls, chance(0.4) ? text(rnd(1, 400)) : QString(), note);
        offer = !chance(0.08);
        // The server reported more than was estimated: the factor rises
        // during the turn (never down).
        if (chance(0.15)) {
            s.factor = qMin(kFactorMax, s.factor + double(rnd(5, 60)) / 100.0);
            s.factorRose = true;
        }
        doFit(s, offer, true, sys, user);
        if (s.plan.refused) break;  // the turn ends; the user was told
    }
}

static int g_monoPairs = 0;
// How much of what the tool returned a result still shows: its first part
// when cut by the host (the host's note around it is not what was kept).
static int shownChars(const QString &content) {
    const QJsonObject root = QJsonDocument::fromJson(content.toUtf8()).object();
    if (root.value("truncated_by_host").toBool()) return root.value("partial").toString().size();
    // A file read, whole or cut to whole lines: the lines it shows.
    const QJsonObject res = root.value("result").toObject();
    if (res.contains("lines_emitted") && res.value("content").isString())
        return res.value("content").toString().remove(lineCutMarker()).size();
    return content.size();
}
static bool g_dump = false;
static void runMono(quint64 sd) {
    seed(sd ^ 0x9e3779b97f4a7c15ULL);
    Sim base;
    base.openai = chance(0.5);
    const int tmode = rnd(1, 3);
    base.tools = tmode == 1 ? g_toolsRead : g_toolsFull;
    base.window = 131072;
    QJsonObject sys, user;
    const int nPrior = rnd(0, 6);
    buildPrefix(base, sys, user, nPrior, chance(0.15) ? rnd(3000, 20000) : rnd(5, 800), chance(0.1) ? 1 : 0);
    const int rounds = rnd(1, 12);
    int seq = 0;
    for (int r = 0; r < rounds; ++r) {
        const int n = chance(0.6) ? rnd(1, 3) : rnd(1, 25);
        QVector<Call> calls;
        for (int i = 0; i < n; ++i) calls.append(genCall(base.openai, seq, tmode >= 2));
        appendRound(base, calls, chance(0.4) ? text(rnd(1, 300)) : QString(), QString());
    }
    const bool offerIn = chance(0.7);
    struct M { bool ok, forced; int tools, nonElided, hist, chars; };
    QVector<M> ms;
    for (int w : kWindows) {
        Sim s = base;
        s.window = w;
        bool offer = offerIn;
        const RequestPlan p = fit(s, offer, true);
        M m{!p.refused, p.forced, 0, 0, s.cur, 0};
        for (const auto &v : s.msgs) {
            const QJsonObject o = v.toObject();
            if (o.value("role") == "tool") {
                ++m.tools;
                if (!isElided(o)) {
                    ++m.nonElided;
                    m.chars += shownChars(o.value("content").toString());
                }
            }
        }
        ms.append(m);
        if (g_dump) {
            std::printf("w=%d ok=%d forced=%d tools=%d results=%d hist=%d chars=%d | elided=%d dropped=%d "
                        "collapsed=%d shrunk=%d notShown=%d argsOmitted=%d after=%d budget=%d room=%d hard=%d\n",
                        w, m.ok, m.forced, m.tools, m.nonElided, m.hist, m.chars, p.report.elided,
                        p.report.dropped, p.report.collapsed, p.report.shrunk, p.report.notShown,
                        p.report.argsOmitted, p.report.after, p.budget, p.room, p.hard);
            for (const auto &v : s.msgs) {
                const QJsonObject o = v.toObject();
                const QString c = o.value("content").isString() ? o.value("content").toString() : QStringLiteral("[parts]");
                std::printf("   %-9s %6d calls=%d %s\n", qPrintable(o.value("role").toString()), messageTokens(o),
                            int(o.value("tool_calls").toArray().size()), qPrintable(QString(c.left(90)).replace('\n', '|')));
            }
        }
    }
    for (int i = 0; i + 1 < ms.size(); ++i) {
        const M &a = ms[i], &b = ms[i + 1];
        if (!a.ok || !b.ok) continue;
        ++g_monoPairs;
        QString what;
        if (b.forced && !a.forced) what = "the larger window became the final round, the smaller not";
        else if (a.forced == b.forced) {
            if (b.tools < a.tools) what = QStringLiteral("tool messages %1 -> %2").arg(a.tools).arg(b.tools);
            else if (b.nonElided < a.nonElided) what = QStringLiteral("results %1 -> %2").arg(a.nonElided).arg(b.nonElided);
            else if (b.hist < a.hist) what = QStringLiteral("history messages %1 -> %2").arg(a.hist).arg(b.hist);
            // The text kept is compared when the same results are shown: more
            // results, each cut shorter, is not less (each carries its own
            // wrapper, so the total text can be smaller).
            else if (b.nonElided == a.nonElided && b.tools == a.tools && b.chars < a.chars)
                what = QStringLiteral("result text %1 -> %2").arg(a.chars).arg(b.chars);
        }
        if (!what.isEmpty())
            violation("7-monotonic", QStringLiteral("mono seed=%1 windows %2 -> %3: %4")
                                         .arg(sd).arg(kWindows[i]).arg(kWindows[i + 1]).arg(what));
    }
}

int main(int argc, char **argv) {
    QCoreApplication app(argc, argv);
    seed(7);
    // About the size of the app's own definitions (read-only tools and all).
    g_toolsRead = toolDefs(12, 330);
    g_toolsFull = toolDefs(15, 380);
    std::printf("tool definitions: read %d tokens, full %d tokens\n", estimateJsonTokens(g_toolsRead),
                estimateJsonTokens(g_toolsFull));
    const int turns = argc > 1 ? std::atoi(argv[1]) : 400;
    const int monos = argc > 2 ? std::atoi(argv[2]) : 150;

    if (qEnvironmentVariableIsSet("FUZZ_MONO_SEED")) {  // look at one case
        g_dump = true;
        runMono(qEnvironmentVariable("FUZZ_MONO_SEED").toULongLong());
        return 0;
    }
    // The counterexample of the review first.
    runMono(2617);
    for (int i = 0; i < monos; ++i) runMono(quint64(10000 + i));
    for (int i = 0; i < turns; ++i) runTurn(quint64(1 + i));

    std::printf("fits %d, refused %d (mid-turn %d), final rounds forced %d, sent after a rise %d, "
                "monotonic pairs %d\n", g_fits, g_refused, g_refusedMid, g_forced, g_sentAfterRise, g_monoPairs);
    for (const auto &kv : g_minToolRoom)
        std::printf("  smallest reply room in a tool round, window %6d: %d\n", kv.first, kv.second);
    for (const auto &kv : g_minFinalRoom)
        std::printf("  final round, window %6d: smallest reply room %d (reserve %d), below it %d times\n",
                    kv.first, kv.second, replyReserve(kv.first), g_finalBelowReserve[kv.first]);
    const char *inv[] = {"1-protocol", "2-argshape", "3-structure", "4-overflow", "5-toolroom",
                         "6-idempotent", "7-monotonic", "8-summary", "9-forced", "10-factor",
                         "11-floor"};
    for (const char *k : inv)
        check(QStringLiteral("%1: %2 violations").arg(k).arg(g_violations[k]), g_violations[k] == 0);
    check(QStringLiteral("vacuity: tool rounds were fitted (%1 fits)").arg(g_fits), g_fits > 1000);
    check(QStringLiteral("vacuity: monotonic pairs compared (%1)").arg(g_monoPairs), g_monoPairs > 500);
    check(QStringLiteral("vacuity: continuations sent after the factor rose (%1)").arg(g_sentAfterRise),
          g_sentAfterRise > 50);
    check(QStringLiteral("vacuity: continuations refused after the factor rose (%1)").arg(g_refusedMid),
          g_refusedMid > 0);
    std::printf("=== Summary: %d passed, %d failed ===\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
