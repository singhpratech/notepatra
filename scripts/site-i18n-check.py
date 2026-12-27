#!/usr/bin/env python3
"""site-i18n-check.py: the translated home and Languages pages against the English ones.

Usage: python3 scripts/site-i18n-check.py [DOCS_DIR]   (default: docs)

The languages come from translations/notepatra_*.ts (English is the source);
each one has docs/<dir>/index.html and docs/<dir>/languages.html. Every check
compares a translated page with its English page, so a count, version, size or
structure that drifts in English (which the other gates hold to the source)
is caught in every translation too:

  - same markup: the multiset of tags with their attributes (text-bearing
    attributes and the language-prefix of internal links aside), except that
    a translation drops the comparison table (no rival product names) and the
    English-only language hint script, and adds an English chip;
  - same versions (0.1.N), download sizes (N MB / N.N GB), stat-strip numbers,
    Devanagari digit runs (demos only: prose uses 0-9), TODO-REVIEW markers,
    and the canonical counts (file types, lexers, MCP tools, UI languages);
  - the pinned hero-badge tagline, byte for byte;
  - inline scripts byte-identical, page strings and JSON-LD valid JSON;
  - <html lang>, self canonical, the full hreflang set + x-default, og:locale;
  - the same hreflang set and language bar on the English pages;
  - no AI-assistant attribution and no rival product names, on every page:
    the translations, the English pages (docs/*.html) and docs/llms.txt.
Prints "BAD ..." lines; exit 1 if any.
"""
import json
import os
import re
import sys
from collections import Counter
from html.parser import HTMLParser

DOCS = sys.argv[1] if len(sys.argv) > 1 else "docs"
ROOT = os.path.dirname(os.path.abspath(DOCS)) if os.path.isabs(DOCS) else "."
SITE = "https://notepatra.org"

# translations/notepatra_<code>.ts -> (site dir, html lang, og locale, switcher code)
SITE_LANG = {
    "hi": ("hi", "hi", "hi_IN", "भा"), "ja": ("ja", "ja", "ja_JP", "日本"),
    "ko": ("ko", "ko", "ko_KR", "한국"), "fr": ("fr", "fr", "fr_FR", "FR"),
    "es": ("es", "es", "es_ES", "ES"), "de": ("de", "de", "de_DE", "DE"),
    "pt_BR": ("pt", "pt-BR", "pt_BR", "PT"), "zh_CN": ("zh", "zh-CN", "zh_CN", "中文"),
    "ru": ("ru", "ru", "ru_RU", "РУ"),
}
SWITCHER_ORDER = ["EN", "भा", "日本", "한국", "FR", "ES", "DE", "PT", "中文", "РУ"]
TEXT_ATTRS = {"alt", "title", "aria-label", "content", "placeholder"}
IGNORE_ATTRS = {"aria-current"}
LOOSE_TAGS = {"strong", "em", "b", "i", "br", "span", "sup", "wbr"}
# No AI-assistant attribution and no rival product names, in any language.
# Naming an MCP client (Claude Desktop, Codex) or a model is fine; crediting a
# tool for writing Notepatra is not. A font that carries a vendor's name
# (JetBrains Mono) is a feature name, not a comparison.
FORBIDDEN = ["Built with Claude", "built with Claude", "constructed with Claude", "with Claude.",
             "Claude's help", "Generated with", "Co-Authored-By",
             "Notepad++", "VS Code", "Visual Studio Code", "Sublime", "Vim ", "vim,", "<code>vim</code>",
             "Emacs", "emacs", "Neovim", "Kate ", "Cursor-style", "Cursor / ", "Cursor 3", "Windsurf",
             "Copilot", "Continue.dev", "ComparePlus", "comparePlus", "JetBrains HTTP", "-class editor",
             "-class code editor", "alternative to"]


def check_forbidden(path, raw):
    text = re.sub(r"<!--.*?-->", "", raw, flags=re.S)
    for f in FORBIDDEN:
        if f in text:
            BAD("%s: forbidden text %r (no rival product names, no AI attribution)" % (path, f))

bad = []


def BAD(msg):
    bad.append(msg)


def ts_langs():
    tdir = os.path.join(os.path.dirname(DOCS.rstrip("/")) or ".", "translations")
    codes = sorted(f[len("notepatra_"):-3] for f in os.listdir(tdir)
                   if f.startswith("notepatra_") and f.endswith(".ts") and f != "notepatra_en.ts")
    for c in codes:
        if c not in SITE_LANG:
            BAD("translations/notepatra_%s.ts has no site language mapping in site-i18n-check.py" % c)
    return [c for c in codes if c in SITE_LANG]


class Doc(HTMLParser):
    def __init__(self, text, lang_dir):
        super().__init__(convert_charrefs=True)
        self.lang_dir = lang_dir
        self.tags = Counter()
        self.stack = []
        self.skip = 0          # inside section#compare
        self.in_body = False
        self.scripts = []      # (attrs, body)
        self._script = None
        self.text = []
        self.html_lang = None
        self.links = []
        self.metas = []
        self.langbar = []
        self._in_langbar = 0
        self.feed(text)

    def norm_href(self, v):
        if self.lang_dir and v.startswith("/%s/" % self.lang_dir):
            return "/" + v[len(self.lang_dir) + 2:]
        return v

    def handle_starttag(self, tag, attrs):
        a = dict(attrs)
        if tag == "html":
            self.html_lang = a.get("lang")
        if tag == "body":
            self.in_body = True
        if tag == "link":
            self.links.append(a)
        if tag == "meta":
            self.metas.append(a)
        if tag == "section" and a.get("id") == "compare":
            self.skip += 1
        elif self.skip and tag == "section":
            self.skip += 1
        if tag == "script":
            self._script = (a, [])
        if self._in_langbar and tag == "a":
            self.langbar.append([a.get("href"), a.get("hreflang"), "aria-current" in a, ""])
        if tag == "div" and "lang-bar" in (a.get("class") or "").split():
            self._in_langbar = 1
        elif self._in_langbar and tag == "div":
            self._in_langbar += 1
        if self.in_body and not self.skip and tag not in LOOSE_TAGS:
            fixed = "hreflang" in a  # language links point at one language on purpose
            key = [(k, self.norm_href(v) if k in ("href", "src") and v and not fixed else v)
                   for k, v in sorted(attrs) if k not in TEXT_ATTRS and k not in IGNORE_ATTRS]
            if tag == "script" and a.get("src") == "/lang-hint.js":
                return
            if tag == "a" and a.get("hreflang") == "en" and a.get("lang") == "en" and a.get("href") == "/":
                return  # the English chip a translation adds
            self.tags[(tag, tuple(key))] += 1

    def handle_endtag(self, tag):
        if tag == "section" and self.skip:
            self.skip -= 1
        if tag == "script" and self._script is not None:
            self.scripts.append((self._script[0], "".join(self._script[1])))
            self._script = None
        if tag == "div" and self._in_langbar:
            self._in_langbar -= 1

    def handle_data(self, data):
        if self._script is not None:
            self._script[1].append(data)
            return
        if self._in_langbar and self.langbar and not self.langbar[-1][3]:
            self.langbar[-1][3] = data.strip()
        if not self.skip:
            self.text.append(data)


def facts(path, doc, raw):
    body = "\n".join(doc.text)
    ld = "\n".join(s for a, s in doc.scripts if a.get("type") == "application/ld+json")
    meta = " ".join(m.get("content", "") for m in doc.metas)
    alltext = body + "\n" + ld + "\n" + meta
    nocomment = re.sub(r"<!--.*?-->", "", raw, flags=re.S)
    return {
        "versions": set(re.findall(r"(?<![\d.])0\.1\.\d+(?![\d.])", alltext)),
        "sizes": set(re.sub(r"\s+", " ", x) for x in re.findall(r"(?<![\d.])\d+(?:\.\d+)?\s?(?:MB|GB)(?![A-Za-z])", alltext)),
        "stats": re.findall(r'class="stat-number">([^<]*<span>[^<]*</span>[^<]*)<', raw),
        "deva_digits": Counter(re.findall(r"[०-९]+", body)),
        "todo": len(re.findall(r"TODO-REVIEW", raw)),
        "badge": re.findall(r'class="hero-badge">([^<]*)<', raw),
        "full_msi": "notepatra-full-&lt;version&gt;.msi" in nocomment,
    }


def check_head(path, doc, d, kind, hl, loc):
    page = "/" + (d + "/" if d else "") + ("" if kind == "home" else "languages.html")
    if doc.html_lang != hl:
        BAD("%s: <html lang=%r>, want %r" % (path, doc.html_lang, hl))
    canon = [l.get("href") for l in doc.links if l.get("rel") == "canonical"]
    if canon != [SITE + page]:
        BAD("%s: canonical %s, want %s" % (path, canon, SITE + page))
    alts = {l.get("hreflang"): l.get("href") for l in doc.links if l.get("rel") == "alternate" and l.get("hreflang")}
    want = {"en": SITE + "/" + ("" if kind == "home" else "languages.html"),
            "x-default": SITE + "/" + ("" if kind == "home" else "languages.html")}
    for c, (dd, h, _, _) in SITE_LANG.items():
        want[h] = SITE + "/%s/" % dd + ("" if kind == "home" else "languages.html")
    if alts != want:
        BAD("%s: hreflang set differs: missing %s, extra %s" % (
            path, sorted(set(want.items()) - set(alts.items())), sorted(set(alts.items()) - set(want.items()))))
    ogl = [m.get("content") for m in doc.metas if m.get("property") == "og:locale"]
    if ogl != [loc]:
        BAD("%s: og:locale %s, want %s" % (path, ogl, loc))
    ogu = [m.get("content") for m in doc.metas if m.get("property") == "og:url"]
    if ogu != [SITE + page]:
        BAD("%s: og:url %s, want %s" % (path, ogu, SITE + page))
    codes = [x[3][:2] for x in doc.langbar]
    if codes != SWITCHER_ORDER:
        BAD("%s: language bar codes %s, want %s" % (path, codes, SWITCHER_ORDER))
    cur = [x[3][:2] for x in doc.langbar if x[2]]
    me = "EN" if not d else [v[3] for v in SITE_LANG.values() if v[0] == d][0]
    if cur != [me]:
        BAD("%s: language bar marks %s as current, want %s" % (path, cur, me))
    for href, hreflang, _, code in doc.langbar:
        if not os.path.isfile(os.path.join(DOCS, (href or "/").lstrip("/") + ("index.html" if (href or "/").endswith("/") else ""))):
            BAD("%s: language bar link %s (%s) has no page" % (path, href, code))


def check_pair(en_path, tr_path, d, kind, hl, loc, counts):
    try:
        en_raw = open(en_path, encoding="utf-8").read()
        tr_raw = open(tr_path, encoding="utf-8").read()
    except OSError as e:
        BAD("missing page: %s" % e.filename)
        return
    en, tr = Doc(en_raw, ""), Doc(tr_raw, d)
    check_head(tr_path, tr, d, kind, hl, loc)
    # markup
    if en.tags != tr.tags:
        miss = en.tags - tr.tags
        extra = tr.tags - en.tags
        BAD("%s: markup differs from %s (missing %s; extra %s)" % (
            tr_path, en_path, [f"{t}{dict(a)}" for t in miss for (t, a) in [t]][:4],
            [f"{t}{dict(a)}" for t in extra for (t, a) in [t]][:4]))
    # facts
    fe, ft = facts(en_path, en, en_raw), facts(tr_path, tr, tr_raw)
    for k in ("versions", "sizes", "stats", "deva_digits", "todo", "badge", "full_msi"):
        if fe[k] != ft[k]:
            BAD("%s: %s differ from English: %s vs %s" % (tr_path, k, sorted(ft[k]) if isinstance(ft[k], (set, Counter)) else ft[k],
                                                           sorted(fe[k]) if isinstance(fe[k], (set, Counter)) else fe[k]))
    body_tr = "\n".join(tr.text)
    # Every number a translation shows must be one the English page shows: a
    # stale count left behind after English moved on (or a typo) fails here.
    # Versions are compared above; thousands separators differ by language
    # (2,048 / 2.048 / 2 048 / 2 048), so they are dropped before comparing.
    def nums(t):
        t = re.sub(r"v?0\.1\.\d+", " ", t)
        t = re.sub(r"(?<=\d)[,.\u00a0\u202f\u2009'](?=\d{3}(?!\d))", "", t)
        return set(re.findall(r"(?<![\w.])\d+(?:\.\d+)?(?!\w|\.\d)", t))
    stray = nums(body_tr) - nums("\n".join(en.text))
    if stray:
        BAD("%s: numbers not on the English page: %s" % (tr_path, sorted(stray)[:12]))
    for label, n in counts:
        if re.search(r"(?<![\d.])%d(?![\d.])" % n, "\n".join(en.text)) and not re.search(r"(?<![\d.])%d(?![\d.])" % n, body_tr):
            BAD("%s: the %s count %d is missing" % (tr_path, label, n))
    # scripts
    en_js = [s for a, s in en.scripts if not a.get("type") and not a.get("src")]
    tr_js = [s for a, s in tr.scripts if not a.get("type") and not a.get("src")]
    if en_js != tr_js:
        BAD("%s: inline scripts differ from %s (translate page-strings JSON only)" % (tr_path, en_path))
    for a, s in tr.scripts:
        if a.get("type") in ("application/ld+json", "application/json"):
            try:
                j = json.loads(s)
            except ValueError as e:
                BAD("%s: invalid JSON in <script type=%s>: %s" % (tr_path, a.get("type"), e))
                continue
            if a.get("id") == "page-strings":
                je = json.loads([s2 for a2, s2 in en.scripts if a2.get("id") == "page-strings"][0])
                if set(j) != set(je) or "{total}" not in j.get("total", "") or "{time}" not in j.get("total", ""):
                    BAD("%s: page-strings keys/placeholders differ from English" % tr_path)
    check_forbidden(tr_path, tr_raw)
    if "<section id=\"compare\"" in tr_raw:
        BAD("%s: the comparison table names rival products; translations leave it out" % tr_path)


def main():
    langs = ts_langs()
    counts = []
    for name, env in (("file type", "FILE_EXT_COUNT"), ("lexer", "LEXER_COUNT"),
                      ("MCP tool", "MCP_TOOL_COUNT"), ("UI language", "UI_LANGUAGE_COUNT")):
        if os.environ.get(env):
            counts.append((name, int(os.environ[env])))
    for kind, fname in (("home", "index.html"), ("languages", "languages.html")):
        en_path = os.path.join(DOCS, fname)
        en = Doc(open(en_path, encoding="utf-8").read(), "")
        check_head(en_path, en, "", kind, "en", "en_US")
        for c in langs:
            d, hl, loc, _ = SITE_LANG[c]
            check_pair(en_path, os.path.join(DOCS, d, fname), d, kind, hl, loc, counts)
    for p in sorted(os.listdir(DOCS)):
        if p.endswith(".html") or p == "llms.txt":
            check_forbidden(os.path.join(DOCS, p), open(os.path.join(DOCS, p), encoding="utf-8").read())
    if '<section id="compare"' in open(os.path.join(DOCS, "index.html"), encoding="utf-8").read():
        BAD("%s/index.html: the comparison table names rival products" % DOCS)
    for p in ("docs.html", "mcp.html", "enterprise.html", "404.html"):
        doc = Doc(open(os.path.join(DOCS, p), encoding="utf-8").read(), "")
        codes = [x[3][:2] for x in doc.langbar]
        if codes != SWITCHER_ORDER:
            BAD("%s/%s: language bar codes %s, want %s" % (DOCS, p, codes, SWITCHER_ORDER))
    print("LANGS %s" % " ".join(SITE_LANG[c][0] for c in langs))
    for b in bad:
        print("BAD " + b)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
