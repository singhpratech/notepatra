// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_AGENT_COMMAND_H
#define NOTEPATRA_AGENT_COMMAND_H

// ═══════════════════════════════════════════════════════════════════════
// Agent project commands: the Agent asks to run one command line in the
// project folder (its tests, a build, a linter) so it can check its own
// work. Nothing here decides to run anything: the AI panel shows the exact
// command on a card and starts a ProcessRunner only after the user presses
// Run. This file holds the parts that do not need the panel:
//
//   * the tool's name and JSON schema (offered in the Agent segment only);
//   * argument checks: the folder must resolve inside the workspace after
//     canonicalising (symlinks followed), the timeout is bounded;
//   * assessRisk(): a small, documented heuristic that names what a command
//     line may do that deserves a second look (deleting outside the project,
//     elevation, a download piped into a shell, force-push, disk formatting,
//     network access ...). It only WARNS; it never blocks and never decides;
//   * the output pipeline: bytes -> UTF-8 (invalid bytes become U+FFFD) ->
//     ANSI escape sequences removed -> lines; the model gets the first and
//     last lines with an "N lines omitted" marker, sized to its context
//     window; the user sees everything (live view + a saved log file);
//   * ProcessRunner: starts the shell asynchronously with stdin closed, in a
//     process group of its own (POSIX: setsid) or a job object (Windows), so
//     Stop, the timeout and teardown end the whole process tree.
//
// AiTools::execute() never runs this tool: it needs the panel's approval.
// The MCP bridge does not offer it.
// ═══════════════════════════════════════════════════════════════════════

#include <QByteArray>
#include <QElapsedTimer>
#include <QJsonObject>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QStringList>
#include <QVector>

#include <memory>

#include "shell_choice.h"

class QFile;
class QProcess;
class QTextDecoder;
class QTimer;

namespace AgentCommand {

// The tool's name as the model sees it. A header constant so code that only
// needs to recognise the name (ai_tools.cpp) has no link dependency here.
inline constexpr char kToolName[] = "run_project_command";
inline bool isCommandTool(const QString &name) { return name == QLatin1String(kToolName); }

constexpr int kDefaultTimeoutSec = 120;
constexpr int kMaxTimeoutSec = 600;
constexpr int kMaxCommandChars = 8000;
// Commands one user turn may ask for (approved or not). Past it the call is
// refused with error_kind "command_limit" and no card is shown.
constexpr int kMaxCommandsPerTurn = 8;
// After Stop / the timeout: how long the tree gets to end on its own before
// it is killed outright (POSIX; Windows ends it at once).
constexpr int kStopGraceMs = 1500;

// The JSON-Schema tool definition ({"type":"function","function":{...}}).
QJsonObject toolDefinition();

// A checked request.
struct Request {
    QString command;      // the command line (outer whitespace trimmed)
    QString folderArg;    // as sent; empty = the workspace root
    QString folderAbs;    // canonical absolute folder it runs in
    QString folderShown;  // relative to the workspace, "." for its root
    QString workspace;    // canonical workspace root
    int timeoutSec = kDefaultTimeoutSec;
};

// Checks the model's arguments. False with *errorKind ("invalid_args",
// "outside_workspace", "not_found") and an English *message when they cannot
// run. A timeout above the maximum is lowered to it (not an error).
bool parseRequest(const QJsonObject &args, const QString &workspaceRoot, Request *out,
                  QString *errorKind, QString *message);

// The folder a request runs in: `folderArg` relative to the workspace (or an
// absolute path inside it), canonicalised with symlinks resolved; it must be
// an existing directory inside the canonical workspace root.
bool resolveFolder(const QString &folderArg, const QString &workspaceRoot, QString *folderAbs,
                   QString *errorKind);

// A command line edited on the card: not empty, no NUL, within the size cap.
bool commandTextUsable(const QString &command, QString *why = nullptr);

// ── Risk heuristic ──────────────────────────────────────────────────────
// One reason a command deserves a second look. `code` is stable (tests,
// logs); `text` is the translated sentence the card shows.
struct Risk {
    QString code;
    QString text;
};
// Codes: "elevation", "delete_outside", "delete_everything",
// "delete_variable_path", "download_exec", "force_push", "discard_work",
// "disk", "power", "permissions", "kill_others", "fork_bomb",
// "write_outside", "secrets", "publish", "network".
// Pure and best-effort: it reads the text, it runs nothing, it never blocks.
QVector<Risk> assessRisk(const QString &command, const QString &workspaceRoot,
                         const QString &folderAbs);

// ── Output pipeline ────────────────────────────────────────────────────
// Removes ANSI / VT escape sequences from decoded text: CSI (ESC [ ... final),
// OSC (ESC ] ... BEL or ESC \), DCS/SOS/PM/APC strings, two- and three-byte
// ESC sequences, the 8-bit CSI (U+009B), and C0 controls other than tab,
// newline and carriage return. Keeps state across feed() calls, so a sequence
// split between two reads is still removed.
class AnsiStripper {
public:
    QString feed(const QString &text);
    void reset() { m_state = Normal; m_seqLen = 0; }
private:
    enum State { Normal, Esc, EscIntermediate, Csi, StringSeq, StringSeqEsc };
    State m_state = Normal;
    int m_seqLen = 0;
};

// The model's view of the output: whole lines, where a carriage return not
// followed by a newline starts the line again (progress bars keep their last
// state), each line cut at kMaxLineChars. Keeps the first kHeadLines and the
// last kTailLines lines and counts the rest.
class LineDigest {
public:
    static constexpr int kHeadLines = 60;
    static constexpr int kTailLines = 200;
    static constexpr int kMaxLineChars = 500;
    void feed(const QString &text);
    void finish();  // the last line without a newline counts too
    int totalLines() const { return m_total; }
    const QStringList &head() const { return m_head; }
    QStringList tail() const;  // oldest first
private:
    void endLine();
    QStringList m_head;
    QVector<QString> m_ring;
    int m_ringStart = 0;
    int m_total = 0;
    QString m_cur;
    int m_curExtra = 0;
    bool m_pendingCR = false;
    bool m_curHasText = false;
};

// Head + "[... N lines omitted ...]" + tail, keeping at most `headKeep`
// first and `tailKeep` last lines of what the digest holds.
QString joinDigest(const QStringList &head, const QStringList &tail, int totalLines,
                   int headKeep, int tailKeep, int *omitted);

// What a finished (or failed-to-start) run reports.
struct Outcome {
    bool started = false;
    QString startError;      // why the shell could not start
    int exitCode = -1;
    bool crashed = false;    // ended by a signal that was not ours
    bool timedOut = false;
    bool stopped = false;    // Stop, or the panel / turn / app went away
    QString stopReason;      // "user", "panel-closed", "turn-ended", "quit", "timeout"
    qint64 durationMs = 0;
    QString shell;           // shell display name
    QStringList head, tail;  // from the LineDigest
    int totalLines = 0;
    qint64 totalBytes = 0;
    QString logPath;         // the full output, saved (may be empty)
    bool logCut = false;     // the log stopped at its size cap
};

// The tool-result body the model gets for a run, as compact JSON. It fits
// `tokenCap` tokens when that is > 0 (fewer kept lines; never cut later in
// a way that loses the tail). `requested` is the command the model sent;
// `ran` what actually ran (the user may have edited it).
QString resultContent(const Request &req, const QString &requested, const QString &ran,
                      const Outcome &o, int tokenCap);

// Where the full output of runs is saved (the app's cache folder).
QString logFolder();

// ── ProcessRunner ──────────────────────────────────────────────────────
// Runs one approved command line. Asynchronous: start() returns at once,
// output is collected from the event loop, finished() is emitted once.
class ProcessRunner : public QObject {
    Q_OBJECT
public:
    explicit ProcessRunner(QObject *parent = nullptr);
    // Kills the tree (no grace) if it still runs.
    ~ProcessRunner() override;

    // False when the shell could not be started (outcome() says why;
    // finished() is still emitted, from the event loop).
    bool start(const QString &command, const QString &folderAbs, int timeoutSec);
    // Ends the run: the tree gets kStopGraceMs to exit (POSIX), then is
    // killed. Safe to call more than once and after it ended.
    void stop(const QString &reason);
    // Kills the whole tree now, without the grace period.
    void killNow(const QString &reason);

    bool isRunning() const { return m_running; }
    bool isFinished() const { return m_finished; }
    bool stopRequested() const { return m_stopRequested; }
    qint64 elapsedMs() const;
    const Outcome &outcome() const { return m_outcome; }
    NpShellChoice shell() const { return m_shell; }
    qint64 processId() const;

    // Display text gathered since the last call (ANSI removed, CRs as line
    // breaks). Bounded: when output arrives faster than it is taken, only
    // the newest part is kept and a marker says how much was skipped (the
    // log file has it all).
    QString takePendingDisplay();

    // Tests: the program and arguments start() would use.
    static void commandLineFor(const NpShellChoice &shell, const QString &command,
                               QString *program, QStringList *args, QString *nativeArgs);

signals:
    // New display text is waiting (emitted at most every ~100 ms).
    void outputAvailable();
    void finished();

private:
    void onReadyRead();
    void onProcessFinished();
    void consume(const QByteArray &bytes);
    void appendDisplay(const QString &text);
    void finishOnce();
    void signalTree(bool hard);
    void openLog(const QString &command, const QString &folderAbs);
    void writeLog(const QString &text);
    void closeLog();

    QProcess *m_proc = nullptr;
    NpShellChoice m_shell;
    Outcome m_outcome;
    QElapsedTimer m_clock;
    QTimer *m_timeout = nullptr;
    QTimer *m_grace = nullptr;
    QTimer *m_notify = nullptr;
    std::unique_ptr<QTextDecoder> m_decoder;
    AnsiStripper m_ansi;
    LineDigest m_digest;
    bool m_displayPendingCR = false;
    QStringList m_pending;     // display chunks not taken yet
    int m_pendingChars = 0;
    qint64 m_skippedChars = 0;
    std::unique_ptr<QFile> m_log;
    qint64 m_logBytes = 0;
    bool m_running = false;
    bool m_finished = false;
    bool m_stopRequested = false;
    qint64 m_pid = 0;      // the shell's pid (POSIX: also its process group)
#ifdef Q_OS_WIN
    void *m_job = nullptr; // job object holding the tree
#endif
};

}  // namespace AgentCommand

#endif  // NOTEPATRA_AGENT_COMMAND_H
