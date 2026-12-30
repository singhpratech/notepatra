// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef NOTEPATRA_GITTOOL_H
#define NOTEPATRA_GITTOOL_H

// The Git tool tab (Tools > Git). Full mode: branches, remotes, tags,
// stashes, the History graph, working changes and commit details. Simple
// mode ("Versions"): save a version, see changes, restore one. Below both:
// the activity log with Undo and the user's own terminal in the repository.
// Every git call goes through the shared GitEngine for the repository
// (GitEngineRegistry), so MCP actions show up here live and Undo covers
// them too. Nothing here blocks the GUI thread.

#include "git_ssh.h"
#include "git_engine.h"

#include <QPointer>
#include <QUrl>
#include <QWidget>

#include <functional>

class GitHistoryDelegate;
class GitHistoryModel;
class QButtonGroup;
class QFileSystemWatcher;
class QFrame;
class QLabel;
class QLineEdit;
class QListView;
class QPlainTextEdit;
class QProgressBar;
class QPushButton;
class QSplitter;
class QStackedWidget;
class QTextBrowser;
class QToolButton;
class QTreeView;
class QTreeWidget;
class QTimer;
class QTreeWidgetItem;
class QVBoxLayout;
class TerminalWidget;

class GitToolWidget : public QWidget {
    Q_OBJECT
  public:
    enum Mode { Full, Simple };
    // (title, text, ok label, dangerous, done(accepted))
    using ConfirmFn = std::function<void(const QString &, const QString &, const QString &, bool,
                                         std::function<void(bool)>)>;

    explicit GitToolWidget(QWidget *parent = nullptr);
    ~GitToolWidget() override;

    // Opens the repository containing `dir`; a folder that is not a
    // repository gets "Turn on versions for this folder".
    void openFolder(const QString &dir);
    QString folder() const {
        return m_dir;
    }
    GitEngine *engine() const {
        return m_engine;
    }
    const GitStatus &status() const {
        return m_status;
    }

    void setMode(Mode mode);
    Mode mode() const {
        return m_mode;
    }
    void setGuideVisible(bool on);
    void setTerminalVisible(bool on);

    // Full mode shows one task at a time, chosen in the row at its top.
    enum Task { TaskHistory, TaskChanges, TaskBranches, TaskConnect, TaskTerminal, TaskActivity,
                TaskCount };
    void showTask(int task);
    int currentTask() const;
    // Focus: the header and the guide go, the task gets the whole tab
    // (Ctrl+Alt+F, Esc leaves).
    void setFocusMode(bool on);
    bool focusMode() const {
        return m_focus;
    }

    // Hooks. Defaults: an in-app dialog, QDesktopServices::openUrl.
    void setConfirmHook(ConfirmFn fn) {
        m_confirm = std::move(fn);
    }
    // "Trust this server?" (scan, done(trusted)). Default: the in-app dialog.
    using TrustFn = std::function<void(const GitSsh::HostScan &, std::function<void(bool)>)>;
    void setTrustHostHook(TrustFn fn) {
        m_trustHook = std::move(fn);
    }
    void setOpenUrlHook(std::function<void(const QUrl &)> fn) {
        m_openUrl = std::move(fn);
    }

    // Shows a Word / Excel / OpenDocument compare (RustCore::officeDiff,
    // off the GUI thread) on the tool's diff page. Anything else, or a file
    // that can't be read, shows "binary file changed, N bytes -> M bytes".
    // Either side may be empty (file added / deleted).
    void showOfficeDiff(const QByteArray &oldBytes, const QByteArray &newBytes,
                        const QString &path, const QString &title);
    // The diff page's HTML (tests).
    QString diffPageHtml() const;
    bool isBusy() const {
        return m_busy;
    }
    QString lastMessage() const {
        return m_lastMessage;
    }
    QStringList guideStepsDone() const;

  public slots:
    void onThemeChanged();
    void refreshAll();

    // Header actions.
    void fetch();
    void pull();
    void push();
    void showMergeDialog();
    void showCloneDialog();
    void showConnectDialog(const QString &url = QString());
    void mergeBranch(const QString &ref);
    // Working changes.
    void commitNow(bool andPush);
    // Simple mode.
    void saveVersion();
    void restoreVersionAt(const QString &oid);
    void turnOnVersions();
    // History.
    void openRewrite(int presetOp);
    void undoEntry(const QString &entryId);
    void createBranch(const QString &name);

  signals:
    void openFileRequested(const QString &absPath);
    void textDiffRequested(const QString &title, const QString &leftText,
                           const QString &leftLabel, const QString &rightText,
                           const QString &rightLabel, const QString &repoRoot,
                           const QString &relPath, const QString &wireTitle);
    void resolveInEditorRequested(const QString &absPath);
    void keyGenRequested();
    void titleChanged(const QString &title);
    void repositoryOpened(const QString &root);
    // After the tool's own refresh following an action (tests wait on it).
    void actionCompleted(const GitOutcome &outcome);
    void refreshed();
    void officeDiffShown();

  protected:
    void showEvent(QShowEvent *e) override;
    void hideEvent(QHideEvent *e) override;
    void changeEvent(QEvent *e) override;
    void resizeEvent(QResizeEvent *e) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

  private:
    using Action = std::function<void(bool confirm, GitEngine::Done done)>;

    void buildUi();
    QWidget *buildHeader();
    QWidget *buildGuide();
    QWidget *buildConflictBanner();
    QWidget *buildFullPage();
    QWidget *buildConnectPage();
    void fillConnectPage();
    // The activity log and the terminal: task pages in Full mode, the
    // bottom of the tab otherwise.
    void placeLogAndTerminal(bool inTasks);
    void chooseSshKey();
    QWidget *m_header = nullptr;
    QFrame *m_taskRow = nullptr;
    QStackedWidget *m_taskStack = nullptr;
    QList<QPushButton *> m_taskBtns;
    QPushButton *m_focusBtn = nullptr;
    class QShortcut *m_focusEsc = nullptr;
    bool m_focus = false;
    QWidget *m_actBox = nullptr;
    QWidget *m_taskActivity = nullptr;
    QWidget *m_taskTerminal = nullptr;
    bool m_logInTasks = false;
    bool m_detButtonsFitted = false; // fitPanes ran with the details' buttons shown
    bool m_termWanted = true; // Simple mode's terminal, shown or not
    QLabel *m_connectRemotes = nullptr;
    QLabel *m_willDo = nullptr;
    QPushButton *m_msgUndo = nullptr;
    QString m_msgUndoId;
    QWidget *buildSidebar();
    QWidget *buildCenter();
    QWidget *buildDetails();
    QWidget *buildSimplePage();
    QWidget *buildNotRepoPage();
    QWidget *buildDiffPage();
    QWidget *buildBottom();

    void attach(GitEngine *engine);
    void detach();
    void showNotRepo(const QString &error);
    void refreshStatus();
    void refreshRefs();
    void reloadHistory();
    void updateHistoryCount();
    void selectCommitWhenLoaded(const QString &oid);
    void reloadActivity();
    void applyStatus();
    void fillSidebar();
    void fillChanges();
    void fillConflicts();
    void updateHeader();
    void updateGuide();
    void updateActivityButtons();
    void showCommitDetails(const QString &oid);
    void showSimpleVersion(const QString &oid);
    void openCommitFileDiff(const QString &oid, const QString &parent, const QString &path,
                            const QString &origPath, QChar status);
    void openWorkingFileDiff(const QString &path, QChar status, bool untracked);
    void showBytesDiff(const QByteArray &oldBytes, const QByteArray &newBytes,
                       const QString &path, const QString &title, const QString &leftLabel,
                       const QString &rightLabel, bool gitContext);
    void showDiffPage(const QString &title, const QString &html);

    // Runs an engine action; a NeedsConfirm answer asks (dangerous) and
    // runs it again with confirm = true.
    void run(const Action &action, std::function<void(const GitOutcome &)> after = {},
             const QString &confirmTitle = QString(), const QString &confirmOk = QString());
    void handleOutcome(const GitOutcome &o);
    void confirm(const QString &title, const QString &text, const QString &ok, bool dangerous,
                 std::function<void(bool)> done);
    void openUrl(const QUrl &url);
    void setMessage(const QString &text, const QString &kind);
    void setBusyUi(bool busy, const QString &title);
    void onTerminalCommand(const QString &cmd, int exitCode, const QString &output);
    void onHistoryContextMenu(const QPoint &pos);
    void onSidebarContextMenu(const QPoint &pos);
    void onSidebarClicked(QTreeWidgetItem *item, int column);
    void onChangesContextMenu(const QPoint &pos);
    void onActivityClicked(QTreeWidgetItem *item, int column);
    // ssh stopped at a server this computer hasn't met: reads its key, asks
    // "Trust this server?", and on yes records it and calls `retry`;
    // otherwise `giveUp`. False (nothing started) when `o` isn't that.
    bool offerHostTrust(const GitOutcome &o, const QString &url, QWidget *over,
                        std::function<void()> retry, std::function<void()> giveUp);
    // The remote address an action talked to (from its commands), or the
    // current remote's.
    QString urlOfOutcome(const GitOutcome &o) const;
    TrustFn m_trustHook;
    QVector<GitCommitInfo> rewriteRange(QString *error) const;
    QStringList selectedOids() const;
    QString currentRemote() const;
    void applyTheme();
    // Shares the height out: History and Changes first (5 commits, 3
    // files), then the guide (it scrolls when short), then the activity
    // log. Splitters the user has dragged keep their sizes.
    void fitPanes();
    void scheduleFit();
    // Folds the activity log and terminal to their headings (short window).
    void setBottomRolledUp(bool up);
    void applyIdentity(const GitIdentity &id);
    void setSaving(bool on);
    // The helper engine for work outside a repository, made on first use.
    GitEngine *helperEngine();

    // State
    QPointer<GitEngine> m_engine;
    QString m_dir;
    Mode m_mode = Full;
    GitStatus m_status;
    bool m_statusFailed = false; // the last status couldn't be read
    bool m_saving = false;       // Commit or Save a version from this tab is running
    QVector<GitBranchInfo> m_branches;
    QVector<GitRemoteInfo> m_remotes;
    QVector<GitTagInfo> m_tags;
    QVector<GitStashInfo> m_stashes;
    GitIdentity m_identity;
    bool m_hasIdentity = false;
    QString m_detailsOid;
    // The commit to select when History's first page lands after a reload
    // (the one shown before, or a new commit); armed by reloadHistory.
    QString m_keepOid;
    bool m_keepArmed = false;
    // Where History was when it reloaded: the commits selected and the one
    // at the top of the view (empty when a new commit is to be shown).
    QStringList m_keepSelected;
    QString m_keepTopOid;
    int m_keepTopDy = 0;
    bool m_keepAtTop = false;  // scrolled to the very top: stays there
    QString m_simpleOid;
    int m_refreshGen = 0;
    int m_refreshPending = 0;
    bool m_busy = false;
    int m_running = 0; // engine actions started and not finished
    // A git run outside (a terminal): while the tab shows, the repository's
    // git folder is watched and the panels refresh shortly after it changes.
    QFileSystemWatcher *m_gitWatch = nullptr;
    QTimer *m_gitWatchTimer = nullptr;
    QString m_commonDir;        // a linked worktree keeps its refs here
    qint64 m_burstStart = 0;    // first change of a burst (ms since epoch)
    qint64 m_quietUntil = 0;    // an action of ours just ended: its own refresh covers it
    int m_watchGen = 0;
    void resolveCommonDir();
    void startWatching();
    void stopWatching();
    void watchGitDirs();
    void onGitDirChanged();
    void onGitWatchTimeout();
    bool m_guideYielded = false; // guide hidden while the conflict banner shows
    bool m_fillingChanges = false;
    QString m_lastMessage;
    int m_pageBeforeDiff = 0;
    QPointer<GitEngine> m_helperEngine; // init / clone outside a repository
    ConfirmFn m_confirm;
    std::function<void(const QUrl &)> m_openUrl;
    QVector<QMetaObject::Connection> m_engineConns;

    // Header
    QLabel *m_repoName = nullptr;
    QLabel *m_branchChip = nullptr;
    QPushButton *m_fetchBtn = nullptr;
    QPushButton *m_pullBtn = nullptr;
    QPushButton *m_pushBtn = nullptr;
    QPushButton *m_mergeBtn = nullptr;
    QPushButton *m_cloneBtn = nullptr;
    QPushButton *m_simpleBtn = nullptr;
    QPushButton *m_fullBtn = nullptr;
    QPushButton *m_guideBtn = nullptr;
    QPushButton *m_termBtn = nullptr;
    QToolButton *m_refreshBtn = nullptr;
    QToolButton *m_folderBtn = nullptr;
    // Busy / message strip
    QFrame *m_busyBar = nullptr;
    QLabel *m_busyLabel = nullptr;
    QProgressBar *m_busyProgress = nullptr;
    QPushButton *m_cancelBtn = nullptr;
    QFrame *m_msgBar = nullptr;
    QLabel *m_msgLabel = nullptr;
    // Guide
    QFrame *m_guide = nullptr;
    class QScrollArea *m_guideScroll = nullptr;
    QList<QLabel *> m_guideNotes; // step descriptions + "Words you will see"
    QList<QLabel *> m_guideTitles;
    QList<QWidget *> m_guideBodies; // each step's boxes and buttons
    QLabel *m_stepIcon[4] = {nullptr, nullptr, nullptr, nullptr};
    QLineEdit *m_idName = nullptr;
    QLineEdit *m_idEmail = nullptr;
    QPushButton *m_idSave = nullptr;
    class QComboBox *m_hostCombo = nullptr;
    // Conflict banner
    QFrame *m_banner = nullptr;
    QLabel *m_bannerTitle = nullptr;
    QVBoxLayout *m_bannerRows = nullptr;
    QPushButton *m_continueBtn = nullptr;
    QPushButton *m_abortBtn = nullptr;
    // Pages
    QSplitter *m_vsplit = nullptr;
    QSplitter *m_centerSplit = nullptr; // History over Changes
    QWidget *m_historyPane = nullptr;
    QWidget *m_changesPane = nullptr;
    bool m_vsplitMoved = false; // the user dragged it: keep their sizes
    bool m_centerMoved = false;
    bool m_bottomMoved = false; // log | terminal
    bool m_fitQueued = false;
    QStackedWidget *m_stack = nullptr;
    QWidget *m_fullPage = nullptr;
    QWidget *m_simplePage = nullptr;
    QWidget *m_notRepoPage = nullptr;
    QWidget *m_diffPage = nullptr;
    // Full: sidebar
    QTreeWidget *m_sidebar = nullptr;
    QLineEdit *m_newBranch = nullptr;
    QLineEdit *m_stashNote = nullptr;
    // Full: centre
    QTreeView *m_history = nullptr;
    GitHistoryModel *m_historyModel = nullptr;
    GitHistoryDelegate *m_historyDelegate = nullptr;
    QLabel *m_historyInfo = nullptr;
    QTreeWidget *m_changes = nullptr;
    QLabel *m_changesTitle = nullptr;
    QPlainTextEdit *m_commitMsg = nullptr;
    QPushButton *m_commitBtn = nullptr;
    QPushButton *m_commitPushBtn = nullptr;
    // Full: details
    QLabel *m_detSubject = nullptr;
    QLabel *m_detMeta = nullptr;
    QLabel *m_detBody = nullptr;
    QTreeWidget *m_detFiles = nullptr;
    QWidget *m_detButtons = nullptr;
    QLabel *m_detEmpty = nullptr;
    // Simple
    QLabel *m_simpleTitle = nullptr;
    QLabel *m_simpleState = nullptr;
    QLineEdit *m_versionNote = nullptr;
    QPushButton *m_saveVersionBtn = nullptr;
    QListView *m_timeline = nullptr;
    GitHistoryModel *m_timelineModel = nullptr;
    QPushButton *m_seeChangesBtn = nullptr;
    QPushButton *m_restoreBtn = nullptr;
    QTreeWidget *m_simpleFiles = nullptr;
    QLabel *m_simpleFilesTitle = nullptr;
    // Not a repository
    QLabel *m_notRepoText = nullptr;
    QPushButton *m_turnOnBtn = nullptr;
    // Diff page
    QLabel *m_diffTitle = nullptr;
    QTextBrowser *m_diffView = nullptr;
    int m_officeGen = 0;
    // Bottom
    QSplitter *m_bottomSplit = nullptr;
    QWidget *m_activityBody = nullptr;
    QToolButton *m_bottomShowBtn = nullptr;
    bool m_bottomRolled = false;
    int m_bottomFullMin = 0;
    QTreeWidget *m_activity = nullptr;
    QPlainTextEdit *m_activityDetail = nullptr;
    QPushButton *m_undoBtn = nullptr;
    QLabel *m_undoWhy = nullptr;
    QWidget *m_actHead = nullptr;  // "Git activity" and its buttons
    QWidget *m_termHead = nullptr; // "Your terminal"
    QWidget *m_termBox = nullptr;
    // Rows that fold buttons into More, or drop a subtitle, when narrow.
    QList<class GitOverflowRow *> m_rows;
    bool m_textFitQueued = false;
    int m_actColW[5] = {0, 0, 0, 0, 0}; // activity column widths, hidden ones too
    void fitTexts();
    void scheduleTextFit();
    void fitActivityColumns();
    TerminalWidget *m_terminal = nullptr;
};

#endif
