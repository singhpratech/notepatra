// SPDX-License-Identifier: GPL-3.0-or-later
#include "git_activity.h"
#include "atomic_write.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QRandomGenerator>

namespace {
QJsonArray strArray(const QStringList &l) {
    return QJsonArray::fromStringList(l);
}
QStringList strList(const QJsonValue &v) {
    QStringList out;
    for (const QJsonValue &x : v.toArray())
        out << x.toString();
    return out;
}
} // namespace

QString gitSourceName(GitSource s) {
    switch (s) {
    case GitSource::Terminal:
        return QStringLiteral("terminal");
    case GitSource::Mcp:
        return QStringLiteral("mcp");
    case GitSource::Button:
        break;
    }
    return QStringLiteral("button");
}

GitSource gitSourceFromName(const QString &s) {
    if (s == QLatin1String("terminal"))
        return GitSource::Terminal;
    if (s == QLatin1String("mcp"))
        return GitSource::Mcp;
    return GitSource::Button;
}

QJsonObject GitCommandRecord::toJson() const {
    return QJsonObject{{QStringLiteral("args"), strArray(args)},
                       {QStringLiteral("exit"), exitCode},
                       {QStringLiteral("output"), output},
                       {QStringLiteral("ms"), double(ms)}};
}

GitCommandRecord GitCommandRecord::fromJson(const QJsonObject &o) {
    GitCommandRecord r;
    r.args = strList(o.value(QLatin1String("args")));
    r.exitCode = o.value(QLatin1String("exit")).toInt(-1);
    r.output = o.value(QLatin1String("output")).toString();
    r.ms = qint64(o.value(QLatin1String("ms")).toDouble());
    return r;
}

QString GitHeadState::branch() const {
    return ref.startsWith(QLatin1String("refs/heads/")) ? ref.mid(11) : QString();
}

QJsonObject GitHeadState::toJson() const {
    return QJsonObject{{QStringLiteral("ref"), ref}, {QStringLiteral("oid"), oid}};
}

GitHeadState GitHeadState::fromJson(const QJsonObject &o) {
    return GitHeadState{o.value(QLatin1String("ref")).toString(),
                        o.value(QLatin1String("oid")).toString()};
}

QJsonObject GitRefChange::toJson() const {
    return QJsonObject{{QStringLiteral("ref"), ref},
                       {QStringLiteral("before"), before},
                       {QStringLiteral("after"), after}};
}

GitRefChange GitRefChange::fromJson(const QJsonObject &o) {
    return GitRefChange{o.value(QLatin1String("ref")).toString(),
                        o.value(QLatin1String("before")).toString(),
                        o.value(QLatin1String("after")).toString()};
}

QVector<GitRefChange> GitRefSnapshot::diff(const GitRefSnapshot &after) const {
    QVector<GitRefChange> out;
    for (auto it = refs.constBegin(); it != refs.constEnd(); ++it) {
        const QString now = after.refs.value(it.key());
        if (now != it.value())
            out.append({it.key(), it.value(), now});
    }
    for (auto it = after.refs.constBegin(); it != after.refs.constEnd(); ++it)
        if (!refs.contains(it.key()))
            out.append({it.key(), QString(), it.value()});
    return out;
}

QJsonObject GitRefSnapshot::toJson() const {
    QJsonObject r;
    for (auto it = refs.constBegin(); it != refs.constEnd(); ++it)
        r[it.key()] = it.value();
    return QJsonObject{{QStringLiteral("head"), head.toJson()}, {QStringLiteral("refs"), r}};
}

GitRefSnapshot GitRefSnapshot::fromJson(const QJsonObject &o) {
    GitRefSnapshot s;
    s.valid = true;
    s.head = GitHeadState::fromJson(o.value(QLatin1String("head")).toObject());
    const QJsonObject r = o.value(QLatin1String("refs")).toObject();
    for (auto it = r.constBegin(); it != r.constEnd(); ++it)
        s.refs[it.key()] = it->toString();
    return s;
}

QJsonObject GitUndoOption::toJson() const {
    return QJsonObject{{QStringLiteral("id"), id},
                       {QStringLiteral("label"), label},
                       {QStringLiteral("detail"), detail},
                       {QStringLiteral("requires_confirm"), requiresConfirm},
                       {QStringLiteral("dangerous"), dangerous}};
}

GitUndoOption GitUndoOption::fromJson(const QJsonObject &o) {
    GitUndoOption u;
    u.id = o.value(QLatin1String("id")).toString();
    u.label = o.value(QLatin1String("label")).toString();
    u.detail = o.value(QLatin1String("detail")).toString();
    u.requiresConfirm = o.value(QLatin1String("requires_confirm")).toBool();
    u.dangerous = o.value(QLatin1String("dangerous")).toBool();
    return u;
}

QJsonObject GitActivityEntry::toJson() const {
    QJsonObject o;
    o[QStringLiteral("type")] = QStringLiteral("entry");
    o[QStringLiteral("id")] = id;
    o[QStringLiteral("time")] = time.toUTC().toString(Qt::ISODateWithMs);
    o[QStringLiteral("action")] = action;
    o[QStringLiteral("title")] = title;
    if (!explanation.isEmpty())
        o[QStringLiteral("explanation")] = explanation;
    o[QStringLiteral("source")] = gitSourceName(source);
    o[QStringLiteral("ok")] = ok;
    if (!error.isEmpty())
        o[QStringLiteral("error")] = error;
    if (!errorKind.isEmpty())
        o[QStringLiteral("error_kind")] = errorKind;
    QJsonArray cmds;
    for (const GitCommandRecord &c : commands)
        cmds.append(c.toJson());
    o[QStringLiteral("commands")] = cmds;
    o[QStringLiteral("head_before")] = headBefore.toJson();
    o[QStringLiteral("head_after")] = headAfter.toJson();
    QJsonArray ch;
    for (const GitRefChange &c : refChanges)
        ch.append(c.toJson());
    o[QStringLiteral("ref_changes")] = ch;
    if (!undoKind.isEmpty()) {
        QJsonArray opts;
        for (const GitUndoOption &u : undoOptions)
            opts.append(u.toJson());
        o[QStringLiteral("undo")] = QJsonObject{{QStringLiteral("kind"), undoKind},
                                                {QStringLiteral("data"), undoData},
                                                {QStringLiteral("options"), opts}};
    }
    if (!undoUnavailable.isEmpty())
        o[QStringLiteral("undo_unavailable")] = undoUnavailable;
    o[QStringLiteral("undone")] = undone;
    if (!undoneBy.isEmpty())
        o[QStringLiteral("undone_by")] = undoneBy;
    if (!undoes.isEmpty())
        o[QStringLiteral("undoes")] = undoes;
    if (!leftState.isEmpty())
        o[QStringLiteral("left_state")] = leftState;
    if (!data.isEmpty())
        o[QStringLiteral("data")] = data;
    return o;
}

GitActivityEntry GitActivityEntry::fromJson(const QJsonObject &o, bool *ok) {
    GitActivityEntry e;
    e.id = o.value(QLatin1String("id")).toString();
    e.time = QDateTime::fromString(o.value(QLatin1String("time")).toString(), Qt::ISODateWithMs);
    if (ok)
        *ok = !e.id.isEmpty() && e.time.isValid();
    e.action = o.value(QLatin1String("action")).toString();
    e.title = o.value(QLatin1String("title")).toString();
    e.explanation = o.value(QLatin1String("explanation")).toString();
    e.source = gitSourceFromName(o.value(QLatin1String("source")).toString());
    e.ok = o.value(QLatin1String("ok")).toBool();
    e.error = o.value(QLatin1String("error")).toString();
    e.errorKind = o.value(QLatin1String("error_kind")).toString();
    for (const QJsonValue &v : o.value(QLatin1String("commands")).toArray())
        e.commands.append(GitCommandRecord::fromJson(v.toObject()));
    e.headBefore = GitHeadState::fromJson(o.value(QLatin1String("head_before")).toObject());
    e.headAfter = GitHeadState::fromJson(o.value(QLatin1String("head_after")).toObject());
    for (const QJsonValue &v : o.value(QLatin1String("ref_changes")).toArray())
        e.refChanges.append(GitRefChange::fromJson(v.toObject()));
    const QJsonObject u = o.value(QLatin1String("undo")).toObject();
    e.undoKind = u.value(QLatin1String("kind")).toString();
    e.undoData = u.value(QLatin1String("data")).toObject();
    for (const QJsonValue &v : u.value(QLatin1String("options")).toArray())
        e.undoOptions.append(GitUndoOption::fromJson(v.toObject()));
    e.undoUnavailable = o.value(QLatin1String("undo_unavailable")).toString();
    e.undone = o.value(QLatin1String("undone")).toBool();
    e.undoneBy = o.value(QLatin1String("undone_by")).toString();
    e.undoes = o.value(QLatin1String("undoes")).toString();
    e.leftState = o.value(QLatin1String("left_state")).toString();
    e.data = o.value(QLatin1String("data")).toObject();
    return e;
}

QString GitActivityLog::pathForGitDir(const QString &gitDir) {
    return QDir(gitDir).filePath(QStringLiteral("notepatra/activity.jsonl"));
}

QString GitActivityLog::newId() {
    const QString stamp =
        QDateTime::currentDateTimeUtc().toString(QStringLiteral("yyyyMMdd'T'HHmmsszzz"));
    return stamp + QLatin1Char('-') +
           QString::number(QRandomGenerator::global()->bounded(0x10000), 16)
               .rightJustified(4, QLatin1Char('0'));
}

QVector<GitActivityEntry> GitActivityLog::parse(const QByteArray &bytes, int *corrupt, int *lines) {
    QVector<GitActivityEntry> out;
    QHash<QString, int> byId;
    int bad = 0, n = 0;
    for (const QByteArray &line : bytes.split('\n')) {
        if (line.trimmed().isEmpty())
            continue;
        ++n;
        QJsonParseError pe;
        const QJsonDocument doc = QJsonDocument::fromJson(line, &pe);
        if (pe.error != QJsonParseError::NoError || !doc.isObject()) {
            ++bad;
            continue;
        }
        const QJsonObject o = doc.object();
        const QString type = o.value(QLatin1String("type")).toString();
        if (type == QLatin1String("undone")) {
            const int i = byId.value(o.value(QLatin1String("id")).toString(), -1);
            if (i < 0)
                continue; // its entry was compacted away or was corrupt
            out[i].undone = true;
            out[i].undoneBy = o.value(QLatin1String("by")).toString();
            continue;
        }
        bool ok = false;
        GitActivityEntry e = GitActivityEntry::fromJson(o, &ok);
        if (!ok) {
            ++bad;
            continue;
        }
        const int existing = byId.value(e.id, -1);
        if (existing >= 0) {
            out[existing] = e;
            continue;
        }
        byId.insert(e.id, out.size());
        out.append(e);
    }
    if (corrupt)
        *corrupt = bad;
    if (lines)
        *lines = n;
    return out;
}

void GitActivityLog::setEntries(const QVector<GitActivityEntry> &entries, int corrupt, int lines) {
    m_entries = entries;
    m_corrupt = corrupt;
    m_lines = lines;
    trimToCap();
}

bool GitActivityLog::load(QString *err) {
    m_entries.clear();
    m_corrupt = 0;
    m_lines = 0;
    QFile f(m_file);
    if (!f.exists())
        return true;
    if (!f.open(QIODevice::ReadOnly)) {
        if (err)
            *err = f.errorString();
        return false;
    }
    int corrupt = 0, lines = 0;
    const QVector<GitActivityEntry> parsed = parse(f.readAll(), &corrupt, &lines);
    setEntries(parsed, corrupt, lines);
    return true;
}

int GitActivityLog::indexOf(const QString &id) const {
    for (int i = m_entries.size() - 1; i >= 0; --i)
        if (m_entries.at(i).id == id)
            return i;
    return -1;
}

const GitActivityEntry *GitActivityLog::find(const QString &id) const {
    const int i = indexOf(id);
    return i < 0 ? nullptr : &m_entries.at(i);
}

const GitActivityEntry *GitActivityLog::lastInProgress() const {
    for (int i = m_entries.size() - 1; i >= 0; --i) {
        const GitActivityEntry &e = m_entries.at(i);
        if (!e.leftState.isEmpty() && !e.undone)
            return &e;
        // A finished continue/abort/undo closed whatever was in progress.
        if (e.ok && (e.action == QLatin1String("continue") || e.action == QLatin1String("abort") ||
                     e.action == QLatin1String("undo")))
            return nullptr;
    }
    return nullptr;
}

bool GitActivityLog::appendLine(const QJsonObject &o, QString *err) {
    if (m_file.isEmpty())
        return true; // in-memory only
    QDir().mkpath(QFileInfo(m_file).absolutePath());
    QFile f(m_file);
    if (!f.open(QIODevice::WriteOnly | QIODevice::Append)) {
        if (err)
            *err = f.errorString();
        return false;
    }
    QByteArray line = QJsonDocument(o).toJson(QJsonDocument::Compact);
    line.append('\n');
    // A write cut short (crash, full disk) leaves a last line with no end;
    // joined onto it, this entry would be unreadable too.
    if (f.size() > 0) {
        QFile tail(m_file);
        if (tail.open(QIODevice::ReadOnly) && tail.seek(tail.size() - 1) &&
            tail.read(1) != QByteArray("\n"))
            line.prepend('\n');
    }
    const bool ok = f.write(line) == line.size() && f.flush();
    if (!ok && err)
        *err = f.errorString();
    ++m_lines;
    return ok;
}

bool GitActivityLog::append(const GitActivityEntry &e, QString *err) {
    m_entries.append(e);
    bool ok = appendLine(e.toJson(), err);
    if (m_entries.size() > kCap || m_lines > kCap + kCap / 5)
        ok = compact(err) && ok;
    return ok;
}

bool GitActivityLog::markUndone(const QString &id, const QString &byId, QString *err) {
    const int i = indexOf(id);
    if (i < 0) {
        if (err)
            *err = QStringLiteral("no activity entry %1").arg(id);
        return false;
    }
    m_entries[i].undone = true;
    m_entries[i].undoneBy = byId;
    return appendLine(QJsonObject{{QStringLiteral("type"), QStringLiteral("undone")},
                                  {QStringLiteral("id"), id},
                                  {QStringLiteral("by"), byId}},
                      err);
}

bool GitActivityLog::compact(QString *err) {
    trimToCap();
    if (m_file.isEmpty())
        return true;
    QByteArray all;
    for (const GitActivityEntry &e : m_entries) {
        all += QJsonDocument(e.toJson()).toJson(QJsonDocument::Compact);
        all += '\n';
    }
    QString e;
    if (!NpAtomic::writeFileNoFollow(m_file, all, &e)) {
        if (err)
            *err = e;
        return false;
    }
    m_lines = m_entries.size();
    m_corrupt = 0;
    return true;
}

void GitActivityLog::trimToCap() {
    // The oldest go first, past kCap entries, but never one from the last
    // kKeepDays days: its safety copy (what Undo puts back after a
    // Discard) is kept at least that long, however busy the log is.
    if (m_entries.size() <= kCap)
        return;
    const QDateTime keepFrom = QDateTime::currentDateTimeUtc().addDays(-kKeepDays);
    int drop = 0;
    while (drop < m_entries.size() - kCap) {
        const QDateTime t = m_entries.at(drop).time;
        if (t.isValid() && t.toUTC() >= keepFrom)
            break;
        ++drop;
    }
    for (int i = 0; i < drop; ++i)
        m_dropped << m_entries.at(i).id;
    m_entries.remove(0, drop);
}

QStringList GitActivityLog::takeDroppedIds() {
    QStringList out;
    out.swap(m_dropped);
    return out;
}
