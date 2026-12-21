#!/usr/bin/env python3
# i18n-pseudo.py — build a pseudo-locale catalogue from a Notepatra .ts file.
#
#   python3 scripts/i18n-pseudo.py IN.ts OUT.ts [--language en_XA]
#
# Every active message of IN.ts (its source text; the translations are
# ignored) gets a finished "translation" that is the source with ASCII
# letters accented, about 40% longer, wrapped in ⟦ ⟧:
#     "&Save %1 to disk"  ->  "⟦&Sàvé %1 ţô ðîšķ ········⟧"
# Kept byte for byte: placeholders (%1, %L1, %n), & mnemonics and "&&",
# HTML tags and entities, file-dialog patterns "(*.py *.pyw)" and ";;",
# URLs, shortcut text (Ctrl+S, the part after a tab), brand names, line
# breaks and leading/trailing whitespace. So the pseudo catalogue passes
# scripts/i18n-check.sh, and any ⟦ or ⟧ seen where English is required (MCP
# replies, tool results, text sent to a model, files) is a leak; and the
# extra length shows labels that do not fit (German/French run ~30% longer).
# Compile with lrelease (the notepatra_pseudo CMake target does both steps).
# Python 3 standard library only.
import re
import sys
import xml.etree.ElementTree as ET
from xml.sax.saxutils import escape

OPEN, CLOSE, PAD = "\u27e6", "\u27e7", "\u00b7"
ACCENT = dict(zip(
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ",
    "àƀçðéƒĝĥîĵķļɱñôþǫŕšţûṽŵẋýžÀƁÇÐÉƑĜĤÎĴĶĻṀÑÔÞǪŔŠŢÛṼŴẊÝŽ"))
BRANDS = ["Notepatra", "notepatra-mcp", "Ollama", "DuckDB", "MCP", "GitHub", "Git", "SQLite",
          "PostgreSQL", "MySQL"]
PROTECT = re.compile("|".join([
    r"\t.*$",                                        # shortcut column of a menu item
    r"<[^<>]*>",                                     # HTML tag
    r"&(?:[A-Za-z][A-Za-z0-9]*|#[0-9]+|#x[0-9A-Fa-f]+);",  # entity
    r"&&",                                           # literal ampersand
    r"&\S",                                          # mnemonic + its letter
    r"%(?:L?[1-9][0-9]?|n)",                         # placeholder
    r"\([^()]*\*[^()]*\)",                           # file-dialog pattern group
    r";;",                                           # file-dialog separator
    r"https?://\S+",                                 # URL
    r"(?<![A-Za-z])(?:Ctrl|Shift|Alt|Meta|Cmd|Command|Option)(?:\+(?:F[0-9]{1,2}|[A-Za-z]+|[0-9]|[^\sA-Za-z0-9]))+",
    r"(?<![A-Za-z])(?:" + "|".join(sorted(BRANDS, key=len, reverse=True)) + r")(?![A-Za-z])",
    r"\n",
]), re.S | re.M)


def pseudo(text):
    if not text:
        return text
    core = text.strip()
    if not core:
        return text
    lead = text[: len(text) - len(text.lstrip())]
    trail = text[len(text.rstrip()):]
    out, pos, letters = [], 0, 0
    for m in PROTECT.finditer(core):
        chunk = core[pos:m.start()]
        letters += sum(c.isalpha() for c in chunk)
        out.append("".join(ACCENT.get(c, c) for c in chunk))
        out.append(m.group(0))
        pos = m.end()
    chunk = core[pos:]
    letters += sum(c.isalpha() for c in chunk)
    out.append("".join(ACCENT.get(c, c) for c in chunk))
    body = "".join(out)
    pad = PAD * max(1, round(letters * 0.4))
    # A trailing protected tab column (shortcut) stays last.
    if "\t" in body:
        head, tab = body.split("\t", 1)
        return lead + OPEN + head + " " + pad + CLOSE + "\t" + tab + trail
    return lead + OPEN + body + " " + pad + CLOSE + trail


def main():
    if len(sys.argv) < 3:
        sys.exit("usage: i18n-pseudo.py IN.ts OUT.ts [--language CODE]")
    src, dst = sys.argv[1], sys.argv[2]
    lang = "en_XA"
    if "--language" in sys.argv:
        lang = sys.argv[sys.argv.index("--language") + 1]
    ts = ET.parse(src).getroot()
    lines = ['<?xml version="1.0" encoding="utf-8"?>', "<!DOCTYPE TS>",
             f'<TS version="2.1" language="{lang}" sourcelanguage="en">']
    count = 0
    for ctx in ts.findall("context"):
        name = ctx.findtext("name") or ""
        msgs = []
        for msg in ctx.findall("message"):
            tr_el = msg.find("translation")
            if tr_el is not None and tr_el.get("type") in ("obsolete", "vanished"):
                continue
            source = msg.findtext("source") or ""
            comment = msg.findtext("comment")
            numerus = msg.get("numerus") == "yes"
            m = ["    <message%s>" % (' numerus="yes"' if numerus else ""),
                 f"        <source>{escape(source)}</source>"]
            if comment is not None:
                m.append(f"        <comment>{escape(comment)}</comment>")
            if numerus:
                forms = "".join(f"<numerusform>{escape(pseudo(source))}</numerusform>" for _ in range(2))
                m.append(f"        <translation>{forms}</translation>")
            else:
                m.append(f"        <translation>{escape(pseudo(source))}</translation>")
            m.append("    </message>")
            msgs += m
            count += 1
        if msgs:
            lines += ["<context>", f"    <name>{escape(name)}</name>"] + msgs + ["</context>"]
    lines += ["</TS>", ""]
    with open(dst, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    print(f"i18n-pseudo: {count} messages -> {dst} ({lang})")


if __name__ == "__main__":
    main()
