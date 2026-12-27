// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_SESSION_SNAPSHOT_H
#define NOTEPATRA_SESSION_SNAPSHOT_H

// Unsaved buffers too big for session.json (over
// NpLargeDoc::kSessionInlineMaxBytes) are kept as raw snapshot files in the
// recovery folder: the editor's UTF-8 bytes, copied on the GUI thread in
// one pass (about 0.5 ms per MB) and written by a worker thread through
// NpAtomic::writeFileNoFollow (temp sibling, fsync, rename). session.json
// names the file. Before this, every autosave tick that followed an edit
// put the whole text into session.json on the GUI thread: 2 s and a 200 MB
// JSON file for a 200 MB buffer, every 5 s while typing.
//
// The names never start with "recovery_" (startup deletes those).

#include <QElapsedTimer>
#include <QHash>
#include <QJsonObject>
#include <QObject>
#include <QPointer>
#include <QSet>
#include <QString>

class Editor;
template <typename T> class QFutureWatcher;

class SessionSnapshots : public QObject {
    Q_OBJECT
public:
    explicit SessionSnapshots(QObject *parent = nullptr);

    // The folder the snapshots live in (MainWindow::recoveryDir()).
    void setDirectory(const QString &dir) { m_dir = dir; }
    QString directory() const { return m_dir; }

    // session.json fields for `e`'s unsaved text: {"unsavedFile": name,
    // "unsavedBytes": size} of the newest snapshot on disk, or an empty
    // object when none has been written yet. Starts a background write when
    // the text changed since the last one and none is in flight; a text
    // whose write failed is not retried until it changes again. Once a
    // snapshot exists, the next waits while `e` is being typed in (see
    // NpLargeDoc::kSnapshotQuietMs), up to kSnapshotMaxDelayMs.
    // `wait`: write now on this thread (quit): the returned snapshot is the
    // current text. `failed`: set when the object is empty because writing
    // failed (the caller keeps the text some other way), not because the
    // first write is still running.
    QJsonObject entryFor(Editor *e, bool wait = false, bool *failed = nullptr);

    // A restored editor whose text is the snapshot `name`: later writes
    // replace that file instead of making a new one.
    void adopt(Editor *e, const QString &name, qint64 bytes);

    // Writes still running.
    int inFlight() const { return m_running; }
    // The pause after the last edit before a newer snapshot is written, and
    // the longest it waits without one (tests shorten them).
    void setTiming(int quietMs, int maxDelayMs) {
        m_quietMs = quietMs;
        m_maxDelayMs = maxDelayMs;
    }
    // Blocks until every running write is done (quit, tests).
    void waitForWrites();

    // Deletes the snapshot files this window made that `referenced` (the
    // names in the session.json just written) no longer lists: tabs closed,
    // saved, or small again. Never one being written.
    void dropUnreferenced(const QSet<QString> &referenced);

    // Startup, after a restore of this folder's session: deletes snapshot
    // files no session lists (`referenced`), and temp files of interrupted
    // writes older than 10 minutes.
    static void sweepOrphans(const QString &dir, const QSet<QString> &referenced);

    // A snapshot's bytes; false when it is missing or unreadable.
    static bool read(const QString &dir, const QString &name, QByteArray *bytes);
    // "unsaved-<32 hex>.utf8"
    static bool isSnapshotName(const QString &name);
    // The snapshot names a session.json document refers to.
    static QSet<QString> namesIn(const QJsonObject &session);

signals:
    // A background write finished: session.json can now name it.
    void committed();

private:
    struct State {
        QString name;
        qint64 committedStamp = -1;  // Editor::editStamp() of the text on disk
        qint64 committedBytes = -1;
        qint64 failedStamp = -1;  // the text whose last write failed
        bool running = false;
        QElapsedTimer waiting;  // since a newer snapshot was first held back
    };
    State &stateFor(Editor *e);
    void startWrite(Editor *e, State &st, bool wait);

    QString m_dir;
    QHash<Editor *, State> m_states;
    QHash<Editor *, QPointer<Editor>> m_alive;
    QSet<QString> m_made;  // names written or adopted by this window
    int m_running = 0;
    int m_quietMs;
    int m_maxDelayMs;
};

#endif  // NOTEPATRA_SESSION_SNAPSHOT_H
