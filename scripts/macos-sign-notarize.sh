#!/usr/bin/env bash
# macos-sign-notarize.sh — Developer ID signing + notarization for the macOS
# DMGs and the MCP sidecar binaries, used by build.yml's build-macos-arm job.
#
#   bash scripts/macos-sign-notarize.sh mode
#   bash scripts/macos-sign-notarize.sh rehearse --entitlements E.plist A.app...
#   bash scripts/macos-sign-notarize.sh dmg --app A.app --dmg out.dmg \
#        --dmg-identifier ID --entitlements E.plist [--volname NAME]
#   bash scripts/macos-sign-notarize.sh binaries --identifier ID FILE...
#   bash scripts/macos-sign-notarize.sh verify --mode adhoc|developer-id \
#        [--require-notarized] [--dmg D]... [--binary B]...
#
# mode      Decides the signing mode from the event and from WHICH of the
#           five secrets are set (never their values), and prints one log line
#           saying which mode runs and why. Developer ID is only possible on a
#           v* tag push (GITHUB_EVENT_NAME=push, GITHUB_REF=refs/tags/v*) or a
#           manual run (workflow_dispatch, the pre-tag rehearsal). Any other
#           event (pull_request, branch push) is adhoc even with all five
#           secrets present. On a tag push or manual run: all five set ->
#           developer-id; none set -> adhoc (forks, and this repo until the
#           owner adds them: the job does exactly what it did before this
#           script existed); some but not all -> error (a half-configured repo
#           must not silently ship ad-hoc). A tag push with
#           MACOS_REQUIRE_NOTARIZATION=true and no secrets is an error too.
#           Writes mode=, strict= (true in developer-id mode: any notarization
#           failure fails the job) and release= (true on a v* tag push) to
#           $GITHUB_OUTPUT when set.
# rehearse  Every build, any mode. Copies each .app to a temp dir and runs the
#           same inside-out signing as dmg on the copy with the ad-hoc
#           identity "-" (hardened runtime, Developer ID entitlements, no
#           timestamp), then codesign --verify --deep --strict. Proves the
#           bundle STRUCTURE signs cleanly; cannot prove the identity, the
#           timestamp server, notarization or stapling. The shipped .app and
#           DMG are never touched. Failure exits 1, except on a v* tag push,
#           where it is a warning annotation.
# dmg       developer-id only. Re-signs the .app inside-out with the Developer
#           ID identity (hardened runtime, secure timestamp, no --deep),
#           verifies it, rebuilds the DMG from it, signs the DMG, notarizes it
#           (notarytool --wait), staples the ticket to the DMG and validates.
# binaries  developer-id only. Signs bare Mach-O command-line tools (the MCP
#           sidecar) and notarizes them inside a zip. A bare binary cannot be
#           stapled: Gatekeeper fetches its ticket online.
# verify    Checks the artefacts that will be uploaded are in the state the
#           mode promises. adhoc: the app inside the DMG is ad-hoc signed and
#           its signature verifies (today's bar). developer-id: Developer ID
#           authority, Team ID, secure timestamp and hardened runtime on the
#           app and the DMG; with --require-notarized (strict developer-id runs) the DMG's
#           stapled ticket validates and Gatekeeper accepts both the DMG and
#           the app as "Notarized Developer ID". A build that regressed to
#           ad-hoc while the secrets are set fails here.
#
# Secrets (environment only; never echoed, never written into the workspace;
# the files decoded from them live in a mode-700 temp dir that an EXIT trap
# deletes together with the temporary keychain):
#   MACOS_DEVELOPER_ID_P12_BASE64    base64 of the Developer ID Application .p12
#   MACOS_DEVELOPER_ID_P12_PASSWORD  its password
#   APPLE_API_KEY_P8_BASE64          base64 of the App Store Connect API key .p8
#   APPLE_API_KEY_ID, APPLE_API_ISSUER_ID
# Other environment:
#   NOTARIZE_STRICT   true (default) = any notarization/stapling failure exits
#                     non-zero; false = warn and leave a Developer-ID-signed,
#                     un-notarized artefact. CI passes the mode step's strict
#                     output, which is true whenever developer-id runs.
#   NOTARY_TIMEOUT    notarytool --wait timeout (default 45m).
#   NS_CLOSURE_SH     closure checker (default scripts/macos-bundle-closure.sh).
#   NS_RETRY_SLEEP=0  no pause between retries (self-test only).
#
# The signing identity and Team ID are read from the imported certificate
# (security find-identity -v -p codesigning), never hard-coded. Signing uses
# the identity's SHA-1 hash and --keychain, so no other keychain can supply it.
#
# Apple references this follows (fetched 2026-12-05):
#   developer.apple.com/documentation/xcode/creating-distribution-signed-code-for-the-mac
#     (sign inside-out, entitlements only on main executables, --timestamp,
#      -o runtime, "Don't pass the --deep option to codesign when you sign")
#   developer.apple.com/documentation/xcode/packaging-mac-software-for-distribution
#     (codesign --timestamp -i ID on the DMG; with nested containers "only
#      notarize the outermost container"; staple the DMG)
#   developer.apple.com/documentation/security/customizing-the-notarization-workflow
#     (notarytool submit --wait, notarytool log, stapler; no stapling of
#      standalone binaries or zips)
#   developer.apple.com/documentation/security/resolving-common-notarization-issues
#     (codesign -vvv --deep --strict, spctl --assess --type exec)
#
# Portability: macOS ships bash 3.2 (no associative arrays, no mapfile, empty
# "${a[@]}" is an error under set -u). scripts/test-macos-sign-notarize.sh runs
# this file on Linux and on the macOS runner with every Apple tool stubbed.
set -uo pipefail

NS_SECRET_NAMES="MACOS_DEVELOPER_ID_P12_BASE64 MACOS_DEVELOPER_ID_P12_PASSWORD APPLE_API_KEY_P8_BASE64 APPLE_API_KEY_ID APPLE_API_ISSUER_ID"
NS_HERE=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd -P)
NS_WORK=""
NS_KC=""
NS_MOUNTS=""
NS_MNT=""
NS_APP_IN=""
NS_ROOT_PARENT=""
NS_IDENTITY=""
NS_TEAM=""
NS_KEYID=""
NS_ISSUER=""
NS_P8=""

ns_die() {
    echo "::error::macos-sign-notarize: $*" >&2
    exit 1
}
ns_note() { echo "macos-sign-notarize: $*"; }

# Retry pause; NS_RETRY_SLEEP=0 (the self-test) skips the wait.
ns_pause() { [ "${NS_RETRY_SLEEP:-1}" = 0 ] || sleep "$1"; }

ns_is_true() {
    case "${1:-}" in true | TRUE | True | 1 | yes) return 0 ;; *) return 1 ;; esac
}

# ── cleanup: always delete the keychain, the decoded secrets, any mount ────
ns_cleanup() {
    local m
    for m in $NS_MOUNTS; do
        hdiutil detach "$m" -force >/dev/null 2>&1 || true
    done
    if [ -n "$NS_KC" ]; then
        if security delete-keychain "$NS_KC" >/dev/null 2>&1; then
            echo "macos-sign-notarize: temporary keychain deleted"
        else
            echo "::warning::macos-sign-notarize: could not delete the temporary keychain"
        fi
        NS_KC=""
    fi
    if [ -n "$NS_WORK" ]; then
        rm -rf "$NS_WORK"
        NS_WORK=""
    fi
}
trap ns_cleanup EXIT
trap 'exit 130' INT TERM

ns_workdir() {
    [ -n "$NS_WORK" ] && return 0
    local base="${RUNNER_TEMP:-${TMPDIR:-/tmp}}"
    NS_WORK=$(mktemp -d "${base%/}/np-sign.XXXXXX") || ns_die "mktemp failed"
    chmod 700 "$NS_WORK" || ns_die "chmod 700 on the work dir failed"
}

# ns_decode_b64 VARNAME OUTFILE — decode a base64 secret into a 0600 file.
# Whitespace and newlines are stripped first (Linux `base64` wraps at 76).
ns_decode_b64() {
    local name="$1" out="$2" val
    eval "val=\${$name-}"
    (umask 077 && printf '%s' "$val" | tr -d ' \t\r\n' | base64 --decode >"$out") ||
        ns_die "$name is not valid base64"
    [ -s "$out" ] || ns_die "$name decoded to an empty file"
}

ns_trim_var() { # VARNAME -> value without whitespace
    local v
    eval "v=\${$1-}"
    printf '%s' "$v" | tr -d ' \t\r\n'
}

# ── mode ──────────────────────────────────────────────────────────────────
# ns_run_kind: "release" (a v* tag push), "manual" (workflow_dispatch, any ref)
# or "other" (pull_request, branch push, unknown). Only release and manual
# runs may use the Developer ID secrets.
ns_run_kind() {
    case "${GITHUB_EVENT_NAME:-}" in
        workflow_dispatch) echo manual ;;
        push) case "${GITHUB_REF:-}" in refs/tags/v*) echo release ;; *) echo other ;; esac ;;
        *) echo other ;;
    esac
}

ns_cmd_mode() {
    local n set=0 missing="" mode strict=false release=false kind v
    local where="${GITHUB_EVENT_NAME:-unknown event} on ${GITHUB_REF:-unknown ref}"
    for n in $NS_SECRET_NAMES; do
        eval "v=\${$n-}"
        if [ -n "$v" ]; then set=$((set + 1)); else missing="$missing $n"; fi
    done
    v=""
    kind=$(ns_run_kind)
    [ "$kind" = release ] && release=true
    if [ "$kind" = other ]; then
        # Never Developer ID here, even when the secrets are present: a PR or
        # branch push must not submit to the notary service or touch the cert.
        mode=adhoc
        if [ "$set" -eq 5 ]; then
            echo "macOS signing mode: ad-hoc (Developer ID secrets are available, but this is $where; Developer ID signing runs only on v* tag pushes and manual workflow_dispatch runs). DMGs are ad-hoc signed and not notarized."
        else
            if [ "$set" -gt 0 ]; then
                echo "::warning::only $set of 5 macOS signing secrets are set (missing:$missing); a tag build would fail. Set all five or none; see MAINTAINING.md, 'macOS signing and notarization'"
            fi
            echo "macOS signing mode: ad-hoc (no Developer ID secrets in this run: fork, fork PR, Dependabot, or not configured; $where). DMGs are ad-hoc signed and not notarized, exactly as before."
        fi
    elif [ "$set" -eq 5 ]; then
        mode=developer-id
        strict=true
        if [ "$kind" = release ]; then
            echo "macOS signing mode: developer-id (all 5 secrets set; tag push $where: a signing, notarization or stapling failure fails this job)"
        else
            echo "macOS signing mode: developer-id (all 5 secrets set; manual run, $where: a rehearsal, a signing, notarization or stapling failure fails this job; the release job does not run)"
        fi
    elif [ "$set" -eq 0 ]; then
        mode=adhoc
        if [ "$release" = true ] && ns_is_true "${MACOS_REQUIRE_NOTARIZATION:-}"; then
            ns_die "tag build, MACOS_REQUIRE_NOTARIZATION=true, but no Developer ID secrets are available: refusing to build an ad-hoc release"
        fi
        echo "macOS signing mode: ad-hoc (no Developer ID secrets in this run: fork, fork PR, Dependabot, or not configured; $where). DMGs are ad-hoc signed and not notarized, exactly as before."
    else
        ns_die "only $set of 5 macOS signing secrets are set (missing:$missing). Set all five or none; see MAINTAINING.md, 'macOS signing and notarization'"
    fi
    if [ -n "${GITHUB_OUTPUT:-}" ]; then
        {
            echo "mode=$mode"
            echo "strict=$strict"
            echo "release=$release"
        } >>"$GITHUB_OUTPUT"
    fi
}

ns_require_all_secrets() {
    local n v
    for n in $NS_SECRET_NAMES; do
        eval "v=\${$n-}"
        [ -n "$v" ] || ns_die "$n is not set (this command runs only in developer-id mode)"
    done
    v=""
}

# ── rehearse: same signing code, ad-hoc identity, on a temp copy ──────────
ns_cmd_rehearse() {
    local ent="" app copy rc=0 fatal=true info n=0
    local -a apps=()
    while [ $# -gt 0 ]; do
        case "$1" in
            --entitlements) ent="${2:-}"; shift 2 ;;
            -*) ns_die "rehearse: unknown option $1" ;;
            *) apps+=("$1"); shift ;;
        esac
    done
    [ -f "$ent" ] || ns_die "rehearse: --entitlements file not found: $ent"
    [ "${#apps[@]}" -gt 0 ] || ns_die "rehearse: no .app given"
    [ "$(ns_run_kind)" = release ] && fatal=false
    ns_workdir
    NS_IDENTITY="-"
    echo "macOS signing rehearsal: ad-hoc identity '-', hardened runtime, $(basename "$ent"), no timestamp, on a temp copy (the shipped app and DMG are not touched)"
    echo "  It proves: every nested binary and bundle signs inside-out and the result passes codesign --verify --deep --strict."
    echo "  It cannot prove: the Developer ID identity, Apple's timestamp server, notarization or stapling."
    for app in "${apps[@]}"; do
        [ -d "$app" ] || ns_die "rehearse: not a directory: $app"
        n=$((n + 1))
        mkdir -p "$NS_WORK/rehearse.$n" || ns_die "mkdir failed"
        copy="$NS_WORK/rehearse.$n/$(basename "$app")"
        ditto "$app" "$copy" || ns_die "ditto $app failed"
        if (ns_sign_app "$copy" "$ent") &&
            codesign --verify --deep --strict --verbose=2 "$copy" &&
            info=$(codesign -dvv "$copy" 2>&1) &&
            printf '%s\n' "$info" | grep -q '^CodeDirectory .*flags=0x[0-9a-f]*([^)]*runtime'; then
            echo "macOS signing rehearsal: PASS $(basename "$app")"
        else
            rc=1
            echo "macOS signing rehearsal: FAIL $(basename "$app")"
        fi
    done
    if [ "$rc" != 0 ]; then
        if [ "$fatal" = true ]; then
            ns_die "the ad-hoc signing rehearsal failed: Developer ID signing of this bundle would fail the same way"
        fi
        echo "::warning::the ad-hoc signing rehearsal failed on this tag build; fix it before the next release (warning only on tag pushes)"
    fi
    return 0
}

# ── keychain + identity ───────────────────────────────────────────────────
ns_setup_signing() {
    local kcpw line count=0 old p8 keyid
    ns_require_all_secrets
    command -v security >/dev/null || ns_die "security(1) not found: this needs macOS"
    ns_workdir
    NS_KC="$NS_WORK/signing.keychain-db"
    kcpw=$(openssl rand -hex 32) || ns_die "openssl rand failed"
    [ -n "$kcpw" ] || ns_die "empty keychain password"

    ns_decode_b64 MACOS_DEVELOPER_ID_P12_BASE64 "$NS_WORK/cert.p12"
    security create-keychain -p "$kcpw" "$NS_KC" || ns_die "security create-keychain failed"
    security set-keychain-settings -lut 21600 "$NS_KC" || ns_die "security set-keychain-settings failed"
    security unlock-keychain -p "$kcpw" "$NS_KC" || ns_die "security unlock-keychain failed"
    if ! security import "$NS_WORK/cert.p12" -k "$NS_KC" -P "$MACOS_DEVELOPER_ID_P12_PASSWORD" \
        -f pkcs12 -T /usr/bin/codesign >/dev/null; then
        ns_die "security import of the .p12 failed: wrong MACOS_DEVELOPER_ID_P12_PASSWORD, or a .p12 written with OpenSSL 3 defaults (rebuild it with -keypbe PBE-SHA1-3DES -certpbe PBE-SHA1-3DES -macalg sha1, see MAINTAINING.md)"
    fi
    rm -f "$NS_WORK/cert.p12"
    # Lets codesign use the private key without a UI prompt.
    security set-key-partition-list -S apple-tool:,apple:,codesign: -s -k "$kcpw" "$NS_KC" >/dev/null ||
        ns_die "security set-key-partition-list failed"
    kcpw=""
    # Prepend the temporary keychain to the user search list (keeps login).
    old=$(security list-keychains -d user | sed -e 's/^[[:space:]]*"//' -e 's/"[[:space:]]*$//')
    set -- "$NS_KC"
    while IFS= read -r line; do
        [ -n "$line" ] && [ "$line" != "$NS_KC" ] && set -- "$@" "$line"
    done <<EOF
$old
EOF
    security list-keychains -d user -s "$@" || ns_die "security list-keychains -s failed"

    NS_IDENTITY=""
    NS_TEAM=""
    while IFS= read -r line; do
        case "$line" in
            *'"Developer ID Application: '*)
                count=$((count + 1))
                NS_IDENTITY=$(printf '%s\n' "$line" | awk '{print $2}')
                NS_TEAM=$(printf '%s\n' "$line" | sed -n 's/.*(\([A-Z0-9]\{10\}\))"[[:space:]]*$/\1/p')
                ;;
        esac
    done <<EOF
$(security find-identity -v -p codesigning "$NS_KC")
EOF
    [ "$count" -eq 1 ] || ns_die "expected exactly 1 valid 'Developer ID Application' identity in the .p12, found $count (expired, revoked, missing intermediate, or a different certificate type)"
    case "$NS_IDENTITY" in
        [0-9A-F][0-9A-F][0-9A-F][0-9A-F][0-9A-F][0-9A-F][0-9A-F][0-9A-F]*) ;;
        *) ns_die "could not read the identity hash from security find-identity" ;;
    esac
    [ -n "$NS_TEAM" ] || ns_die "could not read the Team ID from the identity name"
    ns_note "Developer ID Application identity ${NS_IDENTITY%"${NS_IDENTITY#????????}"}…, Team ID $NS_TEAM"
    ns_cert_expiry

    keyid=$(ns_trim_var APPLE_API_KEY_ID)
    NS_ISSUER=$(ns_trim_var APPLE_API_ISSUER_ID)
    case "$keyid" in
        '' | *[!A-Za-z0-9]*) ns_die "APPLE_API_KEY_ID must be the alphanumeric key ID shown in App Store Connect" ;;
    esac
    [ -n "$NS_ISSUER" ] || ns_die "APPLE_API_ISSUER_ID is empty after trimming whitespace"
    NS_KEYID="$keyid"
    p8="$NS_WORK/AuthKey_$keyid.p8"
    ns_decode_b64 APPLE_API_KEY_P8_BASE64 "$p8"
    grep -q 'BEGIN PRIVATE KEY' "$p8" || ns_die "APPLE_API_KEY_P8_BASE64 does not decode to a .p8 private key"
    NS_P8="$p8"
}

# Print the certificate's end date; warn when it is within 60 days.
ns_cert_expiry() {
    local pem="$NS_WORK/cert.pem" end
    if security find-certificate -a -c "Developer ID Application" -p "$NS_KC" >"$pem" 2>/dev/null &&
        end=$(openssl x509 -noout -enddate -in "$pem" 2>/dev/null); then
        ns_note "certificate ${end#notAfter=} (notAfter)"
        if ! openssl x509 -noout -checkend 5184000 -in "$pem" >/dev/null 2>&1; then
            echo "::warning::The Developer ID Application certificate expires within 60 days (${end#notAfter=}). Rotate it: MAINTAINING.md, 'macOS signing and notarization'."
        fi
    else
        echo "::warning::could not read the certificate end date"
    fi
    rm -f "$pem"
}

# ns_sign PATH [codesign args...] — Developer ID signature with a secure
# timestamp; retried because timestamp.apple.com is a network call.
ns_sign() {
    local target="$1" i
    shift
    for i in 1 2 3; do
        if [ "$NS_IDENTITY" = "-" ]; then
            # Ad-hoc rehearsal: no keychain, no timestamp server.
            if codesign --force --sign - --timestamp=none "$@" "$target"; then
                return 0
            fi
        elif codesign --force --sign "$NS_IDENTITY" --keychain "$NS_KC" --timestamp "$@" "$target"; then
            return 0
        fi
        echo "codesign failed on ${target#"$NS_ROOT_PARENT"/} (attempt $i of 3)"
        [ "$i" = 3 ] || ns_pause $((i * 5))
    done
    ns_die "codesign failed 3 times on $target"
}

# ── bundle walking ────────────────────────────────────────────────────────
ns_is_macho() {
    local magic
    magic=$(od -An -tx1 -N4 "$1" 2>/dev/null | tr -d ' \n')
    case "$magic" in
        cffaedfe | cefaedfe | feedfacf | feedface | cafebabe | cafebabf | bebafeca | bfbafeca) return 0 ;;
        *) return 1 ;;
    esac
}

# CFBundleExecutable from an XML Info.plist ('' if absent).
ns_bundle_exe() {
    [ -f "$1" ] || return 0
    awk '
        /<key>CFBundleExecutable<\/key>/ { want = 1 }
        want && /<string>/ {
            s = $0
            sub(/.*<key>CFBundleExecutable<\/key>/, "", s)
            if (s ~ /<string>/) { sub(/.*<string>/, "", s); sub(/<\/string>.*/, "", s); print s; exit }
        }
    ' "$1"
}

ns_is_bundle_dir() {
    case "$1" in
        *.framework | *.app | *.appex | *.xpc | *.bundle | *.plugin) return 0 ;;
        *) return 1 ;;
    esac
}

# True if FILE is the main binary of an enclosing nested bundle (signed when
# that bundle is signed) or of the top-level app.
ns_is_bundle_main() {
    local f="$1" name dir up exe
    name="${f##*/}"
    dir="${f%/*}"
    case "$f" in
        */"$name".framework/Versions/*/"$name") return 0 ;;
    esac
    if [ "${dir##*/}" = MacOS ]; then
        up="${dir%/*}"
        if [ "${up##*/}" = Contents ]; then
            exe=$(ns_bundle_exe "$up/Info.plist")
            [ -n "$exe" ] && [ "$exe" = "$name" ] && return 0
        fi
    fi
    return 1
}

# Files a Developer ID signature cannot seal at a framework's root (Homebrew
# Qt frameworks copied with `cp -R` carry *.prl and Headers): build-time only.
ns_scrub_framework_roots() {
    local app="$1" fw e
    while IFS= read -r fw; do
        [ -n "$fw" ] || continue
        for e in "$fw"/*.prl "$fw"/Headers "$fw"/Versions/*/Headers; do
            if [ -e "$e" ] || [ -L "$e" ]; then
                rm -rf "$e" || ns_die "could not remove $e"
                ns_note "removed build-time file ${e#"$app"/}"
            fi
        done
    done <<EOF
$(find "$app/Contents" -type d -name '*.framework' 2>/dev/null)
EOF
}

ns_sign_app() {
    local app="$1" ent="$2" f d n
    NS_ROOT_PARENT="${app%/*}"
    ns_scrub_framework_roots "$app"
    : >"$NS_WORK/loose"
    : >"$NS_WORK/bundles"
    find "$app/Contents" -type f ! -path '*.dSYM/*' >"$NS_WORK/files" || ns_die "find failed under $app"
    while IFS= read -r f; do
        ns_is_macho "$f" || continue
        ns_is_bundle_main "$f" && continue
        printf '%s\n' "$f" >>"$NS_WORK/loose"
    done <"$NS_WORK/files"
    find "$app/Contents" -type d >"$NS_WORK/dirs" || ns_die "find failed under $app"
    while IFS= read -r d; do
        ns_is_bundle_dir "$d" || continue
        n=$(printf '%s\n' "$d" | awk -F/ '{print NF}')
        printf '%s\t%s\n' "$n" "$d" >>"$NS_WORK/bundles"
    done <"$NS_WORK/dirs"

    ns_note "signing $(wc -l <"$NS_WORK/loose" | tr -d ' ') loose Mach-O file(s), $(wc -l <"$NS_WORK/bundles" | tr -d ' ') nested bundle(s), then the app"
    # 1. Loose code (dylibs, Qt plugins, libduckdb, helper tools): libraries
    #    get no entitlements (Apple: never on library code).
    while IFS= read -r f; do
        ns_sign "$f" --options runtime </dev/null
    done <"$NS_WORK/loose"
    # 2. Nested bundles, deepest first (frameworks, helper apps). Read from a
    #    file, not a pipe: no signing state may live in a subshell.
    sort -t "$(printf '\t')" -k1,1nr "$NS_WORK/bundles" >"$NS_WORK/bundles.sorted" || ns_die "sort failed"
    while IFS="$(printf '\t')" read -r n d; do
        ns_sign "$d" --options runtime </dev/null
    done <"$NS_WORK/bundles.sorted"
    # 3. The app itself, last, with the hardened runtime and its entitlements.
    ns_sign "$app" --options runtime --entitlements "$ent"
}

ns_verify_app_signature() {
    local app="$1" info
    codesign --verify --deep --strict --verbose=2 "$app" || ns_die "codesign --verify --deep --strict failed on $app"
    info=$(codesign -dvv "$app" 2>&1) || ns_die "codesign -dvv failed on $app"
    printf '%s\n' "$info" | grep -E '^(Identifier|Authority|TeamIdentifier|Timestamp|CodeDirectory)' || true
    ns_check_devid_info "$app" "$info" runtime || exit 1
    echo "entitlements of $(basename "$app"):"
    codesign -d --entitlements - --xml "$app" 2>/dev/null | grep -o 'com\.apple\.[a-z.-]*' || true
}

# ns_check_devid_info LABEL CODESIGN_DVV_OUTPUT [runtime] — 0 if Developer ID.
ns_check_devid_info() {
    local label="$1" info="$2" want_runtime="${3:-}" bad=0
    printf '%s\n' "$info" | grep -q '^Authority=Developer ID Application: ' ||
        { echo "::error::$label is not signed with a Developer ID Application certificate"; bad=1; }
    if printf '%s\n' "$info" | grep -q '^TeamIdentifier=not set' ||
        ! printf '%s\n' "$info" | grep -q '^TeamIdentifier=[A-Z0-9]\{10\}$'; then
        echo "::error::$label has no Team ID"
        bad=1
    fi
    printf '%s\n' "$info" | grep -q '^Timestamp=' ||
        { echo "::error::$label has no secure timestamp (notarization would reject it)"; bad=1; }
    if [ "$want_runtime" = runtime ]; then
        printf '%s\n' "$info" | grep -q '^CodeDirectory .*flags=0x[0-9a-f]*([^)]*runtime' ||
            { echo "::error::$label does not have the hardened runtime enabled"; bad=1; }
    fi
    return "$bad"
}

ns_closure_check() {
    local sh="${NS_CLOSURE_SH:-$NS_HERE/macos-bundle-closure.sh}"
    bash "$sh" "$1" --check-only || ns_die "bundle closure check failed on $1"
}

# ── notarization ──────────────────────────────────────────────────────────
ns_json_field() { # FIELD FILE -> last value of "FIELD":"..." in FILE
    sed -n "s/.*\"$1\"[[:space:]]*:[[:space:]]*\"\([^\"]*\)\".*/\1/p" "$2" | tail -1
}

# ns_notarize FILE — 0 accepted; 1 not accepted (already reported).
ns_notarize() {
    local file="$1" out="$NS_WORK/submit.json" err="$NS_WORK/submit.err" rc id status
    # --timeout caps the --wait poll (notarytool(1)); if this Xcode's
    # notarytool lacks it, the workflow step's timeout-minutes is the cap.
    set -- --wait
    if xcrun notarytool submit --help 2>&1 | grep -q -- '--timeout'; then
        set -- --wait --timeout "${NOTARY_TIMEOUT:-45m}"
        ns_note "notarytool submit $(basename "$file") (waits up to ${NOTARY_TIMEOUT:-45m})"
    else
        ns_note "notarytool submit $(basename "$file") (this notarytool has no --timeout; the step timeout applies)"
    fi
    xcrun notarytool submit "$file" --key "$NS_P8" --key-id "$NS_KEYID" --issuer "$NS_ISSUER" \
        "$@" --output-format json >"$out" 2>"$err"
    rc=$?
    cat "$out"
    [ -s "$err" ] && sed 's/^/notarytool: /' "$err"
    id=$(ns_json_field id "$out")
    status=$(ns_json_field status "$out")
    ns_note "notarization: id=${id:-?} status=${status:-none} (notarytool exit $rc)"
    if [ -n "$id" ]; then
        echo "=== notarization log ($id) ==="
        xcrun notarytool log "$id" --key "$NS_P8" --key-id "$NS_KEYID" --issuer "$NS_ISSUER" ||
            echo "::warning::could not download the notarization log for $id"
        echo "=== end of notarization log ==="
    fi
    if [ "$status" = Accepted ]; then
        return 0
    fi
    echo "::error::notarization of $(basename "$file") did not succeed: status '${status:-none}', notarytool exit $rc"
    return 1
}

ns_staple() {
    local file="$1" i
    for i in 1 2 3; do
        if xcrun stapler staple "$file"; then
            xcrun stapler validate "$file" && return 0
        fi
        echo "stapling $(basename "$file") failed (attempt $i of 3); the ticket may not have propagated yet"
        [ "$i" = 3 ] || ns_pause $((i * 20))
    done
    return 1
}

# Not notarized: fatal when NOTARIZE_STRICT (always, in CI), else a warning.
ns_notary_failed() {
    if ns_is_true "${NOTARIZE_STRICT:-true}"; then
        ns_die "$1 (NOTARIZE_STRICT=true)"
    fi
    echo "::warning::$1. NOTARIZE_STRICT=false: continuing with a Developer-ID-signed, NOT notarized artefact."
    return 0
}

ns_mount() { # DMG -> sets NS_MNT (a global: never call this in $(...))
    local dmg="$1" mnt i
    ns_workdir
    mnt=$(mktemp -d "$NS_WORK/mnt.XXXXXX") || ns_die "mktemp failed"
    for i in 1 2 3; do
        if hdiutil attach "$dmg" -readonly -nobrowse -noautoopen -mountpoint "$mnt" >/dev/null; then
            NS_MOUNTS="$NS_MOUNTS $mnt"
            NS_MNT="$mnt"
            return 0
        fi
        ns_pause $((i * 3))
    done
    ns_die "hdiutil attach $dmg failed 3 times"
}

ns_unmount() {
    local mnt="$1" rest="" m
    hdiutil detach "$mnt" >/dev/null 2>&1 || hdiutil detach "$mnt" -force >/dev/null 2>&1 ||
        echo "::warning::hdiutil detach $mnt failed"
    for m in $NS_MOUNTS; do [ "$m" = "$mnt" ] || rest="$rest $m"; done
    NS_MOUNTS="$rest"
}

ns_single_app_in() { # DIR -> sets NS_APP_IN to the only *.app directly inside
    local dir="$1" a found="" n=0
    for a in "$dir"/*.app; do
        [ -d "$a" ] || continue
        n=$((n + 1))
        found="$a"
    done
    [ "$n" -eq 1 ] || ns_die "expected exactly one .app at the root of the disk image, found $n"
    NS_APP_IN="$found"
}

# spctl output check. Gatekeeper may be disabled on a runner; then spctl
# prints an override and proves nothing, and stapler validate (already
# required) is the authoritative check.
ns_spctl_accepts() { # LABEL spctl-args...
    local label="$1" out
    shift
    out=$(spctl "$@" 2>&1)
    printf '%s\n' "$out" | sed "s/^/spctl: /"
    if printf '%s\n' "$out" | grep -q 'override=security disabled'; then
        echo "::warning::Gatekeeper assessments are disabled on this runner; $label relies on stapler validate"
        return 0
    fi
    printf '%s\n' "$out" | grep -q ': accepted' && printf '%s\n' "$out" | grep -q 'source=Notarized Developer ID' && return 0
    echo "::error::Gatekeeper does not accept $label as Notarized Developer ID"
    return 1
}

# ── dmg ───────────────────────────────────────────────────────────────────
ns_cmd_dmg() {
    local app="" dmg="" dmgid="" ent="" vol=Notepatra stage tmpdmg i notarized=0
    while [ $# -gt 0 ]; do
        case "$1" in
            --app) app="${2:-}"; shift 2 ;;
            --dmg) dmg="${2:-}"; shift 2 ;;
            --dmg-identifier) dmgid="${2:-}"; shift 2 ;;
            --entitlements) ent="${2:-}"; shift 2 ;;
            --volname) vol="${2:-}"; shift 2 ;;
            *) ns_die "dmg: unknown argument '$1'" ;;
        esac
    done
    if [ -z "$app" ] || [ -z "$dmg" ] || [ -z "$dmgid" ] || [ -z "$ent" ]; then
        ns_die "usage: dmg --app A.app --dmg out.dmg --dmg-identifier ID --entitlements E.plist [--volname NAME]"
    fi
    [ -d "$app/Contents/MacOS" ] || ns_die "$app is not an app bundle"
    [ -f "$ent" ] || ns_die "entitlements file $ent not found"
    if grep -q '<!--' "$ent"; then ns_die "$ent contains an XML comment; AMFI rejects commented entitlements"; fi

    ns_setup_signing
    echo "=== Developer ID: sign $(basename "$app") inside-out ==="
    ns_sign_app "$app" "$ent"
    echo "=== verify the signed app ==="
    ns_verify_app_signature "$app"
    spctl -a -t exec -vv "$app" 2>&1 | sed 's/^/spctl (before notarization, rejection expected): /' || true
    ns_closure_check "$app"

    echo "=== rebuild $(basename "$dmg") from the signed app ==="
    stage="$NS_WORK/stage/$vol"
    mkdir -p "$stage" || ns_die "mkdir $stage failed"
    ditto "$app" "$stage/$(basename "$app")" || ns_die "ditto failed"
    ln -s /Applications "$stage/Applications" || ns_die "ln -s /Applications failed"
    codesign --verify --deep --strict "$stage/$(basename "$app")" || ns_die "the staged app lost its signature"
    ns_closure_check "$stage/$(basename "$app")"
    tmpdmg="$NS_WORK/out.dmg"
    for i in 1 2 3; do
        if hdiutil create -volname "$vol" -srcfolder "$stage" -ov -format UDZO -nospotlight "$tmpdmg"; then
            break
        fi
        echo "hdiutil create failed (attempt $i of 3)"
        hdiutil detach "/Volumes/$vol" -force >/dev/null 2>&1 || true
        [ "$i" = 3 ] && ns_die "hdiutil create failed 3 times"
        ns_pause $((i * 3))
    done
    hdiutil verify "$tmpdmg" || ns_die "hdiutil verify failed on the new disk image"
    rm -f "$dmg"
    mv "$tmpdmg" "$dmg" || ns_die "could not move the disk image to $dmg"

    echo "=== sign the disk image ==="
    ns_sign "$dmg" -i "$dmgid"
    codesign --verify --strict --verbose=2 "$dmg" || ns_die "codesign --verify failed on $dmg"

    echo "=== notarize + staple ==="
    if ns_notarize "$dmg"; then
        if ns_staple "$dmg"; then
            notarized=1
        else
            ns_notary_failed "stapling $(basename "$dmg") failed"
        fi
    else
        ns_notary_failed "notarization of $(basename "$dmg") failed"
    fi
    if [ "$notarized" = 1 ]; then
        if ns_spctl_accepts "$(basename "$dmg")" -a -t open --context context:primary-signature -v "$dmg"; then
            ns_note "$(basename "$dmg"): Developer ID signed, notarized, ticket stapled"
        else
            ns_notary_failed "Gatekeeper does not accept the stapled $(basename "$dmg")"
        fi
    fi
}

# ── binaries ──────────────────────────────────────────────────────────────
ns_cmd_binaries() {
    local ident="" f info zipdir n=0
    while [ $# -gt 0 ]; do
        case "$1" in
            --identifier) ident="${2:-}"; shift 2 ;;
            --) shift; break ;;
            -*) ns_die "binaries: unknown option '$1'" ;;
            *) break ;;
        esac
    done
    if [ -z "$ident" ] || [ $# -eq 0 ]; then ns_die "usage: binaries --identifier ID FILE..."; fi
    for f in "$@"; do
        if [ ! -f "$f" ] || ! ns_is_macho "$f"; then ns_die "$f is not a Mach-O file"; fi
    done
    ns_setup_signing
    NS_ROOT_PARENT=$PWD
    zipdir="$NS_WORK/binaries"
    mkdir -p "$zipdir" || ns_die "mkdir failed"
    for f in "$@"; do
        n=$((n + 1))
        echo "=== Developer ID: sign $f ==="
        ns_sign "$f" --options runtime -i "$ident"
        codesign --verify --strict --verbose=2 "$f" || ns_die "codesign --verify failed on $f"
        info=$(codesign -dvv "$f" 2>&1) || ns_die "codesign -dvv failed on $f"
        printf '%s\n' "$info" | grep -E '^(Identifier|Authority|TeamIdentifier|Timestamp|CodeDirectory)' || true
        ns_check_devid_info "$f" "$info" runtime || exit 1
        cp -p "$f" "$zipdir/$n-$(basename "$f")" || ns_die "copy failed"
    done
    ditto -c -k --keepParent "$zipdir" "$NS_WORK/binaries.zip" || ns_die "ditto -c -k failed"
    echo "=== notarize (zip; bare binaries cannot be stapled) ==="
    if ns_notarize "$NS_WORK/binaries.zip"; then
        ns_note "binaries notarized: Gatekeeper finds their tickets online"
    else
        ns_notary_failed "notarization of the command-line binaries failed"
    fi
}

# ── verify ────────────────────────────────────────────────────────────────
ns_verify_dmg() {
    local mode="$1" req="$2" dmg="$3" mnt app info dinfo stapled=0 fail=0
    [ -f "$dmg" ] || ns_die "verify: $dmg not found"
    echo "=== verify $(basename "$dmg") (expected: $mode${req:+, notarized}) ==="
    ns_mount "$dmg"
    mnt="$NS_MNT"
    ns_single_app_in "$mnt"
    app="$NS_APP_IN"
    info=$(codesign -dvv "$app" 2>&1)
    printf '%s\n' "$info" | grep -E '^(Identifier|Signature|Authority|TeamIdentifier|Timestamp|CodeDirectory)' || true
    if [ "$mode" = adhoc ]; then
        codesign -v "$app" || { echo "::error::the app in $(basename "$dmg") fails codesign -v"; fail=1; }
        if ! printf '%s\n' "$info" | grep -q '^Signature=adhoc'; then
            echo "::error::adhoc mode, but the app in $(basename "$dmg") is not ad-hoc signed"
            fail=1
        fi
    else
        codesign --verify --deep --strict "$app" ||
            { echo "::error::the app in $(basename "$dmg") fails codesign --verify --deep --strict"; fail=1; }
        ns_check_devid_info "app in $(basename "$dmg")" "$info" runtime || fail=1
        dinfo=$(codesign -dvv "$dmg" 2>&1)
        ns_check_devid_info "$(basename "$dmg")" "$dinfo" || fail=1
        if xcrun stapler validate "$dmg"; then stapled=1; fi
        if [ "$stapled" = 1 ]; then
            if ! ns_spctl_accepts "$(basename "$dmg")" -a -t open --context context:primary-signature -v "$dmg" ||
                ! ns_spctl_accepts "the app in $(basename "$dmg")" -a -t exec -vv "$app"; then
                if [ -n "$req" ]; then fail=1; else echo "::warning::Gatekeeper assessment failed (accepted without --require-notarized only)"; fi
            fi
        elif [ -n "$req" ]; then
            echo "::error::$(basename "$dmg") has no valid stapled notarization ticket (required with --require-notarized)"
            fail=1
        else
            echo "::warning::$(basename "$dmg") is Developer ID signed but NOT notarized (accepted without --require-notarized only)"
        fi
    fi
    ns_closure_check "$app"
    ns_unmount "$mnt"
    [ "$fail" = 0 ] || ns_die "$(basename "$dmg") is not in the expected $mode state"
    ns_note "$(basename "$dmg"): state matches mode $mode"
}

ns_verify_binary() {
    local mode="$1" f="$2" info
    [ -f "$f" ] || ns_die "verify: $f not found"
    info=$(codesign -dvv "$f" 2>&1)
    printf '%s\n' "$info" | grep -E '^(Identifier|Signature|Authority|TeamIdentifier|Timestamp|CodeDirectory)' | sed "s|^|$(basename "$f"): |" || true
    if [ "$mode" = developer-id ]; then
        codesign --verify --strict "$f" || ns_die "codesign --verify --strict failed on $f"
        ns_check_devid_info "$f" "$info" runtime || ns_die "$f is not in the expected developer-id state"
    fi
    ns_note "$(basename "$f"): state matches mode $mode"
}

ns_cmd_verify() {
    local mode="" req="" items="" kind p
    while [ $# -gt 0 ]; do
        case "$1" in
            --mode) mode="${2:-}"; shift 2 ;;
            --require-notarized) req=1; shift ;;
            --dmg | --binary) items="$items
${1#--}	${2:-}"; shift 2 ;;
            *) ns_die "verify: unknown argument '$1'" ;;
        esac
    done
    case "$mode" in adhoc | developer-id) ;; *) ns_die "verify: --mode must be adhoc or developer-id (got '$mode')" ;; esac
    [ -n "$items" ] || ns_die "verify: give at least one --dmg or --binary"
    [ "$mode" = adhoc ] && req=""
    while IFS="$(printf '\t')" read -r kind p; do
        [ -n "$kind" ] || continue
        case "$kind" in
            dmg) ns_verify_dmg "$mode" "$req" "$p" </dev/null ;;
            binary) ns_verify_binary "$mode" "$p" </dev/null ;;
        esac
    done <<EOF
$items
EOF
}

# ── main ──────────────────────────────────────────────────────────────────
ns_main() {
    local cmd="${1:-}"
    [ $# -gt 0 ] && shift
    case "$cmd" in
        mode) ns_cmd_mode "$@" ;;
        rehearse) ns_cmd_rehearse "$@" ;;
        dmg) ns_cmd_dmg "$@" ;;
        binaries) ns_cmd_binaries "$@" ;;
        verify) ns_cmd_verify "$@" ;;
        -h | --help | help) sed -n '2,11p' "$0" ;;
        *) ns_die "usage: $0 mode | rehearse ... | dmg ... | binaries ... | verify ...  (see the header)" ;;
    esac
}

ns_main "$@"
