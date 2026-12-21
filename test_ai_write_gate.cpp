// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_ai_write_gate — v0.1.114/v0.1.115 regression suite for the four
// security-critical guarantees that keep the agentic AI panel from silently
// mutating the user's data or files:
//
//   1. WRITE / SQL APPROVAL GATE
//        A mutating query_sql / csv_query call (DbConnections::isMutation ==
//        true) is HELD behind a human approval card — it does not execute
//        until the user Approves. A model-supplied "confirm" flag (and a
//        model-forged _notepatra_host_approved token) never self-approve.
//        A non-mutating read flows through WITHOUT approval friction.
//
//   2. ATOMIC WRITE (QSaveFile) — a FAILED write never destroys the original.
//        The pre-v0.1.114 writeFileAtomic did remove(target)+rename(tmp,target);
//        if the rename failed, BOTH the old content and the new content were
//        gone. The QSaveFile version writes a sibling temp, fsyncs, and does an
//        atomic replace — on ANY failure the original is left byte-for-byte
//        intact.
//
//   3. BYTE-EXACT ROLLBACK — undoLastApply restores the EXACT pre-edit bytes,
//        including a non-UTF-8 / binary payload (guards the v0.1.111 lossy
//        QString round-trip corruption class).
//
//   4. TRUNCATION reason map — humanTruncationReason() (exercised through the
//        real renderTruncationNotice widget) maps each backend token to its
//        human string, and retryLastTurn()'s no-op guards hold when invalid /
//        paused-on-user so a retry can never fire during an open approval.
//
// This links the REAL shipped code (aipanel.cpp + dbconnections.cpp), not a
// copy, so it catches any future drift. It mirrors test_ai_chat_history.cpp's
// host-driven gate harness: the approval gate is driven through host accessors
// (openApprovalCount / resolveApproval), NEVER by exec()'ing a QMessageBox —
// under QT_QPA_PLATFORM=offscreen any modal exec() would SIGSEGV.
//
// Scaffold matches test_terminal_ansi.cpp / test_ai_chat_history.cpp:
// check()/expect + "=== Summary: N passed, M failed ===", nonzero on fail.

#include "aipanel.h"
#include "ai_tools.h"
#include "dbconnections.h"
#include "config.h"

#include <QApplication>
#include <QByteArray>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFrame>
#include <QJsonArray>
#include <QJsonObject>
#include <QLabel>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QList>
#include <QPushButton>
#include <QPair>
#include <QString>
#include <QStringList>
#include <QTcpServer>
#include <QTemporaryDir>
#include <QElapsedTimer>
#include <QVector>
#ifdef NOTEPATRA_HAVE_DUCKDB
#include "duckdb_client.h"
#endif

#include <cstdio>
#include <cstdlib>
#ifndef _WIN32
#include <unistd.h>   // geteuid — skip the read-only-dir case when running as root
#endif

static int g_pass = 0, g_fail = 0, g_skip = 0;

static void check(const char *label, bool ok) {
    if (ok) { ++g_pass; std::printf("  [PASS] %s\n", label); }
    else    { ++g_fail; std::printf("  [FAIL] %s\n", label); }
}
static void skip(const char *label, const char *why) {
    ++g_skip;
    std::printf("  [SKIP] %s — %s\n", label, why);
}

// ───────────────────────────────────────────────────────────────────────
// AIPanelTestAccess — friend (declared `friend class AIPanelTestAccess;` in
// src/aipanel.h) that exposes exactly the private members these tests drive.
// Each test_*.cpp is its own executable, so defining this class here does not
// clash with the identically named helper in test_ai_chat_history.cpp.
// ───────────────────────────────────────────────────────────────────────
class AIPanelTestAccess {
public:
    // Approval SSOT — mirrors the H8/H9 harness in test_ai_chat_history.cpp.
    static int openApprovalCount(AIPanel *p) { return p->m_openApprovals.size(); }
    // An approved SQL change runs on a worker; this waits until it has
    // reported (a file write is done when resolveApproval returns).
    static void approveLastOpen(AIPanel *p) {
        if (p->m_openApprovals.isEmpty()) return;
        p->resolveApproval(p->m_openApprovals.last(), /*approve=*/true);
        QElapsedTimer t;
        t.start();
        while (!p->m_runningMutations.isEmpty() && t.elapsed() < 20000)
            QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
    }
    static void callHandleToolCall(AIPanel *p, const QString &id,
                                   const QString &name, const QJsonObject &args) {
        p->handleToolCall(id, name, args);
    }
    // Result queue — a gated call withholds its result (queue stays empty)
    // until the human decides.
    static int pendingToolResultCount(AIPanel *p) { return p->m_pendingToolResults.size(); }
    static QString lastPendingContent(AIPanel *p) {
        return p->m_pendingToolResults.isEmpty()
            ? QString()
            : p->m_pendingToolResults.last().toObject().value("content").toString();
    }

    static void setWorkspace(AIPanel *p, const QString &dir) { p->m_workspaceRoot = dir; }

    // Atomic write + composer rollback.
    static bool writeFileAtomic(AIPanel *p, const QString &absPath,
                                const QByteArray &bytes, bool *wasNew, QString *err) {
        return p->writeFileAtomic(absPath, bytes, wasNew, err);
    }
    static void applyComposerEdits(AIPanel *p,
                                   const QList<QPair<QString, QString>> &edits) {
        p->applyComposerEdits(edits);
    }
    static void undoLastApply(AIPanel *p) { p->undoLastApply(); }
    static int lastApplyBatchSize(AIPanel *p) { return p->m_lastApplyBatch.size(); }

    // Truncation retry surface.
    static void renderTruncationNotice(AIPanel *p, const QString &reason) {
        p->renderTruncationNotice(reason);
    }
    static void retryLastTurn(AIPanel *p) { p->retryLastTurn(); }
    static void setRetryValid(AIPanel *p, bool v) { p->m_retryValid = v; }
    static void setPendingWriteApprovals(AIPanel *p, int n) { p->m_pendingWriteApprovals = n; }
    static QVector<AIPanel::ChatMessage> &active(AIPanel *p) { return p->activeMessages(); }

    // "Approve all writes this turn" grant (file writes only; SQL has none).
    static bool turnWriteApprovalFile(AIPanel *p) { return p->m_turnWriteApprovalFile; }
    static void setTurnWriteApprovalFile(AIPanel *p, bool v) { p->m_turnWriteApprovalFile = v; }
    // Kind of the last open approval (true = SQL mutation card).
    static bool lastOpenIsSql(AIPanel *p) {
        return !p->m_openApprovals.isEmpty()
            && p->m_openApprovals.last()->kind == AIPanel::PendingApproval::Kind::SqlMutation;
    }
    static bool lastOpenHasApproveAll(AIPanel *p) {
        return !p->m_openApprovals.isEmpty() && p->m_openApprovals.last()->allBtn;
    }
    // A tool result is only queued when a turn is active (handleToolCall's post-
    // exec bookkeeping guards on m_toolsActiveThisTurn); flip it so an executed
    // (non-gated) DB call's result becomes observable in the queue.
    static void setToolsActiveThisTurn(AIPanel *p, bool v) { p->m_toolsActiveThisTurn = v; }
    // Private nested types (PendingApproval::Kind / ChatModeSegment) can only be
    // named inside this friend class, so wrap the kind/segment selection here.
    static void approveAllOpenFileWrites(AIPanel *p) { p->approveAllOpenFileWrites(); }
    // F13 — put the panel in the write-capable Agent segment, then drive a switch
    // to the read-only Ask (Chat) segment through the real handler.
    static void setChatSegmentAgent(AIPanel *p) {
        p->m_chatModeSegment = AIPanel::ChatModeSegment::Agent;
    }
    static void switchToAskSegment(AIPanel *p) {
        p->chatModeSelectorChanged(static_cast<int>(AIPanel::ChatModeSegment::Chat));
    }
    // F13 — enqueue a FileWrite approval directly (bypasses the Agent-segment
    // plumbing; the record + card are built exactly as the live path builds them).
    static void enqueueWriteApproval(AIPanel *p, const QString &id, const QString &name,
                                     const QJsonObject &args, const QString &summary) {
        p->enqueueWriteApproval(id, name, args, summary);
    }
};

// Pull the human-readable text out of the last "truncationNotice" card the
// real renderTruncationNotice() built (its message QLabel holds the mapped
// reason). Returns empty if no notice was rendered.
static QString lastTruncationText(AIPanel &panel) {
    const QList<QFrame *> frames =
        panel.findChildren<QFrame *>(QStringLiteral("truncationNotice"));
    if (frames.isEmpty()) return QString();
    QFrame *card = frames.last();
    const QList<QLabel *> labels = card->findChildren<QLabel *>();
    const QString prefix = QCoreApplication::translate("AIPanel", "Response cut off — %1")
                               .section(QStringLiteral("%1"), 0, 0);
    for (QLabel *l : labels)
        if (l->text().startsWith(prefix))
            return l->text();
    return labels.isEmpty() ? QString() : labels.first()->text();
}

static AIPanel::ChatMessage userMsg(const QString &t) {
    AIPanel::ChatMessage m; m.role = AIPanel::ChatMessage::User; m.text = t; return m;
}
static AIPanel::ChatMessage asstMsg(const QString &t) {
    AIPanel::ChatMessage m; m.role = AIPanel::ChatMessage::Assistant; m.text = t; return m;
}

// ═══════════════════════════════════════════════════════════════════════
// Section 0 — the SQL classifier the gate keys on (real DbConnections API).
// The gate condition is literally `DbConnections::isMutation(sql) &&
// !m_turnWriteApproval`, so these lock in the exact predicate.
// ═══════════════════════════════════════════════════════════════════════
static void testSqlClassifier() {
    std::printf("\n=== SQL classifier (isMutation / isReadOnlyQuery / classifySql) ===\n");
    using namespace DbConnections;

    check("plain SELECT is NOT a mutation",
          !isMutation(QStringLiteral("SELECT id, name FROM users WHERE id > 10")));
    check("plain SELECT is read-only (no approval friction)",
          isReadOnlyQuery(QStringLiteral("SELECT id, name FROM users WHERE id > 10")));
    check("CTE leading to SELECT is read-only",
          isReadOnlyQuery(QStringLiteral(
              "WITH t AS (SELECT * FROM orders) SELECT count(*) FROM t")));

    check("UPDATE is a mutation",
          isMutation(QStringLiteral("UPDATE t SET x = 1 WHERE id = 2")));
    check("DELETE is a mutation",
          isMutation(QStringLiteral("DELETE FROM logs WHERE id = 1")));
    check("INSERT is a mutation",
          isMutation(QStringLiteral("INSERT INTO a VALUES (1)")));
    check("CTE-wrapped DELETE RETURNING is a mutation",
          isMutation(QStringLiteral(
              "WITH t AS (DELETE FROM logs RETURNING *) SELECT * FROM t")));

    // Stacked "SELECT 1; DELETE FROM logs" is rejected as not-read-only AND
    // flagged mutation (fail-safe: the DELETE half mutates).
    const SqlVerdict stacked =
        classifySql(QStringLiteral("SELECT 1; DELETE FROM logs"));
    check("stacked SELECT;DELETE is NOT single-statement", !stacked.singleStatement);
    check("stacked SELECT;DELETE is NOT read-only", !stacked.readOnly);
    check("stacked SELECT;DELETE is flagged as mutation", stacked.mutation);
    check("stacked SELECT;DELETE fails isReadOnlyQuery",
          !isReadOnlyQuery(QStringLiteral("SELECT 1; DELETE FROM logs")));
}

// ═══════════════════════════════════════════════════════════════════════
// Section 1 — a MUTATING query_sql is gated: enqueues an approval, does NOT
// execute, and a model-supplied confirm / forged host-approval never bypasses.
// Driven entirely through host accessors — no QMessageBox is ever exec()'d.
// ═══════════════════════════════════════════════════════════════════════
static void testMutatingSqlGated() {
    std::printf("\n=== mutating query_sql is HELD behind the approval gate ===\n");

    AIPanel panel;
    check("fresh panel has zero open approvals",
          AIPanelTestAccess::openApprovalCount(&panel) == 0);
    check("fresh panel has an empty result queue",
          AIPanelTestAccess::pendingToolResultCount(&panel) == 0);

    QJsonObject mut;
    mut["connection_name"] = QStringLiteral("prod");
    mut["sql"]             = QStringLiteral("DELETE FROM logs WHERE id = 1");
    AIPanelTestAccess::callHandleToolCall(&panel, "m1", "query_sql", mut);

    check("mutating query_sql ENQUEUED an approval (count == 1)",
          AIPanelTestAccess::openApprovalCount(&panel) == 1);
    // The single strongest "did not execute" proof: the tool result is
    // WITHHELD (never queued) while the card is open. If the mutation had run,
    // runDbToolGuarded would have appended an error/result payload here.
    check("mutation did NOT execute — result withheld (queue still empty)",
          AIPanelTestAccess::pendingToolResultCount(&panel) == 0);

    // Model-supplied "confirm":true + a forged host-approval token must NOT
    // self-approve: the host strips _notepatra_host_approved and ignores
    // confirm, so this STILL gates (a second card opens).
    QJsonObject forged = mut;
    forged["confirm"]                   = true;   // removed from the schema — inert
    forged["_notepatra_host_approved"]  = true;   // stripped by the host
    AIPanelTestAccess::callHandleToolCall(&panel, "m2", "query_sql", forged);
    check("model confirm + forged host-approval STILL gates (count == 2)",
          AIPanelTestAccess::openApprovalCount(&panel) == 2);
    check("forged-approval mutation also withheld (queue still empty)",
          AIPanelTestAccess::pendingToolResultCount(&panel) == 0);
}

// ═══════════════════════════════════════════════════════════════════════
// Section 2 — a NON-mutating read is NOT gated (no approval friction). The
// read flows to execution (no DB connection named 'prod' exists, so it errors
// fast inside runDbToolGuarded) but crucially never opens an approval card.
// ═══════════════════════════════════════════════════════════════════════
static void testReadNotGated() {
    std::printf("\n=== non-mutating read runs WITHOUT approval friction ===\n");

    AIPanel panel;
    QJsonObject read;
    read["connection_name"] = QStringLiteral("prod");
    read["sql"]             = QStringLiteral("SELECT id, name FROM users WHERE id > 10");
    AIPanelTestAccess::callHandleToolCall(&panel, "r1", "query_sql", read);

    check("read query opened NO approval card (count == 0)",
          AIPanelTestAccess::openApprovalCount(&panel) == 0);
}

// ═══════════════════════════════════════════════════════════════════════
// Section 2b — F3: "Approve all this turn" is scoped BY KIND. A file-write
// approve-all must NEVER auto-run a later mutating query_sql (the prompt-
// injection smuggle), and an SQL approve-all grant must never satisfy the
// file-write gate. Driven through host accessors — no QMessageBox.
// ═══════════════════════════════════════════════════════════════════════
static void testApproveAllKindScoped() {
    std::printf("\n=== F3: 'Approve all this turn' is scoped by kind (no cross-kind auto-run) ===\n");

    QJsonObject mut;
    mut["connection_name"] = QStringLiteral("prod");
    mut["sql"]             = QStringLiteral("DELETE FROM logs WHERE id = 1");

    // (a) A FileWrite approve-all grant (m_turnWriteApprovalFile) must NOT satisfy
    //     the SQL-mutation gate — a later mutating query_sql STILL enqueues a card
    //     and does NOT execute. This is the exact prompt-injection the finding
    //     describes: show a harmless file diff, harvest the approve-all click,
    //     then smuggle a destructive DELETE.
    {
        AIPanel panel;
        AIPanelTestAccess::setTurnWriteApprovalFile(&panel, true);  // simulate a file approve-all
        check("file-grant set", AIPanelTestAccess::turnWriteApprovalFile(&panel));
        AIPanelTestAccess::callHandleToolCall(&panel, "s1", "query_sql", mut);
        check("file approve-all does NOT satisfy the SQL gate — mutation STILL enqueued",
              AIPanelTestAccess::openApprovalCount(&panel) == 1);
        check("smuggled mutation did NOT execute — result withheld (queue empty)",
              AIPanelTestAccess::pendingToolResultCount(&panel) == 0);
    }

    // (b) An SQL card has NO "Approve all" button, and a file approve-all leaves
    //     an open SQL card open (each mutating statement is decided on its own
    //     card).
    {
        AIPanel panel;
        AIPanelTestAccess::callHandleToolCall(&panel, "s2", "query_sql", mut);
        check("mutating query_sql enqueued an SQL card",
              AIPanelTestAccess::openApprovalCount(&panel) == 1
              && AIPanelTestAccess::lastOpenIsSql(&panel));
        check("the SQL card has no 'Approve all' button",
              !AIPanelTestAccess::lastOpenHasApproveAll(&panel));
        bool sqlAllLabel = false;
        for (QPushButton *b : panel.findChildren<QPushButton *>())
            if (b->text().contains(QLatin1String("Approve all queries"))) sqlAllLabel = true;
        check("no 'Approve all queries this turn' button exists anywhere", !sqlAllLabel);
        AIPanelTestAccess::approveAllOpenFileWrites(&panel);
        check("a file approve-all does NOT resolve the open SQL card",
              AIPanelTestAccess::openApprovalCount(&panel) == 1
              && AIPanelTestAccess::pendingToolResultCount(&panel) == 0);
    }
}

// ═══════════════════════════════════════════════════════════════════════
// Section 2c — F13: switching the bottom strip from a write-capable segment
// (Agent/Compose) to the read-only Ask (Chat) segment DISCARDS any pending
// write approval. Otherwise a write proposed in Agent could be Approved while
// the UI shows read-only Ask (a surface/action spoof).
// ═══════════════════════════════════════════════════════════════════════
static void testSegmentSwitchDiscardsApproval() {
    std::printf("\n=== F13: segment-switch to read-only Ask discards a pending FileWrite approval ===\n");

    QTemporaryDir tmp;
    if (!tmp.isValid()) { check("temp dir valid", false); return; }

    AIPanel panel;
    AIPanelTestAccess::setWorkspace(&panel, tmp.path());
    // Pretend we're in the write-capable Agent segment (the FileWrite approval's
    // home posture), then enqueue a real FileWrite approval card.
    AIPanelTestAccess::setChatSegmentAgent(&panel);

    QJsonObject w;
    w["path"]    = QStringLiteral("agent_new.txt");
    w["content"] = QStringLiteral("written by agent\n");
    AIPanelTestAccess::enqueueWriteApproval(&panel, "w1", "write_file", w, QStringLiteral("(agent_new.txt)"));
    check("FileWrite approval enqueued (count == 1)",
          AIPanelTestAccess::openApprovalCount(&panel) == 1);
    check("held write result withheld (queue empty)",
          AIPanelTestAccess::pendingToolResultCount(&panel) == 0);

    // Flip the bottom strip to the read-only Ask (Chat) segment.
    AIPanelTestAccess::switchToAskSegment(&panel);
    check("switch to Ask DISCARDED the pending FileWrite approval (count == 0)",
          AIPanelTestAccess::openApprovalCount(&panel) == 0);
    // The switch ends the turn the card belonged to: its cancel goes nowhere.
    check("the discarded approval's turn ended: nothing is queued to send",
          AIPanelTestAccess::pendingToolResultCount(&panel) == 0);
    // The write must never have hit disk.
    check("the proposed file was NOT created on disk",
          !QFile::exists(tmp.path() + "/agent_new.txt"));
}

// ═══════════════════════════════════════════════════════════════════════
// Section 2d — F6: a degraded read-only-session warning is surfaced to the
// model in the query_sql result JSON (via the shared result-body builder that
// executeQuerySql itself uses, so this is the real on-the-wire shape).
// ═══════════════════════════════════════════════════════════════════════
static void testWarningSurfaced() {
    std::printf("\n=== F6: query_sql surfaces a read-only-enforcement warning to the model ===\n");

    // With a warning present, it appears as result["warning"].
    DbConnections::QueryResult qr;
    qr.ok = true;
    qr.columns = QStringList{QStringLiteral("n")};
    qr.rows = { QVector<QString>{ QStringLiteral("1") } };
    qr.rowsReturned = 1;
    qr.truncated = false;
    qr.warning = QStringLiteral("Could not enforce a read-only session on QPSQL.");

    const QJsonObject body =
        AiTools::buildQuerySqlResultBody(QStringLiteral("prod"), QStringLiteral("QPSQL"), qr);
    check("warning surfaced in the result JSON",
          body.value("warning").toString() ==
          QStringLiteral("Could not enforce a read-only session on QPSQL."));
    check("driver + rows_returned still present alongside the warning",
          body.value("driver").toString() == QStringLiteral("QPSQL") &&
          body.value("rows_returned").toInt() == 1);

    // With NO warning, the key is ABSENT (the common case stays byte-identical).
    DbConnections::QueryResult clean;
    clean.ok = true;
    clean.columns = QStringList{QStringLiteral("n")};
    clean.rows = { QVector<QString>{ QStringLiteral("1") } };
    clean.rowsReturned = 1;
    const QJsonObject cleanBody =
        AiTools::buildQuerySqlResultBody(QStringLiteral("prod"), QStringLiteral("QSQLITE"), clean);
    check("no warning => 'warning' key absent (byte-identical common case)",
          !cleanBody.contains(QStringLiteral("warning")));
}

// ═══════════════════════════════════════════════════════════════════════
// Section 3 — writeFileAtomic: normal write commits exact bytes with no temp
// litter; a failed write (read-only parent dir) leaves the ORIGINAL intact.
// ═══════════════════════════════════════════════════════════════════════
static void testAtomicWrite() {
    std::printf("\n=== writeFileAtomic — commit exact bytes; failed write preserves original ===\n");

    QTemporaryDir tmp;
    if (!tmp.isValid()) { check("temp dir valid", false); return; }
    AIPanel panel;
    AIPanelTestAccess::setWorkspace(&panel, tmp.path());

    // (a) create → exact bytes, wasNew true, no leftover temp sibling.
    const QString f = tmp.path() + "/normal.txt";
    const QByteArray v1 = QByteArray("hello atomic\n");
    bool wasNew = false; QString err;
    const bool ok1 = AIPanelTestAccess::writeFileAtomic(&panel, f, v1, &wasNew, &err);
    check("create: writeFileAtomic returned true", ok1);
    check("create: reported wasNew == true", wasNew);
    check("create: error string empty", err.isEmpty());
    {
        QFile in(f); in.open(QIODevice::ReadOnly);
        check("create: on-disk bytes are exact", in.readAll() == v1);
    }
    // QSaveFile drops its sibling temp on commit — only the target survives.
    check("create: no leftover temp sibling in the dir",
          QDir(tmp.path()).entryList(QStringList{QStringLiteral("normal.txt*")},
                                     QDir::Files).size() == 1);

    // (b) overwrite existing → wasNew false, exact new bytes.
    const QByteArray v2 = QByteArray("second version\n");
    bool wasNew2 = true; QString err2;
    const bool ok2 = AIPanelTestAccess::writeFileAtomic(&panel, f, v2, &wasNew2, &err2);
    check("overwrite: writeFileAtomic returned true", ok2);
    check("overwrite: reported wasNew == false", !wasNew2);
    {
        QFile in(f); in.open(QIODevice::ReadOnly);
        check("overwrite: on-disk bytes are the new exact bytes", in.readAll() == v2);
    }

    // (c) A write that cannot complete must leave the original byte-for-byte
    //     intact. Make the parent dir read-only: a correct atomic writer needs
    //     to create a sibling temp there, so it MUST refuse (open() fails) and
    //     never touch the original. A destructive in-place writer would open
    //     the (still file-writable) target for truncate and clobber it — the
    //     class of bug this locks out. The file itself stays 0644, so only the
    //     atomic writer's temp-in-dir step is blocked, not reading the target.
    //
    //     Skipped when running as root (root bypasses dir permissions) or when
    //     the filesystem does not actually enforce the read-only dir (probed
    //     below) — either way the perms wouldn't bite and asserting would be a
    //     false failure rather than a real signal.
#ifdef _WIN32
    // Windows has no POSIX euid, and NTFS does not honor POSIX-style read-only
    // dir permissions via QFile::setPermissions — the enforcement probe below
    // would report "not enforced" anyway, so skip this sub-case outright.
    const bool rootBypassesDirPerms = true;
#else
    const bool rootBypassesDirPerms = (geteuid() == 0);
#endif
    if (rootBypassesDirPerms) {
        skip("blocked-write-preserves-original", "root or non-POSIX FS; dir perms don't bite");
    } else {
        const QString roDir = tmp.path() + "/ro";
        QDir().mkpath(roDir);
        const QString keep = roDir + "/keep.txt";
        const QByteArray precious = QByteArray("PRECIOUS-ORIGINAL\n");
        { QFile o(keep); o.open(QIODevice::WriteOnly); o.write(precious); o.close(); }

        QFile::setPermissions(roDir,
            QFileDevice::ReadOwner | QFileDevice::ExeOwner);  // r-x, no write

        // Probe: can a NEW file still be created in roDir? Same permission a
        // correct atomic writer needs for its temp sibling, so this predicts
        // whether the read-only dir is actually enforced here.
        bool enforced;
        {
            QFile probe(roDir + "/.probe");
            enforced = !probe.open(QIODevice::WriteOnly);
            if (probe.isOpen()) probe.close();
            QFile::remove(roDir + "/.probe");
        }

        if (!enforced) {
            QFile::setPermissions(roDir,
                QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);
            skip("blocked-write-preserves-original",
                 "read-only dir is not enforced on this filesystem");
        } else {
            bool wn = false; QString werr;
            const bool ok3 = AIPanelTestAccess::writeFileAtomic(
                &panel, keep, QByteArray("CLOBBERED\n"), &wn, &werr);

            // Restore write perms so QTemporaryDir can clean up regardless.
            QFile::setPermissions(roDir,
                QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ExeOwner);

            // A correct atomic writer cannot create its temp sibling → it MUST
            // refuse rather than clobber the target in place.
            check("atomic writer REFUSED the write in a read-only dir", !ok3);
            check("refused write reported a non-empty error", !werr.isEmpty());
            // The load-bearing assertion — asserted UNCONDITIONALLY so a
            // destructive in-place-truncate writer (which would return true and
            // empty/replace the file) fails FAST here instead of slipping past.
            QFile in(keep); in.open(QIODevice::ReadOnly);
            check("ORIGINAL bytes UNCHANGED after a blocked atomic write",
                  in.readAll() == precious);
        }
    }
}

// ═══════════════════════════════════════════════════════════════════════
// Section 4 — byte-exact composer rollback across a non-UTF-8 payload.
// applyComposerEdits snapshots the RAW pre-edit bytes; undoLastApply restores
// them verbatim (clean path — disk == what we wrote — so no drift dialog).
// ═══════════════════════════════════════════════════════════════════════
static void testByteExactRollback() {
    std::printf("\n=== byte-exact rollback restores a non-UTF-8 original verbatim ===\n");

    QTemporaryDir tmp;
    if (!tmp.isValid()) { check("temp dir valid", false); return; }
    AIPanel panel;
    AIPanelTestAccess::setWorkspace(&panel, tmp.path());

    const QString f = tmp.path() + "/binfile.dat";
    // A deliberately non-UTF-8 / binary payload: embedded NUL + lone high
    // bytes (0xFF/0x80/0xC0/0xC1/0xFE are invalid UTF-8). A lossy QString
    // round-trip on revert would mangle these — the v0.1.111 corruption class.
    static const char raw[] = { 'h', 'i', '\x00', '\xFF', '\x80',
                                '\xC0', '\xC1', '\xFE', '\n', 'Z' };
    const QByteArray original(raw, sizeof(raw));
    { QFile o(f); o.open(QIODevice::WriteOnly); o.write(original); o.close(); }

    QList<QPair<QString, QString>> edits;
    edits.append(qMakePair(f, QStringLiteral("REPLACED ascii content\n")));
    AIPanelTestAccess::applyComposerEdits(&panel, edits);

    check("apply recorded a single-file rollback batch",
          AIPanelTestAccess::lastApplyBatchSize(&panel) == 1);
    {
        QFile in(f); in.open(QIODevice::ReadOnly);
        check("apply overwrote the file with the new content",
              in.readAll() == QByteArray("REPLACED ascii content\n"));
    }

    // Disk == exactly what we wrote → the CLEAN revert path (no drift
    // QMessageBox, which would SIGSEGV offscreen).
    AIPanelTestAccess::undoLastApply(&panel);
    {
        QFile in(f); in.open(QIODevice::ReadOnly);
        const QByteArray after = in.readAll();
        check("undo restored the EXACT original bytes (byte-for-byte)",
              after == original);
        check("undo preserved the embedded NUL + high bytes (length exact)",
              after.size() == original.size());
    }
    check("undo consumed the single-level batch",
          AIPanelTestAccess::lastApplyBatchSize(&panel) == 0);
}

// ═══════════════════════════════════════════════════════════════════════
// Section 5 — truncation reason map (real renderTruncationNotice path) +
// retryLastTurn no-op guards. No live OllamaClient / network is touched.
// ═══════════════════════════════════════════════════════════════════════
static void testTruncationReasonMap() {
    std::printf("\n=== truncation reason map + retry no-op guards ===\n");

    AIPanel panel;

    AIPanelTestAccess::renderTruncationNotice(&panel, QStringLiteral("network-drop:socket closed"));
    {
        const QString t = lastTruncationText(panel);
        check("network-drop maps to 'Connection lost mid-response'",
              t.contains(QCoreApplication::translate("AIPanel", "Connection lost mid-response")));
        check("network-drop appends the ':' detail",
              t.contains(QLatin1String("socket closed")));
    }

    AIPanelTestAccess::renderTruncationNotice(&panel, QStringLiteral("network-drop"));
    {
        const QString t = lastTruncationText(panel);
        check("bare network-drop maps to the base string",
              t.contains(QCoreApplication::translate("AIPanel", "Connection lost mid-response")));
        check("bare network-drop appends NO detail parens",
              !t.contains(QLatin1Char('(')));
    }

    AIPanelTestAccess::renderTruncationNotice(&panel, QStringLiteral("backend-abort"));
    check("backend-abort maps to 'The model stopped unexpectedly'",
          lastTruncationText(panel).contains(
              QCoreApplication::translate("AIPanel", "The model stopped unexpectedly")));

    AIPanelTestAccess::renderTruncationNotice(&panel, QStringLiteral("context-limit"));
    check("context-limit maps to the output/context-limit string",
          lastTruncationText(panel).contains(
              QCoreApplication::translate("AIPanel", "Hit the model's output/context limit")));

    AIPanelTestAccess::renderTruncationNotice(&panel, QStringLiteral("content-filter"));
    check("content-filter maps to the provider content-filter string",
          lastTruncationText(panel).contains(
              QCoreApplication::translate("AIPanel", "Blocked by the provider's content filter")));

    AIPanelTestAccess::renderTruncationNotice(&panel, QStringLiteral("some-future-token"));
    check("unknown token is shown verbatim (never an empty notice)",
          lastTruncationText(panel).contains(QLatin1String("some-future-token")));

    // ── retryLastTurn no-op guards (share the m_pendingWriteApprovals guard
    // with the finishedTruncated handler; see note in the structured result).
    // Guard A: !m_retryValid → immediate no-op, the partial is NOT dropped and
    //          m_ollama->generate() is never reached (no network).
    {
        AIPanel guarded;
        AIPanelTestAccess::setRetryValid(&guarded, false);
        AIPanelTestAccess::active(&guarded).append(userMsg("prompt"));
        AIPanelTestAccess::active(&guarded).append(asstMsg("partial repl"));
        AIPanelTestAccess::retryLastTurn(&guarded);
        check("retry with m_retryValid=false is a no-op (partial retained)",
              AIPanelTestAccess::active(&guarded).size() == 2);
    }
    // Guard B: paused on an open approval (m_pendingWriteApprovals>0) →
    //          retryLastTurn returns BEFORE dropping the partial or calling
    //          generate(), even though m_retryValid is true.
    {
        AIPanel guarded;
        AIPanelTestAccess::setRetryValid(&guarded, true);
        AIPanelTestAccess::setPendingWriteApprovals(&guarded, 1);
        AIPanelTestAccess::active(&guarded).append(userMsg("prompt"));
        AIPanelTestAccess::active(&guarded).append(asstMsg("partial repl"));
        AIPanelTestAccess::retryLastTurn(&guarded);
        check("retry paused on an open approval is a no-op (no network fired)",
              AIPanelTestAccess::active(&guarded).size() == 2);
    }
}

// ═══════════════════════════════════════════════════════════════════════
// v0.1.131 — AI SQL gate gaps. Saved connections live in the isolated config
// dir main() points HOME / XDG_CONFIG_HOME / APPDATA at.
// ═══════════════════════════════════════════════════════════════════════
static bool saveConnections(const QVector<DbConnections::Record> &recs) {
    return DbConnections::saveAll(recs);
}

static DbConnections::Record rec(const QString &name, const QString &driver,
                                 const QString &database) {
    DbConnections::Record r;
    r.name = name;
    r.driver = driver;
    r.database = database;
    return r;
}

static AiTools::ToolResult runTool(const QString &name, const QJsonObject &args,
                                   const QString &ws = QString()) {
    AiTools::ToolCall c;
    c.id = QStringLiteral("t");
    c.name = name;
    c.args = args;
    return AiTools::execute(c, ws);
}

static QJsonObject sqlArgs(const QString &conn, const QString &sql) {
    QJsonObject a;
    a["connection_name"] = conn;
    a["sql"] = sql;
    return a;
}

static int sqliteCount(const QString &dbPath, const QString &sql) {
    int n = -1;
    {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "count-probe");
        db.setDatabaseName(dbPath);
        if (db.open()) {
            QSqlQuery q(db);
            if (q.exec(sql) && q.next()) n = q.value(0).toInt();
            db.close();
        }
    }
    QSqlDatabase::removeDatabase("count-probe");
    return n;
}

// ═══════════════════════════════════════════════════════════════════════
// Approved SQL writes in the AI panel. Before: approving one mutation could
// grant "all queries this turn" (later mutations ran with no card), and an
// approved statement skipped the classifier and ran with the DuckDB sandbox
// off, so COPY / ATTACH / stacked statements ran once approved. Now the
// in-app path applies classifyApprovedWrite exactly like MCP execute_sql.
// ═══════════════════════════════════════════════════════════════════════
static void testApprovedSqlStrict(const QString &scratch, const QString &sqlitePath,
                                  const QString &secretPath) {
    std::printf("\n=== approved SQL writes: one card per statement, write gate after approval ===\n");
    if (!QSqlDatabase::drivers().contains("QSQLITE")) {
        skip("approved SQL writes", "QSQLITE driver not available");
        return;
    }
    // (1) The second mutation in the same turn still raises its own card.
    {
        AIPanel panel;
        AIPanelTestAccess::setToolsActiveThisTurn(&panel, true);
        AIPanelTestAccess::callHandleToolCall(
            &panel, "w1", "query_sql", sqlArgs("g6", "INSERT INTO t VALUES (101)"));
        check("first mutation raises a card", AIPanelTestAccess::openApprovalCount(&panel) == 1);
        AIPanelTestAccess::approveLastOpen(&panel);
        check("approved first mutation ran (row 101 present)",
              sqliteCount(sqlitePath, "SELECT COUNT(*) FROM t WHERE id = 101") == 1);
        check("its result tells the model how many rows changed",
              AIPanelTestAccess::lastPendingContent(&panel).contains("\"rows_affected\":1"));
        AIPanelTestAccess::callHandleToolCall(
            &panel, "w2", "query_sql", sqlArgs("g6", "INSERT INTO t VALUES (102)"));
        check("second mutation in the same turn raises its own card",
              AIPanelTestAccess::openApprovalCount(&panel) == 1
              && AIPanelTestAccess::lastOpenIsSql(&panel));
        check("second mutation did not run before its own approval",
              sqliteCount(sqlitePath, "SELECT COUNT(*) FROM t WHERE id = 102") == 0);
        // A read in the same turn is still not gated.
        const int cards = AIPanelTestAccess::openApprovalCount(&panel);
        AIPanelTestAccess::callHandleToolCall(
            &panel, "w3", "query_sql", sqlArgs("g6", "SELECT COUNT(*) FROM t"));
        check("a read in the same turn opens no card",
              AIPanelTestAccess::openApprovalCount(&panel) == cards);
        // A non-mutating non-read (PRAGMA assignment) is refused by the read gate.
        AIPanelTestAccess::callHandleToolCall(
            &panel, "w4", "query_sql", sqlArgs("g6", "PRAGMA writable_schema=ON"));
        check("PRAGMA assignment still hits the read gate (non_select)",
              AIPanelTestAccess::lastPendingContent(&panel).contains("non_select"));
        check("the assistant's read-gate refusal points at the approval card",
              AIPanelTestAccess::lastPendingContent(&panel).contains("approves it on screen"));
        // The shared refusal text (SQL notebook, MCP) names no approval card:
        // those surfaces have none.
        DbConnections::Record rec;
        rec.driver = QStringLiteral("QSQLITE");
        rec.database = sqlitePath;
        const DbConnections::QueryResult qr = DbConnections::runQuery(
            rec, QStringLiteral("PRAGMA writable_schema=ON"), 10, /*allowMutation=*/false, nullptr);
        check("shared read-only refusal is neutral (no approval-card wording)",
              !qr.ok && qr.errorKind == QLatin1String("non_select")
                  && !qr.error.contains(QLatin1String("approve"))
                  && !qr.error.contains(QLatin1String("confirm:true")));
    }

    // (2) Statements no approval may run are refused at once, with no card.
    const QString attachTarget = scratch + "/attached-by-ai.db";
    const QString attachLit = QString(attachTarget).replace("'", "''");
    const QString copyTarget = QString(scratch + "/copied-by-ai.csv").replace("'", "''");
    const QStringList refusedSql = {
        QStringLiteral("COPY t TO '") + copyTarget + QStringLiteral("'"),
        QStringLiteral("ATTACH DATABASE '") + attachLit + QStringLiteral("' AS evil"),
        QStringLiteral("INSERT INTO t VALUES (201); DELETE FROM t"),
        QStringLiteral("SET search_path = evil"),
    };
    for (const QString &sql : refusedSql) {
        AIPanel panel;
        AIPanelTestAccess::setToolsActiveThisTurn(&panel, true);
        AIPanelTestAccess::callHandleToolCall(&panel, "r", "query_sql", sqlArgs("g6", sql));
        const QString label = QStringLiteral("panel refuses with no card: ") + sql.left(40);
        check(label.toUtf8().constData(),
              AIPanelTestAccess::openApprovalCount(&panel) == 0
              && AIPanelTestAccess::lastPendingContent(&panel).contains("\"refused\""));
    }

    // (3) Defense in depth: the executor refuses them even WITH the host
    //     approval flag (what resolveApproval sends after a click).
    for (const QString &sql : refusedSql) {
        QJsonObject a = sqlArgs("g6", sql);
        a["_notepatra_host_approved"] = true;
        const AiTools::ToolResult r = runTool("query_sql", a);
        const QString label = QStringLiteral("executor refuses after approval: ") + sql.left(40);
        check(label.toUtf8().constData(), r.isError && r.content.contains("refused"));
    }
    check("approved ATTACH created no file", !QFileInfo::exists(attachTarget));
    check("approved multi-statement ran neither half",
          sqliteCount(sqlitePath, "SELECT COUNT(*) FROM t WHERE id = 201") == 0
          && sqliteCount(sqlitePath, "SELECT COUNT(*) FROM t") > 0);
    {
        QJsonObject a = sqlArgs("g6", "INSERT INTO t VALUES (103)");
        a["_notepatra_host_approved"] = true;
        const AiTools::ToolResult r = runTool("query_sql", a);
        check("an ordinary approved INSERT still runs", !r.isError
              && sqliteCount(sqlitePath, "SELECT COUNT(*) FROM t WHERE id = 103") == 1);
    }
    // csv_query: the in-memory SQLite copy cannot ATTACH a file once approved.
    {
        const QString csv = scratch + "/approved.csv";
        { QFile f(csv); f.open(QIODevice::WriteOnly); f.write("k\n1\n"); }
        QJsonObject a;
        a["file_path"] = csv;
        a["sql"] = QStringLiteral("ATTACH DATABASE '") + attachLit + QStringLiteral("' AS evil");
        a["_notepatra_host_approved"] = true;
        const AiTools::ToolResult r = runTool("csv_query", a, scratch);
        check("approved csv_query ATTACH is refused", r.isError && r.content.contains("refused"));
        check("approved csv_query ATTACH created no file", !QFileInfo::exists(attachTarget));
    }

    // (3b) The approval gate reads the text as the engine that will run it:
    // the driver of the record the executor holds, or every engine's reading
    // when the connection is unknown. '--x' starts a comment for DuckDB but
    // not for MySQL, which then reads a second statement.
    {
        QJsonObject a;
        a["connection_name"] = QStringLiteral("no-such-connection");
        a["sql"] = QStringLiteral("UPDATE t SET a = 1 --x; DELETE FROM t");
        const QString unknown = AiTools::approvedSqlWriteRefusal(QStringLiteral("query_sql"), a);
        check(qPrintable(QStringLiteral("unknown connection: every engine's reading (%1)").arg(unknown)),
              unknown.contains(QStringLiteral("plain space follows it")));
        const QString duck = QStringLiteral("DUCKDB");
        check("the executor's record driver decides",
              AiTools::approvedSqlWriteRefusal(QStringLiteral("query_sql"), a, &duck).isEmpty());
        const QString my = QStringLiteral("QMYSQL");
        check("the executor's record driver decides (MySQL)",
              !AiTools::approvedSqlWriteRefusal(QStringLiteral("query_sql"), a, &my).isEmpty());
    }

    // (4) The filesystem sandbox stays on for an approved write.
    {
        DbConnections::Record r;
        check("aiSqlRecord finds the saved connection",
              AiTools::aiSqlRecord(QStringLiteral("g6"), /*approvedMutation=*/true, &r));
        check("sandbox flag stays set for an APPROVED mutation", r.sandboxFilesystem);
        DbConnections::Record ro;
        AiTools::aiSqlRecord(QStringLiteral("g6"), /*approvedMutation=*/false, &ro);
        check("sandbox flag set for an unapproved query", ro.sandboxFilesystem);
    }
#ifdef NOTEPATRA_HAVE_DUCKDB
    {
        // Engine level: the record an approved write runs against cannot read files.
        DbConnections::Record mem;
        AiTools::aiSqlRecord(QStringLiteral("duck_mem"), /*approvedMutation=*/true, &mem);
        DuckDb::Client cl;
        QString err, kind;
        const bool opened = DbConnections::openDuckDbForRecord(mem, /*allowMutation=*/true, cl,
                                                               &err, &kind);
        const QString lit = QString(secretPath).replace("'", "''");
        check("DuckDB: approved-write record opens", opened);
        check("DuckDB: approved-write engine refuses read_text",
              opened && !cl.exec("CREATE TABLE leak AS SELECT * FROM read_text('" + lit + "')", 0)
                             .errorMessage.isEmpty());
        QJsonObject a =
            sqlArgs("duck_mem", "CREATE TABLE leak AS SELECT * FROM read_text('" + lit + "')");
        a["_notepatra_host_approved"] = true;
        const AiTools::ToolResult r = runTool("query_sql", a);
        check("DuckDB: approved file-reading write is refused, nothing leaked",
              r.isError && !r.content.contains("TOPSECRET"));
    }
#else
    Q_UNUSED(secretPath);
    skip("DuckDB engine sandbox for approved writes", "Lite build (no DuckDB)");
#endif
}

static void testV0131SqlGaps(const QString &scratch) {
    std::printf("\n=== v0.1.131: AI SQL gate (G1 file reads, G2 T-SQL batches, G5, G6) ===\n");
    QDir().mkpath(scratch);
    const QString secretPath = scratch + "/secret.txt";
    const QString csvPath = scratch + "/leak.csv";
    const QString sqlitePath = scratch + "/g6.db";
    {
        QFile f(secretPath);
        f.open(QIODevice::WriteOnly);
        f.write("TOPSECRET-G1\n");
        QFile c(csvPath);
        c.open(QIODevice::WriteOnly);
        c.write("k\nTOPSECRET-CSV\n");
    }
    if (QSqlDatabase::drivers().contains("QSQLITE")) {
        QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", "g6-setup");
        db.setDatabaseName(sqlitePath);
        db.open();
        QSqlQuery q(db);
        q.exec("CREATE TABLE t (id INTEGER)");
        db.close();
    }
    QSqlDatabase::removeDatabase("g6-setup");

    QVector<DbConnections::Record> recs;
    DbConnections::Record mssql = rec("mssql", "QODBC", "master");
    mssql.host = QStringLiteral("127.0.0.1");
    mssql.port = 1;
    recs << mssql << rec("g6", "QSQLITE", sqlitePath);
#ifdef NOTEPATRA_HAVE_DUCKDB
    const QString duckFile = scratch + "/g1.duckdb";
    {
        DuckDb::Client c;
        c.open(duckFile);
        c.exec("CREATE TABLE t AS SELECT 7 AS n", 0);
    }
    recs << rec("duck_mem", "DUCKDB", ":memory:") << rec("duck_csv", "DUCKDB", csvPath)
         << rec("duck_file", "DUCKDB", duckFile)
         << rec("duck_https", "DUCKDB", "https://example.invalid/data/");
#endif
    check("isolated db-connections.json saved", saveConnections(recs));

    // G2 — a T-SQL batch with no ';' is a mutation on QODBC: it must open a card.
    {
        AIPanel panel;
        AIPanelTestAccess::callHandleToolCall(
            &panel, "b1", "query_sql", sqlArgs("mssql", "SELECT 1 DROP TABLE users"));
        // A batch can never be approved (approved-write gate, as MCP), so it is
        // refused at once instead of showing a card that could not run.
        check("G2: QODBC 'SELECT 1 DROP TABLE users' is refused with no card",
              AIPanelTestAccess::openApprovalCount(&panel) == 0
              && AIPanelTestAccess::lastPendingContent(&panel).contains("\"refused\""));
        const int cards = AIPanelTestAccess::openApprovalCount(&panel);
        AIPanelTestAccess::callHandleToolCall(
            &panel, "b2", "query_sql", sqlArgs("mssql", "SELECT update_time FROM t"));
        check("G2: a plain QODBC read opens no card",
              AIPanelTestAccess::openApprovalCount(&panel) == cards);
        const AiTools::ToolResult r =
            runTool("query_sql", sqlArgs("mssql", "SELECT 1 DROP TABLE users"));
        check("G2: executor rejects the unapproved batch as non_select",
              r.isError && r.content.contains("non_select"));
    }

    // G5 — csv_query uses the same read-only verdict as query_sql.
    {
        QJsonObject a;
        a["file_path"] = csvPath;
        a["sql"] = QStringLiteral("PRAGMA writable_schema=ON");
        const AiTools::ToolResult r = runTool("csv_query", a, scratch);
        check("G5: csv_query PRAGMA writable_schema=ON -> non_select",
              r.isError && r.content.contains("non_select"));
        a["sql"] = QStringLiteral("SELECT * FROM csv");
        const AiTools::ToolResult ok = runTool("csv_query", a, scratch);
        check("G5: csv_query plain SELECT still runs",
              !ok.isError && ok.content.contains("TOPSECRET-CSV"));
    }

    // Approved SQL writes: every statement its own card, the approved-write gate
    // applies after approval, and the filesystem sandbox stays on.
    testApprovedSqlStrict(scratch, sqlitePath, secretPath);

#ifdef NOTEPATRA_HAVE_DUCKDB
    // G1 — unapproved AI SQL on DuckDB cannot read files outside its connection.
    {
        const QString lit = QString(secretPath).replace("'", "''");
        const QString csvLit = QString(csvPath).replace("'", "''");
        const AiTools::ToolResult a = runTool(
            "query_sql", sqlArgs("duck_mem", "SELECT * FROM read_text('" + lit + "')"));
        check("G1: read_text(<file>) on :memory: is refused",
              a.isError && !a.content.contains("TOPSECRET"));
        check("G1: refusal tells the user to add the file as a connection",
              a.content.contains("add it as a connection"));
        const AiTools::ToolResult b = runTool(
            "query_sql", sqlArgs("duck_mem", "SELECT * FROM '" + csvLit + "'"));
        check("G1: replacement scan FROM '<file>.csv' is refused",
              b.isError && !b.content.contains("TOPSECRET"));
        check("G1: engine refusal also carries the connection hint",
              b.content.contains("add it as a connection"));
        const AiTools::ToolResult c = runTool(
            "query_sql", sqlArgs("duck_mem", "SELECT * FROM \"read_text\"('" + lit + "')"));
        check("G1: quoted \"read_text\"(<file>) is refused",
              c.isError && !c.content.contains("TOPSECRET"));
        const AiTools::ToolResult d =
            runTool("query_sql", sqlArgs("duck_mem", "SELECT 42 AS answer"));
        check("G1: a plain read on :memory: still works", !d.isError && d.content.contains("42"));
        const AiTools::ToolResult e =
            runTool("query_sql", sqlArgs("duck_csv", "SELECT * FROM data"));
        check("G1: a saved CSV connection still loads its own file",
              !e.isError && e.content.contains("TOPSECRET-CSV"));
        const AiTools::ToolResult f =
            runTool("query_sql", sqlArgs("duck_file", "SELECT n FROM t"));
        check("G1: a saved .duckdb file connection still reads", !f.isError && f.content.contains("7"));
        const AiTools::ToolResult g =
            runTool("query_sql", sqlArgs("duck_https", "SELECT 42 AS answer"));
        check("G1: a remote (https) connection still opens and reads", !g.isError);
        const AiTools::ToolResult h = runTool(
            "query_sql", sqlArgs("duck_https", "SELECT * FROM '" + csvLit + "'"));
        check("G1: a remote connection cannot read a local file",
              h.isError && !h.content.contains("TOPSECRET"));
        {
            // Review F1/F2: no outbound fetch from a quoted URL or a CR-hidden stacked COPY.
            QTcpServer sink;
            const bool listening = sink.listen(QHostAddress::LocalHost, 0);
            const QString url = QStringLiteral("http://127.0.0.1:%1/leak.csv").arg(sink.serverPort());
            const AiTools::ToolResult u =
                runTool("query_sql", sqlArgs("duck_https", "SELECT * FROM '" + url + "'"));
            const AiTools::ToolResult w = runTool("query_sql", sqlArgs("duck_https",
                "SELECT 1 -- x\r; COPY (SELECT 1) TO '" + url + "'"));
            check("review F2: quoted URL as a table is refused on a remote connection",
                  u.isError && u.content.contains("quoted string used as a table"));
            check("review F1: CR-hidden stacked COPY is refused", w.isError);
            check("review: the refused queries opened no connection to the sink",
                  listening && !sink.waitForNewConnection(500));
        }
        {
            DbConnections::Record https;
            DbConnections::findByName("duck_https", &https);
            https.sandboxFilesystem = true;
            DuckDb::Client cl;
            QString err, kind;
            const bool opened = DbConnections::openDuckDbForRecord(https, false, cl, &err, &kind);
            check("G1: sandboxed remote record opens", opened);
            check("G1: the remote lockdown cannot be undone at the engine",
                  opened && !cl.exec("SET disabled_filesystems=''", 0).errorMessage.isEmpty());
            check("G1: engine still refuses read_text after the undo attempt",
                  opened && !cl.exec("SELECT * FROM read_text('" + lit + "')", 0)
                                 .errorMessage.isEmpty());
        }
        // Desktop SQL console / notebook path (no sandbox) is unchanged.
        DbConnections::Record mem;
        DbConnections::findByName("duck_mem", &mem);
        const DbConnections::QueryResult qr = DbConnections::runQuery(
            mem, "SELECT * FROM read_text('" + lit + "')", 10, false);
        bool leaked = false;
        for (const QVector<QString> &row : qr.rows)
            for (const QString &cell : row) leaked = leaked || cell.contains("TOPSECRET");
        check("G1: desktop runQuery (no sandbox) still reads files", qr.ok && leaked);
    }
#endif
}

int main(int argc, char *argv[]) {
    // Unbuffered stdout so a crash mid-section still shows progress under ctest.
    setvbuf(stdout, nullptr, _IONBF, 0);

    // Offscreen platform BEFORE QApplication so AIPanel's widget tree lives on
    // an offscreen surface. Never call app.exec().
    qputenv("QT_QPA_PLATFORM", "offscreen");
    // Isolate the config dir (db-connections.json) from the user's real one.
    QTemporaryDir isoHome;
    qputenv("HOME", isoHome.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", (isoHome.path() + "/.config").toUtf8());
    qputenv("APPDATA", (isoHome.path() + "/AppData").toUtf8());
    QApplication app(argc, argv);

    // Force Chat as the default mode regardless of the user's on-disk config
    // (mirrors test_ai_chat_history) so the panel constructs deterministically.
    Config::instance().aiDataMode = false;

    std::printf("=== AI write/SQL gate + atomic-write + rollback + truncation ===\n");

    testSqlClassifier();
    testMutatingSqlGated();
    testReadNotGated();
    testApproveAllKindScoped();
    testSegmentSwitchDiscardsApproval();
    testWarningSurfaced();
    testAtomicWrite();
    testByteExactRollback();
    testTruncationReasonMap();
    testV0131SqlGaps(isoHome.path() + "/scratch");

    std::printf("\n=== Summary: %d passed, %d failed, %d skipped ===\n",
                g_pass, g_fail, g_skip);
    return g_fail == 0 ? 0 : 1;
}
