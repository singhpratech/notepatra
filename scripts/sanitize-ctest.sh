#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Runs a NOTEPATRA_SANITIZE build's tests; fails on sanitizer reports or crashes.
set -u
build=${1:?usage: sanitize-ctest.sh <build-dir>}
cd "$build" || exit 2
grep -q '^NOTEPATRA_SANITIZE:STRING=.' CMakeCache.txt || { echo "sanitize-ctest: not a -DNOTEPATRA_SANITIZE build"; exit 2; }

# Registered tests whose binary was built here.
mapfile -t built < <(ctest --show-only=json-v1 | python3 -c '
import json, os, sys
root = os.path.realpath(".") + os.sep
for t in json.load(sys.stdin).get("tests", []):
    cmd = t.get("command") or []
    if any(os.path.realpath(a).startswith(root) and os.path.isfile(a) and os.access(a, os.X_OK) for a in cmd):
        print(t["name"])
')
named='test_git_tool|test_edit_journal|test_ai_agent_loop|test_mcp_bridge|test_large_doc|test_office_diff|test_monkey'
rest=() mine=()
for t in "${built[@]}"; do
    if [[ $t =~ ^($named)$ ]]; then mine+=("$t"); else rest+=("$t"); fi
done
[ ${#built[@]} -gt 0 ] || { echo "sanitize-ctest: no built tests found"; exit 2; }
join_re() { local IFS='|'; echo "^($*)\$"; }

fail=0
for n in ${named//|/ }; do
    [[ " ${mine[*]} " == *" $n "* ]] || { echo "::error::$n was not built"; fail=1; }
done
jobs=${SANITIZE_CTEST_JOBS:-2}
echo "sanitize-ctest: ${#rest[@]} tests at -j$jobs, then ${#mine[@]} named ones one at a time"
rc_rest=0 rc_named=0
: > ctest-rest.log
: > ctest-named.log
if [ ${#rest[@]} -gt 0 ]; then
    ctest --output-on-failure -j"$jobs" -R "$(join_re "${rest[@]}")" > ctest-rest.log 2>&1
    rc_rest=$?
fi
if [ ${#mine[@]} -gt 0 ]; then
    # test_git_tool's layout sweep (every language x theme x size) is two thirds of its
    # time; the plain builds run all of it, here one translation and the longest text do.
    NP_GATE_LANGS=${NP_GATE_LANGS:-hi pseudo} \
    ctest --output-on-failure -j1 -R "$(join_re "${mine[@]}")" > ctest-named.log 2>&1
    rc_named=$?
fi
cat ctest-rest.log ctest-named.log

markers='ERROR: AddressSanitizer|SUMMARY: AddressSanitizer|runtime error:|SUMMARY: UndefinedBehaviorSanitizer|panicked at|MONKEY (CRASH|WEDGED|WATCHDOG)|\*\*\*Exception|Subprocess aborted|Child aborted'
if grep -Eq "$markers" ctest-rest.log ctest-named.log; then
    echo "::error::sanitizer report or crash under ASan/UBSan (first lines below; full logs in the artifact)"
    grep -En "$markers" ctest-rest.log ctest-named.log | head -40
    fail=1
fi
if [ "$rc_named" -ne 0 ]; then
    echo "::error::a named crash-hunt test failed under ASan/UBSan"
    grep -E '^[[:space:]]*[0-9]+ - test_' ctest-named.log || true
    fail=1
fi
if [ "$rc_rest" -ne 0 ]; then
    echo "::warning::tests failed under ASan/UBSan with no sanitizer report or crash (timing ceilings run slow here):"
    grep -E '^[[:space:]]*[0-9]+ - test_' ctest-rest.log || true
fi
[ "$fail" -eq 0 ] && echo "sanitize-ctest: no sanitizer report, no crash, named tests green"
exit "$fail"
