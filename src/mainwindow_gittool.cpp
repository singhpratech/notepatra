// SPDX-License-Identifier: GPL-3.0-or-later
// Tools > Git: opens the Git tool tab (gittool.cpp) and connects it to the
// rest of the window: Compare for text diffs, the editor and merge helper
// for conflicts, Key Gen for SSH keys.

#include "mainwindow.h"
#include "compare.h"
#include "editor.h"
#include "fileexplorer.h"
#include "git_activity.h"
#include "git_engine.h"
#include "git_engine_registry.h"
#include "gittool.h"
#include "merge_helper_widget.h"
#include "passwordgen.h"
#include "tabmanager.h"

#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QFileSystemWatcher>
#include <QSet>
#include <QStatusBar>
#include <QTimer>

void MainWindow::openGitToolTab() {
    // The folder of the file being edited, else the Files Explorer root.
    Editor *ed = currentEditor();
    if (!ed)
        ed = m_lastEditor;
    QString dir;
    if (ed && !ed->filePath().isEmpty())
        dir = QFileInfo(ed->filePath()).absolutePath();
    else if (m_explorer && !m_explorer->rootPath().isEmpty())
        dir = m_explorer->rootPath();

    // One tab per repository: focus it if it is already open. A folder with
    // its own .git below an open repository is a different repository.
    auto insideRepo = [](const QString &folder, const QString &root) {
        const QString r = QDir::cleanPath(root);
        QString p = QDir::cleanPath(folder);
        if (p == r)
            return true;
        if (!p.startsWith(r.endsWith(QLatin1Char('/')) ? r : r + QLatin1Char('/')))
            return false;
        for (; p.size() > r.size(); p = QFileInfo(p).path())
            if (QFileInfo::exists(p + QStringLiteral("/.git")))
                return false;
        return true;
    };
    GitToolWidget *spare = nullptr; // a Git tab with no repository open
    for (int i = 0; i < m_tabs->count(); ++i) {
        auto *g = qobject_cast<GitToolWidget *>(m_tabs->widget(i));
        if (!g)
            continue;
        const bool same = dir.isEmpty() ||
                          (g->engine() ? insideRepo(dir, g->engine()->root())
                                       : QDir::cleanPath(g->folder()) == QDir::cleanPath(dir));
        if (same) {
            m_tabs->setCurrentIndex(i);
            g->refreshAll();
            return;
        }
        if (!g->engine() && !spare)
            spare = g;
    }
    // A tab showing "no versions yet" (or no folder) moves to this folder.
    if (spare) {
        m_tabs->setCurrentWidget(spare);
        spare->openFolder(dir);
        return;
    }

    auto *git = new GitToolWidget;
    connect(this, &MainWindow::themeChanged, git, &GitToolWidget::onThemeChanged);
    connect(git, &GitToolWidget::openFileRequested, this, &MainWindow::openFile);
    connect(git, &GitToolWidget::titleChanged, this, [this, git](const QString &title) {
        const int i = m_tabs->indexOf(git);
        if (i >= 0)
            m_tabs->setTabText(i, title);
        if (i >= 0 && i == m_tabs->currentIndex())
            updateStatusBar(); // it names the tab
    });
    connect(git, &GitToolWidget::textDiffRequested, this,
            [this](const QString &title, const QString &leftText, const QString &leftLabel,
                   const QString &rightText, const QString &rightLabel, const QString &repoRoot,
                   const QString &relPath, const QString &wireTitle) {
                auto *cmp = new CompareWidget;
                // MCP reads the English title (setWireTitle in mainwindow.cpp).
                cmp->setProperty("npWireTitle", wireTitle);
                cmp->setProperty("npShownTitle", title);
                connect(this, &MainWindow::themeChanged, cmp, &CompareWidget::onThemeChanged);
                exitAiFullscreenIfActive();
                const int idx = m_tabs->addTab(cmp, title);
                m_tabs->setCurrentIndex(idx);
                connect(cmp, &CompareWidget::closeRequested, this, [this, cmp]() {
                    const int i = m_tabs->indexOf(cmp);
                    if (i >= 0)
                        closeTab(i);
                });
                // Working-copy diffs get the per-hunk Stage / Revert strip.
                if (!repoRoot.isEmpty())
                    cmp->setGitContext(repoRoot, relPath);
                cmp->compare(leftText, leftLabel, rightText, rightLabel);
            });
    connect(git, &GitToolWidget::resolveInEditorRequested, this, [this](const QString &abs) {
        openFile(abs);
        auto *editor = qobject_cast<Editor *>(m_tabs->currentWidget());
        if (!editor)
            return;
        auto *helper = new MergeHelperWidget;
        helper->setWindowFlags(Qt::Window);
        helper->setAttribute(Qt::WA_DeleteOnClose);
        helper->setWindowTitle(tr("Resolve conflicts - %1").arg(QFileInfo(abs).fileName()));
        helper->resize(720, 240);
        connect(helper, &MergeHelperWidget::allConflictsResolved, helper, [this, helper]() {
            helper->close();
            statusBar()->showMessage(tr("All conflicts resolved. Save the file, then press "
                                        "Mark resolved in Tahni."),
                                     6000);
        });
        helper->attach(editor, abs);
        helper->show();
    });
    // The Files Explorer opens on the repository when no folder is open yet,
    // or the open one does not hold the repository. (It is only seeded: the
    // pane stays hidden until View > Files Explorer.)
    connect(git, &GitToolWidget::repositoryOpened, this, [this](const QString &root) {
        if (root.isEmpty() || !m_explorer)
            return;
        const QString ws = m_explorer->workspaceRoot();
        const QString cur = ws.isEmpty() ? QString() : QDir::cleanPath(ws);
        const QString r = QDir::cleanPath(root);
        if (cur.isEmpty() || (r != cur && !r.startsWith(cur + QLatin1Char('/'))))
            m_explorer->setRoot(r);
    });
    connect(git, &GitToolWidget::keyGenRequested, this, [this]() {
        int idx = -1;
        for (int i = 0; i < m_tabs->count(); ++i)
            if (qobject_cast<PasswordGenPanel *>(m_tabs->widget(i)))
                idx = i;
        if (idx < 0)
            idx = newPasswordTab();
        m_tabs->setCurrentIndex(idx);
        if (auto *gen = qobject_cast<PasswordGenPanel *>(m_tabs->widget(idx)))
            gen->selectPage(PasswordGenPanel::PageSsh);
    });
    exitAiFullscreenIfActive();
    // npToolKey: the tab's stable key for TabManager's accent colour.
    git->setProperty("npToolKey", QStringLiteral("Git"));
    const int idx = m_tabs->addTab(git, tr("Tahni"));
    m_tabs->setCurrentIndex(idx);
    git->openFolder(dir);
}

// ── Files the Git tool changes ─────────────────────────────────────────

// Called first for each change the watcher sees in a file open in a tab.
// True while the change waits: the repository holding the file is running
// a git job, or has just finished one whose result has not been handled yet
// (the job's entry reaches the activity log through the event queue). The
// watcher's call comes back then, so the change can be put down to the
// action that made it.
bool MainWindow::waitForGitAction(const QString &path) {
    GitEngine *engine = GitEngineRegistry::instance()->findOpen(path);
    if (!engine) {
        m_gitChangeSeen.remove(path);
        return false;
    }
    const QDateTime now = QDateTime::currentDateTimeUtc();
    auto it = m_gitChangeSeen.find(path);
    if (it == m_gitChangeSeen.end()) {
        GitChangeSeen seen;
        seen.at = now;
        const QVector<GitActivityEntry> &log = engine->activity().entries();
        seen.lastEntry = log.isEmpty() ? QString() : log.last().id;
        seen.since = now;
        it = m_gitChangeSeen.insert(path, seen);
    }
    const bool busy = engine->pendingJobs() > 0;
    if ((!busy && it->settled) || it->since.msecsTo(now) > 120000)
        return false;
    it->settled = !busy;  // idle now: one more look, after the queued results
    if (QFileInfo::exists(path))
        m_fileWatcher->addPath(path);
    if (!it->polling) {  // one look-again per path, however often it is called
        it->polling = true;
        QTimer::singleShot(busy ? 100 : 30, this, [this, path]() {
            auto again = m_gitChangeSeen.find(path);
            if (again != m_gitChangeSeen.end())
                again->polling = false;
            onWatchedFileChanged(path);
        });
    }
    return true;
}

// Whether the Git tool's own action (a button or an MCP call, not a command
// typed in a terminal) changed `path`: one logged after the change was seen
// (it was running then), or one that ended at most 2 s before it was seen
// (its result was handled before the watcher's signal came).
bool MainWindow::changedByOwnGitAction(const QString &path) {
    const GitChangeSeen seen = m_gitChangeSeen.take(path);
    GitEngine *engine = GitEngineRegistry::instance()->findOpen(path);
    if (!engine || !seen.at.isValid())
        return false;
    // Actions that leave the files in the folder as they are.
    static const QSet<QString> filesAlone{
        QStringLiteral("commit"),        QStringLiteral("amend"),
        QStringLiteral("push"),          QStringLiteral("fetch"),
        QStringLiteral("stage"),         QStringLiteral("stage_all"),
        QStringLiteral("unstage"),       QStringLiteral("unstage_all"),
        QStringLiteral("mark_resolved"), QStringLiteral("tag_create"),
        QStringLiteral("tag_delete"),    QStringLiteral("tag_push"),
        QStringLiteral("remote_add"),    QStringLiteral("remote_remove"),
        QStringLiteral("remote_rename"), QStringLiteral("remote_set_url"),
        QStringLiteral("remote_branch_delete"), QStringLiteral("set_upstream"),
        QStringLiteral("branch_delete"), QStringLiteral("branch_rename"),
        QStringLiteral("stash_drop"),    QStringLiteral("identity"),
        QStringLiteral("credential_helper"), QStringLiteral("clone"),
        QStringLiteral("init"),          QStringLiteral("ssh_key")};
    const QVector<GitActivityEntry> &entries = engine->activity().entries();
    for (int k = entries.size() - 1; k >= 0 && k >= entries.size() - 50; --k) {
        const GitActivityEntry &e = entries.at(k);
        if (e.source == GitSource::Terminal || filesAlone.contains(e.action))
            continue;
        if (e.id > seen.lastEntry)
            return true;  // logged after the change was seen: it was running then
        qint64 ms = 0;
        for (const GitCommandRecord &c : e.commands)
            ms += c.ms;
        const QDateTime start = e.time.toUTC();
        if (start <= seen.at.addSecs(1) && start.addMSecs(ms).addSecs(2) >= seen.at)
            return true;
    }
    return false;
}

// loadFile, with the cursor, the selection, the scroll position and the
// line markers 0-20 (bookmarks and the like) put back where they were, as
// far as the new text has lines. The editor keeps no undo across a load;
// the Git action's own Undo in the activity log brings the old text back.
bool MainWindow::reloadKeepingPlace(Editor *editor, const QString &path) {
    int line = 0, index = 0, l0 = -1, i0 = -1, l1 = -1, i1 = -1;
    editor->getCursorPosition(&line, &index);
    if (editor->hasSelectedText())
        editor->getSelection(&l0, &i0, &l1, &i1);
    const int first = editor->firstVisibleLine();
    const long xOffset = editor->SendScintilla(QsciScintillaBase::SCI_GETXOFFSET);
    const long mask = (1L << 21) - 1;
    QVector<QPair<long, long>> marks;
    for (long l = editor->SendScintilla(QsciScintillaBase::SCI_MARKERNEXT, 0UL, mask); l >= 0;
         l = editor->SendScintilla(QsciScintillaBase::SCI_MARKERNEXT, (unsigned long)(l + 1), mask))
        marks.append({l, editor->SendScintilla(QsciScintillaBase::SCI_MARKERGET,
                                               (unsigned long)l) & mask});
    if (!editor->loadFile(path))
        return false;
    const int last = qMax(0, editor->lines() - 1);
    // The load folded every line's markers onto the first: set them again.
    for (int n = 0; n <= 20; ++n)
        editor->SendScintilla(QsciScintillaBase::SCI_MARKERDELETEALL, (unsigned long)n);
    for (const auto &m : qAsConst(marks))
        for (int n = 0; n <= 20; ++n)
            if (m.second & (1L << n))
                editor->SendScintilla(QsciScintillaBase::SCI_MARKERADD,
                                      (unsigned long)qMin<long>(m.first, last), long(n));
    if (l0 >= 0)
        editor->setSelection(qMin(l0, last), i0, qMin(l1, last), i1);
    else
        editor->setCursorPosition(qMin(line, last), index);
    editor->setFirstVisibleLine(qMin(first, last));
    editor->SendScintilla(QsciScintillaBase::SCI_SETXOFFSET, (unsigned long)xOffset);
    return true;
}
