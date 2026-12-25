// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_EDIT_JOURNAL_H
#define NOTEPATRA_EDIT_JOURNAL_H

// The edit journal: every change to an unsaved buffer, on disk within a
// fraction of a second, so a crash loses no more than the last moment of
// typing, whatever the size of the file.
//
// Each modified editor has a journal: a file in the recovery folder that
// starts with the text the edits apply to (its base), followed by one
// record per insert or delete, each with its own length and checksum. The
// base is one of
//   - empty (a new buffer),
//   - the file on disk as it was opened or saved: its size and modification
//     time, and a checksum of it taken off the GUI thread, so no copy of a
//     big file is made for its first edits,
//   - a full copy of the text inside the journal (embedded).
// A journal belongs to one base, by generation: a new base is a new file,
// "j-<id>-<generation>.npj". When a journal grows large, or its base is a
// file on disk, a new generation with an embedded copy is written during a
// pause in typing (copied a few megabytes per event-loop turn), and the old
// file is deleted only once the new one is on disk and synced. A bulk
// change that bypasses Scintilla's notifications (a load, a reload, Edit
// anyway) starts a new generation from the new text.
//
// The GUI thread only packs records into memory (a few hundred nanoseconds
// per key); a writer thread checksums and writes them within ~100 ms, which
// survives the application crashing, and syncs them to the disk about once
// a second.
//
// Recovery replays the newest generation whose base still is what it was,
// in order, and stops at the first record that is torn or fails its
// checksum. A base file that changed on disk is never replayed onto: an
// older generation with its own copy is used, or nothing.

#include "edit_journal_hook.h"

#include <QByteArray>
#include <QHash>
#include <QJsonObject>
#include <QObject>
#include <QPointer>
#include <QSet>
#include <QString>
#include <QStringList>
#include <QTimer>

#include <functional>
#include <memory>

class Editor;

namespace NpJournal {

// CRC-32 (the reflected 0xEDB88320 polynomial), continued from `crc`.
quint32 crc32(const void *data, qint64 len, quint32 crc = 0);

enum RecordType : quint8 {
    RecInsert = 1,     // pos, len, payload: the inserted bytes
    RecDelete = 2,     // pos, len
    RecBase = 3,       // the embedded base (first record only), payload: the text
    RecBaseCheck = 4,  // a file base's checksum, payload: CRC-32 of the file; len: its size
    RecCommit = 5,     // ends a batch: len: its inserts and deletes; docLenAfter: the length
};
enum BaseKind : quint32 { BaseEmpty = 0, BaseFile = 1, BaseEmbedded = 2 };

// A record: u32 total length, u8 type, 3 zero bytes, u64 sequence number,
// i64 position, i64 length, i64 document length after it, the payload, and
// u32 CRC-32 of all that came before in the record. Little-endian.
constexpr int kRecordHead = 40;
constexpr int kRecordTail = 4;

struct Header {
    quint32 kind = BaseEmpty;
    quint64 generation = 0;
    quint64 firstSeq = 1;  // sequence number of the first insert or delete
    qint64 baseDocLen = 0;
    // BaseFile: the file and how it becomes the document (JournalBase).
    QString path;
    qint64 fileSize = -1;
    qint64 mtimeMs = -1;
    quint32 decode = 0;
    quint32 bomLen = 0;
    // For a restore that has no session entry: path, tab, enc, eol.
    QJsonObject meta;
};
QByteArray encodeHeader(const Header &h);
// False when `data` does not start with a whole, intact header.
bool decodeHeader(const char *data, qint64 len, Header *h, qint64 *headerLen);

// Packs one record onto `out`; its CRC is filled in later by sealRecords().
void appendRecord(QByteArray &out, RecordType type, quint64 seq, qint64 pos, qint64 len,
                  qint64 docLenAfter, const char *payload, qint64 payloadLen);
// Fills in the CRC of each record packed in buf[0, len).
void sealRecords(char *buf, qint64 len);

QString fileName(const QString &id, quint64 generation);  // "j-<id>-<generation>.npj"
bool parseFileName(const QString &name, QString *id, quint64 *generation);
QString newId();  // 32 hex digits

struct Recovered {
    QByteArray doc;
    Header header;            // of the generation replayed
    quint64 generation = 0;
    quint64 lastSeq = 0;      // of the last record replayed (firstSeq - 1: none)
    quint64 maxGeneration = 0;  // the highest generation on disk
    quint64 maxSeq = 0;         // the latest record of any generation on disk
    int records = 0;
    bool torn = false;        // a bad record ended the replay
    QString note;             // why a newer generation was not used
};
// The text journal `id` in `dir` holds: the newest generation whose base
// is intact, replayed up to its first bad record. False when none is.
bool recover(const QString &dir, const QString &id, Recovered *out);
// The ids that have journal files in `dir`.
QStringList ids(const QString &dir);
// Every journal file of `id` (also those renamed aside by markAside()).
void removeAll(const QString &dir, const QString &id);
// Renames every journal in `dir` (only `id`'s when given) aside
// ("<name>.failed-<stamp>"): kept, but no longer restored (a session
// restore that hung, a journal that cannot be replayed).
void markAside(const QString &dir, qint64 stamp, const QString &id = QString());
// The newest modification time of `id`'s files, in ms since the epoch.
qint64 newestWriteMs(const QString &dir, const QString &id);

// Test seam: the writer thread calls this before each operation, with the
// operation's name ("create", "append", "base-begin", "base-chunk",
// "base-end", "durable", "remove", "hash") and the journal's path. A test
// can delay or record there; production installs none.
using WriterHook = std::function<void(const char *op, const QString &path)>;
void setWriterHookForTesting(WriterHook hook);

}  // namespace NpJournal

class JournalWriter;
class JournalChain;

// The journals of one window's editors, all in one folder.
class EditJournals : public QObject {
    Q_OBJECT
public:
    explicit EditJournals(const QString &dir, QObject *parent = nullptr);
    // Hands every record to the writer, waits for it, syncs: the files stay
    // for the next start (session.json names them).
    ~EditJournals() override;

    QString directory() const { return m_dir; }

    // Journal `e` from now on under `id` (a new one when empty), numbering
    // its generations from `nextGeneration` and its records from `nextSeq`
    // (a restored journal continues its own). A modified `e` gets a journal
    // of its text now.
    void attach(Editor *e, const QString &id = QString(), quint64 nextGeneration = 1,
                quint64 nextSeq = 1);
    // attach(), for an editor attached already whose text is unmodified: it
    // takes over the journal `id` (an orphan restored into it).
    void reattach(Editor *e, const QString &id, quint64 nextGeneration, quint64 nextSeq);
    // The tab was closed: its journal is deleted.
    void discard(Editor *e);
    // The id of the journal holding `e`'s unsaved text; empty when none does
    // (unmodified, not attached, or writing failed).
    QString idFor(Editor *e) const;
    // session.json's "tabName" etc., for a journal restored without a session.
    void setMetaProvider(std::function<QJsonObject(Editor *)> provider) {
        m_meta = std::move(provider);
    }
    QJsonObject metaFor(Editor *e) const { return m_meta ? m_meta(e) : QJsonObject(); }

    // Pause after the last edit before a new generation is copied (1 s;
    // tests shorten it).
    void setQuietMs(int ms) { m_quietMs = ms; }
    int quietMs() const { return m_quietMs; }
    // Hands every packed record to the writer now.
    void flush();
    // A file on disk changed (the file watcher's signal): journals based on
    // it take a copy of their text at the next flush.
    void fileChanged(const QString &path);
    // Flushes, then waits until the writer has written and synced all of it
    // and its replies are handled. False on timeout.
    // `hashes`: also the checksums of file bases still being taken.
    bool waitForWriter(int timeoutMs = 30000, bool hashes = true);

    // For tests and the status of a tab.
    struct Stats {
        quint64 generation = 0;
        bool fileBase = false;
        bool embedded = false;
        qint64 bytes = 0;    // records in the current generation
        qint64 records = 0;
        bool copying = false;  // a new generation is being copied
        int copies = 0;        // generations copied in a pause so far
        int mismatches = 0;    // changes that did not fit the journal's length
        bool failed = false;
    };
    Stats statsFor(Editor *e) const;

    // Called by the chains.
    void scheduleFlush();
    void needsRotation();
    JournalWriter *writer() const { return m_writer.get(); }
    quint64 nextToken() { return ++m_token; }

private:
    friend class JournalChain;
    friend class JournalWriter;
    void onWritten(const QString &path, bool ok);
    void onDurable(quint64 token, bool ok);
    void onBaseInvalid(const QString &path);
    void rotationTick();
    void copyStep();
    JournalChain *chainFor(Editor *e) const;

    QString m_dir;
    std::unique_ptr<JournalWriter> m_writer;
    QHash<Editor *, JournalChain *> m_chains;
    QSet<Editor *> m_watched;  // their destroyed() is connected
    std::function<QJsonObject(Editor *)> m_meta;
    QTimer m_flushTimer;
    QTimer m_rotationTimer;
    QTimer m_copyTimer;
    int m_quietMs = 1000;
    quint64 m_token = 0;
};

#endif  // NOTEPATRA_EDIT_JOURNAL_H
