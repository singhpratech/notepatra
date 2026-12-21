// SPDX-License-Identifier: GPL-3.0-or-later

#include "emoji_data.h"

#include <QDir>
#include <QFile>
#include <QRegularExpression>
#include <QStandardPaths>
#include <algorithm>

namespace {

bool isTone(uint cp) { return cp >= 0x1F3FB && cp <= 0x1F3FF; }

QString keyOf(const QString &text) {
    QVector<uint> out;
    for (uint cp : text.toUcs4())
        if (!isTone(cp) && cp != 0xFE0F) out << cp;
    return QString::fromUcs4(out.constData(), out.size());
}

QStringList wordsOf(const QString &s) {
    static const QRegularExpression sep(QStringLiteral("[\\s:,()\\-]+"));
    return s.toLower().split(sep, Qt::SkipEmptyParts);
}

// 0 exact word, 1 word prefix, -1 no match.
int matchWords(const QStringList &words, const QString &token) {
    int best = -1;
    for (const QString &w : words) {
        if (w == token) return 0;
        if (w.startsWith(token)) best = 1;
    }
    return best;
}

}  // namespace

const EmojiCatalog &EmojiCatalog::instance() { return mutableInstance(); }

EmojiCatalog &EmojiCatalog::mutableInstance() {
    static EmojiCatalog *catalog = [] {
        auto *c = new EmojiCatalog;
        QFile f(QStringLiteral(":/emoji/emoji_table.txt"));
        if (f.open(QIODevice::ReadOnly)) c->load(f.readAll());
        return c;
    }();
    return *catalog;
}

bool EmojiCatalog::load(const QByteArray &utf8) {
    m_entries.clear();
    m_sections.clear();
    m_bySection.clear();
    m_byText.clear();
    m_byKey.clear();
    m_words.clear();
    QString section;
    for (const QByteArray &raw : utf8.split('\n')) {
        if (raw.isEmpty() || raw.startsWith('#')) continue;
        const QString line = QString::fromUtf8(raw);
        if (line.startsWith(QLatin1Char('='))) {
            section = line.mid(1);
            if (!m_sections.contains(section)) m_sections << section;
            continue;
        }
        const QStringList f = line.split(QLatin1Char('\t'));
        if (f.size() < 2 || f.at(0).isEmpty()) continue;
        EmojiEntry e;
        e.text = f.at(0);
        e.name = f.at(1);
        if (f.size() > 2 && !f.at(2).isEmpty()) e.keywords = f.at(2).split(QLatin1Char('|'));
        if (f.size() > 3)
            for (const QString &i : f.at(3).split(QLatin1Char(','), Qt::SkipEmptyParts))
                e.toneAt << i.toInt();
        e.section = section;
        const int idx = m_entries.size();
        m_bySection[section] << idx;
        if (!m_byText.contains(e.text)) m_byText.insert(e.text, idx);
        const QString key = keyOf(e.text);
        if (!m_byKey.contains(key)) m_byKey.insert(key, idx);
        Words w;
        w.name = wordsOf(e.name);
        for (const QString &k : e.keywords) w.keywords << wordsOf(k);
        m_words << w;
        m_entries << e;
    }
    return !m_entries.isEmpty();
}

int EmojiCatalog::find(const QString &text) const {
    const int exact = m_byText.value(text, -1);
    return exact >= 0 ? exact : m_byKey.value(keyOf(text), -1);
}

QString EmojiCatalog::withTone(const EmojiEntry &e, int tone) {
    if (tone < 1 || tone > 5 || e.toneAt.isEmpty()) return e.text;
    const QVector<uint> cps = e.text.toUcs4();
    QVector<uint> out;
    bool dropVs = false;
    for (int i = 0; i < cps.size(); ++i) {
        if (dropVs && cps.at(i) == 0xFE0F) {
            dropVs = false;
            continue;
        }
        dropVs = false;
        out << cps.at(i);
        if (e.toneAt.contains(i)) {
            out << uint(0x1F3FA + tone);
            dropVs = true;
        }
    }
    return QString::fromUcs4(out.constData(), out.size());
}

QVector<int> EmojiCatalog::search(const QString &query, int limit) const {
    const QStringList tokens = wordsOf(query);
    if (tokens.isEmpty()) return {};
    struct Hit { int score; int index; };
    QVector<Hit> hits;
    const QString whole = query.trimmed().toLower();
    for (int i = 0; i < m_entries.size(); ++i) {
        const EmojiEntry &e = m_entries.at(i);
        const Words &w = m_words.at(i);
        const QStringList &nameWords = w.name, &kwWords = w.keywords;
        const QStringList &localWords = w.localName, &localKw = w.localKeywords;
        int score = 0;
        bool all = true;
        for (const QString &t : tokens) {
            int s = matchWords(nameWords, t);
            if (s < 0) s = matchWords(localWords, t);
            if (s < 0) {
                s = matchWords(kwWords, t);
                if (s < 0) s = matchWords(localKw, t);
                if (s >= 0) s += 2;
            }
            // Scripts written without spaces (Japanese, Chinese): any substring.
            if (s < 0 && t.at(0).unicode() >= 0x2E80 &&
                (e.localName.contains(t) || e.localKeywords.join(QLatin1Char(' ')).contains(t)))
                s = 4;
            if (s < 0) {
                all = false;
                break;
            }
            score += s;
        }
        if (!all) continue;
        if (e.name.toLower() == whole || e.localName.toLower() == whole) score -= 10;
        hits.append({score, i});
    }
    std::stable_sort(hits.begin(), hits.end(),
                     [](const Hit &a, const Hit &b) { return a.score < b.score; });
    QVector<int> out;
    for (const Hit &h : hits) {
        if (out.size() >= limit) break;
        out << h.index;
    }
    return out;
}

int EmojiCatalog::loadLocalizedPack(const QByteArray &utf8) {
    int matched = 0;
    for (const QByteArray &raw : utf8.split('\n')) {
        if (raw.isEmpty() || raw.startsWith('#')) continue;
        const QStringList f = QString::fromUtf8(raw).split(QLatin1Char('\t'));
        if (f.size() < 2) continue;
        const int idx = m_byText.value(f.at(0), -1);
        if (idx < 0) continue;
        EmojiEntry &e = m_entries[idx];
        e.localName = f.at(1);
        e.localKeywords = f.size() > 2 && !f.at(2).isEmpty() ? f.at(2).split(QLatin1Char('|'))
                                                             : QStringList();
        m_words[idx].localName = wordsOf(e.localName);
        m_words[idx].localKeywords.clear();
        for (const QString &k : e.localKeywords) m_words[idx].localKeywords << wordsOf(k);
        ++matched;
    }
    return matched;
}

QString EmojiCatalog::packPath(const QString &lang) {
    const QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return QDir(base).filePath(QStringLiteral("packs/characters-%1.txt").arg(lang));
}

bool EmojiCatalog::loadInstalledPack(const QString &lang) {
    if (lang.isEmpty() || lang.startsWith(QLatin1String("en"))) return false;
    QFile f(packPath(lang));
    if (!f.open(QIODevice::ReadOnly)) return false;
    return loadLocalizedPack(f.readAll()) > 0;
}
