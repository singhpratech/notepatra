// test_stream_error.cpp — guards the streaming-error fixes.
//
// Part 1 (offline, deterministic — the A6 Noter-audit fix): the Ollama
// backend's finished-handler must surface transport errors. Pre-fix,
// onFinishedOllama() never checked m_reply->error() before nulling m_reply,
// so "Ollama down → /api/generate connection-refused" produced NEITHER
// error() nor finished() — the caller hung forever (sandboxed repro:
// gotError=0 gotFinished=0). The friendly onError wording ("Ollama not
// running. Start it with: ollama serve") was connected nowhere. These
// sections point the client at a CLOSED localhost port (no live server
// needed — offline-tolerant per project rule) and assert the signal
// contract: exactly one prompt error(), no finished(), no hang, friendly
// message, and a clean state reset so the next request works.
//
// Part 2 (network, skip-tolerant — the v0.1.98 fix): a chat stream that
// fails auth (a bad/expired API key → HTTP 401 "User not found") MUST
// surface an error() promptly — it must NOT hang until the caller's own
// timeout, and it must NOT report a phantom finished().
//
// Before the v0.1.98 fix, OpenRouter's 401 body is a plain JSON error, not
// an SSE "data:" frame, so onReadyReadOpenAI() skipped it; and
// onFinishedOpenAI() nulled m_reply before the safety-net lambda in
// generate() could read m_reply->error(). Net effect: neither finished()
// nor error() ever fired and Extract/chat spun ~60 s with no feedback.
//
// Part 2 is a NETWORK integration test: it needs to reach OpenRouter to get
// a real 401. If the network is unavailable (we get a connectivity error,
// or nothing within the cap), it SKIPs — offline CI is not a regression of
// that code path. It only hard-FAILs if a bad key produces finished() with
// no error, or if an error takes too long to arrive.

#include <QCoreApplication>
#include <QEventLoop>
#include <QHostAddress>
#include <QJsonArray>
#include <QJsonObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QFile>
#include <memory>
#include <QTimer>
#include <QElapsedTimer>
#include <QTemporaryDir>
#include <cstdio>

#include "config.h"
#include "ollama.h"
#include "test_sanitizer.h"

static int g_pass = 0, g_fail = 0;

// The friendly error is UI text (the AI panel's error bubble, the status
// lines; never sent to a model or over MCP), so it is matched against the
// client's own messages in whatever UI language is installed.
static bool friendlyOllamaDown(const QString &e) {
    return e == QCoreApplication::translate("OllamaClient", "Ollama not running. Start it with: ollama serve") ||
           e == QCoreApplication::translate("OllamaClient", "Ollama not running. Start it: ollama serve");
}
static bool friendlyLlamaDown(const QString &e, const QString &baseUrl) {
    return e == QCoreApplication::translate("OllamaClient",
                                            "llama-server not running. Start it: "
                                            "llama-server -m <model.gguf> --port 8080") ||
           e == QCoreApplication::translate("OllamaClient",
                                            "llama-server not running on %1"
                                            ". Start it: llama-server -m <model.gguf> --port 8080")
                    .arg(baseUrl);
}
#define EXPECT(label, cond) \
    do { if (cond) { ++g_pass; std::printf("  [PASS] %s\n", label); } \
         else      { ++g_fail; std::printf("  [FAIL] %s\n", label); } } while (0)

// Grab a localhost port that is guaranteed-closed RIGHT NOW: bind an
// ephemeral port, note its number, release it. Connecting to it afterwards
// yields ECONNREFUSED — exactly what a stopped Ollama daemon produces.
static quint16 closedLocalPort() {
    QTcpServer srv;
    if (!srv.listen(QHostAddress::LocalHost, 0)) return 1;  // port 1: never user-listenable
    const quint16 port = srv.serverPort();
    srv.close();
    return port;
}

struct CaseResult {
    int errors = 0;
    int finishes = 0;
    QString lastError;
    qint64 ms = 0;
};

// Fire one generate() and collect the signal outcome. After the first
// terminal signal (or the cap), spin a short settle loop so double-emits
// and phantom finished()-after-error() are caught, not raced past.
static CaseResult runGenerate(OllamaClient &client, const QString &prompt,
                              const QJsonArray &prior = QJsonArray(),
                              int capMs = 10000) {
    CaseResult r;
    QEventLoop loop;
    auto cErr = QObject::connect(&client, &OllamaClient::error,
        [&](const QString &m) { r.lastError = m; ++r.errors; loop.quit(); });
    auto cFin = QObject::connect(&client, &OllamaClient::finished,
        [&](const QString &) { ++r.finishes; loop.quit(); });
    QElapsedTimer t;
    t.start();
    QTimer::singleShot(capMs, &loop, &QEventLoop::quit);
    client.generate(prompt, QString(), /*enableThinking=*/false,
                    QStringList(), QJsonArray(), prior);
    loop.exec();
    r.ms = t.elapsed();
    QEventLoop settle;
    QTimer::singleShot(250, &settle, &QEventLoop::quit);
    settle.exec();
    QObject::disconnect(cErr);
    QObject::disconnect(cFin);
    return r;
}

// ─── Part 1 — offline error-path contract (Noter audit A6) ──────────────
static void runOfflineErrorPathSections() {
    const quint16 port = closedLocalPort();
    const QString base = QStringLiteral("http://127.0.0.1:%1").arg(port);
    std::printf("Part 1: closed-port error contract (base %s)\n",
                qPrintable(base));

    // Keep config on a local backend so no auth/cloud branches interfere.
    Config &cfg = Config::instance();
    cfg.aiBackend = "Ollama";
    cfg.aiBaseUrl = base;

    // Section 1 — Ollama /api/generate path: the original hang.
    {
        std::printf(" Section 1: Ollama /api/generate vs closed port\n");
        OllamaClient client;
        client.setBackend(OllamaClient::Ollama);
        client.setBaseUrl(base);
        client.setModel("test-model");
        const CaseResult r = runGenerate(client, "hello");
        EXPECT("error() fired (pre-fix: neither signal ever fired)", r.errors >= 1);
        EXPECT("exactly one error() — no double-emit", r.errors == 1);
        EXPECT("no phantom finished()", r.finishes == 0);
        EXPECT("error message non-empty", !r.lastError.isEmpty());
        EXPECT("prompt (< 8s), not a hang", r.ms < 8000);
        EXPECT("friendly wording: 'Ollama not running'", friendlyOllamaDown(r.lastError));
        std::printf("    error after %lld ms: %s\n", (long long)r.ms,
                    qPrintable(r.lastError));

        // Section 2 — state reset: the SAME client must work again.
        std::printf(" Section 2: second request on the same client\n");
        const CaseResult r2 = runGenerate(client, "hello again");
        EXPECT("second request errors again (m_done re-armed)", r2.errors == 1);
        EXPECT("second request: no phantom finished()", r2.finishes == 0);
        EXPECT("second request prompt too", r2.ms < 8000);

        // Section 3 — Ollama /api/chat path (priorMessages forces the chat
        // endpoint) goes through the same finished-handler short-circuit.
        std::printf(" Section 3: Ollama /api/chat vs closed port\n");
        QJsonObject turn;
        turn["role"] = "user";
        turn["content"] = "earlier turn";
        QJsonArray prior;
        prior.append(turn);
        const CaseResult r3 = runGenerate(client, "hello", prior);
        EXPECT("chat endpoint: exactly one error()", r3.errors == 1);
        EXPECT("chat endpoint: no phantom finished()", r3.finishes == 0);
        EXPECT("chat endpoint: friendly wording", friendlyOllamaDown(r3.lastError));
    }

    // Section 4 — OpenAI-compat path (llama.cpp backend): the transport
    // fallback must route through the friendly wording too.
    {
        std::printf(" Section 4: llama.cpp /v1/chat/completions vs closed port\n");
        OllamaClient client;
        client.setBackend(OllamaClient::LlamaCpp);
        client.setBaseUrl(base);
        client.setModel("test-model");
        const CaseResult r = runGenerate(client, "hello");
        EXPECT("openai-compat: exactly one error()", r.errors == 1);
        EXPECT("openai-compat: no phantom finished()", r.finishes == 0);
        EXPECT("openai-compat: friendly wording: 'llama-server not running'",
               friendlyLlamaDown(r.lastError, base));
        std::printf("    error after %lld ms: %s\n", (long long)r.ms,
                    qPrintable(r.lastError));
    }

    // Section 5 — cancel() right after generate(): the abort path must stay
    // silent (no error(), no finished()), and the client must still work for
    // a follow-up request.
    {
        std::printf(" Section 5: cancel() emits nothing; client still usable\n");
        OllamaClient client;
        client.setBackend(OllamaClient::Ollama);
        client.setBaseUrl(base);
        client.setModel("test-model");
        int errs = 0, fins = 0;
        auto cErr = QObject::connect(&client, &OllamaClient::error,
                                     [&](const QString &) { ++errs; });
        auto cFin = QObject::connect(&client, &OllamaClient::finished,
                                     [&](const QString &) { ++fins; });
        client.generate("hello");
        client.cancel();  // before the event loop delivers anything
        QEventLoop settle;
        QTimer::singleShot(400, &settle, &QEventLoop::quit);
        settle.exec();
        QObject::disconnect(cErr);
        QObject::disconnect(cFin);
        EXPECT("cancel(): no error() emitted", errs == 0);
        EXPECT("cancel(): no finished() emitted", fins == 0);
        const CaseResult r = runGenerate(client, "after cancel");
        EXPECT("post-cancel request still surfaces exactly one error()",
               r.errors == 1 && r.finishes == 0);
    }
}

// ─── Part 2 — network 401 contract (v0.1.98) — skip-tolerant ────────────
// Returns 0 (pass or skip) / 1 (fail), same semantics as before.
static int runOpenRouter401Section() {
    // Point at OpenRouter with a deliberately invalid key. The sk-or- prefix
    // makes aiKeyForBackend("OpenRouter") actually hand it to the request, so
    // the server replies 401 rather than us short-circuiting on an empty key.
    Config &cfg = Config::instance();
    cfg.aiBackend = "OpenRouter";
    cfg.aiBaseUrl = "https://openrouter.ai/api/v1";
    // Build the fake key from fragments so no literal "sk-or-…" string sits in
    // source — GitHub push-protection / secret-scanning flags that pattern even
    // for an obviously-fake key. At runtime it still carries the sk-or- prefix
    // so aiKeyForBackend("OpenRouter") routes it; OpenRouter 401s it either way.
    cfg.aiOpenRouterKey = QStringLiteral("sk-") + QStringLiteral("or-")
                        + QStringLiteral("INVALID-TEST-KEY-EXPECT-401");

    OllamaClient client;
    client.setBackend(OllamaClient::OpenAICompat);
    client.setBaseUrl(cfg.aiBaseUrl);
    client.setModel("google/gemini-3.5-flash");

    QString errMsg;
    bool gotError = false, gotFinished = false;
    QObject::connect(&client, &OllamaClient::error,
                     [&](const QString &m) { errMsg = m; gotError = true; });
    QObject::connect(&client, &OllamaClient::finished,
                     [&](const QString &) { gotFinished = true; });

    QElapsedTimer timer;
    timer.start();

    QEventLoop loop;
    QTimer::singleShot(20000, &loop, &QEventLoop::quit);   // hard cap
    QObject::connect(&client, &OllamaClient::error,    &loop, &QEventLoop::quit);
    QObject::connect(&client, &OllamaClient::finished, &loop, &QEventLoop::quit);

    fprintf(stdout, "Part 2: calling generate() with an invalid OpenRouter key...\n");
    client.generate("Say hello in one word.", "You are concise.");
    loop.exec();

    const qint64 ms = timer.elapsed();

    if (gotFinished && !gotError) {
        fprintf(stderr,
                "FAIL: a bad key produced finished() with no error — the 401 "
                "was not surfaced (the original bug).\n");
        return 1;
    }
    if (!gotError) {
        fprintf(stderr,
                "SKIP: no error within 20s — network unavailable or OpenRouter "
                "unreachable. Not a regression of this path.\n");
        return 0;
    }

    fprintf(stdout, "error fired after %lld ms: %s\n",
            (long long)ms, errMsg.toStdString().c_str());

    // The whole point of the fix: the error must be PROMPT, not a ~60 s hang.
    if (ms > 15000) {
        fprintf(stderr,
                "FAIL: error took %lld ms (> 15s) — still effectively hanging.\n",
                (long long)ms);
        return 1;
    }

    const QString lower = errMsg.toLower();
    const bool looksAuth =
        lower.contains("401") || lower.contains("403") ||
        lower.contains("authentication") || lower.contains("api key") ||
        lower.contains("user not found") || lower.contains("unauthor");
    const bool looksConnectivity =
        lower.contains("connection refused") || lower.contains("host") ||
        lower.contains("network") || lower.contains("unreachable") ||
        lower.contains("timed out") || lower.contains("timeout");

    if (looksAuth) {
        fprintf(stdout, "PASS: bad key surfaced a prompt auth error.\n");
        return 0;
    }
    if (looksConnectivity) {
        fprintf(stderr,
                "SKIP: got a connectivity error, not an auth error — network "
                "unavailable. Not a regression.\n");
        return 0;
    }
    // Prompt error, but unclassified — the hang is gone, which is the contract.
    fprintf(stdout, "PASS (prompt error, unclassified — the hang is gone).\n");
    return 0;
}

// ── Part 3 (offline): an HTTP error body from an OpenAI-compatible server ──
// A local server answers HTTP 500 with a body of `size` bytes: a JSON error
// whose message is `size` characters long, or (raw) that many plain bytes.
// The body is written in 1 MB steps, so the server itself holds little.
class ErrorBodyServer : public QTcpServer {
public:
    qint64 size = 0;
    bool json = true;
protected:
    void incomingConnection(qintptr fd) override {
        auto *s = new QTcpSocket(this);
        s->setSocketDescriptor(fd);
        auto sent = std::make_shared<qint64>(-1);
        auto pump = [this, s, sent]() {
            if (*sent < 0) {
                const QByteArray body = json ? "{\"error\":{\"message\":\"" + QByteArray(int(size), 'x') + "\"}}"
                                             : QByteArray();
                s->write("HTTP/1.1 500 Internal Server Error\r\nContent-Type: application/json\r\n"
                         "Content-Length: " + QByteArray::number(json ? body.size() : size) +
                         "\r\nConnection: close\r\n\r\n" + body);
                *sent = json ? size : 0;
            }
            while (*sent < size && s->bytesToWrite() < 4 * 1024 * 1024) {
                const qint64 n = qMin<qint64>(1024 * 1024, size - *sent);
                s->write(QByteArray(int(n), 'x'));
                *sent += n;
            }
            if (*sent == size) {  // all of it queued: close once it is written
                *sent = size + 1;
                s->disconnectFromHost();
            }
        };
        // Answer once the whole request is in: closing with part of it
        // unread would reset the connection and lose the answer's end.
        auto req = std::make_shared<QByteArray>();
        connect(s, &QTcpSocket::readyRead, s, [s, pump, sent, req]() {
            *req += s->readAll();
            const int end = req->indexOf("\r\n\r\n");
            if (*sent >= 0 || end < 0) return;
            qint64 len = 0;
            for (const QByteArray &h : req->left(end).split('\n'))
                if (h.toLower().startsWith("content-length:")) len = h.mid(15).trimmed().toLongLong();
            if (req->size() >= end + 4 + len) pump();
        });
        connect(s, &QTcpSocket::bytesWritten, s, [pump]() { pump(); });
        connect(s, &QTcpSocket::disconnected, s, &QObject::deleteLater);
    }
};

#ifdef Q_OS_LINUX
// The process's peak resident memory so far, in MB (VmHWM).
static qint64 peakRssMb() {
    QFile f(QStringLiteral("/proc/self/status"));
    if (!f.open(QIODevice::ReadOnly)) return -1;
    for (const QByteArray &line : f.readAll().split('\n'))
        if (line.startsWith("VmHWM:")) return line.mid(6).trimmed().split(' ').first().toLongLong() / 1024;
    return -1;
}
#endif

static void runErrorBodySections() {
    std::printf("Part 3: HTTP error bodies of an OpenAI-compatible server\n");
    Config::instance().aiBackend = QStringLiteral("llama.cpp");  // a local server, no key
    {
        // A long error message: the bubble shows a few KB of it, not all.
        ErrorBodyServer srv;
        srv.size = 200 * 1000;
        srv.json = true;
        EXPECT("error server listening", srv.listen(QHostAddress::LocalHost, 0));
        OllamaClient client;
        client.setBackend(OllamaClient::OpenAICompat);
        client.setBaseUrl(QStringLiteral("http://127.0.0.1:%1/v1").arg(srv.serverPort()));
        client.setModel("test-model");
        const CaseResult r = runGenerate(client, "hello");
        std::printf("    %d error(s), %d finish(es), after %lld ms; error of %d characters: %s\n", r.errors, r.finishes,
                    (long long)r.ms, int(r.lastError.size()), qPrintable(r.lastError.left(120)));
        EXPECT("a long error body: one error()", r.errors == 1 && r.finishes == 0);
        EXPECT("a long error body: it names the status", r.lastError.startsWith(QCoreApplication::translate("OllamaClient", "Provider server error (HTTP %1) — the AI service failed; try again shortly.").arg(500)));
        EXPECT("a long error body: the server's words are shown, cut to a few KB",
               r.lastError.contains(QStringLiteral("xxxx")) && r.lastError.size() < 2200);
    }
#ifdef Q_OS_LINUX
    {
        // A huge body (256 MB): read and dropped past the 64 MB cap, so the
        // client never holds it whole.
        ErrorBodyServer srv;
        srv.size = qint64(256) * 1024 * 1024;
        srv.json = false;
        EXPECT("huge error server listening", srv.listen(QHostAddress::LocalHost, 0));
        OllamaClient client;
        client.setBackend(OllamaClient::OpenAICompat);
        client.setBaseUrl(QStringLiteral("http://127.0.0.1:%1/v1").arg(srv.serverPort()));
        client.setModel("test-model");
        const qint64 before = peakRssMb();
        const CaseResult r = runGenerate(client, "hello", QJsonArray(), 30000);
        const qint64 after = peakRssMb();
        std::printf("    peak memory %lld MB -> %lld MB, error after %lld ms\n", (long long)before,
                    (long long)after, (long long)r.ms);
        EXPECT("a huge error body: one error(), with the status",
               r.errors == 1 && r.lastError.startsWith(QCoreApplication::translate("OllamaClient", "Provider server error (HTTP %1) — the AI service failed; try again shortly.").arg(500)));
#ifndef NP_UNDER_ASAN // freed chunks sit in its quarantine
        EXPECT("a huge error body: the client kept at most about the cap (< 200 MB more at peak)",
               before > 0 && after - before < 200);
#endif
    }
#endif
}

int main(int argc, char *argv[]) {
    // Hermetic HOME so we never read or clobber the user's real config.json.
    QTemporaryDir tmp;
    if (tmp.isValid()) qputenv("HOME", tmp.path().toUtf8());

    QCoreApplication app(argc, argv);

    // Part 1 — offline, deterministic, must be green even with no network.
    runOfflineErrorPathSections();
    std::printf("Part 1 summary: %d pass, %d fail\n", g_pass, g_fail);

    // Part 3 — offline, a local server's HTTP error bodies.
    runErrorBodySections();
    std::printf("Parts 1 and 3 summary: %d pass, %d fail\n", g_pass, g_fail);

    // Part 2 — network-dependent OpenRouter 401 (skip-tolerant).
    const int netRc = runOpenRouter401Section();

    if (g_fail > 0) {
        fprintf(stderr, "FAIL: %d offline error-path expectation(s) failed.\n",
                g_fail);
        return 1;
    }
    return netRc;
}
