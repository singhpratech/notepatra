// SPDX-License-Identifier: GPL-3.0-or-later

#include "editor_symbols.h"

#include "config.h"

#include <Qsci/qsciscintilla.h>

#include <algorithm>
#include <cstdint>
#include <iterator>

namespace EditorSymbols {

namespace {

// kInvisibleChars: generated, see the header of the file for the rules' source
// and the per-set sizes.
#include "invisible_chars_table.inc"

// What apply() sends, built once: the UTF-8 key and both labels of every
// entry, so that switching a toggle or opening a tab does no per-entry
// encoding or allocation.
struct Prepared {
    QByteArray key;
    QByteArray shortName;
    QByteArray codePoint;
    char32_t codepoint;
    unsigned char sets;
};

const QVector<Prepared> &prepared() {
    static const QVector<Prepared> p = [] {
        QVector<Prepared> v;
        v.reserve(int(std::size(kInvisibleChars)));
        for (const Entry &e : kInvisibleChars) {
            const QByteArray key = utf8Of(e.codepoint);
            // U+0000 cannot be keyed at all: every SCI_*REPRESENTATION message
            // takes a NUL-terminated C string, so the key for NUL is
            // indistinguishable from the empty string. Scintilla's built-in
            // already draws "NUL", so leaving it alone is both the only option
            // and the right-looking one; the cost is that NUL stays visible
            // when its toggle is off.
            if (key.isEmpty() || key.at(0) == '\0') continue;
            v.append(Prepared{key, labelFor(e, Label::ShortName).toLatin1(),
                              labelFor(e, Label::CodePoint).toLatin1(), e.codepoint, e.sets});
        }
        return v;
    }();
    return p;
}

}  // namespace

const QVector<Entry> &table() {
    static const QVector<Entry> t(std::begin(kInvisibleChars), std::end(kInvisibleChars));
    return t;
}

const Entry *find(char32_t cp) {
    const auto it = std::lower_bound(std::begin(kInvisibleChars), std::end(kInvisibleChars), cp,
                                     [](const Entry &e, char32_t c) { return e.codepoint < c; });
    return (it != std::end(kInvisibleChars) && it->codepoint == cp) ? it : nullptr;
}

unsigned char setsFor(Categories cats) {
    unsigned char s = 0;
    if (cats.testFlag(ControlAndBreaks)) s |= SetControl | SetSeparator | SetLineBreak;
    if (cats.testFlag(FormatAndSpaces))  s |= SetFormat | SetSpace;
    if (cats.testFlag(Ignorable))        s |= SetIgnorable;
    return s;
}

Categories allCategories() {
    return Categories(ControlAndBreaks) | FormatAndSpaces | Ignorable;
}

QByteArray utf8Of(char32_t cp) {
    // Encoded by hand rather than via QString. The obvious
    // QString::fromUcs4(&cp, 1).toUtf8() silently returns an EMPTY array for
    // U+FEFF, because fromUcs4 reads a leading U+FEFF as a byte-order mark and
    // consumes it. That produced an empty lookup key, and U+FEFF, one of the
    // characters users most need to see, rendered as nothing at all.
    QByteArray out;
    const quint32 c = quint32(cp);
    if (c < 0x80) {
        out.append(char(c));
    } else if (c < 0x800) {
        out.append(char(0xC0 | (c >> 6)));
        out.append(char(0x80 | (c & 0x3F)));
    } else if (c < 0x10000) {
        out.append(char(0xE0 | (c >> 12)));
        out.append(char(0x80 | ((c >> 6) & 0x3F)));
        out.append(char(0x80 | (c & 0x3F)));
    } else {
        out.append(char(0xF0 | (c >> 18)));
        out.append(char(0x80 | ((c >> 12) & 0x3F)));
        out.append(char(0x80 | ((c >> 6) & 0x3F)));
        out.append(char(0x80 | (c & 0x3F)));
    }
    return out;
}

QString labelFor(const Entry &e, Label label) {
    if (label == Label::ShortName && e.shortName) return QString::fromLatin1(e.shortName);
    // At least four digits, so U+0007 keeps the width the Unicode charts use;
    // wider codepoints simply grow past it.
    return QStringLiteral("U+%1").arg(uint(e.codepoint), 4, 16, QLatin1Char('0')).toUpper();
}

bool hasScintillaBuiltIn(char32_t cp) {
    return cp <= 0x1F || cp == 0x7F;
}

void forceRelayout(QsciScintilla *sci) {
    if (!sci) return;
    // Bounce the cache to a different level and back. SetLevel() deallocates
    // the cached LineLayouts only when the value actually changes, so bouncing
    // 0 -> 0 would be a no-op and the whole toggle would silently do nothing.
    const long cur = sci->SendScintilla(QsciScintillaBase::SCI_GETLAYOUTCACHE);
    const long other = (cur == 0) ? 1 : 0;
    sci->SendScintilla(QsciScintillaBase::SCI_SETLAYOUTCACHE, (unsigned long)other);
    sci->SendScintilla(QsciScintillaBase::SCI_SETLAYOUTCACHE, (unsigned long)cur);
}

void apply(QsciScintilla *sci, Categories cats, Label label) {
    if (!sci) return;
    const unsigned char on = setsFor(cats);

    for (const Prepared &p : prepared()) {
        if (p.sets & on) {
            const QByteArray &text = (label == Label::CodePoint) ? p.codePoint : p.shortName;
            sci->SendScintilla(QsciScintillaBase::SCI_SETREPRESENTATION,
                               p.key.constData(), text.constData());
        } else if (hasScintillaBuiltIn(p.codepoint)) {
            // Scintilla would draw its own mnemonic here, so "off" has to be an
            // explicit empty representation rather than no representation.
            // Without SCI_SETREPRESENTATIONAPPEARANCE we cannot ask for the
            // Plain style, so a ~3px blob border survives instead of nothing.
            //
            // That residue is the floor, not an oversight. Measured on
            // "a<U+0001>b", where the plain "ab" baseline is 21px:
            //   built-in "SOH" mnemonic ............ 61px
            //   empty representation (this) ........ 24px   <- closest to gone
            //   SCI_SETCONTROLCHARSYMBOL = space ... 38px
            // Clearing instead would restore the mnemonic, i.e. the menu item
            // would do nothing for C0. Don't "fix" this by reaching for
            // controlCharSymbol; it measures worse.
            sci->SendScintilla(QsciScintillaBase::SCI_SETREPRESENTATION, p.key.constData(), "");
        } else {
            // SCI_CLEARREPRESENTATION wants the string in wParam. Routing it
            // through the (uintptr_t, const char *) overload is not a style
            // preference: the tempting SendScintilla(msg, key) puts it in
            // lParam with a null wParam and segfaults, and casting to
            // unsigned long would truncate the pointer on Windows.
            sci->SendScintilla(QsciScintillaBase::SCI_CLEARREPRESENTATION,
                               (uintptr_t)p.key.constData(), (const char *)nullptr);
        }
    }

    forceRelayout(sci);
}

void applyFromConfig(QsciScintilla *sci) {
    const auto &cfg = Config::instance();

    Categories cats = NoSymbols;
    if (cfg.showControlChars)     cats |= ControlAndBreaks;
    if (cfg.showNonPrintingChars) cats |= FormatAndSpaces;
    if (cfg.showOtherInvisible)   cats |= Ignorable;

    apply(sci, cats,
          cfg.symbolLabel == QLatin1String(Config::kSymbolLabelCodePoint) ? Label::CodePoint
                                                                        : Label::ShortName);
}

}  // namespace EditorSymbols
