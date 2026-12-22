#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Generate resources/emoji/emoji_table.txt for Edit > Insert > Emoji & Symbols.

Inputs (download them yourself, then pass the paths):

  emoji-test.txt    https://unicode.org/Public/emoji/latest/emoji-test.txt
  annotations.json  CLDR English keywords, from
                    https://github.com/unicode-org/cldr-json
                    cldr-json/cldr-annotations-full/annotations/en/annotations.json
  UnicodeData.txt   https://unicode.org/Public/UCD/latest/ucd/UnicodeData.txt

All three are Unicode data under the Unicode License v3
(https://www.unicode.org/license.txt).

  python3 scripts/gen_emoji_table.py emoji-test.txt annotations.json UnicodeData.txt
  python3 scripts/gen_emoji_table.py --check emoji-test.txt annotations.json UnicodeData.txt

Only fully-qualified emoji up to --max-version (default 15.1) are kept, as
newer ones draw as boxes with the colour fonts Qt 5 finds on most systems.
Skin-tone variants are not listed: an entry that takes a tone carries the
code point indices the modifier follows (same tone on every person; mixed
tones such as a couple with two tones are left out).

Output format, UTF-8, one record per line:

  #...                          comment
  =<section>                    a section: smileys people nature food travel
                                activities objects symbols flags, or
                                chars:<subset> for the built-in characters
  <text>\t<name>\t<keywords>[\t<tone>]
                                keywords are '|'-separated; tone is a comma
                                list of code point indices (FE0F right after
                                one of them is dropped when a tone is added)

rcc compresses the file into the binary (resources/emoji.qrc).
"""

import argparse
import json
import os
import sys

GROUPS = {
    "Smileys & Emotion": "smileys",
    "People & Body": "people",
    "Animals & Nature": "nature",
    "Food & Drink": "food",
    "Travel & Places": "travel",
    "Activities": "activities",
    "Objects": "objects",
    "Symbols": "symbols",
    "Flags": "flags",
}

TONES = [0x1F3FB, 0x1F3FC, 0x1F3FD, 0x1F3FE, 0x1F3FF]


def rng(a, b):
    return list(range(a, b + 1))


# Characters that are not emoji but often needed in text. Order is display order.
CHARS = [
    ("typography", [0x2018, 0x2019, 0x201C, 0x201D, 0x201A, 0x201E, 0x2039, 0x203A, 0xAB, 0xBB,
                    0x2010, 0x2011, 0x2012, 0x2013, 0x2014, 0x2015, 0x2026, 0xB7, 0x2022, 0x2023,
                    0x2027, 0xA7, 0xB6, 0x2020, 0x2021, 0xA9, 0xAE, 0x2122, 0x2116, 0x2103,
                    0x2109, 0xA1, 0xBF, 0x203D, 0x2042, 0x203B, 0x2032, 0x2033, 0xB0, 0x2030]),
    ("spaces", [0xA0, 0x202F, 0x2009, 0x200A, 0x2002, 0x2003, 0x200B, 0x200C, 0x200D, 0x2060,
                0xAD]),
    ("arrows", [0x2190, 0x2191, 0x2192, 0x2193, 0x2194, 0x2195, 0x2196, 0x2197, 0x2198, 0x2199,
                0x21D0, 0x21D1, 0x21D2, 0x21D3, 0x21D4, 0x21D5, 0x21A9, 0x21AA, 0x21BA, 0x21BB,
                0x21B5, 0x21C4, 0x21C6, 0x21E7, 0x21EA, 0x27F5, 0x27F6, 0x27F7, 0x27F8, 0x27F9,
                0x27FA, 0x2794, 0x279C, 0x27A4]),
    ("math", [0xB1, 0xD7, 0xF7, 0x2212, 0x2248, 0x2260, 0x2264, 0x2265, 0x221E, 0x221A, 0x221B,
              0x2211, 0x220F, 0x222B, 0x2202, 0x2206, 0x2207, 0x2208, 0x2209, 0x220B, 0x2282,
              0x2283, 0x2286, 0x2287, 0x222A, 0x2229, 0x2205, 0x2200, 0x2203, 0xAC, 0x2227,
              0x2228, 0x2295, 0x2297, 0x2261, 0x221D, 0x2220, 0x22A5, 0x2225, 0x2234, 0xB9,
              0xB2, 0xB3, 0xBD, 0x2153, 0xBC, 0xBE, 0x3C0, 0xB5, 0x3A9, 0x3B1, 0x3B2, 0x3B3,
              0x3B4, 0x3B8, 0x3BB, 0x3C3, 0x3C6, 0x3C9]),
    ("currency", [0x24, 0xA2, 0xA3, 0xA5, 0x20AC, 0x20B9, 0x20BD, 0x20A9, 0x20AA, 0x20AB, 0x20A6,
                  0x20B1, 0x20BA, 0x20B4, 0x20B8, 0x20BF, 0xE3F, 0x20A1, 0x20B2, 0x20B5, 0xA4]),
    ("devanagari", [0x950, 0x964, 0x965, 0x20B9, 0x970, 0x93D, 0x966, 0x967, 0x968, 0x969,
                    0x96A, 0x96B, 0x96C, 0x96D, 0x96E, 0x96F, 0x972, 0xA8FB]),
    ("box", [0x2500, 0x2502, 0x250C, 0x2510, 0x2514, 0x2518, 0x251C, 0x2524, 0x252C, 0x2534,
             0x253C, 0x2501, 0x2503, 0x250F, 0x2513, 0x2517, 0x251B, 0x2550, 0x2551, 0x2554,
             0x2557, 0x255A, 0x255D, 0x2560, 0x2563, 0x2566, 0x2569, 0x256C, 0x256D, 0x256E,
             0x256F, 0x2570, 0x2591, 0x2592, 0x2593, 0x2588, 0x2580, 0x2584, 0x258C, 0x2590]),
    ("shapes", [0x25A0, 0x25A1, 0x25AA, 0x25AB, 0x25CF, 0x25CB, 0x25C6, 0x25C7, 0x25B2, 0x25B3,
                0x25BC, 0x25BD, 0x25C0, 0x25B6, 0x2605, 0x2606, 0x2713, 0x2717, 0x2610, 0x2612,
                0x2660, 0x2663, 0x2665, 0x2666, 0x266A, 0x266B, 0x2690, 0x2691]),
]


def parse_emoji_test(path, max_version):
    out = []  # (section, cps, name)
    allfq = set()
    group = None
    with open(path, encoding="utf-8") as f:
        for line in f:
            line = line.rstrip("\n")
            if line.startswith("# group:"):
                group = GROUPS.get(line.split(":", 1)[1].strip())
                continue
            if not line or line.startswith("#"):
                continue
            data, comment = line.split("#", 1)
            cps_s, status = [x.strip() for x in data.split(";")]
            if status != "fully-qualified":
                continue
            cps = tuple(int(c, 16) for c in cps_s.split())
            # comment: " 😀 E1.0 grinning face"
            parts = comment.strip().split(" ", 2)
            ver = parts[1]
            name = parts[2]
            assert ver.startswith("E"), line
            if tuple(int(x) for x in ver[1:].split(".")) > max_version:
                continue
            allfq.add(cps)
            # Skip the Component group (bare tones, hair) and toned variants:
            # a toned emoji is its base plus the picker's tone.
            if group is None or any(c in TONES for c in cps):
                continue
            out.append((group, cps, name))
    return out, allfq


def tone_indices(cps, allfq):
    """Indices after which a modifier goes, if all five tones exist that way."""
    if any(c in TONES for c in cps):
        return None
    people = [i for i, c in enumerate(cps) if c not in (0x200D, 0xFE0F)]

    def toned(idx, tone):
        r = []
        skip = False
        for i, c in enumerate(cps):
            if skip and c == 0xFE0F:
                skip = False
                continue
            skip = False
            r.append(c)
            if i in idx:
                r.append(tone)
                skip = True
        return tuple(r)

    # Try every subset of non-joiner positions, smallest first (at most a few).
    from itertools import combinations
    for k in range(1, min(len(people), 4) + 1):
        for idx in combinations(people, k):
            if all(toned(set(idx), t) in allfq for t in TONES):
                return idx
    return None


def load_unicode_names(path):
    names = {}
    with open(path, encoding="utf-8") as f:
        for line in f:
            fields = line.split(";")
            names[int(fields[0], 16)] = fields[1]
    return names


def clean_keywords(name, kws):
    words = set(name.lower().replace(":", " ").replace(",", " ").split())
    out = []
    for k in kws:
        k = k.strip().lower()
        if not k or k == name.lower() or k in words or "|" in k or "\t" in k:
            continue
        if k not in out:
            out.append(k)
    return out


def build(emoji_test, annotations, unicode_data, max_version):
    entries, allfq = parse_emoji_test(emoji_test, max_version)
    ann = json.load(open(annotations, encoding="utf-8"))["annotations"]["annotations"]
    uname = load_unicode_names(unicode_data)

    def keywords_for(text):
        a = ann.get(text) or ann.get(text.replace("\uFE0F", ""))
        return a.get("default", []) if a else []

    lines = [
        "# Notepatra emoji and character table, generated by scripts/gen_emoji_table.py.",
        "# Data: Unicode emoji-test.txt, CLDR English annotations, UnicodeData.txt",
        "# (Unicode License v3, https://www.unicode.org/license.txt). Do not edit.",
        "# max-emoji-version %d.%d" % max_version,
    ]
    section = None
    seen = set()
    toneable = 0
    for group, cps, name in entries:
        if group != section:
            lines.append("=" + group)
            section = group
        text = "".join(chr(c) for c in cps)
        assert text not in seen, name
        seen.add(text)
        kws = clean_keywords(name, keywords_for(text))
        rec = [text, name, "|".join(kws)]
        idx = tone_indices(cps, allfq)
        if idx is not None:
            rec.append(",".join(str(i) for i in idx))
            toneable += 1
        lines.append("\t".join(rec))
    nchars = 0
    for subset, cps in CHARS:
        lines.append("=chars:" + subset)
        local = set()
        for c in cps:
            text = chr(c)
            assert text not in local, hex(c)
            local.add(text)
            a = ann.get(text)
            name = a["tts"][0] if a and a.get("tts") else uname[c].lower()
            kws = clean_keywords(name, a.get("default", []) if a else [])
            lines.append("\t".join([text, name, "|".join(kws)]))
            nchars += 1
    stats = (len(entries), toneable, nchars)
    return "\n".join(lines) + "\n", stats


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("emoji_test")
    ap.add_argument("annotations")
    ap.add_argument("unicode_data")
    ap.add_argument("--max-version", default="15.1")
    ap.add_argument("--check", action="store_true",
                    help="fail if the checked-in table differs from a fresh build")
    ap.add_argument("--out", default=os.path.join(os.path.dirname(__file__), "..",
                                                  "resources", "emoji", "emoji_table.txt"))
    a = ap.parse_args()
    maxv = tuple(int(x) for x in a.max_version.split("."))
    text, (n, toneable, nchars) = build(a.emoji_test, a.annotations, a.unicode_data, maxv)
    if a.check:
        with open(a.out, encoding="utf-8") as f:
            if f.read() != text:
                print("emoji_table.txt is stale: re-run scripts/gen_emoji_table.py", file=sys.stderr)
                return 1
        print("emoji_table.txt is current")
        return 0
    if os.path.dirname(a.out):
        os.makedirs(os.path.dirname(a.out), exist_ok=True)
    with open(a.out, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print("%d emoji (%d take a skin tone), %d characters, %d bytes"
          % (n, toneable, nchars, len(text.encode("utf-8"))))
    return 0


if __name__ == "__main__":
    sys.exit(main())
