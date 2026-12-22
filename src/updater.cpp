// SPDX-License-Identifier: GPL-3.0-or-later

#include "updater.h"

#include "build_flavor.h"   // NOTEPATRA_BUILD_IS_FULL / _IS_LOCAL_AI
#include "install_kind.h"

#include <QApplication>
#include <QCryptographicHash>
#include <QDesktopServices>
#include <QDir>
#include <QEventLoop>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonValue>
#include <QMessageBox>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QProgressDialog>
#include <QProcess>
#include <QPushButton>
#include <QStandardPaths>
#include <QSysInfo>
#include <QTimer>
#include <QUrl>

namespace Updater {

// ═══════════════════════════════════════════════════════════════════════
// Pure logic — unit-testable, no I/O, no widgets.
// ═══════════════════════════════════════════════════════════════════════

namespace {

// Does `name` match any of `patterns` (plain substring, case-insensitive)?
bool matchesAny(const QString &name, std::initializer_list<const char *> patterns) {
    const QString n = name.toLower();
    for (const char *p : patterns) {
        if (n.contains(QString::fromLatin1(p).toLower())) return true;
    }
    return false;
}

struct Candidate { int priority; QString name, url; qint64 size; };

// The build-flavor a release asset's FILENAME advertises. A release ships up
// to four installers per platform that differ ONLY in edition:
//   Windows: notepatra-<v>.msi              → regular/cloud  Lite  (full=0 ai=0)
//            notepatra-full-<v>.msi          → regular/cloud  Full  (full=1 ai=0)
//            notepatra-local-ai-<v>.msi      → cloud-free     Lite  (full=0 ai=1)
//            notepatra-local-ai-full-<v>.msi → cloud-free     Full  (full=1 ai=1)
//   macOS / Linux mark the Full edition with a "-full" suffix.
// "local-ai" ⇒ cloud-free; "full" ⇒ the DuckDB/WebEngine edition. NB the name
// "notepatra-local-ai-full" advertises BOTH; "notepatra-full" is Full+cloud;
// a bare "notepatra-<v>" is neither. Plain case-insensitive substring tests
// suffice — no other token in our asset names contains "full" or "local-ai".
struct AssetEdition { bool isFull; bool isLocalAI; };
AssetEdition editionOf(const QString &name) {
    const QString n = name.toLower();
    return { n.contains(QLatin1String("full")),
             n.contains(QLatin1String("local-ai")) };
}

// scoreAsset — lower priority number = better. Bands (so the tie-break is
// DETERMINISTIC, not GitHub-array-order-dependent):
//   999          junk (sig / checksum / provenance) — never installed
//   900          unsuitable format / wrong arch / wrong OS → found=false
//   210-230      suitable format, WRONG edition → last resort ONLY
//    10- 30      suitable format, MATCHING edition → the deterministic winner
// On Windows the suitable format is decided by HOW this copy was installed
// (`kind`, see install_kind.h), never by a format ranking: an MSI install is
// offered only .msi files, a per-user setup install only the setup .exe, a
// portable copy only the zip. Offering the per-machine MSI to a per-user
// install would put a second copy in Program Files next to the one in
// %LOCALAPPDATA% (and the reverse loses admin-managed deployment), so a
// release without the matching kind yields found=false and the caller opens
// the release page. Unknown accepts nothing on Windows.
// The 200-point edition penalty dominates the cross-format key (10/20/30), so
// whenever a correct-edition asset exists it is STRICTLY the lowest score —
// pickAssetForPlatform's first-seen-wins `<` can never pick a different one
// regardless of asset order. `wantFull`/`wantLocalAI` describe the RUNNING
// build (compile-time defaults supplied by pickAssetForPlatform()).
Candidate scoreAsset(const QString &name, const QString &url, qint64 size,
                     const QString &platform, const QString &arch,
                     bool wantFull, bool wantLocalAI, InstallKind kind) {
    // Reject signature / checksum / provenance files — we download
    // SHA256SUMS separately; we never try to "install" a .sig or .pem.
    const QString nLower = name.toLower();
    if (nLower.endsWith(".sig") || nLower.endsWith(".pem") ||
        nLower.endsWith(".cert") || nLower.endsWith(".sbom.json") ||
        nLower == "sha256sums" || nLower.contains("attestation"))
        return { 999, name, url, size };
    // The MCP sidecar ships beside the editor (notepatra-mcp-windows-x64.zip,
    // notepatra-mcp-linux-arm64.tar.gz, notepatra-mcp.mcpb). It is not the
    // editor: without this, a portable Windows copy or a Linux ARM64 copy
    // would tie with it and the pick would depend on GitHub's asset order.
    if (nLower.startsWith("notepatra-mcp"))
        return { 999, name, url, size };

    // ── format (edition-independent secondary key) ──────────────────────
    // Windows: only the format of this install's kind; arch-matched dmg on
    // macOS; AppImage > tar.gz on Linux. Unsuitable format / wrong arch
    // stays at 900.
    int fmt = 900;
    if (platform == "windows") {
        switch (kind) {
        case InstallKind::Msi:
            if (nLower.endsWith(".msi")) fmt = 10;
            break;
        case InstallKind::PerUserSetup:
            if (nLower.endsWith(".exe") && nLower.contains("setup")) fmt = 20;
            break;
        case InstallKind::Portable:
            if (nLower.endsWith(".zip") && nLower.contains("windows")) fmt = 30;
            break;
        case InstallKind::Unknown:
            break;
        }
    } else if (platform == "macos") {
        if (matchesAny(name, {".dmg"})) {
            // Prefer arch-matched DMG if the release separates them.
            if (arch == "arm64" && matchesAny(name, {"arm64", "aarch64", "apple"}))
                fmt = 10;
            else if (arch == "x86_64" && matchesAny(name, {"x86_64", "x64", "intel"}))
                fmt = 10;
            else
                fmt = 20;
        }
    } else { // linux
        if (matchesAny(name, {".appimage"})) {
            if (arch == "aarch64" && matchesAny(name, {"aarch64", "arm64"}))
                fmt = 10;
            else if (arch == "x86_64" && matchesAny(name, {"x86_64", "x64", "amd64"}))
                fmt = 10;
            else if (arch == "x86_64")   // no arch token — x86_64 by convention
                fmt = 20;
        } else if (matchesAny(name, {".tar.gz", ".tar.xz", ".tgz"})) {
            if (arch == "aarch64" && matchesAny(name, {"aarch64", "arm64"}))
                fmt = 30;
            else if (arch == "x86_64" && matchesAny(name, {"x86_64", "x64", "amd64"}))
                fmt = 30;
        }
    }
    if (fmt >= 900) return { 900, name, url, size };

    // ── edition match (DOMINANT key) ──────────────────────────────────
    // Same isFull AND same isLocalAI → penalty 0 (the correct variant wins).
    // Any mismatch → +200 so it's only ever chosen when NO correct-edition
    // asset is present (degraded release), never over a matching one.
    const AssetEdition ae = editionOf(name);
    const bool editionMatches =
        (ae.isFull == wantFull) && (ae.isLocalAI == wantLocalAI);
    return { fmt + (editionMatches ? 0 : 200), name, url, size };
}

// Normalise QSysInfo names to our three buckets.
QString detectPlatform() {
#if defined(Q_OS_WIN)
    return "windows";
#elif defined(Q_OS_MAC)
    return "macos";
#else
    return "linux";
#endif
}

QString detectArch() {
    const QString cpu = QSysInfo::currentCpuArchitecture();
    if (cpu.contains("arm64", Qt::CaseInsensitive) ||
        cpu.contains("aarch64", Qt::CaseInsensitive))
        return "aarch64";
    return "x86_64";
}

} // anon namespace

PickedAsset pickAssetForPlatformEx(const QJsonArray &assets,
                                   const QString &platform,
                                   const QString &arch,
                                   bool isFull, bool isLocalAI,
                                   InstallKind kind) {
    int best = 999;
    PickedAsset picked;
    for (const QJsonValue &v : assets) {
        if (!v.isObject()) continue;
        const QJsonObject o = v.toObject();
        const QString name = o.value("name").toString();
        const QString url  = o.value("browser_download_url").toString();
        const qint64 size  = static_cast<qint64>(o.value("size").toDouble());
        if (name.isEmpty() || url.isEmpty()) continue;
        Candidate c = scoreAsset(name, url, size, platform, arch,
                                 isFull, isLocalAI, kind);
        if (c.priority < best) {
            best = c.priority;
            picked.name = c.name;
            picked.downloadUrl = c.url;
            picked.sizeBytes = c.size;
        }
    }
    // Installable = some suitable-platform asset was found. That INCLUDES a
    // wrong-edition last resort (penalty band 200-230) so a Full user still
    // gets an installer on a release that shipped only the Lite variant. Only
    // the 900 (wrong OS/arch) and 999 (junk) bands mean "nothing usable".
    picked.found = (best < 900);
    return picked;
}

static InstallKind runningInstallKind() {
    // Only Windows has more than one way to install; elsewhere the kind is
    // not consulted (Portable is a placeholder).
    if (detectPlatform() != "windows") return InstallKind::Portable;
    return detectInstallKind(
        readWindowsInstallFacts(QCoreApplication::applicationFilePath()));
}

PickedAsset pickAssetForPlatform(const QJsonArray &assets) {
    // Production entry: detect platform + arch + install kind at runtime,
    // edition at compile time (this binary's own flavor). Delegates to the
    // testable Ex overload.
    return pickAssetForPlatformEx(assets, detectPlatform(), detectArch(),
                                  NOTEPATRA_BUILD_IS_FULL != 0,
                                  NOTEPATRA_BUILD_IS_LOCAL_AI != 0,
                                  runningInstallKind());
}

Handoff handoffFor(const QString &platform, const QString &fileName) {
    const QString n = fileName.toLower();
    if (platform == "windows") {
        if (n.endsWith(".msi")) return Handoff::Msiexec;
        if (n.endsWith(".exe")) return Handoff::RunInstaller;
        return Handoff::ShowFolder;     // the portable zip: the user unpacks it
    }
    if (platform == "macos" && n.endsWith(".dmg")) return Handoff::OpenDiskImage;
    return Handoff::ShowFolder;
}

QString parseSha256For(const QString &sha256SumsBody, const QString &filename) {
    // Format per GNU `sha256sum`:  "<64 hex chars>  <filename>"
    // Tolerate Windows CRLFs, blank lines, comment lines, leading `*`
    // on the filename (binary-mode marker).
    const QStringList lines = sha256SumsBody.split(QRegExp("[\r\n]+"),
                                                   Qt::SkipEmptyParts);
    for (const QString &raw : lines) {
        const QString line = raw.trimmed();
        if (line.isEmpty() || line.startsWith('#')) continue;
        // Split on first run of whitespace
        const int sp = line.indexOf(QRegExp("\\s+"));
        if (sp < 0) continue;
        const QString hash = line.left(sp).trimmed().toLower();
        QString file = line.mid(sp).trimmed();
        if (file.startsWith('*')) file.remove(0, 1);
        if (hash.size() != 64) continue;
        // Accept either bare basename or any path ending in basename
        if (file == filename ||
            file.endsWith(QStringLiteral("/") + filename) ||
            file.endsWith(QStringLiteral("\\") + filename))
            return hash;
    }
    return QString();
}

// ═══════════════════════════════════════════════════════════════════════
// Interactive download + install — safety-critical code.
// ═══════════════════════════════════════════════════════════════════════

namespace {

// Best-effort cleanup: delete the .part file if it exists. Never fails
// loudly — if the file is gone we don't care.
void cleanupPart(const QString &partPath) {
    if (partPath.isEmpty()) return;
    QFile f(partPath);
    if (f.exists()) f.remove();
}

// Compute SHA-256 hex digest of a file streamed in 1 MB chunks so huge
// installer payloads don't balloon RAM. Returns empty on open error.
QString sha256OfFile(const QString &path) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return QString();
    QCryptographicHash h(QCryptographicHash::Sha256);
    while (!f.atEnd()) {
        const QByteArray chunk = f.read(1 << 20);   // 1 MB
        if (chunk.isEmpty()) break;
        h.addData(chunk);
    }
    return QString::fromLatin1(h.result().toHex());
}

// Safe downloader used for both the artifact (with progress) and the
// SHA256SUMS file (quick, no progress). Writes to `outPath`. Returns
// the reply's error code. If cancelled via the progress dialog the
// partially-written file is deleted before returning.
QNetworkReply::NetworkError downloadTo(QNetworkAccessManager &nam,
                                       const QUrl &url, const QString &outPath,
                                       QProgressDialog *progress,
                                       qint64 expectedSize) {
    QNetworkRequest req(url);
    req.setRawHeader("User-Agent", "Notepatra-Updater");
    req.setAttribute(QNetworkRequest::RedirectPolicyAttribute,
                     QNetworkRequest::NoLessSafeRedirectPolicy);
    req.setAttribute(QNetworkRequest::AutoDeleteReplyOnFinishAttribute, false);

    QNetworkReply *reply = nam.get(req);

    // The names are fixed (<asset>.part, SHA256SUMS.<tag>) in the Downloads
    // folder: never write through whatever is already there. A leftover file
    // or a planted symlink is removed (a symlink itself, never its target),
    // then the file is created exclusively, so a link that reappears in
    // between fails the download instead of redirecting it.
    if (QFileInfo(outPath).isSymLink() || QFileInfo::exists(outPath))
        QFile::remove(outPath);
    QFile out(outPath);
    if (!out.open(QIODevice::WriteOnly | QIODevice::NewOnly)) {
        reply->abort();
        reply->deleteLater();
        return QNetworkReply::ContentAccessDenied;
    }

    bool cancelled = false;
    QEventLoop loop;
    QObject::connect(reply, &QNetworkReply::readyRead, &loop, [reply, &out]() {
        out.write(reply->readAll());
    });
    QObject::connect(reply, &QNetworkReply::downloadProgress, &loop,
        [progress, expectedSize](qint64 received, qint64 total) {
            if (!progress) return;
            qint64 max = total > 0 ? total : expectedSize;
            if (max > 0) {
                progress->setMaximum(int(max / 1024));
                progress->setValue(int(received / 1024));
            }
            const double mbR = received / (1024.0 * 1024.0);
            const double mbT = max / (1024.0 * 1024.0);
            if (max > 0)
                progress->setLabelText(QCoreApplication::translate("Updater", "Downloading — %1 / %2 MB")
                                           .arg(mbR, 0, 'f', 1).arg(mbT, 0, 'f', 1));
            else
                progress->setLabelText(QCoreApplication::translate("Updater", "Downloading — %1 MB")
                                           .arg(mbR, 0, 'f', 1));
        });
    if (progress) {
        QObject::connect(progress, &QProgressDialog::canceled, reply,
            [reply, &cancelled]() {
                cancelled = true;
                reply->abort();
            });
    }
    QObject::connect(reply, &QNetworkReply::finished, &loop, &QEventLoop::quit);
    loop.exec();

    // Flush any tail bytes the readyRead handler missed
    out.write(reply->readAll());
    out.close();

    QNetworkReply::NetworkError err = reply->error();
    reply->deleteLater();

    if (cancelled) {
        cleanupPart(outPath);
        return QNetworkReply::OperationCanceledError;
    }
    if (err != QNetworkReply::NoError) {
        cleanupPart(outPath);
    }
    return err;
}

// Launch the native installer / handoff for the verified file, or
// show the containing folder for Linux. Returns true on successful
// handoff (user may still click through further UI, but we've done
// our part). Never modifies the running binary.
bool handoffToInstaller(QWidget *parent, const QString &finalPath,
                        Handoff how) {
    const QFileInfo fi(finalPath);
    switch (how) {
    case Handoff::Msiexec:
    case Handoff::RunInstaller: {
        // Launch the MSI / setup.exe with UI visible — the installer has its
        // own UAC prompt and rollback. We intentionally do NOT pass /quiet,
        // so the user sees every step and can cancel.
        QString program;
        QStringList args;
        if (how == Handoff::Msiexec) {
            program = "msiexec";
            args << "/i" << QDir::toNativeSeparators(finalPath);
        } else {
            program = QDir::toNativeSeparators(finalPath);  // per-user setup.exe
        }
        const bool ok = QProcess::startDetached(program, args);
        if (!ok) {
            QMessageBox::warning(parent, QCoreApplication::translate("Updater", "Launch Installer"),
                QCoreApplication::translate("Updater", "Could not launch the installer:\n%1\n\nThe file has been downloaded and verified. You can run it manually.")
                    .arg(QDir::toNativeSeparators(finalPath)));
        }
        return ok;
    }
    case Handoff::OpenDiskImage: {
        // `open` mounts the DMG in Finder. User drags Notepatra.app to
        // /Applications — standard macOS replace-confirm dialog. No
        // way this can break the running app.
        const bool ok = QProcess::startDetached("open", { finalPath });
        if (!ok) {
            QMessageBox::warning(parent, QCoreApplication::translate("Updater", "Open DMG"),
                QCoreApplication::translate("Updater", "Could not open the disk image.\nIt has been downloaded to:\n%1")
                    .arg(finalPath));
        }
        return ok;
    }
    case Handoff::ShowFolder:
        break;
    }
    // Linux, and the Windows portable zip — the safest handoff: open the
    // containing folder and let the user put the new files in place. This
    // NEVER modifies the running binary; swapping is a conscious manual step
    // the user controls. Our contribution is picking the right file +
    // verifying its SHA-256, both of which users typically skip.
    QFile(finalPath).setPermissions(QFile(finalPath).permissions() |
                                    QFile::ExeOwner | QFile::ExeUser |
                                    QFile::ExeGroup | QFile::ExeOther);
    const QUrl folderUrl = QUrl::fromLocalFile(fi.absolutePath());
    QDesktopServices::openUrl(folderUrl);
    return true;
}

} // anon namespace

bool installReleaseInteractive(QWidget *parent,
                               const QJsonArray &assets,
                               const QString &tagName,
                               const QString &releaseHtmlUrl) {
    const QString platform = detectPlatform();

    // ─── Step 1: pick the asset ──────────────────────────────────
    // Same selection as pickAssetForPlatform(); the install kind is kept
    // here so the "nothing to offer" message can say why.
    const InstallKind kind = runningInstallKind();
    PickedAsset picked = pickAssetForPlatformEx(assets, platform, detectArch(),
                                                NOTEPATRA_BUILD_IS_FULL != 0,
                                                NOTEPATRA_BUILD_IS_LOCAL_AI != 0,
                                                kind);
    if (!picked.found) {
        QString why;
        if (platform == "windows" && kind == InstallKind::Unknown)
            why = QCoreApplication::translate("Updater", "Notepatra could not tell how this copy was "
                              "installed, so it will not guess which installer "
                              "to use.");
        else if (platform == "windows")
            why = QCoreApplication::translate("Updater", "This release has no %1 download, the kind of "
                              "install this copy came from. Notepatra will not "
                              "switch it to a different kind of install.")
                      .arg(installKindLabel(kind));
        else
            why = QCoreApplication::translate("Updater", "No installer matching your platform was found "
                              "in this release.");
        QMessageBox::information(parent, QCoreApplication::translate("Updater", "Update"),
            QCoreApplication::translate("Updater", "%1 Opening the release page so you can pick a "
                        "download manually.\n\n"
                        "Your current installation is untouched.").arg(why));
        QDesktopServices::openUrl(QUrl(releaseHtmlUrl));
        return false;
    }

    // ─── Step 2: find SHA256SUMS in the same release ─────────────
    QString sumsUrl;
    for (const QJsonValue &v : assets) {
        if (!v.isObject()) continue;
        const QString n = v.toObject().value("name").toString();
        if (n.compare("SHA256SUMS", Qt::CaseInsensitive) == 0) {
            sumsUrl = v.toObject().value("browser_download_url").toString();
            break;
        }
    }
    if (sumsUrl.isEmpty()) {
        // No SHA256SUMS file published — refuse to auto-install. We
        // will not execute anything we can't verify.
        QMessageBox::warning(parent, QCoreApplication::translate("Updater", "Update"),
            QCoreApplication::translate("Updater", "This release does not publish a SHA256SUMS file, so "
                        "we cannot verify the download. Opening the release "
                        "page so you can download + verify manually.\n\n"
                        "Your current installation is untouched."));
        QDesktopServices::openUrl(QUrl(releaseHtmlUrl));
        return false;
    }

    // ─── Step 3: prepare the download directory ──────────────────
    const QString dlDir = QStandardPaths::writableLocation(
        QStandardPaths::DownloadLocation);
    if (dlDir.isEmpty() || !QDir().mkpath(dlDir)) {
        QMessageBox::warning(parent, QCoreApplication::translate("Updater", "Update"),
            QCoreApplication::translate("Updater", "Could not locate a writable Downloads folder. Aborting.\n\n"
                        "Your current installation is untouched."));
        return false;
    }
    const QString partPath = dlDir + "/" + picked.name + ".part";
    const QString finalPath = dlDir + "/" + picked.name;
    const QString sumsPath = dlDir + "/SHA256SUMS." + tagName;

    // Clean any leftover .part from a previous aborted run
    cleanupPart(partPath);

    // ─── Step 4: progress dialog + download ──────────────────────
    QProgressDialog progress(parent);
    progress.setWindowTitle(QCoreApplication::translate("Updater", "Downloading Notepatra %1").arg(tagName));
    progress.setLabelText(QCoreApplication::translate("Updater", "Starting download…"));
    progress.setMinimum(0);
    progress.setMaximum(0);       // indeterminate until first progress tick
    progress.setCancelButtonText(QCoreApplication::translate("Updater", "Cancel"));
    progress.setAutoClose(false);
    progress.setAutoReset(false);
    progress.setMinimumWidth(460);
    progress.setWindowModality(Qt::WindowModal);
    progress.show();

    QNetworkAccessManager nam;

    const auto partErr = downloadTo(nam, QUrl(picked.downloadUrl), partPath,
                                    &progress, picked.sizeBytes);
    if (partErr == QNetworkReply::OperationCanceledError) {
        // User cancelled — already cleaned up
        progress.cancel();
        return false;
    }
    if (partErr != QNetworkReply::NoError) {
        progress.cancel();
        cleanupPart(partPath);
        QMessageBox::warning(parent, QCoreApplication::translate("Updater", "Download Failed"),
            QCoreApplication::translate("Updater", "The download did not complete. Your current "
                        "installation is untouched.\n\nYou can try again "
                        "later."));
        return false;
    }

    // Fetch SHA256SUMS separately — fast, no progress UI
    progress.setLabelText(QCoreApplication::translate("Updater", "Verifying checksum…"));
    QApplication::processEvents();
    const auto sumsErr = downloadTo(nam, QUrl(sumsUrl), sumsPath, nullptr, 0);
    if (sumsErr != QNetworkReply::NoError) {
        progress.cancel();
        cleanupPart(partPath);
        QFile(sumsPath).remove();
        QMessageBox::warning(parent, QCoreApplication::translate("Updater", "Checksum Unreachable"),
            QCoreApplication::translate("Updater", "Could not download the SHA256SUMS file. Refusing "
                        "to install an unverified download.\n\nYour current "
                        "installation is untouched."));
        return false;
    }

    // ─── Step 5: verify SHA-256 ──────────────────────────────────
    QFile sf(sumsPath);
    QString expected;
    if (sf.open(QIODevice::ReadOnly)) {
        expected = parseSha256For(QString::fromUtf8(sf.readAll()), picked.name);
        sf.close();
    }
    QFile(sumsPath).remove();   // done with it
    if (expected.isEmpty()) {
        progress.cancel();
        cleanupPart(partPath);
        QMessageBox::warning(parent, QCoreApplication::translate("Updater", "Checksum Missing"),
            QCoreApplication::translate("Updater", "The SHA256SUMS file does not list %1. Refusing to "
                        "install an unverified download.\n\nYour current "
                        "installation is untouched.").arg(picked.name));
        return false;
    }
    const QString actual = sha256OfFile(partPath);
    if (actual.compare(expected, Qt::CaseInsensitive) != 0) {
        progress.cancel();
        cleanupPart(partPath);
        QMessageBox::critical(parent, QCoreApplication::translate("Updater", "Checksum Mismatch"),
            QCoreApplication::translate("Updater", "The download does not match the expected SHA-256. "
                        "It may have been corrupted in transit.\n\n"
                        "Expected: %1\nActual:&nbsp;&nbsp; %2\n\n"
                        "The download has been deleted. Your current "
                        "installation is untouched.")
                .arg(expected, actual));
        return false;
    }

    // ─── Step 5.5: optional cosign signature verification ────────
    // If cosign is installed locally, additionally verify the Sigstore
    // signature for this artifact. SHA-256 proves the file matches what
    // GitHub Releases lists — but if an attacker compromised the release
    // (rogue token, GH support takeover) they can recompute SHA256SUMS to
    // match the malicious binary. cosign verifies that the artifact was
    // signed by the keyless OIDC token of this repo's release workflow at
    // this tag, which a compromised release token cannot forge without
    // also compromising Sigstore + the Rekor transparency log.
    //
    // Behaviour:
    //  - cosign not on PATH → silently skip (most users don't have cosign)
    //  - cosign present but .sig/.pem assets missing from release → warn-skip
    //    (old releases pre-v0.1.60 didn't ship sigs)
    //  - cosign present AND sig/pem present → HARD-FAIL on mismatch
    const QString cosignPath = QStandardPaths::findExecutable("cosign");
    if (!cosignPath.isEmpty()) {
        QString sigUrl, pemUrl;
        for (const QJsonValue &v : assets) {
            if (!v.isObject()) continue;
            const QString n = v.toObject().value("name").toString();
            if (n == picked.name + ".sig") {
                sigUrl = v.toObject().value("browser_download_url").toString();
            } else if (n == picked.name + ".pem") {
                pemUrl = v.toObject().value("browser_download_url").toString();
            }
        }
        if (!sigUrl.isEmpty() && !pemUrl.isEmpty()) {
            progress.setLabelText(QCoreApplication::translate("Updater", "Verifying signature…"));
            QApplication::processEvents();
            const QString sigPath = dlDir + "/" + picked.name + ".sig";
            const QString pemPath = dlDir + "/" + picked.name + ".pem";
            const auto sigErr = downloadTo(nam, QUrl(sigUrl), sigPath, nullptr, 0);
            const auto pemErr = downloadTo(nam, QUrl(pemUrl), pemPath, nullptr, 0);
            if (sigErr == QNetworkReply::NoError && pemErr == QNetworkReply::NoError) {
                QProcess proc;
                const QString identityRegex = QString(
                    "^https://github.com/singhpratech/notepatra/"
                    "\\.github/workflows/.+@refs/tags/%1$").arg(tagName);
                const QStringList args = {
                    QStringLiteral("verify-blob"),
                    QStringLiteral("--certificate"), pemPath,
                    QStringLiteral("--signature"), sigPath,
                    QStringLiteral("--certificate-identity-regexp"), identityRegex,
                    QStringLiteral("--certificate-oidc-issuer"),
                    QStringLiteral("https://token.actions.githubusercontent.com"),
                    partPath
                };
                proc.start(cosignPath, args);
                const bool finished = proc.waitForFinished(60000);  // 60s timeout
                const int rc = finished ? proc.exitCode() : -1;
                const QString stderrText = QString::fromUtf8(proc.readAllStandardError());
                QFile(sigPath).remove();
                QFile(pemPath).remove();
                if (rc != 0) {
                    progress.cancel();
                    cleanupPart(partPath);
                    QMessageBox::critical(parent, QCoreApplication::translate("Updater", "Signature Verification Failed"),
                        QCoreApplication::translate("Updater", "<b>Cosign signature verification failed.</b><br><br>"
                                    "The downloaded file (<code>%1</code>) does not appear "
                                    "to be a legitimate signed build of Notepatra %2. "
                                    "Refusing to install.<br><br>"
                                    "The download has been deleted. Your current "
                                    "installation is untouched.<br><br>"
                                    "<small>cosign stderr: %3</small>")
                            .arg(picked.name, tagName, stderrText.toHtmlEscaped()));
                    return false;
                }
                // cosign verified — proceed to atomic rename
            } else {
                QFile(sigPath).remove();
                QFile(pemPath).remove();
                // Could not fetch sig/pem — SHA still verified, proceed
            }
        }
        // sigUrl or pemUrl missing from release → SHA-only path (silent)
    }

    // ─── Step 6: move .part → a final file in Downloads ──────────
    // Normally that's `<name>`. But if a same-named file from a prior
    // attempt is still there and we can't remove it, fall back to a
    // deduplicated name so the move ALWAYS lands — instead of failing with
    // "Could not finalize." This is the macOS bug: a .dmg the updater
    // previously `open`ed stays MOUNTED in Finder, and macOS refuses to
    // delete a mounted image's backing file, so the old remove()+rename()
    // wedged on every retry. POSIX rename is atomic within the same dir.
    QString dest = finalPath;
    // NP-ATOMIC-REVIEWED: conditional remove of a stale download; falls back to a fresh name.
    if (QFile::exists(dest) && !QFile::remove(dest))
        dest = uniqueDestPath(finalPath);
    if (!QFile::rename(partPath, dest)) {
        // Last resort: copy + remove (covers odd filesystems / a busy
        // source handle). `dest` is guaranteed not to pre-exist here.
        if (!(QFile::copy(partPath, dest) && QFile::remove(partPath))) {
            cleanupPart(partPath);
            QMessageBox::warning(parent, QCoreApplication::translate("Updater", "Rename Failed"),
                QCoreApplication::translate("Updater", "Could not finalize the download file. Your current "
                            "installation is untouched."));
            return false;
        }
    }

    progress.setValue(progress.maximum());
    progress.close();

    // ─── Step 7: confirm + hand off to OS installer ──────────────
    const Handoff how = handoffFor(platform, dest);
    const bool runsInstaller = how == Handoff::Msiexec || how == Handoff::RunInstaller;
    QString msg;
    if (platform == "windows" && !runsInstaller) {
        // Portable copy: the verified zip is unpacked by the user over the
        // folder this copy runs from. Nothing is launched and nothing quits.
        msg = QCoreApplication::translate("Updater", 
            "<b>Download verified.</b><br><br>"
            "Notepatra %1 has been saved to your Downloads folder:<br>"
            "<code>%2</code><br><br>"
            "We'll open the folder. Close Notepatra, then unpack the zip over "
            "the folder this copy runs from:<br><code>%3</code><br><br>"
            "Your current installation is untouched until you do.")
              .arg(tagName, QDir::toNativeSeparators(dest),
                   QDir::toNativeSeparators(QCoreApplication::applicationDirPath()));
    } else if (platform == "windows") {
        msg = QCoreApplication::translate("Updater", 
            "<b>Download verified.</b><br><br>"
            "Notepatra %1 is ready to install.<br><br>"
            "<b>This running copy of Notepatra will close now</b> so the "
            "installer can replace it — otherwise Windows will refuse with "
            "&ldquo;app already running.&rdquo; Make sure you've saved any "
            "open files before continuing.<br><br>"
            "The installer launches immediately after; Windows will ask for "
            "permission — accept it to complete the install.")
              .arg(tagName);
    } else if (platform == "macos") {
        msg = QCoreApplication::translate("Updater", 
            "<b>Download verified.</b><br><br>"
            "The Notepatra %1 disk image will open in Finder. Drag "
            "Notepatra.app into your Applications folder to replace the "
            "current version.<br><br>"
            "Your current installation is untouched until you drop the "
            "new one in.")
              .arg(tagName);
    } else {
        // Linux ships either an AppImage (drop-in replace) or a .tar.gz
        // (extract + replace the bare `notepatra` binary). Tailor the
        // instructions to what was actually downloaded — telling a user to
        // "move the new AppImage into place" when they downloaded a tarball
        // is the bug fixed by https://github.com/singhpratech/notepatra/issues/12.
        const QString lowerName = picked.name.toLower();
        const bool isAppImage = lowerName.endsWith(".appimage");
        const bool isTarball = lowerName.endsWith(".tar.gz")
                            || lowerName.endsWith(".tgz")
                            || lowerName.endsWith(".tar.xz");
        // One whole sentence per download kind, so a translation never has to
        // fit a clause into a fixed frame.
        if (isAppImage) {
            msg = QCoreApplication::translate("Updater", 
                "<b>Download verified.</b><br><br>"
                "Notepatra %1 has been saved to your Downloads folder:<br>"
                "<code>%2</code><br><br>"
                "We'll open the folder so you can "
                "move the new AppImage into place (e.g. replace your existing "
                "<code>~/.local/bin/notepatra</code> or wherever you keep it). "
                "Don't forget <code>chmod +x</code> if your file manager strips "
                "the executable bit. Your current installation "
                "is untouched.")
                  .arg(tagName, QDir::toNativeSeparators(dest));
        } else if (isTarball) {
            //: %1 = version tag, %2 = downloaded file path, %3 = downloaded file name.
            msg = QCoreApplication::translate("Updater", 
                "<b>Download verified.</b><br><br>"
                "Notepatra %1 has been saved to your Downloads folder:<br>"
                "<code>%2</code><br><br>"
                "We'll open the folder so you can "
                "extract the tarball and replace the existing "
                "<code>notepatra</code> binary "
                "(typically <code>~/.local/bin/notepatra</code> if you used "
                "the install script, or <code>/usr/local/bin/notepatra</code> "
                "for a system-wide install). Example: "
                "<code>tar xzf %3 &amp;&amp; mv notepatra ~/.local/bin/</code>. "
                "Your current installation "
                "is untouched.")
                  .arg(tagName, QDir::toNativeSeparators(dest), picked.name);
        } else {
            msg = QCoreApplication::translate("Updater", 
                "<b>Download verified.</b><br><br>"
                "Notepatra %1 has been saved to your Downloads folder:<br>"
                "<code>%2</code><br><br>"
                "We'll open the folder so you can "
                "open the downloaded file and replace your current Notepatra "
                "installation with its contents. Your current installation "
                "is untouched.")
                  .arg(tagName, QDir::toNativeSeparators(dest));
        }
    }

    QMessageBox confirm(parent);
    confirm.setWindowTitle(QCoreApplication::translate("Updater", "Ready to Install"));
    confirm.setIcon(QMessageBox::Information);
    confirm.setTextFormat(Qt::RichText);
    confirm.setText(msg);
    const QString goLabel = (platform == "windows" && runsInstaller)
        ? QCoreApplication::translate("Updater", "Close Notepatra && Install")
        : QCoreApplication::translate("Updater", "Continue");
    QPushButton *go = confirm.addButton(goLabel, QMessageBox::AcceptRole);
    confirm.addButton(QCoreApplication::translate("Updater", "Keep file, do it later"),
                      QMessageBox::RejectRole);
    confirm.setDefaultButton(go);
    confirm.exec();

    if (confirm.clickedButton() != go) {
        // User said "later" — the verified file stays in Downloads. No
        // other state changed.
        return false;
    }

    const bool handedOff = handoffToInstaller(parent, dest, how);

    // On Windows the MSI / NSIS installer cannot overwrite a file that's
    // still mapped by the running Notepatra.exe — it errors with "app
    // already running" and the user has to kill the app manually. Quit
    // now that the installer is spawned so it has a clean shot at the
    // binary. macOS drags Notepatra.app into /Applications (no handle on
    // the running bundle), and Linux just shows the folder, so no quit
    // is needed there.
    if (handedOff && platform == "windows" && runsInstaller) {
        // Give the detached installer a beat to latch on to its own
        // process before we pull our event loop out from under it.
        QTimer::singleShot(500, qApp, &QCoreApplication::quit);
    }

    return handedOff;
}

// Return `desired` if nothing is there, else the first free browser-style
// "<stem> (n)<ext>" sibling — e.g. notepatra-macos-arm64.dmg →
// notepatra-macos-arm64 (1).dmg. v0.1.101: the finalize step used to fail
// outright ("Could not finalize the download file") when a same-named file
// from a prior update attempt was still in Downloads and couldn't be
// removed — on macOS that happens when the earlier .dmg is still MOUNTED in
// Finder (macOS won't delete a mounted image's backing file). Landing on a
// fresh name instead of overwriting sidesteps that entirely.
//
// Split on the LAST dot so version-dotted names keep the version in the stem
// (notepatra-0.1.101.msi → "notepatra-0.1.101" + ".msi" → "… (1).msi"). Do
// NOT use QFileInfo::baseName()/completeSuffix(): those split on the FIRST
// dot and would mangle it to "notepatra-0 (1).1.101.msi". Compound archive
// suffixes (.tar.gz etc.) are kept whole so " (n)" never lands mid-suffix.
// Exposed in the header for unit testing (same pattern as
// pickAssetForPlatform / parseSha256For).
QString uniqueDestPath(const QString &desired) {
    if (!QFile::exists(desired)) return desired;
    const QFileInfo fi(desired);
    const QString dir  = fi.absolutePath();
    const QString name = fi.fileName();

    QString stem = name, ext;
    static const QStringList compound = {
        QStringLiteral(".tar.gz"),  QStringLiteral(".tar.xz"),
        QStringLiteral(".tar.bz2"), QStringLiteral(".tar.zst")
    };
    bool matched = false;
    for (const QString &c : compound) {
        if (name.endsWith(c, Qt::CaseInsensitive)) {
            stem = name.left(name.size() - c.size());
            ext  = name.right(c.size());
            matched = true;
            break;
        }
    }
    if (!matched) {
        const int dot = name.lastIndexOf(QLatin1Char('.'));
        if (dot > 0) { stem = name.left(dot); ext = name.mid(dot); }
    }

    for (int n = 1; n < 1000; ++n) {
        const QString cand = dir + QStringLiteral("/") + stem
                           + QStringLiteral(" (") + QString::number(n)
                           + QStringLiteral(")") + ext;
        if (!QFile::exists(cand)) return cand;
    }
    return desired;  // give up after 1000 — the move will then fail loudly
}

} // namespace Updater
