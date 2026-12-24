// SPDX-License-Identifier: GPL-3.0-or-later
// Tools > Git: opens the Git tool tab (gittool.cpp) and connects it to the
// rest of the window: Compare for text diffs, the editor and merge helper
// for conflicts, Key Gen for SSH keys.

#include "mainwindow.h"
#include "compare.h"
#include "editor.h"
#include "fileexplorer.h"
#include "gittool.h"
#include "merge_helper_widget.h"
#include "passwordgen.h"
#include "tabmanager.h"

#include <QDir>
#include <QFileInfo>
#include <QStatusBar>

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

    // One tab per repository: focus it if it is already open.
    for (int i = 0; i < m_tabs->count(); ++i) {
        auto *g = qobject_cast<GitToolWidget *>(m_tabs->widget(i));
        if (!g)
            continue;
        const QString root = g->engine() ? g->engine()->root() : g->folder();
        const bool same = dir.isEmpty() || root.isEmpty() ||
                          QDir::cleanPath(dir + QLatin1Char('/')).startsWith(
                              QDir::cleanPath(root) + QLatin1Char('/')) ||
                          QDir::cleanPath(dir) == QDir::cleanPath(root);
        if (same) {
            m_tabs->setCurrentIndex(i);
            g->refreshAll();
            return;
        }
    }

    auto *git = new GitToolWidget;
    connect(this, &MainWindow::themeChanged, git, &GitToolWidget::onThemeChanged);
    connect(git, &GitToolWidget::openFileRequested, this, &MainWindow::openFile);
    connect(git, &GitToolWidget::titleChanged, this, [this, git](const QString &title) {
        const int i = m_tabs->indexOf(git);
        if (i >= 0)
            m_tabs->setTabText(i, title);
    });
    connect(git, &GitToolWidget::textDiffRequested, this,
            [this](const QString &title, const QString &leftText, const QString &leftLabel,
                   const QString &rightText, const QString &rightLabel, const QString &repoRoot,
                   const QString &relPath) {
                auto *cmp = new CompareWidget;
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
                                        "Mark resolved in Git."),
                                     6000);
        });
        helper->attach(editor, abs);
        helper->show();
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
    const int idx = m_tabs->addTab(git, tr("Git"));
    m_tabs->setCurrentIndex(idx);
    git->openFolder(dir);
}
