#!/usr/bin/env bash
# bump_version.sh — single source of truth for version bumps.
#
# Updates every file in the repo that hard-codes a version string so a
# release never goes out with stale README / website / hero badge / etc.
# Run this once before tagging:
#
#   ./scripts/bump_version.sh 0.1.5
#   git diff
#   git add -A && git commit -m "bump to v0.1.5"
#   git tag -a v0.1.5 -m "v0.1.5" && git push origin main v0.1.5
#
# Files touched:
#   docs/index.html         — JSON-LD softwareVersion, hero badge, "Download v…" label
#   docs/<lang>/index.html  — JSON-LD softwareVersion, hero badge (translated homes)
#   README.md               — "Latest release: v…" link, version table top row (newest 3 rows kept)
#   guide/RELEASES.md       — full version table top row; guide/INSTALL.md "Latest release: v…"
#   CHANGELOG.md            — adds new ## [X.Y.Z] — date stub at the top
#   release_notes/<v>.md    — creates blank stub if missing
#
# This script is conservative: it never overwrites release notes that already
# exist, and it never reorders the version history table — it only PREPENDS
# the new row.

set -euo pipefail

if [ -z "${1:-}" ]; then
    echo "Usage: $0 <new-version>    (e.g. 0.1.5)" >&2
    exit 2
fi

NEW="$1"
TAG="v$NEW"
TODAY=$(date -u +%Y-%m-%d)
REPO_ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$REPO_ROOT"

# Discover the current "latest" tag from CHANGELOG so we know what we're replacing
OLD=$(grep -m1 -oE '^## \[[0-9]+\.[0-9]+\.[0-9]+\]' CHANGELOG.md | tr -d '[]' | awk '{print $2}')
if [ -z "$OLD" ]; then
    echo "::error:: could not detect current version from CHANGELOG.md" >&2
    exit 1
fi

if [ "$OLD" = "$NEW" ]; then
    echo "Already at $NEW — nothing to do."
    exit 0
fi

echo "Bumping $OLD → $NEW (date: $TODAY)"

# ─── CMakeLists.txt — single source of truth for the C++ binary version ─
# main.cpp picks this up via NOTEPATRA_VERSION compile-time define, so
# --version / --help / app.applicationVersion() all auto-update.
sed -i "s|^project(Notepatra VERSION [0-9]\+\.[0-9]\+\.[0-9]\+|project(Notepatra VERSION $NEW|" CMakeLists.txt

# ─── docs/index.html ─────────────────────────────────────────────────
sed -i "s|\"softwareVersion\": \"$OLD\"|\"softwareVersion\": \"$NEW\"|" docs/index.html
sed -i "s|hero-badge\">v$OLD|hero-badge\">v$NEW|"                       docs/index.html
sed -i "s|Download v$OLD|Download v$NEW|"                                docs/index.html
# Translated home pages (docs/<lang>/index.html, since v0.1.139) carry the same
# JSON-LD version and the pinned English hero badge; scripts/site-i18n-check.py
# fails the release until each one matches docs/index.html.
for page in docs/*/index.html; do
    [ -f "$page" ] || continue
    sed -i "s|\"softwareVersion\": \"$OLD\"|\"softwareVersion\": \"$NEW\"|" "$page"
    sed -i "s|hero-badge\">v$OLD|hero-badge\">v$NEW|"                       "$page"
done

# ─── README.md ───────────────────────────────────────────────────────
sed -i "s|Latest release: v$OLD|Latest release: v$NEW|"                  README.md

# Prepend a new row to the version-history table in README so the table
# never goes stale. Match the SPECIFIC version-history table by looking for
# the `| Version | Date | Highlights |` header row first, THEN insert after
# the next `|---|---|---|` separator. Without this guard the script would
# insert into the keyboard shortcuts table instead (also has 3 columns).
# The full history lives in guide/RELEASES.md (same table header); README.md
# keeps only the newest three rows, so the README table is trimmed after the
# insert (keep=3). guide/RELEASES.md keeps every row (keep=0 means no trim).
# README's "What's new in vX" box is NOT bumped here on purpose: it must be
# rewritten from the new release notes, and stale-text-check.sh fails until it is.
sed -i "s|Latest release: v$OLD|Latest release: v$NEW|"                  guide/INSTALL.md
prepend_release_row() {
    local file="$1" keep="$2"
    [ -f "$file" ] || return 0
    grep -q "tag/v$NEW)" "$file" && return 0
    awk -v new="$NEW" -v today="$TODAY" -v keep="$keep" '
        /^\| Version \| Date \| Highlights \|/ { in_version_table=1 }
        /^\|---\|---\|---\|/ && in_version_table && !inserted {
            print
            print "| [**v" new "**](https://github.com/singhpratech/notepatra/releases/tag/v" new ") | " today " | TODO: short description of this release. |"
            inserted=1
            rows=1
            next
        }
        inserted && in_version_table {
            if ($0 !~ /^\|/) { in_version_table=0; print; next }
            rows++
            if (keep > 0 && rows > keep) next
        }
        { print }
    ' "$file" > "$file.tmp" && mv "$file.tmp" "$file"
}
prepend_release_row README.md 3
prepend_release_row guide/RELEASES.md 0

# ─── CHANGELOG.md — prepend a new section header (don't touch existing) ─
if ! grep -q "^## \[$NEW\]" CHANGELOG.md; then
    awk -v new="$NEW" -v today="$TODAY" '
        /^---$/ && !inserted {
            print
            print ""
            print "## [" new "] — " today
            print ""
            print "### Added"
            print "- TODO"
            print ""
            print "### Fixed"
            print "- TODO"
            print ""
            print "### Verifying this release"
            print "Same as previous — SHA-256, cosign, SLSA. See SECURITY.md."
            print ""
            inserted=1
            next
        }
        { print }
    ' CHANGELOG.md > CHANGELOG.md.tmp && mv CHANGELOG.md.tmp CHANGELOG.md
fi

# ─── release_notes/<tag>.md — create blank stub if absent ─────────────
NOTES="release_notes/$TAG.md"
if [ ! -f "$NOTES" ]; then
    cat > "$NOTES" <<EOF
# Notepatra $TAG

TODO: short summary of what's in this release.

## Fixed

TODO

## Added

TODO

## Verifying this release

Same as previous releases — SHA-256 in \`SHA256SUMS\`, cosign keyless signatures, SLSA build provenance. See \`SECURITY.md\`.

## Downloads

| Platform | Asset |
|---|---|
| Linux x64 | \`notepatra-linux-x64.tar.gz\` |
| macOS Apple Silicon | \`notepatra-macos-arm64.dmg\` |
| Windows x64 (installer) | \`notepatra-setup-$NEW.exe\` |
| Windows x64 (portable) | \`notepatra-windows-x64.zip\` |
EOF
fi

echo
echo "✓ Bumped to $NEW. Files changed:"
git status -s docs/index.html docs/*/index.html README.md CHANGELOG.md "$NOTES" 2>/dev/null || true
echo
echo "Next steps:"
echo "  1. Edit CHANGELOG.md and $NOTES with the actual changes"
echo "  2. git add -A && git commit -m \"bump to $TAG\""
echo "  3. git tag -a $TAG -m \"$TAG\""
echo "  4. git push origin main $TAG"
