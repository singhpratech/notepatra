// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_LARGE_DOC_H
#define NOTEPATRA_LARGE_DOC_H

// Size limits for big documents, in one place. Each value was measured on
// QScintilla 2.14.1 (the Linux build the app ships against) with generated
// CSV/C++/JSON text; the numbers are in the comments so a later change can
// re-measure instead of guessing.

#include <QtGlobal>

namespace NpLargeDoc {

constexpr qint64 kMiB = 1024 * 1024;

// Word wrap is kept on (when the user has it on) only up to this size.
// Wrapping costs about 0.33-0.4 s of CPU per MB. A document under the limit
// wraps in the background in about a second, and the worst case, jumping to
// the end right after opening, stalls about 0.7 s at 2 MB (1.6 s at 4 MB,
// 3.1 s at 8 MB). Before this limit, wrap stayed on up to 50 MB and a 30 MB
// CSV took 34 s to open.
constexpr qint64 kWrapMaxBytes = 2 * kMiB;

// QScintilla's own word completion (AcsAll / AcsDocument) reads the whole
// document on every key once a word reaches the threshold: about 13 ms per
// key at 2 MB, 30-40 ms at 5-8 MB, 100-150 ms at 16-20 MB. Held back above
// this; the editor's own word completion, a bounded read per key, stays on.
constexpr qint64 kAutoCompleteMaxBytes = 2 * kMiB;

// QScintilla answers every insert and delete notification by counting each
// character before the change (for its accessible, read by nothing unless a
// screen reader runs): about 4.6 ms per MB before the caret, 23 ms a key at
// the end of 5 MB, 1 s at the end of 200 MB. Above this, unless assistive
// technology needs them (NpA11y::fullSupportWanted()), those notifications
// are masked and the editor finishes each change itself
// (Editor::settleChange()).
constexpr qint64 kQuietChangesBytes = 2 * kMiB;

// Above this a document is "large": plain text (no lexer), no brace
// matching, no indent guides, no edge line. A lexer styles lazily, but a jump
// to the end styles everything at about 25-40 ms per MB (0.4 s at 16 MB,
// 1.3 s at 32 MB); brace matching may scan to the end of the document.
constexpr qint64 kLargeDocBytes = 16 * kMiB;

// Unsaved text up to this size is stored in session.json itself. Larger
// buffers go to a raw snapshot file in the recovery folder instead: putting
// them in JSON costs about 5 ms per MB on the GUI thread (text(), escaping,
// writing), 2 s for 200 MB, on every autosave tick while typing.
constexpr qint64 kSessionInlineMaxBytes = 1 * kMiB;

// A snapshot file is the whole buffer, copied on the GUI thread (about 0.5
// ms per MB: 100 ms at 200 MB). Once one exists, a newer one waits while the
// user is typing (an edit in the last kSnapshotQuietMs), so a tick does not
// stall between keys, but never longer than kSnapshotMaxDelayMs. The first
// snapshot of a buffer, and the one at quit, are written at once.
constexpr int kSnapshotQuietMs = 1000;
constexpr int kSnapshotMaxDelayMs = 60 * 1000;

// A line longer than this opens read-only in long-line view (shown in
// pieces). QScintilla lays out a whole line to draw any part of it, at about
// 0.4 us per byte: the first paint of a one-line JSON took 0.33 s at 1 MB,
// 2.1 s at 4 MB, 7.1 s at 16 MB, and a 200 MB one took 76 s to open and over
// a minute per key or scroll.
constexpr qint64 kLongLineBytes = 1 * kMiB;

// Long-line view: the length of each displayed piece of a long line. Each
// visible piece is laid out in full when painted, so this bounds the paint
// cost: for 64 MB cut into 1 KB pieces a Page Down took 27 ms, with 4 KB
// pieces 89 ms. Where a piece ends: Editor::loadLongLineView().
constexpr int kLongLinePieceBytes = 1024;

// Peak memory while opening, as a multiple of the file size, measured after
// the copy reductions (see Editor::loadFile): the core's read buffer plus
// Scintilla's text and style bytes, each with a sixteenth more as room to
// type (Editor::bulkLoad; 3.26x measured at 64 MB). Used by the low-memory
// warning.
constexpr double kLoadPeakPerByte = 3.4;

// Free memory the system reports right now, in bytes; -1 when unknown.
// Linux: MemAvailable from /proc/meminfo; Windows: GlobalMemoryStatusEx;
// macOS: free + inactive + purgeable pages from host_statistics64.
qint64 availableMemoryBytes();

// Roughly how much memory opening a file of `fileBytes` needs.
inline qint64 loadPeakBytes(qint64 fileBytes) {
    return qint64(double(fileBytes) * kLoadPeakPerByte);
}

}  // namespace NpLargeDoc

#endif  // NOTEPATRA_LARGE_DOC_H
