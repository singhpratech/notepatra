// SPDX-License-Identifier: GPL-3.0-or-later
//
// View > Show Symbol: invisible characters drawn as small labelled blobs, so
// a file holding U+200B shows "ZWSP" instead of nothing.
//
// Which characters, and what each blob says, come from the Unicode Character
// Database: scripts/gen_invisible_chars.py reads it and writes
// invisible_chars_table.inc. The rules (the sets, the label derivation) are
// written once, in that script's docstring; this module only maps the menu
// toggles onto the sets and pushes the result into Scintilla.
//
// It is a free-function + table module rather than Editor methods so the
// table can be tested without constructing an Editor (which pulls in the Rust
// core), and so the plain QsciScintilla views (Compare, the formatter output)
// can use it too.
//
// API CONSTRAINTS of the bundled Scintilla, established by runtime probe. Read
// these before touching the .cpp; every one of them is counter-intuitive:
//
//   * SCI_SETREPRESENTATION exists and renders. SCI_SETREPRESENTATIONAPPEARANCE,
//     SCI_SETREPRESENTATIONCOLOUR and SCI_CLEARALLREPRESENTATIONS DO NOT exist
//     in QScintilla 2.14.1: they are absent from the header enum, and an
//     unsupported Scintilla message silently returns 0 instead of failing. So
//     there is no per-symbol colour and no plain/blob switch: representations
//     always draw as a blob and inherit the surrounding style.
//   * SCI_SETREPRESENTATION does NOT invalidate the line-layout cache. Setting
//     a representation while a file is already open has no visible effect at
//     all until something forces re-layout. See forceRelayout().
//   * SCI_CLEARREPRESENTATION takes its string in wParam. QScintilla's
//     SendScintilla(msg, const char *) overload puts it in lParam and leaves
//     wParam null, so the obvious-looking call SIGSEGVs.

#ifndef EDITOR_SYMBOLS_H
#define EDITOR_SYMBOLS_H

#include <QByteArray>
#include <QFlags>
#include <QString>
#include <QVector>

class QsciScintilla;

namespace EditorSymbols {

// The sets a code point belongs to, one bit per rule of the generator. The
// values are fixed by scripts/gen_invisible_chars.py (SETS); a code point can
// be in several (U+2028 is both a separator and a mandatory line break).
enum Set : unsigned char {
    SetControl   = 0x01,  // Cc, except TAB, LF, CR
    SetFormat    = 0x02,  // Cf
    SetSpace     = 0x04,  // Zs, except SPACE
    SetSeparator = 0x08,  // Zl, Zp
    SetLineBreak = 0x10,  // Line_Break BK/NL (CR and LF are Show End of Line's)
    SetIgnorable = 0x20,  // Default_Ignorable_Code_Point, assigned only
};

// The primary set: General_Category based, what the two default-visible
// toggles draw between them.
constexpr unsigned char kPrimarySets = SetControl | SetFormat | SetSpace | SetSeparator;

// Which rule produced Entry::shortName.
enum LabelRule : unsigned char {
    RuleAlias,      // NameAliases.txt abbreviation
    RuleTag,        // tag character: "T" + the ASCII it mirrors
    RuleInitials,   // initials of the character name
    RuleCodePoint,  // none of the above gave a unique short form
};

struct Entry {
    char32_t      codepoint;
    const char   *shortName;  // what Short name mode draws, ASCII
    unsigned char sets;       // Set bits
    unsigned char rule;       // LabelRule
    char          generalCategory[3];  // "Cc", "Cf", "Zs", "Mn", ...
};

// The menu toggles. Each draws the union of its sets (setsFor()); a code point
// in several sets is drawn while any of their toggles is on.
enum Category {
    NoSymbols        = 0x00,
    ControlAndBreaks = 0x01,  // Show Control Characters and Line Breaks
    FormatAndSpaces  = 0x02,  // Show Format Characters and Special Spaces
    Ignorable        = 0x04,  // Show Default-Ignorable Characters
};
Q_DECLARE_FLAGS(Categories, Category)

// The Set bits a toggle combination draws.
unsigned char setsFor(Categories cats);

// What a blob says.
enum class Label {
    ShortName,  // "ZWSP": Entry::shortName
    CodePoint,  // "U+200B"
};

// The text drawn for `e`. Code point form is upper-case hex, at least four
// digits, derived from Entry::codepoint rather than stored.
QString labelFor(const Entry &e, Label label);

// Every code point the feature knows, ascending. TAB, LF, CR and SPACE are
// never in it: they belong to Show Space and Tab and Show End of Line, and a
// representation here would break both.
const QVector<Entry> &table();

// The entry for `cp`, or nullptr.
const Entry *find(char32_t cp);

// Every toggle.
Categories allCategories();

// UTF-8 encoding of a single codepoint: the form every SCI_*REPRESENTATION
// message expects.
QByteArray utf8Of(char32_t cp);

// True where Scintilla ships its own visible representation, which is exactly
// the C0 range. It matters because for these, "off" is not the absence of a
// representation; see apply().
bool hasScintillaBuiltIn(char32_t cp);

// Install representations for `cats` and remove them for everything else.
// Idempotent, and safe to call with NoSymbols.
//
// Note the asymmetry, which is the trap in this whole feature: for most
// codepoints "off" means clearing the representation, but Scintilla draws C0
// controls as mnemonic blobs by DEFAULT. Simply declining to set a
// representation there leaves them visible, so turning the category off has to
// actively overwrite each one with an empty representation.
void apply(QsciScintilla *sci, Categories cats, Label label = Label::ShortName);

// apply() with the categories and label the user has chosen (Config).
//
// Lives here rather than on Editor because the views that need it most (the
// Compare panes and the two formatter output panels) are plain QsciScintilla,
// and routing them through Editor forced every test target that builds those
// files to link the whole editor and its Rust core.
void applyFromConfig(QsciScintilla *sci);

// Force Scintilla to re-lay-out every line.
//
// Exposed because it is the non-obvious half of apply(). The bundled Scintilla
// does not invalidate its line-layout cache when a representation changes, so
// toggling the menu on an already-open file would otherwise appear to do
// nothing until the user reloaded. Bouncing the layout cache to a different
// value and back is the cheapest invalidation that actually works:
// SCI_COLOURISE, recolor() and a viewport update were all measured to have no
// effect whatsoever.
void forceRelayout(QsciScintilla *sci);

}  // namespace EditorSymbols

Q_DECLARE_OPERATORS_FOR_FLAGS(EditorSymbols::Categories)

#endif  // EDITOR_SYMBOLS_H
