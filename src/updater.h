// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_UPDATER_H
#define NOTEPATRA_UPDATER_H

#include <QObject>
#include <QString>
#include <QStringList>
#include <QJsonArray>

#include "install_kind.h"

class QWidget;

/**
 * Safe updater: download, verify the checksum, then hand off to the OS installer.
 *
 * Given the JSON payload from GitHub's `releases/latest` endpoint,
 * Updater::installReleaseInteractive():
 *   1. Picks the correct asset for the current platform (Linux x64 /
 *      arm64 AppImage, macOS DMG; on Windows the same kind of package this
 *      copy was installed with: MSI, per-user setup.exe, or portable zip).
 *   2. Stream-downloads the asset to ~/Downloads/<name>.part with a
 *      cancellable QProgressDialog.
 *   3. Also downloads the release's SHA256SUMS file.
 *   4. Computes SHA-256 of the .part file, compares to the expected
 *      hash. On mismatch: deletes the .part, shows error, done.
 *   5. Atomic rename .part → final name (POSIX atomic on same FS).
 *   6. Hands off to the OS-native installer:
 *        Windows: msiexec /i <file>   (UI visible — MajorUpgrade rolls back)
 *                 <setup>.exe         (per-user NSIS setup, UI visible)
 *                 zip: open the containing folder; the user unpacks it
 *        macOS:   open <dmg>          (Finder → drag to /Applications)
 *        Linux:   open containing folder — user does the swap manually.
 *
 * SAFETY INVARIANTS — upheld at every step:
 *   • The currently-running Notepatra binary is NEVER modified by this
 *     class. No rename, no overwrite, no chmod, nothing. The OS
 *     installer may replace it AFTER the user confirms — we do not.
 *   • Nothing on disk changes until the download completes AND
 *     sha-256 verifies. If any step fails (cancel, network, disk,
 *     bad hash) we delete the .part file and exit cleanly.
 *   • The OS installers we invoke (MSI MajorUpgrade / Finder drag /
 *     user-driven file-manager swap on Linux) all have their own
 *     rollback on failure.
 */
namespace Updater {

struct PickedAsset {
    QString name;          // e.g. "Notepatra-0.1.18-linux-x86_64.AppImage"
    QString downloadUrl;   // direct browser_download_url
    qint64  sizeBytes = 0;
    bool    found = false;
};

// Pure logic, unit-testable: from the GitHub releases/latest `assets` array,
// pick the best artifact for this OS + architecture AND this build's edition
// (Lite/Full × cloud/local-ai). A release ships several installers per
// platform that differ only in edition — this picks the one matching the
// RUNNING build so a Full user isn't handed a Lite installer (or vice versa),
// deterministically regardless of the order GitHub lists the assets. Returns
// found=false only if no suitable-platform asset exists at all (e.g. Linux
// ARM64 user on a release that shipped only x86_64 — we won't try to install
// a mismatched binary).
PickedAsset pickAssetForPlatform(const QJsonArray &assets);

// Testing seam for pickAssetForPlatform(): identical selection logic with the
// platform / arch / edition supplied explicitly, so a single (Linux, Lite)
// unit-test binary can exercise every OS × edition combination. Production
// callers use the zero-arg overload above, which delegates here with the
// compile-time edition (NOTEPATRA_BUILD_IS_FULL / _IS_LOCAL_AI) and the
// runtime-detected platform + arch + install kind — so behaviour is
// byte-for-byte identical. `kind` (see install_kind.h) decides the Windows
// format: Msi → .msi only, PerUserSetup → setup .exe only, Portable → zip
// only, Unknown → nothing (found=false, the caller opens the release page).
// It is ignored on macOS and Linux.
PickedAsset pickAssetForPlatformEx(const QJsonArray &assets,
                                   const QString &platform,
                                   const QString &arch,
                                   bool isFull, bool isLocalAI,
                                   InstallKind kind);

// How a verified download is handed to the OS. Pure, unit-testable.
//   Msiexec        Windows .msi  → msiexec /i <file>
//   RunInstaller   Windows .exe  → run the per-user setup
//   OpenDiskImage  macOS .dmg    → open (Finder mounts it)
//   ShowFolder     everything else (Windows zip, Linux AppImage / tarball):
//                  open the containing folder; nothing is executed.
enum class Handoff { Msiexec, RunInstaller, OpenDiskImage, ShowFolder };
Handoff handoffFor(const QString &platform, const QString &fileName);

// Parse a SHA256SUMS file body (`<hex>  <filename>` per line) into a map
// {filename → hex hash}. Tolerates trailing whitespace, blank lines,
// comment lines starting with `#`. Pure function, unit-testable.
QString parseSha256For(const QString &sha256SumsBody, const QString &filename);

// Pick a free download path: returns `desired` if nothing is there, else a
// browser-style "<base> (n).<suffix>" sibling. Pure, unit-testable; used by
// the finalize step so a locked/mounted same-named prior download (the macOS
// "could not finalize" bug) no longer aborts the update.
QString uniqueDestPath(const QString &desired);

/**
 * Top-level entry point. Blocks (modally) on a progress dialog the
 * entire time; returns when the user confirms install / cancels / the
 * flow errors out. `parent` owns any dialogs spawned. `assets` is the
 * `assets` array from the GitHub release JSON, `tagName` is the release
 * tag (for display), `releaseHtmlUrl` is used as a "visit release page"
 * fallback if no matching asset is found.
 *
 * Returns true only if the download + verification succeeded AND the
 * installer handoff started. A return of false leaves everything
 * exactly as it was before the call.
 */
bool installReleaseInteractive(QWidget *parent,
                               const QJsonArray &assets,
                               const QString &tagName,
                               const QString &releaseHtmlUrl);

} // namespace Updater

#endif // NOTEPATRA_UPDATER_H
