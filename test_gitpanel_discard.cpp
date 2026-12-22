// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_gitpanel_discard — Discard on an untracked path runs `git clean -f`,
// which deletes the files. The confirmation must say so and list them; a
// tracked file keeps the plain "Discard local changes" question.
// Driven through the real row menu against a temporary repository.

#include "src/gitpanel.h"

#include <QAbstractButton>
#include <QApplication>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QMenu>
#include <QMessageBox>
#include <QProcess>
#include <QStandardPaths>
#include <QTemporaryDir>
#include <QTimer>
#include <QTreeWidget>
#include <QTreeWidgetItemIterator>
#include <cstdio>
#include <functional>

static int g_pass = 0, g_fail = 0;
static void check(const QString &what, bool ok, const QString &detail = QString()) {
    if (ok) {
        ++g_pass;
        std::printf("  [PASS] %s\n", qPrintable(what));
    } else {
        ++g_fail;
        std::printf("  [FAIL] %s\n", qPrintable(what));
        if (!detail.isEmpty()) std::printf("         %s\n", qPrintable(detail.left(1500)));
    }
}

static QString g_repo;

static bool git(const QStringList &args) {
    QProcess p;
    p.setWorkingDirectory(g_repo);
    p.start("git", args);
    const bool ok = p.waitForStarted(5000) && p.waitForFinished(15000) &&
                    p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
    if (!ok) std::printf("  git %s failed: %s\n", qPrintable(args.join(' ')),
                         p.readAllStandardError().constData());
    return ok;
}

static void put(const QString &rel, const QByteArray &bytes) {
    const QString p = g_repo + "/" + rel;
    QDir().mkpath(QFileInfo(p).absolutePath());
    QFile f(p);
    f.open(QIODevice::WriteOnly);
    f.write(bytes);
}

static QByteArray get(const QString &rel) {
    QFile f(g_repo + "/" + rel);
    return f.open(QIODevice::ReadOnly) ? f.readAll() : QByteArray();
}

static bool waitFor(const std::function<bool()> &cond, int ms = 10000) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        if (cond()) return true;
        QApplication::processEvents(QEventLoop::AllEvents, 30);
    }
    return cond();
}

// The panel's text in the running UI language.
static QString T(const char *source, int n = -1) {
    return QCoreApplication::translate("GitPanel", source, nullptr, n);
}
static QString deletesText(int n, const QString &list) {
    return T("This is not tracked by Git, so discarding it permanently deletes "
             "%n file(s) from disk (git clean -f). They cannot be recovered:\n%1", n)
        .arg(list);
}

// Same roles as gitpanel.cpp's anonymous enum.
static const int kKindRole = Qt::UserRole + 1;
static const int kPathRole = Qt::UserRole + 2;
static const int kKindFile = 2;

static QTreeWidgetItem *findFileRow(GitPanel *panel, const QString &path, QTreeWidget **treeOut) {
    for (QTreeWidget *tree : panel->findChildren<QTreeWidget *>()) {
        for (QTreeWidgetItemIterator it(tree); *it; ++it) {
            if ((*it)->data(0, kKindRole).toInt() == kKindFile &&
                (*it)->data(0, kPathRole).toString() == path) {
                if (treeOut) *treeOut = tree;
                return *it;
            }
        }
    }
    return nullptr;
}

// Right-click the row, pick Discard, answer the confirmation with `yes`.
// Returns the confirmation's title + text ("" when no box showed).
static QString discardVia(GitPanel *panel, const QString &path, bool yes) {
    QTreeWidget *tree = nullptr;
    QTreeWidgetItem *row = nullptr;
    if (!waitFor([&] { return (row = findFileRow(panel, path, &tree)) != nullptr; })) {
        check(QStringLiteral("row for %1 is listed").arg(path), false);
        return QString();
    }
    QString seen;
    // Polls until the confirmation shows: a single zero-delay shot could run
    // before the box was up and leave it waiting forever.
    QTimer answer;
    QObject::connect(&answer, &QTimer::timeout, [&]() {
        for (QWidget *w : QApplication::topLevelWidgets()) {
            auto *box = qobject_cast<QMessageBox *>(w);
            if (!box || !box->isVisible() || !seen.isEmpty()) continue;
            seen = box->windowTitle() + QLatin1Char('\n') + box->text();
            box->button(yes ? QMessageBox::Yes : QMessageBox::No)->click();
        }
    });
    QTimer::singleShot(0, [&]() {
        auto *menu = qobject_cast<QMenu *>(QApplication::activePopupWidget());
        if (!menu) return;
        QAction *discard = nullptr;
        for (QAction *a : menu->actions())
            if (a->text() == T("Discard")) discard = a;
        menu->close();
        if (!discard) return;
        answer.start(20);
        discard->trigger();
        answer.stop();
    });
    tree->scrollToItem(row);
    emit tree->customContextMenuRequested(tree->visualItemRect(row).center());
    QApplication::processEvents();
    return seen;
}

int main(int argc, char *argv[]) {
    QTemporaryDir home;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", home.path().toUtf8());
    qputenv("QT_QPA_PLATFORM", "offscreen");
    QApplication app(argc, argv);
    setvbuf(stdout, nullptr, _IONBF, 0);
    QTimer::singleShot(100000, []() {
        std::printf("WATCHDOG: test_gitpanel_discard wedged\n");
        std::_Exit(3);
    });

#ifdef Q_OS_WIN
    // Any QMessageBox crashes the offscreen platform on Windows.
    std::printf("  [SKIP] message boxes cannot run offscreen on Windows\n");
    return 0;
#endif
    if (QStandardPaths::findExecutable("git").isEmpty()) {
        std::printf("  [SKIP] git not found on PATH\n");
        return 0;
    }
    QTemporaryDir repo;
    g_repo = QDir(repo.path()).canonicalPath();
    if (!git({"init", "-q"})) return 1;
    git({"config", "user.email", "test@example.invalid"});
    git({"config", "user.name", "Notepatra Test"});
    git({"config", "commit.gpgsign", "false"});
    put("tracked.txt", "v1\n");
    put("t*.txt", "star v1\n");
    put("glob2/base.txt", "base\n");
    git({"add", "-A"});
    if (!git({"commit", "-q", "-m", "c1"})) return 1;
    put("tracked.txt", "v2\n");
    put("junk.txt", "scratch\n");
    put("out/a.o", "a");
    put("out/b.o", "b");
    // Names git would read as patterns: each must reach only itself.
    put("glob2/*.log", "star");
    put("glob2/keep1.log", "keep");
    put("glob2/q?.txt", "q");
    put("glob2/qa.txt", "keep");
    put("glob2/br[ab].txt", "br");
    put("glob2/bra.txt", "keep");
    put("glob2/-n.txt", "dash");
    put("glob2/:(glob)x", "magic");
    put("glob2/nl\nname.txt", "newline");
    put("glob2/say \"hi\" now.txt", "quotes");
    put("t*.txt", "star v2\n");
    // An untracked folder holding a file and a nested repository.
    put("box/f.txt", "f");
    put("box/inner/g.txt", "g");
    {
        QProcess p;
        p.setWorkingDirectory(g_repo + "/box/inner");
        p.start("git", {"init", "-q"});
        p.waitForFinished(15000);
    }

    GitPanel *panel = new GitPanel;
    panel->resize(500, 700);
    panel->show();
    panel->refresh(g_repo);

    std::printf("=== untracked file ===\n");
    QString text = discardVia(panel, "junk.txt", false);
    check("a confirmation showed", !text.isEmpty());
    check("it says the file is permanently deleted and lists it",
          text.contains(deletesText(1, "junk.txt")), text);
    check("No keeps the file", QFileInfo::exists(g_repo + "/junk.txt"));
    text = discardVia(panel, "junk.txt", true);
    check("Yes deletes it", waitFor([] { return !QFileInfo::exists(g_repo + "/junk.txt"); }), text);

    std::printf("=== untracked folder ===\n");
    text = discardVia(panel, "out/", false);
    check("the folder's files are listed",
          text.contains(deletesText(2, "out/a.o\nout/b.o")), text);
    check("No keeps them", QFileInfo::exists(g_repo + "/out/a.o"));

    std::printf("=== tracked file ===\n");
    text = discardVia(panel, "tracked.txt", false);
    // QMessageBox::setWindowTitle ignores the title on macOS ("Message boxes
    // on the mac do not have a title", qmessagebox.cpp; Apple's guidelines).
#ifdef Q_OS_MACOS
    const QString discardTitle;
#else
    const QString discardTitle = T("Discard changes");
#endif
    check("a tracked file gets the plain question",
          text.startsWith(discardTitle + "\n" +
                          T("Discard local changes for:\n%1").arg("tracked.txt")) &&
              !text.contains(deletesText(1, "tracked.txt")),
          text);
    discardVia(panel, "tracked.txt", true);
    check("Yes restores the committed text", waitFor([] { return get("tracked.txt") == "v1\n"; }));

    std::printf("=== names that look like patterns ===\n");
    struct Case { const char *name; const char *other; };
    const Case cases[] = {{"glob2/*.log", "glob2/keep1.log"},
                          {"glob2/q?.txt", "glob2/qa.txt"},
                          {"glob2/br[ab].txt", "glob2/bra.txt"},
                          {"glob2/-n.txt", nullptr},
                          {"glob2/:(glob)x", nullptr}};
    for (const Case &c : cases) {
        const QString name = QString::fromUtf8(c.name);
        text = discardVia(panel, name, true);
        check(QStringLiteral("%1: the warning lists only itself").arg(name),
              text.contains(deletesText(1, name)), text);
        check(QStringLiteral("%1 is deleted").arg(name),
              waitFor([&] { return !QFileInfo::exists(g_repo + "/" + name); }));
        if (c.other)
            check(QStringLiteral("%1 is kept").arg(QString::fromUtf8(c.other)),
                  QFileInfo::exists(g_repo + "/" + QString::fromUtf8(c.other)));
    }
    put("tracked.txt", "v3\n");
    text = discardVia(panel, "t*.txt", true);
    check("restoring the tracked t*.txt leaves tracked.txt's edit alone",
          waitFor([] { return get("t*.txt") == "star v1\n"; }) && get("tracked.txt") == "v3\n");

    std::printf("=== names shown as they are ===\n");
    text = discardVia(panel, QString::fromUtf8("glob2/nl\nname.txt"), false);
    check("a newline in a name shows as a mark",
          text.contains(deletesText(1, QString::fromUtf8("glob2/nl\u21B5name.txt"))), text);
    text = discardVia(panel, QString::fromUtf8("glob2/say \"hi\" now.txt"), false);
    check("quotes and spaces show literally, not in git's quoted form",
          text.contains(deletesText(1, QString::fromUtf8("glob2/say \"hi\" now.txt"))), text);

    std::printf("=== nested repository ===\n");
    text = discardVia(panel, "box/", false);
    check("only the file is counted; the nested repository is named as kept",
          text.contains(deletesText(1, "box/f.txt")) &&
              text.contains(T("%n nested repository folder(s) are left in place.", 1)),
          text);

    // Let the panel's git runs finish: deleting it mid-run calls their
    // finished handlers on a half-destroyed panel.
    waitFor([panel] {
        for (QProcess *p : panel->findChildren<QProcess *>())
            if (p->state() != QProcess::NotRunning) return false;
        return true;
    });
    QApplication::processEvents();
    delete panel;
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
