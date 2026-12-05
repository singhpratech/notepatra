// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_ATOMIC_WRITE_H
#define NOTEPATRA_ATOMIC_WRITE_H

// ────────────────────────────────────────────────────────────────────
// Durable write-temp-then-replace, done correctly on every platform.
//
// Backstory: four call sites independently implemented "atomic save"
// and every one of them got it wrong the same way —
//
//     QFile::remove(target);            // target is now GONE
//     if (!QFile::rename(tmp, target))  // ...and if this fails, the
//         QFile::remove(tmp);           //    new copy goes too
//
// Qt's QFile::rename refuses to overwrite an existing target, so each
// author removed the target first. That opens a window where the file
// does not exist at all, and if the rename then fails the cleanup
// deletes the temp as well — so BOTH copies are gone and the user's
// file is unrecoverable. Nothing about it was atomic; the error string
// said it was.
//
// It shipped in notes_storage.cpp (every Noter note save), ai_tools.cpp
// (the AI agent writing the user's SOURCE FILES), aipanel.cpp (chat
// history, where the rename result was not even checked) and
// dbconnections.cpp (saved database connections). mainwindow.cpp hit it
// on session.json and fixed it locally with MoveFileExW; aipanel.cpp hit
// it again in v0.1.114 and fixed it locally with QSaveFile. Neither fix
// propagated. This is the single source of truth so a fifth site cannot
// get it wrong — and test_atomic_write.cpp scans src/ to enforce that.
//
// NOTE ON THE SPLIT: the implementation deliberately lives in the .cpp
// rather than inline here. The Windows path needs <windows.h>, and
// pulling that into the top of four large translation units risks macro
// collisions that cannot be reproduced on a Linux dev box. Confining it
// to one TU removes the entire question.
// ────────────────────────────────────────────────────────────────────

#include <QByteArray>
#include <QString>

#include <functional>

class QFile;

namespace NpAtomic {

// Force an open file's payload to STABLE STORAGE. flush() alone only
// drains Qt's userspace buffer into the kernel page cache, so a power
// loss between the replace and the kernel's writeback can surface a
// truncated file under the canonical name. Call BEFORE close().
//
// Returns false if Qt's flush failed (a full disk shows up HERE for a
// small write: write() only filled Qt's buffer and reported success),
// if the platform sync call failed with an I/O error, or if the file has
// no valid descriptor. A file system that cannot sync at all (fsync
// EINVAL/ENOTSUP/ENOSYS, FlushFileBuffers ERROR_INVALID_FUNCTION /
// ERROR_NOT_SUPPORTED) counts as success: nothing more can be done there.
bool syncData(QFile &file);

// Write `bytes` to a NEW, uniquely named sibling of `target`
// (`<target>.<random>.tmp`, created with QIODevice::NewOnly so nothing
// already at a name is opened or followed) and make them durable.
//
// Succeeds only if every step succeeded: the write took every byte, the
// flush, the fsync and the close reported no error, and the file on disk
// has exactly bytes.size() bytes. (A file system that does not support
// fsync at all is accepted without the durability guarantee; a failed
// fsync is not.) On success *tmpPathOut names the closed
// temp, ready for replaceFile() or a no-replace rename. On ANY failure the
// temp is removed, `target` was never touched, and *errorOut says why.
bool writeTempSibling(const QString &target,
                      const QByteArray &bytes,
                      QString *tmpPathOut,
                      QString *errorOut = nullptr);

// ── test seam ─────────────────────────────────────────────────────────
// A full disk cannot be produced portably inside a unit test, so the
// write path asks this hook before each step and treats `true` as that
// step failing the way ENOSPC/EIO would. Production never installs one;
// tests install it, run a write, and clear it again with an empty hook.
// Sync = the fsync fails with an I/O error (the write must fail);
// SyncUnsupported = the file system reports it cannot sync (EINVAL,
// ENOTSUP, ENOSYS / ERROR_INVALID_FUNCTION, ERROR_NOT_SUPPORTED): the
// write goes ahead without the durability guarantee.
enum class FaultPoint { Write, Flush, Sync, SyncUnsupported, Close };
using FaultHook = std::function<bool(FaultPoint point, const QString &tmpPath)>;
void setFaultHookForTesting(FaultHook hook);

// Flush the DIRECTORY entry containing `path`. On POSIX the rename lives
// in the directory's metadata, so without this a power loss right after
// rename(2) can still roll the directory back to the old entry.
// Best-effort; always a no-op on Windows, where NTFS journals the
// MoveFileEx metadata for us.
void syncDirectoryOf(const QString &path);

// Replace `target` with `tmpPath` in a single step.
//
// On success the directory entry is synced too, so the replace is
// durable and not merely visible. On failure `target` is left EXACTLY as
// it was — it is never removed first — the temp is cleaned up, and
// *errorOut (when non-null) carries a platform-specific reason that
// tells the user their file survived.
//
// On POSIX the target's permission bits carry over to the replacement.
//
// The caller is responsible for having already synced the temp file's
// payload via syncData().
bool replaceFile(const QString &tmpPath,
                 const QString &target,
                 QString *errorOut = nullptr);

// Write `bytes` to `target` durably without ever following a symlink: the
// payload goes to a new, uniquely named sibling (writeTempSibling), then
// replaceFile()s the target. A symlink AT `target` is replaced by the
// regular file, never written through; QSaveFile, by contrast, resolves
// such a link and replaces the file it points to. A new target gets the
// default permissions a plain QFile::open would give it.
//
// If any write, flush, fsync or close step fails (a full disk), this
// returns false and `target` is left exactly as it was — it is never
// replaced by a truncated or empty temp.
bool writeFileNoFollow(const QString &target,
                       const QByteArray &bytes,
                       QString *errorOut = nullptr);

}   // namespace NpAtomic

#endif   // NOTEPATRA_ATOMIC_WRITE_H
