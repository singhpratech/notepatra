// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_VKEYBOARD_LAYOUT_H
#define NOTEPATRA_VKEYBOARD_LAYOUT_H

#include <QHash>
#include <QString>
#include <QStringList>
#include <QVector>

// On-screen keyboard data: layouts (resources/keyboards/<id>.kbd), physical
// key positions (XKB names: TLDE, AE01..AE13, AD01..AD12, BKSL, AC01..AC11,
// LSGT, AB01..AB11), the scan codes that report them on each platform, and
// the key engine (Shift/AltGr levels, dead keys, digits). No widgets here.
namespace Vk {

enum class Geometry { Ansi, Iso, Abnt2, Jis };

struct KeyOut {
    enum Kind { Text, Dead, Voice, Tone };
    Kind kind = Text;
    QString text;  // what is typed; for Dead/Voice the accent shown on the key
    bool isEmpty() const { return text.isEmpty(); }
};

struct Key {
    KeyOut level[4];  // base, Shift, AltGr, AltGr+Shift
};

struct Layout {
    QString id;
    QString name;      // in its own language ("हिन्दी — InScript")
    QString english;   // "Hindi (InScript)"
    QString script;    // ISO 15924 ("Deva"), picks the key font
    QString compose;   // phonetic composer scheme the keys feed ("ko-2set"), or empty
    Geometry geometry = Geometry::Ansi;
    bool nativeDigits = false;  // digits follow the numerals setting (Hindi)
    QVector<KeyOut> quick;      // the quick-insert row
    QHash<QString, Key> keys;   // by position
    bool hasAltGr = false;

    bool isValid() const { return !id.isEmpty() && !keys.isEmpty(); }
    KeyOut out(const QString &pos, bool shift, bool altgr) const;
};

// Parses one .kbd file. On failure returns an invalid layout and sets *error.
Layout parseLayout(const QString &text, QString *error = nullptr);

// Bundled layouts, in menu order (resources/keyboards/index.txt).
QStringList layoutIds();
const Layout &layout(const QString &id);  // invalid layout for an unknown id

// The layout matching a UI language code ("hi", "pt_BR"), else English (US).
QString defaultLayoutFor(const QString &uiLanguage);

// Font families that shape a script, best first (empty for Latin/Cyrillic).
QStringList scriptFamilies(const QString &script);

// ── Physical keys ───────────────────────────────────────────────────────────
// Character keys by row as drawn for a geometry (row 0 = number row).
QVector<QStringList> rows(Geometry g);
QStringList allPositions();
// The US QWERTY legend of a position ("Q", "1", "[").
QString usLabel(const QString &pos);
// The US QWERTY character a position types (shift: the shifted one).
QString usChar(const QString &pos, bool shift);

enum class ScanTable { Linux, Windows, MacOS, Current };
// Position of a native scan code (X11/Wayland keycode = evdev + 8; Windows
// set-1 scan code; macOS virtual keycode), empty when not a character key.
QString positionForScanCode(quint32 code, ScanTable table = ScanTable::Current);
// Fallback: the position a Qt key has on a US keyboard.
QString positionForQtKey(int key);
// Position of a key event from its native codes. Qt's macOS (Cocoa) plugin
// has no scan code: every keyboard event carries 1, and the place is the
// virtual keycode. A scan code of 0 means not from the keyboard: the Qt key.
QString positionForKeyEvent(quint32 nativeScanCode, quint32 nativeVirtualKey, int qtKey,
                            ScanTable table = ScanTable::Current);

// ── Engine ──────────────────────────────────────────────────────────────────
// One key press turned into what to do. Commit: insert `text`. Compose: give
// `text` (US Latin) to the phonetic composer. Voice: join `text` (゛ ゜) to
// the kana before the caret. Tone: pinyin tone digit for the composer.
struct Action {
    enum Type { None, Commit, Compose, Voice, Tone };
    Type type = None;
    QString text;
};

class Engine {
public:
    void setLayout(const Layout *l);
    const Layout *layout() const { return m_layout; }
    // Devanagari digits typed as 0-9 (numerals setting "latin").
    void setAsciiDigits(bool on) { m_asciiDigits = on; }
    bool asciiDigits() const { return m_asciiDigits; }

    Action press(const QString &pos, bool shift, bool altgr);
    Action quick(int index);
    Action space();  // a pending dead key types its accent, then the space
    QString pendingDead() const { return m_dead; }
    void clearDead() { m_dead.clear(); }
    // What a key face shows for a level (digits and the dotted circle applied).
    QString label(const KeyOut &o) const;
    QString digits(const QString &s) const;

private:
    QString combineDead(const QString &dead, const QString &text) const;

    const Layout *m_layout = nullptr;
    bool m_asciiDigits = false;
    QString m_dead;
};

// The combining mark a dead-key accent stands for (U+0301 for ´), or 0.
ushort combiningFor(const QString &accent);

}  // namespace Vk

#endif
