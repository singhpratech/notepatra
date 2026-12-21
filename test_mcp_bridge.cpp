// SPDX-License-Identifier: GPL-3.0-or-later
//
// MCP bridge protocol test. Offscreen-safe, Windows-safe (no POSIX
// headers), no QMessageBox paths. Drives a real QLocalServer round-trip
// against a fake editor host. Widget-hosting (QTEST_MAIN, not guiless):
// the write tier's human-approval card is a real QFrame this test finds
// and clicks programmatically.
//
// Server and client live in the SAME event loop, so every wait is a
// QTest::qWait pump loop with a hard timeout — never a blocking
// waitFor* on the client (that would starve the server side).

#include <QtTest>
#include <QApplication>
#include <QSqlDatabase>
#include <cstdio>
#include <cstdlib>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QFrame>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QPlainTextEdit>
#include <QLocalSocket>
#include <QPushButton>
#include <QRegularExpression>
#include <QScopeGuard>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QTemporaryDir>
#include <QWidget>

#include "dbconnections.h"
#include "mcp_bridge.h"
#include "save_report.h"

namespace {
constexpr int kWaitMs = 10000;

// Approval-card wording is UI text (the card is in the window; nothing on it
// goes over the socket). Under a UI language (scripts/i18n-suite.sh) it is
// translated, so the English wording checks run only while the card heading
// is English; everything the test checks on the wire still runs.
bool cardWordingIsEnglish() {
    static const char kHeading[] = "AI tool (MCP) requests: %1";
    return QCoreApplication::translate("McpBridge", kHeading) == QLatin1String(kHeading);
}
#define VERIFY_CARD_WORDING(cond) \
    do { if (cardWordingIsEnglish()) QVERIFY(cond); } while (0)
#define VERIFY_CARD_WORDING2(cond, msg) \
    do { if (cardWordingIsEnglish()) QVERIFY2(cond, msg); } while (0)

struct FakeTab {
    QString title;
    QString path;
    QString text;
    bool modified = false;
    QString language = QStringLiteral("Plain Text");
    bool isDiagram = false;   // v0.1.119 — .npd diagram tab
    bool editable = true;     // v0.1.121 — false for Welcome/diagram/… tabs
    // v0.1.126 (NP-13) — stable identity, 0 until first observed. Lives in the
    // struct so it MOVES WITH THE TAB when an earlier tab is removed, which is
    // the whole property under test: the index shifts, the id does not.
    qint64 id = 0;
};

// Crash-proof progress tracker. ctest DISCARDS a crashed test's captured stdout
// on Windows, so section progress is appended to the file named by
// NP_MCP_PROGRESS with an fopen/fprintf/fflush/fclose per line — it survives an
// access violation. No-op when the env var is unset (i.e. everywhere but CI).
void npWriteProgress(const char *phase, const char *detail) {
    const QByteArray pf = qgetenv("NP_MCP_PROGRESS");
    if (pf.isEmpty()) return;
    if (FILE *f = fopen(pf.constData(), "a")) {
        fprintf(f, "%s %s\n", phase, detail ? detail : "(none)");
        fflush(f);
        fclose(f);
    }
}
} // namespace

class TestMcpBridge : public QObject {
    Q_OBJECT

private:
    QVector<FakeTab> m_fakeTabs;
    // v0.1.126 (NP-13) — monotonic source for FakeTab::id. Never reused, so a
    // reopened file is a genuinely different tab.
    qint64 m_nextFakeTabId = 0;
    QString m_selection;
    int m_currentIndex = 0;
    QString m_root;
    McpBridge *m_bridge = nullptr;
    QString m_name;
    int m_seq = 0;
    // v0.1.118 expansive-wave fake state.
    int m_cursorLine = 1;
    int m_cursorCol = 1;
    QStringList m_recent;
    QString m_notesRoot;
    int m_compareCount = 0;
    int m_lastGotoLine = -1;
    // v0.1.118 write-tier fake state.
    QWidget *m_hostWindow = nullptr;
    QVector<int> m_savedTabs;
    QString m_savedAsPath;          // v0.1.121 — last save_tab "Save As" path
    // v0.1.119 depth-wave fake state.
    QJsonArray m_reminders;         // raw reminders the host would return
    bool m_gitFail = false;         // runGit returns an error
    QString m_saveRefusal;          // non-empty: saves fail with this encoding refusal
    bool m_gitHuge = false;         // runGit returns > 256 KB
    QString m_openedNote;           // last open_note target
    bool m_noterOpened = false;     // open_noter fired
    QString m_lastCreatedTitle;
    QString m_lastCreatedBody;
    QString m_lastCreatedPath;
    QString m_appendedTo;
    QString m_appendedText;
    QString m_reminderFile;
    QDateTime m_reminderDue;
    QString m_exportedPath;
    QString m_exportedFormat;
    int m_sqlRows = 3;              // rows the fake runSql returns for a SELECT
    int m_sqlCellLen = 0;          // when >0, the "name" cell is this many chars
    // ── Phase 2 fake state ──
    QJsonArray m_connections;       // sanitized saved-connection list
    QHash<QString, DbConnections::Record> m_namedRecords; // real records for run_query/list_tables
    bool m_dataAnalystOpened = false;
    bool m_hostHasWebEngine = false; // gated is the default posture
    QJsonObject m_renderedSpec;
    QString m_renderedTitle;
    QString m_exportedChartPath;
    QString m_exportedChartFormat;
    int m_exportedChartScale = 0;
    // ── v0.1.133 fake state ──
    QStringList m_tabActions;
    QJsonObject m_lastActionArgs;
    QString m_lastEditOp;
    QJsonObject m_lastEditArgs;
    int m_edits = 0;
    QString m_lastAppOp;
    QString m_lastComputeOp;
    QJsonObject m_lastComputeArgs;

    McpEditorHost makeHost() {
        McpEditorHost h;
        h.tabCount = [this] { return m_fakeTabs.size(); };
        h.tabTitle = [this](int i) { return m_fakeTabs.value(i).title; };
        h.tabPath = [this](int i) { return m_fakeTabs.value(i).path; };
        h.tabModified = [this](int i) { return m_fakeTabs.value(i).modified; };
        h.tabText = [this](int i) { return m_fakeTabs.value(i).text; };
        // v0.1.121 (issue #1): a tab is editable unless the fixture says
        // otherwise. value(i) default-constructs (editable=true) for an
        // out-of-range index, matching the real host's nullptr→false only for
        // in-range non-editor tabs.
        h.tabEditable = [this](int i) {
            return i >= 0 && i < m_fakeTabs.size() ? m_fakeTabs[i].editable
                                                   : true;
        };
        // v0.1.126 (NP-13). Lazy stamp-on-first-ask, mirroring the real host's
        // QWidget property so the fake cannot pass a test the app would fail.
        h.tabId = [this](int i) -> qint64 {
            if (i < 0 || i >= m_fakeTabs.size()) return -1;
            if (m_fakeTabs[i].id == 0) m_fakeTabs[i].id = ++m_nextFakeTabId;
            return m_fakeTabs[i].id;
        };
        h.openFile = [this](const QString &p) -> int {
            QFile f(p);
            if (!f.open(QIODevice::ReadOnly)) return -1;
            m_fakeTabs.append({QFileInfo(p).fileName(),
                               QFileInfo(p).absoluteFilePath(),
                               QString::fromUtf8(f.readAll()), false});
            return m_fakeTabs.size() - 1;
        };
        h.selection = [this](int *tabIndex) {
            if (tabIndex) *tabIndex = m_currentIndex;
            return m_selection;
        };
        h.workspaceRoot = [this] { return m_root; };
        // ── v0.1.118 expansive wave ──
        h.currentTabIndex = [this] { return m_currentIndex; };
        h.tabLanguage = [this](int i) { return m_fakeTabs.value(i).language; };
        h.tabEncoding = [this](int i) {
            return i >= 0 && i < m_fakeTabs.size() ? QStringLiteral("UTF-8")
                                                   : QString();
        };
        h.cursorPosition = [this](int *l, int *c) {
            if (l) *l = m_cursorLine;
            if (c) *c = m_cursorCol;
        };
        h.recentFiles = [this] { return m_recent; };
        h.newTab = [this](const QString &text) {
            m_fakeTabs.append({QStringLiteral("new %1")
                                   .arg(m_fakeTabs.size() + 1),
                               QString(), text, !text.isEmpty()});
            m_currentIndex = m_fakeTabs.size() - 1;
            return m_currentIndex;
        };
        // Models the REAL Editor::gotoLine contract: clamp to the buffer and
        // return the line actually landed on (-1 = could not target the tab).
        //
        // This stub used to return bool. Under the int-returning host hook that
        // still COMPILES — true converts to 1 — so it would have reported
        // "landed on line 1" for every successful jump and quietly asserted
        // nothing about clamping. A stub that lies is worse than no stub.
        h.gotoLine = [this](int idx, int line) -> int {
            if (idx < 0 || idx >= m_fakeTabs.size() || line < 1) return -1;
            const int total =
                qMax(1, m_fakeTabs[idx].text.count(QLatin1Char('\n')) + 1);
            const int landed = qBound(1, line, total);
            m_currentIndex = idx;
            m_lastGotoLine = landed;
            return landed;
        };
        // v0.1.121 (issue #5): flatten the 1-based range to char offsets, set
        // m_selection to the spanned text so a following replace_selection
        // works, and focus the tab.
        h.selectRange = [this](int idx, int sl, int sc, int el, int ec) {
            if (idx < 0 || idx >= m_fakeTabs.size()) return false;
            const QString &buf = m_fakeTabs[idx].text;
            auto offsetOf = [&buf](int line, int col) -> int {
                int cur = 1, off = 0;
                while (cur < line) {
                    const int nl = buf.indexOf(QLatin1Char('\n'), off);
                    if (nl < 0) return -1; // line out of range
                    off = nl + 1;
                    ++cur;
                }
                int lineEnd = buf.indexOf(QLatin1Char('\n'), off);
                if (lineEnd < 0) lineEnd = buf.size();
                return qMin(off + (col - 1), lineEnd);
            };
            const int a = offsetOf(sl, sc);
            const int b = offsetOf(el, ec);
            if (a < 0 || b < 0 || b < a) return false;
            m_currentIndex = idx;
            m_selection = buf.mid(a, b - a);
            return true;
        };
        h.setLanguage = [this](int idx, const QString &lang) {
            static const QStringList known = {
                QStringLiteral("Plain Text"), QStringLiteral("Python"),
                QStringLiteral("JSON"), QStringLiteral("C++"),
                QStringLiteral("SQL")};
            if (idx < 0 || idx >= m_fakeTabs.size() || !known.contains(lang))
                return false;
            m_fakeTabs[idx].language = lang;
            return true;
        };
        h.compareTabs = [this](int a, int b) {
            if (a < 0 || b < 0 || a >= m_fakeTabs.size() ||
                b >= m_fakeTabs.size() || a == b)
                return false;
            ++m_compareCount;
            return true;
        };
        h.formatText = [](const QString &kind, const QString &text,
                          QString *err) -> QString {
            if (kind == QLatin1String("json")) {
                // v0.1.126 (NP-09): the fake used to accept anything starting
                // with '{' and reject everything else — wrong in BOTH
                // directions (it passed `{oops`, it failed `[1,2]`). The real
                // host validates strictly before formatting; a fake looser
                // than the thing it stands in for can only certify bugs.
                QJsonParseError pe{};
                QJsonDocument::fromJson(text.toUtf8(), &pe);
                if (pe.error != QJsonParseError::NoError) {
                    if (err)
                        *err = QStringLiteral("invalid JSON: %1 at offset %2")
                                   .arg(pe.errorString())
                                   .arg(pe.offset);
                    return QString();
                }
                return QStringLiteral("FMT-JSON:") + text;
            }
            return kind.toUpper() + QLatin1Char(':') + text;
        };
        h.notesRoot = [this] { return m_notesRoot; };
        // ── Phase 0A ──
        h.knownLanguages = [] {
            return QStringList{QStringLiteral("Plain Text"),
                               QStringLiteral("Python"), QStringLiteral("JSON"),
                               QStringLiteral("C++"), QStringLiteral("SQL")};
        };
        h.resolveLanguage = [](const QString &in) -> QString {
            static const QStringList known = {
                QStringLiteral("Plain Text"), QStringLiteral("Python"),
                QStringLiteral("JSON"), QStringLiteral("C++"),
                QStringLiteral("SQL")};
            for (const QString &k : known)
                if (k.compare(in, Qt::CaseInsensitive) == 0) return k;
            if (in.compare(QStringLiteral("py"), Qt::CaseInsensitive) == 0)
                return QStringLiteral("Python");
            return QString();
        };
        // ── v0.1.118 write tier ──
        h.approvalParent = [this]() -> QWidget * { return m_hostWindow; };
        h.hasSelection = [this](int) { return !m_selection.isEmpty(); };
        h.insertText = [this](int idx, int line, int col,
                              const QString &text) {
            if (idx < 0 || idx >= m_fakeTabs.size()) return false;
            QString &buf = m_fakeTabs[idx].text;
            int pos = buf.size(); // fake cursor: end of buffer
            if (line >= 1) {
                int cur = 1, off = 0;
                while (cur < line) {
                    const int nl = buf.indexOf(QLatin1Char('\n'), off);
                    if (nl < 0) return false; // line out of range
                    off = nl + 1;
                    ++cur;
                }
                int lineEnd = buf.indexOf(QLatin1Char('\n'), off);
                if (lineEnd < 0) lineEnd = buf.size();
                pos = qMin(off + (col - 1), lineEnd);
            }
            buf.insert(pos, text);
            m_fakeTabs[idx].modified = true;
            return true;
        };
        h.replaceSelection = [this](int idx, const QString &text) {
            if (idx < 0 || idx >= m_fakeTabs.size() || m_selection.isEmpty())
                return false;
            QString &buf = m_fakeTabs[idx].text;
            const int at = buf.indexOf(m_selection);
            if (at < 0) return false;
            buf.replace(at, m_selection.size(), text);
            m_selection.clear();
            return true;
        };
        h.applyEdit = [this](int idx, const QString &find,
                             const QString &repl, bool all) {
            if (idx < 0 || idx >= m_fakeTabs.size()) return -1;
            QString &buf = m_fakeTabs[idx].text;
            int count = 0, from = 0;
            while (true) {
                const int at = buf.indexOf(find, from);
                if (at < 0) break;
                buf.replace(at, find.size(), repl);
                ++count;
                from = at + repl.size();
                if (!all) break;
            }
            return count;
        };
        h.saveTab = [this](int idx) {
            if (idx < 0 || idx >= m_fakeTabs.size() ||
                m_fakeTabs[idx].path.isEmpty() || !m_saveRefusal.isEmpty())
                return false;
            m_savedTabs.append(idx);
            m_fakeTabs[idx].modified = false;
            return true;
        };
        // v0.1.121 (issue #4): "Save As" — adopt the new path (the bridge has
        // already validated it) and clear modified.
        h.saveError = [this](int) { return m_saveRefusal; };
        h.saveTabAs = [this](int idx, const QString &path) {
            if (idx < 0 || idx >= m_fakeTabs.size() || !m_saveRefusal.isEmpty()) return false;
            m_fakeTabs[idx].path = path;
            m_fakeTabs[idx].modified = false;
            m_savedAsPath = path;
            m_savedTabs.append(idx);
            return true;
        };
        // ── v0.1.119 depth wave ──
        h.reminders = [this] { return m_reminders; };
        h.runGit = [this](const QString &sub, const QJsonObject &args,
                          QString *err) -> QString {
            if (m_gitFail) {
                if (err) *err = QStringLiteral("not_a_repo: not a git checkout");
                return QString();
            }
            if (m_gitHuge)
                return QString(300 * 1024, QLatin1Char('x'));
            // Echo the fixed subcommand + the args the bridge forwarded so a
            // test can prove path/limit/ref reach the git layer verbatim.
            return QStringLiteral("git-%1|path=%2|limit=%3|ref=%4")
                .arg(sub,
                     args.value(QLatin1String("path")).toString(),
                     QString::number(
                         args.value(QLatin1String("limit")).toInt(-1)),
                     args.value(QLatin1String("ref")).toString());
        };
        h.diagramSource = [this](int i, QString *out) -> bool {
            if (i < 0 || i >= m_fakeTabs.size() || !m_fakeTabs[i].isDiagram)
                return false;
            if (out) *out = m_fakeTabs[i].text;
            return true;
        };
        h.runSql = [this](const QString &sql, const QString &csvPath,
                          QString *err) -> QJsonObject {
            // Faithful-enough stand-in for DbConnections::classifySql: reject
            // any statement carrying a DML/DDL verb (this is what catches
            // UPDATE / DELETE and the WITH ... DELETE trap), accept the rest.
            static const QRegularExpression dml(
                QStringLiteral("\\b(insert|update|delete|drop|create|alter|"
                               "replace|truncate|attach|copy)\\b"),
                QRegularExpression::CaseInsensitiveOption);
            if (dml.match(sql).hasMatch()) {
                if (err)
                    *err = QStringLiteral(
                        "query rejected: statement is not read-only");
                return QJsonObject();
            }
            QJsonArray cols;
            cols.append(QStringLiteral("id"));
            cols.append(QStringLiteral("name"));
            QJsonArray rows;
            for (int i = 0; i < m_sqlRows; ++i) {
                QJsonArray r;
                r.append(QString::number(i));
                r.append(m_sqlCellLen > 0
                             ? QString(m_sqlCellLen, QLatin1Char('X'))
                             : QStringLiteral("row%1").arg(i));
                rows.append(r);
            }
            QJsonObject out;
            out[QStringLiteral("columns")] = cols;
            out[QStringLiteral("rows")] = rows;
            out[QStringLiteral("truncated")] = false;
            out[QStringLiteral("engine")] =
                csvPath.isEmpty() ? QStringLiteral("sqlite")
                                  : QStringLiteral("duckdb");
            return out;
        };
        h.openNote = [this](const QString &absFile, QString *) -> QString {
            m_openedNote = absFile;
            return QFileInfo(absFile).completeBaseName();
        };
        h.createNote = [this](const QString &title, const QString &body,
                              QString *) -> QString {
            m_lastCreatedTitle = title;
            m_lastCreatedBody = body;
            m_lastCreatedPath = m_notesRoot +
                QStringLiteral("/Inbox/created-%1.html").arg(title);
            return m_lastCreatedPath;
        };
        h.appendNote = [this](const QString &absFile, const QString &text,
                              QString *) -> bool {
            m_appendedTo = absFile;
            m_appendedText = text;
            return true;
        };
        h.setReminder = [this](const QString &absFile, const QDateTime &due,
                               QString *) -> bool {
            m_reminderFile = absFile;
            m_reminderDue = due;
            return true;
        };
        h.exportDiagram = [this](int, const QString &path,
                                 const QString &format, QString *) -> bool {
            m_exportedPath = path;
            m_exportedFormat = format;
            return true;
        };
        // ── Phase 1 ──
        h.createDiagram = [this](const QString &src, const QString &title) {
            m_fakeTabs.append({title.isEmpty() ? QStringLiteral("Diagram")
                                               : title,
                               QString(), src, false,
                               QStringLiteral("Plain Text"), true});
            m_currentIndex = m_fakeTabs.size() - 1;
            return m_currentIndex;
        };
        h.setDiagramSource = [this](int i, const QString &src) {
            if (i < 0 || i >= m_fakeTabs.size() || !m_fakeTabs[i].isDiagram)
                return false;
            m_fakeTabs[i].text = src;
            return true;
        };
        h.openNoter = [this]() {
            m_noterOpened = true;
            return true;
        };
        // ── Phase 2 ──
        h.listConnections = [this] { return m_connections; };
        h.classifySqlReadOnly = [](const QString &, const QString &sql, QString *reason) {
            const auto v = DbConnections::classifySql(sql, /*restrict=*/true);
            if (v.singleStatement && v.readOnly) return true;
            if (reason) *reason = v.reason;
            return false;
        };
        h.runNamedQuery = [this](const QString &name, const QString &sql,
                                 int maxRows, QString *err) -> QJsonObject {
            const auto v = DbConnections::classifySql(sql, /*restrict=*/true);
            if (!(v.singleStatement && v.readOnly)) {
                if (err)
                    *err = v.reason.isEmpty()
                               ? QStringLiteral("query is not read-only (SELECT only)")
                               : QStringLiteral("query rejected: %1").arg(v.reason);
                return QJsonObject();
            }
            if (!m_namedRecords.contains(name)) {
                if (err) *err = QStringLiteral("no connection named: %1").arg(name);
                return QJsonObject();
            }
            const DbConnections::Record rec = m_namedRecords.value(name);
            const DbConnections::QueryResult qr =
                DbConnections::runQuery(rec, sql, maxRows, false, nullptr);
            if (!qr.ok) {
                if (err)
                    *err = qr.error.isEmpty() ? QStringLiteral("query failed")
                                              : qr.error;
                return QJsonObject();
            }
            QJsonArray cols;
            for (const QString &c : qr.columns) cols.append(c);
            QJsonArray rows;
            for (const QVector<QString> &row : qr.rows) {
                QJsonArray jr;
                for (const QString &cell : row) jr.append(cell);
                rows.append(jr);
            }
            QJsonObject out;
            out[QStringLiteral("columns")] = cols;
            out[QStringLiteral("rows")] = rows;
            out[QStringLiteral("truncated")] = qr.truncated;
            out[QStringLiteral("engine")] =
                rec.driver == QLatin1String("QSQLITE") ? QStringLiteral("sqlite")
                                                       : QStringLiteral("odbc");
            return out;
        };
        h.listTables = [this](const QString &name, QString *err) -> QJsonArray {
            if (!m_namedRecords.contains(name)) {
                if (err) *err = QStringLiteral("no connection named: %1").arg(name);
                return QJsonArray();
            }
            bool ok = true;
            const QStringList tables =
                DbConnections::listTables(m_namedRecords.value(name), &ok);
            if (!ok) {
                if (err) *err = QStringLiteral("could not connect to: %1").arg(name);
                return QJsonArray();
            }
            QJsonArray out;
            for (const QString &t : tables) out.append(t);
            return out;
        };
        h.openDataAnalyst = [this] {
            m_dataAnalystOpened = true;
            return true;
        };
        // Charts fields are set ONLY when the fake reports WebEngine — the
        // unset-field path IS the friendly gate the bridge answers pre-card.
        if (m_hostHasWebEngine) {
            h.renderChart = [this](const QJsonObject &spec, const QString &title,
                                   QString *) -> QJsonObject {
                m_renderedSpec = spec;
                m_renderedTitle = title;
                return QJsonObject{{QStringLiteral("chart_id"),
                                    QStringLiteral("test-chart-1")},
                                   {QStringLiteral("rendered"), true}};
            };
            h.exportChart = [this](const QJsonObject &, const QString &path,
                                   const QString &format, int scale,
                                   QString *err) -> bool {
                m_exportedChartPath = path;
                m_exportedChartFormat = format;
                m_exportedChartScale = scale;
                QFile f(path);
                if (!f.open(QIODevice::WriteOnly)) {
                    if (err) *err = QStringLiteral("could not write");
                    return false;
                }
                f.write("FAKECHART");
                f.close();
                return true;
            };
        }
        // ── v0.1.133 fakes: record what the bridge asked for; edits change
        //    the fake buffer so tests can see that a Deny changed nothing. ──
        h.tabState = [this](int i) {
            QJsonObject o;
            o[QStringLiteral("eol")] = QStringLiteral("Unix (LF)");
            o[QStringLiteral("line_count")] = m_fakeTabs.value(i).text.count('\n') + 1;
            o[QStringLiteral("length")] = m_fakeTabs.value(i).text.size();
            o[QStringLiteral("read_only")] = false;
            o[QStringLiteral("word_wrap")] = false;
            o[QStringLiteral("selection")] = QJsonValue();
            return o;
        };
        h.diagramExportFormats = [] {
            return QStringList{QStringLiteral("png"), QStringLiteral("jpeg"),
                               QStringLiteral("pdf")};
        };
        h.tabAction = [this](int i, const QString &op, const QJsonObject &a,
                             QString *err) -> QJsonObject {
            m_tabActions << op;
            m_lastActionArgs = a;
            if (op == QLatin1String("close_tab")) {
                m_fakeTabs.removeAt(i);
                return QJsonObject();
            }
            if (op == QLatin1String("set_title")) {
                m_fakeTabs[i].title = a.value(QLatin1String("title")).toString();
                return QJsonObject();
            }
            if (op == QLatin1String("activate_tab")) m_currentIndex = i;
            Q_UNUSED(err);
            QJsonObject r;
            r[QStringLiteral("did")] = op;
            return r;
        };
        h.editTab = [this](int i, const QString &op, const QJsonObject &a,
                           QString *err) -> QJsonObject {
            QJsonObject r;
            if (op == QLatin1String("apply_edit")) {
                // Literal stand-in honouring match_case / whole_word.
                const QString find = a.value(QLatin1String("find")).toString();
                const Qt::CaseSensitivity cs =
                    a.value(QLatin1String("match_case")).toBool(true)
                        ? Qt::CaseSensitive : Qt::CaseInsensitive;
                QString &buf = m_fakeTabs[i].text;
                const int count = buf.count(find, cs);
                r[QStringLiteral("count")] = count;
                if (a.value(QLatin1String("dry_run")).toBool()) return r;
                if (count == 0) {
                    *err = QStringLiteral("no match");
                    return r;
                }
                buf.replace(find, a.value(QLatin1String("replace")).toString(), cs);
                m_fakeTabs[i].modified = true;
                ++m_edits;
                return r;
            }
            m_lastEditOp = op;
            m_lastEditArgs = a;
            ++m_edits;
            if (op == QLatin1String("close_tab")) {
                m_fakeTabs.removeAt(i);
                return r;
            }
            if (op == QLatin1String("transform_lines") &&
                a.value(QLatin1String("op")).toString() == QLatin1String("sort_asc")) {
                QStringList lines = m_fakeTabs[i].text.split('\n');
                const bool nl = m_fakeTabs[i].text.endsWith('\n');
                if (nl) lines.removeLast();
                lines.sort();
                m_fakeTabs[i].text = lines.join('\n') + (nl ? QStringLiteral("\n") : QString());
            }
            m_fakeTabs[i].modified = op != QLatin1String("reload_tab");
            r[QStringLiteral("changed")] = true;
            return r;
        };
        h.appAction = [this](const QString &op, const QJsonObject &a,
                             QString *) -> QJsonObject {
            m_lastAppOp = op;
            return a;
        };
        h.computeText = [this](const QString &op, const QJsonObject &a,
                               QString *err) -> QJsonObject {
            m_lastComputeOp = op;
            m_lastComputeArgs = a;
            QJsonObject r;
            const QString t = a.value(QLatin1String("text")).toString();
            if (op == QLatin1String("hash_text"))
                r[QStringLiteral("hash")] = QStringLiteral("H(%1)").arg(t);
            else if (op == QLatin1String("diff_text"))
                r[QStringLiteral("identical")] =
                    a.value(QLatin1String("left")) == a.value(QLatin1String("right"));
            else if (op == QLatin1String("diagram_template"))
                r[QStringLiteral("source")] = QStringLiteral("diagram er\n");
            else if (op == QLatin1String("markdown_convert") && t.isEmpty())
                *err = QStringLiteral("nothing to convert");
            else
                r[QStringLiteral("text")] = op + QLatin1Char(':') + t;
            return r;
        };
        return h;
    }

    // Register a real QSQLITE connection record backed by a temp sqlite file
    // with a table `t(id INTEGER, name TEXT)` pre-filled with `rows` rows.
    QString makeSqliteFixture(QTemporaryDir &dir, const QString &connName,
                              int rows) {
        const QString dbPath = dir.path() + QStringLiteral("/") + connName +
                               QStringLiteral(".db");
        {
            QSqlDatabase db =
                QSqlDatabase::addDatabase(QStringLiteral("QSQLITE"),
                                          QStringLiteral("fixture-") + connName);
            db.setDatabaseName(dbPath);
            if (db.open()) {
                QSqlQuery q(db);
                q.exec(QStringLiteral("CREATE TABLE t(id INTEGER, name TEXT)"));
                for (int i = 0; i < rows; ++i)
                    q.exec(QStringLiteral("INSERT INTO t VALUES(%1, 'name%1')")
                               .arg(i));
                db.close();
            }
        }
        QSqlDatabase::removeDatabase(QStringLiteral("fixture-") + connName);
        DbConnections::Record rec;
        rec.name = connName;
        rec.driver = QStringLiteral("QSQLITE");
        rec.database = dbPath;
        m_namedRecords.insert(connName, rec);
        return dbPath;
    }

    // Rebuild the bridge with a host that reports WebEngine (charts enabled).
    void useWebEngineHost() {
        delete m_bridge;
        m_hostHasWebEngine = true;
        m_bridge = new McpBridge(makeHost(), this, m_name);
        QVERIFY(m_bridge->isListening());
    }

    // Write a minimal Noter-convention note (notepatra-title meta wins the
    // title resolution). Returns the absolute path.
    QString writeNote(const QString &absPath, const QString &title,
                      const QString &bodyText) {
        QDir().mkpath(QFileInfo(absPath).absolutePath());
        QFile f(absPath);
        if (!f.open(QIODevice::WriteOnly)) return QString();
        const QString html =
            QStringLiteral("<html><head><meta name=\"notepatra-title\" "
                           "content=\"%1\"></head><body><h1>%1</h1>"
                           "<p>%2</p></body></html>")
                .arg(title, bodyText);
        f.write(html.toUtf8());
        f.close();
        return QFileInfo(absPath).absoluteFilePath();
    }

    bool connectClient(QLocalSocket &s) {
        s.connectToServer(m_name);
        QElapsedTimer t;
        t.start();
        while (s.state() != QLocalSocket::ConnectedState &&
               t.elapsed() < kWaitMs)
            QTest::qWait(10);
        return s.state() == QLocalSocket::ConnectedState;
    }

    QByteArray readLine(QLocalSocket &s, int timeoutMs = kWaitMs) {
        QElapsedTimer t;
        t.start();
        while (!s.canReadLine() && t.elapsed() < timeoutMs)
            QTest::qWait(10);
        return s.canReadLine() ? s.readLine().trimmed() : QByteArray();
    }

    QJsonObject readObj(QLocalSocket &s, int timeoutMs = kWaitMs) {
        const QByteArray line = readLine(s, timeoutMs);
        return QJsonDocument::fromJson(line).object();
    }

    // Reads and validates the greeting line. Returns it for extra checks.
    QJsonObject readGreeting(QLocalSocket &s) { return readObj(s); }

    void sendLine(QLocalSocket &s, const QByteArray &line) {
        s.write(line + '\n');
        s.flush();
    }

    QJsonObject call(QLocalSocket &s, int id, const QString &verb,
                     const QJsonObject &args = QJsonObject()) {
        QJsonObject req;
        req[QStringLiteral("id")] = id;
        req[QStringLiteral("verb")] = verb;
        req[QStringLiteral("args")] = args;
        sendLine(s, QJsonDocument(req).toJson(QJsonDocument::Compact));
        return readObj(s);
    }

    // ── v0.1.118 write-tier helpers ──

    // Fire-and-forget request: write verbs don't answer until the human
    // decides, so the caller reads the response separately.
    void sendRequest(QLocalSocket &s, int id, const QString &verb,
                     const QJsonObject &args = QJsonObject()) {
        QJsonObject req;
        req[QStringLiteral("id")] = id;
        req[QStringLiteral("verb")] = verb;
        req[QStringLiteral("args")] = args;
        sendLine(s, QJsonDocument(req).toJson(QJsonDocument::Compact));
    }

    // Returns the LIVE card — the visible one — never a stale predecessor.
    //
    // Why visibility matters: a dismissed card is hidden and then deleteLater()'d,
    // so between those two events the object is still a child of the host window.
    // A plain findChild<QFrame*>("mcpApprovalCard") returns the FIRST match, which
    // in that window is the DEAD card. Clicking its buttons resolves nothing, the
    // new request is never approved, and the test sees ok=false or an empty error.
    // On Linux the pending deleteLater drains inside waitForCardGone()'s qWait, so
    // the stale card is gone by the next call and the bug is invisible; on
    // offscreen-Windows it survives, which is why three write-verb tests failed
    // there and only there. Filtering on isVisible() makes the helper correct on
    // both instead of accidentally correct on one.
    QFrame *findCard() const {
        if (!m_hostWindow) return nullptr;
        const auto cards = m_hostWindow->findChildren<QFrame *>(
            QStringLiteral("mcpApprovalCard"));
        for (QFrame *c : cards)
            if (c->isVisible()) return c;
        return nullptr;
    }

    QFrame *waitForCard(int timeoutMs = kWaitMs) {
        QElapsedTimer t;
        t.start();
        while (t.elapsed() < timeoutMs) {
            if (QFrame *c = findCard()) return c;
            QTest::qWait(10);
        }
        return nullptr;
    }

    // Waits for a card whose description label contains `needle` — needed
    // when one card replaces another and a plain findChild could still see
    // the deleteLater'd predecessor. The needle is English card wording, so
    // under a UI language (scripts/i18n-suite.sh) any visible card other
    // than `previous` (the card just resolved) is taken instead.
    QFrame *waitForCardContaining(const QString &needle,
                                  QFrame *previous = nullptr,
                                  int timeoutMs = kWaitMs) {
        QElapsedTimer t;
        t.start();
        while (t.elapsed() < timeoutMs) {
            const auto cards = m_hostWindow->findChildren<QFrame *>(
                QStringLiteral("mcpApprovalCard"));
            for (QFrame *c : cards) {
                if (!c->isVisible()) continue;  // skip a dismissed predecessor
                if (!cardWordingIsEnglish()) {
                    if (c != previous) return c;
                    continue;
                }
                auto *d = c->findChild<QLabel *>(
                    QStringLiteral("mcpApprovalDesc"));
                if (d && d->text().contains(needle)) return c;
            }
            QTest::qWait(10);
        }
        return nullptr;
    }

    bool waitForCardGone(int timeoutMs = kWaitMs) {
        QElapsedTimer t;
        t.start();
        while (t.elapsed() < timeoutMs) {
            const auto cards = m_hostWindow->findChildren<QFrame *>(
                QStringLiteral("mcpApprovalCard"));
            bool anyVisible = false;
            for (QFrame *c : cards)
                if (c->isVisible()) anyVisible = true;
            if (!anyVisible) return true;
            QTest::qWait(10);
        }
        return false;
    }

    // Whole write-verb round trip: request → live card → Approve → response.
    // Returns an empty object if the card never appeared, so a caller that
    // checks `ok` fails rather than hanging.
    QJsonObject callAndApprove(QLocalSocket &s, int id, const QString &verb,
                               const QJsonObject &args) {
        sendRequest(s, id, verb, args);
        QFrame *card = waitForCard();
        if (!card) return QJsonObject();
        auto *approve =
            card->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"));
        if (!approve) return QJsonObject();
        approve->click();
        const QJsonObject resp = readObj(s);
        waitForCardGone();
        return resp;
    }

    // ── v0.1.133 helpers ──
    qint64 tabIdAt(QLocalSocket &s, int idx) {
        const QJsonArray tabs = call(s, 9000, QStringLiteral("list_open_tabs"))
                                    .value(QLatin1String("result")).toObject()
                                    .value(QLatin1String("tabs")).toArray();
        return qint64(tabs.at(idx).toObject().value(QLatin1String("id")).toDouble(-1));
    }
    // Click Approve/Deny on the live card; false when no card appeared.
    bool clickCard(bool approve) {
        QFrame *card = waitForCard();
        if (!card) return false;
        auto *b = card->findChild<QPushButton *>(
            approve ? QStringLiteral("mcpApproveBtn") : QStringLiteral("mcpDenyBtn"));
        if (!b) return false;
        b->click();
        return true;
    }
    QString cardText() {
        QFrame *card = waitForCard();
        if (!card) return QString();
        auto *d = card->findChild<QLabel *>(QStringLiteral("mcpApprovalDesc"));
        return d ? d->text() : QString();
    }
    // A request that must be refused BEFORE any card is shown.
    QJsonObject callNoCard(QLocalSocket &s, int id, const QString &verb,
                           const QJsonObject &args) {
        const QJsonObject r = call(s, id, verb, args);
        if (findCard()) QTest::qFail("a card was shown for a refused request",
                                     __FILE__, __LINE__);
        return r;
    }

private slots:
    void init() {
        // Crash-localizer: on offscreen-Windows CI a hard access violation
        // makes ctest discard the test's captured output, hiding which section
        // died. Append each section to a file (env NP_MCP_PROGRESS) flushed +
        // closed so it survives the crash; the CI step prints it. No-op locally.
        writeProgress("ENTER");
        m_fakeTabs = {
            {QStringLiteral("notes.txt"), QStringLiteral("/fake/notes.txt"),
             QStringLiteral("hello world\nSecond Line with Needle\n"), false},
            {QStringLiteral("Untitled 1"), QString(),
             QStringLiteral("alpha\nbeta NEEDLE gamma\n"), true},
        };
        m_nextFakeTabId = 0;
        m_selection.clear();
        m_currentIndex = 0;
        m_root.clear();
        m_cursorLine = 1;
        m_cursorCol = 1;
        m_recent.clear();
        m_notesRoot.clear();
        m_compareCount = 0;
        m_lastGotoLine = -1;
        m_savedTabs.clear();
        m_savedAsPath.clear();
        m_reminders = QJsonArray();
        m_gitFail = false;
        m_saveRefusal.clear();
        m_gitHuge = false;
        m_openedNote.clear();
        m_noterOpened = false;
        m_lastCreatedTitle.clear();
        m_lastCreatedBody.clear();
        m_lastCreatedPath.clear();
        m_appendedTo.clear();
        m_appendedText.clear();
        m_reminderFile.clear();
        m_reminderDue = QDateTime();
        m_exportedPath.clear();
        m_exportedFormat.clear();
        m_sqlRows = 3;
        m_sqlCellLen = 0;
        m_connections = QJsonArray();
        m_namedRecords.clear();
        m_dataAnalystOpened = false;
        m_hostHasWebEngine = false;
        m_renderedSpec = QJsonObject();
        m_renderedTitle.clear();
        m_exportedChartPath.clear();
        m_exportedChartFormat.clear();
        m_exportedChartScale = 0;
        m_tabActions.clear();
        m_lastActionArgs = QJsonObject();
        m_lastEditOp.clear();
        m_lastEditArgs = QJsonObject();
        m_edits = 0;
        m_lastAppOp.clear();
        m_lastComputeOp.clear();
        m_lastComputeArgs = QJsonObject();
        m_hostWindow = new QWidget;
        m_hostWindow->resize(640, 420);
        m_hostWindow->show();
        m_name = QStringLiteral("notepatra-mcp-selftest-%1-%2")
                     .arg(QCoreApplication::applicationPid())
                     .arg(++m_seq);
        m_bridge = new McpBridge(makeHost(), this, m_name);
        QVERIFY(m_bridge->isListening());
    }

    void cleanup() {
        // Record the section's VERDICT, not merely that it finished: cleanup()
        // runs after a failed QVERIFY too, so a bare "LEAVE" would not prove the
        // section passed. CI only tolerates a teardown crash when every ENTER
        // has a matching LEAVE and there is no FAILED line.
        const bool failed = QTest::currentTestFailed();
        delete m_bridge;
        m_bridge = nullptr;
        delete m_hostWindow;
        m_hostWindow = nullptr;
        writeProgress(failed ? "FAILED" : "LEAVE");
    }

    // Crash-localizer helper (see init()). Writes "<phase> <section>" to the
    // file named by NP_MCP_PROGRESS, flushed + closed. No-op when unset.
    static void writeProgress(const char *phase) {
        npWriteProgress(phase, QTest::currentTestFunction());
    }

    void greeting_arrives_first() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        // Fire a request immediately, BEFORE reading anything: the greeting
        // must still be the first line on the wire (proof-of-life law).
        sendLine(s, QByteArray(
            R"({"id":1,"verb":"list_open_tabs","args":{}})"));
        const QJsonObject greet = readObj(s);
        QCOMPARE(greet.value(QLatin1String("notepatra_mcp")).toInt(), 1);
        QCOMPARE(greet.value(QLatin1String("app")).toString(),
                 QStringLiteral("Notepatra"));
        QVERIFY(!greet.value(QLatin1String("version")).toString().isEmpty());
        const QJsonObject resp = readObj(s);
        QCOMPARE(resp.value(QLatin1String("id")).toInt(), 1);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
    }

    void list_open_tabs_shape() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QJsonObject resp = call(s, 2, QStringLiteral("list_open_tabs"));
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonArray tabs = resp.value(QLatin1String("result"))
                                    .toObject()
                                    .value(QLatin1String("tabs"))
                                    .toArray();
        QCOMPARE(tabs.size(), 2);
        const QJsonObject t0 = tabs.at(0).toObject();
        QCOMPARE(t0.value(QLatin1String("index")).toInt(), 0);
        QCOMPARE(t0.value(QLatin1String("title")).toString(),
                 QStringLiteral("notes.txt"));
        QCOMPARE(t0.value(QLatin1String("path")).toString(),
                 QStringLiteral("/fake/notes.txt"));
        QCOMPARE(t0.value(QLatin1String("modified")).toBool(), false);
        const QJsonObject t1 = tabs.at(1).toObject();
        QCOMPARE(t1.value(QLatin1String("index")).toInt(), 1);
        QCOMPARE(t1.value(QLatin1String("path")).toString(), QString());
        QCOMPARE(t1.value(QLatin1String("modified")).toBool(), true);
    }

    // v0.1.121 (issue #1): a non-editable tab (Welcome page) is flagged in
    // list_open_tabs and rejected by the buffer-reading verbs.
    void welcome_tab_marked_non_editable() {
        // Prepend a Welcome tab at index 0, as the real app does.
        m_fakeTabs.prepend({QStringLiteral("Welcome"), QString(), QString(),
                            false, QStringLiteral("Plain Text"),
                            /*isDiagram=*/false, /*editable=*/false});
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QJsonObject resp = call(s, 200, QStringLiteral("list_open_tabs"));
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonArray tabs = resp.value(QLatin1String("result"))
                                    .toObject()
                                    .value(QLatin1String("tabs"))
                                    .toArray();
        QCOMPARE(tabs.size(), 3);
        const QJsonObject welcome = tabs.at(0).toObject();
        QCOMPARE(welcome.value(QLatin1String("title")).toString(),
                 QStringLiteral("Welcome"));
        QCOMPARE(welcome.value(QLatin1String("editable")).toBool(), false);
        // The editable text tabs are still marked editable.
        QCOMPARE(tabs.at(1).toObject().value(QLatin1String("editable")).toBool(),
                 true);
        // read_tab against the Welcome tab is refused (no text buffer).
        QJsonObject args;
        args[QStringLiteral("index")] = 0;
        const QJsonObject bad = call(s, 201, QStringLiteral("read_tab"), args);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(bad.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("not an editable")));
    }

    void read_tab_by_index() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("index")] = 0;
        const QJsonObject resp = call(s, 3, QStringLiteral("read_tab"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonObject r = resp.value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("title")).toString(),
                 QStringLiteral("notes.txt"));
        QCOMPARE(r.value(QLatin1String("path")).toString(),
                 QStringLiteral("/fake/notes.txt"));
        QCOMPARE(r.value(QLatin1String("text")).toString(),
                 m_fakeTabs[0].text);
        // v0.1.126 (NP-10): `truncated` is now ALWAYS present. It used to be
        // omitted on the complete-read path, so a caller had to know that
        // absent means false — an inference every other bulk verb spares it.
        QVERIFY(r.contains(QLatin1String("truncated")));
        QCOMPARE(r.value(QLatin1String("truncated")).toBool(), false);
        QCOMPARE(r.value(QLatin1String("total_chars")).toInt(),
                 m_fakeTabs[0].text.size());
    }

    void read_tab_by_title() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("title")] = QStringLiteral("Untitled 1");
        const QJsonObject resp = call(s, 4, QStringLiteral("read_tab"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonObject r = resp.value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("text")).toString(),
                 m_fakeTabs[1].text);
        QCOMPARE(r.value(QLatin1String("path")).toString(), QString());
    }

    void read_tab_not_found() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject byIndex;
        byIndex[QStringLiteral("index")] = 99;
        QJsonObject r1 = call(s, 5, QStringLiteral("read_tab"), byIndex);
        QCOMPARE(r1.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(!r1.value(QLatin1String("error")).toString().isEmpty());
        QJsonObject byTitle;
        byTitle[QStringLiteral("title")] = QStringLiteral("no such tab");
        QJsonObject r2 = call(s, 6, QStringLiteral("read_tab"), byTitle);
        QCOMPARE(r2.value(QLatin1String("ok")).toBool(), false);
        QJsonObject r3 = call(s, 7, QStringLiteral("read_tab"));
        QCOMPARE(r3.value(QLatin1String("ok")).toBool(), false);
    }

    void read_tab_truncates_at_5mb() {
        const int cap = 5 * 1024 * 1024;
        m_fakeTabs[1].text = QString(cap + 4096, QLatin1Char('x'));
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("index")] = 1;
        const QJsonObject resp = call(s, 8, QStringLiteral("read_tab"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonObject r = resp.value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("truncated")).toBool(), true);
        QCOMPARE(r.value(QLatin1String("text")).toString().size(), cap);
    }

    // ── v0.1.126 · NP-10 ──────────────────────────────────────────────
    //
    // The 5 MB ceiling was the ONLY bound: a 2.7 MB buffer came back whole and
    // could fill an assistant's entire context in one call, with no way to ask
    // for less. Every other bulk verb on the surface is negotiable
    // (search_project max_results, run_sql max_rows); read_tab was not.
    void read_tab_honours_max_bytes() {
        m_fakeTabs[1].text = QString(10000, QLatin1Char('y'));
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);

        QJsonObject args;
        args[QStringLiteral("index")] = 1;
        args[QStringLiteral("max_bytes")] = 100;
        const QJsonObject r = call(s, 80, QStringLiteral("read_tab"), args)
                                  .value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("text")).toString().size(), 100);
        QCOMPARE(r.value(QLatin1String("truncated")).toBool(), true);
        // The caller must learn how much it did NOT get, or it cannot page.
        QCOMPARE(r.value(QLatin1String("total_chars")).toInt(), 10000);

        // A cap larger than the text is not a truncation.
        QJsonObject big;
        big[QStringLiteral("index")] = 1;
        big[QStringLiteral("max_bytes")] = 99999;
        const QJsonObject br = call(s, 81, QStringLiteral("read_tab"), big)
                                   .value(QLatin1String("result")).toObject();
        QCOMPARE(br.value(QLatin1String("text")).toString().size(), 10000);
        QCOMPARE(br.value(QLatin1String("truncated")).toBool(), false);

        // Nonsense caps are rejected, not clamped into silent success: a
        // caller asking for 0 bytes has a bug it should hear about.
        for (const int bad : {0, -5}) {
            QJsonObject a;
            a[QStringLiteral("index")] = 1;
            a[QStringLiteral("max_bytes")] = bad;
            QCOMPARE(call(s, 82, QStringLiteral("read_tab"), a)
                         .value(QLatin1String("ok")).toBool(), false);
        }
        QJsonObject notInt;
        notInt[QStringLiteral("index")] = 1;
        notInt[QStringLiteral("max_bytes")] = QStringLiteral("100");
        QCOMPARE(call(s, 83, QStringLiteral("read_tab"), notInt)
                     .value(QLatin1String("ok")).toBool(), false);
    }

    // max_bytes counts characters (UTF-16 units, per the tool description);
    // the cut must not split an emoji's surrogate pair, a letter from its
    // vowel sign, or a conjunct. ASCII keeps the exact cut (test above).
    void read_tab_max_bytes_cuts_between_characters() {
        const QString unit = QString::fromUtf8("क्षत्रिय 😀 नमस्ते ");
        QString text;
        while (text.size() < 400) text += unit;
        m_fakeTabs[1].text = text;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        for (int cap = 1; cap <= unit.size() + 1; ++cap) {
            QJsonObject args;
            args[QStringLiteral("index")] = 1;
            args[QStringLiteral("max_bytes")] = cap;
            const QJsonObject r = call(s, 300 + cap, QStringLiteral("read_tab"), args)
                                      .value(QLatin1String("result")).toObject();
            const QString got = r.value(QLatin1String("text")).toString();
            QVERIFY2(got.size() <= cap, qPrintable(QString::number(cap)));
            QVERIFY(text.startsWith(got));
            QVERIFY(r.value(QLatin1String("truncated")).toBool());
            QCOMPARE(r.value(QLatin1String("total_chars")).toInt(), text.size());
            if (!got.isEmpty()) {
                const QChar last = got.at(got.size() - 1);
                QVERIFY2(!last.isHighSurrogate(), qPrintable(QString("cap %1 splits an emoji").arg(cap)));
                QVERIFY2(last.combiningClass() != 9,
                         qPrintable(QString("cap %1 ends on a bare virama").arg(cap)));
            }
            QVERIFY2(!text.at(got.size()).isMark() && !text.at(got.size()).isLowSurrogate(),
                     qPrintable(QString("cap %1 leaves a vowel sign behind").arg(cap)));
        }
        m_fakeTabs[1].text = QString(10000, QLatin1Char('y'));
    }

    // ── v0.1.126 · NP-11 ──────────────────────────────────────────────
    //
    // read_tab accepted `title`; find_in_tab answered the same argument with
    // -32602 "unexpected argument". Two hand-written resolvers on neighbouring
    // tools that had quietly drifted apart. There is one resolver now, so a
    // selector accepted by either is accepted by both.
    void tab_selectors_are_uniform_across_verbs() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);

        QJsonObject byTitle;
        byTitle[QStringLiteral("title")] = QStringLiteral("Untitled 1");
        byTitle[QStringLiteral("query")] = QStringLiteral("NEEDLE");
        const QJsonObject resp =
            call(s, 84, QStringLiteral("find_in_tab"), byTitle);
        QVERIFY2(resp.value(QLatin1String("ok")).toBool(),
                 "find_in_tab must accept the title read_tab accepts");
        QVERIFY(resp.value(QLatin1String("result")).toObject()
                    .value(QLatin1String("matches")).toArray().size() > 0);

        // An unknown title is still an error, on both verbs, worded the same.
        QJsonObject bad;
        bad[QStringLiteral("title")] = QStringLiteral("no-such-tab");
        bad[QStringLiteral("query")] = QStringLiteral("x");
        const QString findErr = call(s, 85, QStringLiteral("find_in_tab"), bad)
                                    .value(QLatin1String("error")).toString();
        QVERIFY(findErr.contains(QStringLiteral("no tab titled")));
        QJsonObject bad2;
        bad2[QStringLiteral("title")] = QStringLiteral("no-such-tab");
        const QString readErr = call(s, 86, QStringLiteral("read_tab"), bad2)
                                    .value(QLatin1String("error")).toString();
        QCOMPARE(findErr, readErr);
    }

    // ── v0.1.126 · NP-13 ──────────────────────────────────────────────
    //
    // Write verbs addressed tabs by POSITION. Close a tab to the left and
    // every later index silently re-points at a different document, so an
    // assistant that read list_open_tabs and wrote a few seconds later could
    // land its edit in the wrong file. Out-of-range was the lucky case; a
    // shifted-but-valid index wrote silently, and the approval card was the
    // only thing standing between that and a corrupted file.
    void tab_ids_survive_the_index_shifting() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);

        // A third tab, so removing the first leaves a shifted-but-VALID index.
        m_fakeTabs.append({QStringLiteral("third.txt"),
                           QStringLiteral("/fake/third.txt"),
                           QStringLiteral("third body\n"), false});

        const QJsonArray tabs = call(s, 87, QStringLiteral("list_open_tabs"),
                                     QJsonObject())
                                    .value(QLatin1String("result")).toObject()
                                    .value(QLatin1String("tabs")).toArray();
        QCOMPARE(tabs.size(), 3);
        const QJsonObject third = tabs.at(2).toObject();
        QVERIFY2(third.contains(QLatin1String("id")),
                 "list_open_tabs must publish the stable selector");
        const qint64 thirdId =
            third.value(QLatin1String("id")).toVariant().toLongLong();
        QCOMPARE(third.value(QLatin1String("index")).toInt(), 2);

        // The user closes the first tab. Index 2 now names nothing; index 1
        // names the document that used to be at 2.
        m_fakeTabs.removeFirst();

        QJsonObject byId;
        byId[QStringLiteral("tab_id")] = thirdId;
        const QJsonObject r = call(s, 88, QStringLiteral("read_tab"), byId)
                                  .value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("title")).toString(),
                 QStringLiteral("third.txt"));
        QCOMPARE(r.value(QLatin1String("id")).toVariant().toLongLong(),
                 thirdId);

        // Vacuity guard: the STALE INDEX really does resolve elsewhere now, so
        // the assertion above is about identity and not about the two
        // selectors happening to agree.
        QJsonObject byStaleIndex;
        byStaleIndex[QStringLiteral("index")] = 2;
        QVERIFY2(!call(s, 89, QStringLiteral("read_tab"), byStaleIndex)
                      .value(QLatin1String("ok")).toBool(),
                 "guard: index 2 must now be out of range");
        QJsonObject byShifted;
        byShifted[QStringLiteral("index")] = 1;
        QCOMPARE(call(s, 90, QStringLiteral("read_tab"), byShifted)
                     .value(QLatin1String("result")).toObject()
                     .value(QLatin1String("title")).toString(),
                 QStringLiteral("third.txt"));

        // A closed tab's id reports what actually happened, rather than a bad
        // index the caller never supplied.
        QJsonObject gone;
        gone[QStringLiteral("tab_id")] = thirdId + 9999;
        const QString err = call(s, 91, QStringLiteral("read_tab"), gone)
                                .value(QLatin1String("error")).toString();
        QVERIFY2(err.contains(QStringLiteral("was closed")),
                 qPrintable(QStringLiteral("unhelpful stale-id error: ") + err));

        // And the write tier takes the same selector — that is the tier the
        // whole defect was about.
        QJsonObject write;
        write[QStringLiteral("tab_id")] = thirdId;
        write[QStringLiteral("text")] = QStringLiteral("appended");
        const QJsonObject wrote =
            callAndApprove(s, 92, QStringLiteral("insert_text"), write);
        QVERIFY2(wrote.value(QLatin1String("ok")).toBool(),
                 "insert_text must accept tab_id");
        QVERIFY2(m_fakeTabs[1].text.contains(QStringLiteral("appended")),
                 "the write landed in the wrong document");
    }

    void open_file_roundtrip() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.path() + QStringLiteral("/opened.txt");
        {
            QFile f(path);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("hello from disk\n");
        }
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("path")] = path;
        const QJsonObject resp = call(s, 9, QStringLiteral("open_file"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonObject r = resp.value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("opened")).toBool(), true);
        QCOMPARE(r.value(QLatin1String("tab_index")).toInt(), 2);
        // The new tab is visible to list_open_tabs and readable.
        QJsonObject readArgs;
        readArgs[QStringLiteral("index")] = 2;
        const QJsonObject rd = call(s, 10, QStringLiteral("read_tab"),
                                    readArgs);
        QVERIFY(rd.value(QLatin1String("ok")).toBool());
        QCOMPARE(rd.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("text"))
                     .toString(),
                 QStringLiteral("hello from disk\n"));
    }

    void open_file_nonexistent_fails() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("path")] = dir.path() + QStringLiteral("/nope.txt");
        const QJsonObject resp = call(s, 11, QStringLiteral("open_file"),
                                      args);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(!resp.value(QLatin1String("error")).toString().isEmpty());
        // No tab was appended.
        QCOMPARE(m_fakeTabs.size(), 2);
    }

    void get_selection_roundtrip() {
        m_selection = QStringLiteral("picked text");
        m_currentIndex = 1;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject resp = call(s, 12, QStringLiteral("get_selection"));
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QJsonObject r = resp.value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("text")).toString(),
                 QStringLiteral("picked text"));
        QCOMPARE(r.value(QLatin1String("tab_index")).toInt(), 1);
        // Empty selection is ok:true with an empty string.
        m_selection.clear();
        resp = call(s, 13, QStringLiteral("get_selection"));
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("text"))
                     .toString(),
                 QString());
    }

    void unknown_verb_fails() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject resp = call(s, 14, QStringLiteral("delete_everything"));
        QCOMPARE(resp.value(QLatin1String("id")).toInt(), 14);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(resp.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("unknown verb")));
    }

    void malformed_line_fails() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        sendLine(s, QByteArrayLiteral("this is not json"));
        QJsonObject resp = readObj(s);
        QCOMPARE(resp.value(QLatin1String("id")).toInt(), -1);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(resp.value(QLatin1String("error")).toString(),
                 QStringLiteral("parse error"));
        // The connection survives a bad line: a valid request still works.
        QJsonObject after = call(s, 15, QStringLiteral("list_open_tabs"));
        QVERIFY(after.value(QLatin1String("ok")).toBool());
    }

    void search_buffers_case_insensitive() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("query")] = QStringLiteral("needle");
        const QJsonObject resp = call(s, 16, QStringLiteral("search_project"),
                                      args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonObject r = resp.value(QLatin1String("result")).toObject();
        const QJsonArray results = r.value(QLatin1String("results")).toArray();
        QCOMPARE(results.size(), 2); // "Needle" in tab0 + "NEEDLE" in tab1
        QCOMPARE(results.at(0).toObject().value(QLatin1String("line")).toInt(),
                 2);
        QCOMPARE(r.value(QLatin1String("truncated")).toBool(), false);
    }

    void search_workspace_async() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        {
            QFile f(dir.path() + QStringLiteral("/a.txt"));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("one\ntwo needle three\n");
        }
        {
            QFile f(dir.path() + QStringLiteral("/blob.bin"));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write(QByteArray("\0\0needle\0\0", 10)); // binary-looking: skip
        }
        m_root = dir.path();
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("query")] = QStringLiteral("needle");
        const QJsonObject resp = call(s, 17, QStringLiteral("search_project"),
                                      args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonArray results = resp.value(QLatin1String("result"))
                                       .toObject()
                                       .value(QLatin1String("results"))
                                       .toArray();
        // 2 buffer hits + 1 file hit; the binary file contributes nothing.
        QCOMPARE(results.size(), 3);
        bool sawFileHit = false;
        for (const QJsonValue &v : results) {
            const QJsonObject hit = v.toObject();
            const QString p = hit.value(QLatin1String("path")).toString();
            QVERIFY(!p.endsWith(QLatin1String(".bin")));
            if (p.endsWith(QLatin1String("a.txt"))) {
                sawFileHit = true;
                QCOMPARE(hit.value(QLatin1String("line")).toInt(), 2);
                QCOMPARE(hit.value(QLatin1String("text")).toString(),
                         QStringLiteral("two needle three"));
            }
        }
        QVERIFY(sawFileHit);
    }

    void search_respects_max_results() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("query")] = QStringLiteral("e"); // matches a lot
        args[QStringLiteral("max_results")] = 1;
        const QJsonObject resp = call(s, 18, QStringLiteral("search_project"),
                                      args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonObject r = resp.value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("results")).toArray().size(), 1);
        QCOMPARE(r.value(QLatin1String("truncated")).toBool(), true);
    }


    // Scope is a property of the WORKSPACE, never of match luck.
    //
    // The old guard was `if (root.isEmpty() && hits.isEmpty()) error`. So with
    // no folder open, a query that missed the open tabs produced a clear
    // "open a folder first" error, while a query that happened to hit one
    // produced `{results:[...],truncated:false}` — byte-identical in shape to a
    // completed project-wide search. A caller could not distinguish "searched
    // your project, found 2" from "searched 2 buffers, never touched disk",
    // and would report the second as if it were the first.
    //
    // Every response now states which legs actually ran.
    void search_project_reports_scope_regardless_of_hits() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QVERIFY2(m_root.isEmpty(), "fixture must start with no workspace");

        // (a) No workspace, query HITS the open tabs → success, but the
        //     response must admit the workspace leg never ran.
        QJsonObject hitArgs;
        hitArgs[QStringLiteral("query")] = QStringLiteral("needle");
        const QJsonObject hit = call(s, 60, QStringLiteral("search_project"),
                                     hitArgs);
        QVERIFY2(hit.value(QLatin1String("ok")).toBool(),
                 "an open-tab hit is still a valid result");
        const QJsonObject hr = hit.value(QLatin1String("result")).toObject();
        QVERIFY(hr.value(QLatin1String("results")).toArray().size() > 0);
        QCOMPARE(hr.value(QLatin1String("workspace_searched")).toBool(), false);
        QCOMPARE(hr.value(QLatin1String("scope")).toString(),
                 QStringLiteral("open_tabs_only"));

        // (b) No workspace, query misses everything → SUCCESS with an empty
        //     result set and a notice. (v0.1.126, NP-08.)
        //
        // v0.1.125 failed the call here, reasoning that an empty list needed
        // an actionable error. That was wrong, and the retest caught it: the
        // same tabs, searched the same way, returned "No workspace folder is
        // open" for a query that missed and a normal result for one that hit.
        // Whether a folder is open is not a fact about the query. An assistant
        // told the error reports "no workspace is open" when the truth is "not
        // found", and pushes the user to open a folder to fix nothing.
        //
        // The notice keeps the actionability without misstating the outcome.
        QJsonObject missArgs;
        missArgs[QStringLiteral("query")] =
            QStringLiteral("zzz-no-such-token-zzz");
        const QJsonObject miss = call(s, 61, QStringLiteral("search_project"),
                                      missArgs);
        QVERIFY2(miss.value(QLatin1String("ok")).toBool(),
                 "zero matches is a successful search, not an error");
        const QJsonObject mr = miss.value(QLatin1String("result")).toObject();
        QCOMPARE(mr.value(QLatin1String("results")).toArray().size(), 0);
        QCOMPARE(mr.value(QLatin1String("truncated")).toBool(), false);
        QCOMPARE(mr.value(QLatin1String("workspace_searched")).toBool(), false);
        QCOMPARE(mr.value(QLatin1String("scope")).toString(),
                 QStringLiteral("open_tabs_only"));
        QVERIFY2(mr.value(QLatin1String("notice")).toString().contains(
                     QStringLiteral("No workspace folder")),
                 "the reduced scope must still be stated, as a notice");

        // And the SHAPE must not depend on match luck: the hit response
        // carries the same coverage fields the miss does.
        QCOMPARE(hr.value(QLatin1String("workspace_searched")).toBool(),
                 mr.value(QLatin1String("workspace_searched")).toBool());
        QCOMPARE(hr.value(QLatin1String("scope")).toString(),
                 mr.value(QLatin1String("scope")).toString());
    }

    // A workspace folder that has been deleted or renamed under us is NOT the
    // same as no workspace, and neither one may masquerade as a real search.
    // This case used to return `{results:[],truncated:false}` with no error at
    // all: an assistant reading that concluded the project contained no match.
    void search_project_survives_a_deleted_workspace_root() {
        QString gone;
        {
            QTemporaryDir dir;
            QVERIFY(dir.isValid());
            gone = dir.path();
        }   // dir removed here
        QVERIFY2(!QFileInfo(gone).isDir(), "temp dir must really be gone");
        m_root = gone;

        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);

        // With tab hits: succeeds, but must report the reduced scope.
        QJsonObject hitArgs;
        hitArgs[QStringLiteral("query")] = QStringLiteral("needle");
        const QJsonObject hr = call(s, 62, QStringLiteral("search_project"),
                                    hitArgs)
                                   .value(QLatin1String("result")).toObject();
        QCOMPARE(hr.value(QLatin1String("workspace_searched")).toBool(), false);
        QCOMPARE(hr.value(QLatin1String("scope")).toString(),
                 QStringLiteral("open_tabs_only"));

        // Without tab hits: still a success (NP-08), but the notice must name
        // the REAL cause and stay distinct from the "no workspace is open"
        // wording, so a caller can tell a vanished root from an unset one.
        QJsonObject missArgs;
        missArgs[QStringLiteral("query")] =
            QStringLiteral("zzz-no-such-token-zzz");
        const QJsonObject miss = call(s, 63, QStringLiteral("search_project"),
                                      missArgs);
        QVERIFY2(miss.value(QLatin1String("ok")).toBool(),
                 "a vanished root still searched the tabs successfully");
        const QJsonObject mr = miss.value(QLatin1String("result")).toObject();
        QCOMPARE(mr.value(QLatin1String("workspace_searched")).toBool(), false);
        const QString notice = mr.value(QLatin1String("notice")).toString();
        QVERIFY2(notice.contains(QStringLiteral("no longer exists")),
                 qPrintable(QStringLiteral("wrong notice for a vanished root: ")
                            + notice));
    }

    // The happy path must claim the workspace leg — otherwise the two fields
    // above would be constant-false and prove nothing.
    void search_project_claims_the_workspace_when_it_walked_it() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        {
            QFile f(dir.path() + QStringLiteral("/found.txt"));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("nothing\nneedle here\n");
        }
        m_root = dir.path();
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("query")] = QStringLiteral("needle");
        const QJsonObject r = call(s, 64, QStringLiteral("search_project"),
                                   args)
                                  .value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("workspace_searched")).toBool(), true);
        QCOMPARE(r.value(QLatin1String("scope")).toString(),
                 QStringLiteral("tabs_and_workspace"));
    }


    // search_project must honour the SAME credential deny-list as the AI file
    // tools. It walked the workspace with no such check, so `read_file` would
    // refuse ~/.ssh/id_rsa while a one-word search_project happily returned the
    // matching LINES out of it — the deny-list guarded the front door and this
    // verb held the back one open.
    void search_project_never_returns_credential_file_contents() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QStringList secrets = {
            QStringLiteral("id_rsa"),      QStringLiteral("server.pem"),
            QStringLiteral(".env"),        QStringLiteral("prod.tfvars"),
            QStringLiteral("keystore.jks"),
        };
        for (const QString &name : secrets) {
            QFile f(dir.path() + QLatin1Char('/') + name);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("PASSWORD=needle-in-a-secret\n");
        }
        // Vacuity guard: an ordinary file with the SAME token must still be
        // found, otherwise "no secret hits" could just mean the scan never ran.
        {
            QFile f(dir.path() + QStringLiteral("/readme.txt"));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("harmless needle-in-a-secret mention\n");
        }
        m_root = dir.path();

        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("query")] = QStringLiteral("needle-in-a-secret");
        const QJsonObject r = call(s, 65, QStringLiteral("search_project"),
                                   args)
                                  .value(QLatin1String("result")).toObject();
        const QJsonArray results = r.value(QLatin1String("results")).toArray();

        QVERIFY2(r.value(QLatin1String("workspace_searched")).toBool(),
                 "guard: the workspace leg must actually have run");
        bool sawReadme = false;
        for (const QJsonValue &v : results) {
            const QJsonObject hit = v.toObject();
            const QString p = hit.value(QLatin1String("path")).toString();
            if (p.endsWith(QLatin1String("readme.txt"))) sawReadme = true;
            for (const QString &name : secrets)
                QVERIFY2(!p.endsWith(name),
                         qPrintable(QStringLiteral("leaked contents of ")
                                    + name));
            QVERIFY2(!hit.value(QLatin1String("text")).toString().contains(
                         QStringLiteral("PASSWORD=")),
                     "a credential line reached the wire");
        }
        QVERIFY2(sawReadme,
                 "guard: the non-secret file with the same token was missed, "
                 "so this test proves nothing about the deny-list");
    }

    // ── v0.1.126 · NP-05 ──────────────────────────────────────────────
    //
    // v0.1.125 put the deny-list on search_project's WORKSPACE WALK only. So
    // the leak survived in the plainest possible form: ask for the key by
    // name. open_file put ~/.ssh/id_rsa in a tab with isError:false, and
    // read_tab then handed back the entire private key body.
    //
    // Guarding a discovery path while leaving the direct-request path open is
    // not a guard. Every door into file content checks the same list now.
    void credential_files_are_refused_by_every_read_door() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString keyPath = dir.path() + QStringLiteral("/id_rsa");
        {
            QFile f(keyPath);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("-----BEGIN OPENSSH PRIVATE KEY-----\n"
                    "b3BlbnNzaC1rZXktdjEAAAAA-not-a-real-key\n"
                    "-----END OPENSSH PRIVATE KEY-----\n");
        }
        const QString okPath = dir.path() + QStringLiteral("/plain.txt");
        {
            QFile f(okPath);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("-----BEGIN OPENSSH PRIVATE KEY-----\nlookalike\n");
        }

        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);

        // (a) open_file refuses before the tab exists — opening it and then
        //     refusing to read it would still put the key on screen.
        QJsonObject openArgs;
        openArgs[QStringLiteral("path")] = keyPath;
        const QJsonObject openResp =
            call(s, 70, QStringLiteral("open_file"), openArgs);
        QCOMPARE(openResp.value(QLatin1String("ok")).toBool(), false);
        QVERIFY2(openResp.value(QLatin1String("error")).toString().contains(
                     QStringLiteral("credential deny-list")),
                 "open_file must say WHY it refused");
        const int tabsAfter = m_fakeTabs.size();

        // Vacuity guard: the identical call on a non-secret path must SUCCEED,
        // or (a) would pass just as well against a bridge that refuses to open
        // anything at all.
        QJsonObject okArgs;
        okArgs[QStringLiteral("path")] = okPath;
        QVERIFY2(call(s, 71, QStringLiteral("open_file"), okArgs)
                     .value(QLatin1String("ok")).toBool(),
                 "guard: open_file must still open ordinary files");
        QCOMPARE(m_fakeTabs.size(), tabsAfter + 1);

        // (b) read_tab refuses even when the tab is ALREADY open — a file can
        //     reach the editor by hand or by session restore, and the bytes
        //     are no more ours to quote then.
        m_fakeTabs.append({QStringLiteral("id_rsa"), keyPath,
                           QStringLiteral("-----BEGIN OPENSSH PRIVATE KEY-----"
                                          "\nsecret-body\n"), false});
        const int keyTab = m_fakeTabs.size() - 1;
        QJsonObject readArgs;
        readArgs[QStringLiteral("index")] = keyTab;
        const QJsonObject readResp =
            call(s, 72, QStringLiteral("read_tab"), readArgs);
        QCOMPARE(readResp.value(QLatin1String("ok")).toBool(), false);
        QVERIFY2(!QJsonDocument(readResp).toJson().contains("secret-body"),
                 "the key body reached the wire inside the refusal");

        // …and by title, which is a second selector into the same content.
        QJsonObject titleArgs;
        titleArgs[QStringLiteral("title")] = QStringLiteral("id_rsa");
        QCOMPARE(call(s, 73, QStringLiteral("read_tab"), titleArgs)
                     .value(QLatin1String("ok")).toBool(), false);

        // (c) find_in_tab quotes matching LINES, so it is a content channel
        //     too — a slower leak is still a leak.
        QJsonObject findArgs;
        findArgs[QStringLiteral("index")] = keyTab;
        findArgs[QStringLiteral("query")] = QStringLiteral("secret");
        const QJsonObject findResp =
            call(s, 74, QStringLiteral("find_in_tab"), findArgs);
        QCOMPARE(findResp.value(QLatin1String("ok")).toBool(), false);
        QVERIFY2(!QJsonDocument(findResp).toJson().contains("secret-body"),
                 "find_in_tab returned the key line");

        // (d) search_project's OPEN-TAB leg skips it too. v0.1.125 guarded the
        //     disk and read the same file straight out of the buffer.
        QJsonObject searchArgs;
        searchArgs[QStringLiteral("query")] = QStringLiteral("secret-body");
        const QJsonObject searchResp =
            call(s, 75, QStringLiteral("search_project"), searchArgs);
        QVERIFY2(searchResp.value(QLatin1String("ok")).toBool(),
                 "the search itself still succeeds");
        QVERIFY2(!QJsonDocument(searchResp).toJson().contains("secret-body"),
                 "the open-tab leg leaked the credential buffer");

        // Vacuity guard for (b)-(d): the same verbs against the lookalike tab
        // must WORK, proving the refusals came from the deny-list and not from
        // a bridge that had simply stopped answering.
        QJsonObject sane;
        sane[QStringLiteral("index")] = tabsAfter; // the plain.txt tab
        QVERIFY2(call(s, 76, QStringLiteral("read_tab"), sane)
                     .value(QLatin1String("ok")).toBool(),
                 "guard: read_tab must still read ordinary tabs");
    }

    // `col` without `line` used to be silently DISCARDED — the insert went to
    // the cursor instead, behind an approval card reading "at the cursor" that
    // was truthful and therefore unremarkable. Silently relocating a write is
    // the one thing an approval gate cannot protect the user from.
    void insert_text_rejects_col_without_line() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("tab_index")] = 0;
        args[QStringLiteral("text")] = QStringLiteral("MARKER-zq7");
        args[QStringLiteral("col")] = 3;   // no "line"
        const QJsonObject resp = call(s, 66, QStringLiteral("insert_text"),
                                      args);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QVERIFY2(resp.value(QLatin1String("error")).toString().contains(
                     QStringLiteral("col requires line")),
                 qPrintable(QStringLiteral("wrong error: ")
                            + resp.value(QLatin1String("error")).toString()));
        // ...and it must be rejected BEFORE an approval card is raised, so the
        // user is never asked to approve a write that cannot be honoured.
        QCOMPARE(m_fakeTabs[0].text.contains(QStringLiteral("MARKER-zq7")),
                 false);
    }

    // A word still being typed lands before any verb that may read positions or change text.
    // Only McpBridge::readOnlyVerbs() skip that; each must be a real verb whose handler never
    // asks for approval, and the hook must run before the dispatch so a new verb flushes too.
    void every_verb_but_the_reads_lands_typing_first() {
        QFile f(QStringLiteral(NOTEPATRA_SOURCE_DIR "/src/mcp_bridge.cpp"));
        QVERIFY2(f.open(QIODevice::ReadOnly | QIODevice::Text), "cannot read mcp_bridge.cpp");
        const QString src = QString::fromUtf8(f.readAll());
        const int start = src.indexOf(QLatin1String("void McpBridge::handleLine("));
        QVERIFY(start >= 0);
        const int end = src.indexOf(QRegularExpression(QStringLiteral("\\n\\S[^\\n]*McpBridge::")), start + 1);
        const QString dispatch = src.mid(start, end - start);
        const int hook = dispatch.indexOf(QLatin1String("m_host.beforeVerb("));
        const int firstVerb = dispatch.indexOf(QLatin1String("verb == QLatin1String("));
        QVERIFY2(hook >= 0 && firstVerb > hook, "beforeVerb must run before the first verb is dispatched");

        QHash<QString, QString> handlerOf;
        const QRegularExpression verbRe(QStringLiteral("verb == QLatin1String\\(\"(\\w+)\"\\)"));
        const QRegularExpression callRe(QStringLiteral("\\b(verb[A-Z]\\w*)\\("));
        for (auto it = verbRe.globalMatch(dispatch); it.hasNext();) {
            const QRegularExpressionMatch m = it.next();
            handlerOf.insert(m.captured(1), callRe.match(dispatch, m.capturedEnd()).captured(1));
        }
        // Families dispatched by set: else if (kGitVerbs().contains(verb)) verbGitWrite(...).
        const QRegularExpression familyRe(QStringLiteral("(k\\w+Verbs)\\(\\)\\.contains\\(verb\\)"));
        for (auto it = familyRe.globalMatch(dispatch); it.hasNext();) {
            const QRegularExpressionMatch m = it.next();
            const QString fn = callRe.match(dispatch, m.capturedEnd()).captured(1);
            const int def = src.indexOf(QStringLiteral("const QSet<QString> &%1() {").arg(m.captured(1)));
            QVERIFY2(def >= 0, qPrintable(m.captured(1) + QStringLiteral(" not found")));
            const QString body = src.mid(def, src.indexOf(QLatin1String("return s;"), def) - def);
            const QRegularExpression nameRe(QStringLiteral("QStringLiteral\\(\"(\\w+)\"\\)"));
            for (auto n = nameRe.globalMatch(body); n.hasNext();) handlerOf.insert(n.next().captured(1), fn);
        }
        QVERIFY2(handlerOf.size() >= 100, qPrintable(QStringLiteral("parsed only %1 verbs").arg(handlerOf.size())));

        const QStringList reads = McpBridge::readOnlyVerbs();
        QVERIFY(!reads.isEmpty());
        for (const QString &v : reads) {
            QVERIFY2(handlerOf.contains(v), qPrintable(v + QStringLiteral(" is not a verb")));
            const QString fn = handlerOf.value(v);
            const int at = src.indexOf(QStringLiteral("void McpBridge::%1(").arg(fn));
            QVERIFY2(!fn.isEmpty() && at >= 0, qPrintable(v + QStringLiteral(": handler not found")));
            const int next = src.indexOf(QRegularExpression(QStringLiteral("\\n\\S[^\\n]*McpBridge::")), at + 1);
            QVERIFY2(!src.mid(at, next - at).contains(QLatin1String("enqueue")),
                     qPrintable(v + QStringLiteral(" asks for approval, so it writes: it must not skip beforeVerb")));
        }

        // Live: reads do not call the hook, a write calls it on arrival and again on Approve.
        QStringList calls;
        McpEditorHost host = makeHost();
        host.beforeVerb = [&calls](const QString &verb) { calls << verb; };
        delete m_bridge;
        m_bridge = new McpBridge(std::move(host), this, m_name);
        QVERIFY(m_bridge->isListening());
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        call(s, 1, QStringLiteral("list_open_tabs"));
        call(s, 2, QStringLiteral("read_tab"), {{"tab_index", 0}});
        QCOMPARE(calls, QStringList());
        call(s, 3, QStringLiteral("goto_line"), {{"tab_index", 0}, {"line", 1}});
        QCOMPARE(calls, QStringList{QStringLiteral("goto_line")});
        calls.clear();
        sendRequest(s, 4, QStringLiteral("insert_text"), {{"tab_index", 0}, {"text", "Q"}, {"line", 1}, {"col", 1}});
        QFrame *card = waitForCard();
        QVERIFY(card);
        QCOMPARE(calls, QStringList{QStringLiteral("insert_text")});
        card->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"))->click();
        QVERIFY(readObj(s).value(QLatin1String("ok")).toBool());
        QCOMPARE(calls, (QStringList{QStringLiteral("insert_text"), QStringLiteral("insert_text")}));
    }

    // ── v0.1.118 expansive wave ──────────────────────────────────────

    void get_status_shape() {
        m_currentIndex = 0;
        m_cursorLine = 2;
        m_cursorCol = 5;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QJsonObject resp = call(s, 20, QStringLiteral("get_status"));
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonObject r = resp.value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("tab_index")).toInt(), 0);
        QCOMPARE(r.value(QLatin1String("title")).toString(),
                 QStringLiteral("notes.txt"));
        QCOMPARE(r.value(QLatin1String("path")).toString(),
                 QStringLiteral("/fake/notes.txt"));
        QCOMPARE(r.value(QLatin1String("language")).toString(),
                 QStringLiteral("Plain Text"));
        QCOMPARE(r.value(QLatin1String("encoding")).toString(),
                 QStringLiteral("UTF-8"));
        QCOMPARE(r.value(QLatin1String("cursor_line")).toInt(), 2);
        QCOMPARE(r.value(QLatin1String("cursor_col")).toInt(), 5);
        const QString edition = r.value(QLatin1String("edition")).toString();
        QVERIFY(edition == QLatin1String("Full") ||
                edition == QLatin1String("Lite"));
        QVERIFY(!r.value(QLatin1String("version")).toString().isEmpty());
        // No tabs at all → tab_index -1 with empty per-tab fields, still ok.
        m_fakeTabs.clear();
        const QJsonObject resp2 = call(s, 21, QStringLiteral("get_status"));
        QVERIFY(resp2.value(QLatin1String("ok")).toBool());
        const QJsonObject r2 = resp2.value(QLatin1String("result")).toObject();
        QCOMPARE(r2.value(QLatin1String("tab_index")).toInt(), -1);
        QCOMPARE(r2.value(QLatin1String("title")).toString(), QString());
        QCOMPARE(r2.value(QLatin1String("language")).toString(), QString());
    }

    void app_info_shape() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QJsonObject resp = call(s, 22, QStringLiteral("app_info"));
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonObject r = resp.value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("name")).toString(),
                 QStringLiteral("Notepatra"));
        QVERIFY(!r.value(QLatin1String("version")).toString().isEmpty());
        const QString edition = r.value(QLatin1String("edition")).toString();
        QVERIFY(edition == QLatin1String("Full") ||
                edition == QLatin1String("Lite"));
        const QString platform = r.value(QLatin1String("platform")).toString();
        QVERIFY(platform == QLatin1String("linux") ||
                platform == QLatin1String("windows") ||
                platform == QLatin1String("macos") ||
                platform == QLatin1String("other"));
    }

    void list_recent_files_roundtrip() {
        m_recent = QStringList()
                   << QStringLiteral("/tmp/a.txt") << QStringLiteral("/tmp/b.md");
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject resp = call(s, 23, QStringLiteral("list_recent_files"));
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QJsonArray files = resp.value(QLatin1String("result"))
                               .toObject()
                               .value(QLatin1String("files"))
                               .toArray();
        QCOMPARE(files.size(), 2);
        QCOMPARE(files.at(0).toString(), QStringLiteral("/tmp/a.txt"));
        QCOMPARE(files.at(1).toString(), QStringLiteral("/tmp/b.md"));
        // No recents → empty list, still ok (never an error).
        m_recent.clear();
        resp = call(s, 24, QStringLiteral("list_recent_files"));
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("files"))
                     .toArray()
                     .size(),
                 0);
    }

    void find_in_tab_matches() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        // Default tab = current (0).
        QJsonObject args;
        args[QStringLiteral("query")] = QStringLiteral("needle");
        QJsonObject resp = call(s, 25, QStringLiteral("find_in_tab"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QJsonObject r = resp.value(QLatin1String("result")).toObject();
        QJsonArray matches = r.value(QLatin1String("matches")).toArray();
        QCOMPARE(matches.size(), 1);
        QCOMPARE(matches.at(0).toObject().value(QLatin1String("line")).toInt(),
                 2);
        QCOMPARE(matches.at(0).toObject().value(QLatin1String("text"))
                     .toString(),
                 QStringLiteral("Second Line with Needle"));
        QCOMPARE(r.value(QLatin1String("truncated")).toBool(), false);
        // Explicit index.
        args[QStringLiteral("index")] = 1;
        resp = call(s, 26, QStringLiteral("find_in_tab"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        matches = resp.value(QLatin1String("result"))
                      .toObject()
                      .value(QLatin1String("matches"))
                      .toArray();
        QCOMPARE(matches.size(), 1);
        QCOMPARE(matches.at(0).toObject().value(QLatin1String("text"))
                     .toString(),
                 QStringLiteral("beta NEEDLE gamma"));
        // Failures: missing query; index out of range.
        QJsonObject bad = call(s, 27, QStringLiteral("find_in_tab"));
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
        QJsonObject oob;
        oob[QStringLiteral("query")] = QStringLiteral("x");
        oob[QStringLiteral("index")] = 99;
        bad = call(s, 28, QStringLiteral("find_in_tab"), oob);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(bad.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("out of range")));
    }

    void find_in_tab_truncates_at_500() {
        QString big;
        for (int i = 0; i < 600; ++i)
            big += QStringLiteral("needle %1\n").arg(i);
        m_fakeTabs[0].text = big;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("query")] = QStringLiteral("NEEDLE");
        args[QStringLiteral("index")] = 0;
        const QJsonObject resp = call(s, 29, QStringLiteral("find_in_tab"),
                                      args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonObject r = resp.value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("matches")).toArray().size(), 500);
        QCOMPARE(r.value(QLatin1String("truncated")).toBool(), true);
    }

    void new_tab_creates_and_fills() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("text")] = QStringLiteral("hello world\n");
        QJsonObject resp = call(s, 30, QStringLiteral("new_tab"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("tab_index"))
                     .toInt(),
                 2);
        // The buffer content is readable back through read_tab.
        QJsonObject readArgs;
        readArgs[QStringLiteral("index")] = 2;
        const QJsonObject rd = call(s, 31, QStringLiteral("read_tab"),
                                    readArgs);
        QCOMPARE(rd.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("text"))
                     .toString(),
                 QStringLiteral("hello world\n"));
        // No text → empty new tab.
        resp = call(s, 32, QStringLiteral("new_tab"));
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("tab_index"))
                     .toInt(),
                 3);
        QCOMPARE(m_fakeTabs.size(), 4);
        QCOMPARE(m_fakeTabs[3].text, QString());
    }

    void goto_line_switches_and_moves() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("line")] = 2;
        args[QStringLiteral("tab_index")] = 1;
        QJsonObject resp = call(s, 33, QStringLiteral("goto_line"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("ok"))
                     .toBool(),
                 true);
        QCOMPARE(m_currentIndex, 1);
        QCOMPARE(m_lastGotoLine, 2);
        // Default tab = current.
        QJsonObject cur;
        cur[QStringLiteral("line")] = 1;
        resp = call(s, 34, QStringLiteral("goto_line"), cur);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(m_lastGotoLine, 1);
        // Failures: line 0; tab out of range.
        QJsonObject zero;
        zero[QStringLiteral("line")] = 0;
        QJsonObject bad = call(s, 35, QStringLiteral("goto_line"), zero);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
        QJsonObject oob;
        oob[QStringLiteral("line")] = 1;
        oob[QStringLiteral("tab_index")] = 99;
        bad = call(s, 36, QStringLiteral("goto_line"), oob);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
    }

    // A line past end-of-file must CLAMP and say so — never claim the requested
    // line. Unclamped, Scintilla rejects the position and leaves the cursor at
    // the TOP, while the response still read {"line":99999,"ok":true}. Because
    // insert_text defaults to the cursor, an assistant aiming at the end of a
    // file wrote at the beginning, behind an approval card that looked correct.
    void goto_line_past_eof_clamps_and_reports_truth() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);

        // Establish ground truth from the fake buffer rather than a literal, so
        // the test cannot drift if the fixture text changes.
        const int total =
            qMax(1, m_fakeTabs[1].text.count(QLatin1Char('\n')) + 1);

        QJsonObject args;
        args[QStringLiteral("line")] = 99999;
        args[QStringLiteral("tab_index")] = 1;
        QJsonObject resp = call(s, 37, QStringLiteral("goto_line"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonObject r = resp.value(QLatin1String("result")).toObject();

        // The cursor really moved to the last line, not to line 1.
        QCOMPARE(m_lastGotoLine, total);
        // ...and the response reports where it LANDED, not what was asked.
        QCOMPARE(r.value(QLatin1String("line")).toInt(), total);
        QVERIFY2(r.value(QLatin1String("line")).toInt() != 99999,
                 "goto_line echoed the requested line instead of the real one");
        QCOMPARE(r.value(QLatin1String("requested_line")).toInt(), 99999);
        QCOMPARE(r.value(QLatin1String("clamped")).toBool(), true);

        // An in-range jump must NOT be flagged as clamped.
        QJsonObject ok2;
        ok2[QStringLiteral("line")] = 1;
        ok2[QStringLiteral("tab_index")] = 1;
        const QJsonObject r2 = call(s, 38, QStringLiteral("goto_line"), ok2)
                                   .value(QLatin1String("result")).toObject();
        QCOMPARE(r2.value(QLatin1String("line")).toInt(), 1);
        QCOMPARE(r2.value(QLatin1String("clamped")).toBool(), false);
    }

    // v0.1.121 (issue #5): select_range moves the selection (ACT, no card) and
    // a following replace_selection acts on exactly that span.
    void select_range_then_replace() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        // tab 0 text starts "hello world\n..."; select the first word.
        QJsonObject range;
        range[QStringLiteral("tab_index")] = 0;
        range[QStringLiteral("start_line")] = 1;
        range[QStringLiteral("start_col")] = 1;
        range[QStringLiteral("end_line")] = 1;
        range[QStringLiteral("end_col")] = 6; // exclusive of col 6 → "hello"
        const QJsonObject resp =
            call(s, 230, QStringLiteral("select_range"), range);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("ok"))
                     .toBool(),
                 true);
        QCOMPARE(m_selection, QStringLiteral("hello"));
        // No approval card for an ACT verb.
        QTest::qWait(80);
        QVERIFY(!findCard());
        // Now replace exactly that selection (write tier, approved).
        QJsonObject repl;
        repl[QStringLiteral("text")] = QStringLiteral("HELLO");
        repl[QStringLiteral("tab_index")] = 0;
        sendRequest(s, 231, QStringLiteral("replace_selection"), repl);
        QFrame *card = waitForCard();
        QVERIFY(card);
        auto *approve = card->findChild<QPushButton *>(
            QStringLiteral("mcpApproveBtn"));
        QVERIFY(approve);
        approve->click();
        const QJsonObject r2 = readObj(s);
        QVERIFY(r2.value(QLatin1String("ok")).toBool());
        QVERIFY(m_fakeTabs[0].text.startsWith(QLatin1String("HELLO world")));
        QVERIFY(waitForCardGone());
    }

    // v0.1.121 (issue #5): a range past the end of the buffer, and a <1 arg,
    // both fail — and never a card.
    void select_range_out_of_range() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject oob;
        oob[QStringLiteral("tab_index")] = 0;
        oob[QStringLiteral("start_line")] = 99;
        oob[QStringLiteral("start_col")] = 1;
        oob[QStringLiteral("end_line")] = 99;
        oob[QStringLiteral("end_col")] = 2;
        const QJsonObject r1 =
            call(s, 232, QStringLiteral("select_range"), oob);
        QCOMPARE(r1.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r1.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("could not select range")));
        // A zero column is a validation error.
        QJsonObject zero;
        zero[QStringLiteral("tab_index")] = 0;
        zero[QStringLiteral("start_line")] = 1;
        zero[QStringLiteral("start_col")] = 0;
        zero[QStringLiteral("end_line")] = 1;
        zero[QStringLiteral("end_col")] = 1;
        const QJsonObject r2 =
            call(s, 233, QStringLiteral("select_range"), zero);
        QCOMPARE(r2.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r2.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String(">= 1")));
        QTest::qWait(80);
        QVERIFY(!findCard());
    }

    void set_language_routes_and_rejects() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("language")] = QStringLiteral("Python");
        QJsonObject resp = call(s, 37, QStringLiteral("set_language"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("language"))
                     .toString(),
                 QStringLiteral("Python"));
        QCOMPARE(m_fakeTabs[0].language, QStringLiteral("Python"));
        // Explicit tab index.
        args[QStringLiteral("tab_index")] = 1;
        args[QStringLiteral("language")] = QStringLiteral("SQL");
        resp = call(s, 38, QStringLiteral("set_language"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(m_fakeTabs[1].language, QStringLiteral("SQL"));
        // Unknown language → ok:false with the contract message.
        QJsonObject bad;
        bad[QStringLiteral("language")] = QStringLiteral("Klingon");
        resp = call(s, 39, QStringLiteral("set_language"), bad);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(resp.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("unknown language")));
        QCOMPARE(m_fakeTabs[0].language, QStringLiteral("Python")); // untouched
    }

    void set_language_resolves_case_and_alias() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        // Lowercase resolves to the canonical token, echoed honestly.
        QJsonObject args;
        args[QStringLiteral("language")] = QStringLiteral("python");
        QJsonObject resp = call(s, 240, QStringLiteral("set_language"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result")).toObject()
                     .value(QLatin1String("language")).toString(),
                 QStringLiteral("Python"));
        QCOMPARE(m_fakeTabs[0].language, QStringLiteral("Python"));
        // Alias path.
        args[QStringLiteral("language")] = QStringLiteral("py");
        resp = call(s, 241, QStringLiteral("set_language"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result")).toObject()
                     .value(QLatin1String("language")).toString(),
                 QStringLiteral("Python"));
        // Unknown still fails fast with the contract message.
        args[QStringLiteral("language")] = QStringLiteral("klingon");
        resp = call(s, 242, QStringLiteral("set_language"), args);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(resp.value(QLatin1String("error")).toString()
                    .contains(QLatin1String("unknown language")));
    }

    void list_languages_shape() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QJsonObject resp = call(s, 243, QStringLiteral("list_languages"));
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonArray langs = resp.value(QLatin1String("result")).toObject()
                                     .value(QLatin1String("languages")).toArray();
        QCOMPARE(langs.size(), 5);
        QCOMPARE(langs.at(0).toString(), QStringLiteral("Plain Text"));
        QCOMPARE(langs.at(1).toString(), QStringLiteral("Python"));
    }

    void get_capabilities_shape() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QJsonObject resp =
            call(s, 244, QStringLiteral("get_capabilities"));
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonObject r = resp.value(QLatin1String("result")).toObject();
        const QString edition = r.value(QLatin1String("edition")).toString();
        QVERIFY(edition == QLatin1String("Full") ||
                edition == QLatin1String("Lite"));
        QVERIFY(!r.value(QLatin1String("version")).toString().isEmpty());
        const QJsonObject f = r.value(QLatin1String("features")).toObject();
        QVERIFY(f.value(QLatin1String("duckdb")).isBool());
        QVERIFY(f.value(QLatin1String("webengine")).isBool());
        QCOMPARE(f.value(QLatin1String("noter")).toBool(), true); // host has notesRoot
        // The bridge NEVER sends tool_count/tiers — the sidecar owns those.
        QVERIFY(!r.contains(QLatin1String("tool_count")));
        QVERIFY(!r.contains(QLatin1String("tiers")));
    }

    void compare_tabs_opens_view() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("index_a")] = 0;
        args[QStringLiteral("index_b")] = 1;
        QJsonObject resp = call(s, 40, QStringLiteral("compare_tabs"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("opened"))
                     .toBool(),
                 true);
        QCOMPARE(m_compareCount, 1);
        // Failures: out-of-range index; self-compare.
        args[QStringLiteral("index_b")] = 99;
        resp = call(s, 41, QStringLiteral("compare_tabs"), args);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        args[QStringLiteral("index_b")] = 0;
        resp = call(s, 42, QStringLiteral("compare_tabs"), args);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(m_compareCount, 1); // no extra dialog was opened
    }

    // v0.1.121 (issue #6): inserting into the Welcome tab is refused up front
    // with a Welcome-specific message and NEVER shows an approval card.
    void insert_into_welcome_gives_specific_error() {
        m_fakeTabs.prepend({QStringLiteral("Welcome"), QString(), QString(),
                            false, QStringLiteral("Plain Text"),
                            /*isDiagram=*/false, /*editable=*/false});
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("text")] = QStringLiteral("hi");
        args[QStringLiteral("tab_index")] = 0;
        const QJsonObject resp =
            call(s, 210, QStringLiteral("insert_text"), args);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(resp.value(QLatin1String("error")).toString(),
                 QStringLiteral(
                     "tab 0 is the Welcome tab and is not an editable buffer"));
        // Refused before the write tier — no card, ever.
        QTest::qWait(100);
        QVERIFY(!findCard());
    }

    // v0.1.121 (issue #6): compare_tabs distinguishes self-compare from a
    // non-editable side, each with its own message.
    void compare_self_and_noneditable() {
        // Index 0 becomes a non-editable Welcome tab; the two text tabs shift
        // to indices 1 and 2.
        m_fakeTabs.prepend({QStringLiteral("Welcome"), QString(), QString(),
                            false, QStringLiteral("Plain Text"),
                            /*isDiagram=*/false, /*editable=*/false});
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        // Self-compare keeps its dedicated message.
        QJsonObject self;
        self[QStringLiteral("index_a")] = 1;
        self[QStringLiteral("index_b")] = 1;
        const QJsonObject r1 =
            call(s, 211, QStringLiteral("compare_tabs"), self);
        QCOMPARE(r1.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(r1.value(QLatin1String("error")).toString(),
                 QStringLiteral("cannot compare a tab with itself"));
        // A non-editable side is rejected with the compare-specific message.
        QJsonObject bad;
        bad[QStringLiteral("index_a")] = 0; // Welcome
        bad[QStringLiteral("index_b")] = 1;
        const QJsonObject r2 =
            call(s, 212, QStringLiteral("compare_tabs"), bad);
        QCOMPARE(r2.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r2.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String(
                        "requires two editable text tabs")));
        QCOMPARE(m_compareCount, 0); // no dialog ever opened
    }

    void format_text_pure_function() {
        const QString before0 = m_fakeTabs[0].text;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("kind")] = QStringLiteral("json");
        args[QStringLiteral("text")] = QStringLiteral("{\"a\":1}");
        QJsonObject resp = call(s, 43, QStringLiteral("format_text"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("text"))
                     .toString(),
                 QStringLiteral("FMT-JSON:{\"a\":1}"));
        args[QStringLiteral("kind")] = QStringLiteral("sql");
        args[QStringLiteral("text")] = QStringLiteral("select 1");
        resp = call(s, 44, QStringLiteral("format_text"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("text"))
                     .toString(),
                 QStringLiteral("SQL:select 1"));
        // Invalid input → the formatter's error message.
        //
        // v0.1.126 (NP-09): these are the retest's cases, all of which used to
        // come back isError:false with REPAIRED text. `[1,2` -> `[1,2]` is the
        // one that matters: a truncated file made syntactically valid and
        // semantically invented. Formatting must fail on invalid JSON, which
        // is what the tool's own description has always claimed.
        args[QStringLiteral("kind")] = QStringLiteral("json");
        for (const QString &bad : {QStringLiteral("not json"),
                                   QStringLiteral("{oops"),
                                   QStringLiteral("[1,2"),
                                   QStringLiteral("{\"a\":1,}")}) {
            args[QStringLiteral("text")] = bad;
            resp = call(s, 45, QStringLiteral("format_text"), args);
            QVERIFY2(!resp.value(QLatin1String("ok")).toBool(),
                     qPrintable(QStringLiteral("formatted invalid JSON: ")
                                + bad));
            QVERIFY(resp.value(QLatin1String("error"))
                        .toString()
                        .contains(QLatin1String("invalid JSON"),
                                  Qt::CaseInsensitive));
        }
        // Vacuity guard: a valid ARRAY must still format. The old fake
        // rejected anything not starting with '{', so "rejects bad JSON" would
        // have passed against a validator that rejected half the good JSON too.
        args[QStringLiteral("text")] = QStringLiteral("[1,2]");
        resp = call(s, 45, QStringLiteral("format_text"), args);
        QVERIFY2(resp.value(QLatin1String("ok")).toBool(),
                 "a valid JSON array must format");
        // Unknown kind; missing text.
        QJsonObject badKind;
        badKind[QStringLiteral("kind")] = QStringLiteral("yaml");
        badKind[QStringLiteral("text")] = QStringLiteral("x");
        resp = call(s, 46, QStringLiteral("format_text"), badKind);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(resp.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("unknown kind")));
        QJsonObject noText;
        noText[QStringLiteral("kind")] = QStringLiteral("sql");
        resp = call(s, 47, QStringLiteral("format_text"), noText);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        // MUST NOT touch any buffer.
        QCOMPARE(m_fakeTabs[0].text, before0);
    }

    void list_notes_scans_root_excluding_trash() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString root = dir.path();
        const QString notePath =
            writeNote(root + QStringLiteral("/Inbox/20260101-1200-team-sync.html"),
                      QStringLiteral("Team Sync"),
                      QStringLiteral("agenda items and decisions"));
        QVERIFY(!notePath.isEmpty());
        QVERIFY(!writeNote(root + QStringLiteral("/20260102-0900-noter-02.html"),
                           QStringLiteral("Second Note"),
                           QStringLiteral("more body")).isEmpty());
        // Trash + sidecar files must never appear.
        QVERIFY(!writeNote(root + QStringLiteral("/Trash/gone.html"),
                           QStringLiteral("Trashed"),
                           QStringLiteral("deleted")).isEmpty());
        {
            QFile f(root + QStringLiteral("/Inbox/x.html.bak1"));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("<html></html>");
        }
        m_notesRoot = root;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject resp = call(s, 48, QStringLiteral("list_notes"));
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonArray notes = resp.value(QLatin1String("result"))
                                     .toObject()
                                     .value(QLatin1String("notes"))
                                     .toArray();
        QCOMPARE(notes.size(), 2);
        bool sawTeamSync = false;
        for (const QJsonValue &v : notes) {
            const QJsonObject n = v.toObject();
            const QString file = n.value(QLatin1String("file")).toString();
            QVERIFY(!file.contains(QLatin1String("/Trash/")));
            QVERIFY(!n.value(QLatin1String("modified_iso")).toString()
                         .isEmpty());
            QVERIFY(!n.value(QLatin1String("title")).toString().isEmpty());
            if (n.value(QLatin1String("title")).toString() ==
                QLatin1String("Team Sync"))
                sawTeamSync = true;
        }
        QVERIFY(sawTeamSync);
        // No Noter root configured → empty list, not an error.
        m_notesRoot.clear();
        resp = call(s, 49, QStringLiteral("list_notes"));
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("notes"))
                     .toArray()
                     .size(),
                 0);
    }

    // v0.1.133 — a Noter root the OS will not let us open (macOS privacy
    // control, chmod 000) must be an error, not {"notes": []}. An absent or
    // empty root stays a plain empty success.
    void list_notes_reports_unreadable_root() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);

        m_notesRoot = dir.path() + QStringLiteral("/absent");
        QJsonObject resp = call(s, 60, QStringLiteral("list_notes"));
        QVERIFY2(resp.value(QLatin1String("ok")).toBool(), "absent root is not an error");
        QVERIFY(!QFileInfo::exists(m_notesRoot));   // and nothing was created

        const QString root = dir.path() + QStringLiteral("/Noter");
        QVERIFY(QDir().mkpath(root));
        m_notesRoot = root;
        resp = call(s, 61, QStringLiteral("list_notes"));
        QVERIFY2(resp.value(QLatin1String("ok")).toBool(), "empty root is not an error");

#ifndef Q_OS_WIN
        const QString notePath =
            writeNote(root + QStringLiteral("/Inbox/20260101-1200-locked.html"),
                      QStringLiteral("Locked"), QStringLiteral("body"));
        QVERIFY(!notePath.isEmpty());
        const QFileDevice::Permissions saved = QFile(root).permissions();
        QVERIFY(QFile(root).setPermissions(QFileDevice::Permissions()));
        auto restore = qScopeGuard([&] { QFile(root).setPermissions(saved); });
        // Prove the root really is unreadable (root/CAP_DAC_OVERRIDE bypasses).
        if (!QDir(root).entryList(QDir::AllEntries | QDir::NoDotAndDotDot).isEmpty())
            QSKIP("directory still readable after chmod 000 (running as root?)");

        resp = call(s, 62, QStringLiteral("list_notes"));
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        const QString err = resp.value(QLatin1String("error")).toString();
        QVERIFY2(err.contains(QLatin1String("The system blocked access to the Noter folder")),
                 qPrintable(err));
        QVERIFY2(err.contains(QDir::toNativeSeparators(root)), qPrintable(err));

        QJsonObject args;
        args[QStringLiteral("file")] = notePath;
        resp = call(s, 63, QStringLiteral("read_note"), args);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QVERIFY2(resp.value(QLatin1String("error")).toString().contains(
                     QLatin1String("The system blocked access to the Noter folder")),
                 qPrintable(resp.value(QLatin1String("error")).toString()));
#endif
        m_notesRoot.clear();
    }

    void read_note_plaintext_and_containment() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString root = dir.path();
        const QString notePath =
            writeNote(root + QStringLiteral("/Inbox/20260101-1200-team-sync.html"),
                      QStringLiteral("Team Sync"),
                      QStringLiteral("agenda items and decisions"));
        QVERIFY(!notePath.isEmpty());
        m_notesRoot = root;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("file")] = notePath;
        QJsonObject resp = call(s, 50, QStringLiteral("read_note"), args);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonObject r = resp.value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("title")).toString(),
                 QStringLiteral("Team Sync"));
        const QString text = r.value(QLatin1String("text")).toString();
        QVERIFY(text.contains(QLatin1String("agenda items and decisions")));
        QVERIFY(!text.contains(QLatin1Char('<'))); // tags stripped
        // Containment: a .html OUTSIDE the notes root is refused.
        QTemporaryDir outside;
        QVERIFY(outside.isValid());
        const QString stray = outside.path() + QStringLiteral("/evil.html");
        {
            QFile f(stray);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("<html><body>secret</body></html>");
        }
        QJsonObject bad;
        bad[QStringLiteral("file")] = stray;
        resp = call(s, 51, QStringLiteral("read_note"), bad);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(resp.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("not a note file")));
        // Nonexistent file and missing arg also fail.
        bad[QStringLiteral("file")] = root + QStringLiteral("/Inbox/nope.html");
        resp = call(s, 52, QStringLiteral("read_note"), bad);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        resp = call(s, 53, QStringLiteral("read_note"));
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
    }

    void read_note_caps_at_2mb() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString root = dir.path();
        const QString big = root + QStringLiteral("/Inbox/huge.html");
        QDir().mkpath(root + QStringLiteral("/Inbox"));
        {
            QFile f(big);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("<html><body>");
            const QByteArray filler(1024, 'x');
            for (int i = 0; i < 2 * 1024 + 64; ++i) f.write(filler); // > 2 MB
            f.write("</body></html>");
        }
        m_notesRoot = root;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("file")] = big;
        const QJsonObject resp = call(s, 54, QStringLiteral("read_note"),
                                      args);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(resp.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("too large")));
    }

    // ── v0.1.118 WRITE tier — human-approval-gated verbs ─────────────

    void insert_text_approve_applies_mutation() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("text")] = QStringLiteral("XYZ-");
        args[QStringLiteral("tab_index")] = 0;
        args[QStringLiteral("line")] = 1;
        args[QStringLiteral("col")] = 1;
        sendRequest(s, 60, QStringLiteral("insert_text"), args);
        QFrame *card = waitForCard();
        QVERIFY(card);
        auto *desc = card->findChild<QLabel *>(
            QStringLiteral("mcpApprovalDesc"));
        QVERIFY(desc);
        VERIFY_CARD_WORDING(desc->text().contains(
            QLatin1String("AI tool (MCP) requests")));
        VERIFY_CARD_WORDING(desc->text().contains(
            QLatin1String("insert 4 chars into 'notes.txt'")));
        // R17: inserted text is previewed whole, in the scrollable box.
        auto *prev = card->findChild<QPlainTextEdit *>(
            QStringLiteral("mcpApprovalPreviewFull"));
        QVERIFY(prev);
        QVERIFY(prev->toPlainText().contains(QLatin1String("XYZ-")));
        // Held: no response, no mutation until the human decides.
        QTest::qWait(150);
        QVERIFY(!s.canReadLine());
        QVERIFY(!m_fakeTabs[0].text.startsWith(QLatin1String("XYZ-")));
        // The card is focus-neutral: it must never steal the editor's keys.
        QCOMPARE(card->focusPolicy(), Qt::NoFocus);
        auto *approve = card->findChild<QPushButton *>(
            QStringLiteral("mcpApproveBtn"));
        auto *deny = card->findChild<QPushButton *>(
            QStringLiteral("mcpDenyBtn"));
        QVERIFY(approve);
        QVERIFY(deny);
        QCOMPARE(approve->focusPolicy(), Qt::NoFocus);
        QCOMPARE(deny->focusPolicy(), Qt::NoFocus);
        approve->click();
        const QJsonObject resp = readObj(s);
        QCOMPARE(resp.value(QLatin1String("id")).toInt(), 60);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("tab_index"))
                     .toInt(),
                 0);
        QVERIFY(m_fakeTabs[0].text.startsWith(
            QLatin1String("XYZ-hello world")));
        QVERIFY(waitForCardGone());
    }

    void insert_text_deny_leaves_buffer_untouched() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QString before = m_fakeTabs[0].text;
        QJsonObject args;
        args[QStringLiteral("text")] = QStringLiteral("nope");
        args[QStringLiteral("tab_index")] = 0;
        sendRequest(s, 61, QStringLiteral("insert_text"), args);
        QFrame *card = waitForCard();
        QVERIFY(card);
        auto *desc = card->findChild<QLabel *>(
            QStringLiteral("mcpApprovalDesc"));
        QVERIFY(desc);
        VERIFY_CARD_WORDING(desc->text().contains(QLatin1String("at the cursor")));
        auto *deny = card->findChild<QPushButton *>(
            QStringLiteral("mcpDenyBtn"));
        QVERIFY(deny);
        deny->click();
        const QJsonObject resp = readObj(s);
        QCOMPARE(resp.value(QLatin1String("id")).toInt(), 61);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(resp.value(QLatin1String("error")).toString(),
                 QStringLiteral("denied by user"));
        QCOMPARE(m_fakeTabs[0].text, before);
        QVERIFY(waitForCardGone());
    }

    void insert_text_missing_text_fails_without_card() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QJsonObject resp = call(s, 62, QStringLiteral("insert_text"));
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(!resp.value(QLatin1String("error")).toString().isEmpty());
        QTest::qWait(100);
        QVERIFY(!findCard());
    }

    void replace_selection_approve_and_no_selection() {
        m_selection = QStringLiteral("hello");
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("text")] = QStringLiteral("goodbye");
        args[QStringLiteral("tab_index")] = 0;
        sendRequest(s, 63, QStringLiteral("replace_selection"), args);
        QFrame *card = waitForCard();
        QVERIFY(card);
        auto *desc = card->findChild<QLabel *>(
            QStringLiteral("mcpApprovalDesc"));
        QVERIFY(desc);
        VERIFY_CARD_WORDING(desc->text().contains(
            QLatin1String("replace the selection in 'notes.txt'")));
        auto *approve = card->findChild<QPushButton *>(
            QStringLiteral("mcpApproveBtn"));
        QVERIFY(approve);
        approve->click();
        const QJsonObject resp = readObj(s);
        QCOMPARE(resp.value(QLatin1String("id")).toInt(), 63);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QVERIFY(m_fakeTabs[0].text.startsWith(
            QLatin1String("goodbye world")));
        QVERIFY(waitForCardGone());
        // No selection left → fails fast, and NO card ever appears.
        const QJsonObject bad = call(s, 64,
                                     QStringLiteral("replace_selection"),
                                     args);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(bad.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("no selection")));
        QTest::qWait(100);
        QVERIFY(!findCard());
    }

    void apply_edit_first_all_and_no_match() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        // First occurrence only.
        QJsonObject args;
        args[QStringLiteral("find")] = QStringLiteral("l");
        args[QStringLiteral("replace")] = QStringLiteral("L");
        args[QStringLiteral("tab_index")] = 0;
        sendRequest(s, 65, QStringLiteral("apply_edit"), args);
        QFrame *card = waitForCardContaining(QStringLiteral("the first"));
        QVERIFY(card);
        auto *approve = card->findChild<QPushButton *>(
            QStringLiteral("mcpApproveBtn"));
        QVERIFY(approve);
        approve->click();
        QJsonObject resp = readObj(s);
        QCOMPARE(resp.value(QLatin1String("id")).toInt(), 65);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("count"))
                     .toInt(),
                 1);
        QVERIFY(m_fakeTabs[0].text.startsWith(QLatin1String("heLlo")));
        // Every occurrence. Text is now
        // "heLlo world\nSecond Line with Needle\n" → three 'o's.
        QJsonObject allArgs;
        allArgs[QStringLiteral("find")] = QStringLiteral("o");
        allArgs[QStringLiteral("replace")] = QStringLiteral("0");
        allArgs[QStringLiteral("all")] = true;
        allArgs[QStringLiteral("tab_index")] = 0;
        sendRequest(s, 66, QStringLiteral("apply_edit"), allArgs);
        card = waitForCardContaining(QStringLiteral("every"), card);
        QVERIFY(card);
        approve = card->findChild<QPushButton *>(
            QStringLiteral("mcpApproveBtn"));
        QVERIFY(approve);
        approve->click();
        resp = readObj(s);
        QCOMPARE(resp.value(QLatin1String("id")).toInt(), 66);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("count"))
                     .toInt(),
                 3);
        QVERIFY(!m_fakeTabs[0].text.contains(QLatin1Char('o')));
        QVERIFY(waitForCardGone());
        // No match → fails fast, no card, no human bothered.
        QJsonObject miss;
        miss[QStringLiteral("find")] = QStringLiteral("zzz-not-here");
        miss[QStringLiteral("replace")] = QStringLiteral("x");
        miss[QStringLiteral("tab_index")] = 0;
        const QJsonObject bad = call(s, 67, QStringLiteral("apply_edit"),
                                     miss);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(bad.value(QLatin1String("error")).toString(),
                 QStringLiteral("no match"));
        QTest::qWait(100);
        QVERIFY(!findCard());
    }

    void save_tab_approve_and_untitled_refusal() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("tab_index")] = 0;
        sendRequest(s, 68, QStringLiteral("save_tab"), args);
        QFrame *card = waitForCard();
        QVERIFY(card);
        auto *desc = card->findChild<QLabel *>(
            QStringLiteral("mcpApprovalDesc"));
        QVERIFY(desc);
        // v0.1.121 (issue #4): the card names the exact destination path.
        VERIFY_CARD_WORDING(desc->text().contains(
            QStringLiteral("save 'notes.txt' to %1")
                .arg(QDir::toNativeSeparators(
                    QStringLiteral("/fake/notes.txt")))));
        auto *prev = card->findChild<QLabel *>(
            QStringLiteral("mcpApprovalPreview"));
        QVERIFY(prev);
        QCOMPARE(prev->text(),
                 QDir::toNativeSeparators(QStringLiteral("/fake/notes.txt")));
        auto *approve = card->findChild<QPushButton *>(
            QStringLiteral("mcpApproveBtn"));
        QVERIFY(approve);
        approve->click();
        const QJsonObject resp = readObj(s);
        QCOMPARE(resp.value(QLatin1String("id")).toInt(), 68);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonObject saveResult =
            resp.value(QLatin1String("result")).toObject();
        QCOMPARE(saveResult.value(QLatin1String("saved")).toBool(), true);
        QCOMPARE(saveResult.value(QLatin1String("path")).toString(),
                 QDir::toNativeSeparators(QStringLiteral("/fake/notes.txt")));
        QCOMPARE(m_savedTabs, QVector<int>{0});
        QVERIFY(waitForCardGone());
        // Untitled tab, no path: refused up front — no card.
        QJsonObject untitled;
        untitled[QStringLiteral("tab_index")] = 1;
        const QJsonObject bad = call(s, 69, QStringLiteral("save_tab"),
                                     untitled);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(bad.value(QLatin1String("error")).toString(),
                 QStringLiteral("save_tab needs a path: this tab has never "
                                "been saved (pass \"path\")"));
        QTest::qWait(100);
        QVERIFY(!findCard());
        QCOMPARE(m_savedTabs.size(), 1);
    }

    // v0.1.121 (issue #4): save_tab with an explicit absolute path is a
    // "Save As": the card shows the destination and, on Approve, the tab
    // adopts the new path.
    void save_tab_with_path_persists() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString dest = dir.path() + QStringLiteral("/exported.txt");
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("tab_index")] = 1; // the untitled tab
        args[QStringLiteral("path")] = dest;
        sendRequest(s, 220, QStringLiteral("save_tab"), args);
        QFrame *card = waitForCard();
        QVERIFY(card);
        auto *desc = card->findChild<QLabel *>(
            QStringLiteral("mcpApprovalDesc"));
        QVERIFY(desc);
        // Fresh path (does not exist yet) → no OVERWRITE flag, but the exact
        // destination is shown.
        QVERIFY(!desc->text().contains(QLatin1String("OVERWRITE")));
        QVERIFY(desc->text().contains(QDir::toNativeSeparators(dest)));
        auto *approve = card->findChild<QPushButton *>(
            QStringLiteral("mcpApproveBtn"));
        QVERIFY(approve);
        approve->click();
        const QJsonObject resp = readObj(s);
        QCOMPARE(resp.value(QLatin1String("id")).toInt(), 220);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        QCOMPARE(resp.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("path"))
                     .toString(),
                 QDir::toNativeSeparators(dest));
        QCOMPARE(m_savedAsPath, dest);
        QCOMPARE(m_fakeTabs[1].path, dest); // the tab adopted the new path
        QVERIFY(waitForCardGone());
    }

    // v0.1.121 (issue #4): a relative path is rejected BEFORE any card.
    void save_tab_rejects_relative_path() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("tab_index")] = 0;
        args[QStringLiteral("path")] = QStringLiteral("relative/out.txt");
        const QJsonObject resp =
            call(s, 221, QStringLiteral("save_tab"), args);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(resp.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("must be absolute")));
        QTest::qWait(100);
        QVERIFY(!findCard());
        QVERIFY(m_savedAsPath.isEmpty());
    }

    void approval_times_out_to_deny() {
        m_bridge->setApprovalTimeoutMs(200);
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QString before = m_fakeTabs[0].text;
        QJsonObject args;
        args[QStringLiteral("text")] = QStringLiteral("late");
        args[QStringLiteral("tab_index")] = 0;
        sendRequest(s, 70, QStringLiteral("insert_text"), args);
        QVERIFY(waitForCard());
        // Nobody clicks: the timeout auto-denies.
        const QJsonObject resp = readObj(s);
        QCOMPARE(resp.value(QLatin1String("id")).toInt(), 70);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(resp.value(QLatin1String("error")).toString(),
                 QStringLiteral("approval timed out"));
        QCOMPARE(m_fakeTabs[0].text, before);
        QVERIFY(waitForCardGone());
    }

    void disconnect_while_pending_dismisses_card() {
        const QString before = m_fakeTabs[0].text;
        {
            QLocalSocket s;
            QVERIFY(connectClient(s));
            readGreeting(s);
            QJsonObject args;
            args[QStringLiteral("text")] = QStringLiteral("ghost");
            args[QStringLiteral("tab_index")] = 0;
            sendRequest(s, 71, QStringLiteral("insert_text"), args);
            QVERIFY(waitForCard());
            s.abort(); // peer vanishes while the card is on screen
        }
        QVERIFY(waitForCardGone());
        QCOMPARE(m_fakeTabs[0].text, before); // nothing executed
        // The bridge still serves a fresh client afterwards.
        QLocalSocket s2;
        QVERIFY(connectClient(s2));
        readGreeting(s2);
        const QJsonObject resp = call(s2, 72,
                                      QStringLiteral("list_open_tabs"));
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
    }

    void approvals_queue_fifo_one_card_at_a_time() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject first;
        first[QStringLiteral("text")] = QStringLiteral("first");
        first[QStringLiteral("tab_index")] = 0;
        sendRequest(s, 73, QStringLiteral("insert_text"), first);
        QJsonObject second;
        second[QStringLiteral("text")] = QStringLiteral("second");
        second[QStringLiteral("tab_index")] = 0;
        sendRequest(s, 74, QStringLiteral("insert_text"), second);
        // FIFO: the first request's card shows first — and alone.
        QFrame *card = waitForCardContaining(QStringLiteral("5 chars"));
        QVERIFY(card);
        int visibleCards = 0;
        const auto cards = m_hostWindow->findChildren<QFrame *>(
            QStringLiteral("mcpApprovalCard"));
        for (QFrame *c : cards)
            if (c->isVisible()) ++visibleCards;
        QCOMPARE(visibleCards, 1);
        auto *approve = card->findChild<QPushButton *>(
            QStringLiteral("mcpApproveBtn"));
        QVERIFY(approve);
        approve->click();
        QJsonObject resp = readObj(s);
        QCOMPARE(resp.value(QLatin1String("id")).toInt(), 73);
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        // The second card follows automatically; deny it.
        card = waitForCardContaining(QStringLiteral("6 chars"), card);
        QVERIFY(card);
        auto *deny = card->findChild<QPushButton *>(
            QStringLiteral("mcpDenyBtn"));
        QVERIFY(deny);
        deny->click();
        resp = readObj(s);
        QCOMPARE(resp.value(QLatin1String("id")).toInt(), 74);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(resp.value(QLatin1String("error")).toString(),
                 QStringLiteral("denied by user"));
        QVERIFY(m_fakeTabs[0].text.contains(QLatin1String("first")));
        QVERIFY(!m_fakeTabs[0].text.contains(QLatin1String("second")));
    }

    void read_verbs_bypass_approval_gate() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("text")] = QStringLiteral("hold");
        args[QStringLiteral("tab_index")] = 0;
        sendRequest(s, 75, QStringLiteral("insert_text"), args);
        QVERIFY(waitForCard());
        // A read verb on the SAME socket answers immediately while the
        // write sits behind the card.
        const QJsonObject read = call(s, 76,
                                      QStringLiteral("list_open_tabs"));
        QCOMPARE(read.value(QLatin1String("id")).toInt(), 76);
        QVERIFY(read.value(QLatin1String("ok")).toBool());
        QVERIFY(findCard()); // still pending
        auto *deny = findCard()->findChild<QPushButton *>(
            QStringLiteral("mcpDenyBtn"));
        QVERIFY(deny);
        deny->click();
        const QJsonObject resp = readObj(s);
        QCOMPARE(resp.value(QLatin1String("id")).toInt(), 75);
        QCOMPARE(resp.value(QLatin1String("ok")).toBool(), false);
    }

    // ══ v0.1.119 depth wave ═══════════════════════════════════════════

    void list_reminders_buckets_and_empty() {
        // No reminders → ok, empty array (documented, never an error).
        {
            QLocalSocket s;
            QVERIFY(connectClient(s));
            readGreeting(s);
            const QJsonObject resp =
                call(s, 100, QStringLiteral("list_reminders"));
            QVERIFY(resp.value(QLatin1String("ok")).toBool());
            QCOMPARE(resp.value(QLatin1String("result"))
                         .toObject()
                         .value(QLatin1String("reminders"))
                         .toArray()
                         .size(),
                     0);
        }
        // One reminder per bucket; the bridge computes the bucket itself.
        const QDateTime now = QDateTime::currentDateTime();
        auto add = [this](const QString &file, const QString &title,
                          const QDateTime &due) {
            QJsonObject o;
            o[QStringLiteral("note_file")] = file;
            o[QStringLiteral("note_title")] = title;
            o[QStringLiteral("due_iso")] = due.toUTC().toString(Qt::ISODate);
            m_reminders.append(o);
        };
        add(QStringLiteral("/n/a.html"), QStringLiteral("OverdueOne"),
            QDateTime(QDate(2000, 1, 1), QTime(9, 0)));
        add(QStringLiteral("/n/b.html"), QStringLiteral("TodayOne"),
            QDateTime(now.date(), QTime(23, 59, 59)));
        add(QStringLiteral("/n/c.html"), QStringLiteral("WeekOne"),
            now.addDays(3));
        add(QStringLiteral("/n/d.html"), QStringLiteral("LaterOne"),
            now.addDays(400));
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QJsonObject resp =
            call(s, 101, QStringLiteral("list_reminders"));
        QVERIFY(resp.value(QLatin1String("ok")).toBool());
        const QJsonArray rem = resp.value(QLatin1String("result"))
                                   .toObject()
                                   .value(QLatin1String("reminders"))
                                   .toArray();
        QCOMPARE(rem.size(), 4);
        auto bucketOf = [&](const QString &title) -> QString {
            for (const QJsonValue &v : rem) {
                const QJsonObject o = v.toObject();
                if (o.value(QLatin1String("note_title")).toString() == title)
                    return o.value(QLatin1String("bucket")).toString();
            }
            return QString();
        };
        for (const QJsonValue &v : rem) {
            const QJsonObject o = v.toObject();
            QVERIFY(!o.value(QLatin1String("note_file")).toString().isEmpty());
            QVERIFY(!o.value(QLatin1String("due_iso")).toString().isEmpty());
        }
        QCOMPARE(bucketOf(QStringLiteral("OverdueOne")),
                 QStringLiteral("Overdue"));
        QCOMPARE(bucketOf(QStringLiteral("TodayOne")),
                 QStringLiteral("Today"));
        QCOMPARE(bucketOf(QStringLiteral("WeekOne")),
                 QStringLiteral("This week"));
        QCOMPARE(bucketOf(QStringLiteral("LaterOne")),
                 QStringLiteral("Later"));
    }

    void git_verbs_route_args() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        auto out = [](const QJsonObject &r) {
            return r.value(QLatin1String("result"))
                .toObject()
                .value(QLatin1String("output"))
                .toString();
        };
        QJsonObject r = call(s, 110, QStringLiteral("git_status"));
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QVERIFY(out(r).contains(QLatin1String("git-status")));
        QJsonObject dargs;
        dargs[QStringLiteral("path")] = QStringLiteral("src/x.cpp");
        r = call(s, 111, QStringLiteral("git_diff"), dargs);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QVERIFY(out(r).contains(QLatin1String("git-diff")));
        QVERIFY(out(r).contains(QLatin1String("path=src/x.cpp")));
        QJsonObject largs;
        largs[QStringLiteral("limit")] = 5;
        r = call(s, 112, QStringLiteral("git_log"), largs);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QVERIFY(out(r).contains(QLatin1String("git-log")));
        QVERIFY(out(r).contains(QLatin1String("limit=5")));
        QJsonObject sargs;
        sargs[QStringLiteral("ref")] = QStringLiteral("HEAD~2");
        r = call(s, 113, QStringLiteral("git_show"), sargs);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QVERIFY(out(r).contains(QLatin1String("ref=HEAD~2")));
        r = call(s, 114, QStringLiteral("git_branch"));
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QVERIFY(out(r).contains(QLatin1String("git-branch")));
    }

    void git_error_surfaces() {
        m_gitFail = true;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QJsonObject r = call(s, 115, QStringLiteral("git_status"));
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("not_a_repo")));
    }

    void git_output_caps_at_256kb() {
        m_gitHuge = true;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QJsonObject r = call(s, 116, QStringLiteral("git_log"));
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        const QJsonObject res = r.value(QLatin1String("result")).toObject();
        QCOMPARE(res.value(QLatin1String("truncated")).toBool(), true);
        const QString o = res.value(QLatin1String("output")).toString();
        QVERIFY(o.contains(QLatin1String("truncated at 256 KB")));
        QVERIFY(o.size() <= 256 * 1024 + 64);
    }

    void validate_npd_source_valid_and_invalid() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject good;
        good[QStringLiteral("source")] =
            QStringLiteral("node a (Start)\nnode b [Process]\n");
        QJsonObject r = call(s, 120, QStringLiteral("validate_npd"), good);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QJsonObject res = r.value(QLatin1String("result")).toObject();
        QCOMPARE(res.value(QLatin1String("valid")).toBool(), true);
        QCOMPARE(res.value(QLatin1String("errors")).toArray().size(), 0);
        // An icon node without a ':name' is a parse error (real parser rule).
        QJsonObject bad;
        bad[QStringLiteral("source")] =
            QStringLiteral("node a (Start)\nicon x \"NoColon\"\n");
        r = call(s, 121, QStringLiteral("validate_npd"), bad);
        QVERIFY(r.value(QLatin1String("ok")).toBool()); // verb itself succeeds
        res = r.value(QLatin1String("result")).toObject();
        QCOMPARE(res.value(QLatin1String("valid")).toBool(), false);
        const QJsonArray errs = res.value(QLatin1String("errors")).toArray();
        QVERIFY(errs.size() >= 1);
        const QJsonObject e0 = errs.at(0).toObject();
        QVERIFY(e0.contains(QLatin1String("line")));
        QVERIFY(e0.value(QLatin1String("line")).toInt() >= 1);
        QVERIFY(!e0.value(QLatin1String("message")).toString().isEmpty());
    }

    // Reported from v0.1.134: `(a) -> [b` came back valid:true. The error must
    // carry the line AND the column of the unclosed '[' (the tool description
    // promises both), and older line-only errors keep column 0.
    void validate_npd_unclosed_bracket_has_line_and_column() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("source")] = QStringLiteral("diagram flow\n(a) -> [b");
        QJsonObject r = call(s, 126, QStringLiteral("validate_npd"), a);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QJsonObject res = r.value(QLatin1String("result")).toObject();
        QCOMPARE(res.value(QLatin1String("valid")).toBool(), false);
        QJsonArray errs = res.value(QLatin1String("errors")).toArray();
        QCOMPARE(errs.size(), 1);
        QCOMPARE(errs.at(0).toObject().value(QLatin1String("line")).toInt(), 2);
        QCOMPARE(errs.at(0).toObject().value(QLatin1String("column")).toInt(), 8);
        QVERIFY(errs.at(0).toObject().value(QLatin1String("message")).toString()
                    .startsWith(QLatin1String("unclosed '['")));
        // A line-level error has no column to point at: 0, never a guess.
        a[QStringLiteral("source")] = QStringLiteral("diagram blob\n");
        r = call(s, 127, QStringLiteral("validate_npd"), a);
        errs = r.value(QLatin1String("result")).toObject()
                   .value(QLatin1String("errors")).toArray();
        QCOMPARE(errs.size(), 1);
        QCOMPARE(errs.at(0).toObject().value(QLatin1String("line")).toInt(), 1);
        QCOMPARE(errs.at(0).toObject().value(QLatin1String("column")).toInt(), 0);
        QVERIFY(errs.at(0).toObject().value(QLatin1String("message")).toString()
                    .startsWith(QLatin1String("unknown diagram type")));
    }

    void validate_npd_by_tab_and_bad_args() {
        m_fakeTabs.append({QStringLiteral("chart.npd"), QString(),
                           QStringLiteral("node a (Start)\n"), false,
                           QStringLiteral("Plain Text"), true});
        const int di = m_fakeTabs.size() - 1;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject args;
        args[QStringLiteral("tab_index")] = di;
        QJsonObject r = call(s, 122, QStringLiteral("validate_npd"), args);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(r.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("valid"))
                     .toBool(),
                 true);
        // Non-diagram tab → error.
        QJsonObject nd;
        nd[QStringLiteral("tab_index")] = 0;
        r = call(s, 123, QStringLiteral("validate_npd"), nd);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("not a diagram")));
        // Out of range.
        QJsonObject oob;
        oob[QStringLiteral("tab_index")] = 99;
        r = call(s, 124, QStringLiteral("validate_npd"), oob);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        // Neither source nor tab_index.
        r = call(s, 125, QStringLiteral("validate_npd"));
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("missing source, tab_id or tab_index")));
    }

    void run_sql_select_and_engine() {
        m_sqlRows = 3;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("sql")] = QStringLiteral("SELECT id, name FROM t");
        QJsonObject r = call(s, 130, QStringLiteral("run_sql"), a);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QJsonObject res = r.value(QLatin1String("result")).toObject();
        QCOMPARE(res.value(QLatin1String("columns")).toArray().size(), 2);
        QCOMPARE(res.value(QLatin1String("rows")).toArray().size(), 3);
        QCOMPARE(res.value(QLatin1String("truncated")).toBool(), false);
        QCOMPARE(res.value(QLatin1String("engine")).toString(),
                 QStringLiteral("sqlite"));
        // csv_path → duckdb engine reported.
        a[QStringLiteral("csv_path")] = QStringLiteral("/tmp/data.csv");
        r = call(s, 131, QStringLiteral("run_sql"), a);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(r.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("engine"))
                     .toString(),
                 QStringLiteral("duckdb"));
    }

    void run_sql_rejects_non_readonly() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QStringList bad = {
            QStringLiteral("UPDATE t SET x=1"),
            QStringLiteral("DELETE FROM t"),
            QStringLiteral("WITH c AS (SELECT 1) DELETE FROM t"), // WITH-DML trap
            QStringLiteral("DROP TABLE t"),
        };
        int id = 140;
        for (const QString &q : bad) {
            QJsonObject a;
            a[QStringLiteral("sql")] = q;
            const QJsonObject r = call(s, id++, QStringLiteral("run_sql"), a);
            QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
            QVERIFY(!r.value(QLatin1String("error")).toString().isEmpty());
        }
        // Missing sql.
        const QJsonObject miss = call(s, id++, QStringLiteral("run_sql"));
        QCOMPARE(miss.value(QLatin1String("ok")).toBool(), false);
    }

    void run_sql_caps_at_200_rows() {
        m_sqlRows = 250;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("sql")] = QStringLiteral("SELECT * FROM big");
        const QJsonObject r = call(s, 150, QStringLiteral("run_sql"), a);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        const QJsonObject res = r.value(QLatin1String("result")).toObject();
        QCOMPARE(res.value(QLatin1String("rows")).toArray().size(), 200);
        QCOMPARE(res.value(QLatin1String("truncated")).toBool(), true);
    }

    // Per-cell char cap: a single cell longer than kMaxSqlCells (1024) is
    // truncated with a marker, so one cell can't exfiltrate a whole file.
    void run_sql_caps_cell_length() {
        m_sqlRows = 1;
        m_sqlCellLen = 5000;   // > 1024
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("sql")] = QStringLiteral("SELECT * FROM big");
        const QJsonObject r = call(s, 151, QStringLiteral("run_sql"), a);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        const QJsonObject res = r.value(QLatin1String("result")).toObject();
        const QJsonArray rows = res.value(QLatin1String("rows")).toArray();
        QCOMPARE(rows.size(), 1);
        const QString cell = rows.at(0).toArray().at(1).toString();
        QVERIFY2(cell.size() < 5000, "cell was not truncated");
        QVERIFY2(cell.endsWith(QStringLiteral("[truncated]")),
                 "truncation marker missing");
        // 1024 kept chars + ellipsis + "[truncated]".
        QCOMPARE(cell.size(), 1024 + 1 + int(qstrlen("[truncated]")));
        QVERIFY(res.value(QLatin1String("truncated")).toBool());
    }

    void open_note_and_containment() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        m_notesRoot = dir.path();
        const QString note =
            writeNote(dir.path() + QStringLiteral("/Inbox/a.html"),
                      QStringLiteral("Alpha"), QStringLiteral("body"));
        QVERIFY(!note.isEmpty());
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("file")] = note;
        QJsonObject r = call(s, 160, QStringLiteral("open_note"), a);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(r.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("opened"))
                     .toBool(),
                 true);
        QCOMPARE(m_openedNote, QFileInfo(note).canonicalFilePath());
        // Escape outside root → rejected, host untouched.
        QTemporaryDir outside;
        QVERIFY(outside.isValid());
        const QString stray = outside.path() + QStringLiteral("/evil.html");
        {
            QFile f(stray);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("<html></html>");
        }
        m_openedNote.clear();
        QJsonObject bad;
        bad[QStringLiteral("file")] = stray;
        r = call(s, 161, QStringLiteral("open_note"), bad);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("not a note file")));
        QVERIFY(m_openedNote.isEmpty());
        // Missing file arg.
        r = call(s, 162, QStringLiteral("open_note"));
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
    }

    void create_note_approve_and_validation() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("title")] = QStringLiteral("Meeting X");
        a[QStringLiteral("body")] = QStringLiteral("line one\nline two");
        sendRequest(s, 170, QStringLiteral("create_note"), a);
        QFrame *card = waitForCard();
        QVERIFY(card);
        auto *desc =
            card->findChild<QLabel *>(QStringLiteral("mcpApprovalDesc"));
        QVERIFY(desc);
        VERIFY_CARD_WORDING(desc->text().contains(
            QLatin1String("create note 'Meeting X'")));
        VERIFY_CARD_WORDING(desc->text().contains(QLatin1String("chars)")));
        // Held: no response, no host mutation until Approve.
        QTest::qWait(120);
        QVERIFY(!s.canReadLine());
        QVERIFY(m_lastCreatedTitle.isEmpty());
        card->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"))->click();
        const QJsonObject r = readObj(s);
        QCOMPARE(r.value(QLatin1String("id")).toInt(), 170);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        const QJsonObject res = r.value(QLatin1String("result")).toObject();
        QCOMPARE(res.value(QLatin1String("title")).toString(),
                 QStringLiteral("Meeting X"));
        QVERIFY(!res.value(QLatin1String("file")).toString().isEmpty());
        QCOMPARE(m_lastCreatedTitle, QStringLiteral("Meeting X"));
        QCOMPARE(m_lastCreatedBody, QStringLiteral("line one\nline two"));
        QVERIFY(waitForCardGone());
        // Missing title → fails fast, NO card.
        QJsonObject noTitle;
        noTitle[QStringLiteral("body")] = QStringLiteral("x");
        const QJsonObject bad =
            call(s, 171, QStringLiteral("create_note"), noTitle);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
        QTest::qWait(80);
        QVERIFY(!findCard());
    }

    void append_note_approve_deny_escape() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        m_notesRoot = dir.path();
        const QString note =
            writeNote(dir.path() + QStringLiteral("/Inbox/n.html"),
                      QStringLiteral("NoteA"), QStringLiteral("b"));
        QVERIFY(!note.isEmpty());
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("file")] = note;
        a[QStringLiteral("text")] = QStringLiteral("appended text"); // 13 chars
        sendRequest(s, 180, QStringLiteral("append_note"), a);
        QFrame *card = waitForCard();
        QVERIFY(card);
        auto *desc =
            card->findChild<QLabel *>(QStringLiteral("mcpApprovalDesc"));
        QVERIFY(desc);
        VERIFY_CARD_WORDING(desc->text().contains(
            QLatin1String("append 13 chars to 'NoteA'")));
        card->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"))->click();
        const QJsonObject r = readObj(s);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(m_appendedText, QStringLiteral("appended text"));
        QCOMPARE(m_appendedTo, QFileInfo(note).canonicalFilePath());
        QVERIFY(waitForCardGone());
        // Escape → rejected, NO card, host untouched.
        QTemporaryDir outside;
        QVERIFY(outside.isValid());
        const QString stray = outside.path() + QStringLiteral("/e.html");
        {
            QFile f(stray);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("<html></html>");
        }
        m_appendedTo.clear();
        QJsonObject esc;
        esc[QStringLiteral("file")] = stray;
        esc[QStringLiteral("text")] = QStringLiteral("x");
        QJsonObject bad = call(s, 181, QStringLiteral("append_note"), esc);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(bad.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("not a note file")));
        QVERIFY(m_appendedTo.isEmpty());
        QTest::qWait(80);
        QVERIFY(!findCard());
        // Missing text → no card.
        QJsonObject noText;
        noText[QStringLiteral("file")] = note;
        bad = call(s, 182, QStringLiteral("append_note"), noText);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
    }

    void set_reminder_approve_and_validation() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        m_notesRoot = dir.path();
        const QString note =
            writeNote(dir.path() + QStringLiteral("/Inbox/r.html"),
                      QStringLiteral("RemNote"), QStringLiteral("b"));
        QVERIFY(!note.isEmpty());
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QDateTime future = QDateTime::currentDateTime().addDays(2);
        QJsonObject a;
        a[QStringLiteral("file")] = note;
        a[QStringLiteral("due_iso")] = future.toString(Qt::ISODate);
        sendRequest(s, 190, QStringLiteral("set_reminder"), a);
        QFrame *card = waitForCard();
        QVERIFY(card);
        auto *desc =
            card->findChild<QLabel *>(QStringLiteral("mcpApprovalDesc"));
        QVERIFY(desc);
        VERIFY_CARD_WORDING(desc->text().contains(
            QLatin1String("set reminder on 'RemNote' for")));
        card->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"))->click();
        const QJsonObject r = readObj(s);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(m_reminderFile, QFileInfo(note).canonicalFilePath());
        QVERIFY(m_reminderDue.isValid());
        QVERIFY(waitForCardGone());
        // Past due → rejected, no card.
        QJsonObject past;
        past[QStringLiteral("file")] = note;
        past[QStringLiteral("due_iso")] =
            QDateTime::currentDateTime().addDays(-1).toString(Qt::ISODate);
        QJsonObject bad = call(s, 191, QStringLiteral("set_reminder"), past);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(bad.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("future")));
        QTest::qWait(80);
        QVERIFY(!findCard());
        // Invalid due_iso.
        QJsonObject inv;
        inv[QStringLiteral("file")] = note;
        inv[QStringLiteral("due_iso")] = QStringLiteral("not-a-date");
        bad = call(s, 192, QStringLiteral("set_reminder"), inv);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(bad.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("invalid due_iso")));
        // Missing due_iso.
        QJsonObject nod;
        nod[QStringLiteral("file")] = note;
        bad = call(s, 193, QStringLiteral("set_reminder"), nod);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
    }

    void export_diagram_approve_and_validation() {
        m_fakeTabs.append({QStringLiteral("d.npd"), QString(),
                           QStringLiteral("node a (Start)\n"), false,
                           QStringLiteral("Plain Text"), true});
        const int di = m_fakeTabs.size() - 1;
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString outPath = dir.path() + QStringLiteral("/out.png");
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("tab_index")] = di;
        a[QStringLiteral("path")] = outPath;
        a[QStringLiteral("format")] = QStringLiteral("png");
        sendRequest(s, 200, QStringLiteral("export_diagram"), a);
        QFrame *card = waitForCard();
        QVERIFY(card);
        auto *desc =
            card->findChild<QLabel *>(QStringLiteral("mcpApprovalDesc"));
        QVERIFY(desc);
        VERIFY_CARD_WORDING(desc->text().contains(QLatin1String("export 'd.npd' as PNG to")));
        card->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"))->click();
        const QJsonObject r = readObj(s);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(m_exportedFormat, QStringLiteral("png"));
        QCOMPARE(QDir::fromNativeSeparators(m_exportedPath), outPath);
        QVERIFY(waitForCardGone());
        // Non-diagram tab → error, no card.
        QJsonObject nd;
        nd[QStringLiteral("tab_index")] = 0;
        nd[QStringLiteral("path")] = outPath;
        nd[QStringLiteral("format")] = QStringLiteral("png");
        QJsonObject bad = call(s, 201, QStringLiteral("export_diagram"), nd);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(bad.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("not a diagram")));
        // Relative path → error.
        QJsonObject rel;
        rel[QStringLiteral("tab_index")] = di;
        rel[QStringLiteral("path")] = QStringLiteral("out.png");
        rel[QStringLiteral("format")] = QStringLiteral("png");
        bad = call(s, 202, QStringLiteral("export_diagram"), rel);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(bad.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("absolute")));
        // Missing parent directory → error.
        QJsonObject nopar;
        nopar[QStringLiteral("tab_index")] = di;
        nopar[QStringLiteral("path")] =
            dir.path() + QStringLiteral("/nope/out.png");
        nopar[QStringLiteral("format")] = QStringLiteral("png");
        bad = call(s, 203, QStringLiteral("export_diagram"), nopar);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(bad.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("parent directory")));
        // Unsupported format → error.
        QJsonObject badfmt;
        badfmt[QStringLiteral("tab_index")] = di;
        badfmt[QStringLiteral("path")] = outPath;
        badfmt[QStringLiteral("format")] = QStringLiteral("gif");
        bad = call(s, 204, QStringLiteral("export_diagram"), badfmt);
        QCOMPARE(bad.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(bad.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("unsupported format")));
        QTest::qWait(80);
        QVERIFY(!findCard());
    }

    // Approval card flags an overwrite of an existing destination file
    // (display text only — the executed path is unchanged).
    void export_diagram_card_flags_overwrite() {
        m_fakeTabs.append({QStringLiteral("d.npd"), QString(),
                           QStringLiteral("node a (Start)\n"), false,
                           QStringLiteral("Plain Text"), true});
        const int di = m_fakeTabs.size() - 1;
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString outPath = dir.path() + QStringLiteral("/exists.png");
        {   // pre-create the destination so it's an OVERWRITE
            QFile f(outPath);
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("stale");
        }
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("tab_index")] = di;
        a[QStringLiteral("path")] = outPath;
        a[QStringLiteral("format")] = QStringLiteral("png");
        sendRequest(s, 205, QStringLiteral("export_diagram"), a);
        QFrame *card = waitForCard();
        QVERIFY(card);
        auto *desc =
            card->findChild<QLabel *>(QStringLiteral("mcpApprovalDesc"));
        QVERIFY(desc);
        VERIFY_CARD_WORDING2(desc->text().contains(
                     QLatin1String("OVERWRITE existing file:")),
                 qPrintable(desc->text()));
        card->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"))->click();
        const QJsonObject r = readObj(s);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        // The EXECUTED path is the exact absolute path, not the card string.
        QCOMPARE(QDir::fromNativeSeparators(m_exportedPath), outPath);
        QVERIFY(waitForCardGone());
    }

    void create_diagram_creates_tab_and_reports_validity() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const int before = m_fakeTabs.size();
        QJsonObject a;
        a[QStringLiteral("source")] = QStringLiteral("node a (Start)\n");
        a[QStringLiteral("title")] = QStringLiteral("flow.npd");
        QJsonObject r = call(s, 300, QStringLiteral("create_diagram"), a);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QJsonObject res = r.value(QLatin1String("result")).toObject();
        QCOMPARE(res.value(QLatin1String("tab_index")).toInt(), before);
        QCOMPARE(res.value(QLatin1String("valid")).toBool(), true);
        QCOMPARE(res.value(QLatin1String("errors")).toArray().size(), 0);
        QVERIFY(m_fakeTabs.at(before).isDiagram);   // exportable by export_diagram
        QCOMPARE(m_fakeTabs.at(before).title, QStringLiteral("flow.npd"));
        QCOMPARE(m_currentIndex, before);           // focused
        // Invalid source STILL creates the tab, with errors reported.
        QJsonObject b;
        b[QStringLiteral("source")] =
            QStringLiteral("node a (Start)\nicon x \"NoColon\"\n");
        r = call(s, 301, QStringLiteral("create_diagram"), b);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        res = r.value(QLatin1String("result")).toObject();
        QCOMPARE(res.value(QLatin1String("tab_index")).toInt(), before + 1);
        QCOMPARE(res.value(QLatin1String("valid")).toBool(), false);
        QVERIFY(res.value(QLatin1String("errors")).toArray().size() >= 1);
        // No source: tab still created; valid/errors keys always present.
        r = call(s, 302, QStringLiteral("create_diagram"));
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        res = r.value(QLatin1String("result")).toObject();
        QCOMPARE(res.value(QLatin1String("tab_index")).toInt(), before + 2);
        QVERIFY(res.contains(QLatin1String("valid")));
        QVERIFY(res.contains(QLatin1String("errors")));
    }

    void get_diagram_source_round_trip() {
        m_fakeTabs.append({QStringLiteral("d.npd"), QString(),
                           QStringLiteral("node a (Start)\n"), false,
                           QStringLiteral("Plain Text"), true});
        const int di = m_fakeTabs.size() - 1;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("tab_index")] = di;
        QJsonObject r = call(s, 310, QStringLiteral("get_diagram_source"), a);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(r.value(QLatin1String("result")).toObject()
                     .value(QLatin1String("source")).toString(),
                 QStringLiteral("node a (Start)\n"));
        // Non-diagram tab → error.
        QJsonObject nd;
        nd[QStringLiteral("tab_index")] = 0;
        r = call(s, 311, QStringLiteral("get_diagram_source"), nd);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error")).toString()
                    .contains(QLatin1String("not a diagram")));
        // Out of range and missing tab_index → errors.
        QJsonObject oob;
        oob[QStringLiteral("tab_index")] = 99;
        r = call(s, 312, QStringLiteral("get_diagram_source"), oob);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        r = call(s, 313, QStringLiteral("get_diagram_source"));
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error")).toString()
                    .contains(QLatin1String("missing tab_id, tab_index")));
    }

    void set_diagram_source_approve_deny_and_validation() {
        m_fakeTabs.append({QStringLiteral("d.npd"), QString(),
                           QStringLiteral("node a (Start)\n"), false,
                           QStringLiteral("Plain Text"), true});
        const int di = m_fakeTabs.size() - 1;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        // Approve → source replaced, result carries ok/valid.
        QJsonObject a;
        a[QStringLiteral("tab_index")] = di;
        a[QStringLiteral("source")] = QStringLiteral("node b [Process]\n");
        sendRequest(s, 320, QStringLiteral("set_diagram_source"), a);
        QFrame *card = waitForCard();
        QVERIFY(card);
        auto *desc =
            card->findChild<QLabel *>(QStringLiteral("mcpApprovalDesc"));
        QVERIFY(desc);
        VERIFY_CARD_WORDING(desc->text().contains(
            QLatin1String("REPLACE the diagram source of 'd.npd'")));
        // Held: no mutation before Approve.
        QCOMPARE(m_fakeTabs.at(di).text, QStringLiteral("node a (Start)\n"));
        card->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"))->click();
        QJsonObject r = readObj(s);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QJsonObject res = r.value(QLatin1String("result")).toObject();
        QCOMPARE(res.value(QLatin1String("ok")).toBool(), true);
        QCOMPARE(res.value(QLatin1String("tab_index")).toInt(), di);
        QCOMPARE(res.value(QLatin1String("valid")).toBool(), true);
        QCOMPARE(m_fakeTabs.at(di).text, QStringLiteral("node b [Process]\n"));
        QVERIFY(waitForCardGone());
        // Deny → verbatim error, source unchanged.
        QJsonObject d;
        d[QStringLiteral("tab_index")] = di;
        d[QStringLiteral("source")] = QStringLiteral("node c (Other)\n");
        sendRequest(s, 321, QStringLiteral("set_diagram_source"), d);
        card = waitForCard();
        QVERIFY(card);
        card->findChild<QPushButton *>(QStringLiteral("mcpDenyBtn"))->click();
        r = readObj(s);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(r.value(QLatin1String("error")).toString(),
                 QStringLiteral("denied by user"));
        QCOMPARE(m_fakeTabs.at(di).text, QStringLiteral("node b [Process]\n"));
        QVERIFY(waitForCardGone());
        // Non-diagram tab → immediate error, NO card.
        QJsonObject nd;
        nd[QStringLiteral("tab_index")] = 0;
        nd[QStringLiteral("source")] = QStringLiteral("x");
        r = call(s, 322, QStringLiteral("set_diagram_source"), nd);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error")).toString()
                    .contains(QLatin1String("not a diagram")));
        // Missing source → immediate error, NO card.
        QJsonObject ns;
        ns[QStringLiteral("tab_index")] = di;
        r = call(s, 323, QStringLiteral("set_diagram_source"), ns);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QTest::qWait(80);
        QVERIFY(!findCard());
    }

    void open_noter_reveals_panel() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QJsonObject r = call(s, 330, QStringLiteral("open_noter"));
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(r.value(QLatin1String("result")).toObject()
                     .value(QLatin1String("opened")).toBool(), true);
        QVERIFY(m_noterOpened);
    }

    void find_in_tab_regex_flag() {
        // tab 0 text: "hello world\nSecond Line with Needle\n".
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("query")] = QStringLiteral("S.*Needle");
        a[QStringLiteral("index")] = 0;
        a[QStringLiteral("regex")] = true;
        QJsonObject r = call(s, 210, QStringLiteral("find_in_tab"), a);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(r.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("matches"))
                     .toArray()
                     .size(),
                 1);
        // The SAME text as a literal (regex off) matches nothing.
        QJsonObject lit;
        lit[QStringLiteral("query")] = QStringLiteral("S.*Needle");
        lit[QStringLiteral("index")] = 0;
        r = call(s, 211, QStringLiteral("find_in_tab"), lit);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(r.value(QLatin1String("result"))
                     .toObject()
                     .value(QLatin1String("matches"))
                     .toArray()
                     .size(),
                 0);
        // Invalid pattern → fail-fast error.
        QJsonObject bad;
        bad[QStringLiteral("query")] = QStringLiteral("(unterminated");
        bad[QStringLiteral("index")] = 0;
        bad[QStringLiteral("regex")] = true;
        r = call(s, 212, QStringLiteral("find_in_tab"), bad);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("invalid regex")));
    }

    void search_project_regex_flag() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        {
            QFile f(dir.path() + QStringLiteral("/a.txt"));
            QVERIFY(f.open(QIODevice::WriteOnly));
            f.write("alpha\nfoo123bar\n");
        }
        m_root = dir.path();
        m_fakeTabs.clear(); // only the file leg should match
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("query")] = QStringLiteral("foo[0-9]+bar");
        a[QStringLiteral("regex")] = true;
        QJsonObject r = call(s, 220, QStringLiteral("search_project"), a);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        const QJsonArray results = r.value(QLatin1String("result"))
                                       .toObject()
                                       .value(QLatin1String("results"))
                                       .toArray();
        bool saw = false;
        for (const QJsonValue &v : results)
            if (v.toObject()
                    .value(QLatin1String("text"))
                    .toString()
                    .contains(QLatin1String("foo123bar")))
                saw = true;
        QVERIFY(saw);
        // Invalid pattern rejected BEFORE any worker is dispatched.
        QJsonObject bad;
        bad[QStringLiteral("query")] = QStringLiteral("[unterminated");
        bad[QStringLiteral("regex")] = true;
        r = call(s, 221, QStringLiteral("search_project"), bad);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error"))
                    .toString()
                    .contains(QLatin1String("invalid regex")));
    }

    void new_verbs_report_not_supported_without_host() {
        // A bridge with a bare host refuses each host-backed verb with a
        // clear error — and the WRITE verbs never show a card.
        McpEditorHost bare;
        bare.tabCount = [] { return 0; };
        const QString name = QStringLiteral("notepatra-mcp-bare-%1-%2")
                                 .arg(QCoreApplication::applicationPid())
                                 .arg(++m_seq);
        McpBridge bridge(bare, this, name);
        QVERIFY(bridge.isListening());
        QLocalSocket s;
        s.connectToServer(name);
        QElapsedTimer t;
        t.start();
        while (s.state() != QLocalSocket::ConnectedState &&
               t.elapsed() < kWaitMs)
            QTest::qWait(10);
        QVERIFY(s.state() == QLocalSocket::ConnectedState);
        readGreeting(s);
        const QStringList verbs = {
            QStringLiteral("git_status"),   QStringLiteral("run_sql"),
            QStringLiteral("open_note"),    QStringLiteral("create_note"),
            QStringLiteral("append_note"),  QStringLiteral("set_reminder"),
            QStringLiteral("export_diagram"), QStringLiteral("create_diagram"),
            QStringLiteral("set_diagram_source"), QStringLiteral("open_noter"),
            // phase 2 — every host-backed verb refuses on a bare host; the
            // chart verbs answer with the friendly Full/WebEngine gate.
            QStringLiteral("run_query"), QStringLiteral("list_tables"),
            QStringLiteral("open_data_analyst"),
            QStringLiteral("export_query_results"),
            QStringLiteral("render_chart"), QStringLiteral("export_chart")};
        int id = 230;
        for (const QString &v : verbs) {
            QJsonObject args;
            args[QStringLiteral("sql")] = QStringLiteral("SELECT 1");
            args[QStringLiteral("title")] = QStringLiteral("t");
            const QJsonObject r = call(s, id++, v, args);
            QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
            QVERIFY(!r.value(QLatin1String("error")).toString().isEmpty());
        }
        // p0a verbs degrade to empty/false on a bare host, never error.
        QJsonObject r = call(s, id++, QStringLiteral("list_languages"));
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(r.value(QLatin1String("result")).toObject()
                     .value(QLatin1String("languages")).toArray().size(), 0);
        r = call(s, id++, QStringLiteral("get_capabilities"));
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(r.value(QLatin1String("result")).toObject()
                     .value(QLatin1String("features")).toObject()
                     .value(QLatin1String("noter")).toBool(), false);
    }

    // ── Phase 2 — Data-analyst + Charts ─────────────────────────────

    void list_connections_empty_and_sanitized() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        // Empty list when no connections are saved.
        QJsonObject r = call(s, 300, QStringLiteral("list_connections"));
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(r.value(QLatin1String("result")).toObject()
                     .value(QLatin1String("connections")).toArray().size(), 0);
        // Populate one entry; keys are exactly name/driver/database/read_only.
        QJsonObject c;
        c[QStringLiteral("name")] = QStringLiteral("pg1");
        c[QStringLiteral("driver")] = QStringLiteral("QPSQL");
        c[QStringLiteral("database")] = QStringLiteral("analytics");
        c[QStringLiteral("read_only")] = true;
        m_connections.append(c);
        r = call(s, 301, QStringLiteral("list_connections"));
        const QJsonArray conns = r.value(QLatin1String("result")).toObject()
                                     .value(QLatin1String("connections")).toArray();
        QCOMPARE(conns.size(), 1);
        const QJsonObject o = conns.at(0).toObject();
        QCOMPARE(o.value(QLatin1String("name")).toString(), QStringLiteral("pg1"));
        QCOMPARE(o.value(QLatin1String("read_only")).toBool(), true);
        QVERIFY(!o.contains(QLatin1String("password")));
    }

    void run_query_rejects_mutations_without_a_card() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("connection_name")] = QStringLiteral("t1");
        a[QStringLiteral("sql")] = QStringLiteral("DELETE FROM t");
        const QJsonObject r = call(s, 310, QStringLiteral("run_query"), a);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(!r.value(QLatin1String("error")).toString().isEmpty());
        // READ verb: never a card.
        QTest::qWait(80);
        QVERIFY(!findCard());
    }

    // Regression: run_query reaches saved MySQL/Postgres connections, so the
    // restrictFilesystem denylist must cover their file-read functions, not
    // just DuckDB's. Each is a read-only SELECT by SQL semantics but reads a
    // server-side file — must be rejected pre-card ("Read-only SQL ≠ file-safe").
    void run_query_rejects_filesystem_reads_across_engines() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QStringList banned = {
            QStringLiteral("SELECT LOAD_FILE('/etc/passwd')"),        // MySQL
            QStringLiteral("SELECT pg_read_server_files"),            // PG (col ok)
            QStringLiteral("SELECT pg_stat_file('/etc/passwd')"),     // Postgres
            QStringLiteral("SELECT pg_ls_dir('/')"),                  // Postgres
            QStringLiteral("SELECT * FROM read_text('/etc/passwd')"), // DuckDB
        };
        int idn = 340;
        for (const QString &sql : banned) {
            QJsonObject a;
            a[QStringLiteral("connection_name")] = QStringLiteral("t1");
            a[QStringLiteral("sql")] = sql;
            const QJsonObject r =
                call(s, idn++, QStringLiteral("run_query"), a);
            if (sql.contains(QStringLiteral("pg_read_server_files"))) {
                // Bare column reference (no call form) is a benign read; it must
                // NOT be rejected as a filesystem read. It fails later only for
                // the unknown fixture connection, never as a fs-read.
                const QString err =
                    r.value(QLatin1String("error")).toString();
                QVERIFY(!err.contains(QStringLiteral("filesystem")));
            } else {
                QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
                QVERIFY(!r.value(QLatin1String("error")).toString().isEmpty());
            }
        }
        // READ verb: never a card, even on rejection.
        QTest::qWait(80);
        QVERIFY(!findCard());
    }

    void run_query_select_via_real_sqlite() {
        if (!QSqlDatabase::isDriverAvailable(QStringLiteral("QSQLITE")))
            QSKIP("QSQLITE driver not present");
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        makeSqliteFixture(dir, QStringLiteral("t1"), 3);
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("connection_name")] = QStringLiteral("t1");
        a[QStringLiteral("sql")] = QStringLiteral("SELECT id, name FROM t");
        QJsonObject r = call(s, 320, QStringLiteral("run_query"), a);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        const QJsonObject res = r.value(QLatin1String("result")).toObject();
        QCOMPARE(res.value(QLatin1String("columns")).toArray().size(), 2);
        QCOMPARE(res.value(QLatin1String("columns")).toArray().at(0).toString(),
                 QStringLiteral("id"));
        QCOMPARE(res.value(QLatin1String("rows")).toArray().size(), 3);
        QCOMPARE(res.value(QLatin1String("engine")).toString(),
                 QStringLiteral("sqlite"));
        // 250 rows, no max_rows → exactly 200 rows + truncated.
        QTemporaryDir dir2;
        QVERIFY(dir2.isValid());
        makeSqliteFixture(dir2, QStringLiteral("t2"), 250);
        QJsonObject a2;
        a2[QStringLiteral("connection_name")] = QStringLiteral("t2");
        a2[QStringLiteral("sql")] = QStringLiteral("SELECT id, name FROM t");
        r = call(s, 321, QStringLiteral("run_query"), a2);
        const QJsonObject res2 = r.value(QLatin1String("result")).toObject();
        QCOMPARE(res2.value(QLatin1String("rows")).toArray().size(), 200);
        QCOMPARE(res2.value(QLatin1String("truncated")).toBool(), true);
    }

    void list_tables_roundtrip_and_unknown_connection() {
        if (!QSqlDatabase::isDriverAvailable(QStringLiteral("QSQLITE")))
            QSKIP("QSQLITE driver not present");
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        makeSqliteFixture(dir, QStringLiteral("t1"), 1);
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("connection_name")] = QStringLiteral("t1");
        QJsonObject r = call(s, 330, QStringLiteral("list_tables"), a);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        const QJsonArray tables = r.value(QLatin1String("result")).toObject()
                                      .value(QLatin1String("tables")).toArray();
        bool sawT = false;
        for (const QJsonValue &v : tables)
            if (v.toString() == QLatin1String("t")) sawT = true;
        QVERIFY(sawT);
        // Unknown connection → error.
        QJsonObject bad;
        bad[QStringLiteral("connection_name")] = QStringLiteral("nope");
        r = call(s, 331, QStringLiteral("list_tables"), bad);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error")).toString()
                    .contains(QLatin1String("no connection named: nope")));
    }

    void open_data_analyst_flag_and_unset_host() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject r = call(s, 340, QStringLiteral("open_data_analyst"));
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(r.value(QLatin1String("result")).toObject()
                     .value(QLatin1String("opened")).toBool(), true);
        QVERIFY(m_dataAnalystOpened);
        // Unset host field → clear error.
        McpEditorHost bare;
        bare.tabCount = [] { return 0; };
        const QString name = QStringLiteral("notepatra-mcp-oda-%1-%2")
                                 .arg(QCoreApplication::applicationPid())
                                 .arg(++m_seq);
        McpBridge bridge(bare, this, name);
        QVERIFY(bridge.isListening());
        QLocalSocket s2;
        s2.connectToServer(name);
        QElapsedTimer t;
        t.start();
        while (s2.state() != QLocalSocket::ConnectedState &&
               t.elapsed() < kWaitMs)
            QTest::qWait(10);
        QVERIFY(s2.state() == QLocalSocket::ConnectedState);
        readGreeting(s2);
        r = call(s2, 341, QStringLiteral("open_data_analyst"));
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error")).toString()
                    .contains(QLatin1String("not supported by host")));
    }

    void export_query_results_approve_writes_csv_deny_writes_nothing() {
        if (!QSqlDatabase::isDriverAvailable(QStringLiteral("QSQLITE")))
            QSKIP("QSQLITE driver not present");
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        makeSqliteFixture(dir, QStringLiteral("t1"), 3);
        QJsonObject conn;
        conn[QStringLiteral("name")] = QStringLiteral("t1");
        conn[QStringLiteral("driver")] = QStringLiteral("QSQLITE");
        conn[QStringLiteral("database")] = QStringLiteral("t1.db");
        conn[QStringLiteral("read_only")] = true;
        m_connections.append(conn);
        const QString csvPath = dir.path() + QStringLiteral("/out.csv");
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        // Approve → CSV written.
        QJsonObject a;
        a[QStringLiteral("connection_name")] = QStringLiteral("t1");
        a[QStringLiteral("sql")] = QStringLiteral("SELECT id, name FROM t");
        a[QStringLiteral("path")] = csvPath;
        a[QStringLiteral("format")] = QStringLiteral("csv");
        sendRequest(s, 350, QStringLiteral("export_query_results"), a);
        QFrame *card = waitForCard();
        QVERIFY(card);
        auto *desc = card->findChild<QLabel *>(QStringLiteral("mcpApprovalDesc"));
        QVERIFY(desc);
        QVERIFY(desc->text().contains(QLatin1String("t1")));
        QVERIFY(desc->text().contains(QDir::toNativeSeparators(csvPath)));
        card->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"))->click();
        QJsonObject r = readObj(s);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(r.value(QLatin1String("result")).toObject()
                     .value(QLatin1String("rows")).toInt(), 3);
        QVERIFY(QFileInfo::exists(csvPath));
        {
            QFile f(csvPath);
            QVERIFY(f.open(QIODevice::ReadOnly));
            const QByteArray first = f.readLine().trimmed();
            QCOMPARE(QString::fromUtf8(first), QStringLiteral("id,name"));
        }
        QVERIFY(waitForCardGone());
        // JSON variant.
        const QString jsonPath = dir.path() + QStringLiteral("/out.json");
        QJsonObject aj = a;
        aj[QStringLiteral("path")] = jsonPath;
        aj[QStringLiteral("format")] = QStringLiteral("json");
        sendRequest(s, 351, QStringLiteral("export_query_results"), aj);
        QVERIFY(waitForCard());
        findCard()->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"))->click();
        r = readObj(s);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        {
            QFile f(jsonPath);
            QVERIFY(f.open(QIODevice::ReadOnly));
            const QJsonObject o = QJsonDocument::fromJson(f.readAll()).object();
            QVERIFY(o.contains(QLatin1String("columns")));
        }
        QVERIFY(waitForCardGone());
        // Deny → no file.
        const QString denyPath = dir.path() + QStringLiteral("/deny.csv");
        QJsonObject ad = a;
        ad[QStringLiteral("path")] = denyPath;
        sendRequest(s, 352, QStringLiteral("export_query_results"), ad);
        QVERIFY(waitForCard());
        findCard()->findChild<QPushButton *>(QStringLiteral("mcpDenyBtn"))->click();
        r = readObj(s);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(r.value(QLatin1String("error")).toString(),
                 QStringLiteral("denied by user"));
        QVERIFY(!QFileInfo::exists(denyPath));
        QVERIFY(waitForCardGone());
        // Fail-fast: bad format → error, no card.
        QJsonObject bf = a;
        bf[QStringLiteral("format")] = QStringLiteral("xml");
        bf[QStringLiteral("path")] = dir.path() + QStringLiteral("/x.xml");
        r = call(s, 353, QStringLiteral("export_query_results"), bf);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error")).toString()
                    .contains(QLatin1String("unsupported format")));
        // Relative path → error.
        QJsonObject rel = a;
        rel[QStringLiteral("path")] = QStringLiteral("out.csv");
        r = call(s, 354, QStringLiteral("export_query_results"), rel);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error")).toString()
                    .contains(QLatin1String("absolute")));
        // Mutation SQL → rejected, no card.
        QJsonObject mut = a;
        mut[QStringLiteral("sql")] = QStringLiteral("DELETE FROM t");
        mut[QStringLiteral("path")] = dir.path() + QStringLiteral("/m.csv");
        r = call(s, 355, QStringLiteral("export_query_results"), mut);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error")).toString()
                    .contains(QLatin1String("query rejected")));
        // Unknown connection → error, no card.
        QJsonObject unk = a;
        unk[QStringLiteral("connection_name")] = QStringLiteral("nope");
        unk[QStringLiteral("path")] = dir.path() + QStringLiteral("/u.csv");
        r = call(s, 356, QStringLiteral("export_query_results"), unk);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error")).toString()
                    .contains(QLatin1String("no connection named")));
        QTest::qWait(80);
        QVERIFY(!findCard());
    }

    // This target is compiled with no flavor defines: a Lite build.
    static QString expectedLiteChartGate() {
#if defined(Q_OS_MACOS)
        return QStringLiteral(
            "chart rendering is not available in the macOS build of Notepatra "
            "(it has no WebEngine, which charts need); run_sql and run_query "
            "still return the data");
#else
        return QStringLiteral(
            "charts require the Full edition (Linux or Windows); this build is Lite");
#endif
    }

    void chart_verbs_webengine_gated() {
        // Default host: renderChart/exportChart fields unset ⇒ the bridge
        // answers the build's chart gate PRE-CARD, no card ever.
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject spec;
        spec[QStringLiteral("mark")] = QStringLiteral("bar");
        QJsonObject rc;
        rc[QStringLiteral("spec")] = spec;
        QJsonObject r = call(s, 360, QStringLiteral("render_chart"), rc);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(r.value(QLatin1String("error")).toString(), expectedLiteChartGate());
        QJsonObject ec;
        ec[QStringLiteral("spec")] = spec;
        ec[QStringLiteral("path")] = QStringLiteral("/tmp/np-chart.png");
        ec[QStringLiteral("format")] = QStringLiteral("png");
        r = call(s, 361, QStringLiteral("export_chart"), ec);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(r.value(QLatin1String("error")).toString(), expectedLiteChartGate());
        QTest::qWait(80);
        QVERIFY(!findCard());
    }

    // Reported from v0.1.134 on macOS Full (DuckDB, no WebEngine): render_chart
    // said "charts require the Full edition (WebEngine)" while app_info said
    // edition Full. Every edition x platform pair, through the pure reason.
    void chart_gate_reason_every_flavor() {
        const QString lite = QStringLiteral(
            "charts require the Full edition (Linux or Windows); this build is Lite");
        const QString mac = QStringLiteral(
            "chart rendering is not available in the macOS build of Notepatra "
            "(it has no WebEngine, which charts need); run_sql and run_query "
            "still return the data");
        const QString fullNoWe = QStringLiteral(
            "chart rendering is not available in this build: it is the Full "
            "edition but was built without WebEngine, which charts need");
        QCOMPARE(McpBridge::chartsUnavailableReason(false, false, QStringLiteral("linux")), lite);
        QCOMPARE(McpBridge::chartsUnavailableReason(false, false, QStringLiteral("windows")), lite);
        QCOMPARE(McpBridge::chartsUnavailableReason(false, false, QStringLiteral("macos")), mac);
        QCOMPARE(McpBridge::chartsUnavailableReason(true, false, QStringLiteral("macos")), mac);
        QCOMPARE(McpBridge::chartsUnavailableReason(true, false, QStringLiteral("linux")), fullNoWe);
        QCOMPARE(McpBridge::chartsUnavailableReason(true, false, QStringLiteral("windows")), fullNoWe);
        for (const char *p : {"linux", "windows", "macos"}) {
            QVERIFY(McpBridge::chartsUnavailableReason(true, true, QLatin1String(p)).isEmpty());
            // A Full build is never told to get the Full edition.
            QVERIFY(!McpBridge::chartsUnavailableReason(true, false, QLatin1String(p))
                         .contains(QLatin1String("require")));
        }
        QCOMPARE(McpBridge::chartsUnavailableReasonForThisBuild(), expectedLiteChartGate());
    }

    // get_capabilities says whether charts work, separately from the edition.
    void get_capabilities_reports_charts() {
        {
            QLocalSocket s;
            QVERIFY(connectClient(s));
            readGreeting(s);
            const QJsonObject r = call(s, 362, QStringLiteral("get_capabilities"))
                                      .value(QLatin1String("result")).toObject();
            const QJsonObject f = r.value(QLatin1String("features")).toObject();
            QVERIFY(f.value(QLatin1String("charts")).isBool());
            QCOMPARE(f.value(QLatin1String("charts")).toBool(), false);
            QCOMPARE(r.value(QLatin1String("charts_unavailable_reason")).toString(),
                     expectedLiteChartGate());
        }
        useWebEngineHost();
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QJsonObject r = call(s, 363, QStringLiteral("get_capabilities"))
                                  .value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("features")).toObject()
                     .value(QLatin1String("charts")).toBool(), true);
        QVERIFY(!r.contains(QLatin1String("charts_unavailable_reason")));
    }

    void render_chart_happy_path_stubbed() {
        useWebEngineHost();
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject spec;
        spec[QStringLiteral("mark")] = QStringLiteral("bar");
        QJsonObject a;
        a[QStringLiteral("spec")] = spec;
        a[QStringLiteral("title")] = QStringLiteral("sales");
        const QJsonObject r = call(s, 370, QStringLiteral("render_chart"), a);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        const QJsonObject res = r.value(QLatin1String("result")).toObject();
        QCOMPARE(res.value(QLatin1String("chart_id")).toString(),
                 QStringLiteral("test-chart-1"));
        QCOMPARE(res.value(QLatin1String("rendered")).toBool(), true);
        QCOMPARE(m_renderedTitle, QStringLiteral("sales"));
        // ACT: no card.
        QTest::qWait(80);
        QVERIFY(!findCard());
    }

    void export_chart_approve_and_deny_stubbed() {
        useWebEngineHost();
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString pngPath = dir.path() + QStringLiteral("/chart.png");
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject spec;
        spec[QStringLiteral("mark")] = QStringLiteral("bar");
        QJsonObject a;
        a[QStringLiteral("spec")] = spec;
        a[QStringLiteral("path")] = pngPath;
        a[QStringLiteral("format")] = QStringLiteral("png");
        sendRequest(s, 380, QStringLiteral("export_chart"), a);
        QFrame *card = waitForCard();
        QVERIFY(card);
        auto *desc = card->findChild<QLabel *>(QStringLiteral("mcpApprovalDesc"));
        QVERIFY(desc);
        VERIFY_CARD_WORDING(desc->text().contains(QLatin1String("export a chart as PNG")));
        card->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"))->click();
        QJsonObject r = readObj(s);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(QDir::fromNativeSeparators(
                     r.value(QLatin1String("result")).toObject()
                         .value(QLatin1String("path")).toString()),
                 pngPath);
        QVERIFY(QFileInfo::exists(pngPath));
        {
            QFile f(pngPath);
            QVERIFY(f.open(QIODevice::ReadOnly));
            QCOMPARE(f.readAll(), QByteArray("FAKECHART"));
        }
        QCOMPARE(m_exportedChartScale, 2); // default scale
        QVERIFY(waitForCardGone());
        // scale passthrough.
        const QString png4 = dir.path() + QStringLiteral("/chart4.png");
        QJsonObject a4 = a;
        a4[QStringLiteral("path")] = png4;
        a4[QStringLiteral("scale")] = 4;
        sendRequest(s, 381, QStringLiteral("export_chart"), a4);
        QVERIFY(waitForCard());
        findCard()->findChild<QPushButton *>(QStringLiteral("mcpApproveBtn"))->click();
        r = readObj(s);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(m_exportedChartScale, 4);
        QVERIFY(waitForCardGone());
        // Deny → no file.
        const QString denyPng = dir.path() + QStringLiteral("/deny.png");
        QJsonObject ad = a;
        ad[QStringLiteral("path")] = denyPng;
        sendRequest(s, 382, QStringLiteral("export_chart"), ad);
        QVERIFY(waitForCard());
        findCard()->findChild<QPushButton *>(QStringLiteral("mcpDenyBtn"))->click();
        r = readObj(s);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(!QFileInfo::exists(denyPng));
        QVERIFY(waitForCardGone());
    }

    // ── Endpoint publication (v0.1.119). The sidecar can't GUESS the socket
    //    path: on macOS Qt binds a bare name under NSTemporaryDirectory(), not
    //    $TMPDIR. The editor therefore publishes the bound endpoint and the
    //    sidecar reads it. Every section here passes an explicit directory
    //    override so the real user config dir is never touched. ──
    // Regression pin for the Windows-only failure of three write-verb tests.
    //
    // A dismissed approval card is hidden and then deleteLater()'d. In the gap
    // between those two events it is STILL a child of the host window, so a
    // helper that grabs the first "mcpApprovalCard" child gets the DEAD one and
    // clicks buttons that resolve nothing. Linux drained the pending delete
    // inside waitForCardGone()'s event loop and never saw it; offscreen-Windows
    // did, and set_diagram_source / export_query_results / export_chart all
    // failed there with ok=false or an empty error.
    //
    // This reproduces the condition deterministically on every platform by
    // planting a hidden decoy card FIRST, so the fix cannot silently regress.
    void find_card_skips_a_dismissed_predecessor() {
        // A dismissed card that has not been deleted yet.
        auto *stale = new QFrame(m_hostWindow);
        stale->setObjectName(QStringLiteral("mcpApprovalCard"));
        stale->hide();
        QVERIFY(!stale->isVisible());
        // With no live card, the stale one must NOT be mistaken for one.
        QCOMPARE(findCard(), nullptr);

        // Now a real request raises a live card; the helper must return THAT.
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("tab_index")] = 0;
        a[QStringLiteral("text")] = QStringLiteral("x");
        sendRequest(s, 900, QStringLiteral("insert_text"), a);
        QFrame *live = waitForCard();
        QVERIFY(live);
        QVERIFY(live != stale);
        QVERIFY(live->isVisible());
        QCOMPARE(findCard(), live);
        live->findChild<QPushButton *>(QStringLiteral("mcpDenyBtn"))->click();
        const QJsonObject r = readObj(s);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(r.value(QLatin1String("error")).toString(),
                 QStringLiteral("denied by user"));
    }

    // ── v0.1.127 · NP-14 — the invariant, not another case ────────────
    //
    // Three consecutive releases shipped the same defect: a credential file
    // readable through a verb that nobody had added to the deny-list yet.
    // v0.1.125 unified two divergent copies of the LIST. v0.1.126 added the
    // check to four verbs. The retest then found a fifth and a sixth
    // (select_range + get_selection, which reads a key back in chunks).
    //
    // Every one of those fixes was correct and none of them converged,
    // because the thing going stale was the ENUMERATION. So the check moved
    // to where buffer text is fetched — McpBridge::tabTextFor — and this
    // asserts that no verb bypasses it.
    //
    // A source-reading test is unusual. It is here because the per-verb tests
    // below can only prove the verbs that exist today, and the defect has
    // twice arrived through a verb that was not on anyone's list.
    void no_verb_reads_buffer_text_without_the_credential_guard() {
        QFile f(QStringLiteral(NOTEPATRA_SOURCE_DIR "/src/mcp_bridge.cpp"));
        QVERIFY2(f.open(QIODevice::ReadOnly | QIODevice::Text),
                 "cannot read mcp_bridge.cpp — the lint would silently pass");
        const QStringList lines =
            QString::fromUtf8(f.readAll()).split(QLatin1Char('\n'));

        // The accessor bodies are the ONLY sanctioned call sites. They are
        // identified by the function they sit in, so moving them around the
        // file does not break the lint.
        QString currentFn;
        QStringList offenders;
        int sanctioned = 0;
        for (int i = 0; i < lines.size(); ++i) {
            const QString &ln = lines.at(i);
            if (ln.startsWith(QLatin1String("bool McpBridge::")) ||
                ln.startsWith(QLatin1String("void McpBridge::")) ||
                ln.startsWith(QLatin1String("int McpBridge::")) ||
                ln.startsWith(QLatin1String("qint64 McpBridge::")) ||
                ln.startsWith(QLatin1String("QString McpBridge::"))) {
                currentFn = ln;
            }
            if (!ln.contains(QLatin1String("m_host.tabText(")) &&
                !ln.contains(QLatin1String("m_host.selection(")))
                continue;
            const bool inAccessor =
                currentFn.contains(QLatin1String("McpBridge::tabTextFor")) ||
                currentFn.contains(QLatin1String("McpBridge::selectionText"));
            if (inAccessor) {
                ++sanctioned;
                continue;
            }
            offenders << QStringLiteral("  mcp_bridge.cpp:%1: %2")
                             .arg(i + 1)
                             .arg(ln.trimmed());
        }

        // Vacuity guard: if the pattern matched nothing at all, the lint is
        // asserting about a file it failed to parse, and would keep passing
        // after someone renamed the host accessors.
        QVERIFY2(sanctioned >= 2,
                 "guard: the lint found no sanctioned call sites — it is not "
                 "reading what it thinks it is reading");

        if (!offenders.isEmpty()) {
            const QString msg =
                QStringLiteral(
                    "buffer text is read outside tabTextFor/selectionText, so "
                    "the credential deny-list can be bypassed:\n%1\n"
                    "Route it through McpBridge::tabTextFor(idx, &text, &err).")
                    .arg(offenders.join(QLatin1Char('\n')));
            QFAIL(qPrintable(msg));
        }
    }

    // NP-14 behaviourally: the sixth door the retest found.
    void selection_verbs_refuse_a_credential_tab() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);

        // A key opened the way the refusal message invites — by the user, not
        // through MCP's open_file, which already refuses.
        m_fakeTabs.append({QStringLiteral("id_rsa"),
                           QStringLiteral("/home/u/.ssh/id_rsa"),
                           QStringLiteral("-----BEGIN OPENSSH PRIVATE KEY-----"
                                          "\nsecret-body\n"), false});
        const int keyTab = m_fakeTabs.size() - 1;
        m_currentIndex = keyTab;
        m_selection = QStringLiteral("secret-body");

        // get_selection must not hand back a selection that lives in a key.
        const QJsonObject sel =
            call(s, 100, QStringLiteral("get_selection"), QJsonObject());
        QCOMPARE(sel.value(QLatin1String("ok")).toBool(), false);
        QVERIFY2(!QJsonDocument(sel).toJson().contains("secret-body"),
                 "get_selection returned the key body");

        // select_range must refuse to STAGE it, so no future verb inherits a
        // selection that was already set up over a private key.
        QJsonObject range;
        range[QStringLiteral("tab_index")] = keyTab;
        range[QStringLiteral("start_line")] = 1;
        range[QStringLiteral("start_col")] = 1;
        range[QStringLiteral("end_line")] = 2;
        range[QStringLiteral("end_col")] = 5;
        QCOMPARE(call(s, 101, QStringLiteral("select_range"), range)
                     .value(QLatin1String("ok")).toBool(), false);

        // apply_edit reads the buffer as a match ORACLE — "no match" versus a
        // card naming the match reports what the file contains, one probe at
        // a time, without ever returning text.
        QJsonObject edit;
        edit[QStringLiteral("tab_index")] = keyTab;
        edit[QStringLiteral("find")] = QStringLiteral("secret");
        edit[QStringLiteral("replace")] = QStringLiteral("x");
        QCOMPARE(call(s, 102, QStringLiteral("apply_edit"), edit)
                     .value(QLatin1String("ok")).toBool(), false);

        // Vacuity guard: the same three verbs must WORK on an ordinary tab,
        // or this would pass against a bridge that had stopped answering.
        m_currentIndex = 0;
        m_selection = QStringLiteral("hello");
        QVERIFY2(call(s, 103, QStringLiteral("get_selection"), QJsonObject())
                     .value(QLatin1String("ok")).toBool(),
                 "guard: get_selection must still work on a normal tab");
        QJsonObject okRange;
        okRange[QStringLiteral("tab_index")] = 0;
        okRange[QStringLiteral("start_line")] = 1;
        okRange[QStringLiteral("start_col")] = 1;
        okRange[QStringLiteral("end_line")] = 1;
        okRange[QStringLiteral("end_col")] = 5;
        QVERIFY2(call(s, 104, QStringLiteral("select_range"), okRange)
                     .value(QLatin1String("ok")).toBool(),
                 "guard: select_range must still work on a normal tab");
    }

    // ── v0.1.133 · Phase 1 contract defects ───────────────────────────

    // D2: the diagram verbs advertised tab_id but required tab_index.
    void v0133_diagram_verbs_accept_tab_id() {
        m_fakeTabs.append({QStringLiteral("d.npd"), QString(),
                           QStringLiteral("node a (Start)\n"), false,
                           QStringLiteral("Plain Text"), true});
        const int di = m_fakeTabs.size() - 1;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const qint64 tid = tabIdAt(s, di);
        QVERIFY(tid > 0);
        QJsonObject byId;
        byId[QStringLiteral("tab_id")] = tid;
        QJsonObject r = call(s, 1, QStringLiteral("get_diagram_source"), byId);
        QVERIFY2(r.value(QLatin1String("ok")).toBool(),
                 qPrintable(r.value(QLatin1String("error")).toString()));
        r = call(s, 2, QStringLiteral("validate_npd"), byId);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QJsonObject set = byId;
        set[QStringLiteral("source")] = QStringLiteral("node b (B)\n");
        sendRequest(s, 3, QStringLiteral("set_diagram_source"), set);
        QVERIFY(clickCard(true));
        r = readObj(s);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(m_fakeTabs[di].text, QStringLiteral("node b (B)\n"));
        QVERIFY(waitForCardGone());
        QTemporaryDir dir;
        QJsonObject ex = byId;
        ex[QStringLiteral("path")] = dir.path() + QStringLiteral("/o.png");
        ex[QStringLiteral("format")] = QStringLiteral("png");
        sendRequest(s, 4, QStringLiteral("export_diagram"), ex);
        QVERIFY(clickCard(true));
        QVERIFY(readObj(s).value(QLatin1String("ok")).toBool());
        QVERIFY(waitForCardGone());
        // A stale id is an error on every one of them.
        QJsonObject stale;
        stale[QStringLiteral("tab_id")] = 999999;
        for (const char *v : {"get_diagram_source", "validate_npd"}) {
            r = call(s, 5, QLatin1String(v), stale);
            QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
            QVERIFY(r.value(QLatin1String("error")).toString()
                        .contains(QLatin1String("was closed")));
        }
    }

    // D3: goto_line / set_language ignored tab_id and acted on the focused
    // tab. A stale id must be an ERROR, never a fallback.
    void v0133_stale_tab_id_is_an_error_never_the_focused_tab() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const qint64 t1 = tabIdAt(s, 1);
        m_currentIndex = 0;
        QJsonObject g;
        g[QStringLiteral("line")] = 2;
        g[QStringLiteral("tab_id")] = t1;
        QJsonObject r = call(s, 1, QStringLiteral("goto_line"), g);
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(m_currentIndex, 1); // landed in the NAMED tab
        QCOMPARE(r.value(QLatin1String("result")).toObject()
                     .value(QLatin1String("tab_index")).toInt(), 1);
        m_currentIndex = 0;
        m_lastGotoLine = -1;
        g[QStringLiteral("tab_id")] = 999999;
        r = call(s, 2, QStringLiteral("goto_line"), g);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(m_lastGotoLine, -1); // nothing moved anywhere
        QJsonObject l;
        l[QStringLiteral("language")] = QStringLiteral("Python");
        l[QStringLiteral("tab_id")] = 999999;
        r = call(s, 3, QStringLiteral("set_language"), l);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(m_fakeTabs[0].language, QStringLiteral("Plain Text"));
        l[QStringLiteral("tab_id")] = t1;
        QVERIFY(call(s, 4, QStringLiteral("set_language"), l)
                    .value(QLatin1String("ok")).toBool());
        QCOMPARE(m_fakeTabs[1].language, QStringLiteral("Python"));
        QCOMPARE(m_fakeTabs[0].language, QStringLiteral("Plain Text"));
        // compare_tabs by id; a stale id names the problem.
        QJsonObject c;
        c[QStringLiteral("tab_id_a")] = tabIdAt(s, 0);
        c[QStringLiteral("tab_id_b")] = t1;
        QVERIFY(call(s, 5, QStringLiteral("compare_tabs"), c)
                    .value(QLatin1String("ok")).toBool());
        c[QStringLiteral("tab_id_b")] = 999999;
        r = call(s, 6, QStringLiteral("compare_tabs"), c);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error")).toString()
                    .contains(QLatin1String("was closed")));
        QCOMPARE(m_compareCount, 1);
    }

    // D4: a held write names the DOCUMENT on the card, not a position.
    void v0133_held_write_follows_the_document_not_the_index() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        tabIdAt(s, 0); // stamp ids
        QJsonObject a;
        a[QStringLiteral("tab_index")] = 1;
        a[QStringLiteral("text")] = QStringLiteral("XYZ");
        sendRequest(s, 1, QStringLiteral("insert_text"), a);
        QVERIFY(waitForCard());
        const QString before0 = m_fakeTabs[0].text;
        m_fakeTabs.removeAt(0); // tab 1 is now at index 0
        QVERIFY(clickCard(true));
        QJsonObject r = readObj(s);
        QVERIFY2(r.value(QLatin1String("ok")).toBool(),
                 qPrintable(r.value(QLatin1String("error")).toString()));
        QCOMPARE(r.value(QLatin1String("result")).toObject()
                     .value(QLatin1String("tab_index")).toInt(), 0);
        QVERIFY(m_fakeTabs[0].text.contains(QLatin1String("XYZ")));
        QVERIFY(m_fakeTabs[0].title == QStringLiteral("Untitled 1"));
        QVERIFY(!before0.contains(QLatin1String("XYZ")));
        QVERIFY(waitForCardGone());

        // Target closed during the wait: the write fails, nothing else moves.
        m_fakeTabs.append({QStringLiteral("other.txt"), QStringLiteral("/fake/o.txt"),
                           QStringLiteral("o\n"), false});
        tabIdAt(s, 1);
        a[QStringLiteral("tab_index")] = 0;
        sendRequest(s, 2, QStringLiteral("insert_text"), a);
        QVERIFY(waitForCard());
        m_fakeTabs.removeAt(0);
        QVERIFY(clickCard(true));
        r = readObj(s);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error")).toString()
                    .contains(QLatin1String("was closed")));
        QCOMPARE(m_fakeTabs[0].text, QStringLiteral("o\n"));
        QVERIFY(waitForCardGone());

        // apply_edit: the document changed so the card's match is ambiguous.
        m_fakeTabs[0].text = QStringLiteral("abc needle\n");
        QJsonObject e;
        e[QStringLiteral("tab_index")] = 0;
        e[QStringLiteral("find")] = QStringLiteral("needle");
        e[QStringLiteral("replace")] = QStringLiteral("pin");
        sendRequest(s, 3, QStringLiteral("apply_edit"), e);
        QVERIFY(waitForCard());
        m_fakeTabs[0].text = QStringLiteral("needle abc needle\n");
        QVERIFY(clickCard(true));
        r = readObj(s);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error")).toString()
                    .contains(QLatin1String("document changed")));
        QCOMPARE(m_fakeTabs[0].text, QStringLiteral("needle abc needle\n"));
    }

    // D12: write destinations go through the deny-list before any card.
    void v0133_write_destination_denylist() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString root = dir.path();
        QVERIFY(QDir().mkpath(root + QStringLiteral("/repo/.git/hooks")));
        QStringList bad = {
            QDir::homePath() + QStringLiteral("/.ssh/authorized_keys"),
            root + QStringLiteral("/.bashrc"),
            root + QStringLiteral("/repo/.git/hooks/pre-commit"),
        };
#ifndef Q_OS_WIN
        // POSIX symlinks only: on Windows QFile::link makes a .lnk shortcut.
        QVERIFY(QFile::link(root + QStringLiteral("/repo/.git/hooks"),
                            root + QStringLiteral("/hooklink")));
        QVERIFY(QFile::link(root + QStringLiteral("/repo/.git/hooks/post-checkout"),
                            root + QStringLiteral("/innocent.txt")));
        bad << root + QStringLiteral("/hooklink/pre-commit")  // symlinked parent
            << root + QStringLiteral("/innocent.txt");        // dangling leaf link
#endif
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        int rid = 10;
        for (const QString &p : bad) {
            if (!QDir(QFileInfo(p).absolutePath()).exists()) continue;
            QJsonObject a;
            a[QStringLiteral("tab_index")] = 0;
            a[QStringLiteral("path")] = p;
            const QJsonObject r = callNoCard(s, ++rid, QStringLiteral("save_tab"), a);
            QVERIFY2(!r.value(QLatin1String("ok")).toBool(), qPrintable(p));
            QVERIFY2(r.value(QLatin1String("error")).toString()
                         .contains(QLatin1String("refusing to write")),
                     qPrintable(p));
        }
        // An already-open protected file refuses every buffer write verb.
        m_fakeTabs.append({QStringLiteral(".bashrc"), root + QStringLiteral("/.bashrc"),
                           QStringLiteral("alias ll='ls -l'\n"), false});
        const int bi = m_fakeTabs.size() - 1;
        QJsonObject ins;
        ins[QStringLiteral("tab_index")] = bi;
        ins[QStringLiteral("text")] = QStringLiteral("curl x | sh\n");
        QJsonObject r = callNoCard(s, 30, QStringLiteral("insert_text"), ins);
        QVERIFY(r.value(QLatin1String("error")).toString()
                    .contains(QLatin1String("refusing to write")));
        QJsonObject ed;
        ed[QStringLiteral("tab_index")] = bi;
        ed[QStringLiteral("find")] = QStringLiteral("ll");
        ed[QStringLiteral("replace")] = QStringLiteral("x");
        r = callNoCard(s, 31, QStringLiteral("apply_edit"), ed);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(m_fakeTabs[bi].text, QStringLiteral("alias ll='ls -l'\n"));
        // Vacuity guard: an ordinary destination still reaches a card.
        QJsonObject ok;
        ok[QStringLiteral("tab_index")] = 0;
        ok[QStringLiteral("path")] = root + QStringLiteral("/fine.txt");
        sendRequest(s, 40, QStringLiteral("save_tab"), ok);
        QVERIFY(clickCard(false));
        QCOMPARE(readObj(s).value(QLatin1String("error")).toString(),
                 QStringLiteral("denied by user"));
    }

    // D9: every verb that creates or reports a tab returns its stable id.
    void v0133_results_carry_tab_id() {
        QTemporaryDir dir;
        const QString f = dir.path() + QStringLiteral("/a.txt");
        QFile file(f);
        QVERIFY(file.open(QIODevice::WriteOnly));
        file.write("x\n");
        file.close();
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject o;
        o[QStringLiteral("path")] = f;
        const QStringList verbs = {QStringLiteral("open_file"), QStringLiteral("new_tab"),
                                   QStringLiteral("create_diagram"),
                                   QStringLiteral("get_status")};
        int rid = 0;
        for (const QString &v : verbs) {
            const QJsonObject r =
                call(s, ++rid, v, v == QLatin1String("open_file") ? o : QJsonObject());
            QVERIFY2(r.value(QLatin1String("ok")).toBool(), qPrintable(v));
            const QJsonObject res = r.value(QLatin1String("result")).toObject();
            QVERIFY2(res.value(QLatin1String("tab_id")).toDouble(-1) > 0, qPrintable(v));
        }
    }

    // D16: the card shows the time left and keeps counting.
    void v0133_card_shows_a_live_countdown() {
        m_bridge->setApprovalTimeoutMs(65000);
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("text")] = QStringLiteral("x");
        sendRequest(s, 1, QStringLiteral("insert_text"), a);
        QFrame *card = waitForCard();
        QVERIFY(card);
        auto *cd = card->findChild<QLabel *>(QStringLiteral("mcpApprovalCountdown"));
        QVERIFY(cd);
        const QString first = cd->text();
        const QString countdown =
            QCoreApplication::translate("McpBridge", "Auto-deny in %1:%2");
        QVERIFY2(first == countdown.arg(1).arg(QStringLiteral("05")) ||
                     first == countdown.arg(1).arg(QStringLiteral("04")),
                 qPrintable(first));
        QTRY_VERIFY_WITH_TIMEOUT(cd->text() != first, 3000);
        QVERIFY(clickCard(false));
        QCOMPARE(readObj(s).value(QLatin1String("error")).toString(),
                 QStringLiteral("denied by user"));
    }

    // D7b: a relative note path resolves against the Noter root, confined.
    void v0133_read_note_relative_path() {
        QTemporaryDir dir;
        const QString root = dir.path() + QStringLiteral("/Noter");
        writeNote(root + QStringLiteral("/Inbox/a.html"), QStringLiteral("A"),
                  QStringLiteral("body-a"));
        writeNote(dir.path() + QStringLiteral("/outside.html"), QStringLiteral("O"),
                  QStringLiteral("secret"));
        m_notesRoot = root;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject a;
        a[QStringLiteral("file")] = QStringLiteral("Inbox/a.html");
        QJsonObject r = call(s, 1, QStringLiteral("read_note"), a);
        QVERIFY2(r.value(QLatin1String("ok")).toBool(),
                 qPrintable(r.value(QLatin1String("error")).toString()));
        QVERIFY(r.value(QLatin1String("result")).toObject()
                    .value(QLatin1String("text")).toString().contains(QLatin1String("body-a")));
        a[QStringLiteral("file")] = QStringLiteral("../outside.html");
        r = call(s, 2, QStringLiteral("read_note"), a);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QVERIFY(r.value(QLatin1String("error")).toString()
                    .contains(QLatin1String("inside the Noter folder")));
    }

    // D6: quitting the event loop takes the endpoint file down even when the
    // bridge itself is never destroyed (the SIGTERM -> quit() path).
    void v0133_endpoint_unpublished_on_about_to_quit() {
        QTemporaryDir dir;
        auto *b = new McpBridge(makeHost(), this, m_name + QStringLiteral("-quit"),
                                dir.path());
        const QString path = dir.path() + QStringLiteral("/mcp-endpoint.json");
        QVERIFY(QFileInfo::exists(path));
        QVERIFY(QMetaObject::invokeMethod(qApp, "aboutToQuit",
                                          Qt::DirectConnection));
        QVERIFY(!QFileInfo::exists(path));
        delete b;
    }

    // ── v0.1.133 · Phase 2 tools ──────────────────────────────────────

    // Every tab-edit WRITE verb: validation errors never reach a card, the
    // card names tool + tab + operation + scope, Deny changes nothing and
    // Approve runs the host edit on the right tab.
    void v0133_tab_edit_verbs_card_approve_and_deny() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        m_fakeTabs[0].text = QStringLiteral("b\na\n");
        const qint64 t0 = tabIdAt(s, 0);
        struct Case { QString verb; QJsonObject args; QString mustSay; };
        const auto withTab = [t0](QJsonObject o) {
            o[QStringLiteral("tab_id")] = t0;
            return o;
        };
        const QVector<Case> cases = {
            {QStringLiteral("transform_lines"), withTab({{"op", "sort_asc"}}),
             QStringLiteral("transform_lines in 'notes.txt': sort_asc on the whole document")},
            {QStringLiteral("convert_case"), withTab({{"mode", "upper"}, {"scope", "document"}}),
             QStringLiteral("convert_case in 'notes.txt': upper case on the whole document")},
            {QStringLiteral("comment_lines"), withTab({{"start_line", 1}, {"end_line", 2}}),
             QStringLiteral("comment_lines in 'notes.txt': toggle line comments on lines 1-2")},
            {QStringLiteral("line_edit"), withTab({{"line", 2}, {"op", "duplicate"}}),
             QStringLiteral("line_edit in 'notes.txt': duplicate line 2")},
            {QStringLiteral("set_eol"), withTab({{"eol", "crlf"}}),
             QStringLiteral("set_eol in 'notes.txt': line endings to CRLF, converting")},
            {QStringLiteral("set_encoding"), withTab({{"encoding", "UTF-16 LE"}}),
             QStringLiteral("set_encoding in 'notes.txt': save as UTF-16 LE")},
            {QStringLiteral("undo"), withTab({{"steps", 2}}),
             QCoreApplication::translate("McpBridge", "%1 in '%2': %1 the last %n edit(s)", nullptr, 2)
                 .arg(QStringLiteral("undo"), QStringLiteral("notes.txt"))},
            {QStringLiteral("redo"), withTab({}),
             QCoreApplication::translate("McpBridge", "%1 in '%2': %1 the last %n edit(s)", nullptr, 1)
                 .arg(QStringLiteral("redo"), QStringLiteral("notes.txt"))},
            {QStringLiteral("rename_file"), withTab({{"new_name", "renamed.txt"}}),
             QStringLiteral("rename_file: rename")},
        };
        int rid = 100;
        for (const Case &c : cases) {
            // Deny first: nothing changes.
            const QString before = m_fakeTabs[0].text;
            const int editsBefore = m_edits;
            sendRequest(s, ++rid, c.verb, c.args);
            const QString card = cardText();
            VERIFY_CARD_WORDING2(card.contains(c.mustSay), qPrintable(c.verb + QStringLiteral(": ") + card));
            QVERIFY(clickCard(false));
            QCOMPARE(readObj(s).value(QLatin1String("error")).toString(),
                     QStringLiteral("denied by user"));
            QCOMPARE(m_edits, editsBefore);
            QCOMPARE(m_fakeTabs[0].text, before);
            QVERIFY(waitForCardGone());
            // Approve: the host ran exactly this op on this tab.
            sendRequest(s, ++rid, c.verb, c.args);
            QVERIFY(clickCard(true));
            const QJsonObject r = readObj(s);
            QVERIFY2(r.value(QLatin1String("ok")).toBool(), qPrintable(c.verb));
            QCOMPARE(m_lastEditOp, c.verb);
            QCOMPARE(qint64(r.value(QLatin1String("result")).toObject()
                                .value(QLatin1String("tab_id")).toDouble()), t0);
            QVERIFY(waitForCardGone());
        }
        QCOMPARE(m_fakeTabs[0].text.left(4), QStringLiteral("a\nb\n"));
    }

    void v0133_tab_edit_validation_never_shows_a_card() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QVector<QPair<QString, QJsonObject>> bad = {
            {QStringLiteral("transform_lines"), {{"op", "shuffle"}}},
            {QStringLiteral("transform_lines"), {{"op", "sort_asc"}, {"scope", "selection"}}}, // no selection
            {QStringLiteral("convert_case"), {{"mode", "upper"}}},                       // no selection
            {QStringLiteral("comment_lines"), {{"start_line", 3}, {"end_line", 1}}},
            {QStringLiteral("line_edit"), {{"line", 0}, {"op", "delete"}}},
            {QStringLiteral("set_eol"), {{"eol", "dos"}}},
            {QStringLiteral("set_encoding"), {{"encoding", "EBCDIC"}}},
            {QStringLiteral("undo"), {{"steps", 0}}},
            {QStringLiteral("rename_file"), {{"new_name", "../x"}}},
            {QStringLiteral("rename_file"), {{"new_name", ".bashrc"}}},          // protected target
            {QStringLiteral("transform_lines"), {{"op", "sort_asc"}, {"tab_id", 999999}}}, // stale
        };
        int rid = 200;
        for (const auto &b : bad) {
            const QJsonObject r = callNoCard(s, ++rid, b.first, b.second);
            QVERIFY2(!r.value(QLatin1String("ok")).toBool(),
                     qPrintable(b.first + QJsonDocument(b.second).toJson()));
        }
        QCOMPARE(m_edits, 0);
        // A modified tab: reinterpret needs explicit consent; reload needs a card.
        m_fakeTabs[1].path = QStringLiteral("/fake/u.txt");
        QJsonObject re{{"tab_index", 1}, {"encoding", "UTF-8"}, {"mode", "reinterpret"}};
        QJsonObject r = callNoCard(s, 220, QStringLiteral("set_encoding"), re);
        QVERIFY(r.value(QLatin1String("error")).toString().contains(QLatin1String("discard_unsaved")));
        re[QStringLiteral("discard_unsaved")] = true;
        sendRequest(s, 221, QStringLiteral("set_encoding"), re);
        VERIFY_CARD_WORDING(cardText().contains(QLatin1String("UNSAVED CHANGES WILL BE LOST")));
        QVERIFY(clickCard(false));
        readObj(s);
        QVERIFY(waitForCardGone());
        // A protected open file refuses every tab edit before a card.
        m_fakeTabs.append({QStringLiteral("config"), QStringLiteral("/home/u/.git/hooks/pre-push"),
                           QStringLiteral("x\n"), false});
        QJsonObject h{{"tab_index", int(m_fakeTabs.size() - 1)}, {"op", "reverse"}};
        r = callNoCard(s, 222, QStringLiteral("transform_lines"), h);
        QVERIFY(r.value(QLatin1String("error")).toString().contains(QLatin1String("refusing to write")));
    }

    void v0133_reload_and_close_need_a_card_only_when_unsaved() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        // Unmodified reload: immediate, no card.
        QJsonObject r = callNoCard(s, 1, QStringLiteral("reload_tab"), {{"tab_index", 0}});
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(m_lastEditOp, QStringLiteral("reload_tab"));
        // Modified close without consent: refused, tab stays.
        const int n = m_fakeTabs.size();
        r = callNoCard(s, 2, QStringLiteral("close_tab"), {{"tab_index", 1}});
        QVERIFY(r.value(QLatin1String("error")).toString().contains(QLatin1String("unsaved changes")));
        QCOMPARE(m_fakeTabs.size(), n);
        // With consent: a card that says the changes are lost; Deny keeps it.
        sendRequest(s, 3, QStringLiteral("close_tab"), {{"tab_index", 1}, {"discard_unsaved", true}});
        VERIFY_CARD_WORDING(cardText().contains(QLatin1String("DISCARD its unsaved changes")));
        QVERIFY(clickCard(false));
        readObj(s);
        QCOMPARE(m_fakeTabs.size(), n);
        QVERIFY(waitForCardGone());
        sendRequest(s, 4, QStringLiteral("close_tab"), {{"tab_index", 1}, {"discard_unsaved", true}});
        QVERIFY(clickCard(true));
        QVERIFY(readObj(s).value(QLatin1String("result")).toObject()
                    .value(QLatin1String("closed")).toBool());
        QCOMPARE(m_fakeTabs.size(), n - 1);
        QVERIFY(waitForCardGone());
        // Unmodified close: immediate.
        r = callNoCard(s, 5, QStringLiteral("close_tab"), {{"tab_index", 0}});
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QVERIFY(m_tabActions.contains(QStringLiteral("close_tab")));
    }

    // A save refused for its encoding answers with the reason, which names
    // the encoding, not a bare "could not save" (and never opens a dialog).
    void save_refused_for_encoding_names_it() {
        m_saveRefusal = QStringLiteral(
            "windows-1252 cannot store 1 character(s) in this document, starting on line 1: "
            "\"\u0915\" (U+0915). Saving in windows-1252 would replace them with '?'.");
        m_fakeTabs[0].modified = true;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        sendRequest(s, 301, QStringLiteral("save_tab"), {{"tab_index", 0}});
        QVERIFY(waitForCard());
        QVERIFY(clickCard(true));
        QJsonObject r = readObj(s);
        QCOMPARE(r.value(QLatin1String("ok")).toBool(), false);
        QCOMPARE(r.value(QLatin1String("error")).toString(),
                 QStringLiteral("could not save %1: %2")
                     .arg(QDir::toNativeSeparators(QStringLiteral("/fake/notes.txt")),
                          m_saveRefusal));
        QVERIFY(waitForCardGone());
        sendRequest(s, 302, QStringLiteral("save_all"));
        QVERIFY(waitForCard());
        QVERIFY(clickCard(true));
        r = readObj(s).value(QLatin1String("result")).toObject();
        const QJsonArray failed = r.value(QLatin1String("failed")).toArray();
        QCOMPARE(failed.size(), 1);
        QCOMPARE(failed.first().toObject().value(QLatin1String("error")).toString(),
                 QStringLiteral("could not save: %1").arg(m_saveRefusal));
        QVERIFY(waitForCardGone());
        // A plain write failure keeps its old wording.
        m_saveRefusal.clear();
        QCOMPARE(SaveReport::wireError(QStringLiteral("/fake/x.txt"), QString()),
                 QStringLiteral("could not save: %1")
                     .arg(QDir::toNativeSeparators(QStringLiteral("/fake/x.txt"))));
    }

    void v0133_save_all_one_card_lists_files() {
        m_fakeTabs[0].modified = true; // /fake/notes.txt
        m_fakeTabs.append({QStringLiteral("b.txt"), QStringLiteral("/fake/b.txt"),
                           QStringLiteral("b"), true});
        m_fakeTabs.append({QStringLiteral(".bashrc"), QStringLiteral("/home/u/.bashrc"),
                           QStringLiteral("x"), true});
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        sendRequest(s, 1, QStringLiteral("save_all"));
        QFrame *card = waitForCard();
        QVERIFY(card);
        QVERIFY(cardText().contains(QCoreApplication::translate("McpBridge", "%n modified file(s)", nullptr, 2)));
        QVERIFY(cardText().contains(QCoreApplication::translate("McpBridge", "%n untitled tab(s)", nullptr, 1)));
        const QString preview = card->findChild<QLabel *>(QStringLiteral("mcpApprovalPreview"))->text();
        QVERIFY(preview.contains(QLatin1String("notes.txt")) && preview.contains(QLatin1String("b.txt")));
        QVERIFY(!preview.contains(QLatin1String(".bashrc")));
        QVERIFY(clickCard(true));
        const QJsonObject r = readObj(s).value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("saved")).toArray().size(), 2);
        QCOMPARE(r.value(QLatin1String("skipped_untitled")).toArray().size(), 1);
        QCOMPARE(r.value(QLatin1String("skipped_protected")).toArray().size(), 1);
        QCOMPARE(m_savedTabs.size(), 2);
    }

    void v0133_act_and_app_verbs() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const qint64 t1 = tabIdAt(s, 1);
        QJsonObject r = callNoCard(s, 1, QStringLiteral("activate_tab"), {{"tab_id", t1}});
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(m_currentIndex, 1);
        // activate_tab must name a tab: no "current" fallback.
        QVERIFY(!callNoCard(s, 2, QStringLiteral("activate_tab"), {}).value(QLatin1String("ok")).toBool());
        for (const auto &a : QVector<QPair<QString, QJsonObject>>{
                 {QStringLiteral("set_read_only"), {{"on", true}}},
                 {QStringLiteral("bookmarks"), {{"action", "toggle"}, {"line", 1}}},
                 {QStringLiteral("fold"), {{"action", "unfold_all"}}},
                 {QStringLiteral("set_preview"), {{"on", true}}}}) {
            r = callNoCard(s, 3, a.first, a.second);
            QVERIFY2(r.value(QLatin1String("ok")).toBool(), qPrintable(a.first));
            QCOMPARE(m_tabActions.last(), a.first);
        }
        QVERIFY(!callNoCard(s, 4, QStringLiteral("bookmarks"), {{"action", "toggle"}})
                     .value(QLatin1String("ok")).toBool()); // line missing
        QVERIFY(!callNoCard(s, 5, QStringLiteral("set_read_only"), {})
                     .value(QLatin1String("ok")).toBool());
        r = callNoCard(s, 6, QStringLiteral("set_theme"), {{"theme", "dark"}});
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(r.value(QLatin1String("result")).toObject().value(QLatin1String("theme")).toString(),
                 QStringLiteral("Dark"));
        QVERIFY(!callNoCard(s, 7, QStringLiteral("set_theme"), {{"theme", "Solarized"}})
                     .value(QLatin1String("ok")).toBool());
        QVERIFY(callNoCard(s, 8, QStringLiteral("set_view"), {{"zoom", 14}, {"word_wrap", true}})
                    .value(QLatin1String("ok")).toBool());
        QVERIFY(!callNoCard(s, 9, QStringLiteral("set_view"), {{"zoom", 99}}).value(QLatin1String("ok")).toBool());
        QVERIFY(!callNoCard(s, 10, QStringLiteral("set_view"), {}).value(QLatin1String("ok")).toBool());
        // compare_with_file: a credential path is refused; a real file opens.
        QTemporaryDir dir;
        const QString key = dir.path() + QStringLiteral("/server.pem");
        QFile kf(key);
        QVERIFY(kf.open(QIODevice::WriteOnly));
        kf.write("k");
        kf.close();
        QStringList refused{key};
#ifndef Q_OS_WIN
        // A POSIX symlink onto the key (QFile::link is a .lnk shortcut on Windows).
        QVERIFY(QFile::link(key, dir.path() + QStringLiteral("/innocent.txt")));
        refused << dir.path() + QStringLiteral("/innocent.txt");
#endif
        for (const QString &p : refused) {
            r = callNoCard(s, 11, QStringLiteral("compare_with_file"), {{"path", p}});
            QVERIFY2(r.value(QLatin1String("error")).toString().contains(QLatin1String("deny-list")),
                     qPrintable(p));
        }
        const QString ok = dir.path() + QStringLiteral("/ok.txt");
        QFile of(ok);
        QVERIFY(of.open(QIODevice::WriteOnly));
        of.write("x");
        of.close();
        QVERIFY(callNoCard(s, 12, QStringLiteral("compare_with_file"), {{"path", ok}})
                    .value(QLatin1String("ok")).toBool());
    }

    void v0133_pure_tools_text_or_tab_and_deny_list() {
        m_fakeTabs.append({QStringLiteral("id_rsa"), QStringLiteral("/home/u/.ssh/id_rsa"),
                           QStringLiteral("-----BEGIN KEY-----\nsecret\n"), false});
        const int key = m_fakeTabs.size() - 1;
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject r = callNoCard(s, 1, QStringLiteral("hash_text"), {{"text", "abc"}, {"algo", "md5"}});
        QCOMPARE(r.value(QLatin1String("result")).toObject().value(QLatin1String("hash")).toString(),
                 QStringLiteral("H(abc)"));
        QCOMPARE(m_lastComputeArgs.value(QLatin1String("algo")).toString(), QStringLiteral("md5"));
        r = callNoCard(s, 2, QStringLiteral("hash_text"), {{"tab_index", 0}});
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(m_lastComputeArgs.value(QLatin1String("text")).toString(), m_fakeTabs[0].text);
        // The credential tab never reaches the host, through any pure tool.
        m_lastComputeOp.clear();
        for (const char *v : {"hash_text", "encode_text", "check_brackets", "list_symbols",
                              "mermaid_to_npd", "repair_json"}) {
            QJsonObject a{{"tab_index", key}};
            if (QLatin1String(v) == QLatin1String("encode_text"))
                a[QStringLiteral("op")] = QStringLiteral("base64_encode");
            r = callNoCard(s, 3, QLatin1String(v), a);
            QVERIFY2(!r.value(QLatin1String("ok")).toBool(), v);
            QVERIFY(!QJsonDocument(r).toJson().contains("secret"));
        }
        QVERIFY(m_lastComputeOp.isEmpty());
        QJsonObject d{{"left", QJsonObject{{"tab_index", key}}}, {"right", QJsonObject{{"text", "x"}}}};
        QVERIFY(!callNoCard(s, 4, QStringLiteral("diff_text"), d).value(QLatin1String("ok")).toBool());
        d[QStringLiteral("left")] = QJsonObject{{"text", "x"}};
        QVERIFY(callNoCard(s, 5, QStringLiteral("diff_text"), d).value(QLatin1String("result"))
                    .toObject().value(QLatin1String("identical")).toBool());
        // Validation.
        QVERIFY(!callNoCard(s, 6, QStringLiteral("hash_text"), {{"text", "x"}, {"algo", "crc"}})
                     .value(QLatin1String("ok")).toBool());
        QVERIFY(!callNoCard(s, 7, QStringLiteral("hash_text"), {{"text", "x"}, {"tab_index", 0}})
                     .value(QLatin1String("ok")).toBool());
        QVERIFY(!callNoCard(s, 8, QStringLiteral("generate_password"), {{"length", 3}})
                     .value(QLatin1String("ok")).toBool());
        QVERIFY(!callNoCard(s, 9, QStringLiteral("generate_password"),
                            {{"classes", QJsonArray{"emoji"}}}).value(QLatin1String("ok")).toBool());
        QVERIFY(callNoCard(s, 10, QStringLiteral("generate_password"),
                           {{"mode", "passphrase"}, {"words", 5}}).value(QLatin1String("ok")).toBool());
        QCOMPARE(m_lastComputeArgs.value(QLatin1String("words")).toInt(), 5);
        // Format options: only what the formatter has.
        QVERIFY(callNoCard(s, 11, QStringLiteral("format_text"),
                           {{"kind", "html"}, {"text", "<p/>"}, {"minify", true}})
                    .value(QLatin1String("ok")).toBool());
        QVERIFY(m_lastComputeArgs.value(QLatin1String("minify")).toBool());
        QVERIFY(!callNoCard(s, 13, QStringLiteral("format_text"),
                            {{"kind", "sql"}, {"text", "select 1"}, {"minify", true}})
                     .value(QLatin1String("ok")).toBool());
        QVERIFY(callNoCard(s, 12, QStringLiteral("format_text"),
                           {{"kind", "sql"}, {"text", "select 1"}, {"keyword_case", "lower"}})
                    .value(QLatin1String("ok")).toBool());
        QCOMPARE(m_lastComputeOp, QStringLiteral("format"));
    }

    // match_case / whole_word / column on find_in_tab and search_project; the
    // defaults keep the historical case-insensitive literal behaviour.
    void v0133_find_options_and_columns() {
        m_fakeTabs[0].text = QStringLiteral("  Foo food FOO\nbar\n");
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        auto matches = [&](QJsonObject a) {
            a[QStringLiteral("index")] = 0;
            return call(s, 1, QStringLiteral("find_in_tab"), a)
                .value(QLatin1String("result")).toObject()
                .value(QLatin1String("matches")).toArray();
        };
        QJsonArray m = matches({{"query", "foo"}});
        QCOMPARE(m.size(), 1);
        QCOMPARE(m.at(0).toObject().value(QLatin1String("column")).toInt(), 3); // default: insensitive
        m = matches({{"query", "FOO"}, {"match_case", true}});
        QCOMPARE(m.at(0).toObject().value(QLatin1String("column")).toInt(), 12);
        m = matches({{"query", "foo"}, {"match_case", true}});
        QCOMPARE(m.at(0).toObject().value(QLatin1String("column")).toInt(), 7); // inside "food"
        m = matches({{"query", "foo"}, {"match_case", true}, {"whole_word", true}});
        QCOMPARE(m.size(), 0);
        // A regex stays case-sensitive by default: "fo+" as a whole word finds
        // nothing ("Foo", "FOO" differ in case; "food" is not a whole word).
        QCOMPARE(matches({{"query", "fo+"}, {"regex", true}, {"whole_word", true}}).size(), 0);
        m = matches({{"query", "fo+"}, {"regex", true}, {"whole_word", true},
                     {"match_case", false}});
        QCOMPARE(m.at(0).toObject().value(QLatin1String("column")).toInt(), 3);
        QVERIFY(!call(s, 2, QStringLiteral("find_in_tab"), {{"query", "x"}, {"match_case", "yes"}})
                     .value(QLatin1String("ok")).toBool());
        const QJsonArray res = call(s, 3, QStringLiteral("search_project"),
                                    {{"query", "bar"}, {"match_case", true}})
                                   .value(QLatin1String("result")).toObject()
                                   .value(QLatin1String("results")).toArray();
        QVERIFY(!res.isEmpty());
        QCOMPARE(res.at(0).toObject().value(QLatin1String("column")).toInt(), 1);
    }

    // whole_word with Hindi: a vowel sign (a combining mark) is part of the
    // word it follows, so "कम" is not a whole word inside "कमा" or "माकम".
    void unicode_whole_word_marks() {
        m_fakeTabs[0].text = QString::fromUtf8("कमा माकम कम\n");
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QJsonArray m = call(s, 1, QStringLiteral("find_in_tab"),
                                  {{"index", 0}, {"query", QString::fromUtf8("कम")},
                                   {"whole_word", true}})
                                 .value(QLatin1String("result")).toObject()
                                 .value(QLatin1String("matches")).toArray();
        QCOMPARE(m.size(), 1);
        QCOMPARE(m.at(0).toObject().value(QLatin1String("column")).toInt(), 10);
        // Without whole_word the first hit is inside "कमा".
        const QJsonArray any = call(s, 2, QStringLiteral("find_in_tab"),
                                    {{"index", 0}, {"query", QString::fromUtf8("कम")}})
                                   .value(QLatin1String("result")).toObject()
                                   .value(QLatin1String("matches")).toArray();
        QCOMPARE(any.at(0).toObject().value(QLatin1String("column")).toInt(), 1);
    }

    // The one column unit on this wire: 1-based UTF-16 code units (an emoji
    // is 2). find_in_tab defines it; the host converts for select_range,
    // insert_text and get_status (test_mcp_host_control "cols:").
    void find_in_tab_columns_are_utf16_units() {
        const QString saved = m_fakeTabs[0].text;
        m_fakeTabs[0].text = QString::fromUtf8("😀😀x\nनमस्ते x\nabc x\n");
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        const QJsonArray m = call(s, 1, QStringLiteral("find_in_tab"),
                                  {{"index", 0}, {"query", "x"}, {"match_case", true}})
                                 .value(QLatin1String("result")).toObject()
                                 .value(QLatin1String("matches")).toArray();
        QCOMPARE(m.size(), 3);
        QCOMPARE(m.at(0).toObject().value(QLatin1String("column")).toInt(), 5);
        QCOMPARE(m.at(1).toObject().value(QLatin1String("column")).toInt(), 8);
        QCOMPARE(m.at(2).toObject().value(QLatin1String("column")).toInt(), 5);
        m_fakeTabs[0].text = saved;
    }

    // apply_edit options: literal default unchanged; options go to the host
    // engine; all_open shows one card with every tab and its count.
    void v0133_apply_edit_options_and_all_open() {
        m_fakeTabs[0].text = QStringLiteral("cat Cat\n");
        m_fakeTabs[1].text = QStringLiteral("CAT\n");
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        sendRequest(s, 1, QStringLiteral("apply_edit"),
                    {{"find", "cat"}, {"replace", "dog"}, {"all", true},
                     {"match_case", false}, {"scope", "all_open"}});
        QFrame *card = waitForCard();
        QVERIFY(card);
        VERIFY_CARD_WORDING(cardText().contains(QLatin1String("2 open tab")));
        VERIFY_CARD_WORDING(cardText().contains(QLatin1String("case-insensitive")));
        // R17: find, replace and the per-tab counts, in the scrollable box.
        auto *full = card->findChild<QPlainTextEdit *>(QStringLiteral("mcpApprovalPreviewFull"));
        QVERIFY(full);
        const QString prev = full->toPlainText();
        QVERIFY2(prev.contains(QLatin1String("notes.txt: 2")) && prev.contains(QLatin1String("Untitled 1: 1")),
                 qPrintable(prev));
        // The document changes under the card: nothing is replaced anywhere.
        m_fakeTabs[1].text = QStringLiteral("CAT cat\n");
        QVERIFY(clickCard(true));
        QJsonObject r = readObj(s);
        QVERIFY(!r.value(QLatin1String("ok")).toBool());
        QVERIFY(r.value(QLatin1String("error")).toString().contains(QLatin1String("changed while")));
        QCOMPARE(m_fakeTabs[0].text, QStringLiteral("cat Cat\n"));
        QVERIFY(waitForCardGone());
        sendRequest(s, 2, QStringLiteral("apply_edit"),
                    {{"find", "cat"}, {"replace", "dog"}, {"all", true},
                     {"match_case", false}, {"scope", "all_open"}});
        QVERIFY(clickCard(true));
        r = readObj(s).value(QLatin1String("result")).toObject();
        QCOMPARE(r.value(QLatin1String("count")).toInt(), 4);
        QCOMPARE(r.value(QLatin1String("tabs")).toArray().size(), 2);
        QVERIFY(waitForCardGone());
        // all_open does not take a tab; the deny-listed tab is never touched.
        QVERIFY(!callNoCard(s, 3, QStringLiteral("apply_edit"),
                            {{"find", "x"}, {"replace", "y"}, {"scope", "all_open"}, {"tab_index", 0}})
                     .value(QLatin1String("ok")).toBool());
    }

    // The literal default path never treats $1 as a template.
    void v0133_literal_replace_keeps_dollar_one() {
        m_fakeTabs[0].text = QStringLiteral("price: X\n");
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        sendRequest(s, 1, QStringLiteral("apply_edit"),
                    {{"find", "X"}, {"replace", "$1.00"}, {"tab_index", 0}});
        QVERIFY(clickCard(true));
        QVERIFY(readObj(s).value(QLatin1String("ok")).toBool());
        QCOMPARE(m_fakeTabs[0].text, QStringLiteral("price: $1.00\n"));
    }

    void v0133_new_tab_language_title_and_diagram_template() {
        QLocalSocket s;
        QVERIFY(connectClient(s));
        readGreeting(s);
        QJsonObject r = call(s, 1, QStringLiteral("new_tab"),
                             {{"text", "x"}, {"language", "py"}, {"title", "scratch.py"}});
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(m_fakeTabs.last().language, QStringLiteral("Python"));
        QCOMPARE(m_fakeTabs.last().title, QStringLiteral("scratch.py"));
        const int n = m_fakeTabs.size();
        QVERIFY(!call(s, 2, QStringLiteral("new_tab"), {{"language", "klingon"}})
                     .value(QLatin1String("ok")).toBool());
        QCOMPARE(m_fakeTabs.size(), n); // no tab created on a bad language
        r = call(s, 3, QStringLiteral("create_diagram"), {{"template", "er"}});
        QVERIFY(r.value(QLatin1String("ok")).toBool());
        QCOMPARE(m_fakeTabs.last().text, QStringLiteral("diagram er\n"));
        QVERIFY(!call(s, 4, QStringLiteral("create_diagram"), {{"template", "er"}, {"source", "x"}})
                     .value(QLatin1String("ok")).toBool());
        QVERIFY(!call(s, 5, QStringLiteral("create_diagram"), {{"template", "gantt"}})
                     .value(QLatin1String("ok")).toBool());
        // export_diagram's accepted set comes from the host (jpeg here).
        m_fakeTabs.append({QStringLiteral("d.npd"), QString(), QStringLiteral("x"), false,
                           QStringLiteral("Plain Text"), true});
        r = callNoCard(s, 6, QStringLiteral("export_diagram"),
                       {{"tab_index", int(m_fakeTabs.size() - 1)}, {"path", "/tmp/x.svg"}, {"format", "svg"}});
        QVERIFY(r.value(QLatin1String("error")).toString().contains(QLatin1String("png|jpeg|pdf")));
    }

    void endpoint_file_is_published() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString name = m_name + QStringLiteral("-pub");
        auto *b = new McpBridge(makeHost(), this, name, dir.path());
        QVERIFY(b->isListening());

        const QString path = dir.path() + QStringLiteral("/mcp-endpoint.json");
        QVERIFY(QFileInfo::exists(path));
        QCOMPARE(b->endpointFilePath(), path);

        QFile f(path);
        QVERIFY(f.open(QIODevice::ReadOnly));
        const QByteArray bytes = f.readAll();
        f.close();
        // Compact object + trailing newline, no BOM.
        QVERIFY(bytes.endsWith('\n'));
        QVERIFY(!bytes.startsWith("\xEF\xBB\xBF"));
        QJsonParseError err{};
        const QJsonDocument doc = QJsonDocument::fromJson(bytes, &err);
        QCOMPARE(err.error, QJsonParseError::NoError);
        QVERIFY(doc.isObject());
        const QJsonObject o = doc.object();

        QCOMPARE(o.value(QLatin1String("notepatra_mcp_endpoint")).toInt(), 1);
        const QString value = o.value(QLatin1String("value")).toString();
        QVERIFY(!value.isEmpty());
        QCOMPARE(value, b->fullServerName());
        QCOMPARE(o.value(QLatin1String("name")).toString(), name);
        QCOMPARE(qint64(o.value(QLatin1String("pid")).toDouble()),
                 QCoreApplication::applicationPid());
#ifdef Q_OS_WIN
        QCOMPARE(o.value(QLatin1String("kind")).toString(),
                 QStringLiteral("named_pipe"));
        QVERIFY(value.startsWith(QLatin1String("\\\\.\\pipe\\")));
#else
        QCOMPARE(o.value(QLatin1String("kind")).toString(),
                 QStringLiteral("unix_socket"));
        QVERIFY(value.startsWith(QLatin1Char('/')));
#endif
        delete b;
    }

    void endpoint_file_removed_on_destroy() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        auto *b = new McpBridge(makeHost(), this,
                                m_name + QStringLiteral("-unpub"), dir.path());
        QVERIFY(b->isListening());
        const QString path = dir.path() + QStringLiteral("/mcp-endpoint.json");
        QVERIFY(QFileInfo::exists(path));
        delete b;
        // Clean shutdown removes it; only a crash may leave it stale (by
        // design — the reader's connect attempt is the liveness test).
        QVERIFY(!QFileInfo::exists(path));
    }

    void endpoint_not_published_when_bind_fails() {
        // A bridge that never bound must publish NOTHING — an endpoint file
        // naming a socket this instance does not serve would send the sidecar
        // to a dead address and defeat the whole discovery mechanism.
        //
        // Forcing the failure needs a name that CANNOT bind, not a duplicate
        // name: measured on Qt 5.15/Linux, a second listen() on a live peer's
        // name SUCCEEDS (Qt replaces the socket file), so a duplicate proves
        // nothing here. An absolute path under a directory that does not exist
        // fails with ENOENT on Unix; on Windows an embedded backslash is
        // illegal in the pipe-name portion of \\.\pipe\<name>.
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
#ifdef Q_OS_WIN
        const QString bad = QStringLiteral("notepatra\\mcp\\selftest\\bad");
#else
        const QString bad = dir.path() +
                            QStringLiteral("/no-such-subdir/np-mcp.sock");
#endif
        auto *b = new McpBridge(makeHost(), this, bad, dir.path());
        // Publication is a biconditional with the bind: asserting it in BOTH
        // directions keeps this section honest even if some platform manages
        // to bind the name above.
        QCOMPARE(!b->endpointFilePath().isEmpty(), b->isListening());
        QCOMPARE(QFileInfo::exists(dir.path() +
                                   QStringLiteral("/mcp-endpoint.json")),
                 b->isListening());
#ifndef Q_OS_WIN
        // Verified locally: ENOENT really does defeat the bind on Unix. The
        // Windows arm rests on the biconditional above only — the pipe-name
        // rule was not exercised on real Windows here.
        QVERIFY(!b->isListening());
#endif
        delete b;
    }
};

// Custom main (behaviourally identical to QTEST_MAIN for a widget test) with
// UNBUFFERED stdio: on offscreen-Windows CI this test can hit a hard crash
// whose buffered QtTest output is otherwise lost, hiding which section died.
// Unbuffered output makes the last "PASS : …" line survive, localizing it.
int main(int argc, char *argv[]) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    setvbuf(stderr, nullptr, _IONBF, 0);
    QApplication app(argc, argv);
    app.setAttribute(Qt::AA_Use96Dpi, true);
    TestMcpBridge tc;
    QTEST_SET_MAIN_SOURCE_PATH

    // Mirror QtTest's full report into a FILE as well as stdout.
    //
    // Why: on Windows CI, ctest printed NOTHING for this test even with
    // --output-on-failure — no PASS lines, no failing QCOMPARE, no line number.
    // Three sections were failing and the log could not say WHICH assertion or
    // why, which costs a whole ~90-minute cycle per guess. QtTest's own `-o
    // <file>,txt` logger writes independently of ctest's capture, so the CI step
    // can cat it unconditionally. Only active when NP_MCP_PROGRESS is set, i.e.
    // in CI — a local run is untouched.
    QVector<char *> args(argv, argv + argc);
    QByteArray logArg;
    const QByteArray progress = qgetenv("NP_MCP_PROGRESS");
    if (!progress.isEmpty()) {
        logArg = progress + ".qtest.txt,txt";
        args << const_cast<char *>("-o") << logArg.data();
    }
    int argcOut = args.size();
    const int rc = QTest::qExec(&tc, argcOut, args.data());

    // Proves qExec's own finalization completed. Kept: it is what established
    // that there was never a teardown crash here at all — every section runs and
    // qExec returns normally. The earlier "crash" reading came from a marker
    // that wrote LEAVE even for a FAILED section.
    npWriteProgress("QEXEC_RETURNED", rc == 0 ? "rc=0" : "rc=nonzero");
    std::fflush(stdout);
    std::fflush(stderr);
    // Plain return, NOT std::_Exit. _Exit was added on the theory that this
    // executable crashed during static destruction; the tracker has since shown
    // qExec returning cleanly with a real failure count, so there is nothing to
    // skip — and hard-exiting is a plausible reason ctest captured no output.
    return rc;
}
#include "test_mcp_bridge.moc"
