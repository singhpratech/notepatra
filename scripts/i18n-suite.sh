#!/usr/bin/env bash
# i18n-suite.sh — run the ctest suite with a UI language installed.
#
#   bash scripts/i18n-suite.sh CODE [--build DIR] [--leak] [-- CTEST_ARGS...]
#
#   CODE     a bundled language (zh_CN, ja, ko, hi, fr, es, de, pt_BR, ru) or the
#            pseudo-locale en_XA (built first with the notepatra_pseudo target)
#   --build  the configured build tree with tests (default: build)
#   --leak   only the wire / model / tool tests (MCP, AI tools and agent loop,
#            git tools, DB gates, REST, edit plans): they must pass with the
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
# ui_language.cpp or never create an application). Tests that assert English
# UI text are expected to fail under a real language; under --leak they must
# not.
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
LEAK_REGEX='^test_(mcp_|ai_|agent_|git_tools|db_|edit_plan|credscrub|http_file|curl_convert|rest_client|stream_error|openai|ollama|llamacpp|compose_apply)'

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
if leak:
    marks = [l for l in text.splitlines() if "\u27e6" in l or "\u27e7" in l]
    if marks:
        print(f"i18n-suite: LEAK: {len(marks)} output line(s) carry the pseudo-locale markers:")
        for l in marks[:40]:
            print("    " + l[:200])
        bad = 1
    if failed:
        print("i18n-suite: LEAK: wire/model/tool tests failed with a UI language installed")
        bad = 1
sys.exit(bad)
PY
PYRC=$?
if (( LEAK )); then exit $(( RC != 0 || PYRC != 0 )); fi
exit $RC
