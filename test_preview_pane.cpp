// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_preview_pane — integration test for the Preview side pane, driving a
// real MainWindow under QT_QPA_PLATFORM=offscreen:
//   a. pane hidden at startup; the main splitter still has exactly 3 children
//   b. Markdown render + 250 ms debounced live refresh
//   c. non-previewable tab -> placeholder; switching back re-renders
//   d. .ipynb notebook view        e. .html view
//   f. SQL notebook: scratch SQLite persists across cells; error cell
//   g. saved connection with "Allow writes" OFF rejects a mutation
//   h. toggling the pane off leaves the editor tabs intact
//   i. AI dock opens beside a visible preview
//   j. theme switches (Dark / Monokai / Light) re-render the pane
//   k. Ctrl+Return runs the SQL cell at the cursor only inside the editor tabs
//   l. results kept per document / per cell; edits keep a stale result
//   m. Save As and language changes refresh the pane
//   n. Ctrl+Shift+Return runs and advances; View-menu entries
//   o. result grid TSV copy; NULL rendering (Qt SQL + DuckDB)
//   p. plain .sql without -- %% runs the statement under the cursor
//   q. (WebEngine) HTML preview makes no network connections
//   r. HTML: Open in browser button (saved / modified / untitled / Save As), basic-vs-full hint
//   z. Stop / injected timeout free the UI on SQLite; exit not blocked

#include "shortcut_hints.h"
#include "mainwindow.h"
#include "aipanel.h"
#include "dbconnections.h"
#ifdef NOTEPATRA_HAVE_DUCKDB
#include "duckdb_client.h"
#endif
#include "editor.h"
#include "preview_pane.h"
#include "sql_notebook.h"

#include <QAction>
#include <QApplication>
#include <QCheckBox>
#include <QClipboard>
#include <QComboBox>
#include <QDesktopServices>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QHostAddress>
#include <QLabel>
#include <QMenu>
#include <QSplitter>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QTabWidget>
#include <QTableWidget>
#include <QTcpServer>
#include <QTcpSocket>
#include <QTemporaryDir>
#include <QTest>
#include <QTextBrowser>
#include <QTextDocument>
#include <QThreadPool>
#include <QToolButton>
#include <QUrl>
#include <QVariant>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <thread>

static int g_passed = 0;
static int g_failed = 0;

// Registered as the file: URL handler so "Open in browser" never starts a real browser.
class UrlCatcher : public QObject {
    Q_OBJECT
public:
    QList<QUrl> urls;
public slots:
    void open(const QUrl &url) { urls.append(url); }
};

#define EXPECT_TRUE(label, cond) \
    do { \
        if (cond) { ++g_passed; std::printf("  [PASS] %s\n", label); } \
        else { ++g_failed; std::printf("  [FAIL] %s\n", label); } \
        std::fflush(stdout); \
    } while (0)

// A wedged run (or an exit blocked by a still-running worker) fails fast instead of hanging ctest.
static std::atomic<bool> g_mainDone{false};
static void startWatchdog() {
    std::thread([]() {
        using clock = std::chrono::steady_clock;
        const auto start = clock::now();
        auto doneAt = clock::time_point();
        for (;;) {
            std::this_thread::sleep_for(std::chrono::milliseconds(200));
            const auto now = clock::now();
            if (g_mainDone.load()) {
                if (doneAt == clock::time_point()) doneAt = now;
                if (now - doneAt > std::chrono::seconds(20)) {
                    std::printf("WATCHDOG: process exit blocked for 20 s\n");
                    std::fflush(stdout);
                    std::_Exit(4);
                }
            } else if (now - start > std::chrono::seconds(170)) {
                std::printf("WATCHDOG: test exceeded 170 s\n");
                std::fflush(stdout);
                std::_Exit(3);
            }
        }
    }).detach();
}

static QString writeFile(const QString &dir, const QString &name, const QByteArray &content) {
    const QString path = QDir(dir).absoluteFilePath(name);
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Truncate)) return {};
    f.write(content);
    return path;
}

static QAction *findActionByText(QWidget *root, const QString &prefix) {
    for (QAction *a : root->findChildren<QAction *>())
        if (a->text().startsWith(prefix)) return a;
    return nullptr;
}

static QAction *findActionByShortcut(QWidget *root, const QKeySequence &seq) {
    for (QAction *a : root->findChildren<QAction *>())
        if (a->shortcut() == seq) return a;
    return nullptr;
}

// Theme actions carry a stable objectName ("theme" + config key); the menu
// text is translated.
static QAction *findThemeAction(QWidget *root, const QString &name) {
    return root->findChild<QAction *>(QStringLiteral("theme") + name);
}

// UI text in the UI language (English when no language is installed),
// translated from the same source string the widget's tr() uses.
static QString pp(const char *src) { return QCoreApplication::translate("PreviewPane", src); }
static QString nbt(const char *src) { return QCoreApplication::translate("SqlNotebookWidget", src); }
static QString mwt(const char *src) { return QCoreApplication::translate("MainWindow", src); }
// The text before %1 in a translated "...%1..." string.
static QString before1(const QString &s) { return s.section(QStringLiteral("%1"), 0, 0); }

static QTabWidget *tabsOf(QWidget *w) {
    for (QWidget *p = w; p; p = p->parentWidget())
        if (auto *t = qobject_cast<QTabWidget *>(p)) return t;
    return nullptr;
}

static bool waitIdle(SqlNotebookWidget *nb, int capMs = 10000) {
    QElapsedTimer t;
    t.start();
    while (nb->isBusy() && t.elapsed() < capMs) QTest::qWait(20);
    return !nb->isBusy();
}

static int tabIndexForPath(QTabWidget *tabs, const QString &path) {
    for (int i = 0; i < tabs->count(); ++i)
        if (auto *ed = qobject_cast<Editor *>(tabs->widget(i)))
            if (ed->filePath() == path) return i;
    return -1;
}

static QStringList sqliteTables(const QString &path) {
    QStringList tables;
    {
        QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("probe"));
        db.setDatabaseName(path);
        if (db.open()) tables = db.tables();
        db.close();
    }
    QSqlDatabase::removeDatabase(QStringLiteral("probe"));
    return tables;
}

static const char *kNotebook = R"NB({
 "nbformat": 4, "nbformat_minor": 5,
 "metadata": {"language_info": {"name": "python"}},
 "cells": [
  {"cell_type": "markdown", "metadata": {}, "source": ["# Notebook Cell Heading\n", "text"]},
  {"cell_type": "code", "execution_count": 1, "metadata": {}, "source": ["print('hello')"],
   "outputs": [{"output_type": "stream", "name": "stdout", "text": ["hello from stdout\n"]}]}
 ]
})NB";

int main(int argc, char *argv[]) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    startWatchdog();
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QTemporaryDir cfgDir;
    qputenv("XDG_CONFIG_HOME", cfgDir.path().toUtf8());
    qputenv("XDG_DATA_HOME", cfgDir.path().toUtf8());
#ifdef Q_OS_WIN
    // Config::appConfigDir() reads APPDATA on Windows; without this every test shares one config.
    qputenv("APPDATA",     cfgDir.path().toUtf8());
    qputenv("USERPROFILE", cfgDir.path().toUtf8());
#endif
    qputenv("HOME", cfgDir.path().toUtf8());
    QApplication app(argc, argv);

    QTemporaryDir work;
    const QString mdPath = writeFile(work.path(), "readme.md", "# Hello Preview\n\nFirst para.\n");
    const QString pyPath = writeFile(work.path(), "script.py", "print('x')\n");
    const QString nbPath = writeFile(work.path(), "analysis.ipynb", kNotebook);
    const QString htmlPath = writeFile(work.path(), "page.html",
                                       "<html><body><h1>Html Heading</h1><p>para</p></body></html>\n");
    const QString sqlPath = writeFile(work.path(), "cells.sql",
                                      "create table t(x int);\n"
                                      "-- %%\n"
                                      "insert into t values (1),(2),(3);\n"
                                      "-- %%\n"
                                      "select count(*) as n from t;\n");
    if (mdPath.isEmpty() || sqlPath.isEmpty()) {
        std::printf("FAIL - could not write fixtures\n");
        return 2;
    }

    std::printf("=== test_preview_pane ===\n");
    MainWindow mw;
    mw.resize(1400, 900);
    mw.show();
    mw.runStartupNow();
    QApplication::processEvents();
    mw.activateWindow();
    (void)QTest::qWaitForWindowActive(&mw, 2000);

    auto *pane = mw.findChild<PreviewPane *>();
    QAction *previewAct = mw.findChild<QAction *>(QStringLiteral("actPreviewPane"));
    if (!pane || !previewAct) {
        std::printf("  [FAIL] preview pane / action not found\n=== ABORTED ===\n");
        return 1;
    }
    SqlNotebookWidget *nb = pane->sqlNotebook();

    // ── a ──
    std::printf("-- a: startup layout --\n");
    EXPECT_TRUE("a: pane hidden at startup", !pane->isVisible());
    EXPECT_TRUE("a: action text and shortcut",
                previewAct->text() == mwt("Preview Pane") &&
                    previewAct->shortcut() == QKeySequence("Ctrl+Shift+V") && previewAct->isCheckable());
    QSplitter *mainSplit = nullptr;
    for (AIPanel *p : mw.findChildren<AIPanel *>()) {
        for (QWidget *w = p; w && !mainSplit; w = w->parentWidget()) {
            auto *sp = qobject_cast<QSplitter *>(w->parentWidget());
            if (!sp) continue;
            for (int i = 0; i < sp->count(); ++i)
                if (sp->widget(i)->findChild<QTabWidget *>() && sp->widget(i)->findChild<PreviewPane *>())
                    mainSplit = sp;
        }
        if (mainSplit) break;
    }
    EXPECT_TRUE("a: main splitter located via the AI dock's parent chain", mainSplit != nullptr);
    EXPECT_TRUE("a: main splitter still has exactly 3 children", mainSplit && mainSplit->count() == 3);
    EXPECT_TRUE("a: index 0 is the editor group holding tabs + preview",
                mainSplit && qobject_cast<QSplitter *>(mainSplit->widget(0)) &&
                    mainSplit->widget(0)->findChild<PreviewPane *>() == pane);

    // ── b ──
    std::printf("-- b: markdown --\n");
    mw.openFile(mdPath);
    QApplication::processEvents();
    Editor *mdEd = mw.currentEditor();
    QTabWidget *tabs = tabsOf(mdEd);
    previewAct->trigger();
    QTest::qWait(50);
    EXPECT_TRUE("b: action checked + pane visible", previewAct->isChecked() && pane->isVisible());
    EXPECT_TRUE("b: mode Markdown", pane->mode() == PreviewPane::Mode::Markdown);
    EXPECT_TRUE("b: browser shows the heading",
                pane->browser()->toPlainText().contains(QLatin1String("Hello Preview")));
    EXPECT_TRUE("b: header names the file", pane->headerText().contains(QLatin1String("readme.md")));
    if (mdEd) mdEd->append(QStringLiteral("\n\nSecond para"));
    EXPECT_TRUE("b: not re-rendered synchronously (debounced)",
                !pane->browser()->toPlainText().contains(QLatin1String("Second para")));
    QTest::qWait(400);
    EXPECT_TRUE("b: live refresh after debounce",
                pane->browser()->toPlainText().contains(QLatin1String("Second para")));

    // ── c ──
    std::printf("-- c: tab switching --\n");
    mw.openFile(pyPath);
    QTest::qWait(30);
    EXPECT_TRUE("c: pane still visible on .py tab", pane->isVisible());
    EXPECT_TRUE("c: mode None on .py tab", pane->mode() == PreviewPane::Mode::None);
    EXPECT_TRUE("c: placeholder shown", pane->placeholder()->isVisible() &&
                pane->placeholder()->text() ==
                    pp("Preview shows Markdown, HTML, Jupyter notebooks (.ipynb) and SQL notebooks "
                       "(cells separated by -- %%)."));
    if (tabs) tabs->setCurrentIndex(tabIndexForPath(tabs, mdPath));
    QTest::qWait(30);
    EXPECT_TRUE("c: back on .md -> Markdown again", pane->mode() == PreviewPane::Mode::Markdown &&
                pane->browser()->isVisible() &&
                pane->browser()->toPlainText().contains(QLatin1String("Second para")));

    // ── d ──
    std::printf("-- d: notebook --\n");
    mw.openFile(nbPath);
    QTest::qWait(30);
    EXPECT_TRUE("d: mode Notebook", pane->mode() == PreviewPane::Mode::Notebook);
    EXPECT_TRUE("d: markdown cell heading rendered",
                pane->browser()->toPlainText().contains(QLatin1String("Notebook Cell Heading")));
    EXPECT_TRUE("d: stream output rendered",
                pane->browser()->toPlainText().contains(QLatin1String("hello from stdout")));

    // ── e ──
    std::printf("-- e: html --\n");
    mw.openFile(htmlPath);
    QTest::qWait(30);
    EXPECT_TRUE("e: mode Html", pane->mode() == PreviewPane::Mode::Html);
#ifndef NOTEPATRA_WITH_WEBENGINE
    EXPECT_TRUE("e: Lite renders HTML in the text browser",
                pane->browser()->toPlainText().contains(QLatin1String("Html Heading")) &&
                    !pane->browser()->toPlainText().contains(QLatin1String("<h1>")));
#endif
    {
        // A relative <img> beside the file must resolve (search path = the file's folder).
        const QByteArray png = QByteArray::fromBase64(
            "iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mNk+M9QDwADhgGAWjR9awAAAABJRU5ErkJggg==");
        writeFile(work.path(), QStringLiteral("logo.png"), png);
        const QString relPath = writeFile(work.path(), QStringLiteral("rel.html"),
            "<html><body><h1>Rel Heading</h1><p><img src='logo.png' alt='pic'></p></body></html>");
        mw.openFile(relPath);
        QTest::qWait(30);
        EXPECT_TRUE("e: second html file previewed", pane->mode() == PreviewPane::Mode::Html);
#ifndef NOTEPATRA_WITH_WEBENGINE
        const QVariant img = pane->browser()->document()->resource(QTextDocument::ImageResource,
                                                                   QUrl(QStringLiteral("logo.png")));
        EXPECT_TRUE("e: relative image resolved against the file's folder (Lite browser)", img.isValid());
#endif
    }

    // ── f ──
    std::printf("-- f: SQL notebook, scratch SQLite --\n");
    mw.openFile(sqlPath);
    QTest::qWait(30);
    Editor *sqlEd = mw.currentEditor();
    EXPECT_TRUE("f: mode SqlNotebook", pane->mode() == PreviewPane::Mode::SqlNotebook);
    EXPECT_TRUE("f: 3 cells", nb->cellCount() == 3);
    EXPECT_TRUE("f: scratch SQLite selected",
                nb->connectionCombo()->currentText() == nbt("Scratch (SQLite, temporary)"));
    EXPECT_TRUE("f: allow writes forced on for scratch",
                nb->allowWritesBox()->isChecked() && !nb->allowWritesBox()->isEnabled());
    for (int i = 0; i < 3; ++i) {
        nb->runCell(i);
        if (i == 0) EXPECT_TRUE("f: busy while the first cell runs", nb->isBusy());
        EXPECT_TRUE("f: cell finished within 10 s", waitIdle(nb));
    }
    QTableWidget *t2 = nb->resultTableAt(2);
    const bool persisted = t2 && t2->rowCount() == 1 && t2->columnCount() == 1 && t2->item(0, 0) &&
                           t2->item(0, 0)->text() == QLatin1String("3") &&
                           t2->horizontalHeaderItem(0)->text() == QLatin1String("n");
    EXPECT_TRUE("f: cell 3 sees rows created by cells 1-2 (n == 3)", persisted);
    if (!persisted) {
        std::printf("     status[0]=%s | status[1]=%s | status[2]=%s\n",
                    qPrintable(nb->statusTextAt(0)), qPrintable(nb->statusTextAt(1)),
                    qPrintable(nb->statusTextAt(2)));
        std::printf("\n=== %d passed, %d failed (aborted after f) ===\n", g_passed, g_failed);
        return 1;
    }
    sqlEd->append(QStringLiteral("\n-- %%\nselect * from nonexistent;\n"));
    QTest::qWait(400);
    EXPECT_TRUE("f: appended cell -> 4 cells", nb->cellCount() == 4);
    EXPECT_TRUE("f: results of unchanged cells survive the edit",
                nb->resultTableAt(2) && nb->resultTableAt(2)->isVisibleTo(nb) &&
                    nb->resultTableAt(2)->item(0, 0) &&
                    nb->resultTableAt(2)->item(0, 0)->text() == QLatin1String("3"));
    nb->runCell(3);
    EXPECT_TRUE("f: error cell finished", waitIdle(nb));
    EXPECT_TRUE("f: error reported in status", nb->statusTextAt(3).startsWith(before1(nbt("Error: %1"))) &&
                nb->statusTextAt(3).contains(QLatin1String("nonexistent")));

    // ── g ──
    std::printf("-- g: saved connection, writes off --\n");
    const QString savedDb = QDir(work.path()).absoluteFilePath("saved.sqlite");
    {
        QSqlDatabase db = QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"), QStringLiteral("seed"));
        db.setDatabaseName(savedDb);
        if (db.open()) QSqlQuery(db).exec(QStringLiteral("create table keep(a int)"));
        db.close();
    }
    QSqlDatabase::removeDatabase(QStringLiteral("seed"));
    DbConnections::Record rec;
    rec.name = QStringLiteral("Notebook Saved Test");
    rec.driver = QStringLiteral("QSQLITE");
    rec.database = savedDb;
    EXPECT_TRUE("g: saved connection written", DbConnections::saveAll({rec}));
    nb->refreshConnections();
    const int savedIdx = nb->connectionCombo()->findText(rec.name);
    EXPECT_TRUE("g: saved connection listed", savedIdx >= 0);
    nb->connectionCombo()->setCurrentIndex(savedIdx);
    EXPECT_TRUE("g: allow writes defaults OFF and is editable",
                !nb->allowWritesBox()->isChecked() && nb->allowWritesBox()->isEnabled());
    sqlEd->append(QStringLiteral("\n-- %%\ncreate table z(a int);\n"));
    pane->refreshNow();
    const int zCell = nb->cellCount() - 1;
    nb->runCell(zCell);
    EXPECT_TRUE("g: mutation cell finished", waitIdle(nb));
    EXPECT_TRUE("g: read-only rejection reported",
                nb->statusTextAt(zCell) ==
                    nbt("Error: read-only connection. This statement changes data or is not a "
                        "single statement; tick \"Allow writes\" to run it."));
    const QStringList savedTables = sqliteTables(savedDb);
    EXPECT_TRUE("g: saved database has no table z", savedTables.contains(QLatin1String("keep")) &&
                !savedTables.contains(QLatin1String("z")));
    nb->connectionCombo()->setCurrentIndex(0);
    EXPECT_TRUE("g: back on scratch, writes forced on again",
                nb->allowWritesBox()->isChecked() && !nb->allowWritesBox()->isEnabled());

    // ── h ──
    std::printf("-- h: toggle off --\n");
    sqlEd->setFocus();
    QTest::keyClick(sqlEd, Qt::Key_V, Qt::ControlModifier | Qt::ShiftModifier);
    QTest::qWait(30);
    EXPECT_TRUE("h: Ctrl+Shift+V in the editor hides the pane, action unchecked",
                !pane->isVisible() && !previewAct->isChecked());
    EXPECT_TRUE("h: editor tabs still visible", tabs && tabs->isVisible());
    EXPECT_TRUE("h: current editor visible and still parented under the tabs",
                mw.currentEditor() && mw.currentEditor()->isVisible() && tabsOf(mw.currentEditor()) == tabs);
    QTest::qWait(50);
    {
        QWidget *group = mainSplit ? mainSplit->widget(0) : nullptr;
        EXPECT_TRUE("h: editor group spans the main splitter after the pane hides",
                    group && mainSplit && group->width() >= mainSplit->width() - 8);
        EXPECT_TRUE("h: tabs reclaim the whole editor group after the pane hides",
                    tabs && group && tabs->width() >= group->width() - 8);
        std::printf("     widths: main=%d group=%d tabs=%d\n", mainSplit ? mainSplit->width() : -1,
                    group ? group->width() : -1, tabs ? tabs->width() : -1);
    }

    // ── i ──
    std::printf("-- i: AI dock beside preview --\n");
    previewAct->trigger();
    QTest::qWait(30);
    QAction *aiToggle = findActionByShortcut(&mw, Shortcuts::aiAssistant().first());
    EXPECT_TRUE("i: AI Assistant action found", aiToggle != nullptr);
    if (aiToggle) aiToggle->trigger();
    QTest::qWait(60);
    EXPECT_TRUE("i: AI dock visible", mw.isAiDockVisible());
    EXPECT_TRUE("i: editor tabs still visible", tabs && tabs->isVisible());
    EXPECT_TRUE("i: preview still visible", pane->isVisible());
    EXPECT_TRUE("i: main splitter still 3 children", mainSplit && mainSplit->count() == 3);
    mw.setAiDockVisible(false);
    QTest::qWait(30);
    EXPECT_TRUE("i: AI dock closed", !mw.isAiDockVisible());

    // ── j ──
    std::printf("-- j: theme changes --\n");
    if (tabs) tabs->setCurrentIndex(tabIndexForPath(tabs, mdPath));
    QTest::qWait(30);
    const struct { const char *name; const char *bg; } themes[] = {
        {"Dark", "#1e1e1e"}, {"Monokai", "#272822"}, {"Light", "#ffffff"}};
    for (const auto &th : themes) {
        QAction *a = findThemeAction(&mw, QString::fromLatin1(th.name));
        if (a) a->trigger();
        QTest::qWait(30);
        const QString label = QStringLiteral("j: %1 applied, pane re-rendered with its background").arg(th.name);
        EXPECT_TRUE(qPrintable(label),
                    a && pane->isVisible() && pane->mode() == PreviewPane::Mode::Markdown &&
                        pane->browser()->toPlainText().contains(QLatin1String("Hello Preview")) &&
                        pane->browser()->styleSheet().contains(QLatin1String(th.bg)));
    }

    // ── k ──
    std::printf("-- k: Ctrl+Return --\n");
    if (tabs) tabs->setCurrentIndex(tabIndexForPath(tabs, sqlPath));
    QTest::qWait(30);
    sqlEd->append(QStringLiteral("\n-- %%\nselect 42 as answer;\n"));
    pane->refreshNow();
    const int answerCell = nb->cellCount() - 1;
    sqlEd->setCursorPosition(sqlEd->lines() - 2, 0);
    sqlEd->setFocus();
    QTest::keyClick(sqlEd, Qt::Key_Return, Qt::ControlModifier);
    const bool startedByKey = nb->isBusy();
    waitIdle(nb);
    QTableWidget *ta = nb->resultTableAt(answerCell);
    EXPECT_TRUE("k: Ctrl+Return in the SQL editor ran the cell at the cursor",
                startedByKey && ta && ta->item(0, 0) && ta->item(0, 0)->text() == QLatin1String("42"));

    // Ctrl+Return must stay an ordinary key everywhere else.
    struct KeyProbe : QObject {
        int hits = 0;
        bool eventFilter(QObject *, QEvent *e) override {
            if (e->type() == QEvent::KeyPress) {
                auto *ke = static_cast<QKeyEvent *>(e);
                if (ke->key() == Qt::Key_Return && (ke->modifiers() & Qt::ControlModifier)) ++hits;
            }
            return false;
        }
    };
    if (tabs) tabs->setCurrentIndex(tabIndexForPath(tabs, pyPath));
    QTest::qWait(30);
    Editor *pyEd = mw.currentEditor();
    KeyProbe probe;
    pyEd->installEventFilter(&probe);
    pyEd->setFocus();
    previewAct->trigger();  // pane off: baseline
    QTest::qWait(20);
    pyEd->setCursorPosition(0, 0);
    const QString beforeHidden = pyEd->text();
    QTest::keyClick(pyEd, Qt::Key_Return, Qt::ControlModifier);
    const QString deltaHidden = pyEd->text();
    pyEd->setText(beforeHidden);
    previewAct->trigger();  // pane on, non-SQL tab
    QTest::qWait(20);
    pyEd->setFocus();
    pyEd->setCursorPosition(0, 0);
    QTest::keyClick(pyEd, Qt::Key_Return, Qt::ControlModifier);
    const QString deltaShown = pyEd->text();
    pyEd->removeEventFilter(&probe);
    std::printf("     (Ctrl+Return in a .py editor %s the text)\n",
                deltaHidden == beforeHidden ? "does not change" : "changes");
    EXPECT_TRUE("k: Ctrl+Return reaches a non-SQL editor (not swallowed) with pane hidden and shown",
                probe.hits == 2);
    EXPECT_TRUE("k: non-SQL editor behaves identically with the pane shown", deltaShown == deltaHidden);
    EXPECT_TRUE("k: no notebook run from a non-SQL tab", !nb->isBusy());
    pyEd->setText(beforeHidden);

    // With focus inside the AI dock the notebook must not run.
    if (tabs) tabs->setCurrentIndex(tabIndexForPath(tabs, sqlPath));
    QTest::qWait(30);
    sqlEd->append(QStringLiteral("\n-- %%\nselect 7 as seven;\n"));
    pane->refreshNow();
    const int sevenCell = nb->cellCount() - 1;
    sqlEd->setCursorPosition(sqlEd->lines() - 2, 0);
    mw.setAiDockVisible(true);
    QTest::qWait(60);
    // Offline CI has no Ollama, so the chat input is DISABLED ("(Ollama offline)")
    // and setFocus on it is a no-op. The guard only needs focus somewhere inside
    // the panel, so fall back to any enabled, focusable child. Poll: the hand-off
    // is asynchronous under offscreen Qt.
    AIPanel *dockPanel = nullptr;
    QWidget *focus = nullptr;
    bool focusInAi = false;
    for (int tries = 0; tries < 60 && !focusInAi; ++tries) {
        if (!dockPanel)
            for (AIPanel *p : mw.findChildren<AIPanel *>())
                if (p->isVisible()) dockPanel = p;
        if (dockPanel) {
            QApplication::setActiveWindow(&mw);
            dockPanel->focusInput();
            focus = QApplication::focusWidget();
            if (!(focus && dockPanel->isAncestorOf(focus))) {
                for (QWidget *w : dockPanel->findChildren<QWidget *>()) {
                    if (w->isVisible() && w->isEnabled() && (w->focusPolicy() & Qt::TabFocus)) {
                        w->setFocus(Qt::OtherFocusReason);
                        if (QApplication::focusWidget() == w) break;
                    }
                }
            }
        }
        QTest::qWait(50);
        focus = QApplication::focusWidget();
        focusInAi = focus && dockPanel && dockPanel->isAncestorOf(focus);
    }
    if (focus) std::printf("     (focus widget: %s)\n", focus->metaObject()->className());
    EXPECT_TRUE("k: focus is inside the AI panel", focusInAi);
    if (focusInAi) QTest::keyClick(focus, Qt::Key_Return, Qt::ControlModifier);
    EXPECT_TRUE("k: Ctrl+Return in the AI panel did not start a notebook run",
                !nb->isBusy() && nb->statusTextAt(sevenCell).isEmpty());
    mw.setAiDockVisible(false);
    QTest::qWait(30);

    // Pane hidden + SQL tab: the shortcut is disabled and the key reaches the editor.
    previewAct->trigger();
    QTest::qWait(20);
    KeyProbe probe2;
    sqlEd->installEventFilter(&probe2);
    sqlEd->setFocus();
    sqlEd->setCursorPosition(sqlEd->lines() - 2, 0);
    QTest::keyClick(sqlEd, Qt::Key_Return, Qt::ControlModifier);
    sqlEd->removeEventFilter(&probe2);
    EXPECT_TRUE("k: pane hidden -> Ctrl+Return goes to the SQL editor, no run",
                probe2.hits == 1 && !nb->isBusy() && nb->statusTextAt(sevenCell).isEmpty());

    // ── l ──
    std::printf("-- l: results kept per document --\n");
    if (!previewAct->isChecked()) previewAct->trigger();
    QTest::qWait(30);
    const QString aPath = writeFile(work.path(), "a.sql",
                                    "select 1 as v union all select 2;\n-- %%\n"
                                    "select 1 as v union all select 2;\n");
    const QString bPath = writeFile(work.path(), "b.sql", "select 'b' as other;\n");
    mw.openFile(aPath);
    QTest::qWait(30);
    Editor *aEd = mw.currentEditor();
    nb->connectionCombo()->setCurrentIndex(0);
    EXPECT_TRUE("l: a.sql has 2 cells", pane->mode() == PreviewPane::Mode::SqlNotebook && nb->cellCount() == 2);
    nb->runCell(0);
    waitIdle(nb);
    EXPECT_TRUE("l: cell 0 ran", nb->resultTableAt(0) && nb->resultTableAt(0)->rowCount() == 2);
    EXPECT_TRUE("l: identical cell 1 does not share cell 0's result",
                nb->statusTextAt(1).isEmpty() && nb->resultTableAt(1) && !nb->resultTableAt(1)->isVisibleTo(nb));
    mw.openFile(bPath);
    QTest::qWait(30);
    EXPECT_TRUE("l: b.sql shown", nb->cellCount() == 1 && pane->headerText().contains(QLatin1String("b.sql")));
    if (tabs) tabs->setCurrentIndex(tabIndexForPath(tabs, aPath));
    QTest::qWait(30);
    {
        QTableWidget *ra = nb->resultTableAt(0);
        EXPECT_TRUE("l: a.sql result survives a.sql -> b.sql -> a.sql",
                    ra && ra->rowCount() > 0 && ra->isVisibleTo(nb));
    }
    if (aEd) aEd->setText(QStringLiteral("select 1 as v union all select 2 union all select 3;\n-- %%\n"
                                         "select 1 as v union all select 2;\n"));
    QTest::qWait(400);
    {
        QTableWidget *ra = nb->resultTableAt(0);
        EXPECT_TRUE("l: edited cell keeps its previous result, marked stale",
                    ra && ra->rowCount() == 2 && ra->isVisibleTo(nb) &&
                        nb->statusTextAt(0).startsWith(
                            before1(nbt("(stale: the cell changed since this run) %1"))));
        std::printf("     status[0]=%s\n", qPrintable(nb->statusTextAt(0)));
    }

    // ── m ──
    std::printf("-- m: Save As / language change refresh the pane --\n");
    {
        QAction *newAct = findActionByShortcut(&mw, QKeySequence("Ctrl+N"));
        EXPECT_TRUE("m: New action found", newAct != nullptr);
        if (newAct) newAct->trigger();
        QTest::qWait(30);
        Editor *untitled = mw.currentEditor();
        untitled->setText(QStringLiteral("# Saved Heading\n\ntext\n"));
        QTest::qWait(400);
        EXPECT_TRUE("m: untitled plain text -> no preview", pane->mode() == PreviewPane::Mode::None);
        const QString xPath = QDir(work.path()).absoluteFilePath("x.md");
        EXPECT_TRUE("m: programmatic save to x.md", untitled->saveFile(xPath));
        QTest::qWait(400);
        EXPECT_TRUE("m: after Save As to x.md -> Markdown preview without a keystroke",
                    pane->mode() == PreviewPane::Mode::Markdown &&
                        pane->headerText().contains(QLatin1String("x.md")) &&
                        pane->browser()->toPlainText().contains(QLatin1String("Saved Heading")));
        std::printf("     header=%s\n", qPrintable(pane->headerText()));
        untitled->setLanguage(QStringLiteral("SQL"));
        QTest::qWait(400);
        EXPECT_TRUE("m: language change to SQL -> SQL notebook",
                    pane->mode() == PreviewPane::Mode::SqlNotebook &&
                        pane->headerText().startsWith(before1(pp("SQL notebook — %1"))));
        untitled->setLanguage(QStringLiteral("Markdown"));
        QTest::qWait(400);
        EXPECT_TRUE("m: language change back to Markdown", pane->mode() == PreviewPane::Mode::Markdown);
    }

    // ── n ──
    std::printf("-- n: run and advance (Ctrl+Shift+Return) --\n");
    {
        const QString advPath = writeFile(work.path(), "advance.sql",
                                          "select 10 as a;\n-- %%\n\nselect 20 as b;\n-- %%\nselect 30 as c;\n");
        mw.openFile(advPath);
        QTest::qWait(30);
        Editor *adv = mw.currentEditor();
        QMenu *viewMenu = nullptr;
        for (QMenu *m : mw.findChildren<QMenu *>())
            if (m->title() == mwt("&View")) viewMenu = m;
        QAction *runAct = nullptr, *advAct = nullptr;
        if (viewMenu)
            for (QAction *a : viewMenu->actions()) {
                if (a->text().startsWith(mwt("Run SQL Cell and Advance"))) advAct = a;
                else if (a->text().startsWith(mwt("Run SQL Cell"))) runAct = a;
            }
        EXPECT_TRUE("n: View menu lists Run SQL Cell and Run SQL Cell and Advance", runAct && advAct);
        EXPECT_TRUE("n: both enabled on a SQL notebook", runAct && advAct && runAct->isEnabled() && advAct->isEnabled());
        adv->setFocus();
        adv->setCursorPosition(0, 0);
        QTest::keyClick(adv, Qt::Key_Return, Qt::ControlModifier | Qt::ShiftModifier);
        waitIdle(nb);
        int line = -1, col = -1;
        adv->getCursorPosition(&line, &col);
        EXPECT_TRUE("n: cell 0 ran and cursor moved to the next cell's first line",
                    nb->resultTableAt(0) && nb->resultTableAt(0)->item(0, 0) &&
                        nb->resultTableAt(0)->item(0, 0)->text() == QLatin1String("10") && line == 3 && col == 0);
        std::printf("     cursor after 1st advance: %d,%d\n", line, col);
        QTest::keyClick(adv, Qt::Key_Return, Qt::ControlModifier | Qt::ShiftModifier);
        waitIdle(nb);
        adv->getCursorPosition(&line, &col);
        EXPECT_TRUE("n: cell 1 ran, cursor on the last cell",
                    nb->resultTableAt(1) && nb->resultTableAt(1)->item(0, 0) &&
                        nb->resultTableAt(1)->item(0, 0)->text() == QLatin1String("20") && line == 5);
        QTest::keyClick(adv, Qt::Key_Return, Qt::ControlModifier | Qt::ShiftModifier);
        waitIdle(nb);
        adv->getCursorPosition(&line, &col);
        EXPECT_TRUE("n: last cell ran, cursor stays on it",
                    nb->resultTableAt(2) && nb->resultTableAt(2)->item(0, 0) &&
                        nb->resultTableAt(2)->item(0, 0)->text() == QLatin1String("30") && line == 5);
        EXPECT_TRUE("n: no text inserted by the shortcut", adv->lines() == 7);
        adv->setCursorPosition(3, 0);
        QTest::keyClick(adv, Qt::Key_Return, Qt::ControlModifier);
        waitIdle(nb);
        adv->getCursorPosition(&line, &col);
        EXPECT_TRUE("n: Ctrl+Return still runs in place", line == 3);
        if (tabs) tabs->setCurrentIndex(tabIndexForPath(tabs, mdPath));
        QTest::qWait(30);
        EXPECT_TRUE("n: both disabled on a Markdown tab", runAct && advAct && !runAct->isEnabled() && !advAct->isEnabled());
    }

    // ── o ──
    std::printf("-- o: result grid copy + NULL --\n");
    {
        const QString nullPath = writeFile(work.path(), "nulls.sql",
                                           "select 1 as a, 'p' as b, '' as e union all select 2, null, '';\n");
        mw.openFile(nullPath);
        QTest::qWait(30);
        nb->connectionCombo()->setCurrentIndex(0);
        nb->runCell(0);
        waitIdle(nb);
        QTableWidget *t = nb->resultTableAt(0);
        const bool shaped = t && t->rowCount() == 2 && t->columnCount() == 3 && t->item(1, 1) && t->item(1, 2);
        EXPECT_TRUE("o: 2x3 result", shaped);
        EXPECT_TRUE("o: Qt-SQL NULL renders as dimmed NULL",
                    shaped && t->item(1, 1)->text() == QLatin1String("NULL") &&
                        t->item(1, 1)->data(Qt::ForegroundRole).isValid() &&
                        !t->item(1, 0)->data(Qt::ForegroundRole).isValid());
        EXPECT_TRUE("o: empty string stays empty", shaped && t->item(1, 2)->text().isEmpty() &&
                    !t->item(1, 2)->data(Qt::ForegroundRole).isValid());
        if (t) {
            t->setFocus();
            t->selectAll();
            QApplication::clipboard()->clear();
            QTest::keyClick(t, Qt::Key_C, Qt::ControlModifier);
            const QString clip = QApplication::clipboard()->text();
            EXPECT_TRUE("o: Ctrl+C copies the selection as TSV (NULL -> empty)",
                        clip == QLatin1String("1\tp\t\n2\t\t"));
            std::printf("     clipboard=%s\n", qPrintable(QString(clip).replace('\t', "\\t").replace('\n', "\\n")));
        }
#ifdef NOTEPATRA_HAVE_DUCKDB
        const int duckIdx = nb->connectionCombo()->findText(QStringLiteral("Scratch (DuckDB, temporary)"));
        EXPECT_TRUE("o: scratch DuckDB listed", duckIdx >= 0);
        nb->connectionCombo()->setCurrentIndex(duckIdx);
        const QString duckPath = writeFile(work.path(), "duck_nulls.sql", "select 1 as a, null as b, 'NULL' as c;\n");
        mw.openFile(duckPath);
        QTest::qWait(30);
        nb->runCell(0);
        waitIdle(nb);
        QTableWidget *d = nb->resultTableAt(0);
        const bool dShaped = d && d->rowCount() == 1 && d->columnCount() == 3 && d->item(0, 1) && d->item(0, 2);
        EXPECT_TRUE("o: DuckDB NULL renders as dimmed NULL",
                    dShaped && d->item(0, 1)->text() == QLatin1String("NULL") &&
                        d->item(0, 1)->data(Qt::ForegroundRole).isValid());
        EXPECT_TRUE("o: DuckDB string 'NULL' is not dimmed",
                    dShaped && d->item(0, 2)->text() == QLatin1String("NULL") &&
                        !d->item(0, 2)->data(Qt::ForegroundRole).isValid());
        if (!dShaped) std::printf("     duck status=%s\n", qPrintable(nb->statusTextAt(0)));
        {
            // A cell whose DuckDB file another part of the app writes to
            // waits for it; when its time runs out it says it only waited
            // and did not run, not "Timed out".
            const QString heldDb = work.path() + QStringLiteral("/held.duckdb");
            {
                DuckDb::Client seed;
                seed.open(heldDb);
                seed.exec(QStringLiteral("CREATE TABLE t AS SELECT 1 AS v"));
            }
            QVector<DbConnections::Record> recs = DbConnections::loadAll();
            DbConnections::Record held;
            held.name = QStringLiteral("Held DuckDB");
            held.driver = QStringLiteral("DUCKDB");
            held.database = heldDb;
            recs.append(held);
            DbConnections::saveAll(recs);
            nb->refreshConnections();
            const int heldIdx = nb->connectionCombo()->findText(held.name);
            nb->connectionCombo()->setCurrentIndex(heldIdx);
            const QString heldSql = writeFile(work.path(), "held.sql", "select v from t;\n");
            mw.openFile(heldSql);
            QTest::qWait(30);
            DuckDb::Client writer;
            const bool holding =
                writer.open(heldDb, nullptr, false, DuckDb::Client::Use{QStringLiteral("an approved change"), {}, {}});
            nb->setTimeoutMs(700);
            nb->runCell(0);
            QElapsedTimer ht;
            ht.start();
            QString whileBusy;  // what the cell said last while it waited
            while (nb->isBusy() && ht.elapsed() < 4000) {
                QTest::qWait(20);
                if (nb->isBusy() && !nb->statusTextAt(0).isEmpty()) whileBusy = nb->statusTextAt(0);
            }
            std::printf("     held status=%s (while waiting: %s)\n", qPrintable(nb->statusTextAt(0)),
                        qPrintable(whileBusy));
            EXPECT_TRUE("o: while it waits the cell says who holds the file, not Running...",
                        whileBusy == SqlNotebookWidget::tr("Waiting for %1. The cell runs when that has finished.")
                                         .arg(QCoreApplication::translate("DuckDb", "the database file, which %1 is using")
                                                  .arg(DuckDb::Client::shownWho(QStringLiteral("an approved change")))));
            EXPECT_TRUE("o: a cell that only waited for its file says so, not Timed out",
                        heldIdx >= 0 && holding && !nb->isBusy()
                            && nb->statusTextAt(0).startsWith(QLatin1String("Waited"))
                            && nb->statusTextAt(0).contains(QLatin1String("an approved change")));
            nb->setTimeoutMs(SqlNotebookWidget::kTimeoutMs);
            writer.close();
            // A write cell (Allow writes) waiting for DuckDB while an AI read
            // uses it names the AI assistant, never the notebook itself.
            DuckDb::Client aiRead;
            const bool reading = aiRead.open(heldDb, nullptr, true,
                                             DuckDb::Client::Use{QStringLiteral("a query from the AI assistant"), {}, {}});
            const QString writeSql = writeFile(work.path(), "held_write.sql", "insert into t values (2);\n");
            mw.openFile(writeSql);
            QTest::qWait(30);
            nb->allowWritesBox()->setChecked(true);
            nb->setTimeoutMs(700);
            nb->runCell(0);
            ht.restart();
            while (nb->isBusy() && ht.elapsed() < 4000) QTest::qWait(20);
            std::printf("     write-cell status=%s\n", qPrintable(nb->statusTextAt(0)));
            EXPECT_TRUE("o: a write cell waiting on an AI read names the AI assistant, not itself",
                        reading && !nb->isBusy()
                            && nb->statusTextAt(0).startsWith(QLatin1String("Waited"))
                            && nb->statusTextAt(0).contains(QLatin1String("which a query from the AI assistant is using"))
                            && !nb->statusTextAt(0).contains(QLatin1String("the SQL notebook")));
            nb->setTimeoutMs(SqlNotebookWidget::kTimeoutMs);
            nb->allowWritesBox()->setChecked(false);
        }
        nb->connectionCombo()->setCurrentIndex(0);
#endif
    }

    // ── p ──
    std::printf("-- p: plain .sql without -- %%%% separators --\n");
    {
        const QString plainPath = writeFile(work.path(), "plain.sql", "select 1 as first;\nselect 2 as second;\n");
        mw.openFile(plainPath);
        QTest::qWait(30);
        Editor *pl = mw.currentEditor();
        nb->connectionCombo()->setCurrentIndex(0);
        auto *hint = nb->findChild<QLabel *>(QStringLiteral("sqlNotebookHint"));
        EXPECT_TRUE("p: header hint suggests -- %% cells",
                    hint && hint->isVisibleTo(nb) && hint->text() == nbt("Tip: add -- %% lines to split this file into cells"));
        pl->setFocus();
        pl->setCursorPosition(1, 3);
        QTest::keyClick(pl, Qt::Key_Return, Qt::ControlModifier);
        waitIdle(nb);
        QTableWidget *t = nb->resultTableAt(0);
        std::printf("     status=%s\n", qPrintable(nb->statusTextAt(0)));
        EXPECT_TRUE("p: Ctrl+Return ran only the statement under the cursor",
                    t && t->isVisibleTo(nb) && t->rowCount() == 1 && t->columnCount() == 1 &&
                        t->horizontalHeaderItem(0) && t->horizontalHeaderItem(0)->text() == QLatin1String("second") &&
                        t->item(0, 0) && t->item(0, 0)->text() == QLatin1String("2"));
        pl->setCursorPosition(0, 0);
        QTest::keyClick(pl, Qt::Key_Return, Qt::ControlModifier);
        waitIdle(nb);
        t = nb->resultTableAt(0);
        EXPECT_TRUE("p: cursor on the first statement runs the first",
                    t && t->horizontalHeaderItem(0) && t->horizontalHeaderItem(0)->text() == QLatin1String("first"));
        pl->setCursorPosition(0, 2);
        QTest::keyClick(pl, Qt::Key_Return, Qt::ControlModifier | Qt::ShiftModifier);
        waitIdle(nb);
        int pLine = -1, pCol = -1;
        pl->getCursorPosition(&pLine, &pCol);
        EXPECT_TRUE("p: Ctrl+Shift+Return moves to the next statement", pLine == 1 && pCol == 0);
        if (tabs) tabs->setCurrentIndex(tabIndexForPath(tabs, sqlPath));
        QTest::qWait(30);
        EXPECT_TRUE("p: no hint on a file with -- %% cells", hint && !hint->isVisibleTo(nb));

        // Cursor columns count code points; a non-BMP char earlier on the line must not shift them.
        const QString emojiPath = writeFile(work.path(), "emoji.sql",
            QString::fromUtf8("SELECT '\xF0\x9F\x98\x80\xF0\x9F\x98\x80\xF0\x9F\x98\x80\xF0\x9F\x98\x80' AS a; "
                              "SELECT 2 AS b; SELECT 3 AS c;\n").toUtf8());
        mw.openFile(emojiPath);
        QTest::qWait(30);
        Editor *em = mw.currentEditor();
        em->setFocus();
        em->setCursorPosition(0, 21);  // the 'E' of "SELECT 2" (code-point column)
        std::printf("     emoji: byte pos=%ld\n", long(em->SendScintilla(QsciScintilla::SCI_GETCURRENTPOS)));
        QTest::keyClick(em, Qt::Key_Return, Qt::ControlModifier);
        waitIdle(nb);
        t = nb->resultTableAt(0);
        EXPECT_TRUE("p: emoji earlier on the line, Ctrl+Return runs statement 2",
                    t && t->horizontalHeaderItem(0) && t->horizontalHeaderItem(0)->text() == QLatin1String("b"));
        em->setCursorPosition(0, 21);
        QTest::keyClick(em, Qt::Key_Return, Qt::ControlModifier | Qt::ShiftModifier);
        waitIdle(nb);
        int eLine = -1, eCol = -1;
        em->getCursorPosition(&eLine, &eCol);
        std::printf("     emoji: advanced to %d:%d\n", eLine, eCol);
        EXPECT_TRUE("p: emoji line, Ctrl+Shift+Return lands on statement 3's first column",
                    eLine == 0 && eCol == 35);
    }

#ifdef NOTEPATRA_WITH_WEBENGINE
    // ── q ──
    std::printf("-- q: HTML preview loads nothing from the network --\n");
    {
        QTcpServer server;
        int hits = 0;
        QObject::connect(&server, &QTcpServer::newConnection, [&]() {
            while (QTcpSocket *s = server.nextPendingConnection()) { ++hits; s->close(); s->deleteLater(); }
        });
        EXPECT_TRUE("q: probe server listening", server.listen(QHostAddress::LocalHost, 0));
        const QString port = QString::number(server.serverPort());
        if (!previewAct->isChecked()) previewAct->trigger();
        const QByteArray remote = QStringLiteral(
            "<html><head><link rel='stylesheet' href='http://127.0.0.1:%1/s.css'></head><body><h1>Remote</h1>"
            "<img src='http://127.0.0.1:%1/x.png'><iframe src='http://127.0.0.1:%1/f.html'></iframe>"
            "</body></html>").arg(port).toUtf8();
        const QString remotePath = writeFile(work.path(), "remote.html", remote);
        mw.openFile(remotePath);
        QTest::qWait(2000);
        const int savedHits = hits;
        std::printf("     saved-file connections: %d\n", savedHits);
        EXPECT_TRUE("q: saved .html -> 0 connections within 2 s", savedHits == 0);
        QAction *newAct = findActionByShortcut(&mw, QKeySequence("Ctrl+N"));
        if (newAct) newAct->trigger();
        QTest::qWait(30);
        Editor *u = mw.currentEditor();
        u->setLanguage(QStringLiteral("HTML"));
        u->setText(QString::fromUtf8(remote));
        QTest::qWait(2400);
        std::printf("     untitled-tab connections: %d (mode Html: %d)\n", hits - savedHits,
                    int(pane->mode() == PreviewPane::Mode::Html));
        EXPECT_TRUE("q: untitled HTML tab -> 0 connections within 2 s",
                    pane->mode() == PreviewPane::Mode::Html && hits == savedHits);
        EXPECT_TRUE("q: the interceptor blocked the remote requests", pane->webRequestLog().blocked > 0);
        if (tabs) tabs->setCurrentIndex(tabIndexForPath(tabs, QDir(work.path()).absoluteFilePath("rel.html")));
        QTest::qWait(1500);
        bool sawLogo = false;
        for (const QString &u : pane->webRequestLog().allowed)
            if (u.startsWith(QLatin1String("file:")) && u.endsWith(QLatin1String("/logo.png"))) sawLogo = true;
        EXPECT_TRUE("q: a local image beside the file still loads", sawLogo);
        EXPECT_TRUE("q: only local schemes pass the filter",
                    PreviewPane::isLocalPreviewUrl(QUrl("file:///x.png")) &&
                        PreviewPane::isLocalPreviewUrl(QUrl("data:image/png;base64,AA")) &&
                        PreviewPane::isLocalPreviewUrl(QUrl("qrc:/x.png")) &&
                        !PreviewPane::isLocalPreviewUrl(QUrl("http://127.0.0.1/x.png")) &&
                        !PreviewPane::isLocalPreviewUrl(QUrl("https://example.com/")) &&
                        !PreviewPane::isLocalPreviewUrl(QUrl("ws://127.0.0.1/")));
    }
#endif

    // ── r ──
    std::printf("-- r: HTML Open in browser button + rendering hint --\n");
    {
        if (!previewAct->isChecked()) previewAct->trigger();
        QToolButton *openBtn = pane->openInBrowserButton();
        EXPECT_TRUE("r: Open in browser button exists", openBtn != nullptr);
        // Never launch a real browser: every file: URL lands here instead.
        UrlCatcher catcher;
        QDesktopServices::setUrlHandler(QStringLiteral("file"), &catcher, "open");

        const QString pagePath = writeFile(work.path(), QStringLiteral("open me.html"),
                                           "<html><body><h1>Open Heading</h1></body></html>\n");
        mw.openFile(pagePath);
        QTest::qWait(60);
        Editor *pageEd = mw.currentEditor();
        EXPECT_TRUE("r: saved .html -> Html mode", pane->mode() == PreviewPane::Mode::Html);
        EXPECT_TRUE("r: button visible and enabled for a saved file",
                    openBtn && openBtn->isVisibleTo(pane) && openBtn->isEnabled() &&
                        openBtn->text() == pp("Open in browser"));
        EXPECT_TRUE("r: saved, unmodified -> plain tooltip",
                    openBtn && openBtn->toolTip() == pp("Open the saved file in your default browser"));
        if (openBtn) QTest::mouseClick(openBtn, Qt::LeftButton);
        QApplication::processEvents();
        EXPECT_TRUE("r: click opens exactly the saved file's URL",
                    catcher.urls.size() == 1 && catcher.urls.first() == QUrl::fromLocalFile(pagePath));
        std::printf("     opened: %s\n", catcher.urls.isEmpty() ? "(none)" : qPrintable(catcher.urls.first().toString()));

        pageEd->append(QStringLiteral("\n<p>unsaved</p>"));
        QApplication::processEvents();
        EXPECT_TRUE("r: unsaved edits -> still enabled, tooltip names the last saved version",
                    openBtn && openBtn->isEnabled() && openBtn->toolTip() ==
                        pp("Open the saved file in your default browser. It shows the last saved "
                           "version; unsaved edits are not included."));
        // File > Save records the new mtime, so the file watcher raises no reload prompt.
        QAction *saveAct = findActionByShortcut(&mw, QKeySequence(QKeySequence::Save));
        EXPECT_TRUE("r: Save action found", saveAct != nullptr);
        if (saveAct) saveAct->trigger();
        QApplication::processEvents();
        EXPECT_TRUE("r: save clears the unsaved-edits tooltip",
                    !pageEd->isModified() && openBtn &&
                        openBtn->toolTip() == pp("Open the saved file in your default browser"));

#ifdef NOTEPATRA_WITH_WEBENGINE
        EXPECT_TRUE("r: WebEngine header has no (basic)",
                    pane->headerText() == pp("HTML preview — %1").arg("open me.html"));
        EXPECT_TRUE("r: WebEngine hint says scripts are off",
                    pane->hintText() == pp("Scripts are off and nothing is loaded from the network. "
                                           "Use Open in browser to run the page."));
        {
            // Over 1.5 MB falls back to the basic engine and says so.
            QByteArray big("<html><body><h1>Big</h1>");
            const QByteArray para(1024, 'x');
            while (big.size() < 1600 * 1024) big += "<p>" + para + "</p>\n";
            big += "</body></html>\n";
            const QString bigPath = writeFile(work.path(), QStringLiteral("big.html"), big);
            mw.openFile(bigPath);
            QTest::qWait(60);
            EXPECT_TRUE("r: >1.5 MB HTML header says (basic)",
                        pane->headerText() == pp("HTML preview (basic) — %1").arg("big.html"));
            EXPECT_TRUE("r: >1.5 MB HTML hint explains the size fallback",
                        pane->hintText() == pp("This file is too large for the full preview, so basic "
                                               "rendering is shown. Use Open in browser for the real page."));
            if (tabs) tabs->setCurrentIndex(tabIndexForPath(tabs, pagePath));
            QTest::qWait(60);
        }
#else
        EXPECT_TRUE("r: basic engine -> header says (basic)",
                    pane->headerText() == pp("HTML preview (basic) — %1").arg("open me.html"));
        std::printf("     header=%s\n", qPrintable(pane->headerText()));
        EXPECT_TRUE("r: basic engine -> hint names the limits",
                    pane->hintText() == pp("Basic rendering: modern CSS and scripts are not shown. "
                                           "Use Open in browser for the real page."));
#endif
        EXPECT_TRUE("r: hint line visible with the full text in its tooltip",
                    pane->hintLabel() && pane->hintLabel()->isVisibleTo(pane) &&
                        pane->hintLabel()->toolTip() == pane->hintText());

        // Untitled HTML tab: disabled, with a reason.
        QAction *newAct = findActionByShortcut(&mw, QKeySequence("Ctrl+N"));
        if (newAct) newAct->trigger();
        QTest::qWait(30);
        Editor *u = mw.currentEditor();
        u->setLanguage(QStringLiteral("HTML"));
        u->setText(QStringLiteral("<h1>untitled</h1>"));
        QTest::qWait(400);
        EXPECT_TRUE("r: untitled HTML -> Html mode", pane->mode() == PreviewPane::Mode::Html);
        EXPECT_TRUE("r: untitled -> button visible but disabled",
                    openBtn && openBtn->isVisibleTo(pane) && !openBtn->isEnabled());
        EXPECT_TRUE("r: untitled -> tooltip asks to save first",
                    openBtn && openBtn->toolTip() == pp("Save the file to open it in a browser"));
        const int before = catcher.urls.size();
        if (openBtn) QTest::mouseClick(openBtn, Qt::LeftButton);
        QApplication::processEvents();
        EXPECT_TRUE("r: clicking the disabled button opens nothing", catcher.urls.size() == before);

        // Save As turns it on without a keystroke.
        const QString savedAs = QDir(work.path()).absoluteFilePath(QStringLiteral("saved-as.html"));
        EXPECT_TRUE("r: Save As untitled -> .html", u->saveFile(savedAs));
        QTest::qWait(60);
        EXPECT_TRUE("r: after Save As the button is enabled",
                    openBtn && openBtn->isEnabled() &&
                        openBtn->toolTip() == pp("Open the saved file in your default browser"));

        // Every other mode: no button, no hint.
        if (tabs) tabs->setCurrentIndex(tabIndexForPath(tabs, mdPath));
        QTest::qWait(60);
        EXPECT_TRUE("r: Markdown -> button hidden", pane->mode() == PreviewPane::Mode::Markdown && openBtn &&
                                                        !openBtn->isVisibleTo(pane));
        EXPECT_TRUE("r: Markdown -> hint hidden",
                    pane->hintText().isEmpty() && pane->hintLabel() && !pane->hintLabel()->isVisibleTo(pane));
        EXPECT_TRUE("r: Markdown header unchanged", pane->headerText() == pp("Markdown preview — %1").arg("readme.md"));
        if (tabs) tabs->setCurrentIndex(tabIndexForPath(tabs, sqlPath));
        QTest::qWait(60);
        EXPECT_TRUE("r: SQL notebook -> button and hint hidden",
                    pane->mode() == PreviewPane::Mode::SqlNotebook && openBtn && !openBtn->isVisibleTo(pane) &&
                        pane->hintText().isEmpty());
        if (tabs) tabs->setCurrentIndex(tabIndexForPath(tabs, pyPath));
        QTest::qWait(60);
        EXPECT_TRUE("r: non-previewable tab -> button and hint hidden",
                    pane->mode() == PreviewPane::Mode::None && openBtn && !openBtn->isVisibleTo(pane) &&
                        pane->hintText().isEmpty());
        if (tabs) tabs->setCurrentIndex(tabIndexForPath(tabs, pagePath));
        QTest::qWait(60);
        EXPECT_TRUE("r: back on the .html tab -> button and hint return",
                    openBtn && openBtn->isVisibleTo(pane) && openBtn->isEnabled() && !pane->hintText().isEmpty());
        QDesktopServices::unsetUrlHandler(QStringLiteral("file"));
        EXPECT_TRUE("r: only the one explicit click opened anything", catcher.urls.size() == 1);
    }

    // ── z ── (last: a stopped SQLite query keeps running in the background)
    std::printf("-- z: Stop / timeout on a Qt-SQL driver --\n");
    {
        if (!previewAct->isChecked()) previewAct->trigger();
        const QString runawayPath = writeFile(work.path(), "runaway.sql",
            "WITH RECURSIVE c(x) AS (SELECT 1 UNION ALL SELECT x+1 FROM c) SELECT count(*) FROM c;\n"
            "-- %%\ncreate table after_stop(a int);\n-- %%\nselect 5 as five;\n");
        mw.openFile(runawayPath);
        QTest::qWait(30);
        nb->connectionCombo()->setCurrentIndex(0);
        nb->runCell(0);
        QTest::qWait(300);
        EXPECT_TRUE("z: runaway query busy", nb->isBusy());
        QElapsedTimer st;
        st.start();
        nb->stop();
        while (nb->isBusy() && st.elapsed() < 1000) QTest::qWait(20);
        EXPECT_TRUE("z: Stop frees the UI within 1 s", !nb->isBusy());
        EXPECT_TRUE("z: status says Stopped", nb->statusTextAt(0).startsWith(nbt("Stopped.")));
        EXPECT_TRUE("z: connection combo re-enabled", nb->connectionCombo()->isEnabled());
        std::printf("     status[0]=%s\n", qPrintable(nb->statusTextAt(0)));
        nb->runCell(1);
        waitIdle(nb, 8000);
        nb->runCell(2);
        waitIdle(nb, 8000);
        EXPECT_TRUE("z: scratch DB still writable + readable after a Stop",
                    !nb->statusTextAt(1).startsWith(before1(nbt("Error: %1"))) && nb->resultTableAt(2) &&
                        nb->resultTableAt(2)->item(0, 0) && nb->resultTableAt(2)->item(0, 0)->text() == QLatin1String("5"));
        std::printf("     status[1]=%s | status[2]=%s\n", qPrintable(nb->statusTextAt(1)),
                    qPrintable(nb->statusTextAt(2)));
        EXPECT_TRUE("z: stopped worker is not in the global pool (app exit is not blocked)",
                    QThreadPool::globalInstance()->activeThreadCount() == 0);
        nb->setTimeoutMs(500);
        nb->runCell(0);
        QElapsedTimer tt;
        tt.start();
        while (nb->isBusy() && tt.elapsed() < 3000) QTest::qWait(20);
        EXPECT_TRUE("z: injected timeout frees the UI", !nb->isBusy());
        EXPECT_TRUE("z: status says Timed out", nb->statusTextAt(0).startsWith(nbt("Timed out after %1.").arg(nbt("%1 ms").arg(500))));
        std::printf("     status[0]=%s\n", qPrintable(nb->statusTextAt(0)));
        nb->setTimeoutMs(SqlNotebookWidget::kTimeoutMs);
    }
    g_mainDone.store(true);

    std::printf("\n=== %d passed, %d failed ===\n", g_passed, g_failed);
    return g_failed == 0 ? 0 : 1;
}

#include "test_preview_pane.moc"
