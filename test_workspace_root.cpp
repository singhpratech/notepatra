// SPDX-License-Identifier: GPL-3.0-or-later
//
// FileExplorer draws a folder tree AND answers "what is the user working on".
// Those are different questions, and answering the second with the first caused
// a privacy bug: search_project over MCP treated the tree's display folder as a
// workspace. With no folder open that folder is $HOME, so a one-word search
// walked the user's entire profile and returned line-level content from files
// they had never opened in the editor — in the report that found this, that
// included the transcript of the session driving the tool.
//
// The same single default silently disarmed three other things that were all
// written to test `rootPath().isEmpty()` and therefore could never fire:
//   * the Coding Mode "open a folder" prompt,
//   * the AI CSV sandbox root (a SECURITY guard — it was rooted at $HOME
//     instead of being closed),
//   * the Find-in-Files default folder, whose own comment says walking $HOME
//     is "~always wrong".
//
// So the invariant under test is narrow and load-bearing: workspaceRoot() is
// empty until the user actually opens a folder, whatever the tree is showing.

#include "fileexplorer.h"

#include <QApplication>
#include <QComboBox>
#include <QLineEdit>
#include <QtTest/QtTest>
#include <QDir>
#include <QTemporaryDir>
#include <QFileSystemModel>
#include <QPushButton>
#include <QTreeView>

#include <cstdio>

static int g_pass = 0, g_fail = 0;
#define EXPECT(label, cond)                                                    \
    do {                                                                       \
        if (cond) { ++g_pass; std::printf("  [PASS] %s\n", label); }           \
        else      { ++g_fail; std::printf("  [FAIL] %s\n", label); }           \
    } while (0)

int main(int argc, char *argv[]) {
    // Isolate config/data writes: QStandardPaths must never touch the real
    // profile from a test run.
    QTemporaryDir home;
    qputenv("XDG_CONFIG_HOME", home.path().toUtf8());
    qputenv("XDG_DATA_HOME", home.path().toUtf8());
    qputenv("QT_QPA_PLATFORM", "offscreen");

    QApplication app(argc, argv);

    QTemporaryDir workspace;
    if (!workspace.isValid()) {
        std::printf("  [FAIL] could not create a temp workspace\n");
        return 1;
    }

    // ── 1. Fresh explorer: showing something, scoping nothing ─────────────
    {
        FileExplorer ex;

        // Vacuity guard. If rootPath() were empty the workspaceRoot() assertion
        // below would pass for the wrong reason and this test would be worth
        // nothing — so prove the display root really is populated first.
        EXPECT("precondition: a fresh explorer HAS a display root",
               !ex.rootPath().isEmpty());
        EXPECT("precondition: that display root is the home directory",
               QDir(ex.rootPath()).absolutePath() ==
                   QDir(QDir::homePath()).absolutePath());

        // The actual regression guard.
        EXPECT("a fresh explorer scopes NO workspace",
               ex.workspaceRoot().isEmpty());
    }

    // ── 2. After the user opens a folder, it IS the workspace ─────────────
    {
        FileExplorer ex;
        ex.setRoot(workspace.path());

        EXPECT("opening a folder sets the workspace root",
               !ex.workspaceRoot().isEmpty());
        EXPECT("the workspace root is the folder that was opened",
               QDir(ex.workspaceRoot()).absolutePath() ==
                   QDir(workspace.path()).absolutePath());
        EXPECT("display root and workspace root now agree",
               QDir(ex.rootPath()).absolutePath() ==
                   QDir(ex.workspaceRoot()).absolutePath());
    }

    // ── 3. A rejected setRoot must not fabricate a workspace ──────────────
    //
    // setRoot() ignores anything that is not a directory. It must also leave
    // the workspace unset, rather than marking it explicit while the path
    // silently stays at $HOME — that would reintroduce the original bug
    // through a different door.
    {
        FileExplorer ex;
        ex.setRoot(workspace.path() + QStringLiteral("/does-not-exist"));
        EXPECT("a non-existent path does not become the workspace",
               ex.workspaceRoot().isEmpty());

        const QString file = workspace.path() + QStringLiteral("/a-file.txt");
        QFile f(file);
        if (f.open(QIODevice::WriteOnly)) { f.write("x"); f.close(); }
        ex.setRoot(file);
        EXPECT("a FILE does not become the workspace",
               ex.workspaceRoot().isEmpty());
    }

    // ── 4. Typing must NOT latch a workspace ──────────────────────────────
    //
    // The path box is an editable QComboBox. Latching on currentTextChanged
    // meant every KEYSTROKE committed a workspace: typing a path that passes
    // through "/" made "/" the user's explicit workspace, permanently, which
    // then anchors the AI file sandbox at the filesystem root and hands
    // search_project the whole disk. Only a committed choice may latch.
    {
        FileExplorer ex;
        auto *combo = ex.findChild<QComboBox *>();
        EXPECT("precondition: the path box is an editable combo",
               combo != nullptr && combo->isEditable());
        if (combo && combo->lineEdit()) {
            // Clear first: the box is pre-filled with the home path, so typing
            // straight in appends and yields a path that does not exist — which
            // would make the "does not latch" assertion pass for the wrong
            // reason and prove nothing.
            combo->lineEdit()->clear();
            combo->lineEdit()->setFocus();

            // Type a REAL directory one character at a time. Every intermediate
            // prefix that happens to be a directory (notably the leading "/")
            // used to latch immediately.
            QTest::keyClicks(combo->lineEdit(), workspace.path());
            EXPECT("precondition: the typed text really is an existing dir",
                   QFileInfo(combo->lineEdit()->text()).isDir());
            EXPECT("typing alone does not latch a workspace",
                   ex.workspaceRoot().isEmpty());

            // Committing with Enter is a deliberate act, so it may latch.
            QTest::keyClick(combo->lineEdit(), Qt::Key_Return);
            EXPECT("pressing Enter DOES commit the typed folder",
                   QDir(ex.workspaceRoot()).absolutePath() ==
                       QDir(workspace.path()).absolutePath());
        }
    }

    // ── 5. Browsing moves the tree, never the workspace ──────────────────
    //
    // Open Folder, ↑ and double-click once set only the path box text, so the
    // tree never moved. Then they moved the tree AND the workspace, so four
    // clicks on ↑ widened the MCP file sandbox and search_project to "/" and
    // swapped the AI chat history. Now: a commit (Open Folder, Enter, a
    // dropdown pick) sets both; browsing moves only the tree and the box.
    // Checked with an ASCII and a Hindi folder name.
    auto upButton = [](FileExplorer &ex) -> QPushButton * {
        for (QPushButton *b : ex.findChildren<QPushButton *>())
            if (b->text() == QString::fromUtf8("↑")) return b;
        return nullptr;
    };
    for (const QString &name : {QStringLiteral("plain-folder"), QString::fromUtf8("नया फ़ोल्डर")}) {
        const QByteArray tag = name.toUtf8();
        const QString top = workspace.path() + "/" + name;
        const QString sub = top + "/" + QString::fromUtf8("भीतर-sub");
        QDir().mkpath(sub);
        FileExplorer ex;
        auto *tree = ex.findChild<QTreeView *>();
        auto *combo = ex.findChild<QComboBox *>();
        QPushButton *up = upButton(ex);
        if (!tree || !combo || !up) { EXPECT("precondition: tree, path box and up button", false); break; }
        auto treeRoot = [tree] {
            return QDir(tree->rootIndex().data(QFileSystemModel::FilePathRole).toString())
                .absolutePath();
        };
        auto boxPath = [combo] {
            return QDir(QDir::fromNativeSeparators(combo->currentText())).absolutePath();
        };
        const QString canonTop = QDir(top).absolutePath();
        ex.setRoot(top);
        EXPECT(("Open Folder re-roots the tree: " + tag).constData(), treeRoot() == canonTop);
        EXPECT(("Open Folder sets the workspace: " + tag).constData(),
               QDir(ex.workspaceRoot()).absolutePath() == canonTop);

        QModelIndex subIdx;
        QTest::qWaitFor([&] {
            for (int r = 0; r < tree->model()->rowCount(tree->rootIndex()); ++r) {
                const QModelIndex i = tree->model()->index(r, 0, tree->rootIndex());
                if (i.data(QFileSystemModel::FilePathRole).toString().endsWith(QString::fromUtf8("भीतर-sub")))
                    subIdx = i;
            }
            return subIdx.isValid();
        }, 5000);
        EXPECT(("precondition: the sub folder is listed: " + tag).constData(), subIdx.isValid());
        if (subIdx.isValid()) emit tree->doubleClicked(subIdx);
        EXPECT(("double-click re-roots the tree: " + tag).constData(), treeRoot() == QDir(sub).absolutePath());
        EXPECT(("double-click updates the path box: " + tag).constData(), boxPath() == QDir(sub).absolutePath());
        EXPECT(("double-click leaves the workspace alone: " + tag).constData(),
               QDir(ex.workspaceRoot()).absolutePath() == canonTop);

        up->click();
        EXPECT(("↑ re-roots the tree: " + tag).constData(), treeRoot() == canonTop);
        up->click();
        EXPECT(("↑ above the workspace moves the tree: " + tag).constData(),
               treeRoot() == QDir(workspace.path()).absolutePath());
        EXPECT(("↑ above the workspace leaves the workspace alone: " + tag).constData(),
               QDir(ex.workspaceRoot()).absolutePath() == canonTop);
        // All the way up to the filesystem root: the view goes, the workspace stays.
        for (int i = 0; i < 64 && treeRoot() != QDir::rootPath() &&
                        QDir(treeRoot()).absolutePath() != QDir(QDir::rootPath()).absolutePath(); ++i)
            up->click();
        EXPECT(("↑ reaches the filesystem root (vacuity guard): " + tag).constData(),
               QDir(ex.rootPath()).isRoot());
        EXPECT(("at the filesystem root the workspace is still the opened folder: " + tag).constData(),
               QDir(ex.workspaceRoot()).absolutePath() == canonTop);

        // A commit moves the workspace: Enter in the path box.
        if (combo->lineEdit()) {
            combo->lineEdit()->setText(QDir::toNativeSeparators(sub));
            QTest::keyClick(combo->lineEdit(), Qt::Key_Return);
        }
        EXPECT(("Enter commits a new workspace: " + tag).constData(),
               QDir(ex.workspaceRoot()).absolutePath() == QDir(sub).absolutePath() &&
                   treeRoot() == QDir(sub).absolutePath());
    }

    // ↑ from the home placeholder browses, but must not invent a workspace.
    {
        FileExplorer ex;
        QPushButton *up = upButton(ex);
        const QString before = ex.rootPath();
        if (up) up->click();
        EXPECT("up from the placeholder moves the view (vacuity guard)",
               QDir(QDir::homePath()).isRoot() || ex.rootPath() != before);
        EXPECT("up from the placeholder does not set a workspace", ex.workspaceRoot().isEmpty());
    }

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
