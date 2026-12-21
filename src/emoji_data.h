// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_EMOJI_DATA_H
#define NOTEPATRA_EMOJI_DATA_H

// The emoji and character table behind Edit > Insert > Emoji & Symbols.
// Built by scripts/gen_emoji_table.py into resources/emoji/emoji_table.txt
// (English names and keywords) and compiled in as :/emoji/emoji_table.txt.
//
// Names and keywords in other languages come from an optional Characters
// pack: a UTF-8 file <AppData>/packs/characters-<lang>.txt with lines
// "<text>\t<name>\t<kw1|kw2|...>" keyed by the same <text> as the table.
// loadInstalledPack() reads it when present; Lite ships no pack.

#include <QHash>
#include <QString>
#include <QStringList>
#include <QVector>

struct EmojiEntry {
    QString text;           // as inserted without a skin tone
    QString name;           // English (CLDR short name)
    QStringList keywords;   // English
    QString section;        // "smileys" ... "flags", "chars:arrows" ...
    QVector<int> toneAt;    // code point indices a skin tone follows; empty = none
    QString localName;      // from a Characters pack, if loaded
    QStringList localKeywords;
};

class EmojiCatalog {
public:
    // The compiled-in table, loaded on first use.
    static const EmojiCatalog &instance();
    // The same, for loading a Characters pack into it.
    static EmojiCatalog &mutableInstance();

    bool load(const QByteArray &utf8);
    const QVector<EmojiEntry> &entries() const { return m_entries; }
    // Section ids in table order ("smileys", ..., "chars:typography", ...).
    QStringList sections() const { return m_sections; }
    QVector<int> section(const QString &id) const { return m_bySection.value(id); }

    // Entry for `text`, with or without a skin tone; -1 if none.
    int find(const QString &text) const;
    // An emoji code point newer than Qt's Unicode tables (NpUnicodeHex::Known).
    static bool knows(uint cp);
    // Matches for a query: every word must be (the stem of) or start a word
    // of the name or a keyword (English or pack). Best matches first.
    QVector<int> search(const QString &query, int limit = 300) const;

    // `e.text` with skin tone 1..5 (0 = none, or the entry takes none).
    static QString withTone(const EmojiEntry &e, int tone);

    // Characters pack: entries matched by text. Returns how many matched.
    int loadLocalizedPack(const QByteArray &utf8);
    static QString packPath(const QString &lang);
    bool loadInstalledPack(const QString &lang);

private:
    QVector<EmojiEntry> m_entries;
    QStringList m_sections;
    QHash<QString, QVector<int>> m_bySection;
    QHash<QString, int> m_byText;
    QHash<QString, int> m_byKey;  // text without tones and FE0F
    // Lower-case search words per entry (name, keywords, pack name, pack
    // keywords) and their stems.
    struct Words {
        QStringList name, keywords, localName, localKeywords;
        QStringList nameStems, keywordStems, localNameStems, localKeywordStems;
    };
    QVector<Words> m_words;
};

#endif
