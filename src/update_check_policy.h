// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_UPDATE_CHECK_POLICY_H
#define NOTEPATRA_UPDATE_CHECK_POLICY_H

// Whether MainWindow schedules the automatic update check at startup.
// Help > Check for Updates never consults this.
//
// NOTEPATRA_NO_UPDATE_CHECK set to anything but "" or "0" turns the startup
// check off. The test suite sets it on every ctest test (CMakeLists.txt):
// tests construct real MainWindows that outlive the 3 s startup timer, so
// without it they contacted GitHub, and on a branch older than the newest
// release a modal "new version" box failed or hung them.

#include <QByteArray>
#include <QDateTime>

namespace NpUpdateCheck {

inline constexpr const char *kDisableEnvVar = "NOTEPATRA_NO_UPDATE_CHECK";

inline bool envDisablesStartupCheck(const QByteArray &envValue) {
    return !envValue.isEmpty() && envValue != "0";
}

// settingEnabled = updates/checkOnStartup; lastCheck = updates/lastCheck
// (invalid when never checked); envValue = qgetenv(kDisableEnvVar).
inline bool startupCheckWanted(bool settingEnabled, const QDateTime &lastCheck,
                               const QDateTime &now, const QByteArray &envValue) {
    if (!settingEnabled || envDisablesStartupCheck(envValue))
        return false;
    return !lastCheck.isValid() || lastCheck.secsTo(now) > 24 * 3600;
}

} // namespace NpUpdateCheck

#endif // NOTEPATRA_UPDATE_CHECK_POLICY_H
