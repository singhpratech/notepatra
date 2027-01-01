// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_i18n_live_switch — Preferences > General > Interface language applies
// at once, in the whole running window, with nothing the user had lost.
//
// 1. Fresh: for every language (English and every bundled catalogue) a new
//    MainWindow is built in that language, as at startup after choosing it,
//    and the same surfaces are opened in it (below); every text it shows is
//    recorded, plus the Preferences dialog opened from its menu.
// 2. Live: one MainWindow is built in English, the same surfaces opened and
//    user state made (a modified tab with a selection and undo history, text
//    typed in the AI prompt and not sent, a Find text, a terminal tab, the
//    on-screen keyboard open, phonetic typing on). Then, through the real
//    Preferences dialog (combo + Apply, then OK), it switches to every
//    language in turn and back to English. After each Apply the open dialog
//    must equal a fresh one; after OK the window must equal the fresh window
//    of that language, text for text (menus and submenus, every action and
//    its tool tip, docks, panels, status bar, tab bars, toolbars, combo and
//    list items, headers, the Welcome tab, the Find dialog, the keyboard).
//    The user state must be intact after every switch, and undo/redo still
//    work at the end.
// Surfaces: the Welcome tab, a Terminal tab, an editor tab, the AI dock, the
//    Find dialog, the on-screen keyboard, Preferences (after the switch).
// Vacuity: the texts compared number in the hundreds, English and Japanese
//    differ in hundreds of them, and a probe label whose text cannot be
//    traced back to its message (a translation with a character appended)
//    must show up as the one difference of the first switch.
// Compared: what the user can read. Not compared: document text, typed
//    input, terminal output, file-system listings.

#include "aipanel.h"
#include "config.h"
#include "editor.h"
#include "findreplace.h"
#include "mainwindow.h"
#include "numerals.h"
#include "preferences.h"
#include "tabmanager.h"
#include "terminal.h"
#include "typing_composer.h"
#include "typing_schemes.h"
#include "ui_language.h"
#include "vkeyboard.h"
#include "vkeyboard_layout.h"

#include <QAbstractButton>
#include <QAbstractItemView>
#include <QAction>
#include <QApplication>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QDoubleSpinBox>
#include <QElapsedTimer>
#include <QThread>
#include <QFileSystemModel>
#include <QGroupBox>
#include <QHash>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QNetworkReply>
#include <QPlainTextEdit>
#include <QPointer>
#include <QProgressBar>
#include <QPushButton>
#include <QSet>
#include <QSpinBox>
#include <QStatusBar>
#include <QTabBar>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTextEdit>
#include <QTimer>
#include <QToolBox>
#include <Qsci/qsciscintilla.h>

#include <cstdio>
#include <functional>

namespace {

int g_fail = 0;
int g_pass = 0;

void check(bool ok, const QString &what) {
    if (ok) {
        ++g_pass;
    } else {
        ++g_fail;
        std::printf("  FAIL %s\n", qPrintable(what));
    }
    std::fflush(stdout);
}

void pump(int rounds = 5) {
    for (int i = 0; i < rounds; ++i) QApplication::processEvents();
}

const char kProbe[] = "liveSwitchProbe";
const QString kTyped = QStringLiteral("hello live switch\nsecond line\n");
const QString kPrompt = QStringLiteral("an unsent question about the code");
const QString kNeedle = QStringLiteral("needle");

// ── What the user can read ────────────────────────────────────────────────

QString segment(QObject *o) {
    QString s = QString::fromLatin1(o->metaObject()->className());
    if (!o->objectName().isEmpty()) s += QLatin1Char('#') + o->objectName();
    return s;
}

bool underScintilla(QObject *o) {
    for (QObject *p = o; p; p = p->parent())
        if (qobject_cast<QsciScintilla *>(p)) return true;
    return false;
}

// Content, not UI: terminal output, a generated password or key.
bool underTerminal(QObject *o) {
    for (QObject *p = o; p; p = p->parent())
        if (qobject_cast<TerminalWidget *>(p) || p->inherits("PasswordGenPanel")) return true;
    return false;
}

QString pathOf(QObject *o, QObject *root) {
    QStringList parts;
    for (QObject *p = o; p && p != root; p = p->parent()) parts.prepend(segment(p));
    return parts.join(QLatin1Char('/'));
}

class Snapshot {
public:
    QStringList lines;

    void add(QObject *o, QObject *root, const char *what, const QString &text) {
        if (text.isEmpty()) return;
        static const QString dump = qEnvironmentVariable("NP_LIVE_DUMP");
        if (!dump.isEmpty() && text.contains(dump))
            std::printf("    DUMP %p %s|%s|%s\n", (void *)o, qPrintable(pathOf(o, root)), what, qPrintable(text));
        lines << pathOf(o, root) + QLatin1Char('|') + QLatin1String(what) + QLatin1Char('|') + text;
    }

    QSet<QAction *> seenActions;  // one entry per action, however many widgets show it

    void action(QAction *a, QObject *root) {
        if (seenActions.contains(a)) return;
        seenActions.insert(a);
        add(a, root, "text", a->text());
        add(a, root, "toolTip", a->toolTip());
        add(a, root, "statusTip", a->statusTip());
        add(a, root, "iconText", a->iconText());
        add(a, root, "whatsThis", a->whatsThis());
    }

    void model(QObject *owner, QObject *root, QAbstractItemModel *m) {
        if (!m) return;
        for (int c = 0; c < m->columnCount(); ++c) {
            add(owner, root, "header", m->headerData(c, Qt::Horizontal).toString());
            add(owner, root, "headerTip", m->headerData(c, Qt::Horizontal, Qt::ToolTipRole).toString());
        }
        if (qobject_cast<QFileSystemModel *>(m)) return;  // the disk, not the UI
        for (QObject *p = owner; p; p = p->parent())
            if (p->inherits("FileExplorer")) return;  // file names and dates
        int budget = 2000;
        std::function<void(const QModelIndex &, int)> rows = [&](const QModelIndex &parent, int depth) {
            for (int r = 0; r < m->rowCount(parent) && budget > 0; ++r)
                for (int c = 0; c < m->columnCount(parent) && budget > 0; ++c) {
                    const QModelIndex i = m->index(r, c, parent);
                    --budget;
                    add(owner, root, "item", i.data(Qt::DisplayRole).toString());
                    add(owner, root, "itemTip", i.data(Qt::ToolTipRole).toString());
                    if (c == 0 && depth < 4) rows(i, depth + 1);
                }
        };
        rows(QModelIndex(), 0);
    }

    void widget(QWidget *w, QObject *root) {
        if (underScintilla(w)) return;
        add(w, root, "windowTitle", w->windowTitle());
        add(w, root, "toolTip", w->toolTip());
        add(w, root, "statusTip", w->statusTip());
        add(w, root, "whatsThis", w->whatsThis());
        add(w, root, "accessibleName", w->accessibleName());
        add(w, root, "accessibleDescription", w->accessibleDescription());
        if (auto *l = qobject_cast<QLabel *>(w)) add(w, root, "text", l->text());
        if (auto *b = qobject_cast<QAbstractButton *>(w)) add(w, root, "text", b->text());
        if (auto *g = qobject_cast<QGroupBox *>(w)) add(w, root, "title", g->title());
        if (auto *e = qobject_cast<QLineEdit *>(w)) {
            add(w, root, "placeholder", e->placeholderText());
            // Typed text is the user's; a read-only field is the UI's.
            if (e->isReadOnly() && !underTerminal(w)) add(w, root, "text", e->text());
        }
        if (auto *e = qobject_cast<QTextEdit *>(w)) {
            add(w, root, "placeholder", e->placeholderText());
            if (e->isReadOnly() && !underTerminal(w)) add(w, root, "text", e->toPlainText());
        }
        if (auto *e = qobject_cast<QPlainTextEdit *>(w)) {
            add(w, root, "placeholder", e->placeholderText());
            if (e->isReadOnly() && !underTerminal(w)) add(w, root, "text", e->toPlainText());
        }
        if (auto *c = qobject_cast<QComboBox *>(w)) {
#if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
            add(w, root, "placeholder", c->placeholderText());
#endif
            for (int i = 0; i < c->count(); ++i) {
                add(w, root, "item", c->itemText(i));
                add(w, root, "itemTip", c->itemData(i, Qt::ToolTipRole).toString());
            }
        }
        if (auto *t = qobject_cast<QTabBar *>(w))
            for (int i = 0; i < t->count(); ++i) {
                add(w, root, "tab", t->tabText(i));
                add(w, root, "tabTip", t->tabToolTip(i));
            }
        if (auto *t = qobject_cast<QToolBox *>(w))
            for (int i = 0; i < t->count(); ++i) add(w, root, "page", t->itemText(i));
        if (auto *s = qobject_cast<QSpinBox *>(w)) {
            add(w, root, "prefix", s->prefix());
            add(w, root, "suffix", s->suffix());
            add(w, root, "special", s->specialValueText());
        }
        if (auto *s = qobject_cast<QDoubleSpinBox *>(w)) {
            add(w, root, "prefix", s->prefix());
            add(w, root, "suffix", s->suffix());
            add(w, root, "special", s->specialValueText());
        }
        if (auto *p = qobject_cast<QProgressBar *>(w)) add(w, root, "format", p->format());
        if (auto *v = qobject_cast<QAbstractItemView *>(w)) {
            if (!qobject_cast<QComboBox *>(w->parent()) && !(w->parentWidget() &&
                                                             w->parentWidget()->parentWidget() &&
                                                             qobject_cast<QComboBox *>(w->parentWidget()->parentWidget())))
                model(w, root, v->model());
        }
        for (QAction *a : w->actions()) action(a, root);
    }

    static Snapshot of(QWidget *root) {
        Snapshot s;
        s.widget(root, root);
        for (QWidget *w : root->findChildren<QWidget *>()) s.widget(w, root);
        for (QAction *a : root->findChildren<QAction *>())
            if (!underScintilla(a)) s.action(a, root);
        s.lines.sort();
        return s;
    }
};

// Lines only in a / only in b (multisets).
QPair<QStringList, QStringList> diff(const QStringList &a, const QStringList &b) {
    QHash<QString, int> count;
    for (const QString &l : a) ++count[l];
    for (const QString &l : b) --count[l];
    QStringList onlyA, onlyB;
    for (auto it = count.cbegin(); it != count.cend(); ++it) {
        for (int i = 0; i < it.value(); ++i) onlyA << it.key();
        for (int i = 0; i < -it.value(); ++i) onlyB << it.key();
    }
    onlyA.sort();
    onlyB.sort();
    return {onlyA, onlyB};
}

bool sameTexts(const QString &what, const QStringList &live, const QStringList &fresh,
               const QString &ignoreProbe = QString()) {
    auto d = diff(live, fresh);
    if (!ignoreProbe.isEmpty()) {
        d.first.erase(std::remove_if(d.first.begin(), d.first.end(),
                                     [&](const QString &l) { return l.contains(ignoreProbe); }),
                      d.first.end());
        d.second.erase(std::remove_if(d.second.begin(), d.second.end(),
                                      [&](const QString &l) { return l.contains(ignoreProbe); }),
                       d.second.end());
    }
    const bool same = d.first.isEmpty() && d.second.isEmpty();
    check(same, QStringLiteral("%1: %2 text(s) differ from a fresh start (%3 compared)")
                    .arg(what).arg(d.first.size() + d.second.size()).arg(fresh.size()));
    if (!same) {
        int shown = 0;
        for (const QString &l : d.first)
            if (shown++ < 80) std::printf("      live : %s\n", qPrintable(l));
        shown = 0;
        for (const QString &l : d.second)
            if (shown++ < 80) std::printf("      fresh: %s\n", qPrintable(l));
    }
    return same;
}

// ── Driving the window ────────────────────────────────────────────────────

QAction *actionFor(MainWindow &mw, const char *context, const char *source) {
    const QString text = QCoreApplication::translate(context, source);
    for (QAction *a : mw.findChildren<QAction *>())
        if (a->text() == text) return a;
    return nullptr;
}

QAction *featureAction(MainWindow &mw, const QString &id) {
    for (QAction *a : mw.findChildren<QAction *>())
        if (a->property("npFeatureAction").toString() == id) return a;
    return nullptr;
}

QAction *preferencesAction(MainWindow &mw) {
    for (QAction *a : mw.findChildren<QAction *>())
        if (a->menuRole() == QAction::PreferencesRole) return a;
    return nullptr;
}

// What a user does in a window before switching (and the fresh windows get
// the same, so both show the same state).
struct Surfaces {
    QPointer<Editor> editor;
    QPointer<TerminalWidget> terminal;
    QPointer<AIPanel> ai;
    QPointer<FindReplaceDialog> find;
};

Surfaces open(MainWindow &mw) {
    Surfaces s;
    // Large enough that Tahni with AI dock + Function List + Search Results
    // + On-Screen Keyboard all open stays away from fitPanes()'s narrow-screen
    // slim-guide cliff across language splitter-width differences (e.g. Hindi
    // vs English on macOS).
    mw.resize(1440, 960);
    mw.show();
    mw.runStartupNow();
    pump();
    bool hasEditor = false;
    for (QTabWidget *tw : mw.findChildren<QTabWidget *>())
        for (int i = 0; i < tw->count(); ++i) hasEditor = hasEditor || qobject_cast<Editor *>(tw->widget(i));
    if (!hasEditor)
        if (QAction *n = actionFor(mw, "MainWindow", "&New")) n->trigger();
    // The probe: a translated text with a character appended cannot be traced
    // back to its message, so a live switch leaves it as it was.
    auto *probe = new QLabel(QCoreApplication::translate("MainWindow", "&File") + QStringLiteral(" ·"),
                             mw.statusBar());
    probe->setObjectName(QString::fromLatin1(kProbe));
    // The untitled editor tab.
    for (QTabWidget *tw : mw.findChildren<QTabWidget *>())
        for (int i = 0; i < tw->count() && !s.editor; ++i)
            if (auto *e = qobject_cast<Editor *>(tw->widget(i))) s.editor = e;
    if (QAction *welcome = actionFor(mw, "MainWindow", "Show Welcome Tab")) welcome->trigger();
    check(mw.findChildren<QTabWidget *>().size() > 0, QStringLiteral("window has tabs"));
    // Every tool tab that opens without asking anything (Compare asks for
    // two files), Tahni (Tools > Tahni), the Function List and
    // Search Results.
    for (const char *id : {"Terminal", "ProjectSearch", "RESTClient", "Diagram", "PasswordGenerator",
                           "SQLFormatter", "JSONTools", "HTMLTools", "BracketTools", "Noter"}) {
#ifdef Q_OS_WIN
        // Noter (English only) can raise a notice box, and any QMessageBox
        // crashes the offscreen platform on Windows.
        if (qstrcmp(id, "Noter") == 0) continue;
#endif
        QAction *a = featureAction(mw, QString::fromLatin1(id));
        check(a != nullptr, QStringLiteral("tool action %1 found").arg(QLatin1String(id)));
        if (a) a->trigger();
        pump();
    }
    QAction *git = featureAction(mw, QStringLiteral("Git"));
    check(git != nullptr, QStringLiteral("Tools > Tahni found"));
    if (git) git->trigger();
    if (QAction *fl = actionFor(mw, "MainWindow", "Function List")) fl->trigger();
    mw.searchResults()->setVisible(true);
    pump();
    s.terminal = mw.findChild<TerminalWidget *>();
    // Back to the editor tab: current, modified, a selection, undo history.
    for (QTabWidget *tw : mw.findChildren<QTabWidget *>()) {
        const int i = tw->indexOf(s.editor);
        if (i >= 0) tw->setCurrentIndex(i);
    }
    if (s.editor) {
        s.editor->insert(kTyped);
        s.editor->setSelection(0, 0, 0, 5);
    }
    mw.setAiDockVisible(true);
    pump();
    for (AIPanel *p : mw.findChildren<AIPanel *>())
        if (p->isVisible()) s.ai = p;
    if (s.ai) s.ai->promptInput()->setPlainText(kPrompt);
    if (QAction *f = actionFor(mw, "MainWindow", "&Find...")) f->trigger();
    pump();
    s.find = mw.findChild<FindReplaceDialog *>();
    if (s.find) s.find->findInput()->setEditText(kNeedle);
    mw.setOnScreenKeyboardVisible(true);
    mw.setTypingEnabled(true);
    if (s.editor) s.editor->setFocus();
    pump();
    return s;
}

// Tahni is out of sight when the language changes, and Qt lays out a hidden
// splitter only when it is shown again; the user sees it only then. Both
// windows show it once, then the editor again, before they are compared.
void lookAtTahni(MainWindow &mw, Editor *editor) {
    QWidget *git = mw.findChild<QWidget *>(QStringLiteral("gitTool"));
    bool shown = false;
    for (QTabWidget *tw : mw.findChildren<QTabWidget *>()) {
        const int i = git ? tw->indexOf(git) : -1;
        if (i < 0) continue;
        const int was = tw->currentIndex();
        tw->setCurrentIndex(i);
        pump();
        shown = shown || git->isVisible();
        tw->setCurrentIndex(was);
        pump();
    }
    check(shown, QStringLiteral("the Tahni tab was shown before the comparison"));
    if (editor) editor->setFocus();
    pump();
}

// Lets the window's timers run (word count, deferred layout, the AI
// backend probe failing offline), so both windows are compared at rest.
void settle(int ms = 1200) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        QApplication::processEvents(QEventLoop::AllEvents, 50);
        // processEvents() leaves deleteLater()'d widgets alive; a modal
        // dialog's event loop (Preferences) deletes them. Delete them here
        // too, or the windows differ by widgets already thrown away.
        QCoreApplication::sendPostedEvents(nullptr, QEvent::DeferredDelete);
        QThread::msleep(10);
    }
}

// The AI backend checks have answered (the AI panel's model list, every
// Ollama status bar, Noter's model list), in a new window as in the old one.
// Offline, Linux refuses a local connection at once but Windows only after
// about 2 s: a window compared sooner still says "checking".
// What a wait that ran out was still waiting for.
void printPendingAiChecks(QObject *root) {
    for (AIPanel *p : root->findChildren<AIPanel *>())
        if (p->detectingModels())
            std::printf("    still detecting models: AI panel (visible %d)\n", int(p->isVisible()));
    for (QNetworkReply *r : root->findChildren<QNetworkReply *>())
        if (r->isRunning())
            std::printf("    still running: %s\n",
                        qPrintable(r->url().toString(QUrl::RemoveUserInfo | QUrl::RemoveQuery)));
}

void waitForAiChecks(MainWindow &mw) {
    QElapsedTimer t;
    t.start();
    bool done = false;
    while (!done && t.elapsed() < 20000) {
        done = true;
        for (AIPanel *p : mw.findChildren<AIPanel *>()) done = done && !p->detectingModels();
        for (QNetworkReply *r : mw.findChildren<QNetworkReply *>()) done = done && !r->isRunning();
        if (!done) settle(100);
    }
    check(done, QStringLiteral("the AI backend checks answered (%1 ms)").arg(t.elapsed()));
    if (!done) printPendingAiChecks(&mw);
}

// Menus filled on aboutToShow get filled, as when the user opens them.
void openMenus(MainWindow &mw) {
    settle();
    waitForAiChecks(mw);
    QSet<QMenu *> seen;
    std::function<void(QMenu *)> visit = [&](QMenu *m) {
        if (!m || seen.contains(m)) return;
        seen.insert(m);
        QMetaObject::invokeMethod(m, "aboutToShow");
        for (QAction *a : m->actions()) visit(a->menu());
    };
    for (QAction *a : mw.menuBar()->actions()) visit(a->menu());
    pump();
}

// Opens Preferences from the menu (a modal exec()) and runs `inside` on it.
void withPreferences(MainWindow &mw, const std::function<void(PreferencesDialog *)> &inside) {
    QAction *prefs = preferencesAction(mw);
    check(prefs != nullptr, QStringLiteral("Preferences action found"));
    if (!prefs) return;
    bool ran = false;
    QTimer::singleShot(0, [&]() {
        auto *dlg = qobject_cast<PreferencesDialog *>(QApplication::activeModalWidget());
        ran = dlg != nullptr;
        if (!dlg) return;
        pump(2);
        inside(dlg);
        if (dlg->isVisible()) dlg->reject();
    });
    prefs->trigger();
    check(ran, QStringLiteral("Preferences opened from the menu"));
    pump();
}

QPushButton *dialogButton(QDialog *dlg, QDialogButtonBox::StandardButton which) {
    auto *box = dlg->findChild<QDialogButtonBox *>();
    return box ? box->button(which) : nullptr;
}

struct Fresh {
    QStringList window, preferences;
};

void resetChoicesFor(const QString &code) {
    // As Preferences leaves them after choosing `code`: its typing language
    // and keyboard layout follow it.
    Config &cfg = Config::instance();
    cfg.uiLanguage = code;
    cfg.typingScheme.clear();
    cfg.vkbLayout.clear();
    cfg.save();
}

}  // namespace

int main(int argc, char *argv[]) {
    QTemporaryDir cfgDir;
    if (!cfgDir.isValid()) return 2;
    const QByteArray h = QDir::toNativeSeparators(cfgDir.path()).toUtf8();
    qputenv("XDG_CONFIG_HOME", h);
    qputenv("XDG_DATA_HOME", h);
    qputenv("XDG_CACHE_HOME", h);
    qputenv("HOME", h);
    qputenv("APPDATA", h);
    qputenv("LOCALAPPDATA", h);
    qputenv("USERPROFILE", h);
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qunsetenv("NOTEPATRA_UI_LANGUAGE");
    setvbuf(stdout, nullptr, _IONBF, 0);
    QApplication app(argc, argv);
    QTimer::singleShot(560000, []() {
        std::printf("WATCHDOG: test_i18n_live_switch wedged\n");
        std::fflush(stdout);
        std::_Exit(3);
    });
    std::printf("=== test_i18n_live_switch ===\n");

    QStringList codes;
    for (const UiLanguage::Language &l : UiLanguage::availableLanguages()) codes << l.code;
    check(codes.size() >= 9, QStringLiteral("bundled languages: %1").arg(codes.join(QLatin1Char(','))));
    const QStringList all = QStringList{UiLanguage::englishCode()} + codes;

    // ── 1. Fresh windows ──
    QHash<QString, Fresh> fresh;
    for (const QString &code : all) {
        resetChoicesFor(code);
        const QString got = UiLanguage::install(app, code);
        check(got == code, QStringLiteral("[%1] installed (got %2)").arg(code, got));
        npSetNativeDigits(npNativeDigitsWanted(got, Config::instance().uiNumerals));
        MainWindow mw(true);
        const Surfaces opened = open(mw);
        lookAtTahni(mw, opened.editor);
        openMenus(mw);
        Fresh f;
        f.window = Snapshot::of(&mw).lines;
        withPreferences(mw, [&](PreferencesDialog *dlg) { f.preferences = Snapshot::of(dlg).lines; });
        fresh.insert(code, f);
        std::printf("  fresh [%s]: %d window texts, %d Preferences texts\n", qPrintable(code),
                    int(f.window.size()), int(f.preferences.size()));
        if (opened.editor) opened.editor->setModified(false);  // no "Save changes?" on close
        mw.close();
        pump();
    }

    // Vacuity: hundreds of texts, and they really change with the language.
    const Fresh &en = fresh[UiLanguage::englishCode()];
    check(en.window.size() > 1000, QStringLiteral("the window shows > 1000 texts (%1)").arg(en.window.size()));
    check(en.preferences.size() > 100,
          QStringLiteral("Preferences shows > 100 texts (%1)").arg(en.preferences.size()));
    if (fresh.contains(QStringLiteral("ja"))) {
        const auto d = diff(en.window, fresh[QStringLiteral("ja")].window);
        check(d.first.size() > 500,
              QStringLiteral("English and Japanese differ in > 500 window texts (%1)").arg(d.first.size()));
    }

    // No credit to another product in the UI, in any language (owner
    // decision): the Compare action's tooltip named a Notepad++ plugin and
    // its author. Source comments may keep the credit.
    {
        QStringList credits;
        int tooltips = 0;
        for (auto it = fresh.cbegin(); it != fresh.cend(); ++it)
            for (const QString &l : it.value().window + it.value().preferences) {
                tooltips += l.contains(QLatin1String("|toolTip|"));
                if (l.contains(QLatin1String("ComparePlus"), Qt::CaseInsensitive) ||
                    l.contains(QLatin1String("pnedev"), Qt::CaseInsensitive) ||
                    l.contains(QLatin1String("Pavel Nedev")))
                    credits << QStringLiteral("[%1] %2").arg(it.key(), l.left(160));
            }
        check(tooltips > 500, QStringLiteral("the walk reads tooltips (%1)").arg(tooltips));
        check(credits.isEmpty(), QStringLiteral("no other product is credited in the UI: %1")
                                     .arg(credits.mid(0, 3).join(QStringLiteral(" / "))));
    }

    // ── 2. One window, switched live ──
    resetChoicesFor(UiLanguage::englishCode());
    UiLanguage::install(app, UiLanguage::englishCode());
    npSetNativeDigits(false);
    {
        MainWindow mw(true);
        Surfaces s = open(mw);
        check(s.editor && s.terminal && s.ai && s.find,
              QStringLiteral("surfaces opened (editor %1, terminal %2, AI dock %3, Find %4)")
                  .arg(!s.editor.isNull()).arg(!s.terminal.isNull()).arg(!s.ai.isNull()).arg(!s.find.isNull()));
        if (!(s.editor && s.terminal && s.ai && s.find)) return 1;
        QPointer<TerminalWidget> terminal = s.terminal;
        const int tabs = mw.findChildren<QTabWidget *>().isEmpty() ? 0
                         : mw.findChildren<QTabWidget *>().first()->count();

        QStringList order = codes;
        order << UiLanguage::englishCode();
        QString previous = UiLanguage::englishCode();
        bool first = true;
        for (const QString &code : order) {
            std::printf("-- %s -> %s --\n", qPrintable(previous), qPrintable(code));
            bool applied = false;
            withPreferences(mw, [&](PreferencesDialog *dlg) {
                auto *combo = dlg->findChild<QComboBox *>(QStringLiteral("uiLanguageCombo"));
                QPushButton *apply = dialogButton(dlg, QDialogButtonBox::Apply);
                QPushButton *ok = dialogButton(dlg, QDialogButtonBox::Ok);
                if (!combo || !apply || !ok) return;
                combo->setCurrentIndex(combo->findData(code));
                apply->click();
                pump();
                applied = UiLanguage::inEffect() == code;
                // The open dialog itself, after Apply.
                sameTexts(QStringLiteral("[%1] Preferences after Apply").arg(code),
                          Snapshot::of(dlg).lines, fresh[code].preferences);
                ok->click();
            });
            check(applied, QStringLiteral("[%1] Apply put the language in effect (in effect: %2)")
                               .arg(code, UiLanguage::inEffect()));
            lookAtTahni(mw, s.editor);
            openMenus(mw);
            const QStringList live = Snapshot::of(&mw).lines;
            if (first) {
                // Vacuity: the probe, which cannot be traced back, is caught.
                const auto d = diff(live, fresh[code].window);
                bool probeCaught = false;
                for (const QString &l : d.first) probeCaught = probeCaught || l.contains(QLatin1String(kProbe));
                check(probeCaught, QStringLiteral("[%1] the comparison catches a text left as it was (probe)").arg(code));
                first = false;
            }
            sameTexts(QStringLiteral("[%1] window after the switch").arg(code), live, fresh[code].window,
                      QString::fromLatin1(kProbe));
            // A dialog opened afterwards.
            withPreferences(mw, [&](PreferencesDialog *dlg) {
                sameTexts(QStringLiteral("[%1] Preferences opened after the switch").arg(code),
                          Snapshot::of(dlg).lines, fresh[code].preferences);
            });

            // Nothing the user had is lost.
            check(!s.editor.isNull() && s.editor->text() == kTyped && s.editor->isModified(),
                  QStringLiteral("[%1] the modified tab keeps its text").arg(code));
            int l1 = -1, c1 = -1, l2 = -1, c2 = -1;
            if (s.editor) s.editor->getSelection(&l1, &c1, &l2, &c2);
            check(l1 == 0 && c1 == 0 && l2 == 0 && c2 == 5,
                  QStringLiteral("[%1] the selection is kept").arg(code));
            check(!s.ai.isNull() && s.ai->promptInput()->toPlainText() == kPrompt,
                  QStringLiteral("[%1] the unsent AI prompt is kept").arg(code));
            check(mw.isAiDockVisible(), QStringLiteral("[%1] the AI dock stays open").arg(code));
            check(!s.find.isNull() && s.find->findInput()->currentText() == kNeedle,
                  QStringLiteral("[%1] the Find text is kept").arg(code));
            check(!terminal.isNull(), QStringLiteral("[%1] the terminal is the same one").arg(code));
            const int tabsNow = mw.findChildren<QTabWidget *>().isEmpty() ? 0
                                : mw.findChildren<QTabWidget *>().first()->count();
            check(tabsNow == tabs, QStringLiteral("[%1] tab count kept (%2, was %3)").arg(code).arg(tabsNow).arg(tabs));
            // The keyboard and phonetic typing follow the new language.
            VirtualKeyboard *vkb = mw.onScreenKeyboard();
            check(vkb && vkb->isOpen() && vkb->layoutId() == Vk::defaultLayoutFor(code),
                  QStringLiteral("[%1] the open keyboard shows the language's layout (%2, want %3)")
                      .arg(code, vkb ? vkb->layoutId() : QStringLiteral("none"), Vk::defaultLayoutFor(code)));
            check(mw.typingEnabled() && mw.typingComposer() &&
                      mw.typingComposer()->scheme() == npTypingSchemeFor(QString(), code).id,
                  QStringLiteral("[%1] phonetic typing follows the language").arg(code));
            check(npNativeDigitsActive() == npNativeDigitsWanted(code, Config::instance().uiNumerals),
                  QStringLiteral("[%1] digits follow the language").arg(code));
            previous = code;
        }

        // A tool tab's name in the status bar follows the switch (the tab bar
        // is re-translated by the walk, after LanguageChange).
        if (TabManager *tm = mw.findChild<TabManager *>()) {
            auto *statusLang = mw.findChild<QLabel *>(QStringLiteral("statusLang"));
            int tool = -1;
            for (int i = 0; i < tm->count() && tool < 0; ++i)
                if (!qobject_cast<Editor *>(tm->widget(i))) tool = i;
            check(statusLang && tool >= 0, QStringLiteral("a tool tab and the status bar's tab label"));
            if (statusLang && tool >= 0) {
                tm->setCurrentIndex(tool);
                pump();
                const QString english = tm->tabText(tool);
                check(statusLang->text() == QLatin1Char(' ') + english,
                      QStringLiteral("the status bar names the tool tab (%1)").arg(statusLang->text()));
                for (const QString &code : {QStringLiteral("ja"), UiLanguage::englishCode()}) {
                    if (!codes.contains(code) && code != UiLanguage::englishCode()) continue;
                    withPreferences(mw, [&](PreferencesDialog *dlg) {
                        auto *combo = dlg->findChild<QComboBox *>(QStringLiteral("uiLanguageCombo"));
                        QPushButton *ok = dialogButton(dlg, QDialogButtonBox::Ok);
                        if (!combo || !ok) return;
                        combo->setCurrentIndex(combo->findData(code));
                        ok->click();
                    });
                    const QString name = tm->tabText(tool);
                    check(code == UiLanguage::englishCode() ? name == english : name != english,
                          QStringLiteral("[%1] the tool tab's name is translated (%2)").arg(code, name));
                    check(statusLang->text() == QLatin1Char(' ') + name,
                          QStringLiteral("[%1] the status bar shows the tool tab's name in the language "
                                         "(shows \"%2\", tab \"%3\")")
                              .arg(code, statusLang->text(), name));
                }
                tm->setCurrentWidget(s.editor);
                pump();
            }
        }

        // A typing language picked in the same go as a new interface
        // language wins over that language's own; the next language change
        // alone brings the language's typing again.
        {
            QString picked;
            withPreferences(mw, [&](PreferencesDialog *dlg) {
                auto *combo = dlg->findChild<QComboBox *>(QStringLiteral("uiLanguageCombo"));
                auto *typing = dlg->findChild<QComboBox *>(QStringLiteral("typingLanguageCombo"));
                QPushButton *ok = dialogButton(dlg, QDialogButtonBox::Ok);
                if (!combo || !typing || !ok) return;
                combo->setCurrentIndex(combo->findData(QStringLiteral("hi")));
                // Any scheme other than Hindi's own and the one shown now.
                for (int i = 0; i < typing->count() && picked.isEmpty(); ++i) {
                    const QString id = typing->itemData(i).toString();
                    if (id != npTypingSchemeFor(QString(), QStringLiteral("hi")).id &&
                        id != typing->currentData().toString())
                        picked = id;
                }
                typing->setCurrentIndex(typing->findData(picked));
                ok->click();
            });
            check(!picked.isEmpty() && UiLanguage::inEffect() == QLatin1String("hi") && mw.typingComposer() &&
                      mw.typingComposer()->scheme() == picked,
                  QStringLiteral("a typing language picked with the language change wins (%1)").arg(picked));
            withPreferences(mw, [&](PreferencesDialog *dlg) {
                auto *combo = dlg->findChild<QComboBox *>(QStringLiteral("uiLanguageCombo"));
                QPushButton *ok = dialogButton(dlg, QDialogButtonBox::Ok);
                if (!combo || !ok) return;
                combo->setCurrentIndex(combo->findData(UiLanguage::englishCode()));
                ok->click();
            });
            check(UiLanguage::inEffect() == UiLanguage::englishCode() && mw.typingComposer() &&
                      mw.typingComposer()->scheme() == npTypingSchemeFor(QString(), UiLanguage::englishCode()).id,
                  QStringLiteral("the next language change brings its own typing language again"));
        }

        // Undo and redo still work on the tab typed into before the switches.
        if (s.editor) {
            s.editor->undo();
            check(s.editor->text().isEmpty(), QStringLiteral("undo after the switches restores the tab"));
            s.editor->redo();
            check(s.editor->text() == kTyped, QStringLiteral("redo after the switches"));
            s.editor->setModified(false);
        }
        mw.close();
        pump();
    }

    std::printf("=== %s: %d passed, %d failed ===\n", g_fail ? "FAIL" : "PASS", g_pass, g_fail);
    return g_fail ? 1 : 0;
}
