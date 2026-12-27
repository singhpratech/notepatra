// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_SHELL_CHOICE_H
#define NOTEPATRA_SHELL_CHOICE_H

// Which shell runs a typed command line: the built-in terminal and the
// Agent's approved project commands use the same one, so a command behaves
// the same in both places.
//
// Resolution order:
//   Windows : PowerShell 7 (pwsh) when installed, else Windows PowerShell,
//             else %COMSPEC% (cmd.exe).
//   POSIX   : $SHELL when it names an existing file (the user's login shell),
//             else zsh on macOS, bash, fish, and finally /bin/sh.
//
// Header-only on purpose: several test targets list their sources by hand,
// and a header never breaks their link.

#include <QFileInfo>
#include <QProcessEnvironment>
#include <QString>

struct NpShellChoice {
    QString path;     // full path to the shell binary
    QString flag;     // -c  /  /c  /  -Command
    QString display;  // "bash" / "zsh" / "fish" / "pwsh" / "powershell" / "cmd"

    bool isPowerShell() const {
        return display == QLatin1String("pwsh") || display == QLatin1String("powershell");
    }
    bool isCmd() const { return display == QLatin1String("cmd"); }
};

inline NpShellChoice npDetectShell(
    const QProcessEnvironment &env = QProcessEnvironment::systemEnvironment()) {
#ifdef Q_OS_WIN
    if (QFileInfo::exists(QStringLiteral("C:/Program Files/PowerShell/7/pwsh.exe")))
        return {QStringLiteral("C:/Program Files/PowerShell/7/pwsh.exe"),
                QStringLiteral("-Command"), QStringLiteral("pwsh")};
    if (QFileInfo::exists(QStringLiteral("C:/Windows/System32/WindowsPowerShell/v1.0/powershell.exe")))
        return {QStringLiteral("C:/Windows/System32/WindowsPowerShell/v1.0/powershell.exe"),
                QStringLiteral("-Command"), QStringLiteral("powershell")};
    const QString cs = env.value(QStringLiteral("COMSPEC"), QStringLiteral("C:/Windows/System32/cmd.exe"));
    return {cs, QStringLiteral("/c"), QFileInfo(cs).baseName().toLower()};
#else
    const QString shellEnv = env.value(QStringLiteral("SHELL"));
    if (!shellEnv.isEmpty() && QFileInfo::exists(shellEnv))
        return {shellEnv, QStringLiteral("-c"), QFileInfo(shellEnv).baseName()};
#ifdef Q_OS_MAC
    if (QFileInfo::exists(QStringLiteral("/bin/zsh")))
        return {QStringLiteral("/bin/zsh"), QStringLiteral("-c"), QStringLiteral("zsh")};
#endif
    if (QFileInfo::exists(QStringLiteral("/bin/bash")))
        return {QStringLiteral("/bin/bash"), QStringLiteral("-c"), QStringLiteral("bash")};
    if (QFileInfo::exists(QStringLiteral("/usr/bin/fish")))
        return {QStringLiteral("/usr/bin/fish"), QStringLiteral("-c"), QStringLiteral("fish")};
    return {QStringLiteral("/bin/sh"), QStringLiteral("-c"), QStringLiteral("sh")};
#endif
}

#endif // NOTEPATRA_SHELL_CHOICE_H
