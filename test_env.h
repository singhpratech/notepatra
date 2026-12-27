// SPDX-License-Identifier: GPL-3.0-or-later
//
// npSetEnv sets an environment variable to a path that may hold non-ASCII.
// On Windows Qt 5's qputenv hands the bytes to _putenv_s, which reads them in
// the ANSI code page, so a UTF-8 "ü" reaches git and other children garbled.
#pragma once

#include <QString>
#include <QtGlobal>

#ifdef Q_OS_WIN
#include <stdlib.h>
#endif

inline bool npSetEnv(const char *name, const QString &value) {
#ifdef Q_OS_WIN
    const QString n = QString::fromLatin1(name);
    return _wputenv_s(reinterpret_cast<const wchar_t *>(n.utf16()),
                      reinterpret_cast<const wchar_t *>(value.utf16())) == 0;
#else
    return qputenv(name, value.toUtf8());
#endif
}
