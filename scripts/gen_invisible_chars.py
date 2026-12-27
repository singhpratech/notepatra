#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Generate src/invisible_chars_table.inc, the table behind View > Show Symbol.

Inputs: five files of the Unicode Character Database, version UCD_VERSION
below, from https://www.unicode.org/Public/<version>/ucd/ (Unicode License
v3, https://www.unicode.org/license.txt). Download them once into a folder;
they are not kept in the repository:

  UnicodeData.txt  NameAliases.txt  PropList.txt
  DerivedCoreProperties.txt  LineBreak.txt

  python3 scripts/gen_invisible_chars.py --ucd-dir DIR          # rewrite the table
  python3 scripts/gen_invisible_chars.py --ucd-dir DIR --check  # compare, change nothing

--ucd-dir defaults to $NOTEPATRA_UCD_DIR. Each input must have the SHA-256
pinned in INPUTS, so a table can only come from the files it names. --check
exits 0 when the committed table is what these files give, 1 when it is not
(or a file has another hash), and 77 (ctest's skip code) when no folder is
given or a file is missing: tests never need the network.

THE RULES. This docstring is the one place they are written; the generated
file repeats them in its header, and nothing else decides them.

Sets. A code point can be in more than one. Show Symbol draws it when any
set that holds it is switched on.

  control     General_Category Cc, except TAB, LF and CR: Show Space and Tab
              and Show End of Line draw those three.
  format      General_Category Cf.
  space       General_Category Zs, except SPACE (Show Space and Tab draws it).
  separator   General_Category Zl and Zp.
  line-break  Line_Break BK, CR, LF or NL (the mandatory breaks), except CR
              and LF, which Show End of Line already draws.
  ignorable   Default_Ignorable_Code_Point, assigned code points only
              (General_Category is not Cn). The unassigned ones (thousands,
              almost all in plane 14) are left out: no text can mean
              anything by them yet, and each entry is a representation set
              on every open editor.

  The primary set is control + format + space + separator.

Labels. The text drawn in Short name mode is the first of these that gives
one:

  1. alias     The first NameAliases.txt entry of type "abbreviation" for
               the code point (U+200B ZWSP, U+FEFF BOM, U+FE0F VS16).
  2. tag       U+E0020..U+E007E, the tag characters that mirror printable
               ASCII: "T" followed by the ASCII character (TAG LATIN SMALL
               LETTER A: "Ta", TAG SPACE: "T ").
  3. initials  From the character name, words split at spaces and hyphens:
               a word of one or two letters is kept whole, the word SPACE
               becomes SP, any other word gives its first letter (LINE
               SEPARATOR: LS, EN SPACE: ENSP, HANGUL FILLER: HF). Used only
               when the result has 2 to 6 letters and no other code point in
               the table ends up with the same text by any rule.
  4. code      The code point, U+XXXX.

Code point mode always draws U+XXXX: upper-case hex, at least four digits.
"""

import argparse
import hashlib
import os
import re
import sys

UCD_VERSION = "18.0.0"

# File name -> SHA-256 of the Unicode 18.0.0 file.
INPUTS = {
    "UnicodeData.txt": "0736451de439ae7baf1425136617da495e09ee5afbe6e394374db7009ea08950",
    "NameAliases.txt": "3d5cf5e468901b080cd99adf2230061b748083705fe633db43ac8b73ec7a13da",
    "PropList.txt": "f438f532e8737bb8a2702126cdf9c4af5e357c58c7acf9d9eb2fc7c1a1d955d6",
    "DerivedCoreProperties.txt": "09c928886a178fcafd93c29e4bd59073a058e5a100b716d425cb563ab50f68c9",
    "LineBreak.txt": "ae8cf1970c73f3f1a12d77852df96c4b2b1723ca8b388e36bb5739250c6849de",
}

OUTPUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), os.pardir, "src",
                      "invisible_chars_table.inc")

TAB, LF, CR, SPACE = 0x09, 0x0A, 0x0D, 0x20
DRAWN_BY_EOL = {CR, LF}
MANDATORY_BREAKS = {"BK", "CR", "LF", "NL"}

# Bit per set; the C++ side (src/editor_symbols.h, enum Set) uses the same values.
SETS = [  # (bit, C++ name, rule name)
    (0x01, "SetControl", "control"),
    (0x02, "SetFormat", "format"),
    (0x04, "SetSpace", "space"),
    (0x08, "SetSeparator", "separator"),
    (0x10, "SetLineBreak", "line-break"),
    (0x20, "SetIgnorable", "ignorable"),
]
BIT = {rule: bit for bit, _, rule in SETS}

RULES = ["alias", "tag", "initials", "code"]
RULE_CPP = {"alias": "RuleAlias", "tag": "RuleTag", "initials": "RuleInitials",
            "code": "RuleCodePoint"}
MIN_INITIALS, MAX_INITIALS = 2, 6

LICENSE = """\
UNICODE LICENSE V3

COPYRIGHT AND PERMISSION NOTICE

Copyright (c) 1991-2026 Unicode, Inc.

NOTICE TO USER: Carefully read the following legal agreement. BY
DOWNLOADING, INSTALLING, COPYING OR OTHERWISE USING DATA FILES, AND/OR
SOFTWARE, YOU UNEQUIVOCALLY ACCEPT, AND AGREE TO BE BOUND BY, ALL OF THE
TERMS AND CONDITIONS OF THIS AGREEMENT. IF YOU DO NOT AGREE, DO NOT
DOWNLOAD, INSTALL, COPY, DISTRIBUTE OR USE THE DATA FILES OR SOFTWARE.

Permission is hereby granted, free of charge, to any person obtaining a
copy of data files and any associated documentation (the "Data Files") or
software and any associated documentation (the "Software") to deal in the
Data Files or Software without restriction, including without limitation
the rights to use, copy, modify, merge, publish, distribute, and/or sell
copies of the Data Files or Software, and to permit persons to whom the
Data Files or Software are furnished to do so, provided that either (a)
this copyright and permission notice appear with all copies of the Data
Files or Software, or (b) this copyright and permission notice appear in
associated Documentation.

THE DATA FILES AND SOFTWARE ARE PROVIDED "AS IS", WITHOUT WARRANTY OF ANY
KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT OF
THIRD PARTY RIGHTS.

IN NO EVENT SHALL THE COPYRIGHT HOLDER OR HOLDERS INCLUDED IN THIS NOTICE
BE LIABLE FOR ANY CLAIM, OR ANY SPECIAL INDIRECT OR CONSEQUENTIAL DAMAGES,
OR ANY DAMAGES WHATSOEVER RESULTING FROM LOSS OF USE, DATA OR PROFITS,
WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR OTHER TORTIOUS ACTION,
ARISING OUT OF OR IN CONNECTION WITH THE USE OR PERFORMANCE OF THE DATA
FILES OR SOFTWARE.

Except as contained in this notice, the name of a copyright holder shall
not be used in advertising or otherwise to promote the sale, use or other
dealings in these Data Files or Software without prior written
authorization of the copyright holder."""

SKIP = 77


class InputError(Exception):
    pass


def data_lines(path):
    """Non-comment, non-blank lines of a UCD file, split at ';' and stripped."""
    with open(path, encoding="utf-8") as f:
        for line in f:
            line = line.split("#", 1)[0].strip()
            if line:
                yield [field.strip() for field in line.split(";")]


def code_range(field):
    if ".." in field:
        first, last = field.split("..")
        return range(int(first, 16), int(last, 16) + 1)
    return range(int(field, 16), int(field, 16) + 1)


def read_unicode_data(path):
    """code point -> (General_Category, name). Ranges (<..., First>) get no name."""
    gc, names = {}, {}
    first = None
    for f in data_lines(path):
        cp, name, cat = int(f[0], 16), f[1], f[2]
        if name.endswith(", First>"):
            first = cp
            continue
        if name.endswith(", Last>"):
            for c in range(first, cp + 1):
                gc[c] = cat
            first = None
            continue
        gc[cp] = cat
        names[cp] = name
    return gc, names


def read_abbreviations(path):
    out = {}
    for f in data_lines(path):
        if f[2] == "abbreviation":
            out.setdefault(int(f[0], 16), f[1])  # the first one listed wins
    return out


def read_property(path, prop):
    out = set()
    for f in data_lines(path):
        if f[1] == prop:
            out.update(code_range(f[0]))
    return out


def read_line_break(path, classes):
    out = set()
    for f in data_lines(path):
        if f[1] in classes:
            out.update(code_range(f[0]))
    return out


def initials(name):
    out = ""
    for word in re.split(r"[ -]+", name):
        if word == "SPACE":
            out += "SP"
        elif len(word) <= 2:
            out += word
        else:
            out += word[0]
    return out


def code_label(cp):
    return "U+%04X" % cp


def build(ucd):
    gc, names = read_unicode_data(os.path.join(ucd, "UnicodeData.txt"))
    aliases = read_abbreviations(os.path.join(ucd, "NameAliases.txt"))
    ignorable = read_property(os.path.join(ucd, "DerivedCoreProperties.txt"),
                              "Default_Ignorable_Code_Point")
    breaks = read_line_break(os.path.join(ucd, "LineBreak.txt"), MANDATORY_BREAKS)
    # PropList.txt: the Variation_Selector property cross-checks the ignorable
    # set below; a data release that moved them out would change the table.
    selectors = read_property(os.path.join(ucd, "PropList.txt"), "Variation_Selector")

    sets = {}

    def add(cp, rule):
        sets[cp] = sets.get(cp, 0) | BIT[rule]

    for cp, cat in gc.items():
        if cat == "Cc" and cp not in (TAB, LF, CR):
            add(cp, "control")
        elif cat == "Cf":
            add(cp, "format")
        elif cat == "Zs" and cp != SPACE:
            add(cp, "space")
        elif cat in ("Zl", "Zp"):
            add(cp, "separator")
    for cp in breaks - DRAWN_BY_EOL:
        add(cp, "line-break")
    for cp in ignorable:
        if cp in gc and gc[cp] != "Cn":
            add(cp, "ignorable")

    missing = sorted(c for c in selectors if not sets.get(c, 0) & BIT["ignorable"])
    if missing:
        raise InputError("variation selectors outside the ignorable set: "
                         + ", ".join(code_label(c) for c in missing))
    for cp in (TAB, LF, CR, SPACE):
        if cp in sets:
            raise InputError("%s must be left to the space/EOL toggles" % code_label(cp))

    # Labels, rules 1-3; then rule 3 gives way on any clash, and rule 4 fills in.
    label, rule = {}, {}
    for cp in sets:
        if cp in aliases:
            label[cp], rule[cp] = aliases[cp], "alias"
        elif 0xE0020 <= cp <= 0xE007E:
            label[cp], rule[cp] = "T" + chr(cp - 0xE0000), "tag"
        else:
            text = initials(names.get(cp, ""))
            if MIN_INITIALS <= len(text) <= MAX_INITIALS:
                label[cp], rule[cp] = text, "initials"
    users = {}
    for cp, text in label.items():
        users.setdefault(text, []).append(cp)
    for text, cps in users.items():
        if len(cps) < 2:
            continue
        if sum(1 for c in cps if rule[c] != "initials") > 1:
            raise InputError("two code points share the label %r: %s" % (
                text, ", ".join(code_label(c) for c in cps)))
        for c in cps:
            if rule[c] == "initials":
                del label[c]
                rule[c] = "code"
    for cp in sets:
        if cp not in label:
            label[cp], rule[cp] = code_label(cp), "code"

    for cp, text in label.items():
        if not all(0x20 <= ord(ch) < 0x7F for ch in text):
            raise InputError("label of %s is not printable ASCII: %r" % (code_label(cp), text))
    return [(cp, label[cp], sets[cp], rule[cp], gc[cp]) for cp in sorted(sets)]


def c_string(text):
    return '"' + text.replace("\\", "\\\\").replace('"', '\\"') + '"'


def render(rows):
    def count(pred):
        return sum(1 for r in rows if pred(r))

    out = []
    w = out.append
    w("// Generated by scripts/gen_invisible_chars.py from the Unicode Character")
    w("// Database %s. Do not edit: change the rules in the generator and run it." % UCD_VERSION)
    w("//")
    w("// Inputs (SHA-256):")
    for name, digest in INPUTS.items():
        w("//   %-26s %s" % (name, digest))
    w("//")
    w("// Sets (a code point can be in several):")
    for bit, cpp, name in SETS:
        w("//   %-12s %4d   %s" % (name, count(lambda r, b=bit: r[2] & b), cpp))
    w("//   %-12s %4d   control + format + space + separator" % (
        "primary", count(lambda r: r[2] & 0x0F)))
    w("//   %-12s %4d   distinct code points" % ("all", len(rows)))
    w("// Labels:")
    for name in RULES:
        w("//   %-12s %4d" % (name, count(lambda r, n=name: r[3] == n)))
    w("// The rules are written once, in the generator's docstring.")
    w("//")
    w("// The data is derived from Unicode, Inc. data files under this license:")
    w("//")
    for line in LICENSE.splitlines():
        w(("// " + line).rstrip())
    w("")
    w("// { code point, short name, sets, label rule, General_Category }")
    w("static const Entry kInvisibleChars[] = {")
    for cp, text, bits, rule, cat in rows:
        names = " | ".join(cpp for bit, cpp, _ in SETS if bits & bit)
        w("    { 0x%04X, %s, %s, %s, \"%s\" }," % (cp, c_string(text), names, RULE_CPP[rule], cat))
    w("};")
    return "\n".join(out) + "\n"


def check_inputs(ucd):
    if not ucd or not os.path.isdir(ucd):
        return "no UCD folder (pass --ucd-dir or set NOTEPATRA_UCD_DIR)"
    for name in INPUTS:
        if not os.path.isfile(os.path.join(ucd, name)):
            return "%s not found in %s" % (name, ucd)
    return None


def verify_hashes(ucd):
    for name, want in INPUTS.items():
        with open(os.path.join(ucd, name), "rb") as f:
            got = hashlib.sha256(f.read()).hexdigest()
        if got != want:
            raise InputError("%s is not the Unicode %s file (SHA-256 %s, pinned %s)" % (
                name, UCD_VERSION, got, want))


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--ucd-dir", default=os.environ.get("NOTEPATRA_UCD_DIR", ""))
    ap.add_argument("--check", action="store_true",
                    help="compare with the committed table instead of writing it")
    ap.add_argument("--output", default=OUTPUT)
    args = ap.parse_args(argv)

    why = check_inputs(args.ucd_dir)
    if why:
        print("gen_invisible_chars: skipped: " + why)
        return SKIP if args.check else 2
    try:
        verify_hashes(args.ucd_dir)
        text = render(build(args.ucd_dir))
    except InputError as e:
        print("gen_invisible_chars: " + str(e), file=sys.stderr)
        return 1

    if args.check:
        try:
            with open(args.output, encoding="utf-8") as f:  # CRLF checkouts compare equal
                current = f.read()
        except OSError as e:
            print("gen_invisible_chars: cannot read %s: %s" % (args.output, e), file=sys.stderr)
            return 1
        if current != text:
            a, b = current.splitlines(), text.splitlines()
            for i in range(max(len(a), len(b))):
                if i >= len(a) or i >= len(b) or a[i] != b[i]:
                    print("gen_invisible_chars: %s differs from the generator's output at "
                          "line %d:\n  committed: %s\n  generated: %s" % (
                              os.path.relpath(args.output), i + 1,
                              a[i] if i < len(a) else "<end>",
                              b[i] if i < len(b) else "<end>"), file=sys.stderr)
                    break
            return 1
        print("gen_invisible_chars: %s matches Unicode %s" % (
            os.path.relpath(args.output), UCD_VERSION))
        return 0

    with open(args.output, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print("gen_invisible_chars: wrote %s" % os.path.relpath(args.output))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
