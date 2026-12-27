// SPDX-License-Identifier: GPL-3.0-or-later
//
// Phonetic typing that turns itself on in text (typing_auto.h) and Hindi word
// suggestions (hindi_words.h, Editor::showUnicodeWordCompletion), in real
// MainWindows with the real typing engine and the bundled word list:
//   - English interface: unchanged (off, no composer, the list never read)
//     until "Turn on typing automatically in text" is ticked in Preferences.
//   - Hindi interface: on in new tabs, .txt, .md, the AI prompt, Noter and
//     the Find boxes over a text document; off in .py/.sql/.json, in the Find
//     boxes over code, in Go To and password fields. Ctrl+Shift+Space flips
//     the focused field and the flip sticks across tab switches and language
//     changes; the status bar shows the focused field's state.
//   - Suggestions: "नम" offers नमस्ते from the list, a document word comes
//     first, combining marks stay inside the word, the threshold holds, one
//     popup at a time with the typing popup, the list loads lazily.

#include "mainwindow.h"
#include "config.h"
#include "editor.h"
#include "aipanel.h"
#include "findreplace.h"
#include "hindi_words.h"
#include "notes.h"
#include "preferences.h"
#include "tabmanager.h"
#include "typing_auto.h"
#include "typing_composer.h"
#include "ui_language.h"

#include <QAction>
#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QMenuBar>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTemporaryDir>
#include <QTest>
#include <QTextEdit>
#include <QTimer>

#include <Qsci/qsciscintillabase.h>

#include <cstdio>
#include <cstdlib>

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

static QByteArray shown(const char *what, const QString &s) {
    return (QString::fromUtf8(what) + QStringLiteral(" \"") + s + QLatin1Char('"')).toUtf8();
}

static void settle() {
    for (int i = 0; i < 4; ++i) QApplication::processEvents();
}

static QAction *actionNamed(QMenu *menu, const QString &shownText) {
    for (QAction *a : menu->actions()) {
        if (a->text() == shownText) return a;
        if (a->menu())
            if (QAction *found = actionNamed(a->menu(), shownText)) return found;
    }
    return nullptr;
}

static QAction *actionNamed(MainWindow &mw, const char *name) {
    const QString text = QCoreApplication::translate("MainWindow", name);
    for (QAction *top : mw.menuBar()->actions())
        if (top->menu())
            if (QAction *a = actionNamed(top->menu(), text)) return a;
    std::printf("  [FAIL] menu action \"%s\" not found\n", name);
    ++g_fail;
    static QAction inert;
    return &inert;
}

static TabManager *tabsOf(MainWindow &mw) { return mw.findChild<TabManager *>(); }

static void focusOn(MainWindow &mw, QWidget *w) {
    QApplication::setActiveWindow(w->window());
    w->activateWindow();
    w->setFocus();
    settle();
    (void)mw;
}

static void showTab(MainWindow &mw, Editor *ed) {
    tabsOf(mw)->setCurrentWidget(ed);
    focusOn(mw, ed);
}

static Editor *freshTab(MainWindow &mw) {
    actionNamed(mw, "&New")->trigger();
    Editor *ed = mw.currentEditor();
    if (!ed) {
        std::printf("  [FAIL] New opened no editor tab; stopping\n");
        std::printf("\n%d passed, %d failed\n", g_pass, g_fail + 1);
        std::exit(1);
    }
    focusOn(mw, ed);
    return ed;
}

static Editor *openTab(MainWindow &mw, const QString &dir, const QString &name, const QByteArray &body) {
    const QString path = dir + QLatin1Char('/') + name;
    QFile f(path);
    if (f.open(QIODevice::WriteOnly)) f.write(body);
    f.close();
    mw.openFile(path);
    settle();
    Editor *ed = mw.currentEditor();
    if (!ed || ed->filePath() != path) {
        std::printf("  [FAIL] %s did not open\n", qPrintable(name));
        ++g_fail;
        return freshTab(mw);
    }
    focusOn(mw, ed);
    return ed;
}

static QLabel *indicator(MainWindow &mw) { return mw.findChild<QLabel *>(QStringLiteral("statusTyping")); }
static bool indicatorOn(MainWindow &mw) { return indicator(mw) && indicator(mw)->isVisible(); }
static void toggleKey(QWidget *w) { QTest::keyClick(w, Qt::Key_Space, Qt::ControlModifier | Qt::ShiftModifier); settle(); }
static bool listShown(Editor *ed) { return ed->SendScintilla(QsciScintillaBase::SCI_AUTOCACTIVE) != 0; }

// Text a Hindi keyboard types: one key event per code point (QTest::keyClicks
// asserts on characters outside Latin-1).
static void typeDeva(QWidget *w, const QString &t) {
    for (int i = 0; i < t.size(); ++i) {
        QKeyEvent ev(QEvent::KeyPress, 0, Qt::NoModifier, t.mid(i, 1));
        QApplication::sendEvent(w, &ev);
        QKeyEvent up(QEvent::KeyRelease, 0, Qt::NoModifier, t.mid(i, 1));
        QApplication::sendEvent(w, &up);
    }
    settle();
}

static bool hasDevanagari(const QString &s) {
    for (QChar c : s)
        if (c.unicode() >= 0x0900 && c.unicode() <= 0x097F) return true;
    return false;
}

// Opens Preferences, lets `act` work on the dialog, then presses OK.
static void withPreferences(MainWindow &mw, const std::function<void(QDialog *)> &act) {
    bool seen = false;
    QTimer::singleShot(0, [&]() {
        for (QWidget *w : QApplication::topLevelWidgets()) {
            auto *dlg = qobject_cast<PreferencesDialog *>(w);
            if (!dlg || !dlg->isVisible()) continue;
            seen = true;
            act(dlg);
            auto *box = dlg->findChild<QDialogButtonBox *>();
            if (box && box->button(QDialogButtonBox::Ok)) box->button(QDialogButtonBox::Ok)->click();
            else dlg->reject();
        }
    });
    actionNamed(mw, "&Preferences...")->trigger();
    settle();
    EXPECT("Preferences opened", seen);
}

// ── English interface ────────────────────────────────────────────────────
static void testEnglish(const QString &dir) {
    std::printf("-- English interface: as before, until the preference is ticked\n");
    MainWindow mw;
    mw.show();
    QApplication::setActiveWindow(&mw);
    settle();
    EXPECT("automatic typing is off", !mw.typingAutoActive());
    EXPECT("no composer at startup (as before)", mw.typingComposer() == nullptr);
    Editor *ed = freshTab(mw);
    EXPECT("a new tab: typing off", !mw.typingEnabled());
    EXPECT("the indicator is hidden", !indicatorOn(mw));
    QTest::keyClicks(ed, "namaste kaam");
    EXPECT(shown("keys type Latin", ed->text()), ed->text() == "namaste kaam");
    EXPECT("the Hindi word list is not read at startup or for English typing", !HindiWords::isLoaded());

    bool shownUnticked = false;
    withPreferences(mw, [&](QDialog *dlg) {
        auto *cb = dlg->findChild<QCheckBox *>(QStringLiteral("typingAutoCheck"));
        shownUnticked = cb && !cb->isChecked();
        if (cb) cb->setChecked(true);
    });
    EXPECT("the preference shows unticked in English", shownUnticked);
    EXPECT("ticking it stores on", Config::instance().typingAuto == 1);
    EXPECT("automatic typing is on", mw.typingAutoActive() && mw.typingComposer());
    Editor *txt = freshTab(mw);
    EXPECT("a new tab: typing on", mw.typingEnabled() && indicatorOn(mw));
    Editor *py = openTab(mw, dir, QStringLiteral("en.py"), "x = 1\n");
    EXPECT("a .py file: typing off", !mw.typingEnabled() && !indicatorOn(mw));
    QTest::keyClicks(py, "print");
    EXPECT(shown("Latin stays Latin in the .py", py->text()),
           py->text().contains(QLatin1String("print")) && !hasDevanagari(py->text()));
    showTab(mw, txt);
    QTest::keyClicks(txt, "namaste");
    EXPECT("in the new tab the letters compose", mw.typingComposer() && mw.typingComposer()->isComposing());
    QTest::keyClick(txt, Qt::Key_Escape);  // keeps the Latin: the Hindi list stays unread
    EXPECT(shown("Esc keeps Latin", txt->text()), txt->text() == QLatin1String("namaste"));

    withPreferences(mw, [](QDialog *dlg) {
        if (auto *cb = dlg->findChild<QCheckBox *>(QStringLiteral("typingAutoCheck"))) cb->setChecked(false);
    });
    EXPECT("unticking stores off", Config::instance().typingAuto == 0);
    showTab(mw, txt);
    EXPECT("typing is off again everywhere", !mw.typingEnabled() && !indicatorOn(mw));
    Config::instance().typingAuto = -1;
    Config::instance().save();

    std::printf("-- Apply: what the dialog shows is the new starting point\n");
    int afterTick = -2, afterUntick = -2, afterRetick = -2;
    withPreferences(mw, [&](QDialog *dlg) {
        auto *cb = dlg->findChild<QCheckBox *>(QStringLiteral("typingAutoCheck"));
        auto *box = dlg->findChild<QDialogButtonBox *>();
        QPushButton *apply = box ? box->button(QDialogButtonBox::Apply) : nullptr;
        if (!cb || !apply) return;
        cb->setChecked(true);
        apply->click();
        afterTick = Config::instance().typingAuto;
        cb->setChecked(false);
        apply->click();
        afterUntick = Config::instance().typingAuto;
        cb->setChecked(true);
        apply->click();
        afterRetick = Config::instance().typingAuto;
    });
    EXPECT("tick, Apply: stores on", afterTick == 1);
    EXPECT("untick, Apply: stores off", afterUntick == 0);
    EXPECT("tick again, Apply: stores on", afterRetick == 1);
    EXPECT("OK after that keeps on", Config::instance().typingAuto == 1);
    Config::instance().typingAuto = -1;
    Config::instance().save();

    std::printf("-- a language switched with Apply: the box shows that language's default\n");
    bool tickedForHindi = false, untickedForEnglish = false;
    withPreferences(mw, [&](QDialog *dlg) {
        auto *cb = dlg->findChild<QCheckBox *>(QStringLiteral("typingAutoCheck"));
        auto *combo = dlg->findChild<QComboBox *>(QStringLiteral("uiLanguageCombo"));
        auto *box = dlg->findChild<QDialogButtonBox *>();
        QPushButton *apply = box ? box->button(QDialogButtonBox::Apply) : nullptr;
        if (!cb || !combo || !apply || combo->findData(QStringLiteral("hi")) < 0) return;
        combo->setCurrentIndex(combo->findData(QStringLiteral("hi")));
        apply->click();
        settle();
        tickedForHindi = UiLanguage::inEffect() == QLatin1String("hi") && cb->isChecked();
        combo->setCurrentIndex(combo->findData(QStringLiteral("en")));
        apply->click();
        settle();
        untickedForEnglish = UiLanguage::inEffect() == QLatin1String("en") && !cb->isChecked();
    });
    EXPECT("Hindi applied: the box shows ticked", tickedForHindi);
    EXPECT("English applied again: the box shows unticked", untickedForEnglish);
    EXPECT("nothing stored: it still follows the language", Config::instance().typingAuto == -1);
    EXPECT("the Hindi word list is still unread", !HindiWords::isLoaded());
    mw.close();
}

// ── Hindi interface: where typing is on ──────────────────────────────────
static void testHindiRules(MainWindow &mw, const QString &dir) {
    std::printf("-- Hindi interface: on in text, off in code and numbers\n");
    EXPECT("automatic typing is on by default", mw.typingAutoActive());
    TypingComposer *tc = mw.typingComposer();
    EXPECT("the composer exists from the start", tc != nullptr);
    if (!tc) return;
    EXPECT("the word list is not read at a Hindi startup either", !HindiWords::isLoaded());

    Editor *fresh = freshTab(mw);
    EXPECT("a new untitled tab: on", mw.typingEnabled());
    EXPECT(shown("the indicator names Hindi", indicator(mw)->text()),
           indicatorOn(mw) && indicator(mw)->text().contains(u("हिन्दी")));
    QAction *act = mw.findChild<QAction *>(QStringLiteral("actionPhoneticTyping"));
    EXPECT("the menu action is checked", act && act->isChecked());
    QTest::keyClicks(fresh, "namaste ");
    EXPECT(shown("namaste with no toggle", fresh->text()), fresh->text() == u("नमस्ते "));

    struct Case { const char *name; const char *body; bool on; };
    const Case cases[] = {{"a.py", "x = 1\n", false}, {"b.sql", "SELECT 1;\n", false},
                          {"c.json", "{}\n", false},   {"d.md", "# t\n", true},
                          {"e.txt", "t\n", true},       {"f.csv", "a,b\n", false}};
    QHash<QString, Editor *> tab;
    for (const Case &c : cases) {
        Editor *ed = openTab(mw, dir, QString::fromLatin1(c.name), QByteArray(c.body));
        tab.insert(QString::fromLatin1(c.name), ed);
        const QByteArray what = QByteArray(c.name) + (c.on ? ": on" : ": off");
        EXPECT(what, mw.typingEnabled() == c.on && indicatorOn(mw) == c.on);
        ed->SendScintilla(QsciScintillaBase::SCI_DOCUMENTSTART);
        QTest::keyClicks(ed, "kaam ");
        const QString first = ed->text().section(QLatin1Char(' '), 0, 0);
        EXPECT(shown(QByteArray(c.name + QByteArray(c.on ? " types Hindi" : " keeps Latin")).constData(),
                     first),
               c.on ? hasDevanagari(first) : first == QLatin1String("kaam"));
    }
    Editor *py = tab.value("a.py"), *txt = tab.value("e.txt");

    std::printf("-- the indicator follows the focused tab\n");
    showTab(mw, py);
    EXPECT("on the .py: hidden", !indicatorOn(mw) && !act->isChecked());
    showTab(mw, txt);
    EXPECT("on the .txt: shown", indicatorOn(mw) && act->isChecked());

    std::printf("-- a manual flip sticks to its tab\n");
    showTab(mw, py);
    toggleKey(py);
    EXPECT("Ctrl+Shift+Space turns it on in the .py", mw.typingEnabled() && indicatorOn(mw));
    showTab(mw, txt);
    EXPECT("the .txt is unaffected (on)", mw.typingEnabled());
    toggleKey(txt);
    EXPECT("and is flipped off on its own", !mw.typingEnabled());
    showTab(mw, py);
    EXPECT("back on the .py: still on", mw.typingEnabled());
    py->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    QTest::keyClicks(py, "# kaam ");  // a code file composes in comments and strings
    EXPECT(shown("and types Hindi in a comment there", py->text()), hasDevanagari(py->text()));
    showTab(mw, txt);
    EXPECT("back on the .txt: still off", !mw.typingEnabled() && !indicatorOn(mw));
    toggleKey(txt);  // on again for later sections

    std::printf("-- a language change follows the rule unless flipped\n");
    Editor *plain = freshTab(mw);
    EXPECT("Plain Text tab on", mw.typingEnabled());
    plain->setLanguage(QStringLiteral("Python"));
    settle();
    EXPECT("Plain Text -> Python: off", !mw.typingEnabled() && !indicatorOn(mw));
    plain->setLanguage(QStringLiteral("Markdown"));
    settle();
    EXPECT("Python -> Markdown: on again", mw.typingEnabled() && indicatorOn(mw));
    Editor *kept = freshTab(mw);
    toggleKey(kept);
    toggleKey(kept);  // off, then on: the user's choice, though equal to the rule
    EXPECT("flipped twice: on", mw.typingEnabled());
    kept->setLanguage(QStringLiteral("Python"));
    settle();
    EXPECT("a manually flipped tab stays on as Python", mw.typingEnabled() && indicatorOn(mw));

    std::printf("-- Find, Go To, the AI prompt, password fields, Noter\n");
    showTab(mw, txt);
    actionNamed(mw, "&Find...")->trigger();
    settle();
    auto *fd = mw.findChild<FindReplaceDialog *>();
    EXPECT("the Find dialog exists", fd != nullptr);
    if (fd) {
        const QList<QWidget *> fields = fd->typingFields();
        QWidget *find = fields.value(0), *gotoLine = fields.value(fields.size() - 1);
        focusOn(mw, find);
        EXPECT("the Find box over a .txt: on", mw.typingEnabled() && tc->isEnabledFor(find));
        QTest::keyClicks(find, "kaam");
        QTest::keyClick(find, Qt::Key_Space);
        auto *findEdit = qobject_cast<QLineEdit *>(find);
        EXPECT(shown("and types Hindi", findEdit ? findEdit->text() : QString()),
               findEdit && hasDevanagari(findEdit->text()));
        if (findEdit) findEdit->clear();
        EXPECT("Go To (a number field): off", !tc->isEnabledFor(gotoLine));
        showTab(mw, tab.value("b.sql"));
        EXPECT("the Find box over a .sql: off (search code in Latin)", !tc->isEnabledFor(find));
        EXPECT("Find in Files over a .sql: off", !tc->isEnabledFor(fields.value(3)));
        showTab(mw, txt);
        EXPECT("Find in Files over a .txt: on", tc->isEnabledFor(fields.value(3)));
        fd->hide();
    }
    auto *ai = mw.findChild<AIPanel *>();
    QPlainTextEdit *prompt = ai ? ai->promptInput() : nullptr;
    EXPECT("the AI prompt is filtered", prompt && tc->isAttached(prompt));
    EXPECT("the AI prompt: on", prompt && tc->isEnabledFor(prompt));
    QLineEdit secret;
    secret.setEchoMode(QLineEdit::Password);
    tc->attach(&secret);
    EXPECT("a password field: off", !tc->isEnabledFor(&secret));
    QLineEdit number;
    number.setInputMethodHints(Qt::ImhDigitsOnly);
    tc->attach(&number);
    EXPECT("a digits-only field: off", !tc->isEnabledFor(&number));
    QLineEdit url;
    url.setInputMethodHints(Qt::ImhUrlCharactersOnly);
    tc->attach(&url);
    EXPECT("a URL field: off", !tc->isEnabledFor(&url));

    auto *noter = new NotesPanel(nullptr);
    tabsOf(mw)->addTab(noter, QStringLiteral("Noter"));
    tabsOf(mw)->setCurrentWidget(noter);
    settle();
    QTextEdit *body = noter->bodyEditor();
    EXPECT("a Noter note body is filtered", body && tc->isAttached(body));
    EXPECT("a Noter note body: on", body && tc->isEnabledFor(body));
    tabsOf(mw)->removeTab(tabsOf(mw)->indexOf(noter));
    delete noter;
    settle();

    std::printf("-- Preferences, untouched, keeps following the language\n");
    bool shownTicked = false;
    withPreferences(mw, [&](QDialog *dlg) {
        auto *cb = dlg->findChild<QCheckBox *>(QStringLiteral("typingAutoCheck"));
        shownTicked = cb && cb->isChecked() && cb->isVisible();
    });
    EXPECT("the preference shows ticked in Hindi", shownTicked);
    EXPECT("OK without touching it stores nothing", Config::instance().typingAuto == -1);
    showTab(mw, txt);
    EXPECT("typing is still on in text", mw.typingEnabled());
}

// ── Hindi suggestions ────────────────────────────────────────────────────
static void testSuggestions(MainWindow &mw, const QString &dir) {
    std::printf("-- Hindi word suggestions\n");
    TypingComposer *tc = mw.typingComposer();
    EXPECT("the composer exists for the suggestion checks", tc != nullptr);
    if (!tc) return;
    Config::instance().autoCompleteThreshold = 2;
    Editor *ed = freshTab(mw);
    ed->applyConfig();
    typeDeva(ed, u("नम"));
    settle();
    EXPECT("the word list was read for a Devanagari word", HindiWords::isLoaded());
    EXPECT("\"नम\" opens a list", listShown(ed));
    const QStringList list = ed->lastCompletionList();
    EXPECT(shown("it offers नमस्ते", list.join(QLatin1Char(' '))), list.contains(u("नमस्ते")));
    EXPECT(shown("most frequent first: नमस्ते is first", list.value(0)), list.value(0) == u("नमस्ते"));
    EXPECT("at most 10 items", list.size() <= 10 && list.size() >= 3);
    QTest::keyClick(ed, Qt::Key_Tab);
    EXPECT(shown("Tab takes it, replacing the prefix", ed->text()), ed->text() == u("नमस्ते"));

    std::printf("-- a document word comes first; combining marks stay in the word\n");
    Editor *doc = freshTab(mw);
    doc->applyConfig();
    doc->setText(u("नमकीनपुरवा किताबें\n"));
    doc->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    typeDeva(doc, u("नम"));
    settle();
    EXPECT(shown("the document's own word is first", doc->lastCompletionList().value(0)),
           doc->lastCompletionList().value(0) == u("नमकीनपुरवा"));
    EXPECT("the list words follow", doc->lastCompletionList().contains(u("नमस्ते")));
    QTest::keyClick(doc, Qt::Key_Escape);
    QTest::keyClick(doc, Qt::Key_Return);
    typeDeva(doc, u("किता"));
    settle();
    EXPECT(shown("किता (vowel signs inside) offers the document's किताबें", doc->lastCompletionList().join(' ')),
           doc->lastCompletionList().value(0) == u("किताबें"));
    QTest::keyClick(doc, Qt::Key_Tab);
    EXPECT(shown("taking it replaces the whole prefix", doc->text()),
           doc->text() == u("नमकीनपुरवा किताबें\nनम\nकिताबें"));

    std::printf("-- another open document's words rank before the list\n");
    // Counts left running by the steps above move on to any uncounted
    // document; let them end first, so only this keystroke can start one.
    {
        QElapsedTimer t;
        t.start();
        while (!Editor::wordCountIdle() && t.elapsed() < 5000) {
            QApplication::processEvents();
            QTest::qWait(5);
        }
    }
    EXPECT("no word count is still running from the steps above", Editor::wordCountIdle());
    Editor *other = freshTab(mw);
    other->setText(u("नमज़ोरियत\n"));
    Editor *third = freshTab(mw);
    third->applyConfig();
    const int otherCounts = other->completionStats().rebuilds;
    EXPECT("nothing counted the other document before the keystroke",
           other->completionWords().isEmpty());
    // The keystrokes alone, without the event loop running after them.
    for (QChar c : u("नम")) {
        QKeyEvent ev(QEvent::KeyPress, 0, Qt::NoModifier, QString(c));
        QApplication::sendEvent(third, &ev);
        QKeyEvent up(QEvent::KeyRelease, 0, Qt::NoModifier, QString(c));
        QApplication::sendEvent(third, &up);
    }
    EXPECT("a keystroke never counts another document's words",
           other->completionStats().rebuilds == otherCounts && other->completionWords().isEmpty());
    EXPECT("the list still opens from this document and the word list", listShown(third));
    {
        QElapsedTimer t;
        t.start();
        while (other->completionWords().isEmpty() && t.elapsed() < 5000) {
            QApplication::processEvents();
            QTest::qWait(5);
        }
    }
    EXPECT("soon after, off the keystroke, they are counted",
           other->completionStats().rebuilds == otherCounts + 1 &&
               other->completionWords().contains(u("नमज़ोरियत")));
    QTest::keyClick(third, Qt::Key_Escape);
    QTest::keyClick(third, Qt::Key_Backspace);
    typeDeva(third, u("म"));
    settle();
    const QStringList l3 = third->lastCompletionList();
    EXPECT(shown("an open document's word is offered", l3.join(' ')), l3.contains(u("नमज़ोरियत")));
    EXPECT(shown("ahead of the list's words (नमस्कार)", l3.join(' ')),
           l3.indexOf(u("नमज़ोरियत")) >= 0 && l3.indexOf(u("नमस्कार")) > l3.indexOf(u("नमज़ोरियत")));
    QTest::keyClick(third, Qt::Key_Escape);

    std::printf("-- a closed document's words are no longer offered\n");
    {
        auto *gone = new Editor;
        gone->setText(u("नमगायबशब्द\n"));
        // The keystroke asks for its words; they are counted soon after.
        QTest::keyClick(third, Qt::Key_Backspace);
        typeDeva(third, u("म"));
        QTest::keyClick(third, Qt::Key_Escape);
        QElapsedTimer t;
        t.start();
        while (!gone->completionWords().contains(u("नमगायबशब्द")) && t.elapsed() < 5000) {
            QApplication::processEvents();
            QTest::qWait(5);
        }
        QTest::keyClick(third, Qt::Key_Backspace);
        typeDeva(third, u("म"));
        settle();
        const QStringList open = third->lastCompletionList();
        EXPECT(shown("while it is open, its words are offered", open.join(' ')),
               open.contains(u("नमगायबशब्द")));
        QTest::keyClick(third, Qt::Key_Escape);
        delete gone;
    }
    QTest::keyClick(third, Qt::Key_Backspace);
    typeDeva(third, u("म"));
    settle();
    const QStringList closed = third->lastCompletionList();
    EXPECT(shown("once it is closed, they are not", closed.join(' ')),
           closed.contains(u("नमस्कार")) && !closed.contains(u("नमगायबशब्द")));
    QTest::keyClick(third, Qt::Key_Escape);

    std::printf("-- the threshold and the switch are respected\n");
    Config::instance().autoCompleteThreshold = 3;
    Editor *t3 = freshTab(mw);
    t3->applyConfig();
    typeDeva(t3, u("नम"));
    settle();
    EXPECT("threshold 3: two letters open nothing", !listShown(t3));
    typeDeva(t3, u("स"));
    settle();
    EXPECT("three letters open the list", listShown(t3) && t3->lastCompletionList().value(0) == u("नमस्ते"));
    QTest::keyClick(t3, Qt::Key_Escape);
    Config::instance().autoComplete = false;
    Editor *off = freshTab(mw);
    off->applyConfig();
    typeDeva(off, u("नमस"));
    settle();
    EXPECT("auto-completion off: no list", !listShown(off));
    Config::instance().autoComplete = true;

    std::printf("-- one popup at a time with phonetic typing\n");
    Editor *ph = freshTab(mw);
    ph->applyConfig();
    EXPECT("typing is on in the new tab", mw.typingEnabled());
    QTest::keyClicks(ph, "nam");
    settle();
    EXPECT("composing: the typing popup shows", tc->isComposing() && tc->popup() && tc->popup()->isVisible());
    EXPECT("composing: no word list", !listShown(ph));
    QTest::keyClick(ph, Qt::Key_Return);
    settle();
    EXPECT(shown("Enter puts the word in", ph->text()), hasDevanagari(ph->text()) && !tc->isComposing());
    EXPECT("the typing popup is gone", !tc->popup()->isVisible());
    EXPECT(shown("after the pick: suggestions for it (3 keys reach the threshold)", ph->lastCompletionList().join(' ')),
           listShown(ph) && !ph->lastCompletionList().isEmpty());
    QTest::keyClick(ph, Qt::Key_Return);
    settle();
    EXPECT(shown("the next Enter is still a new line, not a suggestion", ph->text()),
           ph->text().endsWith(QLatin1Char('\n')) && !listShown(ph) && ph->lines() == 2);
    QTest::keyClicks(ph, "nam");
    QTest::keyClick(ph, Qt::Key_Return);
    settle();
    const QString firstSuggestion = ph->lastCompletionList().value(0);
    QTest::keyClick(ph, Qt::Key_Tab);
    EXPECT(shown("Tab takes the first suggestion", ph->text()),
           listShown(ph) == false && !firstSuggestion.isEmpty() && ph->text().endsWith(firstSuggestion));
    QTest::keyClicks(ph, " nam");
    QTest::keyClick(ph, Qt::Key_Return);
    settle();
    EXPECT("suggestions are open again", listShown(ph));
    QTest::keyClicks(ph, "a");
    settle();
    EXPECT("a new letter: the typing popup again, the list closed",
           tc->isComposing() && tc->popup()->isVisible() && !listShown(ph));
    QTest::keyClick(ph, Qt::Key_Escape);

    std::printf("-- once the suggestions close, Enter takes an entry of the next list again\n");
    Editor *mix = freshTab(mw);
    mix->applyConfig();
    mix->setText(QStringLiteral("elephant\n"));
    mix->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    QTest::keyClicks(mix, "nam");
    QTest::keyClick(mix, Qt::Key_Return);
    settle();
    EXPECT("suggestions after the picked word", listShown(mix));
    QTest::keyClick(mix, Qt::Key_Escape);
    settle();
    EXPECT("Esc closes them", !listShown(mix));
    toggleKey(mix);  // typing off here: Latin goes straight in
    EXPECT("typing is off in this tab", !mw.typingEnabled());
    QTest::keyClicks(mix, " ele");
    settle();
    EXPECT("QScintilla's own list for \"ele\"", listShown(mix));
    QTest::keyClick(mix, Qt::Key_Return);
    settle();
    EXPECT(shown("Enter takes its entry (no new line)", mix->text()),
           mix->text().endsWith(QLatin1String(" elephant")) && mix->lines() == 2 && !listShown(mix));
    (void)dir;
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
    // The languages are installed below, in turn; not one from the environment.
    qunsetenv("NOTEPATRA_UI_LANGUAGE");
    setvbuf(stdout, nullptr, _IONBF, 0);
    QApplication app(argc, argv);

    Config::instance().aiBaseUrl = QStringLiteral("http://127.0.0.1:9");  // never a real model
    Config::instance().autoComplete = true;
    QTemporaryDir wd;

    EXPECT("English installed", UiLanguage::install(app, QStringLiteral("en")) == QStringLiteral("en"));
    testEnglish(wd.path());

    // As after choosing Hindi in Preferences: saved and in effect. (Preferences
    // shows the saved language, and OK now applies it at once.)
    Config::instance().uiLanguage = QStringLiteral("hi");
    Config::instance().save();
    const QString hi = UiLanguage::install(app, QStringLiteral("hi"));
    EXPECT(shown("Hindi installed", hi), hi == QLatin1String("hi"));
    {
        MainWindow mw;
        mw.show();
        QApplication::setActiveWindow(&mw);
        settle();
        testHindiRules(mw, wd.path());
        testSuggestions(mw, wd.path());
        mw.close();
    }
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
