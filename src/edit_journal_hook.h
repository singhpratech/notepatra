// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_EDIT_JOURNAL_HOOK_H
#define NOTEPATRA_EDIT_JOURNAL_HOOK_H

// The seam between an Editor and the edit journal (edit_journal.h). The
// Editor reports every change of its document here; it knows nothing else
// about journals, so code that builds an Editor alone links nothing more.

#include <QString>
#include <QtGlobal>

// What the document was at its last clean point: the text a journal of
// later edits starts from when it starts at that point.
struct JournalBase {
    enum Kind {
        Unknown,  // nothing outside the buffer holds it
        Empty,    // a new, empty buffer
        File,     // `path` as it is on disk (size and modification time below)
    };
    Kind kind = Empty;
    QString path;
    qint64 fileSize = -1;
    qint64 mtimeMs = -1;
    qint64 docLen = 0;  // the document's bytes (UTF-8, without a long-line view's cuts)
    // File: how the file becomes the document. 0: the way Editor::loadFile
    // reads it (RustCore::FileBytes); 1: the file is the document after
    // `bomLen` bytes (a UTF-8 save writes exactly that).
    int decode = 0;
    int bomLen = 0;
};

class EditJournalHook {
public:
    virtual ~EditJournalHook() = default;
    // Scintilla is about to change the document, which is still as it was.
    virtual void aboutToChange() = 0;
    // Scintilla changed the document (typing, undo, redo, Replace All,
    // line-end conversion, a script): `docLenAfter` is its length now.
    virtual void inserted(qint64 pos, const char *text, qint64 len, qint64 docLenAfter) = 0;
    virtual void deleted(qint64 pos, qint64 len, qint64 docLenAfter) = 0;
    // The whole document was replaced without change notifications (a bulk
    // load): `bytes` is the new document, without a long-line view's cuts.
    virtual void replaced(const char *bytes, qint64 len, bool modified) = 0;
    // The document is at its save point again (saved, loaded, or undone).
    virtual void savePointReached() = 0;
};

#endif  // NOTEPATRA_EDIT_JOURNAL_HOOK_H
