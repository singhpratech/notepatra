// SPDX-License-Identifier: GPL-3.0-or-later

#include "install_kind.h"

#include <QDir>
#include <QCoreApplication>
#include <QObject>
#include <QVector>

#ifdef Q_OS_WIN
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  include <windows.h>
#endif

namespace Updater {

namespace {

// Comparable form of a Windows path, built with string operations only so a
// Linux test can feed it "C:\Program Files\..." paths: surrounding quotes and
// whitespace dropped, '\' -> '/', cleaned, trailing '/' dropped, lowercased
// (NTFS paths are case-insensitive).
QString normPath(QString p) {
    p = p.trimmed();
    if (p.size() >= 2 && p.startsWith(QLatin1Char('"')) && p.endsWith(QLatin1Char('"')))
        p = p.mid(1, p.size() - 2).trimmed();
    if (p.isEmpty()) return QString();
    p.replace(QLatin1Char('\\'), QLatin1Char('/'));
    p = QDir::cleanPath(p);
    while (p.size() > 1 && p.endsWith(QLatin1Char('/'))) p.chop(1);
    return p.toLower();
}

QString parentOf(const QString &normalisedFile) {
    const int slash = normalisedFile.lastIndexOf(QLatin1Char('/'));
    return slash > 0 ? normalisedFile.left(slash) : QString();
}

bool fromUs(const UninstallEntry &e) {
    return e.publisher.trimmed().compare(QLatin1String(kInstallerPublisher),
                                         Qt::CaseInsensitive) == 0;
}

} // namespace

QString exeFromShellCommand(const QString &command) {
    const QString c = command.trimmed();
    if (c.startsWith(QLatin1Char('"'))) {
        const int close = c.indexOf(QLatin1Char('"'), 1);
        return close > 0 ? c.mid(1, close - 1) : QString();
    }
    const int exe = c.indexOf(QLatin1String(".exe"), 0, Qt::CaseInsensitive);
    return exe >= 0 ? c.left(exe + 4) : QString();
}

InstallKind detectInstallKind(const WindowsInstallFacts &facts) {
    const QString exe = normPath(facts.exePath);
    const QString dir = parentOf(exe);
    if (exe.isEmpty() || dir.isEmpty()) return InstallKind::Unknown;

    bool msi = false;
    bool perUser = false;
    bool ourMsiRegistered = false;

    for (const QString &d : facts.msiInstallDirs)
        if (normPath(d) == dir) msi = true;

    for (const UninstallEntry &e : facts.uninstallEntries) {
        if (!fromUs(e)) continue;
        const bool here = normPath(e.installLocation) == dir;
        if (e.windowsInstaller) {
            if (e.machineWide) ourMsiRegistered = true;
            if (here) msi = true;
        } else if (here && !e.machineWide) {
            perUser = true;
        }
    }

    // MSIs before v0.1.137 wrote neither InstallDir nor ARP InstallLocation.
    // Their per-machine "Edit with ..." verb names the installed exe; it only
    // counts while our MSI is still registered (a leftover verb alone is not
    // enough evidence). Compared by folder, like the two rules above: any
    // binary in the MSI's folder is part of that install.
    if (!msi && ourMsiRegistered) {
        for (const QString &cmd : facts.machineShellCommands)
            if (parentOf(normPath(exeFromShellCommand(cmd))) == dir) msi = true;
    }

    if (msi && perUser) return InstallKind::Unknown;
    if (msi) return InstallKind::Msi;
    if (perUser) return InstallKind::PerUserSetup;
    return InstallKind::Portable;
}

QString installKindLabel(InstallKind kind) {
    switch (kind) {
    case InstallKind::Msi:          return QCoreApplication::translate("InstallKind", "MSI installer");
    case InstallKind::PerUserSetup: return QCoreApplication::translate("InstallKind", "per-user setup");
    case InstallKind::Portable:     return QCoreApplication::translate("InstallKind", "portable zip");
    case InstallKind::Unknown:      break;
    }
    return QCoreApplication::translate("InstallKind", "unknown", "install kind");
}

#ifdef Q_OS_WIN
namespace {

// Read-only registry helpers. KEY_WOW64_64KEY: the MSI is x64 and writes the
// 64-bit view; the per-user keys are not redirected either way.
HKEY openRead(HKEY root, const QString &sub) {
    HKEY h = nullptr;
    if (RegOpenKeyExW(root, reinterpret_cast<const wchar_t *>(sub.utf16()), 0,
                      KEY_READ | KEY_WOW64_64KEY, &h) != ERROR_SUCCESS)
        return nullptr;
    return h;
}

QString readString(HKEY key, const wchar_t *name) {
    DWORD type = 0, bytes = 0;
    if (RegQueryValueExW(key, name, nullptr, &type, nullptr, &bytes) != ERROR_SUCCESS ||
        (type != REG_SZ && type != REG_EXPAND_SZ) || bytes == 0 || bytes > 64 * 1024)
        return QString();
    QVector<wchar_t> buf(int(bytes / sizeof(wchar_t)) + 1, 0);
    if (RegQueryValueExW(key, name, nullptr, &type,
                         reinterpret_cast<LPBYTE>(buf.data()), &bytes) != ERROR_SUCCESS)
        return QString();
    return QString::fromWCharArray(buf.constData()); // stops at the first NUL
}

DWORD readDword(HKEY key, const wchar_t *name) {
    DWORD type = 0, value = 0, bytes = sizeof(value);
    if (RegQueryValueExW(key, name, nullptr, &type, reinterpret_cast<LPBYTE>(&value),
                         &bytes) != ERROR_SUCCESS || type != REG_DWORD)
        return 0;
    return value;
}

void readUninstallEntries(HKEY root, bool machineWide, QList<UninstallEntry> &out) {
    HKEY parent = openRead(root, QStringLiteral(
        "Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall"));
    if (!parent) return;
    for (DWORD i = 0;; ++i) {
        wchar_t name[256];
        DWORD len = 256;
        const LONG rc = RegEnumKeyExW(parent, i, name, &len, nullptr, nullptr, nullptr, nullptr);
        if (rc == ERROR_NO_MORE_ITEMS) break;
        if (rc != ERROR_SUCCESS) continue;
        HKEY sub = nullptr;
        if (RegOpenKeyExW(parent, name, 0, KEY_READ | KEY_WOW64_64KEY, &sub) != ERROR_SUCCESS)
            continue;
        UninstallEntry e;
        e.publisher = readString(sub, L"Publisher");
        e.displayName = readString(sub, L"DisplayName");
        e.installLocation = readString(sub, L"InstallLocation");
        e.windowsInstaller = readDword(sub, L"WindowsInstaller") == 1;
        e.machineWide = machineWide;
        RegCloseKey(sub);
        if (e.publisher.compare(QLatin1String(kInstallerPublisher), Qt::CaseInsensitive) == 0)
            out.append(e);
    }
    RegCloseKey(parent);
}

} // namespace
#endif // Q_OS_WIN

WindowsInstallFacts readWindowsInstallFacts(const QString &exePath) {
    WindowsInstallFacts f;
    f.exePath = exePath;
#ifdef Q_OS_WIN
    // Every product name a Notepatra MSI has used (windows.wxs ProductName).
    const QStringList products = { QStringLiteral("Notepatra"),
                                   QStringLiteral("Notepatra Local AI") };
    for (const QString &product : products) {
        if (HKEY k = openRead(HKEY_LOCAL_MACHINE,
                              QStringLiteral("Software\\%1\\%2")
                                  .arg(QString::fromLatin1(kInstallerPublisher), product))) {
            const QString d = readString(k, L"InstallDir");
            if (!d.isEmpty()) f.msiInstallDirs << d;
            RegCloseKey(k);
        }
        if (HKEY k = openRead(HKEY_LOCAL_MACHINE,
                              QStringLiteral("Software\\Classes\\*\\shell\\Edit with %1\\command")
                                  .arg(product))) {
            const QString c = readString(k, nullptr); // the key's default value
            if (!c.isEmpty()) f.machineShellCommands << c;
            RegCloseKey(k);
        }
    }
    readUninstallEntries(HKEY_LOCAL_MACHINE, true, f.uninstallEntries);
    readUninstallEntries(HKEY_CURRENT_USER, false, f.uninstallEntries);
#endif
    return f;
}

} // namespace Updater
