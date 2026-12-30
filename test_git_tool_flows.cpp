// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_git_tool_flows: Tahni's everyday flows end to end, by keyboard, in a
// real MainWindow, once per theme (Light, Dark, Monokai):
//   1. clone a local bare repository;
//   2. edit a file in the editor, tick it, commit, push;
//   3. branch, switch back, merge with a conflict, Keep mine, Continue;
//   4. Undo of that merge from the activity log;
//   5. stash and pop;
//   6. squash two commits, then Undo;
//   7. a `git commit` in a terminal while the tab is open (the panels follow);
//   8. the live language switch (Preferences, then the pseudo-locale);
//   9. once, in Dark: what the old Git panel did, in Tahni (Tools > Git
//      (Tahni), the Files Explorer seeded, Ctrl+Enter commits, stash Apply,
//      UTF-16 diffs, English diff titles for MCP), and a git run in a
//      terminal outside Notepatra (the panels follow within 2 s while the tab
//      shows, a burst refreshes once, nothing watched while hidden, a linked
//      worktree, the index left alone).
// Keys go to the window the way the keyboard sends them (QTest on the
// QWindow: shortcuts, Tab order and default buttons all apply). Every control
// is reached with Tab from wherever the focus is; one that Tab cannot reach
// is a keyboard gap and fails the test. The Menu key's context menu is sent
// as the windowing system sends it (a keyboard QContextMenuEvent at the
// current row); Shift+F10 and Enter go through as keys.
// With NP_SHOTS_DIR set, each flow leaves <flow>-<theme>.png there (the
// screen on xcb, the window elsewhere). No network, no QMessageBox.

#include "mainwindow.h"
#include "editor.h"
#include "fileexplorer.h"
#include "fonts.h"
#include "git_engine.h"
#include "git_history_model.h"
#include "gittool.h"
#include "gittool_dialogs.h"
#include "preferences.h"
#include "statusbar.h"
#include "tabmanager.h"
#include "terminal.h"
#include "ui_language.h"
#include "ui_retranslate.h"
#include "config.h"

#include <QAction>
#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QContextMenuEvent>
#include <QDateTime>
#include <QDialog>
#include <QDir>
#include <QElapsedTimer>
#include <QFileSystemWatcher>
#include <QFile>
#include <QFileInfo>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMenu>
#include <QMenuBar>
#include <QStackedWidget>
#include <QMessageBox>
#include <QPixmap>
#include <QPlainTextEdit>
#include <QPointer>
#include <QProcess>
#include <QPushButton>
#include <QScreen>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>
#include <QTimer>
#include <QToolButton>
#include <QTreeView>
#include <QTreeWidget>
#include <QTreeWidgetItemIterator>
#include <QWindow>
#include <cstdio>
#include <functional>
#include <memory>

static int g_pass = 0, g_fail = 0;
static QString g_theme;
static void check(const QString &what, bool ok, const QString &detail = QString()) {
    const QString w = g_theme.isEmpty() ? what : g_theme + ": " + what;
    if (ok) {
        ++g_pass;
        std::printf("  [PASS] %s\n", qPrintable(w));
    } else {
        ++g_fail;
        std::printf("  [FAIL] %s\n", qPrintable(w));
        if (!detail.isEmpty())
            std::printf("         %s\n", qPrintable(detail.left(1500)));
    }
    std::fflush(stdout);
}

static bool waitFor(const std::function<bool()> &cond, int ms = 30000) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        if (cond())
            return true;
        QApplication::processEvents(QEventLoop::AllEvents, 20);
    }
    return cond();
}

static void pump(int ms = 60) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms)
        QApplication::processEvents(QEventLoop::AllEvents, 10);
}

struct Sh {
    bool ok = false;
    QString out;
};

static Sh git(const QString &dir, const QStringList &args) {
    QProcess p;
    p.setWorkingDirectory(dir);
    p.start("git", args);
    Sh s;
    if (!p.waitForStarted(10000))
        return s;
    p.closeWriteChannel();
    p.waitForFinished(60000);
    s.ok = p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
    s.out = QString::fromUtf8(p.readAllStandardOutput()).trimmed();
    return s;
}

static QString rev(const QString &dir, const QString &r) {
    return git(dir, {"rev-parse", r}).out;
}

static void put(const QString &dir, const QString &rel, const QByteArray &bytes) {
    QFile f(QDir(dir).filePath(rel));
    f.open(QIODevice::WriteOnly | QIODevice::Truncate);
    f.write(bytes);
}

static QByteArray get(const QString &dir, const QString &rel) {
    QFile f(QDir(dir).filePath(rel));
    f.open(QIODevice::ReadOnly);
    return f.readAll();
}

// ---- the keyboard ----

static QStringList g_gaps;   // controls Tab could not reach
static int g_keys = 0;       // key presses sent
static QWidget *g_main = nullptr;
static void activate(QWidget *w);

static QWindow *keyWindow() {
    if (QWidget *p = QApplication::activePopupWidget())
        return p->windowHandle();
    if (QWidget *m = QApplication::activeModalWidget())
        return m->window()->windowHandle();
    // The focus widget's window: a menu just closed can stay the focus
    // window (macOS offscreen) where the system hands the keys back.
    if (QWidget *f = QApplication::focusWidget())
        if (QWindow *w = f->window()->windowHandle())
            return w;
    if (QWindow *w = QGuiApplication::focusWindow())
        return w;
    QWidget *a = QApplication::activeWindow();
    return a ? a->windowHandle() : nullptr;
}

static void key(Qt::Key k, Qt::KeyboardModifiers m = Qt::NoModifier) {
    ++g_keys;
    // A closed dialog (or menu) hands the focus back to the window, as a
    // window manager does.
    QWindow *fw = QGuiApplication::focusWindow();
    if (g_main && !QApplication::activePopupWidget() && !QApplication::activeModalWidget() &&
        (!QApplication::activeWindow() || (fw && !fw->isVisible())))
        activate(g_main);
    // Press and release apart: a press that closes a dialog takes its
    // window with it, and the release goes where the focus went.
    QPointer<QWindow> w = keyWindow();
    if (!w)
        return;
    QTest::keyPress(w.data(), k, m);
    QApplication::processEvents();
    if (!w)
        w = keyWindow();
    if (w)
        QTest::keyRelease(w.data(), k, m);
    QApplication::processEvents();
    QApplication::processEvents();
}

static void type(const QString &text) {
    if (QWidget *f = QApplication::focusWidget()) {
        g_keys += text.size();
        QTest::keyClicks(f, text);
    }
    QApplication::processEvents();
}

// A newly shown window gets the focus, as a window manager gives it.
static void activate(QWidget *w) {
    if (!w)
        return;
    w->activateWindow();
    QApplication::setActiveWindow(w);
    waitFor([w]() { return QApplication::activeWindow() == w; }, 3000);
    pump(30);
}

static bool focused(QWidget *target) {
    QWidget *f = QApplication::focusWidget();
    return f && target && (f == target || f == target->focusProxy());
}

// Tab (forward, around the whole window) until `target` has the focus.
// Full mode shows one task at a time. A target on another task's page is
// reached as a keyboard user would: Tab to that task's button, Space.
static void openTaskOf(QWidget *target) {
    if (!target || target->isVisible())
        return;
    QWidget *root = target;
    while (root && !qobject_cast<GitToolWidget *>(root))
        root = root->parentWidget();
    if (!root)
        return;
    auto *stack = root->findChild<QStackedWidget *>("gitTaskStack");
    if (!stack || !stack->isVisible())
        return;
    static const char *const names[] = {"taskHistory", "taskChanges", "taskBranches",
                                        "taskConnect", "taskTerminal", "taskActivity"};
    for (int i = 0; i < stack->count() && i < 6; ++i) {
        QWidget *page = stack->widget(i);
        if (page == stack->currentWidget() || !page->isAncestorOf(target))
            continue;
        auto *b = root->findChild<QPushButton *>(names[i]);
        if (!b || !b->isVisible())
            return;
        for (int k = 0; k < 250 && !focused(b); ++k)
            key(Qt::Key_Tab);
        if (focused(b))
            key(Qt::Key_Space);
        return;
    }
}

static bool focusTo(QWidget *target, const QString &what) {
    openTaskOf(target);
    if (!target || !target->isVisible() || !target->isEnabled()) {
        g_gaps << g_theme + ": " + what + (target ? " (hidden or disabled)" : " (missing)");
        check(what + " can be reached", false, target ? "hidden or disabled" : "missing");
        return false;
    }
    for (int i = 0; i < 250 && !focused(target); ++i)
        key(Qt::Key_Tab);
    if (!focused(target)) {
        QWidget *f = QApplication::focusWidget();
        g_gaps << g_theme + ": " + what;
        check(what + " can be reached with Tab", false,
              QString("focus stays on %1 \"%2\"")
                  .arg(f ? f->metaObject()->className() : "nothing",
                       f ? f->objectName() : QString()));
        return false;
    }
    return true;
}

// Home, then Down until the current row is the one wanted.
static bool rowTo(QTreeWidget *tree, const std::function<bool(QTreeWidgetItem *)> &want) {
    key(Qt::Key_Home);
    for (int i = 0; i < 80; ++i) {
        if (tree->currentItem() && want(tree->currentItem()))
            return true;
        key(Qt::Key_Down);
    }
    return tree->currentItem() && want(tree->currentItem());
}

// The Menu key: the windowing system sends the focus widget a keyboard
// context menu event at its input cursor (an item view's current row).
static void menuKey() {
    QWidget *f = QApplication::focusWidget();
    if (!f)
        return;
    ++g_keys;
    const QPoint pos = f->inputMethodQuery(Qt::ImCursorRectangle).toRect().center();
    QContextMenuEvent ev(QContextMenuEvent::Keyboard, pos, f->mapToGlobal(pos));
    QApplication::sendEvent(f, &ev);
}

// While a menu runs its own loop: Down to the entry starting with `text`,
// then Enter. Arm it before the key that opens the menu.
static std::shared_ptr<QString> armMenu(const QString &text) {
    auto picked = std::make_shared<QString>();
    auto tries = std::make_shared<int>(0);
    auto *timer = new QTimer;
    timer->setInterval(40);
    QObject::connect(timer, &QTimer::timeout, [timer, text, picked, tries]() {
        auto *menu = qobject_cast<QMenu *>(QApplication::activePopupWidget());
        if (!menu) {
            if (++*tries > 150) {
                timer->stop();
                timer->deleteLater();
            }
            return;
        }
        timer->stop();
        timer->deleteLater();
        for (int i = 0; i < 30; ++i) {
            QAction *a = menu->activeAction();
            if (a && QString(a->text()).remove('&').startsWith(text)) {
                *picked = QString(a->text()).remove('&');
                QTest::keyClick(menu, Qt::Key_Return);
                return;
            }
            QTest::keyClick(menu, Qt::Key_Down);
        }
        QTest::keyClick(menu, Qt::Key_Escape);
    });
    timer->start();
    return picked;
}

// Whether `press` opens a menu (closed again with Escape).
static bool opensMenu(const std::function<void()> &press) {
    auto seen = std::make_shared<bool>(false);
    auto *timer = new QTimer;
    timer->setInterval(40);
    auto tries = std::make_shared<int>(0);
    QObject::connect(timer, &QTimer::timeout, [timer, seen, tries]() {
        auto *menu = qobject_cast<QMenu *>(QApplication::activePopupWidget());
        if (!menu && ++*tries < 50)
            return;
        timer->stop();
        timer->deleteLater();
        if (menu) {
            *seen = !menu->actions().isEmpty();
            QTest::keyClick(menu, Qt::Key_Escape);
        }
    });
    timer->start();
    press();
    waitFor([seen, tries]() { return *seen || *tries >= 50; }, 4000);
    pump(50);
    return *seen;
}

// ---- the tool ----

static GitToolWidget *g_tool = nullptr;

template <typename T> static T *child(const QString &name) {
    for (T *w : g_tool->findChildren<T *>(name))
        if (w->isVisible())
            return w;
    return g_tool->findChild<T *>(name);
}

static void settle() {
    GitEngine *e = g_tool ? g_tool->engine() : nullptr;
    waitFor([e]() { return !e || e->pendingJobs() == 0; }, 60000);
    pump(80);
    waitFor([e]() { return !e || e->pendingJobs() == 0; }, 60000);
    pump(40);
}

// Counts the tool's finished actions while alive.
struct Done {
    QObject ctx;
    std::shared_ptr<int> n = std::make_shared<int>(0);
    std::shared_ptr<GitOutcome> last = std::make_shared<GitOutcome>();
    Done() {
        auto n2 = n;
        auto l2 = last;
        QObject::connect(g_tool, &GitToolWidget::actionCompleted, &ctx,
                         [n2, l2](const GitOutcome &o) {
                             ++*n2;
                             *l2 = o;
                         });
    }
    bool wait(int count = 1) {
        const bool ok = waitFor([this, count]() { return *n >= count; }, 90000);
        settle();
        return ok;
    }
};

// A dialog the tool opened: it gets the focus as a new window does.
template <typename T> static T *dialog(int ms = 5000) {
    T *d = nullptr;
    waitFor(
        [&d]() {
            for (T *x : g_tool->findChildren<T *>())
                if (x->isVisible())
                    d = x;
            return d != nullptr;
        },
        ms);
    activate(d);
    return d;
}

// Answers a confirmation or Undo dialog by keyboard, if one opened.
static void answerDialogs() {
    pump(150);
    for (int round = 0; round < 3; ++round) {
        if (auto *u = dialog<GitUndoDialog>(300)) {
            if (auto *box = u->findChild<QCheckBox *>("undoUnderstood"))
                if (box->isVisible() && !box->isChecked() && focusTo(box, "Undo: I understand"))
                    key(Qt::Key_Space);
            // Undo runs only after its word is typed.
            if (focusTo(u->findChild<QLineEdit *>("undoType"), "Undo dialog: the word box"))
                type(u->requiredWord());
            if (focusTo(u->findChild<QPushButton *>("undoOk"), "Undo dialog: Undo"))
                key(Qt::Key_Space);
            pump(100);
            continue;
        }
        if (auto *c = dialog<GitConfirmDialog>(300)) {
            // A dangerous one asks for its word first.
            if (auto *word = c->findChild<QLineEdit *>("confirmType"))
                if (focusTo(word, "confirmation: the word box"))
                    type(c->requiredWord());
            if (focusTo(c->findChild<QPushButton *>("confirmOk"), "confirmation: OK"))
                key(Qt::Key_Space);
            pump(100);
            continue;
        }
        break;
    }
}

static QString g_shots;
static QStringList g_shotFiles;

static void shot(QWidget *mw, const QString &flow) {
    if (g_shots.isEmpty())
        return;
    pump(200);
    QPixmap px;
    if (QGuiApplication::platformName() == QLatin1String("xcb"))
        if (QScreen *s = QGuiApplication::primaryScreen())
            px = s->grabWindow(0);
    if (px.isNull())
        px = mw->grab();
    const QString f = QDir(g_shots).filePath(QString("%1-%2.png").arg(flow, g_theme.toLower()));
    if (px.save(f))
        g_shotFiles << f;
}

static QString head(const QString &repo) {
    return git(repo, {"log", "-1", "--format=%s"}).out;
}

static QString branch(const QString &repo) {
    return git(repo, {"rev-parse", "--abbrev-ref", "HEAD"}).out;
}

// Types a message and presses Commit, all by keyboard.
static bool commitByKeys(const QString &message, const QString &repo) {
    if (!focusTo(child<QPlainTextEdit>("commitMessage"), "commit message"))
        return false;
    type(message);
    if (!focusTo(child<QPushButton>("commitBtn"), "Commit"))
        return false;
    Done d;
    key(Qt::Key_Space);
    d.wait();
    return d.last->ok && head(repo) == message;
}

// No flow may meet a message box: one that shows is a failure, closed so
// the run goes on instead of waiting for an answer.
static QStringList g_boxes;
static void watchForMessageBoxes() {
    auto *timer = new QTimer(qApp);
    timer->setInterval(500);
    QObject::connect(timer, &QTimer::timeout, []() {
        for (QWidget *w : QApplication::topLevelWidgets())
            if (auto *box = qobject_cast<QMessageBox *>(w))
                if (box->isVisible()) {
                    g_boxes << g_theme + ": " + box->windowTitle() + " / " + box->text().left(200);
                    box->reject();
                }
    });
    timer->start();
}

static void runFlows(const QString &theme, const QString &dir) {
    g_theme = theme;
    std::printf("== %s ==\n", qPrintable(theme));
    const QString server = dir + "/server.git";
    const QString seed = dir + "/seed";
    const QString work = dir + "/work";
    QDir().mkpath(seed);
    QDir().mkpath(work);
    git(dir, {"init", "-q", "--bare", server});
    git(seed, {"init", "-q"});
    put(seed, "a.txt", "one\ntwo\n");
    git(seed, {"add", "-A"});
    git(seed, {"commit", "-q", "-m", "first"});
    git(seed, {"remote", "add", "origin", server});
    git(seed, {"push", "-q", "-u", "origin", "main"});
    put(work, "notes.txt", "notes\n");

    Config::instance().theme = theme;
    MainWindow mw(true);
    g_main = &mw;
    mw.move(0, 0);
    mw.resize(1280, 800);
    mw.show();
    activate(&mw);
    pump(200);
    auto *tabs = mw.findChild<TabManager *>();
    mw.openFile(work + "/notes.txt");
    pump(100);

    // ---- 1. clone ----
    std::printf("-- clone from a local bare repository --\n");
    key(Qt::Key_G, Qt::ControlModifier | Qt::AltModifier);
    g_tool = nullptr;
    waitFor([tabs]() {
        g_tool = qobject_cast<GitToolWidget *>(tabs->currentWidget());
        return g_tool != nullptr;
    }, 5000);
    check("Ctrl+Alt+G opens Tahni", g_tool != nullptr);
    if (!g_tool)
        return;
    pump(300);
    check("on a folder without versions, the tab is \"Tahni\"",
          tabs->tabText(tabs->indexOf(g_tool)) == "Tahni", tabs->tabText(tabs->indexOf(g_tool)));
    const QString clone = work + "/server";
    if (focusTo(child<QPushButton>("notRepoClone"), "Clone a repository...")) {
        key(Qt::Key_Space);
        auto *cd = dialog<GitConnectDialog>();
        check("the clone dialog opens", cd != nullptr);
        if (cd && focusTo(cd->findChild<QLineEdit *>("remoteUrl"), "clone: address")) {
            type(server);
            pump(100);
            check("the folder follows the address",
                  QDir::cleanPath(cd->findChild<QLineEdit *>("cloneTarget")->text()) == clone,
                  cd->findChild<QLineEdit *>("cloneTarget")->text());
            Done d;
            key(Qt::Key_Return); // Enter runs the main button
            d.wait();
            check("Enter clones it", d.last->ok && rev(clone, "HEAD") == rev(server, "main"),
                  d.last->message);
        }
    }
    check("the tool opens the clone",
          waitFor([clone]() {
              return g_tool->engine() && QDir::cleanPath(g_tool->engine()->root()) == clone;
          }, 10000));
    settle();
    check("the tab reads \"Tahni · server\"",
          waitFor([tabs]() { return tabs->tabText(tabs->indexOf(g_tool)) == "Tahni \u00B7 server"; },
                  5000),
          tabs->tabText(tabs->indexOf(g_tool)));
    shot(&mw, "1-clone");

    // ---- 2. edit, stage, commit, push ----
    std::printf("-- edit, tick, commit, push --\n");
    mw.openFile(clone + "/a.txt");
    pump(100);
    Editor *ed = mw.currentEditor();
    check("a.txt opens in the editor", ed != nullptr);
    if (ed) {
        ed->setFocus();
        pump(30);
#ifdef Q_OS_MACOS
        // The end of the document is Cmd+Down on macOS (QScintilla's Mac
        // keys; Cmd+End does nothing there).
        key(Qt::Key_Down, Qt::ControlModifier);
#else
        key(Qt::Key_End, Qt::ControlModifier);
#endif
        type("three");
        key(Qt::Key_Return);
        key(Qt::Key_S, Qt::ControlModifier);
        pump(100);
        check("Ctrl+S saves the edit", get(clone, "a.txt") == "one\ntwo\nthree\n",
              QString::fromUtf8(get(clone, "a.txt")));
    }
    key(Qt::Key_G, Qt::ControlModifier | Qt::AltModifier);
    pump(100);
    check("Ctrl+Alt+G brings back the clone's Tahni tab", tabs->currentWidget() == g_tool);
    // The editor's part is done. The flows below change a.txt from outside,
    // as another program would, and a change from another program to a file
    // open in a tab asks whether to reload it (only one seen within about
    // 2 s of a Tahni action counts as Tahni's own). With the tab left open
    // the run depended on the runner's speed: on macOS the File Changed box
    // put the a.txt tab in front of Tahni, and on Windows any QMessageBox
    // under offscreen crashes the test.
    if (ed && !ed->isModified()) {
        emit tabs->tabCloseRequested(tabs->indexOf(ed));
        ed = nullptr;
        pump(50);
    }
    auto *changes = child<QTreeWidget>("changesList");
    check("the saved file shows in Changes",
          waitFor([changes]() {
              return changes->topLevelItemCount() == 1 &&
                     changes->topLevelItem(0)->text(0) == "a.txt";
          }, 15000));
    if (focusTo(changes, "Changes list")) {
        key(Qt::Key_Home);
        Done d;
        key(Qt::Key_Space);
        d.wait();
        check("Space ticks the file (staged)",
              git(clone, {"diff", "--cached", "--name-only"}).out == "a.txt", d.last->message);
    }
    check("Commit by keyboard", commitByKeys("three by keyboard", clone), head(clone));
    if (focusTo(child<QPushButton>("pushBtn"), "Push")) {
        Done d;
        key(Qt::Key_Space);
        d.wait();
        check("Push uploads it", d.last->ok && rev(server, "main") == rev(clone, "HEAD"),
              d.last->message);
    }
    shot(&mw, "2-commit-push");

    // ---- 3. branch, switch, merge with a conflict ----
    std::printf("-- branch, switch, merge with a conflict, Keep mine, Continue --\n");
    if (focusTo(child<QLineEdit>("newBranchName"), "New branch name")) {
        type("feature");
        Done d;
        key(Qt::Key_Return);
        d.wait();
        check("Enter in the name creates and switches to the branch", branch(clone) == "feature",
              d.last->message);
    }
    put(clone, "a.txt", "FEATURE\ntwo\nthree\n");
    g_tool->refreshAll();
    settle();
    check("commit on feature", commitByKeys("feature edit", clone), head(clone));
    auto *sidebar = child<QTreeWidget>("gitSidebar");
    if (focusTo(sidebar, "Branches list")) {
        const bool at = rowTo(sidebar, [](QTreeWidgetItem *it) {
            return it->text(0) == "main" || it->text(0).startsWith("main  ");
        });
        check("Down reaches main in the branches list", at,
              sidebar->currentItem() ? sidebar->currentItem()->text(0) : QString());
        Done d;
        key(Qt::Key_Return);
        d.wait();
        check("Enter on main checks it out", branch(clone) == "main", branch(clone));
    }
    put(clone, "a.txt", "MAIN\ntwo\nthree\n");
    g_tool->refreshAll();
    settle();
    check("commit on main", commitByKeys("main edit", clone), head(clone));
    const QString beforeMerge = rev(clone, "HEAD");
    if (focusTo(child<QPushButton>("mergeBtn"), "Merge...")) {
        key(Qt::Key_Space);
        auto *md = dialog<GitMergeDialog>();
        check("Merge... opens the merge dialog", md != nullptr);
        auto *list = md ? md->findChild<QListWidget *>("mergeBranches") : nullptr;
        if (list && focusTo(list, "merge: branch list")) {
            key(Qt::Key_Home);
            for (int i = 0; i < 10 && list->currentItem() && list->currentItem()->text() != "feature";
                 ++i)
                key(Qt::Key_Down);
            Done d;
            key(Qt::Key_Return);
            d.wait();
            check("Enter merges feature and stops on the conflict",
                  !d.last->ok && d.last->errorKind == "conflict",
                  d.last->errorKind + ": " + d.last->message);
        }
    }
    QPushButton *mine = nullptr;
    for (QWidget *row : g_tool->findChildren<QWidget *>("conflictRow"))
        if (row->isVisible() && row->property("path").toString() == "a.txt")
            mine = row->findChild<QPushButton *>("keepMine");
    shot(&mw, "3-conflict");
    if (focusTo(mine, "conflict: Keep mine")) {
        Done d;
        key(Qt::Key_Space);
        d.wait();
        check("Keep mine resolves it", g_tool->status().conflicts().isEmpty(), d.last->message);
    }
    if (focusTo(child<QPushButton>("continueOperation"), "conflict: Continue")) {
        Done d;
        key(Qt::Key_Space);
        d.wait();
        check("Continue finishes the merge, my side kept",
              g_tool->status().state.isEmpty() &&
                  git(clone, {"rev-list", "--parents", "-n", "1", "HEAD"}).out.split(' ').size() ==
                      3 &&
                  get(clone, "a.txt") == "MAIN\ntwo\nthree\n",
              d.last->message);
    }
    shot(&mw, "3-merged");

    // ---- 4. Undo of the merge ----
    std::printf("-- Undo of that merge from the activity log --\n");
    auto *activity = child<QTreeWidget>("activityList");
    if (focusTo(activity, "activity log")) {
        key(Qt::Key_Home);
        QTreeWidgetItem *top = activity->currentItem();
        const GitActivityEntry *e =
            top ? g_tool->engine()->activity().find(top->data(0, Qt::UserRole + 8).toString())
                : nullptr;
        check("Home selects the newest action, the merge, with Undo",
              e && e->canUndo() && (e->action.contains("merge") || e->action.contains("continue")),
              e ? e->action : QString("none"));
        if (focusTo(child<QPushButton>("undoSelected"), "activity: Undo")) {
            Done d;
            key(Qt::Key_Space);
            answerDialogs();
            d.wait();
            check("Undo puts main back before the merge", rev(clone, "HEAD") == beforeMerge,
                  d.last->message + " / " + head(clone));
        }
    }
    shot(&mw, "4-undo-merge");

    // ---- 5. stash and pop ----
    std::printf("-- stash and pop --\n");
    put(clone, "a.txt", "MAIN\ntwo\nthree\nput aside\n");
    g_tool->refreshAll();
    settle();
    if (focusTo(child<QLineEdit>("stashNote"), "Stash note")) {
        type("wip");
        if (focusTo(child<QPushButton>("stashPush"), "Stash")) {
            Done d;
            key(Qt::Key_Space);
            d.wait();
            check("Stash puts the change aside", get(clone, "a.txt") == "MAIN\ntwo\nthree\n",
                  d.last->message);
        }
    }
    if (focusTo(sidebar, "Branches list (stashes)")) {
        const bool at = rowTo(sidebar, [](QTreeWidgetItem *it) {
            return it->parent() && it->text(0).contains("wip");
        });
        check("Down reaches the stash", at,
              sidebar->currentItem() ? sidebar->currentItem()->text(0) : QString());
        shot(&mw, "5-stash");
        check("the Menu key opens the stash's menu", opensMenu([]() { menuKey(); }));
        check("so does Shift+F10", opensMenu([]() { key(Qt::Key_F10, Qt::ShiftModifier); }));
        // A refresh can land between two keys (an action's, or one for a
        // change on disk, which macOS reports late): the row stays current.
        g_tool->refreshAll();
        settle();
        check("a refresh keeps the stash as the current row",
              sidebar->currentItem() && sidebar->currentItem()->text(0).contains("wip"),
              sidebar->currentItem() ? sidebar->currentItem()->text(0) : QString("(none)"));
        Done d;
        auto picked = armMenu(QCoreApplication::translate("GitToolWidget", "Pop (bring back)"));
        key(Qt::Key_Return); // Enter on a stash: its menu
        d.wait();
        check("Enter opens the stash's menu and Pop brings the change back",
              !picked->isEmpty() && get(clone, "a.txt") == "MAIN\ntwo\nthree\nput aside\n",
              *picked + " / " + d.last->message);
    }
    put(clone, "a.txt", "MAIN\ntwo\nthree\n");
    g_tool->refreshAll();
    settle();

    // ---- 6. squash two commits, then Undo ----
    std::printf("-- squash two commits, then Undo --\n");
    put(clone, "b.txt", "b1\n");
    g_tool->refreshAll();
    settle();
    commitByKeys("squash me 1", clone);
    put(clone, "b.txt", "b1\nb2\n");
    g_tool->refreshAll();
    settle();
    commitByKeys("squash me 2", clone);
    const QString s2 = rev(clone, "HEAD");
    const QString base1 = rev(clone, "HEAD~2");
    const int countBefore = git(clone, {"rev-list", "--count", "HEAD"}).out.toInt();
    auto *hist = child<QTreeView>("historyView");
    auto *model = qobject_cast<GitHistoryModel *>(hist->model());
    waitFor([model, s2]() { return model && model->rowOf(s2) >= 0; }, 10000);
    if (focusTo(hist, "History")) {
        key(Qt::Key_Home);
        key(Qt::Key_Down, Qt::ShiftModifier);
        const int picked = hist->selectionModel()->selectedRows().size();
        check("Home, Shift+Down selects the two newest commits", picked == 2,
              QString::number(picked));
        if (focusTo(child<QPushButton>("rewriteSquash"), "Squash...")) {
            key(Qt::Key_Space);
            auto *rd = dialog<GitRewriteDialog>();
            check("Squash... opens the rewrite dialog", rd != nullptr);
            if (rd && focusTo(rd->findChild<QPushButton *>("rewriteRun"), "squash: Run")) {
                Done d;
                key(Qt::Key_Space);
                answerDialogs();
                d.wait();
                check("the squash leaves one commit for the two",
                      git(clone, {"rev-list", "--count", "HEAD"}).out.toInt() == countBefore - 1 &&
                          rev(clone, "HEAD~1") == base1 && get(clone, "b.txt") == "b1\nb2\n",
                      d.last->message);
            }
        }
    }
    shot(&mw, "6-squash");
    if (focusTo(activity, "activity log")) {
        key(Qt::Key_Home);
        if (focusTo(child<QPushButton>("undoSelected"), "activity: Undo")) {
            Done d;
            key(Qt::Key_Space);
            answerDialogs();
            d.wait();
            check("Undo brings both commits back", rev(clone, "HEAD") == s2, d.last->message);
        }
    }
    shot(&mw, "6-squash-undone");

    // ---- 7. a terminal commit while the tab is open ----
    // "Your terminal", next to the activity log (GIT_MANUAL_CHECK row 12).
    std::printf("-- a git commit in Tahni's terminal: the panels follow --\n");
    put(clone, "c.txt", "from the terminal\n");
    auto *term = child<TerminalWidget>("gitTerminal");
    QLineEdit *prompt = term ? term->inputField() : nullptr;
    if (focusTo(prompt, "terminal prompt")) {
        QSignalSpy ran(term, &TerminalWidget::commandFinished);
        type("git add c.txt && git commit -q -m \"from the terminal\"");
        key(Qt::Key_Return);
        check("the command runs", waitFor([&ran]() { return ran.count() >= 1; }, 30000));
        const QString oid = rev(clone, "HEAD");
        check("git committed it", head(clone) == "from the terminal", head(clone));
        check("History shows the commit by itself",
              waitFor([model, oid]() { return model->rowOf(oid) >= 0; }, 15000));
        check("Changes has nothing left",
              waitFor([changes]() { return changes->topLevelItemCount() == 0; }, 15000));
        // Its entry is logged by its own job, which can land after History.
        const QString fromTerminal = QCoreApplication::translate("GitToolWidget", "terminal");
        waitFor(
            [activity, fromTerminal]() {
                return activity->topLevelItemCount() &&
                       activity->topLevelItem(0)->text(2) == fromTerminal;
            },
            15000);
        QTreeWidgetItem *top = activity->topLevelItemCount() ? activity->topLevelItem(0) : nullptr;
        check("the activity log lists it, from the terminal",
              top && top->text(2) == QCoreApplication::translate("GitToolWidget", "terminal"),
              top ? top->text(1) + " | " + top->text(2) : QString());
    }
    shot(&mw, "7-terminal-commit");
    {
        // A terminal outside Notepatra: the open tab follows by itself.
        settle();
        pump(800); // the terminal commit's own refresh is over
        put(clone, "d.txt", "outside\n");
        git(clone, {"add", "d.txt"});
        QElapsedTimer t;
        t.start();
        git(clone, {"commit", "-q", "-m", "from outside"});
        const QString out = rev(clone, "HEAD");
        const bool followed = waitFor([model, out]() { return model->rowOf(out) >= 0; }, 2000);
        check("a commit from a terminal outside Notepatra shows in History within 2 s",
              followed, QString("%1 ms").arg(t.elapsed()));
        check("and Changes has nothing left",
              waitFor([changes]() { return changes->topLevelItemCount() == 0; }, 2000));
        shot(&mw, "7-outside-commit");
        settle();
    }

    // ---- 8. the live language switch ----
    std::printf("-- the live language switch --\n");
    QString chosen;
    bool prefsSeen = false;
    {
        // Settings (Alt+G) > Preferences (P): the language, then Enter (OK).
        auto *timer = new QTimer;
        const QPointer<QTimer> alive(timer);
        timer->setInterval(50);
        auto tries = std::make_shared<int>(0);
        QObject::connect(timer, &QTimer::timeout, [timer, tries, &chosen, &prefsSeen]() {
            auto *dlg = qobject_cast<PreferencesDialog *>(QApplication::activeModalWidget());
            if (!dlg) {
                if (++*tries > 200) {
                    timer->stop();
                    timer->deleteLater();
                }
                return;
            }
            timer->stop();
            timer->deleteLater();
            prefsSeen = true;
            activate(dlg);
            auto *combo = dlg->findChild<QComboBox *>("uiLanguageCombo");
            if (focusTo(combo, "Preferences: Interface language")) {
                for (int i = 0; i < 12 && combo->currentData().toString() != "de"; ++i)
                    key(Qt::Key_Down);
                chosen = combo->currentData().toString();
            }
            key(Qt::Key_Return);
            if (QApplication::activeModalWidget() == dlg)
                dlg->reject();
        });
        timer->start();
#ifdef Q_OS_MACOS
        // macOS has no menu mnemonics (Qt turns them off there), so Alt+G
        // opens nothing. Preferences goes to the application menu by its
        // role, where Qt gives it Cmd+, ; the offscreen plugin has no
        // application menu, so the role is checked and the action run. The
        // dialog is still driven by keyboard.
        QAction *prefsAct = nullptr;
        for (QAction *a : mw.findChildren<QAction *>())
            if (a->menuRole() == QAction::PreferencesRole)
                prefsAct = a;
        check("Preferences is in the application menu (Cmd+,)", prefsAct != nullptr);
        if (prefsAct)
            prefsAct->trigger();
#else
        key(Qt::Key_G, Qt::AltModifier);
        pump(100);
        if (qobject_cast<QMenu *>(QApplication::activePopupWidget()))
            key(Qt::Key_P);
#endif
        waitFor([&prefsSeen, alive]() { return prefsSeen || !alive; }, 12000);
        pump(300);
    }
#ifdef Q_OS_MACOS
    check("Preferences opens from the application menu's entry", prefsSeen);
#else
    check("Settings > Preferences opens by keyboard", prefsSeen);
#endif
    if (chosen == "de") {
        pump(300);
        const QString tools = QCoreApplication::translate("MainWindow", "&Tools");
        bool german = false;
        for (QAction *a : mw.menuBar()->actions())
            german = german || (a->menu() && a->text() == tools && tools != "&Tools");
        check("the window switched to German", UiLanguage::inEffect() == "de" && german,
              UiLanguage::inEffect() + " " + tools);
        check("the tab still reads \"Tahni · server\" (names are not translated)",
              tabs->tabText(tabs->indexOf(g_tool)) == "Tahni \u00B7 server",
              tabs->tabText(tabs->indexOf(g_tool)));
        if (focusTo(child<QPushButton>("fetchBtn"), "Fetch (in German)")) {
            Done d;
            key(Qt::Key_Space);
            d.wait();
            check("Tahni works on in German: Fetch", d.last->ok, d.last->message);
        }
        bool status = false;
        if (auto *sb = mw.findChild<NppStatusBar *>())
            for (QLabel *l : sb->findChildren<QLabel *>())
                status = status || (l->isVisible() && l->text().trimmed() == "Tahni \u00B7 server");
        check("the status bar still names the tab", status);
        shot(&mw, "8-language-de");
    } else {
        check("Preferences offers Deutsch", false, chosen);
    }
    // The pseudo-locale has every string of the tool (a test language,
    // not offered in Preferences).
    const QString got = UiRetranslate::switchTo("en_XA", "native");
    if (got == "en_XA" &&
        QCoreApplication::translate("GitToolWidget", "Fetch").contains(QChar(0x27e6))) {
        pump(300);
        settle();
        const QString fetch = child<QPushButton>("fetchBtn") ? child<QPushButton>("fetchBtn")->text()
                                                             : QString();
        check("the tool's buttons follow the switch", fetch.contains(QChar(0x27e6)), fetch);
        // "Tahni · <folder>" is a name and a folder: it stays as it is.
        const QString title = tabs->tabText(tabs->indexOf(g_tool));
        check("the tab title stays \"Tahni · <folder>\" after the switch",
              title.startsWith(QStringLiteral("Tahni \u00B7 ")) && !title.contains(QChar(0x27e6)) &&
                  title.size() > 8,
              title);
        bool status = false;
        if (auto *sb = mw.findChild<NppStatusBar *>())
            for (QLabel *l : sb->findChildren<QLabel *>())
                status = status || (l->isVisible() && l->text().trimmed() == title);
        check("and the status bar names it", status);
        shot(&mw, "8-language-pseudo");
    } else {
        std::printf("  SKIP: no en_XA catalogue (%s)\n", qPrintable(got));
    }
    UiRetranslate::switchTo("en", "native");
    Config::instance().uiLanguage = QString();
    pump(200);
    g_tool = nullptr;
    g_main = nullptr;
}

// ---- 9. what the old Git panel did, and a terminal outside ----

static QByteArray utf16(const QString &s, bool le) {
    QByteArray b = le ? QByteArray("\xff\xfe", 2) : QByteArray("\xfe\xff", 2);
    for (QChar c : s) {
        const ushort u = c.unicode();
        b.append(char(le ? (u & 0xff) : (u >> 8)));
        b.append(char(le ? (u >> 8) : (u & 0xff)));
    }
    return b;
}

struct IndexStamp {
    QByteArray bytes;
    qint64 mtime = 0;
    bool operator==(const IndexStamp &o) const {
        return bytes == o.bytes && mtime == o.mtime;
    }
};
static IndexStamp indexStamp(const QString &gitDir) {
    const QString p = gitDir + "/index";
    return {get(gitDir, "index"), QFileInfo(p).lastModified().toMSecsSinceEpoch()};
}

static QTreeWidgetItem *sidebarRow(const QString &name) {
    auto *sidebar = child<QTreeWidget>("gitSidebar");
    for (QTreeWidgetItemIterator it(sidebar); sidebar && *it; ++it)
        if ((*it)->text(0) == name || (*it)->text(0).startsWith(name + "  "))
            return *it;
    return nullptr;
}

static int watchedPaths() {
    int n = 0;
    for (QFileSystemWatcher *w : g_tool->findChildren<QFileSystemWatcher *>())
        n += w->directories().size() + w->files().size();
    return n;
}

static void parityFlows(const QString &theme, const QString &dir) {
    g_theme = theme;
    std::printf("== %s: what the old Git panel did, and a terminal outside ==\n", qPrintable(theme));
    const QString repo = dir + "/repo";
    const QString wt = dir + "/repo-side";
    QDir().mkpath(repo);
    git(repo, {"init", "-q"});
    const QString hindiName = QString::fromUtf8("\xe0\xa4\xa8\xe0\xa5\x8b\xe0\xa4\x9f.txt");
    const QString hindiBody = QString::fromUtf8("\xe0\xa4\xa8\xe0\xa4\xae\xe0\xa4\xb8\xe0\xa5"
                                                "\x8d\xe0\xa4\xa4\xe0\xa5\x87\n");
    const QString u16Old = QString::fromUtf8("a\r\nb \xc4\x8d\r\nlast\r\n");
    const QString u16New = QString::fromUtf8("a\r\n\xe0\xa4\x8d" "b \xc4\x8d \xe0\xb4\x85\r\nlast\r\n");
    put(repo, "a.txt", "one\n");
    put(repo, "open-me.txt", "the tab in the editor (never written from outside)\n");
    put(repo, hindiName, "old\n");
    put(repo, "u16le.txt", utf16(u16Old, true));
    put(repo, "u16be.txt", utf16(u16Old, false));
    git(repo, {"add", "-A"});
    git(repo, {"commit", "-q", "-m", "first"});
    git(repo, {"worktree", "add", "-q", "-b", "side", wt});

    Config::instance().theme = theme;
    MainWindow mw(true);
    g_main = &mw;
    mw.move(0, 0);
    mw.resize(1280, 800);
    mw.show();
    activate(&mw);
    pump(200);
    auto *tabs = mw.findChild<TabManager *>();
    auto *fx = mw.findChild<FileExplorer *>();
    check("the Files Explorer has no folder yet", fx && fx->workspaceRoot().isEmpty(),
          fx ? fx->workspaceRoot() : QString("no explorer"));
    const bool fxShown = fx && !fx->isHidden();
    mw.openFile(repo + "/open-me.txt");
    pump(100);

    // ---- Tools: one Tahni entry, picked by keyboard ----
    std::printf("-- Tools > Tahni --\n");
    QAction *old = nullptr;
    for (QAction *a : mw.findChildren<QAction *>())
        if (QString(a->text()).remove('&') == "Git Integration (inbuilt)")
            old = a;
    check("no \"Git Integration (inbuilt)\" entry is left", old == nullptr);
    auto *gitAct = mw.findChild<QAction *>("actGitTool");
    QMenu *toolsMenu = nullptr;
    if (gitAct)
        for (QWidget *w : gitAct->associatedWidgets())
            if (auto *m = qobject_cast<QMenu *>(w))
                if (QString(m->title()).remove('&') == "Tools")
                    toolsMenu = m;
    check("Tahni is in the Tools menu", toolsMenu != nullptr);
    int tahniEntries = 0;
    if (toolsMenu)
        for (QAction *a : toolsMenu->actions()) {
            const QString t = QString(a->text()).remove('&');
            if (t.contains("Tahni") || t.contains("Git"))
                ++tahniEntries;
        }
    check("the Tools menu lists Tahni once", tahniEntries == 1,
          QString::number(tahniEntries) + " entries");
    // Alt+T, then Down to it, then Enter: as a user picks it.
    bool picked = false;
    {
        auto *timer = new QTimer;
        const QPointer<QTimer> alive(timer);
        timer->setInterval(40);
        auto tries = std::make_shared<int>(0);
        QObject::connect(timer, &QTimer::timeout, [timer, tries, &picked, &mw]() {
            auto *menu = qobject_cast<QMenu *>(QApplication::activePopupWidget());
            if (!menu) {
                if (++*tries > 150) {
                    timer->stop();
                    timer->deleteLater();
                }
                return;
            }
            timer->stop();
            timer->deleteLater();
            for (int i = 0; i < 80; ++i) {
                QAction *a = menu->activeAction();
                if (a && a->objectName() == "actGitTool") {
                    picked = true;
                    shot(&mw, "9-tools-git-tahni");
                    QTest::keyClick(menu, Qt::Key_Return);
                    return;
                }
                QTest::keyClick(menu, Qt::Key_Down);
            }
            QTest::keyClick(menu, Qt::Key_Escape);
        });
        timer->start();
#ifdef Q_OS_MACOS
        // No Alt+T on macOS (no menu mnemonics; the system's Ctrl+F2 reaches
        // the native menu bar, which the offscreen plugin has not): the Tools
        // menu opens from the menu bar, then Down and Enter as elsewhere.
        if (toolsMenu)
            mw.menuBar()->setActiveAction(toolsMenu->menuAction());
#else
        key(Qt::Key_T, Qt::AltModifier);
#endif
        waitFor([alive]() { return !alive; }, 8000);
        pump(200);
    }
#ifdef Q_OS_MACOS
    check("Tools from the menu bar, Down to Tahni, Enter", picked);
#else
    check("Alt+T, Down to Tahni, Enter", picked);
#endif
    g_tool = nullptr;
    waitFor([tabs]() {
        g_tool = qobject_cast<GitToolWidget *>(tabs->currentWidget());
        return g_tool && g_tool->engine();
    }, 8000);
    check("it opens Tahni on the file's repository",
          g_tool && g_tool->engine() &&
              QDir::cleanPath(g_tool->engine()->root()) == QDir::cleanPath(repo));
    if (!g_tool) { // the rest still runs, on the Tahni that Ctrl+Alt+G opens
        mw.openFile(repo + "/open-me.txt");
        pump(100);
        key(Qt::Key_G, Qt::ControlModifier | Qt::AltModifier);
        waitFor([tabs]() {
            g_tool = qobject_cast<GitToolWidget *>(tabs->currentWidget());
            return g_tool && g_tool->engine();
        }, 8000);
    }
    if (!g_tool || !g_tool->engine()) {
        g_main = nullptr;
        return;
    }
    settle();
    int tahniTabs = 0;
    if (QAction *t = mw.findChild<QAction *>("actGitTool")) {
        t->trigger();
        pump(100);
    }
    for (int i = 0; i < tabs->count(); ++i)
        tahniTabs += qobject_cast<GitToolWidget *>(tabs->widget(i)) != nullptr;
    check("Tools > Tahni then shows the same tab (one Tahni per repository)",
          tahniTabs == 1 && tabs->currentWidget() == g_tool, QString::number(tahniTabs));

    // ---- the Files Explorer follows the repository ----
    check("the Files Explorer now has the repository as its folder",
          waitFor([fx, repo]() {
              return QDir::cleanPath(fx->workspaceRoot()) == QDir::cleanPath(repo);
          }, 3000),
          fx->workspaceRoot());
    check("and stays as it was (shown or hidden)", fx && !fx->isHidden() == fxShown);

    // ---- Ctrl+Enter in the message commits ----
    std::printf("-- Ctrl+Enter commits --\n");
    put(repo, "a.txt", "one\ntwo\n");
    g_tool->refreshAll();
    settle();
    const QString before = rev(repo, "HEAD");
    if (focusTo(child<QPlainTextEdit>("commitMessage"), "commit message")) {
        key(Qt::Key_Return, Qt::ControlModifier); // no message: nothing happens
        pump(300);
        settle();
        check("Ctrl+Enter with no message commits nothing", rev(repo, "HEAD") == before);
        type("by ctrl enter");
        Done d;
        key(Qt::Key_Return, Qt::ControlModifier);
        d.wait();
        check("Ctrl+Enter in the message commits", head(repo) == "by ctrl enter", head(repo));
        check("the message stays one line (Ctrl+Enter is not a new line)",
              git(repo, {"log", "-1", "--format=%B"}).out == "by ctrl enter",
              git(repo, {"log", "-1", "--format=%B"}).out);
    }

    // ---- stash Apply keeps the stash ----
    std::printf("-- stash Apply --\n");
    put(repo, "a.txt", "one\ntwo\nkept aside\n");
    g_tool->refreshAll();
    settle();
    if (focusTo(child<QLineEdit>("stashNote"), "Stash note")) {
        type("keep me");
        if (focusTo(child<QPushButton>("stashPush"), "Stash")) {
            Done d;
            key(Qt::Key_Space);
            d.wait();
        }
    }
    check("the change is put aside", get(repo, "a.txt") == "one\ntwo\n");
    auto *sidebar = child<QTreeWidget>("gitSidebar");
    if (focusTo(sidebar, "Branches list (stashes)")) {
        const bool at = rowTo(sidebar, [](QTreeWidgetItem *it) {
            return it->parent() && it->text(0).contains("keep me");
        });
        check("Down reaches the stash", at);
        Done d;
        auto choice = armMenu(QCoreApplication::translate("GitToolWidget", "Apply (keep it in the list)"));
        key(Qt::Key_Return);
        d.wait();
        check("its menu offers Apply, which brings the change back",
              !choice->isEmpty() && get(repo, "a.txt") == "one\ntwo\nkept aside\n",
              *choice + " / " + d.last->message);
        check("and the stash stays in the list",
              git(repo, {"stash", "list"}).out.split('\n', Qt::SkipEmptyParts).size() == 1,
              git(repo, {"stash", "list"}).out);
    }
    git(repo, {"stash", "drop", "-q"});
    git(repo, {"checkout", "-q", "--", "a.txt"});

    // ---- diffs of UTF-16 and Hindi files, English titles for MCP ----
    std::printf("-- your changes: UTF-16 and Hindi files --\n");
    put(repo, "u16le.txt", utf16(u16New, true));
    put(repo, "u16be.txt", utf16(u16New, false));
    put(repo, hindiName, hindiBody.toUtf8());
    g_tool->refreshAll();
    settle();
    const QString want = QString(u16New).remove('\r');
    const QString wantOld = QString(u16Old).remove('\r');
    auto *changes = child<QTreeWidget>("changesList");
    for (const QString &name : {QString("u16le.txt"), QString("u16be.txt"), hindiName}) {
        if (!focusTo(changes, "Changes list"))
            break;
        const bool at = rowTo(changes, [name](QTreeWidgetItem *it) { return it->text(0) == name; });
        check(name + ": Down reaches it in Changes", at);
        QSignalSpy spy(g_tool, &GitToolWidget::textDiffRequested);
        const int tabsBefore = tabs->count();
        key(Qt::Key_Return);
        waitFor([&spy]() { return spy.count() > 0; }, 5000);
        const bool hindi = name == hindiName;
        const QString l = spy.isEmpty() ? QString() : spy.first().at(1).toString();
        const QString r = spy.isEmpty() ? QString() : spy.first().at(3).toString();
        check(name + ": Enter shows its changes as text, both sides decoded",
              !spy.isEmpty() && l == (hindi ? QString("old\n") : wantOld) &&
                  r == (hindi ? hindiBody : want),
              spy.isEmpty() ? QString("no text diff") : l + " | " + r);
        QWidget *cmp = tabs->count() > tabsBefore ? tabs->currentWidget() : nullptr;
        const QString wire = cmp ? cmp->property("npWireTitle").toString() : QString();
        check(name + ": the diff tab tells MCP its English title",
              wire == name + ": your changes", wire);
        if (cmp)
            tabs->removeTab(tabs->indexOf(cmp));
        key(Qt::Key_G, Qt::ControlModifier | Qt::AltModifier);
        pump(100);
        settle();
    }
    git(repo, {"checkout", "-q", "--", "."});
    g_tool->refreshAll();
    settle();

    // ---- a terminal outside Notepatra ----
    std::printf("-- git in a terminal outside Notepatra --\n");
    auto *model = qobject_cast<GitHistoryModel *>(child<QTreeView>("historyView")->model());
    check("Tahni watches the repository while its tab shows", watchedPaths() > 0,
          QString::number(watchedPaths()));
    pump(800);
    {
        QElapsedTimer t;
        t.start();
        put(repo, "e.txt", "outside\n");
        git(repo, {"add", "e.txt"});
        git(repo, {"commit", "-q", "-m", "outside one"});
        const QString oid = rev(repo, "HEAD");
        check("an outside commit shows in History within 2 s, no Refresh",
              waitFor([model, oid]() { return model->rowOf(oid) >= 0; }, 2000),
              QString("%1 ms").arg(t.elapsed()));
        shot(&mw, "9-outside-commit");
    }
    settle();
    pump(800);
    {
        // A burst (a script making ten branches): one refresh, not ten.
        QSignalSpy refreshed(g_tool, &GitToolWidget::refreshed);
        for (int i = 0; i < 10; ++i) {
            git(repo, {"branch", QString("burst-%1").arg(i)});
            pump(40);
        }
        const bool all = waitFor([]() { return sidebarRow("burst-9") != nullptr; }, 2500);
        pump(900);
        check("a burst of outside changes shows in full", all);
        check("and refreshes once or twice, not per change", refreshed.count() >= 1 &&
                                                                 refreshed.count() <= 2,
              QString::number(refreshed.count()));
    }
    {
        // The refresh leaves the index alone, though a plain git status
        // would rewrite it now (newer file times).
        settle();
        pump(800);
        for (const QString &f : {QString("a.txt"), QString("e.txt")}) {
            const QByteArray b = get(repo, f);
            QFile::remove(QDir(repo).filePath(f));
            put(repo, f, b);
            QFile h(QDir(repo).filePath(f));
            if (h.open(QIODevice::ReadWrite))
                h.setFileTime(QDateTime::currentDateTime().addSecs(30),
                              QFileDevice::FileModificationTime);
        }
        const IndexStamp st = indexStamp(repo + "/.git");
        git(repo, {"branch", "lock-probe"});
        check("an outside branch shows in the list within 2 s",
              waitFor([]() { return sidebarRow("lock-probe") != nullptr; }, 2000));
        settle();
        check("and that refresh left the index alone", indexStamp(repo + "/.git") == st);
        git(repo, {"update-index", "-q", "--refresh"});
    }
    {
        // Another tab in front: nothing watched; back in front, it catches up.
        mw.openFile(repo + "/open-me.txt");
        pump(200);
        check("with another tab in front, Tahni watches nothing", watchedPaths() == 0,
              QString::number(watchedPaths()));
        put(repo, "f.txt", "hidden\n");
        git(repo, {"add", "f.txt"});
        git(repo, {"commit", "-q", "-m", "while hidden"});
        const QString oid = rev(repo, "HEAD");
        key(Qt::Key_G, Qt::ControlModifier | Qt::AltModifier);
        check("shown again, History has the commit made meanwhile",
              tabs->currentWidget() == g_tool &&
                  waitFor([model, oid]() { return model->rowOf(oid) >= 0; }, 3000));
        check("and the watch is back", waitFor([]() { return watchedPaths() > 0; }, 2000));
    }
    settle();

    // ---- a linked worktree: its refs live in the main repository ----
    std::printf("-- a linked worktree --\n");
    fx->setRoot(dir); // a folder holding the worktree: kept
    mw.openFile(wt + "/open-me.txt");
    pump(100);
    key(Qt::Key_G, Qt::ControlModifier | Qt::AltModifier);
    GitToolWidget *side = nullptr;
    waitFor([tabs, &side]() {
        side = qobject_cast<GitToolWidget *>(tabs->currentWidget());
        return side && side->engine() && side->engine()->isOpen();
    }, 8000);
    check("Ctrl+Alt+G opens Tahni on the worktree",
          side && side != g_tool && side->engine() &&
              QDir::cleanPath(side->engine()->root()) == QDir::cleanPath(wt));
    if (side) {
        g_tool = side;
        settle();
        check("the Files Explorer keeps a folder that holds the worktree",
              QDir::cleanPath(fx->workspaceRoot()) == QDir::cleanPath(dir), fx->workspaceRoot());
        pump(800);
        git(repo, {"branch", "from-main-checkout"}); // written in the main .git only
        check("a branch made in the main checkout shows in the worktree's list within 2 s",
              waitFor([]() { return sidebarRow("from-main-checkout") != nullptr; }, 2000));
        auto *wmodel = qobject_cast<GitHistoryModel *>(child<QTreeView>("historyView")->model());
        put(wt, "g.txt", "in the worktree\n");
        git(wt, {"add", "g.txt"});
        git(wt, {"commit", "-q", "-m", "worktree outside"});
        const QString oid = rev(wt, "HEAD");
        check("an outside commit in the worktree shows within 2 s",
              waitFor([wmodel, oid]() { return wmodel && wmodel->rowOf(oid) >= 0; }, 2000));
        settle();
    }
    g_tool = nullptr;
    g_main = nullptr;
}

int main(int argc, char **argv) {
    QTemporaryDir tmp;
    if (!tmp.isValid())
        return 2;
    const QString base = QDir(tmp.path()).filePath("tahni flows");
    QDir().mkpath(base + "/home/.config");
    const QString globalCfg = base + "/gitconfig";
    {
        QFile f(globalCfg);
        f.open(QIODevice::WriteOnly);
        f.write("[init]\n\tdefaultBranch = main\n[advice]\n\tdetachedHead = false\n"
                "[user]\n\tname = Flow User\n\temail = flow@example.invalid\n");
    }
    qputenv("HOME", (base + "/home").toUtf8());
    qputenv("XDG_CONFIG_HOME", (base + "/home/.config").toUtf8());
    qputenv("XDG_DATA_HOME", (base + "/home/.local/share").toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", (base + "/home").toUtf8());
    qputenv("USERPROFILE", (base + "/home").toUtf8());
#endif
    qputenv("GIT_CONFIG_GLOBAL", globalCfg.toUtf8());
    qputenv("GIT_CONFIG_NOSYSTEM", "1");
    for (const char *v : {"GIT_DIR", "GIT_WORK_TREE", "GIT_INDEX_FILE", "GIT_ASKPASS",
                          "SSH_ASKPASS", "GIT_EDITOR", "GIT_SEQUENCE_EDITOR", "EMAIL",
                          "GIT_AUTHOR_NAME", "GIT_AUTHOR_EMAIL", "GIT_COMMITTER_NAME",
                          "GIT_COMMITTER_EMAIL"})
        qunsetenv(v);
    if (qEnvironmentVariableIsEmpty("QT_QPA_PLATFORM"))
        qputenv("QT_QPA_PLATFORM", "offscreen");
#ifdef Q_OS_WIN
    // Qt's offscreen plugin on Windows reads fonts only from QT_QPA_FONTDIR
    // (or Qt's lib/fonts, which Qt no longer ships). With none, every glyph
    // is a box one em wide, the header's texts need almost twice their room
    // at 1280 px, and Merge... and Fetch fold into More. The system's fonts,
    // as a user has them.
    if (!qEnvironmentVariableIsSet("QT_QPA_FONTDIR")) {
        const QDir fonts(qEnvironmentVariable("WINDIR", QStringLiteral("C:\\Windows")) +
                         QStringLiteral("\\Fonts"));
        if (fonts.exists())
            qputenv("QT_QPA_FONTDIR", fonts.absolutePath().toUtf8());
    }
#endif
    QApplication app(argc, argv);
    app.setFont(notepatraUiFont());
    UiLanguage::install(app, UiLanguage::startupCode(QString()));
    QCoreApplication::setOrganizationName("NotepatraTest");
    QCoreApplication::setApplicationName("test_git_tool_flows");
    if (qEnvironmentVariable("NOTEPATRA_I18N_DIR").isEmpty())
        qputenv("NOTEPATRA_I18N_DIR",
                QFile::encodeName(QCoreApplication::applicationDirPath() + "/i18n"));
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    std::printf("=== test_git_tool_flows ===\n");
    g_shots = qEnvironmentVariable("NP_SHOTS_DIR");
    if (!g_shots.isEmpty())
        QDir().mkpath(g_shots);

    QStringList themes = {"Light", "Dark", "Monokai"};
    if (!qEnvironmentVariable("NP_FLOW_THEMES").isEmpty()) // a quicker local round
        themes = qEnvironmentVariable("NP_FLOW_THEMES").split(' ', Qt::SkipEmptyParts);
    watchForMessageBoxes();
    for (const QString &theme : qAsConst(themes))
        runFlows(theme, base + "/" + theme);
    if (qEnvironmentVariable("NP_FLOW_PARITY") != "0")
        parityFlows(themes.contains("Dark") ? QString("Dark") : themes.first(), base + "/parity");
    g_theme.clear();
    check("no flow met a message box", g_boxes.isEmpty(), g_boxes.join("; "));
    check("every step was reached by keyboard", g_gaps.isEmpty(), g_gaps.join("; "));
    std::printf("  %d key presses\n", g_keys);
    for (const QString &f : qAsConst(g_shotFiles))
        std::printf("  shot %s\n", qPrintable(f));
    std::printf("=== %d passed, %d failed ===\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
