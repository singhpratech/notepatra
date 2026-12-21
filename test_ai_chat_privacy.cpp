// test_ai_chat_privacy — v0.1.133 AI panel chat + privacy regressions.
//
// Drives a real AIPanel (offscreen) against a fake local Ollama server, so
// the assertions are on what actually leaves the machine and what lands in
// the transcript / on-disk history. No real Ollama or cloud is needed.
//
//   S1  A quick action with no model selected shows the notice WITHOUT
//       wiping the conversation, the saved history, or the typed input.
//   S2  Sending while a reply is still streaming keeps the partial reply
//       (finalised as-is, like Stop) before the new user turn.
//   S3  Cloud-free build: no cloud Settings button and the cloud settings
//       dialog cannot open (cloud build: both present, vacuity guard).
//   S4  Quick actions with Auto-attach off send only the selection, never
//       the rest of the file; Coding + Auto-attach on still sends the file.
//   S5  Data mode works from an attached or open CSV with no DB connection,
//       and the no-source notice does not tell anyone to install DuckDB.
//   S6  Text attachments: a UTF-16 file is decoded by its BOM (it was read
//       as UTF-8 and turned to mojibake), and the 100 KB cap cuts between
//       characters (it cut bytes and left a U+FFFD).
//   S7  Under another UI language a quick action's bubble is translated,
//       while the request body and the history entry (what the model gets,
//       now and as an earlier turn) are byte-identical to English.

#include "aipanel.h"
#include "config.h"

#include <QApplication>
#include <QDialog>
#include <QDir>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QFile>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QHostAddress>
#include <QPlainTextEdit>
#include <QComboBox>
#include <QPushButton>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QTimer>
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QAbstractButton>
#include <QFrame>
#include <QLabel>
#include <QTranslator>

#include <cstdio>
#include <functional>

static int g_passed = 0;
static int g_failed = 0;

#define EXPECT(label, cond) \
    do { \
        if (cond) { ++g_passed; std::printf("  [PASS] %s\n", label); } \
        else { ++g_failed; std::printf("  [FAIL] %s\n", label); } \
    } while (0)

class AIPanelTestAccess {
public:
    using Msgs = QVector<AIPanel::ChatMessage>;
    static Msgs &active(AIPanel *p) { return p->activeMessages(); }
    static void send(AIPanel *p, const QString &action) { p->sendPrompt(action); }
    static QComboBox *combo(AIPanel *p) { return p->m_modelCombo; }
    static QPlainTextEdit *input(AIPanel *p) { return p->m_customInput; }
    static QString historyPath(AIPanel *p) { return p->m_chatHistoryPath; }
    static void saveNow(AIPanel *p) { p->saveChatHistoryNow(); }
    static bool inBubble(AIPanel *p) { return p->m_inAssistantBubble; }
    static QString streamed(AIPanel *p) { return p->m_currentAssistantText; }
    static void attach(AIPanel *p, const QString &path) {
        p->m_pendingFilePath = path;
        p->m_pendingFileKind = QStringLiteral("text");
    }
    static void openSettings(AIPanel *p) { p->openAiSettingsDialog(); }
    static bool setMode(AIPanel *p, int which) {
        QAbstractButton *b = which == 0 ? static_cast<QAbstractButton *>(p->m_chatMode)
                           : which == 1 ? static_cast<QAbstractButton *>(p->m_codingMode)
                                        : static_cast<QAbstractButton *>(p->m_dataMode);
        if (!b) return false;
        b->setChecked(true);
        return b->isChecked();
    }
};
using TA = AIPanelTestAccess;

// ── Minimal fake Ollama HTTP server ────────────────────────────────────
// Records every request body. /api/tags lists one model, /api/show gives it
// a 128k trained window (used only when a section sets a Context limit: the
// default window stays 8192); chat/generate
// requests either answer immediately or "hold" (stream one token, keep the
// connection open) to simulate a reply in progress.
class FakeOllama : public QObject {
public:
    QTcpServer srv;
    QList<QByteArray> chatBodies;   // bodies of /api/generate + /api/chat
    bool holdNext = false;

    bool start() {
        connect(&srv, &QTcpServer::newConnection, this, [this]() {
            while (QTcpSocket *s = srv.nextPendingConnection()) {
                connect(s, &QTcpSocket::readyRead, this, [this, s]() { onData(s); });
                connect(s, &QTcpSocket::disconnected, this, [this, s]() {
                    m_bufs.remove(s);
                    s->deleteLater();
                });
            }
        });
        return srv.listen(QHostAddress::LocalHost, 0);
    }
    QString url() const { return QStringLiteral("http://127.0.0.1:%1").arg(srv.serverPort()); }
    bool anyBodyContains(const QByteArray &needle) const {
        for (const QByteArray &b : chatBodies)
            if (b.contains(needle)) return true;
        return false;
    }

private:
    QHash<QTcpSocket *, QByteArray> m_bufs;

    static void respond(QTcpSocket *s, const QByteArray &body) {
        s->write("HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: "
                 + QByteArray::number(body.size()) + "\r\nConnection: close\r\n\r\n" + body);
        s->flush();
        s->disconnectFromHost();
    }

    void onData(QTcpSocket *s) {
        QByteArray &b = m_bufs[s];
        b += s->readAll();
        const int he = b.indexOf("\r\n\r\n");
        if (he < 0) return;
        const QByteArray head = b.left(he);
        int cl = 0;
        for (const QByteArray &line : head.split('\n')) {
            const QByteArray l = line.trimmed();
            if (l.toLower().startsWith("content-length:")) cl = l.mid(15).trimmed().toInt();
        }
        if (b.size() < he + 4 + cl) return;
        const QByteArray body = b.mid(he + 4, cl);
        const QByteArray path = head.left(head.indexOf("\r\n")).split(' ').value(1);
        b.clear();
        if (path.startsWith("/api/tags")) {
            respond(s, R"({"models":[{"name":"test-model","model":"test-model"}]})");
        } else if (path.startsWith("/api/show")) {
            respond(s, R"({"model_info":{"general.architecture":"llama","llama.context_length":131072}})");
        } else if (path.startsWith("/api/generate") || path.startsWith("/api/chat")) {
            chatBodies << body;
            if (holdNext) {
                holdNext = false;
                const QByteArray line =
                    R"({"response":"PARTIAL_GAMMA","message":{"role":"assistant","content":"PARTIAL_GAMMA"},"done":false})" "\n";
                s->write("HTTP/1.1 200 OK\r\nContent-Type: application/x-ndjson\r\n"
                         "Transfer-Encoding: chunked\r\n\r\n"
                         + QByteArray::number(line.size(), 16) + "\r\n" + line + "\r\n");
                s->flush();
            } else {
                respond(s, R"({"response":"ok","message":{"role":"assistant","content":"ok"},"done":true})" "\n");
            }
        } else {
            respond(s, "{}");
        }
    }
};

static void pumpUntil(const std::function<bool()> &cond, int capMs) {
    QElapsedTimer t;
    t.start();
    while (!cond() && t.elapsed() < capMs) {
        QEventLoop l;
        QTimer::singleShot(20, &l, &QEventLoop::quit);
        l.exec();
    }
}
static void pump(int ms) { pumpUntil([] { return false; }, ms); }

static bool modelReady(AIPanel *p) {
    QComboBox *c = TA::combo(p);
    return c && c->isEnabled() && c->currentText() == QLatin1String("test-model");
}

static int countRole(AIPanel *p, AIPanel::ChatMessage::Role r, const QString &needle = QString()) {
    int n = 0;
    for (const auto &m : TA::active(p))
        if (m.role == r && (needle.isEmpty() || m.text.contains(needle))) ++n;
    return n;
}

static QByteArray readFile(const QString &path) {
    QFile f(path);
    return f.open(QIODevice::ReadOnly) ? f.readAll() : QByteArray();
}

// Waits for every in-flight reply to settle so sections don't bleed.
static void settle(AIPanel *p) {
    pumpUntil([p] { return !TA::inBubble(p); }, 5000);
    pump(100);
}

static void testNoModelKeepsHistory(AIPanel *p, const QString &ws) {
    std::printf("S1: quick action with no model keeps the conversation\n");
    p->setWorkspaceContext(QStringLiteral("int x = 1;"), ws + "/a.cpp", "C++",
                           QStringLiteral("int x = 1;"), {}, ws, {});
    TA::active(p).clear();
    AIPanel::ChatMessage u;  u.role = AIPanel::ChatMessage::User;      u.text = "EARLIER_QUESTION";
    AIPanel::ChatMessage a;  a.role = AIPanel::ChatMessage::Assistant; a.text = "EARLIER_ANSWER";
    TA::active(p) << u << a;
    TA::saveNow(p);
    const QString hist = TA::historyPath(p);
    EXPECT("history file path is set (vacuity guard)", !hist.isEmpty());
    EXPECT("history saved before the action", readFile(hist).contains("EARLIER_ANSWER"));

    QComboBox *c = TA::combo(p);
    c->clear();
    c->addItem(QStringLiteral("(no models installed)"));
    c->setEnabled(false);
    TA::input(p)->setPlainText(QStringLiteral("TYPED_DRAFT"));

    TA::send(p, QStringLiteral("explain"));
    pump(50);

    // The notice is UI text: matched against AIPanel's own message, in
    // whatever UI language is installed.
    const QString noModel = QCoreApplication::translate("AIPanel",
            "No Ollama model selected.\n\n"
            "1. Install Ollama: https://ollama.com\n"
            "2. Start it: ollama serve\n"
            "3. Pull a model. On CPU-only / 16 GB RAM laptops, small\n"
            "   models run fast and don't swap. Pick one:\n\n"
            "     ollama pull qwen2.5-coder:3b   (~2 GB, best for code)\n"
            "     ollama pull qwen2.5:3b         (~2 GB, general)\n"
            "     ollama pull gemma2:2b          (~1.6 GB, smallest)\n"
            "     ollama pull gemma3:4b          (~3 GB, newer)\n"
            "     ollama pull llama3.2:3b        (~2 GB, Meta)\n\n"
            "4. Click the refresh button above");
    EXPECT("no-model notice shown", countRole(p, AIPanel::ChatMessage::Error, noModel) == 1);
    EXPECT("earlier user turn kept in transcript", countRole(p, AIPanel::ChatMessage::User, "EARLIER_QUESTION") == 1);
    EXPECT("earlier reply kept in transcript", countRole(p, AIPanel::ChatMessage::Assistant, "EARLIER_ANSWER") == 1);
    TA::saveNow(p);
    EXPECT("saved history on disk still has the earlier reply", readFile(hist).contains("EARLIER_ANSWER"));
    EXPECT("typed input not wiped", TA::input(p)->toPlainText() == QLatin1String("TYPED_DRAFT"));
    TA::input(p)->clear();
}

static void testSendWhileStreamingKeepsPartial(AIPanel *p, FakeOllama &srv) {
    std::printf("S2: sending mid-reply keeps the partial reply\n");
    TA::active(p).clear();
    srv.holdNext = true;
    TA::input(p)->setPlainText(QStringLiteral("FIRST_QUESTION"));
    TA::send(p, QStringLiteral("custom"));
    pumpUntil([p] { return TA::streamed(p).contains("PARTIAL_GAMMA"); }, 8000);
    EXPECT("reply is streaming (vacuity guard)",
           TA::inBubble(p) && TA::streamed(p).contains("PARTIAL_GAMMA"));

    TA::input(p)->setPlainText(QStringLiteral("SECOND_QUESTION"));
    TA::send(p, QStringLiteral("custom"));

    const auto &msgs = TA::active(p);
    int iFirst = -1, iPartial = -1, iSecond = -1;
    for (int i = 0; i < msgs.size(); ++i) {
        if (msgs[i].role == AIPanel::ChatMessage::User && msgs[i].text.contains("FIRST_QUESTION")) iFirst = i;
        if (msgs[i].role == AIPanel::ChatMessage::Assistant && msgs[i].text.contains("PARTIAL_GAMMA")) iPartial = i;
        if (msgs[i].role == AIPanel::ChatMessage::User && msgs[i].text.contains("SECOND_QUESTION")) iSecond = i;
    }
    EXPECT("partial reply kept in transcript", iPartial >= 0);
    EXPECT("order: first question, partial reply, second question",
           iFirst >= 0 && iFirst < iPartial && iPartial < iSecond);
    EXPECT("partial reply saved to history on disk",
           readFile(TA::historyPath(p)).contains("PARTIAL_GAMMA"));
    settle(p);
    EXPECT("second turn completed", countRole(p, AIPanel::ChatMessage::Assistant, "ok") >= 1);
}

static void testCloudSettingsGate(AIPanel *p) {
    std::printf("S3: cloud Settings button vs cloud-free build\n");
    // Found by the gear button's own text, in whatever UI language is installed.
    const QString gear = QCoreApplication::translate("AIPanel", "⚙ Settings");
    int settingsButtons = 0;
    for (QPushButton *b : p->findChildren<QPushButton *>())
        if (b->text() == gear) ++settingsButtons;

    bool dialogSeen = false;
    auto closeModal = [&dialogSeen]() {
        if (QWidget *w = QApplication::activeModalWidget()) {
            dialogSeen = true;
            if (auto *d = qobject_cast<QDialog *>(w)) d->reject();
            else w->close();
        }
    };
#ifdef NOTEPATRA_NO_CLOUD
    // Cloud-free: the Settings button stays for the local Context limit; its
    // dialog carries no cloud field at all (no key inputs, no providers).
    EXPECT("cloud-free: Settings button present (context limit)", settingsButtons == 1);
    bool hasCapSpin = false, hasCloudField = false;
    auto inspectModal = [&]() {
        if (QWidget *w = QApplication::activeModalWidget()) {
            dialogSeen = true;
            hasCapSpin = w->findChild<QSpinBox *>(QStringLiteral("aiContextCapSpin")) != nullptr;
            // A text field outside a spin box (a spin box has its own editor).
            for (QLineEdit *e : w->findChildren<QLineEdit *>())
                if (!qobject_cast<QAbstractSpinBox *>(e->parentWidget())) {
                    hasCloudField = true;
                    std::printf("  [info] text field %s in %s\n",
                                qPrintable(e->objectName()),
                                e->parentWidget() ? e->parentWidget()->metaObject()->className() : "-");
                }
            for (QLabel *l : w->findChildren<QLabel *>())
                if (l->text().contains(QLatin1String("OpenRouter"))
                    || l->text().contains(QLatin1String("OpenAI"))
                    || l->text().contains(QLatin1String("API key"), Qt::CaseInsensitive))
                    hasCloudField = true;
            if (auto *d = qobject_cast<QDialog *>(w)) d->reject();
            else w->close();
        }
    };
#ifndef Q_OS_WIN
    QTimer guard;
    QObject::connect(&guard, &QTimer::timeout, inspectModal);
    guard.start(50);
    TA::openSettings(p);
    guard.stop();
    EXPECT("cloud-free: settings dialog opens", dialogSeen);
    EXPECT("cloud-free: it holds the context limit", hasCapSpin);
    EXPECT("cloud-free: it holds no cloud field", !hasCloudField);
#endif
#else
    EXPECT("cloud build: Settings button present (probe works)", settingsButtons == 1);
#ifndef Q_OS_WIN
    QTimer guard;
    QObject::connect(&guard, &QTimer::timeout, closeModal);
    guard.start(50);
    TA::openSettings(p);
    guard.stop();
    EXPECT("cloud build: settings dialog opens (probe works)", dialogSeen);
#endif
#endif
}

static void testQuickActionPrivacy(AIPanel *p, FakeOllama &srv, const QString &ws) {
    std::printf("S4: quick actions honour Auto-attach\n");
    const QString file = ws + "/secret.py";
    const QString fileText = QStringLiteral("FILE_SECRET_ALPHA = 1\nSELECTED_BETA = 2\n");
    Config::instance().aiShareOpenFile = false;
    EXPECT("chat mode", TA::setMode(p, 0));

    // No selection, Auto-attach off: nothing from the file may be sent.
    p->setWorkspaceContext(QString(), file, "Python", fileText, {}, ws, {});
    const int before = srv.chatBodies.size();
    const int errsBefore = countRole(p, AIPanel::ChatMessage::Error);
    TA::send(p, QStringLiteral("explain"));
    pump(300);
    settle(p);
    EXPECT("no selection + Auto-attach off: file text never sent",
           !srv.anyBodyContains("FILE_SECRET_ALPHA"));
    EXPECT("no selection + Auto-attach off: no request at all", srv.chatBodies.size() == before);
    EXPECT("no selection + Auto-attach off: user told to select code",
           countRole(p, AIPanel::ChatMessage::Error) == errsBefore + 1);
    EXPECT("file text not shown as a user turn",
           countRole(p, AIPanel::ChatMessage::User, "FILE_SECRET_ALPHA") == 0);

    // Selection, Auto-attach off: only the selection goes out.
    p->setWorkspaceContext(QStringLiteral("SELECTED_BETA = 2"), file, "Python", fileText, {}, ws, {});
    TA::send(p, QStringLiteral("explain"));
    pumpUntil([&] { return srv.chatBodies.size() > before; }, 5000);
    settle(p);
    EXPECT("selection is sent", srv.chatBodies.size() > before
                                && srv.chatBodies.last().contains("SELECTED_BETA"));
    EXPECT("rest of the file is not sent", !srv.anyBodyContains("FILE_SECRET_ALPHA"));

    // Coding mode + Auto-attach on: whole-file fallback still works.
    Config::instance().aiShareOpenFile = true;
    EXPECT("coding mode", TA::setMode(p, 1));
    p->setWorkspaceContext(QString(), file, "Python", fileText, {}, ws, {});
    const int before2 = srv.chatBodies.size();
    TA::send(p, QStringLiteral("explain"));
    pumpUntil([&] { return srv.chatBodies.size() > before2; }, 5000);
    settle(p);
    EXPECT("Coding + Auto-attach on: file is sent",
           srv.chatBodies.size() > before2 && srv.chatBodies.last().contains("FILE_SECRET_ALPHA"));
    Config::instance().aiShareOpenFile = false;
    TA::setMode(p, 0);
}

static void testDataModeCsv(AIPanel *p, FakeOllama &srv, const QString &ws) {
    std::printf("S5: Data mode works from a CSV with no DB connection\n");
    const QString csv = ws + "/sales.csv";
    {
        QFile f(csv);
        f.open(QIODevice::WriteOnly);
        f.write("region,revenue\nnorth,10\nsouth,20\n");
    }
    const QString notes = ws + "/notes.txt";
    {
        QFile f(notes);
        f.open(QIODevice::WriteOnly);
        f.write("hello\n");
    }
    EXPECT("data mode", TA::setMode(p, 2));

    // No CSV, no connection: refused, and the notice must not push DuckDB.
    p->setWorkspaceContext(QString(), notes, "Text", "hello\n", {}, ws, {});
    const int before = srv.chatBodies.size();
    TA::input(p)->setPlainText(QStringLiteral("total revenue?"));
    TA::send(p, QStringLiteral("custom"));
    pump(200);
    QString notice;
    for (const auto &m : TA::active(p))
        if (m.role == AIPanel::ChatMessage::Error) notice = m.text;
    EXPECT("no source: refused without a request", srv.chatBodies.size() == before);
    // UI text: matched against AIPanel's own message in the installed UI
    // language; its English wording names CSV and not DuckDB.
    static const char kNoSource[] =
        "Data Mode needs something to analyse. Open or attach a CSV / "
        "TSV file (paperclip button next to the input), or click Manage "
        "Connections… in the Data row above to add a database "
        "connection, then ask again.";
    EXPECT("no source: notice shown (vacuity guard)",
           notice == QCoreApplication::translate("AIPanel", kNoSource));
    EXPECT("no source: notice does not tell users to add DuckDB",
           !notice.contains(QLatin1String("DuckDB")) && !QString::fromUtf8(kNoSource).contains(QLatin1String("DuckDB")));
    EXPECT("no source: notice mentions CSV", QString::fromUtf8(kNoSource).contains(QLatin1String("CSV")));
    TA::input(p)->clear();

    // Attached CSV, no connection: request goes out with the CSV preview.
    TA::attach(p, csv);
    TA::input(p)->setPlainText(QStringLiteral("ATTACHED_CSV_QUESTION"));
    TA::send(p, QStringLiteral("custom"));
    pumpUntil([&] { return srv.chatBodies.size() > before; }, 5000);
    settle(p);
    EXPECT("attached CSV: request sent", srv.chatBodies.size() > before
           && srv.chatBodies.last().contains("ATTACHED_CSV_QUESTION"));
    EXPECT("attached CSV: CSV preview included",
           srv.chatBodies.size() > before && srv.chatBodies.last().contains("region"));

    // Open CSV tab, no connection: request goes out naming the CSV.
    p->setWorkspaceContext(QString(), csv, "CSV", "region,revenue\n", {}, ws, {});
    const int before2 = srv.chatBodies.size();
    TA::input(p)->setPlainText(QStringLiteral("OPEN_CSV_QUESTION"));
    TA::send(p, QStringLiteral("custom"));
    pumpUntil([&] { return srv.chatBodies.size() > before2; }, 5000);
    settle(p);
    EXPECT("open CSV: request sent", srv.chatBodies.size() > before2
           && srv.chatBodies.last().contains("OPEN_CSV_QUESTION"));
    EXPECT("open CSV: csv_query source named",
           srv.chatBodies.size() > before2 && srv.chatBodies.last().contains("sales.csv"));
    TA::setMode(p, 0);
}

// The attached text as the model receives it: between the header and the
// end marker inside the request's JSON.
static QString attachedText(const QByteArray &body) {
    const QJsonDocument doc = QJsonDocument::fromJson(body);
    QString prompt;
    const QJsonObject o = doc.object();
    if (o.contains("prompt")) prompt = o.value("prompt").toString();
    for (const QJsonValue &m : o.value("messages").toArray()) prompt += m.toObject().value("content").toString();
    const int h = prompt.lastIndexOf(QStringLiteral("--- Attached file: "));
    if (h < 0) return QString();
    const int start = prompt.indexOf(QLatin1Char('\n'), h) + 1;
    const int end = prompt.indexOf(QStringLiteral("\n--- end file ---"), start);
    return end < 0 ? QString() : prompt.mid(start, end - start);
}

static void testAttachmentEncodingAndCap(AIPanel *p, FakeOllama &srv, const QString &ws) {
    std::printf("S6: text attachments: UTF-16 decoded, 100 KB cap between characters\n");
    TA::setMode(p, 0);
    p->setWorkspaceContext(QString(), QString(), QString(), QString(), {}, ws, {});
    const QString hindi = QString::fromUtf8("नमस्ते दुनिया, क्षत्रिय श्रम\n");
    const QString u16 = ws + "/utf16.txt";
    {
        QByteArray b("\xFF\xFE");
        for (const QChar c : hindi) { b.append(char(c.unicode() & 0xFF)); b.append(char(c.unicode() >> 8)); }
        QFile f(u16);
        f.open(QIODevice::WriteOnly);
        f.write(b);
    }
    int before = srv.chatBodies.size();
    TA::attach(p, u16);
    TA::input(p)->setPlainText(QStringLiteral("UTF16_ATTACH_Q"));
    TA::send(p, QStringLiteral("custom"));
    pumpUntil([&] { return srv.chatBodies.size() > before; }, 5000);
    settle(p);
    const QString got16 = srv.chatBodies.size() > before ? attachedText(srv.chatBodies.last()) : QString();
    EXPECT("UTF-16 attachment: request sent with the file", srv.chatBodies.size() > before && !got16.isEmpty());
    EXPECT("UTF-16 attachment: Hindi text arrives intact", got16 == hindi.trimmed() || got16 == hindi);

    // 2 + 25*k bytes: the 102400-byte cap lands inside a 3-byte letter.
    const QString big = ws + "/big-hindi.txt";
    QByteArray body("xx");
    const QByteArray unit = QString::fromUtf8("क्षत्रिय ").toUtf8();
    while (body.size() < 140 * 1024) body += unit;
    {
        QFile f(big);
        f.open(QIODevice::WriteOnly);
        f.write(body);
    }
    before = srv.chatBodies.size();
    // 100 KB of Hindi needs more than the default window for local models (4096 for a
    // plain Chat's first message) (the request would be refused, not sent): raise the Context limit.
    Config::instance().aiContextCap = 65536;
    TA::attach(p, big);
    TA::input(p)->setPlainText(QStringLiteral("BIG_ATTACH_Q"));
    TA::send(p, QStringLiteral("custom"));
    pumpUntil([&] { return srv.chatBodies.size() > before; }, 5000);
    settle(p);
    const QString gotBig = srv.chatBodies.size() > before ? attachedText(srv.chatBodies.last()) : QString();
    Config::instance().aiContextCap = 0;
    const QString whole = QString::fromUtf8(body);
    EXPECT("big attachment: request sent with the file", !gotBig.isEmpty());
    EXPECT("big attachment: capped at 100 KB", gotBig.toUtf8().size() <= 100 * 1024 && gotBig.size() > 1000);
    EXPECT("big attachment: no U+FFFD at the cut", !gotBig.contains(QChar(QChar::ReplacementCharacter)));
    EXPECT("big attachment: a clean prefix of the file (no split letter or conjunct)",
           whole.startsWith(gotBig) && !gotBig.isEmpty() &&
               gotBig.at(gotBig.size() - 1).combiningClass() != 9 &&
               !whole.at(gotBig.size()).isMark());
    TA::input(p)->clear();
}

// A UI language made up on the spot: every AIPanel string comes back
// wrapped in guillemets, so a translated string is told apart from English.
class BracketTranslator : public QTranslator {
public:
    QString translate(const char *context, const char *source, const char *,
                      int) const override {
        if (qstrcmp(context, "AIPanel") != 0) return QString();
        return QStringLiteral("«%1»").arg(QString::fromUtf8(source));
    }
    bool isEmpty() const override { return false; }
};

// The model box's state entries in a made-up language: no brackets and no
// English word, so only the entry itself can tell the panel what it means.
class StateTranslator : public QTranslator {
public:
    QString translate(const char *context, const char *source, const char *,
                      int) const override {
        if (qstrcmp(context, "AIPanel") != 0) return QString();
        if (qstrcmp(source, "(Ollama offline)") == 0) return QStringLiteral("【Ollama 不在线】");
        if (qstrcmp(source, "(detecting…)") == 0) return QStringLiteral("【正在查找】");
        return QString();
    }
    bool isEmpty() const override { return false; }
};

static void testModelStatesAreUiText(Config &cfg) {
    std::printf("S9: the model box's state entries are UI text\n");
    StateTranslator states;
    QCoreApplication::installTranslator(&states);
    cfg.aiBaseUrl = QStringLiteral("http://127.0.0.1:9");  // a closed port: no server answers
    {
        AIPanel panel;
        QComboBox *c = TA::combo(&panel);
        QPlainTextEdit *in = TA::input(&panel);
        std::printf("    model box: %s\n", c->currentText().toUtf8().constData());
        EXPECT("while detecting, the box says so in the UI language",
               c->currentText() == QStringLiteral("【正在查找】"));
        EXPECT("and the prompt explains it", !in->isEnabled() &&
               in->placeholderText() == QCoreApplication::translate("AIPanel",
                   "Detecting available models… "
                   "If this hangs, click ↻ Refresh or switch the backend dropdown."));
        pumpUntil([&] { return c->currentText() != QStringLiteral("【正在查找】"); }, 8000);
        std::printf("    model box: %s\n", c->currentText().toUtf8().constData());
        EXPECT("no server: the box says offline in the UI language",
               c->currentText() == QStringLiteral("【Ollama 不在线】"));
        EXPECT("the prompt stays off", !in->isEnabled());
        EXPECT("and tells how to start Ollama", in->placeholderText() ==
               QCoreApplication::translate("AIPanel",
                   "Ollama is offline. Open a terminal and run `ollama serve`, "
                   "then click ↻ Refresh above. Alternatively, switch the backend "
                   "dropdown to llama.cpp / OpenRouter / OpenAI / Azure to use a "
                   "different runner."));
    }
    QCoreApplication::removeTranslator(&states);
}

// The text of the user bubble in the chat. Each render deletes the old
// bubbles later (deleteLater); flushing those first leaves only live ones
// (the panel is never shown, so visibility says nothing). Empty unless
// exactly one bubble is live (each run starts from an empty history).
static QString lastBubble(AIPanel *p) {
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    const QList<QFrame *> pills = p->findChildren<QFrame *>(QStringLiteral("userPill"));
    QLabel *l = pills.size() == 1 ? pills.first()->findChild<QLabel *>() : nullptr;
    return l ? l->text() : QString();
}

struct QuickTurn {
    QByteArray body;      // the request body the fake server received
    QString history;      // ChatMessage::text of the user turn
    QString display;      // ChatMessage::displayText of the user turn
    QString bubble;       // what the chat shows
};

static QuickTurn runQuickAction(AIPanel *p, FakeOllama &srv, const QString &action,
                                const QString &ws) {
    QuickTurn t;
    TA::active(p).clear();
    p->setWorkspaceContext(QStringLiteral("QA_SELECTED = 42"), ws + "/qa.py", "Python",
                           QStringLiteral("QA_SELECTED = 42\n"), {}, ws, {});
    const int before = srv.chatBodies.size();
    TA::send(p, action);
    pumpUntil([&] { return srv.chatBodies.size() > before; }, 5000);
    settle(p);
    if (srv.chatBodies.size() > before) t.body = srv.chatBodies.at(before);
    for (const auto &m : TA::active(p))
        if (m.role == AIPanel::ChatMessage::User) {
            t.history = m.text;
            t.display = m.displayText;
        }
    t.bubble = lastBubble(p);
    return t;
}

static void testQuickActionBubbleLanguage(AIPanel *p, FakeOllama &srv, const QString &ws) {
    std::printf("S7: quick-action bubble in the UI language, English to the model\n");
    Config::instance().aiShareOpenFile = false;
    TA::setMode(p, 0);
    const QStringList actions = {"explain", "bugs", "refactor", "tests", "comment", "docs",
                                 "optimize", "translate", "fix-json", "fix-html", "fix-sql"};
    QHash<QString, QuickTurn> english;
    for (const QString &a : actions) english[a] = runQuickAction(p, srv, a, ws);
    // In the UI language the suite runs under (English by default): the model
    // always gets the English instruction; the bubble shows the UI language,
    // and a separate display text exists only where the two differ.
    const QString explainShown = QCoreApplication::translate("AIPanel", "Explain this code:");
    EXPECT("UI language: Explain bubble is the instruction in the UI language",
           english["explain"].bubble == explainShown + QLatin1String("\n\nQA_SELECTED = 42"));
    EXPECT("UI language: Explain history (sent to the model) is English",
           english["explain"].history == QLatin1String("Explain this code:\n\nQA_SELECTED = 42") &&
               english["explain"].body.contains("Explain this code"));
    bool englishNoSplit = true;
    for (const QString &a : actions)
        englishNoSplit = englishNoSplit && !english[a].body.isEmpty() &&
                         (english[a].display.isEmpty() ? english[a].bubble == english[a].history
                                                       : english[a].display == english[a].bubble);
    EXPECT("UI language: every action sent, display text only where the bubble is not English",
           englishNoSplit && english["explain"].display.isEmpty() ==
                                 (explainShown == QLatin1String("Explain this code:")));

    BracketTranslator pseudo;
    QCoreApplication::installTranslator(&pseudo);
    EXPECT("pseudo language installed (vacuity guard)",
           QCoreApplication::translate("AIPanel", "Refactor:") == QStringLiteral("«Refactor:»"));
    bool bodiesSame = true, historySame = true, bubblesTranslated = true, displayKept = true;
    for (const QString &a : actions) {
        const QuickTurn t = runQuickAction(p, srv, a, ws);
        if (t.body != english[a].body) {
            bodiesSame = false;
            std::printf("     %s: body differs\n", qPrintable(a));
        }
        if (t.history != english[a].history) {
            historySame = false;
            std::printf("     %s: history '%s'\n", qPrintable(a), qPrintable(t.history));
        }
        if (!t.bubble.startsWith(QChar(0x00AB)) || !t.bubble.contains(QLatin1String("QA_SELECTED = 42")) ||
            t.bubble == english[a].bubble) {
            bubblesTranslated = false;
            std::printf("     %s: bubble '%s'\n", qPrintable(a), qPrintable(t.bubble));
        }
        if (t.display != t.bubble) displayKept = false;
    }
    EXPECT("every request body byte-identical to English", bodiesSame);
    EXPECT("every history entry identical to English", historySame);
    EXPECT("every bubble shows the translated instruction plus the code", bubblesTranslated);
    EXPECT("the history entry keeps the shown text for re-rendering", displayKept);
    {
        const QuickTurn t = runQuickAction(p, srv, QStringLiteral("explain"), ws);
        EXPECT("Explain bubble text",
               t.bubble == QStringLiteral("«Explain this code:»\n\nQA_SELECTED = 42"));
        EXPECT("Fix SQL label keeps the format name",
               runQuickAction(p, srv, QStringLiteral("fix-sql"), ws).bubble.startsWith(
                   QStringLiteral("«Fix SQL (minimal change):»")));
    }

    // The next turn sends the quick-action turn back as history: English.
    runQuickAction(p, srv, QStringLiteral("explain"), ws);
    TA::input(p)->setPlainText(QStringLiteral("FOLLOW_UP"));
    const int before = srv.chatBodies.size();
    TA::send(p, QStringLiteral("custom"));
    pumpUntil([&] { return srv.chatBodies.size() > before; }, 5000);
    settle(p);
    const QByteArray follow = srv.chatBodies.size() > before ? srv.chatBodies.at(before) : QByteArray();
    EXPECT("follow-up request sent (vacuity guard)", follow.contains("FOLLOW_UP"));
    EXPECT("follow-up history carries the English instruction",
           follow.contains("Explain this code:") && !follow.contains("\xC2\xAB"));

    // Saved history keeps English text; reloaded, the bubble is still translated.
    TA::saveNow(p);
    const QByteArray saved = readFile(TA::historyPath(p));
    EXPECT("saved history: English text and the shown text",
           saved.contains("\"text\":\"Explain this code:") &&
               saved.contains("\"displayText\":\"\xC2\xAB" "Explain this code:"));
    QCoreApplication::removeTranslator(&pseudo);
    TA::input(p)->clear();
}

int main(int argc, char *argv[]) {
    // Isolate every config/history write from the real user profile.
    QTemporaryDir home;
    if (!home.isValid()) return 2;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", (home.path() + "/.config").toUtf8());
    qputenv("XDG_DATA_HOME", (home.path() + "/.local/share").toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", (home.path() + "/AppData/Roaming").toUtf8());
    qputenv("LOCALAPPDATA", (home.path() + "/AppData/Local").toUtf8());
    qputenv("USERPROFILE", home.path().toUtf8());
#endif
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    std::setvbuf(stdout, nullptr, _IONBF, 0);

    FakeOllama srv;
    if (!srv.start()) {
        std::printf("could not start fake server\n");
        return 2;
    }
    Config &cfg = Config::instance();
    cfg.aiDataMode = false;
    cfg.aiBackend = QStringLiteral("Ollama");
    cfg.aiBaseUrl = srv.url();
    cfg.aiShareOpenFile = false;

    QTemporaryDir ws;
    const QString wsPath = QDir(ws.path()).absolutePath();

    std::printf("=== AI panel chat + privacy (v0.1.133) ===\n");
    {
        AIPanel panel;
        pumpUntil([&] { return modelReady(&panel); }, 8000);
        EXPECT("fake server model listed (setup)", modelReady(&panel));

        testCloudSettingsGate(&panel);
        testNoModelKeepsHistory(&panel, wsPath);
        // Restore a selectable model for the remaining sections.
        TA::combo(&panel)->clear();
        TA::combo(&panel)->addItem(QStringLiteral("test-model"));
        TA::combo(&panel)->setEnabled(true);
        testSendWhileStreamingKeepsPartial(&panel, srv);
        testQuickActionPrivacy(&panel, srv, wsPath);
        testDataModeCsv(&panel, srv, wsPath);
        testQuickActionBubbleLanguage(&panel, srv, wsPath);
        settle(&panel);
        testAttachmentEncodingAndCap(&panel, srv, wsPath);
        settle(&panel);
    }
    testModelStatesAreUiText(cfg);

    std::printf("\n=== %d passed · %d failed ===\n", g_passed, g_failed);
    return g_failed == 0 ? 0 : 1;
}
