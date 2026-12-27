// SPDX-License-Identifier: GPL-3.0-or-later
//
// Big documents in the main window (v0.1.141).
//
//   1. View > Word Wrap and Zoom never turn wrap back on in a big tab (they
//      used to: a 30 MB CSV then froze the window for half a minute), and
//      the menu says why wrap stayed off.
//   2. Autosave keeps big unsaved buffers out of session.json (it held a
//      full copy: 200 MB of JSON, 2 s of GUI time per tick while typing):
//      session.json stays small, a tick costs little GUI time, and after a
//      crash (the window gone without closing) the buffers come back byte
//      for byte, with their encoding (UTF-8 BOM) and line endings (CRLF).
//   3. A modified file-backed tab is restored from its unsaved text alone:
//      the file is not read first (it was loaded and then thrown away).
//   4. An idle window rewrites neither config.json nor session.json (the
//      config was saved, with an fsync, on every autosave tick).

#include "mainwindow.h"
#include "editor.h"
#include "tabmanager.h"
#include "config.h"
#include "large_doc.h"
#include "session_snapshot.h"
#include "edit_journal.h"

#include <QAction>
#include <QApplication>
#include <QDateTime>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStatusBar>
#include <QTemporaryDir>
#include <QThread>

#include <Qsci/qsciscintilla.h>

#include <cstdio>

static int g_pass = 0, g_fail = 0;
#define EXPECT(label, cond)                                                                        \
    do {                                                                                           \
        if (cond) {                                                                                \
            ++g_pass;                                                                              \
            std::printf("  [PASS] %s\n", QByteArray(label).constData());                           \
        } else {                                                                                   \
            ++g_fail;                                                                              \
            std::printf("  [FAIL] %s\n", QByteArray(label).constData());                           \
        }                                                                                          \
        std::fflush(stdout);                                                                       \
    } while (0)

static constexpr qint64 MiB = NpLargeDoc::kMiB;

static bool writeFile(const QString &path, const QByteArray &bytes) {
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return false;
    return f.write(bytes) == bytes.size();
}

static QByteArray readFile(const QString &path) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return QByteArray();
    return f.readAll();
}

// The document exactly as Scintilla holds it.
static QByteArray docBytes(Editor *e) {
    const int len = int(e->SendScintilla(QsciScintillaBase::SCI_GETLENGTH));
    QByteArray b = e->bytes(0, len);
    b.truncate(len);
    return b;
}

static void pump(int ms) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        QApplication::processEvents(QEventLoop::AllEvents, 20);
        QThread::msleep(10);
    }
}

static QAction *actionNamed(MainWindow *mw, const char *name) {
    return mw->findChild<QAction *>(QString::fromLatin1(name));
}

static QAction *actionTexted(MainWindow *mw, const QString &text) {
    for (QAction *a : mw->findChildren<QAction *>())
        if (a->text() == text) return a;
    return nullptr;
}

// File > New (newFile() is private).
static Editor *newTab(MainWindow *mw, TabManager *tm) {
    QAction *a = actionTexted(mw, QObject::tr("&New"));
    if (!a) return nullptr;
    a->trigger();
    return tm->currentEditor();
}

static Editor *tabFor(TabManager *tm, const QString &path) {
    for (int i = 0; i < tm->count(); ++i)
        if (Editor *e = tm->editorAt(i))
            if (e->filePath() == path) return e;
    return nullptr;
}

int main(int argc, char *argv[]) {
    QTemporaryDir home;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", home.path().toUtf8());
    qputenv("XDG_DATA_HOME", home.path().toUtf8());
    qputenv("XDG_DOCUMENTS_DIR", home.path().toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", home.path().toUtf8());
    qputenv("USERPROFILE", home.path().toUtf8());
#endif
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("NOTEPATRA_NO_UPDATE_CHECK", "1");
    setvbuf(stdout, nullptr, _IONBF, 0);
    QApplication app(argc, argv);
    std::printf("=== test_large_session ===\n");

    const QString cfgDir = Config::appConfigDir();
    EXPECT("config written (wrap, completion, guides, edge on; 1 s autosave)",
           writeFile(cfgDir + "/config.json",
                     "{\"showWelcomeOnStartup\": false, \"autoSaveIntervalSec\": 1,"
                     " \"wordWrap\": true, \"autoComplete\": true, \"showIndentGuides\": true,"
                     " \"showEdge\": true}\n"));
    const QString sessionPath = cfgDir + "/session.json";

    QTemporaryDir files;
    // 17 MB UTF-8 BOM file with CRLF line ends, and a small one.
    const QString bigPath = QFileInfo(files.filePath("big.csv")).absoluteFilePath();
    QByteArray big = "\xEF\xBB\xBF";
    for (int i = 0; big.size() < NpLargeDoc::kLargeDocBytes + MiB; ++i)
        big += QByteArray::number(i) + ",\xe0\xa4\xa8\xe0\xa4\xae\xe0\xa4\xb8\xe0\xa5\x8d,value\r\n";
    EXPECT("big BOM + CRLF file written", writeFile(bigPath, big));
    const QString smallPath = QFileInfo(files.filePath("small.txt")).absoluteFilePath();
    writeFile(smallPath, "a short file\n");

    std::printf("\n-- 1. View > Word Wrap, Zoom, Preferences on a big tab\n");
    auto *mw = new MainWindow();
    mw->resize(1000, 700);
    mw->show();
    mw->runStartupNow();
    QApplication::processEvents();
    auto *tm = mw->findChild<TabManager *>();
    mw->openFile(smallPath);
    mw->openFile(bigPath);
    Editor *bigEd = tm ? tabFor(tm, bigPath) : nullptr;
    Editor *smallEd = tm ? tabFor(tm, smallPath) : nullptr;
    EXPECT("both files open", bigEd && smallEd);
    if (!bigEd || !smallEd) return 1;
    EXPECT("big tab opened without wrap", bigEd->wrapMode() == QsciScintilla::WrapNone);
    EXPECT("big tab: encoding UTF-8 BOM", bigEd->encoding() == "UTF-8 BOM");
    EXPECT("big tab: CRLF", bigEd->eolModeName().contains("CR LF"));
    QAction *wrap = actionNamed(mw, "viewWordWrap");
    EXPECT("View > Word Wrap found", wrap != nullptr);
    if (wrap) {
        wrap->setChecked(false);
        mw->statusBar()->clearMessage();
        wrap->setChecked(true);
        EXPECT("Word Wrap on: big tab stays unwrapped", bigEd->wrapMode() == QsciScintilla::WrapNone);
        EXPECT("Word Wrap on: small tab wraps", smallEd->wrapMode() == QsciScintilla::WrapWord);
        EXPECT("the status bar says why (\"" + mw->statusBar()->currentMessage().toUtf8() + "\")",
               mw->statusBar()->currentMessage().contains("Word wrap stays off"));
    }
    QAction *zoomIn = actionTexted(mw, QObject::tr("Zoom In"));
    QAction *zoomReset = actionTexted(mw, QObject::tr("Restore Default Zoom"));
    EXPECT("View > Zoom In found", zoomIn && zoomReset);
    if (zoomIn) zoomIn->trigger();
    EXPECT("after Zoom In: big tab still unwrapped", bigEd->wrapMode() == QsciScintilla::WrapNone);
    EXPECT("after Zoom In: no whole-document word scan",
           bigEd->autoCompletionSource() != QsciScintilla::AcsAll &&
               bigEd->autoCompletionSource() != QsciScintilla::AcsDocument);
    EXPECT("after Zoom In: no indent guides", !bigEd->indentationGuides());
    EXPECT("after Zoom In: no edge line", bigEd->edgeMode() == QsciScintilla::EdgeNone);
    if (zoomReset) zoomReset->trigger();
    EXPECT("after Zoom In: small tab still wraps", smallEd->wrapMode() == QsciScintilla::WrapWord);

    std::printf("\n-- 2. autosave with big unsaved buffers, then a crash\n");
    // Edit the big file at the top (CRLF kept), and two untitled buffers.
    bigEd->SendScintilla(QsciScintillaBase::SCI_GOTOPOS, 0UL);
    bigEd->insert(QStringLiteral("EDITED,ROW\r\n"));
    EXPECT("big tab modified", bigEd->isModified());
    const QByteArray bigExpected = docBytes(bigEd);
    Editor *untitled = newTab(mw, tm);
    EXPECT("File > New gives an untitled tab", untitled && untitled->filePath().isEmpty());
    if (!untitled) return 1;
    QString text;
    for (int i = 0; text.size() < 20 * MiB; ++i)
        text += QStringLiteral("line %1 \u0928\u092e\u0938\u094d\u0924\u0947 lorem ipsum\n").arg(i);
    untitled->setText(text);
    const QByteArray untitledExpected = docBytes(untitled);
    Editor *small2 = newTab(mw, tm);
    if (!small2 || small2 == untitled) return 1;
    small2->setText(QStringLiteral("small unsaved \u0928\u092e\u0938\u094d\u0924\u0947\r\nsecond\r\n"));
    const QByteArray small2Expected = docBytes(small2);
    text.clear();

    QElapsedTimer t;
    t.start();
    mw->saveSession();
    const qint64 tickMs = t.elapsed();
    std::printf("     GUI time of the tick with 37 MB of unsaved text: %lld ms\n", (long long)tickMs);
    EXPECT("an autosave tick with 37 MB of unsaved text takes < 400 ms of GUI time",
           tickMs < 400);
    mw->sessionSnapshots()->waitForWrites();
    pump(200);
    const qint64 sessionSize = QFileInfo(sessionPath).size();
    EXPECT("session.json written", sessionSize > 0);
    EXPECT("session.json stays small (" + QByteArray::number(sessionSize) + " bytes < 1 MB)",
           sessionSize > 0 && sessionSize < MiB);
    const QJsonArray tabs =
        QJsonDocument::fromJson(readFile(sessionPath)).object().value("tabs").toArray();
    // The edit journals hold the unsaved text (edit_journal.h): session.json
    // names them, and no snapshot copy of a big buffer is made.
    int snapshots = 0, journaled = 0;
    for (const QJsonValue &v : tabs) {
        if (v.toObject().contains("unsavedFile")) ++snapshots;
        if (!v.toObject().value("journal").toString().isEmpty()) ++journaled;
    }
    EXPECT("the three unsaved buffers are named by their journals (" +
               QByteArray::number(journaled) + "), no snapshot copies (" +
               QByteArray::number(snapshots) + ")",
           journaled == 3 && snapshots == 0);
    EditJournals *journals = mw->editJournals();
    if (!journals) return 1;
    const QString journalDir = journals->directory();
    auto journalText = [&](Editor *e) {
        journals->waitForWriter();
        NpJournal::Recovered rec;
        return NpJournal::recover(journalDir, journals->idFor(e), &rec) ? rec.doc : QByteArray();
    };

    // A second tick with nothing changed writes nothing.
    EXPECT("sentinel planted", writeFile(sessionPath, "SENTINEL"));
    t.restart();
    for (int i = 0; i < 5; ++i) mw->saveSession();
    EXPECT("5 unchanged ticks: < 50 ms (" + QByteArray::number(t.elapsed()) + ")", t.elapsed() < 50);
    EXPECT("unchanged ticks do not rewrite session.json", readFile(sessionPath) == "SENTINEL");

    // Typing: every key is in the journal a moment later, and a tick never
    // copies the big buffer. Ticks are called directly, keys come every
    // 100 ms, no events run in between.
    SessionSnapshots *snaps = mw->sessionSnapshots();
    journals->setQuietMs(300);
    qint64 worstTick = 0;
    bool copied = false;
    for (int i = 0; i < 25; ++i) {
        bigEd->SendScintilla(QsciScintillaBase::SCI_GOTOPOS, 0UL);
        bigEd->insert(QStringLiteral("k"));
        QThread::msleep(100);
        QElapsedTimer tick;
        tick.start();
        mw->saveSession();
        worstTick = qMax(worstTick, tick.elapsed());
        copied = copied || snaps->inFlight() > 0;
    }
    std::printf("     while typing: ticks <= %lld ms\n", (long long)worstTick);
    EXPECT("no snapshot copy while keys keep coming", !copied);
    EXPECT("a tick while typing costs < 50 ms of GUI time", worstTick < 50);
    EXPECT("every key is in the journal", journalText(bigEd) == docBytes(bigEd));
    // A pause: the journal takes its own copy (no longer needs the file).
    bigEd->SendScintilla(QsciScintillaBase::SCI_GOTOPOS, 0UL);
    bigEd->insert(QStringLiteral("P"));
    QElapsedTimer pause;
    pause.start();
    while (journals->statsFor(bigEd).copies == 0 && pause.elapsed() < 5000) pump(20);
    EXPECT("after a pause in typing the journal holds its own copy",
           journals->statsFor(bigEd).copies == 1 && !journals->statsFor(bigEd).fileBase);
    mw->saveSession();
    EXPECT("still no snapshot copy", snaps->inFlight() == 0);
    EXPECT("the journal on disk is the text after the pause",
           journalText(bigEd) == docBytes(bigEd));
    // An unsaved buffer with one 3 MB line of JSON (it went in through
    // setText, so it is not in long-line view yet).
    Editor *oneLine = newTab(mw, tm);
    if (!oneLine) return 1;
    QByteArray oneLineJson = "[";
    for (int i = 0; oneLineJson.size() < 3 * MiB; ++i)
        oneLineJson += "{\"id\":" + QByteArray::number(i) + ",\"name\":\"row\"},";
    oneLineJson.chop(1);
    oneLineJson += "]";
    oneLine->setText(QString::fromUtf8(oneLineJson));
    EXPECT("one-line JSON buffer: unsaved", oneLine->isModified());
    // Typing in the big tab again, then the session catches up.
    bigEd->SendScintilla(QsciScintillaBase::SCI_GOTOPOS, 0UL);
    bigEd->insert(QStringLiteral("X"));
    QThread::msleep(400);
    mw->saveSession();
    mw->sessionSnapshots()->waitForWrites();
    pump(200);
    EXPECT("an edit rewrites session.json", readFile(sessionPath).startsWith("{"));
    const QByteArray bigExpected2 = docBytes(bigEd);
    EXPECT("the edit is in the buffer", bigExpected2.startsWith("XPk"));

    // "Crash": the window goes away without closeEvent (no final save).
    delete mw;
    mw = nullptr;
#ifndef Q_OS_WIN
    // The file can no longer be read: restoring its unsaved text must not
    // need it (it used to be opened first, then overwritten).
    QFile::setPermissions(bigPath, QFileDevice::Permissions());
#endif

    std::printf("\n-- 3. restore after the crash\n");
    auto *mw2 = new MainWindow();
    mw2->resize(1000, 700);
    mw2->runStartupNow();
    QApplication::processEvents();
    auto *tm2 = mw2->findChild<TabManager *>();
    Editor *rb = tm2 ? tabFor(tm2, bigPath) : nullptr;
    EXPECT("big tab restored, still bound to its file", rb != nullptr);
    if (rb) {
        EXPECT("big tab: unsaved text byte for byte", docBytes(rb) == bigExpected2);
        EXPECT("big tab: still modified", rb->isModified());
        EXPECT("big tab: encoding UTF-8 BOM kept", rb->encoding() == "UTF-8 BOM");
        EXPECT("big tab: CRLF kept", rb->eolModeName().contains("CR LF"));
        EXPECT("big tab: restored without wrap", rb->wrapMode() == QsciScintilla::WrapNone);
        EXPECT("big tab: undo history empty", !rb->isUndoAvailable());
    }
    Editor *ru = nullptr, *rs = nullptr, *rj = nullptr;
    for (int i = 0; tm2 && i < tm2->count(); ++i) {
        Editor *e = tm2->editorAt(i);
        if (!e || !e->filePath().isEmpty()) continue;
        if (e->documentBytes().startsWith("[{\"id\":0,")) rj = e;
        else if (e->length() > MiB) ru = e;
        else if (e->length() > 0) rs = e;
    }
    EXPECT("one-line JSON buffer restored in long-line view (not one 3 MB line)",
           rj && rj->isLongLineView());
    EXPECT("one-line JSON buffer: its own text byte for byte",
           rj && rj->documentBytes() == oneLineJson);
    EXPECT("one-line JSON buffer: still unsaved", rj && rj->isModified());
    EXPECT("20 MB untitled buffer restored byte for byte", ru && docBytes(ru) == untitledExpected);
    EXPECT("20 MB untitled buffer: modified", ru && ru->isModified());
    EXPECT("small untitled buffer restored byte for byte", rs && docBytes(rs) == small2Expected);
#ifndef Q_OS_WIN
    QFile::setPermissions(bigPath, QFileDevice::ReadOwner | QFileDevice::WriteOwner);
#endif
    if (rb) {
        EXPECT("the restored big tab saves", rb->saveFile());
        EXPECT("saved bytes: BOM + the unsaved text, CRLF kept",
               readFile(bigPath) == QByteArray("\xEF\xBB\xBF") + bigExpected2);
    }

    std::printf("\n-- 4. an idle window writes nothing\n");
    pump(2500);  // let the restore's own session write happen
    const QString cfgPath = cfgDir + "/config.json";
    const QDateTime cfgTime = QFileInfo(cfgPath).lastModified();
    const QDateTime sessionTime = QFileInfo(sessionPath).lastModified();
    EXPECT("config.json and session.json exist", cfgTime.isValid() && sessionTime.isValid());
    pump(3500);  // three autosave ticks
    EXPECT("idle ticks left config.json alone (same modification time)",
           QFileInfo(cfgPath).lastModified() == cfgTime);
    EXPECT("idle ticks left session.json alone (same modification time)",
           QFileInfo(sessionPath).lastModified() == sessionTime);

#ifndef Q_OS_WIN
    std::printf("\n-- 5. a journal or snapshot that cannot be written goes inline\n");
    const QString recDir = mw2->sessionSnapshots()->directory();
    EXPECT("recovery folder known", !recDir.isEmpty() && QFileInfo(recDir).isDir());
    Editor *odd = newTab(mw2, tm2);
    if (odd && !recDir.isEmpty()) {
        QString t2;
        for (int i = 0; t2.size() < 2 * MiB; ++i) t2 += QStringLiteral("unsaved line %1\n").arg(i);
        QFile::setPermissions(recDir, QFileDevice::ReadOwner | QFileDevice::ExeOwner);
        odd->setText(t2);
        const QByteArray oddExpected = docBytes(odd);
        if (EditJournals *j2 = mw2->editJournals()) j2->waitForWriter();
        pump(100);
        EXPECT("its journal could not be written (vacuity guard)",
               mw2->editJournals() && mw2->editJournals()->idFor(odd).isEmpty());
        mw2->saveSession();
        mw2->sessionSnapshots()->waitForWrites();
        pump(300);
        QFile::setPermissions(recDir, QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                                          QFileDevice::ExeOwner);
        bool inlined = false;
        const QJsonArray t3 =
            QJsonDocument::fromJson(readFile(sessionPath)).object().value("tabs").toArray();
        for (const QJsonValue &v : t3)
            if (v.toObject().value("unsavedContent").toString().toUtf8() == oddExpected)
                inlined = true;
        EXPECT("the 2 MB text is inside session.json instead", inlined);
    }
#endif

    std::printf("\n-- 6. a long-line view's snapshot is the file's own text\n");
    {
        // One 3 MB line of JSON: it opens in pieces, with cuts on screen.
        QByteArray json = "[";
        for (int i = 0; json.size() < 3 * MiB; ++i)
            json += "{\"id\":" + QByteArray::number(i) + ",\"name\":\"row\"},";
        json.chop(1);
        json += "]\n";
        const QString jsonPath = QFileInfo(files.filePath("one-line.json")).absoluteFilePath();
        EXPECT("one-line JSON written", writeFile(jsonPath, json));
        Editor view;
        EXPECT("it opens", view.loadFile(jsonPath));
        EXPECT("in long-line view, with cuts on screen (vacuity guard)",
               view.isLongLineView() && view.length() > json.size());
        SessionSnapshots s2;
        QTemporaryDir snapDir;
        s2.setDirectory(snapDir.path());
        const QJsonObject entry = s2.entryFor(&view, true);
        QByteArray snap;
        EXPECT("snapshot written",
               SessionSnapshots::read(snapDir.path(), entry.value("unsavedFile").toString(), &snap));
        EXPECT("the snapshot has no display cuts: the file byte for byte", snap == json);
        EXPECT("and its recorded size is the file's",
               qint64(entry.value("unsavedBytes").toDouble()) == json.size());
    }
    delete mw2;

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
