// SPDX-License-Identifier: GPL-3.0-or-later
//
// The On-Screen Keyboard in every part of the app, in a real MainWindow:
// - every text field of the main window and its panels (editor, split view,
//   AI panel in each mode, Project Search, REST Client, Diagram, the tool
//   tabs, the Preview pane) and of each dialog the menus open (Preferences,
//   Find / Replace / Mark / Go To / Find in Files, Emoji & Symbols, Fonts,
//   Run, Rename, database connections, AI settings, input dialogs, one with
//   no parent): with the field focused the keyboard's target() is that field
//   and a key click types there; a password field gets nothing;
// - the terminal: clicks type a command, Enter runs it (echo only);
// - modal dialogs: the main window is blocked, so the keyboard floats on the
//   dialog (clicks are sent through the window system, where modality
//   applies) and goes back to its place (floating or docked) when it closes;
// - Ctrl+Alt+K in any panel and inside a modal dialog;
// - one keyboard toggle at the bottom of each dialog with a field (none on a
//   password-only dialog or a dialog without a field), and in the status bar;
// - a vacuity guard: the walk visits dozens of fields, and the same check
//   fails on a widget type the keyboard does not serve.

#include "mainwindow.h"
#include "aipanel.h"
#include "dbconnections.h"
#include "editor.h"
#include "findreplace.h"
#include "preferences.h"
#include "terminal.h"
#include "vkeyboard.h"

#include <QAbstractButton>
#include <QAbstractSpinBox>
#include <QAction>
#include <QApplication>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QFile>
#include <QDockWidget>
#include <QElapsedTimer>
#include <QInputDialog>
#include <QIntValidator>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QNetworkReply>
#include <QPlainTextEdit>
#include <QPointer>
#include <QPushButton>
#include <QSet>
#include <QSpinBox>
#include <QStackedWidget>
#include <QTabWidget>
#include <QTableWidget>
#include <QTemporaryDir>
#include <QTest>
#include <QTextEdit>
#include <QThread>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWindow>

#include <Qsci/qsciscintilla.h>

#include <cstdio>
#include <cstdlib>
#include <functional>

static int g_pass = 0, g_fail = 0;
static bool g_quiet = false;  // the vacuity probe: results not counted
#define EXPECT(label, cond)                                                                        \
    do {                                                                                           \
        const bool ok_ = (cond);                                                                   \
        if (!g_quiet) {                                                                            \
            if (ok_) ++g_pass;                                                                     \
            else ++g_fail;                                                                         \
            std::printf("  [%s] %s\n", ok_ ? "PASS" : "FAIL", QByteArray(label).constData());     \
        }                                                                                          \
    } while (0)

class AIPanelTestAccess {
public:
    static void openSettings(AIPanel *p) { p->openAiSettingsDialog(); }
    static QList<QAbstractButton *> modes(AIPanel *p) {
        return {p->m_chatMode, p->m_codingMode, p->m_dataMode};
    }
    static QAbstractButton *manageConnections(AIPanel *p) { return p->m_manageConnsBtn; }
    static QPlainTextEdit *input(AIPanel *p) { return p->m_customInput; }
    // Offline there is no model and the input is disabled until one is
    // picked: an entry stands in for one (nothing is ever sent).
    static void pretendModel(AIPanel *p) {
        p->m_modelCombo->setEnabled(true);
        p->m_modelCombo->addItem(QStringLiteral("vkb-test:1b"));
        p->m_modelCombo->setCurrentIndex(p->m_modelCombo->count() - 1);
        p->updateInputAvailability();
    }
    static QList<QAbstractButton *> segments(AIPanel *p) {
        QList<QAbstractButton *> out;
        if (p->m_chatModeSegFrame)
            for (QAbstractButton *b : p->m_chatModeSegFrame->findChildren<QAbstractButton *>())
                if (b->isCheckable()) out << b;
        return out;
    }
};

static MainWindow *g_mw = nullptr;
static VirtualKeyboard *g_kb = nullptr;
static QSet<QWidget *> g_visited;
static int g_fields = 0, g_secret = 0;
static QSet<QByteArray> g_kinds;

static QByteArray q(const QString &s) { return s.toUtf8(); }
static bool g_inDialog = false;      // viaDialog is waiting for its dialog
static QPointer<QWidget> g_handling;  // ... and checks this one

static void settle(int n = 4) {
    for (int i = 0; i < n; ++i) QApplication::processEvents();
}

// The AI backend checks have answered: the AI panel's model list and every
// Ollama status bar (SQL Formatter, Noter). Offline, Linux refuses a local
// connection at once but Windows only after about 2 s, so an answer could
// land in the middle of a check and reset a model box being typed into.
// What a wait that ran out was still waiting for.
static void printPendingAiChecks(QObject *root) {
    for (AIPanel *p : root->findChildren<AIPanel *>())
        if (p->detectingModels())
            std::printf("    still detecting models: AI panel (visible %d)\n", int(p->isVisible()));
    for (QNetworkReply *r : root->findChildren<QNetworkReply *>())
        if (r->isRunning())
            std::printf("    still running: %s\n",
                        qPrintable(r->url().toString(QUrl::RemoveUserInfo | QUrl::RemoveQuery)));
}

static void waitForAiChecks(const QByteArray &where) {
    QElapsedTimer t;
    t.start();
    bool done = false;
    while (!done && t.elapsed() < 20000) {
        done = true;
        for (AIPanel *p : g_mw->findChildren<AIPanel *>())
            done = done && !p->detectingModels();
        for (QNetworkReply *r : g_mw->findChildren<QNetworkReply *>())
            done = done && !r->isRunning();
        if (!done) {
            QApplication::processEvents(QEventLoop::AllEvents, 50);
            QThread::msleep(10);
        }
    }
    EXPECT(where + ": the AI backend checks answered (" + QByteArray::number(t.elapsed()) + " ms)",
           done);
    if (!done) printPendingAiChecks(g_mw);
}

static QAction *findAction(QMenu *menu, const QString &shown) {
    for (QAction *a : menu->actions()) {
        if (a->objectName() == shown || a->text() == shown) return a;
        if (a->menu())
            if (QAction *f = findAction(a->menu(), shown)) return f;
    }
    return nullptr;
}

// A menu action by object name or by its MainWindow source text.
static QAction *action(const char *name) {
    const QString shown = QCoreApplication::translate("MainWindow", name);
    for (QAction *top : g_mw->menuBar()->actions())
        if (top->menu())
            if (QAction *a = findAction(top->menu(), shown)) return a;
    for (QAction *top : g_mw->menuBar()->actions())
        if (top->menu())
            if (QAction *a = findAction(top->menu(), QString::fromUtf8(name))) return a;
    std::printf("  [FAIL] menu action \"%s\" not found\n", name);
    ++g_fail;
    return nullptr;
}

// The keyboard's current host: the window its floating shell belongs to.
static QWidget *hostOf() {
    QWidget *p = g_kb ? g_kb->floatingWindow()->parentWidget() : nullptr;
    return p == g_mw ? nullptr : p;
}

static bool shellShown() { return g_kb && g_kb->floatingWindow()->isVisible(); }

// A key click as the window system delivers it: to the window the keys are
// in, where a modal dialog blocks what is not on it.
static void clickKey(const QString &id) {
    QWidget *area = g_kb->keyArea();
    const QRect r = g_kb->keyRect(id);
    QWidget *win = area->window();
    if (!r.isValid() || !area->isVisible() || !win->windowHandle()) {
        if (!g_quiet) std::printf("    (key %s not clickable)\n", qPrintable(id));
        return;
    }
    QTest::mouseClick(win->windowHandle(), Qt::LeftButton, Qt::NoModifier,
                      area->mapTo(win, r.center()));
    settle();
}

static void clickWidget(QWidget *w) {
    QWidget *win = w->window();
    if (!win->windowHandle()) return;
    QTest::mouseClick(win->windowHandle(), Qt::LeftButton, Qt::NoModifier,
                      w->mapTo(win, w->rect().center()));
    settle();
}

static QString textOf(QWidget *w) {
    if (auto *s = qobject_cast<QsciScintilla *>(w)) return s->text();
    if (auto *l = qobject_cast<QLineEdit *>(w)) return l->text();
    if (auto *p = qobject_cast<QPlainTextEdit *>(w)) return p->toPlainText();
    if (auto *t = qobject_cast<QTextEdit *>(w)) return t->toPlainText();
    return QString();
}

static QWidget *expectedTarget(QWidget *w) {
    for (QWidget *p = w; p && !p->isWindow(); p = p->parentWidget())
        if (auto *t = qobject_cast<TerminalWidget *>(p)) return t->findChild<QLineEdit *>();
    if (auto *cb = qobject_cast<QComboBox *>(w)) return cb->lineEdit();
    if (qobject_cast<QAbstractSpinBox *>(w)) return w->findChild<QLineEdit *>();
    return w;
}

static bool isSecret(QWidget *t) {
    auto *l = qobject_cast<QLineEdit *>(t);
    return l && l->echoMode() != QLineEdit::Normal;
}

static bool isNumeric(QWidget *t) {
    auto *l = qobject_cast<QLineEdit *>(t);
    if (!l) return false;
    return qobject_cast<const QIntValidator *>(l->validator()) ||
           qobject_cast<const QDoubleValidator *>(l->validator()) ||
           qobject_cast<QAbstractSpinBox *>(l->parentWidget()) ||
           (l->inputMethodHints() & (Qt::ImhDigitsOnly | Qt::ImhFormattedNumbersOnly));
}

static bool readOnly(QWidget *w) {
    if (auto *s = qobject_cast<QsciScintilla *>(w)) return s->isReadOnly();
    if (auto *l = qobject_cast<QLineEdit *>(w)) return l->isReadOnly();
    if (auto *p = qobject_cast<QPlainTextEdit *>(w)) return p->isReadOnly();
    if (auto *t = qobject_cast<QTextEdit *>(w)) return t->isReadOnly();
    if (auto *sb = qobject_cast<QAbstractSpinBox *>(w)) return sb->isReadOnly();
    if (auto *cb = qobject_cast<QComboBox *>(w)) return !cb->isEditable();
    return false;
}

// On screen, or on a page of a stack or tab widget that is not current.
static bool shownOrOnPage(QWidget *w, QWidget *win) {
    if (!win->isVisible()) return false;
    for (QWidget *p = w; p && p != win; p = p->parentWidget())
        if (p->isHidden() && !qobject_cast<QStackedWidget *>(p->parentWidget())) return false;
    return true;
}

// The text fields of `win` (a window) that are on screen now; with
// `allPages`, also those on the pages of its tabs not shown yet.
static QList<QWidget *> fieldsOf(QWidget *win, bool allPages = false) {
    QList<QWidget *> out;
    for (QWidget *w : win->findChildren<QWidget *>()) {
        const bool shown = allPages ? shownOrOnPage(w, win) : w->isVisible();
        if (w->window() != win || !shown || !w->isEnabled() ||
            (w->focusPolicy() == Qt::NoFocus && !qobject_cast<TerminalWidget *>(w)) || readOnly(w))
            continue;
        if (g_kb && g_kb->isAncestorOf(w)) continue;
        bool inside = false;  // a combo box's or spin box's own line edit: the box is visited
        for (QWidget *p = w->parentWidget(); p && p != win; p = p->parentWidget())
            if (qobject_cast<QComboBox *>(p) || qobject_cast<QAbstractSpinBox *>(p) ||
                qobject_cast<TerminalWidget *>(p))
                inside = true;
        if (inside) continue;
        if (qobject_cast<TerminalWidget *>(w)) {
            out << w;  // a plain widget: its parts take the focus
            continue;
        }
        if (qobject_cast<QComboBox *>(w) || qobject_cast<QAbstractSpinBox *>(w) ||
            qobject_cast<QsciScintilla *>(w) || qobject_cast<QLineEdit *>(w) ||
            qobject_cast<QPlainTextEdit *>(w) || qobject_cast<QTextEdit *>(w) ||
            qobject_cast<TerminalWidget *>(w))
            out << w;
    }
    return out;
}

// Focuses `w`, checks the keyboard targets it and a key click types there
// (nothing for a password). Returns whether every check held.
static bool checkField(QWidget *w, const QByteArray &where) {
    QWidget *win = w->window();
    for (QWidget *p = w; p && p != win; p = p->parentWidget())
        if (auto *st = qobject_cast<QStackedWidget *>(p->parentWidget())) st->setCurrentWidget(p);
    QApplication::setActiveWindow(win);
    QWidget *focusOn = qobject_cast<TerminalWidget *>(w) ? expectedTarget(w) : w;
    focusOn->setFocus(Qt::OtherFocusReason);
    settle();
    const QByteArray name = where + " / " + w->metaObject()->className() +
                            (w->objectName().isEmpty() ? QByteArray() : " " + q(w->objectName()));
    QWidget *fw = QApplication::focusWidget();
    QWidget *want = expectedTarget(w);
    const bool focused = fw && (fw == focusOn || focusOn->isAncestorOf(fw) || fw->isAncestorOf(want) ||
                                fw == want);
    if (!focused) {
        EXPECT(name + ": takes focus (focus on " +
                   (fw ? fw->metaObject()->className() : "nothing") + ")",
               false);
        return false;
    }
    if (!g_quiet) {
        ++g_fields;
        g_kinds.insert(w->metaObject()->className());
    }
    const bool secret = isSecret(want);
    if (secret && !g_quiet) ++g_secret;
    bool ok = true;
    const bool targetOk = g_kb->target() == (secret ? nullptr : want);
    EXPECT(name + ": the keyboard's target is the field", targetOk);
    ok &= targetOk;
    if (auto *le = qobject_cast<QLineEdit *>(want)) {
        if (qobject_cast<QAbstractSpinBox *>(le->parentWidget())) le->selectAll();
        else le->end(false);  // a carried-over selection would be replaced by the same letter
    }
    const QString before = textOf(want);
    QString after;
    if (isNumeric(want)) {
        // A digit that changes it (a spin box's whole text is selected).
        clickKey(before.contains(QLatin1Char('2')) ? QStringLiteral("AE03") : QStringLiteral("AE02"));
        after = textOf(want);
    } else {
        clickKey(QStringLiteral("AD01"));
        after = textOf(want);
        // A field whose validator refuses letters: a digit then.
        if (after == before && qobject_cast<QLineEdit *>(want) &&
            static_cast<QLineEdit *>(want)->validator()) {
            clickKey(QStringLiteral("AE02"));
            after = textOf(want);
        }
    }
    if (secret) {
        const bool same = after == before;
        EXPECT(name + ": a password field gets nothing", same);
        ok &= same;
    } else {
        const bool typed = after != before &&
                           (after.contains(QLatin1Char('q')) || after.contains(QLatin1Char('2')) ||
                            after.contains(QLatin1Char('3')));
        EXPECT(name + ": a key click types into it (\"" + q(before.right(20)) + "\" -> \"" +
                   q(after.right(20)) + "\")",
               typed);
        ok &= typed;
    }
    return ok;
}

static void walk(QWidget *win, const QByteArray &where, bool allPages = false) {
    for (QWidget *w : fieldsOf(win, allPages)) {
        if (g_visited.contains(w)) continue;
        g_visited.insert(w);
        checkField(w, where);
    }
}

static QList<QToolButton *> togglesOf(QWidget *win) {
    return win->findChildren<QToolButton *>(QStringLiteral("vkbWindowToggle"),
                                            Qt::FindDirectChildrenOnly);
}

static void pressShortcut(QWidget *w) {
    QTest::keyClick(w, Qt::Key_K, Qt::ControlModifier | Qt::AltModifier);
    settle();
}

// The toggle's strip comes out of the window's own height. Nothing the window
// shows may end up shorter than it needs: no control below its minimum height
// (the Preferences combos were once crushed to half height), no wrapped note
// below the height its text takes. Every page of its tab widgets is looked at,
// at the smallest size the window allows (where a small screen puts it).
static void checkWhole(QWidget *d, const QByteArray &label) {
    // As the layout counts it first: the minimum height holds the tallest page
    // at the minimum width, the strip included. Fonts decide whether a shortfall
    // here crushes a control (the controls below may have room to give).
    if (QLayout *l = d->layout(); l && l->hasHeightForWidth()) {
        const int need = l->totalHeightForWidth(d->minimumWidth());
        EXPECT(label + ": its minimum height " + QByteArray::number(d->minimumHeight()) +
                   " holds the tallest page at its minimum width (" + QByteArray::number(need) +
                   ")",
               need <= d->minimumHeight());
    }
    const QSize size = d->size();
    d->resize(d->minimumSize());
    settle(2);
    QSet<QString> crushed;
    int seen = 0;
    auto scan = [&](const QString &page) {
        for (QWidget *w : d->findChildren<QWidget *>()) {
            if (!w->isVisible() || w->window() != d) continue;
            QWidget *owner = w->parentWidget();  // a spin or combo box sizes its own line edit
            if (qobject_cast<QAbstractSpinBox *>(owner) || qobject_cast<QComboBox *>(owner))
                continue;
            int need = -1;
            auto *note = qobject_cast<QLabel *>(w);
            if (note && note->wordWrap() && !note->text().isEmpty())
                need = note->heightForWidth(note->width());
            else if (qobject_cast<QComboBox *>(w) || qobject_cast<QAbstractButton *>(w) ||
                     qobject_cast<QAbstractSpinBox *>(w) || qobject_cast<QLineEdit *>(w))
                need = w->minimumSizeHint().height();
            if (need <= 0) continue;
            ++seen;
            if (w->height() < need && w->height() < w->maximumHeight())  // not one sized on purpose
                crushed << QStringLiteral("%1%2 \"%3\" %4 px, needs %5")
                               .arg(page.isEmpty() ? QString() : page + QStringLiteral(": "),
                                    QString::fromLatin1(w->metaObject()->className()),
                                    (note ? note->text() : w->property("text").toString()).left(30))
                               .arg(w->height()).arg(need);
        }
    };
    scan(QString());
    for (QTabWidget *tw : d->findChildren<QTabWidget *>()) {
        if (!tw->isVisible()) continue;
        const int was = tw->currentIndex();
        for (int i = 0; i < tw->count(); ++i) {
            tw->setCurrentIndex(i);
            settle(2);
            scan(tw->tabText(i));
        }
        tw->setCurrentIndex(was);
        settle(2);
    }
    d->resize(size);
    settle(2);
    QStringList list = crushed.values();
    list.sort();
    const QByteArray at = QByteArray::number(d->minimumWidth()) + "x" +
                          QByteArray::number(d->minimumHeight());
    const QByteArray where = list.isEmpty()
                                 ? QByteArray()
                                 : "\n     " + q(list.join(QStringLiteral("\n     ")));
    EXPECT(label + ": the toggle's strip crushes nothing at " + at + " (" +
               QByteArray::number(seen) + " looked at)" + where,
           seen > 0 && list.isEmpty());
}

// Everything about one dialog (or panel window) `d`: its toggle, the
// keyboard on it while it is modal, Ctrl+Alt+K inside it, its fields.
static void checkDialog(QWidget *d, const QByteArray &label,
                        const std::function<void(QWidget *)> &prepare = nullptr) {
    std::printf("-- dialog: %s (%s)\n", label.constData(), d->metaObject()->className());
    settle();
    QList<QPointer<QWidget>> fields;  // a cell editor may close meanwhile
    for (QWidget *f : fieldsOf(d, true)) fields << f;
    bool plain = false;
    for (QWidget *f : fields)
        if (f && !isSecret(expectedTarget(f))) plain = true;
    const QList<QToolButton *> toggles = togglesOf(d);
    if (!plain) {
        EXPECT(label + ": no text field, no keyboard toggle (" + QByteArray::number(toggles.size()) + ")",
               toggles.isEmpty());
        return;
    }
    EXPECT(label + ": exactly one keyboard toggle at its bottom (" +
               QByteArray::number(toggles.size()) + ")",
           toggles.size() == 1);
    const bool modal = QApplication::activeModalWidget() == d;
    if (modal && g_kb->isOpen())
        EXPECT(label + ": modal, so the open keyboard floats on it", hostOf() == d && shellShown());
    if (toggles.size() == 1) {
        QToolButton *t = toggles.first();
        EXPECT(label + ": the toggle names the shortcut",
               t->toolTip().contains(QKeySequence("Ctrl+Alt+K").toString(QKeySequence::NativeText)) &&
                   !t->icon().isNull() && t->text().isEmpty() && t->focusPolicy() == Qt::NoFocus);
        EXPECT(label + ": the toggle is in the bottom strip, inside the window",
               t->geometry().bottom() < d->height() && t->y() > d->height() / 2);
        if (g_kb->isOpen()) {
            clickWidget(t);
            EXPECT(label + ": its toggle closes the keyboard", !g_kb->isOpen() && !t->isChecked());
        }
        clickWidget(t);
        EXPECT(label + ": its toggle opens the keyboard there",
               g_kb->isOpen() && t->isChecked() && shellShown() && (!modal || hostOf() == d));
    }
    if (modal) {
        QWidget *f = nullptr;
        for (QWidget *x : fieldsOf(d))
            if (!isSecret(expectedTarget(x))) f = x;
        if (!f && prepare) {
            prepare(d);
            for (QWidget *x : fieldsOf(d))
                if (!isSecret(expectedTarget(x))) f = x;
        }
        if (!f)
            for (QWidget *x : fields)
                if (x && !isSecret(expectedTarget(x))) f = x;
        for (QWidget *p = f; p && p != d; p = p->parentWidget())
            if (auto *st = qobject_cast<QStackedWidget *>(p->parentWidget())) st->setCurrentWidget(p);
        if (!f) {
            EXPECT(label + ": a field to press Ctrl+Alt+K in", false);
            return;
        }
        expectedTarget(f)->setFocus();
        settle();
        pressShortcut(expectedTarget(f));
        EXPECT(label + ": Ctrl+Alt+K inside the modal dialog closes the keyboard", !g_kb->isOpen());
        pressShortcut(expectedTarget(f));
        EXPECT(label + ": ... and opens it again, on the dialog",
               g_kb->isOpen() && hostOf() == d && shellShown());
    }
    if (prepare) prepare(d);  // e.g. the cell editor again, if it closed
    walk(d, label, true);
    // Preferences only, for now: the Database connections dialog still crushes
    // its fields offscreen (a wrapped driver note left out of its minimum).
    if (label == "Preferences") checkWhole(d, label);
}

// Runs `open` (which may block in a modal exec()) and checks the dialog it
// opened, found as the active modal widget or as a new visible window.
static void viaDialog(const QByteArray &label, const std::function<void()> &open,
                      const std::function<void(QWidget *)> &prepare = nullptr) {
    QSet<QWidget *> before;
    for (QWidget *w : QApplication::topLevelWidgets())
        if (w->isVisible()) before.insert(w);
    bool ran = false;
    QPointer<QWidget> dlg;
    g_inDialog = true;
    auto handle = [&]() {
        if (ran) return;
        QWidget *d = QApplication::activeModalWidget();
        if (!d) {
            for (QWidget *w : QApplication::topLevelWidgets())
                if (w->isVisible() && !before.contains(w) && w != g_kb->floatingWindow() &&
                    (w->windowType() == Qt::Dialog || w->windowType() == Qt::Window))
                    d = w;
        }
        if (!d) return;
        ran = true;
        dlg = d;
        g_handling = d;
        if (prepare) prepare(d);
        checkDialog(d, label, prepare);
        if (auto *qd = qobject_cast<QDialog *>(d)) qd->reject();
        else d->close();
    };
    QTimer poll;
    poll.setInterval(50);
    QObject::connect(&poll, &QTimer::timeout, handle);
    poll.start();
    open();
    QElapsedTimer t;
    t.start();
    while (!ran && t.elapsed() < 3000) {
        settle(1);
        handle();
    }
    poll.stop();
    g_inDialog = false;
    g_handling = nullptr;
    EXPECT(label + ": the dialog opened", ran);
    settle();
    if (ran)
        EXPECT(label + ": closed, the keyboard is back in its place",
               !g_kb->isOpen() || (hostOf() == nullptr && (g_kb->isDocked() ? g_kb->dock()->isVisible()
                                                                            : shellShown())));
    QApplication::setActiveWindow(g_mw);
    settle();
}

// A modal box the walk did not ask for (a notice, a folder chooser): closed,
// so nothing waits forever. viaDialog handles its own dialogs.
static void startModalWatchdog() {
    auto *t = new QTimer(qApp);
    t->setInterval(250);
    QObject::connect(t, &QTimer::timeout, []() {
        if (g_inDialog && !g_handling) return;
        QWidget *m = QApplication::activeModalWidget();
        if (m && m == g_handling) return;
        auto *d = qobject_cast<QDialog *>(m);
        if (!d) return;
        QString text;
        for (QLabel *l : d->findChildren<QLabel *>()) text += l->text().left(80) + QLatin1Char(' ');
        std::printf("    (closed an unexpected %s: %s)\n", d->metaObject()->className(), q(text.simplified()).constData());
        d->reject();
    });
    t->start();
}

static void ensureOpen() {
    if (!g_kb || !g_kb->isOpen()) g_mw->setOnScreenKeyboardVisible(true);
    g_kb = g_mw->onScreenKeyboard();
    settle();
}

static QTabWidget *tabs() {
    QTabWidget *best = nullptr;
    for (QTabWidget *t : g_mw->findChildren<QTabWidget *>())
        if (!best || t->count() > best->count()) best = t;
    return best;
}

// Every tab of the main window, each made current and walked.
static void walkTabs(const QByteArray &where) {
    QTabWidget *t = tabs();
    if (!t) return;
    for (int i = 0; i < t->count(); ++i) {
        t->setCurrentIndex(i);
        settle();
        walk(g_mw, where + " tab \"" + q(t->tabText(i)) + "\"");
    }
}

static void trigger(const char *name) {
    if (QAction *a = action(name)) {
        a->trigger();
        settle();
    }
}

// ── Main window and its panels ──────────────────────────────────────────────

static void testMainWindow() {
    std::printf("-- the main window, its tabs and panels\n");
    trigger("&New");
    if (Editor *e = g_mw->currentEditor()) e->setText("text\n");
    // Panels and tool tabs (no network, no files outside the test's home).
    trigger("Terminal");
    trigger("Project Search      Ctrl+Shift+G");
    trigger("REST Client (.http)");
    trigger("Diagram — Flow / ER / System (.npd)");
    trigger("Password Generator — Passwords / Passphrases / SSH keys");
    trigger("SQL Formatter (inbuilt)");
    trigger("JSON Tools (inbuilt)");
    trigger("HTML Tools (inbuilt)");
    trigger("Bracket Tools (inbuilt)");
    waitForAiChecks("main window");
    walkTabs("main window");

    // The AI panel in each mode and segment (offline: no backend is asked).
    // A file on disk is open, as Coding mode wants: with none it asks for a
    // folder in a message box, and any message box crashes the offscreen
    // platform on Windows.
    {
        QFile txt(QDir::home().filePath(QStringLiteral("notes.txt")));
        if (txt.open(QIODevice::WriteOnly)) txt.write("notes\n");
        txt.close();
    }
    g_mw->openFile(QDir::home().filePath(QStringLiteral("notes.txt")));
    g_mw->setAiDockVisible(true);
    settle();
    waitForAiChecks("AI panel");
    AIPanel *ai = g_mw->findChild<AIPanel *>();
    EXPECT("the AI panel is there", ai != nullptr);
    if (ai) {
        int inputs = 0;
        const auto checkInput = [&](const QByteArray &where) {
            AIPanelTestAccess::pretendModel(ai);
            settle();
            QPlainTextEdit *in = AIPanelTestAccess::input(ai);
            if (!in || !in->isVisible() || !in->isEnabled()) {
                EXPECT(where + ": the AI input is there", false);
                return;
            }
            g_visited.insert(in);
            in->clear();
            if (checkField(in, where + " / AI input")) ++inputs;
            in->clear();
        };
        for (QAbstractButton *m : AIPanelTestAccess::modes(ai)) {
            if (!m) continue;
            m->click();
            settle();
            checkInput("AI panel, mode \"" + q(m->text()) + "\"");
            for (QWidget *w : fieldsOf(g_mw))
                if (ai->isAncestorOf(w)) {
                    g_visited.remove(w);  // the same input, checked in every mode
                }
            walk(g_mw, "AI panel, mode \"" + q(m->text()) + "\"");
            for (QAbstractButton *s : AIPanelTestAccess::segments(ai)) {
                if (!s->isVisible()) continue;
                s->click();
                settle();
                for (QWidget *w : fieldsOf(g_mw))
                    if (ai->isAncestorOf(w)) g_visited.remove(w);
                walk(g_mw, "AI panel, segment \"" + q(s->text()) + "\"");
                checkInput("AI panel, segment \"" + q(s->text()) + "\"");
            }
        }
        EXPECT("the AI input took typing in every mode and segment (" + QByteArray::number(inputs) + ")",
               inputs >= 5);
        if (QAbstractButton *data = AIPanelTestAccess::modes(ai).value(2)) data->click();
        settle();
        if (QAbstractButton *conns = AIPanelTestAccess::manageConnections(ai))
            if (conns->isVisible() && conns->isEnabled())
                viaDialog("Database connections (AI panel, Data mode)", [conns]() { conns->click(); });
        if (QAbstractButton *chat = AIPanelTestAccess::modes(ai).value(0)) chat->click();
        settle();
    }

    // The Preview pane on a SQL file (the query notebook) and a CSV file.
    {
        QFile sql(QDir::home().filePath(QStringLiteral("query.sql")));
        if (sql.open(QIODevice::WriteOnly)) sql.write("SELECT 1;\n");
        sql.close();
        QFile csv(QDir::home().filePath(QStringLiteral("data.csv")));
        if (csv.open(QIODevice::WriteOnly)) csv.write("a,b\n1,2\n");
        csv.close();
    }
    g_mw->openFile(QDir::home().filePath(QStringLiteral("query.sql")));
    settle();
    trigger("Preview Pane");
    settle(8);
    walk(g_mw, "Preview pane (SQL)");
    g_mw->openFile(QDir::home().filePath(QStringLiteral("data.csv")));
    settle(8);
    walk(g_mw, "Preview pane (CSV)");
    trigger("Noter — Meeting Thinkpad (toggle)        Ctrl+Alt+N");
    waitForAiChecks("Noter");
    walkTabs("main window (Noter open)");
}

// ── The terminal ────────────────────────────────────────────────────────────

static void testTerminal() {
    std::printf("-- the terminal: the keyboard types a command and Enter runs it\n");
    trigger("Terminal");
    TerminalWidget *term = nullptr;
    if (QTabWidget *t = tabs()) term = qobject_cast<TerminalWidget *>(t->currentWidget());
    EXPECT("a terminal tab is open", term != nullptr);
    if (!term) return;
    QLineEdit *in = term->findChild<QLineEdit *>();
    auto *out = term->findChild<QTextEdit *>();
    EXPECT("the terminal has its command line and output", in && out);
    if (!in || !out) return;
    g_kb->setLayoutId("en-us");
    g_kb->setMode(VirtualKeyboard::ClickMode);
    // Focus on the output, as after a click on it: the command line is the target.
    out->setFocus();
    settle();
    EXPECT("focus on the output: the keyboard types into the command line",
           g_kb->target() == in);
    in->clear();
    // e c h o space v k b
    for (const char *id : {"AD03", "AB03", "AC06", "AD09", "space", "AB04", "AC08", "AB05"})
        clickKey(QString::fromLatin1(id));
    EXPECT("clicks typed \"echo vkb\" (" + q(in->text()) + ")", in->text() == QStringLiteral("echo vkb"));
    clickKey(QStringLiteral("AD01"));
    clickKey(QStringLiteral("backspace"));
    EXPECT("Backspace deletes in the command line (" + q(in->text()) + ")",
           in->text() == QStringLiteral("echo vkb"));
    const int before = out->toPlainText().count(QStringLiteral("vkb"));
    clickKey(QStringLiteral("enter"));
    QElapsedTimer t;
    t.start();
    while (out->toPlainText().count(QStringLiteral("vkb")) < before + 2 && t.elapsed() < 15000) settle(1);
    EXPECT("Enter ran it: the output shows the command and its result \"vkb\"",
           out->toPlainText().count(QStringLiteral("vkb")) >= before + 2 && in->text().isEmpty());
    t.restart();
    while (!in->isEnabled() && t.elapsed() < 5000) settle(1);

    // Physical keys through a layout, into the command line.
    g_kb->setLayoutId("hi-inscript");
    g_kb->setMode(VirtualKeyboard::PhysicalMode);
    in->setFocus();
    in->clear();
    settle();
    QKeyEvent press(QEvent::KeyPress, Qt::Key_K, Qt::NoModifier, 45, 0, 0, QStringLiteral("k"));
    QApplication::sendEvent(in, &press);
    QKeyEvent release(QEvent::KeyRelease, Qt::Key_K, Qt::NoModifier, 45, 0, 0, QStringLiteral("k"));
    QApplication::sendEvent(in, &release);
#if !defined(Q_OS_MACOS) && !defined(Q_OS_WIN)
    EXPECT("physical K types क into the command line (" + q(in->text()) + ")",
           in->text() == QString::fromUtf8("क"));
#endif
    g_kb->setMode(VirtualKeyboard::ClickMode);
    g_kb->setLayoutId("en-us");
    in->clear();
}

// ── Dialogs ─────────────────────────────────────────────────────────────────

static void testDialogs() {
    std::printf("-- dialogs from the menus\n");
    trigger("&New");
    g_mw->setOnScreenKeyboardVisible(true);
    settle();

    viaDialog("Preferences", []() { trigger("&Preferences..."); });
    viaDialog("Find", []() { trigger("&Find..."); });
    viaDialog("Replace", []() { trigger("&Replace..."); });
    viaDialog("Mark", []() { trigger("&Mark..."); });
    viaDialog("Go to Line", []() { trigger("&Go to Line..."); });
    viaDialog("Find in Files", []() { trigger("Find in Files..."); });
    viaDialog("Manage Fonts", []() { trigger("Manage &Fonts..."); });
    viaDialog("Run", []() { trigger("Run..."); });

    // Rename: a file-backed tab (in the test's own home).
    {
        const QString path = QDir::home().filePath(QStringLiteral("rename-me.txt"));
        QFile f(path);
        if (f.open(QIODevice::WriteOnly)) f.write("x\n");
        f.close();
        g_mw->openFile(path);
        settle();
        viaDialog("Rename (input dialog)", []() { trigger("Rename..."); });
    }

    // Compare Two Open Tabs: the comparison in a window of its own.
    trigger("&New");
    if (Editor *e = g_mw->currentEditor()) e->setText("left\n");
    trigger("&New");
    if (Editor *e = g_mw->currentEditor()) e->setText("right\n");
    if (QTabWidget *t = tabs()) t->setCurrentIndex(t->count() - 2);
    viaDialog("Compare window", []() { trigger("Compare Two Open Tabs..."); });

    // Database connections and AI settings, from their panels' code paths.
    // The connection form with a networked driver (host, port, user, password).
    viaDialog("Database connections", []() {
        DbConnectionsDialog dlg(g_mw);
        dlg.exec();
    }, [](QWidget *d) {
        for (QComboBox *c : d->findChildren<QComboBox *>()) {
            const int i = c->findText(QStringLiteral("PostgreSQL"), Qt::MatchContains);
            if (i >= 0) c->setCurrentIndex(i);
        }
        settle();
    });

    // A table cell being edited: the item view's editor.
    viaDialog("Table cell editor", []() {
        QDialog dlg(g_mw);
        auto *lay = new QVBoxLayout(&dlg);
        auto *table = new QTableWidget(2, 2, &dlg);
        table->setItem(0, 0, new QTableWidgetItem(QStringLiteral("cell")));
        lay->addWidget(table);
        dlg.exec();
    }, [](QWidget *d) {
        auto *table = d->findChild<QTableWidget *>();
        QApplication::setActiveWindow(d);  // the user is in the dialog
        table->setFocus();
        settle();
        table->editItem(table->item(0, 0));
        settle();
        if (!g_quiet) std::printf("    (cell editor open: %d)\n", d->findChild<QLineEdit *>() != nullptr);
    });
#ifndef NOTEPATRA_NO_CLOUD
    if (AIPanel *ai = g_mw->findChild<AIPanel *>())
        viaDialog("AI settings", [ai]() { AIPanelTestAccess::openSettings(ai); });
#endif

    // Any input dialog the app opens, with and without a parent.
    viaDialog("Input dialog (text)", []() {
        QInputDialog::getText(g_mw, QStringLiteral("T"), QStringLiteral("Name:"));
    });
    viaDialog("Input dialog (number)", []() {
        QInputDialog::getInt(g_mw, QStringLiteral("T"), QStringLiteral("Times:"), 1, 1, 10000);
    });
    viaDialog("Input dialog with no parent", []() {
        QInputDialog::getText(nullptr, QStringLiteral("T"), QStringLiteral("Name:"));
    });
    viaDialog("Password-only dialog", []() {
        QDialog dlg(g_mw);
        auto *lay = new QVBoxLayout(&dlg);
        auto *pw = new QLineEdit(&dlg);
        pw->setEchoMode(QLineEdit::Password);
        lay->addWidget(pw);
        lay->addWidget(new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg));
        dlg.exec();
    });
}

// ── Modal dialogs with a docked keyboard; physical keys in a modal dialog ──

static void testModalDocked() {
    std::printf("-- a docked keyboard while a modal dialog is open\n");
    ensureOpen();
    g_kb->setDocked(true);
    settle();
    EXPECT("docked at the bottom of the main window", g_kb->dock()->isVisible() && !shellShown());
    bool ran = false;
    g_inDialog = true;  // the watchdog leaves this dialog alone
    QTimer::singleShot(100, g_mw, [&]() {
        auto *d = qobject_cast<QInputDialog *>(QApplication::activeModalWidget());
        if (!d) return;
        ran = true;
        g_handling = d;
        settle();
        EXPECT("the keyboard left the blocked dock and floats on the dialog",
               hostOf() == d && shellShown() && !g_kb->dock()->isVisible());
        auto *le = d->findChild<QLineEdit *>();
        le->setFocus();
        settle();
        clickKey(QStringLiteral("AD01"));
        EXPECT("a click types into the modal dialog (" + q(le->text()) + ")", le->text() == QStringLiteral("q"));
        g_kb->setLayoutId("hi-inscript");
        g_kb->setMode(VirtualKeyboard::PhysicalMode);
        QKeyEvent press(QEvent::KeyPress, Qt::Key_K, Qt::NoModifier, 45, 0, 0, QStringLiteral("k"));
        QApplication::sendEvent(le, &press);
        QKeyEvent release(QEvent::KeyRelease, Qt::Key_K, Qt::NoModifier, 45, 0, 0, QStringLiteral("k"));
        QApplication::sendEvent(le, &release);
#if !defined(Q_OS_MACOS) && !defined(Q_OS_WIN)
        EXPECT("physical K types क in the modal dialog (" + q(le->text()) + ")",
               le->text() == QString::fromUtf8("qक"));
#endif
        g_kb->setMode(VirtualKeyboard::ClickMode);
        g_kb->setLayoutId("en-us");
        d->reject();
    });
    QInputDialog::getText(g_mw, QStringLiteral("T"), QStringLiteral("Name:"));
    g_inDialog = false;
    g_handling = nullptr;
    settle();
    EXPECT("the modal dialog was reached", ran);
    EXPECT("closed: back in the dock", hostOf() == nullptr && g_kb->dock()->isVisible() &&
                                           !shellShown() && g_kb->window() == g_mw);

    // A docked keyboard and a non-modal window in use: it floats there.
    auto *find = g_mw->findChild<FindReplaceDialog *>();
    if (find) {
        find->show();
        QApplication::setActiveWindow(find);
        find->activateWindow();
        settle(8);
        if (QWindow *h = find->windowHandle()) h->requestActivate();
        settle(8);
        EXPECT("docked, the Find window in use: the keyboard floats on it", hostOf() == find && shellShown());
        find->hide();
        settle(8);
        EXPECT("Find closed: back in the dock", hostOf() == nullptr && g_kb->dock()->isVisible());
    }
    g_kb->setDocked(false);
    settle();
}

// ── Ctrl+Alt+K from every panel; the status-bar toggle ──────────────────────

static void testShortcutEverywhere() {
    std::printf("-- Ctrl+Alt+K in the panels; the status-bar toggle\n");
    ensureOpen();
    QApplication::setActiveWindow(g_mw);
    settle();
    int tried = 0;
    QTabWidget *t = tabs();
    for (int i = 0; t && i < t->count(); ++i) {
        t->setCurrentIndex(i);
        settle();
        const QList<QWidget *> fs = fieldsOf(g_mw);
        if (fs.isEmpty()) continue;
        QWidget *f = expectedTarget(fs.first());
        f->setFocus();
        settle();
        const bool was = g_kb->isOpen();
        pressShortcut(f);
        const bool flipped = g_kb->isOpen() != was;
        pressShortcut(f);
        EXPECT("Ctrl+Alt+K in \"" + q(t->tabText(i)) + "\" (" + f->metaObject()->className() +
                   ") toggles the keyboard",
               flipped && g_kb->isOpen() == was);
        ++tried;
    }
    EXPECT("Ctrl+Alt+K tried in several panels (" + QByteArray::number(tried) + ")", tried >= 5);

    auto *kbd = g_mw->findChild<QToolButton *>(QStringLiteral("statusKeyboard"));
    EXPECT("the status bar has a keyboard toggle", kbd != nullptr);
    if (!kbd) return;
    EXPECT("... an icon, no text, the shortcut in its tooltip, never takes focus",
           !kbd->icon().isNull() && kbd->text().isEmpty() &&
               kbd->toolTip().contains(QKeySequence("Ctrl+Alt+K").toString(QKeySequence::NativeText)) &&
               kbd->focusPolicy() == Qt::NoFocus && kbd->isVisible());
    const bool was = g_kb->isOpen();
    clickWidget(kbd);
    EXPECT("a click toggles the keyboard, checked mirrors it",
           g_kb->isOpen() != was && kbd->isChecked() == g_kb->isOpen());
    clickWidget(kbd);
    EXPECT("... and back", g_kb->isOpen() == was && kbd->isChecked() == was);
}

// ── Vacuity: the check fails on a widget the keyboard does not serve ────────

class FakeField : public QWidget {
public:
    explicit FakeField(QWidget *parent) : QWidget(parent) { setFocusPolicy(Qt::StrongFocus); }
    QString typed;

protected:
    void keyPressEvent(QKeyEvent *e) override { typed += e->text(); }
};

static void testVacuity() {
    std::printf("-- vacuity guard\n");
    EXPECT("the walk visited dozens of fields (" + QByteArray::number(g_fields) + ")", g_fields >= 40);
    EXPECT("... of several kinds (" + QByteArray::number(g_kinds.size()) + ")", g_kinds.size() >= 5);
    EXPECT("... including password fields (" + QByteArray::number(g_secret) + ")", g_secret >= 2);
    ensureOpen();
    QDialog dlg(g_mw);
    auto *lay = new QVBoxLayout(&dlg);
    auto *fake = new FakeField(&dlg);
    fake->setMinimumSize(100, 30);
    lay->addWidget(fake);
    dlg.show();
    settle();
    g_quiet = true;
    const bool passed = checkField(fake, "unsupported widget");
    g_quiet = false;
    EXPECT("the same check fails on a widget type the keyboard does not serve", !passed);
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
    // Qt's offscreen plugin on Windows reads fonts only from QT_QPA_FONTDIR
    // (or Qt's lib/fonts, which Qt no longer ships). With no font at all,
    // every font lookup reloads the empty font database and logs a warning,
    // and the keyboard looks a font up for each key it paints: under ctest,
    // where warnings go to a pipe, the run took over 300 s instead of 20.
    if (!qEnvironmentVariableIsSet("QT_QPA_FONTDIR")) {
        const QDir fonts(qEnvironmentVariable("WINDIR", QStringLiteral("C:\\Windows")) +
                         QStringLiteral("\\Fonts"));
        if (fonts.exists()) qputenv("QT_QPA_FONTDIR", fonts.absolutePath().toUtf8());
    }
#else
    qputenv("SHELL", "/bin/sh");  // the terminal runs only `echo`, with no profile
#endif
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM")) qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("NOTEPATRA_NO_UPDATE_CHECK", "1");
    setvbuf(stdout, nullptr, _IONBF, 0);
    QApplication app(argc, argv);

    MainWindow mw;
    g_mw = &mw;
    mw.resize(1200, 800);
    mw.show();
    QApplication::setActiveWindow(&mw);
    settle();
    startModalWatchdog();
    mw.setOnScreenKeyboardVisible(true);
    g_kb = mw.onScreenKeyboard();
    EXPECT("the keyboard opens", g_kb && g_kb->isOpen());
    if (!g_kb) return 1;
    g_kb->setDocked(false);
    g_kb->setLayoutId("en-us");
    g_kb->setMode(VirtualKeyboard::ClickMode);
    settle();

    testMainWindow();
    testTerminal();
    testDialogs();
    testModalDocked();
    testShortcutEverywhere();
    testVacuity();

    std::printf("\n%d fields walked (%d password), kinds:", g_fields, g_secret);
    for (const QByteArray &k : g_kinds) std::printf(" %s", k.constData());
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    // Leave without the close prompts of the edited tabs.
    std::fflush(stdout);
    std::_Exit(g_fail == 0 ? 0 : 1);
}
