// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_ai_prompt_composition — the system prompt the AI panel composes must
// not contradict itself in a tool mode. Regressions this pins:
//   * Coding mode appended "Return ONLY the modified source code. No
//     explanations, no prose ... no fences" after the tool layer, while
//     Compose's own layer asks for a prose summary of the proposals.
//   * With Auto-attach open file off (the default), the prompt said "You have
//     no visibility into the file" while read_file was attached.
//   * The Ask segment's request has no write tools, but the prompt documented
//     write_file / apply_diff.
// Non-tool modes must keep their current text.
//
// Pure functions only (AiSystemPrompt::build + fileAccessLayer, the two pieces
// AIPanel::sendPrompt concatenates); no widgets, no network.

#include <QCoreApplication>
#include <QString>
#include <QStringList>
#include <cstdio>

#include "ai_systemprompt.h"

static int g_pass = 0, g_fail = 0;

static void check(const QString &label, bool ok) {
    if (ok) { ++g_pass; std::printf("  [PASS] %s\n", qPrintable(label)); }
    else    { ++g_fail; std::printf("  [FAIL] %s\n", qPrintable(label)); }
}

using AiSystemPrompt::FileAccess;
using AiSystemPrompt::Intent;

// Sentences that must never appear next to a tool catalogue.
static const QStringList kToolContradictions = {
    QStringLiteral("Return ONLY the modified source code"),
    QStringLiteral("No explanations, no prose"),
    QStringLiteral("Do NOT wrap the output in markdown code fences"),
    QStringLiteral("You have no visibility into the file"),
    QStringLiteral("no executable tools"),
    QStringLiteral("BLIND"),
};

struct Mode {
    const char *name;
    Intent intent;
    bool coding;
    bool composer;
    bool writeTools;
};

// The composition AIPanel::sendPrompt performs for a turn.
static QString compose(const Mode &m, bool tools, bool shareToggle, bool hasFile) {
    QString sp = AiSystemPrompt::build(m.intent, QStringLiteral("Python"), tools, m.composer,
                                       m.writeTools);
    FileAccess fa;
    fa.toolsActive = tools;
    fa.codingMode = m.coding;
    fa.shareToggle = shareToggle;
    fa.hasFile = hasFile;
    fa.shownPath = hasFile ? QStringLiteral("src/app.py") : QString();
    fa.language = QStringLiteral("Python");
    fa.lineCount = hasFile ? 10 : 0;
    fa.byteSize = hasFile ? 200 : 0;
    return sp + AiSystemPrompt::fileAccessLayer(fa);
}

static void testToolModes() {
    std::printf("\n=== tool modes: no contradictory sentences next to the tool catalogue ===\n");
    const Mode modes[] = {
        {"Coding-Ask", Intent::CodingStrict, true, false, false},
        {"Compose", Intent::CodingStrict, true, true, true},
        {"Agent", Intent::CodingStrict, true, false, true},
        {"Data", Intent::DataAnalyst, false, false, false},
    };
    for (const Mode &m : modes) {
        for (int share = 0; share < 2; ++share) {
            for (int file = 0; file < 2; ++file) {
                const QString sp = compose(m, /*tools=*/true, share, file);
                const QString tag = QStringLiteral("%1 (auto-attach %2, file %3)")
                                        .arg(m.name, share ? "on" : "off",
                                             file ? "open" : "none");
                check(tag + ": tool catalogue present (vacuity)",
                      sp.contains(QLatin1String("read_file")));
                for (const QString &bad : kToolContradictions)
                    check(tag + ": no \"" + bad + "\"", !sp.contains(bad));
            }
        }
        // With auto-attach off, say what the model CAN do.
        const QString off = compose(m, true, false, true);
        check(QString(m.name) + ": auto-attach off says it can read workspace files",
              off.contains(QLatin1String("You can read files inside the workspace with read_file")));
    }

    // Compose asks for a prose summary; nothing may forbid prose.
    const QString composeSp = compose(modes[1], true, false, true);
    check("Compose: asks for a prose summary of the proposals",
          composeSp.contains(QLatin1String("in plain prose")));

    // Ask has no write tools: the prompt must not document them.
    const QString ask = compose(modes[0], true, false, true);
    check("Ask: does not document write_file", !ask.contains(QLatin1String("`write_file(")));
    check("Ask: does not document apply_diff hunks", !ask.contains(QLatin1String("`apply_diff(")));
    check("Ask: says there are no write tools",
          ask.contains(QLatin1String("no write tools in this mode")));
    check("Ask: does not tell the model to change files through tools",
          !ask.contains(QLatin1String("Make file changes through the tools")));
    // Agent / Compose keep the write-tool contract.
    const QString agent = compose(modes[2], true, false, true);
    check("Agent: documents write_file", agent.contains(QLatin1String("`write_file(")));
    check("Agent: keeps the apply_diff recovery contract",
          agent.contains(QLatin1String("apply_diff recovery contract")));
    check("Agent: does not say there are no write tools",
          !agent.contains(QLatin1String("no write tools in this mode")));
}

static void testNonToolModesUnchanged() {
    std::printf("\n=== non-tool modes keep their current text ===\n");
    const QString blindChat = QStringLiteral(
        "\n\nFile-access policy: the user has NOT shared their open "
        "editor file with you. You have no visibility into the file's "
        "name, path, or content. "
        "The user is in Chat mode or Data mode; only Coding mode "
        "can access the open file, and only when the "
        "Auto-attach open file toggle is enabled. "
        "If the user asks something like \"can you see this file?\", "
        "\"explain this code\", \"what does this function do\", or any "
        "question that implies you should be reading their editor "
        "buffer, do NOT guess or pretend. Answer plainly: \"I can't "
        "see your open file right now — your privacy toggle is on. "
        "To grant me access, switch the AI panel to Coding mode and "
        "enable the Auto-attach open file toggle (it'll turn green and "
        "read Auto-attaching open file).\" Keep that guidance short "
        "and friendly.");

    const Mode chat{"Chat", Intent::Chat, false, false, true};
    const QString chatSp = compose(chat, /*tools=*/false, false, true);
    check("Chat: anti-tool-call layer kept", chatSp.contains(QLatin1String("no executable tools")));
    check("Chat: friendly mode layer kept", chatSp.contains(QLatin1String("Be friendly and concise.")));
    check("Chat: blind file-access text unchanged (exact)", chatSp.endsWith(blindChat));

    // Coding mode without tools (no workspace / no tool support) keeps the
    // code-only contract and the blind line.
    const Mode coding{"Coding (no tools)", Intent::CodingStrict, true, false, true};
    const QString codingSp = compose(coding, false, false, true);
    check("Coding without tools: return-only-code layer kept",
          codingSp.contains(QLatin1String(
              "Return ONLY the modified source code. No explanations, no prose, no preambles "
              "like 'Here is the code'. Do NOT wrap the output in markdown code fences (```).")));
    check("Coding without tools: blind line kept",
          codingSp.contains(QLatin1String("You have no visibility into the file's name, path, "
                                          "or content. Coding mode IS active")));
    check("Coding without tools: no tool catalogue", !codingSp.contains(QLatin1String("read_file(")));

    const Mode data{"Data (no tools)", Intent::DataAnalyst, false, false, false};
    const QString dataSp = compose(data, false, false, false);
    check("Data without tools: data-analyst layer kept",
          dataSp.contains(QLatin1String("You are a senior data analyst.")));
    check("Data without tools: blind text unchanged (exact)", dataSp.endsWith(blindChat));

    // Auto-attach on with a file open: the "currently-open" pin is unchanged.
    const QString pinned = compose(coding, false, true, true);
    check("Auto-attach on: currently-open pin kept",
          pinned.contains(QStringLiteral(
              "User's currently-open editor tab: src/app.py · Python · 10 lines · 200 bytes")));
}

static void testNoStaleConfirmFlag() {
    std::printf("\n=== data tool layer: no stale confirm:true instruction ===\n");
    const QString sp = AiSystemPrompt::build(Intent::DataAnalyst, QString(), true);
    check("data tool layer present (vacuity)", sp.contains(QLatin1String("query_sql(")));
    check("no 'confirm:true' instruction", !sp.contains(QLatin1String("confirm:true")));
    check("says a data-changing statement is shown for approval",
          sp.contains(QLatin1String("approval card")));
}

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);
    setvbuf(stdout, nullptr, _IONBF, 0);
    testToolModes();
    testNonToolModesUnchanged();
    testNoStaleConfirmFlag();
    std::printf("\n=== Summary: %d passed, %d failed ===\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
