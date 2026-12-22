// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_menu_mnemonics — no two items of one menu or one dialog page share an
// Alt letter, in English.
//
// Two items with the same mnemonic make Alt+letter cycle between them instead
// of running one, and translators copy the clash. Walked:
//   - every QMenu of a real MainWindow, full and compact (macOS) menu bar,
//     submenus included, plus every other QMenu the window owns;
//   - the editor's right-click menu;
//   - the Search Results right-click menu (on a match row);
//   - each page of the Find / Replace dialog, with the dialog's own buttons;
//   - the menu bar against the window's Alt+<key> shortcuts (Alt+X, Alt+0...):
//     a top-level menu on the same key swallows the shortcut. Runs in the UI
//     language under scripts/i18n-suite.sh, so a translation cannot take it.
//     Not on macOS, which has no Alt mnemonics (a [SKIP] with its reason).

#include "editor.h"
#include "findreplace.h"
#include "mainwindow.h"
#include "searchresults.h"

#include <QAbstractButton>
#include <QAction>
#include <QApplication>
#include <QContextMenuEvent>
#include <QDir>
#include <QGroupBox>
#include <QHash>
#include <QKeySequence>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QSet>
#include <QShortcut>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTimer>
#include <QTreeWidget>
#include <QTreeWidgetItemIterator>

#include <cstdio>
#include <functional>

static int g_pass = 0, g_fail = 0;
static void check(const QString &what, bool ok, const QString &detail = QString()) {
    if (ok) {
        ++g_pass;
        std::printf("  [PASS] %s\n", qPrintable(what));
    } else {
        ++g_fail;
        std::printf("  [FAIL] %s\n", qPrintable(what));
        if (!detail.isEmpty()) std::printf("         %s\n", qPrintable(detail));
    }
}

static QString plain(const QString &t) {
    QString s = t;
    s.replace(QLatin1String("&&"), QStringLiteral("\x01"));
    s.remove(QLatin1Char('&'));
    s.replace(QStringLiteral("\x01"), QStringLiteral("&"));
    return s;
}

static QChar mnemonic(const QString &t) {
    for (int i = 0; i + 1 < t.size(); ++i) {
        if (t.at(i) != QLatin1Char('&')) continue;
        if (t.at(i + 1) == QLatin1Char('&')) { ++i; continue; }
        return t.at(i + 1).toLower();
    }
    return QChar();
}

// "letter: item, item" for every letter used more than once.
static QStringList clashes(const QStringList &texts) {
    QHash<QChar, QStringList> keys;
    QList<QChar> order;
    for (const QString &t : texts) {
        const QChar k = mnemonic(t);
        if (k.isNull()) continue;
        if (!keys.contains(k)) order << k;
        keys[k] << plain(t);
    }
    QStringList out;
    for (QChar k : order)
        if (keys.value(k).size() > 1)
            out << QStringLiteral("Alt+%1: %2").arg(k.toUpper(), keys.value(k).join(QStringLiteral(" | ")));
    return out;
}

static QStringList menuTexts(QMenu *m) {
    QStringList out;
    for (QAction *a : m->actions())
        if (!a->isSeparator() && a->isVisible()) out << a->text();
    return out;
}

// Every menu under `m`, `m` first; lazily filled menus get aboutToShow first.
static void walk(QMenu *m, const QString &path, QSet<QMenu *> &seen,
                 const std::function<void(QMenu *, const QString &)> &visit) {
    if (!m || seen.contains(m)) return;
    seen.insert(m);
    QMetaObject::invokeMethod(m, "aboutToShow", Qt::DirectConnection);
    visit(m, path);
    for (QAction *a : m->actions())
        if (a->menu()) walk(a->menu(), path + QStringLiteral(" > ") + plain(a->text()), seen, visit);
}

static int checkWindowMenus(MainWindow &mw, const QString &layout) {
    int menus = 0;
    QSet<QMenu *> seen;
    const auto visit = [&](QMenu *m, const QString &path) {
        ++menus;
        const QStringList c = clashes(menuTexts(m));
        if (!c.isEmpty()) check(QStringLiteral("%1: %2 has one item per Alt letter").arg(layout, path), false, c.join(QStringLiteral("; ")));
    };
    const int failBefore = g_fail;
    for (QAction *a : mw.menuBar()->actions())
        if (a->menu()) walk(a->menu(), plain(a->text()), seen, visit);
    for (QMenu *m : mw.findChildren<QMenu *>())
        walk(m, QStringLiteral("(%1)").arg(m->objectName().isEmpty() ? plain(m->title()) : m->objectName()), seen, visit);
    check(QStringLiteral("%1: %2 menus walked, no Alt letter used twice in one menu").arg(layout).arg(menus),
          menus > 20 && g_fail == failBefore);
    return menus;
}

// Single-key Alt shortcuts (Alt+X, not Alt+Shift+X or Ctrl+Alt+X) of every
// action and QShortcut the window owns: "Alt+X" -> who registered it.
[[maybe_unused]] static QHash<QKeySequence, QStringList> altShortcuts(MainWindow &mw) {
    QHash<QKeySequence, QStringList> out;
    auto add = [&](const QKeySequence &k, const QString &who) {
        if (k.count() != 1) return;
        const int code = k[0];
        if ((code & int(Qt::KeyboardModifierMask)) != int(Qt::AltModifier)) return;
        out[k] << who;
    };
    for (QAction *a : mw.findChildren<QAction *>())
        for (const QKeySequence &k : a->shortcuts())
            add(k, plain(a->text()).isEmpty() ? a->objectName() : plain(a->text()));
    for (QShortcut *sc : mw.findChildren<QShortcut *>())
        add(sc->key(), sc->objectName().isEmpty() ? QStringLiteral("QShortcut") : sc->objectName());
    return out;
}

static void checkMenuBarVsAltShortcuts(MainWindow &mw) {
#ifdef Q_OS_MACOS
    // macOS has no Alt menu mnemonics: Qt turns them off there
    // (qt_sequence_no_mnemonics = true in qkeysequence.cpp, so
    // QKeySequence::mnemonic() is always empty and the menu bar registers no
    // Alt+letter), and Toggle Unicode is Ctrl+Alt+X, not Alt+X
    // (shortcut_hints.h). A menu title cannot swallow an Alt+<key> shortcut.
    // The check below proves the premise, so a Qt that turns mnemonics on
    // fails here instead of skipping.
    check(QStringLiteral("macOS: Qt gives menu titles no Alt mnemonic"),
          QKeySequence::mnemonic(QStringLiteral("E&xit")).isEmpty() &&
              mw.menuBar()->actions().size() >= 5);
    std::printf("  [SKIP] menu bar vs Alt+<key>: macOS menus have no Alt mnemonics\n");
#else
    const QHash<QKeySequence, QStringList> alt = altShortcuts(mw);
    check(QStringLiteral("the window has Alt+<key> shortcuts to check (%1)").arg(alt.size()),
          alt.contains(QKeySequence(QStringLiteral("Alt+X"))));
    int menus = 0;
    const int failBefore = g_fail;
    for (QAction *a : mw.menuBar()->actions()) {
        if (!a->menu() || !a->isVisible()) continue;
        ++menus;
        const QKeySequence key = QKeySequence::mnemonic(a->text());
        if (key.isEmpty() || !alt.contains(key)) continue;
        check(QStringLiteral("menu bar: %1 does not take %2").arg(plain(a->text()), key.toString()),
              false, QStringLiteral("%1 is the shortcut of: %2")
                         .arg(key.toString(), alt.value(key).join(QStringLiteral(" | "))));
    }
    check(QStringLiteral("menu bar: %1 top-level menus, none on an Alt+<key> shortcut").arg(menus),
          menus >= 5 && g_fail == failBefore);
#endif
}

// Opens a popup with `open`, returns the texts of the menu that showed.
static QStringList popupTexts(const std::function<void()> &open, bool *shown) {
    QStringList texts;
    *shown = false;
    QTimer::singleShot(0, [&]() {
        if (auto *m = qobject_cast<QMenu *>(QApplication::activePopupWidget())) {
            *shown = true;
            texts = menuTexts(m);
            m->close();
        }
    });
    open();
    QApplication::processEvents();
    return texts;
}

// Buttons, group boxes and labels under `w` (a dialog page), visible or not.
static QStringList widgetTexts(QWidget *w, const QSet<QWidget *> &skip = {}) {
    QStringList out;
    for (QWidget *c : w->findChildren<QWidget *>()) {
        bool skipped = false;
        for (QWidget *s : skip)
            if (s == c || s->isAncestorOf(c)) skipped = true;
        if (skipped) continue;
        if (auto *b = qobject_cast<QAbstractButton *>(c)) out << b->text();
        else if (auto *g = qobject_cast<QGroupBox *>(c)) out << g->title();
        else if (auto *l = qobject_cast<QLabel *>(c)) out << l->text();
    }
    return out;
}

int main(int argc, char *argv[]) {
    QTemporaryDir cfg;
    qputenv("XDG_CONFIG_HOME", cfg.path().toUtf8());
    qputenv("XDG_DATA_HOME", cfg.path().toUtf8());
    qputenv("HOME", cfg.path().toUtf8());
#ifdef Q_OS_WIN
    qputenv("APPDATA", cfg.path().toUtf8());
    qputenv("LOCALAPPDATA", cfg.path().toUtf8());
    qputenv("USERPROFILE", cfg.path().toUtf8());
#endif
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("NOTEPATRA_NO_UPDATE_CHECK", "1");
    QApplication app(argc, argv);
    QTimer::singleShot(100000, []() {
        std::printf("WATCHDOG: test_menu_mnemonics wedged\n");
        std::fflush(stdout);
        std::_Exit(3);
    });
    setvbuf(stdout, nullptr, _IONBF, 0);
    std::printf("=== test_menu_mnemonics ===\n");

    std::printf("-- compact (macOS) menu bar --\n");
    {
        qputenv("NOTEPATRA_TEST_COMPACT_MENUBAR", "1");
        MainWindow mw(true);
        mw.show();
        QApplication::processEvents();
        checkWindowMenus(mw, QStringLiteral("compact"));
    }

    std::printf("-- full menu bar --\n");
    qputenv("NOTEPATRA_TEST_COMPACT_MENUBAR", "0");
    MainWindow mw(true);
    mw.show();
    QApplication::processEvents();
    checkWindowMenus(mw, QStringLiteral("full"));

    std::printf("-- menu bar vs Alt+<key> shortcuts --\n");
    checkMenuBarVsAltShortcuts(mw);

    std::printf("-- editor right-click menu --\n");
    {
        // The window opens on Welcome; File > New (Ctrl+N) opens an editor tab.
        for (QAction *a : mw.findChildren<QAction *>())
            if (a->shortcut() == QKeySequence(QKeySequence::New)) { a->trigger(); break; }
        QApplication::processEvents();
        Editor *ed = mw.currentEditor();
        check("an editor tab exists", ed != nullptr);
        if (ed) {
            ed->setText(QStringLiteral("x = 1\n"));
            ed->selectAll();
            bool shown = false;
            const QStringList texts = popupTexts([ed]() {
                QContextMenuEvent ev(QContextMenuEvent::Mouse, QPoint(5, 5), ed->viewport()->mapToGlobal(QPoint(5, 5)));
                QApplication::sendEvent(ed->viewport(), &ev);
            }, &shown);
            check("the editor menu opened", shown && texts.size() > 8, texts.join(QStringLiteral(" | ")));
            const QStringList c = clashes(texts);
            check("editor menu: one item per Alt letter", c.isEmpty(), c.join(QStringLiteral("; ")));
        }
    }

    std::printf("-- Search Results right-click menu --\n");
    {
        SearchResultsPanel *panel = mw.searchResults();
        check("the Search Results panel exists", panel != nullptr);
        if (panel) {
            panel->beginSession(QStringLiteral("needle"));
            panel->addFileSection(QDir(cfg.path()).filePath(QStringLiteral("a.txt")), 1);
            panel->addResultLine(3, QStringLiteral("a needle here"), QStringLiteral("needle"));
            panel->setHeader(QStringLiteral("needle"), 1, 1);
            QTreeWidget *tree = panel->findChild<QTreeWidget *>();
            QTreeWidgetItem *match = nullptr;
            for (QTreeWidgetItemIterator it(tree); *it; ++it)
                if ((*it)->data(0, Qt::UserRole).toInt() > 0) match = *it;
            check("a match row exists", match != nullptr);
            if (tree && match) {
                panel->show();
                tree->scrollToItem(match);
                const QPoint pos = tree->visualItemRect(match).center();
                bool shown = false;
                const QStringList texts = popupTexts([tree, pos]() {
                    emit tree->customContextMenuRequested(pos);
                }, &shown);
                check("the results menu opened on the match row",
                      shown && texts.contains(QCoreApplication::translate("SearchResultsPanel", "Copy &Path")),
                      texts.join(QStringLiteral(" | ")));
                const QStringList c = clashes(texts);
                check("results menu: one item per Alt letter", c.isEmpty(), c.join(QStringLiteral("; ")));
            }
        }
    }

    std::printf("-- Find / Replace dialog --\n");
    {
        FindReplaceDialog dlg(&mw);
        QTabWidget *tabs = dlg.findChild<QTabWidget *>();
        check("the dialog has its tab pages", tabs && tabs->count() >= 4);
        if (tabs) {
            QSet<QWidget *> pages;
            for (int i = 0; i < tabs->count(); ++i) pages.insert(tabs->widget(i));
            const QStringList common = widgetTexts(&dlg, pages);
            for (int i = 0; i < tabs->count(); ++i) {
                const QStringList texts = common + widgetTexts(tabs->widget(i));
                const QStringList c = clashes(texts);
                check(QStringLiteral("Find dialog, %1 page: one control per Alt letter")
                          .arg(plain(tabs->tabText(i))),
                      c.isEmpty(), c.join(QStringLiteral("; ")));
            }
        }
    }

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
