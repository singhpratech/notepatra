#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Build rust-core/data/translit/lexicon_hi.txt from the lemma lists here.

The lemma lists were written for Notepatra from the authors' own knowledge
(no third-party word list or corpus). Each line: word<TAB>class<TAB>tier.

class: n no inflection (also mass and abstract nouns); m1 masculine -आ (-े -ों);
m2 masculine, oblique plural only (-ों -ियों -ुओं -ओं); m3 masculine -आ
without a plural (-े); f1 feminine -ई/-इ (-ियाँ -ियों); f2 feminine
consonant/-आ/-ऊ (-ें/-एँ -ों/-ओं); f3 feminine -िया (-ियाँ -ियों); a1 adjective
-आ (-े -ी); v verb stem (infinitive, participles, perfective, subjunctive,
future, imperatives, -कर; irregular कर दे ले जा हो).
tier: 0 core function words, 1 everyday, 2 common, 3 less common, 4 rare.

Score = log2(lemma position + 2) + form penalty, lemmas ordered by tier
plus a per-file offset; the first outputs of words_hi.tsv are added too.
The 25,000 best-scoring words are written, most frequent first.

usage: gen.py            rewrite lexicon_hi.txt
       gen.py --check    fail if lexicon_hi.txt differs from a fresh build
"""
import math
import os
import sys
import unicodedata

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", "..", ".."))
OUT = os.path.join(ROOT, "rust-core", "data", "translit", "lexicon_hi.txt")
WORDS = os.path.join(ROOT, "rust-core", "data", "translit", "words_hi.tsv")
# (file, tier offset): function words and verbs first, formal nouns last.
LISTS = [
    ("function_verbs_adjectives.tsv", 0.0),
    ("nouns_everyday.tsv", 0.25),
    ("nouns_formal.tsv", 0.5),
    ("extra.tsv", 0.5),
]
MAX_WORDS = 25000
CLASSES = {"n", "m1", "m2", "m3", "f1", "f2", "f3", "a1", "v"}


def nfc(s):
    return unicodedata.normalize("NFC", s)


def ends_consonant(w):
    c = w[-1]
    return ("\u0915" <= c <= "\u0939") or c == "\u093c"


INDEP = set("अआइईउऊऋएऐओऔऑ")


def noun_forms(w, cls):
    if cls == "m3":
        return noun_forms(w, "m1")[:2]
    out = [(w, 0.0)]
    if cls == "m1":
        if w.endswith("आँ"):  # कुआँ
            st = w[:-2]
            out += [(st + "एँ", 0.6), (st + "ओं", 1.5)]
        elif w.endswith("ाँ"):
            st = w[:-2]
            out += [(st + "ें", 0.6), (st + "ों", 1.5)]
        elif w.endswith("या") and len(w) > 2:
            st = w[:-1]
            out += [(w[:-2] + "ए", 0.6), (st + "ों", 1.5)]
        elif w.endswith("ा"):
            st = w[:-1]
            out += [(st + "े", 0.6), (st + "ों", 1.5)]
    elif cls == "m2" and (w.endswith("आँ") or w.endswith("आ") or w.endswith("िया") or w.endswith("इया")):
        if w.endswith("आँ"):
            st = w[:-2]
            out += [(st + "एँ", 0.6), (st + "ओं", 1.5)]
        else:
            out += [(w[:-1] + "ए" if w.endswith("आ") else w[:-2] + "ए", 0.6),
                    (w[:-1] + "ओं" if w.endswith("आ") else w[:-1] + "ों", 1.5)]
    elif cls == "m2":
        out.append((obl_pl(w), 1.5))
    elif cls in ("f1", "f3"):
        if w.endswith("िया"):
            st = w[:-1]
            out += [(st + "ाँ", 1.1), (st + "ों", 1.5)]
        elif w.endswith("ी") or w.endswith("ि"):
            st = w[:-1]
            out += [(st + "ियाँ", 1.1), (st + "ियों", 1.5)]
        elif w.endswith("ई") or w.endswith("इ"):
            st = w[:-1]
            out += [(st + "इयाँ", 1.1), (st + "इयों", 1.5)]
    elif cls == "f2":
        if ends_consonant(w):
            out += [(w + "ें", 1.0), (w + "ों", 1.5)]
        elif w.endswith("ा") or w.endswith("औ") or w.endswith("ौ") or w[-1] in INDEP:
            out += [(w + "एँ", 1.0), (w + "ओं", 1.5)]
        elif w.endswith("ू"):
            st = w[:-1] + "ु"
            out += [(st + "एँ", 1.0), (st + "ओं", 1.5)]
        elif w.endswith("ि") or w.endswith("ी"):
            st = w[:-1]
            out += [(st + "ियाँ", 1.1), (st + "ियों", 1.5)]
    elif cls == "a1":
        if w.endswith("ाँ"):
            st = w[:-2]
            out += [(st + "ें", 0.3), (st + "ीं", 0.5)]
        elif w.endswith("या") and len(w) > 2 and w[-3] not in INDEP:
            st = w[:-2]
            out += [(st + "ए", 0.3), (st + "ई", 0.3)]
        elif w.endswith("ा"):
            st = w[:-1]
            out += [(st + "े", 0.3), (st + "ी", 0.3)]
    return out


def obl_pl(w):
    if ends_consonant(w):
        return w + "ों"
    if w.endswith("ी") or w.endswith("ि"):
        return w[:-1] + "ियों"
    if w.endswith("ई") or w.endswith("इ"):
        return w[:-1] + "इयों"
    if w.endswith("ू") or w.endswith("ु"):
        return w[:-1] + "ुओं"
    if w.endswith("ऊ"):
        return w[:-1] + "उओं"
    if w.endswith("ा") or w[-1] in INDEP:
        return w + "ओं"
    return w + "ओं"


# Consonant-stem endings with penalties.
CONS = [
    ("", 0.6), ("ना", 0.0), ("ने", 0.4), ("नी", 1.4), ("ता", 0.5), ("ती", 0.7), ("ते", 0.5),
    ("तीं", 3.0), ("ा", 0.5), ("ी", 0.8), ("े", 0.7), ("ीं", 3.0), ("कर", 1.0), ("के", 1.6),
    ("ो", 0.9), ("ें", 1.1), ("ूँ", 1.8), ("ेगा", 1.0), ("ेगी", 1.4), ("ेंगे", 1.2),
    ("ेंगी", 2.4), ("ोगे", 1.7), ("ोगी", 2.4), ("ूँगा", 1.7), ("ूँगी", 2.4), ("िए", 1.4),
    ("िएगा", 3.0),
]
# Vowel stems (-ा -ो -ू) after the stem.
VOW = [
    ("", 0.6), ("ना", 0.0), ("ने", 0.4), ("नी", 1.4), ("ता", 0.5), ("ती", 0.7), ("ते", 0.5),
    ("तीं", 3.0), ("या", 0.5), ("ई", 0.8), ("ए", 0.7), ("ईं", 3.0), ("कर", 1.0), ("के", 1.6),
    ("ओ", 0.9), ("एँ", 1.1), ("ऊँ", 1.8), ("एगा", 1.0), ("एगी", 1.4), ("एँगे", 1.2),
    ("एँगी", 2.4), ("ओगे", 1.7), ("ओगी", 2.4), ("ऊँगा", 1.7), ("ऊँगी", 2.4), ("इए", 1.4),
    ("इएगा", 3.0),
]


# Modal stems: no imperative, polite or -कर forms.
MODAL = {"सक", "चुक"}
MODAL_SKIP = {"", "िए", "िएगा", "कर", "के"}


def verb_forms(st):
    if st in IRREG:
        return IRREG[st]
    if st in MODAL:
        return [(st + s, p) for s, p in CONS if s not in MODAL_SKIP]
    out = []
    if ends_consonant(st):
        for suf, p in CONS:
            out.append((st + suf, p))
    elif st.endswith("ा") or st.endswith("ो") or st[-1] in "आओ":
        for suf, p in VOW:
            out.append((st + suf, p))
    elif st.endswith("ू"):
        sh = st[:-1] + "ु"
        for suf, p in VOW:
            if suf in ("", "ना", "ने", "नी", "ता", "ती", "ते", "तीं", "कर", "के"):
                out.append((st + suf, p))
            elif suf == "या":
                out.append((sh + "आ", p))
            else:
                out.append((sh + suf, p))
    elif st.endswith("ी"):
        sh = st[:-1] + "ि"
        for suf, p in VOW:
            if suf in ("", "ना", "ने", "नी", "ता", "ती", "ते", "तीं", "कर", "के"):
                out.append((st + suf, p))
            elif suf == "या":
                out.append((sh + "या", p))
            elif suf == "ई":
                out.append((st, p))
            elif suf == "ईं":
                out.append((st + "ं", p))
            elif suf == "ओ":
                out.append((sh + "यो", p))
            elif suf == "ओगे":
                out.append((sh + "योगे", p))
            elif suf == "ओगी":
                out.append((sh + "योगी", p))
            elif suf == "इए":
                out.append((st + "जिए", p))
            elif suf == "इएगा":
                out.append((st + "जिएगा", p))
            else:
                out.append((sh + suf, p))
    elif st.endswith("े"):
        for suf, p in VOW:
            out.append((st + suf, p))
    else:
        out.append((st, 0.6))
    return out


def irregular():
    r = {}
    r["कर"] = [(f, p) for f, p in [(("कर" + s), p) for s, p in CONS if s not in ("ा", "ी", "ीं", "कर")]] + [
        ("किया", 0.5), ("की", 0.8), ("किए", 0.7), ("कीं", 3.0), ("कीजिए", 1.4), ("करिए", 1.6),
        ("कीजिएगा", 3.0)]
    for st, perf, pol in (("दे", "दि", "दीजिए"), ("ले", "लि", "लीजिए")):
        b = st[0]
        r[st] = [(st, 0.6), (st + "ना", 0.0), (st + "ने", 0.4), (st + "नी", 1.4), (st + "ता", 0.5),
                 (st + "ती", 0.7), (st + "ते", 0.5), (st + "तीं", 3.0), (perf + "या", 0.5),
                 (b + "ी", 0.8), (perf + "ए", 0.7), (b + "ीं", 3.0), (st + "कर", 1.0),
                 (st + "के", 1.6), (b + "ो", 0.9), (st + "ं", 1.1), (b + "ूँ", 1.8),
                 (st + "गा", 1.0), (st + "गी", 1.4), (st + "ंगे", 1.2), (st + "ंगी", 2.4),
                 (b + "ोगे", 1.7), (b + "ोगी", 2.4), (b + "ूँगा", 1.7), (b + "ूँगी", 2.4),
                 (pol, 1.4), (pol + "गा", 3.0)]
    jaa = [(f, p) for f, p in verb_forms_plain("जा") if f not in ("जाया", "जाई", "जाईं")]
    jaa = [(f, p) for f, p in jaa if f != "जाए"] + [("गया", 0.5), ("गई", 0.8), ("गए", 0.7),
                                                     ("गईं", 3.0), ("जाए", 0.9)]
    r["जा"] = jaa
    r["हो"] = [("हो", 0.0), ("होना", 0.0), ("होने", 0.4), ("होनी", 1.4), ("होता", 0.5),
              ("होती", 0.7), ("होते", 0.5), ("होतीं", 3.0), ("हुआ", 0.5), ("हुई", 0.8),
              ("हुए", 0.7), ("हुईं", 3.0), ("होकर", 1.0), ("होके", 1.6), ("हों", 1.1),
              ("होऊँ", 2.5), ("होगा", 1.0), ("होगी", 1.4), ("होंगे", 1.2), ("होंगी", 2.4),
              ("होगे", 1.7), ("होओगे", 3.5), ("होऊँगा", 2.5), ("होइए", 1.6)]
    return r


def verb_forms_plain(st):
    return [(st + s, p) for s, p in VOW]


IRREG = irregular()


def build():
    lemmas = []  # (weight, word, class)
    for name, offset in LISTS:
        rows = []
        with open(os.path.join(HERE, name), encoding="utf-8") as f:
            for no, line in enumerate(f, 1):
                line = line.rstrip("\r\n")
                if not line.strip() or line.startswith("#"):
                    continue
                cols = line.split("\t")
                if len(cols) != 3 or cols[1] not in CLASSES or not cols[2].isdigit() or not cols[0]:
                    sys.exit(f"{name}:{no}: want word<TAB>class<TAB>tier, got {line!r}")
                w, c, t = cols
                rows.append((nfc(w), c, int(t)))
        per_tier = {}
        for r in rows:
            per_tier.setdefault(r[2], []).append(r)
        for t, rs in per_tier.items():
            for j, (w, c, _) in enumerate(rs):
                lemmas.append((t - 1 + offset + j / len(rs), w, c))
    lemmas.sort(key=lambda x: x[0])
    score = {}

    def add(w, s):
        w = nfc(w)
        if not w or any(not ("\u0900" <= ch <= "\u097f") for ch in w):
            return
        if w not in score or s < score[w]:
            score[w] = s

    for pos, (_, w, c) in enumerate(lemmas):
        base = math.log2(pos + 2)
        for f, p in verb_forms(w) if c == "v" else noun_forms(w, c):
            add(f, base + p)
    n = 0
    with open(WORDS, encoding="utf-8") as f:
        for line in f:
            if not line.strip() or line.startswith("#"):
                continue
            cols = line.rstrip("\n").split("\t")
            if len(cols) > 1 and cols[1].strip():
                n += 1
                add(cols[1].strip(), math.log2(3 * n + 2))
    # Rounded so last-bit libm differences cannot reorder ties.
    words = sorted(score, key=lambda w: (round(score[w], 9), w))[:MAX_WORDS]
    return HEADER + "".join(w + "\n" for w in words)


HEADER = """# Hindi lexicon for phonetic typing: one word per line, most frequent first.
# Generated by scripts/translit/hi_lexicon/gen.py from lemma lists written
# for Notepatra (no third-party word list). Edit the lists, then re-run it.
# App spelling conventions: nukta only on ज़ फ़, chandrabindu where standard,
# ए/ई verb forms. NFC. build.rs packs this file for src/translit/lexicon.rs.
"""


def main():
    text = build()
    if "--check" in sys.argv[1:]:
        with open(OUT, encoding="utf-8", newline="") as f:
            if f.read().replace("\r\n", "\n") != text:
                print("lexicon_hi.txt is stale: re-run scripts/translit/hi_lexicon/gen.py",
                      file=sys.stderr)
                return 1
        print("lexicon_hi.txt is current")
        return 0
    with open(OUT, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print(f"{text.count(chr(10)) - HEADER.count(chr(10))} words written")
    return 0


if __name__ == "__main__":
    sys.exit(main())
