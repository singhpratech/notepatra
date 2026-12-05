// SPDX-License-Identifier: GPL-3.0-or-later

#include "atomic_write.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QRandomGenerator>

// <windows.h> is confined to THIS translation unit on purpose — see the
// header's closing note. WIN32_LEAN_AND_MEAN and NOMINMAX keep even this
// TU's macro exposure to a minimum.
#ifdef Q_OS_WIN
#  ifndef WIN32_LEAN_AND_MEAN
#    define WIN32_LEAN_AND_MEAN
#  endif
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  include <windows.h>
#  include <io.h>          // _get_osfhandle
#else
#  include <cerrno>
#  include <cstdio>        // std::rename
#  include <cstring>       // strerror
#  include <fcntl.h>       // open(O_RDONLY) for the directory fsync
#  include <unistd.h>      // fsync, close
#endif

namespace NpAtomic {

namespace {

FaultHook &faultHook() {
    static FaultHook hook;
    return hook;
}

bool faultAt(FaultPoint point, const QString &tmpPath) {
    const FaultHook &hook = faultHook();
    return hook && hook(point, tmpPath);
}

enum class SyncOutcome { Synced, Unsupported, Failed };

// fsync / FlushFileBuffers on the descriptor only (no Qt flush).
//
// "This file system cannot sync" is not "the data did not reach the
// disk": some FUSE, network and special mounts reject fsync with EINVAL /
// ENOTSUP / ENOSYS (macOS returns ENOTSUP on some volumes), and some
// Windows redirectors reject FlushFileBuffers with ERROR_INVALID_FUNCTION
// or ERROR_NOT_SUPPORTED. Saving must keep working there, without the
// durability guarantee. Every other error (EIO, ENOSPC, EDQUOT, ...) is a
// real failure.
SyncOutcome syncDescriptor(QFile &file, QString *why = nullptr) {
    const int fd = file.handle();
    if (fd < 0) return SyncOutcome::Failed;
#ifdef Q_OS_WIN
    HANDLE h = reinterpret_cast<HANDLE>(_get_osfhandle(fd));
    if (h == INVALID_HANDLE_VALUE) return SyncOutcome::Failed;
    if (::FlushFileBuffers(h)) return SyncOutcome::Synced;
    const unsigned long err = ::GetLastError();
    if (err == ERROR_INVALID_FUNCTION || err == ERROR_NOT_SUPPORTED) return SyncOutcome::Unsupported;
    if (why) *why = QStringLiteral("Windows error %1").arg(static_cast<qulonglong>(err));
    return SyncOutcome::Failed;
#else
    int rc;
    do {
        rc = ::fsync(fd);
    } while (rc != 0 && errno == EINTR);
    if (rc == 0) return SyncOutcome::Synced;
    const int err = errno;
    if (err == EINVAL || err == ENOTSUP || err == EOPNOTSUPP || err == ENOSYS)
        return SyncOutcome::Unsupported;
    if (why) *why = QString::fromLocal8Bit(::strerror(err));
    return SyncOutcome::Failed;
#endif
}

}   // namespace

void setFaultHookForTesting(FaultHook hook) {
    faultHook() = std::move(hook);
}

bool syncData(QFile &file) {
    if (!file.isOpen() || !file.flush()) return false;
    return syncDescriptor(file) != SyncOutcome::Failed;
}

void syncDirectoryOf(const QString &path) {
#ifdef Q_OS_WIN
    Q_UNUSED(path);
#else
    const QByteArray dirPath = QFileInfo(path).absolutePath().toLocal8Bit();
    if (dirPath.isEmpty()) return;
    const int dfd = ::open(dirPath.constData(), O_RDONLY);
    if (dfd >= 0) {
        ::fsync(dfd);
        ::close(dfd);
    }
#endif
}

bool replaceFile(const QString &tmpPath,
                 const QString &target,
                 QString *errorOut) {
#ifndef Q_OS_WIN
    // Keep the target's mode bits (an executable script stays +x).
    if (QFileInfo(target).isFile())
        QFile::setPermissions(tmpPath, QFile::permissions(target));
#endif
#ifdef Q_OS_WIN
    // Bind to named locals: utf16() points into the QString, which must
    // outlive the call.
    const QString nativeTmp    = QDir::toNativeSeparators(tmpPath);
    const QString nativeTarget = QDir::toNativeSeparators(target);
    if (!::MoveFileExW(reinterpret_cast<const wchar_t *>(nativeTmp.utf16()),
                       reinterpret_cast<const wchar_t *>(nativeTarget.utf16()),
                       MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        const unsigned long err = ::GetLastError();
        QFile::remove(tmpPath);
        if (errorOut)
            *errorOut = QStringLiteral("Could not replace \"%1\" (Windows error %2). "
                                       "The existing file was left unchanged.")
                            .arg(nativeTarget)
                            .arg(static_cast<qulonglong>(err));
        return false;
    }
#else
    if (std::rename(QFile::encodeName(tmpPath).constData(),
                    QFile::encodeName(target).constData()) != 0) {
        const int err = errno;
        QFile::remove(tmpPath);
        if (errorOut)
            *errorOut = QStringLiteral("Could not replace \"%1\": %2. "
                                       "The existing file was left unchanged.")
                            .arg(target, QString::fromLocal8Bit(::strerror(err)));
        return false;
    }
#endif
    syncDirectoryOf(target);
    return true;
}

bool writeTempSibling(const QString &target, const QByteArray &bytes, QString *tmpPathOut,
                      QString *errorOut) {
    QFile tmp;
    bool opened = false;
    for (int attempt = 0; attempt < 16 && !opened; ++attempt) {
        tmp.setFileName(target + QLatin1Char('.')
                        + QString::number(QRandomGenerator::global()->generate64(), 36)
                        + QStringLiteral(".tmp"));
        // NewOnly = O_CREAT|O_EXCL: an existing file or (even dangling)
        // symlink at the name fails the open instead of being written through.
        opened = tmp.open(QIODevice::WriteOnly | QIODevice::NewOnly);
        if (!opened && !QFileInfo(tmp.fileName()).isSymLink() && !QFileInfo::exists(tmp.fileName()))
            break;  // a real error, not a name collision
    }
    if (!opened) {
        if (errorOut)
            *errorOut = QStringLiteral("Could not create a temporary file next to \"%1\": %2. "
                                       "The existing file was left unchanged.")
                            .arg(QDir::toNativeSeparators(target), tmp.errorString());
        return false;
    }
    const QString tmpPath = tmp.fileName();
    // Every step is checked. A small write only fills Qt's buffer and
    // reports full success even on a full disk; the failure surfaces at
    // flush, fsync or close. Ignoring those once let an EMPTY temp replace
    // the user's file and the save report success.
    auto fail = [&](const QString &why) {
        if (tmp.isOpen()) tmp.close();
        QFile::remove(tmpPath);
        if (errorOut)
            *errorOut = QStringLiteral("Could not write \"%1\": %2. "
                                       "The existing file was left unchanged.")
                            .arg(QDir::toNativeSeparators(target), why);
        return false;
    };
    auto reason = [&tmp](const char *fallback) {
        return tmp.error() != QFileDevice::NoError ? tmp.errorString()
                                                   : QString::fromLatin1(fallback);
    };
    const qint64 n = faultAt(FaultPoint::Write, tmpPath) ? -1 : tmp.write(bytes);
    if (n != bytes.size()) return fail(reason("the write was cut short (is the disk full?)"));
    if (faultAt(FaultPoint::Flush, tmpPath) || !tmp.flush())
        return fail(reason("the data could not be flushed (is the disk full?)"));
    {
        QString why;
        SyncOutcome synced;
        if (faultAt(FaultPoint::SyncUnsupported, tmpPath)) synced = SyncOutcome::Unsupported;
        else if (faultAt(FaultPoint::Sync, tmpPath)) synced = SyncOutcome::Failed;
        else synced = syncDescriptor(tmp, &why);
        // Unsupported: proceed without the durability guarantee.
        if (synced == SyncOutcome::Failed)
            return fail(QStringLiteral("the data could not be forced to disk%1")
                            .arg(why.isEmpty() ? QString() : QStringLiteral(" (%1)").arg(why)));
    }
    tmp.close();
    if (faultAt(FaultPoint::Close, tmpPath) || tmp.error() != QFileDevice::NoError)
        return fail(reason("the file could not be closed cleanly (is the disk full?)"));
    // Belt and braces: the file on disk holds exactly what was asked for.
    if (QFileInfo(tmpPath).size() != bytes.size())
        return fail(QStringLiteral("the written file has the wrong size (is the disk full?)"));
    if (tmpPathOut) *tmpPathOut = tmpPath;
    return true;
}

bool writeFileNoFollow(const QString &target, const QByteArray &bytes, QString *errorOut) {
    QString tmpPath;
    if (!writeTempSibling(target, bytes, &tmpPath, errorOut)) return false;
    return replaceFile(tmpPath, target, errorOut);
}

}   // namespace NpAtomic
