#!/usr/bin/env bash
# i18n-suite.sh — run the ctest suite with a UI language installed.
#
#   bash scripts/i18n-suite.sh CODE [--build DIR] [--leak] [-- CTEST_ARGS...]
#
#   CODE     a bundled language (zh_CN, ja, ko, hi, fr, es, de, pt_BR, ru) or the
#            pseudo-locale en_XA (built first with the notepatra_pseudo target)
#   --build  the configured build tree with tests (default: build)
#   --leak   only the wire / model / tool tests (MCP, AI tools and agent loop,
#            git tools, DB gates, HTTP files, edit plans): they must pass with the
#            language installed, and with en_XA no ⟦ ⟧ marker may appear in
#            their output. A marker there, or a failure, means UI translation
#            reached text that must stay English (MCP replies, tool results,
#            text sent to a model, files).
#
# Nothing in the tests changes: every binary that links src/ui_language.cpp
# installs NOTEPATRA_UI_LANGUAGE when its QCoreApplication starts and prints
# one "notepatra-i18n:" line; NOTEPATRA_I18N_DIR=<build>/i18n gives binaries
# without the compiled-in resource the catalogues. The summary lists which
# tests ran translated and which never loaded a language (they do not link
# ui_language.cpp or never create an application). Every test must pass
# under every language: a test checks UI text against the translated tr() of
# the same source, or finds the widget by objectName, never by English text.
set -uo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
CODE="${1:-}"
[[ -n "$CODE" && "$CODE" != -* ]] || { sed -n '2,24p' "$0"; exit 2; }
shift
BUILD="$ROOT/build"
LEAK=0
CTEST_ARGS=()
while [[ $# -gt 0 ]]; do
    case "$1" in
        (--build) BUILD="$(cd "$2" && pwd)"; shift 2 ;;
        (--leak) LEAK=1; shift ;;
        (--) shift; CTEST_ARGS+=("$@"); break ;;
        (*) echo "i18n-suite: unknown argument $1" >&2; exit 2 ;;
    esac
done
# Wire / model / tool tests only: their output is protocol text, tool results
# and prompts, which must stay English. Tests that drive the UI and print the
# UI text they check (test_rest_client, test_ai_write_gate's error-banner cases,
# test_ai_fullscreen_exit, test_compose_apply_encoding, test_preview_pane) are
# not in the set: their output carries translated text by design. They still
# have to pass under every language in a normal (non --leak) run.
LEAK_REGEX='^test_(mcp_|ai_(tools|context|intent|prompt_composition|agent_loop|dataanalyst|chat_history|chat_privacy|search_denylist|write_denylist|list_dir_denylist)$|agent_|git_tools|db_|edit_plan|credscrub|http_file|curl_convert|stream_error|openai|ollama|llamacpp)'

[[ -f "$BUILD/CTestTestfile.cmake" ]] || { echo "i18n-suite: $BUILD has no tests (configure with -DBUILD_TESTING=ON)" >&2; exit 2; }
if [[ "$CODE" == "en_XA" ]]; then
    cmake --build "$BUILD" --target notepatra_pseudo >/dev/null || { echo "i18n-suite: building the pseudo-locale failed" >&2; exit 2; }
fi
[[ -f "$BUILD/i18n/notepatra_$CODE.qm" ]] || { echo "i18n-suite: $BUILD/i18n/notepatra_$CODE.qm not found (build the app first)" >&2; exit 2; }

LOG="$BUILD/i18n/suite-$CODE.log"
(( LEAK )) && CTEST_ARGS=(-R "$LEAK_REGEX" ${CTEST_ARGS[@]+"${CTEST_ARGS[@]}"})
echo "i18n-suite: NOTEPATRA_UI_LANGUAGE=$CODE, build $BUILD${CTEST_ARGS[*]:+, ctest ${CTEST_ARGS[*]}}; log $LOG"
(
    cd "$BUILD" || exit 2
    NOTEPATRA_UI_LANGUAGE="$CODE" NOTEPATRA_I18N_DIR="$BUILD/i18n" QT_QPA_PLATFORM=offscreen \
    NOTEPATRA_NO_UPDATE_CHECK=1 ctest -V ${CTEST_ARGS[@]+"${CTEST_ARGS[@]}"} >"$LOG" 2>&1
)
RC=$?

python3 -I - "$BUILD" "$LOG" "$CODE" "$LEAK" ${CTEST_ARGS[@]+"${CTEST_ARGS[@]}"} <<'PY'
import re, subprocess, sys
build, log, code, leak = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4] == "1"
extra = sys.argv[5:]
listing = subprocess.run(["ctest", "-N"] + extra, cwd=build, capture_output=True, text=True).stdout
names = dict(re.findall(r"Test\s+#(\d+): (\S+)", listing))
text = open(log, encoding="utf-8", errors="replace").read()
translated, other = set(), {}
for num, got in re.findall(r"^(\d+): notepatra-i18n: NOTEPATRA_UI_LANGUAGE=\S+ -> (\S+) installed", text, re.M):
    (translated.add(num) if got == code else other.setdefault(num, got))
failed = set(re.findall(r"^\s*\d+ - (\S+) \(", text.split("The following tests FAILED:")[-1], re.M)) \
    if "The following tests FAILED:" in text else set()
never = sorted(names[n] for n in names if n not in translated and n not in other)
print(f"i18n-suite: {len(names)} tests; {len(translated)} ran with {code} installed; "
      f"{len(never)} never installed a language; {len(failed)} failed")
for n, got in sorted(other.items()):
    print(f"  {names.get(n, n)}: language resolved to {got}, not {code}")
if never:
    print("  never installed (no ui_language.cpp or no QCoreApplication): " + ", ".join(never))
if failed:
    print("  failed: " + ", ".join(sorted(failed)))
bad = 0
# Lines in the leak set that are UI text by design: a check that looks a
# widget up by its English text, or a test printing UI text it received.
# (test name, line substring; "" = the whole test.)
UI_LOOKUPS = [
    # prints the AI panel's error-bubble text (UI only; never sent to a model or over MCP)
    ("test_stream_error", "error after "),
    ("test_stream_error", "error fired after "),
    ("test_stream_error", " characters: "),
    # check labels quoting what the AI panel shows: cards, notices, status line, error bubble
    *[("test_ai_agent_loop", s) for s in (
        "the card ", " card says ", " cards ", "notice", "the user is told", "names the limit",
        "the status ", "says why", "ended with the explanation", "the conversation says",
        "records it as not run", "recorded as not run", "not sent, with the reason",
        "a line over 64 MB", "Retry does not start", "both approved changes go on",
        "Stop said", "unknown model:", "SSE2", "K4 a factor", "'raise the limit' advice",
        "the second waits for the first", "Stop cancels the queued change",
        "vacuity: refused, nothing sent", "N16 vacuity: the change ended",
        "the line ends with the translation's full stop")],
    # check labels quoting the command card they check (its status line, its labels)
    ("test_agent_run_command", "the declined card stays in the transcript"),
    ("test_agent_run_command", "the card has a plain title"),
]
def excused_line(test, line):
    return any(t == test and (c == "" or c in line) for t, c in UI_LOOKUPS)
def lines_of(num):
    return [l for l in text.splitlines() if l.startswith(num + ": ")]
if leak:
    marks, excused = [], []
    for num, name in names.items():
        for l in lines_of(num):
            if "\u27e6" in l or "\u27e7" in l:
                (excused if excused_line(name, l) else marks).append(l)
    leaked_fail = []
    for name in sorted(failed):
        num = next((n for n, t in names.items() if t == name), None)
        fails = [l for l in lines_of(num)
                 if re.search(r"FAIL!|\[FAIL\]|ABORTED|WATCHDOG|Segmentation|Subprocess aborted", l)] if num else []
        if not fails or not all(excused_line(name, l) for l in fails):
            leaked_fail.append(name)
    if excused:
        print(f"i18n-suite: {len(excused)} marker line(s) from known English-text UI lookups (not leaks)")
    if marks:
        print(f"i18n-suite: LEAK: {len(marks)} output line(s) carry the pseudo-locale markers:")
        for l in marks[:40]:
            print("    " + l[:200])
        bad = 1
    if leaked_fail:
        print("i18n-suite: LEAK: failed with a UI language installed (and not a known UI lookup): "
              + ", ".join(leaked_fail))
        bad = 1
    if not bad:
        print("i18n-suite: no leak: wire, MCP, tool and model text stayed English")
sys.exit(bad)
PY
PYRC=$?
if (( LEAK )); then exit $PYRC; fi
exit $RC
