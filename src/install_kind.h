// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_INSTALL_KIND_H
#define NOTEPATRA_INSTALL_KIND_H

#include <QList>
#include <QString>
#include <QStringList>

// How was THIS copy of Notepatra put on a Windows machine? The updater uses
// the answer to offer the same kind of installer again, so an update never
// changes the install scope behind the user's back:
//
//   Msi           per-machine MSI in Program Files (notepatra-<v>.msi and
//                 friends). Updated by the matching MSI only.
//   PerUserSetup  per-user install in %LOCALAPPDATA%\Notepatra, made by the
//                 NSIS setup (notepatra-setup-<v>[-full].exe) or by
//                 docs/install.ps1. Both write the same HKCU Uninstall key and
//                 use the same folder, so the per-user setup updates either.
//   Portable      none of the above claims the folder the exe runs from: an
//                 unpacked zip. Updated by the zip only (never an installer).
//   Unknown       the evidence contradicts itself (an MSI and a per-user
//                 installer both claim this folder) or there is no exe path.
//                 The updater opens the release page instead of guessing.
//
// The decision is a pure function of plain values (detectInstallKind) so it
// is unit-tested on Linux; readWindowsInstallFacts() is the thin Windows-only
// registry reader that fills those values in.
namespace Updater {

enum class InstallKind { Portable, Msi, PerUserSetup, Unknown };

// Publisher written by every Notepatra installer (windows.wxs Manufacturer,
// windows.nsi APP_PUBLISHER, docs/install.ps1). Uninstall entries from any
// other publisher are ignored.
inline constexpr const char *kInstallerPublisher = "Prateek Singh";

struct UninstallEntry {
    QString displayName;
    QString publisher;
    QString installLocation;     // may be empty (MSIs before v0.1.137 left it empty)
    bool windowsInstaller = false; // WindowsInstaller=1 (written by msiexec)
    bool machineWide = false;      // HKLM (true) or HKCU (false)
};

struct WindowsInstallFacts {
    // Absolute path of the running notepatra.exe (either separator).
    QString exePath;
    // HKLM\Software\Prateek Singh\<ProductName> "InstallDir", written by the
    // MSI since v0.1.137. The authoritative MSI signal.
    QStringList msiInstallDirs;
    // HKLM\Software\Classes\*\shell\Edit with <ProductName>\command default
    // values, e.g.  "C:\Program Files\Notepatra\notepatra.exe" "%1".
    // Per-machine, so only the MSI writes them (since v0.1.77); this is how a
    // copy installed by an older MSI, which wrote no InstallDir value and no
    // ARP InstallLocation, is still recognised.
    QStringList machineShellCommands;
    // HKLM + HKCU ...\CurrentVersion\Uninstall\* entries (the reader keeps
    // only Notepatra's; the pure function checks the publisher again).
    QList<UninstallEntry> uninstallEntries;
};

// Decision rules, in order (a folder "matches" when it is the folder that
// holds the running exe; case-insensitive, either separator, trailing
// separator and surrounding quotes ignored):
//   MSI evidence       any msiInstallDirs entry matches; or a WindowsInstaller=1
//                      entry from our publisher has a matching
//                      InstallLocation; or (older MSIs) a machine-wide
//                      WindowsInstaller=1 entry from our publisher exists AND
//                      a machineShellCommands entry launches exactly this exe.
//   per-user evidence  a non-MSI HKCU entry from our publisher has a matching
//                      InstallLocation (NSIS setup, install.ps1).
//   both  -> Unknown;  MSI -> Msi;  per-user -> PerUserSetup;  none -> Portable.
InstallKind detectInstallKind(const WindowsInstallFacts &facts);

// Reads the facts above from the registry (64-bit view, read-only access,
// nothing is created or written). On other platforms returns facts with only
// exePath set, which detectInstallKind() classifies as Portable; the updater
// does not consult the install kind off Windows.
WindowsInstallFacts readWindowsInstallFacts(const QString &exePath);

// "MSI installer", "per-user setup", ... for messages and logs.
QString installKindLabel(InstallKind kind);

// The program in an Explorer shell command line: the first quoted token, or
// everything up to and including ".exe" when unquoted. Pure, tested.
QString exeFromShellCommand(const QString &command);

} // namespace Updater

#endif // NOTEPATRA_INSTALL_KIND_H
