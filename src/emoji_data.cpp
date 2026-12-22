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

// "smiling" and "smile" both give "smil"; "hearts" gives "heart".
QString stemOf(const QString &w) {
    const int n = w.size();
    if (n >= 5 && w.endsWith(QLatin1String("ing"))) return w.left(n - 3);
    if (n >= 4 && (w.endsWith(QLatin1String("ed")) || w.endsWith(QLatin1String("es"))))
        return w.left(n - 2);
    if (n >= 4 && w.endsWith(QLatin1Char('s')) && !w.endsWith(QLatin1String("ss")))
        return w.left(n - 1);
    if (n >= 4 && w.endsWith(QLatin1Char('e'))) return w.left(n - 1);
    return w;
}

QStringList stemsOf(const QStringList &words) {
    QStringList out;
    for (const QString &w : words) out << stemOf(w);
    return out;
}

// 0 the word (or its stem), 1 a word prefix, -1 no match.
int matchWords(const QStringList &words, const QStringList &stems, const QString &token,
               const QString &tokenStem) {
    int best = -1;
    for (int i = 0; i < words.size(); ++i) {
        if (words.at(i) == token || stems.at(i) == tokenStem) return 0;
        if (words.at(i).startsWith(token)) best = 1;
    }
    return best;
}

// Lines without their CR: a Windows checkout (git autocrlf) or a pack saved
// in Notepad ends them in CRLF, which made every section name end in "\r".
QList<QByteArray> linesOf(const QByteArray &utf8) {
    QList<QByteArray> lines = utf8.split('\n');
    for (QByteArray &l : lines)
        if (l.endsWith('\r')) l.chop(1);
    return lines;
}

// "# ..." is a comment; "#\uFE0F\u20E3<TAB>keycap: #" is the keycap entry.
bool isComment(const QByteArray &line) { return line.startsWith('#') && !line.contains('\t'); }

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
    for (const QByteArray &raw : linesOf(utf8)) {
        if (raw.isEmpty() || isComment(raw)) continue;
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
        w.nameStems = stemsOf(w.name);
        w.keywordStems = stemsOf(w.keywords);
        m_words << w;
        m_entries << e;
    }
    return !m_entries.isEmpty();
}

int EmojiCatalog::find(const QString &text) const {
    const int exact = m_byText.value(text, -1);
    return exact >= 0 ? exact : m_byKey.value(keyOf(text), -1);
}

bool EmojiCatalog::knows(uint cp) {
    return instance().find(QString::fromUcs4(&cp, 1)) >= 0;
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
    const QStringList tokenStems = stemsOf(tokens);
    // Order: exact name, then how well the words matched (name word, keyword,
    // name prefix, keyword prefix, substring), fewer name words, shorter name,
    // table order.
    struct Hit { int tier, words, length, index; };
    QVector<Hit> hits;
    const QString whole = query.trimmed().toLower();
    for (int i = 0; i < m_entries.size(); ++i) {
        const EmojiEntry &e = m_entries.at(i);
        const Words &w = m_words.at(i);
        int tier = 0;
        bool local = false;
        for (int k = 0; k < tokens.size(); ++k) {
            const QString &t = tokens.at(k), &ts = tokenStems.at(k);
            const int name = matchWords(w.name, w.nameStems, t, ts);
            const int localName = matchWords(w.localName, w.localNameStems, t, ts);
            const int kw = matchWords(w.keywords, w.keywordStems, t, ts);
            const int localKw = matchWords(w.localKeywords, w.localKeywordStems, t, ts);
            int s = -1;
            if (name == 0 || localName == 0) s = 0;
            else if (kw == 0 || localKw == 0) s = 1;
            else if (name == 1 || localName == 1) s = 2;
            else if (kw == 1 || localKw == 1) s = 3;
            // Scripts written without spaces (Japanese, Chinese): any substring.
            else if (t.at(0).unicode() >= 0x2E80 &&
                     (e.localName.contains(t) || e.localKeywords.join(QLatin1Char(' ')).contains(t)))
                s = 4;
            if (s < 0) {
                tier = -1;
                break;
            }
            const int english[] = {name, kw, name, kw};
            local = local || s == 4 || english[s] != (s < 2 ? 0 : 1);
            tier = qMax(tier, s);
        }
        if (tier < 0) continue;
        if (e.name.toLower() == whole || (!e.localName.isEmpty() && e.localName.toLower() == whole))
            tier = -1;
        const bool useLocal = local && !e.localName.isEmpty();
        hits.append({tier, int((useLocal ? w.localName : w.name).size()),
                     int((useLocal ? e.localName : e.name).size()), i});
    }
    std::sort(hits.begin(), hits.end(), [](const Hit &a, const Hit &b) {
        if (a.tier != b.tier) return a.tier < b.tier;
        if (a.words != b.words) return a.words < b.words;
        if (a.length != b.length) return a.length < b.length;
        return a.index < b.index;
    });
    QVector<int> out;
    for (const Hit &h : hits) {
        if (out.size() >= limit) break;
        out << h.index;
    }
    return out;
}

int EmojiCatalog::loadLocalizedPack(const QByteArray &utf8) {
    int matched = 0;
    for (const QByteArray &raw : linesOf(utf8)) {
        if (raw.isEmpty() || isComment(raw)) continue;
        const QStringList f = QString::fromUtf8(raw).split(QLatin1Char('\t'));
        if (f.size() < 2) continue;
        const int idx = m_byText.value(f.at(0), -1);
        if (idx < 0) continue;
        EmojiEntry &e = m_entries[idx];
        e.localName = f.at(1);
        e.localKeywords = f.size() > 2 && !f.at(2).isEmpty() ? f.at(2).split(QLatin1Char('|'))
                                                             : QStringList();
        Words &w = m_words[idx];
        w.localName = wordsOf(e.localName);
        w.localKeywords.clear();
        for (const QString &k : e.localKeywords) w.localKeywords << wordsOf(k);
        w.localNameStems = stemsOf(w.localName);
        w.localKeywordStems = stemsOf(w.localKeywords);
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
