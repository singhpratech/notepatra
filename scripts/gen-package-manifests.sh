#!/usr/bin/env bash
# gen-package-manifests.sh — regenerate (or check) the package-manager channel
# files under packaging/ (winget, Homebrew, Flatpak draft, AUR) for a release.
#
# Every hash comes from the release's SHA256SUMS, from the bytes at the tag, or
# from the published MSI itself; nothing is typed by hand. Templates live in
# packaging/templates/. The logic is in scripts/gen_package_manifests.py
# (Python 3.11+, stdlib only).
#
# Usage:
#   bash scripts/gen-package-manifests.sh 0.1.136     # after v0.1.136 is published
#   bash scripts/gen-package-manifests.sh --check     # gate (release-check.sh runs it)
#   bash scripts/gen-package-manifests.sh --help
#
# --check exit codes: 0 current and verified · 1 stale or wrong · 2 GitHub
# unreachable (unverified) · 3 pre-tag: the version in CMakeLists.txt is not
# published yet, and packaging/ is verified against the latest release.
#
# Self-test: bash scripts/test-gen-package-manifests.sh

set -euo pipefail
exec python3 -I "$(dirname "$0")/gen_package_manifests.py" "$@"
