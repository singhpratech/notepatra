// SPDX-License-Identifier: GPL-3.0-or-later

#include "edit_journal.h"

#include "atomic_write.h"
#include "editor.h"
#include "large_doc.h"
#include "rustbridge.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QMetaObject>
#include <QRegularExpression>
#include <QUuid>
#include <QtEndian>

#include <Qsci/qsciscintilla.h>

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstring>
#include <deque>
#include <mutex>
#include <thread>

namespace {

constexpr char kMagic[8] = {'N', 'P', 'J', 'R', 'N', 'L', '1', '\n'};
constexpr int kHeaderFixed = 64;
constexpr int kMaxPath = 64 * 1024;
constexpr int kMaxMeta = 16 * 1024;
// Up to this size a base is always copied into the journal (well under a
// millisecond): such a journal never depends on the file on disk.
constexpr qint64 kEmbedAlways = NpLargeDoc::kSessionInlineMaxBytes;
// A generation past either is copied anew in the next pause.
constexpr qint64 kRotateBytes = 8 * NpLargeDoc::kMiB;
constexpr qint64 kRotateRecords = 50000;
// One flush holding more records than this, and more bytes than the text,
// is a bulk change (a line-end conversion): one copy replaces its records.
constexpr qint64 kBulkRecords = 20000;
constexpr qint64 kCopyChunk = 4 * NpLargeDoc::kMiB;
constexpr qint64 kMaxBacklog = 32 * NpLargeDoc::kMiB;
constexpr qint64 kHashChunk = 4 * NpLargeDoc::kMiB;
constexpr int kFlushMs = 100;
constexpr int kSyncMs = 1000;
constexpr int kRotationPollMs = 250;

void putU32(char *p, quint32 v) { qToLittleEndian(v, p); }
void putU64(char *p, quint64 v) { qToLittleEndian(v, p); }
quint32 getU32(const char *p) { return qFromLittleEndian<quint32>(p); }
quint64 getU64(const char *p) { return qFromLittleEndian<quint64>(p); }

struct CrcTables {
    quint32 t[8][256];
    CrcTables() {
        for (quint32 i = 0; i < 256; ++i) {
            quint32 c = i;
            for (int k = 0; k < 8; ++k) c = (c >> 1) ^ ((c & 1u) ? 0xEDB88320u : 0u);
            t[0][i] = c;
        }
        for (int i = 0; i < 256; ++i)
            for (int k = 1; k < 8; ++k) t[k][i] = (t[k - 1][i] >> 8) ^ t[0][t[k - 1][i] & 0xFFu];
    }
};
const CrcTables &crcTables() {
    static const CrcTables tables;
    return tables;
}

NpJournal::WriterHook &writerHook() {
    static NpJournal::WriterHook hook;
    return hook;
}

qint64 mtimeMsOf(const QFileInfo &fi) { return fi.lastModified().toMSecsSinceEpoch(); }

}  // namespace

// ── format ─────────────────────────────────────────────────────────────

quint32 NpJournal::crc32(const void *data, qint64 len, quint32 crc) {
    const auto &T = crcTables().t;
    const uchar *p = static_cast<const uchar *>(data);
    crc = ~crc;
    while (len >= 8) {
        const quint32 a = crc ^ (quint32(p[0]) | quint32(p[1]) << 8 | quint32(p[2]) << 16 |
                                 quint32(p[3]) << 24);
        const quint32 b =
            quint32(p[4]) | quint32(p[5]) << 8 | quint32(p[6]) << 16 | quint32(p[7]) << 24;
        crc = T[7][a & 0xFF] ^ T[6][(a >> 8) & 0xFF] ^ T[5][(a >> 16) & 0xFF] ^ T[4][a >> 24] ^
              T[3][b & 0xFF] ^ T[2][(b >> 8) & 0xFF] ^ T[1][(b >> 16) & 0xFF] ^ T[0][b >> 24];
        p += 8;
        len -= 8;
    }
    while (len-- > 0) crc = (crc >> 8) ^ T[0][(crc ^ *p++) & 0xFF];
    return ~crc;
}

QByteArray NpJournal::encodeHeader(const Header &h) {
    QByteArray path = h.path.toUtf8();
    if (path.size() > kMaxPath) path.clear();
    QByteArray meta = QJsonDocument(h.meta).toJson(QJsonDocument::Compact);
    if (meta.size() > kMaxMeta) meta = "{}";
    const int len = kHeaderFixed + 4 + path.size() + 4 + meta.size() + 4;
    QByteArray out(len, '\0');
    char *p = out.data();
    std::memcpy(p, kMagic, 8);
    putU32(p + 8, quint32(len));
    putU32(p + 12, h.kind);
    putU64(p + 16, h.generation);
    putU64(p + 24, h.firstSeq);
    putU64(p + 32, quint64(h.baseDocLen));
    putU64(p + 40, quint64(h.fileSize));
    putU64(p + 48, quint64(h.mtimeMs));
    putU32(p + 56, h.decode);
    putU32(p + 60, h.bomLen);
    int o = kHeaderFixed;
    putU32(p + o, quint32(path.size()));
    std::memcpy(p + o + 4, path.constData(), size_t(path.size()));
    o += 4 + path.size();
    putU32(p + o, quint32(meta.size()));
    std::memcpy(p + o + 4, meta.constData(), size_t(meta.size()));
    o += 4 + meta.size();
    putU32(p + o, crc32(p, o));
    return out;
}

bool NpJournal::decodeHeader(const char *data, qint64 len, Header *h, qint64 *headerLen) {
    if (len < kHeaderFixed + 12 || std::memcmp(data, kMagic, 8) != 0) return false;
    const qint64 hl = getU32(data + 8);
    if (hl < kHeaderFixed + 12 || hl > len || hl > kHeaderFixed + 12 + kMaxPath + kMaxMeta)
        return false;
    if (getU32(data + hl - 4) != crc32(data, hl - 4)) return false;
    const qint64 pathLen = getU32(data + kHeaderFixed);
    if (kHeaderFixed + 4 + pathLen + 4 + 4 > hl) return false;
    const qint64 metaAt = kHeaderFixed + 4 + pathLen;
    const qint64 metaLen = getU32(data + metaAt);
    if (metaAt + 4 + metaLen + 4 != hl) return false;
    h->kind = getU32(data + 12);
    h->generation = getU64(data + 16);
    h->firstSeq = getU64(data + 24);
    h->baseDocLen = qint64(getU64(data + 32));
    h->fileSize = qint64(getU64(data + 40));
    h->mtimeMs = qint64(getU64(data + 48));
    h->decode = getU32(data + 56);
    h->bomLen = getU32(data + 60);
    h->path = QString::fromUtf8(data + kHeaderFixed + 4, int(pathLen));
    h->meta = QJsonDocument::fromJson(QByteArray(data + metaAt + 4, int(metaLen))).object();
    if (h->kind > BaseEmbedded || h->baseDocLen < 0) return false;
    *headerLen = hl;
    return true;
}

void NpJournal::appendRecord(QByteArray &out, RecordType type, quint64 seq, qint64 pos,
                             qint64 len, qint64 docLenAfter, const char *payload,
                             qint64 payloadLen) {
    const qint64 total = kRecordHead + payloadLen + kRecordTail;
    const int at = out.size();
    out.resize(at + int(total));
    char *p = out.data() + at;
    putU32(p, quint32(total));
    p[4] = char(type);
    p[5] = p[6] = p[7] = 0;
    putU64(p + 8, seq);
    putU64(p + 16, quint64(pos));
    putU64(p + 24, quint64(len));
    putU64(p + 32, quint64(docLenAfter));
    if (payloadLen > 0) std::memcpy(p + kRecordHead, payload, size_t(payloadLen));
    putU32(p + kRecordHead + payloadLen, 0);
}

void NpJournal::sealRecords(char *buf, qint64 len) {
    qint64 o = 0;
    while (o + kRecordHead + kRecordTail <= len) {
        const qint64 total = getU32(buf + o);
        if (total < kRecordHead + kRecordTail || o + total > len) return;
        putU32(buf + o + total - kRecordTail, crc32(buf + o, total - kRecordTail));
        o += total;
    }
}

QString NpJournal::fileName(const QString &id, quint64 generation) {
    return QStringLiteral("j-%1-%2.npj").arg(id).arg(generation);
}

bool NpJournal::parseFileName(const QString &name, QString *id, quint64 *generation) {
    static const QRegularExpression re(QStringLiteral("^j-([0-9a-f]{32})-([0-9]{1,19})\\.npj$"));
    const auto m = re.match(name);
    if (!m.hasMatch()) return false;
    bool ok = false;
    const quint64 g = m.captured(2).toULongLong(&ok);
    if (!ok) return false;
    if (id) *id = m.captured(1);
    if (generation) *generation = g;
    return true;
}

QString NpJournal::newId() { return QUuid::createUuid().toString(QUuid::Id128); }

void NpJournal::setWriterHookForTesting(WriterHook hook) { writerHook() = std::move(hook); }

// ── recovery ───────────────────────────────────────────────────────────

namespace {

// The document a replay builds: a gap at the place of the last edit, so
// typing-shaped records move little.
class GapText {
public:
    void reset(QByteArray base) {
        m_b = std::move(base);
        m_gs = m_b.size();
        const qint64 gap = qMax<qint64>(NpLargeDoc::kMiB, m_gs / 16);
        m_b.resize(int(qMin<qint64>(m_gs + gap, qint64(INT_MAX) - 64)));
        m_ge = m_b.size();
    }
    qint64 length() const { return m_b.size() - (m_ge - m_gs); }
    bool insert(qint64 pos, const char *data, qint64 n) {
        if (m_ge - m_gs < n && !grow(n)) return false;
        move(pos);
        std::memcpy(m_b.data() + m_gs, data, size_t(n));
        m_gs += n;
        return true;
    }
    void remove(qint64 pos, qint64 n) {
        move(pos);
        m_ge += n;
    }
    QByteArray take() {
        move(length());
        m_b.truncate(int(m_gs));
        QByteArray out = std::move(m_b);
        m_b.clear();
        m_gs = m_ge = 0;
        return out;
    }

private:
    void move(qint64 pos) {
        char *b = m_b.data();
        if (pos < m_gs) {
            const qint64 n = m_gs - pos;
            std::memmove(b + m_ge - n, b + pos, size_t(n));
            m_gs -= n;
            m_ge -= n;
        } else if (pos > m_gs) {
            const qint64 n = pos - m_gs;
            std::memmove(b + m_gs, b + m_ge, size_t(n));
            m_gs += n;
            m_ge += n;
        }
    }
    bool grow(qint64 need) {
        const qint64 len = length();
        const qint64 want = len + need + qMax<qint64>(NpLargeDoc::kMiB, len / 8);
        if (want >= qint64(INT_MAX) - 64) return false;
        move(len);  // the gap to the end, then make it bigger
        m_b.resize(int(want));
        m_ge = m_b.size();
        return true;
    }
    QByteArray m_b;
    qint64 m_gs = 0, m_ge = 0;
};

struct Walk {
    NpJournal::Header h;
    bool headerOk = false;
    bool baseOk = false;  // an embedded base was read whole
    // As of the last commit record: what a replay ends with.
    quint64 lastSeq = 0;
    qint64 docLen = 0;
    int records = 0;  // inserts and deletes
    bool torn = false;
    bool haveCheck = false;
    quint32 checkCrc = 0;
    qint64 checkSize = -1;
};

// Reads a journal file record by record, checking each, up to the first
// bad one. Changes count only up to the commit record that closes their
// batch (a crash in the middle of writing one leaves the part out). With
// `text` (already holding a file or empty base), the first `maxRecords`
// changes are applied to it.
Walk walk(const QString &path, GapText *text, int maxRecords = -1) {
    Walk w;
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return w;
    const QByteArray head = f.read(kHeaderFixed + 12 + kMaxPath + kMaxMeta);
    qint64 headerLen = 0;
    if (!NpJournal::decodeHeader(head.constData(), head.size(), &w.h, &headerLen)) return w;
    w.headerOk = true;
    if (!f.seek(headerLen)) return w;
    const bool embedded = w.h.kind == NpJournal::BaseEmbedded;
    qint64 docLen = embedded ? -1 : w.h.baseDocLen;
    quint64 expect = w.h.firstSeq;
    int changes = 0;
    // The committed state.
    w.lastSeq = expect - 1;
    w.docLen = docLen;
    w.records = 0;
    char rh[NpJournal::kRecordHead];
    QByteArray payload;
    for (;;) {
        if (text && maxRecords >= 0 && changes == maxRecords && (w.baseOk || !embedded)) break;
        const qint64 got = f.read(rh, NpJournal::kRecordHead);
        if (got == 0) break;  // the end
        if (got != NpJournal::kRecordHead) {
            w.torn = true;
            break;
        }
        const qint64 total = getU32(rh);
        const int type = uchar(rh[4]);
        const quint64 seq = getU64(rh + 8);
        const qint64 pos = qint64(getU64(rh + 16));
        const qint64 len = qint64(getU64(rh + 24));
        const qint64 after = qint64(getU64(rh + 32));
        const qint64 payloadLen = total - NpJournal::kRecordHead - NpJournal::kRecordTail;
        const qint64 wantPayload = (type == NpJournal::RecInsert || type == NpJournal::RecBase)
                                       ? len
                                       : (type == NpJournal::RecBaseCheck ? 4 : 0);
        if (payloadLen < 0 || len < 0 || payloadLen != wantPayload ||
            payloadLen > qint64(INT_MAX) - 64) {
            w.torn = true;
            break;
        }
        quint32 crc = NpJournal::crc32(rh, NpJournal::kRecordHead);
        const bool isBase = type == NpJournal::RecBase;
        if (isBase && !(embedded && changes == 0 && !w.baseOk && len == w.h.baseDocLen &&
                        seq == 0 && pos == 0 && after == len)) {
            w.torn = true;
            break;
        }
        // The payload: a big base straight into the text, in pieces.
        bool readOk = true;
        if (isBase && text) {
            QByteArray base;
            base.resize(int(len));
            qint64 at = 0;
            while (at < len) {
                const qint64 n = f.read(base.data() + at, qMin<qint64>(len - at, kHashChunk));
                if (n <= 0) break;
                at += n;
            }
            readOk = at == len;
            if (readOk) {
                crc = NpJournal::crc32(base.constData(), len, crc);
                payload = std::move(base);
            }
        } else if (isBase) {
            QByteArray chunk;
            qint64 at = 0;
            while (at < len) {
                chunk = f.read(qMin<qint64>(len - at, kHashChunk));
                if (chunk.isEmpty()) break;
                crc = NpJournal::crc32(chunk.constData(), chunk.size(), crc);
                at += chunk.size();
            }
            readOk = at == len;
        } else {
            payload = payloadLen > 0 ? f.read(payloadLen) : QByteArray();
            readOk = payload.size() == payloadLen;
            if (readOk) crc = NpJournal::crc32(payload.constData(), payload.size(), crc);
        }
        char tail[NpJournal::kRecordTail];
        if (!readOk || f.read(tail, NpJournal::kRecordTail) != NpJournal::kRecordTail ||
            getU32(tail) != crc) {
            w.torn = true;
            break;
        }
        // The change itself must fit the text it applies to.
        if (type == NpJournal::RecBase) {
            w.baseOk = true;
            docLen = len;
            w.docLen = len;  // a whole base is committed by itself
            if (text) text->reset(std::move(payload));
            payload.clear();
        } else if (type == NpJournal::RecInsert) {
            if (seq != expect || pos > docLen || docLen + len != after) {
                w.torn = true;
                break;
            }
            if (text && !text->insert(pos, payload.constData(), len)) {
                w.torn = true;
                break;
            }
            docLen = after;
            ++expect;
            ++changes;
        } else if (type == NpJournal::RecDelete) {
            if (seq != expect || pos < 0 || docLen < 0 || pos + len > docLen ||
                docLen - len != after) {
                w.torn = true;
                break;
            }
            if (text) text->remove(pos, len);
            docLen = after;
            ++expect;
            ++changes;
        } else if (type == NpJournal::RecCommit) {
            if (seq != 0 || pos != 0 || len != changes - w.records || after != docLen ||
                docLen < 0) {
                w.torn = true;
                break;
            }
            w.lastSeq = expect - 1;
            w.docLen = docLen;
            w.records = changes;
        } else if (type == NpJournal::RecBaseCheck) {
            if (w.h.kind != NpJournal::BaseFile || seq != 0) {
                w.torn = true;
                break;
            }
            w.haveCheck = true;
            w.checkCrc = getU32(payload.constData());
            w.checkSize = len;
        } else {
            w.torn = true;
            break;
        }
    }
    if (text && maxRecords >= 0 && changes == maxRecords) {
        // A replay stops right after the last committed change.
        w.records = changes;
        w.docLen = docLen;
        w.lastSeq = expect - 1;
    } else if (changes != w.records) {
        w.torn = true;  // an uncommitted tail
    }
    return w;
}

// The document a file base stands for, if the file still is what it was.
bool fileBaseText(const NpJournal::Header &h, const Walk &w, QByteArray *doc, QString *why) {
    const QFileInfo fi(h.path);
    if (!fi.isFile() || fi.size() != h.fileSize || mtimeMsOf(fi) != h.mtimeMs) {
        *why = QStringLiteral("%1 changed on disk").arg(QDir::toNativeSeparators(h.path));
        return false;
    }
    QFile f(h.path);
    if (!f.open(QIODevice::ReadOnly)) {
        *why = QStringLiteral("%1 cannot be read").arg(QDir::toNativeSeparators(h.path));
        return false;
    }
    if (w.haveCheck) {
        quint32 crc = 0;
        qint64 total = 0;
        for (;;) {
            const QByteArray chunk = f.read(kHashChunk);
            if (chunk.isEmpty()) break;
            crc = NpJournal::crc32(chunk.constData(), chunk.size(), crc);
            total += chunk.size();
        }
        if (total != w.checkSize || crc != w.checkCrc) {
            *why = QStringLiteral("%1 changed on disk").arg(QDir::toNativeSeparators(h.path));
            return false;
        }
    }
    if (h.decode == 1) {
        f.seek(0);
        QByteArray raw = f.readAll();
        if (raw.size() != h.fileSize || h.bomLen > uint(raw.size()) ||
            (h.bomLen == 3 && !raw.startsWith("\xEF\xBB\xBF"))) {
            *why = QStringLiteral("%1 changed on disk").arg(QDir::toNativeSeparators(h.path));
            return false;
        }
        raw.remove(0, int(h.bomLen));
        *doc = std::move(raw);
    } else {
        f.close();
        RustCore::FileBytes file(h.path);
        if (file.status != 0 || file.truncated || file.size() != h.baseDocLen) {
            *why = QStringLiteral("%1 changed on disk").arg(QDir::toNativeSeparators(h.path));
            return false;
        }
        *doc = QByteArray(file.data(), int(file.size()));
    }
    if (doc->size() != h.baseDocLen) {
        *why = QStringLiteral("%1 changed on disk").arg(QDir::toNativeSeparators(h.path));
        return false;
    }
    return true;
}

QStringList filesOf(const QString &dir, const QString &id) {
    return QDir(dir).entryList({QStringLiteral("j-%1-*.npj").arg(id)}, QDir::Files);
}

}  // namespace

bool NpJournal::recover(const QString &dir, const QString &id, Recovered *out) {
    struct Candidate {
        QString path;
        quint64 gen;
        Walk w;
    };
    QVector<Candidate> found;
    for (const QString &name : filesOf(dir, id)) {
        QString fid;
        quint64 gen = 0;
        if (!parseFileName(name, &fid, &gen) || fid != id) continue;
        out->maxGeneration = qMax(out->maxGeneration, gen);
        const QString path = dir + QLatin1Char('/') + name;
        Walk w = walk(path, nullptr);
        if (!w.headerOk || w.h.generation != gen) continue;
        out->maxSeq = qMax(out->maxSeq, w.lastSeq);
        if (w.h.kind == BaseEmbedded && !w.baseOk) continue;  // its copy never finished
        found.append({path, gen, w});
    }
    // The latest record first; of two with the same, the newer base.
    std::sort(found.begin(), found.end(), [](const Candidate &a, const Candidate &b) {
        if (a.w.lastSeq != b.w.lastSeq) return a.w.lastSeq > b.w.lastSeq;
        return a.gen > b.gen;
    });
    for (const Candidate &c : found) {
        GapText text;
        if (c.w.h.kind == BaseFile) {
            QByteArray base;
            QString why;
            if (!fileBaseText(c.w.h, c.w, &base, &why)) {
                if (out->note.isEmpty()) out->note = why;
                continue;  // never replayed onto another text
            }
            text.reset(std::move(base));
        } else {
            text.reset(QByteArray());
        }
        const Walk w = walk(c.path, &text, c.w.records);
        if (!w.headerOk || w.records != c.w.records) continue;  // it changed under us
        out->doc = text.take();
        if (out->doc.size() != w.docLen) continue;
        out->header = w.h;
        out->generation = c.gen;
        out->lastSeq = w.lastSeq;
        out->records = w.records;
        out->torn = w.torn;
        return true;
    }
    return false;
}

QStringList NpJournal::ids(const QString &dir) {
    QSet<QString> seen;
    QStringList out;
    for (const QString &name : QDir(dir).entryList({QStringLiteral("j-*.npj")}, QDir::Files)) {
        QString id;
        if (parseFileName(name, &id, nullptr) && !seen.contains(id)) {
            seen.insert(id);
            out << id;
        }
    }
    return out;
}

void NpJournal::removeAll(const QString &dir, const QString &id) {
    for (const QString &name :
         QDir(dir).entryList({QStringLiteral("j-%1-*").arg(id)}, QDir::Files))
        QFile::remove(dir + QLatin1Char('/') + name);
}

void NpJournal::markAside(const QString &dir, qint64 stamp, const QString &id) {
    const QString pattern =
        id.isEmpty() ? QStringLiteral("j-*.npj") : QStringLiteral("j-%1-*.npj").arg(id);
    for (const QString &name : QDir(dir).entryList({pattern}, QDir::Files))
        QFile::rename(dir + QLatin1Char('/') + name,
                      dir + QLatin1Char('/') + name + QStringLiteral(".failed-%1").arg(stamp));
}

qint64 NpJournal::newestWriteMs(const QString &dir, const QString &id) {
    qint64 newest = -1;
    for (const QString &name : filesOf(dir, id))
        newest = qMax(newest, mtimeMsOf(QFileInfo(dir + QLatin1Char('/') + name)));
    return newest;
}

// ── writer thread ──────────────────────────────────────────────────────

class JournalWriter {
public:
    struct Op {
        enum Kind { Create, Append, BaseBegin, BaseChunk, BaseEnd, Durable, Remove, Hash, SyncAll };
        Kind kind = Append;
        QString path;
        QByteArray a;  // Create, BaseBegin: the header; Append: records; BaseChunk: text
        QByteArray b;  // Create: the embedded base
        bool hasBase = false;
        qint64 n = 0;  // BaseBegin: the base's length; Hash: the file's size
        qint64 m = 0;  // Hash: the file's modification time
        QString file;  // Hash: the base file
        quint64 token = 0;
    };

    explicit JournalWriter(EditJournals *owner) : m_owner(owner) {
        m_thread = std::thread([this]() { run(); });
    }
    ~JournalWriter() { stop(); }

    void push(Op op) {
        const qint64 size = op.a.size() + op.b.size();
        m_backlog += size;
        {
            std::lock_guard<std::mutex> lk(m_mu);
            m_queue.push_back(std::move(op));
        }
        m_cv.notify_one();
    }
    qint64 backlog() const { return m_backlog.load(); }

    // Everything handed over so far written and synced; `hashes`: the base
    // checksums too.
    bool waitIdle(int timeoutMs, bool hashes) {
        Op sync;
        sync.kind = Op::SyncAll;
        push(std::move(sync));
        std::unique_lock<std::mutex> lk(m_mu);
        return m_idleCv.wait_for(lk, std::chrono::milliseconds(timeoutMs), [&]() {
            return m_queue.empty() && !m_busy && (!hashes || m_hashCount.load() == 0);
        });
    }

    void stop() {
        {
            std::lock_guard<std::mutex> lk(m_mu);
            if (m_stopped) return;
            m_stop = true;
        }
        m_cv.notify_one();
        if (m_thread.joinable()) m_thread.join();
        m_stopped = true;
    }

private:
    struct File {
        QFile f;
        bool dirty = false;
        bool bad = false;
        quint32 crc = 0;
        qint64 baseLeft = -1;
    };
    struct HashJob {
        QString journal, file;
        qint64 size = 0, mtime = 0;
        std::unique_ptr<QFile> in;
        quint32 crc = 0;
        qint64 done = 0;
    };

    void run() {
        for (;;) {
            Op op;
            bool haveOp = false;
            {
                std::unique_lock<std::mutex> lk(m_mu);
                for (;;) {
                    if (!m_queue.empty()) {
                        op = std::move(m_queue.front());
                        m_queue.pop_front();
                        haveOp = true;
                        m_busy = true;
                        break;
                    }
                    if (m_stop) {
                        lk.unlock();
                        syncDirty();
                        for (File *f : qAsConst(m_files)) delete f;
                        m_files.clear();
                        m_hash.clear();
                        m_hashCount = 0;
                        lk.lock();
                        m_busy = false;
                        m_idleCv.notify_all();
                        return;
                    }
                    if (m_hashCount.load() > 0) {
                        m_busy = true;
                        break;
                    }
                    if (m_syncPending) {
                        m_busy = false;
                        m_idleCv.notify_all();
                        if (m_cv.wait_until(lk, m_syncAt) == std::cv_status::timeout) {
                            m_busy = true;
                            break;
                        }
                        continue;
                    }
                    m_busy = false;
                    m_idleCv.notify_all();
                    m_cv.wait(lk);
                }
            }
            if (haveOp) {
                const qint64 size = op.a.size() + op.b.size();
                exec(op);
                m_backlog -= size;
            } else if (m_hashCount.load() > 0) {
                hashStep();
            }
            if (m_syncPending && std::chrono::steady_clock::now() >= m_syncAt) syncDirty();
        }
    }

    static const char *nameOf(Op::Kind k) {
        switch (k) {
        case Op::Create: return "create";
        case Op::Append: return "append";
        case Op::BaseBegin: return "base-begin";
        case Op::BaseChunk: return "base-chunk";
        case Op::BaseEnd: return "base-end";
        case Op::Durable: return "durable";
        case Op::Remove: return "remove";
        case Op::Hash: return "hash";
        case Op::SyncAll: return "sync";
        }
        return "";
    }

    bool writeAll(File *f, const char *data, qint64 len) {
        if (f->bad) return false;
        qint64 at = 0;
        while (at < len) {
            const qint64 n = f->f.write(data + at, len - at);
            if (n <= 0) {
                f->bad = true;
                return false;
            }
            at += n;
        }
        if (!f->dirty) {
            f->dirty = true;
            if (!m_syncPending) {
                m_syncPending = true;
                m_syncAt = std::chrono::steady_clock::now() + std::chrono::milliseconds(kSyncMs);
            }
        }
        return true;
    }

    File *open(const QString &path) {
        auto *f = new File;
        f->f.setFileName(path);
        // NewOnly: nothing already at the name is opened or followed.
        // Unbuffered: each write goes to the OS at once, which is what
        // survives the application crashing.
        if (!f->f.open(QIODevice::WriteOnly | QIODevice::NewOnly | QIODevice::Unbuffered)) {
            delete f;
            return nullptr;
        }
        f->f.setPermissions(QFileDevice::ReadOwner | QFileDevice::WriteOwner);
        delete m_files.take(path);
        m_files.insert(path, f);
        return f;
    }

    void exec(Op &op) {
        if (const auto &hook = writerHook()) hook(nameOf(op.kind), op.path);
        File *f = m_files.value(op.path, nullptr);
        switch (op.kind) {
        case Op::Create:
        case Op::BaseBegin: {
            f = open(op.path);
            bool ok = f && writeAll(f, op.a.constData(), op.a.size());
            const qint64 baseLen = op.kind == Op::Create ? op.b.size() : op.n;
            if (ok && (op.hasBase || op.kind == Op::BaseBegin)) {
                QByteArray head;
                NpJournal::appendRecord(head, NpJournal::RecBase, 0, 0, baseLen, baseLen, nullptr,
                                        0);
                head.chop(NpJournal::kRecordTail);
                putU32(head.data(), quint32(NpJournal::kRecordHead + baseLen +
                                            NpJournal::kRecordTail));
                f->crc = NpJournal::crc32(head.constData(), head.size());
                ok = writeAll(f, head.constData(), head.size());
                f->baseLeft = baseLen;
                if (ok && op.kind == Op::Create) {
                    ok = writeAll(f, op.b.constData(), op.b.size());
                    f->crc = NpJournal::crc32(op.b.constData(), op.b.size(), f->crc);
                    f->baseLeft = 0;
                    char tail[4];
                    putU32(tail, f->crc);
                    ok = ok && writeAll(f, tail, 4);
                    f->baseLeft = -1;
                }
            }
            if (!ok) post(op.path, false);
            break;
        }
        case Op::Append:
            if (!f || f->bad || f->baseLeft >= 0) break;  // the failure was reported
            NpJournal::sealRecords(op.a.data(), op.a.size());
            if (!writeAll(f, op.a.constData(), op.a.size())) post(op.path, false);
            break;
        case Op::BaseChunk:
            if (!f || f->bad || f->baseLeft < op.a.size()) break;
            f->crc = NpJournal::crc32(op.a.constData(), op.a.size(), f->crc);
            f->baseLeft -= op.a.size();
            if (!writeAll(f, op.a.constData(), op.a.size())) post(op.path, false);
            break;
        case Op::BaseEnd: {
            if (!f || f->bad) break;
            if (f->baseLeft != 0) {
                f->bad = true;
                post(op.path, false);
                break;
            }
            char tail[4];
            putU32(tail, f->crc);
            f->baseLeft = -1;
            if (!writeAll(f, tail, 4)) post(op.path, false);
            break;
        }
        case Op::Durable: {
            bool ok = f && !f->bad;
            if (ok && f->dirty) {
                ok = NpAtomic::syncData(f->f);
                f->dirty = false;
            }
            if (ok) NpAtomic::syncDirectoryOf(op.path);
            const quint64 token = op.token;
            EditJournals *owner = m_owner;
            QMetaObject::invokeMethod(
                owner, [owner, token, ok]() { owner->onDurable(token, ok); },
                Qt::QueuedConnection);
            break;
        }
        case Op::Remove:
            if (f) {
                f->f.close();
                delete m_files.take(op.path);
            }
            for (auto it = m_hash.begin(); it != m_hash.end();) {
                if (it->journal == op.path) {
                    it = m_hash.erase(it);
                    --m_hashCount;
                } else {
                    ++it;
                }
            }
            QFile::remove(op.path);
            break;
        case Op::Hash: {
            HashJob job;
            job.journal = op.path;
            job.file = op.file;
            job.size = op.n;
            job.mtime = op.m;
            m_hash.push_back(std::move(job));
            ++m_hashCount;
            break;
        }
        case Op::SyncAll:
            syncDirty();
            break;
        }
    }

    // One chunk of the oldest base checksum, between other work.
    void hashStep() {
        if (m_hash.empty()) {
            m_hashCount = 0;
            return;
        }
        HashJob &j = m_hash.front();
        if (const auto &hook = writerHook()) hook("hash", j.journal);
        bool finished = false, valid = false;
        if (!j.in) {
            const QFileInfo fi(j.file);
            j.in.reset(new QFile(j.file));
            if (fi.size() != j.size || mtimeMsOf(fi) != j.mtime ||
                !j.in->open(QIODevice::ReadOnly))
                finished = true;
        }
        if (!finished) {
            const QByteArray chunk = j.in->read(kHashChunk);
            j.crc = NpJournal::crc32(chunk.constData(), chunk.size(), j.crc);
            j.done += chunk.size();
            if (chunk.isEmpty() || j.done >= j.size) {
                finished = true;
                const QFileInfo fi(j.file);
                valid = chunk.isEmpty() ? j.done == j.size
                                        : j.in->read(1).isEmpty() && j.done == j.size;
                valid = valid && fi.size() == j.size && mtimeMsOf(fi) == j.mtime;
            }
        }
        if (!finished) return;
        if (valid) {
            if (File *f = m_files.value(j.journal, nullptr)) {
                if (!f->bad && f->baseLeft < 0) {
                    QByteArray rec;
                    char crc[4];
                    putU32(crc, j.crc);
                    NpJournal::appendRecord(rec, NpJournal::RecBaseCheck, 0, 0, j.size, 0, crc,
                                            4);
                    NpJournal::sealRecords(rec.data(), rec.size());
                    if (!writeAll(f, rec.constData(), rec.size())) post(j.journal, false);
                }
            }
        } else {
            const QString journal = j.journal;
            EditJournals *owner = m_owner;
            QMetaObject::invokeMethod(
                owner, [owner, journal]() { owner->onBaseInvalid(journal); },
                Qt::QueuedConnection);
        }
        m_hash.pop_front();
        --m_hashCount;
    }

    void syncDirty() {
        for (auto it = m_files.begin(); it != m_files.end(); ++it) {
            File *f = it.value();
            if (!f->dirty || f->bad) continue;
            f->dirty = false;
            if (!NpAtomic::syncData(f->f)) post(it.key(), false);
        }
        m_syncPending = false;
    }

    void post(const QString &path, bool ok) {
        EditJournals *owner = m_owner;
        QMetaObject::invokeMethod(
            owner, [owner, path, ok]() { owner->onWritten(path, ok); }, Qt::QueuedConnection);
    }

    EditJournals *m_owner;
    std::thread m_thread;
    std::mutex m_mu;
    std::condition_variable m_cv, m_idleCv;
    std::deque<Op> m_queue;
    bool m_stop = false;
    bool m_stopped = false;
    bool m_busy = false;
    std::atomic<qint64> m_backlog{0};
    std::atomic<int> m_hashCount{0};
    // Writer thread only:
    QHash<QString, File *> m_files;
    std::deque<HashJob> m_hash;
    bool m_syncPending = false;
    std::chrono::steady_clock::time_point m_syncAt;
};

// ── one editor's journal ──────────────────────────────────────────────

class JournalChain : public EditJournalHook {
public:
    using Op = JournalWriter::Op;

    JournalChain(EditJournals *store, Editor *e, const QString &id, quint64 nextGen,
                 quint64 nextSeq)
        : m_store(store), m_ed(e), m_id(id), m_nextGen(qMax<quint64>(1, nextGen)),
          m_nextSeq(qMax<quint64>(1, nextSeq)) {}

    struct Gen {
        quint64 gen = 0;
        QString path;
        bool enqueued = false;  // handed to the writer
        bool fileBase = false;
        qint64 bytes = 0;  // records handed over
        qint64 records = 0;
        quint64 token = 0;  // the writer's "durable" reply
    };

    // EditJournalHook
    void aboutToChange() override {
        if (!m_active && !m_failed) start();
    }

    void inserted(qint64 pos, const char *text, qint64 len, qint64 docLenAfter) override {
        if (m_failed) return;
        if (!m_active) {
            start();  // the copy it takes holds this change
            return;
        }
        if (m_rebase) {
            m_docLen = docLenAfter;
            return;
        }
        if (!text || pos < 0 || len < 0 || pos > m_docLen || m_docLen + len != docLenAfter ||
            (m_ed && m_ed->isLongLineView())) {
            mismatch(docLenAfter);
            return;
        }
        record(NpJournal::RecInsert, pos, len, docLenAfter, text, len);
    }

    void deleted(qint64 pos, qint64 len, qint64 docLenAfter) override {
        if (m_failed) return;
        if (!m_active) {
            start();
            return;
        }
        if (m_rebase) {
            m_docLen = docLenAfter;
            return;
        }
        if (pos < 0 || len < 0 || pos + len > m_docLen || m_docLen - len != docLenAfter ||
            (m_ed && m_ed->isLongLineView())) {
            mismatch(docLenAfter);
            return;
        }
        record(NpJournal::RecDelete, pos, len, docLenAfter, nullptr, 0);
    }

    void replaced(const char *bytes, qint64 len, bool modified) override {
        if (!modified) {
            end();
            return;
        }
        m_failed = false;
        newGeneration(len > 0 ? QByteArray(bytes, int(len)) : QByteArray());
    }

    void savePointReached() override { end(); }

    // The store's calls
    bool active() const { return m_active; }
    bool failed() const { return m_failed; }
    QString id() const { return m_id; }
    Editor *editor() const { return m_ed; }

    // A journal of the text as it is now.
    void start() {
        Editor *e = m_ed;
        if (!e) return;
        const qint64 len = qint64(e->SendScintilla(QsciScintilla::SCI_GETLENGTH));
        const JournalBase &b = e->journalBase();
        bool useFile = false;
        if (!e->isLongLineView() && len > kEmbedAlways && b.kind == JournalBase::File &&
            b.docLen == len) {
            const QFileInfo fi(b.path);
            useFile = fi.isFile() && fi.size() == b.fileSize && mtimeMsOf(fi) == b.mtimeMs;
        }
        if (!useFile) {
            newGeneration(len > 0 ? e->documentBytes() : QByteArray());
            return;
        }
        abortRotation();
        retireCurrent();
        const quint64 g = m_nextGen++;
        m_cur = Gen();
        m_cur.gen = g;
        m_cur.path = pathFor(g);
        m_cur.fileBase = true;
        m_curHeader = headerFor(g, NpJournal::BaseFile, len);
        m_curHeader.path = b.path;
        m_curHeader.fileSize = b.fileSize;
        m_curHeader.mtimeMs = b.mtimeMs;
        m_curHeader.decode = quint32(b.decode);
        m_curHeader.bomLen = quint32(b.bomLen);
        m_curBase.clear();
        m_curHash = true;
        m_curPending = true;
        m_docLen = len;
        m_active = true;
        m_rebase = false;
        m_store->scheduleFlush();
        m_store->needsRotation();
    }

    // Unmodified again (saved, reloaded, undone): the journal is not needed.
    void end() {
        abortRotation();
        if (m_curPending) {
            m_curPending = false;
            m_curBase.clear();
        } else if (m_cur.enqueued) {
            m_older << m_cur.path;
        }
        for (const QString &p : qAsConst(m_older)) remove(p);
        m_older.clear();
        m_pending.clear();
        m_pendingRecords = 0;
        m_cur = Gen();
        m_active = false;
        m_failed = false;
        m_rebase = false;
    }

    // Hands what is packed to the writer.
    void flush() {
        if (!m_active) return;
        Editor *e = m_ed;
        if (e && m_rebase) {
            newGeneration(e->documentBytes());
        } else if (e && m_pendingRecords > kBulkRecords &&
                   m_pending.size() > qMax<qint64>(m_docLen, 4 * NpLargeDoc::kMiB)) {
            // One copy instead of all those records; the generation before
            // stays as it was until the copy is on disk.
            newGeneration(e->documentBytes(), false);
        }
        if (m_curPending) {
            Op c;
            c.kind = Op::Create;
            c.path = m_cur.path;
            c.a = NpJournal::encodeHeader(m_curHeader);
            c.hasBase = m_curHeader.kind == NpJournal::BaseEmbedded;
            c.b = std::move(m_curBase);
            m_curBase = QByteArray();
            push(std::move(c));
            if (m_curHash) {
                Op h;
                h.kind = Op::Hash;
                h.path = m_cur.path;
                h.file = m_curHeader.path;
                h.n = m_curHeader.fileSize;
                h.m = m_curHeader.mtimeMs;
                push(std::move(h));
            }
            m_cur.token = m_store->nextToken();
            Op d;
            d.kind = Op::Durable;
            d.path = m_cur.path;
            d.token = m_cur.token;
            push(std::move(d));
            m_cur.enqueued = true;
            m_curPending = false;
            m_curHash = false;
        }
        if (!m_pending.isEmpty()) {
            m_cur.bytes += m_pending.size();
            m_cur.records += m_pendingRecords;
            appendBatch(m_cur.path, m_pending, m_pendingRecords);
            m_pending = QByteArray();
            m_pendingRecords = 0;
        }
        if (m_rot.on && m_rot.copyDone && !m_rot.pending.isEmpty()) {
            m_rot.g.bytes += m_rot.pending.size();
            m_rot.g.records += m_rot.pendingRecords;
            appendBatch(m_rot.g.path, m_rot.pending, m_rot.pendingRecords);
            m_rot.pending = QByteArray();
            m_rot.pendingRecords = 0;
        }
    }

    // The editor is going away (the tab closed or the window with it): what
    // is packed still goes, without touching the editor.
    void flushForGood() {
        m_ed = nullptr;
        m_rebase = false;
        flush();
    }

    // A restored journal's files: deleted once this one's first generation
    // is on disk (it holds their text).
    void adoptOlder(const QStringList &paths) { m_older = paths; }

    bool wantsRotation() const {
        Editor *e = m_ed;
        return m_active && !m_failed && !m_rebase && !m_curPending && m_cur.enqueued &&
               !m_rot.on && e && !e->isLongLineView() &&
               (m_cur.fileBase || m_cur.bytes + m_pending.size() > kRotateBytes ||
                m_cur.records + m_pendingRecords > kRotateRecords);
    }

    void startRotation() {
        Editor *e = m_ed;
        if (!e) return;
        m_rot = Rot();
        m_rot.on = true;
        const quint64 g = m_nextGen++;
        m_rot.g.gen = g;
        m_rot.g.path = pathFor(g);
        m_rot.stamp = e->editStamp();
        m_rot.len = m_docLen;
        Op b;
        b.kind = Op::BaseBegin;
        b.path = m_rot.g.path;
        b.a = NpJournal::encodeHeader(headerFor(g, NpJournal::BaseEmbedded, m_docLen));
        b.n = m_docLen;
        push(std::move(b));
        m_rot.g.enqueued = true;
    }

    enum class Step { Idle, More, Throttled };
    // One piece of the copy of a new generation.
    Step copyStep() {
        if (!m_rot.on || m_rot.copyDone) return Step::Idle;
        Editor *e = m_ed;
        if (!e || e->editStamp() != m_rot.stamp || e->isLongLineView()) {
            abortRotation();  // an edit came: again at the next pause
            return Step::Idle;
        }
        if (m_store->writer()->backlog() > kMaxBacklog) return Step::Throttled;
        const qint64 to = qMin(m_rot.copied + kCopyChunk, m_rot.len);
        Op c;
        c.kind = Op::BaseChunk;
        c.path = m_rot.g.path;
        c.a = e->documentBytes(m_rot.copied, to);
        push(std::move(c));
        m_rot.copied = to;
        if (m_rot.copied < m_rot.len) return Step::More;
        Op end;
        end.kind = Op::BaseEnd;
        end.path = m_rot.g.path;
        push(std::move(end));
        m_rot.g.token = m_store->nextToken();
        Op d;
        d.kind = Op::Durable;
        d.path = m_rot.g.path;
        d.token = m_rot.g.token;
        push(std::move(d));
        m_rot.copyDone = true;  // records from now on go to both generations
        return Step::Idle;
    }

    // Writer replies
    void durable(quint64 token, bool ok) {
        if (token == m_cur.token && m_cur.enqueued) {
            if (!ok) return;  // the older generations stay
            for (const QString &p : qAsConst(m_older)) remove(p);
            m_older.clear();
        } else if (m_rot.on && token == m_rot.g.token) {
            if (!ok) {
                abortRotation();
                return;
            }
            // The copy and every record since are on disk: it is the
            // journal now, and the old generations can go.
            if (m_cur.enqueued) m_older << m_cur.path;
            m_cur = m_rot.g;
            m_pending = m_rot.pending;
            m_pendingRecords = m_rot.pendingRecords;
            m_rot = Rot();
            for (const QString &p : qAsConst(m_older)) remove(p);
            m_older.clear();
            ++m_copies;
            m_store->scheduleFlush();
        }
    }

    void writeFailed(const QString &path) {
        if (m_rot.on && path == m_rot.g.path) {
            abortRotation();
        } else if (path == m_cur.path) {
            // session.json keeps the text the old way from now on.
            m_failed = true;
            m_active = false;
            m_pending.clear();
            m_pendingRecords = 0;
            abortRotation();
        }
    }

    void baseInvalid(const QString &path) {
        if (m_active && path == m_cur.path && m_cur.fileBase) {
            m_rebase = true;  // the file changed: a copy of the text instead
            m_store->scheduleFlush();
        }
    }

    // The file watcher saw `path` change: a generation based on it can no
    // longer be read back, so the next flush starts one from the text.
    void baseFileTouched(const QString &path) {
        if (!m_active || !m_cur.fileBase || m_rebase) return;
        const QFileInfo fi(m_curHeader.path), seen(path);
        // The watcher may hold the file under its canonical name.
        const bool same = QDir::cleanPath(seen.absoluteFilePath()) ==
                              QDir::cleanPath(fi.absoluteFilePath()) ||
                          (!fi.canonicalFilePath().isEmpty() &&
                           fi.canonicalFilePath() == seen.canonicalFilePath());
        if (!same) return;
        if (fi.isFile() && fi.size() == m_curHeader.fileSize &&
            mtimeMsOf(fi) == m_curHeader.mtimeMs)
            return;  // touched, not changed (or our own save)
        m_rebase = true;
        m_store->scheduleFlush();
    }

    bool owns(const QString &path) const { return path == m_cur.path || path == m_rot.g.path; }

    EditJournals::Stats stats() const {
        EditJournals::Stats s;
        s.generation = m_cur.gen;
        s.fileBase = m_cur.fileBase;
        s.embedded = m_active && !m_cur.fileBase;
        s.bytes = m_cur.bytes + m_pending.size();
        s.records = m_cur.records + m_pendingRecords;
        s.copying = m_rot.on;
        s.copies = m_copies;
        s.mismatches = m_mismatches;
        s.failed = m_failed;
        return s;
    }

private:
    struct Rot {
        bool on = false;
        Gen g;
        qint64 stamp = 0;
        qint64 len = 0;
        qint64 copied = 0;
        bool copyDone = false;
        QByteArray pending;
        qint64 pendingRecords = 0;
    };

    void record(NpJournal::RecordType type, qint64 pos, qint64 len, qint64 docLenAfter,
                const char *payload, qint64 payloadLen) {
        const int at = m_pending.size();
        NpJournal::appendRecord(m_pending, type, m_nextSeq, pos, len, docLenAfter, payload,
                                payloadLen);
        if (m_rot.on && m_rot.copyDone) {
            m_rot.pending.append(m_pending.constData() + at, m_pending.size() - at);
            ++m_rot.pendingRecords;
        }
        ++m_nextSeq;
        ++m_pendingRecords;
        m_docLen = docLenAfter;
        m_pendingDocLen = docLenAfter;
        m_store->scheduleFlush();
        if (!m_rot.on && !m_cur.fileBase &&
            (m_cur.bytes + m_pending.size() > kRotateBytes ||
             m_cur.records + m_pendingRecords > kRotateRecords))
            m_store->needsRotation();
    }

    void mismatch(qint64 docLenAfter) {
        qWarning("notepatra: edit journal out of step with the document; taking a copy");
        ++m_mismatches;
        m_rebase = true;
        m_docLen = docLenAfter;
        m_store->scheduleFlush();
    }

    // A new generation holding `base`; the current one is kept until the
    // new one is on disk, with its packed records unless `keepPending` is
    // false (they are in `base` anyway).
    void newGeneration(QByteArray base, bool keepPending = true) {
        abortRotation();
        retireCurrent(keepPending);
        const quint64 g = m_nextGen++;
        m_cur = Gen();
        m_cur.gen = g;
        m_cur.path = pathFor(g);
        m_curHeader = headerFor(g, base.isEmpty() ? NpJournal::BaseEmpty : NpJournal::BaseEmbedded,
                                base.size());
        m_curBase = std::move(base);
        m_curHash = false;
        m_curPending = true;
        m_docLen = m_curHeader.baseDocLen;
        m_active = true;
        m_rebase = false;
        m_store->scheduleFlush();
    }

    void retireCurrent(bool keepPending = true) {
        if (m_curPending) {
            m_curPending = false;  // never written: nothing to keep
            m_curBase.clear();
        } else if (m_cur.enqueued) {
            // What it has packed still goes to it: it is the fallback until
            // its successor is on disk.
            if (keepPending && !m_pending.isEmpty())
                appendBatch(m_cur.path, m_pending, m_pendingRecords);
            m_older << m_cur.path;
        }
        m_pending = QByteArray();
        m_pendingRecords = 0;
        m_cur = Gen();
    }

    void abortRotation() {
        if (!m_rot.on) return;
        if (m_rot.g.enqueued) remove(m_rot.g.path);
        m_rot = Rot();
        m_store->needsRotation();
    }

    NpJournal::Header headerFor(quint64 g, quint32 kind, qint64 baseLen) const {
        NpJournal::Header h;
        h.kind = kind;
        h.generation = g;
        h.firstSeq = m_nextSeq;
        h.baseDocLen = baseLen;
        if (m_ed) h.meta = m_store->metaFor(m_ed);
        return h;
    }

    QString pathFor(quint64 g) const {
        return m_store->directory() + QLatin1Char('/') + NpJournal::fileName(m_id, g);
    }
    void push(Op op) { m_store->writer()->push(std::move(op)); }
    // Records, closed by a commit record: a replay takes all of them or none.
    void appendBatch(const QString &path, QByteArray records, qint64 count) {
        NpJournal::appendRecord(records, NpJournal::RecCommit, 0, 0, count, m_pendingDocLen,
                                nullptr, 0);
        Op a;
        a.kind = Op::Append;
        a.path = path;
        a.a = std::move(records);
        push(std::move(a));
    }
    void remove(const QString &path) {
        Op r;
        r.kind = Op::Remove;
        r.path = path;
        push(std::move(r));
    }

    EditJournals *m_store;
    QPointer<Editor> m_ed;
    QString m_id;
    quint64 m_nextGen;
    quint64 m_nextSeq;
    bool m_active = false;
    bool m_failed = false;
    bool m_rebase = false;
    qint64 m_docLen = 0;
    int m_copies = 0;
    int m_mismatches = 0;

    Gen m_cur;
    bool m_curPending = false;  // its file is created at the next flush
    NpJournal::Header m_curHeader;
    QByteArray m_curBase;
    bool m_curHash = false;
    QByteArray m_pending;  // records packed since the last flush
    qint64 m_pendingRecords = 0;
    qint64 m_pendingDocLen = 0;  // the document's length after the last of them
    QStringList m_older;  // generations to delete once m_cur is on disk
    Rot m_rot;
};

// ── the store ─────────────────────────────────────────────────────────

EditJournals::EditJournals(const QString &dir, QObject *parent)
    : QObject(parent), m_dir(dir), m_writer(new JournalWriter(this)) {
    if (!QFileInfo(dir).isDir() && QDir().mkpath(dir))
        QFile::setPermissions(dir, QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                                       QFileDevice::ExeOwner);
    m_flushTimer.setSingleShot(true);
    m_flushTimer.setInterval(kFlushMs);
    connect(&m_flushTimer, &QTimer::timeout, this, &EditJournals::flush);
    m_rotationTimer.setInterval(kRotationPollMs);
    connect(&m_rotationTimer, &QTimer::timeout, this, &EditJournals::rotationTick);
    m_copyTimer.setInterval(0);
    connect(&m_copyTimer, &QTimer::timeout, this, &EditJournals::copyStep);
}

EditJournals::~EditJournals() {
    for (auto it = m_chains.begin(); it != m_chains.end(); ++it) {
        it.value()->flush();
        if (Editor *e = it.value()->editor()) e->setJournalHook(nullptr);
        it.value()->flushForGood();
    }
    m_writer->waitIdle(10000, false);
    m_writer->stop();
    qDeleteAll(m_chains);
    m_chains.clear();
}

void EditJournals::attach(Editor *e, const QString &id, quint64 nextGeneration,
                          quint64 nextSeq) {
    if (!e || m_chains.contains(e)) return;
    e->settleChange();  // a change made before the journal is not one of its records
    auto *chain = new JournalChain(this, e, id.isEmpty() ? NpJournal::newId() : id,
                                   nextGeneration, nextSeq);
    if (!id.isEmpty()) {
        QStringList old;
        for (const QString &name :
             QDir(m_dir).entryList({QStringLiteral("j-%1-*.npj").arg(id)}, QDir::Files))
            old << m_dir + QLatin1Char('/') + name;
        chain->adoptOlder(old);
    }
    m_chains.insert(e, chain);
    e->setJournalHook(chain);
    if (!m_watched.contains(e)) {
        m_watched.insert(e);
        connect(e, &QObject::destroyed, this, [this, e]() {
            m_watched.remove(e);
            if (JournalChain *c = m_chains.take(e)) {
                c->flushForGood();  // its records still go; the files stay
                delete c;
            }
        });
    }
    if (e->isModified()) chain->start();
}

void EditJournals::reattach(Editor *e, const QString &id, quint64 nextGeneration,
                            quint64 nextSeq) {
    if (JournalChain *c = chainFor(e)) {
        if (c->active()) return;
        e->setJournalHook(nullptr);
        m_chains.remove(e);
        delete c;
    }
    attach(e, id, nextGeneration, nextSeq);
}

void EditJournals::discard(Editor *e) {
    if (JournalChain *c = chainFor(e)) {
        c->end();
        c->flush();
    }
}

QString EditJournals::idFor(Editor *e) const {
    const JournalChain *c = chainFor(e);
    return c && c->active() && !c->failed() ? c->id() : QString();
}

EditJournals::Stats EditJournals::statsFor(Editor *e) const {
    const JournalChain *c = chainFor(e);
    return c ? c->stats() : Stats();
}

JournalChain *EditJournals::chainFor(Editor *e) const { return m_chains.value(e, nullptr); }

void EditJournals::scheduleFlush() {
    if (!m_flushTimer.isActive()) m_flushTimer.start();
}

void EditJournals::needsRotation() {
    if (!m_rotationTimer.isActive()) m_rotationTimer.start();
}

void EditJournals::flush() {
    m_flushTimer.stop();
    // A change whose notification was masked reaches its journal first.
    for (JournalChain *c : qAsConst(m_chains))
        if (Editor *e = c->editor()) e->settleChange();
    for (JournalChain *c : qAsConst(m_chains)) c->flush();
}

bool EditJournals::waitForWriter(int timeoutMs, bool hashes) {
    QElapsedTimer t;
    t.start();
    // Replies can hand over more (a durable generation deletes the old).
    for (int round = 0; round < 3; ++round) {
        flush();
        if (!m_writer->waitIdle(int(qMax<qint64>(1, timeoutMs - t.elapsed())), hashes))
            return false;
        QCoreApplication::sendPostedEvents(this, QEvent::MetaCall);
    }
    return true;
}

void EditJournals::onWritten(const QString &path, bool ok) {
    if (ok) return;
    for (JournalChain *c : qAsConst(m_chains))
        if (c->owns(path)) c->writeFailed(path);
}

void EditJournals::onDurable(quint64 token, bool ok) {
    for (JournalChain *c : qAsConst(m_chains)) c->durable(token, ok);
}

void EditJournals::onBaseInvalid(const QString &path) {
    for (JournalChain *c : qAsConst(m_chains)) c->baseInvalid(path);
}

void EditJournals::fileChanged(const QString &path) {
    for (JournalChain *c : qAsConst(m_chains)) c->baseFileTouched(path);
}

void EditJournals::rotationTick() {
    bool waiting = false;
    for (JournalChain *c : qAsConst(m_chains)) {
        if (!c->wantsRotation()) continue;
        waiting = true;
        if (c->editor()->msSinceEdit() < m_quietMs) continue;
        c->startRotation();
        if (!m_copyTimer.isActive()) m_copyTimer.start();
    }
    if (!waiting) m_rotationTimer.stop();
}

void EditJournals::copyStep() {
    bool more = false, throttled = false;
    for (JournalChain *c : qAsConst(m_chains)) {
        switch (c->copyStep()) {
        case JournalChain::Step::More: more = true; break;
        case JournalChain::Step::Throttled: throttled = true; break;
        case JournalChain::Step::Idle: break;
        }
    }
    if (!more && !throttled) {
        m_copyTimer.stop();
        return;
    }
    // Waiting on the disk: no busy loop on the GUI thread.
    m_copyTimer.setInterval(more ? 0 : 10);
}
