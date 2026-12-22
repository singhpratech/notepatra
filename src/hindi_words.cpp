// SPDX-License-Identifier: GPL-3.0-or-later

#include "hindi_words.h"
#include "config.h"
#include "typing_schemes.h"

#include <QFile>
#include <QVector>

#include <algorithm>

namespace {

struct List {
    bool loaded = false;
    QStringList words;    // most frequent first
    QVector<int> byText;  // indices into words, sorted by text
};

List &list() {
    static List l;
    return l;
}

void load() {
    List &l = list();
    if (l.loaded) return;
    l.loaded = true;
    QFile f(QStringLiteral(":/hindi/hi_words.txt"));
    if (!f.open(QIODevice::ReadOnly)) return;  // a binary built without the resource
    const QByteArray data = f.readAll();
    l.words.reserve(60000);
    for (const QByteArray &line : data.split('\n')) {
        if (line.isEmpty() || line.startsWith('#')) continue;
        l.words << QString::fromUtf8(line.trimmed());
    }
    l.byText.resize(int(l.words.size()));
    for (int i = 0; i < l.byText.size(); ++i) l.byText[i] = i;
    std::sort(l.byText.begin(), l.byText.end(),
              [&w = l.words](int a, int b) { return w.at(a) < w.at(b); });
}

}  // namespace

namespace HindiWords {

bool isDevanagari(const QString &s) {
    if (s.isEmpty()) return false;
    const ushort c = s.at(0).unicode();
    return (c >= 0x0900 && c <= 0x097F) || (c >= 0xA8E0 && c <= 0xA8FF);
}

QStringList complete(const QString &typed, int max) {
    const QString prefix = typed.normalized(QString::NormalizationForm_C);  // the list is NFC
    if (prefix.isEmpty() || max <= 0) return {};
    load();
    const List &l = list();
    // Every word with the prefix sits in one run of the text order; keep the
    // `max` with the lowest frequency rank.
    auto it = std::lower_bound(l.byText.cbegin(), l.byText.cend(), prefix,
                               [&w = l.words](int i, const QString &p) { return w.at(i) < p; });
    QVector<int> ranks;
    for (; it != l.byText.cend() && l.words.at(*it).startsWith(prefix); ++it)
        if (l.words.at(*it).size() > prefix.size()) ranks << *it;
    const int n = qMin(max, int(ranks.size()));
    std::partial_sort(ranks.begin(), ranks.begin() + n, ranks.end());
    QStringList out;
    for (int i = 0; i < n; ++i) out << l.words.at(ranks.at(i));
    return out;
}

bool isLoaded() { return list().loaded; }

bool wanted() {
    const QString id = Config::instance().typingScheme;
    if (id.isEmpty() || id.section(QLatin1Char('-'), 0, 0) == QLatin1String("hi")) return true;
    for (const TypingScheme &s : npTypingSchemes())
        if (s.id == id) return s.script != QLatin1String("Deva");
    return true;
}

}  // namespace HindiWords
