// SPDX-License-Identifier: GPL-3.0-or-later

#include "session_snapshot.h"

#include "atomic_write.h"
#include "editor.h"
#include "large_doc.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QFutureWatcher>
#include <QJsonArray>
#include <QRegularExpression>
#include <QUuid>
#include <QtConcurrent/QtConcurrentRun>

static const QRegularExpression &snapshotNameRe() {
    static const QRegularExpression re(QStringLiteral("^unsaved-[0-9a-f]{32}\\.utf8$"));
    return re;
}

SessionSnapshots::SessionSnapshots(QObject *parent)
    : QObject(parent), m_quietMs(NpLargeDoc::kSnapshotQuietMs),
      m_maxDelayMs(NpLargeDoc::kSnapshotMaxDelayMs) {}

bool SessionSnapshots::isSnapshotName(const QString &name) {
    return snapshotNameRe().match(name).hasMatch();
}

SessionSnapshots::State &SessionSnapshots::stateFor(Editor *e) {
    // A pointer can be reused by a new editor once the old one is gone.
    auto alive = m_alive.find(e);
    if (alive != m_alive.end() && alive.value().isNull()) {
        m_states.remove(e);
        m_alive.erase(alive);
    }
    if (!m_alive.contains(e)) m_alive.insert(e, QPointer<Editor>(e));
    State &st = m_states[e];
    if (st.name.isEmpty()) {
        st.name = QStringLiteral("unsaved-%1.utf8")
                      .arg(QUuid::createUuid().toString(QUuid::Id128).toLower());
    }
    return st;
}

void SessionSnapshots::adopt(Editor *e, const QString &name, qint64 bytes) {
    if (!e || !isSnapshotName(name)) return;
    m_alive.insert(e, QPointer<Editor>(e));
    State &st = m_states[e];
    st.name = name;
    st.committedStamp = e->editStamp();
    st.committedBytes = bytes;
    st.running = false;
    m_made.insert(name);
}

QJsonObject SessionSnapshots::entryFor(Editor *e, bool wait, bool *failed) {
    QJsonObject out;
    if (failed) *failed = false;
    if (!e || m_dir.isEmpty()) {
        if (failed) *failed = true;
        return out;
    }
    State &st = stateFor(e);
    if (wait && st.running) waitForWrites();
    const qint64 stamp = e->editStamp();
    if (st.committedStamp != stamp && !st.running && (wait || st.failedStamp != stamp)) {
        // Copying the buffer stalls the window (100 ms at 200 MB): with an
        // older snapshot on disk, not between keys while the user types.
        bool now = wait || st.committedStamp < 0;
        if (!now) {
            if (!st.waiting.isValid()) st.waiting.start();
            now = e->msSinceEdit() >= m_quietMs || st.waiting.elapsed() >= m_maxDelayMs;
        }
        if (now) {
            st.waiting.invalidate();
            startWrite(e, st, wait);
        }
    }
    if (st.committedStamp >= 0) {
        out[QStringLiteral("unsavedFile")] = st.name;
        out[QStringLiteral("unsavedBytes")] = double(st.committedBytes);
    } else if (failed) {
        *failed = !st.running;
    }
    return out;
}

void SessionSnapshots::startWrite(Editor *e, State &st, bool wait) {
    // One pass over Scintilla's buffer (no gap move), and the file's own
    // text: a long-line view's display cuts are left out.
    const QByteArray bytes = e->documentBytes();
    const qint64 len = bytes.size();
    const qint64 stamp = e->editStamp();
    const QString path = QDir(m_dir).filePath(st.name);
    QDir().mkpath(m_dir);
    m_made.insert(st.name);
    if (wait) {
        if (NpAtomic::writeFileNoFollow(path, bytes)) {
            st.committedStamp = stamp;
            st.committedBytes = len;
        } else {
            st.failedStamp = stamp;
        }
        return;
    }
    st.running = true;
    ++m_running;
    auto *watcher = new QFutureWatcher<bool>(this);
    QPointer<Editor> ed(e);
    const QString name = st.name;
    connect(watcher, &QFutureWatcher<bool>::finished, this, [this, watcher, ed, name, stamp, len]() {
        // Once only: waitForWrites() may have run this already.
        if (watcher->property("npHandled").toBool()) return;
        watcher->setProperty("npHandled", true);
        const bool ok = watcher->result();
        watcher->deleteLater();
        --m_running;
        if (!ed) return;
        auto it = m_states.find(ed.data());
        if (it == m_states.end() || it->name != name) return;
        it->running = false;
        if (ok) {
            it->committedStamp = stamp;
            it->committedBytes = len;
        } else {
            it->failedStamp = stamp;
        }
        // Either way session.json can be written now (on failure without
        // this snapshot: the text goes inline instead).
        emit committed();
    });
    watcher->setFuture(QtConcurrent::run([path, bytes]() {
        return NpAtomic::writeFileNoFollow(path, bytes);
    }));
}

void SessionSnapshots::waitForWrites() {
    // The watcher learns of the end through an event; the future itself
    // knows at once. Run the finished handlers now (each runs once): they
    // update the committed state.
    const auto watchers = findChildren<QFutureWatcher<bool> *>();
    for (auto *w : watchers) {
        QFuture<bool> f = w->future();
        f.waitForFinished();
        emit w->finished();
    }
}

void SessionSnapshots::dropUnreferenced(const QSet<QString> &referenced) {
    QSet<QString> keep = referenced;
    for (auto it = m_states.begin(); it != m_states.end(); ++it)
        if (it->running) keep.insert(it->name);
    for (auto it = m_made.begin(); it != m_made.end();) {
        if (keep.contains(*it)) {
            ++it;
            continue;
        }
        QFile::remove(QDir(m_dir).filePath(*it));
        // A live editor that lost its tab entry (saved, now small) writes
        // a fresh snapshot next time it needs one.
        for (auto st = m_states.begin(); st != m_states.end(); ++st)
            if (st->name == *it) {
                st->committedStamp = -1;
                st->committedBytes = -1;
            }
        it = m_made.erase(it);
    }
    // Forget editors that are gone.
    for (auto it = m_alive.begin(); it != m_alive.end();) {
        if (it.value().isNull()) {
            m_states.remove(it.key());
            it = m_alive.erase(it);
        } else {
            ++it;
        }
    }
}

void SessionSnapshots::sweepOrphans(const QString &dir, const QSet<QString> &referenced) {
    QDir d(dir);
    if (!d.exists()) return;
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    for (const QFileInfo &fi : d.entryInfoList({QStringLiteral("unsaved-*")}, QDir::Files)) {
        const QString name = fi.fileName();
        if (isSnapshotName(name)) {
            if (!referenced.contains(name)) QFile::remove(fi.absoluteFilePath());
        } else if (name.endsWith(QLatin1String(".tmp")) &&
                   now - fi.lastModified().toMSecsSinceEpoch() > 10 * 60 * 1000) {
            // An interrupted write's temp sibling; a recent one may still
            // be in progress elsewhere, so only old ones go.
            QFile::remove(fi.absoluteFilePath());
        }
    }
}

bool SessionSnapshots::read(const QString &dir, const QString &name, QByteArray *bytes) {
    if (!isSnapshotName(name)) return false;
    QFile f(QDir(dir).filePath(name));
    if (!f.open(QIODevice::ReadOnly)) return false;
    *bytes = f.readAll();
    return f.error() == QFileDevice::NoError;
}

QSet<QString> SessionSnapshots::namesIn(const QJsonObject &session) {
    QSet<QString> out;
    for (const QJsonValue &v : session.value(QStringLiteral("tabs")).toArray()) {
        const QString n = v.toObject().value(QStringLiteral("unsavedFile")).toString();
        if (!n.isEmpty()) out.insert(n);
    }
    return out;
}
