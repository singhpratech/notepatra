#!/usr/bin/env bash
# test-macos-sign-notarize.sh — offline regression lock for
# scripts/macos-sign-notarize.sh. Runs on Linux and on the macOS runner (real
# bash 3.2 + BSD userland) with every Apple tool replaced by a PATH shim:
# security, codesign, xcrun (notarytool, stapler), hdiutil, spctl, ditto. It
# never touches a real keychain, certificate or Apple service, and the
# "secrets" are fixed fake strings.
#
# What it proves (orchestration only; Apple's tools are not exercised):
#   1. mode: an event matrix. With all 5 secrets, developer-id (strict) only
#      on a v* tag push or a workflow_dispatch run; pull_request, branch
#      pushes, unknown events and non-v tags are ad-hoc with a log line that
#      says why. release=true only on a v* tag push. No secrets -> adhoc.
#      2-4 set -> error naming the missing secrets where Developer ID would
#      run, a warning elsewhere; tag push + adhoc +
#      MACOS_REQUIRE_NOTARIZATION=true -> error.
#   1b. rehearse: the same inside-out signing on a temp copy with identity
#      "-" (--timestamp=none, hardened runtime, Developer ID entitlements
#      on the app only, no --deep, no keychain, no notary), then
#      --verify --deep --strict and the runtime flag; the original app is
#      byte-identical afterwards; failure is fatal except on a v* tag push.
#   2. dmg: temporary keychain created before the import and deleted last;
#      identity + Team ID taken from find-identity; every signature uses the
#      identity hash, --keychain and --timestamp; no signing call uses
#      --deep; loose code before nested bundles before the app; entitlements
#      only on the app; build-time junk scrubbed from framework roots; the DMG
#      is rebuilt, signed with -i, submitted, stapled, then validated.
#   3. failure paths: Invalid notarization is fatal when strict (log fetched,
#      no staple) and a warning when not; a failed .p12 import, a missing or
#      duplicated identity, and missing secrets all fail; the keychain and
#      the decoded secret files are gone after every run, pass or fail.
#   4. no secret value appears in any output or in any file left behind.
#   5. verify: ad-hoc DMG passes in adhoc mode and FAILS in developer-id mode
#      (the regression this gate exists for); --require-notarized fails
#      without a stapled ticket; a missing hardened runtime fails.
#   6. binaries: signed with -i and the hardened runtime, zipped, submitted.
#   7. resources/entitlements-developer-id.plist: no comments, every value
#      true, and a subset of resources/entitlements.plist.
set -u
cd "$(dirname "$0")/.." || exit 1
REPO=$PWD
SCRIPT="${SIGN_SH:-$REPO/scripts/macos-sign-notarize.sh}"
[ -f "$SCRIPT" ] || { echo "FAIL: $SCRIPT missing"; exit 1; }

pass=0
fail=0
ok() { echo "  PASS  $1"; pass=$((pass + 1)); }
bad() { echo "  FAIL  $1"; fail=$((fail + 1)); }

WORK=$(mktemp -d)
trap 'rm -rf "$WORK"' EXIT
WORK=$(cd -P "$WORK" && pwd -P)
STUB="$WORK/stub"
STATE="$WORK/state"
LOG="$STATE/calls.log"
mkdir -p "$STUB" "$STATE"
export NS_STATE="$STATE" NS_LOG="$LOG"

# ── fake secrets (not key-shaped; the PEM header is built from fragments) ──
PEM_HDR="-----BEGIN PRIV""ATE KEY-----"
PEM_FTR="-----END PRIV""ATE KEY-----"
FAKE_P12_RAW="selftest-fake-p12-bytes-QW9x"
FAKE_P12_PW="selftest-p12-password-Zq81"
FAKE_P8_RAW="$PEM_HDR
selftest-fake-p8-body-Lm42
$PEM_FTR"
FAKE_KEY_ID="SELFTEST42"
FAKE_ISSUER="00000000-0000-4000-8000-5e1f7e570000"
b64() { printf '%s' "$1" | base64 | tr -d '\n'; }
FAKE_P12_B64=$(b64 "$FAKE_P12_RAW")
FAKE_P8_B64=$(b64 "$FAKE_P8_RAW")
export NS_EXPECT_P12="$FAKE_P12_RAW" NS_EXPECT_P12_PW="$FAKE_P12_PW"
SECRET_STRINGS="$FAKE_P12_B64
$FAKE_P12_PW
$FAKE_P8_B64
selftest-fake-p8-body-Lm42
selftest-fake-p12-bytes-QW9x
$FAKE_ISSUER"

# ── PATH shims ────────────────────────────────────────────────────────────
cat >"$STUB/security" <<'SH'
#!/usr/bin/env bash
cmd="$1"; shift
last="${*: -1}"
case "$cmd" in
  create-keychain)
    [ "$1" = -p ] && [ -n "$2" ] || { echo "stub: create-keychain without -p PW" >&2; exit 2; }
    : >"$last"; echo "security create-keychain $last" >>"$NS_LOG" ;;
  set-keychain-settings|unlock-keychain|set-key-partition-list)
    echo "security $cmd" >>"$NS_LOG" ;;
  import)
    f="$1"; pw=""; t=""
    while [ $# -gt 0 ]; do case "$1" in -P) pw="$2"; shift 2 ;; -T) t="$2"; shift 2 ;; *) shift ;; esac; done
    echo "security import" >>"$NS_LOG"
    [ -z "${FAKE_IMPORT_FAIL:-}" ] || { echo "security: SecKeychainItemImport: MAC verification failed" >&2; exit 1; }
    [ "$(cat "$f")" = "$NS_EXPECT_P12" ] || { echo "stub: decoded .p12 differs" >&2; exit 3; }
    [ "$pw" = "$NS_EXPECT_P12_PW" ] || { echo "stub: wrong p12 password" >&2; exit 4; }
    [ "$t" = /usr/bin/codesign ] || { echo "stub: import without -T /usr/bin/codesign" >&2; exit 5; } ;;
  list-keychains)
    if [ "${2:-}" = -s ] || [ "${1:-}" = -s ]; then echo "security list-keychains -s $*" >>"$NS_LOG"
    else echo '    "/Users/selftest/Library/Keychains/login.keychain-db"'; fi ;;
  find-identity)
    echo "security find-identity" >>"$NS_LOG"
    case "${FAKE_IDENTITIES:-1}" in
      0) echo "     0 valid identities found" ;;
      2) echo '  1) 1111111111111111111111111111111111111111 "Developer ID Application: Self Test (SELFTEST01)"'
         echo '  2) 2222222222222222222222222222222222222222 "Developer ID Application: Self Test (SELFTEST01)"'
         echo "     2 valid identities found" ;;
      *) echo '  1) ABCDEF0123456789ABCDEF0123456789ABCDEF01 "Developer ID Application: Self Test (SELFTEST01)"'
         echo "     1 valid identities found" ;;
    esac ;;
  find-certificate) exit 44 ;;
  delete-keychain) echo "security delete-keychain $last" >>"$NS_LOG"; rm -f "$last" ;;
  *) echo "stub security: unexpected $cmd" >&2; exit 64 ;;
esac
SH

cat >"$STUB/codesign" <<'SH'
#!/usr/bin/env bash
last="${*: -1}"
echo "codesign $*" >>"$NS_LOG"
case " $* " in
  *" --sign "*)
    [ -z "${FAKE_CODESIGN_FAIL:-}" ] || exit 1
    echo "$last" >>"$NS_STATE/signed"; exit 0 ;;
  *" -d --entitlements "*)
    printf '<plist><dict><key>com.apple.security.cs.allow-jit</key><true/></dict></plist>\n'; exit 0 ;;
  *" -dvv "*|*" -dv "*)
    # Like Apple's cs_dump.cpp: Authority= lines only from -dvv up.
    # Patterns carry a leading "(": bash 3.2 (macOS) ends a $( ) at the first
    # bare ")" of a case pattern and then fails to parse the stub.
    out=$(case "${FAKE_DISPLAY:-devid}" in
      (adhoc)
        printf 'Executable=%s\nIdentifier=com.notepatra.editor\nCodeDirectory v=20400 size=1 flags=0x10002(adhoc,runtime) hashes=1+0 location=embedded\nSignature=adhoc\nTeamIdentifier=not set\n' "$last" ;;
      (devid-noruntime)
        printf 'Executable=%s\nCodeDirectory v=20500 size=1 flags=0x0(none) hashes=1+0 location=embedded\nAuthority=Developer ID Application: Self Test (SELFTEST01)\nAuthority=Developer ID Certification Authority\nAuthority=Apple Root CA\nTimestamp=5 Dec 2026 at 10:00:00\nTeamIdentifier=SELFTEST01\n' "$last" ;;
      (*)
        printf 'Executable=%s\nCodeDirectory v=20500 size=1 flags=0x10000(runtime) hashes=1+0 location=embedded\nAuthority=Developer ID Application: Self Test (SELFTEST01)\nAuthority=Developer ID Certification Authority\nAuthority=Apple Root CA\nTimestamp=5 Dec 2026 at 10:00:00\nTeamIdentifier=SELFTEST01\n' "$last" ;;
    esac)
    case " $* " in *" -dv "*) out=$(printf '%s\n' "$out" | grep -v '^Authority=') ;; esac
    printf '%s\n' "$out" >&2
    exit 0 ;;
  *" --verify "*|*" -v "*) exit "${FAKE_VERIFY_RC:-0}" ;;
esac
echo "stub codesign: unexpected $*" >&2; exit 64
SH

cat >"$STUB/xcrun" <<'SH'
#!/usr/bin/env bash
tool="$1"; sub="$2"; shift 2
case "$tool/$sub" in
  notarytool/submit)
    if [ "${1:-}" = --help ]; then echo "  --timeout <timeout>  (stub help)"; exit 0; fi
    f="$1"; key=""; kid=""; iss=""; to=""
    case " $* " in *" --wait --timeout "*) to=yes ;; esac
    while [ $# -gt 0 ]; do case "$1" in --key) key="$2"; shift 2 ;; --key-id) kid="$2"; shift 2 ;; --issuer) iss="$2"; shift 2 ;; *) shift ;; esac; done
    keyok=no; grep -q "BEGIN PRIV" "$key" 2>/dev/null && keyok=yes
    echo "notarytool submit $f keyfile=$keyok kid=$kid issuer-set=$([ -n "$iss" ] && echo yes) timeout=${to:-no}" >>"$NS_LOG"
    printf '{"id":"00000000-aaaa-bbbb-cccc-selftest0001","message":"Processing complete","status":"%s"}\n' "${FAKE_NOTARY_STATUS:-Accepted}" ;;
  notarytool/log)
    echo "notarytool log $1" >>"$NS_LOG"
    printf '{"status":"%s","issues":null}\n' "${FAKE_NOTARY_STATUS:-Accepted}" ;;
  stapler/staple)
    echo "stapler staple $1" >>"$NS_LOG"
    [ -z "${FAKE_STAPLE_FAIL:-}" ] || exit 65
    echo "$1" >>"$NS_STATE/stapled" ;;
  stapler/validate)
    echo "stapler validate $1" >>"$NS_LOG"
    [ "${FAKE_STAPLED:-}" = 1 ] && exit 0
    grep -qxF "$1" "$NS_STATE/stapled" 2>/dev/null ;;
  *) echo "stub xcrun: unexpected $tool $sub" >&2; exit 64 ;;
esac
SH

cat >"$STUB/hdiutil" <<'SH'
#!/usr/bin/env bash
cmd="$1"; shift
last="${*: -1}"
case "$cmd" in
  create)
    src=""; while [ $# -gt 0 ]; do case "$1" in -srcfolder) src="$2"; shift 2 ;; *) shift ;; esac; done
    n=$(ls "$NS_STATE" | grep -c '^dmgsrc' || true)
    cp -R "$src" "$NS_STATE/dmgsrc.$n"
    echo "FAKEDMG $NS_STATE/dmgsrc.$n" >"$last"
    echo "hdiutil create $last" >>"$NS_LOG" ;;
  verify) echo "hdiutil verify $last" >>"$NS_LOG" ;;
  attach)
    dmg="$1"; mnt=""; while [ $# -gt 0 ]; do case "$1" in -mountpoint) mnt="$2"; shift 2 ;; *) shift ;; esac; done
    src=$(sed -n 's/^FAKEDMG //p' "$dmg")
    [ -d "$src" ] || exit 1
    cp -R "$src"/. "$mnt"/
    echo "$mnt" >>"$NS_STATE/mounted"
    echo "hdiutil attach $dmg" >>"$NS_LOG" ;;
  detach)
    rm -rf "${1:?}"/* "$1"/.[!.]* 2>/dev/null
    grep -vxF "$1" "$NS_STATE/mounted" >"$NS_STATE/mounted.new" 2>/dev/null; mv "$NS_STATE/mounted.new" "$NS_STATE/mounted"
    echo "hdiutil detach $1" >>"$NS_LOG" ;;
  *) echo "stub hdiutil: unexpected $cmd" >&2; exit 64 ;;
esac
SH

cat >"$STUB/spctl" <<'SH'
#!/usr/bin/env bash
last="${*: -1}"
echo "spctl $*" >>"$NS_LOG"
case "${FAKE_SPCTL:-accept}" in
  accept) printf '%s: accepted\nsource=Notarized Developer ID\n' "$last" ;;
  disabled) printf '%s: accepted\noverride=security disabled\n' "$last" ;;
  *) printf '%s: rejected\nsource=Unnotarized Developer ID\n' "$last"; exit 3 ;;
esac
SH

cat >"$STUB/ditto" <<'SH'
#!/usr/bin/env bash
if [ "$1" = -c ]; then echo "ditto zip ${*: -1}" >>"$NS_LOG"; : >"${*: -1}"; exit 0; fi
cp -R "$1" "$2"
SH

cat >"$STUB/closure.sh" <<'SH'
#!/usr/bin/env bash
echo "closure $*" >>"$NS_LOG"
[ -d "$1/Contents" ] || exit 2
exit "${FAKE_CLOSURE_RC:-0}"
SH
chmod +x "$STUB"/*
export NS_CLOSURE_SH="$STUB/closure.sh" NS_RETRY_SLEEP=0
export PATH="$STUB:$PATH"
unset MACOS_DEVELOPER_ID_P12_BASE64 MACOS_DEVELOPER_ID_P12_PASSWORD APPLE_API_KEY_P8_BASE64 \
    APPLE_API_KEY_ID APPLE_API_ISSUER_ID MACOS_REQUIRE_NOTARIZATION NOTARIZE_STRICT GITHUB_OUTPUT GITHUB_REF \
    GITHUB_EVENT_NAME

# ── fixtures ──────────────────────────────────────────────────────────────
mk_macho() { mkdir -p "$(dirname "$1")"; printf '\317\372\355\376' >"$1"; echo "fixture $1" >>"$1"; }
mk_plist() { mkdir -p "$(dirname "$1")"; printf '<?xml version="1.0"?>\n<plist version="1.0">\n<dict>\n    <key>CFBundleExecutable</key>\n    <string>%s</string>\n</dict>\n</plist>\n' "$2" >"$1"; }
mk_app() { # DIR -> DIR/Notepatra.app
    local a="$1/Notepatra.app" fw
    mk_plist "$a/Contents/Info.plist" Notepatra
    mk_macho "$a/Contents/MacOS/Notepatra"
    mk_macho "$a/Contents/MacOS/libduckdb.dylib"
    fw="$a/Contents/Frameworks/QtCore.framework"
    mk_macho "$fw/Versions/5/QtCore"
    mkdir -p "$fw/Versions/5/Headers" "$fw/Versions/5/Resources"
    echo header >"$fw/Versions/5/Headers/qglobal.h"
    ln -s 5 "$fw/Versions/Current"
    ln -s Versions/Current/QtCore "$fw/QtCore"
    ln -s Versions/Current/Headers "$fw/Headers"
    echo "QMAKE_PRL" >"$fw/QtCore.prl"
    mk_macho "$a/Contents/Frameworks/libqscintilla2_qt5.15.dylib"
    mk_plist "$a/Contents/Frameworks/Helper.app/Contents/Info.plist" Helper
    mk_macho "$a/Contents/Frameworks/Helper.app/Contents/MacOS/Helper"
    mk_macho "$a/Contents/Frameworks/Helper.app/Contents/Frameworks/Inner.framework/Versions/A/Inner"
    ln -s A "$a/Contents/Frameworks/Helper.app/Contents/Frameworks/Inner.framework/Versions/Current"
    mk_macho "$a/Contents/PlugIns/platforms/libqcocoa.dylib"
    mkdir -p "$a/Contents/Resources"
    echo "[Paths]" >"$a/Contents/Resources/qt.conf"
}
ENT="$REPO/resources/entitlements-developer-id.plist"

set_secrets() {
    export MACOS_DEVELOPER_ID_P12_BASE64="$FAKE_P12_B64" MACOS_DEVELOPER_ID_P12_PASSWORD="$FAKE_P12_PW" \
        APPLE_API_KEY_P8_BASE64="$FAKE_P8_B64" APPLE_API_KEY_ID="$FAKE_KEY_ID" APPLE_API_ISSUER_ID="$FAKE_ISSUER"
}
clear_secrets() {
    unset MACOS_DEVELOPER_ID_P12_BASE64 MACOS_DEVELOPER_ID_P12_PASSWORD APPLE_API_KEY_P8_BASE64 APPLE_API_KEY_ID APPLE_API_ISSUER_ID
}
reset_state() { rm -rf "$STATE"; mkdir -p "$STATE"; : >"$LOG"; : >"$STATE/signed"; : >"$STATE/stapled"; : >"$STATE/mounted"; }

# run NAME CMD... -> $WORK/NAME.{out,rc}; RUNNER_TEMP is per-run so leftovers show.
run() {
    local name="$1"
    shift
    mkdir -p "$WORK/rt-$name"
    RUNNER_TEMP="$WORK/rt-$name" bash "$SCRIPT" "$@" >"$WORK/$name.out" 2>&1 </dev/null
    echo $? >"$WORK/$name.rc"
}
rc_of() { cat "$WORK/$1.rc"; }
out_has() { grep -qF -- "$2" "$WORK/$1.out"; }
show() { sed 's/^/        | /' "$WORK/$1.out" | tail -"${2:-12}"; }
no_leftovers() { [ -z "$(ls -A "$WORK/rt-$1")" ]; }
no_secret_in() { # FILE...
    local s f
    while IFS= read -r s; do
        [ -n "$s" ] || continue
        for f in "$@"; do grep -qF -- "$s" "$f" 2>/dev/null && return 1; done
    done <<EOF
$SECRET_STRINGS
EOF
    return 0
}
line_of() { grep -nF -- "$1" "$LOG" | head -1 | cut -d: -f1; }
last_line_of() { grep -nF -- "$1" "$LOG" | tail -1 | cut -d: -f1; }
before() { # A B: first A precedes first B in the call log
    local a b
    a=$(line_of "$1"); b=$(line_of "$2")
    [ -n "$a" ] && [ -n "$b" ] && [ "$a" -lt "$b" ]
}

echo "=== mode ==="
# mode_case NAME EVENT REF [VAR=VALUE...] -> runs `mode`; GITHUB_OUTPUT in $WORK/NAME.gh
mode_case() {
    local name="$1" ev="$2" ref="$3"
    shift 3
    : >"$WORK/$name.gh"
    mkdir -p "$WORK/rt-$name"
    env "$@" GITHUB_OUTPUT="$WORK/$name.gh" GITHUB_EVENT_NAME="$ev" GITHUB_REF="$ref" \
        RUNNER_TEMP="$WORK/rt-$name" bash "$SCRIPT" mode >"$WORK/$name.out" 2>&1 </dev/null
    echo $? >"$WORK/$name.rc"
}
gh_is() { grep -qx "$2" "$WORK/$1.gh"; } # NAME key=value
reset_state

# Event matrix with all five secrets set: Developer ID only on a v* tag push
# and on workflow_dispatch; every other event is ad-hoc and says why.
set_secrets
# name | event | ref | mode | strict | release
while IFS='|' read -r name ev ref want_mode want_strict want_rel; do
    [ -n "$name" ] || continue
    mode_case "$name" "$ev" "$ref"
    if [ "$(rc_of "$name")" = 0 ] && gh_is "$name" "mode=$want_mode" && gh_is "$name" "strict=$want_strict" &&
        gh_is "$name" "release=$want_rel" && out_has "$name" "macOS signing mode: ${want_mode/adhoc/ad-hoc}"; then
        ok "5 secrets, event '${ev:-unset}' on $ref -> $want_mode, strict=$want_strict, release=$want_rel"
    else
        bad "5 secrets, event '${ev:-unset}' on $ref: want $want_mode/$want_strict/$want_rel"; show "$name"
        sed 's/^/        gh| /' "$WORK/$name.gh"
    fi
    no_secret_in "$WORK/$name.out" "$WORK/$name.gh" || bad "mode printed a secret value ($name)"
done <<'EOF'
m-s-pr|pull_request|refs/pull/7/merge|adhoc|false|false
m-s-main|push|refs/heads/main|adhoc|false|false
m-s-tagpush|push|refs/tags/v0.1.999|developer-id|true|true
m-s-dispatch|workflow_dispatch|refs/heads/release-0.1.999|developer-id|true|false
m-s-dispatch-tag|workflow_dispatch|refs/tags/v0.1.999|developer-id|true|false
m-s-unset||refs/tags/v0.1.999|adhoc|false|false
m-s-othertag|push|refs/tags/nightly|adhoc|false|false
EOF
for n in m-s-pr m-s-main; do
    out_has "$n" "Developer ID secrets are available, but this is" &&
        out_has "$n" "runs only on v* tag pushes and manual workflow_dispatch runs" &&
        ok "$n: the ad-hoc line says why Developer ID was not used" ||
        { bad "$n: ad-hoc line does not explain the event gate"; show "$n"; }
done
out_has m-s-dispatch "manual run" && out_has m-s-dispatch "the release job does not run" &&
    ok "workflow_dispatch: the log line calls it a rehearsal and says no release" ||
    { bad "workflow_dispatch log line"; show m-s-dispatch; }

# Partial secrets: a config error where Developer ID would run, a warning elsewhere.
unset APPLE_API_KEY_P8_BASE64 APPLE_API_ISSUER_ID
mode_case m-p-tag push refs/tags/v0.1.999
if [ "$(rc_of m-p-tag)" != 0 ] && out_has m-p-tag "only 3 of 5" &&
    out_has m-p-tag "APPLE_API_KEY_P8_BASE64" && out_has m-p-tag "APPLE_API_ISSUER_ID"; then
    ok "tag push, 3 of 5 secrets -> error naming the 2 missing"
else bad "partial secrets on a tag did not fail clearly"; show m-p-tag; fi
mode_case m-p-dispatch workflow_dispatch refs/heads/main
[ "$(rc_of m-p-dispatch)" != 0 ] && out_has m-p-dispatch "only 3 of 5" &&
    ok "manual run, 3 of 5 secrets -> error" || { bad "partial secrets on a manual run"; show m-p-dispatch; }
mode_case m-p-pr pull_request refs/pull/7/merge
[ "$(rc_of m-p-pr)" = 0 ] && gh_is m-p-pr mode=adhoc && out_has m-p-pr "::warning::only 3 of 5" &&
    ok "PR, 3 of 5 secrets -> ad-hoc with a warning (PRs stay green)" || { bad "partial secrets on a PR"; show m-p-pr; }
no_secret_in "$WORK/m-p-tag.out" "$WORK/m-p-pr.out" && ok "partial-config messages print no secret value" ||
    bad "partial-config message printed a secret"
clear_secrets

# No secrets.
while IFS='|' read -r name ev ref want_rel; do
    [ -n "$name" ] || continue
    mode_case "$name" "$ev" "$ref"
    if [ "$(rc_of "$name")" = 0 ] && gh_is "$name" mode=adhoc && gh_is "$name" strict=false &&
        gh_is "$name" "release=$want_rel" && out_has "$name" "macOS signing mode: ad-hoc (no Developer ID secrets"; then
        ok "no secrets, $ev on $ref -> ad-hoc, release=$want_rel"
    else bad "no secrets, $ev on $ref"; show "$name"; fi
done <<'EOF'
m-n-pr|pull_request|refs/pull/7/merge|false
m-n-tag|push|refs/tags/v0.1.999|true
m-n-dispatch|workflow_dispatch|refs/heads/main|false
EOF
mode_case m-req-tag push refs/tags/v0.1.999 MACOS_REQUIRE_NOTARIZATION=true
[ "$(rc_of m-req-tag)" != 0 ] && out_has m-req-tag "refusing to build an ad-hoc release" &&
    ok "tag push + no secrets + MACOS_REQUIRE_NOTARIZATION=true -> error" || { bad "required notarization not enforced on a tag"; show m-req-tag; }
mode_case m-req-pr pull_request refs/pull/7/merge MACOS_REQUIRE_NOTARIZATION=true
[ "$(rc_of m-req-pr)" = 0 ] && out_has m-req-pr "ad-hoc" &&
    ok "PR + no secrets + MACOS_REQUIRE_NOTARIZATION=true -> still ad-hoc (forks stay green)" || { bad "fork PR broken by MACOS_REQUIRE_NOTARIZATION"; show m-req-pr; }
mode_case m-req-dispatch workflow_dispatch refs/heads/main MACOS_REQUIRE_NOTARIZATION=true
[ "$(rc_of m-req-dispatch)" = 0 ] && gh_is m-req-dispatch mode=adhoc &&
    ok "manual run + no secrets + MACOS_REQUIRE_NOTARIZATION=true -> ad-hoc (a manual run never releases)" || { bad "manual run with required notarization"; show m-req-dispatch; }

echo ""
echo "=== rehearse ==="
# rrun NAME EVENT REF [VAR=VALUE...] -> rehearse on a fresh fixture app copy.
rrun() {
    local name="$1" ev="$2" ref="$3"
    shift 3
    reset_state
    rm -rf "$WORK/r-$name"
    mkdir -p "$WORK/r-$name" "$WORK/rt-$name"
    mk_app "$WORK/r-$name"
    (cd "$WORK/r-$name" && find . | LC_ALL=C sort && find . -type f -exec cat {} + | cksum) >"$WORK/r-$name.before"
    env "$@" GITHUB_EVENT_NAME="$ev" GITHUB_REF="$ref" RUNNER_TEMP="$WORK/rt-$name" \
        bash "$SCRIPT" rehearse --entitlements "$ENT" "$WORK/r-$name/Notepatra.app" >"$WORK/$name.out" 2>&1 </dev/null
    echo $? >"$WORK/$name.rc"
    (cd "$WORK/r-$name" && find . | LC_ALL=C sort && find . -type f -exec cat {} + | cksum) >"$WORK/r-$name.after"
}
set_secrets # present on purpose: the rehearsal must never use them
rrun r-pr pull_request refs/pull/7/merge
if [ "$(rc_of r-pr)" = 0 ] && out_has r-pr "macOS signing rehearsal: PASS Notepatra.app"; then
    ok "rehearsal passes on a clean fixture bundle"
else bad "rehearsal on a clean bundle"; show r-pr; fi
out_has r-pr "cannot prove: the Developer ID identity, Apple's timestamp server, notarization or stapling" &&
    ok "rehearsal log states what it cannot prove" || bad "rehearsal does not state its limits"
if grep -E '^codesign .*--sign ' "$LOG" | grep -qvE '^codesign --force --sign - --timestamp=none '; then
    bad "a rehearsal signature did not use '--sign - --timestamp=none'"; grep -E '^codesign .*--sign ' "$LOG" | head -3
else ok "every rehearsal signature is ad-hoc ('-', --timestamp=none), no keychain"; fi
grep -E '^codesign .*--sign ' "$LOG" | grep -q -- '--deep' && bad "rehearsal signed with --deep" ||
    ok "rehearsal never signs with --deep"
[ "$(grep -cE '^codesign .*--sign .*--options runtime' "$LOG")" = "$(grep -cE '^codesign .*--sign ' "$LOG")" ] &&
    ok "rehearsal: every signature has the hardened runtime" || bad "rehearsal: a signature without --options runtime"
last_sign=$(grep -E '^codesign .*--sign ' "$LOG" | tail -1)
case "$last_sign" in
    *"--entitlements $ENT "*/Notepatra.app) ok "rehearsal signs the app copy last, with the Developer ID entitlements" ;;
    *) bad "rehearsal: last signature is not the app with $ENT: $last_sign" ;;
esac
[ "$(grep -cE '^codesign .*--entitlements' "$LOG")" = 1 ] && ok "rehearsal: entitlements only on the app" ||
    bad "rehearsal: entitlements on more than the app"
grep -qE '^codesign --verify --deep --strict .*/Notepatra.app$' "$LOG" && ok "rehearsal runs codesign --verify --deep --strict on the copy" ||
    bad "rehearsal did not verify --deep --strict"
if grep -E '^codesign ' "$LOG" | grep -qF "$WORK/r-r-pr/"; then
    bad "rehearsal touched the original app"; grep -F "$WORK/r-r-pr/" "$LOG" | head -3
else ok "rehearsal never runs codesign on the original app"; fi
cmp -s "$WORK/r-r-pr.before" "$WORK/r-r-pr.after" && ok "original app unchanged (tree + bytes)" ||
    bad "original app changed by the rehearsal"
grep -qE '^(security|notarytool|stapler) ' "$LOG" && bad "rehearsal touched keychain or notary service" ||
    ok "rehearsal never calls security, notarytool or stapler"
no_secret_in "$WORK/r-pr.out" && ok "rehearsal prints no secret value" || bad "rehearsal printed a secret"
no_leftovers r-pr && ok "rehearsal leaves nothing in RUNNER_TEMP" || bad "rehearsal left files in RUNNER_TEMP"
clear_secrets

rrun r-fail-pr pull_request refs/pull/7/merge FAKE_VERIFY_RC=1
[ "$(rc_of r-fail-pr)" != 0 ] && out_has r-fail-pr "rehearsal: FAIL" &&
    ok "verify failure on a PR -> rehearsal fails the job" || { bad "rehearsal failure on a PR not fatal"; show r-fail-pr; }
rrun r-fail-main push refs/heads/main FAKE_CODESIGN_FAIL=1
[ "$(rc_of r-fail-main)" != 0 ] && out_has r-fail-main "rehearsal: FAIL" &&
    ok "signing failure on a main push -> rehearsal fails the job" || { bad "rehearsal signing failure on main not fatal"; show r-fail-main; }
rrun r-fail-dispatch workflow_dispatch refs/heads/main FAKE_VERIFY_RC=1
[ "$(rc_of r-fail-dispatch)" != 0 ] && ok "verify failure on a manual run -> fatal" ||
    { bad "rehearsal failure on a manual run not fatal"; show r-fail-dispatch; }
rrun r-noruntime pull_request refs/pull/7/merge FAKE_DISPLAY=devid-noruntime
[ "$(rc_of r-noruntime)" != 0 ] && ok "copy without the hardened runtime flag -> rehearsal fails" ||
    { bad "rehearsal accepted a copy without the runtime flag"; show r-noruntime; }
rrun r-fail-tag push refs/tags/v0.1.999 FAKE_VERIFY_RC=1
[ "$(rc_of r-fail-tag)" = 0 ] && out_has r-fail-tag "::warning::the ad-hoc signing rehearsal failed" &&
    ok "verify failure on a tag push -> warning annotation only" || { bad "rehearsal on a tag push"; show r-fail-tag; }
for n in r-fail-pr r-fail-main r-fail-dispatch r-noruntime r-fail-tag; do
    cmp -s "$WORK/r-$n.before" "$WORK/r-$n.after" || bad "$n: original app changed by a failing rehearsal"
    no_leftovers "$n" || bad "$n: failing rehearsal left files in RUNNER_TEMP"
done

echo ""
echo "=== dmg: happy path (strict) ==="
reset_state
mkdir -p "$WORK/b1"
mk_app "$WORK/b1"
APP="$WORK/b1/Notepatra.app"
echo "old ad-hoc dmg" >"$WORK/b1/Notepatra.dmg"
set_secrets
NOTARIZE_STRICT=true run d-ok dmg --app "$APP" --dmg "$WORK/b1/Notepatra.dmg" \
    --dmg-identifier com.notepatra.editor.dmg --entitlements "$ENT"
cp "$LOG" "$WORK/d-ok.log"
if [ "$(rc_of d-ok)" = 0 ]; then ok "dmg exits 0"; else bad "dmg failed"; show d-ok 25; fi
before "security create-keychain" "security import" && before "security import" "security set-key-partition-list" &&
    before "security set-key-partition-list" "--sign ABCDEF0123" &&
    [ "$(last_line_of "security delete-keychain")" -gt "$(last_line_of "--sign ABCDEF0123")" ] &&
    ok "keychain: create -> import -> partition list -> sign -> delete" || bad "keychain lifecycle order wrong"
[ "$(grep -c "security delete-keychain" "$LOG")" = 1 ] && ok "temporary keychain deleted exactly once" || bad "keychain not deleted (or twice)"
signs=$(grep -E "^codesign .*--sign " "$LOG")
if printf '%s\n' "$signs" | grep -q -- '--deep'; then bad "a signing call used --deep"; else ok "no signing call uses --deep"; fi
if printf '%s\n' "$signs" | grep -vE -- '--sign ABCDEF0123456789ABCDEF0123456789ABCDEF01 .*--keychain [^ ]*signing\.keychain-db ' | grep -q .; then
    bad "a signing call did not use the identity hash + --keychain"
else ok "every signature uses the find-identity hash and the temporary keychain"; fi
printf '%s\n' "$signs" | grep -v -- '--timestamp' | grep -q . && bad "a signing call lacks --timestamp" || ok "every signature has --timestamp"
ent_lines=$(printf '%s\n' "$signs" | grep -c -- '--entitlements')
app_line=$(printf '%s\n' "$signs" | grep -- "--entitlements" | head -1)
if [ "$ent_lines" = 1 ] && case "$app_line" in *"--options runtime --entitlements $ENT $APP") true ;; *) false ;; esac; then
    ok "entitlements + hardened runtime on the app only"
else bad "entitlements on the wrong code ($ent_lines call(s)): $app_line"; fi
grep -qxF "$APP/Contents/MacOS/Notepatra" "$STATE/signed" && bad "main executable signed loose (should be signed with the bundle)" || ok "main executable not signed loose"
grep -qxF "$APP/Contents/Frameworks/QtCore.framework/Versions/5/QtCore" "$STATE/signed" && bad "framework binary signed loose" || ok "framework binary signed via its framework"
for f in Contents/MacOS/libduckdb.dylib Contents/PlugIns/platforms/libqcocoa.dylib \
    Contents/Frameworks/libqscintilla2_qt5.15.dylib Contents/Frameworks/QtCore.framework \
    Contents/Frameworks/Helper.app; do
    grep -qxF "$APP/$f" "$STATE/signed" || bad "not signed: $f"
done
ok "libduckdb, Qt plugin, QScintilla, framework and nested helper app all signed"
s_plugin=$(grep -nxF "$APP/Contents/PlugIns/platforms/libqcocoa.dylib" "$STATE/signed" | cut -d: -f1)
s_fw=$(grep -nxF "$APP/Contents/Frameworks/QtCore.framework" "$STATE/signed" | cut -d: -f1)
s_app=$(grep -nxF "$APP" "$STATE/signed" | cut -d: -f1)
[ -n "$s_plugin" ] && [ -n "$s_fw" ] && [ -n "$s_app" ] && [ "$s_plugin" -lt "$s_fw" ] && [ "$s_fw" -lt "$s_app" ] &&
    ok "inside-out: loose code, then bundles, then the app" || bad "signing order is not inside-out"
s_inner=$(grep -nxF "$APP/Contents/Frameworks/Helper.app/Contents/Frameworks/Inner.framework" "$STATE/signed" | cut -d: -f1)
s_helper=$(grep -nxF "$APP/Contents/Frameworks/Helper.app" "$STATE/signed" | cut -d: -f1)
[ -n "$s_inner" ] && [ -n "$s_helper" ] && [ "$s_inner" -lt "$s_helper" ] &&
    ok "nested bundles deepest first (framework inside a helper app before the helper)" || bad "nested bundle order wrong"
[ ! -e "$APP/Contents/Frameworks/QtCore.framework/QtCore.prl" ] && [ ! -e "$APP/Contents/Frameworks/QtCore.framework/Headers" ] &&
    [ ! -e "$APP/Contents/Frameworks/QtCore.framework/Versions/5/Headers" ] && [ -e "$APP/Contents/Frameworks/QtCore.framework/Versions/5/QtCore" ] &&
    ok "framework root scrubbed of *.prl and Headers, binary kept" || bad "framework root scrub wrong"
DMG="$WORK/b1/Notepatra.dmg"
grep -q '^FAKEDMG ' "$DMG" && ok "DMG rebuilt from the signed app" || bad "DMG was not rebuilt"
before "hdiutil verify" "notarytool submit" && grep -qF -- "--timestamp -i com.notepatra.editor.dmg $DMG" "$LOG" &&
    before "-i com.notepatra.editor.dmg $DMG" "notarytool submit $DMG" &&
    before "notarytool submit $DMG" "stapler staple $DMG" && before "stapler staple $DMG" "stapler validate $DMG" &&
    ok "DMG: create -> verify -> sign (-i) -> submit -> staple -> validate" || bad "DMG pipeline order wrong"
grep -qF "notarytool submit $DMG keyfile=yes kid=$FAKE_KEY_ID issuer-set=yes timeout=yes" "$LOG" &&
    ok "notarytool got the decoded .p8, key ID and issuer" || bad "notarytool credentials not passed correctly"
grep -qF "notarytool log 00000000-aaaa-bbbb-cccc-selftest0001" "$LOG" && ok "notarization log fetched even on success" || bad "log not fetched"
grep -qF "spctl -a -t open --context context:primary-signature -v $DMG" "$LOG" && ok "Gatekeeper assessment of the stapled DMG" || bad "no spctl on the DMG"
[ "$(grep -c '^closure ' "$LOG")" -ge 2 ] && ok "closure check on the signed app and the staged copy" || bad "closure check not run twice"
no_leftovers d-ok && ok "no keychain or decoded secret left in RUNNER_TEMP" || { bad "leftovers in RUNNER_TEMP"; ls -laR "$WORK/rt-d-ok" | head; }
leftfiles=$(find "$WORK/b1" -type f)
# shellcheck disable=SC2086
no_secret_in "$WORK/d-ok.out" $leftfiles && ok "no secret value in output or in the bundle/DMG" || bad "a secret value leaked"

echo ""
echo "=== dmg: failure paths ==="
dmg_case() { # NAME [VAR=VALUE...] -> runs a fresh bundle through dmg
    local name="$1"
    shift
    reset_state
    rm -rf "$WORK/$name-b"
    mkdir -p "$WORK/$name-b"
    mk_app "$WORK/$name-b"
    env "$@" bash -c 'RUNNER_TEMP="$0" bash "$1" dmg --app "$2" --dmg "$3" --dmg-identifier com.notepatra.editor.dmg --entitlements "$4"' \
        "$WORK/rt-$name" "$SCRIPT" "$WORK/$name-b/Notepatra.app" "$WORK/$name-b/Notepatra.dmg" "$ENT" \
        >"$WORK/$name.out" 2>&1 </dev/null
    echo $? >"$WORK/$name.rc"
    cp "$LOG" "$WORK/$name.log"
}
mkdir -p "$WORK/rt-d-invalid" "$WORK/rt-d-invalid-ns" "$WORK/rt-d-import" "$WORK/rt-d-id0" "$WORK/rt-d-id2" "$WORK/rt-d-staple" "$WORK/rt-d-nosec"
dmg_case d-invalid NOTARIZE_STRICT=true FAKE_NOTARY_STATUS=Invalid
if [ "$(rc_of d-invalid)" != 0 ] && grep -qF "notarytool log" "$WORK/d-invalid.log" &&
    ! grep -qF "stapler staple" "$WORK/d-invalid.log" && grep -qF "security delete-keychain" "$WORK/d-invalid.log" && no_leftovers d-invalid; then
    ok "strict + Invalid -> fails, log printed, no staple, keychain + secrets cleaned up"
else bad "strict + Invalid handled wrong"; show d-invalid; fi
dmg_case d-invalid-ns NOTARIZE_STRICT=false FAKE_NOTARY_STATUS=Invalid
[ "$(rc_of d-invalid-ns)" = 0 ] && out_has d-invalid-ns "NOT notarized" && ! grep -qF "stapler staple" "$WORK/d-invalid-ns.log" &&
    ok "non-strict + Invalid -> warning, signed-not-notarized DMG, exit 0" || { bad "non-strict Invalid handled wrong"; show d-invalid-ns; }
dmg_case d-staple NOTARIZE_STRICT=true FAKE_STAPLE_FAIL=1
[ "$(rc_of d-staple)" != 0 ] && [ "$(grep -c 'stapler staple' "$WORK/d-staple.log")" = 3 ] && no_leftovers d-staple &&
    ok "strict + stapling fails 3x -> job fails" || { bad "staple failure handled wrong"; show d-staple; }
dmg_case d-import FAKE_IMPORT_FAIL=1
[ "$(rc_of d-import)" != 0 ] && out_has d-import "PBE-SHA1-3DES" && grep -qF "security delete-keychain" "$WORK/d-import.log" &&
    ! grep -qF -- "--sign " "$WORK/d-import.log" && no_leftovers d-import &&
    ok "bad .p12 import -> fails with the OpenSSL-flags hint, nothing signed, keychain deleted" || { bad "import failure handled wrong"; show d-import; }
dmg_case d-id0 FAKE_IDENTITIES=0
[ "$(rc_of d-id0)" != 0 ] && out_has d-id0 "found 0" && no_leftovers d-id0 && ok "no Developer ID identity -> fails" || { bad "0 identities not caught"; show d-id0; }
dmg_case d-id2 FAKE_IDENTITIES=2
[ "$(rc_of d-id2)" != 0 ] && out_has d-id2 "found 2" && ok "two Developer ID identities -> fails (ambiguous)" || { bad "2 identities not caught"; show d-id2; }
clear_secrets
dmg_case d-nosec
[ "$(rc_of d-nosec)" != 0 ] && out_has d-nosec "is not set" && ! grep -qF "security create-keychain" "$WORK/d-nosec.log" &&
    ok "dmg without secrets -> refuses before touching a keychain" || { bad "dmg ran without secrets"; show d-nosec; }
set_secrets
# shellcheck disable=SC2046
no_secret_in $(ls "$WORK"/d-*.out) && ok "no failure path prints a secret value" || bad "a failure path printed a secret"

echo ""
echo "=== verify ==="
reset_state
mkdir -p "$WORK/v"
mk_app "$WORK/v"
mkdir -p "$WORK/v/src/Notepatra"
cp -R "$WORK/v/Notepatra.app" "$WORK/v/src/Notepatra/"
echo "FAKEDMG $WORK/v/src/Notepatra" >"$WORK/v/x.dmg"
vrun() { # NAME VAR=VALUE... -- ARGS
    local name="$1"
    shift
    local envs=()
    while [ "$1" != -- ]; do envs+=("$1"); shift; done
    shift
    mkdir -p "$WORK/rt-$name"
    : >"$STATE/stapled"
    env ${envs[@]+"${envs[@]}"} RUNNER_TEMP="$WORK/rt-$name" bash "$SCRIPT" verify "$@" >"$WORK/$name.out" 2>&1 </dev/null
    echo $? >"$WORK/$name.rc"
}
vrun v-adhoc FAKE_DISPLAY=adhoc -- --mode adhoc --dmg "$WORK/v/x.dmg"
[ "$(rc_of v-adhoc)" = 0 ] && out_has v-adhoc "state matches mode adhoc" && ok "ad-hoc DMG passes in adhoc mode" || { bad "ad-hoc DMG rejected in adhoc mode"; show v-adhoc; }
vrun v-regress FAKE_DISPLAY=adhoc -- --mode developer-id --dmg "$WORK/v/x.dmg"
[ "$(rc_of v-regress)" != 0 ] && out_has v-regress "not signed with a Developer ID" &&
    ok "ad-hoc DMG FAILS in developer-id mode (regression to ad-hoc is caught)" || { bad "ad-hoc DMG passed as developer-id"; show v-regress; }
vrun v-devid-adhocmode FAKE_DISPLAY=devid -- --mode adhoc --dmg "$WORK/v/x.dmg"
[ "$(rc_of v-devid-adhocmode)" != 0 ] && ok "Developer ID DMG fails in adhoc mode (mode and artefact must agree)" || { bad "mode mismatch not caught"; show v-devid-adhocmode; }
vrun v-notarized FAKE_DISPLAY=devid FAKE_STAPLED=1 FAKE_SPCTL=accept -- --mode developer-id --require-notarized --dmg "$WORK/v/x.dmg"
[ "$(rc_of v-notarized)" = 0 ] && ok "signed + stapled + Gatekeeper-accepted DMG passes --require-notarized" || { bad "notarized DMG rejected"; show v-notarized; }
vrun v-unstapled FAKE_DISPLAY=devid -- --mode developer-id --require-notarized --dmg "$WORK/v/x.dmg"
[ "$(rc_of v-unstapled)" != 0 ] && out_has v-unstapled "no valid stapled notarization ticket" &&
    ok "--require-notarized fails without a stapled ticket" || { bad "unstapled DMG passed on a tag"; show v-unstapled; }
vrun v-unstapled-branch FAKE_DISPLAY=devid -- --mode developer-id --dmg "$WORK/v/x.dmg"
[ "$(rc_of v-unstapled-branch)" = 0 ] && out_has v-unstapled-branch "NOT notarized" &&
    ok "branch build: signed-not-notarized DMG passes with a warning" || { bad "branch unstapled handled wrong"; show v-unstapled-branch; }
vrun v-gk-reject FAKE_DISPLAY=devid FAKE_STAPLED=1 FAKE_SPCTL=reject -- --mode developer-id --require-notarized --dmg "$WORK/v/x.dmg"
[ "$(rc_of v-gk-reject)" != 0 ] && ok "Gatekeeper rejection fails --require-notarized" || { bad "Gatekeeper rejection ignored"; show v-gk-reject; }
vrun v-noruntime FAKE_DISPLAY=devid-noruntime FAKE_STAPLED=1 -- --mode developer-id --dmg "$WORK/v/x.dmg"
[ "$(rc_of v-noruntime)" != 0 ] && out_has v-noruntime "hardened runtime" && ok "missing hardened runtime fails" || { bad "missing runtime passed"; show v-noruntime; }
[ ! -s "$STATE/mounted" ] && ok "every verify run detached its mount" || bad "a mount was left attached"
mk_macho "$WORK/v/notepatra-mcp"
vrun v-bin FAKE_DISPLAY=adhoc -- --mode developer-id --binary "$WORK/v/notepatra-mcp"
[ "$(rc_of v-bin)" != 0 ] && ok "ad-hoc sidecar binary fails in developer-id mode" || { bad "ad-hoc binary passed"; show v-bin; }
vrun v-bin-ok FAKE_DISPLAY=devid -- --mode developer-id --binary "$WORK/v/notepatra-mcp"
[ "$(rc_of v-bin-ok)" = 0 ] && ok "Developer ID sidecar binary passes" || { bad "devid binary rejected"; show v-bin-ok; }
vrun v-badmode -- --mode sometimes --dmg "$WORK/v/x.dmg"
[ "$(rc_of v-badmode)" != 0 ] && ok "unknown --mode rejected" || bad "unknown --mode accepted"

echo ""
echo "=== binaries ==="
reset_state
mk_macho "$WORK/bin/notepatra-mcp"
mk_macho "$WORK/bin/notepatra-mcp-universal"
mkdir -p "$WORK/rt-b-ok" "$WORK/rt-b-bad"
NOTARIZE_STRICT=true run b-ok binaries --identifier com.notepatra.mcp "$WORK/bin/notepatra-mcp" "$WORK/bin/notepatra-mcp-universal"
if [ "$(rc_of b-ok)" = 0 ] && [ "$(grep -c -- '--options runtime -i com.notepatra.mcp' "$LOG")" = 2 ] &&
    grep -qF "ditto zip" "$LOG" && grep -q "notarytool submit .*binaries.zip keyfile=yes" "$LOG" &&
    grep -qF "security delete-keychain" "$LOG" && ! grep -qF "stapler" "$LOG" && no_leftovers b-ok; then
    ok "both sidecar binaries signed (-i, runtime), zipped, notarized, never stapled"
else bad "binaries path wrong"; show b-ok 20; fi
echo "not a binary" >"$WORK/bin/readme.txt"
run b-bad binaries --identifier com.notepatra.mcp "$WORK/bin/readme.txt"
[ "$(rc_of b-bad)" != 0 ] && ok "non-Mach-O input rejected" || bad "non-Mach-O input accepted"
no_secret_in "$WORK/b-ok.out" && ok "binaries output has no secret value" || bad "binaries leaked a secret"
clear_secrets

echo ""
echo "=== entitlements ==="
ADHOC_ENT="$REPO/resources/entitlements.plist"
keys_of() { sed -n 's/.*<key>\(.*\)<\/key>.*/\1/p' "$1" | sort; }
if grep -q '<!--' "$ENT"; then bad "developer-id entitlements contain a comment (AMFI rejects it)"; else ok "developer-id entitlements: no comments"; fi
if [ "$(grep -c '<key>' "$ENT")" = "$(grep -c '<true/>' "$ENT")" ] && ! grep -q '<false/>' "$ENT"; then
    ok "developer-id entitlements: every value is <true/>"
else bad "developer-id entitlements: a value is not <true/>"; fi
extra=$(comm -23 <(keys_of "$ENT") <(keys_of "$ADHOC_ENT"))
[ -z "$extra" ] && ok "developer-id entitlements are a subset of the ad-hoc set" || bad "developer-id grants keys the ad-hoc build never had: $extra"
if command -v python3 >/dev/null; then
    python3 -I -c 'import plistlib,sys; plistlib.load(open(sys.argv[1],"rb"))' "$ENT" &&
        ok "developer-id entitlements parse as a plist" || bad "developer-id entitlements do not parse"
fi

echo ""
echo "self-test: $pass passed, $fail failed"
[ "$fail" = 0 ]
