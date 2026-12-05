// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_ai_agent_loop — the AI panel's agent loop driven end to end against a
// local mock Ollama server (QTcpServer on 127.0.0.1; no real model, no cloud).
//
//   C. Every turn ends. A model that calls a tool forever must end the turn
//      within the per-turn call budget and round cap, with exactly ONE final
//      request that carries no tools, whose text answer ends the turn.
//
// The real AIPanel::sendPrompt / handleToolCall / flushPendingToolResults and
// the real OllamaClient run; only the server is fake. Offscreen, isolated
// HOME / XDG / APPDATA, no QMessageBox.

#include "agent_repeat_guard.h"
#include "aipanel.h"
#include "config.h"
#include "ollama.h"

#include <QAbstractButton>
#include <QApplication>
#include <QComboBox>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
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
    std::function<QByteArray(const QJsonObject &)> chatHandler;
    QJsonObject showReply;
    QVector<Request> requests;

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
            if (r.path == QLatin1String("/api/chat")) out.append(r);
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

// Build a panel wired to the mock, in Coding mode (Ask segment) with a workspace.
static AIPanel *makePanel(MockOllama &mock, const QString &ws) {
    // Point the configured backend at the mock BEFORE the panel exists, so
    // even its constructor's model refresh never reaches a real server.
    Config::instance().aiBackend = QStringLiteral("Ollama");
    Config::instance().aiBaseUrl = mock.url();
    auto *panel = new AIPanel;
    settle(300);  // the constructor's model refresh hits the mock's /api/tags
    AIPanelTestAccess::client(panel)->setBackend(OllamaClient::Ollama);
    AIPanelTestAccess::client(panel)->setBaseUrl(mock.url());
    AIPanelTestAccess::setWorkspace(panel, ws);
    AIPanelTestAccess::prepareModel(panel, QStringLiteral("mock-model"));
    return panel;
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
    testAssistantTextKept(ws.path());

    std::printf("\n=== Summary: %d passed, %d failed ===\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
