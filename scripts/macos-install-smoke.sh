#!/usr/bin/env bash
# macos-install-smoke.sh — run the REAL docs/install.sh macOS path on the CI
# runner against the DMGs this job just built, with the real hdiutil, ditto,
# codesign, xattr and spctl, then check the installed app.
#
#   bash scripts/macos-install-smoke.sh --mode adhoc|developer-id \
#        --dmg build/Notepatra.dmg [--full-dmg build-full/Notepatra-full.dmg]
#
# Why: docs/install.sh is served live from notepatra.org as soon as docs/
# reaches main; it is not release-gated. Its macOS path (mount, copy,
# signature decision, re-sign) never ran anywhere but on users' Macs.
#
# How the local DMG gets in: install.sh is run unmodified. Only `curl` is
# replaced, by a shim first on PATH inside a throwaway folder (the same
# technique as scripts/test-install-selection.sh). The shim answers the
# GitHub API call with a release JSON naming this run's DMG, and serves that
# DMG and a SHA256SUMS computed here from the same bytes. install.sh's own
# SHA-256 check therefore runs for real and passes; cosign, if present,
# finds no .sig/.pem and takes the script's documented SHA-only path. There is
# no environment variable, flag or URL override in install.sh: nothing here
# can be triggered on a user's machine, and a hostile environment able to put
# a `curl` first on PATH already controls every command the user runs.
#
# Isolation: HOME and TMPDIR point into a fresh folder under RUNNER_TEMP, so
# the PATH line, the CLI symlink and install.sh's own temp dir (with the DMG
# mountpoint) land there. The app itself goes where install.sh puts it for
# a real user: /Applications when writable (it is on GitHub's runners, which
# are throwaway VMs), else ~/Applications inside the temp HOME. The script
# refuses to start if either target already holds a Notepatra.app, and
# removes what it installed afterwards.
#
# Checks per DMG: exit 0; "SHA-256 verified"; the app at the path install.sh
# reports; codesign --verify --deep --strict on the installed app; in
# developer-id mode the "Developer ID signature verified" branch ran and the
# installed app still verifies against the generic Developer ID requirement
# with a Developer ID Application authority; in adhoc mode the re-sign branch
# ran and the app is ad-hoc signed; no disk image from the temp folder is
# still attached, no mount under the temp folder, no new /Volumes/Notepatra*
# mount, install.sh's temp dir (and its mountpoint) is gone; the installed
# app starts under scripts/macos-launch-smoke.sh.
set -uo pipefail
cd "$(dirname "$0")/.." || exit 1
REPO_DIR=$PWD

mode="" lite="" full=""
while [ $# -gt 0 ]; do
    case "$1" in
        --mode) mode="${2:-}"; shift 2 ;;
        --dmg) lite="${2:-}"; shift 2 ;;
        --full-dmg) full="${2:-}"; shift 2 ;;
        *) echo "::error::macos-install-smoke: unknown argument $1"; exit 2 ;;
    esac
done
case "$mode" in adhoc | developer-id) ;; *) echo "::error::--mode must be adhoc or developer-id"; exit 2 ;; esac
[ -f "$lite" ] || { echo "::error::--dmg file not found: $lite"; exit 2; }
[ -z "$full" ] || [ -f "$full" ] || { echo "::error::--full-dmg file not found: $full"; exit 2; }

DEVID_REQ='=anchor apple generic and certificate 1[field.1.2.840.113635.100.6.2.6] exists and certificate leaf[field.1.2.840.113635.100.6.1.13] exists'
fails=0
fail() { echo "::error::install smoke ($label): $*"; fails=$((fails + 1)); }

np_volumes() { mount | grep -c ' on /Volumes/Notepatra' || true; }

write_curl_shim() { # DIR
    cat >"$1/curl" <<'SHIM'
#!/bin/sh
# Test shim for macos-install-smoke.sh: serves this CI run's files only.
out="" url=""
while [ $# -gt 0 ]; do
    case "$1" in
        -o) out="$2"; shift ;;
        http*) url="$1" ;;
    esac
    shift
done
echo "$url" >>"$NP_SERVE/curl.log"
case "$url" in
    https://api.github.com/*/releases/latest) f="$NP_SERVE/release.json" ;;
    */SHA256SUMS) f="$NP_SERVE/SHA256SUMS" ;;
    *.sig | *.pem) exit 22 ;;
    https://github.com/*/releases/download/*) f="$NP_SERVE/${url##*/}" ;;
    *) exit 22 ;;
esac
[ -f "$f" ] || exit 22
if [ -n "$out" ]; then cat "$f" >"$out"; else cat "$f"; fi
SHIM
    chmod 755 "$1/curl"
}

smoke_one() { # LABEL DMG NOTEPATRA_FULL ASSET
    local dmg="$2" full_flag="$3" asset="$4" root app rc before after
    label="$1"
    echo "=== install smoke: $label ($(basename "$dmg"), mode $mode) ==="
    if [ -e /Applications/Notepatra.app ]; then
        fail "/Applications/Notepatra.app already exists; refusing to overwrite it"
        return
    fi
    root=$(mktemp -d "${RUNNER_TEMP:-${TMPDIR:-/tmp}}/np-install.XXXXXX") || { fail "mktemp failed"; return; }
    root=$(cd -P "$root" && pwd -P)
    mkdir -p "$root/serve" "$root/bin" "$root/home" "$root/tmp"
    cp "$dmg" "$root/serve/$asset"
    (cd "$root/serve" && shasum -a 256 "$asset") >"$root/serve/SHA256SUMS"
    printf '{\n  "tag_name": "v0.0.0-ci",\n  "assets": [\n    {\n      "name": "%s",\n      "browser_download_url": "https://github.com/singhpratech/notepatra/releases/download/v0.0.0-ci/%s"\n    }\n  ]\n}\n' \
        "$asset" "$asset" >"$root/serve/release.json"
    write_curl_shim "$root/bin"
    before=$(np_volumes)

    env HOME="$root/home" TMPDIR="$root/tmp" PATH="$root/bin:$PATH" NP_SERVE="$root/serve" \
        NOTEPATRA_FULL="$full_flag" sh "$REPO_DIR/docs/install.sh" </dev/null >"$root/install.log" 2>&1
    rc=$?
    sed 's/^/    | /' "$root/install.log"
    app=$(sed -n 's/^  ✅ Installed to //p' "$root/install.log" | tail -1)

    [ "$rc" = 0 ] || fail "install.sh exited $rc"
    grep -qF 'SHA-256 verified' "$root/install.log" || fail "install.sh did not report SHA-256 verified"
    grep -qF "/releases/download/v0.0.0-ci/$asset" "$root/serve/curl.log" || fail "install.sh did not download $asset"
    case "$app" in
        /Applications/Notepatra.app | "$root/home/Applications/Notepatra.app") ;;
        *) fail "unexpected install location '${app:-none}'"; app="" ;;
    esac
    if [ -n "$app" ] && [ -d "$app" ]; then
        if codesign --verify --deep --strict --verbose=2 "$app"; then
            echo "install smoke ($label): codesign --verify --deep --strict passed on $app"
        else
            fail "codesign --verify --deep --strict failed on the installed app"
        fi
        info=$(codesign -dvv "$app" 2>&1)
        printf '%s\n' "$info" | grep -E '^(Authority|Signature|TeamIdentifier|CodeDirectory)' | sed 's/^/    /'
        if [ "$mode" = developer-id ]; then
            grep -qF 'Developer ID signature verified: leaving the app exactly as shipped' "$root/install.log" ||
                fail "install.sh did not take the leave-untouched branch"
            grep -qF 'Clearing ALL xattrs' "$root/install.log" && fail "install.sh re-signed a Developer ID app"
            printf '%s\n' "$info" | grep -q '^Authority=Developer ID Application: ' ||
                fail "installed app is no longer signed with Developer ID"
            codesign --verify --deep --strict -R "$DEVID_REQ" "$app" ||
                fail "installed app fails the generic Developer ID requirement"
        else
            grep -qF 'Clearing ALL xattrs + re-signing bundle for Gatekeeper' "$root/install.log" ||
                fail "install.sh did not take the ad-hoc re-sign branch"
            printf '%s\n' "$info" | grep -q '^Signature=adhoc' || fail "installed app is not ad-hoc signed"
        fi
        bash "$REPO_DIR/scripts/macos-launch-smoke.sh" "$app" 8 || fail "the installed app did not pass the launch smoke"
    else
        fail "no app at '${app:-the reported path}'"
    fi

    if hdiutil info | grep -F "image-path" | grep -qF "$root/"; then
        fail "a disk image from $root is still attached"
        hdiutil info | grep -F "$root/" | sed 's/^/    /'
    fi
    if mount | grep -qF " on $root/"; then fail "something is still mounted under $root"; fi
    after=$(np_volumes)
    [ "$after" -le "$before" ] || fail "a new /Volumes/Notepatra* mount is left ($before before, $after after)"
    if [ -n "$(ls -A "$root/tmp")" ]; then
        fail "install.sh's temp dir (and DMG mountpoint) was not removed"
        ls -la "$root/tmp" | sed 's/^/    /'
    fi

    # Remove what this run installed (both targets were checked empty above).
    for app in /Applications/Notepatra.app "$root/home/Applications/Notepatra.app"; do
        [ -e "$app" ] || continue
        rm -rf "$app" 2>/dev/null || sudo -n rm -rf "$app" || fail "could not remove $app"
    done
    rm -rf "$root"
    echo "install smoke ($label): done"
}

smoke_one lite "$lite" 0 notepatra-macos-arm64.dmg
[ -z "$full" ] || smoke_one full "$full" 1 notepatra-macos-arm64-full.dmg
if [ "$fails" -gt 0 ]; then
    echo "::error::macos-install-smoke: $fails check(s) failed: the live docs/install.sh would break macOS installs"
    exit 1
fi
echo "macos-install-smoke: docs/install.sh installed every DMG (mode $mode): verified, signature as expected, launched, nothing left mounted"
