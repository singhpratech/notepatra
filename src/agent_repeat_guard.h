// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_AGENT_REPEAT_GUARD_H
#define NOTEPATRA_AGENT_REPEAT_GUARD_H

// ═══════════════════════════════════════════════════════════════════════
// AgentRepeatGuard — agent-loop perseveration breaker (pure logic).
//
// Small models stuck on a failing tool call tend to re-send the SAME
// call verbatim until the round budget burns out, then return empty
// output. This class is the deterministic detector the agent loop
// (AIPanel::handleToolCall) consults:
//
//   • after every executed call, recordFailure()/recordSuccess() track
//     the streak of CONSECUTIVE byte-identical failing calls (same tool
//     name + same canonical args JSON). Any success or any different
//     call resets the streak.
//   • when the 2nd identical failure lands, recordFailure() returns
//     NudgeOnce exactly once — the loop injects a one-time system note
//     telling the model to change strategy.
//   • before executing a call, shouldRefuse() answers true once the
//     same signature has already failed twice — the loop then refuses
//     to execute it and returns error_kind:"repeated_call" instead.
//
// Also hosts forcedFinalText(), the force-finalize formatter: when a
// tool-active turn ends with EMPTY model output, the loop surfaces the
// last tool error (or a summary of the actions taken) instead of a
// silent empty reply.
//
// Repeated SUCCESSFUL calls are counted too: the same (tool, args) that
// returned byte-identical output kMaxIdenticalResults times in a row is
// refused on the next attempt (the model already has that output), until
// something changes state (a write, an approved query) via stateChanged().
//
// Header-only and model-agnostic by construction: no model names, no
// content heuristics — only byte-equality of (tool, args) and error/ok
// outcomes. Unit-tested in test_ai_tools.cpp.
// ═══════════════════════════════════════════════════════════════════════

#include <QCryptographicHash>
#include <QHash>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSet>
#include <QString>
#include <QStringList>

// Per-turn limits of the agent loop. When either is used up the loop sends
// ONE final request with no tools, asking for the answer from what was
// gathered, and then ends the turn.
struct AgentTurnBudget {
    static constexpr int kMaxToolCalls = 25;   // tool calls per user turn
    // Tool-result round trips per turn. Every round carries at least one
    // counted call, so with this equal to the call budget it never ends a
    // turn before the 25 calls are spent (a model that sends one call per
    // message, or an Agent turn where each approved write is its own round,
    // gets the full budget). It stays as a backstop for the loop itself.
    static constexpr int kMaxToolRounds = kMaxToolCalls;

    // True when the next round trip must be the final, tool-less one.
    // `roundsSoFar` counts round trips including the one about to be sent.
    static bool exhausted(int callsSoFar, int roundsSoFar) {
        return callsSoFar >= kMaxToolCalls || roundsSoFar >= kMaxToolRounds;
    }

    // System note sent with that final request.
    static QString finalAnswerNote(int calls, int rounds) {
        return QStringLiteral(
                   "The tool budget for this turn is used up (%1 tool calls in %2 "
                   "rounds). No tools are available for this reply. Answer the user's "
                   "request now from the tool results above. If something is still "
                   "unknown, say what it is and what you would check next.")
            .arg(calls)
            .arg(rounds);
    }
};

class AgentRepeatGuard {
public:
    // Canonical signature for "byte-identical call": tool name + compact
    // JSON of the args object. QJsonObject serialises with sorted keys,
    // so two args objects with equal content always produce equal bytes.
    static QString signature(const QString &toolName, const QJsonObject &args) {
        return toolName + QLatin1Char('\n') +
               QString::fromUtf8(QJsonDocument(args).toJson(QJsonDocument::Compact));
    }

    // True once this exact signature has already failed 2+ times in a row —
    // the caller must NOT execute the call again.
    bool shouldRefuse(const QString &sig) const {
        return m_consecutiveFailures >= 2 && sig == m_lastFailSig;
    }

    enum class Note { None, NudgeOnce };

    // Record a failing call. Returns NudgeOnce exactly when the identical
    // failure count reaches 2 (once per streak) so the caller can inject
    // a single change-strategy system note.
    Note recordFailure(const QString &sig) {
        if (sig == m_lastFailSig) {
            ++m_consecutiveFailures;
        } else {
            m_lastFailSig = sig;
            m_consecutiveFailures = 1;
            m_nudgeSent = false;
        }
        if (m_consecutiveFailures == 2 && !m_nudgeSent) {
            m_nudgeSent = true;
            return Note::NudgeOnce;
        }
        return Note::None;
    }

    // Any successful call breaks the consecutive-failure streak.
    void recordSuccess() { clearFailureStreak(); }

    // A successful call and its result content. Counts consecutive identical
    // results for this signature (a different result restarts the count).
    void recordSuccessResult(const QString &sig, const QString &resultContent) {
        clearFailureStreak();
        const QByteArray h =
            QCryptographicHash::hash(resultContent.toUtf8(), QCryptographicHash::Sha1);
        SuccessEntry &e = m_successes[sig];
        if (e.count > 0 && e.hash == h) {
            ++e.count;
        } else {
            e.hash = h;
            e.count = 1;
        }
    }

    // A call with this signature already returned the same output
    // kMaxIdenticalResults times and nothing changed since: refuse it.
    static constexpr int kMaxIdenticalResults = 2;
    bool shouldRefuseRepeatedResult(const QString &sig) const {
        const auto it = m_successes.constFind(sig);
        return it != m_successes.constEnd() && it->count >= kMaxIdenticalResults;
    }
    int identicalResultCount(const QString &sig) const {
        const auto it = m_successes.constFind(sig);
        return it == m_successes.constEnd() ? 0 : it->count;
    }

    // Something changed state (a file write, an approved data change, a
    // project command that ran): an identical read or command may now return
    // something new, so forget the results.
    void stateChanged() {
        m_successes.clear();
        m_commandsSinceChange.clear();
    }

    // ── Project commands (run_project_command) ─────────────────────────
    // A command's output is not byte-stable (timings, temp names), so the
    // identical-result rule above cannot see a repeat. Instead each command
    // line remembers how it ended since the last change of state: running it
    // again before anything changed cannot tell the model anything new, so
    // the loop answers from this memory and shows no card. Running a command
    // counts as a change itself (it may have written files), so only an
    // immediate repeat, with nothing but reads in between, is caught.
    enum class CommandRepeat { None, Failed, Passed };
    void recordCommandRun(const QString &sig, bool ok) {
        stateChanged();
        m_commandsSinceChange.insert(sig, ok);
    }
    CommandRepeat commandRepeat(const QString &sig) const {
        const auto it = m_commandsSinceChange.constFind(sig);
        if (it == m_commandsSinceChange.constEnd()) return CommandRepeat::None;
        return *it ? CommandRepeat::Passed : CommandRepeat::Failed;
    }
    // The user chose Don't run: the same command is not asked for again in
    // this turn, whatever changes (only the user can change that answer).
    void recordCommandDeclined(const QString &sig) { m_declinedCommands.insert(sig); }
    bool commandDeclined(const QString &sig) const { return m_declinedCommands.contains(sig); }

    static QString repeatedCommandMessage(bool failed) {
        return failed
            ? QStringLiteral(
                  "This exact command already failed in this turn and nothing has been changed "
                  "since, so it was not run again: it would fail the same way. Read the output "
                  "of the earlier run, change the code (or the command) first, or tell the user "
                  "what is failing.")
            : QStringLiteral(
                  "This exact command already ran successfully in this turn and nothing has been "
                  "changed since, so it was not run again. Its result is in the earlier tool "
                  "result: use it.");
    }
    static QString declinedCommandMessage() {
        return QStringLiteral(
            "The user already declined this exact command in this turn, so it was not offered "
            "again. Continue without it, or ask the user what they would like to run.");
    }

    // A result the model was shown has since been elided from the context
    // to save room: calling the tool again is legitimate, so forget it.
    void forgetResult(const QString &sig) { m_successes.remove(sig); }

    // New user turn / Stop / clear — drop all streak state.
    void reset() {
        clearFailureStreak();
        m_successes.clear();
        m_commandsSinceChange.clear();
        m_declinedCommands.clear();
    }

    int consecutiveFailures() const { return m_consecutiveFailures; }

    // Force-finalize formatter — the assistant text shown when a turn with
    // tool activity ends with empty model output. Prefers the last tool
    // error; falls back to the action log; returns empty only when there
    // is nothing at all to report (caller keeps legacy behaviour then).
    static QString forcedFinalText(const QString &lastToolError,
                                   const QStringList &actions) {
        if (lastToolError.isEmpty() && actions.isEmpty()) return QString();
        QString out = QStringLiteral(
            "The run ended without a final answer from the model.");
        if (!lastToolError.isEmpty()) {
            out += QStringLiteral("\n\nLast tool error: ") + lastToolError;
        }
        if (!actions.isEmpty()) {
            out += QStringLiteral("\n\nActions taken this turn:");
            const int maxShown = 12;
            for (int i = 0; i < actions.size(); ++i) {
                if (i == maxShown) {
                    out += QStringLiteral("\n- … and %1 more")
                               .arg(actions.size() - maxShown);
                    break;
                }
                out += QStringLiteral("\n- ") + actions.at(i);
            }
        }
        return out;
    }

    // Where the loop runs: decides which recovery advice fits. Coding with
    // write tools (Compose / Agent), Coding without (Ask), or Data mode.
    enum class Surface { CodingWrite, CodingReadOnly, Data };

    // `command`: the repeated call is a project command (run_project_command).
    static QString changeStrategyAdvice(Surface s, bool command = false) {
        if (command)
            return QStringLiteral(
                "read the output of the earlier run, change the code or the command before "
                "running it again, or tell the user what fails and stop.");
        switch (s) {
        case Surface::CodingWrite:
            return QStringLiteral(
                "re-read the file (with_line_numbers=false) and rebuild the edit "
                "from the current content, or use write_file with the complete "
                "corrected content, or report the blocker.");
        case Surface::CodingReadOnly:
            return QStringLiteral(
                "read or search with different arguments, or answer with what you "
                "have and say what is missing.");
        case Surface::Data:
            return QStringLiteral(
                "check the table and column names (for example with a LIMIT 5 "
                "query), fix the SQL and send a different query, or answer with "
                "what you have and say what is missing.");
        }
        return QString();
    }

    // One-time system note after the 2nd identical failure.
    static QString repeatedFailureNudge(Surface s, bool command = false) {
        return QStringLiteral(
                   "The previous tool call was sent twice with identical arguments "
                   "and failed both times. Do not send it a third time — change "
                   "strategy: ") + changeStrategyAdvice(s, command);
    }

    // Message of the error result for a refused 3rd identical failing call.
    static QString repeatedFailureMessage(Surface s, bool command = false) {
        return QStringLiteral(
                   "This exact call already failed twice with identical arguments; "
                   "it was not executed again. Change strategy: ") +
               changeStrategyAdvice(s, command) + QStringLiteral(" Do not resend the identical call.");
    }

    // Message of the error result for a refused repeat of a successful call.
    static QString repeatedResultMessage(int times) {
        return QStringLiteral(
                   "This exact call (same tool, same arguments) already returned the "
                   "same output %1 times this turn and nothing has changed since, so it "
                   "was not run again. You already have that output in the tool results "
                   "above: use it. If you have what you need, answer the user.")
            .arg(times);
    }

private:
    void clearFailureStreak() {
        m_lastFailSig.clear();
        m_consecutiveFailures = 0;
        m_nudgeSent = false;
    }
    struct SuccessEntry {
        QByteArray hash;
        int count = 0;
    };
    QHash<QString, SuccessEntry> m_successes;
    QHash<QString, bool> m_commandsSinceChange;  // command signature -> ended ok
    QSet<QString> m_declinedCommands;
    QString m_lastFailSig;
    int     m_consecutiveFailures = 0;
    bool    m_nudgeSent = false;
};

#endif // NOTEPATRA_AGENT_REPEAT_GUARD_H
