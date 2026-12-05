// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_ai_agent_loop — the AI panel's agent loop driven end to end against a
// local mock Ollama server (QTcpServer on 127.0.0.1; no real model, no cloud).
//
//   D. Context budget. num_ctx comes from /api/show, bounded by the user's
//      cap; large tool results are capped and the oldest are elided so each
//      request fits; Ollama done_reason "length" and a prompt that filled
//      num_ctx surface a visible notice.
//
//   C. Every turn ends. A model that calls a tool forever must end the turn
//      within the per-turn call budget and round cap, with exactly ONE final
//      request that carries no tools, whose text answer ends the turn.
//
// The real AIPanel::sendPrompt / handleToolCall / flushPendingToolResults and
// the real OllamaClient run; only the server is fake. Offscreen, isolated
// HOME / XDG / APPDATA, no QMessageBox.

#include "agent_repeat_guard.h"
#include "ai_context_budget.h"
#include "aipanel.h"
#include "config.h"
#include "ollama.h"

#include <QAbstractButton>
#include <QApplication>
#include <QComboBox>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFrame>
#include <QLabel>
#include <QSpinBox>
#include <QHostAddress>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPlainTextEdit>
#include <QPointer>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QVector>

#include <cstdio>
#include <functional>

static int g_pass = 0, g_fail = 0;
static void check(const QString &label, bool ok) {
    if (ok) { ++g_pass; std::printf("  [PASS] %s\n", qPrintable(label)); }
    else    { ++g_fail; std::printf("  [FAIL] %s\n", qPrintable(label)); }
}

class AIPanelTestAccess {
public:
    static void setWorkspace(AIPanel *p, const QString &dir) { p->m_workspaceRoot = dir; }
    static OllamaClient *client(AIPanel *p) { return p->m_ollama; }
    static void prepareModel(AIPanel *p, const QString &model) {
        p->m_modelCombo->clear();
        p->m_modelCombo->addItem(model);
        p->m_modelCombo->setCurrentIndex(0);
        p->m_modelCombo->setEnabled(true);
        p->m_ollamaModelCaps.insert(model, QStringList{QStringLiteral("tools"),
                                                       QStringLiteral("completion")});
    }
    static void setCodingAsk(AIPanel *p) {
        if (p->m_codingMode) p->m_codingMode->setChecked(true);
        p->chatModeSelectorChanged(static_cast<int>(AIPanel::ChatModeSegment::Chat));
    }
    static void setData(AIPanel *p) {
        if (p->m_dataMode) p->m_dataMode->setChecked(true);
    }
    static void send(AIPanel *p, const QString &text) {
        p->m_customInput->setPlainText(text);
        p->sendPrompt(QStringLiteral("custom"));
    }
    static bool capsHaveTools(AIPanel *p, const QString &model) {
        return p->m_ollamaModelCaps.value(model).contains(QStringLiteral("tools"));
    }
    static bool bubbleOpen(AIPanel *p) { return p->m_inAssistantBubble; }
    static bool turnRunning(AIPanel *p) {
        return p->m_inAssistantBubble || p->m_toolsActiveThisTurn;
    }
    static int toolCallsTotal(AIPanel *p) { return p->m_toolCallsTotal; }
    static QString lastAssistantText(AIPanel *p) {
        const QVector<AIPanel::ChatMessage> &msgs = p->activeMessages();
        for (int i = msgs.size() - 1; i >= 0; --i)
            if (msgs[i].role == AIPanel::ChatMessage::Assistant) return msgs[i].text;
        return QString();
    }
    static QStringList turnActions(AIPanel *p) { return p->m_turnToolActions; }
    static bool truncatedActive(AIPanel *p) { return p->m_truncatedActive; }
    static QString truncatedReason(AIPanel *p) { return p->m_truncatedReason; }
    static QWidget *contextCapSection(AIPanel *p, QWidget *parent) {
        return p->buildContextCapSection(parent);
    }
};

// ── Mock Ollama ─────────────────────────────────────────────────────────
// One HTTP/1.1 request per connection (Connection: close). /api/tags and
// /api/show answer the model probes; /api/chat calls `chatHandler`.
class MockOllama : public QObject {
public:
    struct Request {
        QString path;
        QJsonObject body;
    };
    std::function<QByteArray(const QJsonObject &)> chatHandler;   // Ollama /api/chat
    std::function<QByteArray(const QJsonObject &)> openAiHandler; // /v1/chat/completions
    // Every mock model reports the tools capability, so a late /api/show
    // can never take tools away from the turn under test.
    QJsonObject showReply{{"capabilities", QJsonArray{"completion", "tools"}}};
    QByteArray modelsReply = R"({"object":"list","data":[{"id":"mock-model"}]})";
    QVector<Request> requests;
    int count(const QString &path) const {
        int n = 0;
        for (const Request &r : requests) n += (r.path == path);
        return n;
    }

    bool start() {
        connect(&m_server, &QTcpServer::newConnection, this, [this]() {
            while (QTcpSocket *s = m_server.nextPendingConnection()) {
                auto *buf = new QByteArray;
                connect(s, &QTcpSocket::readyRead, this, [this, s, buf]() {
                    buf->append(s->readAll());
                    const int headerEnd = buf->indexOf("\r\n\r\n");
                    if (headerEnd < 0) return;
                    const QByteArray head = buf->left(headerEnd);
                    int contentLength = 0;
                    for (const QByteArray &line : head.split('\n')) {
                        const QByteArray l = line.trimmed();
                        if (l.toLower().startsWith("content-length:"))
                            contentLength = l.mid(15).trimmed().toInt();
                    }
                    if (buf->size() < headerEnd + 4 + contentLength) return;
                    const QByteArray body = buf->mid(headerEnd + 4, contentLength);
                    const QList<QByteArray> first = head.left(head.indexOf('\r')).split(' ');
                    const QString path = QString::fromLatin1(first.value(1));
                    Request r;
                    r.path = path;
                    r.body = QJsonDocument::fromJson(body).object();
                    requests.append(r);
                    QByteArray payload;
                    QByteArray type = "application/json";
                    if (path == QLatin1String("/api/tags")) {
                        payload = R"({"models":[{"name":"mock-model"}]})";
                    } else if (path == QLatin1String("/api/show")) {
                        payload = QJsonDocument(showReply).toJson(QJsonDocument::Compact);
                    } else if (path == QLatin1String("/api/chat") && chatHandler) {
                        payload = chatHandler(r.body);
                        type = "application/x-ndjson";
                    } else if (path == QLatin1String("/v1/models")) {
                        payload = modelsReply;
                    } else if (path == QLatin1String("/v1/chat/completions") && openAiHandler) {
                        payload = openAiHandler(r.body);
                        type = "text/event-stream";
                    } else {
                        payload = R"({"error":"not found"})";
                    }
                    QByteArray resp = "HTTP/1.1 200 OK\r\nContent-Type: " + type +
                                      "\r\nConnection: close\r\nContent-Length: " +
                                      QByteArray::number(payload.size()) + "\r\n\r\n" + payload;
                    buf->clear();
                    s->write(resp);
                    s->flush();
                    s->disconnectFromHost();
                });
                connect(s, &QTcpSocket::disconnected, this, [s, buf]() {
                    delete buf;
                    s->deleteLater();
                });
            }
        });
        return m_server.listen(QHostAddress::LocalHost, 0);
    }
    QString url() const { return QStringLiteral("http://127.0.0.1:%1").arg(m_server.serverPort()); }
    QVector<Request> chatRequests() const {
        QVector<Request> out;
        for (const Request &r : requests)
            if (r.path == QLatin1String("/api/chat")
                || r.path == QLatin1String("/v1/chat/completions"))
                out.append(r);
        return out;
    }

private:
    QTcpServer m_server;
};

static QByteArray ndjson(const QJsonObject &o) {
    return QJsonDocument(o).toJson(QJsonDocument::Compact) + "\n";
}

// One streamed reply: optional text, optional tool calls, then the done frame.
static QByteArray chatReply(const QString &text, const QJsonArray &toolCalls,
                            const QJsonObject &doneExtra = QJsonObject()) {
    QByteArray out;
    QJsonObject msg{{"role", "assistant"}, {"content", text}};
    if (!toolCalls.isEmpty()) msg["tool_calls"] = toolCalls;
    out += ndjson(QJsonObject{{"message", msg}, {"done", false}});
    QJsonObject done{{"message", QJsonObject{{"role", "assistant"}, {"content", ""}}},
                     {"done", true},
                     {"done_reason", "stop"},
                     {"prompt_eval_count", 120},
                     {"eval_count", 8}};
    for (auto it = doneExtra.begin(); it != doneExtra.end(); ++it) done[it.key()] = it.value();
    out += ndjson(done);
    return out;
}

static QJsonObject toolCall(const QString &name, const QJsonObject &args) {
    return QJsonObject{{"function", QJsonObject{{"name", name}, {"arguments", args}}}};
}

static bool waitForTurnEnd(AIPanel *p, MockOllama &mock, int capMs = 30000) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < capMs) {
        QApplication::processEvents(QEventLoop::AllEvents, 20);
        if (!mock.chatRequests().isEmpty() && !AIPanelTestAccess::turnRunning(p)) {
            // settle: let any trailing signal land
            QElapsedTimer settle;
            settle.start();
            while (settle.elapsed() < 150) QApplication::processEvents(QEventLoop::AllEvents, 20);
            return !AIPanelTestAccess::turnRunning(p);
        }
    }
    return false;
}

static void settle(int ms) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) QApplication::processEvents(QEventLoop::AllEvents, 20);
}

// Process events until `done()` or `capMs` (bounded: slow CI gets time, a
// broken run still ends).
static bool waitUntil(const std::function<bool()> &done, int capMs = 15000) {
    QElapsedTimer t;
    t.start();
    while (!done()) {
        if (t.elapsed() > capMs) return false;
        QApplication::processEvents(QEventLoop::AllEvents, 20);
    }
    return true;
}

// Build a panel wired to the mock, in Coding mode (Ask segment) with a workspace.
// No fixed sleeps: wait until the mock has actually answered the model list
// and (Ollama) the /api/show probe has been received AND applied, so a late
// probe reply cannot change the capabilities in the middle of the test.
static AIPanel *makePanel(MockOllama &mock, const QString &ws, bool openAiCompat = false) {
    // Point the configured backend at the mock BEFORE the panel exists, so
    // even its constructor's model refresh never reaches a real server.
    Config::instance().aiBackend =
        openAiCompat ? QStringLiteral("llama.cpp") : QStringLiteral("Ollama");
    Config::instance().aiBaseUrl = mock.url();
    auto *panel = new AIPanel;
    const QString listPath = openAiCompat ? QStringLiteral("/v1/models") : QStringLiteral("/api/tags");
    if (!waitUntil([&]() { return mock.count(listPath) > 0; }))
        std::printf("  [note] model list was not requested within the wait\n");
    settle(50);  // let the list reply land
    AIPanelTestAccess::client(panel)->setBackend(openAiCompat ? OllamaClient::LlamaCpp
                                                              : OllamaClient::Ollama);
    AIPanelTestAccess::client(panel)->setBaseUrl(mock.url());
    AIPanelTestAccess::setWorkspace(panel, ws);
    const QString model = QStringLiteral("mock-model");
    if (!openAiCompat) {
        // The model switch probes /api/show (unless already cached). Wait for
        // the client to have APPLIED the reply (capabilities and window), not
        // just for the request: the signal fires after both are stored.
        QObject ctx;
        bool showDone = false;
        QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::modelCapabilitiesLoaded,
                         &ctx, [&](const QString &, const QStringList &) { showDone = true; });
        QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::modelCapabilitiesError,
                         &ctx, [&](const QString &, const QString &) { showDone = true; });
        // The model list reply may already have selected the model and its
        // probe been applied; then there is nothing to wait for.
        const bool alreadyApplied = AIPanelTestAccess::capsHaveTools(panel, model);
        AIPanelTestAccess::prepareModel(panel, model);
        if (!alreadyApplied && !waitUntil([&]() { return showDone; }, 15000))
            std::printf("  [note] /api/show reply was not applied within the wait\n");
    }
    AIPanelTestAccess::prepareModel(panel, model);  // idempotent; sets tools caps
    return panel;
}

static QJsonObject showWithWindow(int contextLength) {
    QJsonObject o{{"capabilities", QJsonArray{"completion", "tools"}}};
    if (contextLength > 0)
        o["model_info"] = QJsonObject{{"general.architecture", "llama"},
                                      {"llama.context_length", contextLength}};
    return o;
}

static int numCtxOf(const MockOllama::Request &r) {
    return r.body.value("options").toObject().value("num_ctx").toInt();
}

// ═══════════════════════════════════════════════════════════════════════
// C1 — a model that calls the same tool forever (one call per round).
// ═══════════════════════════════════════════════════════════════════════
static void testEndlessSingleCall(const QString &ws) {
    std::printf("\n=== C1: endless identical tool call ends within the round cap ===\n");
    MockOllama mock;
    check("mock server listening", mock.start());
    mock.chatHandler = [](const QJsonObject &body) -> QByteArray {
        if (body.contains(QStringLiteral("tools")))
            return chatReply(QString(), QJsonArray{toolCall("read_file",
                                                            QJsonObject{{"path", "a.txt"}})});
        return chatReply(QStringLiteral("FINAL ANSWER from gathered results"), QJsonArray());
    };
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setCodingAsk(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("Read a.txt and keep reading it, please."));
    const bool ended = waitForTurnEnd(panel, mock);
    check("the turn ended (no hang)", ended);

    const auto reqs = mock.chatRequests();
    int withTools = 0, withoutTools = 0;
    for (const auto &r : reqs) (r.body.contains("tools") ? withTools : withoutTools)++;
    check(QStringLiteral("chat requests within 1 + round cap (%1)").arg(reqs.size()),
          reqs.size() <= 1 + AgentTurnBudget::kMaxToolRounds && reqs.size() >= 2);
    check("the first request offered tools (vacuity)",
          !reqs.isEmpty() && reqs.first().body.contains("tools"));
    check(QStringLiteral("exactly one request without tools (%1)").arg(withoutTools),
          withoutTools == 1);
    check("the tool-less request is the last one",
          !reqs.isEmpty() && !reqs.last().body.contains("tools"));
    bool noteFound = false;
    if (!reqs.isEmpty()) {
        for (const QJsonValue &m : reqs.last().body.value("messages").toArray()) {
            const QJsonObject mo = m.toObject();
            if (mo.value("role").toString() == QLatin1String("system")
                && mo.value("content").toString().contains("tool budget for this turn is used up"))
                noteFound = true;
        }
    }
    check("the final request carries the 'answer now' note", noteFound);
    check("the final answer text ended the turn",
          AIPanelTestAccess::lastAssistantText(panel).contains("FINAL ANSWER"));
    bool repeatRefused = false;
    for (const auto &r : reqs)
        for (const QJsonValue &m : r.body.value("messages").toArray())
            if (m.toObject().value("role").toString() == QLatin1String("tool")
                && m.toObject().value("content").toString().contains("already returned the same output"))
                repeatRefused = true;
    check("identical successful calls were refused after the threshold", repeatRefused);
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// C2 — a model that sends several DIFFERENT calls per round forever: the
// call budget runs out first.
// ═══════════════════════════════════════════════════════════════════════
static void testEndlessManyCalls(const QString &ws) {
    std::printf("\n=== C2: many distinct calls per round end at the call budget ===\n");
    MockOllama mock;
    check("mock server listening", mock.start());
    int seq = 0;
    mock.chatHandler = [&seq](const QJsonObject &body) -> QByteArray {
        if (!body.contains(QStringLiteral("tools")))
            return chatReply(QStringLiteral("FINAL ANSWER after the budget"), QJsonArray());
        QJsonArray calls;
        for (int i = 0; i < 4; ++i)
            calls.append(toolCall("list_dir", QJsonObject{{"path", "."}, {"n", ++seq}}));
        return chatReply(QString(), calls);
    };
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setCodingAsk(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("List the directory over and over."));
    const bool ended = waitForTurnEnd(panel, mock);
    check("the turn ended (no hang)", ended);
    const auto reqs = mock.chatRequests();
    int withoutTools = 0;
    for (const auto &r : reqs) if (!r.body.contains("tools")) ++withoutTools;
    check(QStringLiteral("exactly one request without tools (%1)").arg(withoutTools),
          withoutTools == 1);
    check("the tool-less request is the last one",
          !reqs.isEmpty() && !reqs.last().body.contains("tools"));
    // 4 calls per round: 25 calls are spent in 7 rounds, well before the round cap.
    check(QStringLiteral("ended by the call budget, before the round cap (%1 requests)")
              .arg(reqs.size()),
          reqs.size() < 1 + AgentTurnBudget::kMaxToolRounds);
    int executed = 0;
    for (const QString &a : AIPanelTestAccess::turnActions(panel))
        if (!a.contains("budget")) ++executed;
    check(QStringLiteral("at most %1 tool calls executed (%2)")
              .arg(AgentTurnBudget::kMaxToolCalls).arg(executed),
          executed <= AgentTurnBudget::kMaxToolCalls);
    check("the final answer text ended the turn",
          AIPanelTestAccess::lastAssistantText(panel).contains("FINAL ANSWER"));
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// C3 — a model that ignores the missing tools list and calls a tool in the
// final round anyway: the call is not run and the turn still ends.
// ═══════════════════════════════════════════════════════════════════════
static void testToolCallInFinalRound(const QString &ws) {
    std::printf("\n=== C3: a tool call in the tool-less final round is not run ===\n");
    MockOllama mock;
    check("mock server listening", mock.start());
    int seq = 0;
    mock.chatHandler = [&seq](const QJsonObject &) -> QByteArray {
        return chatReply(QStringLiteral("partial words"),
                         QJsonArray{toolCall("list_dir", QJsonObject{{"path", "."}, {"n", ++seq}})});
    };
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setCodingAsk(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("Never stop listing."));
    const bool ended = waitForTurnEnd(panel, mock);
    check("the turn ended although the model never stops calling tools", ended);
    const auto reqs = mock.chatRequests();
    check(QStringLiteral("bounded request count (%1)").arg(reqs.size()),
          reqs.size() <= 1 + AgentTurnBudget::kMaxToolRounds);
    bool notRun = false;
    for (const QString &a : AIPanelTestAccess::turnActions(panel))
        if (a.contains("not run (tool budget used up)")) notRun = true;
    check("the final-round call was recorded as not run", notRun);
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// E1 — text streamed with a tool call is kept in the assistant turn sent
// back with the tool results (it used to be cleared before it was read).
// ═══════════════════════════════════════════════════════════════════════
static void testAssistantTextKept(const QString &ws) {
    std::printf("\n=== E1: text sent with a tool call survives into the next round ===\n");
    MockOllama mock;
    check("mock server listening", mock.start());
    mock.showReply = showWithWindow(8192);
    const QString plan = QStringLiteral("I will read a.txt first, then answer.");
    mock.chatHandler = [plan](const QJsonObject &body) -> QByteArray {
        bool hasToolResult = false;
        for (const QJsonValue &m : body.value("messages").toArray())
            if (m.toObject().value("role").toString() == "tool") hasToolResult = true;
        if (hasToolResult) return chatReply(QStringLiteral("FINAL ANSWER"), QJsonArray());
        return chatReply(plan, QJsonArray{toolCall("read_file", QJsonObject{{"path", "a.txt"}})});
    };
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setCodingAsk(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("What is in a.txt?"));
    check("the turn ended", waitForTurnEnd(panel, mock));
    const auto reqs = mock.chatRequests();
    check(QStringLiteral("two rounds (%1 requests)").arg(reqs.size()), reqs.size() == 2);
    QString assistantContent;
    bool hasCalls = false;
    if (reqs.size() >= 2) {
        for (const QJsonValue &m : reqs.at(1).body.value("messages").toArray()) {
            const QJsonObject mo = m.toObject();
            if (mo.value("role").toString() == "assistant" && mo.contains("tool_calls")) {
                hasCalls = true;
                assistantContent = mo.value("content").toString();
            }
        }
    }
    check("the round-2 request replays the tool-call turn", hasCalls);
    check(QStringLiteral("its content is the text the model sent (\"%1\")").arg(assistantContent),
          assistantContent == plan);
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// C4 — a model making steady progress, one distinct successful call per
// message, gets the whole 25-call budget before the final tool-less request
// (the round cap must never bind first).
// ═══════════════════════════════════════════════════════════════════════
static void testSteadyOneCallPerMessage(const QString &ws) {
    std::printf("\n=== C4: one successful call per message gets all 25 calls ===\n");
    for (int i = 1; i <= 30; ++i) {
        QFile f(ws + QStringLiteral("/step%1.txt").arg(i));
        f.open(QIODevice::WriteOnly);
        f.write(QByteArray("content of step ") + QByteArray::number(i) + "\n");
    }
    MockOllama mock;
    check("mock server listening", mock.start());
    int seq = 0;
    mock.chatHandler = [&seq](const QJsonObject &body) -> QByteArray {
        if (!body.contains(QStringLiteral("tools")))
            return chatReply(QStringLiteral("FINAL ANSWER after 25 reads"), QJsonArray());
        ++seq;
        return chatReply(QString(), QJsonArray{toolCall(
            "read_file", QJsonObject{{"path", QStringLiteral("step%1.txt").arg(seq)}})});
    };
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setCodingAsk(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("Read step1.txt, step2.txt, ... in order."));
    check("the turn ended", waitForTurnEnd(panel, mock, 60000));
    const auto reqs = mock.chatRequests();
    int withTools = 0;
    for (const auto &r : reqs) if (r.body.contains("tools")) ++withTools;
    check(QStringLiteral("25 requests offered tools (%1)").arg(withTools),
          withTools == AgentTurnBudget::kMaxToolCalls);
    check("then exactly one tool-less request, last",
          !reqs.isEmpty() && !reqs.last().body.contains("tools")
              && reqs.size() == withTools + 1);
    int okResults = 0, badResults = 0;
    if (!reqs.isEmpty()) {
        for (const QJsonValue &m : reqs.last().body.value("messages").toArray()) {
            const QJsonObject mo = m.toObject();
            if (mo.value("role").toString() != QLatin1String("tool")) continue;
            const QJsonObject res = QJsonDocument::fromJson(
                mo.value("content").toString().toUtf8()).object();
            (res.value("ok").toBool() ? okResults : badResults)++;
        }
    }
    check(QStringLiteral("the final request carries 25 successful results (%1 ok, %2 not)")
              .arg(okResults).arg(badResults),
          okResults == AgentTurnBudget::kMaxToolCalls && badResults == 0);
    check("the final answer ended the turn",
          AIPanelTestAccess::lastAssistantText(panel).contains("FINAL ANSWER"));
    delete panel;
}

// ── OpenAI-compatible SSE helpers ──
static QByteArray sse(const QJsonObject &o) {
    return "data: " + QJsonDocument(o).toJson(QJsonDocument::Compact) + "\n\n";
}
static QByteArray sseReply(const QString &text, const QString &toolName, const QJsonObject &args,
                           const QString &callId) {
    QByteArray out;
    if (!text.isEmpty())
        out += sse(QJsonObject{{"choices", QJsonArray{QJsonObject{
            {"index", 0}, {"delta", QJsonObject{{"role", "assistant"}, {"content", text}}}}}}});
    if (!toolName.isEmpty()) {
        QJsonObject fn{{"name", toolName},
                       {"arguments", QString::fromUtf8(QJsonDocument(args).toJson(QJsonDocument::Compact))}};
        QJsonObject tc{{"index", 0}, {"id", callId}, {"type", "function"}, {"function", fn}};
        out += sse(QJsonObject{{"choices", QJsonArray{QJsonObject{
            {"index", 0}, {"delta", QJsonObject{{"tool_calls", QJsonArray{tc}}}}}}}});
    }
    out += sse(QJsonObject{{"choices", QJsonArray{QJsonObject{
        {"index", 0}, {"delta", QJsonObject()},
        {"finish_reason", toolName.isEmpty() ? "stop" : "tool_calls"}}}}});
    out += "data: [DONE]\n\n";
    return out;
}

// ═══════════════════════════════════════════════════════════════════════
// C5 — OpenAI-compatible final round keeps the tool definitions and sends
// tool_choice "none" (gateways reject tool history without tools); a model
// that calls a tool anyway still ends the turn.
// ═══════════════════════════════════════════════════════════════════════
static void testOpenAiFinalRound(const QString &ws) {
    std::printf("\n=== C5: OpenAI-compatible final round: tools kept, tool_choice none ===\n");
    MockOllama mock;
    check("mock server listening", mock.start());
    int seq = 0;
    mock.openAiHandler = [&seq](const QJsonObject &) -> QByteArray {
        ++seq;
        // Ignores tool_choice entirely: always another distinct call.
        return sseReply(seq > 1 ? QStringLiteral("partial ") : QString(), QStringLiteral("list_dir"),
                        QJsonObject{{"path", "."}, {"n", seq}}, QStringLiteral("call_%1").arg(seq));
    };
    AIPanel *panel = makePanel(mock, ws, /*openAiCompat=*/true);
    AIPanelTestAccess::setCodingAsk(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("List the directory forever."));
    check("the turn ended although the model never stops calling tools",
          waitForTurnEnd(panel, mock, 60000));
    const auto reqs = mock.chatRequests();
    check(QStringLiteral("bounded request count (%1)").arg(reqs.size()),
          reqs.size() >= 2 && reqs.size() <= 1 + AgentTurnBudget::kMaxToolRounds);
    bool allHaveTools = true;
    int noneCount = 0;
    for (const auto &r : reqs) {
        if (r.body.value("tools").toArray().isEmpty()) allHaveTools = false;
        if (r.body.value("tool_choice").toString() == QLatin1String("none")) ++noneCount;
    }
    check("every request carries the tool definitions", allHaveTools);
    check(QStringLiteral("exactly one request has tool_choice none (%1)").arg(noneCount),
          noneCount == 1);
    check("tool_choice none is on the last request",
          !reqs.isEmpty() && reqs.last().body.value("tool_choice").toString() == "none");
    bool historyHasToolUse = false;
    if (!reqs.isEmpty())
        for (const QJsonValue &m : reqs.last().body.value("messages").toArray())
            if (m.toObject().value("role").toString() == QLatin1String("tool"))
                historyHasToolUse = true;
    check("the final request's history has tool results (why tools must stay)", historyHasToolUse);
    bool notRun = false;
    for (const QString &a : AIPanelTestAccess::turnActions(panel))
        if (a.contains("not run (tool budget used up)")) notRun = true;
    check("the call sent in the final round was not run", notRun);
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// D1 — Ollama num_ctx: today's 8192 by default (or the model's smaller
// window); the model's window (Modelfile num_ctx first) up to the user's
// Context limit when one is set.
// ═══════════════════════════════════════════════════════════════════════
static int firstNumCtx(const QString &ws, const QJsonObject &show, int userCap) {
    MockOllama mock;
    mock.start();
    mock.showReply = show;
    mock.chatHandler = [](const QJsonObject &) {
        return chatReply(QStringLiteral("ok"), QJsonArray());
    };
    Config::instance().aiContextCap = userCap;
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setCodingAsk(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("hello"));
    waitForTurnEnd(panel, mock);
    const auto reqs = mock.chatRequests();
    const int n = reqs.isEmpty() ? -1 : numCtxOf(reqs.first());
    delete panel;
    Config::instance().aiContextCap = 0;
    return n;
}

static void testWindowFromBackend(const QString &ws) {
    std::printf("\n=== D1: Ollama num_ctx keeps today's value unless the user sets a limit ===\n");
    {
        MockOllama mock;
        mock.start();
        AIPanel *panel = makePanel(mock, ws);
        QWidget host;
        QWidget *sec = AIPanelTestAccess::contextCapSection(panel, &host);
        QSpinBox *spin = sec->findChild<QSpinBox *>(QStringLiteral("aiContextCapSpin"));
        check("AI Settings has a context limit spin box", spin != nullptr);
        if (spin) {
            check("default limit is 'Default' (0)",
                  spin->value() == 0 && spin->text().contains(QStringLiteral("8192")));
            spin->setValue(32768);
            check("changing it updates the config", Config::instance().aiContextCap == 32768);
            spin->setValue(0);
        }
        delete panel;
    }
    int n = firstNumCtx(ws, showWithWindow(32768), 0);
    check(QStringLiteral("default: model reports 32768 -> today's 8192 (%1)").arg(n), n == 8192);
    n = firstNumCtx(ws, showWithWindow(4096), 0);
    check(QStringLiteral("default: model reports 4096 -> its real 4096 (%1)").arg(n), n == 4096);
    n = firstNumCtx(ws, showWithWindow(0), 0);
    check(QStringLiteral("default: nothing reported -> 8192 (%1)").arg(n), n == 8192);
    n = firstNumCtx(ws, showWithWindow(131072), 32768);
    check(QStringLiteral("limit 32768: model 131072 -> 32768 (%1)").arg(n), n == 32768);
    QJsonObject modelfile = showWithWindow(131072);
    modelfile["parameters"] = QStringLiteral("num_ctx 12288\ntemperature 0.2");
    n = firstNumCtx(ws, modelfile, 65536);
    check(QStringLiteral("limit 65536: Modelfile num_ctx 12288 wins over 131072 (%1)").arg(n),
          n == 12288);
}

static QJsonObject parseObj(const QString &s) {
    return QJsonDocument::fromJson(s.toUtf8()).object();
}

static void writeBigFiles(const QString &ws) {
    for (int i = 1; i <= 6; ++i) {
        QFile f(ws + QStringLiteral("/big%1.txt").arg(i));
        f.open(QIODevice::WriteOnly);
        for (int l = 0; l < 2000; ++l)
            f.write(QByteArray("line ") + QByteArray::number(l) + " of file " +
                    QByteArray::number(i) + " with some padding text to make it wide\n");
    }
}

static QString noticeText(AIPanel *p, const QString &objectName) {
    for (QFrame *f : p->findChildren<QFrame *>(objectName)) {
        if (!f->isVisibleTo(p)) continue;
        for (QLabel *l : f->findChildren<QLabel *>()) return l->text();
    }
    return QString();
}

// ═══════════════════════════════════════════════════════════════════════
// D2 — big tool results on Ollama with a 16384 limit: every request fits;
// read_file is cut by read_file itself (line boundary, next_offset, hint);
// old results become placeholders, the user is told, and an elided call may
// be made again without the repeat guard refusing it.
// ═══════════════════════════════════════════════════════════════════════
static void testRequestsFitWindow(const QString &ws) {
    std::printf("\n=== D2: large tool results are cut by read_file and elided to fit ===\n");
    writeBigFiles(ws);
    MockOllama mock;
    check("mock server listening", mock.start());
    mock.showReply = showWithWindow(16384);
    Config::instance().aiContextCap = 16384;
    // big1 twice (a third identical read would be refused), big2..big6,
    // then big1 again after it was elided, then the answer.
    const QStringList plan{"big1.txt", "big1.txt", "big2.txt", "big3.txt", "big4.txt",
                           "big5.txt", "big6.txt", "big1.txt"};
    int seq = 0;
    mock.chatHandler = [&seq, plan](const QJsonObject &body) -> QByteArray {
        if (!body.contains("tools") || seq >= plan.size())
            return chatReply(QStringLiteral("FINAL ANSWER"), QJsonArray());
        return chatReply(QString(), QJsonArray{toolCall(
            "read_file", QJsonObject{{"path", plan.at(seq++)}})});
    };
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setCodingAsk(panel);
    const QString question = QStringLiteral("Summarise the six big files.");
    AIPanelTestAccess::send(panel, question);
    check("the turn ended", waitForTurnEnd(panel, mock, 60000));
    const auto reqs = mock.chatRequests();
    check(QStringLiteral("all rounds ran (%1 requests)").arg(reqs.size()), reqs.size() == 9);
    bool allFit = true, sysFirst = true, userKept = true, sawElided = false;
    bool readFileShapeOk = false, anyWrapped = false;
    for (const auto &r : reqs) {
        const QJsonArray msgs = r.body.value("messages").toArray();
        const int budget = AiContextBudget::promptBudget(
            numCtxOf(r), AiContextBudget::estimateJsonTokens(r.body.value("tools").toArray()));
        if (AiContextBudget::estimateMessagesTokens(msgs) > budget) allFit = false;
        if (msgs.isEmpty() || msgs.first().toObject().value("role").toString() != "system")
            sysFirst = false;
        bool hasQ = false;
        for (const QJsonValue &v : msgs) {
            const QJsonObject m = v.toObject();
            if (m.value("role").toString() == "user" && m.value("content").toString().contains(question))
                hasQ = true;
            if (m.value("role").toString() != "tool") continue;
            if (AiContextBudget::isElided(m)) { sawElided = true; continue; }
            const QJsonObject o = parseObj(m.value("content").toString());
            if (o.contains("truncated_by_host")) anyWrapped = true;
            const QJsonObject res = o.value("result").toObject();
            const QString content = res.value("content").toString();
            const int emitted = res.value("lines_emitted").toInt();
            const int next = res.value("next_offset").toInt();
            // Lines are numbered from 1; the last kept line is next-1.
            if (o.value("ok").toBool() && res.value("truncated").toBool() && emitted > 0
                && next == res.value("offset").toInt(1) + emitted
                && res.value("hint").toString().contains(QStringLiteral("offset=%1").arg(next))
                && content.endsWith("\n")
                && content.contains(QStringLiteral("%1\t").arg(next - 1, 6))
                && !content.contains(QStringLiteral("%1\t").arg(next, 6)))
                readFileShapeOk = true;
        }
        if (!hasQ) userKept = false;
    }
    check("every request's estimate fits num_ctx minus reply and tool schemas", allFit);
    check("the system prompt is first in every request", sysFirst);
    check("the user's question is in every request", userKept);
    check("old tool results were elided to placeholders", sawElided);
    check("read_file results keep their shape: next_offset, hint, line boundary", readFileShapeOk);
    check("no read_file result was cut again by the generic cap", !anyWrapped);
    const QString notice = noticeText(panel, QStringLiteral("contextNotice"));
    check(QStringLiteral("a visible notice says context was shortened: \"%1\"").arg(notice.left(80)),
          notice.contains(QStringLiteral("Context limit")) && notice.contains(QStringLiteral("older tool result")));
    bool reReadOk = false;
    if (!reqs.isEmpty()) {
        const QJsonArray msgs = reqs.last().body.value("messages").toArray();
        const QJsonObject lastTool = msgs.isEmpty() ? QJsonObject() : [&]() {
            for (int i = msgs.size() - 1; i >= 0; --i)
                if (msgs.at(i).toObject().value("role").toString() == "tool")
                    return msgs.at(i).toObject();
            return QJsonObject();
        }();
        reReadOk = parseObj(lastTool.value("content").toString()).value("ok").toBool();
    }
    check("re-reading an elided file is allowed (repeat guard forgot it)", reReadOk);
    Config::instance().aiContextCap = 0;
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// D3 — notices: done_reason "length", a prompt that filled num_ctx (also on
// a tool round), and no stale notice under a later complete answer.
// ═══════════════════════════════════════════════════════════════════════
static AIPanel *runTurn(MockOllama &mock, const QString &ws, const QString &prompt) {
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setCodingAsk(panel);
    AIPanelTestAccess::send(panel, prompt);
    check("turn ended", waitForTurnEnd(panel, mock));
    return panel;
}

static void testDoneReasonNotices(const QString &ws) {
    std::printf("\n=== D3: done_reason and a cut prompt show the right notice ===\n");
    {
        MockOllama mock;
        mock.start();
        mock.chatHandler = [](const QJsonObject &) {
            return chatReply(QStringLiteral("a reply that was cut"), QJsonArray(),
                             QJsonObject{{"done_reason", "length"}, {"eval_count", 2048}});
        };
        AIPanel *panel = runTurn(mock, ws, QStringLiteral("Write a long essay."));
        check("done_reason length -> truncation flagged",
              AIPanelTestAccess::truncatedActive(panel) &&
                  AIPanelTestAccess::truncatedReason(panel) == "context-limit");
        const QString t = noticeText(panel, QStringLiteral("truncationNotice"));
        check(QStringLiteral("visible notice: \"%1\"").arg(t),
              t.contains("Response cut off") && t.contains("limit"));
        delete panel;
    }
    {
        MockOllama mock;
        mock.start();
        mock.chatHandler = [](const QJsonObject &body) {
            const int numCtx = body.value("options").toObject().value("num_ctx").toInt();
            return chatReply(QStringLiteral("an answer"), QJsonArray(),
                             QJsonObject{{"prompt_eval_count", numCtx}});
        };
        AIPanel *panel = runTurn(mock, ws, QStringLiteral("hello"));
        const QString t = noticeText(panel, QStringLiteral("contextNotice"));
        check(QStringLiteral("prompt filled num_ctx -> notice: \"%1\"").arg(t.left(60)),
              t.contains("Context truncated"));
        check("a cut prompt is not reported as a cut-off reply",
              !AIPanelTestAccess::truncatedActive(panel));
        delete panel;
    }
    {
        // Tool round: the FIRST reply (with a tool call) reports a prompt
        // that filled num_ctx; the next round starts inside finished().
        MockOllama mock;
        mock.start();
        int seq = 0;
        mock.chatHandler = [&seq](const QJsonObject &body) {
            const int numCtx = body.value("options").toObject().value("num_ctx").toInt();
            if (++seq == 1)
                return chatReply(QString(), QJsonArray{toolCall("list_dir", QJsonObject{{"path", "."}})},
                                 QJsonObject{{"prompt_eval_count", numCtx}});
            return chatReply(QStringLiteral("FINAL"), QJsonArray());
        };
        AIPanel *panel = runTurn(mock, ws, QStringLiteral("List the folder."));
        check("tool round: a cut prompt is still reported",
              noticeText(panel, QStringLiteral("contextNotice")).contains("Context truncated"));
        delete panel;
    }
    {
        // Tool round whose reply hit done_reason length, then a complete
        // answer: no "Response cut off" under the complete answer.
        MockOllama mock;
        mock.start();
        int seq = 0;
        mock.chatHandler = [&seq](const QJsonObject &) {
            if (++seq == 1)
                return chatReply(QString(), QJsonArray{toolCall("list_dir", QJsonObject{{"path", "."}})},
                                 QJsonObject{{"done_reason", "length"}});
            return chatReply(QStringLiteral("COMPLETE ANSWER"), QJsonArray());
        };
        AIPanel *panel = runTurn(mock, ws, QStringLiteral("List the folder."));
        check("the complete answer arrived",
              AIPanelTestAccess::lastAssistantText(panel).contains("COMPLETE ANSWER"));
        check("no stale 'Response cut off' from the earlier round",
              !AIPanelTestAccess::truncatedActive(panel)
                  && noticeText(panel, QStringLiteral("truncationNotice")).isEmpty());
        delete panel;
    }
    {
        MockOllama mock;
        mock.start();
        mock.chatHandler = [](const QJsonObject &) {
            return chatReply(QStringLiteral("a normal answer"), QJsonArray());
        };
        AIPanel *panel = runTurn(mock, ws, QStringLiteral("hello"));
        check("done_reason stop -> no notice (vacuity)",
              !AIPanelTestAccess::truncatedActive(panel)
                  && noticeText(panel, QStringLiteral("truncationNotice")).isEmpty()
                  && noticeText(panel, QStringLiteral("contextNotice")).isEmpty());
        delete panel;
    }
}

// ═══════════════════════════════════════════════════════════════════════
// D4 — OpenAI-compatible: no reported window -> nothing trimmed (as
// before); a reported window is used as is (no local cap) and trimming is
// visible.
// ═══════════════════════════════════════════════════════════════════════
static void testOpenAiWindow(const QString &ws) {
    std::printf("\n=== D4: OpenAI-compatible window: reported or untouched ===\n");
    writeBigFiles(ws);
    auto runReads = [&ws](const QByteArray &modelsReply, int *requests, bool *elided,
                          QString *notice) {
        MockOllama mock;
        mock.start();
        mock.modelsReply = modelsReply;
        int seq = 0;
        mock.openAiHandler = [&seq](const QJsonObject &) -> QByteArray {
            if (++seq > 6) return sseReply(QStringLiteral("FINAL"), QString(), QJsonObject(), QString());
            return sseReply(QString(), QStringLiteral("read_file"),
                            QJsonObject{{"path", QStringLiteral("big%1.txt").arg(seq)}},
                            QStringLiteral("call_%1").arg(seq));
        };
        Config::instance().aiContextCap = 4096;  // must NOT apply to this backend
        AIPanel *panel = makePanel(mock, ws, /*openAiCompat=*/true);
        panel->show();
        AIPanelTestAccess::setCodingAsk(panel);
        AIPanelTestAccess::send(panel, QStringLiteral("Read all six files."));
        waitForTurnEnd(panel, mock, 60000);
        const auto reqs = mock.chatRequests();
        *requests = reqs.size();
        *elided = false;
        for (const auto &r : reqs)
            for (const QJsonValue &m : r.body.value("messages").toArray())
                if (AiContextBudget::isElided(m.toObject())) *elided = true;
        *notice = noticeText(panel, QStringLiteral("contextNotice"));
        Config::instance().aiContextCap = 0;
        delete panel;
    };
    int n = 0;
    bool elided = false;
    QString notice;
    runReads(R"({"object":"list","data":[{"id":"mock-model"}]})", &n, &elided, &notice);
    check(QStringLiteral("unknown window: all rounds ran (%1)").arg(n), n == 7);
    check("unknown window: nothing elided (the local cap does not apply)", !elided);
    check("unknown window: no context notice", notice.isEmpty());
    runReads(R"({"object":"list","data":[{"id":"mock-model","context_length":12000}]})",
             &n, &elided, &notice);
    check(QStringLiteral("reported 12000: all rounds ran (%1)").arg(n), n == 7);
    check("reported 12000: old results elided to fit", elided);
    check("reported 12000: the user sees a notice", notice.contains("Context limit (12000"));
}

// ═══════════════════════════════════════════════════════════════════════
// D5 — a request that cannot fit even after trimming is not sent; the user
// is told plainly.
// ═══════════════════════════════════════════════════════════════════════
static void testCannotFit(const QString &ws) {
    std::printf("\n=== D5: a request that cannot fit is refused with a plain message ===\n");
    MockOllama mock;
    mock.start();
    mock.showReply = showWithWindow(2048);  // smaller than the tool schemas
    mock.chatHandler = [](const QJsonObject &) { return chatReply(QStringLiteral("x"), QJsonArray()); };
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setCodingAsk(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("hello"));
    settle(500);
    check("no chat request was sent", mock.chatRequests().isEmpty());
    bool told = false;
    for (QLabel *l : panel->findChildren<QLabel *>())
        if (l->text().contains(QStringLiteral("does not fit the model's context window"))) told = true;
    check("the user is told the request does not fit", told);
    check("the reply bubble is closed (no spinner left)", !AIPanelTestAccess::bubbleOpen(panel));
    delete panel;
}

int main(int argc, char *argv[]) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QTemporaryDir isoHome;
    qputenv("HOME", isoHome.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", (isoHome.path() + "/.config").toUtf8());
    qputenv("XDG_DATA_HOME", (isoHome.path() + "/.local/share").toUtf8());
    qputenv("APPDATA", (isoHome.path() + "/AppData").toUtf8());
    qputenv("USERPROFILE", isoHome.path().toUtf8());
    QApplication app(argc, argv);

    // Never reach a real backend: the client is pointed at the mock before any
    // request, and the config default would only ever be localhost.
    Config::instance().aiDataMode = false;
    Config::instance().aiBackend = QStringLiteral("Ollama");
    Config::instance().aiInteractionLogging = false;

    QTemporaryDir ws;
    {
        QFile f(ws.path() + "/a.txt");
        f.open(QIODevice::WriteOnly);
        f.write("alpha\nbeta\n");
    }

    std::printf("=== AI agent loop against a mock Ollama server ===\n");
    testEndlessSingleCall(ws.path());
    testEndlessManyCalls(ws.path());
    testToolCallInFinalRound(ws.path());
    testWindowFromBackend(ws.path());
    testRequestsFitWindow(ws.path());
    testDoneReasonNotices(ws.path());
    testAssistantTextKept(ws.path());
    testSteadyOneCallPerMessage(ws.path());
    testOpenAiFinalRound(ws.path());
    testOpenAiWindow(ws.path());
    testCannotFit(ws.path());

    std::printf("\n=== Summary: %d passed, %d failed ===\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
