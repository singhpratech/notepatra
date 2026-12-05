#!/usr/bin/env bash
# test-gen-package-manifests.sh — offline self-test for gen-package-manifests.sh.
#
# Feeds the REAL generator and the REAL templates a fixture release (9.9.9):
# a SHA256SUMS with a distinct fake hash per asset, listed full-before-lite so
# a prefix match ("notepatra-macos-arm64" vs "notepatra-macos-arm64-full")
# would pick the wrong one, plus a fixture source tree and Cargo.lock. Then it
# asserts every hash lands in the right field of the right file, the derived
# .SRCINFO agrees with the PKGBUILD as bash reads it, the gate passes a fresh
# render and fails a tampered or stale one, and a release missing an asset
# fails generation without touching the output.
#
# Bug classes it guards: hand-edited or swapped hashes (Lite/Full prefix
# collision, the v0.1.111 install.sh class), channel files left naming an
# old release, a half-written packaging/ after a failed run.
#
# Optional extras (SKIP, not FAIL, when unavailable): winget JSON-schema
# validation (downloads the published 1.28.0 schemas), appstreamcli,
# desktop-file-validate.
set -u
cd "$(dirname "$0")/.."
GEN="bash scripts/gen-package-manifests.sh"

pass=0; fail=0
ok()   { echo "  PASS  $1"; pass=$((pass+1)); }
bad()  { echo "  FAIL  $1"; fail=$((fail+1)); }
skip() { echo "  SKIP  $1"; }
has()  { grep -qF -- "$2" "$1"; }

WORK=$(mktemp -d)
trap 'rm -rf "$WORK"' EXIT
V=9.9.9
TREE="$WORK/tree"; OUT="$WORK/out"; SUMS="$WORK/SHA256SUMS"
mkdir -p "$TREE/resources" "$TREE/rust-core"

h() { printf '%s' "$1" | sha256sum | cut -d' ' -f1; }   # distinct fake hash per name
ASSETS="notepatra-macos-arm64-full.dmg notepatra-macos-arm64.dmg
notepatra-linux-x64-full.tar.gz notepatra-linux-x64.tar.gz
notepatra-linux-arm64-full.tar.gz notepatra-linux-arm64.tar.gz
notepatra-setup-$V-full.exe notepatra-setup-$V.exe
notepatra-full-$V.msi notepatra-local-ai-$V.msi notepatra-$V.msi"
for a in $ASSETS; do echo "$(h "$a")  $a"; done > "$SUMS"

printf '[Desktop Entry]\nName=Notepatra\n' > "$TREE/notepad-pp-linux.desktop"
printf '<svg xmlns="http://www.w3.org/2000/svg"/>\n' > "$TREE/resources/notepatra.svg"
cat > "$TREE/rust-core/Cargo.lock" <<'EOF'
version = 4

[[package]]
name = "notepad-core"
version = "0.1.0"
dependencies = ["memchr"]

[[package]]
name = "aho-corasick"
version = "1.1.3"
source = "registry+https://github.com/rust-lang/crates.io-index"
checksum = "8e60d3430d3a69478ad0993f19238d2df97c507009a52b3c10addcd7f6bcb916"

[[package]]
name = "memchr"
version = "2.7.4"
source = "registry+https://github.com/rust-lang/crates.io-index"
checksum = "78ca9ab1a0babb1e7d5695e3530886289c18cf2f87ec19a575a0abdce112e3a3"
EOF

PC='{11111111-2222-3333-4444-555555555555}'
COMMIT=0123456789abcdef0123456789abcdef01234567
FIXED=(--sums "$SUMS" --tree "$TREE" --msi-product-code "$PC" --release-date 2030-01-02 --tag-commit "$COMMIT")

echo "=== gen-package-manifests self-test ==="

# ── 1. generation ──────────────────────────────────────────────────────────
if $GEN $V "${FIXED[@]}" --out "$OUT" >"$WORK/gen.log" 2>&1; then
    ok "generator renders fixture release $V"
else
    bad "generator failed:"; sed 's/^/        /' "$WORK/gen.log"
    echo "=== $pass passed, $((fail)) failed ==="; exit 1
fi
n=$(find "$OUT" -type f | wc -l)
[ "$n" -eq 14 ] && ok "14 channel files written" || bad "expected 14 files, got $n"
if grep -rnE '@(SHA256U?|SHA256GIT):|@[A-Z_]{3,}@' "$OUT" >/dev/null; then
    bad "unexpanded @TOKEN@ left in output: $(grep -rlE '@(SHA256U?|SHA256GIT):|@[A-Z_]{3,}@' "$OUT" | head -3)"
else
    ok "no template token left unexpanded"
fi
again="$WORK/out2"
$GEN $V "${FIXED[@]}" --out "$again" >/dev/null 2>&1
diff -r "$OUT" "$again" >/dev/null && ok "output is deterministic (two runs identical)" \
    || bad "two runs with the same inputs differ"

# ── 2. every hash in the right place ───────────────────────────────────────
U() { h "$1" | tr a-f A-F; }
W="$OUT/winget/Notepatra.Notepatra/Notepatra.Notepatra.installer.yaml"
WF="$OUT/winget/Notepatra.Notepatra.Full/Notepatra.Notepatra.Full.installer.yaml"
has "$W" "InstallerSha256: $(U notepatra-$V.msi)" && ok "winget Lite: MSI hash (uppercase)" || bad "winget Lite: MSI hash"
has "$W" "releases/download/v$V/notepatra-$V.msi" && ok "winget Lite: MSI URL" || bad "winget Lite: MSI URL"
has "$W" "ProductCode: '$PC'" && ok "winget Lite: ProductCode" || bad "winget Lite: ProductCode"
has "$W" "$(U notepatra-local-ai-$V.msi)" && bad "winget Lite picked the local-ai MSI hash" || ok "winget Lite: not the local-ai MSI"
has "$W" "$(U notepatra-full-$V.msi)" && bad "winget Lite picked the Full MSI hash" || ok "winget Lite: not the Full MSI (notepatra-full-<v>.msi listed first)"
grep -qE '^[[:space:]-]*UpgradeCode:' "$W" && bad "winget Lite lists an UpgradeCode (the Full MSI shares it)" \
    || ok "winget Lite: no UpgradeCode (the published Full MSI shares it)"
has "$WF" "InstallerSha256: $(U notepatra-setup-$V-full.exe)" && ok "winget Full: full setup hash" || bad "winget Full: full setup hash"
has "$WF" "InstallerType: nullsoft" && ! has "$WF" ".msi" && ok "winget Full: NSIS setup, no MSI" \
    || bad "winget Full: not the NSIS setup"
has "$WF" "notepatra-setup-$V-full.exe" && ok "winget Full: full setup URL" || bad "winget Full: URL"
for f in "$OUT"/winget/*/*.yaml; do
    has "$f" "PackageVersion: $V" || bad "winget: $(basename "$f") lacks PackageVersion $V"
done
C="$OUT/homebrew/Casks/notepatra.rb"; CF="$OUT/homebrew/Casks/notepatra-full.rb"
has "$C" "sha256 \"$(h notepatra-macos-arm64.dmg)\"" && ok "cask Lite: Lite DMG hash (not the -full one)" || bad "cask Lite: DMG hash"
has "$CF" "sha256 \"$(h notepatra-macos-arm64-full.dmg)\"" && ok "cask Full: Full DMG hash" || bad "cask Full: DMG hash"
has "$C" "version \"$V\"" && has "$CF" "version \"$V\"" && ok "casks: version $V" || bad "casks: version"

PKB="$OUT/aur/notepatra-bin/PKGBUILD"
read -r got_x got_a got_d got_s got_v < <(bash -c 'source "$1"; echo "${sha256sums_x86_64[0]} ${sha256sums_aarch64[0]} ${sha256sums[0]} ${sha256sums[1]} $pkgver"' _ "$PKB")
[ "$got_x" = "$(h notepatra-linux-x64.tar.gz)" ] && ok "PKGBUILD: x86_64 = Lite x64 tarball hash" || bad "PKGBUILD: x86_64 hash $got_x"
[ "$got_a" = "$(h notepatra-linux-arm64.tar.gz)" ] && ok "PKGBUILD: aarch64 = Lite arm64 tarball hash" || bad "PKGBUILD: aarch64 hash"
[ "$got_d" = "$(sha256sum < "$TREE/notepad-pp-linux.desktop" | cut -d' ' -f1)" ] && ok "PKGBUILD: desktop file hash from the tag tree" || bad "PKGBUILD: desktop hash"
[ "$got_s" = "$(sha256sum < "$TREE/resources/notepatra.svg" | cut -d' ' -f1)" ] && ok "PKGBUILD: icon hash from the tag tree" || bad "PKGBUILD: icon hash"
[ "$got_v" = "$V" ] && ok "PKGBUILD: pkgver $V" || bad "PKGBUILD: pkgver $got_v"
SI="$OUT/aur/notepatra-bin/.SRCINFO"
has "$SI" "	sha256sums_x86_64 = $got_x" && has "$SI" "	pkgver = $V" && has "$SI" "pkgname = notepatra-bin" \
    && head -1 "$SI" | grep -qx 'pkgbase = notepatra-bin' && ok ".SRCINFO agrees with the PKGBUILD as bash reads it" \
    || bad ".SRCINFO does not match the PKGBUILD"

FP="$OUT/flatpak/org.notepatra.Notepatra.yml"
has "$FP" "tag: v$V" && has "$FP" "commit: $COMMIT" && ok "flatpak: tag + commit pinned" || bad "flatpak: tag/commit"
CS="$OUT/flatpak/cargo-sources.json"
python3 -I - "$CS" <<'EOF' && ok "cargo-sources.json: 2 crates + checksum files + vendored config" || bad "cargo-sources.json content"
import json, sys
s = json.load(open(sys.argv[1]))
urls = [x["url"] for x in s if x["type"] == "archive"]
assert urls == ["https://static.crates.io/crates/aho-corasick/aho-corasick-1.1.3.crate",
                "https://static.crates.io/crates/memchr/memchr-2.7.4.crate"], urls
assert sum(1 for x in s if x.get("dest-filename") == ".cargo-checksum.json") == 2
assert any(x.get("dest-filename") == "config" and "vendored-sources" in x["contents"] for x in s)
EOF
MI="$OUT/linux/org.notepatra.Notepatra.metainfo.xml"
has "$MI" "<release version=\"$V\" date=\"2030-01-02\">" && ok "metainfo: release $V dated" || bad "metainfo: release line"

# ── 3. failure paths ───────────────────────────────────────────────────────
grep -v "notepatra-$V.msi" "$SUMS" > "$WORK/SUMS.nomsi"
cp -r "$OUT" "$WORK/before"
if $GEN $V --sums "$WORK/SUMS.nomsi" --tree "$TREE" --msi-product-code "$PC" --release-date 2030-01-02 \
        --tag-commit "$COMMIT" --out "$OUT" >"$WORK/miss.log" 2>&1; then
    bad "generation succeeded although SHA256SUMS lacks notepatra-$V.msi"
else
    grep -q "lists no notepatra-$V.msi" "$WORK/miss.log" && ok "missing asset: fails and names it" \
        || bad "missing asset: wrong message: $(cat "$WORK/miss.log")"
fi
diff -r "$WORK/before" "$OUT" >/dev/null && ok "failed run left the output untouched" || bad "failed run modified the output"

# ── 4. the gate (--check) ──────────────────────────────────────────────────
CHK=(--check --out "$OUT" --sums "$SUMS" --tree "$TREE")
$GEN "${CHK[@]}" $V >"$WORK/c.log" 2>&1; rc=$?
[ $rc -eq 0 ] && ok "gate: fresh render passes (exit 0)" || { bad "gate: fresh render exit $rc"; sed 's/^/        /' "$WORK/c.log"; }

T="$WORK/tampered"; cp -r "$OUT" "$T"
sed -i "s/$(h notepatra-macos-arm64.dmg)/$(h notepatra-macos-arm64-full.dmg)/" "$T/homebrew/Casks/notepatra.rb"
$GEN --check --out "$T" --sums "$SUMS" --tree "$TREE" $V >"$WORK/t.log" 2>&1; rc=$?
[ $rc -eq 1 ] && grep -q 'homebrew/Casks/notepatra.rb' "$WORK/t.log" && ok "gate: swapped Lite/Full hash fails and names the file" \
    || bad "gate: tampered hash exit $rc"

T2="$WORK/tampered2"; cp -r "$OUT" "$T2"
sed -i "s/^pkgver=.*/pkgver=9.9.8/" "$T2/aur/notepatra-bin/PKGBUILD"
$GEN --check --out "$T2" --sums "$SUMS" --tree "$TREE" $V >/dev/null 2>&1; rc=$?
[ $rc -eq 1 ] && ok "gate: hand-edited version fails" || bad "gate: hand-edited version exit $rc"

$GEN "${CHK[@]}" 9.9.10 --latest $V >"$WORK/p.log" 2>&1; rc=$?
[ $rc -eq 3 ] && grep -q "not published yet" "$WORK/p.log" && ok "gate: pre-tag (9.9.10 unpublished, files at latest $V) exits 3 and says so" \
    || bad "gate: pre-tag exit $rc"

$GEN "${CHK[@]}" 9.9.11 --latest 9.9.10 >"$WORK/r.log" 2>&1; rc=$?
[ $rc -eq 1 ] && grep -q "rotted" "$WORK/r.log" && ok "gate: files older than the latest release fail" \
    || bad "gate: rotted channel exit $rc"

# ── 4b. winget submission floor (v0.1.137) ─────────────────────────────────
$GEN 0.1.136 --winget-submittable >"$WORK/w1.log" 2>&1; rc=$?
[ $rc -eq 1 ] && grep -q "refusing to submit Notepatra v0.1.136" "$WORK/w1.log" \
    && grep -q "first version winget may get is v0.1.137" "$WORK/w1.log" \
    && ok "winget: v0.1.136 refused with the reason (exit 1)" || bad "winget: v0.1.136 exit $rc: $(cat "$WORK/w1.log")"
$GEN 0.1.137 --winget-submittable >/dev/null 2>&1 && $GEN 1.0.0 --winget-submittable >/dev/null 2>&1 \
    && ok "winget: v0.1.137 and later accepted" || bad "winget: v0.1.137 not accepted"
sed "s/$V/0.1.136/g" "$SUMS" > "$WORK/SUMS.136"
$GEN 0.1.136 --sums "$WORK/SUMS.136" --tree "$TREE" --msi-product-code "$PC" --release-date 2030-01-02 \
    --tag-commit "$COMMIT" --out "$WORK/old" >"$WORK/w2.log" 2>&1; rc=$?
[ $rc -eq 0 ] && grep -q "rendered for the packaging/ gate only" "$WORK/w2.log" \
    && ok "winget: rendering v0.1.136 still works (the gate needs it) and says it is not submittable" \
    || bad "winget: rendering v0.1.136 exit $rc"
PCY=.github/workflows/package-channels.yml
python3 -I - "$PCY" <<'PYEOF' && ok "package-channels.yml: winget job refuses before wingetcreate unless prepare ran --winget-submittable" \
    || bad "package-channels.yml: winget submission not guarded by --winget-submittable"
import sys
s = open(sys.argv[1]).read()
prep = s[s.index("\n  prepare:"):s.index("\n  winget:")]
win = s[s.index("\n  winget:"):s.index("\n  homebrew:")]
assert "--winget-submittable" in prep and "id: wg" in prep
assert "winget: ${{ steps.wg.outputs.winget }}" in prep
refuse = win.index("if: needs.prepare.outputs.winget != 'ok'")
assert refuse < win.index("wingetcreate.exe submit")
assert "exit 1" in win[refuse:win.index("wingetcreate.exe submit")]
PYEOF

# ── 5. optional validators ─────────────────────────────────────────────────
SCH="$WORK/schemas"; mkdir -p "$SCH"; got=0
for k in version installer defaultLocale; do
    curl -fsSL --max-time 20 -o "$SCH/manifest.$k.1.28.0.json" \
        "https://aka.ms/winget-manifest.$k.1.28.0.schema.json" 2>/dev/null && got=$((got+1))
done
if [ $got -eq 3 ] && python3 -I -c 'import yaml' 2>/dev/null; then
    $GEN --validate-winget "$OUT/winget" "$SCH" >"$WORK/v.log" 2>&1 \
        && ok "winget manifests validate against the published 1.28.0 schemas" \
        || { bad "winget schema validation:"; sed 's/^/        /' "$WORK/v.log"; }
else
    skip "winget schema validation (schemas unreachable or PyYAML missing)"
fi
if command -v appstreamcli >/dev/null 2>&1; then
    appstreamcli validate --no-net "$MI" >"$WORK/as.log" 2>&1 && ok "appstreamcli validate: metainfo" \
        || { bad "appstreamcli validate:"; sed 's/^/        /' "$WORK/as.log"; }
else
    skip "appstreamcli not installed"
fi
if command -v desktop-file-validate >/dev/null 2>&1; then
    desktop-file-validate packaging/linux/org.notepatra.Notepatra.desktop >"$WORK/d.log" 2>&1 \
        && ok "desktop-file-validate: packaging/linux desktop file" \
        || { bad "desktop-file-validate:"; sed 's/^/        /' "$WORK/d.log"; }
else
    skip "desktop-file-validate not installed"
fi

echo
if [ $fail -eq 0 ]; then
    echo "self-test: all $pass checks passed"
    exit 0
fi
echo "self-test: $fail FAILED, $pass passed"
exit 1
