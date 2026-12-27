// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_ai_agent_loop — the AI panel's agent loop driven end to end against a
// local mock Ollama server (QTcpServer on 127.0.0.1; no real model, no cloud).
//
//   D. Context budget. num_ctx follows /api/show and the user's limit;
//      large tool results are capped and the oldest elided or collapsed so
//      each request fits with its reply limit; long turns on the default
//      window end with an answer, never an error; small windows refuse only
//      when the essentials cannot fit, with a remedy that works; every cut is
//      reported in one plain notice per turn.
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
#include "dbconnections.h"
#include "inlineedit.h"
#ifdef NOTEPATRA_HAVE_DUCKDB
#include "duckdb_client.h"
#endif
#include "ollama.h"

#include <QTranslator>
#include <QAbstractButton>
#include <QApplication>
#include <QComboBox>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QFrame>
#include <QLabel>
#include <QSpinBox>
#include <QHostAddress>
#include <QJsonArray>
#include <QKeyEvent>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPlainTextEdit>
#include <QPointer>
#include <QProcess>
#include <QPushButton>
#include <QStackedWidget>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QMutex>
#include <QThread>
#include <QThreadPool>
#include <QWaitCondition>
#include <QtConcurrent>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QTimer>
#include <QVector>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <memory>
#include <thread>

static int g_pass = 0, g_fail = 0;
// What the test is doing now, for the stall watchdog (main()): a call that
// never returns ends the run with this, not a silent ctest timeout.
static QMutex g_stepLock;
static QByteArray g_step;
static std::atomic<qint64> g_progress{0};
static void step(const QString &what) {
    QMutexLocker lk(&g_stepLock);
    g_step = what.toUtf8();
    ++g_progress;
}

static void check(const QString &label, bool ok) {
    step(QStringLiteral("after: ") + label);
    if (ok) { ++g_pass; std::printf("  [PASS] %s\n", qPrintable(label)); }
    else    { ++g_fail; std::printf("  [FAIL] %s\n", qPrintable(label)); }
}

// UI text is looked up by its tr() source, never by an English copy: the
// translated sentence, or its part before (trHead) or after (trTail) the
// first argument.
static QString trHead(const char *context, const char *src) {
    return QCoreApplication::translate(context, src).section(QLatin1String("%1"), 0, 0);
}
static QString trTail(const char *context, const char *src) {
    return QCoreApplication::translate(context, src).section(QLatin1String("%1"), 1);
}
// An approved change's outcome as its card shows it.
static QString shownOutcome(int rows) {
    QString s = QCoreApplication::translate("AIPanel", "applied, %n row(s) changed", nullptr, rows);
    if (!s.isEmpty()) s[0] = s[0].toUpper();
    return s;
}
#ifdef NOTEPATRA_HAVE_DUCKDB
// What a query waiting for a DuckDB file that `who` uses is told, as shown.
static QString fileUsedBy(const QString &who) {
    return QCoreApplication::translate("DuckDb", "the database file, which %1 is using")
        .arg(DuckDb::Client::shownWho(who));
}
#endif

class AIPanelTestAccess {
public:
    static void setWorkspace(AIPanel *p, const QString &dir) { p->m_workspaceRoot = dir; }
    static OllamaClient *client(AIPanel *p) { return p->m_ollama; }
    static bool inDbQueryWait(AIPanel *p) { return p->m_inDbQueryLoop; }
    static int queuedCalls(AIPanel *p) { return p->m_queuedToolCalls.size(); }
    static bool streamEndHeld(AIPanel *p) { return p->m_streamEndPending; }
    static void prepareModel(AIPanel *p, const QString &model) {
        p->m_modelCombo->clear();
        p->m_modelCombo->addItem(model);
        p->m_modelCombo->setCurrentIndex(0);
        p->m_modelCombo->setEnabled(true);
        p->m_ollamaModelCaps.insert(p->m_ollama->capsKey(model), QStringList{QStringLiteral("tools"),
                                                       QStringLiteral("completion")});
    }
    static void setCodingAsk(AIPanel *p) {
        if (p->m_codingMode) p->m_codingMode->setChecked(true);
        p->chatModeSelectorChanged(static_cast<int>(AIPanel::ChatModeSegment::Chat));
    }
    static void setData(AIPanel *p) {
        if (p->m_dataMode) p->m_dataMode->setChecked(true);
    }
    static void setAgent(AIPanel *p) {
        if (p->m_codingMode) p->m_codingMode->setChecked(true);
        // The segment strip is what the write gate reads.
        if (p->m_agentSegBtn) p->m_agentSegBtn->setChecked(true);
        p->chatModeSelectorChanged(static_cast<int>(AIPanel::ChatModeSegment::Agent));
    }
    static bool stopEnabled(AIPanel *p) { return p->m_stopBtn && p->m_stopBtn->isEnabled(); }
    static void clickRefreshModels(AIPanel *p) {
        if (p->m_refreshBtn) p->m_refreshBtn->click();
    }
    static void clickStop(AIPanel *p) {
        if (p->m_stopBtn) p->m_stopBtn->click();
    }
    // Stop as a turn running the call has it (enabled).
    static void clickStopInTurn(AIPanel *p) {
        if (!p->m_stopBtn) return;
        p->m_stopBtn->setEnabled(true);
        p->m_stopBtn->click();
    }
    // A query_sql call awaited as a turn's tool call is (no model needed).
    static AiTools::ToolResult runDbTool(AIPanel *p, const QJsonObject &args) {
        AiTools::ToolCall c;
        c.id = QStringLiteral("direct");
        c.name = QStringLiteral("query_sql");
        c.args = args;
        return p->runDbToolGuarded(c, false);
    }
    // An approved change, as a card's Approve starts it.
    static QSharedPointer<AIPanel::PendingApproval> startChange(AIPanel *p, const QJsonObject &args) {
        auto pa = QSharedPointer<AIPanel::PendingApproval>::create();
        pa->kind = AIPanel::PendingApproval::Kind::SqlMutation;
        pa->id = QStringLiteral("chg");
        pa->name = QStringLiteral("query_sql");
        pa->args = args;
        pa->sql = args.value(QStringLiteral("sql")).toString();
        pa->sqlContext = QStringLiteral("connection 'test'");
        pa->decided = QSharedPointer<bool>::create(true);
        pa->serial = p->m_turnSerial;
        p->startApprovedMutation(pa);
        return pa;
    }
    static void setCloseWait(int ms) { AIPanel::s_changeCloseWaitMs = ms; }
    // What the application's aboutToQuit runs.
    static void quitClose(AIPanel *p) { p->closeApprovedChanges(true); }
    static QStringList lateNotices(AIPanel *p) {
        QStringList out;
        for (const auto &n : p->m_lateNotices) out << n.second;
        return out;
    }
    static void setPlainChat(AIPanel *p) {
        if (p->m_chatMode) p->m_chatMode->setChecked(true);
    }
    static void approveOpen(AIPanel *p) {
        if (!p->m_openApprovals.isEmpty()) p->approveAllOpenFileWrites();
    }
    static void rerender(AIPanel *p) { p->renderTranscript(); }
    static int openApprovals(AIPanel *p) { return p->m_openApprovals.size(); }
    // The user picks another model in the dropdown (as from its popup).
    static void pickModel(AIPanel *p, const QString &model) {
        p->m_modelCombo->addItem(model);
        const int idx = p->m_modelCombo->count() - 1;
        p->m_modelCombo->setCurrentIndex(idx);
        emit p->m_modelCombo->activated(idx);
    }
    static void setSegmentAsk(AIPanel *p) {
        if (p->m_chatSegBtn) p->m_chatSegBtn->setChecked(true);
        p->chatModeSelectorChanged(static_cast<int>(AIPanel::ChatModeSegment::Chat));
    }
    static void send(AIPanel *p, const QString &text) {
        p->m_customInput->setPlainText(text);
        p->sendPrompt(QStringLiteral("custom"));
    }
    static bool capsHaveTools(AIPanel *p, const QString &model) {
        return p->m_ollamaModelCaps.value(p->m_ollama->capsKey(model)).contains(QStringLiteral("tools"));
    }
    // The panel has an answer for this model on this server (tools or not,
    // or a failed probe).
    static bool capsKnown(AIPanel *p, const QString &model) {
        return p->m_ollamaModelCaps.contains(p->m_ollama->capsKey(model));
    }
    static bool bubbleOpen(AIPanel *p) { return p->m_inAssistantBubble; }
    static bool turnRunning(AIPanel *p) {
        return p->m_inAssistantBubble || p->m_toolsActiveThisTurn || !p->m_heldSendKey.isEmpty();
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
    // Approved SQL changes.
    using Card = QSharedPointer<AIPanel::PendingApproval>;
    static QVector<Card> cards(AIPanel *p) { return p->m_openApprovals; }
    static Card firstCard(AIPanel *p) {
        return p->m_openApprovals.isEmpty() ? Card() : p->m_openApprovals.first();
    }
    static bool awaitingApproval(AIPanel *p) { return p->m_streamFinishedAwaitingApproval; }
    static bool clickCard(const Card &pa, bool approve) {
        QPushButton *b = pa ? (approve ? pa->approveBtn.data() : pa->rejectBtn.data()) : nullptr;
        if (!b || !b->isEnabled()) return false;
        b->click();
        return true;
    }
    // What the card on screen says ("" when it is not shown).
    static QString cardText(const Card &pa) {
        return pa && pa->statusLbl ? pa->statusLbl->text() : QString();
    }
    // What the card says when it is shown again (a re-render).
    static QString cardLiveStatus(const Card &pa) { return pa ? pa->liveStatus : QString(); }
    // The outcome the card shows, kept also when the card is not drawn again.
    static QString cardOutcome(const Card &pa) { return pa ? pa->outcome : QString(); }
    static int runningChanges(AIPanel *p) { return p->m_runningMutations.size(); }
    static int changesOfThisTurn(AIPanel *p) { return p->mutationsOfThisTurn(); }
    static bool turnActive(AIPanel *p) { return p->turnActive(); }
    static void clearChat(AIPanel *p) { p->clearChat(); }
    static void startTranscription(AIPanel *p, const QString &audio) { p->startTranscription(audio); }
    // The active conversation as one letter per message: U user, A assistant, E error.
    static QString roles(AIPanel *p) {
        QString r;
        for (const auto &m : p->activeMessages())
            r += m.role == AIPanel::ChatMessage::User ? QLatin1Char('U')
               : m.role == AIPanel::ChatMessage::Error ? QLatin1Char('E') : QLatin1Char('A');
        return r;
    }
    static void toggleVoice(AIPanel *p) { p->toggleSpeechToText(); }
    static QString statusText(AIPanel *p) { return p->m_statusLabel ? p->m_statusLabel->text() : QString(); }
    // The engine of every running change can be interrupted (as DuckDB's
    // is while it runs a statement): `hits` counts interrupt requests.
    static void bindInterrupt(AIPanel *p, std::shared_ptr<std::atomic<int>> hits) {
        for (const auto &run : p->m_runningMutations)
            run->token->bind([hits]() { ++*hits; });
    }
    static QStringList dataAssistantTexts(AIPanel *p) {
        QStringList out;
        for (const auto &m : p->m_dataMessages)
            if (m.role == AIPanel::ChatMessage::Assistant) out << m.text;
        return out;
    }
    static int dataMessageCount(AIPanel *p) { return p->m_dataMessages.size(); }
    // The Data conversation as "role: text" lines.
    static QStringList dataTranscript(AIPanel *p) {
        QStringList out;
        for (const auto &m : p->m_dataMessages)
            out << QString::fromLatin1(m.role == AIPanel::ChatMessage::User ? "user: "
                                       : m.role == AIPanel::ChatMessage::Assistant ? "assistant: " : "other: ")
                       + m.text;
        return out;
    }
    static void retry(AIPanel *p) { p->retryLastTurn(); }
    static int launchedChanges(AIPanel *p) {
        int n = 0;
        for (const auto &run : p->m_runningMutations) n += run->launched;
        return n;
    }
    // The drain and the held stream end, driven directly.
    static void queueCall(AIPanel *p, const QString &id, const QString &name, const QJsonObject &args,
                          bool staleTurn) {
        p->m_queuedToolCalls.append(AIPanel::QueuedToolCall{id, name, args,
                                                            staleTurn ? p->m_turnSerial - 1 : p->m_turnSerial});
    }
    static void holdStreamEnd(AIPanel *p, const QString &text, bool staleTurn) {
        p->m_streamEndPending = true;
        p->m_streamEndSerial = staleTurn ? p->m_turnSerial - 1 : p->m_turnSerial;
        p->m_streamEndText = text;
    }
    static void drain(AIPanel *p) { p->runQueuedToolCalls(); }
    static QString lastResponse(AIPanel *p) { return p->m_lastResponse; }
    static int pendingResults(AIPanel *p) { return p->m_pendingToolResults.size(); }
    // The query wait's event loop is told to exit from outside (as when the
    // application quits).
    static void exitWaitFromOutside(AIPanel *p) {
        if (p->m_dbWaitLoop) p->m_dbWaitLoop->exit(0);
    }
    static bool sendHeld(AIPanel *p) { return !p->m_heldSendKey.isEmpty(); }
    static int probeWaitsRunOut(AIPanel *p) { return p->m_probeWaitsRunOut; }
    static constexpr int probeWaitMs() { return AIPanel::kProbeWaitMs; }
    static QString inputText(AIPanel *p) { return p->m_customInput->toPlainText(); }
    static void typeOnly(AIPanel *p, const QString &text) { p->m_customInput->setPlainText(text); }
    // A quick action (Explain) on a selection.
    static void quickExplain(AIPanel *p, const QString &selection) {
        p->m_context = selection;
        p->m_contextIsSelection = true;
        p->sendPrompt(QStringLiteral("explain"));
    }
    static QPlainTextEdit *inputWidget(AIPanel *p) { return p->m_customInput; }
    static void setChangeWorkerHook(std::function<void()> hook) {
        AIPanel::s_changeWorkerTestHook = std::move(hook);
    }
    static void setQueryWorkerHook(std::function<void()> hook) {
        AIPanel::s_queryWorkerTestHook = std::move(hook);
    }
    static bool changeLeftRunning() { return AIPanel::approvedChangeLeftRunning(); }
    // The statement of the oldest pending change has started.
    static bool firstChangeStarted(AIPanel *p) {
        return !p->m_runningMutations.isEmpty() && p->m_runningMutations.first()->token->started();
    }
    // Any DB tool awaited as a turn's tool call is.
    static AiTools::ToolResult runTool(AIPanel *p, const QString &name, const QJsonObject &args) {
        AiTools::ToolCall c;
        c.id = QStringLiteral("direct");
        c.name = name;
        c.args = args;
        return p->runDbToolGuarded(c, false);
    }
    static void setStatusText(AIPanel *p, const QString &t) { p->setStatus(t, false); }
    static void attach(AIPanel *p, const QString &path) { p->restorePendingAttachment(path, QStringLiteral("text")); }
    static QString pendingFile(AIPanel *p) { return p->m_pendingFilePath; }
    static bool chipShown(AIPanel *p) { return p->m_attachmentChip && !p->m_attachmentChip->isHidden(); }
    // Pick a model the panel has asked nothing about yet (no probe on pick).
    static void selectUncachedModel(AIPanel *p, const QString &model) {
        p->m_modelCombo->blockSignals(true);
        p->m_modelCombo->clear();
        p->m_modelCombo->addItem(model);
        p->m_modelCombo->setCurrentIndex(0);
        p->m_modelCombo->blockSignals(false);
        p->m_modelCombo->setEnabled(true);
    }
};

// ── Mock Ollama ─────────────────────────────────────────────────────────
// One HTTP/1.1 request per connection (Connection: close). /api/tags and
// /api/show answer the model probes; /api/chat calls `chatHandler`.
// start(true) serves from a thread of its own: the panel waits for a query in
// a local event loop that excludes socket notifiers of the GUI thread, and a
// server on that thread could not answer a request sent during that wait.
// Handlers then run on the server thread; requests are read under a lock.
class MockOllama : public QObject {
public:
    ~MockOllama() override {
        if (m_thread.isRunning()) {
            QMetaObject::invokeMethod(m_srv, [this]() { delete m_srv; m_srv = nullptr; },
                                      Qt::BlockingQueuedConnection);
            m_thread.quit();
            m_thread.wait();
        }
    }
    struct Request {
        QString path;
        QJsonObject body;
        QByteArray raw;  // the request body as sent
    };
    std::function<QByteArray(const QJsonObject &)> chatHandler;   // Ollama /api/chat
    std::function<QByteArray(const QJsonObject &)> openAiHandler; // /v1/chat/completions
    // Every mock model reports the tools capability, so a late /api/show
    // can never take tools away from the turn under test.
    QJsonObject showReply{{"capabilities", QJsonArray{"completion", "tools"}}};
    QByteArray modelsReply = R"({"object":"list","data":[{"id":"mock-model"}]})";
    int showFailures = 0;  // this many /api/show requests answer HTTP 500
    QString generateText = QStringLiteral("GENERATED ANSWER");  // /api/generate reply
    int chatDelayMs = 0;  // /api/chat answers this late (Qt then reports download progress)
    int showDelayMs = 0;  // /api/show answers this late
    int generateDelayMs = 0;     // /api/generate answers this late
    QJsonObject generateExtra;   // extra fields of /api/generate's done frame
    QByteArray tagsReply = R"({"models":[{"name":"mock-model"}]})";
    // Chat answers (both wires) written in two parts: the first `splitAt`
    // bytes of the body, the rest `splitDelayMs` later; with dropAfterSplit
    // the connection is cut after the first part instead.
    std::function<int(const QJsonObject &)> splitAt;  // < 0: no split
    int splitDelayMs = 40;
    std::function<bool(const QJsonObject &)> dropAfterSplit;
    // Chat answers without Content-Length: the body ends when the
    // connection closes (so a split reply stays open until its second part).
    bool closeDelimited = false;
    // Send "Connection: close". With it, the network layer may take a close
    // in mid-body as the end of the message (a cut reply then looks like one
    // that ended without its done frame); without it, a cut is an error.
    bool connectionClose = true;
    int count(const QString &path) const {
        QMutexLocker lock(&m_lock);
        int n = 0;
        for (const Request &r : m_requests) n += (r.path == path);
        return n;
    }

    bool start(bool ownThread = false) {
        m_srv = new QTcpServer;
        if (ownThread) {
            m_srv->moveToThread(&m_thread);
            m_thread.start();
        }
        bool ok = false;
        auto setup = [this, &ok]() { wire(); ok = m_srv->listen(QHostAddress::LocalHost, 0); };
        if (ownThread) QMetaObject::invokeMethod(m_srv, setup, Qt::BlockingQueuedConnection);
        else {
            m_srv->setParent(this);
            setup();
        }
        m_port = m_srv->serverPort();
        return ok;
    }
    QString url() const { return QStringLiteral("http://127.0.0.1:%1").arg(m_port); }
    QVector<Request> allRequests() const {
        QMutexLocker lock(&m_lock);
        return m_requests;
    }
    QVector<Request> chatRequests() const {
        QMutexLocker lock(&m_lock);
        QVector<Request> out;
        for (const Request &r : m_requests)
            if (r.path == QLatin1String("/api/chat")
                || r.path == QLatin1String("/v1/chat/completions"))
                out.append(r);
        return out;
    }

private:
    void wire() {
        QTcpServer *srv = m_srv;
        connect(srv, &QTcpServer::newConnection, srv, [this, srv]() {
            while (QTcpSocket *s = srv->nextPendingConnection()) {
                auto *buf = new QByteArray;
                connect(s, &QTcpSocket::readyRead, s, [this, s, buf]() { onData(s, buf); });
                connect(s, &QTcpSocket::disconnected, s, [s, buf]() {
                    delete buf;
                    s->deleteLater();
                });
            }
        });
    }
    void onData(QTcpSocket *s, QByteArray *buf) {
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
        r.raw = body;
        r.body = QJsonDocument::fromJson(body).object();
        {
            QMutexLocker lock(&m_lock);
            m_requests.append(r);
        }
        QByteArray payload;
        QByteArray type = "application/json";
        QByteArray status = "200 OK";
        bool chat = false;
        if (path == QLatin1String("/api/tags")) {
            payload = tagsReply;
        } else if (path == QLatin1String("/api/show") && showFailures > 0) {
            --showFailures;
            status = "500 Internal Server Error";
            payload = R"({"error":"busy"})";
        } else if (path == QLatin1String("/api/show")) {
            payload = QJsonDocument(showReply).toJson(QJsonDocument::Compact);
        } else if (path == QLatin1String("/api/generate")) {
            QJsonObject done{{"response", generateText}, {"done", true}, {"done_reason", "stop"}};
            for (auto it = generateExtra.begin(); it != generateExtra.end(); ++it) done[it.key()] = it.value();
            payload = QJsonDocument(done).toJson(QJsonDocument::Compact) + "\n";
            type = "application/x-ndjson";
        } else if (path == QLatin1String("/api/chat") && chatHandler) {
            payload = chatHandler(r.body);
            type = "application/x-ndjson";
            chat = true;
        } else if (path == QLatin1String("/v1/models")) {
            payload = modelsReply;
        } else if (path == QLatin1String("/v1/chat/completions") && openAiHandler) {
            payload = openAiHandler(r.body);
            type = "text/event-stream";
            chat = true;
        } else {
            payload = R"({"error":"not found"})";
        }
        const QByteArray header =
            "HTTP/1.1 " + status + "\r\nContent-Type: " + type + "\r\n"
            + QByteArray(connectionClose ? "Connection: close\r\n" : "") +
            ((chat && closeDelimited) ? QByteArray()
                                      : "Content-Length: " + QByteArray::number(payload.size()) + "\r\n") +
            "\r\n";
        buf->clear();
        const int split = (chat && splitAt) ? splitAt(r.body) : -1;
        const bool drop = chat && dropAfterSplit && dropAfterSplit(r.body);
        auto finish = [s]() {
            s->flush();
            s->disconnectFromHost();
        };
        if (split >= 0 && split <= payload.size()) {
            s->write(header + payload.left(split));
            s->flush();
            const QByteArray rest = payload.mid(split);
            QTimer::singleShot(splitDelayMs, s, [s, rest, drop, finish]() {
                if (drop) {
                    s->abort();
                    return;
                }
                s->write(rest);
                finish();
            });
            return;
        }
        auto send = [s, header, payload, finish]() {
            s->write(header + payload);
            finish();
        };
        if (chatDelayMs > 0 && chat)
            QTimer::singleShot(chatDelayMs, s, send);
        else if (showDelayMs > 0 && path == QLatin1String("/api/show"))
            QTimer::singleShot(showDelayMs, s, send);
        else if (generateDelayMs > 0 && path == QLatin1String("/api/generate"))
            QTimer::singleShot(generateDelayMs, s, send);
        else
            send();
    }
    QTcpServer *m_srv = nullptr;
    QThread m_thread;
    quint16 m_port = 0;
    mutable QMutex m_lock;
    QVector<Request> m_requests;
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

// `sentOrDone`: the turn may end without a chat request (refused before
// sending, or a plain chat's /api/generate); then this says when it has.
static bool waitForTurnEnd(AIPanel *p, MockOllama &mock, int capMs = 30000,
                           bool autoApprove = false,
                           const std::function<bool()> &sentOrDone = {}) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < capMs) {
        QApplication::processEvents(QEventLoop::AllEvents, 20);
        if (autoApprove) AIPanelTestAccess::approveOpen(p);
        const bool started = !mock.chatRequests().isEmpty() || (sentOrDone && sentOrDone());
        if (started && !AIPanelTestAccess::turnRunning(p)) {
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
                         &ctx, [&]() { showDone = true; });
        QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::modelCapabilitiesError,
                         &ctx, [&]() { showDone = true; });
        // The model list reply may already have selected the model and its
        // probe been answered (tools, or an error): then the model switch
        // below asks nothing and there is nothing to wait for.
        const bool alreadyAnswered = AIPanelTestAccess::capsKnown(panel, model);
        AIPanelTestAccess::prepareModel(panel, model);
        if (!alreadyAnswered && !waitUntil([&]() { return showDone; }, 15000))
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
// Requests to the model, by either route: /api/chat (tools) or
// /api/generate (a model whose tool support is not known).
static QVector<MockOllama::Request> modelRequestsOf(const MockOllama &mock) {
    QVector<MockOllama::Request> out;
    for (const auto &r : mock.allRequests())
        if (r.path == QLatin1String("/api/chat") || r.path == QLatin1String("/api/generate")) out.append(r);
    return out;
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

static QJsonObject parseObj(const QString &s);
// Successful tool outcomes a request carries: results shown (or elided, which
// keep "status") and calls collapsed into "earlier in this turn" lines.
static int okOutcomes(const QJsonObject &body, int *notOk = nullptr) {
    int ok = 0, bad = 0;
    for (const QJsonValue &m : body.value("messages").toArray()) {
        const QJsonObject mo = m.toObject();
        const QString role = mo.value("role").toString();
        if (role == QLatin1String("tool")) {
            const QJsonObject res = parseObj(mo.value("content").toString());
            (res.value("ok").toBool() || res.value("status").toString() == QLatin1String("ok")
                 ? ok : bad)++;
        } else if (role == QLatin1String("assistant")) {
            for (const QString &line : mo.value("content").toString().split(QLatin1Char('\n')))
                if (line.startsWith(AiContextBudget::summaryPrefix()) && !line.contains(QLatin1String("not shown")))
                    (line.endsWith(QLatin1String(", ok")) ? ok : bad)++;
        }
    }
    if (notOk) *notOk = bad;
    return ok;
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
    // Shown, elided (keeps "status") or collapsed into a summary line.
    if (!reqs.isEmpty()) okResults = okOutcomes(reqs.last().body, &badResults);
    check(QStringLiteral("the final request carries 25 successful outcomes (%1 ok, %2 not)")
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
// D1 — Ollama num_ctx on /api/chat (Agent, Coding, Data, a Chat's later
// messages): min(trained length, the Context limit or 8192; a larger
// Modelfile num_ctx counts when no limit is set; the last num_ctx line wins).
// A plain Chat's first message goes to /api/generate, with the same default
// (section J). The settings box steps monotonically and saves on commit only.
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
    std::printf("\n=== D1: Ollama num_ctx policy and the Context limit box ===\n");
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
            spin->stepUp();
            check(QStringLiteral("one step up from Default goes above 8192 (%1)").arg(spin->value()),
                  spin->value() > AiContextBudget::kOllamaChatDefault);
            check("a step saves at once", Config::instance().aiContextCap == spin->value());
            spin->stepDown();
            check("one step down returns to Default", spin->value() == 0);
            spin->stepDown();
            check(QStringLiteral("one step down from Default goes below 8192 (%1)").arg(spin->value()),
                  spin->value() > 0 && spin->value() < AiContextBudget::kOllamaChatDefault);
            spin->stepUp();
            check("and up again is Default", spin->value() == 0);
            // Typed values: shown as what applies, saved on editingFinished.
            const int before = Config::instance().aiContextCap;
            spin->setValue(1000);
            check(QStringLiteral("a value under 2048 is shown as 2048 (\"%1\")").arg(spin->text()),
                  spin->text() == QStringLiteral("2048"));
            check("typing does not save per keystroke", Config::instance().aiContextCap == before);
            emit spin->editingFinished();
            check("editingFinished saves 2048, and the box says so",
                  Config::instance().aiContextCap == 2048 && spin->value() == 2048);
            spin->setValue(32768);
            check("a typed 32768 is not saved yet", Config::instance().aiContextCap == 2048);
            emit spin->editingFinished();
            check("editingFinished saves 32768", Config::instance().aiContextCap == 32768);
            spin->setValue(0);
            emit spin->editingFinished();
            check("back to Default", Config::instance().aiContextCap == 0);
            check("the tooltip says a smaller Modelfile num_ctx does not lower the default",
                  spin->toolTip().contains(trHead("AIPanel", "Local Ollama models only. Default: %1 tokens, or the model's own smaller trained window; a larger Modelfile num_ctx is used too. Set a value to let the assistant use the model's window up to this limit. A larger window lets the model see more and uses more memory. A Modelfile num_ctx smaller than the default does not lower it: set a smaller limit here for that. Cloud and other servers use the window they report.")));
        }
        delete panel;
    }
    int n = firstNumCtx(ws, showWithWindow(32768), 0);
    check(QStringLiteral("default: model reports 32768 -> today's 8192 (%1)").arg(n), n == 8192);
    n = firstNumCtx(ws, showWithWindow(6144), 0);
    check(QStringLiteral("default: model reports 6144 -> its real 6144 (%1)").arg(n), n == 6144);
    n = firstNumCtx(ws, showWithWindow(0), 0);
    check(QStringLiteral("default: nothing reported -> 8192 (%1)").arg(n), n == 8192);
    n = firstNumCtx(ws, showWithWindow(131072), 32768);
    check(QStringLiteral("limit 32768: model 131072 -> 32768 (%1)").arg(n), n == 32768);
    QJsonObject modelfile = showWithWindow(131072);
    modelfile["parameters"] = QStringLiteral("num_ctx 12288\ntemperature 0.2");
    n = firstNumCtx(ws, modelfile, 65536);
    check(QStringLiteral("limit 65536: the limit, not the Modelfile's 12288 (%1)").arg(n), n == 65536);
    QJsonObject bigger = showWithWindow(32768);
    bigger["parameters"] = QStringLiteral("num_ctx 16384");
    n = firstNumCtx(ws, bigger, 0);
    check(QStringLiteral("no limit: Modelfile num_ctx 16384 is honoured (%1)").arg(n), n == 16384);
    QJsonObject twoLines = showWithWindow(32768);
    twoLines["parameters"] = QStringLiteral("num_ctx 4096\ntemperature 0.2\nnum_ctx 16384");
    n = firstNumCtx(ws, twoLines, 0);
    check(QStringLiteral("two num_ctx lines: the last one counts (%1)").arg(n), n == 16384);
    QJsonObject smaller = showWithWindow(131072);
    smaller["parameters"] = QStringLiteral("num_ctx 2048");
    n = firstNumCtx(ws, smaller, 0);
    check(QStringLiteral("no limit: Modelfile num_ctx 2048 does not lower 8192 (%1)").arg(n), n == 8192);
}

// ═══════════════════════════════════════════════════════════════════════
// D1b — /api/show race and failure with a Context limit set: the unknown
// window on /api/chat is min(limit, 8192), the probe is retried after an error, and what
// one server reported is not used for another.
// ═══════════════════════════════════════════════════════════════════════
static void testShowRace(const QString &ws) {
    std::printf("\n=== D1b: unknown window with a limit set; /api/show retried; per-server ===\n");
    {
        MockOllama mock;
        check("mock server listening", mock.start());
        // The first /api/show fails, and so does the one the send asks
        // (and waits for): the first request has an unknown window.
        mock.showFailures = 2;
        mock.showReply = showWithWindow(32768);
        mock.chatHandler = [](const QJsonObject &) { return chatReply(QStringLiteral("ok"), QJsonArray()); };
        Config::instance().aiContextCap = 131072;
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        const int showsAfterFailure = mock.count(QStringLiteral("/api/show"));
        check("vacuity: the first /api/show was made (and failed)", showsAfterFailure >= 1);
        AIPanelTestAccess::send(panel, QStringLiteral("hello"));
        check("turn 1 ended", waitForTurnEnd(panel, mock, 30000, false,
                                             [&]() { return !modelRequestsOf(mock).isEmpty(); }));
        int n = modelRequestsOf(mock).isEmpty() ? -1 : numCtxOf(modelRequestsOf(mock).first());
        check(QStringLiteral("window unknown, limit 131072 -> num_ctx 8192, not the bare limit (%1)").arg(n),
              n == 8192);
        check(QStringLiteral("the failed /api/show is asked again at the next send (%1 -> %2)")
                  .arg(showsAfterFailure).arg(mock.count(QStringLiteral("/api/show"))),
              mock.count(QStringLiteral("/api/show")) > showsAfterFailure);
        const int before = mock.chatRequests().size();
        const int showsBefore2 = mock.count(QStringLiteral("/api/show"));
        AIPanelTestAccess::send(panel, QStringLiteral("again"));
        check("turn 2 ended", waitForTurnEnd(panel, mock));
        check(QStringLiteral("the send asked /api/show again (%1 -> %2) and applied it")
                  .arg(showsBefore2).arg(mock.count(QStringLiteral("/api/show"))),
              mock.count(QStringLiteral("/api/show")) > showsBefore2
                  && AIPanelTestAccess::client(panel)->contextWindow() == 32768);
        n = mock.chatRequests().size() > before ? numCtxOf(mock.chatRequests().at(before)) : -1;
        check(QStringLiteral("after the retry: min(trained 32768, limit) = 32768 (%1)").arg(n), n == 32768);
        Config::instance().aiContextCap = 0;
        delete panel;
    }
    {
        MockOllama a, b;
        a.start();
        b.start();
        a.showReply = showWithWindow(4096);
        OllamaClient c;
        c.setBackend(OllamaClient::Ollama);
        c.setBaseUrl(a.url());
        c.setModel(QStringLiteral("mock-model"));
        bool loaded = false;
        QObject::connect(&c, &OllamaClient::modelCapabilitiesLoaded, &c,
                         [&](const QString &, const QStringList &) { loaded = true; });
        c.showModel(QStringLiteral("mock-model"));
        check("server A's /api/show answered", waitUntil([&]() { return loaded; }));
        check(QStringLiteral("server A: its 4096 applies (%1)").arg(c.contextWindow()),
              c.contextWindow() == 4096);
        c.setBaseUrl(b.url());
        check(QStringLiteral("server B, same model name: not A's window (%1)").arg(c.contextWindow()),
              c.contextWindow() == 8192);
        c.setBackend(OllamaClient::OpenAICompat);
        c.setBaseUrl(a.url());
        check(QStringLiteral("OpenAI-compatible, same URL and name: unknown, not 4096 (%1)")
                  .arg(c.contextWindow()),
              c.contextWindow() == 0);
    }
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

static QStringList noticeTexts(AIPanel *p, const QString &objectName) {
    QStringList out;
    for (QFrame *f : p->findChildren<QFrame *>(objectName)) {
        if (!f->isVisibleTo(p)) continue;
        for (QLabel *l : f->findChildren<QLabel *>()) out << l->text();
    }
    return out;
}
static QString noticeText(AIPanel *p, const QString &objectName) {
    const QStringList t = noticeTexts(p, objectName);
    return t.isEmpty() ? QString() : t.last();
}
static bool labelContains(AIPanel *p, const QString &needle) {
    for (QLabel *l : p->findChildren<QLabel *>())
        if (l->text().contains(needle)) return true;
    return false;
}
static bool hasDigit(const QString &s) {
    for (QChar c : s) if (c.isDigit()) return true;
    return false;
}

// Every tool message follows an assistant message whose tool_calls hold one
// call per tool message (no orphan results).
static bool pairsIntact(const QJsonArray &m) {
    int expect = 0;
    for (const QJsonValue &v : m) {
        const QJsonObject o = v.toObject();
        const QString role = o.value("role").toString();
        if (role == "assistant") {
            if (expect != 0) return false;
            expect = o.value("tool_calls").toArray().size();
        } else if (role == "tool") {
            if (expect <= 0) return false;
            --expect;
        } else if (role == "user") {
            if (expect != 0) return false;
        }
    }
    return expect == 0;
}

// What every sent request must satisfy: the prompt (messages + tool
// definitions, whenever they are in the body) plus the reply limit fits the
// window; pairs are intact; the first message after the system prompt is a
// user message. windowOverride: OpenAI wire (no num_ctx in the body).
struct WireCheck {
    bool allFit = true, pairsOk = true, userFirst = true, alternationOk = true;
    int minReply = 1 << 30, maxPromptPlusReply = 0, window = 0;
    QString firstBad;
};
static WireCheck checkRequests(const QVector<MockOllama::Request> &reqs, int windowOverride = 0) {
    WireCheck w;
    for (const auto &r : reqs) {
        const QJsonArray msgs = r.body.value("messages").toArray();
        const int window = windowOverride > 0 ? windowOverride : numCtxOf(r);
        const int reply = windowOverride > 0
            ? r.body.value("max_tokens").toInt(r.body.value("max_completion_tokens").toInt())
            : r.body.value("options").toObject().value("num_predict").toInt();
        const int prompt = AiContextBudget::estimateMessagesTokens(msgs)
                           + AiContextBudget::estimateJsonTokens(r.body.value("tools").toArray());
        w.window = window;
        w.minReply = qMin(w.minReply, reply);
        w.maxPromptPlusReply = qMax(w.maxPromptPlusReply, prompt + reply);
        if (prompt + reply > window) {
            if (w.allFit) w.firstBad = QStringLiteral("prompt %1 + reply %2 > window %3")
                                           .arg(prompt).arg(reply).arg(window);
            w.allFit = false;
        }
        if (!pairsIntact(msgs)) w.pairsOk = false;
        if (msgs.size() > 1 && msgs.at(1).toObject().value("role").toString() != "user")
            w.userFirst = false;
        for (int i = 0; i + 1 < msgs.size(); ++i)
            if (msgs.at(i).toObject().value("role").toString() == "assistant"
                && msgs.at(i + 1).toObject().value("role").toString() == "assistant")
                w.alternationOk = false;
    }
    return w;
}

// ═══════════════════════════════════════════════════════════════════════
// D2 — big tool results on Ollama with a 16384 limit: every request fits;
// read_file is cut by read_file itself (line boundary, next_offset, hint);
// old results become placeholders, the user is told ONCE, and an elided
// call may be made again without the repeat guard refusing it.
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
    panel->show();
    AIPanelTestAccess::setCodingAsk(panel);
    const QString question = QStringLiteral("Summarise the six big files.");
    AIPanelTestAccess::send(panel, question);
    check("the turn ended", waitForTurnEnd(panel, mock, 60000));
    const auto reqs = mock.chatRequests();
    check(QStringLiteral("all rounds ran (%1 requests)").arg(reqs.size()), reqs.size() == 9);
    const WireCheck wc = checkRequests(reqs);
    check(QStringLiteral("every request: prompt + tools + num_predict fits num_ctx %1").arg(wc.firstBad),
          wc.allFit);
    bool sysFirst = true, userKept = true, sawElided = false;
    bool readFileShapeOk = false, anyWrapped = false;
    for (const auto &r : reqs) {
        const QJsonArray msgs = r.body.value("messages").toArray();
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
    check("the system prompt is first in every request", sysFirst);
    check("the user's question is in every request", userKept);
    check("old tool results were elided to placeholders", sawElided);
    check("read_file results keep their shape: next_offset, hint, line boundary", readFileShapeOk);
    check("no read_file result was cut again at insertion", !anyWrapped);
    const QStringList notices = noticeTexts(panel, QStringLiteral("contextNotice"));
    const QString notice = notices.isEmpty() ? QString() : notices.last();
    check(QStringLiteral("a visible notice says context was shortened: \"%1\"").arg(notice.left(90)),
          notice.contains(AIPanel::tr("Context shortened to fit the model's context window."))
              && notice.contains(AIPanel::tr("Older tool results in this turn were replaced by a short note.")));
    check(QStringLiteral("ONE notice for the turn, updated in place (%1 cards)").arg(notices.size()),
          notices.size() == 1);
    check("the notice has no token numbers", !hasDigit(notice));
    bool reReadOk = false;
    if (!reqs.isEmpty()) {
        const QJsonArray msgs = reqs.last().body.value("messages").toArray();
        QJsonObject lastTool;
        for (int i = msgs.size() - 1; i >= 0; --i)
            if (msgs.at(i).toObject().value("role").toString() == "tool") {
                lastTool = msgs.at(i).toObject();
                break;
            }
        reReadOk = parseObj(lastTool.value("content").toString()).value("ok").toBool();
    }
    check("re-reading an elided file is allowed (repeat guard forgot it)", reReadOk);
    // The notice belongs to that turn: it stays after the next one.
    mock.chatHandler = [](const QJsonObject &) { return chatReply(QStringLiteral("SECOND"), QJsonArray()); };
    AIPanelTestAccess::send(panel, QStringLiteral("thanks"));
    check("turn 2 ended", waitForTurnEnd(panel, mock));
    check("the first turn's notice is still shown after the next turn",
          noticeTexts(panel, QStringLiteral("contextNotice")).contains(notice));
    AIPanelTestAccess::rerender(panel);
    check("and after the transcript is re-rendered",
          noticeTexts(panel, QStringLiteral("contextNotice")).contains(notice));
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
              t.contains(trHead("AIPanel", "Response cut off — %1")) &&
                  t.contains(QCoreApplication::translate("AIPanel", "Hit the model's output/context limit")));
        delete panel;
    }
    for (const bool trainedKnown : {true, false}) {
        // The window is the /api/chat default (8192); the model was trained on more,
        // or its trained length is unknown.
        MockOllama mock;
        mock.start();
        if (trainedKnown) mock.showReply = showWithWindow(131072);
        mock.chatHandler = [](const QJsonObject &body) {
            const int numCtx = body.value("options").toObject().value("num_ctx").toInt();
            return chatReply(QStringLiteral("an answer"), QJsonArray(),
                             QJsonObject{{"prompt_eval_count", numCtx}});
        };
        AIPanel *panel = runTurn(mock, ws, QStringLiteral("hello"));
        const QString t = noticeText(panel, QStringLiteral("contextNotice"));
        const QString tag = trainedKnown ? QStringLiteral("trained 131072: ")
                                         : QStringLiteral("trained length unknown: ");
        check(tag + QStringLiteral("prompt filled num_ctx -> notice: \"%1\"").arg(t.left(60)),
              t.contains(AIPanel::tr("Context truncated: a request filled the model's context window, so Ollama dropped its start and the model did not see all of it.")));
        if (trainedKnown)
            check(tag + "window set by the default -> the notice says the Context limit can help",
                  t.contains(AIPanel::tr("Start a new chat, or raise the Context limit in AI Settings if your machine has the memory.")));
        else
            check(tag + "raising the limit may not help -> not offered",
                  !t.contains(AIPanel::tr("Start a new chat, or raise the Context limit in AI Settings if your machine has the memory.")));
        check(tag + "the notice has no token numbers", !hasDigit(t));
        check(tag + "a cut prompt is not reported as a cut-off reply",
              !AIPanelTestAccess::truncatedActive(panel));
        delete panel;
    }
    {
        // The model's own small window binds: no "raise the Context limit".
        MockOllama mock;
        mock.start();
        mock.showReply = showWithWindow(6144);
        mock.chatHandler = [](const QJsonObject &body) {
            const int numCtx = body.value("options").toObject().value("num_ctx").toInt();
            return chatReply(QStringLiteral("an answer"), QJsonArray(),
                             QJsonObject{{"prompt_eval_count", numCtx}});
        };
        AIPanel *panel = runTurn(mock, ws, QStringLiteral("hello"));
        const QString t = noticeText(panel, QStringLiteral("contextNotice"));
        check(QStringLiteral("model window binds -> no 'raise the limit' advice: \"%1\"").arg(t.left(80)),
              t.contains(AIPanel::tr("Context truncated: a request filled the model's context window, so Ollama dropped its start and the model did not see all of it.")) && !t.contains(AIPanel::tr("Start a new chat, or raise the Context limit in AI Settings if your machine has the memory.")));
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
              noticeText(panel, QStringLiteral("contextNotice")).contains(AIPanel::tr("Context truncated: a request filled the model's context window, so Ollama dropped its start and the model did not see all of it.")));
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
                          QString *notice, WireCheck *wire, int window) {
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
        if (window > 0) *wire = checkRequests(reqs, window);
        Config::instance().aiContextCap = 0;
        delete panel;
    };
    int n = 0;
    bool elided = false;
    QString notice;
    WireCheck wire;
    runReads(R"({"object":"list","data":[{"id":"mock-model"}]})", &n, &elided, &notice, &wire, 0);
    check(QStringLiteral("unknown window: all rounds ran (%1)").arg(n), n == 7);
    check("unknown window: nothing elided (the local cap does not apply)", !elided);
    check("unknown window: no context notice", notice.isEmpty());
    runReads(R"({"object":"list","data":[{"id":"mock-model","context_length":12000}]})",
             &n, &elided, &notice, &wire, 12000);
    check(QStringLiteral("reported 12000: all rounds ran (%1)").arg(n), n == 7);
    check("reported 12000: old results elided to fit", elided);
    check("reported 12000: the user sees a notice", notice.contains(AIPanel::tr("Context shortened to fit the model's context window.")));
    check(QStringLiteral("reported 12000: prompt + tools + max_tokens <= 12000 on every request %1")
              .arg(wire.firstBad),
          wire.allFit);
}

// ═══════════════════════════════════════════════════════════════════════
// D5 — a request whose essentials cannot fit is not sent; the message names
// the real cause and a remedy that works. No fixed wait: the refusal is
// observed synchronously, and the absence of a request is checked after a
// later request on the same client has reached the server.
// ═══════════════════════════════════════════════════════════════════════
static void testCannotFit(const QString &ws) {
    std::printf("\n=== D5: a request that cannot fit is refused with a plain message ===\n");
    MockOllama mock;
    mock.start();
    mock.showReply = showWithWindow(2048);  // smaller than the tool definitions
    mock.chatHandler = [](const QJsonObject &) { return chatReply(QStringLiteral("x"), QJsonArray()); };
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setCodingAsk(panel);
    QString refusal;
    QObject ctx;
    QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx,
                     [&](const QString &m) { refusal = m; });
    AIPanelTestAccess::send(panel, QStringLiteral("hello"));
    check("refused synchronously, inside send", !refusal.isEmpty());
    check("the reply bubble is closed (no spinner left)", !AIPanelTestAccess::bubbleOpen(panel));
    const int tagsBefore = mock.count(QStringLiteral("/api/tags"));
    AIPanelTestAccess::client(panel)->listModels();
    check("a later request on the same client reached the server",
          waitUntil([&]() { return mock.count(QStringLiteral("/api/tags")) > tagsBefore; }));
    check("no chat request was sent", mock.chatRequests().isEmpty());
    check(QStringLiteral("the user is told: \"%1\"").arg(refusal.left(100)),
          labelContains(panel, OllamaClient::tr("This request was not sent: the system prompt, the tool "
                                                "definitions and your message need about %1 tokens, more "
                                                "than the window leaves after room for the reply.")
                                   .section(QLatin1String("%1"), 0, 0).left(30)));
    check("it names the tool definitions as part of the cause",
          refusal.startsWith(OllamaClient::tr("This request was not sent: the system prompt, the tool "
                                              "definitions and your message need about %1 tokens, more "
                                              "than the window leaves after room for the reply.")
                                 .section(QLatin1String("%1"), 0, 0)));
    check("it offers Chat mode",
          refusal.contains(OllamaClient::tr("Switch to Chat mode (not Coding or Data), which sends no "
                                            "tool definitions.")));
    check("no 'raise the Context limit' when the model's own window binds",
          !refusal.contains(OllamaClient::tr("Raise the Context limit in AI Settings: the model is trained "
                                             "on %1 tokens.").section(QLatin1String("%1"), 0, 0)));
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// D6 — a long Agent turn on the default 8192 window: 25 rounds of
// write_file with 3 KB of content each. Every round still offers tools or
// the turn switches to the final round; it ends with an answer, never with
// an error.
// ═══════════════════════════════════════════════════════════════════════
static void testLongAgentTurn(const QString &ws) {
    std::printf("\n=== D6: 25 rounds of write_file on 8192 end with an answer ===\n");
    MockOllama mock;
    check("mock server listening", mock.start());
    int seq = 0;
    mock.chatHandler = [&seq](const QJsonObject &body) -> QByteArray {
        if (!body.contains(QStringLiteral("tools")))
            return chatReply(QStringLiteral("FINAL ANSWER: wrote the files"), QJsonArray());
        ++seq;
        return chatReply(QString(), QJsonArray{toolCall(
            "write_file", QJsonObject{{"path", QStringLiteral("gen/out%1.txt").arg(seq)},
                                      {"content", QString(3000, QChar('a' + seq % 26))}})});
    };
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setAgent(panel);
    QString errorSeen;
    QObject ctx;
    QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx,
                     [&](const QString &m) { errorSeen = m; });
    AIPanelTestAccess::send(panel, QStringLiteral("Generate 25 files."));
    check("the turn ended", waitForTurnEnd(panel, mock, 120000, /*autoApprove=*/true));
    const auto reqs = mock.chatRequests();
    int withTools = 0;
    for (const auto &r : reqs) if (r.body.contains("tools")) ++withTools;
    std::printf("  [info] %d requests, %d with tools\n", int(reqs.size()), withTools);
    check(QStringLiteral("no error (\"%1\")").arg(errorSeen.left(80)), errorSeen.isEmpty());
    check("it ended with the model's answer",
          AIPanelTestAccess::lastAssistantText(panel).contains("FINAL ANSWER"));
    check(QStringLiteral("more than 12 rounds offered tools (%1)").arg(withTools), withTools > 12);
    check("exactly one tool-less request, last",
          !reqs.isEmpty() && !reqs.last().body.contains("tools") && reqs.size() == withTools + 1);
    const WireCheck wc = checkRequests(reqs);
    check(QStringLiteral("every request fits num_ctx with its reply limit %1").arg(wc.firstBad), wc.allFit);
    check("assistant/tool pairs intact in every request", wc.pairsOk);
    check("no request has two assistant messages in a row", wc.alternationOk);
    check(QStringLiteral("every reply keeps at least %1 tokens (min %2)")
              .arg(AiContextBudget::kToolRoundReply).arg(wc.minReply),
          wc.minReply >= AiContextBudget::kToolRoundReply);
    bool markerInArgs = false;
    for (const auto &r : reqs)
        if (QJsonDocument(r.body.value("messages").toArray()).toJson().contains("more chars elided"))
            markerInArgs = true;
    check("no write_file content was left half-cut with a marker inside", !markerInArgs);
    const QString notice = noticeText(panel, QStringLiteral("contextNotice"));
    check(QStringLiteral("the user is told, in plain words: \"%1\"").arg(notice.left(90)),
          notice.contains(AIPanel::tr("Context shortened to fit the model's context window.")) && !hasDigit(notice));
    delete panel;
}

// The "nums" connection (an SQLite file with 3000 rows) that D7 and G use;
// the only saved connection. Each section that needs it sets it up, so a
// section run alone (NP_AGENT_LOOP_ONLY) finds it too.
static bool setupNumsDb(const QString &ws) {
    const QString dbPath = ws + QStringLiteral("/nums.db");
    QFile::remove(dbPath);
    {
        QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("ctx_setup"));
        db.setDatabaseName(dbPath);
        db.open();
        QSqlQuery q(db);
        q.exec(QStringLiteral("CREATE TABLE t(id INTEGER, name TEXT, v REAL)"));
        db.transaction();
        for (int i = 0; i < 3000; ++i)
            q.exec(QStringLiteral("INSERT INTO t VALUES(%1, 'name %1', %2)").arg(i).arg(i * 1.25));
        db.commit();
        db.close();
    }
    QSqlDatabase::removeDatabase(QStringLiteral("ctx_setup"));
    DbConnections::Record rec;
    rec.name = QStringLiteral("nums");
    rec.driver = QStringLiteral("QSQLITE");
    rec.database = dbPath;
    return DbConnections::saveAll({rec});
}

// ═══════════════════════════════════════════════════════════════════════
// D7 — the same in Data mode: 25 query_sql rounds with ~2 KB results.
// ═══════════════════════════════════════════════════════════════════════
static void testLongDataTurn(const QString &ws) {
    std::printf("\n=== D7: 25 rounds of query_sql on 8192 end with an answer ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    check("connection saved", setupNumsDb(ws));

    MockOllama mock;
    check("mock server listening", mock.start());
    int seq = 0;
    mock.chatHandler = [&seq](const QJsonObject &body) -> QByteArray {
        if (!body.contains(QStringLiteral("tools")))
            return chatReply(QStringLiteral("FINAL ANSWER: the numbers"), QJsonArray());
        ++seq;
        return chatReply(QString(), QJsonArray{toolCall(
            "query_sql", QJsonObject{{"connection_name", "nums"},
                                     {"sql", QStringLiteral("SELECT * FROM t WHERE id >= %1 LIMIT 40")
                                                 .arg(seq * 40)}})});
    };
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setData(panel);
    QString errorSeen;
    QObject ctx;
    QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx,
                     [&](const QString &m) { errorSeen = m; });
    AIPanelTestAccess::send(panel, QStringLiteral("Look at the table in 25 steps."));
    check("the turn ended", waitForTurnEnd(panel, mock, 120000));
    const auto reqs = mock.chatRequests();
    int withTools = 0, okResults = 0;
    for (const auto &r : reqs) {
        if (r.body.contains("tools")) ++withTools;
        for (const QJsonValue &m : r.body.value("messages").toArray())
            if (m.toObject().value("role").toString() == "tool"
                && parseObj(m.toObject().value("content").toString()).value("ok").toBool())
                ++okResults;
    }
    std::printf("  [info] %d requests, %d with tools\n", int(reqs.size()), withTools);
    check("vacuity: the queries ran (successful results were sent)", okResults > 0);
    check(QStringLiteral("no error (\"%1\")").arg(errorSeen.left(80)), errorSeen.isEmpty());
    check("it ended with the model's answer",
          AIPanelTestAccess::lastAssistantText(panel).contains("FINAL ANSWER"));
    check(QStringLiteral("more than 15 rounds offered tools (%1)").arg(withTools), withTools > 15);
    const WireCheck wc = checkRequests(reqs);
    check(QStringLiteral("every request fits num_ctx with its reply limit %1").arg(wc.firstBad), wc.allFit);
    check("assistant/tool pairs intact in every request", wc.pairsOk);
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// D7b — a slow query_sql: the reply that carried the call finishes while the
// panel waits for the query in a local event loop. That wait must never run
// under the reply's own readyRead (a reply freed there crashed): the call is
// only recorded while the reply is read, and runs later from the event loop.
// The turn goes on once the query is done.
// ═══════════════════════════════════════════════════════════════════════
static void testSlowQueryReplyLifetime(const QString &ws) {
    std::printf("\n=== D7b: a slow query does not free the reply under its handler ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    // Reuses the "nums" connection saved by D7. Replies come 300 ms late,
    // so Qt emits downloadProgress right after the readyRead that carries
    // the call: on a reply freed during that readyRead, that is a crash.
    MockOllama mock;
    check("mock server listening", mock.start());
    mock.chatDelayMs = 300;
    int seq = 0;
    mock.chatHandler = [&seq](const QJsonObject &) -> QByteArray {
        // Text alongside the call: a reply finished early would be taken
        // as a complete (or cut-off) answer before the result exists.
        if (++seq <= 3)
            return chatReply(QStringLiteral("Let me count."), QJsonArray{toolCall(
                "query_sql", QJsonObject{{"connection_name", "nums"},
                                         {"sql", QStringLiteral(
                                             "WITH RECURSIVE c(x) AS (SELECT 1 UNION ALL SELECT x + 1 "
                                             "FROM c WHERE x < %1) SELECT count(*) AS n FROM c")
                                                     .arg(1500000 + seq)}})});
        return chatReply(QStringLiteral("SLOW DONE"), QJsonArray());
    };
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setData(panel);
    QString errorSeen;
    QObject ctx;
    QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx,
                     [&](const QString &m) { errorSeen = m; });
    // This slot runs after the panel's own (connected first), still on the
    // reader's call stack: the panel must only have recorded the call.
    int callsSeen = 0, onlyRecorded = 0, waitsSeen = 0;
    QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::toolCallReceived, &ctx,
                     [&](const QString &, const QString &, const QJsonObject &) {
        ++callsSeen;
        if (AIPanelTestAccess::queuedCalls(panel) > 0 && !AIPanelTestAccess::inDbQueryWait(panel))
            ++onlyRecorded;
    });
    // The wait runs inside the panel; a timer sees it from there.
    bool wasWaiting = false;
    QTimer poll;
    poll.setInterval(5);
    QObject::connect(&poll, &QTimer::timeout, &ctx, [&]() {
        const bool w = AIPanelTestAccess::inDbQueryWait(panel);
        if (w && !wasWaiting) ++waitsSeen;
        wasWaiting = w;
    });
    poll.start();
    AIPanelTestAccess::send(panel, QStringLiteral("Count slowly, three times."));
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < 120000 && AIPanelTestAccess::turnRunning(panel))
        QApplication::processEvents(QEventLoop::AllEvents, 20);
    poll.stop();
    check("the turn ended", !AIPanelTestAccess::turnRunning(panel));
    settle(100);
    check(QStringLiteral("vacuity: the queries were awaited (%1 waits seen)").arg(waitsSeen),
          waitsSeen >= 1);
    check(QStringLiteral("every call was only recorded on the reader's stack (%1 of %2)")
              .arg(onlyRecorded).arg(callsSeen),
          callsSeen == 3 && onlyRecorded == 3);
    const auto reqs = mock.chatRequests();
    const int okResults = reqs.isEmpty() ? 0 : okOutcomes(reqs.last().body);
    check(QStringLiteral("all three slow queries ran and were sent back (%1 requests, %2 ok)")
              .arg(reqs.size()).arg(okResults),
          reqs.size() == 4 && okResults == 3);
    check(QStringLiteral("no error (\"%1\")").arg(errorSeen.left(80)), errorSeen.isEmpty());
    check("it ended with the model's answer",
          AIPanelTestAccess::lastAssistantText(panel).contains("SLOW DONE"));
    check("no reply was reported as cut off", !AIPanelTestAccess::truncatedActive(panel));
    // Let any late event of the old replies arrive before teardown.
    settle(200);
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// D8 — small local windows (the model reports 4096 or 2048): plain Chat
// keeps its history; Coding answers after a read_file round; where the
// system prompt plus tool definitions cannot fit, the refusal says to use
// Chat mode (and never to raise a limit that does not bind). And where the
// user's Context limit binds, the advice to raise it is given.
// ═══════════════════════════════════════════════════════════════════════
static void testSmallWindows(const QString &ws) {
    std::printf("\n=== D8: 4096 / 2048 windows in Chat, Coding and Data ===\n");
    for (int window : {4096, 2048}) {
        // Plain Chat: two turns; the second carries the first.
        MockOllama mock;
        mock.start();
        mock.showReply = showWithWindow(window);
        mock.generateText = QStringLiteral("CHAT ANSWER with a few words in it");
        mock.chatHandler = [](const QJsonObject &) {
            return chatReply(QStringLiteral("CHAT ANSWER with a few words in it"), QJsonArray());
        };
        AIPanel *panel = makePanel(mock, ws);
        panel->show();
        AIPanelTestAccess::setPlainChat(panel);
        AIPanelTestAccess::send(panel, QStringLiteral("first question about apples"));
        check(QStringLiteral("%1 Chat: turn 1 answered").arg(window),
              waitUntil([&]() { return AIPanelTestAccess::lastAssistantText(panel).contains("CHAT ANSWER")
                                       && !AIPanelTestAccess::turnRunning(panel); }));
        AIPanelTestAccess::send(panel, QStringLiteral("second question"));
        check(QStringLiteral("%1 Chat: turn 2 answered").arg(window), waitForTurnEnd(panel, mock));
        const auto reqs = mock.chatRequests();
        bool hasHistory = false;
        if (!reqs.isEmpty())
            for (const QJsonValue &m : reqs.last().body.value("messages").toArray())
                if (m.toObject().value("content").toString().contains("first question about apples"))
                    hasHistory = true;
        check(QStringLiteral("%1 Chat: the second request still carries the first turn").arg(window),
              reqs.size() == 1 && hasHistory);
        check(QStringLiteral("%1 Chat: no context notice").arg(window),
              noticeText(panel, QStringLiteral("contextNotice")).isEmpty());
        const WireCheck wc = checkRequests(reqs);
        check(QStringLiteral("%1 Chat: requests fit %2").arg(window).arg(wc.firstBad), wc.allFit);
        delete panel;
    }
    struct Refuse { const char *name; int window; int userCap; bool data; bool agent; bool raise; };
    // A request offering tools must leave min(reserve, 1024) for the reply:
    // at 4096 the read-only tools and the prompt do not.
    const QVector<Refuse> refusals{
        {"4096 Coding", 4096, 0, false, false, false},
        {"2048 Coding", 2048, 0, false, false, false},
        {"4096 Data", 4096, 0, true, false, false},
        {"2048 Data", 2048, 0, true, false, false},
        {"4096 Agent", 4096, 0, false, true, false},
        // The user's limit binds (the model could do 131072): raising helps.
        {"Agent, limit 4096, model 131072", 131072, 4096, false, true, true},
    };
    for (const Refuse &c : refusals) {
        MockOllama mock;
        mock.start();
        mock.showReply = showWithWindow(c.window);
        mock.chatHandler = [](const QJsonObject &) { return chatReply(QStringLiteral("x"), QJsonArray()); };
        Config::instance().aiContextCap = c.userCap;
        AIPanel *panel = makePanel(mock, ws);
        panel->show();
        if (c.data) AIPanelTestAccess::setData(panel);
        else if (c.agent) AIPanelTestAccess::setAgent(panel);
        else AIPanelTestAccess::setCodingAsk(panel);
        QString refusal;
        QObject ctx;
        QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx,
                         [&](const QString &m) { refusal = m; });
        AIPanelTestAccess::send(panel, QStringLiteral("hello"));
        check(QStringLiteral("%1: refused, synchronously").arg(c.name), !refusal.isEmpty());
        check(QStringLiteral("%1: offers Chat mode").arg(c.name),
              refusal.contains(OllamaClient::tr("Switch to Chat mode (not Coding or Data), which sends no "
                                                "tool definitions.")));
        check(QStringLiteral("%1: %2 advice to raise the Context limit").arg(c.name)
                  .arg(c.raise ? "gives the" : "no"),
              refusal.contains(OllamaClient::tr("Raise the Context limit in AI Settings: the model is trained "
                                                "on %1 tokens.").arg(c.window)) == c.raise);
        check(QStringLiteral("%1: never blames a message that is short").arg(c.name),
              !refusal.contains(OllamaClient::tr("Send less with your message: a shorter question, or a "
                                                 "smaller selection or file.")));
        // The limit that binds is named: the user's own, or the model's.
        const QString limit = c.raise ? OllamaClient::tr("The window is your Context limit of %1 tokens.").arg(c.userCap)
                                      : OllamaClient::tr("The window is the model's own, %1 tokens.").arg(c.window);
        check(QStringLiteral("%1: names the limit (\"%2\")").arg(c.name, limit), refusal.contains(limit));
        Config::instance().aiContextCap = 0;
        delete panel;
    }
}

// ═══════════════════════════════════════════════════════════════════════
// D8b — a tool round that cannot leave its reply room with the tool
// definitions even with one result at its floor (ten reads at once on a
// 4600-token window) becomes the final, tool-less round instead of an
// error; a call in its reply is not run, and the user is told why.
// ═══════════════════════════════════════════════════════════════════════
static void testForcedFinalRound(const QString &ws) {
    std::printf("\n=== D8b: a round too big for tools becomes the final round ===\n");
    writeBigFiles(ws);
    MockOllama mock;
    mock.start();
    mock.showReply = showWithWindow(4600);
    mock.chatHandler = [](const QJsonObject &body) -> QByteArray {
        bool hasTool = false;
        for (const QJsonValue &m : body.value("messages").toArray())
            if (m.toObject().value("role").toString() == "tool") hasTool = true;
        if (!hasTool) {
            QJsonArray calls;
            for (int i = 0; i < 10; ++i)
                calls.append(toolCall("read_file", QJsonObject{{"path", QStringLiteral("big%1.txt").arg(1 + i % 6)},
                                                               {"offset", 1 + i * 100}}));
            return chatReply(QString(), calls);
        }
        // Answers, and tries one more call that must not run.
        return chatReply(QStringLiteral("FORCED ANSWER"),
                         QJsonArray{toolCall("list_dir", QJsonObject{{"path", "."}})});
    };
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setCodingAsk(panel);
    QString errorSeen;
    QObject ctx;
    QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx,
                     [&](const QString &m) { errorSeen = m; });
    AIPanelTestAccess::send(panel, QStringLiteral("Read these ten parts."));
    check("the turn ended", waitForTurnEnd(panel, mock));
    const auto reqs = mock.chatRequests();
    check(QStringLiteral("no error (\"%1\")").arg(errorSeen.left(80)), errorSeen.isEmpty());
    check("it ended with the model's answer",
          AIPanelTestAccess::lastAssistantText(panel).contains("FORCED ANSWER"));
    bool fullNote = false;
    int results = 0;
    if (reqs.size() >= 2)
        for (const QJsonValue &m : reqs.at(1).body.value("messages").toArray()) {
            const QJsonObject o = m.toObject();
            if (o.value("role").toString() == "system"
                && o.value("content").toString().contains("too long for the model's context"))
                fullNote = true;
            if (o.value("role").toString() == "tool") ++results;
        }
    check(QStringLiteral("two requests; the second has no tools and the note (%1 requests)").arg(reqs.size()),
          reqs.size() == 2 && !reqs.at(1).body.contains("tools") && fullNote);
    check(QStringLiteral("the final round still carries the results (%1)").arg(results), results == 10);
    const WireCheck wc = checkRequests(reqs);
    check(QStringLiteral("both requests fit %1").arg(wc.firstBad), wc.allFit && wc.pairsOk);
    bool notRun = false;
    for (const QString &a : AIPanelTestAccess::turnActions(panel))
        if (a.contains("not run")) notRun = true;
    check("a call in the final reply was not run", notRun);
    const QString notice = noticeText(panel, QStringLiteral("contextNotice"));
    check(QStringLiteral("the user is told why: \"%1\"").arg(notice.left(120)),
          notice.contains(AIPanel::tr("The turn grew too long to keep using tools, so the assistant was asked to answer with what it has.")) && !hasDigit(notice));
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// D8c — ten reads at once on a 5000-token window: one result at its floor
// fits with the tool round's reply room, ten do not. The round keeps tools;
// the results kept come first, the others are listed as not shown, and the
// reply keeps min(reserve, 1024).
// ═══════════════════════════════════════════════════════════════════════
static void testNotShownToolRound(const QString &ws) {
    std::printf("\n=== D8c: a tool round leaves out whole results to keep its reply room ===\n");
    writeBigFiles(ws);
    MockOllama mock;
    mock.start();
    mock.showReply = showWithWindow(5000);
    mock.chatHandler = [](const QJsonObject &body) -> QByteArray {
        bool hasTool = false;
        for (const QJsonValue &m : body.value("messages").toArray())
            if (m.toObject().value("role").toString() == "tool") hasTool = true;
        if (!hasTool) {
            QJsonArray calls;
            for (int i = 0; i < 10; ++i)
                calls.append(toolCall("read_file", QJsonObject{{"path", QStringLiteral("big%1.txt").arg(1 + i % 6)},
                                                               {"offset", 1 + i * 100}}));
            return chatReply(QString(), calls);
        }
        return chatReply(QStringLiteral("PARTIAL ANSWER"), QJsonArray());
    };
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setCodingAsk(panel);
    QString errorSeen;
    QObject ctx;
    QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx,
                     [&](const QString &m) { errorSeen = m; });
    AIPanelTestAccess::send(panel, QStringLiteral("Read these ten parts."));
    check("the turn ended", waitForTurnEnd(panel, mock));
    const auto reqs = mock.chatRequests();
    check(QStringLiteral("no error (\"%1\")").arg(errorSeen.left(80)), errorSeen.isEmpty());
    check(QStringLiteral("two requests (%1)").arg(reqs.size()), reqs.size() == 2);
    if (reqs.size() >= 2) {
        const QJsonObject body = reqs.at(1).body;
        int results = 0, calls = 0, listed = 0;
        bool said = false;
        for (const QJsonValue &m : body.value("messages").toArray()) {
            const QJsonObject o = m.toObject();
            const QString role = o.value("role").toString();
            if (role == "tool") ++results;
            if (role == "assistant") {
                calls += o.value("tool_calls").toArray().size();
                listed += o.value("content").toString().count(QStringLiteral(", not shown"));
            }
            if (role == "system" && o.value("content").toString().contains("could not be shown")
                && o.value("content").toString().contains("ask for less"))
                said = true;
        }
        const int reply = body.value("options").toObject().value("num_predict").toInt();
        check("the second request still offers tools", body.contains("tools"));
        check(QStringLiteral("some results kept, the rest listed (%1 kept, %2 listed)").arg(results).arg(listed),
              results >= 1 && results < 10 && results + listed == 10);
        check(QStringLiteral("every kept result has its call, no other (%1 calls)").arg(calls), calls == results);
        check("the model is told, and how to get them", said);
        check(QStringLiteral("the reply keeps >= 1024 (%1)").arg(reply), reply >= 1024);
        const WireCheck wc = checkRequests(reqs);
        check(QStringLiteral("both requests fit %1").arg(wc.firstBad), wc.allFit && wc.pairsOk);
    }
    check("it ended with the model's answer",
          AIPanelTestAccess::lastAssistantText(panel).contains("PARTIAL ANSWER"));
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// D9 — OpenAI-compatible final round: tool_choice "none" still sends the
// tool definitions, so they are counted; with max_tokens, every request
// fits the reported window (servers reject prompt + max_tokens > window).
// ═══════════════════════════════════════════════════════════════════════
static void testOpenAiFinalRoundBudget(const QString &ws) {
    std::printf("\n=== D9: OpenAI final round counts the tool definitions ===\n");
    writeBigFiles(ws);
    MockOllama mock;
    mock.start();
    const int window = 9000;
    mock.modelsReply = QByteArray(R"({"object":"list","data":[{"id":"mock-model","context_length":)")
                       + QByteArray::number(window) + "}]}";
    int seq = 0;
    mock.openAiHandler = [&seq](const QJsonObject &body) -> QByteArray {
        if (body.value("tool_choice").toString() == QLatin1String("none"))
            return sseReply(QStringLiteral("FINAL"), QString(), QJsonObject(), QString());
        ++seq;
        return sseReply(QString(), QStringLiteral("read_file"),
                        QJsonObject{{"path", QStringLiteral("big%1.txt").arg(1 + seq % 6)},
                                    {"offset", 1 + seq * 7}},
                        QStringLiteral("call_%1").arg(seq));
    };
    AIPanel *panel = makePanel(mock, ws, /*openAiCompat=*/true);
    panel->show();
    AIPanelTestAccess::setCodingAsk(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("Read and read."));
    check("the turn ended", waitForTurnEnd(panel, mock, 120000));
    const auto reqs = mock.chatRequests();
    int noneCount = 0;
    for (const auto &r : reqs)
        if (r.body.value("tool_choice").toString() == QLatin1String("none")) ++noneCount;
    check(QStringLiteral("vacuity: one final round with tool_choice none (%1)").arg(noneCount),
          noneCount == 1 && !reqs.last().body.value("tools").toArray().isEmpty());
    const WireCheck all = checkRequests(reqs, window);
    const WireCheck last = checkRequests(reqs.mid(reqs.size() - 1), window);
    check(QStringLiteral("final round: messages + tools + max_tokens <= %1 (%2)")
              .arg(window).arg(last.maxPromptPlusReply),
          last.allFit);
    check(QStringLiteral("every round fits %1").arg(all.firstBad), all.allFit);
    check("the answer ended the turn", AIPanelTestAccess::lastAssistantText(panel).contains("FINAL"));
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// D10 — a large non-read_file result (list_dir of a big folder) is cut when
// it is inserted; the cut is reported to the user like any other.
// ═══════════════════════════════════════════════════════════════════════
static void testInsertionCutReported(const QString &ws) {
    std::printf("\n=== D10: a cut made when a result is inserted is reported ===\n");
    QDir(ws).mkpath(QStringLiteral("many"));
    for (int i = 0; i < 1500; ++i) {
        QFile f(ws + QStringLiteral("/many/a_rather_long_file_name_number_%1.txt").arg(i));
        f.open(QIODevice::WriteOnly);
        f.write("x");
    }
    MockOllama mock;
    mock.start();
    int seq = 0;
    mock.chatHandler = [&seq](const QJsonObject &) -> QByteArray {
        if (++seq == 1)
            return chatReply(QString(), QJsonArray{toolCall("list_dir", QJsonObject{{"path", "many"}})});
        return chatReply(QStringLiteral("LISTED"), QJsonArray());
    };
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setCodingAsk(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("What is in many/?"));
    check("the turn ended", waitForTurnEnd(panel, mock));
    const auto reqs = mock.chatRequests();
    bool cut = false;
    if (reqs.size() >= 2)
        for (const QJsonValue &m : reqs.at(1).body.value("messages").toArray())
            if (m.toObject().value("role").toString() == "tool"
                && parseObj(m.toObject().value("content").toString()).value("truncated_by_host").toBool())
                cut = true;
    check("vacuity: the list_dir result was cut at insertion", cut);
    const QString notice = noticeText(panel, QStringLiteral("contextNotice"));
    check(QStringLiteral("the user is told: \"%1\"").arg(notice.left(90)),
          notice.contains(AIPanel::tr("Large tool results were cut.")));
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// D11 — a read_file of a JSON-heavy file (quotes escape twice) at read_file's
// own cap on the default window is not cut again when it is inserted, and no
// notice is shown for it.
// ═══════════════════════════════════════════════════════════════════════
static void testReadFileNotCutTwice(const QString &ws) {
    std::printf("\n=== D11: read_file at its own cap is not cut again at insertion ===\n");
    {
        QFile f(ws + QStringLiteral("/data.json"));
        f.open(QIODevice::WriteOnly);
        for (int i = 0; i < 3000; ++i)
            f.write(QByteArray("{\"a\":\"b\",\"c\":\"d\",\"e\":\"f\",\"g\":\"h\"}\n"));
    }
    MockOllama mock;
    mock.start();
    int seq = 0;
    mock.chatHandler = [&seq](const QJsonObject &) -> QByteArray {
        if (++seq == 1)
            return chatReply(QString(), QJsonArray{toolCall("read_file", QJsonObject{{"path", "data.json"}})});
        return chatReply(QStringLiteral("READ"), QJsonArray());
    };
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setCodingAsk(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("What is in data.json?"));
    check("the turn ended", waitForTurnEnd(panel, mock));
    const auto reqs = mock.chatRequests();
    bool shaped = false, wrapped = false;
    if (reqs.size() >= 2)
        for (const QJsonValue &m : reqs.at(1).body.value("messages").toArray()) {
            if (m.toObject().value("role").toString() != "tool") continue;
            const QJsonObject o = parseObj(m.toObject().value("content").toString());
            if (o.contains("truncated_by_host")) wrapped = true;
            if (o.value("result").toObject().value("truncated").toBool()) shaped = true;
        }
    check("vacuity: read_file itself cut the file (truncated, with next_offset)", shaped || wrapped);
    check("the result was not cut a second time at insertion", shaped && !wrapped);
    check("no context notice for it", noticeText(panel, QStringLiteral("contextNotice")).isEmpty());
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// D12 — OpenAI-compatible tool round: the stats of the reply that carried
// the tool call are reported as they were, even though finished() starts
// the next round (which resets the per-request values) before they are read.
// ═══════════════════════════════════════════════════════════════════════
static void testOpenAiStatsAfterFinished(const QString &ws) {
    std::printf("\n=== D12: OpenAI stats are read before finished() starts the next round ===\n");
    MockOllama mock;
    mock.start();
    int seq = 0;
    mock.openAiHandler = [&seq](const QJsonObject &) -> QByteArray {
        if (++seq == 1) {
            QByteArray out = sse(QJsonObject{{"usage", QJsonObject{{"prompt_tokens", 111},
                                                                   {"completion_tokens", 7}}}});
            return out + sseReply(QStringLiteral("looking"), QStringLiteral("list_dir"),
                                  QJsonObject{{"path", "."}}, QStringLiteral("call_1"));
        }
        return sse(QJsonObject{{"usage", QJsonObject{{"prompt_tokens", 222}, {"completion_tokens", 9}}}})
               + sseReply(QStringLiteral("DONE"), QString(), QJsonObject(), QString());
    };
    AIPanel *panel = makePanel(mock, ws, /*openAiCompat=*/true);
    AIPanelTestAccess::setCodingAsk(panel);
    QVector<int> prompts;
    QObject ctx;
    QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::responseStats, &ctx,
                     [&](int p, int, qint64) { prompts.append(p); });
    AIPanelTestAccess::send(panel, QStringLiteral("List it."));
    check("the turn ended", waitForTurnEnd(panel, mock));
    QStringList seen;
    for (int p : prompts) seen << QString::number(p);
    check(QStringLiteral("stats of the tool-call reply kept (seen: %1)").arg(seen.join(",")),
          !prompts.isEmpty() && prompts.first() == 111);
    check("stats of the answer reported too", prompts.contains(222));
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// K — the estimate learns from the server: a reported prompt size larger
// than the estimate raises a per-(backend, server, model) factor that every
// later fit multiplies its estimates by; never below 1, at most 3, kept
// when the model's details are asked again (reset by a new digest, or by
// the user's Refresh of the model list: K2; it never comes down: K3).
// ═══════════════════════════════════════════════════════════════════════
static int sentEstimate(const QJsonObject &body) {
    int e = AiContextBudget::estimateMessagesTokens(body.value("messages").toArray());
    if (body.contains("tools")) e += AiContextBudget::estimateJsonTokens(body.value("tools").toArray());
    return e;
}

static void testEstimateFactor(const QString &) {
    std::printf("\n=== K: reported prompt sizes correct the estimate, per model ===\n");
    MockOllama mock;
    check("mock server listening", mock.start());
    double ratio = 2.0;
    mock.showReply = showWithWindow(8192);
    // Like Ollama: the count is the tokenizer's, and never more than the
    // num_ctx the request was sent with (a longer prompt is cut to it).
    mock.chatHandler = [&ratio](const QJsonObject &body) {
        const int numCtx = body.value("options").toObject().value("num_ctx").toInt();
        const int counted = int(ratio * sentEstimate(body));
        return chatReply(QStringLiteral("ok"), QJsonArray(),
                         QJsonObject{{"prompt_eval_count", numCtx > 0 ? qMin(counted, numCtx) : counted}});
    };
    OllamaClient client;
    client.setBackend(OllamaClient::Ollama);
    client.setBaseUrl(mock.url());
    auto history = [](int exchanges) {
        QJsonArray prior;
        for (int i = 0; i < exchanges; ++i) {
            prior.append(QJsonObject{{"role", "user"}, {"content", QStringLiteral("question %1 ").arg(i) + QString(1200, 'q').replace(QStringLiteral("qqqq"), QStringLiteral("word "))}});
            prior.append(QJsonObject{{"role", "assistant"}, {"content", QStringLiteral("answer %1 ").arg(i) + QString(1200, 'a').replace(QStringLiteral("aaaa"), QStringLiteral("text "))}});
        }
        return prior;
    };
    const QJsonArray longPrior = history(30);   // more than the window holds
    const QJsonArray shortPrior = history(4);   // counted whole, even at twice the estimate
    auto ask = [&](const QString &model, const QJsonArray &prior) {
        client.setModel(model);
        AiContextBudget::ReportedWindow w;
        w.trained = 8192;
        client.setReportedWindow(model, w);
        const int before = mock.chatRequests().size();
        QEventLoop loop;
        bool done = false;  // the signal can come inside the call, before exec()
        QTimer::singleShot(10000, &loop, &QEventLoop::quit);
        QObject ctx;
        QObject::connect(&client, &OllamaClient::finished, &ctx, [&](const QString &) { done = true; loop.quit(); });
        QObject::connect(&client, &OllamaClient::error, &ctx, [&](const QString &) { done = true; loop.quit(); });
        client.generate(QStringLiteral("and now?"), QStringLiteral("You answer."), false, QStringList(),
                        QJsonArray(), prior);
        if (!done) loop.exec();
        settle(50);
        const auto reqs = mock.chatRequests();
        return reqs.size() > before ? reqs.last().body : QJsonObject();
    };
    const QJsonObject learn = ask(QStringLiteral("model-a"), shortPrior);
    check(QStringLiteral("model-a: the factor follows the report (%1; estimate %2, window 8192)")
              .arg(client.estimateFactor("model-a")).arg(sentEstimate(learn)),
          qAbs(client.estimateFactor("model-a") - 2.0) < 0.01);
    // model-b has learned nothing: what a long conversation keeps without a factor.
    check("another model starts from 1", client.estimateFactor("model-b") == 1.0);
    const int kept1 = sentEstimate(ask(QStringLiteral("model-b"), longPrior));
    const QJsonObject second = ask(QStringLiteral("model-a"), longPrior);
    const int kept2 = sentEstimate(second);
    const int reply2 = second.value("options").toObject().value("num_predict").toInt();
    check(QStringLiteral("model-a: a long conversation keeps about half of model-b's (%1 -> %2 tokens)").arg(kept1).arg(kept2),
          kept1 > 2000 && kept2 >= kept1 * 4 / 10 && kept2 <= kept1 * 6 / 10);
    check(QStringLiteral("model-a: twice its estimate still leaves the reply its room (2 x %1 + %2 <= 8192)")
              .arg(kept2).arg(reply2),
          2 * kept2 + reply2 <= 8192 && reply2 >= 1024);
    // A server counting fewer tokens than the estimate never lowers it.
    ratio = 0.5;
    ask(QStringLiteral("model-c"), shortPrior);
    check(QStringLiteral("never below 1 (%1)").arg(client.estimateFactor("model-c")),
          client.estimateFactor("model-c") == 1.0);
    // At most 3.
    ratio = 10.0;
    ask(QStringLiteral("model-d"), history(2));
    check(QStringLiteral("at most 3 (%1)").arg(client.estimateFactor("model-d")),
          client.estimateFactor("model-d") == 3.0);
    // Asking the model's details again keeps what was learned: the answer
    // says nothing of the tokenizer (a new digest in the model list resets
    // it, test P).
    {
        QEventLoop loop;
        bool done = false;  // the signal can come inside the call, before exec()
        QTimer::singleShot(10000, &loop, &QEventLoop::quit);
        QObject ctx;
        QObject::connect(&client, &OllamaClient::modelCapabilitiesLoaded, &ctx,
                         [&](const QString &, const QStringList &, const QString &) { done = true; loop.quit(); });
        QObject::connect(&client, &OllamaClient::modelCapabilitiesError, &ctx,
                         [&](const QString &, const QString &, const QString &) { done = true; loop.quit(); });
        client.setModel(QStringLiteral("model-a"));
        client.showModel(QStringLiteral("model-a"));
        if (!done) loop.exec();
    }
    check(QStringLiteral("model-a: kept when its details are asked again (%1)").arg(client.estimateFactor("model-a")),
          qAbs(client.estimateFactor("model-a") - 2.0) < 0.01);
    check("model-d keeps its own", client.estimateFactor("model-d") == 3.0);
    // Another server, same model name: its own factor.
    client.setBaseUrl(QStringLiteral("http://127.0.0.1:1"));
    check("another server starts from 1", client.estimateFactor("model-d") == 1.0);
}

// ═══════════════════════════════════════════════════════════════════════
// L — switching model, backend or server mid-turn ends the turn like a mode
// switch: nothing of it goes on, on the old server or on a new one. A mode
// or segment switch with only an approval card left (the stream ended)
// ends the turn too: no bubble, Stop off.
// ═══════════════════════════════════════════════════════════════════════
static void testSwitchMidTurn(const QString &ws) {
    std::printf("\n=== L: a model, server or mode switch mid-turn ends the turn ===\n");
    writeBigFiles(ws);
    auto readThenAnswer = [](const QJsonObject &body) -> QByteArray {
        bool hasTool = false;
        for (const QJsonValue &m : body.value("messages").toArray())
            if (m.toObject().value("role").toString() == "tool") hasTool = true;
        if (!hasTool)
            return chatReply(QString(), QJsonArray{toolCall("read_file", QJsonObject{{"path", "big1.txt"}})});
        return chatReply(QStringLiteral("OLD TURN ANSWER"), QJsonArray());
    };
    {
        // A model picked in the dropdown while the first reply is awaited.
        MockOllama mock;
        mock.start();
        mock.chatDelayMs = 600;
        mock.chatHandler = readThenAnswer;
        AIPanel *panel = makePanel(mock, ws);
        panel->show();
        AIPanelTestAccess::setCodingAsk(panel);
        AIPanelTestAccess::send(panel, QStringLiteral("What is in big1.txt?"));
        check("model switch: the request went out", waitUntil([&]() { return mock.chatRequests().size() == 1; }, 5000));
        check("model switch: vacuity, the turn is running", AIPanelTestAccess::turnRunning(panel));
        AIPanelTestAccess::pickModel(panel, QStringLiteral("other-model"));
        check("model switch: the turn ended at once (no bubble, Stop off)",
              !AIPanelTestAccess::turnRunning(panel) && !AIPanelTestAccess::bubbleOpen(panel)
                  && !AIPanelTestAccess::stopEnabled(panel));
        settle(1500);
        check(QStringLiteral("model switch: nothing more was sent (%1 requests)").arg(mock.chatRequests().size()),
              mock.chatRequests().size() == 1);
        check("model switch: the old turn's answer never arrived",
              !AIPanelTestAccess::lastAssistantText(panel).contains("OLD TURN ANSWER"));
        delete panel;
    }
    {
        // The client is pointed at another server (what a backend switch
        // does) while the first reply is awaited; that reply carries a tool
        // call. Its result must reach neither server.
        MockOllama a, b;
        a.start();
        b.start();
        a.chatDelayMs = 600;
        a.chatHandler = readThenAnswer;
        b.chatHandler = readThenAnswer;
        AIPanel *panel = makePanel(a, ws);
        panel->show();
        AIPanelTestAccess::setCodingAsk(panel);
        AIPanelTestAccess::send(panel, QStringLiteral("What is in big1.txt?"));
        check("server switch: the request went out", waitUntil([&]() { return a.chatRequests().size() == 1; }, 5000));
        AIPanelTestAccess::client(panel)->setBaseUrl(b.url());
        waitUntil([&]() { return !AIPanelTestAccess::turnRunning(panel); }, 8000);
        settle(800);
        check(QStringLiteral("server switch: the new server received nothing of the old turn (%1 requests)")
                  .arg(b.chatRequests().size()),
              b.chatRequests().isEmpty());
        check(QStringLiteral("server switch: the old server got no continuation (%1 requests)").arg(a.chatRequests().size()),
              a.chatRequests().size() == 1);
        check("server switch: the turn ended (no bubble, Stop off)",
              !AIPanelTestAccess::turnRunning(panel) && !AIPanelTestAccess::stopEnabled(panel));
        delete panel;
    }
    struct Sw { const char *name; bool segment; };
    for (const Sw &sw : {Sw{"mode switch", false}, Sw{"segment switch", true}}) {
        // Agent: the reply asks for a write and ends; the card waits. Then
        // the user switches away.
        MockOllama mock;
        mock.start();
        mock.chatHandler = [](const QJsonObject &body) -> QByteArray {
            bool hasTool = false;
            for (const QJsonValue &m : body.value("messages").toArray())
                if (m.toObject().value("role").toString() == "tool") hasTool = true;
            if (!hasTool)
                return chatReply(QStringLiteral("Writing it."), QJsonArray{toolCall(
                    "write_file", QJsonObject{{"path", "switched/never.txt"}, {"content", "never written"}})});
            return chatReply(QStringLiteral("OLD TURN ANSWER"), QJsonArray());
        };
        AIPanel *panel = makePanel(mock, ws);
        panel->show();
        AIPanelTestAccess::setAgent(panel);
        AIPanelTestAccess::send(panel, QStringLiteral("Write the file."));
        const bool card = waitUntil([&]() { return AIPanelTestAccess::openApprovals(panel) > 0; }, 8000);
        settle(300);  // the stream has ended; only the card is left
        const QString tag = QString::fromLatin1(sw.name) + QStringLiteral(": ");
        check(tag + "vacuity: a card waits for the user", card && mock.chatRequests().size() == 1);
        if (sw.segment) AIPanelTestAccess::setSegmentAsk(panel);
        else AIPanelTestAccess::setPlainChat(panel);
        settle(300);
        check(tag + "the card is gone", AIPanelTestAccess::openApprovals(panel) == 0);
        check(tag + "the turn ended (no bubble, Stop off)",
              !AIPanelTestAccess::turnRunning(panel) && !AIPanelTestAccess::bubbleOpen(panel)
                  && !AIPanelTestAccess::stopEnabled(panel));
        settle(500);
        check(QStringLiteral("%1nothing more was sent (%2 requests)").arg(tag).arg(mock.chatRequests().size()),
              mock.chatRequests().size() == 1);
        check(tag + "nothing was written", !QFileInfo::exists(ws + "/switched/never.txt"));
        delete panel;
    }
}

// ═══════════════════════════════════════════════════════════════════════
// F1 — an Ollama NDJSON frame split across two network reads is kept, at
// every byte boundary (also inside a multi-byte character), and end to end.
// ═══════════════════════════════════════════════════════════════════════
static void testNdjsonSplitFrames(const QString &ws) {
    std::printf("\n=== F1: an NDJSON frame split across reads is not lost ===\n");
    const QString text = QString::fromUtf8("h\xC3\xA9llo w\xC3\xB6rld \xE6\xBC\xA2");
    const QByteArray data = chatReply(text, QJsonArray());
    const QList<QByteArray> whole = data.left(data.size() - 1).split('\n');
    int bad = 0;
    for (int k = 0; k <= data.size(); ++k) {
        QByteArray carry;
        QList<QByteArray> got = OllamaClient::takeNdjsonLines(carry, data.left(k));
        got += OllamaClient::takeNdjsonLines(carry, data.mid(k));
        if (got != whole || !carry.isEmpty()) ++bad;
    }
    check(QStringLiteral("every one of %1 split points keeps both frames intact (%2 bad)")
              .arg(data.size() + 1).arg(bad),
          bad == 0);
    QByteArray carry;
    check("a last line without a newline waits in the carry",
          OllamaClient::takeNdjsonLines(carry, "{\"a\":1}").isEmpty() && carry == "{\"a\":1}");
    {
        // The line cap holds however the line arrives: whole in one read,
        // ended inside a later read, or still open.
        const QByteArray big(OllamaClient::kMaxStreamLine + 1, 'x');
        bool tooLongWhole = false, tooLongEnded = false, tooLongOpen = false, fine = true;
        QByteArray c1, c2, c3, c4;
        OllamaClient::takeNdjsonLines(c1, "{}\n" + big + "\n{}\n", &tooLongWhole);
        OllamaClient::takeNdjsonLines(c2, big.left(10), nullptr);
        OllamaClient::takeNdjsonLines(c2, big.mid(10) + "\n", &tooLongEnded);
        OllamaClient::takeNdjsonLines(c3, "{}\n" + big, &tooLongOpen);
        OllamaClient::takeNdjsonLines(c4, "{}\n{}\n", &fine);
        check(QStringLiteral("a line over %1 MB is refused whole (%2), ended later (%3) and open (%4); "
                             "short lines pass (%5)")
                  .arg(OllamaClient::kMaxStreamLine / (1024 * 1024))
                  .arg(tooLongWhole).arg(tooLongEnded).arg(tooLongOpen).arg(!fine),
              tooLongWhole && tooLongEnded && tooLongOpen && !fine);
    }

    const int firstNl = data.indexOf('\n');
    const int inE = data.indexOf("\xC3\xA9") + 1;  // between the two bytes of the e-acute
    struct Cut { const char *name; int at; };
    const Cut cuts[] = {{"inside a 2-byte character", inE},
                        {"just before the newline", firstNl},
                        {"inside the done frame", firstNl + 20}};
    for (const Cut &c : cuts) {
        MockOllama mock;
        mock.start();
        mock.chatHandler = [data](const QJsonObject &) { return data; };
        const int at = c.at;
        mock.splitAt = [at](const QJsonObject &) { return at; };
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        AIPanelTestAccess::send(panel, QStringLiteral("hello"));
        check(QStringLiteral("split %1: the turn ended").arg(c.name), waitForTurnEnd(panel, mock));
        const QString got = AIPanelTestAccess::lastAssistantText(panel);
        check(QStringLiteral("split %1: the whole reply arrived (\"%2\")").arg(c.name, got),
              got == text);
        delete panel;
    }
}

// ═══════════════════════════════════════════════════════════════════════
// F2 — the replayed assistant tool call: on the OpenAI-compatible wire
// function.arguments is a JSON string, on Ollama's wire an object. Checked
// on the exact bytes sent.
// ═══════════════════════════════════════════════════════════════════════
static QByteArray squeezeJson(const QByteArray &in) {
    QByteArray out;
    bool inStr = false, esc = false;
    for (const char c : in) {
        if (inStr) {
            out += c;
            if (esc) esc = false;
            else if (c == '\\') esc = true;
            else if (c == '"') inStr = false;
        } else if (c == '"') {
            inStr = true;
            out += c;
        } else if (c != ' ' && c != '\n' && c != '\r' && c != '\t') {
            out += c;
        }
    }
    return out;
}

static void testReplayedArgumentsShape(const QString &ws) {
    std::printf("\n=== F2: replayed tool-call arguments: string (OpenAI), object (Ollama) ===\n");
    const QJsonObject args{{"path", "."}, {"n", 1}};
    for (const bool oa : {false, true}) {
        const QString wire = oa ? QStringLiteral("OpenAI-compatible") : QStringLiteral("Ollama");
        MockOllama mock;
        mock.start();
        int seq = 0;
        mock.chatHandler = [&seq, args](const QJsonObject &) {
            return ++seq == 1 ? chatReply(QString(), QJsonArray{toolCall("list_dir", args)})
                              : chatReply(QStringLiteral("done"), QJsonArray());
        };
        mock.openAiHandler = [&seq, args](const QJsonObject &) {
            return ++seq == 1 ? sseReply(QString(), QStringLiteral("list_dir"), args,
                                         QStringLiteral("call_1"))
                              : sseReply(QStringLiteral("done"), QString(), QJsonObject(), QString());
        };
        AIPanel *panel = makePanel(mock, ws, oa);
        AIPanelTestAccess::setCodingAsk(panel);
        AIPanelTestAccess::send(panel, QStringLiteral("list it"));
        check(wire + ": the turn ended", waitForTurnEnd(panel, mock));
        const auto reqs = mock.chatRequests();
        check(wire + ": two requests", reqs.size() == 2);
        // The body is sent indented: drop the layout whitespace (outside
        // strings) and compare the rest byte for byte.
        const QByteArray raw = squeezeJson(reqs.size() == 2 ? reqs[1].raw : QByteArray());
        const QByteArray want = oa
            ? QByteArray(R"("function":{"arguments":"{\"n\":1,\"path\":\".\"}","name":"list_dir"})")
            : QByteArray(R"("function":{"arguments":{"n":1,"path":"."},"name":"list_dir"})");
        check(wire + ": the continuation carries " + QString::fromUtf8(want), raw.contains(want));
        int wrongShape = 0;
        for (const QJsonValue &m : QJsonDocument::fromJson(raw).object().value("messages").toArray())
            for (const QJsonValue &c : m.toObject().value("tool_calls").toArray()) {
                const QJsonValue a = c.toObject().value("function").toObject().value("arguments");
                if (oa ? !a.isString() : !a.isObject()) ++wrongShape;
            }
        check(wire + QStringLiteral(": no replayed call has the other shape (%1)").arg(wrongShape),
              wrongShape == 0);
        delete panel;
    }
}

// ═══════════════════════════════════════════════════════════════════════
// G — the user acts while a query_sql runs (Send, Stop) or the connection
// drops, on both wires and every frame shape the servers send. A turn is
// never cross-wired (an old result in a new question's request), never
// hangs, and Stop leaves nothing open.
// ═══════════════════════════════════════════════════════════════════════
static QJsonObject slowCountCall() {
    return QJsonObject{{"connection_name", "nums"},
                       {"sql", QStringLiteral("WITH RECURSIVE c(x) AS (SELECT 1 UNION ALL "
                                              "SELECT x + 1 FROM c WHERE x < 4000000) "
                                              "SELECT count(*) AS n FROM c")}};
}

// Ollama frame shapes: "split" (text + tool_calls, done:false; then done),
// "single" (tool_calls and done:true in one frame), "modern" (text frame,
// then an empty-content tool_calls frame, then done), "nodone" (text +
// tool_calls, the stream ends without a done frame), "nodone-empty" (the
// same with empty content).
static QByteArray shapedOllama(const QString &shape, const QString &text, const QJsonArray &calls) {
    auto frame = [](const QJsonObject &msg, bool done) {
        QJsonObject o{{"message", msg}, {"done", done}};
        if (done) {
            o["done_reason"] = "stop";
            o["prompt_eval_count"] = 100;
            o["eval_count"] = 5;
        }
        return ndjson(o);
    };
    const QJsonObject doneMsg{{"role", "assistant"}, {"content", ""}};
    if (calls.isEmpty()) return chatReply(text, QJsonArray());
    if (shape == "single")
        return frame(QJsonObject{{"role", "assistant"}, {"content", ""}, {"tool_calls", calls}}, true);
    if (shape == "nodone")
        return frame(QJsonObject{{"role", "assistant"}, {"content", text}, {"tool_calls", calls}}, false);
    if (shape == "nodone-empty")
        return frame(QJsonObject{{"role", "assistant"}, {"content", ""}, {"tool_calls", calls}}, false);
    if (shape == "modern")
        return frame(QJsonObject{{"role", "assistant"}, {"content", text}}, false)
               + frame(QJsonObject{{"role", "assistant"}, {"content", ""}, {"tool_calls", calls}}, false)
               + frame(doneMsg, true);
    return chatReply(text, calls);  // "split"
}

// OpenAI shapes: "standard" (deltas, finish_reason tool_calls, [DONE]) and
// "nodone" (the deltas only: no finish_reason, no [DONE]).
static QByteArray shapedSse(const QString &shape, const QString &text, const QString &tool,
                            const QJsonObject &args) {
    if (tool.isEmpty() || shape == "standard") return sseReply(text, tool, args, "call_1");
    QByteArray out = sse(QJsonObject{{"choices", QJsonArray{QJsonObject{
        {"index", 0}, {"delta", QJsonObject{{"role", "assistant"}, {"content", text}}}}}}});
    QJsonObject fn{{"name", tool},
                   {"arguments", QString::fromUtf8(QJsonDocument(args).toJson(QJsonDocument::Compact))}};
    out += sse(QJsonObject{{"choices", QJsonArray{QJsonObject{
        {"index", 0}, {"delta", QJsonObject{{"tool_calls", QJsonArray{QJsonObject{
            {"index", 0}, {"id", "call_1"}, {"type", "function"}, {"function", fn}}}}}}}}}});
    return out;
}

static int toolResultsOf(const QJsonObject &body, const QString &needle = QString()) {
    int n = 0;
    for (const QJsonValue &m : body.value("messages").toArray()) {
        const QJsonObject o = m.toObject();
        if (o.value("role").toString() == "tool"
                && (needle.isEmpty() || o.value("content").toString().contains(needle)))
            ++n;
    }
    return n;
}
static QString lastUserOfBody(const QJsonObject &body) {
    QString last;
    for (const QJsonValue &m : body.value("messages").toArray())
        if (m.toObject().value("role").toString() == "user")
            last = m.toObject().value("content").toString();
    return last;
}
static QString lastUserOf(const MockOllama::Request &r) {
    QString last;
    for (const QJsonValue &m : r.body.value("messages").toArray())
        if (m.toObject().value("role").toString() == "user")
            last = m.toObject().value("content").toString();
    return last;
}
static int toolMsgsOf(const MockOllama::Request &r) {
    int n = 0;
    for (const QJsonValue &m : r.body.value("messages").toArray())
        n += m.toObject().value("role").toString() == "tool"
             || !m.toObject().value("tool_calls").toArray().isEmpty();
    return n;
}

static void testActDuringToolWait(const QString &ws) {
    std::printf("\n=== G: Send / Stop / connection drop while a query runs ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    // Its own "nums" connection: run alone, no earlier section made it.
    check("G: the nums connection is saved", setupNumsDb(ws));
    struct Shape { bool oa; const char *name; };
    const Shape shapes[] = {{false, "split"}, {false, "single"}, {false, "modern"},
                            {false, "nodone"}, {false, "nodone-empty"},
                            {true, "standard"}, {true, "nodone"}};
    const char *modes[] = {"none", "send", "stop", "drop"};
    for (const Shape &sh : shapes) {
        for (const char *mode : modes) {
            const QString shape = QString::fromLatin1(sh.name);
            const QString m = QString::fromLatin1(mode);
            const QString tag = QStringLiteral("%1 %2, %3:").arg(sh.oa ? "OpenAI" : "Ollama", shape, m);
            // Threaded mock: the wait processes network events, and a drop
            // must reach the panel during it.
            step(tag + QStringLiteral(" starting the mock server"));
            MockOllama mock;
            mock.start(/*ownThread=*/true);
            auto answer = [shape, sh](const QJsonObject &body) -> QByteArray {
                QString last;
                int tools = 0;
                for (const QJsonValue &v : body.value("messages").toArray()) {
                    const QJsonObject o = v.toObject();
                    if (o.value("role").toString() == "user") last = o.value("content").toString();
                    if (o.value("role").toString() == "tool") ++tools;
                }
                const bool first = last.contains("first") && tools == 0;
                const QString text = first ? QStringLiteral("Let me count.")
                                   : last.contains("second") && tools == 0
                                       ? QStringLiteral("SECOND ANSWER")
                                       : QStringLiteral("ANSWER AFTER %1 TOOL RESULTS").arg(tools);
                if (sh.oa)
                    return shapedSse(shape, text, first ? QStringLiteral("query_sql") : QString(),
                                     slowCountCall());
                return shapedOllama(shape, text,
                                    first ? QJsonArray{toolCall("query_sql", slowCountCall())}
                                          : QJsonArray());
            };
            mock.chatHandler = answer;
            mock.openAiHandler = answer;
            if (m == "drop") {
                // Cut the first reply after its tool-call frame(s): before
                // the done frame / [DONE], while the panel waits.
                mock.splitDelayMs = 300;
                mock.splitAt = [answer, sh](const QJsonObject &body) {
                    const QByteArray all = answer(body);
                    if (!lastUserOfBody(body).contains("first") || toolResultsOf(body) > 0) return -1;
                    const int cut = sh.oa ? all.indexOf("data: [DONE]") : all.indexOf("\"done\":true");
                    if (cut < 0) return int(all.size());
                    const int at = sh.oa ? cut : int(all.lastIndexOf('\n', cut) + 1);
                    return at > 0 ? at : int(all.size());  // done in the only frame
                };
                mock.dropAfterSplit = [](const QJsonObject &body) {
                    return lastUserOfBody(body).contains("first") && toolResultsOf(body) == 0;
                };
            }
            step(tag + QStringLiteral(" making the panel"));
            AIPanel *panel = makePanel(mock, ws, sh.oa);
            panel->show();
            AIPanelTestAccess::setData(panel);
            QObject ctx;
            QString errorSeen;
            int finishedAfterStop = 0;
            bool stopped = false, acted = false, stopWasEnabled = false;
            QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx,
                             [&](const QString &e) { errorSeen = e; });
            QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::finished, &ctx,
                             [&](const QString &) { finishedAfterStop += stopped; });
            QElapsedTimer clock;
            clock.start();
            qint64 actedAt = -1, waitEndedAt = -1;
            bool sawWait = false;
            QTimer poll;
            poll.setInterval(5);
            QObject::connect(&poll, &QTimer::timeout, &ctx, [&]() {
                const bool w = AIPanelTestAccess::inDbQueryWait(panel);
                if (w) sawWait = true;
                if (w && !acted && (m == "send" || m == "stop")) {
                    acted = true;
                    actedAt = clock.elapsed();
                    if (m == "send") {
                        AIPanelTestAccess::send(panel, QStringLiteral("second question"));
                    } else {
                        stopWasEnabled = AIPanelTestAccess::stopEnabled(panel);
                        stopped = true;
                        AIPanelTestAccess::clickStop(panel);
                    }
                }
                if (!w && acted && waitEndedAt < 0) waitEndedAt = clock.elapsed();
            });
            poll.start();
            step(tag + QStringLiteral(" sending"));
            AIPanelTestAccess::send(panel, QStringLiteral("first question"));
            step(tag + QStringLiteral(" waiting for the turn to end"));
            const bool ended = waitUntil([&]() {
                return (m == "none" || m == "drop" || acted) && !AIPanelTestAccess::turnRunning(panel)
                       && !AIPanelTestAccess::inDbQueryWait(panel);
            }, 60000);
            settle(250);  // anything late would land now
            poll.stop();
            const auto reqs = mock.chatRequests();
            const QString last = AIPanelTestAccess::lastAssistantText(panel);
            check(tag + QStringLiteral(" the turn ended (no hang)"), ended && !AIPanelTestAccess::turnRunning(panel));
            check(tag + QStringLiteral(" no bubble left open"), !AIPanelTestAccess::bubbleOpen(panel));
            if (m == "none") {
                check(tag + QStringLiteral(" the query was awaited"), sawWait);
                check(tag + QStringLiteral(" answered after the result (\"%1\", %2 requests)")
                                .arg(last.left(40)).arg(reqs.size()),
                      reqs.size() == 2 && last.contains("ANSWER AFTER 1 TOOL RESULTS")
                          && errorSeen.isEmpty());
            } else if (m == "send") {
                check(tag + QStringLiteral(" vacuity: sent during the wait"), acted);
                check(tag + QStringLiteral(" the wait ended at once (%1 ms)").arg(waitEndedAt - actedAt),
                      waitEndedAt >= 0 && waitEndedAt - actedAt < 1500);
                check(tag + QStringLiteral(" the new question was answered (\"%1\")").arg(last.left(40)),
                      last.contains("SECOND ANSWER") && errorSeen.isEmpty());
                bool clean = reqs.size() == 2;
                if (clean) {
                    clean = lastUserOf(reqs[1]).contains("second question") && toolMsgsOf(reqs[1]) == 0;
                }
                check(tag + QStringLiteral(" only the new question's request followed, with no old tool "
                                           "result (%1 requests)").arg(reqs.size()),
                      clean);
            } else if (m == "stop") {
                check(tag + QStringLiteral(" vacuity: Stop clicked during the wait (enabled %1)")
                                .arg(stopWasEnabled),
                      acted && stopWasEnabled);
                check(tag + QStringLiteral(" the wait ended at once (%1 ms)").arg(waitEndedAt - actedAt),
                      waitEndedAt >= 0 && waitEndedAt - actedAt < 1500);
                check(tag + QStringLiteral(" nothing sent after Stop (%1 requests)").arg(reqs.size()),
                      reqs.size() == 1);
                check(tag + QStringLiteral(" no finished() after Stop (%1)").arg(finishedAfterStop),
                      finishedAfterStop == 0);
                check(tag + QStringLiteral(" no answer appeared"), !last.contains("ANSWER AFTER"));
            } else {  // drop
                // Ollama "split" and "modern" are cut before their done frame.
                // When the network layer reports the cut, the turn ends with
                // the explanation and nothing more is sent; it may also report
                // the close as a clean end (as from a server that ends its
                // reply without the done frame), and then the turn goes on.
                // The other shapes arrive whole before the cut: they go on.
                // (Q pins the reported cut deterministically.)
                const bool endArrived = sh.oa || (shape != "split" && shape != "modern");
                const bool answered = reqs.size() == 2 && last.contains("ANSWER AFTER 1 TOOL RESULTS")
                                      && toolMsgsOf(reqs[1]) > 0;
                const bool failedClearly = reqs.size() == 1
                                           && errorSeen.startsWith(trHead("OllamaClient", "The connection to the AI server was lost before its reply ended (%1), after the model asked for a tool. The turn ended; ask again to go on."))
                                           && errorSeen.endsWith(trTail("OllamaClient", "The connection to the AI server was lost before its reply ended (%1), after the model asked for a tool. The turn ended; ask again to go on."));
                check(tag + QStringLiteral(" %1 (%2 requests, error \"%3\")")
                                .arg(endArrived ? "answered after the result" : "ended with the explanation")
                                .arg(reqs.size()).arg(errorSeen.left(90)),
                      endArrived ? answered : (failedClearly || (answered && errorSeen.isEmpty())));
            }
            step(tag + QStringLiteral(" deleting the panel"));
            delete panel;
            step(tag + QStringLiteral(" stopping the mock server"));
        }
    }
}

// ═══════════════════════════════════════════════════════════════════════
// F1b — the stream readers: a frame cut inside a multi-byte character
// after an earlier newline keeps its bytes; the last line of a stream that
// ends without a newline is still read (its stats too); a 32 MB line in
// 4 KB reads is joined in linear time; a line over 64 MB is refused with a
// clean error, and SSE frames separated by CRLF stream as they come.
// ═══════════════════════════════════════════════════════════════════════
static void testStreamReaders(const QString &ws) {
    std::printf("\n=== F1b: stream readers: UTF-8 cuts, last line, long lines, CRLF ===\n");
    {
        // Two content frames with multi-byte text, then done: cut in three
        // reads at every pair of points, also inside a character that
        // follows a newline.
        QByteArray data;
        data += ndjson(QJsonObject{{"message", QJsonObject{{"role", "assistant"},
                                                           {"content", QString::fromUtf8("d\xC3\xA9j\xC3\xA0 ")}}},
                                   {"done", false}});
        data += ndjson(QJsonObject{{"message", QJsonObject{{"role", "assistant"},
                                                           {"content", QString::fromUtf8("\xE6\xBC\xA2\xE5\xAD\x97 \xF0\x9F\x99\x82")}}},
                                   {"done", false}});
        data += ndjson(QJsonObject{{"done", true}, {"prompt_eval_count", 7}});
        const QList<QByteArray> whole = data.left(data.size() - 1).split('\n');
        int bad = 0, cases = 0;
        for (int a = 0; a <= data.size(); ++a) {
            for (int b = a; b <= data.size(); b += 3) {
                QByteArray carry;
                QList<QByteArray> got = OllamaClient::takeNdjsonLines(carry, data.left(a));
                got += OllamaClient::takeNdjsonLines(carry, data.mid(a, b - a));
                got += OllamaClient::takeNdjsonLines(carry, data.mid(b));
                ++cases;
                if (got != whole || !carry.isEmpty()) ++bad;
            }
        }
        check(QStringLiteral("three-read cuts at %1 point pairs keep every frame byte for byte (%2 bad)")
                  .arg(cases).arg(bad),
              bad == 0);
    }
    {
        // A 32 MB line in 4 KB reads: linear, not quadratic.
        const int total = 32 * 1024 * 1024, chunk = 4096;
        QByteArray piece(chunk, 'x');
        QByteArray carry;
        QElapsedTimer t;
        t.start();
        int lines = 0;
        bool tooLong = false;
        for (int done = 0; done < total; done += chunk) {
            lines += OllamaClient::takeNdjsonLines(carry, piece, &tooLong).size();
        }
        const QList<QByteArray> last = OllamaClient::takeNdjsonLines(carry, QByteArray("y\n"), &tooLong);
        const qint64 ms = t.elapsed();
        check(QStringLiteral("a 32 MB line in 4 KB reads is joined in %1 ms (bound 3000)").arg(ms),
              ms < 3000 && lines == 0 && last.size() == 1 && last.first().size() == total + 1 && carry.isEmpty()
                  && !tooLong);
        // Over the cap: refused.
        QByteArray big;
        bool over = false;
        const QByteArray mb(1024 * 1024, 'z');
        for (int i = 0; i <= 64 && !over; ++i) OllamaClient::takeNdjsonLines(big, mb, &over);
        check(QStringLiteral("a line over 64 MB is flagged (%1 MB kept)").arg(big.size() / (1024 * 1024)), over);
    }
    {
        // The done frame arrives alone, without a newline, just before the
        // connection closes: it is read, with its stats.
        MockOllama mock;
        mock.start();
        QByteArray data = chatReply(QStringLiteral("LAST LINE ANSWER"), QJsonArray(),
                                    QJsonObject{{"prompt_eval_count", 4321}});
        data.chop(1);
        const int doneAt = data.lastIndexOf('\n') + 1;
        mock.chatHandler = [data](const QJsonObject &) { return data; };
        mock.splitAt = [doneAt](const QJsonObject &) { return doneAt; };
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        int prompt = -1;
        QObject ctx;
        QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::responseStats, &ctx,
                         [&](int p, int, qint64) { prompt = p; });
        AIPanelTestAccess::send(panel, QStringLiteral("hello"));
        check("last line without newline: the turn ended", waitForTurnEnd(panel, mock));
        check(QStringLiteral("last line without newline: its done frame was read (prompt tokens %1)").arg(prompt),
              prompt == 4321);
        check("last line without newline: no cut-off notice", !AIPanelTestAccess::truncatedActive(panel));
        delete panel;
    }
    {
        // A line over the cap ends the request with a clean error.
        MockOllama mock;
        mock.start();
        QByteArray huge = QByteArray("{\"message\":{\"role\":\"assistant\",\"content\":\"");
        huge += QByteArray(OllamaClient::kMaxStreamLine + 1024, 'a');
        mock.chatHandler = [huge](const QJsonObject &) { return huge; };
        // Over the cap first, the last bytes 8 s later: the reader must stop
        // while the reply is still open, not only when it ends.
        const int cut = huge.size() - 16;
        mock.splitAt = [cut](const QJsonObject &) { return cut; };
        mock.splitDelayMs = 8000;
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        QString err;
        QObject ctx;
        QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx,
                         [&](const QString &e) { err = e; });
        QElapsedTimer t;
        t.start();
        AIPanelTestAccess::send(panel, QStringLiteral("hello"));
        waitUntil([&]() { return !err.isEmpty() && !AIPanelTestAccess::turnRunning(panel); }, 60000);
        const qint64 ms = t.elapsed();
        check(QStringLiteral("a line over 64 MB ends the request with an error while the reply is open "
                             "(%1 ms, \"%2\")").arg(ms).arg(err.left(70)),
              err == OllamaClient::tr("The server sent a single line of more than %1 MB without ending it; "
                                      "the reply was stopped.").arg(64) &&
                  !AIPanelTestAccess::turnRunning(panel) && ms < 7000);
        delete panel;
    }
    {
        // SSE with CRLF line ends: the text streams before the end, whole.
        MockOllama mock;
        mock.start();
        QByteArray body = sseReply(QStringLiteral("CRLF ANSWER"), QString(), QJsonObject(), "call_1");
        body.replace("\n", "\r\n");
        const int half = body.indexOf("data: [DONE]");
        mock.openAiHandler = [body](const QJsonObject &) { return body; };
        mock.splitAt = [half](const QJsonObject &) { return half; };
        mock.splitDelayMs = 2000;
        AIPanel *panel = makePanel(mock, ws, /*openAiCompat=*/true);
        AIPanelTestAccess::setCodingAsk(panel);
        QString streamed;
        QObject ctx;
        QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::tokenReceived, &ctx,
                         [&](const QString &tok) { streamed += tok; });
        AIPanelTestAccess::send(panel, QStringLiteral("hello"));
        const bool early = waitUntil([&]() { return streamed.contains("CRLF ANSWER"); }, 1500);
        check("CRLF SSE: the text arrived before the stream ended", early);
        check("CRLF SSE: the turn ended", waitForTurnEnd(panel, mock));
        check(QStringLiteral("CRLF SSE: the whole answer (\"%1\")").arg(AIPanelTestAccess::lastAssistantText(panel)),
              AIPanelTestAccess::lastAssistantText(panel) == QStringLiteral("CRLF ANSWER"));
        delete panel;
    }
    {
        // SSE events whose data spans several "data:" lines (joined with
        // "\n", the SSE rule): each event is one payload. A one-line event
        // between them, and a line that is not data, change nothing.
        MockOllama mock;
        mock.start();
        const QByteArray body =
            "data: {\"choices\":[{\"index\":0,\n"
            "data: \"delta\":{\"content\":\"MULTI\"}}]}\n"
            "\n"
            ": a comment line\n"
            "data: {\"choices\":[{\"index\":0,\"delta\":{\"content\":\" LINE\"}}]}\n"
            "\n"
            "data: {\n"
            "data:   \"choices\": [{\"index\": 0, \"delta\": {\"content\": \" ANSWER\"},\n"
            "data:                \"finish_reason\": \"stop\"}]\n"
            "data: }\n"
            "\n"
            "data: [DONE]\n"
            "\n";
        mock.openAiHandler = [body](const QJsonObject &) { return body; };
        AIPanel *panel = makePanel(mock, ws, /*openAiCompat=*/true);
        AIPanelTestAccess::setCodingAsk(panel);
        AIPanelTestAccess::send(panel, QStringLiteral("hello"));
        check("multi-line SSE data: the turn ended", waitForTurnEnd(panel, mock));
        check(QStringLiteral("multi-line SSE data: every event's text (\"%1\")")
                  .arg(AIPanelTestAccess::lastAssistantText(panel)),
              AIPanelTestAccess::lastAssistantText(panel) == QStringLiteral("MULTI LINE ANSWER"));
        delete panel;
    }
}

// ═══════════════════════════════════════════════════════════════════════
// N — an approved data change is never abandoned silently. It runs off the
// GUI thread: the click returns at once and the card says "Applying…".
// Send, Clear, a mode switch or Stop leave its turn but not the change: the
// card says it still applies, and its real outcome (rows changed) is
// reported when it ends: as the tool result if its turn still waits, else
// as a note in that conversation the next request carries as the
// assistant's words (never as a tool result of another turn), or, after
// Clear, as a notice. A change approved while a query of the turn is still
// awaited starts after that wait, never inline on the GUI thread.
// ═══════════════════════════════════════════════════════════════════════
static QString g_slowDb;
static int g_slowDbSerial = 0;
static void setupSlowDb(const QString &ws) {
    // A new file each time. A query an earlier section stopped waiting for
    // runs on to its end with the previous file open, and Windows does not
    // delete an open file: re-creating it in place added one more row with
    // id 1 each time, and every "WHERE id = 1" then changed several rows.
    g_slowDb = ws + QStringLiteral("/slow-%1.db").arg(++g_slowDbSerial);
    QFile::remove(g_slowDb);
    int rows = -1;
    {
        QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("slow_setup"));
        db.setDatabaseName(g_slowDb);
        db.open();
        QSqlQuery q(db);
        q.exec(QStringLiteral("CREATE TABLE s(id INTEGER, v REAL)"));
        q.exec(QStringLiteral("INSERT INTO s VALUES(1, 1.25)"));
        if (q.exec(QStringLiteral("SELECT count(*) FROM s")) && q.next()) rows = q.value(0).toInt();
        q = QSqlQuery();
        db.close();
    }
    QSqlDatabase::removeDatabase(QStringLiteral("slow_setup"));
    // The row counts the checks expect ("1 row(s) changed") need one row.
    if (rows != 1)
        check(QStringLiteral("slow database set up with exactly one row (%1 rows in %2)")
                  .arg(rows).arg(QFileInfo(g_slowDb).fileName()),
              false);
    QVector<DbConnections::Record> all = DbConnections::loadAll();
    for (int i = all.size() - 1; i >= 0; --i)
        if (all[i].name == QLatin1String("slow")) all.remove(i);
    DbConnections::Record rec;
    rec.name = QStringLiteral("slow");
    rec.driver = QStringLiteral("QSQLITE");
    rec.database = g_slowDb;
    all.append(rec);
    DbConnections::saveAll(all);
}
static double slowV() {
    double v = -1;
    {
        QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("slow_read"));
        db.setDatabaseName(g_slowDb);
        db.open();
        QSqlQuery q(db);
        q.exec(QStringLiteral("SELECT v FROM s WHERE id = 1"));
        if (q.next()) v = q.value(0).toDouble();
        db.close();
    }
    QSqlDatabase::removeDatabase(QStringLiteral("slow_read"));
    return v;
}
static void resetSlowV() {
    {
        QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("slow_reset"));
        db.setDatabaseName(g_slowDb);
        db.open();
        QSqlQuery q(db);
        q.exec(QStringLiteral("UPDATE s SET v = 1.25"));
        db.close();
    }
    QSqlDatabase::removeDatabase(QStringLiteral("slow_reset"));
}
static const int kSlowCount = 15000000;
static QJsonObject slowUpdateCall() {
    return QJsonObject{{"connection_name", "slow"},
                       {"sql", QStringLiteral("UPDATE s SET v = (WITH RECURSIVE c(x) AS (SELECT 1 UNION ALL "
                                              "SELECT x + 1 FROM c WHERE x < %1) SELECT count(*) FROM c) "
                                              "WHERE id = 1").arg(kSlowCount)}};
}
static QJsonObject slowReadCall(int n) {
    return QJsonObject{{"connection_name", "slow"},
                       {"sql", QStringLiteral("WITH RECURSIVE c(x) AS (SELECT 1 UNION ALL SELECT x + 1 "
                                              "FROM c WHERE x < %1) SELECT count(*) AS n FROM c").arg(n)}};
}

static void testApprovedChangeOutcome(const QString &ws) {
    std::printf("\n=== N: an approved data change is never abandoned silently ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    setupSlowDb(ws);
    const int capBefore = Config::instance().aiContextCap;
    Config::instance().aiContextCap = 32768;  // the history fits whole
    // "-interruptible": the change's engine can be interrupted (as DuckDB's
    // can while it runs a statement), so leaving the turn would show if it
    // interrupted the change.
    // "clear-send": Clear, then a new question whose reply is still
    // streaming when the change ends.
    const char *variants[] = {"none", "send", "send-interruptible", "clear", "clear-send", "mode", "error",
                              "stop", "stop-interruptible"};
    for (const char *variant : variants) {
        const QString v = QString::fromLatin1(variant);
        const QString tag = QStringLiteral("N %1:").arg(v);
        resetSlowV();
        MockOllama mock;
        mock.showReply = showWithWindow(32768);
        mock.start(/*ownThread=*/true);
        auto changeDone = std::make_shared<std::atomic<bool>>(false);
        mock.chatHandler = [changeDone](const QJsonObject &body) -> QByteArray {
            const QString last = lastUserOfBody(body);
            const int tools = toolResultsOf(body);
            if (last.contains("first") && tools == 0)
                return chatReply(QStringLiteral("Updating."),
                                 QJsonArray{toolCall("query_sql", slowUpdateCall())});
            if (last.contains("second") && tools == 0) {
                // The new turn's tool round lands after the old change ended.
                QElapsedTimer t;
                t.start();
                while (!*changeDone && t.elapsed() < 60000) QThread::msleep(10);
                return chatReply(QStringLiteral("Reading."),
                                 QJsonArray{toolCall("read_file", QJsonObject{{"path", "a.txt"}})});
            }
            return chatReply(QStringLiteral("ANSWER AFTER %1 TOOL RESULTS").arg(tools), QJsonArray());
        };
        AIPanel *panel = makePanel(mock, ws);
        panel->show();
        AIPanelTestAccess::setData(panel);
        AIPanelTestAccess::send(panel, QStringLiteral("first question"));
        const bool cardUp = waitUntil([&]() {
            return AIPanelTestAccess::openApprovals(panel) > 0 && AIPanelTestAccess::awaitingApproval(panel);
        }, 15000);
        check(tag + " vacuity: the change waits on its card", cardUp);
        if (!cardUp) { delete panel; continue; }
        const AIPanelTestAccess::Card card = AIPanelTestAccess::firstCard(panel);
        const bool clicked = AIPanelTestAccess::clickCard(card, true);
        // Run on the GUI thread, the click would return with it applied.
        const double vAfterClick = slowV();
        check(tag + QStringLiteral(" approving returns before the change ends (v = %1): it runs off the GUI thread")
                        .arg(vAfterClick),
              clicked && vAfterClick != double(kSlowCount) && AIPanelTestAccess::runningChanges(panel) == 1);
        check(tag + QStringLiteral(" the card says it is applying ('%1')").arg(AIPanelTestAccess::cardText(card)),
              AIPanelTestAccess::cardText(card).contains(AIPanel::tr("Applying…")));
        check(tag + " the turn waits for the change", AIPanelTestAccess::turnActive(panel)
                  && AIPanelTestAccess::changesOfThisTurn(panel) == 1);
        auto hits = std::make_shared<std::atomic<int>>(0);
        if (v.endsWith("-interruptible")) AIPanelTestAccess::bindInterrupt(panel, hits);
        settle(150);
        const bool stillRunning = AIPanelTestAccess::runningChanges(panel) == 1;
        check(tag + " vacuity: the change still runs when the user acts", stillRunning);
        if (v.startsWith("send")) AIPanelTestAccess::send(panel, QStringLiteral("second question"));
        else if (v.startsWith("clear")) AIPanelTestAccess::clearChat(panel);
        else if (v == "mode") AIPanelTestAccess::setPlainChat(panel);
        else if (v.startsWith("stop")) AIPanelTestAccess::clickStop(panel);
        if (v == "clear-send") AIPanelTestAccess::send(panel, QStringLiteral("second question"));
        else if (v == "error") emit AIPanelTestAccess::client(panel)->error(QStringLiteral("connection lost"));
        if (v != "none") {
            check(tag + " the change goes on, no longer part of a turn",
                  AIPanelTestAccess::runningChanges(panel) == 1 && AIPanelTestAccess::changesOfThisTurn(panel) == 0);
            const QString shown = AIPanelTestAccess::cardText(card);
            // After Clear the card is gone with its conversation: what any
            // re-render would show is checked.
            const QString says = v.startsWith("clear") ? AIPanelTestAccess::cardLiveStatus(card) : shown;
            if (v.startsWith("send") || v.startsWith("clear") || v == "mode" || v == "error")
                check(tag + QStringLiteral(" the card says it still applies ('%1')").arg(says.left(60)),
                      says.contains(AIPanel::tr("Still applying after you moved on. The outcome will be shown here when it ends.")));
            if (v == "send-interruptible")
                check(tag + QStringLiteral(" Send is not Stop: the engine was not interrupted (%1)").arg(hits->load()),
                      hits->load() == 0);
            if (v == "stop")
                check(tag + QStringLiteral(" the card says this database cannot cancel it ('%1')").arg(shown.left(70)),
                      shown.contains(AIPanel::tr("Stop requested, but this database cannot cancel a statement that is already running. The outcome will be shown here when it ends.")));
            if (v == "stop-interruptible") {
                check(tag + QStringLiteral(" Stop reached the engine's interrupt (%1)").arg(hits->load()),
                      hits->load() == 1);
                check(tag + QStringLiteral(" the card says it is stopping ('%1')").arg(shown.left(60)),
                      shown.contains(AIPanel::tr("Stopping… waiting for the database to report what happened.")));
            }
            // The turn ends at once. Stop stays on for the change that still
            // runs and can still be stopped; once Stop asked it to, it is off.
            if (v == "stop" || v == "stop-interruptible")
                check(tag + " the turn ended at once (no bubble, Stop off)",
                      !AIPanelTestAccess::bubbleOpen(panel) && !AIPanelTestAccess::stopEnabled(panel));
            if (v == "mode" || v == "clear" || v == "error")
                check(tag + " the turn ended at once (no bubble), Stop still on for the change",
                      !AIPanelTestAccess::bubbleOpen(panel) && AIPanelTestAccess::stopEnabled(panel));
            if (v == "clear")
                check(tag + " nothing of the cleared turn is still active",
                      !AIPanelTestAccess::turnActive(panel) && !AIPanelTestAccess::turnRunning(panel));
        }
        bool streamingAtEnd = false;
        const bool finished = waitUntil([&]() {
            if (AIPanelTestAccess::runningChanges(panel) != 0) return false;
            streamingAtEnd = AIPanelTestAccess::bubbleOpen(panel);
            return true;
        }, 60000);
        if (v == "clear-send")
            check(tag + " vacuity: the new reply was streaming when the change ended", streamingAtEnd);
        // The outcome the card shows (kept when a later re-render of the chat
        // no longer draws the decided card).
        const QString shown = AIPanelTestAccess::cardOutcome(card);
        *changeDone = true;
        check(tag + " the change finished", finished);
        check(tag + QStringLiteral(" the change was applied (v = %1)").arg(slowV()), slowV() == double(kSlowCount));
        if (v == "clear")
            check(tag + " no turn runs once the change ended (no wait needed)",
                  !AIPanelTestAccess::turnRunning(panel) && !AIPanelTestAccess::turnActive(panel));
        waitUntil([&]() { return !AIPanelTestAccess::turnRunning(panel); }, 15000);
        settle(300);
        if (v == "mode" || v == "clear" || v == "error")
            check(tag + " Stop is off once the change ended", !AIPanelTestAccess::stopEnabled(panel));
        const auto reqs = mock.chatRequests();
        const QString note = QStringLiteral("finished after you moved on");
        if (v == "none") {
            bool carried = reqs.size() == 2 && toolResultsOf(reqs[1].body, "\"rows_affected\":1") == 1;
            check(tag + QStringLiteral(" the outcome went back as the tool result (%1 requests)").arg(reqs.size()),
                  carried);
            check(tag + " the turn answered after it",
                  AIPanelTestAccess::lastAssistantText(panel).contains("ANSWER AFTER 1 TOOL RESULTS"));
            check(tag + " the turn's actions name it",
                  !AIPanelTestAccess::turnActions(panel).isEmpty()
                      || AIPanelTestAccess::lastAssistantText(panel).contains("ANSWER"));
        } else {
            // No later request carries it as a tool result.
            int stray = 0;
            for (int i = 1; i < reqs.size(); ++i) stray += toolResultsOf(reqs[i].body, "rows_affected");
            check(tag + QStringLiteral(" no request carried it as a tool result (%1)").arg(stray), stray == 0);
            if (v.startsWith("send") || v == "stop" || v == "stop-interruptible" || v == "error") {
                check(tag + QStringLiteral(" the card shows the real outcome ('%1')").arg(shown.left(60)),
                      shown.contains(shownOutcome(1)));
                bool inHistory = false;
                for (const QString &t : AIPanelTestAccess::dataAssistantTexts(panel))
                    if (t.contains(note) && t.contains(QStringLiteral("1 row"))) inHistory = true;
                check(tag + " the conversation has the note, as the assistant's words", inHistory);
            }
            if (v.startsWith("send")) {
                // The new turn's own tool round carried only its own result.
                const bool own = reqs.size() >= 3 && toolResultsOf(reqs.last().body) == 1
                                 && toolResultsOf(reqs.last().body, "rows_affected") == 0;
                check(tag + QStringLiteral(" the new turn's continuation carried only its own result "
                                           "(%1 requests, %2 tool results)")
                                .arg(reqs.size()).arg(reqs.isEmpty() ? 0 : toolResultsOf(reqs.last().body)),
                      own);
            }
            if (v == "mode") {
                bool inData = false;
                for (const QString &t : AIPanelTestAccess::dataAssistantTexts(panel))
                    if (t.contains(note)) inData = true;
                check(tag + " the note went to the conversation the change belongs to (Data)", inData);
            }
            if (v.startsWith("clear")) {
                auto hasNotice = [&]() {
                    for (const QString &t : noticeTexts(panel, QStringLiteral("contextNotice")))
                        if (t.contains(trHead("AIPanel", "An approved statement from an earlier step "
                                                         "finished after you moved on: %1 : %2.")) &&
                            t.contains(QCoreApplication::translate("AIPanel", "applied, %n row(s) changed",
                                                                   nullptr, 1)))
                            return true;
                    return false;
                };
                check(tag + " the outcome is shown as a notice", hasNotice());
                // It stays: a re-render of the conversation shows it again.
                AIPanelTestAccess::rerender(panel);
                QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);  // the old widgets go
                settle(50);  // the new ones are shown (a queued show)
                check(tag + " the notice stays across a re-render", hasNotice());
                if (v == "clear")
                    check(tag + QStringLiteral(" the cleared conversation stays empty (%1 messages)")
                                    .arg(AIPanelTestAccess::dataMessageCount(panel)),
                          AIPanelTestAccess::dataMessageCount(panel) == 0);
            }
            if (v != "mode") {
                // The next request carries it as the assistant's words (or,
                // after Clear, not at all).
                const int before = mock.chatRequests().size();
                AIPanelTestAccess::send(panel, QStringLiteral("third question"));
                waitUntil([&]() { return mock.chatRequests().size() > before && !AIPanelTestAccess::turnRunning(panel); },
                          15000);
                const auto after = mock.chatRequests();
                bool asAssistant = false, asTool = false;
                if (after.size() > before) {
                    for (const QJsonValue &m : after.last().body.value("messages").toArray()) {
                        const QJsonObject o = m.toObject();
                        if (!o.value("content").toString().contains(note)) continue;
                        if (o.value("role").toString() == "assistant") asAssistant = true;
                        else asTool = true;
                    }
                }
                if (v.startsWith("clear"))
                    check(tag + " the next request does not carry the cleared conversation's note",
                          after.size() > before && !asAssistant && !asTool);
                else
                    check(tag + " the next request carries the note as the assistant's words",
                          asAssistant && !asTool);
            }
        }
        delete panel;
    }
    Config::instance().aiContextCap = capBefore;
}

// N2 — a change approved while a query of the same turn is awaited starts
// when that wait ends (never inline on the GUI thread, never next to the
// query); Stop before it started means it never runs.
static void testApproveDuringQueryWait(const QString &ws) {
    std::printf("\n=== N2: approving a change while a query is awaited ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    setupSlowDb(ws);
    for (const char *variant : {"approve", "approve-then-stop"}) {
        const QString v = QString::fromLatin1(variant);
        const QString tag = QStringLiteral("N2 %1:").arg(v);
        resetSlowV();
        MockOllama mock;
        mock.start(/*ownThread=*/true);
        mock.chatHandler = [](const QJsonObject &body) -> QByteArray {
            const int tools = toolResultsOf(body);
            if (tools == 0)
                return chatReply(QStringLiteral("Updating, then counting."),
                                 QJsonArray{toolCall("query_sql", slowUpdateCall()),
                                            toolCall("query_sql", slowReadCall(kSlowCount))});
            return chatReply(QStringLiteral("ANSWER AFTER %1 TOOL RESULTS").arg(tools), QJsonArray());
        };
        AIPanel *panel = makePanel(mock, ws);
        panel->show();
        AIPanelTestAccess::setData(panel);
        bool clicked = false, sawWait = false, stopped = false;
        double vDuringWait = -2;
        int startedDuringWait = -1;
        QTimer poll;
        poll.setInterval(5);
        QObject::connect(&poll, &QTimer::timeout, [&]() {
            const bool w = AIPanelTestAccess::inDbQueryWait(panel);
            if (w) sawWait = true;
            if (w && !clicked && AIPanelTestAccess::openApprovals(panel) > 0) {
                clicked = AIPanelTestAccess::clickCard(AIPanelTestAccess::firstCard(panel), true);
                settle(100);
                vDuringWait = slowV();
                startedDuringWait = AIPanelTestAccess::inDbQueryWait(panel)
                                    && AIPanelTestAccess::launchedChanges(panel) == 0 ? 1 : 0;
                if (v == "approve-then-stop" && AIPanelTestAccess::inDbQueryWait(panel)) {
                    stopped = true;
                    AIPanelTestAccess::clickStop(panel);
                }
            }
        });
        poll.start();
        AIPanelTestAccess::send(panel, QStringLiteral("first question"));
        waitUntil([&]() {
            return clicked && AIPanelTestAccess::runningChanges(panel) == 0 && !AIPanelTestAccess::turnRunning(panel)
                   && !AIPanelTestAccess::inDbQueryWait(panel);
        }, 90000);
        settle(300);
        poll.stop();
        check(tag + " approved while the query was awaited; the change waited for it (not started)",
              sawWait && clicked && startedDuringWait == 1);
        check(tag + QStringLiteral(" the change did not run during the query's wait (v = %1)").arg(vDuringWait),
              vDuringWait == 1.25);
        const auto reqs = mock.chatRequests();
        if (v == "approve") {
            check(tag + QStringLiteral(" it ran after the wait (v = %1)").arg(slowV()), slowV() == double(kSlowCount));
            check(tag + QStringLiteral(" the turn went on with both results (%1 requests)").arg(reqs.size()),
                  reqs.size() == 2 && toolResultsOf(reqs[1].body) == 2
                      && toolResultsOf(reqs[1].body, "\"rows_affected\":1") == 1
                      && AIPanelTestAccess::lastAssistantText(panel).contains("ANSWER AFTER 2 TOOL RESULTS"));
        } else {
            check(tag + " vacuity: Stop was clicked during the wait", stopped);
            check(tag + QStringLiteral(" stopped before it started, it never ran (v = %1)").arg(slowV()),
                  slowV() == 1.25);
            check(tag + QStringLiteral(" nothing was sent after Stop (%1 requests)").arg(reqs.size()), reqs.size() == 1);
            check(tag + QStringLiteral(" the status says it was not run ('%1')")
                            .arg(AIPanelTestAccess::statusText(panel).left(80)),
                  AIPanelTestAccess::statusText(panel).startsWith(trHead("AIPanel", "An approved statement from an earlier step was not run: Stop came before it started (%1). Nothing was changed.")));
        }
        delete panel;
    }
}

// N3 — Send, Clear or a mode switch while a long query is awaited ends that
// wait at once (the query's result goes nowhere) and the new question is
// answered without waiting for the old query.
static void testLongQueryWaitEnds(const QString &ws) {
    std::printf("\n=== N3: Send / Clear / mode switch end a long query's wait at once ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    setupSlowDb(ws);
    for (const char *variant : {"send", "clear", "mode"}) {
        const QString v = QString::fromLatin1(variant);
        const QString tag = QStringLiteral("N3 %1:").arg(v);
        MockOllama mock;
        mock.start(/*ownThread=*/true);
        mock.chatHandler = [](const QJsonObject &body) -> QByteArray {
            const QString last = lastUserOfBody(body);
            const int tools = toolResultsOf(body);
            if (last.contains("first") && tools == 0)
                return chatReply(QStringLiteral("Counting."),
                                 QJsonArray{toolCall("query_sql", QJsonObject{{"connection_name", "slow"},
                                                                              {"sql", "SELECT count(*) AS n FROM s"}})});
            return chatReply(QStringLiteral("ANSWER %1 to %2").arg(tools).arg(last), QJsonArray());
        };
        // The query cannot end while the gate is held: its worker waits.
        auto gate = std::make_shared<std::atomic<bool>>(true);
        AIPanelTestAccess::setQueryWorkerHook([gate]() {
            QElapsedTimer t;
            t.start();
            while (*gate && t.elapsed() < 120000) QThread::msleep(5);
        });
        AIPanel *panel = makePanel(mock, ws);
        panel->show();
        AIPanelTestAccess::setData(panel);
        // The wait is a local event loop: act from a timer that fires in it.
        QElapsedTimer clock;
        clock.start();
        qint64 seenAt = -1, actedAt = -1, endedAt = -1;
        QTimer poll;
        poll.setInterval(5);
        QObject::connect(&poll, &QTimer::timeout, [&]() {
            const bool w = AIPanelTestAccess::inDbQueryWait(panel);
            if (w && seenAt < 0) seenAt = clock.elapsed();
            if (w && actedAt < 0 && clock.elapsed() - seenAt > 150) {
                actedAt = clock.elapsed();
                if (v == "send") AIPanelTestAccess::send(panel, QStringLiteral("second question"));
                else if (v == "clear") AIPanelTestAccess::clearChat(panel);
                else AIPanelTestAccess::setPlainChat(panel);
            }
            if (actedAt >= 0 && endedAt < 0 && !AIPanelTestAccess::inDbQueryWait(panel)) endedAt = clock.elapsed();
        });
        poll.start();
        AIPanelTestAccess::send(panel, QStringLiteral("first question"));
        waitUntil([&]() { return endedAt >= 0; }, 90000);
        poll.stop();
        check(tag + " vacuity: the user acted while the query was awaited", seenAt >= 0 && actedAt >= 0);
        // The gate is still held: the query is still running.
        check(tag + QStringLiteral(" the wait ended while the query still ran (%1 ms after acting)")
                        .arg(endedAt - actedAt),
              endedAt >= 0 && *gate);
        if (v == "send") {
            const bool answered = waitUntil([&]() {
                return AIPanelTestAccess::lastAssistantText(panel).contains("to second question");
            }, 20000);
            check(tag + " the new question was answered while the old query still ran", answered && *gate);
        }
        *gate = false;
        AIPanelTestAccess::setQueryWorkerHook({});
        settle(300);
        const auto reqs = mock.chatRequests();
        int stray = 0;
        for (const auto &r : reqs) stray += toolResultsOf(r.body);
        QString firstTool;
        for (const auto &r : reqs)
            for (const QJsonValue &m : r.body.value("messages").toArray())
                if (firstTool.isEmpty() && m.toObject().value("role").toString() == "tool")
                    firstTool = m.toObject().value("content").toString().left(160);
        check(tag + QStringLiteral(" the old query's result was sent nowhere (%1 requests) %2").arg(reqs.size()).arg(firstTool),
              stray == 0 && reqs.size() == (v == "send" ? 2 : 1));
        delete panel;  // the old query may still run on its worker: nothing may touch the panel
        settle(100);
    }
}

// N5 — the turn is retried while its approved change still runs (Stop
// left it running): the change's outcome, arriving while the retried reply
// streams, joins that reply; the conversation never has two assistant
// messages in a row (servers with strict templates reject that).
static void testRetryWhileChangeRuns(const QString &ws) {
    std::printf("\n=== N5: Retry while an approved change still runs ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    setupSlowDb(ws);
    resetSlowV();
    const int capBefore = Config::instance().aiContextCap;
    Config::instance().aiContextCap = 32768;
    MockOllama mock;
    mock.showReply = showWithWindow(32768);
    mock.start(/*ownThread=*/true);
    auto requests = std::make_shared<std::atomic<int>>(0);
    // The retried reply is held open until the change has ended.
    auto changeEnded = std::make_shared<std::atomic<bool>>(false);
    mock.chatHandler = [requests, changeEnded](const QJsonObject &) -> QByteArray {
        if (++*requests == 1)
            return chatReply(QStringLiteral("Updating."), QJsonArray{toolCall("query_sql", slowUpdateCall())});
        QElapsedTimer t;
        t.start();
        while (!*changeEnded && t.elapsed() < 120000) QThread::msleep(10);
        return chatReply(QStringLiteral("RETRIED ANSWER"), QJsonArray());
    };
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setData(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("first question"));
    const bool cardUp = waitUntil([&]() {
        return AIPanelTestAccess::openApprovals(panel) > 0 && AIPanelTestAccess::awaitingApproval(panel);
    }, 15000);
    check("N5 vacuity: the change waits on its card", cardUp);
    if (!cardUp) {
        delete panel;
        Config::instance().aiContextCap = capBefore;
        return;
    }
    AIPanelTestAccess::clickCard(AIPanelTestAccess::firstCard(panel), true);
    settle(150);
    AIPanelTestAccess::clickStop(panel);  // SQLite cannot cancel it: it runs on
    const bool running = AIPanelTestAccess::runningChanges(panel) == 1;
    AIPanelTestAccess::retry(panel);
    const bool retried = AIPanelTestAccess::bubbleOpen(panel);
    check(QStringLiteral("N5 vacuity: the change still runs (%1) and the turn is retried (%2)")
              .arg(running).arg(retried), running && retried);
    bool endedWhileStreaming = false;
    waitUntil([&]() {
        if (AIPanelTestAccess::runningChanges(panel) != 0) return false;
        endedWhileStreaming = AIPanelTestAccess::bubbleOpen(panel);
        return true;
    }, 120000);
    *changeEnded = true;
    check("N5 vacuity: the change ended while the retried reply streamed", endedWhileStreaming);
    waitUntil([&]() { return !AIPanelTestAccess::turnRunning(panel); }, 15000);
    settle(200);
    const QStringList t = AIPanelTestAccess::dataTranscript(panel);
    int pairs = 0;
    for (int i = 1; i < t.size(); ++i)
        pairs += t[i].startsWith(QLatin1String("assistant: ")) && t[i - 1].startsWith(QLatin1String("assistant: "));
    check(QStringLiteral("N5 no two assistant messages in a row (%1): %2").arg(pairs).arg(t.join(QStringLiteral(" | ")).left(300)),
          pairs == 0);
    check("N5 the outcome joined the retried reply",
          !t.isEmpty() && t.last().contains(QStringLiteral("RETRIED ANSWER"))
              && t.last().contains(QStringLiteral("finished after you moved on")));
    check(QStringLiteral("N5 the change was applied once (v = %1)").arg(slowV()), slowV() == double(kSlowCount));
    delete panel;
    Config::instance().aiContextCap = capBefore;
}

#ifdef NOTEPATRA_HAVE_DUCKDB
// N6 (DuckDB builds) — one writer per DuckDB file. Two approved changes of
// one turn on a .duckdb connection both land, and a notebook-style write to
// the same file at the same time (another read-write instance in the same
// process) waits for them instead of overwriting them. Stop on a change that
// still waits for the file: not run, nothing changed.
static void testDuckDbChangesOneWriter(const QString &ws) {
    std::printf("\n=== N6: approved changes and a notebook write on one DuckDB file ===\n");
    const QString path = ws + QStringLiteral("/n6.duckdb");
    QFile::remove(path);
    QFile::remove(path + QStringLiteral(".wal"));
    DbConnections::Record rec;
    rec.name = QStringLiteral("duck6");
    rec.driver = QStringLiteral("DUCKDB");
    rec.database = path;
    const auto setup = DbConnections::runQuery(
        rec, QStringLiteral("CREATE TABLE t AS SELECT range AS id, 0 AS v FROM range(10)"), 100, true);
    check(QStringLiteral("N6 setup (%1)").arg(setup.error), setup.ok);
    QVector<DbConnections::Record> all = DbConnections::loadAll();
    for (int i = all.size() - 1; i >= 0; --i)
        if (all[i].name == rec.name) all.remove(i);
    all.append(rec);
    DbConnections::saveAll(all);
    const int capBefore = Config::instance().aiContextCap;
    Config::instance().aiContextCap = 32768;
    auto sumV = [&]() {
        const auto q = DbConnections::runQuery(
            rec, QStringLiteral("SELECT count(*), count(*) FILTER (WHERE id = 100), sum(v) FROM t"), 10, false);
        return q.ok && !q.rows.isEmpty() ? QStringList(q.rows[0].toList()).join(QLatin1Char(' ')) : q.error;
    };
    // A statement that takes about a second and adds 1 to each of 5 rows.
    const QString slowUpdate = QStringLiteral(
        "UPDATE t SET v = v + 1 + 0 * (SELECT count(*) FROM range(600000000) WHERE hash(range) % 7 = 0) "
        "WHERE id < 5");
    for (const char *variant : {"two-changes-and-notebook", "stop-waiting-for-file"}) {
        const QString v = QString::fromLatin1(variant);
        const QString tag = QStringLiteral("N6 %1:").arg(v);
        MockOllama mock;
        mock.showReply = showWithWindow(32768);
        mock.start(/*ownThread=*/true);
        const bool two = v == "two-changes-and-notebook";
        mock.chatHandler = [two, slowUpdate](const QJsonObject &body) -> QByteArray {
            const int tools = toolResultsOf(body);
            if (tools > 0) return chatReply(QStringLiteral("ANSWER AFTER %1 TOOL RESULTS").arg(tools), QJsonArray());
            QJsonArray calls{toolCall("query_sql", QJsonObject{{"connection_name", "duck6"}, {"sql", slowUpdate}})};
            if (two)
                calls.append(toolCall("query_sql", QJsonObject{{"connection_name", "duck6"},
                                                               {"sql", "INSERT INTO t VALUES (100, 7)"}}));
            return chatReply(QStringLiteral("Changing."), calls);
        };
        AIPanel *panel = makePanel(mock, ws);
        panel->show();
        AIPanelTestAccess::setData(panel);
        const QString before = sumV();
        // stop-waiting-for-file: the notebook holds the file first.
        DuckDb::Client *holder = nullptr;
        if (!two) {
            holder = new DuckDb::Client;
            check(tag + " the notebook holds the file",
                  holder->open(path, nullptr, false, DuckDb::Client::Use{QStringLiteral("the SQL notebook"), {}}));
        }
        AIPanelTestAccess::send(panel, QStringLiteral("first question"));
        const int wantCards = two ? 2 : 1;
        const bool cardsUp = waitUntil([&]() { return AIPanelTestAccess::openApprovals(panel) == wantCards; }, 15000);
        auto cs = AIPanelTestAccess::cards(panel);
        check(tag + QStringLiteral(" vacuity: %1 card(s) wait").arg(cs.size()), cardsUp && cs.size() == wantCards);
        if (!cardsUp || cs.size() != wantCards) {
            delete holder;
            delete panel;
            continue;
        }
        AIPanelTestAccess::clickCard(cs[0], true);
        if (two) {
            settle(200);
            // A notebook write to the same file while the change runs.
            DbConnections::Record nb = rec;
            nb.usedBy = QStringLiteral("the SQL notebook");
            auto token = std::make_shared<DbConnections::QueryInterruptToken>();
            QFuture<DbConnections::QueryResult> notebook = QtConcurrent::run([nb, token]() {
                return DbConnections::runQuery(nb, QStringLiteral("UPDATE t SET v = v + 1000 WHERE id = 9"), 100,
                                               true, token.get());
            });
            AIPanelTestAccess::clickCard(cs[1], true);
            settle(150);
            check(tag + " vacuity: the notebook write waits while the change runs",
                  !notebook.isFinished() && AIPanelTestAccess::runningChanges(panel) == 2);
            const bool done = waitUntil([&]() {
                return AIPanelTestAccess::runningChanges(panel) == 0 && notebook.isFinished();
            }, 120000);
            check(tag + " everything finished", done);
            const DbConnections::QueryResult nr = notebook.result();
            check(tag + QStringLiteral(" the notebook write succeeded (%1)").arg(nr.error.left(80)), nr.ok);
            // The outcome each card shows: the final reply may already have
            // re-rendered the chat, which no longer draws decided cards.
            check(tag + QStringLiteral(" card 1 applied ('%1')").arg(AIPanelTestAccess::cardOutcome(cs[0]).left(50)),
                  AIPanelTestAccess::cardOutcome(cs[0]).contains(shownOutcome(5)));
            check(tag + QStringLiteral(" card 2 applied ('%1')").arg(AIPanelTestAccess::cardOutcome(cs[1]).left(50)),
                  AIPanelTestAccess::cardOutcome(cs[1]).contains(shownOutcome(1)));
            waitUntil([&]() { return !AIPanelTestAccess::turnRunning(panel); }, 15000);
            delete panel;
            // 11 rows, the inserted one present, 5 x 1 + 7 + 1000.
            check(QStringLiteral("%1 every write landed (count, inserted, sum: %2)").arg(tag, sumV()),
                  sumV() == QStringLiteral("11 1 1012"));
        } else {
            settle(300);
            check(tag + QStringLiteral(" vacuity: the change waits for the file ('%1')")
                            .arg(AIPanelTestAccess::cardText(cs[0]).left(50)),
                  AIPanelTestAccess::runningChanges(panel) == 1);
            AIPanelTestAccess::clickStop(panel);
            const bool done = waitUntil([&]() { return AIPanelTestAccess::runningChanges(panel) == 0; }, 5000);
            check(tag + QStringLiteral(" Stop ends the wait: not run ('%1')").arg(AIPanelTestAccess::cardOutcome(cs[0]).left(60)),
                  done && AIPanelTestAccess::cardOutcome(cs[0]).contains(AIPanel::tr("not run: stopped before it started, nothing was changed"), Qt::CaseInsensitive));
            delete holder;  // the notebook lets go of the file
            holder = nullptr;
            waitUntil([&]() { return !AIPanelTestAccess::turnRunning(panel); }, 15000);
            delete panel;
            check(QStringLiteral("%1 nothing was changed (%2 -> %3)").arg(tag, before, sumV()), sumV() == before);
        }
        delete holder;
    }
    Config::instance().aiContextCap = capBefore;
}
#endif

// N4 — approved changes run ONE AT A TIME, in the order the user approved
// them: a change approved while another runs waits for it (its card says
// so, also after a re-render), and both outcomes are true. Stop cancels a
// change still waiting in the queue ("not run"). Approved changes do not wait
// behind other work of the thread pool (a hung query keeps its thread).
static void testApprovedChangesInOrder(const QString &ws) {
    std::printf("\n=== N4: approved changes run one at a time, in approval order ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    setupSlowDb(ws);
    const int capBefore = Config::instance().aiContextCap;
    Config::instance().aiContextCap = 32768;
    auto call = [](const QString &sql) { return QJsonObject{{"connection_name", "slow"}, {"sql", sql}}; };
    for (const char *variant : {"one-after-the-other", "stop-while-queued", "busy-pool"}) {
        const QString v = QString::fromLatin1(variant);
        const QString tag = QStringLiteral("N4 %1:").arg(v);
        resetSlowV();
        MockOllama mock;
        mock.showReply = showWithWindow(32768);
        mock.start(/*ownThread=*/true);
        mock.chatHandler = [call](const QJsonObject &body) -> QByteArray {
            const int tools = toolResultsOf(body);
            if (tools == 0)
                return chatReply(QStringLiteral("Two changes."),
                                 QJsonArray{toolCall("query_sql", slowUpdateCall()),
                                            toolCall("query_sql", call("UPDATE s SET v = v + 1 WHERE id = 1"))});
            return chatReply(QStringLiteral("ANSWER AFTER %1 TOOL RESULTS").arg(tools), QJsonArray());
        };
        // Every thread of the shared pool is taken by work that does not end
        // (as queries abandoned after their timeout keep theirs).
        QMutex hold;
        QWaitCondition release;
        bool released = false;
        QVector<QFuture<void>> blockers;
        if (v == "busy-pool") {
            for (int i = 0; i < QThreadPool::globalInstance()->maxThreadCount(); ++i)
                blockers.append(QtConcurrent::run([&]() {
                    QMutexLocker lk(&hold);
                    while (!released) release.wait(&hold);
                }));
        }
        AIPanel *panel = makePanel(mock, ws);
        panel->show();
        AIPanelTestAccess::setData(panel);
        AIPanelTestAccess::send(panel, QStringLiteral("first question"));
        const bool up = waitUntil([&]() { return AIPanelTestAccess::openApprovals(panel) == 2; }, 15000);
        check(tag + " vacuity: two cards wait", up);
        if (!up) {
            { QMutexLocker lk(&hold); released = true; }
            release.wakeAll();
            delete panel;
            continue;
        }
        const auto cs = AIPanelTestAccess::cards(panel);
        AIPanelTestAccess::clickCard(cs[0], true);
        settle(150);
        AIPanelTestAccess::clickCard(cs[1], true);
        settle(50);
        check(tag + QStringLiteral(" the second waits for the first ('%1')").arg(AIPanelTestAccess::cardText(cs[1]).left(60)),
              AIPanelTestAccess::cardText(cs[1]).contains(AIPanel::tr("Waiting for the change approved before it…")));
        AIPanelTestAccess::rerender(panel);
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);  // the old widgets go
        check(tag + QStringLiteral(" after a re-render both cards are shown with what they do ('%1' / '%2')")
                        .arg(AIPanelTestAccess::cardText(cs[0]).left(30), AIPanelTestAccess::cardText(cs[1]).left(40)),
              AIPanelTestAccess::cardText(cs[0]).contains(AIPanel::tr("Applying…"))
                  && AIPanelTestAccess::cardText(cs[1]).contains(AIPanel::tr("Waiting for the change approved before it…")));
        if (v == "stop-while-queued") {
            AIPanelTestAccess::clickStop(panel);
            // At once, not when the running one ends: it never starts.
            check(tag + QStringLiteral(" Stop cancels the queued change at once ('%1', %2 still running)")
                            .arg(AIPanelTestAccess::cardOutcome(cs[1]).left(50))
                            .arg(AIPanelTestAccess::runningChanges(panel)),
                  AIPanelTestAccess::cardOutcome(cs[1]).contains(AIPanel::tr("not run: stopped before it started, nothing was changed"), Qt::CaseInsensitive)
                      && AIPanelTestAccess::runningChanges(panel) == 1);
        }
        const bool finished = waitUntil([&]() { return AIPanelTestAccess::runningChanges(panel) == 0; }, 90000);
        check(tag + " both changes ended", finished);
        // The outcome each card shows (a card no longer drawn keeps it too).
        const QString c0 = AIPanelTestAccess::cardOutcome(cs[0]), c1 = AIPanelTestAccess::cardOutcome(cs[1]);
        const QString applied1 = AIPanel::tr("applied, %n row(s) changed", nullptr, 1);
        const QString notRun = AIPanel::tr("not run: stopped before it started, nothing was changed");
        const double vEnd = slowV();
        if (v == "stop-while-queued") {
            check(tag + QStringLiteral(" the running one applied, the queued one did not run (v = %1)").arg(vEnd),
                  vEnd == double(kSlowCount));
            check(tag + QStringLiteral(" the queued card says it was not run ('%1')").arg(c1.left(60)),
                  c1.compare(notRun, Qt::CaseInsensitive) == 0);
        } else {
            check(tag + QStringLiteral(" both applied, in approval order (v = %1, expected %2)").arg(vEnd).arg(kSlowCount + 1),
                  vEnd == double(kSlowCount + 1));
            check(tag + QStringLiteral(" both cards tell the real outcome ('%1' / '%2')").arg(c0.left(30), c1.left(30)),
                  c0.compare(applied1, Qt::CaseInsensitive) == 0 && c1.compare(applied1, Qt::CaseInsensitive) == 0);
            waitUntil([&]() { return !AIPanelTestAccess::turnRunning(panel); }, 15000);
            const auto reqs = mock.chatRequests();
            check(tag + QStringLiteral(" the turn went on with both true results (%1 requests)").arg(reqs.size()),
                  reqs.size() == 2 && toolResultsOf(reqs[1].body, "\"rows_affected\":1") == 2);
        }
        {
            QMutexLocker lk(&hold);
            released = true;
        }
        release.wakeAll();
        for (auto &f : blockers) f.waitForFinished();
        waitUntil([&]() { return !AIPanelTestAccess::turnRunning(panel); }, 15000);
        delete panel;
    }
    // A statement whose Stop came before it ran does not run, also when the
    // worker had already picked it up (it checks before executing).
    {
        DbConnections::Record rec;
        rec.name = QStringLiteral("slow");
        rec.driver = QStringLiteral("QSQLITE");
        rec.database = g_slowDb;
        resetSlowV();
        DbConnections::QueryInterruptToken token;
        token.requestInterrupt();
        const DbConnections::QueryResult r =
            DbConnections::runQuery(rec, QStringLiteral("UPDATE s SET v = 7 WHERE id = 1"), 10, true, &token);
        check(QStringLiteral("N4: a statement stopped before it ran is not run (%1, v = %2)")
                  .arg(r.errorKind).arg(slowV()),
              !r.ok && r.errorKind == QLatin1String("not_started") && slowV() == 1.25);
    }
    // Approved while a query of the turn is awaited: queued when the wait
    // ends, still in approval order (x * 2 first, then + 1).
    for (int it = 0; it < 3; ++it) {
        const QString tag = QStringLiteral("N4 during a read wait #%1:").arg(it + 1);
        resetSlowV();  // 1.25: in order 3.5, reversed 4.5
        MockOllama mock;
        mock.showReply = showWithWindow(32768);
        mock.start(/*ownThread=*/true);
        mock.chatHandler = [call](const QJsonObject &body) -> QByteArray {
            const int tools = toolResultsOf(body);
            if (tools == 0)
                return chatReply(QStringLiteral("Doubling, adding one, then counting."),
                                 QJsonArray{toolCall("query_sql", call("UPDATE s SET v = v * 2 WHERE id = 1")),
                                            toolCall("query_sql", call("UPDATE s SET v = v + 1 WHERE id = 1")),
                                            toolCall("query_sql", slowReadCall(3000000))});
            return chatReply(QStringLiteral("ANSWER AFTER %1 TOOL RESULTS").arg(tools), QJsonArray());
        };
        AIPanel *panel = makePanel(mock, ws);
        panel->show();
        AIPanelTestAccess::setData(panel);
        bool clicked = false;
        QTimer poll;
        poll.setInterval(2);
        QObject::connect(&poll, &QTimer::timeout, [&]() {
            if (!clicked && AIPanelTestAccess::inDbQueryWait(panel) && AIPanelTestAccess::openApprovals(panel) == 2) {
                const auto cs = AIPanelTestAccess::cards(panel);
                AIPanelTestAccess::clickCard(cs[0], true);
                AIPanelTestAccess::clickCard(cs[1], true);
                clicked = true;
            }
        });
        poll.start();
        AIPanelTestAccess::send(panel, QStringLiteral("first question"));
        waitUntil([&]() {
            return clicked && AIPanelTestAccess::runningChanges(panel) == 0 && !AIPanelTestAccess::turnRunning(panel);
        }, 60000);
        poll.stop();
        check(tag + " vacuity: both approved during the wait", clicked);
        check(tag + QStringLiteral(" they ran in approval order (v = %1, expected 3.5)").arg(slowV()), slowV() == 3.5);
        delete panel;
    }
    Config::instance().aiContextCap = capBefore;
}

// ═══════════════════════════════════════════════════════════════════════
// P — what the panel knows of a model follows the server: a model replaced
// under the same name (new digest in the model list) or a reply cut by the
// window makes the next send ask /api/show again; the first send to a model
// not known yet waits (at most 2 s) for /api/show; a prompt cut is judged
// against the smaller of the num_ctx sent and the trained window; with no
// server a send fails at once.
// ═══════════════════════════════════════════════════════════════════════
static void testModelFreshness(const QString &ws) {
    std::printf("\n=== P: the model's capabilities and window follow the server ===\n");
    const int capBefore = Config::instance().aiContextCap;
    Config::instance().aiContextCap = 32768;
    auto plain = [](const QJsonObject &) { return chatReply(QStringLiteral("OK"), QJsonArray()); };
    {
        // Re-pulled under the same name: 32768 -> 16384.
        MockOllama mock;
        mock.tagsReply = R"({"models":[{"name":"mock-model","digest":"d1","modified_at":"2026-01-01T00:00:00Z"}]})";
        mock.showReply = showWithWindow(32768);
        mock.start();
        // The server counts twice the estimate: the factor learned is 2.
        mock.chatHandler = [](const QJsonObject &body) {
            return chatReply(QStringLiteral("OK"), QJsonArray(),
                             QJsonObject{{"prompt_eval_count", 2 * sentEstimate(body)}});
        };
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        AIPanelTestAccess::send(panel, QStringLiteral("first question"));
        waitForTurnEnd(panel, mock, 10000);
        const int shows1 = mock.count(QStringLiteral("/api/show"));
        OllamaClient *client = AIPanelTestAccess::client(panel);
        const double learned = client->estimateFactor(QStringLiteral("mock-model"));
        check(QStringLiteral("P digest: a factor is learned (%1)").arg(learned), qAbs(learned - 2.0) < 0.05);
        // The same list again: nothing changed, nothing is asked again.
        const int tags0 = mock.count(QStringLiteral("/api/tags"));
        panel->refreshModels();
        waitUntil([&]() { return mock.count(QStringLiteral("/api/tags")) > tags0; });
        settle(150);
        AIPanelTestAccess::send(panel, QStringLiteral("second question"));
        waitUntil([&]() { return mock.chatRequests().size() >= 2 && !AIPanelTestAccess::turnRunning(panel); }, 10000);
        check(QStringLiteral("P same digest: /api/show not asked again (%1 -> %2)")
                  .arg(shows1).arg(mock.count(QStringLiteral("/api/show"))),
              mock.count(QStringLiteral("/api/show")) == shows1);
        check(QStringLiteral("P same digest: the factor stays (%1)").arg(client->estimateFactor(QStringLiteral("mock-model"))),
              client->estimateFactor(QStringLiteral("mock-model")) >= learned);
        mock.chatHandler = plain;
        mock.showReply = showWithWindow(16384);
        mock.tagsReply = R"({"models":[{"name":"mock-model","digest":"d2","modified_at":"2026-02-01T00:00:00Z"}]})";
        const int tags1 = mock.count(QStringLiteral("/api/tags"));
        panel->refreshModels();
        waitUntil([&]() { return mock.count(QStringLiteral("/api/tags")) > tags1; });
        settle(150);
        AIPanelTestAccess::send(panel, QStringLiteral("third question"));
        waitUntil([&]() { return mock.chatRequests().size() >= 3 && !AIPanelTestAccess::turnRunning(panel); }, 10000);
        const auto reqs = mock.chatRequests();
        check(QStringLiteral("P new digest: the factor starts over (%1)").arg(client->estimateFactor(QStringLiteral("mock-model"))),
              client->estimateFactor(QStringLiteral("mock-model")) == 1.0);
        check(QStringLiteral("P new digest: /api/show asked again (%1 -> %2)")
                  .arg(shows1).arg(mock.count(QStringLiteral("/api/show"))),
              mock.count(QStringLiteral("/api/show")) == shows1 + 1);
        check(QStringLiteral("P new digest: the next request uses the new window (num_ctx %1 then %2)")
                  .arg(numCtxOf(reqs.value(0))).arg(numCtxOf(reqs.value(2))),
              reqs.size() == 3 && numCtxOf(reqs[0]) == 32768 && numCtxOf(reqs[2]) == 16384);
        delete panel;
    }
    for (const bool replyCut : {false, true}) {
        // A prompt that filled num_ctx, or a reply that stopped at the
        // limit (done_reason "length"): the next send asks /api/show again.
        const QString kind = replyCut ? QStringLiteral("reply cut") : QStringLiteral("prompt cut");
        MockOllama mock;
        mock.showReply = showWithWindow(32768);
        mock.start();
        int turn = 0;
        mock.chatHandler = [&turn, replyCut](const QJsonObject &body) {
            const int ctx = body.value("options").toObject().value("num_ctx").toInt();
            const bool first = ++turn == 1;
            QJsonObject extra{{"prompt_eval_count", first && !replyCut ? ctx : 100}};
            if (first && replyCut) extra["done_reason"] = "length";
            return chatReply(QStringLiteral("OK"), QJsonArray(), extra);
        };
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        AIPanelTestAccess::send(panel, QStringLiteral("first question"));
        waitForTurnEnd(panel, mock, 10000);
        const int shows1 = mock.count(QStringLiteral("/api/show"));
        AIPanelTestAccess::send(panel, QStringLiteral("second question"));
        waitUntil([&]() { return mock.chatRequests().size() >= 2 && !AIPanelTestAccess::turnRunning(panel); }, 10000);
        check(QStringLiteral("P %1: /api/show asked again at the next send (%2 -> %3), which went (%4 requests)")
                  .arg(kind).arg(shows1).arg(mock.count(QStringLiteral("/api/show"))).arg(mock.chatRequests().size()),
              mock.count(QStringLiteral("/api/show")) == shows1 + 1 && mock.chatRequests().size() == 2);
        if (!replyCut && mock.chatRequests().size() == 2) {
            // The cut taught a factor (the server counted the whole window):
            // the answer of /api/show keeps it, so the next prompt is sized
            // with it and is not cut again.
            const double f = AIPanelTestAccess::client(panel)->estimateFactor(QStringLiteral("mock-model"));
            const QJsonObject second = mock.chatRequests().at(1).body;
            const int ctx = numCtxOf(mock.chatRequests().at(1));
            const int reply = second.value("options").toObject().value("num_predict").toInt();
            const int real = int(std::ceil(f * sentEstimate(second)));
            check(QStringLiteral("P prompt cut: the factor survives /api/show (%1) and the next prompt fits "
                                 "with it (%2 x estimate %3 = %4 + reply %5 <= num_ctx %6)")
                      .arg(f).arg(f).arg(sentEstimate(second)).arg(real).arg(reply).arg(ctx),
                  f > 1.5 && real + reply <= ctx);
        }
        delete panel;
    }
    {
        // The first send to a model not known yet waits for /api/show.
        MockOllama mock;
        mock.showReply = showWithWindow(16384);
        mock.start();
        mock.chatHandler = plain;
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        mock.showDelayMs = 400;
        AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("fresh-model"));
        QElapsedTimer t;
        t.start();
        AIPanelTestAccess::send(panel, QStringLiteral("first question"));
        check(QStringLiteral("P unknown model: the send waits for /api/show (status \"%1\")")
                  .arg(AIPanelTestAccess::statusText(panel)),
              AIPanelTestAccess::sendHeld(panel) && mock.chatRequests().isEmpty()
                  && AIPanelTestAccess::statusText(panel)== AIPanel::tr("Asking the server about this model…"));
        waitUntil([&]() { return !mock.chatRequests().isEmpty(); }, 5000);
        const qint64 ms = t.elapsed();
        waitForTurnEnd(panel, mock, 10000);
        const auto reqs = mock.chatRequests();
        // Sent on the answer, not when the 2 s wait ran out.
        check(QStringLiteral("P unknown model: its first request uses the answer (num_ctx %1, sent after %2 ms, "
                             "%3 waits run out)")
                  .arg(numCtxOf(reqs.value(0))).arg(ms).arg(AIPanelTestAccess::probeWaitsRunOut(panel)),
              reqs.size() == 1 && numCtxOf(reqs[0]) == 16384 && ms >= 350
                  && AIPanelTestAccess::probeWaitsRunOut(panel) == 0);
        check(QStringLiteral("P unknown model: the wait's status is gone after it (\"%1\")")
                  .arg(AIPanelTestAccess::statusText(panel)),
              AIPanelTestAccess::statusText(panel) != AIPanel::tr("Asking the server about this model…"));
        delete panel;
    }
    {
        // A send while the app already asks the server about the model
        // waits for that answer; it does not ask again.
        MockOllama mock;
        mock.showReply = showWithWindow(16384);
        mock.start();
        mock.chatHandler = plain;
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        mock.showDelayMs = 1000;
        AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("asked-model"));
        const int showsBefore = mock.count(QStringLiteral("/api/show"));
        AIPanelTestAccess::client(panel)->showModel(QStringLiteral("asked-model"));  // as the model pick does
        settle(50);
        AIPanelTestAccess::send(panel, QStringLiteral("first question"));
        const bool held = AIPanelTestAccess::sendHeld(panel);
        waitForTurnEnd(panel, mock, 10000, false, [&]() { return !mock.chatRequests().isEmpty(); });
        const auto reqs = mock.chatRequests();
        check(QStringLiteral("P asked already: the send waited for that answer (held %1, %2 asks, num_ctx %3, "
                             "%4 waits run out)")
                  .arg(held).arg(mock.count(QStringLiteral("/api/show")) - showsBefore)
                  .arg(numCtxOf(reqs.value(0))).arg(AIPanelTestAccess::probeWaitsRunOut(panel)),
              held && mock.count(QStringLiteral("/api/show")) - showsBefore == 1 && reqs.size() == 1
                  && numCtxOf(reqs[0]) == 16384 && AIPanelTestAccess::probeWaitsRunOut(panel) == 0);
        delete panel;
    }
    {
        // While a send waits for /api/show: the question left the input at
        // once; Send again (with new text) neither restarts the wait nor asks
        // again; a quick action does not replace the waiting question; a mode
        // switch, which ends the wait, gives the question back.
        MockOllama mock;
        mock.showReply = showWithWindow(16384);
        mock.start();
        mock.chatHandler = plain;
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        // A restarted wait asks /api/show again (counted below); the held
        // question goes out once the answer has come, not before (a lower
        // bound only: a slow machine stays green).
        mock.showDelayMs = 600;
        AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("held-model"));
        const int shows0 = mock.count(QStringLiteral("/api/show"));
        QElapsedTimer t;
        t.start();
        AIPanelTestAccess::send(panel, QStringLiteral("the held question"));
        check(QStringLiteral("P held: the question left the input at once (\"%1\")")
                  .arg(AIPanelTestAccess::inputText(panel)),
              AIPanelTestAccess::sendHeld(panel) && AIPanelTestAccess::inputText(panel).isEmpty());
        settle(300);
        AIPanelTestAccess::send(panel, QStringLiteral("a second question"));
        AIPanelTestAccess::quickExplain(panel, QStringLiteral("int x = 1;"));
        check(QStringLiteral("P held: Send again keeps the new text in the input (\"%1\")")
                  .arg(AIPanelTestAccess::inputText(panel)),
              AIPanelTestAccess::inputText(panel) == QLatin1String("a second question"));
        waitUntil([&]() { return !modelRequestsOf(mock).isEmpty(); }, 10000);
        const qint64 ms = t.elapsed();
        waitForTurnEnd(panel, mock, 10000);
        const auto reqs = modelRequestsOf(mock);
        check(QStringLiteral("P held: /api/show asked once (%1)").arg(mock.count(QStringLiteral("/api/show")) - shows0),
              mock.count(QStringLiteral("/api/show")) == shows0 + 1);
        check(QStringLiteral("P held: sent once the answer came (after %1 ms)").arg(ms), ms >= 550);
        check(QStringLiteral("P held: one request, with the held question (%1 requests: \"%2\")")
                  .arg(reqs.size()).arg(reqs.isEmpty() ? QString() : lastUserOfBody(reqs[0].body).left(40)),
              reqs.size() == 1 && lastUserOfBody(reqs[0].body).contains(QStringLiteral("the held question"))
                  && !lastUserOfBody(reqs[0].body).contains(QStringLiteral("a second question")));
        check(QStringLiteral("P held: what was typed during the wait is still in the input after the "
                             "release (\"%1\")").arg(AIPanelTestAccess::inputText(panel)),
              AIPanelTestAccess::inputText(panel) == QLatin1String("a second question"));
        // A mode switch while held: nothing is sent and the question is back.
        AIPanelTestAccess::typeOnly(panel, QString());
        AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("held-model-2"));
        AIPanelTestAccess::send(panel, QStringLiteral("unsent question"));
        const bool heldAgain = AIPanelTestAccess::sendHeld(panel);
        AIPanelTestAccess::setPlainChat(panel);
        settle(900);
        check(QStringLiteral("P held: a mode switch gives the question back (\"%1\") and sends nothing (%2 requests)")
                  .arg(AIPanelTestAccess::inputText(panel)).arg(modelRequestsOf(mock).size()),
              heldAgain && AIPanelTestAccess::inputText(panel) == QLatin1String("unsent question")
                  && modelRequestsOf(mock).size() == 1);
        delete panel;
    }
    {
        // While a send waits for /api/show: Clear gives the question back
        // (it is not part of the chat); Stop is enabled, ends the wait and
        // gives it back; a model changed in the list without a pick (a
        // refresh) sends nothing to the other model and gives it back.
        MockOllama mock;
        mock.showReply = showWithWindow(16384);
        mock.start();
        mock.chatHandler = plain;
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        mock.showDelayMs = 700;
        AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("clear-model"));
        AIPanelTestAccess::send(panel, QStringLiteral("held for clear"));
        const bool held1 = AIPanelTestAccess::sendHeld(panel);
        const bool stopOn = AIPanelTestAccess::stopEnabled(panel);
        AIPanelTestAccess::clearChat(panel);
        settle(1100);
        check(QStringLiteral("P held: Clear gives the waiting question back (\"%1\", %2 requests)")
                  .arg(AIPanelTestAccess::inputText(panel)).arg(modelRequestsOf(mock).size()),
              held1 && AIPanelTestAccess::inputText(panel) == QLatin1String("held for clear")
                  && modelRequestsOf(mock).isEmpty());
        check("P held: Stop is enabled while the send waits", held1 && stopOn);
        AIPanelTestAccess::typeOnly(panel, QString());
        AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("stop-model"));
        AIPanelTestAccess::send(panel, QStringLiteral("held for stop"));
        const bool held2 = AIPanelTestAccess::sendHeld(panel);
        AIPanelTestAccess::clickStop(panel);
        const bool endedAtOnce = !AIPanelTestAccess::sendHeld(panel);
        settle(1100);
        check(QStringLiteral("P held: Stop ends the wait and gives the question back (\"%1\", %2 requests)")
                  .arg(AIPanelTestAccess::inputText(panel)).arg(modelRequestsOf(mock).size()),
              held2 && endedAtOnce && AIPanelTestAccess::inputText(panel) == QLatin1String("held for stop")
                  && modelRequestsOf(mock).isEmpty());
        check("P held: Stop is disabled again after it", !AIPanelTestAccess::stopEnabled(panel));
        AIPanelTestAccess::typeOnly(panel, QString());
        AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("asked-model"));
        AIPanelTestAccess::send(panel, QStringLiteral("held for a model change"));
        const bool held3 = AIPanelTestAccess::sendHeld(panel);
        AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("other-model"));  // no pick
        waitUntil([&]() { return !AIPanelTestAccess::sendHeld(panel); }, 4000);
        settle(400);
        check(QStringLiteral("P held: a model changed without a pick gets nothing sent and the question "
                             "back (\"%1\", %2 requests)")
                  .arg(AIPanelTestAccess::inputText(panel)).arg(modelRequestsOf(mock).size()),
              held3 && modelRequestsOf(mock).isEmpty()
                  && AIPanelTestAccess::inputText(panel) == QLatin1String("held for a model change"));
        delete panel;
    }
    for (const int how : {0, 1, 2}) {
        // /api/show hangs (answers after 6 s), fails after 1.5 s, or fails at
        // once. The first send to the model waits for it; after a hang or a
        // slow failure a later send does not wait again; a quick failure is
        // asked again at each send (and costs it nothing).
        const bool hang = how == 0, slow = how == 1;
        const QString kind = hang ? QStringLiteral("hanging")
                             : slow ? QStringLiteral("slowly failing")
                                    : QStringLiteral("quickly failing");
        MockOllama mock;
        mock.showReply = showWithWindow(16384);
        mock.start();
        mock.chatHandler = plain;
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        if (hang) mock.showDelayMs = 6000;
        if (slow) mock.showDelayMs = 1500;
        if (!hang) mock.showFailures = 1000;
        AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("slow-show-model"));
        bool lastHeld = false;  // the last send waited for /api/show
        auto timedSend = [&](const QString &q) {
            const int before = modelRequestsOf(mock).size();
            QElapsedTimer t;
            t.start();
            AIPanelTestAccess::send(panel, q);
            lastHeld = AIPanelTestAccess::sendHeld(panel);
            waitUntil([&]() { return modelRequestsOf(mock).size() > before; }, 9000);
            const qint64 ms = t.elapsed();
            // A first plain question goes to /api/generate: count it as sent.
            waitForTurnEnd(panel, mock, 10000, false,
                           [&]() { return modelRequestsOf(mock).size() > before; });
            return ms;
        };
        const int showsBefore = mock.count(QStringLiteral("/api/show"));
        const qint64 first = timedSend(QStringLiteral("first question"));
        const int runOutFirst = AIPanelTestAccess::probeWaitsRunOut(panel);
        const qint64 second = timedSend(QStringLiteral("second question"));
        const bool secondHeld = lastHeld;
        const qint64 third = timedSend(QStringLiteral("third question"));
        const bool thirdHeld = lastHeld;
        // Which ended each wait is counted, not timed: the 2 s limit for a
        // hang, the failure's answer otherwise (lower bounds only, so a slow
        // machine stays green). After a hang or a slow failure later sends do
        // not wait; after a quick one they wait again, and the failure ends it.
        const bool firstOk = hang ? first >= 1900 && runOutFirst == 1
                             : slow ? first >= 1400 && runOutFirst == 0
                                    : runOutFirst == 0;
        const bool laterOk = (hang || slow) ? !secondHeld && !thirdHeld : true;
        check(QStringLiteral("P %1 /api/show: the first send waited (%2 ms, %3 run out), later ones not "
                             "(%4, %5 ms; held %6, %7)")
                  .arg(kind).arg(first).arg(runOutFirst).arg(second).arg(third).arg(secondHeld).arg(thirdHeld),
              firstOk && laterOk && modelRequestsOf(mock).size() == 3
                  && AIPanelTestAccess::probeWaitsRunOut(panel) == runOutFirst);
        if (!hang && !slow)  // a slow answer still in flight is not asked twice
            check(QStringLiteral("P %1 /api/show: asked again at each send (%2 -> %3)")
                      .arg(kind).arg(showsBefore).arg(mock.count(QStringLiteral("/api/show"))),
                  mock.count(QStringLiteral("/api/show")) >= showsBefore + 3);
        delete panel;
    }
    {
        // /api/show fails at once while the first send waits, then answers:
        // the next send waits for it again and uses the model's window.
        MockOllama mock;
        mock.showReply = showWithWindow(16384);
        mock.start();
        mock.chatHandler = plain;
        Config::instance().aiContextCap = 131072;
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        mock.showFailures = 1000;
        AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("flaky-show-model"));
        AIPanelTestAccess::send(panel, QStringLiteral("first question"));
        waitForTurnEnd(panel, mock, 10000, false, [&]() { return !modelRequestsOf(mock).isEmpty(); });
        const int shows = mock.count(QStringLiteral("/api/show"));
        const int sent = modelRequestsOf(mock).size();
        mock.showFailures = 0;
        AIPanelTestAccess::send(panel, QStringLiteral("second question"));
        waitForTurnEnd(panel, mock, 10000);
        const auto reqs = modelRequestsOf(mock);
        const int n = reqs.size() > sent ? numCtxOf(reqs.at(sent)) : -1;
        check(QStringLiteral("P quick failure: vacuity: the first send went after a failed /api/show (%1 requests, %2 asks)")
                  .arg(sent).arg(shows),
              sent == 1 && shows >= 1);
        check(QStringLiteral("P quick failure: the next send waited for /api/show and used its window (%1)").arg(n),
              n == 16384);
        Config::instance().aiContextCap = 0;
        delete panel;
    }
    {
        // /api/show answers too late: the send goes after 2 s with the
        // default window; the answer (trained 2048) arrives before the
        // reply, whose prompt filled 2048 tokens: that is a prompt cut.
        MockOllama mock;
        mock.showReply = showWithWindow(2048);
        mock.start();
        // Released before /api/show answered, the model's tools are not
        // known: the request may go to /api/chat or /api/generate.
        mock.chatHandler = [](const QJsonObject &) {
            return chatReply(QStringLiteral("OK"), QJsonArray(), QJsonObject{{"prompt_eval_count", 2048}});
        };
        mock.generateExtra = QJsonObject{{"prompt_eval_count", 2048}};
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        mock.showDelayMs = 2600;
        mock.chatDelayMs = 1500;
        mock.generateDelayMs = 1500;
        auto modelRequests = [&mock]() { return modelRequestsOf(mock); };
        AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("slow-model"));
        int cutAt = -1;
        QObject ctx;
        QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::promptTruncated, &ctx,
                         [&](int, int numCtx) { cutAt = numCtx; });
        QElapsedTimer t;
        t.start();
        AIPanelTestAccess::send(panel, QStringLiteral("first question"));
        waitUntil([&]() { return !modelRequests().isEmpty(); }, 6000);
        const qint64 ms = t.elapsed();
        waitForTurnEnd(panel, mock, 15000, false, [&]() { return !modelRequests().isEmpty(); });
        const auto reqs = modelRequests();
        check(QStringLiteral("P slow /api/show: the send waited at most 2 s (%1 ms), with the unknown-model "
                             "window, not the late answer (%2)")
                  .arg(ms).arg(numCtxOf(reqs.value(0))),
              reqs.size() == 1 && ms >= 1800 && AIPanelTestAccess::probeWaitsRunOut(panel) == 1
                  && numCtxOf(reqs.value(0)) > 2048);
        check(QStringLiteral("P slow /api/show: the cut is judged against the trained 2048 (%1)").arg(cutAt),
              cutAt == 2048);
        delete panel;
    }
    {
        // No server: the send fails at once, nothing hangs.
        QTcpServer tmp;
        tmp.listen(QHostAddress::LocalHost, 0);
        const quint16 port = tmp.serverPort();
        tmp.close();
        // What this system takes to refuse a connection to a closed local
        // port: about nothing on Linux and macOS; Windows retries the
        // connection for about 2 s before it reports the refusal.
        qint64 refuseMs = 0;
        {
            QTcpSocket probe;
            QElapsedTimer t;
            t.start();
            probe.connectToHost(QHostAddress::LocalHost, port);
            probe.waitForConnected(10000);
            refuseMs = t.elapsed();
        }
        MockOllama mock;
        mock.start();
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        const QString dead = QStringLiteral("http://127.0.0.1:%1").arg(port);
        AIPanelTestAccess::client(panel)->setBaseUrl(dead);
        QString err;
        QObject ctx;
        QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx,
                         [&](const QString &e) { err = e; });
        qint64 worst = 0;
        int failed = 0;
        for (int i = 0; i < 3; ++i) {
            err.clear();
            QElapsedTimer t;
            t.start();
            AIPanelTestAccess::send(panel, QStringLiteral("question %1").arg(i));
            if (waitUntil([&]() { return !err.isEmpty(); }, 10000)) ++failed;
            worst = qMax(worst, t.elapsed());
            settle(50);
        }
        std::printf("  [info] no server: the error came after at most %lld ms (a refused connection "
                    "takes %lld ms here)\n", (long long)worst, (long long)refuseMs);
        // The refusal ends each wait for /api/show, none runs out. Where the
        // system itself takes most of the wait to refuse, the first wait runs
        // out before it, and no later send waits again.
        const int waitsRunOut = AIPanelTestAccess::probeWaitsRunOut(panel);
        const bool slowRefusal = refuseMs >= AIPanelTestAccess::probeWaitMs() / 2;
        const qint64 bound = (slowRefusal ? AIPanelTestAccess::probeWaitMs() : 0) + 2 * refuseMs + 1500;
        check(QStringLiteral("P no server: every send fails as soon as the connection is refused (worst %1 ms, "
                             "at most %2; %3 waits run out, at most %4), nothing runs on")
                  .arg(worst).arg(bound).arg(waitsRunOut).arg(slowRefusal ? 1 : 0),
              failed == 3 && worst <= bound && waitsRunOut <= (slowRefusal ? 1 : 0)
                  && !AIPanelTestAccess::turnRunning(panel));
        delete panel;
    }
    Config::instance().aiContextCap = capBefore;
}

// ═══════════════════════════════════════════════════════════════════════
// Q — the end of a turn: a continuation whose reply ends cleanly without
// its done frame is a cut-off reply; the text after a tool round starts a
// new paragraph; a deleted panel or an event loop told to exit (the
// application quitting) during a query's wait sends nothing; a call or a
// held stream end of an earlier turn is never acted on.
// ═══════════════════════════════════════════════════════════════════════
static void testTurnEdges(const QString &ws) {
    std::printf("\n=== Q: cut continuations, paragraphs, deleted panel, exit, stale work ===\n");
    {
        MockOllama mock;
        mock.start();
        mock.chatHandler = [](const QJsonObject &body) -> QByteArray {
            if (toolResultsOf(body) == 0)
                return chatReply(QStringLiteral("Checking."),
                                 QJsonArray{toolCall("read_file", QJsonObject{{"path", "a.txt"}})});
            // Text, then the connection closes cleanly with no done frame.
            return ndjson(QJsonObject{{"message", QJsonObject{{"role", "assistant"}, {"content", "PARTIAL"}}},
                                      {"done", false}});
        };
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        AIPanelTestAccess::send(panel, QStringLiteral("question"));
        check("Q cut continuation: the turn ended", waitForTurnEnd(panel, mock));
        check(QStringLiteral("Q cut continuation: shown as cut off (%1)").arg(AIPanelTestAccess::truncatedReason(panel)),
              mock.chatRequests().size() == 2 && AIPanelTestAccess::truncatedActive(panel)
                  && AIPanelTestAccess::truncatedReason(panel).startsWith(QStringLiteral("backend-abort")));
        check(QStringLiteral("Q paragraphs: the answer after the tool round is a new paragraph (\"%1\")")
                  .arg(AIPanelTestAccess::lastAssistantText(panel).replace('\n', QStringLiteral("\\n"))),
              AIPanelTestAccess::lastAssistantText(panel) == QStringLiteral("Checking.\n\nPARTIAL"));
        delete panel;
    }
    if (QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        setupSlowDb(ws);
        for (const char *variant : {"delete", "exit"}) {
            const QString v = QString::fromLatin1(variant);
            MockOllama mock;
            mock.start(/*ownThread=*/true);
            mock.chatHandler = [](const QJsonObject &body) -> QByteArray {
                if (toolResultsOf(body) == 0)
                    return chatReply(QStringLiteral("Counting."),
                                     QJsonArray{toolCall("query_sql", slowReadCall(kSlowCount))});
                return chatReply(QStringLiteral("ANSWER"), QJsonArray());
            };
            QPointer<AIPanel> panel = makePanel(mock, ws);
            panel->show();
            AIPanelTestAccess::setData(panel);
            QElapsedTimer clock;
            clock.start();
            qint64 seenAt = -1;
            bool acted = false;
            QTimer poll;
            poll.setInterval(5);
            QObject::connect(&poll, &QTimer::timeout, [&]() {
                if (!panel || acted) return;
                if (AIPanelTestAccess::inDbQueryWait(panel) && seenAt < 0) seenAt = clock.elapsed();
                if (seenAt >= 0 && clock.elapsed() - seenAt > 100) {
                    acted = true;
                    if (v == "delete") delete panel.data();
                    else AIPanelTestAccess::exitWaitFromOutside(panel);
                }
            });
            poll.start();
            AIPanelTestAccess::send(panel, QStringLiteral("question"));
            waitUntil([&]() { return acted; }, 30000);
            settle(2500);  // the query ends meanwhile; nothing may follow
            poll.stop();
            check(QStringLiteral("Q %1 during a query's wait: vacuity, it happened in the wait").arg(v), acted);
            check(QStringLiteral("Q %1 during a query's wait: nothing more was sent (%2 requests)")
                      .arg(v).arg(mock.chatRequests().size()),
                  mock.chatRequests().size() == 1);
            if (v == "exit")
                check("Q exit during a query's wait: the turn ended", panel && !AIPanelTestAccess::inDbQueryWait(panel)
                          && AIPanelTestAccess::pendingResults(panel) == 0);
            delete panel.data();
            settle(50);
        }
    }
    int reportedCuts = 0;
    bool judged[4] = {false, false, false, false};
    // A variant whose cut the network layer took as a clean end (it depends
    // on timing, more so under load) is tried again, up to 3 times.
    for (int attempt = 0; attempt < 12; ++attempt) {
        const int variant = attempt % 4;
        if (attempt >= 4 && judged[variant]) continue;
        // The connection is lost after the model asked for a tool, before
        // the reply's end (finish_reason / done frame): the turn ends with
        // the explanation; the call (whose arguments may be cut) is not run.
        // With and without text before the call.
        const bool oa = variant & 1;
        const QString said = (variant & 2) ? QString() : QStringLiteral("Reading.");
        const QString tag = QStringLiteral("Q %1 lost after a tool call (%2):")
                                .arg(oa ? "OpenAI" : "Ollama", said.isEmpty() ? "no text" : "with text");
        MockOllama mock;
        mock.start(/*ownThread=*/true);
        auto answer = [oa, said](const QJsonObject &) -> QByteArray {
            const QJsonObject args{{"path", "a.txt"}};
            return oa ? sseReply(said, QStringLiteral("read_file"), args, "call_1")
                      : chatReply(said, QJsonArray{toolCall("read_file", args)});
        };
        mock.chatHandler = answer;
        mock.openAiHandler = answer;
        mock.splitDelayMs = 300;
        mock.splitAt = [answer, oa](const QJsonObject &body) {
            const QByteArray all = answer(body);
            // Ollama: after the tool-call frame; OpenAI: after the arguments delta.
            return oa ? int(all.indexOf("data: {\"choices\":[{\"delta\":{},\"finish_reason\""))
                      : int(all.indexOf('\n') + 1);
        };
        mock.dropAfterSplit = [](const QJsonObject &) { return true; };
        mock.connectionClose = false;  // the cut is reported as a lost connection
        AIPanel *panel = makePanel(mock, ws, oa);
        AIPanelTestAccess::setCodingAsk(panel);
        // How the network layer ended the first reply: an error (the cut is
        // reported) or a clean end (it took the close as the end of the
        // body: then the reply is one without its end marker, which goes on).
        QString err, first;
        QObject ctx;
        QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx, [&](const QString &e) {
            if (first.isEmpty()) first = QStringLiteral("error: ") + e;
            err = e;
        });
        QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::finished, &ctx, [&](const QString &) {
            if (first.isEmpty()) first = QStringLiteral("clean end");
        });
        AIPanelTestAccess::send(panel, QStringLiteral("question"));
        waitUntil([&]() { return !err.isEmpty() && !AIPanelTestAccess::turnRunning(panel); }, 15000);
        settle(400);
        if (!first.startsWith(QLatin1String("error: "))) {
            std::printf("  [info] %s the network layer reported the cut as a clean end; not judged\n",
                        qPrintable(tag));
            delete panel;
            continue;
        }
        ++reportedCuts;
        judged[variant] = true;
        err = first.mid(7);
        check(tag + QStringLiteral(" vacuity: the cut came after the call (split at %1)")
                        .arg(mock.splitAt(QJsonObject())),
              mock.splitAt(QJsonObject()) > 0);
        check(tag + QStringLiteral(" the turn ended with the explanation (\"%1\")").arg(err.left(90)),
              err.startsWith(trHead("OllamaClient", "The connection to the AI server was lost before its reply ended (%1), after the model asked for a tool. The turn ended; ask again to go on."))
                  && err.endsWith(trTail("OllamaClient", "The connection to the AI server was lost before its reply ended (%1), after the model asked for a tool. The turn ended; ask again to go on.")) && !AIPanelTestAccess::turnRunning(panel));
        int withResults = 0;
        for (const auto &r : mock.chatRequests()) withResults += toolResultsOf(r.body) > 0;
        check(tag + QStringLiteral(" no tool result was sent, none queued (%1 requests, %2 with results)")
                        .arg(mock.chatRequests().size()).arg(withResults),
              withResults == 0 && AIPanelTestAccess::pendingResults(panel) == 0);
        delete panel;
    }
    check(QStringLiteral("Q lost after a tool call: vacuity, the cut was reported as an error in %1 of 4 cases")
              .arg(reportedCuts),
          reportedCuts >= 2);
    {
        // A queued call or a held stream end of an earlier turn is dropped.
        MockOllama mock;
        mock.start();
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        const QJsonObject args{{"path", "a.txt"}};
        AIPanelTestAccess::queueCall(panel, QStringLiteral("old"), QStringLiteral("read_file"), args, true);
        AIPanelTestAccess::drain(panel);
        const int afterStale = AIPanelTestAccess::pendingResults(panel);
        AIPanelTestAccess::queueCall(panel, QStringLiteral("cur"), QStringLiteral("read_file"), args, false);
        AIPanelTestAccess::drain(panel);
        check(QStringLiteral("Q a call of an earlier turn is not run (%1 results), one of this turn is (%2)")
                  .arg(afterStale).arg(AIPanelTestAccess::pendingResults(panel)),
              afterStale == 0 && AIPanelTestAccess::pendingResults(panel) == 1);
        AIPanelTestAccess::holdStreamEnd(panel, QStringLiteral("STALE END"), true);
        AIPanelTestAccess::drain(panel);
        const QString afterStaleEnd = AIPanelTestAccess::lastResponse(panel);
        AIPanelTestAccess::holdStreamEnd(panel, QStringLiteral("CURRENT END"), false);
        AIPanelTestAccess::drain(panel);
        check(QStringLiteral("Q a held stream end of an earlier turn is dropped (\"%1\"), this turn's is handled (\"%2\")")
                  .arg(afterStaleEnd, AIPanelTestAccess::lastResponse(panel)),
              afterStaleEnd != QStringLiteral("STALE END")
                  && AIPanelTestAccess::lastResponse(panel) == QStringLiteral("CURRENT END"));
        delete panel;
    }
}

// ═══════════════════════════════════════════════════════════════════════
// G2 — the call has already run when its stream ends: the done frame (with
// a stray frame after it) or, with no done frame, the end of the connection
// comes later. The continuation started from that end is the one that goes
// on: the old reply's reader and cleanup must not touch it.
// ═══════════════════════════════════════════════════════════════════════
static void testStreamEndAfterCallsRan(const QString &ws) {
    std::printf("\n=== G2: the stream ends after its tool call already ran ===\n");
    const char *shapes[] = {"late-done", "late-close"};
    for (const char *shapeName : shapes) {
        const QString shape = QString::fromLatin1(shapeName);
        MockOllama mock;
        mock.start();
        mock.closeDelimited = true;
        mock.splitDelayMs = 400;
        auto answer = [shape](const QJsonObject &body) -> QByteArray {
            const bool first = lastUserOfBody(body).contains("first")
                               && toolMsgsOf(MockOllama::Request{QString(), body, QByteArray()}) == 0;
            if (!first) return chatReply(QStringLiteral("ANSWER AFTER 1 TOOL RESULTS"), QJsonArray());
            const QJsonArray calls{toolCall("list_dir", QJsonObject{{"path", "."}})};
            QByteArray out = ndjson(QJsonObject{
                {"message", QJsonObject{{"role", "assistant"}, {"content", "Looking."}, {"tool_calls", calls}}},
                {"done", false}});
            if (shape == "late-done") {
                out += ndjson(QJsonObject{{"message", QJsonObject{{"role", "assistant"}, {"content", ""}}},
                                          {"done", true}, {"done_reason", "stop"}});
                // A stray frame after done must not reach the next request.
                out += ndjson(QJsonObject{{"message", QJsonObject{{"role", "assistant"},
                                                                  {"content", "STALE TAIL"}}},
                                          {"done", false}});
            }
            return out;
        };
        mock.chatHandler = answer;
        mock.splitAt = [answer](const QJsonObject &body) {
            const QByteArray all = answer(body);
            if (!lastUserOfBody(body).contains("first")) return -1;
            return int(all.indexOf('\n') + 1);  // the tool-call frame now, the rest later
        };
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setCodingAsk(panel);
        QObject ctx;
        QString errorSeen;
        bool ranBeforeEnd = false;
        int finishedCount = 0;
        QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx,
                         [&](const QString &e) { errorSeen = e; });
        QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::finished, &ctx,
                         [&](const QString &) {
            if (++finishedCount == 1) ranBeforeEnd = !AIPanelTestAccess::turnActions(panel).isEmpty();
        });
        AIPanelTestAccess::send(panel, QStringLiteral("first question"));
        const bool ended = waitForTurnEnd(panel, mock, 20000);
        const auto reqs = mock.chatRequests();
        const QString last = AIPanelTestAccess::lastAssistantText(panel);
        check(shape + QStringLiteral(": vacuity: the call ran before its stream ended"), ranBeforeEnd);
        check(shape + QStringLiteral(": the turn ended"), ended);
        check(shape + QStringLiteral(": answered after the result (\"%1\", %2 requests, error \"%3\")")
                          .arg(last.left(60)).arg(reqs.size()).arg(errorSeen.left(60)),
              reqs.size() == 2 && last.contains("ANSWER AFTER 1 TOOL RESULTS") && errorSeen.isEmpty());
        check(shape + QStringLiteral(": nothing of the old stream after the answer"),
              !last.contains("STALE"));
        delete panel;
    }
}

// ═══════════════════════════════════════════════════════════════════════
// H — reply room over a grid: Agent turns writing 3 KB files and Data turns
// with ~2 KB query results, 25 rounds, on both wires, windows 4096..32768.
// Every request keeps a minimum reply: tool rounds min(reserve, 1024), the
// final round the full reserve (checked per window below).
// ═══════════════════════════════════════════════════════════════════════
static QString codeLike(int bytes, int seed) {
    QString out;
    for (int i = 0; out.size() < bytes; ++i)
        out += QStringLiteral("    int value%1 = compute(input[%2], factor * %3);  // step %1\n")
                   .arg(i).arg(i + seed).arg(seed % 7 + 2);
    return out.left(bytes);
}

static void testReplyRoomGrid(const QString &ws) {
    std::printf("\n=== H: minimum reply room over a grid of windows, modes and wires ===\n");
    const bool haveSqlite = QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"));
    struct Row { QString name; int window; int minTool; int minFinal; int tools; bool ran; };
    QVector<Row> table;
    for (const bool oa : {false, true}) {
        for (const bool data : {false, true}) {
            if (data && !haveSqlite) continue;
            for (const int window : {4096, 8192, 16384, 32768}) {
                MockOllama mock;
                mock.start();
                if (oa)
                    mock.modelsReply = QByteArray(R"({"object":"list","data":[{"id":"mock-model","context_length":)")
                                       + QByteArray::number(window) + "}]}";
                else
                    mock.showReply = showWithWindow(window);
                Config::instance().aiContextCap = oa ? 0 : window;
                int seq = 0;
                auto toolRound = [](const QJsonObject &body) {
                    return body.contains("tools") && body.value("tool_choice").toString() != "none";
                };
                mock.chatHandler = [&seq, data, toolRound](const QJsonObject &body) -> QByteArray {
                    if (!toolRound(body)) return chatReply(QStringLiteral("FINAL ANSWER"), QJsonArray());
                    ++seq;
                    return data ? chatReply(QString(), QJsonArray{toolCall("query_sql", QJsonObject{
                                      {"connection_name", "nums"},
                                      {"sql", QStringLiteral("SELECT * FROM t WHERE id >= %1 LIMIT 50").arg(seq * 50)}})})
                                : chatReply(QString(), QJsonArray{toolCall("write_file", QJsonObject{
                                      {"path", QStringLiteral("grid/f%1.cpp").arg(seq)},
                                      {"content", codeLike(3000, seq)}})});
                };
                mock.openAiHandler = [&seq, data, toolRound](const QJsonObject &body) -> QByteArray {
                    if (!toolRound(body)) return sseReply(QStringLiteral("FINAL ANSWER"), QString(), QJsonObject(), QString());
                    ++seq;
                    return data ? sseReply(QString(), "query_sql", QJsonObject{
                                      {"connection_name", "nums"},
                                      {"sql", QStringLiteral("SELECT * FROM t WHERE id >= %1 LIMIT 50").arg(seq * 50)}},
                                      QStringLiteral("call_%1").arg(seq))
                                : sseReply(QString(), "write_file", QJsonObject{
                                      {"path", QStringLiteral("grid/f%1.cpp").arg(seq)},
                                      {"content", codeLike(3000, seq)}}, QStringLiteral("call_%1").arg(seq));
                };
                AIPanel *panel = makePanel(mock, ws, oa);
                panel->show();
                if (data) AIPanelTestAccess::setData(panel);
                else AIPanelTestAccess::setAgent(panel);
                QString errorSeen;
                QObject ctx;
                QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx,
                                 [&](const QString &m) { errorSeen = m; });
                AIPanelTestAccess::send(panel, data ? QStringLiteral("Look at the rows, page by page.")
                                                    : QStringLiteral("Generate 25 files."));
                const bool ended = waitForTurnEnd(panel, mock, 120000, /*autoApprove=*/true,
                                                  [&]() { return !errorSeen.isEmpty(); });
                const auto reqs = mock.chatRequests();
                Row row{QStringLiteral("%1 %2 %3").arg(oa ? "OpenAI" : "Ollama", data ? "Data" : "Agent").arg(window),
                        window, 1 << 30, 1 << 30, 0, !reqs.isEmpty()};
                for (const auto &r : reqs) {
                    const int reply = oa ? r.body.value("max_tokens").toInt(r.body.value("max_completion_tokens").toInt())
                                         : r.body.value("options").toObject().value("num_predict").toInt();
                    if (toolRound(r.body)) {
                        row.minTool = qMin(row.minTool, reply);
                        ++row.tools;
                    } else {
                        row.minFinal = qMin(row.minFinal, reply);
                    }
                }
                const WireCheck wc = checkRequests(reqs, oa ? window : 0);
                const QString tag = row.name + QStringLiteral(":");
                if (reqs.isEmpty()) {
                    // Refused before anything was sent: the essentials do not fit.
                    check(tag + QStringLiteral(" not sent, with the reason (\"%1\")").arg(errorSeen.left(50)),
                          errorSeen.startsWith(trHead("OllamaClient", "This request was not sent: the system prompt, the tool definitions and your message need about %1 tokens, more than the window leaves after room for the reply.")) ||
                              errorSeen.startsWith(trHead("OllamaClient", "This request was not sent: the system prompt and your message need about %1 tokens, more than the window leaves after room for the reply.")));
                } else {
                    const int reserve = AiContextBudget::replyReserve(window);
                    const int wantTool = qMin(reserve, AiContextBudget::kToolRoundReply);
                    check(tag + QStringLiteral(" the turn ended with an answer (%1 tool rounds)").arg(row.tools),
                          ended && AIPanelTestAccess::lastAssistantText(panel).contains("FINAL ANSWER"));
                    check(tag + QStringLiteral(" every request fits %1").arg(wc.firstBad), wc.allFit);
                    check(tag + " pairs intact, no two assistant messages in a row",
                          wc.pairsOk && wc.alternationOk);
                    check(tag + QStringLiteral(" tool rounds keep >= %1 for the reply (min %2)")
                                    .arg(wantTool).arg(row.minTool),
                          row.tools == 0 || row.minTool >= wantTool);
                    // The final round leaves the full reserve when its system
                    // prompt, user message, tool definitions and the newest
                    // call with one short result fit with it; otherwise the
                    // hard limit's min(512, reserve).
                    int finalEss = 0;
                    for (const auto &r : reqs) {
                        if (toolRound(r.body)) continue;
                        int e = r.body.contains("tools") ? AiContextBudget::estimateJsonTokens(r.body.value("tools").toArray()) : 0;
                        for (const QJsonValue &m : r.body.value("messages").toArray())
                            if (m.toObject().value("role").toString() == "system" || m.toObject().value("role").toString() == "user")
                                e += AiContextBudget::messageTokens(m.toObject());
                        finalEss = qMax(finalEss, e + 400);
                    }
                    const bool tight = finalEss > AiContextBudget::promptBudget(window, 0);
                    const int wantFinal = tight ? qMin(512, reserve) : reserve;
                    check(tag + QStringLiteral(" the final answer keeps >= %1 (min %2%3)").arg(wantFinal).arg(row.minFinal)
                                    .arg(tight ? QStringLiteral(", essentials leave less than the reserve") : QString()),
                          row.minFinal >= wantFinal);
                }
                table.append(row);
                delete panel;
                Config::instance().aiContextCap = 0;
            }
        }
    }
    std::printf("  [info] minimum reply (num_predict / max_tokens) per class:\n");
    for (const Row &r : table)
        std::printf("  [info]   %-22s tool rounds %5s  final %5s\n", qPrintable(r.name),
                    qPrintable(r.ran && r.tools ? QString::number(r.minTool) : QStringLiteral("-")),
                    qPrintable(r.ran && r.minFinal < (1 << 30) ? QString::number(r.minFinal) : QStringLiteral("-")));
}

// ═══════════════════════════════════════════════════════════════════════
// I — the capability cache follows the server: after the base URL changes
// the new server is asked, and localhost / 127.0.0.1 / a trailing slash
// are one server.
// ═══════════════════════════════════════════════════════════════════════
static void testCapsFollowServer(const QString &ws) {
    std::printf("\n=== I: capabilities and window are asked again of a new server ===\n");
    check("key: localhost and 127.0.0.1 are one host",
          OllamaClient::normalisedBaseUrl("http://LOCALHOST:11434/")
              == OllamaClient::normalisedBaseUrl("http://127.0.0.1:11434"));
    check("key: ::1 too", OllamaClient::normalisedBaseUrl("http://[::1]:11434")
                              == OllamaClient::normalisedBaseUrl("http://localhost:11434"));
    check("key: another port is another server",
          OllamaClient::normalisedBaseUrl("http://localhost:11435")
              != OllamaClient::normalisedBaseUrl("http://localhost:11434"));
    MockOllama a, b;
    a.start();
    b.start();
    a.showReply = showWithWindow(8192);
    b.showReply = showWithWindow(32768);
    a.chatHandler = b.chatHandler = [](const QJsonObject &) {
        return chatReply(QStringLiteral("ok"), QJsonArray());
    };
    Config::instance().aiContextCap = 32768;
    AIPanel *panel = makePanel(a, ws);
    AIPanelTestAccess::setCodingAsk(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("hello"));
    waitForTurnEnd(panel, a);
    const int ctxA = a.chatRequests().isEmpty() ? -1 : numCtxOf(a.chatRequests().last());
    // Same server, other spelling: no new probe.
    const int showsA = a.count("/api/show");
    AIPanelTestAccess::client(panel)->setBaseUrl(a.url().replace("127.0.0.1", "localhost"));
    AIPanelTestAccess::send(panel, QStringLiteral("hello again"));
    waitForTurnEnd(panel, a);
    check(QStringLiteral("same server spelled differently: not asked again (%1 -> %2)")
              .arg(showsA).arg(a.count("/api/show")),
          a.count("/api/show") == showsA);
    // Another server: asked at the next send; the send after uses its window.
    AIPanelTestAccess::client(panel)->setBaseUrl(b.url());
    AIPanelTestAccess::send(panel, QStringLiteral("first on b"));
    waitForTurnEnd(panel, b);
    check(QStringLiteral("a new server is asked (%1 /api/show)").arg(b.count("/api/show")),
          b.count("/api/show") >= 1);
    AIPanelTestAccess::send(panel, QStringLiteral("second on b"));
    waitForTurnEnd(panel, b);
    const int ctxB = b.chatRequests().isEmpty() ? -1 : numCtxOf(b.chatRequests().last());
    check(QStringLiteral("its window is used with the user's limit (%1 on a, %2 on b)").arg(ctxA).arg(ctxB),
          ctxA == 8192 && ctxB == 32768);
    delete panel;
    Config::instance().aiContextCap = 0;
}

// ═══════════════════════════════════════════════════════════════════════
// J — the first message of a plain chat on Ollama (/api/generate) is
// checked against the same window as /api/chat (8192 by default): too
// large is not sent, with the reason.
// ═══════════════════════════════════════════════════════════════════════
static void testGenerateEndpointFits(const QString &ws) {
    std::printf("\n=== J: a plain chat's first message is fitted to /api/generate's window ===\n");
    MockOllama mock;
    mock.start();
    mock.showReply = showWithWindow(131072);
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setPlainChat(panel);
    QString errorSeen;
    QObject ctx;
    QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx,
                     [&](const QString &m) { errorSeen = m; });
    AIPanelTestAccess::send(panel, QStringLiteral("hello"));
    waitForTurnEnd(panel, mock, 30000, false, [&]() { return mock.count("/api/generate") > 0; });
    int gens = mock.count("/api/generate");
    int numCtx = -1;
    for (const auto &r : mock.allRequests())  // the last /api/generate body
        if (r.path == "/api/generate") numCtx = r.body.value("options").toObject().value("num_ctx").toInt();
    check(QStringLiteral("a short first message goes to /api/generate with num_ctx %1 (%2)")
              .arg(AiContextBudget::kOllamaChatDefault).arg(numCtx),
          gens == 1 && numCtx == AiContextBudget::kOllamaChatDefault);
    delete panel;
    // A paste far larger than that window: refused before sending.
    MockOllama mock2;
    mock2.start();
    mock2.showReply = showWithWindow(131072);
    panel = makePanel(mock2, ws);
    AIPanelTestAccess::setPlainChat(panel);
    QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx,
                     [&](const QString &m) { errorSeen = m; });
    errorSeen.clear();
    QString big;
    for (int i = 0; i < 1200; ++i) big += QStringLiteral("Line %1 of a long pasted report about the quarterly numbers.\n").arg(i);
    AIPanelTestAccess::send(panel, big);
    waitUntil([&]() { return !errorSeen.isEmpty(); }, 5000);
    check(QStringLiteral("a paste too large for it is not sent, with the reason (\"%1\")").arg(errorSeen.left(70)),
          mock2.count("/api/generate") == 0 && !errorSeen.isEmpty());
    // The advice works: the model is known to take 131072 tokens, so raising
    // the Context limit lets it through.
    check(QStringLiteral("the refusal suggests raising the Context limit, which works here"),
          errorSeen.contains(OllamaClient::tr("Raise the Context limit in AI Settings: the model is "
                                              "trained on %1 tokens.").arg(131072)));
    Config::instance().aiContextCap = 131072;
    mock2.chatHandler = [](const QJsonObject &) { return chatReply(QStringLiteral("LONG PASTE READ"), QJsonArray()); };
    const int sentBefore = modelRequestsOf(mock2).size();
    errorSeen.clear();
    AIPanelTestAccess::send(panel, big);
    waitForTurnEnd(panel, mock2, 30000, false, [&]() { return modelRequestsOf(mock2).size() > sentBefore; });
    check(QStringLiteral("with the Context limit raised it is sent (%1 requests, error \"%2\")")
              .arg(modelRequestsOf(mock2).size() - sentBefore).arg(errorSeen.left(60)),
          modelRequestsOf(mock2).size() == sentBefore + 1 && errorSeen.isEmpty());
    Config::instance().aiContextCap = 0;
    delete panel;

    // Callers that build their own client and never ask the server about
    // the model (AI Fix in the JSON/HTML/SQL tools, the SQL formatter and
    // Noter's Extract create it as below; the inline edit dialog creates its
    // own): a long prompt is sent with the default num_ctx, not refused.
    QString note;
    while (note.toUtf8().size() < 16 * 1024)
        note += QStringLiteral("Meeting note line about the plan, owners and the next dates.\n");
    {
        MockOllama mock3;
        mock3.start();
        Config::instance().aiBaseUrl = mock3.url();
        Config::instance().aiBackend = QStringLiteral("Ollama");
        auto *client = new OllamaClient;
        client->setModel(QStringLiteral("mock-model"));
        QString err;
        bool done = false;
        QObject::connect(client, &OllamaClient::error, &ctx, [&](const QString &m) { err = m; done = true; });
        QObject::connect(client, &OllamaClient::finished, &ctx, [&](const QString &) { done = true; });
        client->generate(QStringLiteral("Fix this:\n") + note, QStringLiteral("You fix text."), false);
        waitUntil([&]() { return done; }, 15000);
        int ctxSent = -1, predict = -1;
        for (const auto &r : mock3.allRequests())
            if (r.path == "/api/generate") {
                ctxSent = r.body.value("options").toObject().value("num_ctx").toInt();
                predict = r.body.value("options").toObject().value("num_predict").toInt();
            }
        check(QStringLiteral("own client (AI Fix, SQL formatter, Noter): a 16 KB prompt is sent as before "
                             "(num_ctx %1, num_predict %2, error \"%3\")")
                  .arg(ctxSent).arg(predict).arg(err.left(60)),
              mock3.count("/api/generate") == 1 && ctxSent == AiContextBudget::kOllamaChatDefault
                  && predict == AiContextBudget::kMaxReply && err.isEmpty());
        delete client;
    }
    {
        MockOllama mock4;
        mock4.start();
        Config::instance().aiBaseUrl = mock4.url();
        Config::instance().aiBackend = QStringLiteral("Ollama");
        InlineEditDialog dlg(note, QStringLiteral("notes.txt"), QStringLiteral("text"), QStringLiteral("mock-model"));
        // The prompt page is the stack's first.
        QStackedWidget *stack = dlg.findChild<QStackedWidget *>();
        QWidget *page = stack ? stack->widget(0) : nullptr;
        QPlainTextEdit *prompt = page ? page->findChild<QPlainTextEdit *>() : nullptr;
        check(QStringLiteral("inline edit: vacuity: its prompt box (stack %1, page %2)").arg(stack != nullptr).arg(page != nullptr),
              prompt != nullptr);
        if (prompt) {
            prompt->setPlainText(QStringLiteral("Shorten it."));
            QMetaObject::invokeMethod(&dlg, "onSendClicked");  // what Send does
            waitUntil([&]() { return mock4.count("/api/generate") > 0; }, 15000);
            settle(100);
            int ctxSent = -1;
            for (const auto &r : mock4.allRequests())
                if (r.path == "/api/generate") ctxSent = r.body.value("options").toObject().value("num_ctx").toInt();
            check(QStringLiteral("inline edit: a 16 KB selection is sent as before (num_ctx %1)").arg(ctxSent),
                  mock4.count("/api/generate") == 1 && ctxSent == AiContextBudget::kOllamaChatDefault);
        }
    }
}

// ═══════════════════════════════════════════════════════════════════════
// N6 — Stop reaches every approved change that has not started, whatever
// turn approved it, and is enabled for it with no turn running. Quitting or
// closing the panel runs none of them; a running one gets a bounded time.
// A change approved during a query's wait is launched as that wait ends,
// before anything after it runs.
// ═══════════════════════════════════════════════════════════════════════
static QJsonObject slowUpdateOf(int n) {
    return QJsonObject{{"connection_name", "slow"},
                       {"sql", QStringLiteral("UPDATE s SET v = (WITH RECURSIVE c(x) AS (SELECT 1 UNION ALL "
                                              "SELECT x + 1 FROM c WHERE x < %1) SELECT count(*) FROM c) "
                                              "WHERE id = 1").arg(n)}};
}
static QJsonObject plusOneCall() {
    return QJsonObject{{"connection_name", "slow"}, {"sql", "UPDATE s SET v = v + 1 WHERE id = 1"}};
}

static void testStopReachesEarlierChanges(const QString &ws) {
    std::printf("\n=== N6: Stop after Send stops the earlier turn's queued change ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    setupSlowDb(ws);
    resetSlowV();
    const int kLong = 60000000;  // several seconds
    MockOllama mock;
    mock.start(/*ownThread=*/true);
    mock.chatHandler = [kLong](const QJsonObject &body) -> QByteArray {
        const QString last = lastUserOfBody(body);
        const int tools = toolResultsOf(body);
        if (last.contains("first") && tools == 0)
            return chatReply(QStringLiteral("Two changes."),
                             QJsonArray{toolCall("query_sql", slowUpdateOf(kLong)), toolCall("query_sql", plusOneCall())});
        return chatReply(QStringLiteral("ANSWER %1").arg(tools), QJsonArray());
    };
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setData(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("first question"));
    const bool up = waitUntil([&]() { return AIPanelTestAccess::openApprovals(panel) == 2; }, 15000);
    check("N6 vacuity: two cards", up);
    if (!up) {
        delete panel;
        return;
    }
    const auto cs = AIPanelTestAccess::cards(panel);
    AIPanelTestAccess::clickCard(cs[0], true);
    AIPanelTestAccess::clickCard(cs[1], true);
    settle(100);
    AIPanelTestAccess::send(panel, QStringLiteral("second question"));
    const bool secondEnded = waitUntil([&]() { return !AIPanelTestAccess::turnRunning(panel)
                                                      && mock.chatRequests().size() >= 2; }, 15000);
    const int running = AIPanelTestAccess::runningChanges(panel);
    const bool stopOn = AIPanelTestAccess::stopEnabled(panel);
    check(QStringLiteral("N6 vacuity: the second turn ended while both changes are pending (%1)").arg(running),
          secondEnded && running == 2);
    check("N6 Stop is enabled with no turn running while changes are pending", stopOn);
    AIPanelTestAccess::clickStop(panel);
    waitUntil([&]() { return AIPanelTestAccess::runningChanges(panel) == 0; }, 90000);
    settle(300);
    check(QStringLiteral("N6 Stop after Send: the queued change of the earlier turn never ran (v = %1)").arg(slowV(), 0, 'f', 0),
          slowV() == double(kLong));
    check(QStringLiteral("N6 its card says it was not run (\"%1\")").arg(AIPanelTestAccess::cardOutcome(cs[1]).left(80)),
          AIPanelTestAccess::cardOutcome(cs[1]).contains(AIPanel::tr("not run: stopped before it started, nothing was changed"), Qt::CaseInsensitive));
    check("N6 Stop is disabled once nothing is pending", !AIPanelTestAccess::stopEnabled(panel));
    delete panel;
}

static void testChangesAtQuit(const QString &ws) {
    std::printf("\n=== N7: quitting or closing the panel runs no change that has not started ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    setupSlowDb(ws);
    MockOllama mock;
    mock.start(/*ownThread=*/true);
    mock.chatHandler = [](const QJsonObject &) { return chatReply(QStringLiteral("ok"), QJsonArray()); };
    auto finalV = [&]() {
        double v = -1;
        waitUntil([&]() { v = slowV(); return v == double(kSlowCount) || v == double(kSlowCount + 1); }, 60000);
        return v;
    };
    {
        // Quit: the running change finishes, the queued one does not run,
        // and the conversation says so.
        resetSlowV();
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setData(panel);
        AIPanelTestAccess::startChange(panel, slowUpdateCall());
        AIPanelTestAccess::startChange(panel, plusOneCall());
        const bool started = waitUntil([&]() { return AIPanelTestAccess::firstChangeStarted(panel); }, 15000);
        check("N7 quit vacuity: the first change runs, two pending, Stop enabled with no turn",
              started && AIPanelTestAccess::runningChanges(panel) == 2 && AIPanelTestAccess::stopEnabled(panel));
        AIPanelTestAccess::setCloseWait(60000);
        AIPanelTestAccess::quitClose(panel);
        const int left = AIPanelTestAccess::runningChanges(panel);
        const double v = finalV();
        settle(500);
        check(QStringLiteral("N7 quit: the running change finished, the queued one never ran (v = %1, %2 left)")
                  .arg(slowV(), 0, 'f', 0).arg(left),
              v == double(kSlowCount) && slowV() == double(kSlowCount) && left == 0);
        const QString notes = AIPanelTestAccess::lateNotices(panel).join(QStringLiteral(" | "));
        check(QStringLiteral("N7 quit: the conversation says it was not run (\"%1\")").arg(notes.left(160)),
              notes.contains(trHead("AIPanel", "An approved statement was not run: Notepatra was closing before it started (%1). Nothing was changed.")));
        delete panel;
    }
    {
        // The panel is closed (deleted): the same, with no panel to report to.
        resetSlowV();
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setData(panel);
        AIPanelTestAccess::startChange(panel, slowUpdateCall());
        AIPanelTestAccess::startChange(panel, plusOneCall());
        check("N7 panel closed vacuity: the first change runs",
              waitUntil([&]() { return AIPanelTestAccess::firstChangeStarted(panel); }, 15000));
        AIPanelTestAccess::setCloseWait(60000);
        delete panel;
        const double v = finalV();
        QThread::msleep(1500);
        check(QStringLiteral("N7 panel closed: the queued change never ran (v = %1, then %2)")
                  .arg(v, 0, 'f', 0).arg(slowV(), 0, 'f', 0),
              v == double(kSlowCount) && slowV() == double(kSlowCount));
    }
    {
        // A change still running past the bound is left behind: quitting
        // does not wait for it forever.
        resetSlowV();
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::setData(panel);
        // The same statement as above (seconds long, not minutes): it is
        // let finish at the end, so nothing of it stays in the pool.
        const auto pa = AIPanelTestAccess::startChange(panel, slowUpdateCall());
        const bool started = waitUntil([&]() { return AIPanelTestAccess::firstChangeStarted(panel); }, 15000);
        check("N7 bounded vacuity: the change's statement has started", started);
        AIPanelTestAccess::setCloseWait(300);
        QElapsedTimer t;
        t.start();
        AIPanelTestAccess::quitClose(panel);
        const qint64 ms = t.elapsed();
        const bool stillRunning = slowV() == 1.25;
        check(QStringLiteral("N7 bounded: quitting waited %1 ms for a change still running").arg(ms),
              ms < 3000 && stillRunning);
        check("N7 bounded: it is left running, so the exit skips static destruction",
              AIPanelTestAccess::changeLeftRunning());
        const QString notes = AIPanelTestAccess::lateNotices(panel).join(QStringLiteral(" | "));
        check(QStringLiteral("N7 bounded: the conversation says its outcome is not known (\"%1\")").arg(notes.left(160)),
              notes.contains(trHead("AIPanel", "An approved statement was still running when Notepatra closed (%1); its outcome is not known.")));
        delete panel;
        // Let it end before the next test.
        check("N7 bounded: the left-behind change ends",
              waitUntil([&]() { return !AIPanelTestAccess::changeLeftRunning(); }, 120000));
    }
    AIPanelTestAccess::setCloseWait(15000);
}

static void testChangeLaunchesWhenReadEnds(const QString &ws) {
    std::printf("\n=== N8: a change approved during a query's wait starts as the wait ends ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    setupSlowDb(ws);
    resetSlowV();
    MockOllama mock;
    mock.start(/*ownThread=*/true);
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setData(panel);
    int launchedDuring = -1;
    QTimer::singleShot(300, panel, [&]() {
        AIPanelTestAccess::startChange(panel, plusOneCall());
        launchedDuring = AIPanelTestAccess::launchedChanges(panel);
    });
    const AiTools::ToolResult r = AIPanelTestAccess::runDbTool(panel, slowReadCall(kSlowCount));
    // Nothing has been processed since the wait ended.
    const int launchedAfter = AIPanelTestAccess::launchedChanges(panel);
    check(QStringLiteral("N8 vacuity: the read ran (%1) and the change waited for it (%2 launched)")
              .arg(r.isError ? r.errorKind : QStringLiteral("ok")).arg(launchedDuring),
          !r.isError && launchedDuring == 0);
    check(QStringLiteral("N8 the change is launched as the read's wait ends (%1)").arg(launchedAfter),
          launchedAfter == 1);
    waitUntil([&]() { return AIPanelTestAccess::runningChanges(panel) == 0; }, 30000);
    check(QStringLiteral("N8 it ran (v = %1)").arg(slowV()), slowV() == 2.25);
    delete panel;
}

#ifdef NOTEPATRA_HAVE_DUCKDB
// N9 — what the card and a read say while they wait for a database file
// another part of the app holds; a read that only waited is not told to
// narrow its query.
static void testWaitingForFileSaysWho(const QString &ws) {
    std::printf("\n=== N9: a change or read waiting for its file says who holds it ===\n");
    const QString path = ws + QStringLiteral("/n9.duckdb");
    QFile::remove(path);
    QFile::remove(path + ".wal");
    {
        DuckDb::Client c;
        c.open(path);
        c.exec(QStringLiteral("CREATE TABLE t AS SELECT 1 AS id, 0 AS v"));
    }
    DbConnections::Record rec;
    rec.name = QStringLiteral("duckn9");
    rec.driver = QStringLiteral("DUCKDB");
    rec.database = path;
    QVector<DbConnections::Record> all = DbConnections::loadAll();
    for (int i = all.size() - 1; i >= 0; --i)
        if (all[i].name == rec.name) all.remove(i);
    all.append(rec);
    DbConnections::saveAll(all);
    MockOllama mock;
    mock.start(/*ownThread=*/true);
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setData(panel);
    {
        // A writer elsewhere holds the file: the change waits, and says so.
        auto *holder = new DuckDb::Client;
        holder->open(path, nullptr, false, DuckDb::Client::Use{QStringLiteral("the SQL notebook"), {}});
        const auto pa = AIPanelTestAccess::startChange(
            panel, QJsonObject{{"connection_name", "duckn9"}, {"sql", "UPDATE t SET v = v + 1"}});
        const bool said = waitUntil([&]() {
            return AIPanelTestAccess::cardLiveStatus(pa).contains(fileUsedBy(QStringLiteral("the SQL notebook")));
        }, 5000);
        check(QStringLiteral("N9 the change's card says who holds the file (\"%1\")")
                  .arg(AIPanelTestAccess::cardLiveStatus(pa).left(90)), said);
        delete holder;
        waitUntil([&]() { return AIPanelTestAccess::runningChanges(panel) == 0; }, 15000);
    }
    {
        // A read waits for a writer, then gives up: it did not run, and is
        // not told to add a LIMIT.
        auto *holder = new DuckDb::Client;
        holder->open(path, nullptr, false, DuckDb::Client::Use{QStringLiteral("the SQL notebook"), {}});
        QString statusDuring;
        // Ends the wait once the status names the holder (or after 10 s).
        QElapsedTimer waited;
        waited.start();
        QTimer statusPoll;
        statusPoll.setInterval(20);
        QObject::connect(&statusPoll, &QTimer::timeout, panel, [&]() {
            const QString now = AIPanelTestAccess::statusText(panel);
            if (!now.contains(fileUsedBy(QStringLiteral("the SQL notebook"))) && waited.elapsed() < 10000) return;
            statusPoll.stop();
            statusDuring = now;
            AIPanelTestAccess::exitWaitFromOutside(panel);
        });
        statusPoll.start();
        const AiTools::ToolResult r =
            AIPanelTestAccess::runDbTool(panel, QJsonObject{{"connection_name", "duckn9"}, {"sql", "SELECT v FROM t"}});
        check(QStringLiteral("N9 the status says the read waits for the file (\"%1\")").arg(statusDuring.left(90)),
              statusDuring.contains(fileUsedBy(QStringLiteral("the SQL notebook"))));
        check(QStringLiteral("N9 a read that only waited is reported as not run, not as slow (%1: %2)")
                  .arg(r.errorKind, r.content.left(120)),
              r.isError && r.errorKind == QLatin1String("file_in_use") && !r.content.contains(QStringLiteral("LIMIT"))
                  && r.content.contains(QStringLiteral("did not run")));
        delete holder;
    }
    {
        // A read waits for a writer, which then finishes: once the read
        // runs, the status no longer says it waits. (The read abandoned
        // above may still be giving up its wait: the writer waits for it.)
        auto *holder = new DuckDb::Client;
        const auto notCancelled = []() { return false; };
        QString holderErr;
        const bool holding = holder->open(path, &holderErr, false,
                                          DuckDb::Client::Use{QStringLiteral("the SQL notebook"), notCancelled});
        check(QStringLiteral("N9 vacuity: the writer holds the file (%1)").arg(holderErr), holding);
        bool sawWaiting = false, clearedWhileRunning = false;
        const QString waitingText = AIPanel::tr("Waiting for %1…").arg(fileUsedBy(QStringLiteral("the SQL notebook")));
        QElapsedTimer sinceRelease;
        QTimer statusPoll;
        statusPoll.setInterval(20);
        QObject::connect(&statusPoll, &QTimer::timeout, panel, [&]() {
            const QString now = AIPanelTestAccess::statusText(panel);
            if (holder && now == waitingText) {
                sawWaiting = true;
                delete holder;
                holder = nullptr;
                sinceRelease.start();
                return;
            }
            // The poll that clears it runs every 150 ms.
            if (!holder && sinceRelease.elapsed() > 600 && !clearedWhileRunning) {
                clearedWhileRunning = now != waitingText;
                statusPoll.stop();
            }
        });
        statusPoll.start();
        const AiTools::ToolResult r = AIPanelTestAccess::runDbTool(
            panel, QJsonObject{{"connection_name", "duckn9"},
                               {"sql", "SELECT sum((x % 1000) * 7 % 13) AS s FROM range(400000000) t(x)"}});
        statusPoll.stop();
        delete holder;
        check(QStringLiteral("N9 vacuity: the read waited, then ran long enough (%1, %2 ms after the release)")
                  .arg(r.isError ? r.errorKind : QStringLiteral("ok"))
                  .arg(sinceRelease.isValid() ? sinceRelease.elapsed() : -1),
              sawWaiting && !r.isError && sinceRelease.elapsed() > 600);
        if (r.isError) std::printf("      [info] %s\n", qPrintable(r.content.left(200)));
        check(QStringLiteral("N9 once the read runs, the status no longer says it waits (\"%1\")")
                  .arg(AIPanelTestAccess::statusText(panel).left(90)),
              clearedWhileRunning && AIPanelTestAccess::statusText(panel) != waitingText);
    }
    delete panel;
}
#endif

// ═══════════════════════════════════════════════════════════════════════
// SSE — the last event is read when the stream ends without its blank line
// or newline, also when its data spans several "data:" lines; an event is
// parsed once when its data closes, not again on every line.
// ═══════════════════════════════════════════════════════════════════════
static void testSseLastEventAtEnd(const QString &ws) {
    std::printf("\n=== SSE: the last multi-line event at the stream's end ===\n");
    MockOllama mock;
    check("mock server listening", mock.start());
    // No newline after the last data line, no [DONE]: the stream just ends.
    const QByteArray body =
        "data: {\"choices\":[{\"index\":0,\"delta\":{\"content\":\"FIRST \"}}]}\n"
        "\n"
        "data: {\"choices\":[{\"index\":0,\n"
        "data: \"delta\":{\"content\":\"LAST\"},\"finish_reason\":\"stop\"}]}";
    mock.openAiHandler = [body](const QJsonObject &) { return body; };
    AIPanel *panel = makePanel(mock, ws, /*openAiCompat=*/true);
    AIPanelTestAccess::setCodingAsk(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("hello"));
    check("SSE end: the turn ended", waitForTurnEnd(panel, mock));
    check(QStringLiteral("SSE end: the last event's text was read (\"%1\")")
              .arg(AIPanelTestAccess::lastAssistantText(panel)),
          AIPanelTestAccess::lastAssistantText(panel) == QStringLiteral("FIRST LAST"));
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// SSE2 — what a lenient server sends is read whole: "error": null on every
// chunk is no error, and a malformed entry in tool_calls skips only itself,
// not the calls after it.
// ═══════════════════════════════════════════════════════════════════════
static void testSseLenientChunks(const QString &ws) {
    std::printf("\n=== SSE2: \"error\": null and a malformed tool_calls entry ===\n");
    {
        MockOllama mock;
        check("mock server listening", mock.start());
        QByteArray body;
        body += sse(QJsonObject{{"error", QJsonValue()},
                                {"choices", QJsonArray{QJsonObject{
                                    {"index", 0}, {"delta", QJsonObject{{"role", "assistant"}, {"content", "FIRST "}}}}}}});
        body += sse(QJsonObject{{"error", QJsonValue()},
                                {"choices", QJsonArray{QJsonObject{
                                    {"index", 0}, {"delta", QJsonObject{{"content", "SECOND"}}}, {"finish_reason", "stop"}}}}});
        body += "data: [DONE]\n\n";
        mock.openAiHandler = [body](const QJsonObject &) { return body; };
        AIPanel *panel = makePanel(mock, ws, /*openAiCompat=*/true);
        AIPanelTestAccess::setCodingAsk(panel);
        AIPanelTestAccess::send(panel, QStringLiteral("hello"));
        check("SSE2 error null: the turn ended", waitForTurnEnd(panel, mock));
        check(QStringLiteral("SSE2 \"error\": null is no error: every chunk is read (\"%1\", status \"%2\")")
                  .arg(AIPanelTestAccess::lastAssistantText(panel), AIPanelTestAccess::statusText(panel).left(80)),
              AIPanelTestAccess::lastAssistantText(panel) == QStringLiteral("FIRST SECOND"));
        delete panel;
    }
    {
        // Other empty values are no error either; an error object without a
        // message is an error, shown with what it carries.
        MockOllama mock;
        check("mock server listening", mock.start());
        auto errValue = std::make_shared<QJsonValue>();
        mock.openAiHandler = [errValue](const QJsonObject &) {
            QByteArray body;
            body += sse(QJsonObject{{"error", *errValue},
                                    {"choices", QJsonArray{QJsonObject{
                                        {"index", 0}, {"delta", QJsonObject{{"role", "assistant"}, {"content", "FIRST "}}}}}}});
            body += sse(QJsonObject{{"error", *errValue},
                                    {"choices", QJsonArray{QJsonObject{
                                        {"index", 0}, {"delta", QJsonObject{{"content", "SECOND"}}}, {"finish_reason", "stop"}}}}});
            body += "data: [DONE]\n\n";
            return body;
        };
        AIPanel *panel = makePanel(mock, ws, /*openAiCompat=*/true);
        AIPanelTestAccess::setCodingAsk(panel);
        const QList<QPair<QString, QJsonValue>> empties = {
            {QStringLiteral("{}"), QJsonObject()}, {QStringLiteral("\"\""), QString()},
            {QStringLiteral("false"), false},     {QStringLiteral("0"), 0},
            {QStringLiteral("[]"), QJsonArray()},
        };
        for (const auto &e : empties) {
            *errValue = e.second;
            AIPanelTestAccess::send(panel, QStringLiteral("hello"));
            waitForTurnEnd(panel, mock);
            check(QStringLiteral("SSE2 \"error\": %1 is no error: every chunk is read (\"%2\")")
                      .arg(e.first, AIPanelTestAccess::lastAssistantText(panel)),
                  AIPanelTestAccess::lastAssistantText(panel) == QStringLiteral("FIRST SECOND"));
        }
        *errValue = QJsonObject{{"code", 500}};
        const QString reported = trHead("OllamaClient", "The server reported an error: %1");
        const bool shownBefore = labelContains(panel, reported);
        AIPanelTestAccess::send(panel, QStringLiteral("hello"));
        waitForTurnEnd(panel, mock);
        check(QStringLiteral("SSE2 \"error\": {\"code\":500} is shown as an error, with its code"),
              !shownBefore && labelContains(panel, reported)
                  && labelContains(panel, QStringLiteral("500")));
        delete panel;
    }
    {
        // The one rule for a streamed "error" value, as a table: an error only
        // when it says something.
        struct Row { const char *what; QJsonValue v; bool isError; };
        const QList<Row> rows = {
            {"null", QJsonValue(), false},
            {"undefined", QJsonValue(QJsonValue::Undefined), false},
            {"false", false, false},
            {"true", true, false},
            {"0", 0, false},
            {"1", 1, false},
            {"\"\"", QString(), false},
            {"\"  \"", QStringLiteral("  "), false},
            {"\"boom\"", QStringLiteral("boom"), true},
            {"[]", QJsonArray(), false},
            {"[\"boom\"]", QJsonArray{QStringLiteral("boom")}, false},
            {"{}", QJsonObject(), false},
            {"{type}", QJsonObject{{"type", "x"}}, false},
            {"{message:\"\"}", QJsonObject{{"message", ""}}, false},
            {"{message:null}", QJsonObject{{"message", QJsonValue()}}, false},
            {"{code:0}", QJsonObject{{"code", 0}}, false},
            {"{code:\"\"}", QJsonObject{{"code", ""}}, false},
            {"{message:\"\",code:0}", QJsonObject{{"message", ""}, {"code", 0}}, false},
            {"{message:\"bad\"}", QJsonObject{{"message", "bad"}}, true},
            {"{code:500}", QJsonObject{{"code", 500}}, true},
            {"{code:\"rate_limited\"}", QJsonObject{{"code", "rate_limited"}}, true},
            {"{message:\"bad\",code:0}", QJsonObject{{"message", "bad"}, {"code", 0}}, true},
        };
        for (const Row &r : rows) {
            const QString text = OllamaClient::streamErrorText(r.v);
            check(QStringLiteral("SSE2 rule: \"error\": %1 is %2 (\"%3\")")
                      .arg(QLatin1String(r.what), r.isError ? QStringLiteral("an error") : QStringLiteral("no error"), text),
                  text.isEmpty() != r.isError);
        }
        check("SSE2 rule: a message is shown as it is",
              OllamaClient::streamErrorText(QJsonObject{{"message", "bad"}}) == QStringLiteral("bad"));
        check("SSE2 rule: a code without a message is shown with its code",
              OllamaClient::streamErrorText(QJsonObject{{"code", 500}}).contains(QStringLiteral("500")));
    }
    {
        // A value that says nothing is no error on the wire either (here
        // true, 1 and an object with neither message nor code).
        MockOllama mock;
        check("mock server listening", mock.start());
        auto errValue = std::make_shared<QJsonValue>();
        mock.openAiHandler = [errValue](const QJsonObject &) {
            QByteArray body;
            body += sse(QJsonObject{{"error", *errValue},
                                    {"choices", QJsonArray{QJsonObject{
                                        {"index", 0}, {"delta", QJsonObject{{"role", "assistant"}, {"content", "FIRST "}}}}}}});
            body += sse(QJsonObject{{"error", *errValue},
                                    {"choices", QJsonArray{QJsonObject{
                                        {"index", 0}, {"delta", QJsonObject{{"content", "SECOND"}}}, {"finish_reason", "stop"}}}}});
            body += "data: [DONE]\n\n";
            return body;
        };
        AIPanel *panel = makePanel(mock, ws, /*openAiCompat=*/true);
        AIPanelTestAccess::setCodingAsk(panel);
        const QList<QPair<QString, QJsonValue>> silent = {
            {QStringLiteral("true"), true}, {QStringLiteral("1"), 1},
            {QStringLiteral("{\"type\":\"x\"}"), QJsonObject{{"type", "x"}}},
        };
        for (const auto &e : silent) {
            *errValue = e.second;
            AIPanelTestAccess::send(panel, QStringLiteral("hello"));
            waitForTurnEnd(panel, mock);
            check(QStringLiteral("SSE2 \"error\": %1 is no error: every chunk is read (\"%2\")")
                      .arg(e.first, AIPanelTestAccess::lastAssistantText(panel)),
                  AIPanelTestAccess::lastAssistantText(panel) == QStringLiteral("FIRST SECOND")
                      && !labelContains(panel, trHead("OllamaClient", "The server reported an error: %1")));
        }
        delete panel;
    }
    {
        // After the reply finished (finish_reason, or Ollama's done frame), a
        // later chunk with an error is no second outcome: the answer stands
        // and no error is shown.
        for (const bool openAi : {true, false}) {
            const QString tag = openAi ? QStringLiteral("SSE2 OpenAI") : QStringLiteral("SSE2 Ollama");
            MockOllama mock;
            check("mock server listening", mock.start());
            mock.openAiHandler = [](const QJsonObject &) {
                QByteArray body;
                body += sse(QJsonObject{{"choices", QJsonArray{QJsonObject{
                    {"index", 0}, {"delta", QJsonObject{{"role", "assistant"}, {"content", "ANSWER"}}}, {"finish_reason", "stop"}}}}});
                body += sse(QJsonObject{{"error", QJsonObject{{"message", "LATE BOOM"}}}});
                body += sse(QJsonObject{{"choices", QJsonArray{QJsonObject{
                    {"index", 0}, {"delta", QJsonObject{{"content", " MORE"}}}, {"finish_reason", "stop"}}}}});
                body += "data: [DONE]\n\n";
                return body;
            };
            mock.chatHandler = [](const QJsonObject &) {
                return chatReply(QStringLiteral("ANSWER"), QJsonArray())
                       + ndjson(QJsonObject{{"error", "LATE BOOM"}})
                       + ndjson(QJsonObject{{"message", QJsonObject{{"role", "assistant"}, {"content", " MORE"}}},
                                            {"done", true}});
            };
            AIPanel *panel = makePanel(mock, ws, openAi);
            AIPanelTestAccess::setCodingAsk(panel);
            AIPanelTestAccess::send(panel, QStringLiteral("hello"));
            const bool ended = waitForTurnEnd(panel, mock);
            QElapsedTimer settle;
            settle.start();
            while (settle.elapsed() < 300) QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
            check(QStringLiteral("%1: a chunk after the end is no second outcome (ended %2, \"%3\", status \"%4\")")
                      .arg(tag).arg(ended).arg(AIPanelTestAccess::lastAssistantText(panel),
                                                AIPanelTestAccess::statusText(panel).left(80)),
                  ended && AIPanelTestAccess::lastAssistantText(panel) == QStringLiteral("ANSWER")
                      && !labelContains(panel, QStringLiteral("LATE BOOM")));
            delete panel;
        }
    }
    {
        MockOllama mock;
        check("mock server listening", mock.start());
        auto requests = std::make_shared<int>(0);
        mock.openAiHandler = [requests](const QJsonObject &body) -> QByteArray {
            if (++*requests > 1 || toolResultsOf(body) > 0)
                return sseReply(QStringLiteral("DONE AFTER TOOL"), QString(), QJsonObject(), QString());
            QByteArray out = sse(QJsonObject{{"choices", QJsonArray{QJsonObject{
                {"index", 0}, {"delta", QJsonObject{{"role", "assistant"}, {"content", "Looking."}}}}}}});
            const QJsonObject fn{{"name", "list_dir"}, {"arguments", "{\"path\":\".\"}"}};
            out += sse(QJsonObject{{"choices", QJsonArray{QJsonObject{
                {"index", 0},
                {"delta", QJsonObject{{"tool_calls", QJsonArray{5, QJsonObject{{"index", 0}, {"id", "call_1"},
                                                                                {"type", "function"},
                                                                                {"function", fn}}}}}}}}}});
            out += sse(QJsonObject{{"choices", QJsonArray{QJsonObject{
                {"index", 0}, {"delta", QJsonObject()}, {"finish_reason", "tool_calls"}}}}});
            out += "data: [DONE]\n\n";
            return out;
        };
        AIPanel *panel = makePanel(mock, ws, /*openAiCompat=*/true);
        AIPanelTestAccess::setCodingAsk(panel);
        AIPanelTestAccess::send(panel, QStringLiteral("what is here?"));
        waitForTurnEnd(panel, mock, 30000, /*autoApprove=*/true);
        const auto reqs = mock.chatRequests();
        check(QStringLiteral("SSE2 the call after a malformed entry runs (%1 requests, %2 tool results)")
                  .arg(reqs.size()).arg(reqs.size() > 1 ? toolResultsOf(reqs[1].body) : 0),
              reqs.size() == 2 && toolResultsOf(reqs[1].body) == 1);
        delete panel;
    }
}

static void testSseEventParsedOnce(const QString &ws) {
    std::printf("\n=== SSE: an event of many data lines is parsed once ===\n");
    MockOllama mock;
    check("mock server listening", mock.start());
    const int kLines = 20000;
    QByteArray body = "data: {\"choices\":[{\"index\":0,\"delta\":{\"content\":\"BIG\"},\"pad\":[\n";
    for (int i = 0; i < kLines; ++i) body += "data: " + QByteArray::number(i) + ",\n";
    body += "data: 0]}]}\n\n";
    body += sse(QJsonObject{{"choices", QJsonArray{QJsonObject{
        {"index", 0}, {"delta", QJsonObject()}, {"finish_reason", "stop"}}}}});
    body += "data: [DONE]\n\n";
    mock.openAiHandler = [body](const QJsonObject &) { return body; };
    AIPanel *panel = makePanel(mock, ws, /*openAiCompat=*/true);
    AIPanelTestAccess::setCodingAsk(panel);
    QElapsedTimer t;
    t.start();
    AIPanelTestAccess::send(panel, QStringLiteral("hello"));
    check("parsed once: the turn ended", waitForTurnEnd(panel, mock, 120000));
    const qint64 ms = t.elapsed();
    check(QStringLiteral("parsed once: the event's text (\"%1\")").arg(AIPanelTestAccess::lastAssistantText(panel)),
          AIPanelTestAccess::lastAssistantText(panel) == QStringLiteral("BIG"));
    check(QStringLiteral("parsed once: %1 data lines read in %2 ms (under 3000)").arg(kLines).arg(ms), ms < 3000);
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// K2 — the learned factor cannot keep a model unusable: a request with an
// image teaches nothing, and the user's Refresh of the model list forgets
// it; on an OpenAI-compatible server (no digest in its model list) as on
// Ollama. A lower report does not bring it down (K3 says why).
// ═══════════════════════════════════════════════════════════════════════
static void testFactorRecovers(const QString &ws) {
    std::printf("\n=== K2: the learned factor ignores images, stays up, and Refresh forgets it ===\n");
    MockOllama mock;
    check("mock server listening", mock.start());
    double ratio = 2.5;
    mock.openAiHandler = [&ratio](const QJsonObject &body) {
        QByteArray out = sse(QJsonObject{{"choices", QJsonArray{QJsonObject{
            {"index", 0}, {"delta", QJsonObject{{"role", "assistant"}, {"content", "ok"}}}}}}});
        out += sse(QJsonObject{{"choices", QJsonArray{QJsonObject{
                                   {"index", 0}, {"delta", QJsonObject()}, {"finish_reason", "stop"}}}},
                               {"usage", QJsonObject{{"prompt_tokens", int(ratio * sentEstimate(body))},
                                                     {"completion_tokens", 1}}}});
        out += "data: [DONE]\n\n";
        return out;
    };
    AIPanel *panel = makePanel(mock, ws, /*openAiCompat=*/true);
    AIPanelTestAccess::setCodingAsk(panel);
    OllamaClient *client = AIPanelTestAccess::client(panel);
    AiContextBudget::ReportedWindow w;
    w.trained = 8192;
    client->setReportedWindow(QStringLiteral("mock-model"), w);
    const QString filler = QString(1600, 'q').replace(QStringLiteral("qqqq"), QStringLiteral("word "));
    auto ask = [&](const QStringList &images = QStringList()) {
        QEventLoop loop;
        bool done = false;  // the signal can come inside the call, before exec()
        QTimer::singleShot(10000, &loop, &QEventLoop::quit);
        QObject ctx;
        QObject::connect(client, &OllamaClient::finished, &ctx, [&](const QString &) { done = true; loop.quit(); });
        QObject::connect(client, &OllamaClient::error, &ctx, [&](const QString &) { done = true; loop.quit(); });
        client->setModel(QStringLiteral("mock-model"));
        client->generate(QStringLiteral("question ") + filler, QStringLiteral("You answer."), false, images,
                         QJsonArray(), QJsonArray());
        if (!done) loop.exec();
        settle(50);
    };
    auto f = [&]() { return client->estimateFactor(QStringLiteral("mock-model")); };
    ask();
    check(QStringLiteral("K2 vacuity: the OpenAI-compatible report raised the factor (%1)").arg(f()),
          qAbs(f() - 2.5) < 0.01);
    // A request carrying an image teaches nothing, however high its count.
    ratio = 3.0;
    ask(QStringList{QStringLiteral("iVBORw0KGgo=")});
    check(QStringLiteral("K2 an image request leaves the factor alone (%1)").arg(f()), qAbs(f() - 2.5) < 0.01);
    // A lower report leaves it: only Refresh (or a new digest) lowers it.
    ratio = 1.0;
    ask();
    check(QStringLiteral("K2 a lower report leaves it (%1)").arg(f()), qAbs(f() - 2.5) < 0.01);
    // The user's Refresh of the model list forgets it.
    AIPanelTestAccess::clickRefreshModels(panel);
    check(QStringLiteral("K2 Refresh of the model list forgets it (%1)").arg(f()), f() == 1.0);
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// K3 — Ollama's prompt_eval_count leaves out the part of the prompt it had
// cached from the previous request, so the continuations of a conversation
// report small counts. They are no evidence that the estimate is high: the
// learned factor does not fall, and the next request the server counts in
// full is still planned inside the window. A count larger than the window
// cannot be real and teaches nothing.
// ═══════════════════════════════════════════════════════════════════════
static void testCachedPrefixCounts(const QString &) {
    std::printf("\n=== K3: low counts of a cached prefix do not bring the factor down ===\n");
    MockOllama mock;
    check("mock server listening", mock.start());
    mock.showReply = showWithWindow(8192);
    int mode = 0;  // 0: the whole prompt counted (cut at the window), 1: ~60 new tokens, 2: past the window
    const double ratio = 2.0;  // the server's tokenizer counts twice the estimate
    mock.chatHandler = [&](const QJsonObject &body) {
        const int real = int(ratio * sentEstimate(body));
        const int reported = mode == 0 ? qMin(real, 8192) : mode == 1 ? 60 : 20000;
        return chatReply(QStringLiteral("ok"), QJsonArray(), QJsonObject{{"prompt_eval_count", reported}});
    };
    OllamaClient client;
    client.setBackend(OllamaClient::Ollama);
    client.setBaseUrl(mock.url());
    QJsonArray prior;  // a 30-exchange conversation, far more than the window holds
    for (int i = 0; i < 30; ++i) {
        prior.append(QJsonObject{{"role", "user"},
                                 {"content", QStringLiteral("question %1 ").arg(i)
                                                 + QString(1200, 'q').replace(QStringLiteral("qqqq"), QStringLiteral("word "))}});
        prior.append(QJsonObject{{"role", "assistant"},
                                 {"content", QStringLiteral("answer %1 ").arg(i)
                                                 + QString(1200, 'a').replace(QStringLiteral("aaaa"), QStringLiteral("text "))}});
    }
    auto ask = [&]() {
        client.setModel(QStringLiteral("m"));
        AiContextBudget::ReportedWindow w;
        w.trained = 8192;
        client.setReportedWindow(QStringLiteral("m"), w);
        QEventLoop loop;
        bool done = false;  // the signal can come inside the call, before exec()
        QTimer::singleShot(10000, &loop, &QEventLoop::quit);
        QObject ctx;
        QObject::connect(&client, &OllamaClient::finished, &ctx, [&](const QString &) { done = true; loop.quit(); });
        QObject::connect(&client, &OllamaClient::error, &ctx, [&](const QString &) { done = true; loop.quit(); });
        client.generate(QStringLiteral("and now?"), QStringLiteral("You answer."), false, QStringList(),
                        QJsonArray(), prior);
        if (!done) loop.exec();
        settle(50);
        return mock.chatRequests().isEmpty() ? QJsonObject() : mock.chatRequests().last().body;
    };
    auto f = [&]() { return client.estimateFactor(QStringLiteral("m")); };
    mode = 0;
    // Each full count is cut at the window, so it shows only part of the
    // error; it rises with each, until a request fits (earlier turns fill the
    // window up to the reply's 1024, so that takes a few).
    int asks = 0;
    double before = 0;
    do {
        before = f();
        ask();
        ++asks;
    } while (f() > before && asks < 10);
    const double learned = f();
    check(QStringLiteral("K3 vacuity: full counts raised the factor (%1 after %2 asks)").arg(learned).arg(asks),
          learned > 1.5 && asks < 10);
    mode = 1;
    for (int i = 0; i < 4; ++i) ask();
    check(QStringLiteral("K3 four cached-prefix counts leave the factor (%1 -> %2)").arg(learned).arg(f()),
          f() >= learned);
    mode = 0;
    const QJsonObject next = ask();
    const int numCtx = numCtxOf(MockOllama::Request{QString(), next, QByteArray()});
    const int real = int(ratio * sentEstimate(next));
    check(QStringLiteral("K3 the next full request is planned inside the window (real %1, num_ctx %2)")
              .arg(real).arg(numCtx),
          numCtx == 8192 && real <= numCtx);
    // A count above the window it was sent with: ignored.
    client.forgetEstimateFactors();
    check("K3 vacuity: forgotten", f() == 1.0);
    mode = 2;
    ask();
    check(QStringLiteral("K3 a count past the window teaches nothing (%1)").arg(f()), f() == 1.0);
}

// ═══════════════════════════════════════════════════════════════════════
// K4 — a request refused as too long names the learned factor, with two
// decimals, and Refresh, only when the factor is worth it (1.05 or more):
// never "multiplied by 1.0".
// ═══════════════════════════════════════════════════════════════════════
static void testRefusalNamesFactor(const QString &) {
    std::printf("\n=== K4: the too-long refusal names the factor only when it matters ===\n");
    MockOllama mock;
    check("mock server listening", mock.start());
    mock.showReply = showWithWindow(8192);
    double ratio = 1.0;
    mock.chatHandler = [&](const QJsonObject &body) {
        return chatReply(QStringLiteral("ok"), QJsonArray(),
                         QJsonObject{{"prompt_eval_count", int(ratio * sentEstimate(body))}});
    };
    OllamaClient client;
    client.setBackend(OllamaClient::Ollama);
    client.setBaseUrl(mock.url());
    auto ask = [&](const QString &prompt) {
        client.setModel(QStringLiteral("m"));
        AiContextBudget::ReportedWindow w;
        w.trained = 8192;
        client.setReportedWindow(QStringLiteral("m"), w);
        QString err;
        QEventLoop loop;
        bool done = false;  // the signal can come inside the call, before exec()
        QTimer::singleShot(10000, &loop, &QEventLoop::quit);
        QObject ctx;
        QObject::connect(&client, &OllamaClient::finished, &ctx, [&](const QString &) { done = true; loop.quit(); });
        QObject::connect(&client, &OllamaClient::error, &ctx, [&](const QString &e) {
            err = e;
            done = true;
            loop.quit();
        });
        // With a conversation before it: a chat request (/api/chat).
        const QJsonArray prior{QJsonObject{{"role", "user"}, {"content", "hello"}},
                               QJsonObject{{"role", "assistant"}, {"content", "hello"}}};
        client.generate(prompt, QStringLiteral("You answer."), false, QStringList(), QJsonArray(), prior);
        if (!done) loop.exec();
        settle(50);
        return err;
    };
    const QString small = QStringLiteral("question ") + QString(1600, 'q').replace(QStringLiteral("qqqq"), QStringLiteral("word "));
    const QString huge = QString(60000, 'q').replace(QStringLiteral("qqqq"), QStringLiteral("word "));
    // A factor that rounds to 1: not named.
    ratio = 1.02;
    ask(small);
    const double slight = client.estimateFactor(QStringLiteral("m"));
    QString e = ask(huge);
    check(QStringLiteral("K4 vacuity: a slight factor (%1), the huge request refused").arg(slight),
          slight > 1.0 && slight < 1.05 && e.startsWith(trHead("OllamaClient", "This request was not sent: the system prompt and your message need about %1 tokens, more than the window leaves after room for the reply.")));
    check(QStringLiteral("K4 a factor under 1.05 is not offered as a remedy (\"%1\")").arg(e.right(160).replace(QLatin1Char('\n'), QLatin1Char(' '))),
          !e.contains(trHead("OllamaClient", "Press Refresh next to the model list to start again from the plain estimate: it was multiplied by %1 after the server counted an earlier request higher.")));
    // A real factor: named with two decimals.
    ratio = 1.5;
    ask(small);
    e = ask(huge);
    check(QStringLiteral("K4 a factor of 1.5 is named, with Refresh (\"%1\")").arg(e.right(160).replace(QLatin1Char('\n'), QLatin1Char(' '))),
          e.contains(OllamaClient::tr("Press Refresh next to the model list to start again from the plain estimate: it was multiplied by %1 after the server counted an earlier request higher.").arg(QStringLiteral("1.50"))));
}

// ═══════════════════════════════════════════════════════════════════════
// Q — the held send (a question waiting for the server's answer about the
// model) seen from the input box, typed into with real key events: a
// question that goes back to the input is inserted before what was typed,
// the cursor stays in the user's text, the undo history is kept, and a
// question ending in a newline gets no third one. Stop during the wait ends
// only the wait; a segment switch ends it as a mode switch does; Retry
// during it is refused.
// ═══════════════════════════════════════════════════════════════════════
static void typeKeys(QWidget *w, const QString &t) {
    for (const QChar c : t) {
        QKeyEvent press(QEvent::KeyPress, 0, Qt::NoModifier, QString(c));
        QCoreApplication::sendEvent(w, &press);
    }
}
static void pressKey(QWidget *w, int key, Qt::KeyboardModifiers mods) {
    QKeyEvent press(QEvent::KeyPress, key, mods);
    QCoreApplication::sendEvent(w, &press);
}
static QString shown(QString s) { return s.replace(QLatin1Char('\n'), QStringLiteral("\\n")); }

static void testHeldQuestionGivenBack(const QString &ws) {
    std::printf("\n=== Q1: a held question given back keeps the user's typing, cursor and undo ===\n");
    auto plain = [](const QJsonObject &) { return chatReply(QStringLiteral("OK"), QJsonArray()); };
    MockOllama mock;
    mock.showReply = showWithWindow(16384);
    check("mock server listening", mock.start());
    mock.chatHandler = plain;
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setCodingAsk(panel);
    QPlainTextEdit *in = AIPanelTestAccess::inputWidget(panel);
    mock.showDelayMs = 3000;
    AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("q-model"));
    AIPanelTestAccess::send(panel, QStringLiteral("QUESTION"));
    check("Q1 vacuity: the send is held", AIPanelTestAccess::sendHeld(panel));
    in->setFocus();
    typeKeys(in, QStringLiteral("typed"));
    AIPanelTestAccess::clickStop(panel);
    check(QStringLiteral("Q1 Stop gives the question back before the typing (\"%1\")").arg(shown(in->toPlainText())),
          !AIPanelTestAccess::sendHeld(panel) && in->toPlainText() == QStringLiteral("QUESTION\n\ntyped"));
    check(QStringLiteral("Q1 the cursor stays after the typing (%1 of %2)")
              .arg(in->textCursor().position()).arg(in->toPlainText().size()),
          in->textCursor().position() == in->toPlainText().size());
    typeKeys(in, QStringLiteral("MORE"));
    check(QStringLiteral("Q1 keys typed next land where the user was (\"%1\")").arg(shown(in->toPlainText())),
          in->toPlainText() == QStringLiteral("QUESTION\n\ntypedMORE"));
    // Undo takes back the typing, then the give-back: the history is kept.
    pressKey(in, Qt::Key_Z, Qt::ControlModifier);
    check(QStringLiteral("Q1 undo takes back the typing (\"%1\")").arg(shown(in->toPlainText())),
          in->toPlainText() == QStringLiteral("QUESTION\n\ntyped"));
    pressKey(in, Qt::Key_Z, Qt::ControlModifier);
    check(QStringLiteral("Q1 undo takes back the give-back (\"%1\")").arg(shown(in->toPlainText())),
          in->toPlainText() == QStringLiteral("typed"));
    pressKey(in, Qt::Key_Y, Qt::ControlModifier);
    pressKey(in, Qt::Key_Y, Qt::ControlModifier);
    check(QStringLiteral("Q1 redo brings both back (\"%1\")").arg(shown(in->toPlainText())),
          in->toPlainText() == QStringLiteral("QUESTION\n\ntypedMORE"));
    // Given back a second time: the whole input was the question.
    AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("q-model-2"));
    AIPanelTestAccess::send(panel, in->toPlainText());
    check("Q1 vacuity: held again", AIPanelTestAccess::sendHeld(panel) && in->toPlainText().isEmpty());
    typeKeys(in, QStringLiteral("x"));
    AIPanelTestAccess::clickStop(panel);
    check(QStringLiteral("Q1 given back twice: each text once, in order (\"%1\")").arg(shown(in->toPlainText())),
          in->toPlainText() == QStringLiteral("QUESTION\n\ntypedMORE\n\nx"));
    // A question ending in a newline, given back by the release itself (the
    // model changed meanwhile without a pick), while the user types.
    in->clear();
    mock.showDelayMs = 700;
    AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("q-model-3"));
    AIPanelTestAccess::send(panel, QStringLiteral("Q2\n"));
    typeKeys(in, QStringLiteral("abc"));
    AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("other-model"));
    const bool released = waitUntil([&]() { return !AIPanelTestAccess::sendHeld(panel); }, 10000);
    typeKeys(in, QStringLiteral("def"));
    check(QStringLiteral("Q1 released to another model: given back, no third newline, typing goes on (\"%1\")")
              .arg(shown(in->toPlainText())),
          released && in->toPlainText() == QStringLiteral("Q2\n\nabcdef") && modelRequestsOf(mock).isEmpty());
    delete panel;
}

static void testHeldSegmentAndRetry(const QString &ws) {
    std::printf("\n=== Q2: a segment switch ends a held send; Retry waits for it ===\n");
    auto plain = [](const QJsonObject &) { return chatReply(QStringLiteral("OK"), QJsonArray()); };
    MockOllama mock;
    mock.showReply = showWithWindow(16384);
    check("mock server listening", mock.start());
    mock.chatHandler = plain;
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setCodingAsk(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("baseline"));
    check("Q2 vacuity: a first turn ended", waitForTurnEnd(panel, mock, 10000));
    const int before = modelRequestsOf(mock).size();
    {
        // Ask -> Agent while the question waits: it is not sent in either.
        mock.showDelayMs = 1500;
        AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("seg-model"));
        AIPanelTestAccess::send(panel, QStringLiteral("asked in Ask"));
        const bool held = AIPanelTestAccess::sendHeld(panel);
        AIPanelTestAccess::setAgent(panel);
        check(QStringLiteral("Q2 the segment switch ends the wait (held %1, still held %2)")
                  .arg(held).arg(AIPanelTestAccess::sendHeld(panel)),
              held && !AIPanelTestAccess::sendHeld(panel));
        check(QStringLiteral("Q2 the question is back in the input (\"%1\")").arg(AIPanelTestAccess::inputText(panel)),
              AIPanelTestAccess::inputText(panel) == QStringLiteral("asked in Ask"));
        settle(1800);  // the server's late answer arrives
        check(QStringLiteral("Q2 nothing was sent (%1 requests)").arg(modelRequestsOf(mock).size() - before),
              modelRequestsOf(mock).size() == before);
        AIPanelTestAccess::setCodingAsk(panel);
        AIPanelTestAccess::inputWidget(panel)->clear();
    }
    {
        // Retry while a question waits: refused; the question then goes out
        // and its reply is not cut by a retried one.
        mock.showDelayMs = 1000;
        AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("retry-model"));
        AIPanelTestAccess::send(panel, QStringLiteral("held while retrying"));
        check("Q2 vacuity: held", AIPanelTestAccess::sendHeld(panel));
        AIPanelTestAccess::retry(panel);
        check(QStringLiteral("Q2 Retry does not start while the question waits (bubble %1, \"%2\")")
                  .arg(AIPanelTestAccess::bubbleOpen(panel)).arg(AIPanelTestAccess::statusText(panel)),
              !AIPanelTestAccess::bubbleOpen(panel) && AIPanelTestAccess::sendHeld(panel));
        waitUntil([&]() { return modelRequestsOf(mock).size() > before; }, 10000);
        check("Q2 the held question was sent, once",
              waitForTurnEnd(panel, mock, 10000) && modelRequestsOf(mock).size() == before + 1
                  && lastUserOf(modelRequestsOf(mock).last()) == QStringLiteral("held while retrying"));
    }
    delete panel;
}

static void testStopDuringHold(const QString &ws) {
    std::printf("\n=== Q3: Stop during a held send ends only the wait; a second Stop reaches the changes ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    setupSlowDb(ws);
    resetSlowV();
    const int kLong = 60000000;
    MockOllama mock;
    mock.start(/*ownThread=*/true);
    mock.showReply = showWithWindow(16384);
    mock.chatHandler = [kLong](const QJsonObject &body) -> QByteArray {
        const QString last = lastUserOfBody(body);
        const int tools = toolResultsOf(body);
        if (last.contains("first") && tools == 0)
            return chatReply(QStringLiteral("Two changes."),
                             QJsonArray{toolCall("query_sql", slowUpdateOf(kLong)), toolCall("query_sql", plusOneCall())});
        return chatReply(QStringLiteral("ANSWER %1").arg(tools), QJsonArray());
    };
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setData(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("first question"));
    if (!waitUntil([&]() { return AIPanelTestAccess::openApprovals(panel) == 2; }, 15000)) {
        check("Q3 vacuity: two cards", false);
        delete panel;
        return;
    }
    const auto cs = AIPanelTestAccess::cards(panel);
    AIPanelTestAccess::clickCard(cs[0], true);
    AIPanelTestAccess::clickCard(cs[1], true);
    check("Q3 vacuity: the slow change has started",
          waitUntil([&]() { return AIPanelTestAccess::firstChangeStarted(panel); }, 15000));
    mock.showDelayMs = 30000;  // the wait lasts until Stop
    AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("new-model"));
    AIPanelTestAccess::send(panel, QStringLiteral("second question"));
    const bool held = AIPanelTestAccess::sendHeld(panel);
    AIPanelTestAccess::clickStop(panel);
    check(QStringLiteral("Q3 vacuity: held, then Stop ended the wait (input \"%1\")").arg(AIPanelTestAccess::inputText(panel)),
          held && !AIPanelTestAccess::sendHeld(panel)
              && AIPanelTestAccess::inputText(panel) == QStringLiteral("second question"));
    check(QStringLiteral("Q3 the status says the question was not sent (\"%1\")").arg(AIPanelTestAccess::statusText(panel)),
          AIPanelTestAccess::statusText(panel).startsWith(AIPanel::tr("Not sent: you stopped it while it waited for the server; your question is back in the input.")));
    check(QStringLiteral("Q3 both approved changes go on (%1 pending; queued card \"%2\")")
              .arg(AIPanelTestAccess::runningChanges(panel)).arg(AIPanelTestAccess::cardLiveStatus(cs[1]).left(60)),
          AIPanelTestAccess::runningChanges(panel) == 2 && AIPanelTestAccess::cardOutcome(cs[1]).isEmpty());
    check("Q3 Stop stays enabled for them", AIPanelTestAccess::stopEnabled(panel));
    AIPanelTestAccess::clickStop(panel);  // the second press reaches them
    waitUntil([&]() { return AIPanelTestAccess::runningChanges(panel) == 0; }, 120000);
    check(QStringLiteral("Q3 the second Stop: the queued change never ran (v = %1)").arg(slowV(), 0, 'f', 0),
          slowV() == double(kLong));
    check(QStringLiteral("Q3 its card says it was not run (\"%1\")").arg(AIPanelTestAccess::cardOutcome(cs[1]).left(80)),
          AIPanelTestAccess::cardOutcome(cs[1]).contains(AIPanel::tr("not run: stopped before it started, nothing was changed"), Qt::CaseInsensitive));
    check("Q3 Stop is disabled once nothing is pending", !AIPanelTestAccess::stopEnabled(panel));
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// Q4 — what a held send's end leaves behind: its "Not sent" status goes at
// the next send and is never the status a later wait comes back to; the
// give-back adds one blank line; a mode or model switch says why; Retry goes
// to the retried request's model; the attachment goes with the question.
// ═══════════════════════════════════════════════════════════════════════
static void testHoldEdges(const QString &ws) {
    std::printf("\n=== Q4: a held send's status, blank lines, reasons, Retry's model, attachment ===\n");
    MockOllama mock;
    mock.showReply = showWithWindow(16384);
    check("mock server listening", mock.start());
    mock.chatHandler = [](const QJsonObject &) { return chatReply(QStringLiteral("OK"), QJsonArray()); };
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setCodingAsk(panel);
    QPlainTextEdit *in = AIPanelTestAccess::inputWidget(panel);
    const QString base = QStringLiteral("STATUS BEFORE THE WAIT");
    int n = 0;
    auto hold = [&](const QString &q, int showMs) {
        mock.showDelayMs = showMs;
        AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("q4-%1").arg(++n));
        AIPanelTestAccess::send(panel, q);
        return AIPanelTestAccess::sendHeld(panel);
    };
    {
        // a) Stop, then a send to a known model and its reply.
        AIPanelTestAccess::setStatusText(panel, base);
        const bool held = hold(QStringLiteral("A"), 30000);
        AIPanelTestAccess::clickStop(panel);
        const QString notSent = AIPanelTestAccess::statusText(panel);
        in->clear();
        AIPanelTestAccess::prepareModel(panel, QStringLiteral("known"));
        AIPanelTestAccess::send(panel, QStringLiteral("next"));
        waitForTurnEnd(panel, mock, 10000);
        check(QStringLiteral("Q4a vacuity: held, Stop said \"%1\"").arg(notSent.left(40)),
              held && notSent.startsWith(AIPanel::tr("Not sent: you stopped it while it waited for the server; your question is back in the input.")));
        check(QStringLiteral("Q4a the next send replaces \"Not sent\" (\"%1\")").arg(AIPanelTestAccess::statusText(panel).left(60)),
              AIPanelTestAccess::statusText(panel) == base);
    }
    {
        // b) Stop, then another held send that the server releases: the
        // status comes back to what it was before the first wait.
        AIPanelTestAccess::setStatusText(panel, base);
        hold(QStringLiteral("B1"), 30000);
        AIPanelTestAccess::clickStop(panel);
        const bool notSent = AIPanelTestAccess::statusText(panel).startsWith(AIPanel::tr("Not sent: you stopped it while it waited for the server; your question is back in the input."));
        in->clear();
        const bool held = hold(QStringLiteral("B2"), 200);
        waitUntil([&]() { return !AIPanelTestAccess::sendHeld(panel); }, 10000);
        waitForTurnEnd(panel, mock, 10000);
        check(QStringLiteral("Q4b vacuity: \"Not sent\", then held again (%1, %2)").arg(notSent).arg(held), notSent && held);
        check(QStringLiteral("Q4b the second wait does not bring \"Not sent\" back (\"%1\")")
                  .arg(AIPanelTestAccess::statusText(panel).left(60)),
              AIPanelTestAccess::statusText(panel) == base);
    }
    {
        // c) Typed text that starts with a blank line: one blank line between.
        in->clear();
        hold(QStringLiteral("Q"), 30000);
        in->setFocus();
        pressKey(in, Qt::Key_Return, Qt::ShiftModifier);
        typeKeys(in, QStringLiteral("foo"));
        const QString typed = in->toPlainText();
        AIPanelTestAccess::clickStop(panel);
        check(QStringLiteral("Q4c no third newline (typed \"%1\", now \"%2\")").arg(shown(typed), shown(in->toPlainText())),
              typed == QStringLiteral("\nfoo") && in->toPlainText() == QStringLiteral("Q\n\nfoo"));
    }
    {
        // d) A mode switch and a model pick during a wait say why.
        in->clear();
        hold(QStringLiteral("D1"), 30000);
        AIPanelTestAccess::setData(panel);
        const QString afterMode = AIPanelTestAccess::statusText(panel);
        AIPanelTestAccess::setCodingAsk(panel);
        in->clear();
        hold(QStringLiteral("D2"), 30000);
        AIPanelTestAccess::pickModel(panel, QStringLiteral("picked-model"));
        const QString afterPick = AIPanelTestAccess::statusText(panel);
        check(QStringLiteral("Q4d a mode switch says why (\"%1\")").arg(afterMode.left(70)),
              afterMode.startsWith(AIPanel::tr("Not sent: the mode changed while your question waited; it is back in the input.")));
        check(QStringLiteral("Q4d a model pick says why (\"%1\", held %2)").arg(afterPick.left(70)).arg(AIPanelTestAccess::sendHeld(panel)),
              afterPick.startsWith(AIPanel::tr("Not sent: another model was picked while your question waited; it is back in the input.")) && !AIPanelTestAccess::sendHeld(panel));
        in->clear();
    }
    {
        // e) Retry right after a stopped wait goes to the retried request's model.
        mock.showDelayMs = 0;
        AIPanelTestAccess::prepareModel(panel, QStringLiteral("known"));
        AIPanelTestAccess::send(panel, QStringLiteral("to retry"));
        waitForTurnEnd(panel, mock, 10000);
        const int before = modelRequestsOf(mock).size();
        in->clear();
        hold(QStringLiteral("E"), 30000);
        AIPanelTestAccess::clickStop(panel);
        AIPanelTestAccess::retry(panel);
        waitForTurnEnd(panel, mock, 10000);
        const auto reqs = modelRequestsOf(mock);
        const QString model = reqs.size() > before ? reqs.last().body.value(QStringLiteral("model")).toString() : QString();
        check(QStringLiteral("Q4e Retry goes to the model of the retried request (%1 new, model %2)")
                  .arg(reqs.size() - before).arg(model),
              reqs.size() == before + 1 && model == QStringLiteral("known")
                  && lastUserOf(reqs.last()) == QStringLiteral("to retry"));
        in->clear();
    }
    QTemporaryDir files;
    const QString fileA = files.path() + QStringLiteral("/a.txt"), fileB = files.path() + QStringLiteral("/b.txt");
    for (const QString &f : {fileA, fileB}) {
        QFile out(f);
        out.open(QIODevice::WriteOnly);
        out.write(QFileInfo(f).fileName() == QStringLiteral("a.txt") ? "CONTENT-OF-A\n" : "CONTENT-OF-B\n");
    }
    {
        // f) Clear during a wait: the question and its attachment come back.
        AIPanelTestAccess::attach(panel, fileA);
        const bool held = hold(QStringLiteral("F"), 30000);
        const bool taken = AIPanelTestAccess::pendingFile(panel).isEmpty() && !AIPanelTestAccess::chipShown(panel);
        AIPanelTestAccess::clearChat(panel);
        check(QStringLiteral("Q4f vacuity: held, the attachment went with the question (%1, %2)").arg(held).arg(taken),
              held && taken);
        check(QStringLiteral("Q4f Clear gives back the question and its attachment (\"%1\", \"%2\", chip %3)")
                  .arg(AIPanelTestAccess::inputText(panel), QFileInfo(AIPanelTestAccess::pendingFile(panel)).fileName())
                  .arg(AIPanelTestAccess::chipShown(panel)),
              AIPanelTestAccess::inputText(panel) == QStringLiteral("F") && AIPanelTestAccess::pendingFile(panel) == fileA
                  && AIPanelTestAccess::chipShown(panel));
        in->clear();
        AIPanelTestAccess::attach(panel, QString());
    }
    {
        // g) Another file attached during the wait: the question goes with
        // the one it was sent with; the other stays for the next question.
        AIPanelTestAccess::attach(panel, fileA);
        const int before = modelRequestsOf(mock).size();
        const bool held = hold(QStringLiteral("G"), 400);
        AIPanelTestAccess::attach(panel, fileB);
        waitUntil([&]() { return !AIPanelTestAccess::sendHeld(panel); }, 10000);
        waitForTurnEnd(panel, mock, 10000);
        const auto reqs = modelRequestsOf(mock);
        const QString sent = reqs.size() > before ? lastUserOf(reqs.last()) : QString();
        check(QStringLiteral("Q4g the held question went with its own attachment (held %1, %2 new)")
                  .arg(held).arg(reqs.size() - before),
              held && reqs.size() == before + 1 && sent.contains(QStringLiteral("CONTENT-OF-A"))
                  && !sent.contains(QStringLiteral("CONTENT-OF-B")));
        check(QStringLiteral("Q4g the file attached meanwhile stays for the next question (\"%1\")")
                  .arg(QFileInfo(AIPanelTestAccess::pendingFile(panel)).fileName()),
              AIPanelTestAccess::pendingFile(panel) == fileB && AIPanelTestAccess::chipShown(panel));
        in->clear();
        AIPanelTestAccess::attach(panel, QString());
    }
    // h/i) Another file attached during the wait, then Stop or Clear: the
    // question comes back; the file attached meanwhile stays attached; the
    // question's own file is not attached again, and the status names it.
    for (const bool viaClear : {false, true}) {
        const QString tag = viaClear ? QStringLiteral("Q4i Clear") : QStringLiteral("Q4h Stop");
        AIPanelTestAccess::attach(panel, fileA);
        const bool held = hold(QStringLiteral("H"), 30000);
        AIPanelTestAccess::attach(panel, fileB);
        if (viaClear) AIPanelTestAccess::clearChat(panel);
        else AIPanelTestAccess::clickStop(panel);
        const QString status = AIPanelTestAccess::statusText(panel);
        check(QStringLiteral("%1: the question is back, the later file stays, the status names the other "
                             "(held %2, \"%3\", %4, \"%5\")")
                  .arg(tag).arg(held).arg(AIPanelTestAccess::inputText(panel),
                                          QFileInfo(AIPanelTestAccess::pendingFile(panel)).fileName(), status),
              held && AIPanelTestAccess::inputText(panel) == QStringLiteral("H")
                  && AIPanelTestAccess::pendingFile(panel) == fileB && AIPanelTestAccess::chipShown(panel)
                  && status.contains(AIPanel::tr("%1 was not attached again: %2 is attached now.").arg(QStringLiteral("a.txt"), QStringLiteral("b.txt")))
                  );
        in->clear();
        AIPanelTestAccess::attach(panel, QString());
    }
    {
        // j) Stop with the slot free: the question's file comes back with it.
        AIPanelTestAccess::attach(panel, fileA);
        const bool held = hold(QStringLiteral("J"), 30000);
        AIPanelTestAccess::clickStop(panel);
        check(QStringLiteral("Q4j Stop gives back the question and its attachment (held %1, \"%2\", \"%3\")")
                  .arg(held).arg(AIPanelTestAccess::inputText(panel),
                                 QFileInfo(AIPanelTestAccess::pendingFile(panel)).fileName()),
              held && AIPanelTestAccess::inputText(panel) == QStringLiteral("J")
                  && AIPanelTestAccess::pendingFile(panel) == fileA && AIPanelTestAccess::chipShown(panel)
                  && !AIPanelTestAccess::statusText(panel).contains(QStringLiteral("not attached again")));
        in->clear();
        AIPanelTestAccess::attach(panel, QString());
    }
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// N10 — the application quits while a read waits: a change approved during
// that wait is not started when the wait ends; the quit records it as not
// run. (The wait is ended from outside, as QCoreApplication::exit ends every
// event loop, from the same timer that approves the change: no race.)
// ═══════════════════════════════════════════════════════════════════════
static void testQuitDuringReadWait(const QString &ws) {
    std::printf("\n=== N10: quitting during a read's wait starts no change approved in it ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    setupSlowDb(ws);
    resetSlowV();
    MockOllama mock;
    mock.start(/*ownThread=*/true);
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setData(panel);
    int launchedDuring = -1;
    bool inWait = false;
    QTimer::singleShot(0, panel, [&]() {
        inWait = AIPanelTestAccess::inDbQueryWait(panel);
        AIPanelTestAccess::startChange(panel, plusOneCall());
        launchedDuring = AIPanelTestAccess::launchedChanges(panel);
        AIPanelTestAccess::exitWaitFromOutside(panel);  // the application quits
    });
    const AiTools::ToolResult r = AIPanelTestAccess::runDbTool(panel, slowReadCall(kSlowCount));
    const int launchedAfter = AIPanelTestAccess::launchedChanges(panel);
    check(QStringLiteral("N10 vacuity: approved during the wait (%1, %2 launched), the read did not finish (%3)")
              .arg(inWait).arg(launchedDuring).arg(r.errorKind),
          inWait && launchedDuring == 0 && r.isError);
    check(QStringLiteral("N10 the change is not started when the wait ends (%1 launched)").arg(launchedAfter),
          launchedAfter == 0);
    AIPanelTestAccess::quitClose(panel);  // what aboutToQuit runs
    const QString notes = AIPanelTestAccess::lateNotices(panel).join(QStringLiteral(" | "));
    check(QStringLiteral("N10 the quit records it as not run (\"%1\")").arg(notes.left(160)),
          AIPanelTestAccess::runningChanges(panel) == 0 && notes.contains(trHead("AIPanel", "An approved statement was not run: Notepatra was closing before it started (%1). Nothing was changed.")));
    QThreadPool::globalInstance()->waitForDone(120000);  // the abandoned read ends
    check(QStringLiteral("N10 it never ran (v = %1)").arg(slowV()), slowV() == 1.25);
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// N11 — a running csv_query that is stopped is reported as stopped / timed
// out, not as "did not start": every tool handed the token starts it.
// ═══════════════════════════════════════════════════════════════════════
static void testCsvQueryStoppedWhileRunning(const QString &ws) {
    std::printf("\n=== N11: a running csv_query that is stopped is not reported as not started ===\n");
    {
        QFile f(ws + QStringLiteral("/big.csv"));
        f.open(QIODevice::WriteOnly);
        f.write("a,b\n");
        for (int i = 0; i < 600; ++i) f.write(QByteArray::number(i) + "," + QByteArray::number(i * 7 % 13) + "\n");
    }
    MockOllama mock;
    mock.start(/*ownThread=*/true);
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setData(panel);
    auto csvRunning = []() {
        for (const QString &n : QSqlDatabase::connectionNames())
            if (n.startsWith(QLatin1String("notepatra-csv-"))) return true;
        return false;
    };
    bool sawRunning = false;
    QTimer poll;
    poll.setInterval(10);
    QObject::connect(&poll, &QTimer::timeout, panel, [&]() {
        if (!csvRunning()) return;
        sawRunning = true;
        poll.stop();
        AIPanelTestAccess::clickStopInTurn(panel);
    });
    poll.start();
    const AiTools::ToolResult r = AIPanelTestAccess::runTool(
        panel, QStringLiteral("csv_query"),
        QJsonObject{{"file_path", "big.csv"},
                    {"sql", "SELECT count(*) AS n FROM csv x, csv y, csv z WHERE x.b + y.b + z.b > 1"}});
    poll.stop();
    check(QStringLiteral("N11 vacuity: Stop came while the query ran (%1)").arg(sawRunning), sawRunning);
    check(QStringLiteral("N11 it is reported as stopped, not as not started (%1: %2)").arg(r.errorKind, r.content.left(100)),
          r.isError && r.errorKind == QLatin1String("timeout") && !r.content.contains(QStringLiteral("did not start")));
    QThreadPool::globalInstance()->waitForDone(180000);  // SQLite cannot be interrupted: let it end
    delete panel;
}

// ═══════════════════════════════════════════════════════════════════════
// N12 — quitting while the worker holds a change that has not started its
// statement (it opens a database that is slow to answer): the change is
// cancelled and recorded as not run, even when the worker outlives the
// quit's bound; while it is left running, the application must end without
// static destruction (approvedChangeLeftRunning).
// ═══════════════════════════════════════════════════════════════════════
static void testQuitWhileChangeOpens(const QString &ws) {
    std::printf("\n=== N12: a change still opening at quit is recorded as not run ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    setupSlowDb(ws);
    resetSlowV();
    MockOllama mock;
    mock.start(/*ownThread=*/true);
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setData(panel);
    QMutex mx;
    QWaitCondition release;
    bool entered = false, released = false;
    AIPanelTestAccess::setChangeWorkerHook([&]() {
        QMutexLocker lk(&mx);
        entered = true;
        while (!released) release.wait(&mx, 100);
    });
    AIPanelTestAccess::startChange(panel, plusOneCall());
    check("N12 vacuity: the worker holds the change before its statement",
          waitUntil([&]() { QMutexLocker lk(&mx); return entered; }, 15000));
    AIPanelTestAccess::setCloseWait(1);
    AIPanelTestAccess::quitClose(panel);
    const QString notes = AIPanelTestAccess::lateNotices(panel).join(QStringLiteral(" | "));
    check(QStringLiteral("N12 recorded as not run, not as unknown (\"%1\")").arg(notes.left(160)),
          notes.contains(trHead("AIPanel", "An approved statement was not run: Notepatra was closing before it started (%1). Nothing was changed.")) && !notes.contains(trHead("AIPanel", "An approved statement was still running when Notepatra closed (%1); its outcome is not known.")));
    check("N12 the worker is left running: the exit skips static destruction",
          AIPanelTestAccess::changeLeftRunning());
    {
        QMutexLocker lk(&mx);
        released = true;
        release.wakeAll();
    }
    check("N12 the worker ends",
          waitUntil([&]() { return !AIPanelTestAccess::changeLeftRunning(); }, 30000));
    AIPanelTestAccess::setChangeWorkerHook({});
    AIPanelTestAccess::setCloseWait(15000);
    check(QStringLiteral("N12 it never ran (v = %1)").arg(slowV()), slowV() == 1.25);
    delete panel;
}

// N13 — an approved change runs on the connection it was approved for: one
// edited under the same name before the statement starts is not used.
static void testChangeBoundToConnection(const QString &ws) {
    std::printf("\n=== N13: an approved change keeps the connection it was approved for ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    setupSlowDb(ws);
    resetSlowV();
    MockOllama mock;
    mock.start(/*ownThread=*/true);
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setData(panel);
    QMutex mx;
    QWaitCondition release;
    bool entered = false, released = false;
    AIPanelTestAccess::setChangeWorkerHook([&]() {
        QMutexLocker lk(&mx);
        entered = true;
        while (!released) release.wait(&mx, 100);
    });
    const auto pa = AIPanelTestAccess::startChange(panel, plusOneCall());
    check("N13 vacuity: the worker holds the change before its statement",
          waitUntil([&]() { QMutexLocker lk(&mx); return entered; }, 15000));
    // The connection "slow" now names another database file.
    const QString other = ws + QStringLiteral("/other.db");
    QFile::remove(other);
    QFile::copy(g_slowDb, other);
    QVector<DbConnections::Record> all = DbConnections::loadAll();
    for (auto &r : all)
        if (r.name == QLatin1String("slow")) r.database = other;
    DbConnections::saveAll(all);
    {
        QMutexLocker lk(&mx);
        released = true;
        release.wakeAll();
    }
    waitUntil([&]() { return AIPanelTestAccess::runningChanges(panel) == 0; }, 30000);
    AIPanelTestAccess::setChangeWorkerHook({});
    const QString saved = g_slowDb;
    g_slowDb = other;
    const double vOther = slowV();
    g_slowDb = saved;
    const QString outcome = AIPanelTestAccess::cardOutcome(pa);
    check(QStringLiteral("N13 it ran on neither file (v = %1 there, %2 in the other)").arg(slowV()).arg(vOther),
          slowV() == 1.25 && vOther == 1.25);
    check(QStringLiteral("N13 the card says why (\"%1\")").arg(outcome.left(90)),
          outcome.contains(AIPanel::tr("not run: its connection was changed after you approved it; "
                                       "nothing was changed"),
                           Qt::CaseInsensitive));
    setupSlowDb(ws);  // "slow" names its own file again
    delete panel;

    // N13b — approved for a name no connection had: a connection added under
    // that name before the statement starts is not used.
    {
        setupSlowDb(ws);
        resetSlowV();
        AIPanel *p2 = makePanel(mock, ws);
        AIPanelTestAccess::setData(p2);
        QMutexLocker lk0(&mx);
        entered = false;
        released = false;
        lk0.unlock();
        AIPanelTestAccess::setChangeWorkerHook([&]() {
            QMutexLocker lk(&mx);
            entered = true;
            while (!released) release.wait(&mx, 100);
        });
        QJsonObject late = plusOneCall();
        late[QStringLiteral("connection_name")] = QStringLiteral("late");
        const auto pb = AIPanelTestAccess::startChange(p2, late);
        check("N13b vacuity: the worker holds the change before its statement",
              waitUntil([&]() { QMutexLocker lk(&mx); return entered; }, 15000));
        // Now "late" exists, on the same file.
        QVector<DbConnections::Record> all2 = DbConnections::loadAll();
        DbConnections::Record lateRec;
        lateRec.name = QStringLiteral("late");
        lateRec.driver = QStringLiteral("QSQLITE");
        lateRec.database = g_slowDb;
        all2.append(lateRec);
        DbConnections::saveAll(all2);
        {
            QMutexLocker lk(&mx);
            released = true;
            release.wakeAll();
        }
        waitUntil([&]() { return AIPanelTestAccess::runningChanges(p2) == 0; }, 30000);
        AIPanelTestAccess::setChangeWorkerHook({});
        const QString ob = AIPanelTestAccess::cardOutcome(pb);
        check(QStringLiteral("N13b it did not run (v = %1)").arg(slowV()), slowV() == 1.25);
        check(QStringLiteral("N13b the card says why (\"%1\")").arg(ob.left(90)),
              ob.contains(AIPanel::tr("not run: no connection had this name when you approved it; "
                                      "nothing was changed"),
                          Qt::CaseInsensitive));
        QVector<DbConnections::Record> all3 = DbConnections::loadAll();
        for (int i = all3.size() - 1; i >= 0; --i)
            if (all3[i].name == QLatin1String("late")) all3.remove(i);
        DbConnections::saveAll(all3);
        delete p2;
    }
    // N13c — the statement runs on the record it is handed, not on a second
    // lookup of the name: a record of "slow" naming another file runs there.
    {
        setupSlowDb(ws);
        resetSlowV();
        const QString other = ws + QStringLiteral("/other2.db");
        QFile::remove(other);
        QFile::copy(g_slowDb, other);
        DbConnections::Record boundRec;
        check("N13c vacuity: \"slow\" is saved", DbConnections::findByName(QStringLiteral("slow"), &boundRec));
        boundRec.database = other;
        AiTools::ToolCall c;
        c.id = QStringLiteral("b1");
        c.name = QStringLiteral("query_sql");
        c.args = plusOneCall();
        c.args[QStringLiteral("_notepatra_host_approved")] = true;
        const AiTools::ToolResult r = AiTools::execute(c, ws, nullptr, &boundRec);
        const QString saved = g_slowDb;
        g_slowDb = other;
        const double vOther = slowV();
        g_slowDb = saved;
        check(QStringLiteral("N13c it ran on the record handed in (v = %1 there, %2 in the saved one; %3)")
                  .arg(vOther).arg(slowV()).arg(r.content.left(80)),
              !r.isError && vOther == 2.25 && slowV() == 1.25);
    }
}

// ═══════════════════════════════════════════════════════════════════════
// N15 — a request refused before anything was sent (too large for the
// window) gives its question and file back, once, and its Retry sends it
// after the Context limit is raised: plain Chat's first message
// (/api/generate) and Agent (/api/chat), both 8192 by default,
// with and without an attachment; a held question refused on release; and
// another question sent instead replaces the unsent one.
// ═══════════════════════════════════════════════════════════════════════
static QPushButton *visibleRetry(AIPanel *p) {
    // A widget added to the shown chat is shown from the event loop; one a
    // re-render removed goes at the next deferred delete.
    QApplication::processEvents();
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    for (QPushButton *b : p->findChildren<QPushButton *>(QStringLiteral("refusedRetry")))
        if (b->isVisible()) return b;
    return nullptr;
}
static void testRefusedRequestGivenBack(const QString &ws) {
    std::printf("\n=== N15: a refused request gives its question and file back; Retry sends it ===\n");
    QString bigText;
    for (int i = 0; i < 1200; ++i)
        bigText += QStringLiteral("Line %1 of a long pasted report about the quarterly numbers.\n").arg(i);
    const QString file = ws + QStringLiteral("/n15-report.txt");
    {
        QFile f(file);
        f.open(QIODevice::WriteOnly);
        f.write(bigText.toUtf8());
    }
    const QByteArray lastLine("Line 1199 of a long pasted report");
    for (int variant = 0; variant < 5; ++variant) {
        const bool agent = variant == 2 || variant == 3;
        const bool attached = variant == 1 || variant == 3;
        const bool held = variant == 4;  // plain Chat, a question that waited for /api/show
        const QString tag = held ? QStringLiteral("N15 Chat, held:")
                                 : QStringLiteral("N15 %1, %2:").arg(agent ? "Agent" : "Chat",
                                                                     attached ? "with a file" : "no file");
        MockOllama mock;
        mock.start();
        mock.showReply = showWithWindow(131072);
        mock.generateText = QStringLiteral("N15 ANSWER");
        mock.chatHandler = [](const QJsonObject &) { return chatReply(QStringLiteral("N15 ANSWER"), QJsonArray()); };
        Config::instance().aiContextCap = 0;
        AIPanel *panel = makePanel(mock, ws);
        panel->show();
        if (agent) AIPanelTestAccess::setAgent(panel);
        else AIPanelTestAccess::setPlainChat(panel);
        const QString question = attached ? QStringLiteral("Summarise the attached report.") : bigText;
        if (attached) AIPanelTestAccess::attach(panel, file);
        QString refusal;
        QObject ctx;
        QObject::connect(AIPanelTestAccess::client(panel), &OllamaClient::error, &ctx,
                         [&](const QString &m) { refusal = m; });
        const int sentBefore = modelRequestsOf(mock).size();
        QString typed;
        if (held) {
            mock.showDelayMs = 300;
            AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("n15-held-model"));
            AIPanelTestAccess::send(panel, question);
            check(tag + QStringLiteral(" vacuity: the question waits for /api/show"),
                  AIPanelTestAccess::sendHeld(panel) && AIPanelTestAccess::inputText(panel).isEmpty());
            typed = QStringLiteral("typed meanwhile");
            AIPanelTestAccess::typeOnly(panel, typed);
            waitUntil([&]() { return !refusal.isEmpty(); }, 10000);
        } else {
            AIPanelTestAccess::send(panel, question);
        }
        // A blank line between the question given back and what was typed
        // (the question already ends with one newline).
        const QString expectInput = typed.isEmpty() ? question : question + QStringLiteral("\n") + typed;
        check(tag + QStringLiteral(" vacuity: refused, nothing sent (\"%1\")").arg(refusal.left(60)),
              !refusal.isEmpty() && modelRequestsOf(mock).size() == sentBefore);
        check(tag + QStringLiteral(" the question is back in the input, once (%1 of %2 chars)")
                        .arg(AIPanelTestAccess::inputText(panel).size()).arg(expectInput.size()),
              AIPanelTestAccess::inputText(panel) == expectInput);
        check(tag + QStringLiteral(" the attachment is back (\"%1\")").arg(AIPanelTestAccess::pendingFile(panel)),
              attached ? AIPanelTestAccess::pendingFile(panel) == file && AIPanelTestAccess::chipShown(panel)
                       : AIPanelTestAccess::pendingFile(panel).isEmpty());
        check(tag + QStringLiteral(" the refusal says so and offers Retry"),
              labelContains(panel, AIPanel::tr("Your question is back in the input."))
                  && visibleRetry(panel) && visibleRetry(panel)->isEnabled());
        Config::instance().aiContextCap = 131072;
        if (QPushButton *b = visibleRetry(panel)) b->click();
        waitForTurnEnd(panel, mock, 30000, false,
                       [&]() { return modelRequestsOf(mock).size() > sentBefore; });
        const auto reqs = modelRequestsOf(mock);
        const QByteArray sent = reqs.size() > sentBefore ? reqs.last().raw : QByteArray();
        check(tag + QStringLiteral(" Retry sends it once, with the question%1 (%2 requests)")
                        .arg(attached ? " and the file" : "").arg(reqs.size() - sentBefore),
              reqs.size() == sentBefore + 1 && sent.contains(attached ? "Summarise the attached" : "Line 0 of")
                  && sent.contains(lastLine)
                  && (!attached || sent.contains("--- Attached file: n15-report.txt")));
        check(tag + QStringLiteral(" the answer is shown"),
              AIPanelTestAccess::lastAssistantText(panel).contains(QStringLiteral("N15 ANSWER")));
        check(tag + QStringLiteral(" the input keeps only what was typed (\"%1\")").arg(AIPanelTestAccess::inputText(panel).left(40)),
              AIPanelTestAccess::inputText(panel) == typed);
        check(tag + QStringLiteral(" the file left the attachment slot with it"),
              AIPanelTestAccess::pendingFile(panel).isEmpty() && !AIPanelTestAccess::chipShown(panel));
        check(tag + QStringLiteral(" one question, one answer, no refusal left (%1)").arg(AIPanelTestAccess::roles(panel)),
              AIPanelTestAccess::roles(panel) == QStringLiteral("UA") && !visibleRetry(panel));
        Config::instance().aiContextCap = 0;
        delete panel;
    }
    // Another question instead of Retry: the unsent one leaves the
    // conversation with its refusal; the new one carries none of it.
    MockOllama mock;
    mock.start();
    mock.showReply = showWithWindow(131072);
    mock.generateText = QStringLiteral("N15 ANSWER");
    mock.chatHandler = [](const QJsonObject &) { return chatReply(QStringLiteral("N15 ANSWER"), QJsonArray()); };
    Config::instance().aiContextCap = 0;
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setPlainChat(panel);
    AIPanelTestAccess::send(panel, bigText);
    check(QStringLiteral("N15b vacuity: refused (%1)").arg(AIPanelTestAccess::roles(panel)),
          AIPanelTestAccess::roles(panel) == QStringLiteral("UE") && modelRequestsOf(mock).isEmpty());
    AIPanelTestAccess::send(panel, QStringLiteral("A short question instead."));
    waitForTurnEnd(panel, mock, 30000, false, [&]() { return !modelRequestsOf(mock).isEmpty(); });
    const auto reqs = modelRequestsOf(mock);
    check(QStringLiteral("N15b the new question is sent without the unsent one (%1 requests)").arg(reqs.size()),
          reqs.size() == 1 && reqs.first().raw.contains("A short question instead")
              && !reqs.first().raw.contains(lastLine));
    check(QStringLiteral("N15b the conversation is the new question and its answer (%1)").arg(AIPanelTestAccess::roles(panel)),
          AIPanelTestAccess::roles(panel) == QStringLiteral("UA") && !visibleRetry(panel));
    delete panel;
}

// N16 — the outcome line of an approved change is one translatable sentence:
// a language's own full stop replaces the Latin one (zh_CN "已应用。").
class FullStopTranslator : public QTranslator {
public:
    QString translate(const char *context, const char *sourceText, const char *, int) const override {
        if (qstrcmp(context, "AIPanel") == 0 && qstrcmp(sourceText, "%1 %2.") == 0)
            return QString::fromUtf8("%1 %2\u3002");
        return QString();
    }
};
static void testOutcomeSentenceTranslated(const QString &ws) {
    std::printf("\n=== N16: the outcome line of an approved change is one translatable sentence ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    setupSlowDb(ws);
    MockOllama mock;
    mock.start();
    mock.chatHandler = [](const QJsonObject &) { return chatReply(QStringLiteral("ok"), QJsonArray()); };
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setData(panel);
    FullStopTranslator tr;
    QCoreApplication::installTranslator(&tr);
    // Held before its statement, so its card is drawn (a re-render draws the
    // cards of running changes) before the outcome lands on it.
    QMutex mx;
    QWaitCondition release;
    bool entered = false, released = false;
    AIPanelTestAccess::setChangeWorkerHook([&]() {
        QMutexLocker lk(&mx);
        entered = true;
        while (!released) release.wait(&mx, 100);
    });
    const auto pa = AIPanelTestAccess::startChange(panel, plusOneCall());
    waitUntil([&]() { QMutexLocker lk(&mx); return entered; }, 15000);
    AIPanelTestAccess::rerender(panel);
    {
        QMutexLocker lk(&mx);
        released = true;
        release.wakeAll();
    }
    waitUntil([&]() { return !AIPanelTestAccess::cardOutcome(pa).isEmpty(); }, 30000);
    AIPanelTestAccess::setChangeWorkerHook({});
    const QString shown = AIPanelTestAccess::cardText(pa);
    QCoreApplication::removeTranslator(&tr);
    check(QStringLiteral("N16 vacuity: the change ended (\"%1\")").arg(AIPanelTestAccess::cardOutcome(pa)),
          !AIPanelTestAccess::cardOutcome(pa).isEmpty());
    check(QStringLiteral("N16 the line ends with the translation's full stop (\"%1\")").arg(shown.right(40)),
          shown.contains(QString::fromUtf8("\u3002</span>")) && !shown.contains(QStringLiteral(".</span>")));
    delete panel;
}

#ifdef Q_OS_LINUX
// N14 — speech to text: what whisper starts (ffmpeg) stops with it when the
// chat is cleared or the panel goes, instead of running on, re-parented; also
// a child that ignores SIGTERM after whisper itself has ended at once.
static bool pidAlive(qint64 pid) {
    QFile f(QStringLiteral("/proc/%1/stat").arg(pid));
    if (pid <= 0 || !f.open(QIODevice::ReadOnly)) return false;
    const QByteArray st = f.readAll();
    const int rp = st.lastIndexOf(')');
    return rp > 0 && st.size() > rp + 2 && st.at(rp + 2) != 'Z';  // a zombie has ended
}
static void testSpeechChildrenStopped(const QString &ws) {
    std::printf("\n=== N14: whisper's own child processes stop with it ===\n");
    const QString bin = ws + QStringLiteral("/fakebin");
    QDir().mkpath(bin);
    const QString pidFile = ws + QStringLiteral("/whisper-child.pid");
    {
        QFile f(bin + QStringLiteral("/whisper"));
        f.open(QIODevice::WriteOnly);
        // A stand-in for whisper: it starts a long child, as whisper starts ffmpeg.
        f.write("#!/bin/sh\n"
                "if [ -n \"$NP_TEST_CHILD_IGNORES_TERM\" ]; then (trap '' TERM; exec sleep 300) &\n"
                "else sleep 300 &\nfi\n"
                "echo $! > \"$NP_TEST_CHILD_PIDFILE\"\nwait\n");
        f.close();
        f.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);
    }
    const QByteArray oldPath = qgetenv("PATH");
    qputenv("PATH", bin.toUtf8() + ':' + oldPath);
    qputenv("NP_TEST_CHILD_PIDFILE", pidFile.toUtf8());
    MockOllama mock;
    mock.start();
    for (const int variant : {0, 1, 2}) {
        const bool clear = variant != 1;
        const QString tag = variant == 0 ? QStringLiteral("N14 Clear:")
                          : variant == 1 ? QStringLiteral("N14 panel closed:")
                                         : QStringLiteral("N14 Clear, child ignores SIGTERM:");
        if (variant == 2) qputenv("NP_TEST_CHILD_IGNORES_TERM", "1");
        else qunsetenv("NP_TEST_CHILD_IGNORES_TERM");
        QFile::remove(pidFile);
        AIPanel *panel = makePanel(mock, ws);
        AIPanelTestAccess::startTranscription(panel, ws + QStringLiteral("/speech.wav"));
        qint64 child = 0;
        waitUntil([&]() {
            QFile f(pidFile);
            if (f.open(QIODevice::ReadOnly)) child = f.readAll().trimmed().toLongLong();
            return child > 0;
        }, 10000);
        check(tag + QStringLiteral(" vacuity: the stand-in started its child (%1)").arg(child),
              child > 0 && pidAlive(child));
        if (clear) {
            AIPanelTestAccess::clearChat(panel);
            settle(50);
        } else {
            delete panel;
            panel = nullptr;
        }
        const bool gone = waitUntil([&]() { return !pidAlive(child); }, 3000);
        check(tag + QStringLiteral(" the child stopped too (%1)").arg(child), gone);
        if (!gone && child > 0) QProcess::execute(QStringLiteral("kill"), {QStringLiteral("-9"), QString::number(child)});
        delete panel;
    }
    qputenv("PATH", oldPath);
    qunsetenv("NP_TEST_CHILD_PIDFILE");
    qunsetenv("NP_TEST_CHILD_IGNORES_TERM");
}
#endif

// ═══════════════════════════════════════════════════════════════════════
// R — Clear and Stop around held sends, attachments and late outcomes.
// R1: Clear during a held send gives the question back before what was
// typed, and Undo takes back only that.
static void testClearKeepsTyping(const QString &ws) {
    std::printf("\n=== R1: Clear during a held send keeps what was typed ===\n");
    MockOllama mock;
    mock.showReply = showWithWindow(16384);
    check("mock server listening", mock.start());
    mock.chatHandler = [](const QJsonObject &) { return chatReply(QStringLiteral("OK"), QJsonArray()); };
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setCodingAsk(panel);
    QPlainTextEdit *in = AIPanelTestAccess::inputWidget(panel);
    mock.showDelayMs = 30000;
    AIPanelTestAccess::selectUncachedModel(panel, QStringLiteral("r1-model"));
    AIPanelTestAccess::send(panel, QStringLiteral("QUESTION"));
    check("R1 vacuity: held", AIPanelTestAccess::sendHeld(panel));
    in->setFocus();
    typeKeys(in, QStringLiteral("typed"));
    AIPanelTestAccess::clearChat(panel);
    check(QStringLiteral("R1 Clear gives the question back before the typing (\"%1\")").arg(shown(in->toPlainText())),
          in->toPlainText() == QStringLiteral("QUESTION\n\ntyped"));
    pressKey(in, Qt::Key_Z, Qt::ControlModifier);
    check(QStringLiteral("R1 undo after Clear takes back the give-back only (\"%1\")").arg(shown(in->toPlainText())),
          in->toPlainText() == QStringLiteral("typed"));
    delete panel;
}

// R6: Clear with no held send removes the attachment and its chip.
static void testClearDropsAttachment(const QString &ws) {
    std::printf("\n=== R6: Clear with an attachment (no held send) ===\n");
    MockOllama mock;
    check("mock server listening", mock.start());
    mock.chatHandler = [](const QJsonObject &) { return chatReply(QStringLiteral("OK"), QJsonArray()); };
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::setCodingAsk(panel);
    QTemporaryDir files;
    const QString f = files.path() + QStringLiteral("/att.txt");
    {
        QFile out(f);
        out.open(QIODevice::WriteOnly);
        out.write("x\n");
    }
    AIPanelTestAccess::typeOnly(panel, QStringLiteral("draft"));
    AIPanelTestAccess::attach(panel, f);
    AIPanelTestAccess::clearChat(panel);
    check(QStringLiteral("R6 Clear empties the input (\"%1\")").arg(AIPanelTestAccess::inputText(panel)),
          AIPanelTestAccess::inputText(panel).isEmpty());
    check(QStringLiteral("R6 Clear removes the attachment as main did (pending \"%1\", chip %2)")
              .arg(QFileInfo(AIPanelTestAccess::pendingFile(panel)).fileName())
              .arg(AIPanelTestAccess::chipShown(panel)),
          AIPanelTestAccess::pendingFile(panel).isEmpty() && !AIPanelTestAccess::chipShown(panel));
    delete panel;
}

// R3: Stop while the continuation after an approved file write streams.
static void testStopDuringCardContinuation(const QString &ws) {
    std::printf("\n=== R3: Stop enabled while the post-approval continuation streams ===\n");
    MockOllama mock;
    mock.start(/*ownThread=*/true);
    // The continuation is held open until the test has looked at Stop.
    auto looked = std::make_shared<std::atomic<bool>>(false);
    mock.chatHandler = [looked](const QJsonObject &body) -> QByteArray {
        if (toolResultsOf(body) == 0)
            return chatReply(QStringLiteral("Writing it."), QJsonArray{toolCall(
                "write_file", QJsonObject{{"path", "r3/out.txt"}, {"content", "hello"}})});
        QElapsedTimer t;
        t.start();
        while (!*looked && t.elapsed() < 60000) QThread::msleep(10);
        return chatReply(QStringLiteral("WROTE IT"), QJsonArray());
    };
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setAgent(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("Write the file."));
    const bool card = waitUntil([&]() {
        return AIPanelTestAccess::openApprovals(panel) > 0 && AIPanelTestAccess::awaitingApproval(panel);
    }, 10000);
    check("R3 vacuity: the card waits after the stream ended", card);
    const bool stopWhileCard = AIPanelTestAccess::stopEnabled(panel);
    AIPanelTestAccess::approveOpen(panel);
    const bool contSent = waitUntil([&]() { return mock.chatRequests().size() == 2; }, 5000);
    settle(300);
    const bool streaming = AIPanelTestAccess::bubbleOpen(panel) && AIPanelTestAccess::turnRunning(panel);
    const bool stopOn = AIPanelTestAccess::stopEnabled(panel);
    *looked = true;
    check(QStringLiteral("R3 vacuity: the continuation is in flight (sent %1, bubble %2)").arg(contSent).arg(streaming),
          contSent && streaming);
    check(QStringLiteral("R3 Stop is enabled while the continuation runs (card-time %1, now %2)")
              .arg(stopWhileCard).arg(stopOn),
          stopOn);
    waitForTurnEnd(panel, mock, 15000);
    delete panel;
}

// R4: Retry while an approved change runs; the change ends while the
// retried reply streams (its note is held for that reply); then Clear. The
// note leaves with the cleared conversation: it is shown as a notice, never
// written into or sent with the next one.
static void testHeldNoteAfterClear(const QString &ws) {
    std::printf("\n=== R4: a held late note does not outlive Clear ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    setupSlowDb(ws);
    resetSlowV();
    const int capBefore = Config::instance().aiContextCap;
    Config::instance().aiContextCap = 32768;
    MockOllama mock;
    mock.showReply = showWithWindow(32768);
    mock.start(/*ownThread=*/true);
    auto requests = std::make_shared<std::atomic<int>>(0);
    auto changeEnded = std::make_shared<std::atomic<bool>>(false);
    mock.chatHandler = [requests, changeEnded](const QJsonObject &) -> QByteArray {
        const int n = ++*requests;
        if (n == 1)
            return chatReply(QStringLiteral("Updating."), QJsonArray{toolCall("query_sql", slowUpdateCall())});
        if (n == 2) {
            // The retried reply is held open until the change has ended.
            QElapsedTimer t;
            t.start();
            while (!*changeEnded && t.elapsed() < 120000) QThread::msleep(10);
            return chatReply(QStringLiteral("RETRIED ANSWER"), QJsonArray());
        }
        return chatReply(QStringLiteral("NEW CONVERSATION ANSWER %1").arg(n), QJsonArray());
    };
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setData(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("update it"));
    const bool cardUp = waitUntil([&]() {
        return AIPanelTestAccess::openApprovals(panel) > 0 && AIPanelTestAccess::awaitingApproval(panel);
    }, 15000);
    check("R4 vacuity: card", cardUp);
    if (!cardUp) { delete panel; Config::instance().aiContextCap = capBefore; return; }
    AIPanelTestAccess::clickCard(AIPanelTestAccess::firstCard(panel), true);
    settle(150);
    AIPanelTestAccess::clickStop(panel);
    AIPanelTestAccess::retry(panel);
    const bool retried = AIPanelTestAccess::bubbleOpen(panel);
    bool endedWhileStreaming = false;
    waitUntil([&]() {
        if (AIPanelTestAccess::runningChanges(panel) != 0) return false;
        endedWhileStreaming = AIPanelTestAccess::bubbleOpen(panel);
        return true;
    }, 120000);
    check(QStringLiteral("R4 vacuity: retried %1, change ended while the retried reply streamed %2")
              .arg(retried).arg(endedWhileStreaming),
          retried && endedWhileStreaming);
    AIPanelTestAccess::clearChat(panel);  // the note is still held for the retried reply
    *changeEnded = true;
    settle(200);
    const QStringList afterClear = AIPanelTestAccess::lateNotices(panel);
    check(QStringLiteral("R4 after Clear the outcome is shown as a notice (%1 notices)").arg(afterClear.size()),
          afterClear.size() == 1);
    // A new conversation; the user happens to ask the same question.
    AIPanelTestAccess::send(panel, QStringLiteral("update it"));
    waitForTurnEnd(panel, mock, 20000);
    settle(300);
    const QStringList t = AIPanelTestAccess::dataTranscript(panel);
    check(QStringLiteral("R4 the cleared conversation's outcome is not in the new conversation: %1")
              .arg(t.join(QStringLiteral(" | ")).left(400)),
          !t.join(QLatin1Char('\n')).contains(QStringLiteral("finished after you moved on")));
    // And it is not sent to the model with the next question.
    AIPanelTestAccess::send(panel, QStringLiteral("and now?"));
    waitForTurnEnd(panel, mock, 20000);
    const auto reqs = mock.chatRequests();
    bool leaked = false;
    if (!reqs.isEmpty())
        leaked = QString::fromUtf8(reqs.last().raw).contains(QStringLiteral("finished after you moved on"));
    check(QStringLiteral("R4 the next request does not carry the cleared outcome (%1 requests)").arg(reqs.size()),
          !leaked);
    delete panel;
    Config::instance().aiContextCap = capBefore;
}

// R5: a late outcome after Clear is shown with the cleared mode's
// conversation, not in whatever mode is active when the change ends.
static void testLateNoticeMode(const QString &ws) {
    std::printf("\n=== R5: a late notice after Clear + mode switch ===\n");
    if (!QSqlDatabase::drivers().contains(QStringLiteral("QSQLITE"))) {
        std::printf("  [skip] QSQLITE driver not available\n");
        return;
    }
    setupSlowDb(ws);
    resetSlowV();
    MockOllama mock;
    mock.start(/*ownThread=*/true);
    mock.chatHandler = [](const QJsonObject &body) -> QByteArray {
        if (toolResultsOf(body) == 0)
            return chatReply(QStringLiteral("Updating."), QJsonArray{toolCall("query_sql", slowUpdateCall())});
        return chatReply(QStringLiteral("DONE"), QJsonArray());
    };
    AIPanel *panel = makePanel(mock, ws);
    panel->show();
    AIPanelTestAccess::setData(panel);
    AIPanelTestAccess::send(panel, QStringLiteral("update it"));
    const bool cardUp = waitUntil([&]() {
        return AIPanelTestAccess::openApprovals(panel) > 0 && AIPanelTestAccess::awaitingApproval(panel);
    }, 15000);
    check("R5 vacuity: card", cardUp);
    if (!cardUp) { delete panel; return; }
    AIPanelTestAccess::clickCard(AIPanelTestAccess::firstCard(panel), true);
    settle(150);
    AIPanelTestAccess::clearChat(panel);
    AIPanelTestAccess::setPlainChat(panel);
    settle(100);
    waitUntil([&]() { return AIPanelTestAccess::runningChanges(panel) == 0; }, 60000);
    settle(200);
    auto visibleNotices = [&]() {
        int n = 0;
        for (QLabel *l : panel->findChildren<QLabel *>())
            if (l->isVisible() && l->text().startsWith(trHead("AIPanel", "An approved statement from an earlier step finished after you moved on: %1 : %2."))) ++n;
        return n;
    };
    const int inChat = visibleNotices();
    AIPanelTestAccess::setData(panel);
    settle(200);
    const int inData = visibleNotices();
    check(QStringLiteral("R5 the cleared Data conversation's outcome is not shown in Chat mode (%1 there)").arg(inChat),
          inChat == 0);
    check(QStringLiteral("R5 ... it is shown back in Data mode (%1 there)").arg(inData), inData == 1);
    delete panel;
}

#ifdef NOTEPATRA_HAVE_DUCKDB
// R2: the panel is deleted while a read waits for its DuckDB file; then the
// holder lets go. The wait's status poll must not touch the deleted panel
// (an ASan build reports the use after free; a plain one may not crash).
static void testDeleteDuringFileWait(const QString &ws) {
    std::printf("\n=== R2: panel deleted while a read waits for its file ===\n");
    const QString path = ws + QStringLiteral("/r2.duckdb");
    QFile::remove(path);
    QFile::remove(path + ".wal");
    {
        DuckDb::Client c;
        c.open(path);
        c.exec(QStringLiteral("CREATE TABLE t AS SELECT 1 AS id, 0 AS v"));
    }
    DbConnections::Record rec;
    rec.name = QStringLiteral("duckr2");
    rec.driver = QStringLiteral("DUCKDB");
    rec.database = path;
    QVector<DbConnections::Record> all = DbConnections::loadAll();
    for (int i = all.size() - 1; i >= 0; --i)
        if (all[i].name == rec.name) all.remove(i);
    all.append(rec);
    DbConnections::saveAll(all);
    MockOllama mock;
    mock.start(/*ownThread=*/true);
    QPointer<AIPanel> panel = makePanel(mock, ws);
    AIPanelTestAccess::setData(panel);
    auto *holder = new DuckDb::Client;
    const auto notCancelled = []() { return false; };
    holder->open(path, nullptr, false, DuckDb::Client::Use{QStringLiteral("the SQL notebook"), notCancelled});
    bool deleted = false, released = false;
    QElapsedTimer sinceDelete;
    QTimer poll;
    poll.setInterval(20);
    QObject::connect(&poll, &QTimer::timeout, [&]() {
        if (!deleted && panel && AIPanelTestAccess::statusText(panel).contains(DuckDb::Client::shownWho(QStringLiteral("the SQL notebook")))) {
            deleted = true;
            delete panel.data();
            sinceDelete.start();
            return;
        }
        if (deleted && !released && sinceDelete.elapsed() > 300) {
            released = true;
            delete holder;
            holder = nullptr;
        }
    });
    poll.start();
    AIPanel *raw = panel.data();
    AIPanelTestAccess::runDbTool(raw, QJsonObject{{"connection_name", "duckr2"},
                                                  {"sql", "SELECT sum(x) FROM range(200000000) t(x)"}});
    // The delete ends the wait at once; the holder lets go after it.
    waitUntil([&]() { return released; }, 5000);
    poll.stop();
    settle(500);
    check(QStringLiteral("R2 deleted during the file wait (%1), holder released (%2), and the wait ended "
                         "without touching the panel").arg(deleted).arg(released), deleted && released);
    delete holder;
}
#endif

// ═══════════════════════════════════════════════════════════════════════
// H — earlier questions and answers stay while the whole request leaves
// 1024 tokens for the reply (the default 8192 window of a local model);
// once it does not, only as many pairs go as needed.
// ═══════════════════════════════════════════════════════════════════════
static void testHistoryKeptWhileItFits(const QString &ws) {
    std::printf("\n=== H: earlier turns are kept while the request fits ===\n");
    const QStringList questions{QStringLiteral("What does the JavaScript Array.prototype.map function do?"),
                                QStringLiteral("And filter?"), QStringLiteral("And reduce?"),
                                QStringLiteral("What about forEach?"), QStringLiteral("Which is fastest?"),
                                QStringLiteral("Summarize all of that."), QStringLiteral("Thanks, one more: flatMap?")};
    const QString sentence = QStringLiteral(" The map function calls a callback on every element and returns "
                                            "a new array of the results; it does not change the original array.");
    for (int agent = 0; agent < 2; ++agent) {
        const QString tag = agent ? QStringLiteral("Agent:") : QStringLiteral("Ask:");
        MockOllama mock;
        mock.showReply = showWithWindow(32768);  // the app's default 8192 applies
        mock.start();
        // The answer is sized at the first request, from what that request
        // already costs (system prompt, tool catalogue, the question): a pair
        // takes 2/11 of the room left, so five earlier pairs and the question
        // fit and six do not, however large the prompt and the catalogue grow.
        // It grows a word at a time, so it lands within a token or two.
        QString answer;
        int fixedCost = 0;
        mock.chatHandler = [&answer, &fixedCost, sentence](const QJsonObject &body) {
            if (answer.isEmpty()) {
                const QJsonArray msgs = body.value("messages").toArray();
                fixedCost = AiContextBudget::estimateMessagesTokens(msgs)
                            + AiContextBudget::estimateJsonTokens(body.value("tools").toArray());
                const int room = AiContextBudget::kOllamaChatDefault - 1024 - fixedCost;
                const int question = msgs.isEmpty() ? 0 : AiContextBudget::messageTokens(msgs.last().toObject());
                const int target = room * 2 / 11 - question;
                const QStringList words = sentence.split(QLatin1Char(' '), Qt::SkipEmptyParts);
                answer = QStringLiteral("Here is the answer.");
                for (int w = 0;; ++w) {
                    const QString next = answer + QLatin1Char(' ') + words[w % words.size()];
                    if (AiContextBudget::messageTokens(QJsonObject{{"role", "assistant"}, {"content", next}}) > target)
                        break;
                    answer = next;
                }
            }
            return chatReply(answer, QJsonArray());
        };
        AIPanel *panel = makePanel(mock, ws);
        if (agent) AIPanelTestAccess::setAgent(panel);
        else AIPanelTestAccess::setCodingAsk(panel);
        for (const QString &q : questions) {
            const int before = mock.chatRequests().size();
            AIPanelTestAccess::send(panel, q);
            waitForTurnEnd(panel, mock, 20000, false, [&]() { return mock.chatRequests().size() > before; });
        }
        const auto reqs = mock.chatRequests();
        check(tag + QStringLiteral(" vacuity: one request per question (%1)").arg(reqs.size()),
              reqs.size() == questions.size());
        QStringList counts;
        bool keptWhileFits = true, roomKept = true, trimmedOnce = false;
        for (int i = 0; i < reqs.size(); ++i) {
            const QJsonArray msgs = reqs[i].body.value("messages").toArray();
            const int sent = AiContextBudget::estimateMessagesTokens(msgs)
                + AiContextBudget::estimateJsonTokens(reqs[i].body.value("tools").toArray());
            counts << QString::number(msgs.size());
            const int whole = 2 * (i + 1);  // system + the earlier pairs + the question
            if (sent + 1024 > AiContextBudget::kOllamaChatDefault) roomKept = false;
            if (msgs.size() < whole) {
                trimmedOnce = true;
                // Dropped only as needed: one more pair (the size of the
                // oldest one kept) would not have left 1024.
                const int pair = msgs.size() >= 3 ? AiContextBudget::messageTokens(msgs[1].toObject())
                                                        + AiContextBudget::messageTokens(msgs[2].toObject())
                                                  : 0;
                if (sent + pair + 1024 <= AiContextBudget::kOllamaChatDefault) keptWhileFits = false;
            }
        }
        std::printf("  %s messages per request: %s (first request %d tokens, answer %d)\n", qPrintable(tag),
                    qPrintable(counts.join(QLatin1Char(' '))), fixedCost,
                    AiContextBudget::messageTokens(QJsonObject{{"role", "assistant"}, {"content", answer}}));
        check(tag + QStringLiteral(" vacuity: the first request leaves room for the conversation (%1 tokens)").arg(fixedCost),
              fixedCost > 0 && AiContextBudget::kOllamaChatDefault - 1024 - fixedCost > 1000);
        check(tag + QStringLiteral(" the first six requests carry the whole conversation (%1)")
                      .arg(counts.mid(0, 6).join(QLatin1Char(' '))),
              counts.mid(0, 6) == QStringList{"2", "4", "6", "8", "10", "12"});
        check(tag + QStringLiteral(" no pair is dropped while one more would still leave 1024 for the reply"),
              keptWhileFits);
        check(tag + QStringLiteral(" every request leaves 1024 for the reply"), roomKept);
        if (agent)
            check(tag + QStringLiteral(" vacuity: the seventh request needed trimming (%1 messages)")
                          .arg(counts.value(6)),
                  trimmedOnce && counts.value(6).toInt() >= 4);
        delete panel;
    }
}

// ═══════════════════════════════════════════════════════════════════════
// T — deleting the panel while a recording or a transcription runs: the
// child process is stopped and its finished handler (which can start
// whisper) never runs on the half-destroyed panel. Each case runs in a
// child copy of this test, so a crash is reported as a failure here.
// ═══════════════════════════════════════════════════════════════════════
#ifndef Q_OS_WIN
static bool writeScript(const QString &path, const QByteArray &body) {
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly)) return false;
    f.write(body);
    f.close();
    return f.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);
}

static int teardownChild(const QString &ws) {
    const QString stage = qEnvironmentVariable("NP_TEARDOWN_CHILD");
    const QString dir = qEnvironmentVariable("NP_FAKE_DIR");
    MockOllama mock;
    mock.start();
    AIPanel *panel = makePanel(mock, ws);
    AIPanelTestAccess::toggleVoice(panel);
    if (!waitUntil([&]() { return QFile::exists(dir + "/arecord.pid"); }, 5000)) {
        std::printf("TEARDOWN no recording started\n");
        return 2;
    }
    if (stage == QLatin1String("transcribe")) {
        AIPanelTestAccess::toggleVoice(panel);  // stops the recording: whisper starts
        if (!waitUntil([&]() { return QFile::exists(dir + "/whisper.started"); }, 5000)) {
            std::printf("TEARDOWN no transcription started\n");
            return 2;
        }
        QFile::remove(dir + "/whisper.started");
    }
    QElapsedTimer t;
    t.start();
    delete panel;
    const qint64 ms = t.elapsed();
    settle(500);
    const bool whisperAfter = QFile::exists(dir + "/whisper.started");
    std::printf("TEARDOWN delete took %lld ms, whisper started after it: %d\n", ms, int(whisperAfter));
    if (whisperAfter || ms > 3000) return 3;
    std::printf("TEARDOWN OK\n");
    return 0;
}
#endif

static void testDeleteWhileRecording(const QString &) {
    std::printf("\n=== T: deleting the panel mid-recording or mid-transcription ===\n");
#ifdef Q_OS_WIN
    std::printf("  [skip] no arecord or whisper on Windows\n");
#else
    for (const char *stage : {"record", "transcribe"}) {
        QTemporaryDir bin;
        const QString dir = bin.path();
        const bool ok = writeScript(dir + "/arecord",
                                    "#!/bin/sh\n"
                                    "for a; do out=\"$a\"; done\n"
                                    "head -c 4096 /dev/zero > \"$out\"\n"
                                    "echo $$ > \"$NP_FAKE_DIR/arecord.pid\"\n"
                                    "exec sleep 30\n")
            && writeScript(dir + "/whisper",
                           "#!/bin/sh\n"
                           "echo started > \"$NP_FAKE_DIR/whisper.started\"\n"
                           "exec sleep 30\n");
        check(QStringLiteral("%1: vacuity: fake arecord and whisper written").arg(stage), ok);
        QProcess child;
        QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
        env.insert(QStringLiteral("PATH"), dir + QLatin1Char(':') + env.value(QStringLiteral("PATH")));
        env.insert(QStringLiteral("NP_FAKE_DIR"), dir);
        env.insert(QStringLiteral("NP_TEARDOWN_CHILD"), QString::fromLatin1(stage));
        child.setProcessEnvironment(env);
        child.setProcessChannelMode(QProcess::MergedChannels);
        child.start(QCoreApplication::applicationFilePath(), QStringList());
        const bool done = child.waitForFinished(30000);
        if (!done) child.kill();
        const QString out = QString::fromLocal8Bit(child.readAll());
        QString line;
        for (const QString &l : out.split(QLatin1Char('\n')))
            if (l.startsWith(QLatin1String("TEARDOWN"))) line += l + QLatin1Char(' ');
        check(QStringLiteral("%1: the panel is deleted cleanly, nothing starts after (exit %2/%3: %4)")
                  .arg(stage)
                  .arg(child.exitStatus() == QProcess::NormalExit ? QStringLiteral("normal") : QStringLiteral("crash"))
                  .arg(child.exitCode())
                  .arg(line.trimmed()),
              done && child.exitStatus() == QProcess::NormalExit && child.exitCode() == 0
                  && out.contains(QLatin1String("TEARDOWN OK")));
    }
#endif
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

    // No step in 180 s (sections take seconds; ctest stops the run at 900):
    // name the step that never returned, and end the run.
    const int stallS = qEnvironmentVariableIsSet("NP_AGENT_LOOP_STALL_S")
                           ? qMax(1, qEnvironmentVariableIntValue("NP_AGENT_LOOP_STALL_S"))
                           : 180;
    std::thread([stallS]() {
        qint64 seen = -1;
        int still = 0;
        for (;;) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
            const qint64 now = g_progress.load();
            still = now == seen ? still + 1 : 0;
            seen = now;
            if (still >= stallS) {
                QMutexLocker lk(&g_stepLock);
                std::printf("  [FAIL] STALL: no progress for %d s; the test was at: %s\n", stallS,
                            g_step.constData());
                std::fflush(stdout);
                std::_Exit(3);
            }
        }
    }).detach();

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
#ifndef Q_OS_WIN
    if (qEnvironmentVariableIsSet("NP_TEARDOWN_CHILD")) return teardownChild(ws.path());
#endif

    // NP_AGENT_LOOP_ONLY=testA,testB runs only those sections (a run of one
    // section alone; the full suite runs them all).
    const QStringList only = QString::fromLocal8Bit(qgetenv("NP_AGENT_LOOP_ONLY"))
                                 .split(QLatin1Char(','), Qt::SkipEmptyParts);
    auto want = [&only](const char *name) { return only.isEmpty() || only.contains(QLatin1String(name)); };
    // Each section prints how long it took, to find the slow ones in a CI log.
    auto run = [&](const char *name, void (*section)(const QString &)) {
        if (!want(name)) return;
        QElapsedTimer t;
        t.start();
        section(ws.path());
        std::printf("  [time] %s %.1f s\n", name, t.elapsed() / 1000.0);
    };
    std::printf("=== AI agent loop against a mock Ollama server ===\n");
    run("testEndlessSingleCall", testEndlessSingleCall);
    run("testEndlessManyCalls", testEndlessManyCalls);
    run("testToolCallInFinalRound", testToolCallInFinalRound);
    run("testWindowFromBackend", testWindowFromBackend);
    run("testShowRace", testShowRace);
    run("testRequestsFitWindow", testRequestsFitWindow);
    run("testDoneReasonNotices", testDoneReasonNotices);
    run("testAssistantTextKept", testAssistantTextKept);
    run("testSteadyOneCallPerMessage", testSteadyOneCallPerMessage);
    run("testOpenAiFinalRound", testOpenAiFinalRound);
    run("testOpenAiWindow", testOpenAiWindow);
    run("testCannotFit", testCannotFit);
    run("testLongAgentTurn", testLongAgentTurn);
    run("testLongDataTurn", testLongDataTurn);
    run("testSlowQueryReplyLifetime", testSlowQueryReplyLifetime);
    run("testSmallWindows", testSmallWindows);
    run("testForcedFinalRound", testForcedFinalRound);
    run("testNotShownToolRound", testNotShownToolRound);
    run("testEstimateFactor", testEstimateFactor);
    run("testSwitchMidTurn", testSwitchMidTurn);
    run("testOpenAiFinalRoundBudget", testOpenAiFinalRoundBudget);
    run("testInsertionCutReported", testInsertionCutReported);
    run("testReadFileNotCutTwice", testReadFileNotCutTwice);
    run("testOpenAiStatsAfterFinished", testOpenAiStatsAfterFinished);
    run("testNdjsonSplitFrames", testNdjsonSplitFrames);
    run("testStreamReaders", testStreamReaders);
    run("testStopReachesEarlierChanges", testStopReachesEarlierChanges);
    run("testChangesAtQuit", testChangesAtQuit);
    run("testChangeLaunchesWhenReadEnds", testChangeLaunchesWhenReadEnds);
#ifdef NOTEPATRA_HAVE_DUCKDB
    run("testWaitingForFileSaysWho", testWaitingForFileSaysWho);
#endif
    run("testSseLastEventAtEnd", testSseLastEventAtEnd);
    run("testSseEventParsedOnce", testSseEventParsedOnce);
    run("testFactorRecovers", testFactorRecovers);
    run("testCachedPrefixCounts", testCachedPrefixCounts);
    run("testSseLenientChunks", testSseLenientChunks);
    run("testRefusalNamesFactor", testRefusalNamesFactor);
    run("testHeldQuestionGivenBack", testHeldQuestionGivenBack);
    run("testHeldSegmentAndRetry", testHeldSegmentAndRetry);
    run("testStopDuringHold", testStopDuringHold);
    run("testHoldEdges", testHoldEdges);
    run("testQuitDuringReadWait", testQuitDuringReadWait);
    run("testCsvQueryStoppedWhileRunning", testCsvQueryStoppedWhileRunning);
    run("testQuitWhileChangeOpens", testQuitWhileChangeOpens);
    run("testReplayedArgumentsShape", testReplayedArgumentsShape);
    run("testActDuringToolWait", testActDuringToolWait);
    run("testApprovedChangeOutcome", testApprovedChangeOutcome);
    run("testApproveDuringQueryWait", testApproveDuringQueryWait);
    run("testLongQueryWaitEnds", testLongQueryWaitEnds);
    run("testApprovedChangesInOrder", testApprovedChangesInOrder);
    run("testRetryWhileChangeRuns", testRetryWhileChangeRuns);
#ifdef NOTEPATRA_HAVE_DUCKDB
    run("testDuckDbChangesOneWriter", testDuckDbChangesOneWriter);
#endif
    run("testModelFreshness", testModelFreshness);
    run("testTurnEdges", testTurnEdges);
    run("testStreamEndAfterCallsRan", testStreamEndAfterCallsRan);
    run("testReplyRoomGrid", testReplyRoomGrid);
    run("testCapsFollowServer", testCapsFollowServer);
    run("testGenerateEndpointFits", testGenerateEndpointFits);
    run("testChangeBoundToConnection", testChangeBoundToConnection);
    run("testRefusedRequestGivenBack", testRefusedRequestGivenBack);
    run("testOutcomeSentenceTranslated", testOutcomeSentenceTranslated);
#ifdef Q_OS_LINUX
    run("testSpeechChildrenStopped", testSpeechChildrenStopped);
#endif
    run("testClearKeepsTyping", testClearKeepsTyping);
    run("testClearDropsAttachment", testClearDropsAttachment);
    run("testStopDuringCardContinuation", testStopDuringCardContinuation);
    run("testHeldNoteAfterClear", testHeldNoteAfterClear);
    run("testLateNoticeMode", testLateNoticeMode);
#ifdef NOTEPATRA_HAVE_DUCKDB
    run("testDeleteDuringFileWait", testDeleteDuringFileWait);
#endif
    run("testHistoryKeptWhileItFits", testHistoryKeptWhileItFits);
    run("testDeleteWhileRecording", testDeleteWhileRecording);

    std::printf("\n=== Summary: %d passed, %d failed ===\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
