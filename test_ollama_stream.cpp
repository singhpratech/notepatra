// Regression test: Ollama NDJSON streaming when a frame is split across
// network reads.
//
// Ollama sends one JSON object per line. A read can end anywhere: in the
// middle of a line, even in the middle of a UTF-8 character of a Hindi
// token. Each read used to be split on '\n' and parsed on its own, so both
// halves of a split frame failed to parse and the token was silently lost
// (and the reply was then reported as truncated). A local fake server
// (QTcpServer, no real model, no network) sends chunked HTTP with pauses
// between the writes so the client sees each piece as its own read.

#include "ollama.h"
#include "ollamastatus.h"

#include <QApplication>
#include <QCoreApplication>
#include <QLabel>
#include <QDir>
#include <QElapsedTimer>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPointer>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QTimer>
#include <cstdio>

static int g_fail = 0;
static int g_pass = 0;
#define CHECK(cond, msg)                                                                           \
    do {                                                                                           \
        if (cond) {                                                                                \
            ++g_pass;                                                                              \
        } else {                                                                                   \
            ++g_fail;                                                                              \
            std::fprintf(stderr, "FAIL: %s (line %d)\n", msg, __LINE__);                           \
        }                                                                                          \
    } while (0)

static QByteArray frame(const QString &tok, bool done, bool chat) {
    QJsonObject o;
    o["model"] = "fake";
    if (chat) {
        QJsonObject m;
        m["role"] = "assistant";
        m["content"] = tok;
        o["message"] = m;
    } else {
        o["response"] = tok;
    }
    o["done"] = done;
    if (done) {
        o["eval_count"] = 7;
        o["prompt_eval_count"] = 3;
    }
    return QJsonDocument(o).toJson(QJsonDocument::Compact) + "\n";
}

// Serves one request: sends `pieces` as separate HTTP chunks, `gapMs` apart.
class FakeOllama : public QObject {
public:
    FakeOllama(const QList<QByteArray> &pieces, int gapMs) : m_pieces(pieces), m_gapMs(gapMs) {
        m_server.listen(QHostAddress::LocalHost, 0);
        connect(&m_server, &QTcpServer::newConnection, this, [this]() {
            QTcpSocket *s = m_server.nextPendingConnection();
            connect(s, &QTcpSocket::readyRead, this, [this, s]() {
                m_request += s->readAll();
                const int he = m_request.indexOf("\r\n\r\n");
                if (he < 0 || m_started) return;
                int cl = 0;
                for (const QByteArray &h : m_request.left(he).split('\n'))
                    if (h.toLower().startsWith("content-length:"))
                        cl = h.mid(15).trimmed().toInt();
                if (m_request.size() < he + 4 + cl) return;
                m_started = true;
                s->write("HTTP/1.1 200 OK\r\nContent-Type: application/x-ndjson\r\n"
                         "Transfer-Encoding: chunked\r\nConnection: close\r\n\r\n");
                s->flush();
                sendNext(s, 0);
            });
        });
    }
    quint16 port() const { return m_server.serverPort(); }

private:
    void sendNext(QTcpSocket *s, int i) {
        QPointer<QTcpSocket> ps(s);
        if (!ps) return;
        if (i >= m_pieces.size()) {
            ps->write("0\r\n\r\n");
            ps->flush();
            ps->disconnectFromHost();
            return;
        }
        const QByteArray &p = m_pieces.at(i);
        ps->write(QByteArray::number(p.size(), 16) + "\r\n" + p + "\r\n");
        ps->flush();
        QTimer::singleShot(m_gapMs, this, [this, ps, i]() {
            if (ps) sendNext(ps, i + 1);
        });
    }
    QTcpServer m_server;
    QList<QByteArray> m_pieces;
    int m_gapMs;
    QByteArray m_request;
    bool m_started = false;
};

struct Result {
    QString tokens;
    QString finishedText;
    int finishedCount = 0;
    int truncatedCount = 0;
    int statsCount = 0;
    int evalTokens = -2;
    QStringList errors;
};

static Result run(const QList<QByteArray> &pieces, int gapMs = 120) {
    FakeOllama server(pieces, gapMs);
    OllamaClient client;
    client.setBackend(OllamaClient::Ollama);
    client.setBaseUrl(QString("http://127.0.0.1:%1").arg(server.port()));
    client.setModel("fake");
    Result r;
    bool over = false;
    QObject::connect(&client, &OllamaClient::tokenReceived,
                     [&](const QString &t) { r.tokens += t; });
    QObject::connect(&client, &OllamaClient::finished, [&](const QString &full) {
        r.finishedText = full;
        ++r.finishedCount;
    });
    QObject::connect(&client, &OllamaClient::finishedTruncated,
                     [&](const QString &, const QString &) { ++r.truncatedCount; });
    QObject::connect(&client, &OllamaClient::responseStats, [&](int, int e, qint64) {
        ++r.statsCount;
        r.evalTokens = e;
        over = true;
    });
    QObject::connect(&client, &OllamaClient::error, [&](const QString &e) {
        r.errors << e;
        over = true;
    });
    client.generate("hello");
    QElapsedTimer t;
    t.start();
    // Run until the stream is over plus a little longer, so a second
    // (duplicate) signal would be seen too.
    while (t.elapsed() < 20000) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
        if (over || r.truncatedCount) break;
    }
    QElapsedTimer tail;
    tail.start();
    while (tail.elapsed() < 300) QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
    return r;
}

static const QString kA = QString::fromUtf8("नमस्ते ");
static const QString kB = QString::fromUtf8("क्षत्रिय श्रम ");
static const QString kC = QString::fromUtf8("कर्म।");

static void testSplitMidUtf8AndMidJson(bool chat) {
    const QByteArray f1 = frame(kA, false, chat);
    const QByteArray f2 = frame(kB, false, chat);
    const QByteArray f3 = frame(kC, true, chat);
    // f2 is cut one byte into "क्ष" (inside a 3-byte character), then f3 is
    // cut in the middle of its JSON, and the second half of f2 travels with
    // the first half of f3.
    const int cut2 = f2.indexOf(QString::fromUtf8("क्ष").toUtf8()) + 1;
    const int cut3 = f3.size() / 2;
    const Result r = run({f1, f2.left(cut2), f2.mid(cut2) + f3.left(cut3), f3.mid(cut3)});
    const char *tag = chat ? "chat" : "generate";
    CHECK(r.errors.isEmpty(), qPrintable(QString("%1: no error").arg(tag)));
    CHECK(r.tokens == kA + kB + kC,
          qPrintable(QString("%1: every token arrives intact (got '%2')").arg(tag, r.tokens)));
    CHECK(!r.tokens.contains(QChar(QChar::ReplacementCharacter)),
          qPrintable(QString("%1: no U+FFFD").arg(tag)));
    CHECK(r.finishedCount == 1, qPrintable(QString("%1: finished once").arg(tag)));
    CHECK(r.finishedText == kA + kB + kC, qPrintable(QString("%1: full text").arg(tag)));
    CHECK(r.truncatedCount == 0, qPrintable(QString("%1: not reported as truncated").arg(tag)));
    CHECK(r.statsCount == 1 && r.evalTokens == 7,
          qPrintable(QString("%1: done frame stats read once").arg(tag)));
}

static void testOneByteAtATime() {
    const QByteArray all = frame(kA, false, true) + frame(kC, true, true);
    // Bytes of the first frame one by one (the whole Hindi token is split at
    // every byte), the rest in one go.
    QList<QByteArray> pieces;
    const QByteArray f1 = frame(kA, false, true);
    for (char c : f1) pieces << QByteArray(1, c);
    pieces << all.mid(f1.size());
    const Result r = run(pieces, 15);
    CHECK(r.tokens == kA + kC, "byte-by-byte: tokens intact");
    CHECK(r.finishedCount == 1 && r.truncatedCount == 0, "byte-by-byte: finished, not truncated");
}

static void testFinalLineWithoutNewline() {
    QByteArray last = frame(kC, true, true);
    last.chop(1);  // no trailing newline on the done frame
    const Result r = run({frame(kA, false, true), last});
    CHECK(r.tokens == kA + kC, "unterminated last line: its token is read");
    CHECK(r.finishedCount == 1, "unterminated last line: finished once");
    CHECK(r.truncatedCount == 0, "unterminated last line: done frame is honoured");
}

static void testSplitErrorFrame() {
    const QByteArray err = "{\"error\":\"मॉडल नहीं मिला\"}\n";
    const Result r = run({frame(kA, false, true), err.left(9), err.mid(9)});
    CHECK(r.errors.size() == 1, "split error frame: error emitted once");
    CHECK(!r.errors.isEmpty() && r.errors.first() == QString::fromUtf8("मॉडल नहीं मिला"),
          "split error frame: message intact");
    CHECK(r.finishedCount == 0, "split error frame: no finished()");
}

static void testTruncatedStreamStillReported() {
    // A stream that ends without a done frame is still a truncation, and
    // a broken last line is dropped, not turned into text.
    const QByteArray f2 = frame(kB, false, true);
    const Result r = run({frame(kA, false, true), f2.left(f2.size() / 2)});
    CHECK(r.tokens == kA, "truncated: only the complete frame's token");
    CHECK(r.finishedCount == 1 && r.truncatedCount == 1, "truncated: reported as truncated");
}

// ── Requests in a row ────────────────────────────────────────────────
// Serves connection N with bodies[N] in one Content-Length response.
class SequenceServer : public QObject {
public:
    explicit SequenceServer(const QList<QByteArray> &bodies) : m_bodies(bodies) {
        m_server.listen(QHostAddress::LocalHost, 0);
        connect(&m_server, &QTcpServer::newConnection, this, [this]() {
            while (QTcpSocket *s = m_server.nextPendingConnection()) {
                const int idx = m_conns++;
                auto *buf = new QByteArray;
                auto *started = new bool(false);
                connect(s, &QTcpSocket::destroyed, [buf, started] { delete buf; delete started; });
                connect(s, &QTcpSocket::readyRead, this, [this, s, buf, started, idx]() {
                    *buf += s->readAll();
                    const int he = buf->indexOf("\r\n\r\n");
                    if (he < 0 || *started) return;
                    int cl = 0;
                    for (const QByteArray &h : buf->left(he).split('\n'))
                        if (h.toLower().startsWith("content-length:")) cl = h.mid(15).trimmed().toInt();
                    if (buf->size() < he + 4 + cl) return;
                    *started = true;
                    ++requests;
                    const QByteArray body = m_bodies.value(qMin(idx, m_bodies.size() - 1));
                    s->write("HTTP/1.1 200 OK\r\nContent-Type: application/x-ndjson\r\nContent-Length: " +
                             QByteArray::number(body.size()) + "\r\nConnection: close\r\n\r\n" + body);
                    s->flush();
                    s->disconnectFromHost();
                    connect(s, &QTcpSocket::disconnected, s, &QObject::deleteLater);
                });
            }
        });
    }
    quint16 port() const { return m_server.serverPort(); }
    int requests = 0;

private:
    QTcpServer m_server;
    QList<QByteArray> m_bodies;
    int m_conns = 0;
};

// AIPanel starts the next agent round from inside finished() (tool results
// -> continueWithToolResults). That follow-up must run: it used to be
// destroyed by the finishing reply's own cleanup when the done frame had no
// trailing newline, and to replay the previous reply's frames when it did.
static void testFollowUpStartedFromFinished(bool trailingNewline) {
    std::printf("-- follow-up request started inside finished() (done frame %s newline)\n",
                trailingNewline ? "with" : "without");
    QByteArray first = frame("first", true, true);
    if (!trailingNewline) first.chop(1);
    SequenceServer server({first, frame("second", true, true)});
    OllamaClient client;
    client.setBackend(OllamaClient::Ollama);
    client.setBaseUrl(QString("http://127.0.0.1:%1").arg(server.port()));
    client.setModel("fake");
    QStringList texts, errs;
    QObject::connect(&client, &OllamaClient::finished, [&](const QString &t) {
        texts << t;
        if (texts.size() == 1) client.generate("follow-up");
    });
    QObject::connect(&client, &OllamaClient::error, [&](const QString &e) { errs << e; });
    client.generate("hello");
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < 8000 && texts.size() < 2 && errs.isEmpty())
        QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
    QElapsedTimer tail;
    tail.start();
    while (tail.elapsed() < 300) QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
    CHECK(texts.join('|') == "first|second", "both requests finish, each with its own text");
    CHECK(server.requests == 2, "the follow-up reached the server");
    CHECK(errs.isEmpty(), "no error");
    if (texts.join('|') != "first|second")
        std::fprintf(stderr, "   texts=[%s] errors=[%s] requests=%d\n", qPrintable(texts.join('|')),
                     qPrintable(errs.join('|')), server.requests);
}

static QStringList runOneBody(const QByteArray &body, int *finishedCount, qint64 *ms) {
    SequenceServer server({body});
    OllamaClient client;
    client.setBackend(OllamaClient::Ollama);
    client.setBaseUrl(QString("http://127.0.0.1:%1").arg(server.port()));
    client.setModel("fake");
    QStringList errs;
    int fin = 0;
    QObject::connect(&client, &OllamaClient::finished, [&](const QString &) { ++fin; });
    QObject::connect(&client, &OllamaClient::error, [&](const QString &e) { errs << e; });
    QElapsedTimer t;
    t.start();
    client.generate("hello");
    while (t.elapsed() < 20000 && errs.isEmpty() && fin == 0)
        QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
    if (ms) *ms = t.elapsed();
    QElapsedTimer tail;
    tail.start();
    while (tail.elapsed() < 300) QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
    if (finishedCount) *finishedCount = fin;
    return errs;
}

// A 200 reply that is not an Ollama stream must end the request with an
// error, not leave the caller waiting; so must a "line" of many megabytes.
static void testNotAStream() {
    std::printf("-- 200 reply that is not an Ollama stream\n");
    int fin = -1;
    QStringList e = runOneBody("<html><body>proxy login</body></html>", &fin, nullptr);
    CHECK(e.size() == 1 && fin == 0, "an HTML 200 reply is one error");
    e = runOneBody(QByteArray(), &fin, nullptr);
    CHECK(e.size() == 1 && fin == 0, "an empty 200 reply is one error");
    // Valid JSON, but another API's shape: still not an Ollama stream.
    e = runOneBody("{\"choices\":[]}\n", &fin, nullptr);
    CHECK(e.size() == 1 && fin == 0 && e.first().startsWith(OllamaClient::tr("The server's reply was not an Ollama stream (HTTP %1).")
                                                                .section(QLatin1String("%1"), 0, 0)),
          "a JSON body of another API is one error, not a silent wait");
    e = runOneBody("{\"object\":\"list\",\"data\":[]}", &fin, nullptr);
    CHECK(e.size() == 1 && fin == 0, "a JSON body without a newline is one error");
    e = runOneBody("[1,2,3]\n\"x\"\n", &fin, nullptr);
    CHECK(e.size() == 1 && fin == 0, "JSON that is not an object is one error");
    // A real stream still finishes normally.
    e = runOneBody("{\"response\":\"hi\",\"done\":false}\n{\"response\":\"\",\"done\":true}\n", &fin, nullptr);
    CHECK(e.isEmpty() && fin == 1, "a real Ollama stream finishes once with no error");
    qint64 ms = 0;
    e = runOneBody(QByteArray(17 * 1024 * 1024, 'a'), &fin, &ms);
    CHECK(e.size() == 1 && fin == 0, "17 MB with no line break is one error");
    CHECK(ms < 15000, "and it does not take long");
}

// The model list has a deadline of its own. A server that sends one byte of
// the list every 400 ms keeps the transfer timeout from ever firing (as a
// probe that never settled did on macOS): the list must still give up.
// The status bar of the SQL formatter and the AI tools has the same deadline.
static void testStatusBarDeadline() {
    std::printf("-- Ollama status bar from a server that never finishes\n");
    QTcpServer server;
    QList<QPointer<QTcpSocket>> sockets;
    QTimer drip;
    QObject::connect(&server, &QTcpServer::newConnection, [&]() {
        while (QTcpSocket *s = server.nextPendingConnection()) {
            sockets << s;
            s->write("HTTP/1.1 200 OK\r\nContent-Type: application/json\r\n"
                     "Content-Length: 100000\r\n\r\n{");
        }
    });
    QObject::connect(&drip, &QTimer::timeout, [&]() {
        for (const QPointer<QTcpSocket> &s : sockets)
            if (s) s->write(" ");
    });
    drip.start(400);
    CHECK(server.listen(QHostAddress::LocalHost), "fake server listens");
    OllamaStatus bar;
    QElapsedTimer t;
    t.start();
    bar.checkStatus(QUrl(QStringLiteral("http://127.0.0.1:%1/api/tags").arg(server.serverPort())));
    while (sockets.isEmpty() && t.elapsed() < 5000)
        QCoreApplication::processEvents(QEventLoop::AllEvents, 50);
    CHECK(!sockets.isEmpty(), "the status check reached the fake server");
    // The bar gives up by closing the connection the server keeps alive.
    while (t.elapsed() < 15000 && !sockets.isEmpty() && sockets.first() &&
           sockets.first()->state() == QAbstractSocket::ConnectedState)
        QCoreApplication::processEvents(QEventLoop::AllEvents, 50);
    CHECK(t.elapsed() < 8000, "the status check gives up within its 5.5 s deadline");
    QString shown;
    for (QLabel *l : bar.findChildren<QLabel *>())
        if (l->text() == OllamaStatus::tr("Ollama not running")) shown = l->text();
    CHECK(!shown.isEmpty(), "and the bar says Ollama is not running");
    CHECK(!bar.isAvailable(), "and reports it unavailable");
}

static void testModelListDeadline() {
    std::printf("-- model list from a server that never finishes\n");
    QTcpServer server;
    QList<QPointer<QTcpSocket>> sockets;
    QTimer drip;
    QObject::connect(&server, &QTcpServer::newConnection, [&]() {
        while (QTcpSocket *s = server.nextPendingConnection()) {
            sockets << s;
            s->write("HTTP/1.1 200 OK\r\nContent-Type: application/json\r\n"
                     "Content-Length: 100000\r\n\r\n{");
        }
    });
    QObject::connect(&drip, &QTimer::timeout, [&]() {
        for (const QPointer<QTcpSocket> &s : sockets)
            if (s) s->write(" ");
    });
    drip.start(400);
    CHECK(server.listen(QHostAddress::LocalHost), "fake server listens");
    OllamaClient client;
    client.setBackend(OllamaClient::Ollama);
    client.setBaseUrl(QStringLiteral("http://127.0.0.1:%1").arg(server.serverPort()));
    QString error;
    bool listed = false;
    QObject::connect(&client, &OllamaClient::modelsError, [&](const QString &e) { error = e; });
    QObject::connect(&client, &OllamaClient::modelsListed, [&](const QStringList &) { listed = true; });
    QElapsedTimer t;
    t.start();
    client.listModels();
    while (error.isEmpty() && !listed && t.elapsed() < 15000)
        QCoreApplication::processEvents(QEventLoop::AllEvents, 50);
    CHECK(!error.isEmpty() && !listed, "the model list gives up with an error");
    CHECK(t.elapsed() < 8000, "within its 5.5 s deadline");
    CHECK(error == OllamaClient::tr("Ollama not running. Start it: ollama serve"),
          "and says Ollama is not running");
}

int main(int argc, char **argv) {
    // The interaction log writes under the config dir: keep it in a temp HOME.
    QTemporaryDir home;
    qputenv("HOME", QDir::toNativeSeparators(home.path()).toUtf8());
    qputenv("XDG_CONFIG_HOME", (home.path() + "/.config").toUtf8());
    qputenv("XDG_DATA_HOME", (home.path() + "/.local/share").toUtf8());
    qputenv("XDG_CACHE_HOME", (home.path() + "/.cache").toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", QDir::toNativeSeparators(home.path() + "/AppData/Roaming").toUtf8());
    qputenv("LOCALAPPDATA", QDir::toNativeSeparators(home.path() + "/AppData/Local").toUtf8());
    qputenv("USERPROFILE", QDir::toNativeSeparators(home.path()).toUtf8());
#endif
    qputenv("NO_PROXY", "127.0.0.1,localhost");
    qputenv("no_proxy", "127.0.0.1,localhost");
    QApplication app(argc, argv);

    testSplitMidUtf8AndMidJson(false);
    testSplitMidUtf8AndMidJson(true);
    testOneByteAtATime();
    testFinalLineWithoutNewline();
    testSplitErrorFrame();
    testTruncatedStreamStillReported();
    testFollowUpStartedFromFinished(true);
    testFollowUpStartedFromFinished(false);
    testNotAStream();
    testModelListDeadline();
    testStatusBarDeadline();

    std::printf("test_ollama_stream: %d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
