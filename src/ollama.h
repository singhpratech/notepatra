// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef OLLAMA_H
#define OLLAMA_H

#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QList>
#include <QObject>
#include <QJsonValue>
#include <QPointer>
#include <QSet>
#include <QString>

#include "ai_context_budget.h"

class OllamaClient : public QObject {
    Q_OBJECT
public:
    // Which local-AI backend to talk to. The class is still called
    // OllamaClient for source-compatibility with everything that
    // references it, but it can now drive llama.cpp's `llama-server`
    // and any OpenAI-compatible local endpoint (LM Studio, Jan,
    // text-generation-webui, etc.) via the OpenAICompat branch.
    enum Backend {
        Ollama = 0,       // http://localhost:11434 — /api/tags + /api/generate
        LlamaCpp = 1,     // http://localhost:8080  — /v1/models + /v1/chat/completions
        OpenAICompat = 2  // any URL — same OpenAI endpoints as LlamaCpp
    };
    static Backend backendFromString(const QString &s);
    // The base URL as a cache key: host lower-cased, no trailing slash, and
    // localhost / 127.0.0.1 / ::1 as one host.
    static QString normalisedBaseUrl(const QString &url);
    // Key of what the backend reported for `model` here: backend +
    // normalised base URL + model. The panel keys its capability cache the
    // same way, so a different server is asked again.
    QString capsKey(const QString &model) const { return windowKey(model); }
    // Complete lines of a stream read in pieces (Ollama NDJSON, SSE); `carry` keeps the partial
    // last line. Each read is scanned once (only the new bytes), so a long
    // line arriving in many small reads costs linear time. A partial line
    // longer than kMaxStreamLine sets *tooLong (the stream is then refused).
    static constexpr int kMaxStreamLine = 64 * 1024 * 1024;
    static QList<QByteArray> takeNdjsonLines(QByteArray &carry, const QByteArray &incoming,
                                             bool *tooLong = nullptr);
    static QString  backendToString(Backend b);
    // What a streamed chunk's "error" member says, or "" when it is no error
    // (the rule is stated at the definition).
    static QString streamErrorText(const QJsonValue &err);

    explicit OllamaClient(QObject *parent = nullptr);

    void setBackend(Backend b) { m_backend = b; }
    Backend backend() const { return m_backend; }
    void setBaseUrl(const QString &url) { m_baseUrl = url; }
    QString baseUrl() const { return m_baseUrl; }
    void setModel(const QString &model) { m_model = model; }
    QString model() const { return m_model; }

    // Context window (tokens) for the current model: see ai_context_budget.h.
    // What a backend reported is kept per backend + base URL + model.
    int contextWindow(bool generateEndpoint = false) const;
    AiContextBudget::ReportedWindow reportedWindow(const QString &model) const {
        return m_reportedWindows.value(windowKey(model));
    }
    void setReportedWindow(const QString &model, const AiContextBudget::ReportedWindow &w) {
        if (!model.isEmpty() && w.known()) m_reportedWindows.insert(windowKey(model), w);
    }
    // True when raising the Context limit would help: the model's trained
    // length is known and larger than the window of the last request
    // fitted (/api/chat or /api/generate).
    bool windowLimitedBySettings() const;
    // The last generate() was refused before anything was sent: its first
    // request could not fit the window (error() said why). A refusal later in
    // a turn, after requests went out, is not this.
    bool refusedUnsent() const { return m_refusedUnsent; }
    // Which limit sets `window`, in words (the user's Context limit, the
    // app's default for local models, or the model's own window), and what
    // would make it larger: for a refusal.
    QString windowDescription(int window) const;
    QStringList windowRemedy() const;
    // What the server's reported prompt sizes taught about this model's
    // tokenizer: the estimate is multiplied by it (1 when nothing is known).
    double estimateFactor(const QString &model) const {
        return m_estimateFactors.value(capsKey(model), 1.0);
    }
    // Forget what was learned for every model of the current backend and
    // server: the user asked for the model list again (Refresh).
    void forgetEstimateFactors();
    // Last request's trimming (tests + diagnostics).
    int lastNumCtx() const { return m_sentNumCtx; }
    int lastReplyTokens() const { return m_replyTokens; }
    // Token caps derived from the window; 0 (no cap) when it is unknown.
    int toolResultTokenCap() const;
    int readFileTokenCap() const;
    int lastElidedToolResults() const { return m_lastElided; }
    // v0.1.71 — let the panel tag each request with the active mode
    // ("chat" / "coding" / "data") so the AI interaction log can filter
    // by mode without round-tripping that state out-of-band. Setting is
    // cheap and harmless; defaults to "".
    void setMode(const QString &mode) { m_mode = mode; }
    QString mode() const { return m_mode; }

    // think=false disables Qwen3-style thinking blocks (the model will not
    // emit <think>...</think> reasoning before its answer). Default is false
    // because thinking blocks break the JSON Tools / Format flow which
    // expects clean parseable output. Set true for the AI Assistant chat
    // panel where the user might want to see reasoning.
    //
    // images is an optional list of base64-encoded image data (no data URI
    // prefix, just the raw base64). Pass to vision models like llava,
    // llama3.2-vision, qwen2-vl, moondream, etc. Models that don't support
    // images ignore the field.
    // v0.1.70 — priorMessages threads multi-turn conversation history
    // into the API payload. Pre-v0.1.70 every send() built a fresh
    // [system, user] array and the model never saw prior turns — turn N
    // landed as if it were turn 1. AIPanel now builds the history from
    // activeMessages() (skipping Error roles + the just-appended current
    // user message) and passes it here. Empty array = single-turn (old
    // behaviour, fine for first send in a session).
    void generate(const QString &prompt, const QString &systemPrompt = "",
                  bool enableThinking = false,
                  const QStringList &imagesBase64 = QStringList(),
                  const QJsonArray &tools = QJsonArray(),
                  const QJsonArray &priorMessages = QJsonArray());
    // Continue an in-progress agent conversation by sending one or more
    // tool-result messages back to the model and starting a fresh stream.
    // toolResults is a JSON array of { id, name, content } objects (one
    // per executed tool call). systemPrompt + history are reused from the
    // last generate() call so the model retains the conversation. Used
    // by AIPanel's agent loop after handleToolCall executes a tool.
    // v0.1.112 — systemNote (optional): a one-shot role:system message
    // appended AFTER this batch's tool results. The agent loop uses it to
    // inject the perseveration-breaker nudge ("the identical call failed
    // twice; change strategy") exactly once, without touching the sticky
    // system prompt.
    // offerTools=false is the agent loop's final round once the turn's tool
    // budget is used up, so the model has to answer in text. Ollama: the
    // request carries no tools list. OpenAI-compatible: the tools list stays
    // (gateways reject a history with tool calls but no tool definitions)
    // and tool_choice is "none".
    void continueWithToolResults(const QJsonArray &toolResults,
                                 const QString &systemPrompt = "",
                                 const QJsonArray &tools = QJsonArray(),
                                 const QString &systemNote = QString(),
                                 bool offerTools = true);
    void cancel();
    bool isAvailable();
    void listModels();   // async — emits modelsListed or modelsError
    // v0.1.55 — async probe of Ollama's /api/show, which returns the
    // model's capabilities array (["completion", "tools", "thinking",
    // "vision", …]). Emits modelCapabilitiesLoaded on success or
    // modelCapabilitiesError on failure. Only meaningful when m_backend
    // == Ollama; OpenAI-compat servers don't expose this metadata so
    // AIPanel falls back to the substring allowlist for them.
    void showModel(const QString &name);

signals:
    void tokenReceived(const QString &token);
    void finished(const QString &fullResponse);
    // v0.1.115 — first-class mid-stream truncation. Emitted IN ADDITION to
    // finished() (which still fires, unchanged, so every existing caller keeps
    // working) whenever a response ended WITHOUT a clean completion marker:
    //   * the transport dropped mid-stream — no Ollama `done:true` frame and
    //     no OpenAI SSE `[DONE]`/finish_reason ever arrived, yet partial text
    //     had already accumulated; or
    //   * the backend reported finish_reason "length" (hit max_tokens / the
    //     context window) or "content_filter".
    // `partial` is the text received so far (the SAME value the paired
    // finished() carries). `reason` is a stable kebab token the UI can switch
    // on — one of:
    //   "network-drop"   — transport-level failure (reset / timeout); the
    //                       Qt error string follows after ": " for context.
    //   "backend-abort"  — server closed the stream cleanly but never sent a
    //                       completion marker (model unloaded / OOM / killed).
    //   "context-limit"  — finish_reason == "length" (output/context exhausted).
    //   "content-filter" — finish_reason == "content_filter".
    // The token is everything before the first ": "; any trailing detail is
    // human-readable only. The UI should render "response cut off — Retry" for
    // this instead of treating the paired finished() as a completed answer.
    void finishedTruncated(const QString &partial, const QString &reason);
    void error(const QString &message);
    void modelsListed(const QStringList &models);
    // v0.1.54 — rich variant carrying the raw /v1/models response for
    // backends that publish metadata (OpenRouter pricing, context length,
    // provider breakdown). Emitted alongside modelsListed for OpenAI-compat
    // backends; aipanel uses the richer data to render grouped + priced
    // dropdown entries instead of the flat alphabetical list.
    void modelsListedRich(const QJsonArray &dataArray);
    void modelsError(const QString &reason);
    // v0.1.55 — outcome of /api/show probe. `caps` is the lowercased
    // capabilities list as Ollama reports it ("tools", "thinking",
    // "vision", "completion", "embedding"). Authoritative — replaces
    // the hardcoded substring allowlist for local models.
    // `key` is capsKey(model) for the server the probe went to.
    void modelCapabilitiesLoaded(const QString &model, const QStringList &caps,
                                 const QString &key);
    // The request was trimmed to fit the context window: `elided` older tool
    // results became placeholders, `dropped` earlier messages were left out,
    // `shrunk` tool results were cut (when inserted or to fit), `collapsed`
    // earlier rounds of this turn became summary lines, `notShown` results
    // of the newest step were left out (final round), `argsOmitted` calls of
    // the newest step lost a long argument (e.g. a written file's content).
    // elidedCalls: the calls whose results the model no longer sees,
    // [{name, args}].
    void contextTrimmed(int elided, int dropped, int shrunk, int collapsed, int notShown,
                        int argsOmitted, const QJsonArray &elidedCalls);
    // The turn no longer fits the window with tools: this request is the
    // final, tool-less one (emitted before it is sent).
    void forcedFinalRound();
    // Ollama's prompt_eval_count reached num_ctx: the backend cut the start
    // of the prompt.
    void promptTruncated(int promptTokens, int numCtx);
    void modelCapabilitiesError(const QString &model, const QString &reason,
                                const QString &key);
    // The server's model list shows another digest or modification time for
    // this model than before (it was pulled or rebuilt under the same name):
    // what was learned about it is stale. `key` is its capsKey.
    void modelChangedOnServer(const QString &model, const QString &key);

    // v0.1.35 — Emitted when the backend's stream contains a tool_calls
    // frame (Ollama atomic NDJSON / OpenAI accumulated SSE). `id` is
    // synthesized client-side for Ollama (which doesn't supply one) and
    // backend-supplied for OpenAI-compat. A receiver only records the call:
    // it runs it from the event loop later and replies via
    // continueWithToolResults() after finished(). See the ordering contract
    // at the top of ollama.cpp.
    void toolCallReceived(const QString &id, const QString &name,
                          const QJsonObject &args);

    // Emitted right after finished() when the backend reports stats. Both
    // Ollama and OpenAI-compatible endpoints provide these in their final
    // chunk:
    //   - Ollama:        eval_count + prompt_eval_count + total_duration (ns)
    //   - OpenAI-compat: usage.prompt_tokens + usage.completion_tokens
    //                    (no timing -- we measure wall-clock via QElapsedTimer)
    // promptTokens or evalTokens may be -1 if the backend didn't report them.
    // elapsedMs is wall-clock from generate() to finished(), always populated.
    void responseStats(int promptTokens, int evalTokens, qint64 elapsedMs);

private slots:
    void onReadyRead();
    void onFinished();
    void onError(QNetworkReply::NetworkError err);

private:
    // Dispatch helpers — each backend has its own wire format for
    // streaming token output and model listing.
    void onReadyReadOllama();
    void onReadyReadOpenAI();
    void onFinishedOllama();
    void onFinishedOpenAI();
    void readOllamaFrames();
    void parseOllamaLines(const QList<QByteArray> &lines);
    void readOpenAiFrames();
    void parseOpenAiLines(const QList<QByteArray> &lines);
    // One "data:" line of the event being read; a blank line or the end of
    // the stream ends the event (flushSseEvent). Each returns false when
    // reading must stop (the request ended or another started).
    bool takeSseData(const QByteArray &part);
    bool flushSseEvent();
    // One whole SSE event: its JSON object, or [DONE] (obj null).
    bool handleOpenAiEvent(const QJsonObject *obj);
    // A single line of the stream exceeded kMaxStreamLine: the request ends
    // with an error (nothing more of it is read).
    void failOversizedLine();
    // OpenAI-compatible: report the calls accumulated from the deltas.
    void emitPendingOpenAiToolCalls();
    // The stream ended without its done frame / finish_reason: finished(),
    // finishedTruncated() or error(), whichever is true (never nothing).
    void endWithoutDoneFrame(QNetworkReply *reply, const QString &backendTag);
    // Single source of the per-backend "how do I start the server" wording
    // ("Ollama not running. Start it with: ollama serve", …). onError and
    // BOTH onFinished* transport-error short-circuits route through it, so
    // the friendly hint surfaces no matter which path catches the failure.
    QString friendlyTransportMessage(const QString &raw) const;
    QString friendlyTransportMessage(const QNetworkReply *reply) const;
    // OpenAI-compat: drop/rename request params this backend+model rejected
    // with HTTP 400 (remembered for the session; no model-name matching).
    void applyOpenAiParamFixes(QJsonObject &body) const;
    bool retryWithoutRejectedParam();

    QNetworkAccessManager *m_nam;
    QNetworkReply *m_reply = nullptr;
    Backend m_backend = Ollama;
    QString m_baseUrl = "http://localhost:11434";
    QString m_model = "qwen2.5-coder:3b";
    QString m_mode;             // v0.1.71 — "chat" / "coding" / "data" tag for the interaction log
    QString m_fullResponse;
    QByteArray m_sseBuffer;  // for OpenAI SSE — frames span packets
    void appendErrorBody(const QByteArray &bytes);  // capped at kMaxStreamLine
    // The data lines of the SSE event being read: an event's data may span
    // several "data:" lines, joined with "\n" (the SSE rule). Its JSON nesting
    // is followed as lines arrive (m_sseNest), so the event is parsed once,
    // when its object closes, not again on every line.
    QByteArray m_sseEvent;
    struct JsonNesting {
        int depth = 0;
        bool inString = false, escape = false, opened = false, broken = false;
        void feed(const QByteArray &b);
        bool closed() const { return opened && depth == 0 && !inString && !broken; }
    };
    JsonNesting m_sseNest;
    QByteArray m_ndjsonCarry;  // Ollama NDJSON: a line not ended by '\n' yet
    // At least one Ollama frame (an object with response, message, done or
    // error) arrived for the current request; none means another kind of reply.
    bool m_sawFrame = false;
    bool m_done = false;
    bool m_refusedUnsent = false;
    int m_toolCallsThisRequest = 0;  // toolCallReceived() emitted for this request

    // v0.1.35 — Conversation history for the agent loop. Each entry is
    // a chat message ({role, content, tool_calls?, tool_call_id?}). The
    // history is appended to on every generate() / continueWithToolResults
    // and resent so multi-turn tool conversations work. Cleared at the
    // start of a fresh generate() call (no tool round-trip in flight).
    QJsonArray m_messages;
    QString m_lastSystemPrompt;
    QJsonArray m_lastTools;
    // backend + base URL + model -> what that backend reported
    QHash<QString, AiContextBudget::ReportedWindow> m_reportedWindows;
    QString windowKey(const QString &model) const {
        return backendToString(m_backend) + QLatin1Char('\n') + normalisedBaseUrl(m_baseUrl)
               + QLatin1Char('\n') + model;
    }
    int m_currentUserIndex = -1;  // index of this turn's user message in m_messages
    int m_sentNumCtx = 0;         // num_ctx sent on the last Ollama request
    bool m_lastFitGenerate = false;  // the last request fitted was an /api/generate one
    // capsKey(model) -> what the server's reported prompt sizes taught
    // (AiContextBudget::nextEstimateFactor: it only rises, within [1, 3]; a
    // count above the window sent is ignored). Requests with images teach
    // nothing. Forgotten
    // when the Ollama model list shows the model under a new digest, and,
    // for every model of the server, when the user refreshes the model list
    // (forgetEstimateFactors); asking the model's details again keeps it.
    QHash<QString, double> m_estimateFactors;
    QSet<QString> m_showsInFlight;  // /api/show asked and not answered yet, by windowKey
    // Ollama /api/tags: digest + modified_at per model key, to notice a model
    // replaced under the same name.
    QHash<QString, QString> m_modelStamps;
    int m_lastEstimate = 0;        // estimate of the request in flight (messages + tools)
    QString m_lastEstimateKey;     // capsKey of that request
    int m_lastEstimateWindow = 0;  // the window it was planned for (0 = unknown)
    void noteReportedPromptTokens(int reported);
    int m_lastElided = 0;
    int m_replyTokens = AiContextBudget::kMaxReply;  // num_predict / max_tokens to send
    QString m_doneReason;         // Ollama done_reason of the last reply
    quint64 m_requestSeq = 0;     // bumped by every generate / continuation
    // Trim m_messages to the window before a request; returns num_ctx to
    // send, 0 when the window is unknown, -1 when refused (error emitted).
    // May turn offerTools off (forced final round) when mayForceFinal.
    // generateEndpoint: Ollama /api/generate (a plain chat's first message),
    // fitted against that endpoint's own window.
    int fitConversation(bool &offerTools, int insertionCuts, bool mayForceFinal,
                        bool generateEndpoint = false);
    bool toolsInBody(bool offerTools) const;
    QString backendTag() const;  // interaction-log backend name
    void emitOpenAiEnd(const QString &truncatedReason);
    int m_toolCallSeq = 0;  // incrementing counter for synthetic Ollama tool_call IDs

    // Per-call accumulator for OpenAI-compat streamed tool_call argument
    // fragments. Keyed by the `index` field of each tool_call delta —
    // each fragment appends to the entry until finish_reason: tool_calls.
    struct PendingToolCall {
        QString id;
        QString name;
        QString argsBuffer;
    };
    QHash<int, PendingToolCall> m_pendingToolCalls;

    // Wall-clock timer + token counts captured from the streaming
    // response. -1 means "not reported by this backend / not yet known".
    qint64 m_startMs = 0;
    int m_promptTokens = -1;
    int m_evalTokens = -1;

    // Last OpenAI-compat request, kept so a rejected-param 400 can be re-sent.
    QNetworkRequest m_openAiRequest;
    QJsonObject m_openAiBody;
    int m_openAiParamRetries = 0;  // param-fix bits already retried for this request
};

#endif
