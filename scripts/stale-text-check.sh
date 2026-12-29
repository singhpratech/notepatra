#!/usr/bin/env bash
# stale-text-check.sh — wired stale-text audit for every release.
#
# Why this exists:
#   v0.1.59 shipped with the App About dialog still claiming "100+ file
#   types · 48 language lexers · Local AI via Ollama/llama.cpp/
#   OpenAI-compatible" — frozen since v0.1.31. The version number itself
#   auto-flows from CMakeLists.txt via NOTEPATRA_VERSION, but feature
#   counts (lexers, file extensions, AI backends) are hardcoded text in
#   many surfaces and do NOT auto-update. Every release has a chance to
#   leak stale numbers into the App About body, README intro, website
#   stat cards, or the GitHub repo description that shows in search
#   snippets.
#
#   This script is the wired check: canonical counts live at the top,
#   every surface is grep-asserted to contain them, and a mismatch
#   FAILS the release. Update the constants below + every surface they
#   reference in the same commit.
#
# Usage:
#   bash scripts/stale-text-check.sh
#   VERSION=0.1.60 bash scripts/stale-text-check.sh
#
# Exits non-zero if anything is stale.

set -euo pipefail

cd "$(dirname "$0")/.."

# ── CANONICAL VALUES — bump these when reality changes ─────────────────
# When a new lexer / file extension / backend is added, update the
# constant here AND every surface that mentions it. The script will
# fail loudly if any surface drifts from these values.
LEXER_COUNT=82
FILE_EXT_COUNT=238
BACKEND_COUNT=6
MCP_TOOL_COUNT=136
# UI languages: English (the source language) + one per translations/notepatra_*.ts
# (v0.1.139: zh_CN, ja, ko, hi, fr, es, de, pt_BR, ru). Derived below; no docs
# surface quotes it yet, so a new docs mention gets an assert_contains next to
# the derive-gate.
UI_LANGUAGE_COUNT=10
# On-Screen Keyboard layouts: one per id in resources/keyboards/index.txt
# (v0.1.140: 21, ru-translit added). Derived below; docs.html and llms.txt state it.
VKB_LAYOUT_COUNT=21
BACKEND_LIST="Ollama / llama.cpp / OpenRouter / Ollama Cloud / OpenAI / Azure OpenAI"
# BARE_BIN_MB removed v0.1.86 — verify-download-sizes.sh now downloads the
# actual artifact and asserts byte count + stripped-vs-not, which is strictly
# more rigorous than a string-compare against a manually-edited constant.

cmake_version="$(grep -oE 'project\(Notepatra VERSION [0-9]+\.[0-9]+\.[0-9]+' CMakeLists.txt | grep -oE '[0-9]+\.[0-9]+\.[0-9]+')"
VERSION="${VERSION:-$cmake_version}"

FAIL=0
PASS=0

assert_contains() {
    local label="$1" file="$2" pattern="$3"
    if grep -qF -- "$pattern" "$file" 2>/dev/null; then
        printf "  ✓ %s\n" "$label"
        PASS=$((PASS + 1))
    else
        printf "  ✗ %s\n      file: %s\n      expected to contain: %s\n" \
               "$label" "$file" "$pattern"
        FAIL=$((FAIL + 1))
    fi
}

assert_contains_regex() {
    local label="$1" file="$2" pattern="$3"
    if grep -qE -- "$pattern" "$file" 2>/dev/null; then
        printf "  ✓ %s\n" "$label"
        PASS=$((PASS + 1))
    else
        printf "  ✗ %s\n      file: %s\n      expected to match regex: %s\n" \
               "$label" "$file" "$pattern"
        FAIL=$((FAIL + 1))
    fi
}

echo "=== Stale-text audit (v$VERSION) ==="
echo "  canonical: $LEXER_COUNT lexers · $FILE_EXT_COUNT file extensions · $BACKEND_COUNT backends"
echo

echo "── App About dialog body (src/mainwindow.cpp) ──"
# The About box fills both counts in at build time from scripts/about-counts.cmake,
# which derives them from src/lexerutils.cpp; it must agree with the derive-gates below.
assert_contains "About body: file extension count is derived" \
    src/mainwindow.cpp "QString::number(NOTEPATRA_FILE_EXT_COUNT)"
assert_contains "About body: lexer count is derived" \
    src/mainwindow.cpp "QString::number(NOTEPATRA_LEXER_COUNT)"
if command -v cmake >/dev/null 2>&1; then
    about_counts="$(cmake -DNP_ROOT="$PWD" -P scripts/about-counts.cmake 2>&1)"
    if [[ "$about_counts" == "lexers=$LEXER_COUNT extensions=$FILE_EXT_COUNT" ]]; then
        printf "  ✓ about-counts.cmake gives %s\n" "$about_counts"
        PASS=$((PASS + 1))
    else
        printf "  ✗ about-counts.cmake gives '%s', expected lexers=%s extensions=%s\n" \
               "$about_counts" "$LEXER_COUNT" "$FILE_EXT_COUNT"
        FAIL=$((FAIL + 1))
    fi
else
    printf "  ✗ cmake not found: cannot check scripts/about-counts.cmake\n"
    FAIL=$((FAIL + 1))
fi
assert_contains "About body: backend count" \
    src/mainwindow.cpp "$BACKEND_COUNT AI backends"
assert_contains "About body: full backend list" \
    src/mainwindow.cpp "$BACKEND_LIST"

echo
echo "── lexer count derived from source (src/lexerutils.cpp) ──"
# Derive the real distinct-lexer count straight from the code so the canonical
# LEXER_COUNT (and therefore every docs surface above) can never silently drift
# from what the binary actually registers. Each lexer maps to one return-case.
derived_lexer_count=$(grep -cE 'return new Qsci|return new Lexer|new Lexer[A-Z]' src/lexerutils.cpp 2>/dev/null)
if [[ "$derived_lexer_count" == "$LEXER_COUNT" ]]; then
    printf "  ✓ src/lexerutils.cpp registers %s lexers (matches LEXER_COUNT)\n" "$derived_lexer_count"
    PASS=$((PASS + 1))
else
    printf "  ✗ src/lexerutils.cpp registers %s lexers but LEXER_COUNT=%s\n      bump LEXER_COUNT and every docs surface to match the code\n" \
           "$derived_lexer_count" "$LEXER_COUNT"
    FAIL=$((FAIL + 1))
fi

echo
echo "── file-extension count derived from source (src/lexerutils.cpp extMap) ──"
# Mirror of the lexer derive-gate above for file extensions. Count the DISTINCT
# keys in the detectLanguageFromPath extMap so FILE_EXT_COUNT (and every docs
# surface that quotes it) can never silently drift from what the binary maps.
# The block is delimited from `extMap = {` to its first closing `    };` so the
# count excludes the separate nameMap below it (counting the whole file would
# over-count by the nameMap pairs). Pairs may repeat a key (e.g. several exts
# pointing at one lexer); `sort -u` collapses to distinct keys.
derived_ext_count=$(awk '/static const QHash<QString, QString> extMap = \{/{f=1} f{print} f&&/^    \};/{exit}' \
        src/lexerutils.cpp 2>/dev/null \
    | grep -oE '\{ *"[^"]+" *,' | grep -oE '"[^"]+"' | sort -u | wc -l)
if [[ "$derived_ext_count" == "$FILE_EXT_COUNT" ]]; then
    printf "  ✓ src/lexerutils.cpp extMap has %s distinct extensions (matches FILE_EXT_COUNT)\n" "$derived_ext_count"
    PASS=$((PASS + 1))
else
    printf "  ✗ src/lexerutils.cpp extMap has %s distinct extensions but FILE_EXT_COUNT=%s\n      bump FILE_EXT_COUNT and every docs surface to match the code\n" \
           "$derived_ext_count" "$FILE_EXT_COUNT"
    FAIL=$((FAIL + 1))
fi

echo
echo "── UI language count derived from translations/ ──"
# notepatra_en.ts holds English plural forms only; English is the "+ 1".
derived_ui_language_count=$(( $(find translations -maxdepth 1 -name 'notepatra_*.ts' ! -name 'notepatra_en.ts' 2>/dev/null | wc -l) + 1 ))
if [[ "$derived_ui_language_count" == "$UI_LANGUAGE_COUNT" ]]; then
    printf "  ✓ translations/ has English + %s catalogues = %s UI languages (matches UI_LANGUAGE_COUNT)\n" \
           "$((derived_ui_language_count - 1))" "$derived_ui_language_count"
    PASS=$((PASS + 1))
else
    printf "  ✗ translations/ gives %s UI languages but UI_LANGUAGE_COUNT=%s\n      bump UI_LANGUAGE_COUNT and every docs surface to match\n" \
           "$derived_ui_language_count" "$UI_LANGUAGE_COUNT"
    FAIL=$((FAIL + 1))
fi

echo
echo "── On-Screen Keyboard layout count derived from resources/keyboards/index.txt ──"
derived_vkb_layout_count=$(grep -cvE '^[[:space:]]*(#|$)' resources/keyboards/index.txt 2>/dev/null || true)
if [[ "$derived_vkb_layout_count" == "$VKB_LAYOUT_COUNT" ]]; then
    printf "  ✓ resources/keyboards/index.txt lists %s layouts (matches VKB_LAYOUT_COUNT)\n" "$derived_vkb_layout_count"
    PASS=$((PASS + 1))
else
    printf "  ✗ resources/keyboards/index.txt lists %s layouts but VKB_LAYOUT_COUNT=%s\n      bump VKB_LAYOUT_COUNT and every docs surface to match\n" \
           "${derived_vkb_layout_count:-0}" "$VKB_LAYOUT_COUNT"
    FAIL=$((FAIL + 1))
fi
assert_contains "docs.html shortcuts: $VKB_LAYOUT_COUNT keyboard layouts" \
    docs/docs.html "On-Screen Keyboard (Tools menu, or the keyboard button in the status bar and in dialogs): $VKB_LAYOUT_COUNT layouts"
assert_contains "llms.txt: $VKB_LAYOUT_COUNT keyboard layouts" \
    docs/llms.txt "$VKB_LAYOUT_COUNT layouts"

echo
echo "── README.md ──"
assert_contains "README intro: file extension count (bold)" \
    README.md "**$FILE_EXT_COUNT file extensions**"
assert_contains "README intro: lexer count (bold)" \
    README.md "**$LEXER_COUNT language lexers**"
assert_contains "README intro: backend count" \
    README.md "**$BACKEND_COUNT entries**"
assert_contains "README: latest version row in releases table" \
    README.md "v$VERSION"
assert_contains "README showcase: $UI_LANGUAGE_COUNT interface languages" \
    README.md "The interface in $UI_LANGUAGE_COUNT languages"
assert_contains "README showcase: $VKB_LAYOUT_COUNT keyboard layouts" \
    README.md "$VKB_LAYOUT_COUNT layouts"

# The "What's new in vX" box at the top of README.md must always describe the
# CURRENT release (the version in CMakeLists.txt). bump_version.sh deliberately
# does not rewrite it: the bullets have to be replaced from the new release
# notes by hand, and this check fails until they are. It also fails when the
# box is missing, and when its release-notes link points at another version.
whats_new_versions=$(grep -oE "^## What's new in v0\.1\.[0-9]+" README.md | grep -oE "0\.1\.[0-9]+" | sort -u || true)
whats_new_notes=$(grep -A40 -E "^## What's new in v" README.md | grep -oE "release_notes/v0\.1\.[0-9]+\.md" | grep -oE "0\.1\.[0-9]+" | sort -u || true)
if [[ "$whats_new_versions" == "$VERSION" && "$whats_new_notes" == "$VERSION" ]]; then
    printf "  ✓ README \"What's new in v%s\" box names the current release and links its notes\n" "$VERSION"
    PASS=$((PASS + 1))
else
    printf "  ✗ README \"What's new\" box is stale or missing: heading names '%s', notes link names '%s', CMakeLists.txt VERSION is %s\n" \
           "$(echo $whats_new_versions)" "$(echo $whats_new_notes)" "$VERSION"
    echo "      Rewrite the box at the top of README.md from release_notes/v$VERSION.md"
    echo "      (heading \"## What's new in v$VERSION\", 3-6 bullets, link to release_notes/v$VERSION.md)."
    FAIL=$((FAIL + 1))
fi

echo
echo "── docs/index.html ──"
assert_contains_regex "index.html: stat card $FILE_EXT_COUNT file types" \
    docs/index.html ">$FILE_EXT_COUNT</span></div><div class=\"stat-label\">File Types"
assert_contains_regex "index.html: stat card $LEXER_COUNT lexers" \
    docs/index.html ">$LEXER_COUNT</span></div><div class=\"stat-label\">Language Lexers"
assert_contains "index.html: meta description has lexer count" \
    docs/index.html "$LEXER_COUNT language lexers"
assert_contains "index.html: meta description has file type count" \
    docs/index.html "$FILE_EXT_COUNT file types"
assert_contains "index.html: latest version-card mentions $VERSION" \
    docs/index.html "v$VERSION"

echo
echo "── docs/docs.html ──"
assert_contains "docs.html: ships N language lexers line" \
    docs/docs.html "$LEXER_COUNT language lexers"
assert_contains "docs.html: $FILE_EXT_COUNT file extensions" \
    docs/docs.html "covering $FILE_EXT_COUNT file extensions"
assert_contains "docs.html: latest release line says v$VERSION" \
    docs/docs.html "Latest release is v$VERSION"

echo
echo "── docs/llms.txt (AI-crawler summary) ──"
assert_contains "llms.txt: lexer count" \
    docs/llms.txt "$LEXER_COUNT language lexers"
assert_contains "llms.txt: file extension count" \
    docs/llms.txt "$FILE_EXT_COUNT file extensions"

echo
echo "── MCP tool count derived from source (notepatra-mcp/src/tools.rs) ──"
# Derive the real MCP tool count straight from the sidecar's dispatch table in
# tools.rs (`call()`): each tool is exactly one quoted match arm of the form
#   "tool_name" => handler(...),
# so the canonical MCP_TOOL_COUNT (and every docs surface below) can never
# silently drift from what the server actually serves. The catch-all
# `other =>` arm is unquoted and therefore excluded by the pattern.
if [[ -f notepatra-mcp/src/tools.rs ]]; then
    derived_mcp_tool_count=$(grep -cE '^[[:space:]]+"[a-z_]+" => ' notepatra-mcp/src/tools.rs 2>/dev/null)
    if [[ "$derived_mcp_tool_count" == "$MCP_TOOL_COUNT" ]]; then
        printf "  ✓ notepatra-mcp/src/tools.rs dispatches %s tools (matches MCP_TOOL_COUNT)\n" "$derived_mcp_tool_count"
        PASS=$((PASS + 1))
    else
        printf "  ✗ notepatra-mcp/src/tools.rs dispatches %s tools but MCP_TOOL_COUNT=%s\n      bump MCP_TOOL_COUNT and every docs surface to match the code\n" \
               "$derived_mcp_tool_count" "$MCP_TOOL_COUNT"
        FAIL=$((FAIL + 1))
    fi

    echo
    echo "── MCP tool count quoted on docs surfaces ──"
    # Every surface that states a number of MCP tools must state the derived
    # one. All surfaces standardize on the literal phrase "N tools".
    assert_contains "mcp.html: $MCP_TOOL_COUNT tools" \
        docs/mcp.html "$MCP_TOOL_COUNT tools"
    assert_contains "docs.html MCP section: $MCP_TOOL_COUNT tools" \
        docs/docs.html "$MCP_TOOL_COUNT tools"
    assert_contains "llms.txt MCP section: $MCP_TOOL_COUNT tools" \
        docs/llms.txt "$MCP_TOOL_COUNT tools"
    assert_contains "README MCP section: $MCP_TOOL_COUNT tools" \
        README.md "$MCP_TOOL_COUNT tools"
    assert_contains "index.html MCP card: $MCP_TOOL_COUNT tools" \
        docs/index.html "$MCP_TOOL_COUNT tools"

    echo
    echo "── NEGATIVE: no stale MCP tool / tier counts, no false MCP privacy claims ──"
    # v0.1.133: the positive checks above only prove that "119 tools" appears
    # SOMEWHERE on a page. The same pages still said "the 49 tools", "49-tool
    # MCP server" (og:image alt on four pages), "the eleven write tools", tier
    # rows of Read (47) / Act (21), and "nothing leaves your machine" after
    # read tools started querying saved database servers. This gate fails on any
    # count phrase near MCP that is not the derived total or a derived tier size,
    # on a tier-labelled count that does not match its tier, and on the retired
    # privacy phrases. Tier sizes come from READ_TOOLS / ACT_TOOLS / WRITE_TOOLS
    # in tools.rs. Release-history rows (lines linking releases/tag/v0.1.X) and
    # HTML comments are history and are skipped.
    #   MCP_STALE_SURFACES overrides the scanned files (used to prove this fires).
    mcp_neg_out=$(MCP_TOOL_COUNT="$MCP_TOOL_COUNT" python3 - ${MCP_STALE_SURFACES:-} <<'PY'
import os, re, sys
src = open("notepatra-mcp/src/tools.rs").read()
tiers = {}
for t in ("READ", "ACT", "WRITE"):
    m = re.search(r"pub const %s_TOOLS: &\[&str\] = &\[(.*?)\];" % t, src, re.S)
    tiers[t.lower()] = len(re.findall(r'"[a-z_]+"', re.sub(r"//[^\n]*", "", m.group(1)))) if m else -1
total = int(os.environ["MCP_TOOL_COUNT"])
print("TIERS read=%d act=%d write=%d" % (tiers["read"], tiers["act"], tiers["write"]))
if sum(tiers.values()) != total:
    print("BAD tools.rs tier arrays sum to %d, MCP_TOOL_COUNT=%d" % (sum(tiers.values()), total))
allowed = {total, *tiers.values()}
files = sys.argv[1:] or (
    ["README.md", "notepatra-mcp/README.md", "notepatra-mcp/Cargo.toml"]
    + sorted("guide/" + f for f in (os.listdir("guide") if os.path.isdir("guide") else []) if f.endswith(".md"))
    + [
     "notepatra-mcp/mcpb/manifest.json", "docs/llms.txt", "scripts/make-og-card.py"]
    + sorted("docs/" + f for f in os.listdir("docs") if f.endswith(".html"))
    + sorted("docs/%s/%s" % (d, f) for d in os.listdir("docs") if os.path.isdir("docs/" + d)
             for f in os.listdir("docs/" + d) if f.endswith(".html")))
count_re = re.compile(r"\b(\d+)(?:-tool\b| (?:MCP )?tools\b)", re.I)
tier_res = [
    re.compile(r"\b(Read|Act|Write)(?:\*\*|</strong>)? \((\d+)\b"),          # Read (46)  **Read** (46)
    re.compile(r"\b(Read|Act|Write)\b[^()\n]{0,30}\((\d+) tools\b"),          # Read (46 tools
    re.compile(r"\b(read|act|write) \((\d+):"),                               # read (46: ...
    re.compile(r"\b(Read|Act|Write) (\d+)\b(?= /| \||\))"),                   # Read 46 / Act 22
    re.compile(r"\b(\d+) (read|act|write)(?: tools)?\b(?![-\w])", re.I),      # 46 read, the 51 write tools
]
retired = ["nothing leaves your machine", "eleven write", "local-only"]
bad = []
for f in files:
    if not os.path.isfile(f):
        continue
    text = re.sub(r"<!--.*?-->", lambda m: "\n" * m.group(0).count("\n"), open(f).read(), flags=re.S)
    mcp_surface = "mcp" in f.lower()
    low_text = text.lower()
    off = 0
    for n, line in enumerate(text.split("\n"), 1):
        start, off = off, off + len(line) + 1
        if re.search(r"releases/tag/v0\.1\.", line):
            continue
        # "near MCP": an MCP-only surface, or "mcp" within ~3 KB before the
        # line (a tier table row sits under its MCP heading) or on the line.
        near_mcp = mcp_surface or "mcp" in low_text[max(0, start - 3000):off]
        if not near_mcp:
            continue
        for m in count_re.finditer(line):
            if int(m.group(1)) not in allowed:
                bad.append("%s:%d: '%s' (MCP total is %d)" % (f, n, m.group(0), total))
        for r in tier_res:
            for m in r.finditer(line):
                a, b = m.group(1), m.group(2)
                label, num = (b, a) if a.isdigit() else (a, b)
                want = tiers[label.lower()]
                if int(num) != want:
                    bad.append("%s:%d: '%s' (%s tier is %d)" % (f, n, m.group(0), label.lower(), want))
        low = line.lower()
        for p in retired:
            if p in low:
                bad.append("%s:%d: retired MCP claim '%s'" % (f, n, p))
for b in bad:
    print("BAD " + b)
PY
    )
    echo "$mcp_neg_out" | sed -n 's/^TIERS /  ⓘ tools.rs tiers: /p'
    mcp_neg_bad=$(echo "$mcp_neg_out" | sed -n 's/^BAD //p')
    if [[ -z "$mcp_neg_out" ]]; then
        echo "  ✗ the negative MCP gate produced no output (python3 missing or crashed) — a checker that cannot run must fail"
        FAIL=$((FAIL + 1))
    elif [[ -z "$mcp_neg_bad" ]]; then
        echo "  ✓ no stale MCP tool/tier count and no retired MCP privacy phrase on any surface"
        PASS=$((PASS + 1))
    else
        echo "  ✗ stale MCP count or retired claim (fix the text; counts come from notepatra-mcp/src/tools.rs):"
        echo "$mcp_neg_bad" | sed 's/^/      /' | head -20
        echo "      MCP privacy wording that is true: local by default; the server opens no network"
        echo "      connections of its own; tools that use a saved database connection talk to that"
        echo "      database; REST and git network tools run only after approval."
        FAIL=$((FAIL + 1))
    fi
else
    echo "  ⓘ notepatra-mcp/src/tools.rs not present on this branch — skipping MCP tool-count gate"
fi

echo ""
echo "── MCP distribution wiring (Windows sidecar zip + .mcpb bundle) ──"
if [[ -f notepatra-mcp/mcpb/manifest.json ]]; then
    mcpb_v=$(python3 -c "import json;print(json.load(open('notepatra-mcp/mcpb/manifest.json'))['version'])" 2>/dev/null || echo INVALID)
    cargo_v=$(grep -m1 -oE '^version = "[0-9]+\.[0-9]+\.[0-9]+"' notepatra-mcp/Cargo.toml | grep -oE '[0-9]+\.[0-9]+\.[0-9]+')
    # Must equal the project $VERSION too: CI's .mcpb step runs with
    #   --expect-version "${TAG#v}", which hard-aborts the WHOLE release job
    #   AFTER the tag is public if the sidecar/manifest lag the tag. Comparing
    #   only manifest==Cargo lets both lag together and stay green. Tying both
    #   to $VERSION (derived from CMakeLists) makes release-check.sh catch the
    #   skew BEFORE tagging.
    if [[ "$mcpb_v" != "INVALID" && "$mcpb_v" == "$cargo_v" && "$mcpb_v" == "$VERSION" ]]; then
        printf "  ✓ mcpb/manifest.json + Cargo.toml version %s matches project VERSION\n" "$mcpb_v"
        PASS=$((PASS + 1))
    else
        printf "  ✗ version skew: manifest '%s' / Cargo.toml '%s' / project VERSION '%s' must all match (or invalid JSON)\n" "$mcpb_v" "$cargo_v" "$VERSION"
        FAIL=$((FAIL + 1))
    fi
    assert_contains "build.yml packages notepatra-mcp-windows-x64.zip" .github/workflows/build.yml "notepatra-mcp-windows-x64.zip"
    assert_contains "build.yml builds + attaches notepatra-mcp.mcpb" .github/workflows/build.yml "notepatra-mcp.mcpb"
    assert_contains "mcp.html mentions the Windows sidecar zip" docs/mcp.html "notepatra-mcp-windows-x64.zip"
    assert_contains "mcp.html mentions the .mcpb bundle" docs/mcp.html "notepatra-mcp.mcpb"
    assert_contains "README mentions the .mcpb bundle" README.md ".mcpb"
else
    echo "  ⓘ notepatra-mcp/mcpb/manifest.json not present on this branch — skipping"
fi

echo
echo "── stale version-ref sweep (user-facing phrases must point at v$VERSION) ──"
# This section catches the v0.1.82 → v0.1.83 drift: when a release bumps the
# version, every user-facing phrase listed below must contain the NEW version.
# A stale reference (e.g. hero badge stuck on the previous release) fails the
# release.
#
# Out of scope: CHANGELOG entries, release_notes/* archives, past version-card
# descriptions on the website. Those legitimately reference older versions.
#
# Template syntax: __V__ is a placeholder substituted twice — once with the
# current version's literal (dot-escaped for grep -E), once with the
# any-version regex `0\.1\.[0-9]+`. Match counts are compared per phrase.
v_lit_dot_escaped="${VERSION//./\\.}"

check_phrase() {
    local label="$1" file="$2" template="$3"
    local current_re="${template//__V__/$v_lit_dot_escaped}"
    local any_re="${template//__V__/0\\.1\\.[0-9]+}"
    if [[ ! -f "$file" ]]; then
        printf "  ⚠ %s — file missing: %s\n" "$label" "$file"
        return 0
    fi
    local all_count current_count
    # `|| true` inside each group keeps a no-match grep (exit 1) from tripping
    # `set -o pipefail` + `set -e` and aborting the whole script. Without it a
    # STALE version ref (current_re finds nothing → grep exits 1) crashed the
    # run instead of reaching the ✗ report branch below — so this sweep never
    # actually reported drift; it only ever passed because release-check bumps
    # the version first. The miss is the same class as the v0.1.107 honesty gap.
    all_count=$( { grep -oE "$any_re" "$file" 2>/dev/null || true; } | wc -l)
    current_count=$( { grep -oE "$current_re" "$file" 2>/dev/null || true; } | wc -l)
    if (( all_count == 0 )); then
        printf "  ⚠ %s — phrase template not found in %s\n      template: %s\n" \
               "$label" "$file" "$template"
        return 0
    fi
    if (( current_count == all_count )); then
        printf "  ✓ %s (%d/%d at v%s)\n" "$label" "$current_count" "$all_count" "$VERSION"
        PASS=$((PASS + 1))
    else
        local stales
        stales=$(grep -oE "$any_re" "$file" 2>/dev/null | grep -vE "^${current_re}$" | sort -u | head -5 | tr '\n' ' ')
        printf "  ✗ %s — %d stale ref(s) in %s\n      stale: %s\n      expected all to match: %s (with v%s)\n" \
               "$label" "$((all_count - current_count))" "$file" "$stales" "$template" "$VERSION"
        FAIL=$((FAIL + 1))
    fi
}

# IMPORTANT: patterns must be anchored to the live user-facing position
# (HTML attribute / element / specific colon-terminated phrase), NOT to
# generic prose snippets like "as of v…" or "v… · Now Available" that
# legitimately appear inside <code>...</code> quotes in past release-card
# descriptions or CHANGELOG entries. The anchors below avoid those.

# docs/index.html — hero, FAQ JSON-LD, download CTAs, page-body prose
check_phrase "index.html JSON-LD softwareVersion" \
    docs/index.html '"softwareVersion": "__V__"'
check_phrase "index.html sticky-CTA aria-label" \
    docs/index.html 'aria-label="Download Notepatra v__V__"'
check_phrase "index.html sticky-CTA visible text" \
    docs/index.html 'Download v__V__ ↓'
# v0.1.118 — user directive: the hero badge keeps this EXACT tagline
# (MCP stays prominent), only the version bumps, for the foreseeable
# future. Pin the full string so a sweep can't quietly reword it.
check_phrase "index.html hero-badge div (full MCP tagline pinned)" \
    docs/index.html 'hero-badge">v__V__ · Now Available · MCP server for AI assistants · Linux · Windows · macOS'
check_phrase "index.html download section label" \
    docs/index.html 'section-label">Download v__V__</'
check_phrase "index.html 'Get Notepatra v…' download button" \
    docs/index.html 'Get Notepatra v__V__ →'
check_phrase "index.html 'Get Notepatra Local AI v…' download button" \
    docs/index.html 'Get Notepatra Local AI v__V__ →'
check_phrase "index.html 'Latest v… download sizes:' (FAQ + body, colon-anchored)" \
    docs/index.html 'Latest v__V__ download sizes:'
check_phrase "index.html JSON-LD 'as of v…:' (FAQ)" \
    docs/index.html '82 language lexers as of v__V__:'
check_phrase "index.html body lead 'As of v…: 238 file types · 82'" \
    docs/index.html 'As of v__V__: 238 file types · 82'
check_phrase "index.html lexer paragraph 'as of v… —'" \
    docs/index.html 'language lexers</strong> as of v__V__ —'

# docs/docs.html — tag header + latest-release statement
check_phrase "docs.html tag header" \
    docs/docs.html 'class="tag">v__V__ docs<'
check_phrase "docs.html 'Latest release is v…'" \
    docs/docs.html 'Latest release is v__V__'

# README.md
check_phrase "README 'v… downloads:'" \
    README.md 'v__V__ downloads:'
check_phrase "README 'Latest v… download sizes:' (colon-anchored)" \
    README.md 'Latest v__V__ download sizes:'
check_phrase "README 'Latest release: v…'" \
    README.md 'Latest release: v__V__'

echo
echo "── repo metadata ──"
if [[ -f release_notes/v$VERSION.md ]]; then
    printf "  ✓ release_notes/v%s.md exists\n" "$VERSION"
    PASS=$((PASS + 1))
else
    printf "  ✗ release_notes/v%s.md missing\n" "$VERSION"
    FAIL=$((FAIL + 1))
fi

if head -30 CHANGELOG.md | grep -qE "^## \[$VERSION\]"; then
    printf "  ✓ CHANGELOG.md top entry is [%s]\n" "$VERSION"
    PASS=$((PASS + 1))
else
    printf "  ✗ CHANGELOG.md top entry is NOT [%s]\n" "$VERSION"
    FAIL=$((FAIL + 1))
fi

echo
echo "── GitHub repo description (gh) ──"
# The About text shows in GitHub search and is what indexers quote. It drifted
# for 20 releases (13 MB, 49 MCP tools) because only three counts were
# checked. During development the counts run ahead of the published text, so
# mismatches warn with the exact phrases; on the tagged release commit (or
# with NP_DESC_STRICT=1, the post-publish check) they fail.
if command -v gh >/dev/null 2>&1 && gh auth status >/dev/null 2>&1; then
    desc="$(gh repo view singhpratech/notepatra --json description --jq .description 2>/dev/null || true)"
    np_ver="$(grep -oE '^project\(Notepatra VERSION [0-9.]+' CMakeLists.txt | grep -oE '[0-9.]+$')"
    desc_strict=0
    [[ "${NP_DESC_STRICT:-0}" == "1" ]] && desc_strict=1
    git tag --points-at HEAD 2>/dev/null | grep -qx "v$np_ver" && desc_strict=1
    if [[ -z "$desc" ]]; then
        echo "  ⚠ skipping — could not fetch repo description"
    else
        desc_miss=0
        desc_want() {   # $1 label, $2 exact phrase
            if echo "$desc" | grep -qF "$2"; then
                printf "  ✓ repo description mentions %s\n" "$2"
                PASS=$((PASS + 1))
            elif [[ $desc_strict -eq 1 ]]; then
                printf "  ✗ repo description has a stale %s\n      expected to contain: %s\n" "$1" "$2"
                FAIL=$((FAIL + 1)); desc_miss=1
            else
                printf "  ⚠ at release the description must contain: %s\n" "$2"
                desc_miss=1
            fi
        }
        desc_want "file-extension count" "$FILE_EXT_COUNT file extensions"
        desc_want "lexer count" "$LEXER_COUNT language lexers"
        desc_want "backend count" "$BACKEND_COUNT AI backends"
        desc_want "MCP tool count" "${MCP_TOOL_COUNT}-tool MCP server"
        desc_want "interface-language count" "interface in $UI_LANGUAGE_COUNT languages"
        if [[ $desc_miss -eq 1 ]]; then
            echo "      current: $desc"
            echo "      fix: gh repo edit singhpratech/notepatra --description '<text with the phrases above>'"
        fi
    fi
else
    echo "  ⚠ skipping — gh CLI not authenticated (run 'gh auth login')"
fi

echo
echo "── Windows Full MSI (published from v0.1.137) named on every download surface ──"
# The release job publishes notepatra-full-<v>.msi (NP_PUBLISH_FULL_MSI "1").
# A surface that drops it, or a size check that forgets it, is the stale-text
# class this script exists for. The size itself is checked after publishing by
# scripts/verify-download-sizes.sh.
assert_contains "build.yml publishes the Full MSI by default" .github/workflows/build.yml 'NP_PUBLISH_FULL_MSI: "1"'
assert_contains "README names the Full MSI" README.md 'notepatra-full-<version>.msi'
assert_contains "docs.html download table lists the Full MSI" docs/docs.html 'notepatra-full-&lt;version&gt;.msi'
assert_contains "index.html names the Full MSI" docs/index.html 'notepatra-full-&lt;version&gt;.msi'
assert_contains "enterprise.html names the Full MSI" docs/enterprise.html 'notepatra-full-&lt;version&gt;.msi'
assert_contains "llms.txt mentions the Full MSI" docs/llms.txt 'Full from v0.1.137'
assert_contains "verify-download-sizes.sh checks the Full MSI size" scripts/verify-download-sizes.sh 'notepatra-full-[0-9]*.msi|Windows Full MSI'
assert_contains "README updater text: same kind of package as the install" README.md 'same kind of package your copy was installed with'

echo
echo "── installer-filename pinning (README + guide/INSTALL.md admin/fleet install commands) ──"
# Bug class caught in v0.1.86 follow-up: README:281-297 had install commands
# like `notepatra-0.1.78.msi` that didn't get bumped during the version sweep
# because they're inside table cells / code spans, not in the patterns the
# np-sweep-versions skill mentally scans. Anyone copy-pasting the silent-
# install command got a 404.
#
# Scope: only check LIVE install commands. Skip historical release-table rows
# (lines containing `releases/tag/v0.1.X` are release-row narrative, not
# install commands meant for the current user). Skip lines inside the
# CHANGELOG-style release history that document old versions.
# README.md plus guide/*.md: the fleet-install commands live in guide/INSTALL.md.
stale_installers=$(cat README.md guide/*.md 2>/dev/null | grep -vE 'releases/tag/v0\.1\.' \
    | grep -hoiE 'notepatra(-local-ai)?[-_][^"`]*?0\.1\.[0-9]+(_amd64|_arm64|-1\.x86_64|-1\.aarch64|-x86_64|-aarch64)?\.(msi|deb|rpm|AppImage|tar\.gz|zip|dmg|exe)' \
    | grep -oE "0\.1\.[0-9]+" \
    | sort -u \
    | grep -v "^$VERSION$" || true)
if [[ -z "$stale_installers" ]]; then
    printf "  ✓ every versioned installer filename in README + guide/ install commands matches $VERSION\n"
    PASS=$((PASS + 1))
else
    echo "  ✗ stale installer filename versions found in README.md / guide/*.md install commands:"
    for v in $stale_installers; do
        echo "      $v — bump to $VERSION"
        grep -HnE "notepatra(-local-ai)?[-_][^\"\`]*?$v" README.md guide/*.md 2>/dev/null | grep -vE 'releases/tag/v0\.1\.' | head -2 | sed 's/^/        /'
    done
    FAIL=$((FAIL + 1))
fi

echo
echo "── stale-backend mention sweep (current-tense docs must NOT list removed UI dropdown entries) ──"
# History: in v0.1.54, src/aipanel.cpp:644 removed LM Studio / Jan / Custom from
# the AI panel backend dropdown. Subsequent releases also did NOT add vLLM /
# KoboldCpp / llamafile / text-generation-webui as first-class dropdown entries.
# Current-tense docs that name those programs as Notepatra backends are stale
# and have to be fixed BEFORE release. Historical CHANGELOG / release-table
# rows in README.md are NOT a concern — those describe what past releases
# shipped and stay as-is.
#
# Files scanned: docs/index.html, docs/docs.html, docs/enterprise.html, and
# README.md sections OUTSIDE the historical release-table block (line 580–650
# is the historical changelog area; we skip it).
# Narrow regex — only the third-party server-program names that were removed
# from the AI panel dropdown. We do NOT regex on "Anthropic.*direct" /
# "Claude.*direct" because those produce false positives on legitimate
# nearby uses ("OpenAI direct" is correct; "no direct Anthropic" is the
# fix wording itself). The Anthropic-direct bug class is rare enough to
# leave to the pre-launch agent audit.
stale_backend_pat='LM Studio|vLLM|KoboldCpp|llamafile|text-generation-webui'
# 'Jan' word-boundary version is too noisy ('Jan-Mar' SQL example etc.).
# Run a SEPARATE check that requires Jan in a backend-list context (preceded
# or followed by another backend program name).
jan_context_pat='(Ollama|llama\.cpp|LM Studio|vLLM|KoboldCpp)[^<>]{0,80}\bJan\b|\bJan\b[^<>]{0,80}(Ollama|llama\.cpp|LM Studio|vLLM|KoboldCpp)'

# README historical-changelog block (release-history table rows). Skip every
# release-table row (any line linking releases/tag/v0.1.X) — those describe
# past releases factually and stay as-is. Pattern-based (not a hardcoded line
# range) so adding a new release row can't silently un-skip an older one — the
# v0.1.35 row drifted past a hardcoded 650 bound when the v0.1.102 row landed.
# README.md and its deep dives in guide/*.md (each line prefixed file:line:).
readme_filtered=$(grep -HnvE 'releases/tag/v0\.1\.' README.md guide/*.md 2>/dev/null || true)

stale_hits=$(
    grep -nE "$stale_backend_pat" docs/index.html docs/docs.html docs/enterprise.html 2>/dev/null || true
    grep -nE "$jan_context_pat" docs/index.html docs/docs.html docs/enterprise.html 2>/dev/null || true
    echo "$readme_filtered" | grep -E "$stale_backend_pat" || true
    echo "$readme_filtered" | grep -E "$jan_context_pat" || true
)
stale_hits=$(echo "$stale_hits" | grep -v '^$' || true)

if [ -z "$stale_hits" ]; then
    echo "  ✓ no stale third-party-backend names listed as Notepatra backends in current-tense docs"
    PASS=$((PASS + 1))
else
    echo "  ✗ stale third-party-backend names listed as Notepatra backends:"
    echo "$stale_hits" | sed 's/^/      /'
    echo "    Notepatra ships 6 dropdown entries (Ollama, llama.cpp, OpenRouter,"
    echo "    Ollama Cloud, OpenAI, Azure OpenAI). LM Studio / Jan / vLLM /"
    echo "    KoboldCpp / llamafile / text-generation-webui are user-configured"
    echo "    passthroughs via the llama.cpp entry's custom URL, NOT first-class"
    echo "    backends. Anthropic / Claude are reached only via OpenRouter; no"
    echo "    direct entry. Strip these references from current-tense docs."
    FAIL=$((FAIL + 1))
fi

echo
echo "── point-in-time qualifier sweep on legal-defensibility privacy claims ──"
# Per docs/enterprise.html legal-hardening pass: every "no telemetry / no
# data collection / no network calls" claim that's published on the
# public website needs an "as of this release" / "current release" /
# point-in-time qualifier near it, or it creates FTC §5 / CCPA / GDPR
# strict-liability exposure if a future release ever ships any of that.
# Acceptable: "current release does not include telemetry".
# Risky: "Notepatra will never have telemetry."
# This gate runs only against docs/enterprise.html (the legal-defensibility
# page); other pages are marketing copy and can speak more freely.
risky_perpetual_claims=$(
    grep -nE 'Notepatra will never|will never (have|add|include) telemetry|never collects' docs/enterprise.html 2>/dev/null || true
)
if [ -z "$risky_perpetual_claims" ]; then
    echo "  ✓ enterprise.html — no perpetual privacy claims (all qualified with 'current release')"
    PASS=$((PASS + 1))
else
    echo "  ✗ enterprise.html contains perpetual (un-qualified) privacy claims:"
    echo "$risky_perpetual_claims" | sed 's/^/      /'
    echo "    Replace with a point-in-time form: 'The current release does not"
    echo "    include X' instead of 'Notepatra will never include X'."
    FAIL=$((FAIL + 1))
fi

echo
echo "── content-honesty sweep: DuckDB-bundled + macOS inline-charts (v0.1.107) ──"
# Why this exists (the v0.1.107 miss): v0.1.107 changed shipped reality. The
# Full download now BUNDLES the DuckDB v1.1.3 engine on every platform (it
# used to be build-from-source only), and macOS Full is DuckDB-ONLY (Homebrew
# qt@5 dropped QtWebEngine; there is no Apple-Silicon Qt5 WebEngine), so inline
# Vega-Lite charts are a Linux/Windows-only feature. The docs + in-app strings
# were only half-updated and SHIPPED self-contradictory (docs.html said both
# "bundles DuckDB on every platform" and "not bundled in the prebuilt binaries"
# on the same page). stale-text-check only gated counts/versions, so nothing
# caught it — exactly the failure feedback_factual_audit_must_be_a_gate.md
# warned about since v0.1.80. This block FAILS the release if either false-claim
# class reappears in current-tense docs or in user-visible in-app strings.
#
# Matching strategy — LITERAL forbidden phrases (grep -F), NOT a regex that
# tries to span "DuckDB … not bundled" across HTML tags (that silently misses
# <td>/<code>-separated cells, which is why an earlier draft of this gate let
# docs.html:1463/1553 through). Each phrase below only ever appeared in the
# now-false framing. The generic "not bundled with Notepatra" (about third-
# party AI servers) is deliberately excluded — we require the "prebuilt"
# qualifier so legitimate uses don't false-positive.
honesty_fail=0
# guide/*.md holds the README's deep dives (moved out of README.md); same rules.
HONESTY_DOCS="docs/index.html docs/docs.html docs/enterprise.html README.md $(ls guide/*.md 2>/dev/null | tr '\n' ' ')"

# (1) DuckDB-is-build-from-source / not-bundled — FALSE since v0.1.107.
duckdb_stale_phrases=(
    "optional build-from-source engine"
    "not bundled in the prebuilt"
    "not bundled in prebuilt"
    "Not in prebuilt downloads"
    "not included in prebuilt"
    "which enables DuckDB"
    "which turns DuckDB on"
    "Bundling it into the prebuilt"
)
# (2) macOS inline-charts overclaim — inline Vega is Linux/Windows-only.
# Each requires "Vega-Lite charts" + every/all-platform: the native fenced
# ```chart (QtCharts) renderer IS on every platform but is never called
# "Vega-Lite", so these stay specific to the false WebEngine claim.
macos_overclaim_phrases=(
    "inline Vega-Lite charts on every platform"
    "inline Vega-Lite charts on all platforms"
    "Vega-Lite charts on every platform"
    "Vega-Lite charts on all platforms"
)
for f in $HONESTY_DOCS; do
    # Exclude frozen release-history rows (any line linking releases/tag/v0.1.X).
    filtered=$(grep -nvE 'releases/tag/v0\.1\.' "$f" 2>/dev/null || true)
    for phrase in "${duckdb_stale_phrases[@]}" "${macos_overclaim_phrases[@]}"; do
        hit=$(printf '%s\n' "$filtered" | grep -F -- "$phrase" || true)
        if [ -n "$hit" ]; then
            echo "  ✗ $f: stale claim — \"$phrase\""
            printf '%s\n' "$hit" | sed "s|^|      $f:|"
            honesty_fail=1
        fi
    done
done

# (3) In-app (src/) strings that regressed in v0.1.107 — the sweep's first
# gate draft skipped src/ entirely, so these could regress freely. Scan all
# tracked C++ under src/ (recursive — vega_chart_renderer.cpp lives in
# src/charts/). Each phrase is one we just removed for being false.
src_files=$(git ls-files -- src/ 2>/dev/null | grep -E '\.(cpp|h)$' || true)
src_stale_phrases=(
    "install Charts Pack to enable"
    "Auto-installs on first use"
    "DuckDB is not bundled in this build"
    "NOTEPATRA_WITH_DUCKDB"
)
for phrase in "${src_stale_phrases[@]}"; do
    hit=$(printf '%s\n' "$src_files" | xargs -r grep -nF -- "$phrase" 2>/dev/null || true)
    if [ -n "$hit" ]; then
        echo "  ✗ src/: stale/false in-app string — \"$phrase\""
        printf '%s\n' "$hit" | sed 's|^|      |'
        honesty_fail=1
    fi
done

# Emoji-codepoint icon — the 📊 bar-chart glyph as a UI icon violates the
# no-emoji rule (tofu on Linux without a colour-emoji font; use
# QStyle::standardIcon). Exclude comment lines (leading // or *) so the
# rule-documenting comment in aipanel.cpp doesn't false-positive — we only
# care about the glyph inside a live string literal / label.
emoji_hit=$(printf '%s\n' "$src_files" | xargs -r grep -nF -- "📊" 2>/dev/null \
    | grep -vE '^[^:]+:[0-9]+:[[:space:]]*(//|\*)' || true)
if [ -n "$emoji_hit" ]; then
    echo "  ✗ src/: 📊 emoji used as a UI icon (tofu on Linux; use QStyle::standardIcon)"
    printf '%s\n' "$emoji_hit" | sed 's|^|      |'
    honesty_fail=1
fi

if [ "$honesty_fail" -eq 0 ]; then
    echo "  ✓ no stale DuckDB-not-bundled / macOS-inline-charts claims in docs or in-app strings"
    PASS=$((PASS + 1))
else
    echo "    Ground truth (v0.1.107): the Full download BUNDLES DuckDB v1.1.3 on"
    echo "    EVERY platform; macOS Full is DuckDB-ONLY (no Apple-Silicon Qt5"
    echo "    WebEngine), so inline Vega-Lite charts are Linux/Windows-only. The"
    echo "    native fenced \`\`\`chart (QtCharts) renderer works on every platform."
    FAIL=$((FAIL + 1))
fi

# (4) Positive canary — the detailed docs page MUST always carry the macOS
# caveat. Per the v0.1.107 decision: don't surface it prominently on the main
# marketing site, but docs.html must keep users aware. If a future rewrite of
# the Lite-vs-Full section drops the caveat, fail loudly.
echo
echo "── macOS-DuckDB-only caveat present in detailed docs ──"
assert_contains "docs.html carries the macOS-Full-is-DuckDB-only caveat" \
    docs/docs.html "macOS Full is DuckDB-only"

echo
echo "── test-suite count (Regression Suites stat) ──"
# v0.1.97 — the "N Regression Suites" stat (docs/index.html) + the README
# test-suite count drifted twice (25→22→actual 47) because nothing gated them.
# Source of truth is the CTest-registered count (NOT `ls test_*.cpp` — some
# tests are conditionally registered, so the file glob over-counts). That needs
# a configured build tree. The advertised figure is the Lite build's (README:
# "run in CI on the Lite build (Full adds the DuckDB and Noter-export
# suites)"), so only a Lite tree counts: build-lite/ or a build/ whose cache
# has WebEngine, DuckDB and Full off. A Full or WebEngine build/ registers 3
# more suites (180 vs 177 at v0.1.143) and used to fail this gate falsely.
# See feedback_release_factual_audit.md.
suite_dir=""
for d in build-lite build; do
    [ -f "$d/CMakeCache.txt" ] || continue
    if grep -qE '^NOTEPATRA_(WITH_WEBENGINE|FULL):BOOL=ON|^NOTEPATRA_USE_DUCKDB:[A-Z]*=ON' "$d/CMakeCache.txt"; then
        continue
    fi
    suite_dir="$d"
    break
done
if command -v ctest >/dev/null 2>&1 && [ -n "$suite_dir" ]; then
    suite_count="$(ctest --test-dir "$suite_dir" -N 2>/dev/null | grep -cE '^[[:space:]]*Test[[:space:]]+#')"
    if [ "${suite_count:-0}" -gt 0 ]; then
        echo "  ⓘ ctest reports $suite_count registered test suites in the Lite tree $suite_dir/"
        assert_contains "index.html: Regression Suites stat = $suite_count" \
            docs/index.html "<span>$suite_count</span></div><div class=\"stat-label\">Regression Suites"
        assert_contains "README: test-suite count = $suite_count" \
            README.md "**$suite_count test suites**"
    else
        echo "  ⓘ ctest -N returned no tests in $suite_dir/ (not configured?) — skipping suite-count gate"
    fi
else
    echo "  ⓘ no Lite build tree (build-lite/, or a build/ with WebEngine and DuckDB off) or no ctest — skipping suite-count gate"
fi

echo "── no stale \"new in vX\" freshness badges (X must be the current version) ──"
# The MCP page badged itself "MCP · new in v0.1.118" two releases after 0.1.118,
# and every other gate checked the CURRENT version's presence, not whether a
# "new in" claim had gone STALE. "new in vX" is a freshness signal that decays;
# "since vX" / "introduced in vX" / "added in vX" are historical and stay true.
# So: any "new in v0.1.<N>" where N != the current version is stale by
# construction. (This is about the literal phrase "new in"; "since v0.1.118"
# etc. are fine and expected.) Case-insensitive, and "improved in vX" too: the
# home page kept an "IMPROVED IN v0.1.131" pill and mcp.html a "New in v0.1.133"
# nav link for releases after they were current.
stale_new_in=$(grep -rhoiE "(new|improved) in v0\.1\.[0-9]+" docs/*.html docs/*/*.html 2>/dev/null \
    | grep -oE "0\.1\.[0-9]+" | sort -u | grep -v "^$VERSION$" || true)
if [[ -z "$stale_new_in" ]]; then
    printf "  ✓ no \"new in vX\" badge names a stale version\n"
    PASS=$((PASS + 1))
else
    echo "  ✗ stale \"new in v0.1.X\" freshness badge(s) in docs/*.html: $stale_new_in"
    echo "      current version is $VERSION — reword older introductions as"
    echo "      \"since v0.1.X\" / \"introduced in v0.1.X\", which do not decay"
    grep -rniE "(new|improved) in v0\.1\.[0-9]+" docs/*.html docs/*/*.html | grep -v "$VERSION" | sed 's/^/      /' | head -8
    FAIL=$((FAIL + 1))
fi

echo "── hero New-in line and NEW pills name the current version (all languages) ──"
# v0.1.141: the hero lost its "New in" line in a layout pass and the release's
# headline features showed only far down the page. The line and the feature
# card pill are translated, so the English "new in" check above cannot see
# them; these two classes carry the version in every language.
stale_hero=$(grep -hoE 'class="(hero-new|new-pill)"[^>]*>(<span>)?[^<]*v0\.1\.[0-9]+' docs/index.html docs/*/index.html 2>/dev/null \
    | grep -oE '0\.1\.[0-9]+' | sort -u | grep -v "^$VERSION$" || true)
hero_pages=$(grep -lE 'class="hero-new"' docs/index.html docs/*/index.html 2>/dev/null | wc -l)
home_pages=$(ls docs/index.html docs/*/index.html 2>/dev/null | wc -l)
if [[ -z "$stale_hero" && "$hero_pages" -eq "$home_pages" ]]; then
    printf "  ✓ hero New-in line on all %s home pages names v%s\n" "$home_pages" "$VERSION"
    PASS=$((PASS + 1))
else
    echo "  ✗ hero New-in line / NEW pill out of date (names:${stale_hero:- ok}; on $hero_pages of $home_pages home pages)"
    echo "      update <p class=\"hero-new\"> and <span class=\"new-pill\"> on docs/index.html and docs/*/index.html"
    FAIL=$((FAIL + 1))
fi

echo "── present-tense \"this IS the current version\" claims name the current version ──"
# docs/mcp.html sat at v0.1.123 for three releases — through TWO releases that
# were entirely about MCP — saying "the current release is v0.1.123" and
# "Everything on this page describes v0.1.123". Every gate passed, because the
# "new in vX" check above only matches the literal phrase "new in", and the
# count gates only assert the tool NUMBER, which had not changed.
#
# The distinction that matters: "since v0.1.118" is history and stays true
# forever; "the current release is v0.1.118" is a claim about NOW and rots the
# moment you tag. Only the second kind belongs here.
#
# Each pattern captures the version it names. Any that is not $VERSION is stale.
stale_current=""
while IFS= read -r hit; do
    [[ -z "$hit" ]] && continue
    found=$(grep -oE "0\.1\.[0-9]+" <<<"$hit" | tail -1)
    [[ "$found" == "$VERSION" ]] || stale_current+="$hit"$'\n'
done < <(grep -rhnoE \
    "(the current release is v?0\.1\.[0-9]+\
|this page describes v?0\.1\.[0-9]+\
|described on this page ship in v?0\.1\.[0-9]+\
|TOOLS · v?0\.1\.[0-9]+\
|class=\"tag\">[^<]*v?0\.1\.[0-9]+)" docs/*.html docs/*/*.html 2>/dev/null || true)
if [[ -z "$stale_current" ]]; then
    printf "  ✓ no present-tense \"current version\" claim names a stale version\n"
    PASS=$((PASS + 1))
else
    echo "  ✗ present-tense version claim(s) in docs/*.html are stale (current is $VERSION):"
    printf "%s" "$stale_current" | sed 's/^/      /' | head -8
    echo "      Either bump them, or reword to a historical form (\"since v0.1.X\")"
    echo "      if the sentence is about when something was introduced."
    FAIL=$((FAIL + 1))
fi

echo "── release-card window: latest + ONE slim strip + the 100-releases milestone ──"
# The user has corrected this FOUR times (v0.1.74, v0.1.96, v0.1.124, v0.1.128).
# The site must show EXACTLY three cards and nothing older:
#   • latest release      <div class="version-card latest">  full detail
#   • previous release    <div class="version-card">         slim strip
#   • 100-releases        <div class="version-card">         permanent
# plus exactly one "See every release on GitHub" version-card-link footer.
#
# The gap gate below does NOT catch this — it only looks for holes WITHIN
# whatever window is displayed, so a growing pile of slim cards passes it
# happily. That is how eight of them accumulated unnoticed before v0.1.124,
# and how three did again in v0.1.128. Shrinking the window is always safe.
latest_cards=$(grep -c '<div class="version-card latest"' docs/index.html || true)
plain_cards=$(grep -c '<div class="version-card"' docs/index.html || true)
card_links=$(grep -c 'class="version-card-link"' docs/index.html || true)
milestone=$(grep -c '100 releases' docs/index.html || true)

card_ok=1
[[ "$latest_cards" == "1" ]] || card_ok=0
[[ "$plain_cards"  == "2" ]] || card_ok=0
[[ "$card_links"   == "1" ]] || card_ok=0
[[ "$milestone"    -ge "1" ]] || card_ok=0

if [[ "$card_ok" == "1" ]]; then
    printf "  ✓ exactly 3 release cards (1 latest + 1 slim + milestone) and 1 footer link\n"
    PASS=$((PASS + 1))
else
    printf "  ✗ release-card window is wrong\n"
    printf "      latest cards      : %s (want 1)\n" "$latest_cards"
    printf "      plain cards       : %s (want 2 — previous release + 100-releases milestone)\n" "$plain_cards"
    printf "      version-card-link : %s (want 1)\n" "$card_links"
    printf "      milestone present : %s (want >=1)\n" "$milestone"
    printf "      Delete every version card except the latest, the one immediately\n"
    printf "      before it, and the 100-releases milestone. GitHub is the only\n"
    printf "      path to the rest of the history.\n"
    FAIL=$((FAIL + 1))
fi

echo "── no HOLES in the version-card history on the site ──"
# v0.1.119 shipped and the website never got a card: the list ran 115, 116,
# 117, 118, then jumped straight to 120. A reader could not tell 119 had
# happened at all. Nothing caught it, because every other gate checks the
# CURRENT version — none checked the history for GAPS.
#
# The site deliberately shows a ROLLING WINDOW of recent releases, so this
# does not demand a card for every release ever. It asserts only that, between
# the oldest and newest card actually displayed, no release is skipped.
if command -v gh >/dev/null 2>&1 && gh auth status >/dev/null 2>&1; then
    cards=$(grep -oE 'releases/tag/v0\.1\.[0-9]+"' docs/index.html \
        | grep -oE '0\.1\.[0-9]+' | sort -u -t. -k3 -n || true)
    if [[ -z "$cards" ]]; then
        echo "  ⓘ no version cards found in index.html — skipping gap gate"
    else
        oldest=$(echo "$cards" | head -1 | cut -d. -f3)
        newest=$(echo "$cards" | tail -1 | cut -d. -f3)
        published=$(gh release list -R singhpratech/notepatra --limit 40 2>/dev/null \
            | grep -oE 'v0\.1\.[0-9]+' | grep -oE '[0-9]+$' | sort -un || true)
        holes=""
        for n in $published; do
            (( n >= oldest && n <= newest )) || continue
            echo "$cards" | grep -qx "0.1.$n" || holes="$holes v0.1.$n"
        done
        if [[ -z "$holes" ]]; then
            printf "  ✓ version-card history has no gaps (v0.1.%s → v0.1.%s)\n" "$oldest" "$newest"
            PASS=$((PASS + 1))
        else
            echo "  ✗ published release(s) MISSING a version card inside the displayed range:$holes"
            echo "      file: docs/index.html  (range shown: v0.1.$oldest → v0.1.$newest)"
            echo "      a shipped release the website skips is invisible to users"
            FAIL=$((FAIL + 1))
        fi
    fi
else
    echo "  ⓘ gh unavailable/unauthenticated — skipping version-card gap gate"
fi

echo "── hero stat strip agrees with the bare-binary claim ──"
# v0.1.129: the strip says ~<span>12</span> MB, so a "12.6 MB" sed missed it
# and the site showed ~12 MB next to a 13.4 MB claim for two hours.
stat_mb=$(grep -oE 'stat-number">~<span>[0-9]+</span> MB' docs/index.html | grep -oE '[0-9]+' | head -1)
claim_mb=$(grep -oE '\(?[0-9]+\.[0-9]+ MB on Linux x64' docs/index.html | grep -oE '^\(?[0-9]+' | tr -d '(' | head -1)
if [[ -n "$stat_mb" && -n "$claim_mb" && "$stat_mb" == "$claim_mb" ]]; then
    echo "  ✓ hero stat (~$stat_mb MB) matches the Linux x64 bare claim (${claim_mb}.x MB)"
    PASS=$((PASS + 1))
else
    echo "  ✗ hero stat strip says ~${stat_mb:-?} MB but the bare-binary claim is ${claim_mb:-?}.x MB on Linux x64"
    echo "      file: docs/index.html  — the strip is markup-split (~<span>N</span> MB); fix it by hand"
    FAIL=$((FAIL + 1))
fi

echo
echo "── feature cards are the same order of magnitude ──"
# The grid stretches every row to its tallest card; one 2,300-char card
# leaves its neighbours half-empty (v0.1.129 Password Generator card).
longest=$(python3 - <<'PY'
import re
s=open('docs/index.html').read(); g=s[s.index('class="features-grid"'):]
cards=re.findall(r'<div class="feature-card"[^>]*>(.*?)\n            </div>', g, re.S)
print(max(len(re.sub(r'<[^>]+>','',c)) for c in cards))
PY
)
if [[ "$longest" -le 1200 ]]; then
    echo "  ✓ longest feature card is $longest chars (cap 1200)"
    PASS=$((PASS + 1))
else
    echo "  ✗ a feature card is $longest chars (cap 1200) — trim it; detail belongs in the release card / docs.html"
    FAIL=$((FAIL + 1))
fi

echo
echo "── sitemap.xml lists only real, indexable pages ──"
# Every <loc> must be a file that exists in docs/ (the published site), and
# 404.html must never be listed. Offline and deterministic on purpose: no git
# dates, so uncommitted page edits cannot make it flap.
sitemap_bad=""
sitemap_n=0
while IFS= read -r loc; do
    [[ -z "$loc" ]] && continue
    sitemap_n=$((sitemap_n + 1))
    rel="${loc#https://notepatra.org/}"
    [[ -z "$rel" || "$rel" == */ ]] && rel="${rel}index.html"
    if [[ "$loc" != https://notepatra.org/* ]]; then
        sitemap_bad="$sitemap_bad $loc(off-site)"
    elif [[ "$(basename "$rel")" == "404.html" ]]; then
        sitemap_bad="$sitemap_bad $loc(404 page)"
    elif [[ ! -f "docs/$rel" ]]; then
        sitemap_bad="$sitemap_bad $loc(no docs/$rel)"
    fi
done < <(grep -oE '<loc>[^<]*</loc>' docs/sitemap.xml | sed -E 's#</?loc>##g' || true)
if [[ "$sitemap_n" -gt 0 && -z "$sitemap_bad" ]]; then
    echo "  ✓ sitemap.xml: all $sitemap_n <loc> entries exist in docs/, 404.html not listed"
    PASS=$((PASS + 1))
else
    echo "  ✗ sitemap.xml has bad <loc> entries:${sitemap_bad:- (none found at all)}"
    echo "      file: docs/sitemap.xml"
    FAIL=$((FAIL + 1))
fi

echo
echo "── security.txt copies are identical ──"
# /.well-known/security.txt is canonical (RFC 9116); /security.txt is a
# convenience copy and must not drift from it (fields or Expires).
if cmp -s docs/.well-known/security.txt docs/security.txt; then
    echo "  ✓ docs/security.txt is byte-identical to docs/.well-known/security.txt"
    PASS=$((PASS + 1))
else
    echo "  ✗ docs/security.txt differs from the canonical docs/.well-known/security.txt"
    echo "      fix: cp docs/.well-known/security.txt docs/security.txt"
    FAIL=$((FAIL + 1))
fi

echo
echo "── install scripts exist exactly once (docs/) ──"
# A stale root-level install.sh (last synced v0.1.82) kept the v0.1.111
# lite/full prefix bug for months after docs/install.sh was fixed, and raised
# a false "tampered" alarm for anyone who ran it from a checkout. The served
# scripts are docs/{install,uninstall}.{sh,ps1}; any other copy, by name or by
# its header line, is drift waiting to happen.
dup_install=$(
    {
        git ls-files --cached --others --exclude-standard 2>/dev/null \
            | grep -E '(^|/)(un)?install\.(sh|ps1)$' || true
        git grep --untracked -l -E '^# Notepatra (Un)?[Ii]nstaller( —| for Windows)' 2>/dev/null || true
    } | grep -vxE 'docs/(un)?install\.(sh|ps1)' | sort -u || true
)
if [[ -z "$dup_install" ]]; then
    echo "  ✓ no second copy of install.sh / uninstall.sh / install.ps1 / uninstall.ps1 outside docs/"
    PASS=$((PASS + 1))
else
    echo "  ✗ install-script copies outside docs/ (delete them; docs/ is what notepatra.org serves):"
    echo "$dup_install" | sed 's/^/      /'
    FAIL=$((FAIL + 1))
fi

echo
echo "── translated website pages match the English ones ──"
# v0.1.139: the home and Languages pages exist in every UI language
# (docs/<lang>/index.html, docs/<lang>/languages.html; the list is derived from
# translations/notepatra_*.ts). The gates above pin counts, versions and sizes on
# the English pages; scripts/site-i18n-check.py holds each translation to its
# English page: same markup, same versions / sizes / stat numbers / counts (and
# no number English does not show), the pinned hero badge byte for byte,
# identical inline scripts, hreflang set + x-default, self canonical, the
# language bar, and no rival product names or AI-assistant attribution. So a
# release that edits English (new release card, new size) fails until all nine
# translations are updated too.
assert_contains "index.html home section: $UI_LANGUAGE_COUNT languages" \
    docs/index.html ">$UI_LANGUAGE_COUNT languages<"
assert_contains "languages.html: $UI_LANGUAGE_COUNT languages" \
    docs/languages.html ">$UI_LANGUAGE_COUNT languages<"
if i18n_out="$(FILE_EXT_COUNT="$FILE_EXT_COUNT" LEXER_COUNT="$LEXER_COUNT" MCP_TOOL_COUNT="$MCP_TOOL_COUNT" \
        UI_LANGUAGE_COUNT="$UI_LANGUAGE_COUNT" python3 scripts/site-i18n-check.py docs 2>&1)"; then
    echo "  ✓ translated pages ($(printf '%s\n' "$i18n_out" | sed -n 's/^LANGS //p')) match docs/index.html and docs/languages.html"
    PASS=$((PASS + 1))
else
    if ! grep -q '^LANGS ' <<<"$i18n_out"; then
        echo "  ✗ site-i18n-check.py did not run (python3 missing or crashed):"
        printf '%s\n' "$i18n_out" | tail -5 | sed 's/^/      /'
    else
        echo "  ✗ translated pages differ from English (run: python3 scripts/site-i18n-check.py):"
        printf '%s\n' "$i18n_out" | sed -n 's/^BAD /      /p' | head -20
    fi
    FAIL=$((FAIL + 1))
fi
todo_review=$( { grep -o 'TODO-REVIEW' docs/*.html docs/*/*.html 2>/dev/null || true; } | wc -l)
if (( todo_review > 0 )); then
    echo "  ⓘ $todo_review TODO-REVIEW marker(s) in docs/ (text about features still in review; resolve before release)"
fi

echo
echo "── website visit counter: on/off state, CSP and privacy wording agree ──"
# docs/site-counter.js ships OFF (empty BASE). scripts/site-counter-check.sh
# fails if it is switched on while a page CSP or the privacy answer says
# otherwise, or switched off while a page says it counts (site-counter/README.md).
if site_counter_out="$(bash scripts/site-counter-check.sh 2>&1)"; then
    echo "  ✓ site-counter-check.sh: $(printf '%s\n' "$site_counter_out" | grep -E '^  state:' | sed 's/^  state: //')"
    PASS=$((PASS + 1))
else
    printf '%s\n' "$site_counter_out" | grep -E '✗' | sed 's/^/  /'
    echo "  ✗ site-counter-check.sh failed (run: bash scripts/site-counter-check.sh)"
    FAIL=$((FAIL + 1))
fi

echo
if (( FAIL == 0 )); then
    echo "=== ALL SURFACES MATCH ($PASS passed) ==="
    exit 0
else
    echo "=== STALE TEXT DETECTED ($FAIL failed, $PASS passed) ==="
    echo
    echo "To fix:"
    echo "  1. Decide whether the canonical value (top of this script) is the"
    echo "     real one, or the surface text is. Update the loser."
    echo "  2. If a count actually changed in this release, bump the constant"
    echo "     here AND every surface listed above in the same commit."
    echo "  3. For repo description drift: gh repo edit singhpratech/notepatra \\"
    echo "       --description '...new text matching the canonicals...'"
    exit 1
fi
