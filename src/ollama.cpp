// SPDX-License-Identifier: GPL-3.0-or-later

#include "ollama.h"

#include <QHostAddress>
#include "config.h"
#include "ai_interaction_log.h"
#include "ai_context_budget.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QNetworkRequest>
#include <QPointer>
#include <QScopeGuard>
#include <QUrl>
#include <QEventLoop>
#include <QTimer>
#include <QDateTime>
#include <QCoreApplication>

// ── Ordering contract of one chat request (both wires) ─────────────────
// 1. While the stream is read, each complete tool call is reported with
//    toolCallReceived(). Receivers only record it: nothing is run, waited
//    for or sent on the reader's call stack.
// 2. finished() means "this request's stream has ended" (done frame, [DONE]
//    or finish_reason, or the connection closed after text or tool calls);
//    exactly one of finished() / error() per request, and finishedTruncated()
//    / responseStats() only right after finished().
// 3. The receiver runs the recorded calls from the event loop and sends the
//    continuation (continueWithToolResults) once the calls are done and
//    finished() has arrived; the client never starts one by itself. Any
//    handler may cancel or start the next request: after every emit the
//    reader re-checks that its reply is still current, and cleanup frees
//    only the reply that handler started with.

// v0.1.72 — cloud-free build flavor. The macros below are no-ops in the
// regular build; under NOTEPATRA_NO_CLOUD they interpose at every QNAM
// fire site to refuse non-private destinations, even if the rest of the
// stack (UI / Config / setBaseUrl override) somehow leaked a public URL
// through.  Three layers of defense: UI hides cloud presets, setBaseUrl
// refuses public assignments, these macros are the final firewall.
//
// _GATE  — drop-in for void member functions: emits error() + returns.
// _OK    — predicate variant for probes / non-void callers; caller
//          decides how to bail (typically return false / return empty).
#ifdef NOTEPATRA_NO_CLOUD
#include "network_policy.h"
static QString noCloudRefusedMessage(const QString &host) {
    return QCoreApplication::translate("OllamaClient",
        "Cloud-free build refused %1 — only localhost / "
        "private-network LLM endpoints are allowed in this "
        "flavor (notepatra-local-ai).").arg(host);
}
#define NOTEPATRA_NO_CLOUD_GATE(URL) \
    do { \
        if (!::NotepatraNetworkPolicy::isPrivateNetworkHost((URL))) { \
            qWarning() << "[notepatra:no-cloud] refused" << (URL).host(); \
            emit error(noCloudRefusedMessage((URL).host())); \
            return; \
        } \
    } while (0)
#define NOTEPATRA_NO_CLOUD_OK(URL) \
    (::NotepatraNetworkPolicy::isPrivateNetworkHost((URL)))
#else
#define NOTEPATRA_NO_CLOUD_GATE(URL) do { (void)(URL); } while (0)
#define NOTEPATRA_NO_CLOUD_OK(URL)   (true)
#endif

// ═══════════════════════════════════════════════════════════════════════
// Local-AI client.
//
// Supports three backends:
//   1. Ollama       — localhost:11434, /api/tags + /api/generate (streams
//                     one JSON object per newline)
//   2. llama.cpp    — llama-server at localhost:8080, /v1/models +
//                     /v1/chat/completions (streams SSE; "data: {json}\n\n")
//   3. OpenAICompat — same OpenAI-compatible endpoints as llama.cpp, but
//                     at a user-configured URL (LM Studio, Jan,
//                     text-generation-webui, vLLM, or even OpenAI itself
//                     if the user puts an API key there).
//
// The class name stays OllamaClient for source-compat with every call
// site that already references it. Behaviour is still Ollama by default
// unless the user switches backend in Settings → AI Backend.
// ═══════════════════════════════════════════════════════════════════════

// v0.1.55 — Azure OpenAI URL + auth helpers. Azure routes through
// `<resource>.openai.azure.com/openai/deployments/<deployment>` instead
// of a single global API endpoint, requires `?api-version=` on every
// call, and uses an `api-key` header instead of `Authorization: Bearer`.
// These helpers normalise that for the three call sites (listModels,
// chat tools, chat no-tools) so the per-site code stays readable.
namespace {
bool isAzureBackend() {
    return Config::instance().aiBackend.compare("Azure OpenAI", Qt::CaseInsensitive) == 0;
}

QString azureApiVersion() {
    const QString v = Config::instance().aiAzureApiVersion.trimmed();
    return v.isEmpty() ? QStringLiteral("2024-10-21") : v;
}

// Build the right URL for an Azure call. `op` is one of:
//   "models"           → list deployments
//   "chat/completions" → chat endpoint (uses the configured deployment)
QUrl azureUrl(const QString &op) {
    const auto &cfg = Config::instance();
    const QString resource = cfg.aiAzureResource.trimmed();
    const QString version  = azureApiVersion();
    if (op == QLatin1String("models")) {
        return QUrl(QString("https://%1.openai.azure.com/openai/deployments?api-version=%2")
                        .arg(resource, version));
    }
    const QString deployment = cfg.aiAzureDeployment.trimmed();
    return QUrl(QString("https://%1.openai.azure.com/openai/deployments/%2/%3?api-version=%4")
                    .arg(resource, deployment, op, version));
}

// Set the right auth header for whichever cloud we're talking to. Azure
// uses `api-key` (lowercase, hyphenated), every other OpenAI-compat
// server uses `Authorization: Bearer`.
void setOpenAiAuth(QNetworkRequest &req, const QString &apiKey) {
    if (apiKey.isEmpty()) return;
    if (isAzureBackend()) {
        req.setRawHeader("api-key", apiKey.toUtf8());
    } else {
        req.setRawHeader("Authorization", ("Bearer " + apiKey).toUtf8());
    }
}
}  // anonymous namespace

OllamaClient::Backend OllamaClient::backendFromString(const QString &s) {
    if (s.compare("llama.cpp", Qt::CaseInsensitive) == 0 ||
        s.compare("llamacpp", Qt::CaseInsensitive) == 0)
        return LlamaCpp;
    if (s.compare("OpenAI", Qt::CaseInsensitive) == 0 ||
        s.compare("OpenRouter", Qt::CaseInsensitive) == 0 ||
        s.compare("Ollama Cloud", Qt::CaseInsensitive) == 0 ||
        s.compare("OllamaCloud", Qt::CaseInsensitive) == 0 ||
        s.compare("Azure OpenAI", Qt::CaseInsensitive) == 0 ||
        s.compare("AzureOpenAI", Qt::CaseInsensitive) == 0 ||
        s.compare("OpenAICompat", Qt::CaseInsensitive) == 0 ||
        s.compare("OpenAI-compat", Qt::CaseInsensitive) == 0 ||
        s.compare("custom", Qt::CaseInsensitive) == 0)
        return OpenAICompat;
    return Ollama;
}

QString OllamaClient::backendToString(Backend b) {
    switch (b) {
    case LlamaCpp:     return "llama.cpp";
    case OpenAICompat: return "OpenAI-compat";
    case Ollama:
    default:           return "Ollama";
    }
}

OllamaClient::OllamaClient(QObject *parent) : QObject(parent) {
    m_nam = new QNetworkAccessManager(this);

    // Pick up backend + URL from user config. Defaults are the Ollama
    // localhost endpoint so existing installations keep working with
    // zero configuration.
    const auto &cfg = Config::instance();
    m_backend = backendFromString(cfg.aiBackend);
    m_baseUrl = cfg.aiBaseUrl.isEmpty()
        ? (m_backend == LlamaCpp     ? "http://localhost:8080"
          : m_backend == OpenAICompat ? "http://localhost:8080"
          :                             "http://localhost:11434")
        : cfg.aiBaseUrl;
}

// v0.1.98 — OpenAI-compat base normaliser. The AI panel stores cloud base
// URLs WITH a "/v1" suffix (https://openrouter.ai/api/v1, https://api.openai.com/v1,
// https://ollama.com/v1), but every OpenAI endpoint we build appends
// "/v1/<path>". Without stripping the existing "/v1" we'd request
// ".../api/v1/v1/models" → 404, surfaced as "OpenRouter API unreachable"
// (user-reported 2026-05-24). Strip a trailing "/v1" + slashes so the result
// is always single-/v1, whether or not the stored base already had it.
static QString openAiV1Base(QString base) {
    while (base.endsWith(QLatin1Char('/'))) base.chop(1);
    if (base.endsWith(QStringLiteral("/v1"))) base.chop(3);
    while (base.endsWith(QLatin1Char('/'))) base.chop(1);
    return base;
}

// ─── httpErrorMessage ──────────────────────────────────────────────────
// Turn an HTTP failure (status + raw body) into one human-readable line for
// the UI. A streaming chat request that fails auth (bad/expired key → 401
// "User not found"), runs out of credit (402) or gets rate-limited (429)
// returns a plain JSON error body, NOT an SSE "data:" frame — so the stream
// parser never sees it. We surface it from onFinishedOpenAI instead.
// (user-reported 2026-05-24: a bad OpenRouter key made Extract spin ~60 s
// with no feedback because neither finished() nor error() ever fired.)
static QString httpErrorMessage(int status, const QByteArray &body,
                                const QString &fallback) {
    QString providerMsg;
    QJsonParseError perr{};
    QJsonDocument doc = QJsonDocument::fromJson(body.trimmed(), &perr);
    if (perr.error == QJsonParseError::NoError && doc.isObject()) {
        const QJsonValue ev = doc.object().value("error");
        if (ev.isObject())      providerMsg = ev.toObject().value("message").toString();
        else if (ev.isString()) providerMsg = ev.toString();
        if (providerMsg.isEmpty())
            providerMsg = doc.object().value("message").toString();
    }

    QString head;
    switch (status) {
        case 401:
        case 403:
            head = QCoreApplication::translate("OllamaClient", "Authentication failed (HTTP %1) — your API key is "
                                  "invalid, expired, or lacks access to this model. "
                                  "Open the AI panel ⚙ and paste a valid key.").arg(status);
            break;
        case 402:
            head = QCoreApplication::translate("OllamaClient", "Payment required (HTTP 402) — your account is out of "
                                  "credits. Top up at your provider, or pick a free model.");
            break;
        case 404:
            head = QCoreApplication::translate("OllamaClient", "Not found (HTTP 404) — check the model name and backend "
                                  "URL in the AI panel.");
            break;
        case 429:
            head = QCoreApplication::translate("OllamaClient", "Rate limited (HTTP 429) — too many requests; wait a "
                                  "moment and try again.");
            break;
        default:
            if (status >= 500)
                head = QCoreApplication::translate("OllamaClient", "Provider server error (HTTP %1) — the AI service "
                                      "failed; try again shortly.").arg(status);
            else if (status > 0)
                head = QCoreApplication::translate("OllamaClient", "Request failed (HTTP %1).").arg(status);
            else
                head = fallback.isEmpty() ? QCoreApplication::translate("OllamaClient", "Request failed.") : fallback;
            break;
    }
    if (!providerMsg.isEmpty()) {
        // The server's own words, but not a whole page of them in the bubble.
        constexpr int kShownProviderChars = 2000;
        providerMsg = providerMsg.trimmed();
        if (providerMsg.size() > kShownProviderChars)
            providerMsg = providerMsg.left(kShownProviderChars) + QStringLiteral("…");
        head += QStringLiteral("  [%1]").arg(providerMsg);
    }
    return head;
}

// ─── Rejected-parameter retry (OpenAI-compat) ──────────────────────────
// Some OpenAI-compatible models refuse `max_tokens` (they want
// `max_completion_tokens`) or any non-default `temperature`, answering HTTP
// 400 with an error that names the parameter. We read that error rather
// than guessing from model names, re-send once per named parameter, and
// remember the fix per backend + URL + model for the rest of the session.
enum OpenAiParamFix : int { kUseMaxCompletionTokens = 1, kOmitTemperature = 2 };

static QHash<QString, int> &openAiParamFixes() {
    static QHash<QString, int> fixes;
    return fixes;
}

static QString openAiParamFixKey(int backend, const QString &baseUrl, const QString &model) {
    return QString::number(backend) + QLatin1Char('|') + baseUrl + QLatin1Char('|') + model;
}

// Which fix bits a 400 body asks for (0 = not an unsupported-parameter error).
static int rejectedParamFixes(const QByteArray &body) {
    QString param, code, msg;
    QJsonParseError perr{};
    const QJsonDocument doc = QJsonDocument::fromJson(body.trimmed(), &perr);
    if (perr.error == QJsonParseError::NoError && doc.isObject()) {
        const QJsonValue ev = doc.object().value(QStringLiteral("error"));
        if (ev.isObject()) {
            const QJsonObject eo = ev.toObject();
            param = eo.value(QStringLiteral("param")).toString();
            code  = eo.value(QStringLiteral("code")).toString();
            msg   = eo.value(QStringLiteral("message")).toString();
        } else if (ev.isString()) {
            msg = ev.toString();
        }
        if (msg.isEmpty()) msg = doc.object().value(QStringLiteral("message")).toString();
    } else {
        msg = QString::fromUtf8(body);
    }
    const QString lower = msg.toLower();
    const bool unsupported = code.contains(QLatin1String("unsupported"), Qt::CaseInsensitive)
        || lower.contains(QLatin1String("unsupported"))
        || lower.contains(QLatin1String("not supported"))
        || lower.contains(QLatin1String("does not support"));
    if (!unsupported) return 0;
    auto names = [&](const QString &p) {
        return param.isEmpty() ? lower.contains(p) : param == p;
    };
    int fixes = 0;
    if (names(QStringLiteral("max_tokens")))  fixes |= kUseMaxCompletionTokens;
    if (names(QStringLiteral("temperature"))) fixes |= kOmitTemperature;
    return fixes;
}

void OllamaClient::applyOpenAiParamFixes(QJsonObject &body) const {
    const int fixes = openAiParamFixes().value(
        openAiParamFixKey(int(m_backend), m_baseUrl, m_model), 0);
    if ((fixes & kUseMaxCompletionTokens) && body.contains(QStringLiteral("max_tokens"))) {
        body.insert(QStringLiteral("max_completion_tokens"), body.value(QStringLiteral("max_tokens")));
        body.remove(QStringLiteral("max_tokens"));
    }
    if (fixes & kOmitTemperature) body.remove(QStringLiteral("temperature"));
}

// Called from onFinishedOpenAI on HTTP 400. Returns true when it took over
// the outcome (re-sent the request, or emitted the error itself).
bool OllamaClient::retryWithoutRejectedParam() {
    if (!m_reply || !m_nam || m_openAiBody.isEmpty()) return false;
    int fixes = rejectedParamFixes(m_sseBuffer) & ~m_openAiParamRetries;
    if (!m_openAiBody.contains(QStringLiteral("max_tokens")))  fixes &= ~kUseMaxCompletionTokens;
    if (!m_openAiBody.contains(QStringLiteral("temperature"))) fixes &= ~kOmitTemperature;
    if (!fixes) return false;

    openAiParamFixes()[openAiParamFixKey(int(m_backend), m_baseUrl, m_model)] |= fixes;
    m_openAiParamRetries |= fixes;
    applyOpenAiParamFixes(m_openAiBody);

    m_sseBuffer.clear();
    m_sseEvent.clear();
    m_sseNest = JsonNesting();
    m_reply->deleteLater();
    m_reply = m_nam->post(m_openAiRequest, QJsonDocument(m_openAiBody).toJson());
    if (!m_reply) {
        m_done = true;
        emit error(tr("Failed to re-send OpenAI-compat request"));
        return true;
    }
    connect(m_reply, &QNetworkReply::readyRead, this, &OllamaClient::onReadyReadOpenAI);
    connect(m_reply, &QNetworkReply::finished,  this, &OllamaClient::onFinishedOpenAI);
    return true;
}

// ─── isAvailable ───────────────────────────────────────────────────────
// Synchronous probe, 3 s timeout. Endpoint varies by backend.
bool OllamaClient::isAvailable() {
    if (!m_nam) return false;  // hardening: guard NAM (defensive even though ctor always sets it)
    QUrl url = (m_backend == Ollama)
                   ? QUrl(m_baseUrl + "/api/tags")
                   : QUrl(openAiV1Base(m_baseUrl) + "/v1/models");
    if (!url.isValid()) return false;  // hardening: malformed base URL guard
    if (!NOTEPATRA_NO_CLOUD_OK(url)) return false;  // cloud-free probe refusal — silent (sync caller)
    QNetworkRequest req(url);
    req.setTransferTimeout(3000);  // hardening: explicit transfer timeout (matches sync 3 s budget)
    auto *reply = m_nam->get(req);
    if (!reply) return false;  // hardening: NAM may return null on extreme OOM

    QEventLoop loop;
    QTimer timer;
    timer.setSingleShot(true);
    QObject::connect(&timer, &QTimer::timeout, &loop, &QEventLoop::quit);
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    timer.start(3000);
    loop.exec();

    bool ok = reply->isFinished() && reply->error() == QNetworkReply::NoError;
    reply->deleteLater();
    return ok;
}

// ─── listModels ────────────────────────────────────────────────────────
// Ollama: GET /api/tags → {"models": [{"name": "..."}, ...]}
// OpenAI-compat: GET /v1/models → {"data": [{"id": "..."}, ...]}
// ─── Context window ─────────────────────────────────────────────────────
// See src/ai_context_budget.h. Local Ollama: min(trained length, the user's
// Context limit or today's default; a larger Modelfile num_ctx counts when no
// limit is set); unknown until /api/show answers. Other backends: the
// reported window, or 0 = unknown, in which case nothing is trimmed.
int OllamaClient::contextWindow() const {
    const AiContextBudget::ReportedWindow reported = reportedWindow(m_model);
    if (m_backend == Ollama)
        return AiContextBudget::ollamaWindow(reported, Config::instance().aiContextCap,
                                             AiContextBudget::kOllamaChatDefault);
    return AiContextBudget::remoteWindow(reported);
}

// Raising the Context limit can only help when the model's trained length is
// known and larger than the window used now (unknown: the window stays at
// the default whatever the limit says).
bool OllamaClient::windowLimitedBySettings() const {
    if (m_backend != Ollama) return false;
    const AiContextBudget::ReportedWindow reported = reportedWindow(m_model);
    return reported.trained > 0 && reported.trained > contextWindow();
}

// Which limit sets `window`, as one sentence: the user's own Context limit,
// the app's default (a local model whose trained length is larger, or not
// known yet), or the model's own window.
QString OllamaClient::windowDescription(int window) const {
    const AiContextBudget::ReportedWindow reported = reportedWindow(m_model);
    const int cap = Config::instance().aiContextCap;
    if (m_backend == Ollama) {
        if (cap > 0 && window == qBound(AiContextBudget::kMinWindow, cap, AiContextBudget::kMaxWindow)
            && (reported.trained <= 0 || reported.trained > window))
            return tr("The window is your Context limit of %1 tokens.").arg(window);
        if (reported.trained <= 0 || reported.trained > window)
            return tr("The window is the app's default of %1 tokens for local models.").arg(window);
    }
    return tr("The window is the model's own, %1 tokens.").arg(window);
}

// How the window could be made larger: remedies for a refusal, one sentence
// each.
QStringList OllamaClient::windowRemedy() const {
    QStringList out;
    if (windowLimitedBySettings())
        out << tr("Raise the Context limit in AI Settings: the model is trained on %1 tokens.")
                   .arg(reportedWindow(m_model).trained);
    out << tr("Pick a model with a larger context window.");
    return out;
}

QString OllamaClient::normalisedBaseUrl(const QString &url) {
    QUrl u(url.trimmed());
    if (!u.isValid() || u.host().isEmpty()) {
        QString t = url.trimmed();
        while (t.endsWith(QLatin1Char('/'))) t.chop(1);
        return t.toLower();
    }
    QString host = u.host().toLower();
    if (host == QLatin1String("127.0.0.1") || host == QLatin1String("::1")
        || host == QLatin1String("[::1]"))
        host = QStringLiteral("localhost");
    QString path = u.path();
    while (path.endsWith(QLatin1Char('/'))) path.chop(1);
    const QString scheme = u.scheme().toLower();
    const int port = u.port(scheme == QLatin1String("https") ? 443 : 80);
    return scheme + QStringLiteral("://") + host + QLatin1Char(':') + QString::number(port) + path;
}

int OllamaClient::toolResultTokenCap() const {
    return AiContextBudget::toolResultTokenCap(contextWindow());
}

int OllamaClient::readFileTokenCap() const {
    return AiContextBudget::readFileTokenCap(contextWindow());
}

// Are tool definitions in the request body? Ollama: only when offered.
// OpenAI-compatible: also in the final round (tool_choice "none").
bool OllamaClient::toolsInBody(bool offerTools) const {
    if (m_lastTools.isEmpty()) return false;
    return m_backend == Ollama ? offerTools : true;
}

QString OllamaClient::backendTag() const {
    switch (m_backend) {
        case Ollama:   return QStringLiteral("ollama");
        case LlamaCpp: return QStringLiteral("llama.cpp");
        case OpenAICompat:
            if (m_baseUrl.contains("openai.azure.com", Qt::CaseInsensitive))   return QStringLiteral("azure-openai");
            if (m_baseUrl.contains("api.openai.com", Qt::CaseInsensitive))     return QStringLiteral("openai");
            if (m_baseUrl.contains("ollama.com", Qt::CaseInsensitive))         return QStringLiteral("ollama-cloud");
            if (m_baseUrl.contains("openrouter.ai", Qt::CaseInsensitive))      return QStringLiteral("openrouter");
            return QStringLiteral("openai-compat");
    }
    return QStringLiteral("openai-compat");
}

// Before every chat request: estimate the prompt and, when it is over the
// window minus the reply room and the tool definitions, trim it
// (AiContextBudget::planRequest, which says what is kept and why). The tool
// definitions count whenever they are in the body; every estimate is
// multiplied by what this server reported for earlier requests of the model
// (estimateFactor).
//
// In the middle of a turn, when a tool round cannot leave its reply the
// room (mayForceFinal), it becomes the final, tool-less round (offerTools is
// set to false, a note asks for the answer, forcedFinalRound() is emitted).
// It refuses on the first request of a turn when the system prompt, the
// tool definitions and the user's message alone cannot fit with the reply's
// room, and mid-turn only when not even the final round fits (the learned
// factor rose during the turn).
//
// Returns the window (num_ctx) to send, 0 when the window is unknown
// (nothing trimmed), or -1 when refused: then error() has been emitted and
// the caller must not send. Sets m_replyTokens.
int OllamaClient::fitConversation(bool &offerTools, int insertionCuts, bool mayForceFinal) {
    using namespace AiContextBudget;
    const int window = contextWindow();
    m_sentNumCtx = window;
    m_lastElided = 0;
    m_replyTokens = kMaxReply;
    m_lastEstimate = 0;
    m_messages = wireShapedMessages(m_messages, m_backend != Ollama);
    if (window <= 0) return 0;  // unknown: no caps, no cuts, no trimming

    const int defsOffered = toolsInBody(true) ? estimateJsonTokens(m_lastTools) : 0;
    const int defsFinal = toolsInBody(false) ? estimateJsonTokens(m_lastTools) : 0;
    const QString key = capsKey(m_model);
    const double factor = m_estimateFactors.value(key, 1.0);
    const RequestPlan p = planRequest(m_messages, m_currentUserIndex, window, defsOffered, defsFinal,
                                      offerTools, mayForceFinal, factor);
    if (p.refused) {
        const int userTokens = (m_currentUserIndex >= 0 && m_currentUserIndex < m_messages.size())
            ? messageTokens(m_messages.at(m_currentUserIndex).toObject()) : 0;
        // Whole sentences only (translators reorder words within them).
        QStringList remedies;
        if (p.toolTokens > 0)
            remedies << tr("Switch to Chat mode (not Coding or Data), which sends no tool definitions.");
        if (userTokens > window / 4)
            remedies << tr("Send less with your message: a shorter question, or a smaller selection or "
                           "file.");
        remedies << windowRemedy();
        // The estimate was raised by what the server counted for earlier
        // requests, which may have carried other text. A factor that rounds
        // to 1 is not worth a remedy.
        if (factor >= 1.05)
            remedies << tr("Press Refresh next to the model list to start again from the plain "
                           "estimate: it was multiplied by %1 after the server counted an earlier "
                           "request higher.").arg(factor, 0, 'f', 2);
        const int need = int(std::ceil(factor * (p.essentials + p.toolTokens)));
        // Mid-turn (the server counted more than estimated): say so, and
        // that the turn ends here.
        QString what;
        if (mayForceFinal)
            what = p.toolTokens > 0
                ? tr("This turn was stopped before its next request: the server counts this model's "
                     "prompts higher than estimated, and now the system prompt, the tool "
                     "definitions, your message and this turn's steps, shortened as far as they go, "
                     "need about %1 tokens, more than the window leaves after room for the reply.")
                : tr("This turn was stopped before its next request: the server counts this model's "
                     "prompts higher than estimated, and now the system prompt, your message and "
                     "this turn's steps, shortened as far as they go, need about %1 tokens, more "
                     "than the window leaves after room for the reply.");
        else
            what = p.toolTokens > 0
                ? tr("This request was not sent: the system prompt, the tool definitions and your "
                     "message need about %1 tokens, more than the window leaves after room for the "
                     "reply.")
                : tr("This request was not sent: the system prompt and your message need about %1 "
                     "tokens, more than the window leaves after room for the reply.");
        m_done = true;
        m_refusedUnsent = !mayForceFinal;  // nothing of this turn reached the server
        emit error(QStringList{what.arg(need), windowDescription(window),
                               tr("To fix it, do one of these:")}
                       .join(QLatin1Char(' '))
                   + QLatin1Char('\n') + remedies.join(QLatin1Char('\n')));
        return -1;
    }
    offerTools = p.offerTools;
    const FitReport &r = p.report;
    m_lastElided = r.elided;
    const int shrunk = r.shrunk + insertionCuts;
    if (r.elided > 0 || r.dropped > 0 || shrunk > 0 || r.collapsed > 0 || r.notShown > 0
        || r.argsOmitted > 0)
        emit contextTrimmed(r.elided, r.dropped, shrunk, r.collapsed, r.notShown, r.argsOmitted,
                            r.elidedCalls);
    if (p.forced) emit forcedFinalRound();
    m_replyTokens = p.replyTokens;
    // An image's real cost depends on the model and the picture, not on the
    // text estimate: a request carrying one teaches the factor nothing.
    m_lastEstimate = hasImages(m_messages) ? 0 : r.after + p.toolTokens;
    m_lastEstimateKey = key;
    m_lastEstimateWindow = window;
    return window;
}

// A response reported the real prompt size of the request in flight: the
// model's correction factor rises to it when it is higher than estimated
// (AiContextBudget::nextEstimateFactor; a lower count teaches nothing).
void OllamaClient::noteReportedPromptTokens(int reported) {
    if (m_lastEstimateKey.isEmpty() || m_lastEstimate <= 0) return;
    const double before = m_estimateFactors.value(m_lastEstimateKey, 1.0);
    const double after = AiContextBudget::nextEstimateFactor(before, m_lastEstimate, reported,
                                                             m_lastEstimateWindow);
    if (after <= 1.0) m_estimateFactors.remove(m_lastEstimateKey);
    else m_estimateFactors.insert(m_lastEstimateKey, after);
    m_lastEstimate = 0;
}

void OllamaClient::forgetEstimateFactors() {
    const QString base = windowKey(QString());
    for (auto it = m_estimateFactors.begin(); it != m_estimateFactors.end();) {
        if (it.key().startsWith(base)) it = m_estimateFactors.erase(it);
        else ++it;
    }
}

void OllamaClient::listModels() {
    if (!m_nam) {  // hardening: guard NAM
        emit modelsError(tr("Network manager unavailable"));
        return;
    }
    QUrl url;
    if (m_backend == Ollama) {
        url = QUrl(m_baseUrl + "/api/tags");
    } else if (isAzureBackend()) {
        url = azureUrl("models");
    } else {
        url = QUrl(openAiV1Base(m_baseUrl) + "/v1/models");
    }
    if (!url.isValid()) {  // hardening: bad base-url short-circuits with explicit error
        emit modelsError(tr("Invalid backend URL: %1").arg(m_baseUrl));
        return;
    }
    if (!NOTEPATRA_NO_CLOUD_OK(url)) {  // v0.1.72 cloud-free refusal
        emit modelsError(tr("Cloud-free build refused %1 — pick a "
                                        "local backend (Ollama / llama.cpp).")
                             .arg(url.host()));
        return;
    }
    QNetworkRequest req(url);
    req.setTransferTimeout(5000);  // hardening: 5 s probe budget for /api/tags + /v1/models
    // v0.1.55 — Send the saved API key on /v1/models too. OpenRouter's public
    // catalog endpoint accepts unauth GETs, but OpenAI's does not — and we
    // also rely on this call to surface 401/403 when validating a freshly
    // pasted key from the AI panel's "Save" button.
    if (m_backend != Ollama) {
        const QString apiKey = Config::instance().aiKeyForBackend(Config::instance().aiBackend);
        setOpenAiAuth(req, apiKey);
    }
    auto *reply = m_nam->get(req);
    if (!reply) {  // hardening: NAM->get can theoretically return null
        emit modelsError(tr("Failed to start network request"));
        return;
    }
    // The transfer timeout alone has left a refused localhost probe open
    // indefinitely on macOS, and the model list "detecting" with it.
    QTimer::singleShot(5500, reply, [reply]() {
        if (!reply->isFinished()) reply->abort();
    });

    const QString windowKeyBase = windowKey(QString());
    connect(reply, &QNetworkReply::finished, this, [this, reply, windowKeyBase]() {
        if (reply->error() != QNetworkReply::NoError) {
            QString msg = reply->errorString();
            if (reply->error() == QNetworkReply::OperationCanceledError ||
                msg.contains("refused", Qt::CaseInsensitive) ||
                msg.contains("unreachable", Qt::CaseInsensitive) ||
                msg.contains("timed out", Qt::CaseInsensitive) ||  // hardening: timeout hint
                msg.contains("timeout", Qt::CaseInsensitive)) {
                if (m_backend == Ollama)
                    msg = tr("Ollama not running. Start it: ollama serve");
                else if (m_backend == LlamaCpp)
                    msg = tr("llama-server not running on %1"
                             ". Start it: llama-server -m <model.gguf> --port 8080").arg(m_baseUrl);
                else
                    msg = tr("No local-AI server reachable at %1").arg(m_baseUrl);
            }
            emit modelsError(msg);
            reply->deleteLater();  // hardening: ensure deleteLater on every error path
            return;
        }

        const QByteArray rawBody = reply->readAll();
        QJsonParseError perr{};  // hardening: capture parse error explicitly
        QJsonDocument doc = QJsonDocument::fromJson(rawBody, &perr);
        if (perr.error != QJsonParseError::NoError) {  // hardening: surface malformed-JSON to UI
            emit modelsError(tr("Backend returned malformed JSON: %1").arg(perr.errorString()));
            reply->deleteLater();
            return;
        }
        QStringList models;
        if (doc.isObject()) {
            const QJsonObject root = doc.object();
            if (m_backend == Ollama) {
                const QJsonValue mv = root.value("models");
                if (mv.isArray()) {  // hardening: verify "models" really is array
                    for (const QJsonValue &v : mv.toArray()) {
                        if (!v.isObject()) continue;  // hardening: tolerate non-object entries
                        QString name = v.toObject().value("name").toString();
                        if (!name.isEmpty()) models << name;
                        // A model pulled or rebuilt under the same name has a new
                        // digest / modification time: forget what it reported.
                        const QString stamp = v.toObject().value("digest").toString() + QLatin1Char('|')
                                              + v.toObject().value("modified_at").toString();
                        if (name.isEmpty() || stamp == QLatin1String("|")) continue;
                        const QString key = windowKeyBase + name;
                        const auto old = m_modelStamps.constFind(key);
                        const bool changed = old != m_modelStamps.constEnd() && old.value() != stamp;
                        m_modelStamps.insert(key, stamp);
                        if (changed) {
                            m_reportedWindows.remove(key);
                            m_estimateFactors.remove(key);
                            emit modelChangedOnServer(name, key);
                        }
                    }
                }
            } else {
                // OpenAI-compat /v1/models format: {"data": [{"id": "..."}, ...]}
                const QJsonValue dv = root.value("data");
                const QJsonArray dataArr = dv.isArray() ? dv.toArray() : QJsonArray();  // hardening: type-check
                // A list carries no digest to tell a model replaced under the
                // same name: the learned factors are forgotten only when the
                // user refreshes the list (forgetEstimateFactors).
                for (const QJsonValue &v : dataArr) {
                    if (!v.isObject()) continue;  // hardening: skip malformed entries
                    QString id = v.toObject().value("id").toString();
                    if (!id.isEmpty()) models << id;
                    AiContextBudget::ReportedWindow w;
                    w.trained = AiContextBudget::contextWindowFromOpenAiModel(v.toObject());
                    if (!id.isEmpty() && w.known()) m_reportedWindows.insert(windowKeyBase + id, w);
                }
                // llama-server --models-path sometimes returns just one
                // entry (the loaded GGUF's basename). Expose it even if
                // the list would otherwise be empty.
                if (models.isEmpty() && root.contains("object"))
                    models << "(default-loaded-model)";

                // v0.1.54 — also emit the raw array so aipanel can show
                // pricing / provider grouping for OpenRouter et al.
                if (!dataArr.isEmpty()) emit modelsListedRich(dataArr);
            }
        }
        models.sort(Qt::CaseInsensitive);
        emit modelsListed(models);
        reply->deleteLater();
    });
}

// ─── showModel — capabilities probe for local Ollama models ───────────
// POSTs {"name": "<model>"} to /api/show. The response object includes:
//   - "capabilities": ["completion", "tools", "thinking", "vision", ...]
//   - "modelfile", "parameters", "template", "details", "model_info"
// We only care about capabilities here; everything else is ignored.
//
// This is the load-bearing replacement for the hardcoded allowlist in
// AiTools::modelLikelySupportsTools — Ollama's own answer to "does
// this model support function calling?" beats any substring guess.
void OllamaClient::showModel(const QString &name) {
    // Keyed by where the request goes, not where the client points later.
    const QString key = windowKey(name);
    if (m_backend != Ollama) {
        // /api/show is Ollama-native; OpenAI-compat servers don't have it.
        emit modelCapabilitiesError(name, "not an Ollama backend", key);
        return;
    }
    if (name.isEmpty()) {
        emit modelCapabilitiesError(name, "empty model name", key);
        return;
    }
    if (!m_nam) {  // hardening: guard NAM
        emit modelCapabilitiesError(name, "Network manager unavailable", key);
        return;
    }
    QUrl url(m_baseUrl + "/api/show");
    if (!url.isValid()) {  // hardening: bad base-url
        emit modelCapabilitiesError(name, "Invalid backend URL: " + m_baseUrl, key);
        return;
    }
    if (!NOTEPATRA_NO_CLOUD_OK(url)) {  // v0.1.72 cloud-free refusal
        emit modelCapabilitiesError(name, QStringLiteral("Cloud-free build refused %1").arg(url.host()), key);
        return;
    }
    // Asked already and not answered yet: that answer serves this ask too.
    if (m_showsInFlight.contains(key)) return;
    QNetworkRequest req(url);
    req.setTransferTimeout(5000);  // hardening: 5 s budget for capabilities probe
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    QJsonObject body;
    body["name"] = name;
    auto *reply = m_nam->post(req, QJsonDocument(body).toJson());
    if (!reply) {  // hardening: NAM->post can theoretically return null
        emit modelCapabilitiesError(name, "Failed to start /api/show request", key);
        return;
    }
    m_showsInFlight.insert(key);

    connect(reply, &QNetworkReply::finished, this, [this, reply, name, key]() {
        m_showsInFlight.remove(key);
        if (reply->error() != QNetworkReply::NoError) {
            emit modelCapabilitiesError(name, reply->errorString(), key);
            reply->deleteLater();
            return;
        }
        const QByteArray rawBody = reply->readAll();
        QJsonParseError perr{};  // hardening: explicit parse-error capture
        const QJsonDocument doc = QJsonDocument::fromJson(rawBody, &perr);
        reply->deleteLater();
        if (perr.error != QJsonParseError::NoError || !doc.isObject()) {
            emit modelCapabilitiesError(name, "non-JSON response", key);
            return;
        }
        const AiContextBudget::ReportedWindow w =
            AiContextBudget::windowFromOllamaShow(doc.object());
        if (w.known()) m_reportedWindows.insert(key, w);
        else m_reportedWindows.remove(key);
        // The learned estimate factor stays: it measures the tokenizer of this
        // model, which a fresh answer does not change (a new digest in the
        // model list resets it). Asked again after a cut prompt, dropping it
        // would cut the next prompt the same way.
        QStringList caps;
        const QJsonValue cv = doc.object().value("capabilities");
        if (cv.isArray()) {  // hardening: verify capabilities really is array
            for (const QJsonValue &v : cv.toArray()) {
                const QString s = v.toString().trimmed().toLower();
                if (!s.isEmpty()) caps << s;
            }
        }
        emit modelCapabilitiesLoaded(name, caps, key);
    });
}

// ─── generate ──────────────────────────────────────────────────────────
void OllamaClient::generate(const QString &prompt, const QString &systemPrompt,
                            bool enableThinking,
                            const QStringList &imagesBase64,
                            const QJsonArray &tools,
                            const QJsonArray &priorMessages) {
    if (!m_nam) {  // hardening: guard NAM (defensive — ctor always sets it)
        emit error(tr("Network manager unavailable"));
        return;
    }
    cancel();
    ++m_requestSeq;
    m_fullResponse.clear();
    m_sseBuffer.clear();
    m_sseEvent.clear();
    m_sseNest = JsonNesting();
    m_sawFrame = false;
    m_done = false;
    m_refusedUnsent = false;
    m_promptTokens = -1;
    m_evalTokens = -1;
    m_startMs = QDateTime::currentMSecsSinceEpoch();
    m_pendingToolCalls.clear();
    m_toolCallsThisRequest = 0;
    m_messages = QJsonArray();
    m_lastSystemPrompt = systemPrompt;
    m_lastTools = tools;
    m_toolCallSeq = 0;

    // v0.1.71 — AI interaction log. Record the outgoing user turn before
    // the request leaves. Recorder is a no-op when the user has opted out
    // (Config::aiInteractionLogging == false). Backend tag is one of
    // "ollama" / "ollama-cloud" / "llama.cpp" / "openrouter" / "openai" /
    // "azure-openai" — mirrors the backend dropdown labels. The model
    // field is whatever the active OllamaClient is configured with.
    {
        QString backendTag;
        switch (m_backend) {
            case Ollama:           backendTag = QStringLiteral("ollama"); break;
            case LlamaCpp:         backendTag = QStringLiteral("llama.cpp"); break;
            case OpenAICompat:
                if (m_baseUrl.contains("openai.azure.com", Qt::CaseInsensitive))     backendTag = QStringLiteral("azure-openai");
                else if (m_baseUrl.contains("api.openai.com", Qt::CaseInsensitive))  backendTag = QStringLiteral("openai");
                else if (m_baseUrl.contains("ollama.com", Qt::CaseInsensitive))      backendTag = QStringLiteral("ollama-cloud");
                else if (m_baseUrl.contains("openrouter.ai", Qt::CaseInsensitive))   backendTag = QStringLiteral("openrouter");
                else                                                                 backendTag = QStringLiteral("openai-compat");
                break;
        }
        AiInteractionLog::recordUser(backendTag, m_model, m_mode, prompt);
        if (!systemPrompt.isEmpty()) {
            AiInteractionLog::Event sys;
            sys.backend = backendTag;
            sys.model   = m_model;
            sys.mode    = m_mode;
            sys.role    = AiInteractionLog::Role::System;
            sys.content = systemPrompt;
            AiInteractionLog::record(sys);
        }
    }

    const bool hasTools = !tools.isEmpty();

    // v0.1.70 — switch to /api/chat for ANY request that carries multi-turn
    // history, even if no tools are requested. The legacy /api/generate
    // endpoint takes a single prompt + system and CANNOT replay prior
    // conversation turns, so plain-chat mode on Ollama used to "forget"
    // every previous message. Force /api/chat whenever priorMessages
    // is non-empty so the conversation actually flows.
    const bool useChatEndpoint = hasTools || !priorMessages.isEmpty();

    if (m_backend == Ollama) {
        // ─── Ollama: /api/generate (legacy, no tools, no history) or /api/chat ──
        if (useChatEndpoint) {
            // Build the full conversation: [system] + priorMessages + currentUser.
            // Tool-result rounds (if any) get appended later via
            // continueWithToolResults().
            if (!systemPrompt.isEmpty()) {
                QJsonObject sys;
                sys["role"] = "system";
                sys["content"] = enableThinking ? systemPrompt
                                                : systemPrompt + "\n/no_think";
                m_messages.append(sys);
            }
            // v0.1.70 — splice the prior turns in before the new user message.
            // AIPanel passes {role, content} objects; we copy them through
            // unchanged so the model sees the full thread.
            for (const QJsonValue &v : priorMessages) {
                if (v.isObject()) m_messages.append(v);
            }
            QJsonObject user;
            user["role"] = "user";
            user["content"] = prompt;
            if (!imagesBase64.isEmpty()) {
                QJsonArray imgs;
                for (const QString &b64 : imagesBase64) imgs.append(b64);
                user["images"] = imgs;
            }
            m_messages.append(user);
            m_currentUserIndex = m_messages.size() - 1;
            bool offer = hasTools;
            const int numCtx = fitConversation(offer, 0, /*mayForceFinal=*/false);
            if (numCtx < 0) return;  // cannot fit: the user was told

            QJsonObject body;
            body["model"] = m_model;
            body["messages"] = m_messages;
            body["stream"] = true;
            // v0.1.70 — only include tools field when we actually have
            // tools. /api/chat allows tools=[] but some models choke on
            // it; omit when empty for safety.
            if (hasTools) body["tools"] = tools;
            body["think"] = enableThinking;

            QJsonObject options;
            // v0.1.35 — pin temperature low for tool-bearing requests.
            // Per Ollama / multi-editor research: high temperature
            // produces malformed JSON in tool arguments even on
            // tool-trained models. 0.1 is the documented sweet spot.
            options["temperature"]    = 0.1;
            options["num_predict"]    = m_replyTokens;  // what the window leaves
            options["num_ctx"]        = numCtx;  // backend-reported window, user-capped
            options["repeat_penalty"] = 1.05;
            body["options"] = options;
            body["keep_alive"] = "5m";

            QUrl url(m_baseUrl + "/api/chat");
            if (!url.isValid()) {  // hardening: invalid base-url short-circuit
                emit error(tr("Invalid backend URL: %1").arg(m_baseUrl));
                return;
            }
            NOTEPATRA_NO_CLOUD_GATE(url);   // v0.1.72 cloud-free refusal
            QNetworkRequest req(url);
            req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
            req.setTransferTimeout(120000);  // hardening: 120 s chat-stream connect/transfer ceiling
            m_reply = m_nam->post(req, QJsonDocument(body).toJson());
            if (!m_reply) {  // hardening: guard against null reply
                emit error(tr("Failed to start chat request"));
                return;
            }

            connect(m_reply, &QNetworkReply::readyRead, this, &OllamaClient::onReadyReadOllama);
            connect(m_reply, &QNetworkReply::finished,  this, &OllamaClient::onFinishedOllama);
        } else {
        // ─── Ollama native /api/generate (legacy completions endpoint) ─
        QJsonObject body;
        body["model"] = m_model;
        body["prompt"] = prompt;
        body["stream"] = true;
        // Qwen3 / DeepSeek-R1 thinking-model toggle
        body["think"] = enableThinking;
        if (!systemPrompt.isEmpty()) {
            body["system"] = enableThinking ? systemPrompt
                                            : systemPrompt + "\n/no_think";
        } else if (!enableThinking) {
            body["system"] = "/no_think";
        }

        if (!imagesBase64.isEmpty()) {
            QJsonArray imgs;
            for (const QString &b64 : imagesBase64) imgs.append(b64);
            body["images"] = imgs;
        }

        // The same essentials check as /api/chat, against the same window
        // (num_ctx below). A single prompt has no
        // history to trim: one that cannot fit is not sent, with the reason.
        // Only when the model's window is known: a client that never asked
        // the server (AI Fix, inline edit, the SQL formatter, Noter) sends as
        // before, and the server fits the prompt.
        m_replyTokens = AiContextBudget::kMaxReply;
        m_lastEstimate = 0;  // nothing estimated: a reported count teaches nothing
        if (reportedWindow(m_model).trained > 0) {
            QJsonObject sys{{"role", "system"}, {"content", body.value("system").toString()}};
            QJsonObject user{{"role", "user"}, {"content", prompt}};
            if (body.contains("images")) user["images"] = body.value("images");
            m_messages = QJsonArray{sys, user};
            m_currentUserIndex = 1;
            bool offer = false;
            if (fitConversation(offer, 0, /*mayForceFinal=*/false) < 0)
                return;  // the user was told
            m_messages = QJsonArray();
            m_currentUserIndex = -1;
        }
        QJsonObject options;
        options["temperature"]    = 0.3;
        m_sentNumCtx = contextWindow();
        options["num_predict"]    = m_replyTokens;
        options["num_ctx"]        = m_sentNumCtx;
        options["repeat_penalty"] = 1.1;
        body["options"] = options;
        body["keep_alive"] = "5m";

        QUrl url(m_baseUrl + "/api/generate");
        if (!url.isValid()) {  // hardening: invalid base-url short-circuit
            emit error(tr("Invalid backend URL: %1").arg(m_baseUrl));
            return;
        }
        NOTEPATRA_NO_CLOUD_GATE(url);   // v0.1.72 cloud-free refusal
        QNetworkRequest req(url);
        req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
        req.setTransferTimeout(120000);  // hardening: 120 s generate-stream connect/transfer ceiling
        m_reply = m_nam->post(req, QJsonDocument(body).toJson());
        if (!m_reply) {  // hardening: guard against null reply
            emit error(tr("Failed to start generate request"));
            return;
        }

        connect(m_reply, &QNetworkReply::readyRead, this, &OllamaClient::onReadyReadOllama);
        connect(m_reply, &QNetworkReply::finished,  this, &OllamaClient::onFinishedOllama);
        }  // end !hasTools (Ollama branch)
    } else {
        // ─── OpenAI-compatible /v1/chat/completions ────────────────────
        // Works for llama.cpp's llama-server, LM Studio, Jan, vLLM, etc.
        // No thinking-block field (OpenAI spec doesn't define one);
        // thinking suppression still goes through the system prompt.
        QJsonArray messages;
        if (!systemPrompt.isEmpty()) {
            QJsonObject sys;
            sys["role"] = "system";
            sys["content"] = enableThinking ? systemPrompt
                                            : systemPrompt + "\n/no_think";
            messages.append(sys);
        } else if (!enableThinking) {
            QJsonObject sys;
            sys["role"] = "system";
            sys["content"] = "/no_think";
            messages.append(sys);
        }

        // v0.1.70 — thread conversation history into OpenAI-compat requests
        // too. /v1/chat/completions natively supports a multi-message
        // array (any cloud provider that speaks OpenAI does), so we splice
        // the prior turns in before the current user message.
        for (const QJsonValue &v : priorMessages) {
            if (v.isObject()) messages.append(v);
        }

        QJsonObject user;
        user["role"] = "user";
        // Vision attachments use the OpenAI "content is array" shape:
        //   [{type:"text", text:"..."}, {type:"image_url", image_url:{url:"data:...;base64,..."}}]
        if (imagesBase64.isEmpty()) {
            user["content"] = prompt;
        } else {
            QJsonArray parts;
            QJsonObject textPart;
            textPart["type"] = "text";
            textPart["text"] = prompt;
            parts.append(textPart);
            for (const QString &b64 : imagesBase64) {
                QJsonObject img;
                img["type"] = "image_url";
                QJsonObject ref;
                ref["url"] = "data:image/jpeg;base64," + b64;
                img["image_url"] = ref;
                parts.append(img);
            }
            user["content"] = parts;
        }
        messages.append(user);

        // Persist messages for the agent loop's continueWithToolResults.
        m_messages = messages;
        m_currentUserIndex = m_messages.size() - 1;
        bool offer = hasTools;
        if (fitConversation(offer, 0, /*mayForceFinal=*/false) < 0) return;  // the user was told

        QJsonObject body;
        body["model"] = m_model;
        body["messages"] = m_messages;
        body["stream"] = true;
        body["temperature"] = hasTools ? 0.1 : 0.3;
        body["max_tokens"]  = m_replyTokens;  // what the window leaves (2048 when unknown)
        applyOpenAiParamFixes(body);
        if (hasTools) {
            body["tools"] = tools;
            body["tool_choice"] = "auto";
        }

        // v0.1.55 — OpenRouter unified reasoning parameter. OpenRouter
        // normalises every provider's reasoning knob (Anthropic extended-
        // thinking max_tokens, OpenAI reasoning_effort, Gemini
        // thinkingBudget) into one `reasoning` field. We only send it on
        // OpenRouter; for other backends the /no_think system-prompt
        // suffix above remains the universal toggle.
        const QString backend = Config::instance().aiBackend;
        if (backend.compare("OpenRouter", Qt::CaseInsensitive) == 0) {
            QJsonObject reasoning;
            if (enableThinking) {
                reasoning["effort"] = "medium";       // OpenAI o-series
                reasoning["max_tokens"] = 4000;       // Anthropic / Gemini
            } else {
                reasoning["exclude"] = true;          // suppress on all
            }
            body["reasoning"] = reasoning;
        }

        QUrl url = isAzureBackend()
                     ? azureUrl("chat/completions")
                     : QUrl(openAiV1Base(m_baseUrl) + "/v1/chat/completions");
        if (!url.isValid()) {  // hardening: invalid url short-circuit
            emit error(tr("Invalid backend URL: %1").arg(url.toString()));
            return;
        }
        NOTEPATRA_NO_CLOUD_GATE(url);   // v0.1.72 cloud-free refusal
        QNetworkRequest req(url);
        req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
        req.setTransferTimeout(120000);  // hardening: 120 s OpenAI-compat stream ceiling
        // llama-server ignores Authorization; LM Studio / OpenAI expect
        // Bearer; Azure expects api-key header. setOpenAiAuth normalises.
        setOpenAiAuth(req, Config::instance().aiKeyForBackend(Config::instance().aiBackend));
        m_openAiRequest = req;
        m_openAiBody = body;
        m_openAiParamRetries = 0;
        m_reply = m_nam->post(req, QJsonDocument(body).toJson());
        if (!m_reply) {  // hardening: guard against null reply
            emit error(tr("Failed to start OpenAI-compat request"));
            return;
        }

        connect(m_reply, &QNetworkReply::readyRead, this, &OllamaClient::onReadyReadOpenAI);
        connect(m_reply, &QNetworkReply::finished,  this, &OllamaClient::onFinishedOpenAI);
    }

    if (!m_reply) return;  // hardening: skip wiring if every branch failed to allocate
    // Last-resort backstop. The onFinished* handlers (connected first, so
    // they run first) now check m_reply->error() themselves, null m_reply
    // and set m_done before this lambda runs — so it only ever fires if a
    // future finished-handler forgets the error short-circuit. m_done is
    // set before emitting to keep the single-outcome contract.
    connect(m_reply, &QNetworkReply::finished, this, [this, r = QPointer<QNetworkReply>(m_reply)]() {
        if (r && r == m_reply && m_reply->error() != QNetworkReply::NoError && !m_done) {
            m_done = true;
            emit error(friendlyTransportMessage(m_reply));
        }
    });
}

// ═══════════════════════════════════════════════════════════════════════
// continueWithToolResults — agent-loop continuation
//
// AIPanel calls this after executing the tool calls from a previous
// stream. We append the assistant's tool-call message + each tool
// result to m_messages, then re-POST to the chat endpoint with the
// FULL conversation history so the model can pick up where it left
// off. Tools array is forwarded so the model can call further tools.
// ═══════════════════════════════════════════════════════════════════════
void OllamaClient::continueWithToolResults(const QJsonArray &toolResults,
                                           const QString &systemPrompt,
                                           const QJsonArray &tools,
                                           const QString &systemNote,
                                           bool offerTools) {
    if (!m_nam) {  // hardening: guard NAM
        emit error(tr("Network manager unavailable"));
        return;
    }
    // The text the model streamed alongside its tool calls belongs in the
    // assistant turn below. Take it BEFORE the per-request reset: clearing
    // first sent every tool-call turn back with empty content, so the model
    // lost its own reasoning between rounds.
    const QString priorAssistantText = m_fullResponse;
    cancel();
    ++m_requestSeq;
    m_fullResponse.clear();
    m_sseBuffer.clear();
    m_sseEvent.clear();
    m_sseNest = JsonNesting();
    m_sawFrame = false;
    m_done = false;
    m_refusedUnsent = false;
    m_promptTokens = -1;
    m_evalTokens = -1;
    m_startMs = QDateTime::currentMSecsSinceEpoch();
    m_pendingToolCalls.clear();
    m_toolCallsThisRequest = 0;

    if (!systemPrompt.isEmpty()) m_lastSystemPrompt = systemPrompt;
    if (!tools.isEmpty())        m_lastTools = tools;

    // Reconstruct the assistant's tool-call turn (we synthesized IDs and
    // emitted the calls earlier; now bake them into the conversation
    // history so the model sees its own tool-calling output).
    QJsonObject assistantTurn;
    assistantTurn["role"] = "assistant";
    assistantTurn["content"] = priorAssistantText;  // any text emitted alongside
    QJsonArray reconCalls;
    for (const QJsonValue &rv : toolResults) {
        QJsonObject r = rv.toObject();
        QJsonObject c;
        c["id"] = r.value("id").toString();
        QJsonObject fn;
        fn["name"] = r.value("name").toString();
        // The call as the model made it; fitConversation puts the
        // arguments in this wire's shape (a string on OpenAI-compatible).
        fn["arguments"] = r.value("args").toObject();
        c["type"] = "function";
        c["function"] = fn;
        reconCalls.append(c);
    }
    if (!reconCalls.isEmpty()) assistantTurn["tool_calls"] = reconCalls;
    m_messages.append(assistantTurn);

    // Append each tool result as role:tool. Wire shape differs per
    // backend: Ollama uses `tool_name`, OpenAI-compat uses `tool_call_id`.
    int insertionCuts = 0;
    const int resultCap = toolResultTokenCap();
    for (const QJsonValue &rv : toolResults) {
        QJsonObject r = rv.toObject();
        QJsonObject msg;
        msg["role"] = "tool";
        // Any single tool result is capped to a share of the window (no cap
        // when the window is unknown). A read_file result was already cut to
        // fit by read_file itself, against the same measure, so it passes
        // unchanged; every cut made here is reported like any other.
        const QString original = r.value("content").toString();
        const QString capped = AiContextBudget::shrinkToolResult(original, resultCap);
        if (capped != original) ++insertionCuts;
        msg["content"] = capped;
        if (m_backend == Ollama) {
            msg["tool_name"] = r.value("name").toString();
        } else {
            msg["tool_call_id"] = r.value("id").toString();
            msg["name"] = r.value("name").toString();
        }
        m_messages.append(msg);
    }

    // v0.1.112 — one-shot system note (perseveration-breaker nudge). It
    // rides AFTER the tool results so the model reads it as the latest
    // instruction, and it lives in m_messages only for this conversation —
    // the sticky system prompt is untouched.
    if (!systemNote.isEmpty()) {
        QJsonObject sys;
        sys["role"]    = "system";
        sys["content"] = systemNote;
        m_messages.append(sys);
    }

    // Re-send with full history, trimmed to the window: a round that cannot
    // fit with tools becomes the final, tool-less one; one that cannot fit
    // even so (the factor rose during the turn) is refused, and the user told.
    const int numCtx = fitConversation(offerTools, insertionCuts, /*mayForceFinal=*/true);
    if (numCtx < 0) return;  // the user was told
    if (m_backend == Ollama) {
        QJsonObject body;
        body["model"] = m_model;
        body["messages"] = m_messages;
        body["stream"] = true;
        if (offerTools) body["tools"] = m_lastTools;
        QJsonObject options;
        options["temperature"] = 0.1;
        options["num_predict"] = m_replyTokens;
        options["num_ctx"]     = numCtx;
        body["options"] = options;
        body["keep_alive"] = "5m";

        QUrl url(m_baseUrl + "/api/chat");
        if (!url.isValid()) {  // hardening: invalid base-url short-circuit
            emit error(tr("Invalid backend URL: %1").arg(m_baseUrl));
            return;
        }
        NOTEPATRA_NO_CLOUD_GATE(url);   // v0.1.72 cloud-free refusal
        QNetworkRequest req(url);
        req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
        req.setTransferTimeout(120000);  // hardening: 120 s ceiling on tool-result continuation
        m_reply = m_nam->post(req, QJsonDocument(body).toJson());
        if (!m_reply) {  // hardening: guard against null reply
            emit error(tr("Failed to start tool-result continuation"));
            return;
        }
        connect(m_reply, &QNetworkReply::readyRead, this, &OllamaClient::onReadyReadOllama);
        connect(m_reply, &QNetworkReply::finished,  this, &OllamaClient::onFinishedOllama);
    } else {
        QJsonObject body;
        body["model"] = m_model;
        body["messages"] = m_messages;
        body["stream"] = true;
        body["temperature"] = 0.1;
        body["max_tokens"]  = m_replyTokens;
        applyOpenAiParamFixes(body);
        // Final round (offerTools=false): keep the definitions, forbid calls.
        // Some OpenAI-compatible gateways return 400 when the history holds
        // tool calls / tool results but the request has no tools.
        if (!m_lastTools.isEmpty()) {
            body["tools"] = m_lastTools;
            body["tool_choice"] = offerTools ? "auto" : "none";
        }

        QUrl url = isAzureBackend()
                     ? azureUrl("chat/completions")
                     : QUrl(openAiV1Base(m_baseUrl) + "/v1/chat/completions");
        if (!url.isValid()) {  // hardening: invalid url short-circuit
            emit error(tr("Invalid backend URL: %1").arg(url.toString()));
            return;
        }
        NOTEPATRA_NO_CLOUD_GATE(url);   // v0.1.72 cloud-free refusal
        QNetworkRequest req(url);
        req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
        req.setTransferTimeout(120000);  // hardening: 120 s ceiling on OpenAI-compat continuation
        setOpenAiAuth(req, Config::instance().aiKeyForBackend(Config::instance().aiBackend));
        m_openAiRequest = req;
        m_openAiBody = body;
        m_openAiParamRetries = 0;
        m_reply = m_nam->post(req, QJsonDocument(body).toJson());
        if (!m_reply) {  // hardening: guard against null reply
            emit error(tr("Failed to start OpenAI-compat continuation"));
            return;
        }
        connect(m_reply, &QNetworkReply::readyRead, this, &OllamaClient::onReadyReadOpenAI);
        connect(m_reply, &QNetworkReply::finished,  this, &OllamaClient::onFinishedOpenAI);
    }
}

void OllamaClient::cancel() {
    if (m_reply) {
        disconnect(m_reply, nullptr, this, nullptr);
        m_reply->abort();
        m_reply->deleteLater();  // never delete: this may run under its readyRead
        m_reply = nullptr;
    }
    m_sseBuffer.clear();
    m_sseEvent.clear();
    m_sseNest = JsonNesting();
    m_ndjsonCarry.clear();
}

// ─── onReadyRead dispatcher — kept for source-compat ───────────────────
void OllamaClient::onReadyRead() {
    if (m_backend == Ollama) onReadyReadOllama();
    else                     onReadyReadOpenAI();
}

// ─── Ollama wire format: one JSON object per newline ───────────────────
//
// Two response shapes share this parser:
//   - /api/generate frames have `response` as the streamed token string
//     and `done:true` on the final frame with eval_count + prompt_eval_count.
//   - /api/chat (used when tools are enabled) frames have `message.content`
//     for streamed text tokens and `message.tool_calls` for tool calls.
//     Tool calls arrive ATOMICALLY — entire array in one chunk per the
//     v0.1.35 wire-format research; no partial accumulator needed for
//     Ollama (unlike OpenAI streaming).
void OllamaClient::onReadyReadOllama() {
    readOllamaFrames();
}

// Complete NDJSON lines of `incoming`, after the partial line kept from the
// previous read. A frame split across two reads (anywhere, also inside a
// multi-byte character) is kept until its newline arrives. `carry` never
// holds a newline, so only `incoming` is searched, and the carry grows by
// appending: a large frame in small reads is linear, not quadratic.
QList<QByteArray> OllamaClient::takeNdjsonLines(QByteArray &carry, const QByteArray &incoming,
                                                bool *tooLong) {
    if (tooLong) *tooLong = false;
    const int firstNl = incoming.indexOf('\n');
    if (firstNl < 0) {
        carry += incoming;
        if (tooLong && carry.size() > kMaxStreamLine) *tooLong = true;
        return {};
    }
    QList<QByteArray> lines;
    carry += incoming.left(firstNl);
    lines.append(carry);
    carry.clear();
    const int lastNl = incoming.lastIndexOf('\n');
    if (lastNl > firstNl) lines += incoming.mid(firstNl + 1, lastNl - firstNl - 1).split('\n');
    carry = incoming.mid(lastNl + 1);
    // A whole line inside one read counts too, not only a partial one.
    if (tooLong) {
        if (carry.size() > kMaxStreamLine) *tooLong = true;
        for (const QByteArray &l : qAsConst(lines))
            if (l.size() > kMaxStreamLine) *tooLong = true;
    }
    return lines;
}

void OllamaClient::failOversizedLine() {
    if (!m_reply) return;
    QNetworkReply *const r = m_reply;
    m_reply = nullptr;  // before the emit: a handler's cancel() finds no live reply
    m_done = true;
    m_ndjsonCarry.clear();
    m_sseBuffer.clear();
    m_sseEvent.clear();
    m_sseNest = JsonNesting();
    m_pendingToolCalls.clear();
    disconnect(r, nullptr, this, nullptr);
    // This may run under the reply's readyRead: abort it from the event loop.
    QMetaObject::invokeMethod(r, &QNetworkReply::abort, Qt::QueuedConnection);
    r->deleteLater();
    emit error(tr("The server sent a single line of more than %1 MB without ending it; "
                  "the reply was stopped.").arg(kMaxStreamLine / (1024 * 1024)));
}

void OllamaClient::readOllamaFrames() {
    if (!m_reply) return;
    bool tooLong = false;
    const QList<QByteArray> lines = takeNdjsonLines(m_ndjsonCarry, m_reply->readAll(), &tooLong);
    if (tooLong) {
        failOversizedLine();
        return;
    }
    parseOllamaLines(lines);
}

void OllamaClient::parseOllamaLines(const QList<QByteArray> &lines) {
    if (!m_reply) return;
    QNetworkReply *const reply = m_reply;
    for (const QByteArray &line : lines) {
        // A handler may have cancelled this request or started the next.
        if (m_reply != reply) return;
        if (line.trimmed().isEmpty()) continue;
        QJsonParseError perr{};  // hardening: capture parse errors
        QJsonDocument doc = QJsonDocument::fromJson(line, &perr);
        if (perr.error != QJsonParseError::NoError || doc.isNull() || !doc.isObject()) continue;  // hardening: skip malformed/non-object frames
        QJsonObject obj = doc.object();
        // After the done frame the reply has had its outcome: nothing later
        // is read as a second one.
        if (m_done) return;
        // Only an Ollama frame counts: valid JSON of another API (an OpenAI
        // {"choices":[]} body) still ends in the "not an Ollama stream" error.
        if (obj.contains("response") || obj.contains("message") || obj.contains("done")
            || obj.contains("error"))
            m_sawFrame = true;
        const QString errText = streamErrorText(obj.value("error"));
        if (!errText.isEmpty()) {
            // Single-outcome guard: mark the request terminal BEFORE emitting
            // so onFinishedOllama's error short-circuit (and its finished()/
            // stats emission) can't fire a second signal for this request.
            m_done = true;
            emit error(errText);
            return;
        }

        // /api/generate path — `response` field
        QString token = obj["response"].toString();
        // /api/chat path — `message.content` + `message.tool_calls`
        if (obj.contains("message")) {
            const QJsonValue mv = obj.value("message");
            if (!mv.isObject()) continue;  // hardening: tolerate non-object message field
            QJsonObject msg = mv.toObject();
            QString content = msg.value("content").toString();
            if (!content.isEmpty()) {
                token = content;
            }
            if (msg.contains("tool_calls")) {
                const QJsonValue tcv = msg.value("tool_calls");
                if (!tcv.isArray()) {  // hardening: tolerate non-array tool_calls
                    // skip — fall through to token emit below
                } else {
                QJsonArray calls = tcv.toArray();
                for (const QJsonValue &cv : calls) {
                    if (!cv.isObject()) continue;  // hardening: skip non-object call entries
                    QJsonObject c = cv.toObject();
                    const QJsonValue fnv = c.value("function");
                    QJsonObject fn = fnv.isObject() ? fnv.toObject() : QJsonObject();  // hardening: type-check function
                    QString name = fn.value("name").toString();
                    // Ollama's `arguments` is already a parsed JSON object
                    // (NOT a stringified JSON like OpenAI canonical). Be
                    // defensive: accept both shapes.
                    // v0.1.40: surface JSON parse failures via the
                    // `_notepatra_parse_error` marker so AIPanel can return
                    // a structured tool result to the model instead of
                    // silently passing empty args.
                    QJsonObject args;
                    QJsonValue av = fn.value("arguments");
                    if (av.isObject()) {
                        args = av.toObject();
                    } else if (av.isString()) {
                        const QByteArray rawArgs = av.toString().toUtf8();
                        QJsonParseError perr;
                        QJsonDocument d = QJsonDocument::fromJson(rawArgs, &perr);
                        if (perr.error != QJsonParseError::NoError && !rawArgs.trimmed().isEmpty()) {
                            args["_notepatra_parse_error"] = perr.errorString();
                            args["_notepatra_raw_args"] = QString::fromUtf8(rawArgs);
                        } else {
                            args = d.object();
                        }
                    }
                    // Synthesize a client-side ID since Ollama doesn't
                    // supply one. AIPanel will round-trip it back on
                    // continueWithToolResults().
                    QString id = QString("call_n%1").arg(++m_toolCallSeq);
                    ++m_toolCallsThisRequest;
                    emit toolCallReceived(id, name, args);
                    if (m_reply != reply) return;
                }
                }  // hardening: close else (isArray) branch
            }
        }
        if (!token.isEmpty()) {
            m_fullResponse += token;
            emit tokenReceived(token);
            if (m_reply != reply) return;
        }
        if (obj["done"].toBool() && !m_done) {
            m_done = true;
            // Ollama's done frame includes optional stats fields. Capture
            // them so the UI can render "1234 tokens · 2.3s" per response.
            if (obj.contains("eval_count"))
                m_evalTokens = obj["eval_count"].toInt();
            if (obj.contains("prompt_eval_count"))
                m_promptTokens = obj["prompt_eval_count"].toInt();
            m_doneReason = obj.value("done_reason").toString();
            // finished() may synchronously start the next tool round, which
            // resets every per-request member. Take what the checks below
            // need first.
            const QString doneReason = m_doneReason;
            const int promptTokens = m_promptTokens;
            const int evalTokens = m_evalTokens;
            // The window the prompt really had: what was sent, or less when
            // the model is trained on less (the server caps num_ctx there).
            const int trained = m_reportedWindows.value(windowKey(m_model)).trained;
            const int numCtx = trained > 0 && m_sentNumCtx > 0 ? qMin(m_sentNumCtx, trained) : m_sentNumCtx;
            const QString text = m_fullResponse;
            const quint64 seq = m_requestSeq;
            const qint64 elapsed = QDateTime::currentMSecsSinceEpoch() - m_startMs;
            if (promptTokens > 0) noteReportedPromptTokens(promptTokens);
            // A prompt that filled num_ctx was cut by Ollama from the front.
            // That is about this request's prompt, whatever happens next.
            if (AiContextBudget::promptLikelyTruncated(promptTokens, numCtx))
                emit promptTruncated(promptTokens, numCtx);
            if (m_reply != reply) return;
            emit finished(text);
            emit responseStats(promptTokens, evalTokens, elapsed);
            AiInteractionLog::recordAssistant(
                QStringLiteral("ollama"), m_model, m_mode, text,
                promptTokens, evalTokens, int(elapsed));
            // done_reason "length": the reply hit num_predict / the window,
            // the same notice as OpenAI finish_reason "length" — unless a
            // continuation already started (a tool round), whose own reply
            // decides.
            if (doneReason == QLatin1String("length") && seq == m_requestSeq)
                emit finishedTruncated(text, QStringLiteral("context-limit"));
        }
    }
}

// ─── OpenAI-compat wire format: SSE ("data: {json}\n\n") ──────────────
// A single network read can contain a partial frame, so we buffer until
// we see "\n\n" between frames. Each frame starts with "data: " and
// ends with "\n\n"; the terminal frame is the literal string "data: [DONE]".
// An HTTP error body is kept only up to kMaxStreamLine bytes.
void OllamaClient::appendErrorBody(const QByteArray &bytes) {
    const qint64 room = qint64(kMaxStreamLine) - m_sseBuffer.size();
    if (room > 0) m_sseBuffer += bytes.left(int(qMin<qint64>(room, bytes.size())));
}

void OllamaClient::onReadyReadOpenAI() {
    readOpenAiFrames();
}

// SSE is read line by line: every "data:" line carries one JSON payload
// (each payload was parsed per line before too), so frames separated by
// "\r\n\r\n" stream as they come, and, as for NDJSON, each read is
// scanned once and one line is capped at kMaxStreamLine.
void OllamaClient::readOpenAiFrames() {
    if (!m_reply) return;
    const QByteArray incoming = m_reply->readAll();
    // An HTTP error body is plain JSON, not SSE: leave it whole for
    // onFinishedOpenAI, up to kMaxStreamLine (the rest is read and dropped).
    if (m_reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt() >= 400) {
        appendErrorBody(incoming);
        return;
    }
    bool tooLong = false;
    const QList<QByteArray> lines = takeNdjsonLines(m_sseBuffer, incoming, &tooLong);
    if (tooLong) {
        failOversizedLine();
        return;
    }
    parseOpenAiLines(lines);
}

void OllamaClient::JsonNesting::feed(const QByteArray &b) {
    for (const char ch : b) {
        if (broken) return;
        if (inString) {
            if (escape) escape = false;
            else if (ch == '\\') escape = true;
            else if (ch == '"') inString = false;
            continue;
        }
        if (ch == '"') {
            inString = true;
        } else if (ch == '{' || ch == '[') {
            if (opened && depth == 0) broken = true;  // a second value after the first
            ++depth;
            opened = true;
        } else if (ch == '}' || ch == ']') {
            if (--depth < 0) broken = true;
        }
    }
}

// A whole JSON object, or nothing.
static bool sseObject(const QByteArray &payload, QJsonObject *out) {
    QJsonParseError e{};
    const QJsonDocument d = QJsonDocument::fromJson(payload, &e);
    if (e.error != QJsonParseError::NoError || !d.isObject()) return false;
    *out = d.object();
    return true;
}

void OllamaClient::parseOpenAiLines(const QList<QByteArray> &lines) {
    if (!m_reply) return;
    QNetworkReply *const reply = m_reply;
    // A handler may have cancelled this request or started the next.
    for (const QByteArray &line : lines) {
        if (m_reply != reply) return;
        const QByteArray trimmed = line.trimmed();
        if (trimmed.isEmpty()) {  // a blank line ends an event
            if (!flushSseEvent()) return;
            continue;
        }
        if (!trimmed.startsWith("data:")) continue;
        if (!takeSseData(trimmed.mid(5).trimmed())) return;
    }
}

// One event's data lines join with "\n". The event is handled as soon as
// its data closes a JSON object (or is [DONE]), so a one-line event streams
// at once and a server that never sends the blank line still works. Data
// that never closes is dropped at the blank line, unless a later line is a
// whole object by itself (what came before was not part of it). Each line
// is scanned once; the joined data is parsed once, when it closes.
bool OllamaClient::takeSseData(const QByteArray &part) {
    if (part == "[DONE]") {
        m_sseEvent.clear();
        m_sseNest = JsonNesting();
        return handleOpenAiEvent(nullptr);
    }
    if (!m_sseEvent.isEmpty()) {
        m_sseEvent += '\n';
        m_sseEvent += part;
        if (m_sseEvent.size() > kMaxStreamLine) {
            failOversizedLine();
            return false;
        }
        m_sseNest.feed(QByteArray("\n") + part);
        QJsonObject obj;
        if (m_sseNest.closed() && sseObject(m_sseEvent, &obj)) {
            m_sseEvent.clear();
            m_sseNest = JsonNesting();
            return handleOpenAiEvent(&obj);
        }
        // Not (or no longer) one object: this line may be one by itself.
        JsonNesting alone;
        alone.feed(part);
        if (!alone.closed() || !sseObject(part, &obj)) {
            if (m_sseNest.closed() || m_sseNest.broken) {  // it can never become one
                m_sseEvent = part;
                m_sseNest = alone;
            }
            return true;
        }
        m_sseEvent.clear();
        m_sseNest = JsonNesting();
        return handleOpenAiEvent(&obj);
    }
    JsonNesting nest;
    nest.feed(part);
    QJsonObject obj;
    if (nest.closed()) {
        if (sseObject(part, &obj)) return handleOpenAiEvent(&obj);
        return true;  // a malformed payload is skipped, as always
    }
    if (part.size() > kMaxStreamLine) {
        failOversizedLine();
        return false;
    }
    m_sseEvent = part;  // the event's next data line follows
    m_sseNest = nest;
    return true;
}

bool OllamaClient::flushSseEvent() {
    if (m_sseEvent.isEmpty()) return true;
    const QByteArray payload = m_sseEvent;
    m_sseEvent.clear();
    m_sseNest = JsonNesting();
    QJsonObject obj;
    if (!sseObject(payload, &obj)) return true;  // never a whole object: dropped
    return handleOpenAiEvent(&obj);
}

bool OllamaClient::handleOpenAiEvent(const QJsonObject *event) {
    if (!m_reply) return false;
    QNetworkReply *const reply = m_reply;
    if (!event) {  // [DONE]
        if (!m_done) {
            m_done = true;
            emitOpenAiEnd(QString());
        }
        return m_reply == reply;
    }
    const QJsonObject &obj = *event;
    // The reply has had its one outcome (finish_reason or [DONE]): what comes
    // after it is read for usage only, never as a second outcome.
    if (m_done) {
        const QJsonValue uv = obj.value("usage");
        if (uv.isObject()) {
            const QJsonObject u = uv.toObject();
            if (u.contains("prompt_tokens"))     m_promptTokens = u.value("prompt_tokens").toInt();
            if (u.contains("completion_tokens")) m_evalTokens   = u.value("completion_tokens").toInt();
        }
        return true;
    }
    const QString msg = streamErrorText(obj.value("error"));
    if (!msg.isEmpty()) {
        // Single-outcome guard — same as the Ollama path: block
        // onFinishedOpenAI from emitting a second error() or a
        // phantom finished() for this already-failed request.
        m_done = true;
        emit error(msg);
        return false;
    }
    // OpenAI-compat servers emit a usage object on the final
    // chunk (or sometimes a separate non-choice frame). Capture
    // it before we look at choices.
    if (obj.contains("usage")) {
        const QJsonValue uv = obj.value("usage");
        if (uv.isObject()) {  // hardening: type-check usage
            QJsonObject u = uv.toObject();
            if (u.contains("prompt_tokens"))      m_promptTokens = u.value("prompt_tokens").toInt();
            if (u.contains("completion_tokens"))  m_evalTokens   = u.value("completion_tokens").toInt();
        }
    }
    // choices[0].delta.content — the streaming chunk token
    const QJsonValue chv = obj.value("choices");
    if (!chv.isArray()) return true;  // hardening: skip frames without choices array
    QJsonArray choices = chv.toArray();
    if (choices.isEmpty()) return true;
    const QJsonValue cf = choices.first();
    if (!cf.isObject()) return true;  // hardening: skip malformed first choice
    QJsonObject choice = cf.toObject();
    const QJsonValue dv = choice.value("delta");
    QJsonObject delta  = dv.isObject() ? dv.toObject() : QJsonObject();  // hardening: type-check delta
    QString tok = delta.value("content").toString();
    if (!tok.isEmpty()) {
        m_fullResponse += tok;
        emit tokenReceived(tok);
        if (m_reply != reply) return false;
    }

    // ─── OpenAI-compat tool_calls streaming ─────────────────────
    //
    // Per the wire-format research: the first delta for each
    // tool_call carries id + type + function.name; subsequent
    // deltas carry only function.arguments fragments keyed by
    // `index`. Accumulate fragments per-index until we see
    // finish_reason: "tool_calls", then parse + emit.
    //
    // OpenRouter / OpenAI / Anthropic-proxy / vLLM / llama.cpp
    // (with --jinja) all use this canonical pattern.
    if (delta.contains("tool_calls")) {
        const QJsonValue tcv = delta.value("tool_calls");
        if (tcv.isArray()) {  // hardening: tolerate non-array tool_calls field
        QJsonArray calls = tcv.toArray();
        for (const QJsonValue &cv : calls) {
            if (!cv.isObject()) continue;  // hardening: skip malformed call entries
            QJsonObject c = cv.toObject();
            int idx = c.value("index").toInt(0);
            PendingToolCall &p = m_pendingToolCalls[idx];
            if (c.contains("id") && !c.value("id").toString().isEmpty()) {
                p.id = c.value("id").toString();
            }
            const QJsonValue fnv = c.value("function");
            QJsonObject fn = fnv.isObject() ? fnv.toObject() : QJsonObject();  // hardening: type-check function
            if (fn.contains("name") && !fn.value("name").toString().isEmpty()) {
                p.name = fn.value("name").toString();
            }
            if (fn.contains("arguments")) {
                QJsonValue av = fn.value("arguments");
                if (av.isString()) {
                    p.argsBuffer += av.toString();
                } else if (av.isObject()) {
                    // llama.cpp Autoparser sends args as object
                    // — concatenate already-stringified form.
                    p.argsBuffer = QString::fromUtf8(
                        QJsonDocument(av.toObject()).toJson(QJsonDocument::Compact));
                }
            }
        }
        }  // hardening: close isArray guard
    }

    const QString finishReason = choice.value("finish_reason").toString();
    // When finish_reason == "tool_calls", the assistant is done
    // emitting calls for this turn — flush all accumulated calls
    // and emit toolCallReceived for each. The agent loop will
    // execute them and call continueWithToolResults to keep
    // going. Don't fire `finished` yet — the conversation isn't
    // over until the model returns plain content with stop reason.
    if (finishReason == "tool_calls" && !m_pendingToolCalls.isEmpty()) {
        emitPendingOpenAiToolCalls();
        if (m_reply != reply) return false;
        // The next /v1/chat/completions request (sent by the
        // receiver via continueWithToolResults) is a separate one.
        if (!m_done) {
            m_done = true;
            emitOpenAiEnd(QString());
        }
        return true;
    }

    if (!finishReason.isEmpty() && !m_done) {
        m_done = true;
        // v0.1.115 — a terminal finish_reason of "length" (hit
        // max_tokens / the context window) or "content_filter" means
        // the answer was cut off, not completed. Surface it as a
        // first-class truncation so the UI can offer Retry. "stop" and
        // any other normal terminator stay a clean finished() only.
        emitOpenAiEnd(finishReason == QLatin1String("length")
                          ? QStringLiteral("context-limit")
                      : finishReason == QLatin1String("content_filter")
                          ? QStringLiteral("content-filter")
                          : QString());
    }
    return true;
}

// A streamed "error" member is an error only when it says something: a
// non-empty string, or an object with a non-empty "message" or a non-zero
// (or non-empty string) "code". Anything else (null, false, true, numbers,
// "", arrays, {}, an object with neither) is no error: some servers send
// such a value on every chunk. An object with a code and no message is shown
// as it came ({"code":500}).
QString OllamaClient::streamErrorText(const QJsonValue &err) {
    if (err.isString()) return err.toString().trimmed().isEmpty() ? QString() : err.toString();
    if (!err.isObject()) return QString();
    const QJsonObject o = err.toObject();
    const QString message = o.value(QStringLiteral("message")).toString();
    if (!message.trimmed().isEmpty()) return message;
    const QJsonValue code = o.value(QStringLiteral("code"));
    const bool hasCode = (code.isDouble() && code.toDouble() != 0)
                         || (code.isString() && !code.toString().trimmed().isEmpty());
    if (!hasCode) return QString();
    const QString json = QString::fromUtf8(QJsonDocument(o).toJson(QJsonDocument::Compact));
    return tr("The server reported an error: %1").arg(json);
}

void OllamaClient::emitPendingOpenAiToolCalls() {
    if (!m_reply) return;
    QNetworkReply *const reply = m_reply;
    const QHash<int, PendingToolCall> pending = m_pendingToolCalls;
    m_pendingToolCalls.clear();
    QList<int> indices = pending.keys();
    std::sort(indices.begin(), indices.end());
    for (int idx : indices) {
        const PendingToolCall &p = pending[idx];
        QString id = p.id.isEmpty() ? QString("call_o%1").arg(++m_toolCallSeq) : p.id;
        // v0.1.40: same parse-error surfacing as the Ollama path.
        const QByteArray rawArgs = p.argsBuffer.toUtf8();
        QJsonParseError perr;
        QJsonDocument d = QJsonDocument::fromJson(rawArgs, &perr);
        QJsonObject args;
        if (perr.error != QJsonParseError::NoError && !rawArgs.trimmed().isEmpty()) {
            args["_notepatra_parse_error"] = perr.errorString();
            args["_notepatra_raw_args"] = QString::fromUtf8(rawArgs);
        } else {
            args = d.object();
        }
        ++m_toolCallsThisRequest;
        emit toolCallReceived(id, p.name, args);
        if (m_reply != reply) return;
    }
}

// The stream of `reply` (still m_reply) ended without its completion marker.
//  - Tool calls arrived and the connection closed cleanly: the calls are
//    complete, so the round ended: finished().
//  - The connection failed after tool calls: error() (the results would
//    go to a server that just dropped us; the turn ends with the reason).
//  - Text but no tool calls: finished() + finishedTruncated() (cut off).
//  - Nothing at all: error(), so the caller never waits forever.
void OllamaClient::endWithoutDoneFrame(QNetworkReply *reply, const QString &tag) {
    if (m_done || !reply || m_reply != reply) return;
    m_done = true;
    const bool failed = reply->error() != QNetworkReply::NoError;
    if (m_toolCallsThisRequest > 0 && failed) {
        emit error(tr("The connection to the AI server was lost before its reply ended (%1), "
                      "after the model asked for a tool. The turn ended; ask again to go on.")
                       .arg(reply->errorString()));
        return;
    }
    if (m_toolCallsThisRequest == 0 && m_fullResponse.isEmpty()) {
        emit error(failed ? friendlyTransportMessage(reply)
                          : tr("The AI server ended its reply without sending anything."));
        return;
    }
    // A transport-level error (reset / timeout) => network-drop; a clean EOF
    // that merely lacked the completion marker => backend-abort.
    const QString reason = failed ? (QStringLiteral("network-drop: ") + reply->errorString())
                                  : QStringLiteral("backend-abort");
    const qint64 elapsed = QDateTime::currentMSecsSinceEpoch() - m_startMs;
    // finished() may start the next request: read the members first.
    const QString text = m_fullResponse;
    const QString model = m_model, mode = m_mode;
    const int promptTokens = m_promptTokens, evalTokens = m_evalTokens;
    const bool hadCalls = m_toolCallsThisRequest > 0;
    emit finished(text);
    // Interaction-log parity with the completed paths: a cut reply is still
    // a reply (record() scrubs credentials).
    AiInteractionLog::recordAssistant(tag, model, mode, text, promptTokens, evalTokens,
                                      int(elapsed));
    if (!hadCalls && m_reply == reply) emit finishedTruncated(text, reason);
}

// End of an OpenAI-compatible reply: finished(), responseStats(), the
// interaction log, and finishedTruncated() when `truncatedReason` is set.
// Every per-request value is read into locals FIRST: finished() may
// synchronously start the next tool round, which resets them (the Ollama
// done-frame path does the same).
void OllamaClient::emitOpenAiEnd(const QString &truncatedReason) {
    const qint64 elapsed = QDateTime::currentMSecsSinceEpoch() - m_startMs;
    const QString text = m_fullResponse;
    const int promptTokens = m_promptTokens;
    const int evalTokens = m_evalTokens;
    const quint64 seq = m_requestSeq;
    const QString bt = backendTag();
    const QString model = m_model, mode = m_mode;
    if (promptTokens > 0) noteReportedPromptTokens(promptTokens);
    emit finished(text);
    emit responseStats(promptTokens, evalTokens, elapsed);
    AiInteractionLog::recordAssistant(bt, model, mode, text, promptTokens, evalTokens,
                                      int(elapsed));
    // Skip when finished() already started a continuation (a tool round),
    // whose own reply decides.
    if (!truncatedReason.isEmpty() && seq == m_requestSeq)
        emit finishedTruncated(text, truncatedReason);
}

void OllamaClient::onFinished() {
    if (m_backend == Ollama) onFinishedOllama();
    else                     onFinishedOpenAI();
}

void OllamaClient::onFinishedOllama() {
    if (!m_reply) return;
    // Cleanup frees this reply only: a handler may start the next request.
    const QPointer<QNetworkReply> reply = m_reply;
    const auto cleanup = qScopeGuard([this, reply]() {
        if (reply) reply->deleteLater();
        if (m_reply == reply) m_reply = nullptr;
    });
    // Everything not parsed yet: the partial last line and the rest.
    bool tooLong = false;
    const QList<QByteArray> lines = takeNdjsonLines(m_ndjsonCarry, m_reply->readAll(), &tooLong);
    if (tooLong) {
        failOversizedLine();
        return;
    }
    QByteArray remaining = lines.isEmpty() ? QByteArray() : lines.join('\n') + '\n';
    remaining += m_ndjsonCarry;
    m_ndjsonCarry.clear();
    const int httpStatus =
        m_reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

    // ── Transport / HTTP error short-circuit — mirrors the v0.1.98 fix in
    // onFinishedOpenAI. Ollama down → /api/generate (or /api/chat) gets
    // connection-refused: no NDJSON ever arrives, so the loop below parses
    // nothing, m_fullResponse stays empty and neither finished() nor error()
    // fires — and because we null m_reply at the bottom, the safety-net
    // lambda in generate() skips too. Net effect pre-fix: the caller hung
    // forever (Noter audit, CRITICAL). Check the reply's error FIRST and
    // surface the friendly per-backend message. Gated on
    // m_fullResponse.isEmpty() so a mid-stream drop still flushes whatever
    // partial text already arrived (same contract as the OpenAI path).
    // Cleanup precedes the emit so a caller that reacts to error() by
    // calling cancel() finds no live reply (the Extract crash class —
    // see notes.cpp).
    // A request that already sent tool calls and then failed is reported
    // by endWithoutDoneFrame (it says what happened to the turn).
    if (!m_done && m_fullResponse.isEmpty() && m_toolCallsThisRequest == 0 &&
        (m_reply->error() != QNetworkReply::NoError || httpStatus >= 400)) {
        // Ollama HTTP failures carry an {"error":"..."} JSON body (e.g.
        // 404 "model not found"); transport failures (refused /
        // unreachable / timeout) carry nothing useful — map those to the
        // friendly "start the server" hint instead.
        const QString msg = (httpStatus >= 400)
            ? httpErrorMessage(httpStatus, remaining,
                               friendlyTransportMessage(m_reply))
            : friendlyTransportMessage(m_reply);
        m_done = true;
        m_reply = nullptr;  // before the emit: a handler's cancel() finds no live reply
        emit error(msg);
        return;
    }

    // The stream has ended: its last line needs no newline. Every frame
    // shape is parsed (a done frame may arrive only now).
    parseOllamaLines(remaining.split('\n'));
    if (m_reply != reply) return;  // a handler cancelled it or started the next
    // HTTP 200 but not one Ollama frame (an HTML page, a proxy's reply,
    // another API's JSON, an empty body): say so.
    if (!m_done && !m_sawFrame && m_toolCallsThisRequest == 0 && m_fullResponse.isEmpty()
        && reply->error() == QNetworkReply::NoError) {
        m_done = true;
        m_reply = nullptr;  // before the emit: a handler's cancel() finds no live reply
        //: %1 = HTTP status code
        emit error(tr("The server's reply was not an Ollama stream (HTTP %1).").arg(httpStatus));
        return;
    }
    endWithoutDoneFrame(reply, QStringLiteral("ollama"));
}

void OllamaClient::onFinishedOpenAI() {
    if (!m_reply) return;
    // Cleanup frees this reply only: a handler may start the next request.
    const QPointer<QNetworkReply> reply = m_reply;
    const auto cleanup = qScopeGuard([this, reply]() {
        if (reply) reply->deleteLater();
        if (m_reply == reply) m_reply = nullptr;
    });
    // Capture trailing bytes + HTTP status once, before parsing/cleanup.
    const int httpStatus =
        m_reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
    if (httpStatus >= 400) appendErrorBody(m_reply->readAll());
    else m_sseBuffer += m_reply->readAll();

    // ── HTTP / transport error short-circuit (v0.1.98) ──────────────────
    // When a chat stream fails before any token arrives — bad/expired key
    // (401 "User not found"), out of credit (402), rate limit (429), or a
    // transport timeout — the body is a plain JSON error, not an SSE "data:"
    // frame, so onReadyReadOpenAI() silently skips it. And since we null
    // m_reply below, the safety-net lambda in generate() short-circuits too.
    // Without this block neither finished() nor error() fires and the caller
    // spins to its own timeout. Gated on m_fullResponse.isEmpty() so a
    // mid-stream drop still flushes whatever partial text already arrived.
    if (!m_done && m_fullResponse.isEmpty() && m_pendingToolCalls.isEmpty()
        && m_toolCallsThisRequest == 0 &&
        (m_reply->error() != QNetworkReply::NoError || httpStatus >= 400)) {
        if (httpStatus == 400 && retryWithoutRejectedParam()) return;
        const int sc = (httpStatus >= 400) ? httpStatus : 0;
        // Route the transport-error fallback (sc == 0 — refused / unreachable
        // / timeout, no HTTP status) through the friendly per-backend wording
        // so "llama-server not running. Start it: …" actually surfaces.
        const QString msg =
            httpErrorMessage(sc, m_sseBuffer,
                             friendlyTransportMessage(m_reply));
        m_done = true;
        m_sseBuffer.clear();
        m_sseEvent.clear();
        m_sseNest = JsonNesting();
        m_reply = nullptr;  // before the emit: a handler's cancel() finds no live reply
        emit error(msg);
        return;
    }

    // Flush any trailing SSE data (success path): the stream has ended, its
    // last line needs no newline.
    if (!m_sseBuffer.isEmpty()) {
        if (m_sseBuffer.size() > kMaxStreamLine + 1) {
            failOversizedLine();
            return;
        }
        const QByteArray rest = m_sseBuffer;
        m_sseBuffer.clear();
        parseOpenAiLines(rest.split('\n'));
    }
    // The stream is over: so is the event being read (its blank line may
    // never come).
    if (m_reply == reply && !flushSseEvent()) return;
    if (m_reply != reply) return;  // a handler cancelled it or started the next
    // Calls whose finish_reason never came are reported now: the stream is
    // over. Not when the connection failed: their arguments may be cut, and
    // the turn ends with the error below.
    if (!m_done && !m_pendingToolCalls.isEmpty()) {
        if (m_reply->error() != QNetworkReply::NoError) {
            m_toolCallsThisRequest += m_pendingToolCalls.size();
            m_pendingToolCalls.clear();
        } else {
            emitPendingOpenAiToolCalls();
            if (m_reply != reply) return;
        }
    }
    endWithoutDoneFrame(reply, backendTag());
}

// ─── friendlyTransportMessage ──────────────────────────────────────────
// Map a raw QNetworkReply::errorString() onto the per-backend "how do I
// start the server" hint. This is the SINGLE source of the friendly
// wording: onError and both onFinished* transport-error short-circuits
// route through it. Pre-fix, this wording lived only in onError — which
// was connected nowhere, so "Ollama not running" never reached the user;
// errors are routed through the finished() handlers instead (the same way
// the v0.1.98 OpenAI fix does), which Qt guarantees to fire after every
// errorOccurred and which also have the response body for rich HTTP
// messages.
QString OllamaClient::friendlyTransportMessage(const QNetworkReply *reply) const {
    if (!reply) return friendlyTransportMessage(QString());
    const QNetworkReply::NetworkError code = reply->error();
    // macOS 15 + Qt 5 reports a closed localhost port as UnknownNetworkError ("Unknown error").
    const QString host = reply->url().host();
    const bool loopback = host == QLatin1String("localhost") || QHostAddress(host).isLoopback();
    if (code == QNetworkReply::ConnectionRefusedError ||
        (code == QNetworkReply::UnknownNetworkError && loopback))
        return friendlyTransportMessage(QStringLiteral("Connection refused"));
    return friendlyTransportMessage(reply->errorString());
}

QString OllamaClient::friendlyTransportMessage(const QString &raw) const {
    QString msg = raw.isEmpty() ? tr("Connection failed") : raw;
    if (msg.contains(QLatin1String("Connection refused"), Qt::CaseInsensitive)) {
        if (m_backend == Ollama)
            msg = tr("Ollama not running. Start it with: ollama serve");
        else if (m_backend == LlamaCpp)
            msg = tr("llama-server not running. Start it: "
                                 "llama-server -m <model.gguf> --port 8080");
        else
            msg = tr("No local-AI server reachable at %1").arg(m_baseUrl);
    }
    return msg;
}

void OllamaClient::onError(QNetworkReply::NetworkError) {
    // Defensive: errors normally arrive via the onFinished* short-circuits
    // (single emission point, post-cleanup). If this slot ever gets wired to
    // QNetworkReply::errorOccurred, the m_done guard keeps the single-outcome
    // contract — never error() after finished() or a second error().
    if (m_done) return;
    m_done = true;
    emit error(friendlyTransportMessage(m_reply));
}
