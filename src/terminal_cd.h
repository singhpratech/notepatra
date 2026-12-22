// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef TERMINAL_CD_H
#define TERMINAL_CD_H

#include <QString>

// The directory named by the argument of the terminal's built-in `cd`, with
// shell quoting removed: `cd "नया फ़ोल्डर"`, `cd 'a b'` and `cd नया\ फ़ोल्डर`
// all name the folder "नया फ़ोल्डर". The terminal handles `cd` itself (it
// keeps the working directory between commands), so the shell never got to
// strip the quotes and the folder was "not found".
//
// posix = true: sh rules (single quotes literal; in double quotes \ escapes
// only " \ $ ` and newline; elsewhere \ escapes the next character).
// posix = false (Windows cmd): only double quotes are removed; a backslash
// is a path separator, never an escape.
inline QString terminalCdTarget(const QString &arg, bool posix) {
    QString out;
    const int n = arg.size();
    for (int i = 0; i < n; ++i) {
        const QChar c = arg.at(i);
        if (c == QLatin1Char('"')) {
            for (++i; i < n && arg.at(i) != QLatin1Char('"'); ++i) {
                if (posix && arg.at(i) == QLatin1Char('\\') && i + 1 < n &&
                    QStringLiteral("\"\\$`\n").contains(arg.at(i + 1)))
                    ++i;
                out += arg.at(i);
            }
        } else if (posix && c == QLatin1Char('\'')) {
            for (++i; i < n && arg.at(i) != QLatin1Char('\''); ++i) out += arg.at(i);
        } else if (posix && c == QLatin1Char('\\') && i + 1 < n) {
            out += arg.at(++i);
        } else {
            out += c;
        }
    }
    return out;
}

#endif
