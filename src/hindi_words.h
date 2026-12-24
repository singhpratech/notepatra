// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_HINDI_WORDS_H
#define NOTEPATRA_HINDI_WORDS_H

#include <QString>
#include <QStringList>

// The bundled Hindi word list behind word suggestions: about 50,000 words,
// most frequent first (resources/hindi/hi_words.txt, made by
// scripts/hindi_words/gen.py; compressed into the binary as
// :/hindi/hi_words.txt). Read the first time a suggestion for a Devanagari
// word is wanted, never at startup.
namespace HindiWords {

// Whether `s` starts with a Devanagari character (U+0900-U+097F, U+A8E0-U+A8FF).
bool isDevanagari(const QString &s);

// Words of the list that start with `prefix` and are longer, most frequent
// first, at most `max`. Loads the list on the first call.
QStringList complete(const QString &prefix, int max);

// Whether the list has been read (tests: it must not be at startup).
bool isLoaded();

// Whether suggestions from the list are wanted now: not while phonetic typing
// is set to another Devanagari language (Marathi, Nepali, Sanskrit, ...).
bool wanted();

}  // namespace HindiWords

#endif
