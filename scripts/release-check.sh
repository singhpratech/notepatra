#!/usr/bin/env bash
# release-check.sh — preflight before `git tag -a vX.Y.Z`.
#
# Catches every release-day friction we've hit so far:
#   • CMakeLists VERSION matches the tag you're about to cut
#   • release_notes/v<version>.md exists
#   • CHANGELOG.md has a [<version>] entry
#   • README.md latest-version row mentions the tag
#   • docs/index.html stat card / hero / sticky CTA mention the tag
#   • All 22+ test executables build (notepatra_all_tests target)
#   • ctest passes
#   • notepatra-mcp/Cargo.toml version matches the tag
#   • crates.io already carries the PREVIOUS release (the sidecar publish
#     is manual and silently rotted for 8 releases once already)
#   • packaging/ (winget, Homebrew, Flatpak draft, AUR) names the latest
#     published release and matches its SHA256SUMS
#   • the Qt 5 Linguist tools are installed and every translations/*.ts is
#     complete and passes scripts/i18n-check.sh
#   • git working tree is clean
#   • No vendored binary (vendor/, build/, etc.) is staged
#
# Usage:
#   bash scripts/release-check.sh        # checks the version in CMakeLists.txt
#   VERSION=0.1.58 bash scripts/release-check.sh   # explicit override
#
# Exits non-zero if anything is wrong, with a one-line description per failure.

set -euo pipefail

cd "$(dirname "$0")/.."
ROOT="$(pwd)"
FAILED=()
PASSED=0

cmake_version="$(grep -oE 'project\(Notepatra VERSION [0-9]+\.[0-9]+\.[0-9]+' CMakeLists.txt | grep -oE '[0-9]+\.[0-9]+\.[0-9]+')"
VERSION="${VERSION:-$cmake_version}"
TAG="v$VERSION"

check() {
    local label="$1"; local cond="$2"
    if eval "$cond"; then
        printf "  ✓ %s\n" "$label"
        PASSED=$((PASSED + 1))
    else
        printf "  ✗ %s\n" "$label"
        FAILED+=("$label")
    fi
}

echo "=== Release preflight: $TAG ==="
echo

echo "── version sync ──"
check "CMakeLists.txt VERSION = $VERSION" \
    "[[ '$cmake_version' == '$VERSION' ]]"
check "release_notes/$TAG.md exists" \
    "[[ -f 'release_notes/$TAG.md' ]]"
check "CHANGELOG.md has [$VERSION] entry" \
    "grep -q '^## \[$VERSION\]' CHANGELOG.md"
check "README.md mentions $TAG (releases table)" \
    "grep -q '$TAG' README.md"
check "docs/index.html mentions $TAG (release card)" \
    "grep -q '$TAG' docs/index.html"
check "docs/docs.html mentions $TAG" \
    "grep -q '$TAG' docs/docs.html"

echo
echo "── stale-text audit (feature counts) ──"
if bash scripts/stale-text-check.sh >/tmp/stale-text-check.log 2>&1; then
    check "stale-text-check.sh: every surface matches canonical counts" "true"
else
    check "stale-text-check.sh: every surface matches canonical counts" "false"
    sed -n 's/^/    /p' /tmp/stale-text-check.log | tail -40
fi

echo
echo "── UI translations ──"
# The build compiles translations/*.ts with lrelease (CMake fails without the
# Qt 5 Linguist tools), and a release ships only complete, checked catalogues.
QT_BINS="$(qmake -query QT_INSTALL_BINS 2>/dev/null || true)"
QT_LIBS="$(qmake -query QT_INSTALL_LIBS 2>/dev/null || true)"
check "Qt 5 Linguist tools installed (lrelease + Qt5LinguistTools; Debian/Ubuntu: qttools5-dev qttools5-dev-tools)" \
    "[[ -n '$QT_BINS' && -x '$QT_BINS/lrelease' && -f '$QT_LIBS/cmake/Qt5LinguistTools/Qt5LinguistToolsConfig.cmake' ]]"
if bash scripts/i18n-check.sh --require-complete >/tmp/i18n-check.log 2>&1; then
    check "i18n-check.sh --require-complete: every catalogue finished and consistent" "true"
else
    check "i18n-check.sh --require-complete: every catalogue finished and consistent" "false"
    sed -n 's/^/    /p' /tmp/i18n-check.log | tail -40
fi

echo
echo "── website visit counter tests (site-counter/, Node built-in runner) ──"
if command -v node >/dev/null 2>&1; then
    if node --test site-counter/test/*.test.mjs >/tmp/site-counter-tests.log 2>&1; then
        check "site-counter tests: page script inert/GPC/DNT, counter mapping, collector deltas, self-check red states" "true"
    else
        check "site-counter tests: page script inert/GPC/DNT, counter mapping, collector deltas, self-check red states" "false"
        grep -E '^not ok|^# (pass|fail)' /tmp/site-counter-tests.log | sed 's/^/    /'
    fi
else
    echo "  ⚠ node not installed — site-counter tests skipped (site-counter-check.sh still runs inside stale-text-check.sh)"
fi

echo
echo "── install.sh regression lock (asset selection, Linux Full layout, failure exits) ──"
if bash scripts/test-install-selection.sh >/tmp/install-sel-check.log 2>&1; then
    check "test-install-selection.sh: real docs/install.sh picks + verifies + installs the right asset (incl. Linux Full layout, failure exits, macOS Developer ID kept / ad-hoc re-signed / broken refused)" "true"
else
    check "test-install-selection.sh: real docs/install.sh picks + verifies + installs the right asset (incl. Linux Full layout, failure exits, macOS Developer ID kept / ad-hoc re-signed / broken refused)" "false"
    sed 's/^/    /' /tmp/install-sel-check.log | tail -30 || true
fi

echo
echo "── macOS bundle closure (v0.1.131 cocoa-plugin class: unbundled @rpath / Homebrew dylibs) ──"
if bash scripts/test-macos-bundle-closure.sh >/tmp/macos-closure-check.log 2>&1; then
    check "test-macos-bundle-closure.sh: brotli/sharpyuv/openssl-Cellar shapes caught + fixed, clean bundle passes, no-otool fails" "true"
else
    check "test-macos-bundle-closure.sh: brotli/sharpyuv/openssl-Cellar shapes caught + fixed, clean bundle passes, no-otool fails" "false"
    grep -E 'FAIL|self-test:' /tmp/macos-closure-check.log | sed 's/^/    /' | tail -30
fi
# The script only protects a release if build.yml runs it on BOTH bundles:
# report+fix after macdeployqt (2 per bundle), strict after signing, strict on
# the DMG-staged .app, and a real cocoa launch of each bundle.
check "build.yml: closure gate runs on both macOS bundles (pre-report, fix, post-sign strict, DMG-stage strict)" \
    "[[ \$(grep -cF 'scripts/macos-bundle-closure.sh \"\$APP\" --check-only' .github/workflows/build.yml) -eq 4 &&
       \$(grep -cF 'scripts/macos-bundle-closure.sh \"\$APP\" ||' .github/workflows/build.yml) -eq 2 &&
       \$(grep -cF 'scripts/macos-bundle-closure.sh \"\$DMG_STAGE/Notepatra.app\" --check-only' .github/workflows/build.yml) -eq 2 ]]"
check "build.yml: cocoa launch smoke test runs on both macOS bundles" \
    "grep -qF 'scripts/macos-launch-smoke.sh build/Notepatra.app' .github/workflows/build.yml &&
     grep -qF 'scripts/macos-launch-smoke.sh build-full/Notepatra.app' .github/workflows/build.yml"

echo
echo "── macOS Developer ID signing + notarization (active only when the 5 secrets are set) ──"
if bash scripts/test-macos-sign-notarize.sh >/tmp/macos-sign-check.log 2>&1; then
    check "test-macos-sign-notarize.sh: mode event gate, rehearsal, inside-out signing, notarize/staple order, keychain cleanup, no secret leaks, verify gate" "true"
else
    check "test-macos-sign-notarize.sh: mode event gate, rehearsal, inside-out signing, notarize/staple order, keychain cleanup, no secret leaks, verify gate" "false"
    grep -E 'FAIL|self-test:' /tmp/macos-sign-check.log | sed 's/^/    /' | tail -30
fi
# The script protects a release only if build.yml decides the mode once,
# rehearses the signing of both bundles on every build, signs both DMGs and
# the sidecar in developer-id mode, verifies the uploaded DMGs and binaries
# in EVERY mode, and publishes only from a tag PUSH (a workflow_dispatch run
# on a tag ref has the same github.ref and must not release).
check "build.yml: signing mode step, rehearsal on both bundles, both DMGs + sidecar signed, shipped state verified, install.sh smoke on both DMGs, release only on tag push" \
    "[[ \$(grep -cF 'bash scripts/macos-sign-notarize.sh mode' .github/workflows/build.yml) -eq 1 &&
       \$(grep -cF 'bash scripts/test-macos-sign-notarize.sh' .github/workflows/build.yml) -eq 1 &&
       \$(grep -cF 'bash scripts/macos-sign-notarize.sh rehearse' .github/workflows/build.yml) -eq 2 ]] &&
     grep -qF -- '--entitlements \"\$GITHUB_WORKSPACE/resources/entitlements-developer-id.plist\" build/Notepatra.app' .github/workflows/build.yml &&
     grep -qF -- '--entitlements \"\$GITHUB_WORKSPACE/resources/entitlements-developer-id.plist\" build-full/Notepatra.app' .github/workflows/build.yml &&
     grep -qF \"if: github.event_name == 'push' && startsWith(github.ref, 'refs/tags/v')\" .github/workflows/build.yml &&
     ! grep -qE \"^    if: startsWith\\(github.ref, 'refs/tags/v'\\)\" .github/workflows/build.yml &&
     grep -qF 'macos-sign-notarize.sh dmg --app build/Notepatra.app --dmg build/Notepatra.dmg' .github/workflows/build.yml &&
     grep -qF 'macos-sign-notarize.sh dmg --app build-full/Notepatra.app --dmg build-full/Notepatra-full.dmg' .github/workflows/build.yml &&
     grep -qF -- '--dmg build/Notepatra.dmg --dmg build-full/Notepatra-full.dmg' .github/workflows/build.yml &&
     grep -qF -- 'macos-install-smoke.sh --mode \"\$MODE\"' .github/workflows/build.yml &&
     grep -qF -- '--dmg build/Notepatra.dmg --full-dmg build-full/Notepatra-full.dmg' .github/workflows/build.yml &&
     grep -qF 'macos-sign-notarize.sh binaries --identifier com.notepatra.mcp' .github/workflows/build.yml &&
     grep -qF -- '--binary notepatra-mcp/target/release/notepatra-mcp --binary notepatra-mcp/target/notepatra-mcp-universal' .github/workflows/build.yml"

echo
echo "── Linux/Windows packaged-artifact launch smoke (same class: CI never started a shipped package) ──"
if bash scripts/test-linux-launch-smoke.sh >/tmp/linux-launch-check.log 2>&1; then
    check "test-linux-launch-smoke.sh: missing/foreign lib, plugin error, early exit, crash caught; clean app passes; no Xvfb exits 2" "true"
else
    check "test-linux-launch-smoke.sh: missing/foreign lib, plugin error, early exit, crash caught; clean app passes; no Xvfb exits 2" "false"
    grep -E 'FAIL|self-test:' /tmp/linux-launch-check.log | sed 's/^/    /' | tail -30
fi
# Every packaged Linux artifact on both arches (no ARM AppImage), plus the
# Windows portable zips, must be launched by build.yml.
check "build.yml: launch smoke on Lite+Full tarballs, both .debs (clean container), .rpm (x64+arm64), AppImage, Windows zips" \
    "[[ \$(grep -cF 'bash scripts/linux-launch-smoke.sh \"\$T/x/notepatra\" 8' .github/workflows/build.yml) -eq 4 &&
       \$(grep -cF -- '-C build-full notepatra libduckdb.so' .github/workflows/build.yml) -eq 2 &&
       \$(grep -cF 'bash /w/scripts/linux-launch-smoke.sh /usr/bin/notepatra 8' .github/workflows/build.yml) -eq 2 &&
       \$(grep -cF 'bash scripts/linux-launch-smoke.sh \"\$R/opt/notepatra/notepatra\" 8' .github/workflows/build.yml) -eq 2 &&
       \$(grep -cF 'bash scripts/linux-launch-smoke.sh \"\$APPIMAGE\" 8' .github/workflows/build.yml) -eq 1 &&
       \$(grep -cF 'bash scripts/test-linux-launch-smoke.sh' .github/workflows/build.yml) -eq 1 &&
       \$(grep -cF 'scripts/windows-launch-smoke.ps1 -Exe' .github/workflows/build.yml) -eq 1 ]] &&
     grep -qF 'for DEB in notepatra_*_amd64.deb notepatra-local-ai_*_amd64.deb' .github/workflows/build.yml &&
     grep -qF 'for DEB in notepatra_*_arm64.deb notepatra-local-ai_*_arm64.deb' .github/workflows/build.yml"

# v0.1.137: every MSI is built by the script that drops the harvested
# notepatra.exe (ICE30) and deletes a failed link's output, then silently
# installed, launched and uninstalled; no MSI step may be continue-on-error
# again (v0.1.136 published two MSIs from a link that failed validation).
check "build.yml: Lite/Full/Local AI MSIs built by windows-build-msi.ps1, install-smoked, never continue-on-error" \
    "[[ \$(grep -cF 'pwsh -NoProfile -File scripts/windows-build-msi.ps1 -BundleDir' .github/workflows/build.yml) -eq 3 &&
       \$(grep -cF 'pwsh -NoProfile -File scripts/windows-msi-smoke.ps1 -Msi' .github/workflows/build.yml) -eq 1 &&
       \$(grep -cE 'Msi = \"notepatra-(full-|local-ai-)?\\\$v\.msi\"' .github/workflows/build.yml) -eq 3 ]] &&
     grep -qF -- '-t installers\\heat-exclude-main-exe.xsl' scripts/windows-build-msi.ps1 &&
     ! awk '/^      - name: /{m=(\$0 ~ /MSI|cloud-free/)} m && /^        continue-on-error:/{f=1} END{exit !f}' .github/workflows/build.yml"
# v0.1.137: a silent MSI install (winget, SCCM, msiexec /qn) must not start the
# app. LaunchApplication runs only from the full-UI ExitDialog Finish button;
# the smoke installs with no property override and asserts no notepatra.exe
# appeared, and proves the updater's MSI detection from the install folder.
check "windows.wxs: app launch only from the ExitDialog Finish button; MSI smoke asserts a silent install starts nothing" \
    "grep -qF 'Publish Dialog=\"ExitDialog\" Control=\"Finish\" Event=\"DoAction\"' installers/windows.wxs &&
     ! grep -qF 'Custom Action=\"LaunchApplication\"' installers/windows.wxs &&
     ! grep -qF 'WIXUI_EXITDIALOGOPTIONALCHECKBOX=0' scripts/windows-msi-smoke.ps1 &&
     grep -qF 'silent install started no notepatra.exe' scripts/windows-msi-smoke.ps1 &&
     grep -qF -- '-KindProbe build\\Release\\test_updater.exe' .github/workflows/build.yml &&
     grep -qF 'Name=\"InstallDir\"' installers/windows.wxs"

echo
echo "── download-size byte cross-check (vs GitHub release artifacts) ──"
if bash scripts/verify-download-sizes.sh >/tmp/dl-size-check.log 2>&1; then
    check "verify-download-sizes.sh: docs match actual artifact bytes (±0.15 MB)" "true"
    sed 's/^/    /' /tmp/dl-size-check.log | head -12 || true
else
    check "verify-download-sizes.sh: docs match actual artifact bytes (±0.15 MB)" "false"
    sed 's/^/    /' /tmp/dl-size-check.log || true
fi

echo
echo "── generated data ──"
check "rust-core/data/translit/lexicon_hi.txt matches scripts/translit/hi_lexicon/gen.py" \
    "python3 scripts/translit/hi_lexicon/gen.py --check >/dev/null"

echo
echo "── working tree ──"
check "git working tree clean (no uncommitted changes)" \
    "[[ -z \$(git status --porcelain) ]]"
check "vendor/ not tracked" \
    "! git ls-files --error-unmatch vendor/ >/dev/null 2>&1"
check "build/ not tracked" \
    "! git ls-files --error-unmatch build/ >/dev/null 2>&1"

echo
echo "── tests ──"
if [[ ! -d build ]]; then
    echo "  (configuring build/ for the first time …)"
    mkdir -p build
    (cd build && cmake .. -DBUILD_TESTING=ON >/dev/null)
fi

(cd build && cmake --build . --target notepatra_all_tests -j "$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)" >/tmp/release-build.log 2>&1) \
    && check "notepatra_all_tests builds (every test_* executable)" "true" \
    || { check "notepatra_all_tests builds" "false"; tail -20 /tmp/release-build.log | sed 's/^/    /'; }

(cd build && QT_QPA_PLATFORM=offscreen ctest --output-on-failure >/tmp/release-ctest.log 2>&1) \
    && check "ctest: every registered test passes" "true" \
    || { check "ctest passes" "false"; tail -20 /tmp/release-ctest.log | sed 's/^/    /'; }

echo
echo "── full-flavor build sanity (WebEngine code path) ──"
# v0.1.65 addition: catch the v0.1.63 silent-failure class of bugs. The
# WebEngine code path in src/charts/vega_chart_renderer.cpp lives behind
# #ifdef NOTEPATRA_WITH_WEBENGINE; it never compiles on dev machines that
# don't have libqt5webengine5-dev installed. v0.1.63's QJsonDocument(QJsonValue)
# bug shipped because no local pre-tag check exercised that path — CI failed
# silently and the GitHub Release never published.
#
# Probe: does pkg-config / cmake's find_package see Qt5WebEngineWidgets?
# If yes, run a throwaway configure + build in build-full/ with
# -DNOTEPATRA_WITH_WEBENGINE=ON. Any compile error fails the gate hard.
# If no, emit a loud warning — CI runners HAVE WebEngine, so a missing
# local install means we're shipping blind.
WEBENGINE_PROBE_LOG=/tmp/release-webengine-probe.log
# Probe by what actually MATTERS — the CMake package + the header — not by a
# dpkg package NAME. The old check looked for "libqt5webengine5-dev", which is
# not the Debian package that ships these headers (it is "qtwebengine5-dev"),
# so it reported "NOT installed" on a machine that had WebEngine all along and
# silently skipped the very build it exists to verify. A checker bug reads
# exactly like the defect it is supposed to catch.
if [ -f /usr/lib/"$(uname -m)"-linux-gnu/cmake/Qt5WebEngineWidgets/Qt5WebEngineWidgetsConfig.cmake ] \
   || dpkg -l qtwebengine5-dev libqt5webenginewidgets5 2>/dev/null | grep -q '^ii' \
   || (echo 'find_package(Qt5 REQUIRED COMPONENTS WebEngineWidgets)' | cmake -DCMAKE_BUILD_TYPE=Release -P /dev/stdin >/dev/null 2>&1); then
    rm -rf build-full && mkdir -p build-full
    if (cd build-full && cmake .. -DCMAKE_BUILD_TYPE=Release -DNOTEPATRA_WITH_WEBENGINE=ON >"$WEBENGINE_PROBE_LOG" 2>&1 \
        && cmake --build . --target notepatra -j "$(nproc 2>/dev/null || echo 4)" >>"$WEBENGINE_PROBE_LOG" 2>&1); then
        check "full-flavor build (WebEngine path) compiles" "true"
    else
        check "full-flavor build (WebEngine path) compiles" "false"
        tail -25 "$WEBENGINE_PROBE_LOG" | sed 's/^/    /'
    fi
else
    echo "  ⚠ Qt5WebEngineWidgets NOT found locally — CANNOT verify the WebEngine"
    echo "    code path compiles. CI runners DO have WebEngine, so a regression in"
    echo "    src/charts/vega_chart_renderer.cpp (or anything else inside"
    echo "    #ifdef NOTEPATRA_WITH_WEBENGINE) will fail CI silently like v0.1.63 did."
    echo "    Install with:   sudo apt-get install qtwebengine5-dev libqt5webenginewidgets5"
    echo "    (note: the dev headers come from qtwebengine5-dev, NOT libqt5webengine5-dev)"
    # Don't fail the gate — devs without WebEngine should still be able to cut
    # releases, but the warning makes the risk visible.
fi

echo
echo "── rust quality + audit ──"
if [ -d rust-core ]; then
    # cargo clippy --all-features -D warnings  (matches the rust-quality CI gate)
    # Catches lints locally before CI does — see feedback_ci_clippy_newer_than_local.md
    if (cd rust-core && cargo clippy --all-targets --all-features -- -D warnings) >/dev/null 2>&1; then
        echo "  ✓ cargo clippy clean (rust-core)"
        PASSED=$((PASSED + 1))
    else
        echo "  ✗ cargo clippy: warnings present (re-run inside rust-core/ to see them)"
        FAILED+=("cargo clippy")
    fi
    if (cd rust-core && cargo fmt --check) >/dev/null 2>&1; then
        echo "  ✓ cargo fmt clean"
        PASSED=$((PASSED + 1))
    else
        echo "  ✗ cargo fmt: drift present (run \`cd rust-core && cargo fmt\`)"
        FAILED+=("cargo fmt")
    fi
    # cargo test — the rust-core unit suites (matches the rust-quality CI gate)
    if (cd rust-core && cargo test --release) >/dev/null 2>&1; then
        echo "  ✓ cargo test clean (rust-core unit suites)"
        PASSED=$((PASSED + 1))
    else
        echo "  ✗ cargo test: failures present (re-run inside rust-core/ to see them)"
        FAILED+=("cargo test")
    fi
    # cargo audit — flags CVEs in resolved transitive deps. We install on demand
    # so the script remains usable on machines without cargo-audit pre-installed.
    if ! command -v cargo-audit >/dev/null 2>&1; then
        echo "  ⚠ cargo-audit not installed; attempting one-off install..."
        cargo install --quiet --locked cargo-audit 2>/dev/null || true
    fi
    if command -v cargo-audit >/dev/null 2>&1; then
        if (cd rust-core && cargo audit --deny warnings) >/dev/null 2>&1; then
            echo "  ✓ cargo audit clean (no advisories in resolved deps)"
            PASSED=$((PASSED + 1))
        else
            echo "  ✗ cargo audit: advisories present (re-run inside rust-core/ to see them)"
            FAILED+=("cargo audit")
        fi
    else
        echo "  ⚠ cargo-audit unavailable — skipping CVE check"
    fi
fi

# cargo test — the notepatra-mcp sidecar suites (protocol + socket bridge),
# mirroring the rust-core gate above. Runs only where the sidecar exists.
if [ -d notepatra-mcp ]; then
    if (cd notepatra-mcp && cargo test --release) >/dev/null 2>&1; then
        echo "  ✓ cargo test clean (notepatra-mcp sidecar suites)"
        PASSED=$((PASSED + 1))
    else
        echo "  ✗ cargo test: failures present (re-run inside notepatra-mcp/ to see them)"
        FAILED+=("cargo test (notepatra-mcp)")
    fi

    # Cross-compile CHECK of the test targets for Windows.
    #
    # tests/pipe_bridge.rs is `#![cfg(windows)]` — the named-pipe twin of
    # socket_bridge.rs — so it never compiles on Linux and never compiles in
    # `cargo test` here. v0.1.126 changed a transport signature, updated the
    # unix twin, and shipped a call site in the windows twin that could not
    # build: the Windows CI job failed at 8 minutes on a one-argument
    # read_tab. A local suite that is green because a file was never read is
    # not evidence about that file.
    #
    # `cargo check --tests` for the Windows target compiles it in ~1s and
    # reproduces the exact rustc error. Soft-skip when the target is absent
    # (`rustup target add x86_64-pc-windows-gnu`) — this is a gate for the
    # release machine, not a reason to block a contributor who lacks it.
    if rustup target list --installed 2>/dev/null | grep -q x86_64-pc-windows-gnu; then
        if (cd notepatra-mcp && cargo check --tests --target x86_64-pc-windows-gnu) \
             >/dev/null 2>&1; then
            echo "  ✓ cargo check --tests (windows target): cfg(windows) tests still compile"
            PASSED=$((PASSED + 1))
        else
            echo "  ✗ cargo check --tests --target x86_64-pc-windows-gnu: FAILS"
            echo "      cfg(windows)-only tests (tests/pipe_bridge.rs) do not compile."
            echo "      Re-run inside notepatra-mcp/ to see the error."
            FAILED+=("windows-target cargo check (notepatra-mcp)")
        fi
    else
        echo "  ⚠ x86_64-pc-windows-gnu target not installed — cfg(windows) tests unchecked"
        echo "      rustup target add x86_64-pc-windows-gnu"
    fi
fi

echo
echo "── crates.io ──"
# The sidecar is published to crates.io as `notepatra-mcp`. Nothing in CI does
# this, so it is a manual step — and a manual step that is not a gate is a step
# that stops happening. It did: 0.1.118 and 0.1.119 went up on 2026-07-18 and
# then the channel rotted for EIGHT releases, leaving `cargo install
# notepatra-mcp` serving 0.1.119 — the one release whose Windows named-pipe
# transport deadlocked on every verb and had never completed a tool call.
#
# The invariant that would have caught it on the very next release: by the time
# you cut vN, the PREVIOUS tag must already be on crates.io. Checking for the
# version being cut would be wrong — that one is published after the tag.
# --match: only version tags; the website counter's site-stats tag is not one.
prev_tag="$(git describe --tags --abbrev=0 --match 'v[0-9]*' 2>/dev/null || true)"
prev_ver="${prev_tag#v}"
crate_ver="$(grep -m1 -oE '^version = "[0-9]+\.[0-9]+\.[0-9]+"' notepatra-mcp/Cargo.toml \
             | grep -oE '[0-9]+\.[0-9]+\.[0-9]+' || true)"

check "notepatra-mcp/Cargo.toml version matches the tag being cut" \
      "[ \"$crate_ver\" = \"$VERSION\" ]"

if [ -z "$prev_ver" ] || [ "$prev_ver" = "$VERSION" ]; then
    echo "  ⚠ no earlier tag to compare against — crates.io currency unchecked"
elif published="$(curl -fsSL --max-time 15 -A notepatra-release-check \
                    https://crates.io/api/v1/crates/notepatra-mcp 2>/dev/null \
                  | grep -oE '"max_version":"[0-9]+\.[0-9]+\.[0-9]+"' \
                  | grep -oE '[0-9]+\.[0-9]+\.[0-9]+')" && [ -n "$published" ]; then
    # Hard-fail: a stale registry ships a known-broken sidecar to anyone
    # running `cargo install`, and nothing else in the pipeline notices.
    check "crates.io is current (published $published = previous tag $prev_ver)" \
          "[ \"$published\" = \"$prev_ver\" ]"
    if [ "$published" != "$prev_ver" ]; then
        echo "      crates.io serves $published but the last release was $prev_ver."
        echo "      cd notepatra-mcp && cargo publish   # then re-run this script"
    fi
else
    # Soft-warn: offline or crates.io down is not a reason to block a release.
    echo "  ⚠ could not reach crates.io — published sidecar version unverified"
fi
echo
echo "  → after tagging: cd notepatra-mcp && cargo publish   (publishes $VERSION)"

echo
echo "── package-manager channels (packaging/: winget, Homebrew, Flatpak draft, AUR) ──"
# Same invariant as crates.io: a channel file nobody regenerates rots. Before
# cutting vN, packaging/ must name the latest PUBLISHED release with hashes that
# match its SHA256SUMS (vN's assets do not exist yet, so it cannot name vN).
# Regenerate after each release: bash scripts/gen-package-manifests.sh <version>
if bash scripts/test-gen-package-manifests.sh >/tmp/pkg-gen-selftest.log 2>&1; then
    check "test-gen-package-manifests.sh: fixture release renders, hashes land in the right fields, gate catches tamper/stale" "true"
else
    check "test-gen-package-manifests.sh: fixture release renders, hashes land in the right fields, gate catches tamper/stale" "false"
    grep -E 'FAIL|self-test:' /tmp/pkg-gen-selftest.log | sed 's/^/    /' | tail -20
fi
pkg_rc=0
VERSION="$VERSION" bash scripts/gen-package-manifests.sh --check >/tmp/pkg-channels.log 2>&1 || pkg_rc=$?
sed 's/^/  /' /tmp/pkg-channels.log
case "$pkg_rc" in
    0) check "packaging/ names $TAG; every hash matches its SHA256SUMS" "true" ;;
    3) check "packaging/ current as of the latest published release ($TAG not published yet)" "true" ;;
    2) echo "  ⚠ GitHub unreachable — packaging/ channel files unverified" ;;
    *) check "packaging/ channel files current and hash-correct" "false" ;;
esac

echo
echo "── tag ──"
if git rev-parse "$TAG" >/dev/null 2>&1; then
    echo "  ⚠ tag $TAG already exists locally"
    if git ls-remote --tags origin "$TAG" 2>/dev/null | grep -q "$TAG"; then
        echo "    and on origin — you are about to FORCE-MOVE a published tag"
    fi
else
    echo "  ✓ tag $TAG not yet created — clean cut"
fi

echo
if (( ${#FAILED[@]} == 0 )); then
    echo "=== ALL CHECKS PASSED ($PASSED checks) ==="
    echo "Ready to cut: git tag -a $TAG -m \"<title>\" && git push origin main $TAG"
    exit 0
else
    echo "=== ${#FAILED[@]} CHECK(S) FAILED — fix before tagging ==="
    for f in "${FAILED[@]}"; do echo "  ✗ $f"; done
    exit 1
fi
