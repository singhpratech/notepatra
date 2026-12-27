// SPDX-License-Identifier: GPL-3.0-or-later
#ifndef MCP_BRIDGE_H
#define MCP_BRIDGE_H

#include <QByteArray>
#include <QDateTime>
#include <QHash>
#include <QJsonArray>
#include <QJsonObject>
#include <QList>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QStringList>
#include <functional>

class QEvent;
class QFrame;
class QLabel;
class QLocalServer;
class QLocalSocket;
class QTimer;
class QWidget;

// Host interface the bridge queries. Plain std::function fields so tests can
// supply a fake host without linking any widget code.
struct McpEditorHost {
    // Runs before a verb that is not read-only reads anything, and again before its approved write.
    std::function<void(const QString &verb)> beforeVerb;
    std::function<int()> tabCount;
    std::function<QString(int)> tabTitle;
    std::function<QString(int)> tabPath;          // "" for non-file tabs
    std::function<bool(int)> tabModified;
    std::function<QString(int)> tabText;
    // True when tab i is a real editable text buffer; false for the Welcome
    // page, a Diagram canvas, the Noter panel, etc. An unset field means the
    // host cannot distinguish, so the bridge treats every tab as editable
    // (backward-compatible with older hosts / test fakes). (v0.1.121, issue #1)
    std::function<bool(int)> tabEditable;
    // v0.1.126 (NP-13): identity that survives the tab list being reordered.
    // A tab index is positional — close a tab to the left and every later
    // index silently re-points at a different document, so an agent that read
    // list_open_tabs and wrote a few seconds later could land its edit in the
    // wrong file. This returns a per-document id that is stable for the life
    // of the tab. An unset field means the host cannot supply one; the bridge
    // then omits `id` and keeps working on indices alone.
    std::function<qint64(int)> tabId;
    // v0.1.133 (R7): false when tab i is a kind of tab that cannot say whether
    // it holds unsaved work (a terminal, a tool panel): close_tab then always
    // asks on a card. Unset ⇒ tabModified is taken as the whole truth.
    std::function<bool(int)> tabReportsModified;
    // v0.1.133 (R18): a value that changes whenever tab i's content changes
    // (empty when the host cannot tell). A write that would discard unsaved
    // work compares it, and the modified flag, between card and Approve.
    std::function<QByteArray(int)> tabRevision;
    std::function<int(const QString &)> openFile; // → tab index, -1 on failure
    std::function<QString(int *)> selection;      // text; *out = current tab index
    std::function<QString()> workspaceRoot;       // "" when no folder root is set

    // ── v0.1.118 expansive wave. All optional: an unset field makes the
    //    verb answer with an error (or an empty list where documented),
    //    never crash. mainwindow.cpp builds every lambda. ──
    std::function<int()> currentTabIndex;         // -1 when no tabs
    std::function<QString(int)> tabLanguage;
    std::function<QString(int)> tabEncoding;
    std::function<void(int *, int *)> cursorPosition; // 1-based line/col
    std::function<QStringList()> recentFiles;
    std::function<int(const QString &)> newTab;   // initial text ("" = empty) → index, -1 on failure
    // (tab index, 1-based line) → the line ACTUALLY landed on after clamping
    // to the buffer, or -1 if the tab could not be targeted at all. Returning
    // the clamped line (not a bool) is what lets goto_line report the truth
    // instead of echoing a request it did not honour.
    std::function<int(int, int)> gotoLine;
    std::function<bool(int, const QString &)> setLanguage; // false = unknown language
    std::function<bool(int, int)> compareTabs;    // opens the Compare dialog (non-modal)
    std::function<QString(const QString &, const QString &, QString *)>
        formatText;                               // (kind, text, errorOut) → "" on failure
    std::function<QString()> notesRoot;           // Noter storage root; "" = none

    // ── v0.1.118 WRITE tier. Every one of these mutates a buffer, so the
    //    bridge runs them ONLY after a human clicks Approve on the in-window
    //    card (no backdoor, no auto-approve, ever). approvalParent supplies
    //    the widget that hosts the card; unset = every write verb refused. ──
    std::function<QWidget *()> approvalParent;
    std::function<bool(int)> hasSelection;
    // (tab, 1-based line, 1-based col, text); line -1 = insert at cursor.
    std::function<bool(int, int, int, const QString &)> insertText;
    std::function<bool(int, const QString &)> replaceSelection;
    // Literal (non-regex) find/replace; → occurrence count, -1 on failure.
    std::function<int(int, const QString &, const QString &, bool)> applyEdit;
    std::function<bool(int)> saveTab;             // path-ful tabs only
    // Why the last save of tab i was refused for its encoding (the editor's
    // lastSaveError(); empty for a plain write failure or when unset).
    std::function<QString(int)> saveError;
    // v0.1.121 (issue #4): "Save As" — write tab i to a NEW absolute path
    // (the bridge has already validated it). Reuses Editor::saveFile(path);
    // unset ⇒ save_tab with a "path" arg is refused as unsupported.
    std::function<bool(int, const QString &)> saveTabAs;

    // ── v0.1.119 depth wave. Same rule as above: every field is optional;
    //    an unset field makes the verb answer with a clear "not supported by
    //    host" error, never crash. mainwindow.cpp builds each lambda over the
    //    REAL app code path (git_tools, DbConnections classifier + runQuery,
    //    NotesStorage/NotesTodos, DiagramView). The bridge stays widget-free
    //    and never links those heavy TUs — only the pure Npd::parse. ──

    // READ tier — answered immediately, no card.
    // Raw (unbucketed) Noter reminders: [{note_file, note_title, due_iso}].
    // The bridge computes the Overdue/Today/This week/Later bucket itself so
    // the wire contract is stable regardless of the UI's grouping code.
    std::function<QJsonArray()> reminders;
    // ONE fixed read-only git subcommand (chosen by the bridge, NEVER the
    // client): sub ∈ {status,diff,log,show,branch}. Returns the git_tools
    // payload text; *err set (non-empty) on failure. Reuses GitTools — no
    // new QProcess path, no way to reach a write subcommand.
    std::function<QString(const QString &sub, const QJsonObject &args,
                          QString *err)>
        runGit;
    // If tab i is an .npd diagram tab: sets *outSource to its source and
    // returns true; false otherwise (non-diagram tab / out of range).
    std::function<bool(int, QString *)> diagramSource;
    // SELECT-only query through the Data-Analyst engine. The caller has
    // ALREADY been classified read-only by the bridge; the host re-asserts
    // it (runQuery allowMutation=false) as defense in depth. Returns
    // {columns:[...], rows:[[...]], truncated:bool, engine:"..."}; *err on
    // failure. csvPath "" ⇒ in-memory SQLite; else the CSV is the source.
    std::function<QJsonObject(const QString &sql, const QString &csvPath,
                              QString *err)>
        runSql;

    // ACT tier — visible, non-destructive, NO approval card.
    // v0.1.121 (issue #5): move the selection in tab i to the 1-based
    // [startLine,startCol]..[endLine,endCol] range (cols clamped to each
    // line). Returns false when the tab is not an editor or the range is out
    // of bounds. No card — it only changes what is selected.
    std::function<bool(int tabIndex, int startLine, int startCol, int endLine,
                       int endCol)>
        selectRange;
    // Open a Noter note (already confirmed inside the Noter root by the
    // bridge) in the Noter tab UI. Returns the note's display title; *err
    // on failure.
    std::function<QString(const QString &absFile, QString *err)> openNote;

    // WRITE tier — human-approval-gated, same enqueueApproval flow.
    // Create a Noter note the way Noter does (HTML shell, Inbox folder,
    // unique <stamp>-noter-NN.html name). Returns the new absolute path;
    // *err on failure.
    std::function<QString(const QString &title, const QString &body,
                          QString *err)>
        createNote;
    // Append a paragraph of text to an existing note's body (path already
    // Noter-root-confined by the bridge). false + *err on failure.
    std::function<bool(const QString &absFile, const QString &text,
                       QString *err)>
        appendNote;
    // Bind a reminder to a note exactly like the UI (same SQLite storage,
    // fires a desktop notification on its poll). false + *err on failure.
    std::function<bool(const QString &absFile, const QDateTime &due,
                       QString *err)>
        setReminder;
    // Render an open .npd tab to path in format ("png"|"pdf") via the real
    // DiagramView export path. false + *err on failure.
    std::function<bool(int tabIndex, const QString &path,
                       const QString &format, QString *err)>
        exportDiagram;

    // ── Phase 0A. Optional like everything above: unset ⇒ error/empty,
    //    never crash. ──
    // Canonicalize an agent language token ("python"→"Python"); "" = unknown.
    std::function<QString(const QString &)> resolveLanguage;
    // Canonical Language-menu tokens (SSOT: allKnownLanguageTokens()).
    std::function<QStringList()> knownLanguages;

    // ── Phase 1: diagram control + Noter panel. Optional like everything
    //    above: unset ⇒ clear error, never crash. ──
    // ACT: create a Diagram tab (optionally pre-filled), focus it; → index, -1 on failure.
    std::function<int(const QString &source, const QString &title)> createDiagram;
    // WRITE: replace the .npd source of the DiagramEditor at tab i; false = not a diagram.
    std::function<bool(int, const QString &)> setDiagramSource;
    // ACT: open/focus the Noter panel tab (same path as the "+ Noter" UI).
    std::function<bool()> openNoter;

    // ── Phase 2: Data-analyst + Charts. Optional: unset ⇒ clear error. ──
    // READ: sanitized saved connections [{name,driver,database,read_only}] — never credentials.
    std::function<QJsonArray()> listConnections;
    // READ: SELECT-only query on a SAVED connection via classifySql + runQuery(allowMutation=false).
    std::function<QJsonObject(const QString &name, const QString &sql,
                              int maxRows, QString *err)> runNamedQuery;
    // READ: user tables over a saved connection; *err on open failure.
    std::function<QJsonArray(const QString &name, QString *err)> listTables;
    // Pure static classification (DbConnections::classifySql, restrictFilesystem=true, with
    // the named connection's driver as run_query uses it); false ⇒ *reason.
    std::function<bool(const QString &name, const QString &sql, QString *reason)> classifySqlReadOnly;
    // ACT: reveal the AI dock in Data Analyst mode.
    std::function<bool()> openDataAnalyst;
    // ACT: inline chart card in the Data transcript → {chart_id,rendered}; *err on failure/Lite.
    std::function<QJsonObject(const QJsonObject &spec, const QString &title,
                              QString *err)> renderChart;
    // WRITE: off-screen render + write chart bytes to path; false + *err on failure/Lite.
    std::function<bool(const QJsonObject &spec, const QString &path,
                       const QString &format, int scale, QString *err)> exportChart;

    // ── v0.1.133. Optional like everything above: unset ⇒ clear error. ──
    // READ: lowercase export formats DiagramView can produce in this build.
    std::function<QStringList()> diagramExportFormats;
    // READ: extra get_status fields for tab i: {eol,line_count,length,
    // selection:{start_line,start_col,end_line,end_col}|null,read_only,word_wrap}.
    std::function<QJsonObject(int)> tabState;
    // ACT: view/navigation change on tab i (op: activate, set_read_only,
    // bookmarks, fold, set_preview, compare_with_file, close). Never a dialog.
    std::function<QJsonObject(int tab, const QString &op, const QJsonObject &args,
                              QString *err)> tabAction;
    // WRITE (runs only after Approve): buffer/file mutation on tab i, one
    // undo step, same functions as the menu (op = the tool name).
    std::function<QJsonObject(int tab, const QString &op, const QJsonObject &args,
                              QString *err)> editTab;
    // ACT: app-wide view state (op: set_view, set_theme).
    std::function<QJsonObject(const QString &op, const QJsonObject &args,
                              QString *err)> appAction;
    // READ: pure computation over text (op = the tool name); never a buffer.
    std::function<QJsonObject(const QString &op, const QJsonObject &args,
                              QString *err)> computeText;

    // ── v0.1.133 Phase 3: one entry per area, op = the tool name or an info
    //    op the bridge needs to word a card. The bridge validates and gates;
    //    the host runs the app's own code. Unset ⇒ clear error. ──
    using Done = std::function<void(const QJsonObject &result, const QString &err)>;
    using Op = std::function<QJsonObject(const QString &op, const QJsonObject &args,
                                         QString *err)>;
    using AsyncOp = std::function<void(const QString &op, const QJsonObject &args, Done done)>;
    // context, list_hunks, list_conflicts, git_hunk, resolve_conflict, and
    // "refresh" (repaint gutters after a GitEngine change). The other git
    // verbs run through the shared GitEngine (mcp_bridge_git.cpp).
    Op gitOp;
    Op noterOp;         // search_notes, note_info and the Noter writes
    Op settingsOp;      // get_preferences, set_preference, set_workspace_folder
    Op dataOp;          // connection_info, describe_table, connection CRUD, dialogs
    AsyncOp dataAsync;  // test_connection, execute_sql (off the GUI thread, timeout)
    Op restOp;          // parse_http_file, curl_to_request, request_to_curl, resolve
    AsyncOp restAsync;  // rest_request (send, 30 s timeout)
    Op miscOp;          // hex_dump, clear_recent_files

    // ── v0.1.141: the SQL reads off the GUI thread. Optional: unset ⇒ the
    //    synchronous runSql / runNamedQuery / listTables / dataOp
    //    describe_table answer on the GUI thread, as before. ──
    // Stops a request sqlAsync started (an interrupt where the engine allows
    // one); its done is then never called.
    using Cancel = std::function<void()>;
    // op: run_sql {sql,csv_path}, run_query {connection_name,sql,max_rows},
    // list_tables {connection_name} → {tables}, describe_table
    // {connection_name,table}. Editor state is read now, on the GUI thread;
    // done gets what the synchronous field would return, once, on the GUI
    // thread (at once for a refusal).
    std::function<Cancel(const QString &op, const QJsonObject &args, Done done)> sqlAsync;
};

// Editor-side MCP bridge: a dedicated QLocalServer, deliberately separate from
// the single-instance server. Newline-delimited JSON; greeting-before-payload.
class McpBridge : public QObject {
    Q_OBJECT
    friend class McpGitVerbs; // v0.1.141 git verbs (mcp_bridge_git.cpp)
public:
    // Single-instance server name (SingleInstance::serverName()) + "-mcp".
    static QString defaultServerName();

    // serverName override is for tests; production passes nothing.
    // endpointDirForTests redirects the published endpoint file (see
    // publishEndpoint) away from the real user config dir — tests MUST pass it
    // whenever they pass a serverName, otherwise nothing is published at all.
    explicit McpBridge(McpEditorHost host, QObject *parent = nullptr,
                       const QString &serverName = QString(),
                       const QString &endpointDirForTests = QString());
    ~McpBridge() override;

    bool isListening() const;
    QString serverName() const { return m_serverName; }
    // The endpoint we ACTUALLY bound. On macOS Qt rewrites a bare name into
    // NSTemporaryDirectory() (/private/var/folders/…/T/), which is why the
    // sidecar can never merely guess this — it has to be published.
    QString fullServerName() const;
    // "" when this instance published no endpoint file.
    QString endpointFilePath() const { return m_endpointFile; }

    // Test hook: shrink the human-approval timeout (production default 120 s).
    void setApprovalTimeoutMs(int ms);
    // Test hook: the editor's own limit on one SQL read (default 60 s). Past
    // it the query is interrupted and nothing is sent: the sidecar has given
    // up long before (it waits 30 s at most, then drops the connection).
    void setSqlTimeoutMs(int ms);

    // Refusal text when `path` must never be a write destination (credential
    // store or a write-only-dangerous target such as authorized_keys, a shell
    // rc file or .git/hooks); "" when fine. Canonicalizes parent and leaf.
    static QString writeDestinationRefusal(const QString &path);
    // Refusal when `dir` must never become the workspace folder (filesystem
    // root, home itself or an ancestor of it, credential/config stores,
    // system directories); "" when fine. *canon gets the canonical path.
    static QString workspaceFolderRefusal(const QString &dir, QString *canon = nullptr);
    // The set_preference allow-list: [{key,type,min?,max?,values?}].
    static QJsonArray preferenceSchema();
    // Why render_chart / export_chart cannot run in a build with these
    // properties, or "" when charts can render (webEngine). platform is
    // platformName()'s token ("macos", "linux", "windows"). Pure, so a test on
    // any OS covers every edition x platform pair, macOS Full included.
    static QString chartsUnavailableReason(bool fullEdition, bool webEngine,
                                           const QString &platform);
    // chartsUnavailableReason for THIS binary's compile-time flavor.
    static QString chartsUnavailableReasonForThisBuild();
    // Verbs that only read: no beforeVerb for them.
    static const QStringList &readOnlyVerbs();

protected:
    // Repositions the approval card when its host widget resizes.
    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:
    void onNewConnection();

private:
    void onReadyRead(QLocalSocket *client);
    void handleLine(QLocalSocket *client, const QByteArray &line);
    void sendObject(QLocalSocket *client, const QJsonObject &obj);
    void sendResult(QLocalSocket *client, int id, const QJsonObject &result);
    void sendError(QLocalSocket *client, int id, const QString &message);
    // An error that also carries machine-readable fields (error_kind, ...).
    void sendErrorDetail(QLocalSocket *client, int id, const QString &message,
                         const QJsonObject &detail);

    void verbOpenFile(QLocalSocket *client, int id, const QJsonObject &args);
    void verbListOpenTabs(QLocalSocket *client, int id);
    void verbReadTab(QLocalSocket *client, int id, const QJsonObject &args);
    void verbGetSelection(QLocalSocket *client, int id);
    void verbSearchProject(QLocalSocket *client, int id, const QJsonObject &args);
    // v0.1.118 expansive wave — read-only or visibly-reversible only.
    void verbGetStatus(QLocalSocket *client, int id);
    void verbAppInfo(QLocalSocket *client, int id);
    void verbListRecentFiles(QLocalSocket *client, int id);
    void verbFindInTab(QLocalSocket *client, int id, const QJsonObject &args);
    void verbNewTab(QLocalSocket *client, int id, const QJsonObject &args);
    void verbGotoLine(QLocalSocket *client, int id, const QJsonObject &args);
    void verbSelectRange(QLocalSocket *client, int id, const QJsonObject &args);
    void verbSetLanguage(QLocalSocket *client, int id, const QJsonObject &args);
    void verbCompareTabs(QLocalSocket *client, int id, const QJsonObject &args);
    void verbFormatText(QLocalSocket *client, int id, const QJsonObject &args);
    void verbListNotes(QLocalSocket *client, int id, const QJsonObject &args);
    void verbReadNote(QLocalSocket *client, int id, const QJsonObject &args);
    // v0.1.118 WRITE tier — every verb below is human-approval-gated.
    void verbInsertText(QLocalSocket *client, int id, const QJsonObject &args);
    void verbReplaceSelection(QLocalSocket *client, int id,
                              const QJsonObject &args);
    void verbApplyEdit(QLocalSocket *client, int id, const QJsonObject &args);
    void verbSaveTab(QLocalSocket *client, int id, const QJsonObject &args);
    // ── v0.1.119 depth wave ──
    // READ tier.
    void verbListReminders(QLocalSocket *client, int id);
    // sub is the bridge-fixed git subcommand token; the client never picks it.
    void verbGit(QLocalSocket *client, int id, const QJsonObject &args,
                 const QString &sub);
    void verbValidateNpd(QLocalSocket *client, int id, const QJsonObject &args);
    void verbRunSql(QLocalSocket *client, int id, const QJsonObject &args);
    // ── Phase 0A read tier ──
    void verbListLanguages(QLocalSocket *client, int id);
    void verbGetCapabilities(QLocalSocket *client, int id);
    // ACT tier.
    void verbOpenNote(QLocalSocket *client, int id, const QJsonObject &args);
    // WRITE tier — human-approval-gated.
    void verbCreateNote(QLocalSocket *client, int id, const QJsonObject &args);
    void verbAppendNote(QLocalSocket *client, int id, const QJsonObject &args);
    void verbSetReminder(QLocalSocket *client, int id, const QJsonObject &args);
    void verbExportDiagram(QLocalSocket *client, int id,
                           const QJsonObject &args);
    // ── Phase 1 ──
    void verbCreateDiagram(QLocalSocket *client, int id, const QJsonObject &args);   // ACT
    void verbGetDiagramSource(QLocalSocket *client, int id, const QJsonObject &args); // READ
    void verbSetDiagramSource(QLocalSocket *client, int id, const QJsonObject &args); // WRITE (card)
    void verbOpenNoter(QLocalSocket *client, int id);                                 // ACT
    // ── Phase 2: Data-analyst + Charts ──
    void verbListConnections(QLocalSocket *client, int id);                            // READ
    void verbRunQuery(QLocalSocket *client, int id, const QJsonObject &args);          // READ
    void verbListTables(QLocalSocket *client, int id, const QJsonObject &args);        // READ
    void verbOpenDataAnalyst(QLocalSocket *client, int id);                            // ACT
    void verbRenderChart(QLocalSocket *client, int id, const QJsonObject &args);       // ACT
    void verbExportQueryResults(QLocalSocket *client, int id, const QJsonObject &args); // WRITE (card)
    void verbExportChart(QLocalSocket *client, int id, const QJsonObject &args);       // WRITE (card)
    // ── v0.1.133 ──
    void verbTabAction(QLocalSocket *client, int id, const QJsonObject &args,
                       const QString &verb);                                           // ACT
    void verbCloseTab(QLocalSocket *client, int id, const QJsonObject &args);          // ACT / card
    void verbSaveAll(QLocalSocket *client, int id, const QJsonObject &args);           // WRITE (card)
    void verbTabEdit(QLocalSocket *client, int id, const QJsonObject &args,
                     const QString &verb);                                             // WRITE (card)
    void verbAppAction(QLocalSocket *client, int id, const QJsonObject &args,
                       const QString &verb);                                           // ACT
    void verbCompute(QLocalSocket *client, int id, const QJsonObject &args,
                     const QString &verb);                                             // READ
    // `text` from args["text"], or the buffer of the tab the args name (through
    // tabTextFor, so the credential deny-list applies). false + *err otherwise.
    bool textOrTab(const QJsonObject &args, const QString &prefix,
                   QString *text, int *tabIdx, QString *err) const;
    // apply_edit with regex / match_case / whole_word / scope:all_open.
    void applyEditEx(QLocalSocket *client, int id, const QJsonObject &args,
                     QJsonObject opts, bool allOpen);
    // Card wording + argument check for one tab-edit verb; "" = valid.
    QString describeTabEdit(const QString &verb, const QJsonObject &args, int idx,
                            QString *what, QString *preview) const;

    // ── v0.1.133 Phase 3 ──
    void verbGitWrite(QLocalSocket *client, int id, const QJsonObject &args,
                      const QString &verb);                                            // READ/WRITE
    void verbNoter(QLocalSocket *client, int id, const QJsonObject &args,
                   const QString &verb);                                               // READ/WRITE
    void verbSettings(QLocalSocket *client, int id, const QJsonObject &args,
                      const QString &verb);                                            // READ/WRITE
    void verbData(QLocalSocket *client, int id, const QJsonObject &args,
                  const QString &verb);                                                // READ/ACT/WRITE
    void verbRest(QLocalSocket *client, int id, const QJsonObject &args,
                  const QString &verb);                                                // READ/WRITE
    void verbMisc(QLocalSocket *client, int id, const QJsonObject &args,
                  const QString &verb);                                                // READ/WRITE
    // Repo-relative form of a client path, "" + *err when it escapes the
    // repo, starts with '-' or names a secret file.
    static QString gitRelPath(const QString &repoRoot, const QString &path, QString *err);
    // Sends a host result/error pair; the shared tail of every op call.
    void sendOp(QLocalSocket *client, int id, const QJsonObject &r, const QString &err);

    // Extra card content for writes whose consequence needs more than a line.
    struct CardOptions {
        QString warning;          // shown in the error colour (data loss, no undo)
        bool fullPreview = false; // preview in a scrollable box, never elided
    };
    using AsyncExec = std::function<void(McpEditorHost::Done)>;

    // One held write request: the response is sent only after the human
    // decides (or the timeout / a disconnect decides for them).
    struct PendingWrite {
        QPointer<QLocalSocket> client;
        int id = -1;
        QString verb;
        QString description;
        QString preview;
        CardOptions options;
        // Runs the mutation on Approve; a non-empty *err means failure.
        std::function<QJsonObject(QString *)> execute;
        // Long mutations (network, database) answer later through Done.
        AsyncExec executeAsync;
    };
    void enqueueApprovalEx(QLocalSocket *client, int id, const QString &description,
                           const QString &preview, const CardOptions &options,
                           std::function<QJsonObject(QString *)> execute,
                           AsyncExec executeAsync = AsyncExec());

    int resolveWriteTab(const QJsonObject &args, QString *err) const;
    // v0.1.126 (NP-11 / NP-13): the ONE place a request names a tab.
    //
    // Accepts, in priority order:
    //   tab_id   — the stable identity from list_open_tabs. Survives other
    //              tabs closing; the only selector safe to hold across calls.
    //   <indexKey> — positional. "index" for the read verbs, "tab_index" for
    //              the write verbs: two spellings that already shipped and
    //              that callers depend on, so both stay.
    //   title    — first tab with that exact title.
    // When nothing is given and `allowCurrent` is set, falls back to the
    // focused tab. Returns -1 and fills *err otherwise.
    //
    // find_in_tab rejecting a `title` that read_tab accepted was pure drift
    // between two hand-written resolvers; there is now only one.
    int resolveTab(const QJsonObject &args, const char *indexKey,
                   bool allowCurrent, QString *err) const;
    // Stable id for a tab, or -1 when the host predates tabId.
    qint64 tabIdOf(int idx) const;

    // ── The ONE way buffer text leaves the host. ──────────────────────
    //
    // v0.1.127 (NP-14). Three releases running, the same defect shape: a
    // credential file readable through a verb nobody had added to the
    // deny-list yet. v0.1.125 unified two divergent copies of the LIST;
    // v0.1.126 added the check to four verbs; the retest then found a fifth
    // and sixth (select_range + get_selection, which reads a key back in
    // chunks). Enumerating callers by hand was not converging, because the
    // enumeration is the thing that keeps going stale.
    //
    // So the check moves to where the text is FETCHED rather than where it is
    // returned. Every verb that needs buffer contents calls this; none calls
    // m_host.tabText directly. test_mcp_bridge lints for that invariant, so a
    // verb added later cannot quietly reintroduce the class.
    //
    // Returns false and fills *refusal when the tab is credential-bearing.
    bool tabTextFor(int idx, QString *out, QString *refusal) const;
    // Same guarantee for the current selection, which is a buffer read by
    // another name: select_range lets a CLIENT choose the range, so "the user
    // selected it" was never consent.
    bool selectionText(QString *out, int *tabIndex, QString *refusal) const;
    QString tabLabel(int idx) const;
    // True when the host reports tab idx as an editable text buffer (or the
    // host cannot tell — see McpEditorHost::tabEditable). Verbs that read or
    // mutate buffer text gate on this. (v0.1.121, issue #1)
    bool tabIsEditable(int idx) const;
    // Human-readable reason a tab is not editable, for verb error messages
    // (v0.1.121, issue #6). Names the Welcome tab specially.
    QString nonEditableReason(int idx) const;
    // Resolve args["file"] to a canonical .html path that PROVABLY sits
    // inside the Noter root (../ escapes and out-of-root absolutes are
    // rejected). Returns "" + *err on any failure. Shared by read_note and
    // the v0.1.119 note verbs so the containment law lives in one place.
    QString resolveNotePath(const QJsonObject &args, QString *err) const;
    void enqueueApproval(QLocalSocket *client, int id,
                         const QString &description, const QString &preview,
                         std::function<QJsonObject(QString *)> execute);
    // v0.1.133 (D4): a write held for approval names a DOCUMENT, not a
    // position. Captures tab i's stable id now and re-resolves it when the
    // human approves; a tab closed meanwhile fails the write. `run` gets the
    // live index; its result's tab_index/tab_id are filled in here.
    void enqueueTabApproval(QLocalSocket *client, int id, int idx,
                            const QString &description, const QString &preview,
                            std::function<QJsonObject(int, QString *)> run);
    void enqueueTabApproval(QLocalSocket *client, int id, int idx,
                            const QString &description, const QString &preview,
                            std::function<QJsonObject(int, QString *)> run,
                            const CardOptions &options);
    // Live index of the tab captured as (tid, idx, title); -1 + *err if gone.
    int liveTabIndex(qint64 tid, int idx, const QString &title,
                     QString *err) const;
    // Refusal for any write that targets tab idx (credential file, or a
    // write-dangerous destination); "" when the write may be proposed.
    QString tabWriteRefusal(int idx) const;
    // Countdown text on the live card ("Auto-deny in 1:58").
    void updateCountdown();
    void showNextApproval();
    void showApprovalCard(QWidget *parent, const PendingWrite &pw);
    void resolveActiveApproval(bool approved, const QString &denyMessage);
    void dismissActiveCard();
    void dropClientApprovals(QLocalSocket *client);
    void positionCard();

    // v0.1.141: SQL reads running off the GUI thread (host.sqlAsync). A
    // request is answered when its work finishes; its client disconnecting
    // or the SQL timeout cancels it and nothing is sent.
    struct PendingSql {
        QPointer<QLocalSocket> client;
        McpEditorHost::Cancel cancel;
        QTimer *timer = nullptr;
        std::function<void()> onTimeout;
    };
    using SqlReply =
        std::function<void(QLocalSocket *client, const QJsonObject &result, const QString &err)>;
    // reply runs on the GUI thread, only while the client is still connected.
    // A non-empty timeoutError is sent through reply when the timeout cancels
    // (an approved export the user waits for); a read sends nothing.
    void startSql(QLocalSocket *client, const QString &op, const QJsonObject &args,
                  SqlReply reply, const QString &timeoutError = QString());
    void cancelSql(quint64 key);
    void dropClientSql(QLocalSocket *client);
    // The row/cell-capped run_sql / run_query reply.
    void sendSqlRows(QLocalSocket *client, int id, const QJsonObject &r, const QString &err);

    // Endpoint discovery: write/remove <dir>/mcp-endpoint.json describing the
    // bound socket so the sidecar reads the truth instead of guessing it.
    void publishEndpoint(const QString &dir);
    void unpublishEndpoint();

    McpEditorHost m_host;
    QLocalServer *m_server = nullptr;
    QString m_serverName;
    // Absolute path of the endpoint file THIS instance wrote; empty when it
    // published nothing (so the dtor never deletes another instance's file).
    QString m_endpointFile;
    QHash<QLocalSocket *, QByteArray> m_buffers;

    // FIFO approval queue; the front entry is the one on screen when
    // m_approvalActive is true.
    QList<PendingWrite> m_approvalQueue;
    bool m_approvalActive = false;
    QString m_verb;  // the request being handled
    QPointer<QFrame> m_card;
    QPointer<QWidget> m_cardParent;
    QTimer *m_approvalTimer = nullptr;
    int m_approvalTimeoutMs = 120000; // 120 s auto-deny
    // v0.1.133 (D16): once-a-second countdown on the live card.
    QTimer *m_countdownTimer = nullptr;
    QPointer<QLabel> m_cardCountdown;
    qint64 m_approvalDeadlineMs = 0; // QDateTime msecs since epoch

    QHash<quint64, PendingSql> m_sql;
    quint64 m_sqlSerial = 0;
    int m_sqlTimeoutMs = 60000;
};

#endif
