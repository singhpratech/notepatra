// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_emoji_picker — v0.1.139 character insertion.
//
//   E1  table: loads, every entry is one grapheme cluster, no duplicate
//       within a section or among the emoji, all nine emoji sections and the
//       character subsets present, flags (India, England), skin tones built
//       right (one person, FE0F dropped, two people), names and keywords.
//   E2  search: "fire" finds the fire emoji first, "rupee" finds the rupee
//       sign, every word must match; a Characters pack adds Hindi and
//       Japanese names (the on-demand interface; Lite ships none).
//   E3  rendering: each grid cell draws ink and, with a colour emoji font
//       installed, not the missing-glyph box.
//   E4  Alt+X: hex (bare and U+) to the character and back, astral,
//       a hex run longer than six digits, selection, refusals with a status
//       message (surrogate, noncharacter, NUL, out of range), one undo step
//       each, the real key through the window shortcut.
//   E5  picker: opens from the menu and from Ctrl+Shift+; near the caret, search +
//       Enter inserts and closes, one undo step, every caret gets it,
//       Shift+Enter and Shift+click keep it open, a plain click closes it,
//       categories (list and Ctrl+PgDown), Characters subsets, skin tone
//       (display, insert, saved), Recent (newest first, bounded, saved and
//       reloaded), keyboard only, Esc, read-only refusal, theme colours.
//   E6  editor right-click menu: Emoji & Symbols after Paste, unique
//       mnemonic, opens the picker, disabled when read-only.
//
// Real MainWindow, offscreen, isolated HOME/XDG (+APPDATA/USERPROFILE on
// Windows), no network, no model.

#include "aipanel.h"
#include "config.h"
#include "editor.h"
#include "emoji_data.h"
#include "emoji_picker.h"
#include "fileexplorer.h"
#include "findreplace.h"
#include "fonts.h"
#include "grapheme.h"
#include "mainwindow.h"
#include "shortcut_hints.h"
#include "tabmanager.h"
#include "theme_detect.h"
#include "unicode_hex.h"

#include <QAction>
#include <QApplication>
#include <QComboBox>
#include <QContextMenuEvent>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QHash>
#include <QImage>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPlainTextEdit>
#include <QMenu>
#include <QPainter>
#include <QFontDatabase>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QScreen>
#include <QSet>
#include <QSpinBox>
#include <QTabBar>
#include <QTextCursor>
#include <QStandardPaths>
#include <QStatusBar>
#include <QTemporaryDir>
#include <QTest>
#include <QThread>
#include <QTranslator>
#include <QTimer>
#include <QToolButton>

#include <Qsci/qsciscintilla.h>

#include <cstdio>
#include <functional>

#ifdef Q_OS_MACOS
// QtGui exports it without a header. Qt turns mnemonics off on macOS; E6
// turns them on to press the menu item's letter as on Linux and Windows.
void qt_set_sequence_auto_mnemonic(bool b);
#endif

// Qt's offscreen plugin on Windows reads fonts only from QT_QPA_FONTDIR (or Qt's lib/fonts),
// not C:\Windows\Fonts: on a CI runner it has no font at all, and every glyph is an empty
// box one em wide. (On Linux the same plugin then lists only generic names.)
static bool noRealFonts() {
    for (const QString &f : QFontDatabase().families())
        if (!notepatraIsGenericFamily(f)) return false;
    return true;
}

static int g_pass = 0, g_fail = 0;
#define EXPECT(label, cond) \
    do { if (cond) { ++g_pass; std::printf("  [PASS] %s\n", label); } \
         else      { ++g_fail; std::printf("  [FAIL] %s\n", label); } \
         std::fflush(stdout); } while (0)

namespace {

// Alt+X refusals in the UI language: Editor's source text, %1 = the code point.
const char kSurrogate[] = "%1 is a surrogate code point, not a character.";
const char kNonChar[] = "%1 is a noncharacter and cannot be inserted.";
const char kNul[] = "U+0000 (NUL) cannot be inserted.";
const char kControl[] = "%1 is a control character and is not inserted this way.";
const char kRange[] = "Unicode ends at U+10FFFF.";
const char kUnassigned[] = "%1 is not an assigned character.";
QString refusal(const char *text, uint cp) {
    const QString t = QCoreApplication::translate("Editor", text);
    return t.contains(QLatin1String("%1")) ? t.arg(NpUnicodeHex::label(cp)) : t;
}

void pump(int ms) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        QApplication::processEvents(QEventLoop::AllEvents, 10);
        QThread::msleep(2);
    }
}

QString cps(const QVector<uint> &v) { return QString::fromUcs4(v.constData(), v.size()); }

const QString kFire = cps({0x1F525});
const QString kGrin = cps({0x1F600});
const QString kWave = cps({0x1F44B});
const QString kIndia = cps({0x1F1EE, 0x1F1F3});
const QString kRupee = cps({0x20B9});
const QString kOm = cps({0x0950});

// The Unicode toggle's real key: Alt+X, on macOS Cmd+Option+X (Option+X
// types a character there). Qt::ControlModifier is Cmd on macOS.
void pressUnicodeToggle(QWidget *w) {
    const int k = Shortcuts::unicodeToggle()[0];
    QTest::keyClick(w, Qt::Key(k & ~Qt::KeyboardModifierMask),
                    Qt::KeyboardModifiers(k & Qt::KeyboardModifierMask));
}

QAction *actionNamed(MainWindow *mw, const char *name) {
    return mw->findChild<QAction *>(QString::fromLatin1(name));
}

EmojiPicker *visiblePicker(MainWindow *mw) {
    for (EmojiPicker *p : mw->findChildren<EmojiPicker *>())
        if (p->isVisible()) return p;
    return nullptr;
}

int rowOf(QListWidget *grid, const QString &text) {
    for (int i = 0; i < grid->count(); ++i)
        if (grid->item(i)->data(EmojiPicker::InsertRole).toString() == text) return i;
    return -1;
}

void clickRow(QListWidget *grid, int row, Qt::KeyboardModifiers mods = Qt::NoModifier) {
    grid->scrollToItem(grid->item(row));
    const QPoint at = grid->visualItemRect(grid->item(row)).center();
    QTest::mouseClick(grid->viewport(), Qt::LeftButton, mods, at);
}

void reset(Editor *e, const QString &text) {
    e->setText(text);
    e->SendScintilla(QsciScintillaBase::SCI_EMPTYUNDOBUFFER);
    e->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
}

// ── E1 ────────────────────────────────────────────────────────────────
void testTable() {
    std::printf("\nE1 table\n");
    const EmojiCatalog &cat = EmojiCatalog::instance();
    const auto &es = cat.entries();
    std::printf("     %d entries\n", int(es.size()));
    EXPECT("table loads from the resource", es.size() > 2000);
    int notOne = 0, emptyName = 0;
    QSet<QString> emoji;
    int emojiDup = 0, sectionDup = 0;
    for (const QString &s : cat.sections()) {
        QSet<QString> seen;
        for (int i : cat.section(s)) {
            const EmojiEntry &e = es.at(i);
            if (e.text.isEmpty() || Grapheme::clusterEnd(e.text, 0) != e.text.size()) {
                ++notOne;
                std::printf("     not one cluster: %s (%s)\n",
                            qPrintable(NpUnicodeHex::labels(e.text)), qPrintable(e.name));
            }
            if (e.name.isEmpty()) ++emptyName;
            if (seen.contains(e.text)) ++sectionDup;
            seen.insert(e.text);
            if (!s.startsWith(QLatin1String("chars:"))) {
                if (emoji.contains(e.text)) ++emojiDup;
                emoji.insert(e.text);
            }
        }
    }
    EXPECT("every entry is one grapheme cluster", notOne == 0);
    EXPECT("every entry has a name", emptyName == 0);
    EXPECT("no duplicate within a section", sectionDup == 0);
    EXPECT("no duplicate among the emoji", emojiDup == 0);
    const QStringList want = {"smileys", "people", "nature", "food", "travel", "activities",
                              "objects", "symbols", "flags", "chars:typography", "chars:spaces",
                              "chars:arrows", "chars:math", "chars:currency", "chars:devanagari",
                              "chars:box", "chars:shapes"};
    bool allSections = true;
    for (const QString &s : want) allSections = allSections && !cat.section(s).isEmpty();
    EXPECT("all emoji sections and character subsets present", allSections);
    EXPECT("flags: at least 250", cat.section("flags").size() >= 250);
    const int india = cat.find(kIndia);
    EXPECT("flag of India present, named", india >= 0 && es.at(india).name == "flag: India" &&
                                               es.at(india).section == "flags");
    const QString england = cps({0x1F3F4, 0xE0067, 0xE0062, 0xE0065, 0xE006E, 0xE0067, 0xE007F});
    EXPECT("tag-sequence flag (England) present", cat.find(england) >= 0);
    const int fire = cat.find(kFire);
    EXPECT("fire: name and keywords", fire >= 0 && es.at(fire).name == "fire" &&
                                          es.at(fire).keywords.contains("flame"));
    // Skin tones.
    const int wave = cat.find(kWave);
    EXPECT("waving hand takes a tone", wave >= 0 && !es.at(wave).toneAt.isEmpty());
    EXPECT("waving hand, medium tone",
           wave >= 0 && EmojiCatalog::withTone(es.at(wave), 3) == cps({0x1F44B, 0x1F3FD}));
    EXPECT("tone 0 leaves it as it is",
           wave >= 0 && EmojiCatalog::withTone(es.at(wave), 0) == kWave);
    const int up = cat.find(cps({0x261D, 0xFE0F}));
    EXPECT("index pointing up: FE0F dropped before the tone",
           up >= 0 && EmojiCatalog::withTone(es.at(up), 1) == cps({0x261D, 0x1F3FB}));
    const int hands = cat.find(cps({0x1F9D1, 0x200D, 0x1F91D, 0x200D, 0x1F9D1}));
    EXPECT("people holding hands: both people toned, not the hands",
           hands >= 0 && EmojiCatalog::withTone(es.at(hands), 2) ==
                             cps({0x1F9D1, 0x1F3FC, 0x200D, 0x1F91D, 0x200D, 0x1F9D1, 0x1F3FC}));
    EXPECT("a toned emoji finds its base",
           wave >= 0 && cat.find(cps({0x1F44B, 0x1F3FF})) == wave);
    const int grin = cat.find(kGrin);
    EXPECT("grinning face takes no tone", grin >= 0 && es.at(grin).toneAt.isEmpty() &&
                                              EmojiCatalog::withTone(es.at(grin), 4) == kGrin);
    int toned = 0;
    for (const EmojiEntry &e : es) toned += e.toneAt.isEmpty() ? 0 : 1;
    EXPECT("about 300 entries take a tone", toned > 250 && toned < 400);
    // Characters.
    auto inSection = [&](const QString &s, const QString &t) {
        for (int i : cat.section(s))
            if (es.at(i).text == t) return true;
        return false;
    };
    EXPECT("rupee sign in Currency and in Devanagari",
           inSection("chars:currency", kRupee) && inSection("chars:devanagari", kRupee));
    EXPECT("om, danda, double danda in Devanagari",
           inSection("chars:devanagari", kOm) && inSection("chars:devanagari", cps({0x964})) &&
               inSection("chars:devanagari", cps({0x965})));
    EXPECT("typographic quotes and dashes",
           inSection("chars:typography", cps({0x201C})) &&
               inSection("chars:typography", cps({0x2014})));
    EXPECT("arrows, math, box drawing",
           inSection("chars:arrows", cps({0x2192})) && inSection("chars:math", cps({0x2260})) &&
               inSection("chars:box", cps({0x250C})));
    EXPECT("ZWJ and ZWNJ in Spaces and joiners",
           inSection("chars:spaces", cps({0x200D})) && inSection("chars:spaces", cps({0x200C})));
    // Its line starts with '#' like a comment.
    EXPECT("keycap # is an entry, not a comment",
           cat.find(cps({0x23, 0xFE0F, 0x20E3})) >= 0 && inSection("symbols", cps({0x23, 0xFE0F, 0x20E3})));
    // A Windows checkout (git autocrlf) ends the table's lines in CRLF.
    QFile res(":/emoji/emoji_table.txt");
    EmojiCatalog crlf;
    bool same = res.open(QIODevice::ReadOnly) &&
                crlf.load(res.readAll().replace("\r\n", "\n").replace("\n", "\r\n")) &&
                crlf.sections() == cat.sections() && crlf.entries().size() == es.size();
    for (int i = 0; same && i < es.size(); ++i) {
        const EmojiEntry &a = es.at(i), &b = crlf.entries().at(i);
        same = a.text == b.text && a.name == b.name && a.keywords == b.keywords &&
               a.section == b.section && a.toneAt == b.toneAt;
    }
    EXPECT("a CRLF table reads the same: sections, names, keywords, tones", same);
}

// ── E2 ────────────────────────────────────────────────────────────────
void testSearch() {
    std::printf("\nE2 search\n");
    EmojiCatalog &cat = EmojiCatalog::mutableInstance();
    const auto &es = cat.entries();
    QVector<int> r = cat.search("fire");
    EXPECT("\"fire\" finds the fire emoji first", !r.isEmpty() && es.at(r.first()).text == kFire);
    r = cat.search("FIRE");
    EXPECT("search ignores case", !r.isEmpty() && es.at(r.first()).text == kFire);
    r = cat.search("rupee");
    bool rupee = false;
    for (int i : r) rupee = rupee || es.at(i).text == kRupee;
    EXPECT("\"rupee\" finds the rupee sign", rupee);
    r = cat.search("flag ind");
    bool india = false;
    for (int i : r) india = india || es.at(i).text == kIndia;
    EXPECT("\"flag ind\" finds the flag of India", india);
    r = cat.search("fire zebra");
    EXPECT("every word must match", r.isEmpty());
    r = cat.search("flame");
    bool byKeyword = false;
    for (int i : r) byKeyword = byKeyword || es.at(i).text == kFire;
    EXPECT("a keyword finds it (flame)", byKeyword);
    EXPECT("Hindi query finds nothing without a pack", cat.search(QString::fromUtf8("आग")).isEmpty());
    // Characters pack: "<text>\t<name>\t<kw|kw>".
    const QByteArray pack = (kFire + QString::fromUtf8("\tआग\tलौ|ज्वाला\n") + kOm +
                             QString::fromUtf8("\tओम\t\n") + cps({0x1F3E0}) +
                             QString::fromUtf8("\t家\tいえ|ホーム\n"))
                                .toUtf8();
    EXPECT("pack lines matched by text", cat.loadLocalizedPack(pack) == 3);
    r = cat.search(QString::fromUtf8("आग"));
    EXPECT("pack: Hindi name finds fire", !r.isEmpty() && es.at(r.first()).text == kFire);
    r = cat.search(QString::fromUtf8("ज्वाला"));
    EXPECT("pack: Hindi keyword finds fire", !r.isEmpty() && es.at(r.first()).text == kFire);
    r = cat.search(QString::fromUtf8("ホー"));
    EXPECT("pack: Japanese keyword (no spaces) finds house",
           !r.isEmpty() && es.at(r.first()).text == cps({0x1F3E0}));
    r = cat.search("fire");
    EXPECT("pack: English still works", !r.isEmpty() && es.at(r.first()).text == kFire);
    // Installed-pack path: <AppData>/packs/characters-<lang>.txt.
    const QString path = EmojiCatalog::packPath("hi");
    QDir().mkpath(QFileInfo(path).path());
    {
        QFile f(path);
        f.open(QIODevice::WriteOnly);
        f.write((kGrin + QString::fromUtf8("\tमुस्कुराता चेहरा\t\n")).toUtf8());
    }
    EXPECT("loadInstalledPack reads <AppData>/packs/characters-hi.txt",
           cat.loadInstalledPack("hi") && es.at(cat.find(kGrin)).localName ==
                                              QString::fromUtf8("मुस्कुराता चेहरा"));
    {
        // Saved in Notepad: CRLF, no keywords column.
        QFile f(path);
        f.open(QIODevice::WriteOnly);
        f.write((kGrin + QString::fromUtf8("\tमुस्कान\r\n")).toUtf8());
    }
    EXPECT("a CRLF pack: the name has no CR",
           cat.loadInstalledPack("hi") && es.at(cat.find(kGrin)).localName == QString::fromUtf8("मुस्कान"));
    EXPECT("English needs no pack", !cat.loadInstalledPack("en"));
    QFile::remove(path);
    QFile res(":/emoji/emoji_table.txt");
    EXPECT("reloading the table drops the pack names",
           res.open(QIODevice::ReadOnly) && cat.load(res.readAll()) &&
               es.at(cat.find(kFire)).localName.isEmpty());

    // Ranking: the everyday emoji for a word comes first.
    auto bare = [](const QString &t) { return QString(t).remove(QChar(0xFE0F)); };
    auto top = [&](const char *q, int n) {
        QStringList out;
        for (int i : cat.search(QString::fromLatin1(q), n)) out << bare(es.at(i).text);
        return out;
    };
    // QVector, not std::initializer_list: a stored initializer_list outlives
    // its array, so the wanted list read freed stack (garbage on macOS).
    struct Rank { const char *query; QVector<QVector<uint>> first; };
    const QVector<Rank> ranks = {
        {"heart", {{0x2764}}},
        {"smile", {{0x263A}, {0x1F642}, {0x1F604}, {0x1F600}, {0x1F60A}}},
        {"fire", {{0x1F525}}},
        {"india", {{0x1F1EE, 0x1F1F3}}},
        {"rupee", {{0x20B9}}},
        {"check", {{0x2714}, {0x2705}, {0x2713}}},
        {"thumbs", {{0x1F44D}}},
        {"ok", {{0x1F44C}}},
        {"star", {{0x2B50}}},
        {"tick", {{0x2714}, {0x2705}, {0x2611}}},
        {"sad", {{0x1F622}, {0x1F61E}, {0x2639}, {0x1F614}, {0x1F641}, {0x1F625}, {0x1F62D}}},
        {"laugh", {{0x1F602}, {0x1F923}, {0x1F606}, {0x1F604}}},
        {"cry", {{0x1F622}, {0x1F62D}, {0x1F63F}}},
    };
    for (const Rank &rk : ranks) {
        const QStringList got = top(rk.query, 5);
        QStringList want;
        for (const auto &list : rk.first) want << cps(list);
        std::printf("     %-7s %s\n", rk.query, qPrintable(got.join(QLatin1Char(' '))));
        const QString label = QStringLiteral("\"%1\" ranks %2 first").arg(rk.query, want.join(QLatin1Char('/')));
        EXPECT(qPrintable(label), !got.isEmpty() && want.contains(got.first()));
    }
    EXPECT("\"smile\": the wry cat is not first", top("smile", 1) != QStringList{cps({0x1F63C})});
    const QStringList tick = top("tick", 3);
    EXPECT("\"tick\": tickets are not in the top three",
           !tick.contains(cps({0x1F39F})) && !tick.contains(cps({0x1F3AB})));
    const QStringList cry = top("cry", 3);
    EXPECT("\"cry\": crying and loudly crying faces in the top three",
           cry.contains(cps({0x1F622})) && cry.contains(cps({0x1F62D})));
    EXPECT("\"smiling\" and \"smile\" find the same faces (stems)",
           top("smiling", 300).toSet().contains(cps({0x1F642})) &&
               top("smile", 300).toSet().contains(cps({0x1F642})));
}

// ── E3 ────────────────────────────────────────────────────────────────
QImage render(const QString &text, const QFont &font) {
    QImage img(56, 56, QImage::Format_ARGB32_Premultiplied);
    img.fill(Qt::white);
    QPainter p(&img);
    p.setFont(font);
    p.setPen(Qt::black);
    p.drawText(img.rect(), Qt::AlignCenter, text);
    return img;
}

void testRendering(EmojiPicker *picker) {
    std::printf("\nE3 rendering\n");
    const bool colour = !notepatraInstalledColorEmojiFamily().isEmpty();
    std::printf("     colour emoji font: %s\n",
                colour ? qPrintable(notepatraInstalledColorEmojiFamily()) : "(none)");
    QImage blank(56, 56, QImage::Format_ARGB32_Premultiplied);
    blank.fill(Qt::white);
    int cells = 0, empty = 0, tofu = 0, emojiCells = 0;
    const QStringList cats = {"smileys", "people", "nature", "food", "travel", "activities",
                              "objects", "symbols", "flags"};
    for (const QString &c : cats) {
        picker->showCategory(c);
        QListWidget *g = picker->grid();
        for (int i = 0; i < g->count(); ++i) {
            const QFont f = g->item(i)->data(Qt::FontRole).value<QFont>();
            const QImage img = render(g->item(i)->text(), f);
            ++cells;
            ++emojiCells;
            if (img == blank) ++empty;
            static QHash<QString, QImage> tofuFor;
            if (!tofuFor.contains(f.toString())) tofuFor.insert(f.toString(), render(cps({0x10FFFD}), f));
            if (colour && img == tofuFor.value(f.toString())) ++tofu;
        }
    }
    picker->showCategory("chars");
    QComboBox *subset = picker->subsetBox();
    for (int s = 0; s < subset->count(); ++s) {
        subset->setCurrentIndex(s);
        if (subset->itemData(s).toString() == "chars:spaces") continue;  // invisible on purpose
        QListWidget *g = picker->grid();
        for (int i = 0; i < g->count(); ++i) {
            ++cells;
            if (render(g->item(i)->text(), g->item(i)->data(Qt::FontRole).value<QFont>()) == blank)
                ++empty;
        }
    }
    std::printf("     %d cells, %d draw nothing, %d draw the missing-glyph box\n", cells, empty, tofu);
    // No font (Qt offscreen on Windows): nothing draws ink. The real Windows plugin has fonts.
    if (noRealFonts()) {
        std::printf("     (no fonts in this platform plugin: ink not checked)\n");
        EXPECT("the table fills the cells", cells > 2000);
    } else {
        EXPECT("every visible cell draws ink", cells > 2000 && empty == 0);
    }
    if (colour)
        EXPECT("colour font: under 5% of emoji are missing-glyph boxes", tofu * 20 < emojiCells);
    QFont mono(QStringLiteral("DejaVu Sans"));
    mono.setStyleStrategy(QFont::NoFontMerging);
    mono.setPixelSize(26);
    EXPECT("a font without colour emoji is not taken for one", !EmojiPicker::drawsColourEmoji(mono));
    if (colour)
        EXPECT("the colour emoji font draws in colour",
               EmojiPicker::drawsColourEmoji(picker->glyphFont(true)));
    EXPECT("the colour font note shows exactly when emoji draw without colour",
           picker->fontNote()->isHidden() == EmojiPicker::drawsColourEmoji(picker->glyphFont(true)));
    // Emoji and characters differ in size; in families only when a colour font leads one.
    EXPECT("glyph fonts are cached per kind",
           picker->glyphFont(true) == picker->glyphFont(true) &&
               picker->glyphFont(true).pixelSize() != picker->glyphFont(false).pixelSize() &&
               (!colour || picker->glyphFont(true).families() != picker->glyphFont(false).families()));
}

// ── E4 ────────────────────────────────────────────────────────────────
void testAltX(MainWindow *mw, Editor *e) {
    std::printf("\nE4 Alt+X\n");
    QAction *act = actionNamed(mw, "actionUnicodeToggle");
    EXPECT("Edit > Insert has the Unicode toggle", act != nullptr);
    if (!act) return;
    // MSVC takes no #ifdef inside a macro's arguments.
#ifdef Q_OS_MACOS
    const QString platformAltX = QStringLiteral("Ctrl+Alt+X");
#else
    const QString platformAltX = QStringLiteral("Alt+X");
#endif
    EXPECT("its shortcut is the platform Alt+X",
           act->shortcut() == Shortcuts::unicodeToggle() &&
               act->shortcut().toString(QKeySequence::PortableText) == platformAltX);
    reset(e, "say 1F525");
    act->trigger();
    EXPECT("hex before the caret becomes the character", e->text() == "say " + kFire);
    EXPECT("caret after it", e->SendScintilla(QsciScintillaBase::SCI_GETCURRENTPOS) ==
                                 long(("say " + kFire).toUtf8().size()));
    act->trigger();
    EXPECT("again: back to its code", e->text() == "say U+1F525");
    act->trigger();
    EXPECT("again: the character", e->text() == "say " + kFire);
    e->undo();
    EXPECT("one undo step per press", e->text() == "say U+1F525");
    e->undo();
    e->undo();
    EXPECT("undo back to the start", e->text() == "say 1F525");

    reset(e, "U+1f600");
    act->trigger();
    EXPECT("U+ prefix (lower-case hex) is part of the code", e->text() == kGrin);
    reset(e, "x U+0041");
    act->trigger();
    EXPECT("U+0041 becomes A", e->text() == "x A");
    act->trigger();
    EXPECT("A made by Alt+X goes back to U+0041, not read as hex", e->text() == "x U+0041");
    reset(e, "cafe");
    act->trigger();
    EXPECT("cafe is hex: U+CAFE", e->text() == cps({0xCAFE}));
    reset(e, "10FFFD");
    act->trigger();
    EXPECT("astral plane 16 character", e->text() == cps({0x10FFFD}) && e->text().size() == 2);
    act->trigger();
    EXPECT("astral back to U+10FFFD", e->text() == "U+10FFFD");
    reset(e, "ABC1F600");
    act->trigger();
    EXPECT("longer run: its last six digits (U+C1F600 is too big, so five)",
           e->text() == "ABC" + kGrin);
    reset(e, "a" + kWave);
    act->trigger();
    EXPECT("a non-hex character before the caret becomes its code",
           e->text() == "aU+1F44B");
    reset(e, "word 263A more");
    e->SendScintilla(QsciScintillaBase::SCI_SETSEL, 5, 9);
    act->trigger();
    EXPECT("selected hex becomes the character, selected",
           e->text() == "word " + cps({0x263A}) + " more" && e->selectedText() == cps({0x263A}));
    act->trigger();
    EXPECT("a selected character becomes its code", e->text() == "word U+263A more");

    struct Bad { const char *hex; const char *text; uint cp; };
    const Bad bad[] = {{"D800", kSurrogate, 0xD800}, {"U+DFFF", kSurrogate, 0xDFFF},
                       {"FFFE", kNonChar, 0xFFFE}, {"1FFFF", kNonChar, 0xFFFF},
                       {"FDD0", kNonChar, 0xFDD0}, {"U+0000", kNul, 0},
                       {"and", kControl, 0xD}, {"U+009F", kControl, 0x9F},
                       {"U+1234567", kRange, 0}, {"U+110000", kRange, 0},
                       {"0378", kUnassigned, 0x378}, {"U+50000", kUnassigned, 0x50000}};
    for (const Bad &b : bad) {
        reset(e, QString::fromLatin1(b.hex));
        mw->statusBar()->clearMessage();
        act->trigger();
        const QString msg = mw->statusBar()->currentMessage();
        const QString want = refusal(b.text, b.cp);
        const QString label = QStringLiteral("refused with a message: %1").arg(b.hex);
        EXPECT(qPrintable(label), e->text() == QLatin1String(b.hex) &&
                                      msg.contains(want) &&
                                      !e->isUndoAvailable());
    }
    reset(e, "a U+0009");
    act->trigger();
    EXPECT("a tab is allowed (U+0009)", e->text() == "a \t");
    reset(e, "");
    mw->statusBar()->clearMessage();
    act->trigger();
    EXPECT("nothing before the caret: a hint, no change",
           e->text().isEmpty() && !mw->statusBar()->currentMessage().isEmpty());

    reset(e, "1FAE8");  // shaking face, Unicode 15: newer than Qt 5's tables
    act->trigger();
    EXPECT("an emoji newer than Qt's Unicode tables is allowed", e->text() == cps({0x1FAE8}));
    reset(e, "menu+41");
    act->trigger();
    EXPECT("U+ only starts a word: menu+41 keeps its u+", e->text() == "menu+A");
    reset(e, "(U+41");
    act->trigger();
    EXPECT("U+ after punctuation is a prefix", e->text() == "(A");
    reset(e, "data2603");
    act->trigger();
    EXPECT("bare run: the longest assigned of its last 6, 5, 4 digits (a2603 is not, 2603 is)",
           e->text() == "data" + cps({0x2603}));
    reset(e, "110000");
    act->trigger();
    EXPECT("bare 110000 is past 10FFFF: its last five digits, U+10000",
           e->text() == "1" + cps({0x10000}));
    reset(e, "data1F525");
    act->trigger();
    EXPECT("bare run: a1F525 is too big, 1F525 is fire", e->text() == "data" + kFire);
    reset(e, "#FF5733");
    act->trigger();
    EXPECT("part of a run never becomes private use: #FF5733 is #FF + U+5733, not #F + U+F5733",
           e->text() == "#FF" + cps({0x5733}));
    reset(e, "sha 3f2a9c");
    act->trigger();
    EXPECT("sha 3f2a9c: U+F2A9C is private use, so U+2A9C", e->text() == "sha 3f" + cps({0x2A9C}));
    reset(e, "F5733");
    act->trigger();
    EXPECT("a whole run may be private use", e->text() == cps({0xF5733}));
    reset(e, "U+E000");
    act->trigger();
    EXPECT("U+ input may be private use", e->text() == cps({0xE000}));
    reset(e, "rgb ffffff");
    mw->statusBar()->clearMessage();
    act->trigger();
    EXPECT("all tries refused: the message is about the shortest (U+FFFF, a noncharacter)",
           e->text() == "rgb ffffff" &&
               mw->statusBar()->currentMessage().contains(refusal(kNonChar, 0xFFFF)) &&
               !mw->statusBar()->currentMessage().contains("10FFFF"));
    reset(e, "U+A2603");
    mw->statusBar()->clearMessage();
    act->trigger();
    EXPECT("with U+ every digit counts: U+A2603 is refused",
           e->text() == "U+A2603" && mw->statusBar()->currentMessage().contains(refusal(kUnassigned, 0xA2603)));

    // Every selection and caret on its own, in one undo step.
    using SB = QsciScintillaBase;
    auto selections = [e]() { return long(e->SendScintilla(SB::SCI_GETSELECTIONS)); };
    reset(e, "26 41");
    e->SendScintilla(SB::SCI_SETSELECTION, 2UL, 0L);
    e->SendScintilla(SB::SCI_ADDSELECTION, 5UL, 3L);
    act->trigger();
    EXPECT("two selections: each becomes its character", e->text() == "& A" && selections() == 2);
    e->undo();
    EXPECT("two selections: one undo step", e->text() == "26 41");
    reset(e, "26 03");
    e->SendScintilla(SB::SCI_SETSELECTION, 2UL, 0L);
    e->SendScintilla(SB::SCI_ADDSELECTION, 5UL, 3L);
    mw->statusBar()->clearMessage();
    act->trigger();
    EXPECT("two selections, one refused: the other converts, the message says why",
           e->text() == "& 03" && mw->statusBar()->currentMessage().contains(refusal(kControl, 0x3)));
    reset(e, "1F525\n2603");
    e->SendScintilla(SB::SCI_SETSELECTION, 5UL, 5L);
    e->SendScintilla(SB::SCI_ADDSELECTION, 10UL, 10L);
    act->trigger();
    EXPECT("two carets: both convert, both carets stay",
           e->text() == kFire + "\n" + cps({0x2603}) && selections() == 2);
    e->undo();
    EXPECT("two carets: one undo step", e->text() == "1F525\n2603");
    reset(e, "4142");
    e->SendScintilla(SB::SCI_SETSELECTION, 2UL, 2L);
    e->SendScintilla(SB::SCI_ADDSELECTION, 4UL, 4L);
    act->trigger();
    EXPECT("carets side by side: each takes only its own digits", e->text() == "AB");
    reset(e, "41\n42");
    e->SendScintilla(SB::SCI_SETRECTANGULARSELECTIONANCHOR, 0);
    e->SendScintilla(SB::SCI_SETRECTANGULARSELECTIONCARET, 5);
    act->trigger();
    EXPECT("rectangular selection: every line", e->text() == "A\nB");

    // Memory: a selected result; not after undo + redo.
    reset(e, "U+0041");
    e->SendScintilla(SB::SCI_SETSEL, 0, 6);
    act->trigger();
    act->trigger();
    EXPECT("selected A made by Alt+X goes back to U+0041", e->text() == "U+0041");
    reset(e, "x 0041");
    act->trigger();
    e->undo();
    e->redo();
    mw->statusBar()->clearMessage();
    act->trigger();
    EXPECT("after undo and redo the A is read as hex again (U+000A, refused)",
           e->text() == "x A" && mw->statusBar()->currentMessage().contains(refusal(kControl, 0xA)));
    reset(e, "x 0041");
    act->trigger();
    e->SendScintilla(SB::SCI_GOTOPOS, 0);
    act->trigger();
    EXPECT("caret moved off the result: Alt+X reads what is there", e->text() == "x A");

    // The real key through the window's shortcut.
    reset(e, "2603");
    QApplication::setActiveWindow(mw);
    e->setFocus();
    pump(50);
    pressUnicodeToggle(e);
    pump(50);
    EXPECT("pressing Alt+X in the editor converts", e->text() == cps({0x2603}));
    pressUnicodeToggle(e);
    pump(50);
    EXPECT("pressing it again converts back", e->text() == "U+2603");
}

// ── E5 ────────────────────────────────────────────────────────────────
void testPicker(MainWindow *mw, Editor *e) {
    std::printf("\nE5 picker\n");
    QAction *act = actionNamed(mw, "actionEmojiPicker");
    EXPECT("Edit > Insert has Emoji & Symbols", act != nullptr);
    if (!act) return;
    EXPECT("its shortcut is Ctrl+Shift+;", act->shortcut() == QKeySequence("Ctrl+Shift+;"));
    bool ctrlSemicolonFree = true;
    for (QAction *a : mw->findChildren<QAction *>())
        ctrlSemicolonFree = ctrlSemicolonFree && !a->shortcuts().contains(QKeySequence("Ctrl+;"));
    EXPECT("Ctrl+; stays free for the input method", ctrlSemicolonFree);
    QAction *menuOwner = nullptr;
    for (QAction *a : mw->findChildren<QAction *>())
        if (a->menu() && a->menu()->actions().contains(act)) menuOwner = a;
    EXPECT("it sits in the Insert submenu", menuOwner && menuOwner->text() == QCoreApplication::translate("MainWindow", "Insert"));

    reset(e, "a b");
    e->SendScintilla(QsciScintillaBase::SCI_GOTOPOS, 1);
    act->trigger();
    pump(50);
    EmojiPicker *p = visiblePicker(mw);
    EXPECT("picker opens", p != nullptr);
    if (!p) return;
    EXPECT("it is a popup", p->windowFlags() & Qt::Popup);
    EXPECT("it targets the active editor", p->target() == e);
    const QRect avail = p->screen()->availableGeometry();
    // Qt's offscreen plugin gives every top-level window a 2 px frame that move() includes, so a
    // picker held at the screen's right edge lands 2 px further right there (and only there).
    const int fakeFrame = QGuiApplication::platformName() == QLatin1String("offscreen") ? 2 : 0;
    EXPECT("on screen", avail.adjusted(0, 0, fakeFrame, fakeFrame).contains(p->frameGeometry()));
    const QPoint caret = e->viewport()->mapToGlobal(
        QPoint(int(e->SendScintilla(QsciScintillaBase::SCI_POINTXFROMPOSITION, 0UL, 1L)),
               int(e->SendScintilla(QsciScintillaBase::SCI_POINTYFROMPOSITION, 0UL, 1L))));
    std::printf("     caret %d,%d  picker %d,%d %dx%d  screen %d,%d %dx%d\n", caret.x(), caret.y(),
                p->pos().x(), p->pos().y(), p->width(), p->height(), avail.x(), avail.y(), avail.width(), avail.height());
    const int lineH = int(e->SendScintilla(QsciScintillaBase::SCI_TEXTHEIGHT, 0L));
    const bool below = p->y() >= caret.y() + lineH;
    const bool above = p->frameGeometry().bottom() <= caret.y();
    // A screen too short for either side (offscreen is 800x600): held on it.
    const bool clamped = p->frameGeometry().top() <= avail.top() + 4 ||
                         p->frameGeometry().bottom() >= avail.bottom() - 4;
    // Too wide to start at the caret: moved left, its right edge on the screen's.
    const bool heldLeft = p->x() < caret.x() && p->frameGeometry().right() >= avail.right() - 4;
    EXPECT("at the caret's x, below or above its line (or held on screen)",
           (qAbs(p->x() - caret.x()) < 40 || heldLeft) && (below || above || clamped));
    EXPECT("search box has focus", p->searchBox()->hasFocus());

    // E3 renders every cell with the picker's own fonts.
    testRendering(p);
    std::printf("\nE5 picker (continued)\n");

    p->searchBox()->setText("fire");
    EXPECT("search \"fire\": fire first",
           p->grid()->count() > 0 &&
               p->grid()->item(0)->data(EmojiPicker::InsertRole).toString() == kFire);
    EXPECT("info line shows name and code", p->infoLabel()->text().contains("fire") &&
                                                p->infoLabel()->text().contains("U+1F525"));
    EXPECT("tooltip shows name and code",
           p->grid()->item(0)->toolTip() == QStringLiteral("fire\nU+1F525"));
    QTest::keyClick(p->searchBox(), Qt::Key_Return);
    pump(30);
    EXPECT("Enter inserts at the caret", e->text() == "a" + kFire + " b");
    EXPECT("Enter closes the picker", !p->isVisible());
    e->undo();
    EXPECT("one undo step removes it", e->text() == "a b");

    // Every caret.
    reset(e, "x\ny\nz");
    e->SendScintilla(QsciScintillaBase::SCI_SETSELECTION, 1, 1);
    e->SendScintilla(QsciScintillaBase::SCI_ADDSELECTION, 3, 3);
    e->SendScintilla(QsciScintillaBase::SCI_ADDSELECTION, 4, 5);  // "z" selected
    act->trigger();
    pump(30);
    p->searchBox()->setText("rupee");
    const int rupeeRow = rowOf(p->grid(), kRupee);
    int rupees = 0;
    for (int i = 0; i < p->grid()->count(); ++i)
        rupees += p->grid()->item(i)->data(EmojiPicker::InsertRole).toString() == kRupee;
    EXPECT("\"rupee\" lists the rupee sign once", rupeeRow >= 0 && rupees == 1);
    p->grid()->setCurrentRow(qMax(0, rupeeRow));
    p->grid()->setFocus();
    QTest::keyClick(p->grid(), Qt::Key_Return);
    pump(30);
    EXPECT("inserted at every caret, replacing the selection",
           e->text() == "x" + kRupee + "\ny" + kRupee + "\n" + kRupee);
    EXPECT("three carets after the inserts",
           e->SendScintilla(QsciScintillaBase::SCI_GETSELECTIONS) == 3);
    e->undo();
    EXPECT("one undo step for all carets", e->text() == "x\ny\nz");

    // Shift+Enter, Shift+click, click.
    reset(e, "");
    act->trigger();
    pump(30);
    p->showCategory("smileys");
    p->grid()->setFocus();
    p->grid()->setCurrentRow(0);
    QTest::keyClick(p->grid(), Qt::Key_Return, Qt::ShiftModifier);
    pump(30);
    EXPECT("Shift+Enter inserts and stays open", e->text() == kGrin && p->isVisible());
    clickRow(p->grid(), 1, Qt::ShiftModifier);
    pump(30);
    const QString second = p->grid()->item(1)->data(EmojiPicker::InsertRole).toString();
    EXPECT("Shift+click inserts and stays open", e->text() == kGrin + second && p->isVisible());
    clickRow(p->grid(), 0);
    pump(30);
    EXPECT("a click inserts and closes", e->text() == kGrin + second + kGrin && !p->isVisible());

    // Categories.
    act->trigger();
    pump(30);
    p->showCategory("flags");
    EXPECT("Flags lists every flag",
           p->grid()->count() == EmojiCatalog::instance().section("flags").size() &&
               rowOf(p->grid(), kIndia) >= 0);
    QListWidget *cats = p->categoryList();
    EXPECT("eleven categories, Recent first, Characters last",
           cats->count() == 11 && cats->item(0)->data(Qt::UserRole) == "recent" &&
               cats->item(10)->data(Qt::UserRole) == "chars");
    p->searchBox()->setFocus();
    QTest::keyClick(p->searchBox(), Qt::Key_PageDown, Qt::ControlModifier);
    pump(20);
    EXPECT("Ctrl+PgDown: next category (Characters)", p->currentCategory() == "chars");
    EXPECT("Characters shows its subset list", p->subsetBox()->isVisible());
    QTest::keyClick(p->searchBox(), Qt::Key_PageDown, Qt::ControlModifier);
    pump(20);
    EXPECT("Ctrl+PgDown wraps to Recent", p->currentCategory() == "recent");
    QTest::keyClick(p->searchBox(), Qt::Key_PageUp, Qt::ControlModifier);
    pump(20);
    EXPECT("Ctrl+PgUp: back", p->currentCategory() == "chars");
    const int dev = p->subsetBox()->findData("chars:devanagari");
    p->subsetBox()->setCurrentIndex(dev);
    EXPECT("Devanagari subset has om and the rupee sign",
           dev >= 0 && rowOf(p->grid(), kOm) >= 0 && rowOf(p->grid(), kRupee) >= 0);
    cats->setCurrentRow(2);  // click-equivalent on "People"
    EXPECT("choosing a category in the list shows it", p->currentCategory() == "people" &&
                                                           !p->subsetBox()->isVisible());

    // Skin tone.
    const int before = rowOf(p->grid(), kWave);
    EXPECT("waving hand shown untoned", before >= 0);
    QTest::mouseClick(p->toneButton(3), Qt::LeftButton);
    pump(20);
    const QString waveMed = cps({0x1F44B, 0x1F3FD});
    EXPECT("tone button: toned glyphs in place", p->skinTone() == 3 &&
                                                      rowOf(p->grid(), waveMed) == before &&
                                                      p->grid()->item(before)->text() == waveMed);
    EXPECT("untoned emoji stay as they are", rowOf(p->grid(), cps({0x1F9DE})) >= 0);  // genie
    EXPECT("tone saved in the config", Config::instance().emojiSkinTone == 3);
    p->grid()->setCurrentRow(before);
    p->grid()->setFocus();
    QTest::keyClick(p->grid(), Qt::Key_Return);
    pump(20);
    EXPECT("toned emoji inserted", e->text().endsWith(waveMed));
    act->trigger();
    pump(30);
    p->searchBox()->setText("waving hand");
    EXPECT("search results carry the tone", rowOf(p->grid(), waveMed) >= 0);
    p->searchBox()->clear();
    QTest::mouseClick(p->toneButton(0), Qt::LeftButton);
    EXPECT("tone back to none", p->skinTone() == 0 && Config::instance().emojiSkinTone == 0);

    // Recent.
    QStringList recent = Config::instance().recentSymbols;
    EXPECT("Recent: newest first", recent.value(0) == waveMed && recent.contains(kRupee) &&
                                        recent.contains(kFire));
    p->showCategory("recent");
    EXPECT("Recent category lists them", p->grid()->count() == recent.size() &&
                                             p->grid()->item(0)->text() == waveMed);
    Config::instance().recentSymbols.clear();
    Config::instance().load();
    EXPECT("Recent survives a reload of the config",
           Config::instance().recentSymbols == recent);
    for (int i = 0; i < 40; ++i) EmojiPicker::addRecent(cps({uint(0x2190 + i)}));
    EXPECT("Recent is bounded as it grows",
           Config::instance().recentSymbols.size() == EmojiPicker::kMaxRecent);
    Config::instance().load();
    EXPECT("Recent is bounded", Config::instance().recentSymbols.size() == EmojiPicker::kMaxRecent &&
                                    Config::instance().recentSymbols.first() == cps({0x2190 + 39}));
    {
        QStringList many;
        for (int i = 0; i < 50; ++i) many << cps({uint(0x2500 + i)});
        Config::instance().recentSymbols = many;
        Config::instance().save();
        Config::instance().load();
        EXPECT("an over-long saved Recent list is cut on load",
               Config::instance().recentSymbols == many.mid(0, EmojiPicker::kMaxRecent));
    }
    EmojiPicker::addRecent(cps({0x2190 + 20}));
    EXPECT("re-using one moves it to the front without a duplicate",
           Config::instance().recentSymbols.first() == cps({0x2190 + 20}) &&
               Config::instance().recentSymbols.count(cps({0x2190 + 20})) == 1);
    Config::instance().recentSymbols = QStringList{QString(QChar(0xD800)), "a\nb", QString(3000, 'x'),
                                                   QString(QChar(0)), "ok", kFire, "ok",
                                                   QString(QChar(0xDC00)) + "z"};
    EXPECT("saved Recent entries too long, with control characters or lone surrogates are dropped",
           EmojiPicker::recent() == (QStringList{"ok", kFire}));
    EmojiPicker::addRecent(QString(100, 'y'));
    EXPECT("an over-long insert is not remembered",
           !Config::instance().recentSymbols.contains(QString(100, 'y')));
    EmojiPicker::addRecent(kRupee);
    EXPECT("adding one keeps only clean entries",
           Config::instance().recentSymbols == (QStringList{kRupee, "ok", kFire}));
    p->close();

    // Hex search.
    act->trigger();
    pump(30);
    p->searchBox()->setText("U+2603");
    EXPECT("U+2603 in the search box: that character first",
           p->grid()->count() > 0 && p->grid()->item(0)->text() == cps({0x2603}));
    p->searchBox()->setText("u+d800");
    EXPECT("a surrogate code is not offered", rowOf(p->grid(), cps({0xD800})) < 0);
    QTest::keyClick(p->searchBox(), Qt::Key_Escape);
    EXPECT("Esc first clears the search", p->isVisible() && p->searchBox()->text().isEmpty());
    QTest::keyClick(p->searchBox(), Qt::Key_Escape);
    EXPECT("Esc again closes", !p->isVisible());

    // Keyboard only: Ctrl+Shift+; from the editor, type, Down, arrows, Enter.
    reset(e, "");
    QApplication::setActiveWindow(mw);
    e->setFocus();
    pump(30);
    QTest::keyClick(e, Qt::Key_Semicolon, Qt::ControlModifier | Qt::ShiftModifier);
    pump(50);
    p = visiblePicker(mw);
    EXPECT("Ctrl+Shift+; opens the picker", p != nullptr);
    if (!p) return;
    QTest::keyClicks(QApplication::focusWidget(), "om");
    pump(20);
    EXPECT("typing goes to the search box", p->searchBox()->text() == "om");
    p->searchBox()->setText("devanagari om");
    QTest::keyClick(p->searchBox(), Qt::Key_Down);
    EXPECT("Down moves into the grid", p->grid()->hasFocus() && p->grid()->currentRow() == 0);
    QTest::keyClick(p->grid(), Qt::Key_Return);
    pump(30);
    EXPECT("Enter in the grid inserts om", e->text() == kOm && !p->isVisible());
    act->trigger();
    pump(30);
    p->showCategory("smileys");
    p->grid()->setFocus();
    p->grid()->setCurrentRow(0);
    QTest::keyClick(p->grid(), Qt::Key_Right);
    QTest::keyClick(p->grid(), Qt::Key_Right);
    const QString third = p->grid()->currentItem()->text();
    QTest::keyClick(p->grid(), Qt::Key_Return);
    pump(30);
    EXPECT("arrow keys move in the grid", e->text() == kOm + third &&
                                              EmojiCatalog::instance().section("smileys").size() > 3 &&
                                              third == EmojiCatalog::instance().entries().at(
                                                           EmojiCatalog::instance().section("smileys").at(2)).text);
    act->trigger();
    pump(30);
    p->grid()->setFocus();
    QTest::keyClicks(p->grid(), "fi");
    EXPECT("typing in the grid goes to the search box",
           p->searchBox()->hasFocus() && p->searchBox()->text() == "fi");
    p->close();

    // Read-only.
    reset(e, "ro");
    e->setReadOnly(true);
    act->trigger();
    pump(30);
    p->searchBox()->setText("fire");
    QTest::keyClick(p->searchBox(), Qt::Key_Return);
    EXPECT("read-only document: nothing inserted, said why",
           e->text() == "ro" && p->isVisible() && !p->infoLabel()->text().isEmpty());
    p->close();
    e->setReadOnly(false);

    // Theme colours, Light and Dark (Monokai shares Dark's panel palette).
    for (const char *theme : {"Light", "Dark", "Monokai"}) {
        Config::instance().theme = theme;
        act->trigger();
        pump(20);
        const NpPalette pal = npPalette();
        const QString label = QStringLiteral("%1 theme: grid and list colours").arg(theme);
        EXPECT(qPrintable(label),
               p->grid()->palette().color(QPalette::Base) == QColor(pal.cardBg) &&
                   p->styleSheet().contains(pal.bg) && p->styleSheet().contains(pal.inputBg));
        p->close();
    }
    Config::instance().theme = "Light";

    // Category names in a longer language still fit.
    struct LongNames : QTranslator {
        bool isEmpty() const override { return false; }
        QString translate(const char *ctx, const char *src, const char *, int) const override {
            if (qstrcmp(ctx, "EmojiPicker") == 0 && qstrcmp(src, "Animals & Nature") == 0)
                return QString::fromUtf8("Животные и природа (длинное имя)");
            return QString();
        }
    } longNames;
    auto fits = [p]() {
        QListWidget *list = p->categoryList();
        const QFontMetrics fm(list->font());
        for (int i = 0; i < list->count(); ++i)
            if (fm.horizontalAdvance(list->item(i)->text()) + 12 > list->width() - 2 * list->frameWidth())
                return false;
        return true;
    };
    const int uiWidth = p->categoryList()->width();
    QApplication::installTranslator(&longNames);
    pump(20);
    EXPECT("a long translated category name fits its list",
           p->categoryList()->item(3)->text().startsWith(QString::fromUtf8("Животные")) && fits());
    QApplication::removeTranslator(&longNames);
    pump(20);
    // Back in the UI language: still fits, and narrow again when that is English.
    const bool english = p->categoryList()->item(3)->text() == QLatin1String("Animals & Nature");
    const QByteArray backLabel = "back in the UI language the list fits (narrow again in English: " +
                                 QByteArray::number(p->categoryList()->width()) + " px, was " +
                                 QByteArray::number(uiWidth) + ")";
    EXPECT(backLabel.constData(), fits() && (!english || p->categoryList()->width() <= uiWidth));
}


// ── E6 ────────────────────────────────────────────────────────────────
// Right-click the editor, run `inspect` on the open menu, then close it.
void withContextMenu(Editor *e, const std::function<void(QMenu *)> &inspect) {
    bool ran = false;
    QTimer::singleShot(50, [&]() {
        auto *m = qobject_cast<QMenu *>(QApplication::activePopupWidget());
        ran = m != nullptr;
        if (m) inspect(m);
        if (m && m->isVisible()) m->close();
    });
    const QPoint at(20, 10);
    QContextMenuEvent ev(QContextMenuEvent::Mouse, at, e->viewport()->mapToGlobal(at));
    QApplication::sendEvent(e->viewport(), &ev);
    pump(30);
    EXPECT("the right-click menu opened (setup)", ran);
}

void testContextMenu(MainWindow *mw, Editor *e) {
    std::printf("\nE6 editor right-click menu\n");
    reset(e, "");
    e->setFocus();
    pump(20);
    QAction *ctx = nullptr;
    QString before;
    int sameLetter = 0;
    bool enabled = false;
    QKeySequence key;
    withContextMenu(e, [&](QMenu *m) {
        ctx = m->findChild<QAction *>(QStringLiteral("ctxEmojiPicker"));
        if (!ctx) return;
        enabled = ctx->isEnabled();
        key = ctx->shortcut();
        const QList<QAction *> acts = m->actions();
        const int at = acts.indexOf(ctx);
        if (at > 0) before = acts.at(at - 1)->text();
        // The letter after a single '&' ("&&" is a literal ampersand).
        auto mnemonic = [](const QString &t) {
            for (int i = 0; i + 1 < t.size(); ++i) {
                if (t.at(i) != QLatin1Char('&')) continue;
                if (t.at(i + 1) == QLatin1Char('&')) { ++i; continue; }
                return t.mid(i + 1, 1).toLower();
            }
            return QString();
        };
        const QString mine = mnemonic(ctx->text());
        for (QAction *a : acts)
            if (!a->isSeparator() && !mine.isEmpty() && mnemonic(a->text()) == mine) ++sameLetter;
        // QMenu matches a mnemonic on the key's text, so any script works.
#ifdef Q_OS_MACOS
        qt_set_sequence_auto_mnemonic(true);
#endif
        if (!mine.isEmpty()) QTest::sendKeyEvent(QTest::Click, m, Qt::Key_unknown, mine, Qt::NoModifier);
#ifdef Q_OS_MACOS
        qt_set_sequence_auto_mnemonic(false);
#endif
    });
    EXPECT("right-click menu has Emoji & Symbols", ctx != nullptr);
    EXPECT("it sits right after Paste", before == QCoreApplication::translate("Editor", "&Paste"));
    EXPECT("its mnemonic is unique in that menu", sameLetter == 1);
    EXPECT("it shows the picker shortcut", key == Shortcuts::emojiPicker());
    EXPECT("it is enabled in a writable document", enabled);
    pump(30);
    EmojiPicker *p = visiblePicker(mw);
    EXPECT("its mnemonic opens the picker", p != nullptr);
    if (p) {
        p->searchBox()->setText("fire");
        QTest::keyClick(p->searchBox(), Qt::Key_Return);
        pump(30);
        EXPECT("the picker opened from the menu inserts into the editor", e->text() == kFire);
    }
    e->setReadOnly(true);
    withContextMenu(e, [&](QMenu *m) {
        ctx = m->findChild<QAction *>(QStringLiteral("ctxEmojiPicker"));
        enabled = ctx && ctx->isEnabled();
    });
    EXPECT("it is disabled in a read-only document", ctx && !enabled);
    e->setReadOnly(false);
}

// ── E7 ────────────────────────────────────────────────────────────────
QAction *actionWithKey(MainWindow *mw, const char *key) {
    for (QAction *a : mw->findChildren<QAction *>())
        if (a->shortcuts().contains(QKeySequence(QString::fromLatin1(key)))) return a;
    return nullptr;
}

void testFocus(MainWindow *mw, Editor *e) {
    std::printf("\nE7 Alt+X and the picker act where the user types\n");
    QAction *alt = actionNamed(mw, "actionUnicodeToggle");
    auto altX = [](QWidget *w) {
        pressUnicodeToggle(w);
        pump(20);
    };
    auto picker = [](QWidget *w) {
        QTest::keyClick(w, Qt::Key_Semicolon, Qt::ControlModifier | Qt::ShiftModifier);
        pump(50);
    };

    // A plain line edit in the main window.
    reset(e, "cafe");
    auto *field = new QLineEdit(mw->statusBar());
    mw->statusBar()->addPermanentWidget(field);  // a status message hides plain ones
    field->show();
    QApplication::setActiveWindow(mw);
    field->setFocus();
    pump(30);
    field->setText("say 1F525");
    altX(field);
    EXPECT("Alt+X in a line edit converts the line edit", field->text() == "say " + kFire);
    EXPECT("and leaves the document alone", e->text() == "cafe");
    altX(field);
    EXPECT("line edit: again, back to its code", field->text() == "say U+1F525");
    field->undo();
    EXPECT("line edit: one undo step", field->text() == "say " + kFire);
    field->setText("x 0041");
    altX(field);
    altX(field);
    EXPECT("line edit: A made by Alt+X goes back to U+0041", field->text() == "x U+0041");
    field->setText("x 0041");
    altX(field);
    field->undo();
    field->redo();
    mw->statusBar()->clearMessage();
    altX(field);
    EXPECT("line edit: after undo and redo the A is read as hex again",
           field->text() == "x A" && mw->statusBar()->currentMessage().contains(refusal(kControl, 0xA)));
    field->setText("word 263A");
    field->setSelection(5, 4);
    altX(field);
    EXPECT("line edit: a selection converts and stays selected",
           field->text() == "word " + cps({0x263A}) && field->selectedText() == cps({0x263A}));
    altX(field);
    EXPECT("line edit: and back", field->text() == "word U+263A");
    field->setText("D800");
    mw->statusBar()->clearMessage();
    altX(field);
    EXPECT("line edit: a refusal says why", field->text() == "D800" &&
                                                mw->statusBar()->currentMessage().contains(refusal(kSurrogate, 0xD800)));
    EmojiPicker *p0 = nullptr;
    field->setEchoMode(QLineEdit::Password);
    field->setText("1F525");
    altX(field);
    EXPECT("password field: nothing converts", field->text() == "1F525" && e->text() == "cafe");
    field->setEchoMode(QLineEdit::Normal);
    field->setReadOnly(true);
    mw->statusBar()->clearMessage();
    altX(field);
    EXPECT("read-only field: nothing converts, the status bar says why",
           field->text() == "1F525" && e->text() == "cafe" &&
               mw->statusBar()->currentMessage() ==
                   QCoreApplication::translate("MainWindow", "This field is read-only."));
    mw->statusBar()->clearMessage();
    picker(field);
    EXPECT("read-only field: no picker, the status bar says why",
           !visiblePicker(mw) && mw->statusBar()->currentMessage() ==
                   QCoreApplication::translate("MainWindow", "This field is read-only."));
    field->setReadOnly(false);
    field->setText("ab " + QString(QChar(0xE9)));
    field->setMaxLength(6);
    mw->statusBar()->clearMessage();
    altX(field);
    EXPECT("Alt+X result longer than the field allows: nothing changes, a message",
           field->text() == "ab " + QString(QChar(0xE9)) &&
               mw->statusBar()->currentMessage().contains(QCoreApplication::translate(
                   "NpTextField", "The result does not fit in this field.")));
    field->setText("abcd");
    field->setMaxLength(5);
    const QStringList recentBefore = EmojiPicker::recent();
    picker(field);
    p0 = visiblePicker(mw);
    EXPECT("picker opens for a field with a max length (setup)", p0 != nullptr);
    if (p0) {
        p0->searchBox()->setText("rocket");
        QTest::keyClick(p0->searchBox(), Qt::Key_Return);
        pump(30);
        EXPECT("max length: a two-unit emoji that does not fit is not cut in half",
               field->text() == "abcd");
        EXPECT("and is not added to Recent", EmojiPicker::recent() == recentBefore);
        p0->hide();
    }
    field->setMaxLength(32767);
    field->setValidator(new QRegularExpressionValidator(QRegularExpression("[a-z]*"), field));
    field->setText("abcd");
    picker(field);
    p0 = visiblePicker(mw);
    if (p0) {
        p0->searchBox()->setText("rocket");
        QTest::keyClick(p0->searchBox(), Qt::Key_Return);
        pump(30);
        EXPECT("validator: an emoji it rejects is not inserted",
               field->text() == "abcd" && EmojiPicker::recent() == recentBefore);
        p0->hide();
    }
    field->setValidator(nullptr);
    field->setText("go ");
    field->setFocus();
    picker(field);
    EmojiPicker *p = visiblePicker(mw);
    EXPECT("the picker opens for the line edit", p && p->target() == field);
    if (p) {
        p->searchBox()->setText("fire");
        QTest::keyClick(p->searchBox(), Qt::Key_Return);
        pump(30);
        EXPECT("the picker inserts into the line edit", field->text() == "go " + kFire &&
                                                            e->text() == "cafe" && !p->isVisible());
    }
    delete field;

    // The AI prompt (a QPlainTextEdit in the AI dock).
    QAction *ai = actionWithKey(mw, "Ctrl+Shift+A");
    if (ai) ai->trigger();
    pump(200);
    QPlainTextEdit *prompt = nullptr;  // offline its placeholder says so: find it by panel
    for (AIPanel *panel : mw->findChildren<AIPanel *>())
        for (QPlainTextEdit *pe : panel->findChildren<QPlainTextEdit *>())
            if (pe->isVisible() && !pe->isReadOnly()) prompt = pe;
    EXPECT("AI prompt found (setup)", prompt != nullptr);
    if (prompt) {
        prompt->setEnabled(true);  // offline the panel disables it until a model answers
        QApplication::setActiveWindow(mw);
        prompt->setFocus();
        pump(30);
        prompt->setPlainText("line one\nhello 2603");
        prompt->moveCursor(QTextCursor::End);
        altX(prompt);
        EXPECT("Alt+X in the AI prompt converts the prompt",
               prompt->toPlainText() == "line one\nhello " + cps({0x2603}) && e->text() == "cafe");
        picker(prompt);
        p = visiblePicker(mw);
        EXPECT("the picker opens for the AI prompt", p && p->target() == prompt);
        if (p) {
            p->searchBox()->setText("fire");
            QTest::keyClick(p->searchBox(), Qt::Key_Return);
            pump(30);
            EXPECT("the picker inserts into the AI prompt",
                   prompt->toPlainText().endsWith(cps({0x2603}) + kFire) && e->text() == "cafe");
        }
        prompt->clear();
    }
    if (ai) ai->trigger();
    pump(50);

    // Editable combo boxes keep focus themselves: their line edit takes the text.
    auto testCombo = [&](QComboBox *combo, const char *name) {
        const QString was = combo->currentText();
        const bool wasEnabled = combo->isEnabled();
        combo->setEnabled(true);
        reset(e, "cafe");
        QApplication::setActiveWindow(mw);
        combo->setFocus();
        pump(30);
        combo->setEditText("2603");
        combo->lineEdit()->end(false);
        const bool focused = QApplication::focusWidget() == combo;
        EXPECT(qPrintable(QStringLiteral("%1: the combo box itself has focus (setup)").arg(name)),
               focused);
        altX(combo);
        EXPECT(qPrintable(QStringLiteral("%1: Alt+X converts the combo box, not the document")
                              .arg(name)),
               combo->currentText() == cps({0x2603}) && e->text() == "cafe");
        combo->setFocus();
        picker(combo);
        EmojiPicker *cp = visiblePicker(mw);
        EXPECT(qPrintable(QStringLiteral("%1: the picker opens for its line edit").arg(name)),
               cp && cp->target() == combo->lineEdit());
        if (cp) {
            cp->searchBox()->setText("fire");
            QTest::keyClick(cp->searchBox(), Qt::Key_Return);
            pump(30);
            EXPECT(qPrintable(QStringLiteral("%1: the picker inserts there").arg(name)),
                   combo->currentText() == cps({0x2603}) + kFire && e->text() == "cafe");
        }
        combo->setEditText(was);
        combo->setEnabled(wasEnabled);
    };
    if (ai) ai->trigger();
    pump(200);
    QComboBox *modelCombo = nullptr;
    for (AIPanel *panel : mw->findChildren<AIPanel *>())
        for (QComboBox *c : panel->findChildren<QComboBox *>())
            if (c->isEditable() && c->isVisible()) modelCombo = c;
    EXPECT("AI model combo found (setup)", modelCombo != nullptr);
    if (modelCombo) testCombo(modelCombo, "AI model combo");
    if (ai) ai->trigger();
    pump(50);
    QComboBox *pathCombo = nullptr;
    if (auto *fx = mw->findChild<FileExplorer *>()) {
        for (QWidget *w = fx; w; w = w->parentWidget()) w->show();
        pump(50);
        for (QComboBox *c : fx->findChildren<QComboBox *>())
            if (c->isEditable()) pathCombo = c;
    }
    EXPECT("File Explorer path combo found (setup)", pathCombo && pathCombo->isVisible());
    if (pathCombo) testCombo(pathCombo, "File Explorer path combo");

    // Other inputs that are not plain text fields: nothing, never the document.
    auto *spin = new QSpinBox(mw->statusBar());
    auto *plain = new QComboBox(mw->statusBar());
    plain->addItems({"one", "two"});
    mw->statusBar()->addPermanentWidget(spin);
    mw->statusBar()->addPermanentWidget(plain);
    spin->show();
    plain->show();
    for (QWidget *w : {static_cast<QWidget *>(spin), static_cast<QWidget *>(plain)}) {
        reset(e, "cafe");
        QApplication::setActiveWindow(mw);
        w->setFocus();
        pump(30);
        const QString name = QString::fromLatin1(w->metaObject()->className());
        EXPECT(qPrintable(name + ": has focus (setup)"), QApplication::focusWidget() == w);
        altX(w);
        EXPECT(qPrintable(name + ": Alt+X leaves the document alone"), e->text() == "cafe");
        picker(w);
        EXPECT(qPrintable(name + ": no picker"), !visiblePicker(mw));
    }
    delete spin;
    delete plain;

    // Find and Go To are their own window: Alt+X there never reaches the document.
    reset(e, "cafe");
    QAction *find = actionWithKey(mw, "Ctrl+F");
    if (find) find->trigger();
    pump(50);
    auto *dlg = mw->findChild<FindReplaceDialog *>();
    EXPECT("Find dialog open (setup)", dlg && dlg->isVisible());
    if (dlg) {
        QApplication::setActiveWindow(dlg);
        QLineEdit *findField = dlg->findInput()->lineEdit();
        findField->setFocus();
        dlg->findInput()->setEditText("1F525");
        pump(30);
        altX(findField);
        EXPECT("Alt+X in the Find field leaves the document alone", e->text() == "cafe");
        // Alt+X is "E&xtended" in English only; elsewhere the key may type an x.
        dlg->findInput()->setEditText("1F525");
        findField->setFocus();
        pump(20);
        alt->trigger();
        EXPECT("the menu item with focus in the Find dialog changes neither",
               e->text() == "cafe" && dlg->findInput()->currentText() == "1F525");
        QAction *go = actionWithKey(mw, "Ctrl+G");
        if (go) go->trigger();
        pump(50);
        QApplication::setActiveWindow(dlg);
        QWidget *goField = QApplication::focusWidget();
        EXPECT("Go To field has focus (setup)", qobject_cast<QLineEdit *>(goField) != nullptr);
        if (goField) altX(goField);
        EXPECT("Alt+X in Go To leaves the document alone", e->text() == "cafe");
        dlg->hide();
    }

    // Focus in no text input (the tab bar): the menu item still means the editor.
    QApplication::setActiveWindow(mw);
    reset(e, "2603");
    if (auto *bar = mw->findChild<QTabBar *>()) bar->setFocus();
    pump(20);
    alt->trigger();
    EXPECT("focus on the tab bar: Alt+X converts the document", e->text() == cps({0x2603}));
    e->setFocus();
}

}  // namespace

int main(int argc, char *argv[]) {
    QTemporaryDir home;
    if (!home.isValid()) return 2;
    qputenv("HOME", home.path().toUtf8());
    qputenv("XDG_CONFIG_HOME", (home.path() + "/.config").toUtf8());
    qputenv("XDG_DATA_HOME", (home.path() + "/.local/share").toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", (home.path() + "/AppData/Roaming").toUtf8());
    qputenv("LOCALAPPDATA", (home.path() + "/AppData/Local").toUtf8());
    qputenv("USERPROFILE", home.path().toUtf8());
#endif
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("NOTEPATRA_NO_UPDATE_CHECK", "1");
    QStandardPaths::setTestModeEnabled(true);
    QApplication app(argc, argv);
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    std::printf("=== test_emoji_picker ===\n");

    QDir().mkpath(Config::appConfigDir());
    {
        QFile f(Config::appConfigDir() + QStringLiteral("/config.json"));
        f.open(QIODevice::WriteOnly);
        f.write("{\"showWelcomeOnStartup\": false, \"autoSaveIntervalSec\": 300}\n");
    }
    Config::instance().load();
    QTemporaryDir work;

    testTable();
    testSearch();

    auto *mw = new MainWindow();
    mw->resize(1000, 650);
    mw->show();
    mw->runStartupNow();
    pump(100);
    {
        QFile f(work.path() + "/t.txt");
        f.open(QIODevice::WriteOnly);
        f.write("x\n");
    }
    mw->openFile(work.path() + "/t.txt");
    pump(100);
    Editor *e = mw->currentEditor();
    EXPECT("editor open (setup)", e != nullptr);
    if (e) {
        testAltX(mw, e);
        testPicker(mw, e);
        testContextMenu(mw, e);
        testFocus(mw, e);
        e->setModified(false);
    }

    std::printf("\n=== %d passed · %d failed ===\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
