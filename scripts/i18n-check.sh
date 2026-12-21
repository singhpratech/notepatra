#!/usr/bin/env bash
# i18n-check.sh — gate for the UI translation catalogues (translations/*.ts).
#
#   bash scripts/i18n-check.sh                      # every translations/notepatra_*.ts
#                                                   # and translations/qt/qtbase_*.ts
#   bash scripts/i18n-check.sh --require-complete   # release gate (needs Qt's lupdate)
#   bash scripts/i18n-check.sh [--require-complete] FILE.ts ...
#
# Prints total / finished / unfinished / obsolete per file and fails (exit 1)
# when a FINISHED translation (the only kind lrelease -nounfinished ships), in
# any language:
#   - is empty, or identical to a source longer than 3 characters (allowed
#     when the source has nothing to translate: brands, placeholders, symbols,
#     and in the English plural catalogue, or when a reviewer marked the
#     message with the translator comment "same-as-source")
#   - has a different set of placeholders (%1..%99, %L1, %n)
#   - has different HTML tags
#   - has a different number of & mnemonics (0 or exactly 1, CJK style
#     "文件(&F)" counts) or of literal "&&"; a mnemonic before a combining
#     mark or after a virama (inside a grapheme cluster)
#   - changes a file-dialog filter: the "(*.ext ...)" patterns and ";;"
#     separators must be identical, and no "(" ")" may be added or removed
#   - changes leading/trailing whitespace or the number of line breaks
#   - changes keyboard-shortcut text (Ctrl+S, Shift+F3, the part after a tab)
#   - drops a brand name (Notepatra, Ollama, DuckDB, MCP, Git, GitHub, SQLite,
#     PostgreSQL, MySQL), which stays in Latin script
#   - is not Unicode NFC, contains ZWJ/ZWNJ (U+200D/U+200C), or uses digits
#     other than ASCII 0-9 (Devanagari, full-width, ...) unless the source shows them
# plus, for zh/ja/ko/hi, a mnemonic letter that is not ASCII, and for Hindi
# (language "hi"): a mnemonic that is not a trailing "(&X)", or no Devanagari
# letter at all (unless the source has nothing to translate).
#
# Plurals: a %n message (tr("%n file(s)", nullptr, n)) must have every plural
# form Qt uses for the language filled in (zh_CN/ja/ko 1, ru 3, the others 2),
# each passing the checks above. translations/notepatra_en.ts holds only the
# %n messages with their English forms ("%n file" / "%n files"); it is
# installed under every UI language, so an unfinished entry there fails in
# every mode. And the code in src/ (Noter excluded) must not choose between
# two translated strings that differ only by a plural ending, as in
#     n == 1 ? tr("%1 file") : tr("%1 files")
# (a ternary, if/else, or a helper taking both): that cannot be translated
# into a language with other plural rules (Russian has three forms). Write
# one tr("%n file(s)", nullptr, n) instead. A deliberate pair that is not a
# count can carry the comment "i18n: not a plural" on the line of the first
# string or the line above. --src DIR scans DIR instead of src/.
#
# --require-complete (release-check.sh) also fails on any unfinished entry
# and on a catalogue that is out of date with the code: it runs Qt's lupdate
# over the same sources as the notepatra_lupdate CMake target into a temporary
# copy, and fails when that would add a message (a UI string not in the .ts,
# shipping untranslated) or re-activate one marked obsolete/vanished, or when
# an active entry is no longer in the code. Set LUPDATE=<path> to choose the
# binary; without one it fails (it cannot prove the catalogue is current).
# translations/qt/qtbase_*.ts (Notepatra's own translation of Qt's built-in
# texts for a language Qt has none for: Hindi) gets the same message checks
# and must be complete under --require-complete; its sources are Qt's, so the
# lupdate freshness check does not apply to it. It is not a UI language.
# Python 3 standard library only.
set -euo pipefail
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
exec python3 -I - "$ROOT" "$@" <<'PY'
import glob, os, re, shutil, subprocess, sys, tempfile, unicodedata
import xml.etree.ElementTree as ET

root = sys.argv[1]
args = sys.argv[2:]
require_complete = "--require-complete" in args
src_override = None
if "--src" in args:
    i = args.index("--src")
    if i + 1 >= len(args):
        sys.exit("i18n-check: --src needs a directory")
    src_override = os.path.abspath(args[i + 1])
    args = args[:i] + args[i + 2:]
explicit_files = [a for a in args if a != "--require-complete"]
files = list(explicit_files)
unknown = [a for a in files if a.startswith("-")]
if unknown:
    sys.exit(f"i18n-check: unknown option {unknown[0]}")
if not files:
    files = sorted(glob.glob(os.path.join(root, "translations", "notepatra_*.ts")))
    if not files:
        sys.exit("i18n-check: FAIL no translations/notepatra_*.ts found")
    files += sorted(glob.glob(os.path.join(root, "translations", "qt", "qtbase_*.ts")))

BRANDS = ["Notepatra", "Ollama", "DuckDB", "MCP", "GitHub", "Git", "SQLite",
          "PostgreSQL", "MySQL"]
PLACEHOLDER = re.compile(r"%(?:L?[1-9][0-9]?|n)")
ENTITY = re.compile(r"&(?:[A-Za-z][A-Za-z0-9]*|#[0-9]+|#x[0-9A-Fa-f]+);")
TAG = re.compile(r"</?([A-Za-z][A-Za-z0-9]*)\b[^<>]*?/?>")
FILTER_PATTERN = re.compile(r"\([^()]*\*[^()]*\)")
SHORTCUT = re.compile(r"(?<![A-Za-z])(?:Ctrl|Shift|Alt|Meta|Cmd|Command|Option)(?:\+(?:F[0-9]{1,2}|[A-Za-z]+|[0-9]|[^\sA-Za-z0-9]))+")
HINDI_MNEMONIC = re.compile(r"\(&[A-Za-z]\)(?:\.\.\.|…|:)?\s*$")
VIRAMA = "\u094d"
ASCII_MNEMONIC_LANGS = ("zh", "ja", "ko", "hi")

def blank_entities(text):
    return ENTITY.sub(lambda m: "\0" * len(m.group(0)), text)

def mnemonics(text):
    """Indexes of & mnemonics: '&' + a non-space char; '&&' is a literal &."""
    t = blank_entities(text)
    out, i = [], 0
    while i < len(t):
        if t[i] == "&":
            if i + 1 < len(t) and t[i + 1] == "&":
                i += 2
                continue
            if i + 1 < len(t) and not t[i + 1].isspace() and t[i + 1] != "\0":
                out.append(i)
        i += 1
    return out

def literal_amps(text):
    return blank_entities(text).count("&&")

def brand_present(text, brand):
    return re.search(r"(?<![A-Za-z])" + re.escape(brand) + r"(?![A-Za-z])", text) is not None

def nothing_to_translate(src):
    t = TAG.sub(" ", src)
    t = PLACEHOLDER.sub(" ", t)
    for b in sorted(BRANDS, key=len, reverse=True):
        t = re.sub(r"(?<![A-Za-z])" + re.escape(b) + r"(?![A-Za-z])", " ", t)
    return not any(ch.isalpha() for ch in t)

def tags(text):
    return sorted(("/" if m.group(0).startswith("</") else "") + m.group(1).lower()
                  for m in TAG.finditer(text))

def edges(text):
    lead = text[: len(text) - len(text.lstrip())]
    trail = text[len(text.rstrip()):]
    return lead, trail

def shortcuts(text):
    found = SHORTCUT.findall(text)
    if "\t" in text:
        found.append("TAB:" + text.split("\t", 1)[1])
    return sorted(found)

def is_filter(src):
    return "(*" in src or ";;" in src

def check(src, tr, lang):
    base = lang.split("_")[0]
    hindi = base == "hi"
    errs = []
    if tr == "":
        return ["empty translation"]
    if tr == src and len(src) > 3 and not nothing_to_translate(src) and base != "en":
        errs.append("identical to the source")
    if set(PLACEHOLDER.findall(src)) != set(PLACEHOLDER.findall(tr)):
        errs.append("placeholders %s vs %s" % (sorted(set(PLACEHOLDER.findall(src))),
                                               sorted(set(PLACEHOLDER.findall(tr)))))
    if re.search(r"%L?[0-9]%L?n", tr):
        errs.append("a %N placeholder right before %n: once %n is filled in it reads as a two-digit placeholder (%11)")
    if tags(src) != tags(tr):
        errs.append("HTML tags %s vs %s" % (tags(src), tags(tr)))
    ms, mt = mnemonics(src), mnemonics(tr)
    if (1 if ms else 0) != len(mt):
        errs.append("& mnemonics: source %d, translation %d (need %d)" % (len(ms), len(mt), 1 if ms else 0))
    if literal_amps(src) != literal_amps(tr):
        errs.append("literal '&&' count %d vs %d" % (literal_amps(src), literal_amps(tr)))
    for pos in mt:
        nxt = tr[pos + 1] if pos + 1 < len(tr) else ""
        prv = tr[pos - 1] if pos > 0 else ""
        if (nxt and unicodedata.category(nxt) in ("Mn", "Mc", "Me")) or prv == VIRAMA:
            errs.append("& mnemonic inside a grapheme cluster")
        elif base in ASCII_MNEMONIC_LANGS and not (nxt.isascii() and nxt.isalnum()):
            errs.append("& mnemonic letter %r is not an ASCII letter or digit" % nxt)
    if is_filter(src):
        if FILTER_PATTERN.findall(src) != FILTER_PATTERN.findall(tr):
            errs.append("file-filter patterns %s vs %s" % (FILTER_PATTERN.findall(src), FILTER_PATTERN.findall(tr)))
        if src.count(";;") != tr.count(";;"):
            errs.append("file-filter ';;' separators %d vs %d" % (src.count(";;"), tr.count(";;")))
        if (src.count("("), src.count(")")) != (tr.count("("), tr.count(")")):
            errs.append("file-filter parentheses added or removed")
    if edges(src) != edges(tr):
        errs.append("leading/trailing whitespace %r vs %r" % (edges(src), edges(tr)))
    if src.count("\n") != tr.count("\n"):
        errs.append("line breaks %d vs %d" % (src.count("\n"), tr.count("\n")))
    if shortcuts(src) != shortcuts(tr):
        errs.append("shortcut text %s vs %s" % (shortcuts(src), shortcuts(tr)))
    for b in BRANDS:
        if brand_present(src, b) and not brand_present(tr, b):
            errs.append(f"brand '{b}' missing")
    if not unicodedata.is_normalized("NFC", tr):
        errs.append("not in Unicode NFC")
    if "\u200d" in tr or "\u200c" in tr:
        errs.append("contains ZWJ/ZWNJ (U+200D/U+200C)")
    # A sample the source itself shows ("Devanagari (१२३)") may be kept.
    bad_digits = sorted({c for c in tr if unicodedata.category(c) == "Nd" and not c.isascii()
                         and c not in src})
    if bad_digits:
        errs.append("non-ASCII digits %s (keep 0-9)" % "".join(bad_digits))
    if hindi:
        if mt and not HINDI_MNEMONIC.search(tr):
            errs.append("Hindi: mnemonic must be a trailing (&X) with an ASCII letter")
        if not nothing_to_translate(src) and not any(
                "\u0900" <= c <= "\u097f" and unicodedata.category(c) == "Lo" for c in tr):
            errs.append("Hindi: no Devanagari letter")
    return errs

# Plural forms Qt 5.15 uses per language (what lupdate writes as empty
# <numerusform> slots); a language not listed is not count-checked.
NUMERUS_FORMS = {"zh": 1, "ja": 1, "ko": 1, "ru": 3, "en": 2, "hi": 2, "fr": 2,
                 "es": 2, "de": 2, "pt": 2}

WORD = re.compile(r"[A-Za-z]+|[^A-Za-z]+")
TR_CALL = re.compile(r'(?:\btr|\btranslate|QT_TR_NOOP|QT_TRANSLATE_NOOP|QT_TR_N_NOOP|QT_TRANSLATE_N_NOOP)'
                     r'\s*\(\s*(?:"[^"]*"\s*,\s*)?((?:"(?:[^"\\]|\\.)*"\s*)+)')
NOT_A_PLURAL = "i18n: not a plural"

def plural_of(a, b):
    return b in (a + "s", a + "es") or (a.endswith("y") and b == a[:-1] + "ies")

def plural_pair(x, y):
    """True when y is x with some words in the other grammatical number."""
    x = re.sub(r'"\s*"', "", x)
    y = re.sub(r'"\s*"', "", y)
    if x == y:
        return False
    tx, ty = WORD.findall(x), WORD.findall(y)
    if len(tx) != len(ty):
        return False
    return all(plural_of(a, b) or plural_of(b, a) for a, b in zip(tx, ty) if a != b)

def plural_pairs_in_code(src_dir):
    """file:line findings for two nearby translated strings forming a plural pair."""
    out = []
    paths = []
    for pat in ("**/*.cpp", "**/*.h"):
        paths += glob.glob(os.path.join(src_dir, pat), recursive=True)
    for path in sorted(set(paths)):
        if re.search(r"[/\\]notes[^/\\]*$", path):
            continue
        with open(path, encoding="utf-8", errors="replace") as f:
            text = f.read()
        lines = text.split("\n")
        calls = list(TR_CALL.finditer(text))
        for i, a in enumerate(calls):
            ln = text.count("\n", 0, a.start())
            if any(NOT_A_PLURAL in lines[k] for k in (ln - 1, ln) if 0 <= k < len(lines)):
                continue
            for b in calls[i + 1:i + 4]:
                if b.start() - a.end() > 400:
                    break
                if plural_pair(a.group(1), b.group(1)):
                    rel = os.path.relpath(path, os.path.dirname(src_dir))
                    out.append("%s:%d: %s / %s: count-conditional plural pair; use one "
                               "tr(\"... %%n ...\", nullptr, n) message"
                               % (rel, ln + 1, " ".join(a.group(1).split())[:50],
                                  " ".join(b.group(1).split())[:50]))
                    break
    return out

def numerus_problems(msg, tr_el, lang):
    """Plural-form count and emptiness for a finished %n message."""
    forms = tr_el.findall("numerusform")
    if not forms:
        return ["plural (%n) message translated without <numerusform> entries"]
    errs = []
    want = NUMERUS_FORMS.get(lang.split("_")[0])
    if want is not None and len(forms) != want:
        errs.append("%d plural forms, the language needs %d" % (len(forms), want))
    empty = [i for i, f in enumerate(forms) if not (f.text or "").strip()]
    if empty:
        errs.append("plural form%s %s empty" % ("" if len(empty) == 1 else "s",
                                               ", ".join(str(i) for i in empty)))
    return errs

def key(ctx, msg):
    return (ctx, msg.findtext("source") or "", msg.findtext("comment") or "")

def active_keys(ts):
    out = set()
    for ctx in ts.findall("context"):
        cname = ctx.findtext("name") or ""
        for msg in ctx.findall("message"):
            tr_el = msg.find("translation")
            if tr_el is not None and tr_el.get("type") in ("obsolete", "vanished"):
                continue
            out.add(key(cname, msg))
    return out

def find_lupdate():
    cand = [os.environ.get("LUPDATE", "")]
    try:
        bins = subprocess.run(["qmake", "-query", "QT_INSTALL_BINS"], capture_output=True,
                              text=True, timeout=30).stdout.strip()
        cand.append(os.path.join(bins, "lupdate"))
    except (OSError, subprocess.SubprocessError):
        pass
    cand += ["/usr/lib/qt5/bin/lupdate", shutil.which("lupdate") or ""]
    for c in cand:
        if c and os.path.isfile(c) and os.access(c, os.X_OK):
            try:
                v = subprocess.run([c, "-version"], capture_output=True, text=True, timeout=30,
                                   env=dict(os.environ, QT_SELECT="qt5"))
            except (OSError, subprocess.SubprocessError):
                continue
            if v.returncode == 0 and "lupdate" in (v.stdout + v.stderr):
                return c
    return None

def lupdate_sources():
    pats = ["src/*.cpp", "src/*.h", "src/charts/*.cpp", "src/charts/*.h",
            "src/diagram/*.cpp", "src/diagram/*.h"]
    out = []
    for p in pats:
        out += glob.glob(os.path.join(root, p))
    return sorted(f for f in out if not re.search(r"[/\\]src[/\\]notes[^/\\]*$", f))

def freshness(path, lupdate, tmp, plural_only=False):
    """Problems if lupdate over the sources would change the active message set."""
    copy = os.path.join(tmp, os.path.basename(path))
    shutil.copyfile(path, copy)
    lst = os.path.join(tmp, "sources.lst")
    with open(lst, "w", encoding="utf-8") as f:
        f.write("\n".join(lupdate_sources()) + "\n")
    r = subprocess.run([lupdate, "-silent"] + (["-pluralonly"] if plural_only else []) +
                       ["-locations", "relative", "-source-language", "en",
                        "@" + lst, "-ts", copy], capture_output=True, text=True, cwd=root,
                       env=dict(os.environ, QT_SELECT="qt5"), timeout=600)
    if r.returncode != 0:
        return [f"lupdate failed: {r.stderr.strip()[:300]}"]
    before = active_keys(ET.parse(path).getroot())
    after = active_keys(ET.parse(copy).getroot())
    probs = []
    for c, s, m in sorted(after - before)[:20]:
        probs.append(f"{c}: {s[:60]!r}: in the code but not active in the .ts (run the notepatra_lupdate target)")
    for c, s, m in sorted(before - after)[:20]:
        probs.append(f"{c}: {s[:60]!r}: active in the .ts but no longer in the code (run the notepatra_lupdate target)")
    extra = len(after - before) + len(before - after) - len(probs)
    if extra > 0:
        probs.append(f"... and {extra} more stale entries")
    return probs

lupdate = find_lupdate() if require_complete else None
tmpdir = tempfile.mkdtemp(prefix="i18n-check-") if require_complete else None
failed = False
print("%-24s %7s %9s %11s %9s" % ("file", "total", "finished", "unfinished", "obsolete"))
try:
    for path in files:
        name = os.path.basename(path)
        try:
            ts = ET.parse(path).getroot()
        except (ET.ParseError, OSError) as e:
            print(f"i18n-check: FAIL {name}: cannot read: {e}")
            failed = True
            continue
        qt_catalogue = name.startswith("qtbase_")
        lang = ts.get("language", "") or re.sub(r"^(?:notepatra|qtbase)_|\.ts$", "", name)
        total = finished = unfinished = obsolete = 0
        problems = []
        english = lang.split("_")[0] == "en"
        for ctx in ts.findall("context"):
            cname = ctx.findtext("name") or ""
            for msg in ctx.findall("message"):
                total += 1
                tr_el = msg.find("translation")
                kind = tr_el.get("type") if tr_el is not None else "unfinished"
                if kind in ("obsolete", "vanished"):
                    obsolete += 1
                    continue
                if kind == "unfinished":
                    unfinished += 1
                    continue
                finished += 1
                src = msg.findtext("source") or ""
                if msg.get("numerus") == "yes":
                    for e in numerus_problems(msg, tr_el, lang):
                        problems.append(f"{cname}: {src[:60]!r}: {e}")
                elif english:
                    problems.append(f"{cname}: {src[:60]!r}: notepatra_en.ts holds only %n (plural) messages")
                forms = tr_el.findall("numerusform") if msg.get("numerus") == "yes" else []
                texts = [f.text or "" for f in forms] if forms else [tr_el.text or ""]
                # A reviewed word that is the same in this language (fr "Terminal",
                # pt "Zoom") carries the translator comment "same-as-source".
                same_ok = "same-as-source" in (msg.findtext("translatorcomment") or "")
                for t in texts:
                    for e in check(src, t, lang):
                        if same_ok and e in ("identical to the source", "Hindi: no Devanagari letter"):
                            continue
                        problems.append(f"{cname}: {src[:60]!r}: {e}")
        print("%-24s %7d %9d %11d %9d" % (name, total, finished, unfinished, obsolete))
        for p in problems:
            print(f"    FAIL {p}")
        if problems:
            failed = True
        if english and unfinished and not require_complete:
            print(f"    FAIL {unfinished} unfinished English plural entr{'y' if unfinished == 1 else 'ies'} "
                  "(the UI would show \"(s)\"; fill both forms)")
            failed = True
        if require_complete:
            if unfinished:
                print(f"    FAIL {unfinished} unfinished entr{'y' if unfinished == 1 else 'ies'} (--require-complete)")
                failed = True
            if qt_catalogue:
                pass  # Qt's source texts: lupdate over src/ does not produce them
            elif lupdate is None:
                print("    FAIL cannot check the catalogue is current: Qt 5 lupdate not found "
                      "(Debian/Ubuntu: qttools5-dev-tools; or set LUPDATE=<path>)")
                failed = True
            else:
                stale = freshness(path, lupdate, tmpdir, plural_only=english)
                for p in stale:
                    print(f"    FAIL {p}")
                failed = failed or bool(stale)
finally:
    if tmpdir:
        shutil.rmtree(tmpdir, ignore_errors=True)

if src_override or not explicit_files:
    scan_dir = src_override or os.path.join(root, "src")
    pairs = plural_pairs_in_code(scan_dir)
    print("plural pairs in %s: %d" % (os.path.relpath(scan_dir, root) if not src_override else scan_dir, len(pairs)))
    for p in pairs:
        print(f"    FAIL {p}")
    failed = failed or bool(pairs)

if failed:
    print("i18n-check: FAIL")
    sys.exit(1)
print("i18n-check: OK (%d catalogue%s)" % (len(files), "" if len(files) == 1 else "s"))
PY
