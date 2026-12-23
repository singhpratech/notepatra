// SPDX-License-Identifier: GPL-3.0-or-later
//
// Tools > On-Screen Keyboard: the layout tables (InScript letters at their
// BIS positions, every table parses, no key twice), the key engine (dead
// keys, Hindi digits), clicks typed into a real MainWindow editor (Hindi,
// Tamil, Korean syllables, Japanese voicing, French, German, Portuguese,
// Russian), physical keys mapped by X11 scan code whatever the OS layout,
// shortcuts left alone, focus kept in the editor, the floating window
// clamped to the screens, dock/undock, transparency remembered, and legends
// that fit their keys.

#include "mainwindow.h"
#include "config.h"
#include "aipanel.h"
#include "dbconnections.h"
#include "findreplace.h"
#include "passwordgen.h"
#include "preferences.h"
#include "numerals.h"
#include "editor.h"
#include "typing_composer.h"
#include "vkeyboard.h"
#include "vkeyboard_layout.h"
#include "fonts.h"

#include <QAction>
#include <QApplication>
#include <QComboBox>
#include <QDockWidget>
#include <QFile>
#include <QFontDatabase>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QSlider>
#include <QTemporaryDir>
#include <QTest>
#include <QPlainTextEdit>
#include <QPointer>
#include <QPushButton>
#include <QStackedWidget>
#include <QTimer>
#include <QImage>
#include <QScreen>

#include <Qsci/qsciscintillabase.h>
#include <QToolButton>

#include <cstdio>
#include <cstdlib>

// Qt's offscreen plugin on Windows reads fonts only from QT_QPA_FONTDIR (or Qt's lib/fonts),
// not C:\Windows\Fonts: on a CI runner it has no font at all, and every glyph is an empty
// box one em wide. (On Linux the same plugin then lists only generic names.)
static bool noRealFonts() {
    for (const QString &f : QFontDatabase().families())
        if (!notepatraIsGenericFamily(f)) return false;
    return true;
}

static int g_pass = 0, g_fail = 0;
#define EXPECT(label, cond)                                                                        \
    do {                                                                                           \
        if (cond) {                                                                                \
            ++g_pass;                                                                              \
            std::printf("  [PASS] %s\n", QByteArray(label).constData());                           \
        } else {                                                                                   \
            ++g_fail;                                                                              \
            std::printf("  [FAIL] %s\n", QByteArray(label).constData());                           \
        }                                                                                          \
    } while (0)

static QString u(const char *s) { return QString::fromUtf8(s); }
static QByteArray q(const QString &s) { return s.toUtf8(); }

static void settle() {
    for (int i = 0; i < 4; ++i) QApplication::processEvents();
}

// A menu action by object name, or by its MainWindow source text as shown in
// the UI language. Missing: a FAIL and an inert action, never a crash.
static QAction *actionNamed(QMenu *menu, const QString &name, const QString &shown) {
    for (QAction *a : menu->actions()) {
        if (a->objectName() == name || a->text() == shown) return a;
        if (a->menu())
            if (QAction *found = actionNamed(a->menu(), name, shown)) return found;
    }
    return nullptr;
}

static QAction *actionNamed(MainWindow &mw, const char *name) {
    const QString shown = QCoreApplication::translate("MainWindow", name);
    for (QAction *top : mw.menuBar()->actions())
        if (top->menu())
            if (QAction *a = actionNamed(top->menu(), QString::fromUtf8(name), shown)) return a;
    std::printf("  [FAIL] menu action \"%s\" not found\n", name);
    ++g_fail;
    static QAction inert;
    return &inert;
}

static Editor *freshTab(MainWindow &mw) {
    actionNamed(mw, "&New")->trigger();
    QApplication::setActiveWindow(&mw);
    Editor *ed = mw.currentEditor();
    if (!ed) {
        std::printf("  [FAIL] New opened no editor tab; stopping\n");
        std::printf("\n%d passed, %d failed\n", g_pass, g_fail + 1);
        std::exit(1);
    }
    ed->setFocus();
    settle();
    return ed;
}

static void click(VirtualKeyboard *kb, const QString &id) {
    const QRect r = kb->keyRect(id);
    if (!r.isValid()) {
        std::printf("    (no key %s)\n", qPrintable(id));
        return;
    }
    QTest::mouseClick(kb->keyArea(), Qt::LeftButton, Qt::NoModifier, r.center());
}

static void clicks(VirtualKeyboard *kb, const QStringList &ids) {
    for (const QString &id : ids) click(kb, id);
}

#ifdef Q_OS_MACOS
// The kVK_* virtual keycode (HIToolbox/Events.h) of the keys used here, by
// X11 keycode. Written out, not read from the table under test.
static quint32 macVirtualKey(quint32 x11) {
    switch (x11) {
    case 11: return 0x13;  // 2
    case 12: return 0x14;  // 3
    case 22: return 0x33;  // Backspace (kVK_Delete)
    case 24: return 0x0C;  // Q
    case 26: return 0x0E;  // E
    case 33: return 0x23;  // P
    case 34: return 0x21;  // [
    case 38: return 0x00;  // A (kVK_ANSI_A is 0)
    case 39: return 0x01;  // S
    case 42: return 0x05;  // G
    case 45: return 0x28;  // K
    default: return 0xFFFF;
    }
}
#endif

// The set-1 scan code and VK_* virtual key (WinUser.h) Qt's Windows plugin
// sends for the keys used here, by X11 keycode. Written out, not read from
// the table under test.
struct WinKey {
    quint32 scan, vk;
};
static WinKey windowsKey(quint32 x11) {
    switch (x11) {
    case 11: return {0x03, 0x32};  // 2
    case 12: return {0x04, 0x33};  // 3
    case 22: return {0x0E, 0x08};  // Backspace
    case 24: return {0x10, 0x51};  // Q
    case 26: return {0x12, 0x45};  // E
    case 33: return {0x19, 0x50};  // P
    case 34: return {0x1A, 0xDB};  // [ (VK_OEM_4)
    case 38: return {0x1E, 0x41};  // A
    case 39: return {0x1F, 0x53};  // S
    case 42: return {0x22, 0x47};  // G
    case 45: return {0x25, 0x4B};  // K
    default: return {0x1FF, 0};
    }
}

// A physical key as X11 reports it: keycode (evdev + 8), the Qt key and text
// the OS layout produced. On macOS as Qt's Cocoa plugin sends it: scan code
// 1 for every key and the place in the virtual keycode. On Windows the set-1
// scan code and the VK code. 0 stays 0 (no key).
static bool physical(QWidget *w, quint32 scan, int key, const QString &text,
                     Qt::KeyboardModifiers mods = Qt::NoModifier) {
    quint32 vk = 0;
#if defined(Q_OS_MACOS)
    if (scan != 0) {
        vk = macVirtualKey(scan);
        scan = 1;
    }
#elif defined(Q_OS_WIN)
    if (scan != 0) {
        const WinKey k = windowsKey(scan);
        scan = k.scan;
        vk = k.vk;
    }
#endif
    QKeyEvent press(QEvent::KeyPress, key, mods, scan, vk, 0, text);
    QApplication::sendEvent(w, &press);
    QKeyEvent release(QEvent::KeyRelease, key, mods, scan, vk, 0, text);
    QApplication::sendEvent(w, &release);
    return press.isAccepted();
}

// ── Tables ──────────────────────────────────────────────────────────────────

static void testTables() {
    std::printf("-- layout tables\n");
    const QStringList ids = Vk::layoutIds();
    EXPECT("21 layouts are bundled (" + QByteArray::number(ids.size()) + ")", ids.size() == 21);
    for (const QString &id : ids) {
        QFile f(":/keyboards/" + id + ".kbd");
        EXPECT(q(id + ": the file is bundled"), f.open(QIODevice::ReadOnly));
        QString err;
        const Vk::Layout l = Vk::parseLayout(QString::fromUtf8(f.readAll()), &err);
        EXPECT(q(id + ": parses " + err), l.isValid() && l.id == id && err.isEmpty());
        EXPECT(q(id + ": has a name and an English name"), !l.name.isEmpty() && !l.english.isEmpty());
        // The 30 letter keys every layout has.
        int letters = 0;
        const QVector<QStringList> rows = Vk::rows(l.geometry);
        for (int r = 1; r < rows.size(); ++r)
            for (const QString &p : rows.at(r))
                if (l.keys.contains(p)) ++letters;
        EXPECT(q(id + ": letter rows filled (" + QString::number(letters) + ")"), letters >= 30);
        if (id.endsWith(QLatin1String("-inscript")) && id != QLatin1String("hi-inscript")) {
            bool ascii = true;
            for (int d = 1; d <= 9; ++d)
                ascii = ascii && l.out(QStringLiteral("AE%1").arg(d, 2, 10, QLatin1Char('0')), false, false).text ==
                                     QString::number(d);
            EXPECT(q(id + ": the number row types 0-9"), ascii);
        }
    }

    // The parser refuses a key given twice and a key not on the geometry.
    QString err;
    const QString dup = u("id x\nname X\nenglish X\ngeometry ansi\nAD01 a A\nAD01 b B\n");
    EXPECT("a key given twice is refused", !Vk::parseLayout(dup, &err).isValid() &&
                                               err.contains(QLatin1String("duplicate")));
    const QString off = u("id x\nname X\nenglish X\ngeometry ansi\nLSGT < >\n");
    EXPECT("an ISO key on an ANSI layout is refused", !Vk::parseLayout(off, &err).isValid());
    const QString esc = u("id x\nname X\nenglish X\ngeometry ansi\nAE01 \\u{200D} \\s \\# --\n");
    const Vk::Layout e = Vk::parseLayout(esc, &err);
    EXPECT("escapes: ZWJ, space, #", e.isValid() && e.out("AE01", false, false).text == u("\u200D") &&
                                         e.out("AE01", true, false).text == u(" ") &&
                                         e.out("AE01", false, true).text == u("#") &&
                                         e.out("AE01", true, true).isEmpty());

    // Reference letters at their InScript (BIS) positions.
    struct Ref {
        const char *layout, *pos;
        bool shift, altgr;
        const char *text;
    };
    const Ref refs[] = {
        {"hi-inscript", "AC08", false, false, "क"}, {"hi-inscript", "AC08", true, false, "ख"},
        {"hi-inscript", "AD07", false, false, "ह"}, {"hi-inscript", "AE03", true, false, "्र"},
        {"hi-inscript", "AE07", true, false, "क्ष"}, {"hi-inscript", "AB06", true, false, "ळ"},
        {"hi-inscript", "AB09", true, false, "।"}, {"hi-inscript", "AB09", false, true, "॥"},
        {"hi-inscript", "BKSL", false, false, "ॉ"}, {"hi-inscript", "AD12", false, false, "़"},
        {"hi-inscript", "AC03", false, false, "्"}, {"hi-inscript", "AE04", false, true, "₹"},
        {"mr-inscript", "AB06", true, false, "ळ"}, {"mr-inscript", "AE01", true, false, "ॲ"},
        {"mr-inscript", "AC08", false, false, "क"},
        {"bn-inscript", "AC09", false, true, "ৎ"}, {"bn-inscript", "AC08", false, false, "ক"},
        {"bn-inscript", "AB10", false, false, "য়"}, {"bn-inscript", "AD11", false, true, "ড়"},
        {"gu-inscript", "AC08", false, false, "ક"}, {"gu-inscript", "AB06", true, false, "ળ"},
        {"pa-inscript", "AB02", false, false, "ੰ"}, {"pa-inscript", "AE04", true, false, "ੱ"},
        {"pa-inscript", "AB02", true, false, "ਂ"}, {"pa-inscript", "AC08", false, false, "ਕ"},
        {"ta-inscript", "AC08", false, false, "க"}, {"ta-inscript", "AB05", true, false, "ழ"},
        {"ta-inscript", "AC07", true, false, "ற"}, {"ta-inscript", "AB06", true, false, "ள"},
        {"te-inscript", "AC08", false, false, "క"}, {"te-inscript", "AC07", true, false, "ఱ"},
        {"kn-inscript", "AC08", false, false, "ಕ"}, {"kn-inscript", "AC06", true, true, "ೞ"},
        {"ml-inscript", "BKSL", false, false, "ർ"}, {"ml-inscript", "AB04", true, false, "ൻ"},
        {"ml-inscript", "AB06", false, true, "ൽ"}, {"ml-inscript", "AB06", true, true, "ൾ"},
        {"ml-inscript", "AB02", true, false, "ൺ"}, {"ml-inscript", "AC08", false, false, "ക"},
        {"fr-azerty", "AD01", false, false, "a"}, {"fr-azerty", "AE02", false, false, "é"},
        {"fr-azerty", "AE03", false, true, "#"}, {"de-qwertz", "AE11", false, false, "ß"},
        {"de-qwertz", "AD06", false, false, "z"}, {"de-qwertz", "AD01", false, true, "@"},
        {"es-es", "AC10", false, false, "ñ"}, {"pt-br", "AC10", false, false, "ç"},
        {"pt-br", "AB11", false, false, "/"}, {"ru", "AD01", false, false, "й"},
        {"ru", "TLDE", true, false, "Ё"}, {"ja-kana", "AE01", false, false, "ぬ"},
        {"ja-kana", "AB11", false, false, "ろ"}, {"ja-kana", "AE13", false, false, "ー"},
        {"ko-2set", "AD01", false, false, "ㅂ"}, {"ko-2set", "AD01", true, false, "ㅃ"},
        {"ko-2set", "AC06", false, false, "ㅗ"},
    };
    for (const Ref &r : refs) {
        const Vk::Layout &l = Vk::layout(QString::fromLatin1(r.layout));
        const QString got = l.out(QString::fromLatin1(r.pos), r.shift, r.altgr)
                                .text.normalized(QString::NormalizationForm_C);
        EXPECT(q(QString::fromLatin1(r.layout) + " " + r.pos + (r.shift ? "+Shift" : "") +
                 (r.altgr ? "+AltGr" : "") + " = " + u(r.text) + " (got " + got + ")"),
               got == u(r.text).normalized(QString::NormalizationForm_C));
    }
    // Tamil InScript has no voiced stops: their keys type nothing.
    const Vk::Layout &ta = Vk::layout("ta-inscript");
    EXPECT("Tamil: no ba/ga/da keys (reduced set)",
           ta.out("AD06", false, false).isEmpty() && ta.out("AD08", false, false).isEmpty() &&
               ta.out("AD09", false, false).isEmpty());
    // Every Indic layout reaches all ten of its script's digits somewhere.
    const QHash<QString, int> zero{{"Deva", 0x966}, {"Beng", 0x9E6}, {"Gujr", 0xAE6}, {"Guru", 0xA66},
                                   {"Taml", 0xBE6}, {"Telu", 0xC66}, {"Knda", 0xCE6}, {"Mlym", 0xD66}};
    for (const QString &id : Vk::layoutIds()) {
        const Vk::Layout &l = Vk::layout(id);
        QSet<QString> outs;
        bool nfc = true;
        QString notNfc;
        for (auto it = l.keys.constBegin(); it != l.keys.constEnd(); ++it)
            for (int lv = 0; lv < 4; ++lv) {
                const QString t = l.out(it.key(), lv & 1, lv & 2).text;
                outs << t;
                if (t != t.normalized(QString::NormalizationForm_C)) nfc = false, notNfc = it.key();
            }
        for (const Vk::KeyOut &o : l.quick) {
            outs << o.text;
            if (o.text != o.text.normalized(QString::NormalizationForm_C)) nfc = false, notNfc = o.text;
        }
        EXPECT(q(id + ": every key types NFC text " + notNfc), nfc);
        QFile f(":/keyboards/" + id + ".kbd");
        f.open(QIODevice::ReadOnly);
        const QString raw = QString::fromUtf8(f.readAll());
        EXPECT(q(id + ": the file is NFC"), raw == raw.normalized(QString::NormalizationForm_C));
        if (!zero.contains(l.script) || !id.endsWith(QLatin1String("-inscript"))) continue;
        QString missing;
        for (int d = 0; d < 10; ++d)
            if (!outs.contains(QString(QChar(zero.value(l.script) + d)))) missing += QString::number(d);
        EXPECT(q(id + ": all ten native digits can be typed (missing: " + missing + ")"), missing.isEmpty());
    }
    for (const char *id : {"bn-inscript", "te-inscript", "ml-inscript", "gu-inscript", "mr-inscript"}) {
        const Vk::Layout &l = Vk::layout(id);
        EXPECT(QByteArray(id) + ": AltGr+1/2/4 = ZWJ, ZWNJ, ₹ as the standard has them",
               l.out("AE01", false, true).text == u("\u200D") && l.out("AE02", false, true).text == u("\u200C") &&
                   l.out("AE04", false, true).text == u("₹"));
    }
    EXPECT("Russian AltGr+8 = ₽", Vk::layout("ru").out("AE08", false, true).text == u("₽"));
    int lla = 0;
    const Vk::Layout &hil = Vk::layout("hi-inscript");
    for (auto it = hil.keys.constBegin(); it != hil.keys.constEnd(); ++it)
        for (int lv = 0; lv < 4; ++lv) lla += hil.out(it.key(), lv & 1, lv & 2).text == u("ळ");
    EXPECT("Hindi: ळ on one key level only (" + QByteArray::number(lla) + ")", lla == 1);
    EXPECT("Bengali Z = ৎ", Vk::layout("bn-inscript").out("AB01", false, false).text == u("ৎ"));
    EXPECT("dead keys: FR ^, DE ´, ES ´, PT ~",
           Vk::layout("fr-azerty").out("AD11", false, false).kind == Vk::KeyOut::Dead &&
               Vk::layout("de-qwertz").out("AE12", false, false).kind == Vk::KeyOut::Dead &&
               Vk::layout("es-es").out("AC11", false, false).kind == Vk::KeyOut::Dead &&
               Vk::layout("pt-br").out("AC11", false, false).kind == Vk::KeyOut::Dead);
}

// ── Engine ──────────────────────────────────────────────────────────────────

static void testEngine() {
    std::printf("-- key engine\n");
    Vk::Engine e;
    e.setLayout(&Vk::layout("fr-azerty"));
    Vk::Action a = e.press("AD11", false, false);
    EXPECT("a dead key types nothing yet", a.type == Vk::Action::None && e.pendingDead() == u("^"));
    a = e.press("AD03", false, false);
    EXPECT("^ then e = ê", a.type == Vk::Action::Commit && a.text == u("ê"));
    e.press("AD11", false, false);
    a = e.space();
    EXPECT("^ then Space = ^", a.text == u("^") && e.pendingDead().isEmpty());
    e.press("AD11", true, false);
    a = e.press("AB06", false, false);
    EXPECT("¨ then n (no ñ̈) = ¨n", a.text == u("¨n"));
    e.setLayout(&Vk::layout("pt-br"));
    e.press("AD11", false, false);
    EXPECT("PT ´ then e = é", e.press("AD03", false, false).text == u("é"));
    e.press("AC11", false, false);
    EXPECT("PT ~ then a = ã", e.press("AC01", false, false).text == u("ã"));
    e.setLayout(&Vk::layout("hi-inscript"));
    e.setAsciiDigits(false);
    EXPECT("Hindi digits: २ by default", e.press("AE02", false, false).text == u("२"));
    e.setAsciiDigits(true);
    EXPECT("Hindi digits: 2 with English numerals", e.press("AE02", false, false).text == u("2"));
    EXPECT("Hindi key face follows: 2", e.label(Vk::layout("hi-inscript").out("AE02", false, false)) == u("2"));
    EXPECT("an Indic vowel sign is left to the shaper's dotted circle",
           e.label(Vk::layout("hi-inscript").out("AD03", false, false)) == u("ा"));
    e.setLayout(&Vk::layout("mr-inscript"));
    EXPECT("Marathi types 2 (only Hindi follows the setting)",
           e.press("AE02", false, false).text == u("2"));
    e.setLayout(&Vk::layout("ko-2set"));
    a = e.press("AC06", true, false);
    EXPECT("Korean keys go to the composer as US letters", a.type == Vk::Action::Compose && a.text == u("H"));
}

// ── Scan codes ──────────────────────────────────────────────────────────────

static void testScanCodes() {
    std::printf("-- scan codes\n");
    using Vk::ScanTable;
    EXPECT("X11 24 = AD01 (Q)", Vk::positionForScanCode(24, ScanTable::Linux) == u("AD01"));
    EXPECT("X11 45 = AC08 (K)", Vk::positionForScanCode(45, ScanTable::Linux) == u("AC08"));
    EXPECT("X11 49 = TLDE, 51 = BKSL, 94 = LSGT, 97 = AB11, 132 = AE13",
           Vk::positionForScanCode(49, ScanTable::Linux) == u("TLDE") &&
               Vk::positionForScanCode(51, ScanTable::Linux) == u("BKSL") &&
               Vk::positionForScanCode(94, ScanTable::Linux) == u("LSGT") &&
               Vk::positionForScanCode(97, ScanTable::Linux) == u("AB11") &&
               Vk::positionForScanCode(132, ScanTable::Linux) == u("AE13"));
    EXPECT("X11 10 = AE01, 21 = AE12, 61 = AB10",
           Vk::positionForScanCode(10, ScanTable::Linux) == u("AE01") &&
               Vk::positionForScanCode(21, ScanTable::Linux) == u("AE12") &&
               Vk::positionForScanCode(61, ScanTable::Linux) == u("AB10"));
    EXPECT("X11 36 (Return), 65 (Space), 22 (Backspace) are not character keys",
           Vk::positionForScanCode(36, ScanTable::Linux).isEmpty() &&
               Vk::positionForScanCode(65, ScanTable::Linux).isEmpty() &&
               Vk::positionForScanCode(22, ScanTable::Linux).isEmpty());
    EXPECT("Windows 0x10 = AD01, 0x25 = AC08, 0x56 = LSGT",
           Vk::positionForScanCode(0x10, ScanTable::Windows) == u("AD01") &&
               Vk::positionForScanCode(0x25, ScanTable::Windows) == u("AC08") &&
               Vk::positionForScanCode(0x56, ScanTable::Windows) == u("LSGT"));
    EXPECT("macOS kVK 0x0C = AD01, 0x28 = AC08, 0x00 = AC01",
           Vk::positionForScanCode(0x0C, ScanTable::MacOS) == u("AD01") &&
               Vk::positionForScanCode(0x28, ScanTable::MacOS) == u("AC08") &&
               Vk::positionForScanCode(0x00, ScanTable::MacOS) == u("AC01"));
    // Every position has exactly one code per table.
    for (ScanTable t : {ScanTable::Linux, ScanTable::Windows, ScanTable::MacOS}) {
        QHash<QString, int> seen;
        for (quint32 c = 0; c < 256; ++c) {
            const QString p = Vk::positionForScanCode(c, t);
            if (!p.isEmpty()) seen[p]++;
        }
        bool once = seen.size() == Vk::allPositions().size();
        for (int n : seen) once = once && n == 1;
        EXPECT("each of the " + QByteArray::number(Vk::allPositions().size()) +
                   " positions has one scan code (table " + QByteArray::number(int(t)) + ")",
               once);
    }
    EXPECT("Qt key fallback: K = AC08, ! = AE01",
           Vk::positionForQtKey(Qt::Key_K) == u("AC08") && Vk::positionForQtKey(Qt::Key_Exclam) == u("AE01"));
    // Key events: Qt's Cocoa plugin sends scan code 1 and the kVK code.
    EXPECT("macOS event: scan 1 + kVK 0x28 = AC08 (K)",
           Vk::positionForKeyEvent(1, 0x28, Qt::Key_L, ScanTable::MacOS) == u("AC08"));
    EXPECT("macOS event: scan 1 + kVK 0x00 = AC01 (A)",
           Vk::positionForKeyEvent(1, 0x00, Qt::Key_Q, ScanTable::MacOS) == u("AC01"));
    EXPECT("macOS event: Return (kVK 0x24) is not a character key",
           Vk::positionForKeyEvent(1, 0x24, Qt::Key_Return, ScanTable::MacOS).isEmpty());
    EXPECT("X11 event: keycode 45 = AC08, whatever the Qt key",
           Vk::positionForKeyEvent(45, 0x6B, Qt::Key_L, ScanTable::Linux) == u("AC08"));
    EXPECT("Windows event: scan 0x25 = AC08",
           Vk::positionForKeyEvent(0x25, 0x4B, Qt::Key_L, ScanTable::Windows) == u("AC08"));
    EXPECT("no scan code (not from the keyboard): the Qt key's US place",
           Vk::positionForKeyEvent(0, 0, Qt::Key_K, ScanTable::MacOS) == u("AC08") &&
               Vk::positionForKeyEvent(0, 0, Qt::Key_K, ScanTable::Linux) == u("AC08") &&
               Vk::positionForKeyEvent(0, 0, Qt::Key_K, ScanTable::Windows) == u("AC08"));
    // Qt's Windows plugin: lParam bits 16-24, the set-1 code plus the extended bit.
    bool winSame = true;
    for (quint32 x11 : {11u, 12u, 22u, 24u, 26u, 33u, 34u, 38u, 39u, 42u, 45u}) {
        const WinKey k = windowsKey(x11);
        winSame = winSame && Vk::positionForKeyEvent(k.scan, k.vk, 0, ScanTable::Windows) ==
                                 Vk::positionForKeyEvent(x11, 0, 0, ScanTable::Linux);
    }
    EXPECT("Windows events: every key pressed below is in the place X11 gives it", winSame);
    EXPECT("Windows event: extended keys (right Alt 0x138, keypad / 0x135, keypad Enter 0x11C) are not letters",
           Vk::positionForKeyEvent(0x138, 0x12, Qt::Key_Alt, ScanTable::Windows).isEmpty() &&
               Vk::positionForKeyEvent(0x135, 0x6F, Qt::Key_Slash, ScanTable::Windows).isEmpty() &&
               Vk::positionForKeyEvent(0x11C, 0x0D, Qt::Key_Enter, ScanTable::Windows).isEmpty());
    EXPECT("Windows event: ISO < > (0x56), JIS yen (0x7D) and ro (0x73), grave (0x29)",
           Vk::positionForKeyEvent(0x56, 0xE2, Qt::Key_Less, ScanTable::Windows) == u("LSGT") &&
               Vk::positionForKeyEvent(0x7D, 0xDC, Qt::Key_yen, ScanTable::Windows) == u("AE13") &&
               Vk::positionForKeyEvent(0x73, 0xC1, Qt::Key_Backslash, ScanTable::Windows) == u("AB11") &&
               Vk::positionForKeyEvent(0x29, 0xC0, Qt::Key_QuoteLeft, ScanTable::Windows) == u("TLDE"));
}

// ── In the window ───────────────────────────────────────────────────────────

static void testClicks(MainWindow &mw, VirtualKeyboard *kb) {
    std::printf("-- clicks type into the editor\n");
    kb->setMode(VirtualKeyboard::ClickMode);
    struct Case {
        const char *layout;
        QStringList keys;
        const char *want;
    } cases[] = {
        {"hi-inscript", {"AC08", "AD03", "space", "AC08", "AC03", "AB06", "AC04"}, "का क्लि"},
        {"ta-inscript", {"AC08", "AC03", "AC09", "AD03"}, "க்தா"},
        {"fr-azerty", {"AE02", "AD11", "AD03", "shift", "AD01"}, "éêA"},
        {"de-qwertz", {"AE11", "AD06", "AB01"}, "ßzy"},
        {"pt-br", {"AD11", "AD03", "AC10"}, "éç"},
        {"ru", {"AD01", "shift", "AD02", "AC07"}, "йЦо"},
    };
    for (const Case &c : cases) {
        Editor *ed = freshTab(mw);
        kb->setLayoutId(QString::fromLatin1(c.layout));
        clicks(kb, c.keys);
        settle();
        EXPECT(q(QString::fromLatin1(c.layout) + ": clicks type \"" + u(c.want) + "\" (got \"" +
                 ed->text() + "\")"),
               ed->text() == u(c.want));
    }

    // One undo step per key.
    {
        Editor *ed = freshTab(mw);
        kb->setLayoutId("hi-inscript");
        clicks(kb, {"AC08", "AD03"});
        ed->undo();
        EXPECT("undo takes back one key (क stays: " + q(ed->text()) + ")", ed->text() == u("क"));
    }

    // Korean: jamo compose into syllables through the composer.
    {
        Editor *ed = freshTab(mw);
        kb->setLayoutId("ko-2set");
        clicks(kb, {"AC05", "AC08", "AC02", "AD04", "AB07", "AC04"});  // ㅎㅏㄴ ㄱㅡㄹ
        EXPECT("Korean: the composer holds the jamo while composing", kb->composer()->isComposing());
        click(kb, "space");
        settle();
        EXPECT("Korean: 한글 then a space (got \"" + q(ed->text()) + "\")", ed->text() == u("한글 "));
        clicks(kb, {"AC05", "AC08", "AC02", "enter"});
        settle();
        EXPECT("Korean: Enter commits 한 (got \"" + q(ed->text()) + "\")", ed->text().startsWith(u("한글 한")));
        EXPECT("Korean: the window's own Phonetic Typing switch is untouched",
               !mw.typingComposer() || !mw.typingComposer()->isEnabled());
    }

    // Japanese kana: ゛ voices the kana before it.
    {
        Editor *ed = freshTab(mw);
        kb->setLayoutId("ja-kana");
        clicks(kb, {"AD05", "AD11", "AC04", "AD12", "AE01"});  // か゛ は゜ ぬ
        settle();
        EXPECT("Japanese: か゛ = が, は゜ = ぱ (got \"" + q(ed->text()) + "\")", ed->text() == u("がぱぬ"));
    }

    // Pinyin: letters and a tone key through the composer.
    {
        Editor *ed = freshTab(mw);
        kb->setLayoutId("zh-pinyin");
        clicks(kb, {"AB06", "AD08"});
        EXPECT("Pinyin: the letters go to the composer", kb->composer()->isComposing());
        click(kb, "quick:2");  // ˇ3
        click(kb, "space");
        settle();
        EXPECT("Pinyin: n i + third tone = nǐ (got \"" + q(ed->text()) + "\")", ed->text() == u("nǐ "));
    }

    // Russian translit: US letters through the ru composer; ' is ь, Shift+3 (#) is ъ.
    {
        Editor *ed = freshTab(mw);
        kb->setLayoutId("ru-translit");
        clicks(kb, {"AB07", "AC01", "AD05", "AC11"});  // m a t '
        EXPECT("Russian translit: the letters go to the composer", kb->composer()->isComposing());
        click(kb, "space");
        clicks(kb, {"AD09", "AB05", "shift", "AE03", "AD03", "AC08", "AD05", "space"});  // o b # e k t
        settle();
        EXPECT("Russian translit: mat' = мать, ob#ekt = объект (got \"" + q(ed->text()) + "\")",
               ed->text() == u("мать объект "));
        EXPECT("Russian translit: the window's own Phonetic Typing switch is untouched",
               !mw.typingComposer() || !mw.typingComposer()->isEnabled());
    }

    // Quick-insert row.
    {
        Editor *ed = freshTab(mw);
        kb->setLayoutId("hi-inscript");
        click(kb, "quick:0");
        click(kb, "quick:4");
        EXPECT("quick insert: क्षॐ (got \"" + q(ed->text()) + "\")", ed->text() == u("क्षॐ"));
    }
}

// A word picked with Enter on a compose layout gets the suggestions a word
// picked from the window's own typing popup gets (its characters, put in by
// the composer, ask for none themselves).
static void testComposeSuggestions(MainWindow &mw, VirtualKeyboard *kb) {
    std::printf("-- a word picked on a compose layout gets word suggestions\n");
    kb->setMode(VirtualKeyboard::ClickMode);
    Config::instance().autoComplete = true;
    Config::instance().autoCompleteThreshold = 3;
    const auto listShown = [](Editor *ed) { return ed->SendScintilla(QsciScintillaBase::SCI_AUTOCACTIVE) != 0; };
    {
        Editor *ed = freshTab(mw);
        ed->applyConfig();
        kb->setLayoutId("hi-phonetic");
        clicks(kb, {"AB06", "AC01", "AB07"});  // n a m
        EXPECT("Hindi phonetic: composing", kb->composer()->isComposing());
        click(kb, "enter");
        settle();
        EXPECT("Hindi phonetic: Enter puts the word in (" + q(ed->text()) + ")",
               !ed->text().isEmpty() && ed->text().at(0).unicode() >= 0x0900 &&
                   ed->text().at(0).unicode() <= 0x097F && !kb->composer()->isComposing());
        EXPECT("Hindi phonetic: Hindi suggestions for it (" + q(ed->lastCompletionList().join(' ')) + ")",
               listShown(ed) && !ed->lastCompletionList().isEmpty());
        QTest::keyClick(ed, Qt::Key_Escape);
    }
    {
        Editor *ed = freshTab(mw);
        ed->applyConfig();
        ed->setText(u("привет\n"));
        ed->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
        kb->setLayoutId("ru-translit");
        clicks(kb, {"AD10", "AD04", "AD08"});  // p r i
        click(kb, "enter");
        settle();
        EXPECT("Russian translit: the document's привет is offered (" + q(ed->lastCompletionList().join(' ')) + ")",
               listShown(ed) && ed->lastCompletionList().contains(u("привет")));
        QTest::keyClick(ed, Qt::Key_Escape);
    }
}

static void testNumerals(MainWindow &mw, VirtualKeyboard *kb) {
    std::printf("-- Hindi digits follow Preferences > Numbers\n");
    Config &cfg = Config::instance();
    const QString keep = cfg.uiNumerals;
    kb->setLayoutId("hi-inscript");
    cfg.uiNumerals = npNumeralsNative();
    Editor *ed = freshTab(mw);
    clicks(kb, {"AE01", "AE02"});
    EXPECT("Devanagari digits on: १२ (got " + q(ed->text()) + ")", ed->text() == u("१२"));
    cfg.uiNumerals = npNumeralsLatin();
    ed = freshTab(mw);
    clicks(kb, {"AE01", "AE02"});
    EXPECT("English numerals: 12 (got " + q(ed->text()) + ")", ed->text() == u("12"));
    kb->setLayoutId("ta-inscript");
    cfg.uiNumerals = npNumeralsNative();
    ed = freshTab(mw);
    clicks(kb, {"AE01", "AE02"});
    EXPECT("Tamil types 12 either way (got " + q(ed->text()) + ")", ed->text() == u("12"));
    cfg.uiNumerals = keep;
}

static void testFocus(MainWindow &mw, VirtualKeyboard *kb) {
    std::printf("-- the editor keeps focus\n");
    Editor *ed = freshTab(mw);
    kb->setLayoutId("hi-inscript");
    EXPECT("focus is in the editor before the click", QApplication::focusWidget() == ed);
    click(kb, "AC08");
    click(kb, "shift");
    click(kb, "AC08");
    QToolButton *mode = kb->findChild<QToolButton *>("vkbClickMode");
    if (mode) QTest::mouseClick(mode, Qt::LeftButton);
    settle();
    EXPECT("the click typed (कख: " + q(ed->text()) + ")", ed->text() == u("कख"));
    EXPECT("focus is still in the editor", QApplication::focusWidget() == ed);
    EXPECT("the main window is still the active window", QApplication::activeWindow() == &mw);
    QWidget *shell = kb->floatingWindow();
    EXPECT("the floating window never takes focus (Tool, WindowDoesNotAcceptFocus, no activation)",
           (shell->windowFlags() & Qt::WindowDoesNotAcceptFocus) &&
               (shell->windowType() == Qt::Tool) &&
               shell->testAttribute(Qt::WA_ShowWithoutActivating));
    bool noFocus = true;
    for (QWidget *w : kb->findChildren<QWidget *>())
        if (w->isVisible() && w->focusPolicy() != Qt::NoFocus) {
            noFocus = false;
            std::printf("    focusable: %s %s\n", w->metaObject()->className(), qPrintable(w->objectName()));
        }
    EXPECT("no control in the keyboard can take focus", noFocus);

    // The Find field: clicks insert into the focused line edit.
    auto *line = new QLineEdit(&mw);
    line->show();
    line->setFocus();
    settle();
    click(kb, "AC08");
    EXPECT("a focused text field gets the key (" + q(line->text()) + ")", line->text() == u("क"));
    delete line;
    ed->setFocus();
    settle();
}

static void testPhysical(MainWindow &mw, VirtualKeyboard *kb) {
    std::printf("-- physical keys by position\n");
    kb->setLayoutId("hi-inscript");
    kb->setMode(VirtualKeyboard::PhysicalMode);
    Editor *ed = freshTab(mw);
    physical(ed, 45, Qt::Key_K, "k");  // US: K -> क
    EXPECT("US layout: K types क (" + q(ed->text()) + ")", ed->text() == u("क"));
    EXPECT("the pressed key is shown", kb->pressedText().contains(u("K → क")));
    physical(ed, 24, Qt::Key_A, "a");  // AZERTY: A is where US Q is -> ौ
    EXPECT("French OS layout: the A key (US Q) types ौ (" + q(ed->text()) + ")", ed->text() == u("कौ"));
    physical(ed, 45, 0x41B, u("л"));  // Russian OS layout: Л is on K
    EXPECT("Russian OS layout: the Л key types क", ed->text() == u("कौक"));
    physical(ed, 45, Qt::Key_K, "K", Qt::ShiftModifier);
    EXPECT("Shift+K types ख", ed->text() == u("कौकख"));
    physical(ed, 0, Qt::Key_K, "k");
    EXPECT("unknown scan code: falls back to the US key (क)", ed->text() == u("कौकखक"));
    physical(ed, 22, Qt::Key_Backspace, QString());
    EXPECT("Backspace is the OS's (deletes क)", ed->text() == u("कौकख"));

    // Shortcuts are never remapped.
    physical(ed, 38, Qt::Key_A, "\x01", Qt::ControlModifier);  // Ctrl+A
    settle();
    EXPECT("Ctrl+A selects all instead of typing (" + q(ed->selectedText()) + ")",
           ed->selectedText() == u("कौकख"));
    ed->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    const QString beforeAlt = ed->text();
    physical(ed, 45, Qt::Key_K, "k", Qt::AltModifier);
    EXPECT("Alt+K is not typed through the layout (" + q(ed->text()) + ")",
           ed->text() != beforeAlt + u("क"));
    const QString before = ed->text();

    // An OS input method's commit passes through untouched.
    QInputMethodEvent ime;
    ime.setCommitString(u("漢"));
    QApplication::sendEvent(ed, &ime);
    EXPECT("an input-method commit is untouched", ed->text() == before + u("漢"));

    // Korean by position, whatever the OS layout.
    ed = freshTab(mw);
    kb->setLayoutId("ko-2set");
    for (quint32 sc : {42u, 45u, 39u}) physical(ed, sc, 0, QString());  // ㅎ ㅏ ㄴ
    kb->composer()->commitPending();
    EXPECT("Korean from scan codes: 한 (" + q(ed->text()) + ")", ed->text() == u("한"));

    // Off again: keys are the OS's.
    kb->setMode(VirtualKeyboard::ClickMode);
    ed = freshTab(mw);
    kb->setLayoutId("hi-inscript");
    physical(ed, 45, Qt::Key_K, "k");
    EXPECT("click mode leaves physical keys alone (k)", ed->text() == u("k"));
}

// ── Fields the keyboard must leave alone, or find ─────────────────────────

static QAction *act(MainWindow &mw) { return actionNamed(mw, "actionOnScreenKeyboard"); }

class AIPanelTestAccess {
public:
    static void openSettings(AIPanel *p) { p->openAiSettingsDialog(); }
};

static QLineEdit *passwordIn(QWidget *root) {
    for (QLineEdit *l : root->findChildren<QLineEdit *>())
        if (l->echoMode() == QLineEdit::Password) return l;
    return nullptr;
}

// Brings `w` on screen: its window shown and active, its stack page and tab current.
static bool focusField(QWidget *w) {
    w->window()->show();
    for (QWidget *p = w; p && !p->isWindow(); p = p->parentWidget()) {
        if (auto *st = qobject_cast<QStackedWidget *>(p->parentWidget())) st->setCurrentWidget(p);
        if (!p->isVisible() && !p->isWindow()) p->show();
    }
    QApplication::setActiveWindow(w->window());
    w->setFocus();
    settle();
    if (QApplication::focusWidget() != w)
        std::printf("    (field enabled %d visible %d, focus on %s)\n", w->isEnabled(), w->isVisible(),
                    QApplication::focusWidget() ? QApplication::focusWidget()->metaObject()->className() : "none");
    return QApplication::focusWidget() == w;
}

static void checkPassword(Editor *ed, VirtualKeyboard *kb, QLineEdit *pw, const QByteArray &name) {
    EXPECT(name + ": the password field is there and focused", pw && focusField(pw));
    if (!pw) return;
    const QString edText = ed->text();
    kb->setLayoutId("en-us");
    kb->setLayoutId("hi-inscript");  // clears "Key pressed"
    const bool im = pw->testAttribute(Qt::WA_InputMethodEnabled);
    kb->setMode(VirtualKeyboard::PhysicalMode);
    pw->clear();
    physical(pw, 38, Qt::Key_A, "a");
    physical(pw, 33, Qt::Key_P, "p");
    EXPECT(name + ": physical keys stay as the OS typed them (" + q(pw->text()) + ")", pw->text() == u("ap"));
    EXPECT(name + ": no key shown in Key pressed (" + q(kb->pressedText()) + ")", kb->pressedText().isEmpty());
    EXPECT(name + ": its input method setting is left alone", pw->testAttribute(Qt::WA_InputMethodEnabled) == im);
    kb->setMode(VirtualKeyboard::ClickMode);
    pw->clear();
    click(kb, "AC08");
    click(kb, "quick:0");
    EXPECT(name + ": clicks type nothing anywhere (field \"" + q(pw->text()) + "\")",
           pw->text().isEmpty() && ed->text() == edText && kb->pressedText().isEmpty());
}

static void testPasswords(MainWindow &mw, VirtualKeyboard *kb) {
    std::printf("-- password fields are never typed into or echoed\n");
    Editor *ed = freshTab(mw);
    ed->setText("keep");

    auto *prefs = new PreferencesDialog(&mw);
    checkPassword(ed, kb, passwordIn(prefs), "Preferences API key");
    delete prefs;

    auto *db = new DbConnectionsDialog(&mw);
    for (QComboBox *c : db->findChildren<QComboBox *>()) {  // a networked driver enables the password
        const int i = c->findText(QStringLiteral("Postgre"), Qt::MatchContains);
        if (i >= 0) c->setCurrentIndex(i);
    }
    checkPassword(ed, kb, passwordIn(db), "Database password");
    delete db;

    auto *gen = new PasswordGenPanel(&mw);
    gen->setWindowFlags(Qt::Window);
    checkPassword(ed, kb, passwordIn(gen), "SSH key passphrase");
    delete gen;

#ifndef NOTEPATRA_NO_CLOUD
    auto *ai = new AIPanel(&mw);
    ai->setWindowFlags(Qt::Window);
    bool ran = false;
    QTimer::singleShot(0, &mw, [&]() {
        auto *dlg = qobject_cast<QDialog *>(QApplication::activeModalWidget());
        if (dlg) {
            ran = true;
            checkPassword(ed, kb, passwordIn(dlg), "AI provider key");
            dlg->reject();
        }
    });
    AIPanelTestAccess::openSettings(ai);
    EXPECT("AI Settings dialog was reached", ran);
    delete ai;
#endif
    QApplication::setActiveWindow(&mw);
    ed->setFocus();
    settle();
}

static void testFindField(MainWindow &mw, VirtualKeyboard *kb) {
    std::printf("-- the Find field (an editable combo box)\n");
    Editor *ed = freshTab(mw);
    ed->setText("doc");
    actionNamed(mw, "&Find...")->trigger();
    settle();
    auto *fd = mw.findChild<FindReplaceDialog *>();
    EXPECT("Find dialog is open", fd != nullptr);
    if (!fd) return;
    QComboBox *cb = fd->findInput();
    QApplication::setActiveWindow(fd);
    cb->setFocus();
    cb->lineEdit()->clear();
    settle();
    QWidget *fw = QApplication::focusWidget();
    EXPECT("focus is in the Find box", fw == cb || fw == cb->lineEdit());
    kb->setLayoutId("hi-inscript");
    kb->setMode(VirtualKeyboard::PhysicalMode);
    physical(fw, 45, Qt::Key_K, "k");
    EXPECT("physical K types क into the Find box (" + q(cb->lineEdit()->text()) + ")",
           cb->lineEdit()->text() == u("क"));
    kb->setMode(VirtualKeyboard::ClickMode);
    cb->lineEdit()->clear();
    click(kb, "AC08");
    click(kb, "AD03");
    EXPECT("clicks type का into the Find box, not the document (box \"" + q(cb->lineEdit()->text()) +
               "\", doc \"" + q(ed->text()) + "\")",
           cb->lineEdit()->text() == u("का") && ed->text() == u("doc"));

    // Focus on something that is not a text field: nothing is typed anywhere.
    QPushButton *btn = nullptr;
    for (QPushButton *b : fd->findChildren<QPushButton *>())
        if (b->isVisible() && b->focusPolicy() != Qt::NoFocus) btn = b;
    if (btn) {
        btn->setFocus();
        settle();
        const QString box = cb->lineEdit()->text();
        click(kb, "AC08");
        EXPECT("focus on a button: a click types nowhere",
               QApplication::focusWidget() == btn && ed->text() == u("doc") && cb->lineEdit()->text() == box);
        EXPECT("... and the keyboard says why (" + q(kb->pressedText()) + ")",
               kb->pressedText() == QCoreApplication::translate("VirtualKeyboard", "Click a text field first"));
    }

    // Go To: digits stay digits, and other scripts' digits work.
    QLineEdit *go = nullptr;
    for (QLineEdit *x : fd->findChildren<QLineEdit *>())
        if (x->placeholderText() ==
            QCoreApplication::translate("FindReplaceDialog", "Enter line number or byte offset..."))
            go = x;
    EXPECT("Go To field found", go != nullptr);
    if (go) {
        kb->setMode(VirtualKeyboard::PhysicalMode);
        EXPECT("Go To field focused", focusField(go));
        go->clear();
        physical(go, 11, Qt::Key_2, "2");
        physical(go, 12, Qt::Key_3, "3");
        EXPECT("Go To: physical 2 3 stay 23 (" + q(go->text()) + ")", go->text() == u("23"));
        kb->setMode(VirtualKeyboard::ClickMode);
        QString lines;
        for (int i = 1; i <= 30; ++i) lines += QString::number(i) + "\n";
        ed->setText(lines);
        ed->setCursorPosition(0, 0);
        go->setText(u("१२"));
        QPushButton *goBtn = nullptr;
        for (QPushButton *b : fd->findChildren<QPushButton *>())
            if (b->text() == QCoreApplication::translate("FindReplaceDialog", "Go")) goBtn = b;
        if (goBtn) goBtn->click();
        int line = -1, col = -1;
        ed->getCursorPosition(&line, &col);
        EXPECT("Go To १२ goes to line 12 (" + QByteArray::number(line + 1) + ")", line == 11);
        const auto goStatus = [fd]() {
            for (QLabel *l : fd->findChildren<QLabel *>())
                if (l->text().contains(QCoreApplication::translate("FindReplaceDialog",
                                                                   "Enter a whole number of 1 or more")) &&
                    l->isVisibleTo(fd))
                    return true;
            return false;
        };
        EXPECT("no warning after a good number", !goStatus());
        for (const char *bad : {"²³", "99999999999", "12a"}) {
            ed->setCursorPosition(4, 0);
            go->setText(u(bad));
            if (goBtn) goBtn->click();
            ed->getCursorPosition(&line, &col);
            EXPECT("Go To refuses \"" + QByteArray(bad) + "\" and says so (line " +
                       QByteArray::number(line + 1) + ")",
                   line == 4 && goStatus());
        }
    }
    fd->hide();
    QApplication::setActiveWindow(&mw);
    ed->setFocus();
    settle();
}

static void testComposerScope(MainWindow &mw, VirtualKeyboard *kb) {
    std::printf("-- the composer only takes the keyboard's own keys\n");
    kb->setMode(VirtualKeyboard::ClickMode);
    Editor *ed = freshTab(mw);
    kb->setLayoutId("ko-2set");
    clicks(kb, {"AC05", "AC08"});  // ㅎ ㅏ
    EXPECT("Korean click: composing", kb->composer()->isComposing());
    physical(ed, 42, Qt::Key_G, "g");  // the real keyboard, click mode
    physical(ed, 45, Qt::Key_K, "k");
    settle();
    EXPECT("a real key commits 하 and types as usual (" + q(ed->text()) + ")", ed->text() == u("하gk"));
    // A quick key or an OS input method's text while a syllable is pending:
    // the syllable goes in first.
    ed = freshTab(mw);
    kb->setLayoutId("hi-phonetic");
    clicks(kb, {"AC08", "AD08"});  // k i
    EXPECT("Hindi phonetic: की pending", kb->composer()->isComposing());
    click(kb, "quick:0");
    settle();
    EXPECT("then quick क्ष: कीक्ष (" + q(ed->text()) + ")", ed->text() == u("कीक्ष"));
    clicks(kb, {"AC08", "AD08"});
    QInputMethodEvent ime;
    ime.setCommitString(u("漢"));
    QApplication::sendEvent(ed, &ime);
    settle();
    EXPECT("then an input-method commit: कीक्षकी漢 (" + q(ed->text()) + ")", ed->text() == u("कीक्षकी漢"));
    kb->setLayoutId("ko-2set");
    ed = freshTab(mw);
    ed->setText(u("하gk"));
    ed->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    clicks(kb, {"AC05", "AC08"});
    QPointer<TypingComposer> tc = kb->composer();
    act(mw)->trigger();  // close
    QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
    settle();
    EXPECT("closing commits the syllable (" + q(ed->text()) + ")", ed->text() == u("하gk하"));
    EXPECT("closing takes the composer off the editor", tc.isNull());
    QTest::keyClicks(ed, "gk");
    EXPECT("closed: the real keyboard types Latin (" + q(ed->text()) + ")", ed->text() == u("하gk하gk"));
    act(mw)->trigger();  // open again
    settle();
    kb->setLayoutId("hi-inscript");
}

static void testPhysicalDetails(MainWindow &mw, VirtualKeyboard *kb) {
    std::printf("-- physical mode: input method, AltGr, CapsLock, read-only\n");
    kb->setLayoutId("hi-inscript");
    Editor *ed = freshTab(mw);
    kb->setMode(VirtualKeyboard::PhysicalMode);
    settle();
    EXPECT("physical mode turns the OS input method off on the editor",
           !ed->testAttribute(Qt::WA_InputMethodEnabled));
    physical(ed, 34, Qt::Key_Dead_Circumflex, QString());  // an OS dead key on the [ key
    physical(ed, 26, Qt::Key_E, "e");
    EXPECT("an OS dead key types by its place: [ then E = डा (" + q(ed->text()) + ")", ed->text() == u("डा"));
    kb->setMode(VirtualKeyboard::ClickMode);
    EXPECT("click mode gives the input method back", ed->testAttribute(Qt::WA_InputMethodEnabled));
    kb->setMode(VirtualKeyboard::PhysicalMode);
    act(mw)->trigger();  // close in physical mode
    settle();
    EXPECT("closing gives the input method back", ed->testAttribute(Qt::WA_InputMethodEnabled));
    act(mw)->trigger();
    settle();

    // AltGr released in another application.
    ed = freshTab(mw);
    QKeyEvent altgr(QEvent::KeyPress, Qt::Key_AltGr, Qt::NoModifier, 108, 0, 0);
    QApplication::sendEvent(ed, &altgr);
    QApplicationStateChangeEvent away(Qt::ApplicationInactive);
    QApplication::sendEvent(qApp, &away);
    physical(ed, 45, Qt::Key_K, "k");
    EXPECT("AltGr let go outside the app is not stuck (" + q(ed->text()) + ")", ed->text() == u("क"));

    // CapsLock: the OS sends K without Shift.
    ed = freshTab(mw);
    kb->setLayoutId("ru");
    physical(ed, 45, Qt::Key_K, "K");
    physical(ed, 45, Qt::Key_K, "k", Qt::ShiftModifier);
    physical(ed, 45, Qt::Key_K, "k");
    EXPECT("CapsLock: Л, Shift+CapsLock: л, then л (" + q(ed->text()) + ")", ed->text() == u("Ллл"));

    // Read-only: keys pass through to the widget.
    kb->setLayoutId("hi-inscript");
    auto *ro = new QPlainTextEdit(&mw);
    ro->setReadOnly(true);
    ro->show();
    ro->setFocus();
    settle();
    int seen = 0;
    struct Count : QObject {
        int *n;
        explicit Count(int *c) : n(c) {}
        bool eventFilter(QObject *, QEvent *e) override {
            if (e->type() == QEvent::KeyPress) ++*n;
            return false;
        }
    } counter(&seen);
    ro->installEventFilter(&counter);
    physical(ro, 45, Qt::Key_K, "k");
    EXPECT("read-only: the key reaches the widget (Ctrl+C, arrows keep working)", seen == 1);
    ro->removeEventFilter(&counter);
    delete ro;

    // Switching mode drops a pending dead key and the latches.
    kb->setMode(VirtualKeyboard::ClickMode);
    kb->setLayoutId("fr-azerty");
    click(kb, "AD11");
    click(kb, "shift");
    kb->setMode(VirtualKeyboard::PhysicalMode);
    EXPECT("mode switch clears the dead key and Shift", kb->pendingDead().isEmpty() && !kb->shiftLatched());
    kb->setMode(VirtualKeyboard::ClickMode);
    kb->setLayoutId("hi-inscript");
    ed->setFocus();
    settle();
}

static void testDocked(MainWindow &mw, VirtualKeyboard *kb) {
    std::printf("-- docked: Float in the header, room for the editor\n");
    const QSize keep = mw.size();
    mw.resize(1000, 560);
    settle();
    kb->setDocked(true);
    settle();
    QWidget *bar = kb->findChild<QWidget *>("vkbDragBar");
    QWidget *dockBtn = kb->findChild<QWidget *>("vkbDockButton");
    QWidget *close = kb->findChild<QWidget *>("vkbClose");
    const int dy = qAbs(dockBtn->mapTo(kb, dockBtn->rect().center()).y() - close->mapTo(kb, close->rect().center()).y());
    EXPECT("docked: no drag bar; Float is on the Close row",
           !bar->isVisible() && dockBtn->isVisible() && dy <= 4);
    EXPECT("docked: at most 40 % of the window (" + QByteArray::number(kb->dock()->height()) + " of " +
               QByteArray::number(mw.height()) + ")",
           kb->dock()->height() <= mw.height() * 2 / 5 + 2);
    // No font (Qt offscreen on Windows): "← Backspace" in boxes one em wide cannot fit.
    const bool fonts = !noRealFonts();
    if (!fonts) std::printf("    (no fonts in this platform plugin: clipping not checked)\n");
    QStringList clipped = kb->clippedKeys();
    EXPECT("docked: legends still fit (" + q(clipped.mid(0, 4).join(' ')) + ")", !fonts || clipped.isEmpty());
    // A small window (1366x768 at 150 %): small keys drop their corner labels, main stays readable.
    mw.resize(911, 512);
    settle();
    kb->setDocked(false);
    kb->setDocked(true);
    settle();
    for (const char *id : {"hi-inscript", "ta-inscript", "ml-inscript", "ko-2set"}) {
        kb->setLayoutId(id);
        clipped = kb->clippedKeys();
        EXPECT(QByteArray(id) + " small dock: main legend " + QByteArray::number(kb->mainFontPixelSize()) +
                   " px, nothing clipped (" + q(clipped.mid(0, 4).join(' ')) + ")",
               kb->mainFontPixelSize() >= 13 && (!fonts || clipped.isEmpty()));
    }
    kb->setLayoutId("hi-inscript");
    kb->setDocked(false);
    settle();
    EXPECT("floating: the drag bar holds Dock at bottom again",
           bar->isVisible() && dockBtn->parentWidget() == bar);
    mw.resize(keep);
    settle();
}

static void testWindow(MainWindow &mw, VirtualKeyboard *kb) {
    std::printf("-- window: clamp, dock, opacity\n");
    const QRect screen(0, 0, 1600, 900);
    const QRect off = VirtualKeyboard::clampToScreens(QRect(-5000, 3000, 900, 380), {screen}, screen);
    EXPECT("an off-screen rect comes back visible",
           screen.intersected(off).width() >= 100 && screen.intersected(off).height() >= 100);
    const QRect on = VirtualKeyboard::clampToScreens(QRect(100, 120, 900, 380), {screen}, screen);
    EXPECT("an on-screen rect is kept", on == QRect(100, 120, 900, 380));
    const QRect edge = VirtualKeyboard::clampToScreens(QRect(1550, 100, 900, 380), {screen}, screen);
    EXPECT("50 px on screen is not enough", edge != QRect(1550, 100, 900, 380));
    const QRect second(1600, 0, 1280, 1024);
    EXPECT("a top bar across the seam of two screens is kept",
           VirtualKeyboard::clampToScreens(QRect(1200, 200, 900, 380), {screen, QRect(1600, 0, 1280, 1024)},
                                           screen) == QRect(1200, 200, 900, 380));
    EXPECT("a rect on the second screen is kept",
           VirtualKeyboard::clampToScreens(QRect(1800, 200, 900, 380), {screen, second}, screen) ==
               QRect(1800, 200, 900, 380));
    const QRect strip = [](const QRect &r) { return QRect(r.x(), r.y(), r.width(), 96); }(
        VirtualKeyboard::clampToScreens(QRect(100, -280, 900, 380), {screen}, screen));
    EXPECT("a rect whose top bar is above the screen comes down: bar fully on screen (y " +
               QByteArray::number(strip.y()) + ")",
           screen.contains(strip));
    const QRect left = VirtualKeyboard::clampToScreens(QRect(-790, 100, 900, 380), {screen}, screen);
    EXPECT("110 px on screen at the left: moved so Dock and Close are reachable (x " +
               QByteArray::number(left.x()) + ")",
           screen.contains(QRect(left.x(), left.y(), left.width(), 96)) && left.y() == 100);
    const QRect none = VirtualKeyboard::clampToScreens(QRect(), {screen}, screen);
    EXPECT("never placed: low and centred on the primary screen",
           screen.contains(none) && none.center().x() == screen.center().x());

    // Restored from a saved off-screen position.
    kb->dismiss();
    Config &cfg = Config::instance();
    cfg.vkbX = -9000;
    cfg.vkbY = -9000;
    cfg.vkbW = 900;
    cfg.vkbH = 380;
    cfg.vkbDocked = false;
    auto *fresh = new VirtualKeyboard(&mw);
    fresh->open();
    settle();
    const QRect avail = QGuiApplication::primaryScreen()->availableGeometry();
    const QRect g = fresh->floatingWindow()->geometry();
    EXPECT("a saved off-screen window opens on screen (" + QByteArray::number(g.x()) + "," +
               QByteArray::number(g.y()) + ")",
           avail.intersected(g).width() >= 100 && avail.intersected(g).height() >= 100);
    fresh->dismiss();

    kb->open();
    settle();
    QToolButton *dockBtn = kb->findChild<QToolButton *>("vkbDockButton");
    QTest::mouseClick(dockBtn, Qt::LeftButton);
    settle();
    EXPECT("Dock at bottom: in the dock, the window hidden",
           kb->isDocked() && kb->dock()->isVisible() && kb->dock()->widget() == kb &&
               !kb->floatingWindow()->isVisible() && mw.dockWidgetArea(kb->dock()) == Qt::BottomDockWidgetArea);
    Editor *ed = freshTab(mw);
    click(kb, "AC08");
    EXPECT("docked keys type (" + q(ed->text()) + ")", ed->text() == u("क") && QApplication::focusWidget() == ed);
    QTest::mouseClick(dockBtn, Qt::LeftButton);
    settle();
    EXPECT("Float: back in its own window",
           !kb->isDocked() && !kb->dock()->isVisible() && kb->floatingWindow()->isVisible() &&
               kb->parentWidget() == kb->floatingWindow());
    kb->floatingWindow()->setGeometry(40, 60, 720, 400);
    settle();

    // Transparency, remembered.
    QToolButton *trans = kb->findChild<QToolButton *>("vkbTransparentButton");
    QTest::mouseClick(trans, Qt::LeftButton);
    kb->findChild<QSlider *>("vkbOpacitySlider")->setValue(60);
    settle();
    EXPECT("transparent at 60 %", kb->isTransparent() && qAbs(kb->floatingWindow()->windowOpacity() - 0.6) < 0.01);
    kb->setDocked(true);
    EXPECT("docked keyboards are opaque", qAbs(kb->floatingWindow()->windowOpacity() - 1.0) < 0.01);
    kb->setDocked(false);
    kb->setLayoutId("ta-inscript");
    const QRect placed = kb->floatingWindow()->geometry();
    kb->dismiss();
    cfg.vkbOpacity = 0;
    cfg.vkbTransparent = false;
    cfg.vkbLayout.clear();
    cfg.vkbW = 0;
    cfg.load();
    std::printf("    saved: opacity %d transparent %d layout %s docked %d rect %d,%d %dx%d\n", cfg.vkbOpacity,
                cfg.vkbTransparent, qPrintable(cfg.vkbLayout), cfg.vkbDocked, cfg.vkbX, cfg.vkbY, cfg.vkbW,
                cfg.vkbH);
    EXPECT("saved: opacity 60, transparent, Tamil, floating, rect",
           cfg.vkbOpacity == 60 && cfg.vkbTransparent && cfg.vkbLayout == u("ta-inscript") && !cfg.vkbDocked &&
               QRect(cfg.vkbX, cfg.vkbY, cfg.vkbW, cfg.vkbH) == placed);
    auto *again = new VirtualKeyboard(&mw);
    EXPECT("a new keyboard starts transparent at 60 % with Tamil",
           again->isTransparent() && again->opacityPercent() == 60 && again->layoutId() == u("ta-inscript"));
    kb->open();
    settle();
}

// The chosen mode is drawn in the brand accent, so the theme reached the header.
static bool modeDrawnInAccent(VirtualKeyboard *kb) {
    QToolButton *b = kb->findChild<QToolButton *>("vkbClickMode");
    if (!b || !b->isChecked()) return false;
    const QImage img = b->grab().toImage();
    const QColor c = img.pixelColor(img.width() / 2, 3 * img.height() / 4);
    const QColor want(0xCC, 0x78, 0x5C);
    std::printf("    mode button pixel %s\n", qPrintable(c.name()));
    return qAbs(c.red() - want.red()) < 40 && qAbs(c.green() - want.green()) < 40 &&
           qAbs(c.blue() - want.blue()) < 40;
}

static void testTheme(VirtualKeyboard *kb) {
    std::printf("-- the header is themed, floating and docked\n");
    kb->setMode(VirtualKeyboard::ClickMode);
    kb->setDocked(false);
    settle();
    EXPECT("floating: the chosen mode is drawn in the accent", modeDrawnInAccent(kb));
    kb->setDocked(true);
    settle();
    EXPECT("docked: the chosen mode is drawn in the accent", modeDrawnInAccent(kb));
    kb->setDocked(false);
    settle();
    EXPECT("floating again: the chosen mode is drawn in the accent", modeDrawnInAccent(kb));
}

static void testLegends(VirtualKeyboard *kb) {
    std::printf("-- legends fit their keys\n");
    const QSize sizes[] = {QSize(980, 420), QSize(700, 320)};
    for (const QSize &s : sizes) {
        kb->floatingWindow()->resize(s);
        settle();
        QStringList clipped;
        for (const QString &id : Vk::layoutIds()) {
            kb->setLayoutId(id);
            for (const QString &c : kb->clippedKeys()) clipped << id + ":" + c;
        }
        EXPECT("no clipped legend at " + QByteArray::number(s.width()) + "x" + QByteArray::number(s.height()) +
                   (clipped.isEmpty() ? QByteArray() : " " + q(clipped.mid(0, 6).join(' '))),
               clipped.isEmpty());
        if (s.width() == 980)
            EXPECT("main legends are at least 14 px (" + QByteArray::number(kb->mainFontPixelSize()) + ")",
                   kb->mainFontPixelSize() >= 14);
    }
    kb->setLayoutId("hi-inscript");
}

int main(int argc, char *argv[]) {
    QTemporaryDir cfg;
    qputenv("HOME", cfg.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", cfg.path().toUtf8());
    qputenv("XDG_DATA_HOME", cfg.path().toUtf8());
    qputenv("XDG_CACHE_HOME", cfg.path().toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", cfg.path().toUtf8());
    qputenv("USERPROFILE", cfg.path().toUtf8());
#endif
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM")) qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("NOTEPATRA_NO_UPDATE_CHECK", "1");
    setvbuf(stdout, nullptr, _IONBF, 0);
    QApplication app(argc, argv);

    testTables();
    testEngine();
    testScanCodes();

    // Physical keys type Latin in every UI language: a Hindi interface would
    // otherwise turn phonetic typing on by itself in text (test_typing_auto).
    Config::instance().typingAuto = 0;
    MainWindow mw;
    mw.resize(1200, 800);
    mw.show();
    QApplication::setActiveWindow(&mw);
    settle();
    QAction *act = actionNamed(mw, "actionOnScreenKeyboard");
    EXPECT("Tools > On-Screen Keyboard exists, Ctrl+Alt+K", act && act->shortcut() == QKeySequence("Ctrl+Alt+K"));
    if (!act) return 1;
    freshTab(mw);
    act->trigger();
    settle();
    VirtualKeyboard *kb = mw.onScreenKeyboard();
    EXPECT("the action opens the keyboard", kb && kb->isOpen() && kb->floatingWindow()->isVisible() &&
                                                act->isChecked());
    if (!kb) return 1;

    testTheme(kb);
    testClicks(mw, kb);
    testComposeSuggestions(mw, kb);
    testNumerals(mw, kb);
    testFocus(mw, kb);
    testPhysical(mw, kb);
    testPasswords(mw, kb);
    testFindField(mw, kb);
    testComposerScope(mw, kb);
    testPhysicalDetails(mw, kb);
    testDocked(mw, kb);
    testWindow(mw, kb);
    testLegends(kb);

    act->trigger();
    settle();
    EXPECT("the action closes it again", !kb->isOpen() && !act->isChecked());

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
