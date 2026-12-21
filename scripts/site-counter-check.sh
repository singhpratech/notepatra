#!/usr/bin/env bash
# site-counter-check.sh — the website visit counter can never be on while the
# site says otherwise, and never off while the site says it counts.
#
# The counter (docs/site-counter.js, site-counter/README.md) is switched on by
# one constant, BASE. This check holds both states:
#
#   BASE empty (off, as shipped)
#     - every docs/*.html and docs/<lang>/*.html page includes the script exactly once
#     - the "off" privacy answer (data-site-counter="off") is on the pages
#       that carry it, and no "on" answer exists anywhere
#   BASE set (on)
#     - BASE is exactly the site-stats download prefix, nothing else
#     - every page's Content-Security-Policy connect-src allows it
#     - the "on" answer (pasted from site-counter/README.md) replaced the
#       "off" one on those pages
#   always
#     - the old unscoped "no analytics / no tracking" lines stay gone
#     - the website download total skips the site-stats release
#     - the Site stats workflow can only push site-stats-data, never main,
#       tags or releases, and never downloads a counter file
#     - nothing in the app build picks up site-counter/
#
# Usage: bash scripts/site-counter-check.sh [REPO_ROOT]
# Exits non-zero on the first run with any failure (all failures are listed).

set -uo pipefail

ROOT="${1:-$(cd "$(dirname "$0")/.." && pwd)}"
cd "$ROOT" || exit 2

PREFIX='https://github.com/singhpratech/notepatra/releases/download/site-stats/'
INCLUDE='<script src="/site-counter.js" defer></script>'
# Pages that carry the privacy answer (data-site-counter="off" | "on").
ANSWER_PAGES=(docs/index.html docs/docs.html)
# Unscoped lines that read as "this website has no analytics". They were
# rewritten to name the app; they must not come back.
LEGACY=(
    'No analytics, no telemetry. Network traffic'
    'No telemetry. No tracking. Just a binary.'
    'GPL-3.0, no telemetry, no analytics, no API key'
    'loads zero third-party JS / analytics / CDN'
)

FAIL=0
PASS=0
ok()   { printf '  ✓ %s\n' "$1"; PASS=$((PASS + 1)); }
bad()  { printf '  ✗ %s\n' "$1"; FAIL=$((FAIL + 1)); }

echo "── website visit counter (docs/site-counter.js) ──"

JS=docs/site-counter.js
if [ ! -f "$JS" ]; then
    bad "$JS exists"
    echo "site-counter-check: $FAIL failure(s)"; exit 1
fi

base_lines="$(grep -cE "^[[:space:]]*var BASE = '[^']*';" "$JS")"
if [ "$base_lines" != 1 ]; then
    bad "$JS declares BASE exactly once (found $base_lines)"
    echo "site-counter-check: $FAIL failure(s)"; exit 1
fi
BASE="$(grep -oE "var BASE = '[^']*';" "$JS" | sed -E "s/var BASE = '([^']*)';/\1/")"

pages=(docs/*.html)
for p in docs/*/*.html; do [ -f "$p" ] && pages+=("$p"); done   # translated pages
for p in "${pages[@]}"; do
    n="$(grep -cF "$INCLUDE" "$p")"
    if [ "$n" = 1 ]; then ok "$p includes the counter script once"
    else bad "$p includes the counter script once (found $n): $INCLUDE"; fi
done

if [ -z "$BASE" ]; then
    echo "  state: OFF (BASE is empty: the script makes no request)"
    for p in "${ANSWER_PAGES[@]}"; do
        if grep -qF 'data-site-counter="off"' "$p"; then ok "$p has the off-state privacy answer"
        else bad "$p has the off-state privacy answer (data-site-counter=\"off\")"; fi
    done
    if grep -lF 'data-site-counter="on"' docs/*.html docs/*/*.html >/dev/null 2>&1; then
        bad "no page claims the counter is on while BASE is empty: $(grep -lF 'data-site-counter="on"' docs/*.html docs/*/*.html | tr '\n' ' ')"
    else ok "no page claims the counter is on"; fi
else
    echo "  state: ON (BASE = $BASE)"
    if [ "$BASE" = "$PREFIX" ]; then ok "BASE is the site-stats download prefix"
    else bad "BASE must be exactly $PREFIX"; fi
    for p in "${pages[@]}"; do
        csp="$(grep -oE 'http-equiv="Content-Security-Policy" content="[^"]*"' "$p" | head -1)"
        if [ -z "$csp" ]; then ok "$p has no CSP meta (nothing to allow)"; continue; fi
        connect="$(printf '%s' "$csp" | grep -oE 'connect-src [^;"]*' || true)"
        if [ -z "$connect" ]; then
            bad "$p CSP has no connect-src (default-src would block the counter)"
        elif printf ' %s ' "$connect" | grep -qE " ($(printf '%s' "$PREFIX" | sed 's/[.]/\\./g')|https://github\.com/?) "; then
            ok "$p CSP connect-src allows the counter"
        else
            bad "$p CSP connect-src must allow $PREFIX"
        fi
    done
    for p in "${ANSWER_PAGES[@]}"; do
        if grep -qF 'data-site-counter="on"' "$p"; then ok "$p has the on-state privacy answer"
        else bad "$p has the on-state privacy answer (paste it from site-counter/README.md)"; fi
    done
    if grep -lF 'data-site-counter="off"' docs/*.html docs/*/*.html >/dev/null 2>&1; then
        bad "the off-state answer is gone once BASE is set: $(grep -lF 'data-site-counter="off"' docs/*.html docs/*/*.html | tr '\n' ' ')"
    else ok "no page still says the counter is off"; fi
fi

for phrase in "${LEGACY[@]}"; do
    hits="$(grep -lF -- "$phrase" docs/*.html docs/llms.txt README.md SECURITY.md 2>/dev/null | tr '\n' ' ')"
    if [ -n "$hits" ]; then bad "unscoped privacy line is back in $hits: $phrase"
    else ok "unscoped line absent: $phrase"; fi
done

if grep -qF "if (rel.tag_name === 'site-stats') continue;" docs/index.html; then
    ok "website download total skips the site-stats release"
else bad "docs/index.html download total must skip the site-stats release"; fi

WF=.github/workflows/site-stats.yml
if [ -f "$WF" ]; then
    body="$(grep -vE '^[[:space:]]*#' "$WF")"
    if printf '%s' "$body" | grep -qE -- '--force|push -f|\+refs/|gh release (create|upload|edit|delete)|releases/download|refs/heads/main|refs/tags|git tag|git push origin main'; then
        bad "$WF writes something other than site-stats-data (or downloads a counter file)"
    else ok "$WF never forces, never touches main/tags/releases, never downloads a counter"; fi
    pushes="$(printf '%s' "$body" | grep -cE 'git .*push' || true)"
    push_ok="$(printf '%s' "$body" | grep -cE 'push -q origin HEAD:refs/heads/site-stats-data' || true)"
    if [ "$pushes" = 1 ] && [ "$push_ok" = 1 ]; then ok "$WF has one push, to site-stats-data"
    else bad "$WF must have exactly one push, to HEAD:refs/heads/site-stats-data"; fi
    perms="$(sed -n '/^permissions:/,/^[a-z]/p' "$WF" | grep -E '^[[:space:]]+[a-z-]+:' | sed -E 's/#.*//; s/[[:space:]]+$//')"
    if [ "$(printf '%s\n' "$perms" | grep -c .)" = 1 ] && printf '%s' "$perms" | grep -qE '^[[:space:]]+contents: write$'; then
        ok "$WF token is limited to contents: write"
    else bad "$WF permissions must be exactly contents: write"; fi
    if grep -qE 'uses: [^@]+@[0-9a-f]{40}( |$)' "$WF" && ! grep -E 'uses: ' "$WF" | grep -vqE '@[0-9a-f]{40}( |$)'; then
        ok "$WF pins every action by commit SHA"
    else bad "$WF must pin every action by commit SHA"; fi
else
    bad "$WF exists"
fi

if grep -rqs 'site-counter' CMakeLists.txt build.sh .github/workflows/build.yml .github/workflows/quality.yml .github/workflows/codeql.yml; then
    bad "site-counter/ must stay out of the app build and its CI"
else ok "site-counter/ is not part of the app build or its CI"; fi

echo "site-counter-check: $PASS passed, $FAIL failed"
[ "$FAIL" -eq 0 ]
