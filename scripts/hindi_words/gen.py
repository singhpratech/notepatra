#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Build resources/hindi/hi_words.txt, the Hindi word list behind word
suggestions (src/hindi_words.cpp), from two openly licensed sources.

Inputs (download them yourself, then pass the paths):

  hi_full.txt   Hindi word frequencies from OpenSubtitles 2018, by Hermit
                Dave's FrequencyWords (content CC BY-SA 4.0), commit
                bd9e23103f0a7f89b4c604ecf8638e6f62ee0211:
                https://raw.githubusercontent.com/hermitdave/FrequencyWords/
                bd9e23103f0a7f89b4c604ecf8638e6f62ee0211/content/2018/hi/hi_full.txt
  pages.xml.bz2 Hindi Wikipedia article dump (text CC BY-SA 4.0), 2026-12-01:
                https://dumps.wikimedia.org/hiwiki/20261201/
                hiwiki-20261201-pages-articles.xml.bz2
                (md5 9e6522461255c028e4ff61110f91a65b)

  python3 -I scripts/hindi_words/gen.py hi_full.txt hiwiki-20261201-pages-articles.xml.bz2
  python3 -I scripts/hindi_words/gen.py --check hi_full.txt hiwiki-...xml.bz2

Both sources are CC BY-SA 4.0, which Creative Commons lists as one-way
compatible with GPLv3 (https://creativecommons.org/share-your-work/licensing-
considerations/compatible-licenses), so the list ships under GPL-3.0-or-later
with the attribution in resources/hindi/LICENSE.

Cleaning: every token is NFC-normalised; a word is kept only when it is made
of Devanagari letters and signs alone (no Latin, digits, danda, punctuation,
joiners or hyphens), starts with a letter or an independent vowel, and is at
least two code points long. A short list of obvious profanity and slurs is
dropped (exact words, and words containing the roots in BLOCK_ROOTS).

Ranking: each word's share of its source (count / source total), averaged
over the two sources, so conversational words from the subtitles and the
wider vocabulary of the encyclopedia both rank. A word found only in
Wikipedia needs at least WIKI_MIN occurrences there (drops one-off names and
typos). The MAX_WORDS best are written, most frequent first.

Output, UTF-8 with LF: '#' comment lines, then one word per line.
"""

import argparse
import bz2
import collections
import os
import re
import sys
import unicodedata

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
OUT = os.path.join(ROOT, "resources", "hindi", "hi_words.txt")
MAX_WORDS = 50000
WIKI_MIN = 25

# Devanagari letters and signs a Hindi word may hold: U+0900..U+0963 (signs,
# vowels, consonants, vowel signs, virama, nukta, stress signs, vocalic
# letters) and U+0971..U+097F (high spacing dot, extra letters). Not the
# danda (0964/0965), the digits (0966-096F) or the abbreviation sign (0970).
WORD = re.compile("^[\u0900-\u0963\u0971-\u097F]+$")
# Signs that cannot start a word.
NOT_FIRST = set(chr(c) for c in list(range(0x0900, 0x0904)) + list(range(0x093A, 0x0950))
                + list(range(0x0951, 0x0958)) + [0x0962, 0x0963])
# Characters stripped from the ends of a token before it is checked.
EDGE = "\"'`“”‘’()[]{}<>«»|=*#:;,.!?।॥…–—-_/\\~^%&+@$0123456789०१२३४५६७८९"
TOKEN = re.compile(r"[^\s|=\[\]{}<>]+")

BLOCK_WORDS = """
कमीना कमीने कमीनी कमीनों हरामी हरामियों कुतिया कुतियों भड़वा भड़वे भड़वों रंडी रंडियों
रण्डी हिजड़ा हिजड़े छिनाल छिनाल्
"""
BLOCK_ROOTS = """
चोद चुद चूत भोसड़ गांड गाँड लौड़ा लौड़े लौडा लौडे हरामज़ाद हरामजाद हरामखोर हरामख़ोर
मादरजात बहनचो बहिनचो भेनचो
"""


def nfc(s):
    return unicodedata.normalize("NFC", s)


BLOCKED = set(nfc(w) for w in BLOCK_WORDS.split())
ROOTS = [nfc(w) for w in BLOCK_ROOTS.split()]


def clean(token):
    w = nfc(token.strip(EDGE))
    if len(w) < 2 or not WORD.match(w) or w[0] in NOT_FIRST:
        return None
    if w in BLOCKED or any(r in w for r in ROOTS):
        return None
    return w


def read_subtitles(path):
    counts = collections.Counter()
    with open(path, encoding="utf-8") as f:
        for line in f:
            parts = line.split()
            if len(parts) != 2 or not parts[1].isdigit():
                continue
            w = clean(parts[0])
            if w:
                counts[w] += int(parts[1])
    return counts


def read_wikipedia(path):
    counts = collections.Counter()
    in_text = False
    with bz2.open(path, "rt", encoding="utf-8", errors="replace") as f:
        for line in f:
            if not in_text:
                i = line.find("<text")
                if i < 0:
                    continue
                in_text = True
                line = line[line.find(">", i) + 1:]
            j = line.find("</text>")
            if j >= 0:
                line = line[:j]
                in_text = False
            for tok in TOKEN.findall(line):
                w = clean(tok)
                if w:
                    counts[w] += 1
    return counts


def build(subs_path, wiki_path):
    subs = read_subtitles(subs_path)
    wiki = read_wikipedia(wiki_path)
    ts, tw = float(sum(subs.values())), float(sum(wiki.values()))
    score = {}
    for w in set(subs) | set(wiki):
        cs, cw = subs.get(w, 0), wiki.get(w, 0)
        if cs == 0 and cw < WIKI_MIN:
            continue
        score[w] = (cs / ts + cw / tw) / 2.0
    ranked = sorted(score, key=lambda w: (-score[w], w))[:MAX_WORDS]
    head = [
        "# Hindi words for word suggestions, most frequent first, one per line (NFC).",
        "# Generated by scripts/hindi_words/gen.py from OpenSubtitles 2018 frequencies",
        "# (hermitdave/FrequencyWords, CC BY-SA 4.0) and Hindi Wikipedia 2026-12-01",
        "# (CC BY-SA 4.0). Licence and attribution: resources/hindi/LICENSE.",
    ]
    return "\n".join(head + ranked) + "\n", len(subs), len(wiki), len(ranked)


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--check", action="store_true", help="fail if the file differs")
    ap.add_argument("subtitles")
    ap.add_argument("wikipedia")
    a = ap.parse_args()
    text, ns, nw, nr = build(a.subtitles, a.wikipedia)
    if a.check:
        with open(OUT, encoding="utf-8", newline="") as f:
            if f.read() != text:
                sys.exit("gen.py: %s is out of date" % OUT)
        print("gen.py: %s is up to date" % OUT)
        return
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with open(OUT, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print("gen.py: %d subtitle words, %d Wikipedia words -> %d written to %s"
          % (ns, nw, nr, OUT))


if __name__ == "__main__":
    main()
