// SPDX-License-Identifier: GPL-3.0-or-later
//
// v0.1.141 speed regressions. One binary, one section per ctest test (the
// section is argv[1]), each in its own process:
//
//   find_all         Find All in Current / in All Opened list exactly what the
//                    old line walk listed, and cost grows with the document,
//                    not with hits x lines (a 20 MB file with some 29,000 hits
//                    ran for minutes).
//   replace_all      Replace All keeps the caret and the view, so painting
//                    after it (and after its Undo) styles only what is shown,
//                    not the whole document; the text and one-step Undo are
//                    unchanged.
//   project_columns  Project search columns on a long line: identical, and a
//                    hit costs the same wherever it sits on the line.
//   hindi            A Hindi keystroke with 30 MB of other Hindi tabs open:
//                    their words are counted off the GUI thread (no event-loop
//                    pass counts more than 1 MB), and are exactly the words a
//                    count on the GUI thread finds.
//   accessibility    With no screen reader running, scrolling and moving the
//                    caret deep in a 20 MB file cost what they cost at the
//                    top; once one starts, editors read their text to it, and
//                    once it stops the cost is back to the top's.
//   fonts            The installed font families are read once per process,
//                    not once per file opened.
//   emoji            Typing in the emoji search refills the grid once the
//                    typing pauses, not on every letter; Enter and Down right
//                    after typing still act on what was typed.
//   typing_end       A key at the end of a 32 MB file costs what one at the top
//                    costs (QScintilla counted every character before each
//                    change for its accessible); the journal, change history,
//                    word completion, textChanged and linesChanged still get
//                    every change; a screen reader gets the changes (and their
//                    text events) again the moment it starts, and stops.
//   a11y_status      Whether a screen reader runs comes from the platform, not
//                    from Qt's "accessibility active" (on for any desktop with
//                    an AT-SPI bus). Linux: a private D-Bus session bus with a
//                    stand-in org.a11y.Bus: both flags false is fast with Qt
//                    active; ScreenReaderEnabled or IsEnabled on gives the
//                    standard path at once and off again fast; with the
//                    launcher gone (nothing to ask) Qt's own state decides,
//                    and back it is read again; QT_LINUX_ACCESSIBILITY_ALWAYS_ON
//                    (a child process); Preferences "Always on" on every
//                    platform. (a11y_env is that child.)
//
// Operation counts, and ratios of times measured in the same run, rather
// than absolute times (find_all adds a generous 3 s ceiling). Fixtures are
// generated here.

#include "mainwindow.h"
#include "config.h"
#include "editor.h"
#include "edit_journal.h"
#include "emoji_picker.h"
#include "findreplace.h"
#include "fonts.h"
#include "fontpack.h"
#include "projectsearch.h"
#include "rustbridge.h"
#include "searchresults.h"
#include "tabmanager.h"
#include "text_search.h"
#include "text_commit.h"
#include "np_a11y.h"
#include "a11y_watch/a11y_watch.h"
#include "preferences.h"

#include <QAbstractItemModel>
#include <QAccessible>
#include <QAction>
#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDir>
#include <QDirIterator>
#include <QElapsedTimer>
#include <QEventLoop>
#include <QFile>
#include <QFontDatabase>
#include <QKeyEvent>
#include <QLineEdit>
#include <QListWidget>
#include <QMenu>
#include <QMenuBar>
#include <QPushButton>
#include <QRadioButton>
#include <QRandomGenerator>
#include <QTabWidget>
#include <QTemporaryDir>
#include <QTest>
#include <QThread>
#include <QTimer>
#include <QTreeWidget>

#include <Qsci/qsciscintillabase.h>

#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <thread>

#include <QDialogButtonBox>
#include <QProcess>

#if defined(Q_OS_LINUX)
#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusMessage>
#include <QDBusVariant>
#include <QDBusVirtualObject>
#include <dlfcn.h>
#include <poll.h>
#include <signal.h>
#include <sys/prctl.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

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

static QString u(const char *s) {
    return QString::fromUtf8(s);
}

static QByteArray said(const char *what, const QString &detail) {
    return (QString::fromUtf8(what) + QStringLiteral(" (") + detail + QLatin1Char(')')).toUtf8();
}

static void settle() {
    for (int i = 0; i < 4; ++i)
        QApplication::processEvents();
}

// A section that runs away (the bug it guards against) fails instead of
// waiting for ctest's TIMEOUT.
static void watchdog(int seconds, const char *what) {
    std::thread([seconds, what]() {
        std::this_thread::sleep_for(std::chrono::seconds(seconds));
        std::printf("  [FAIL] %s did not finish within %d s\n", what, seconds);
        std::printf("\n%d passed, %d failed\n", g_pass, g_fail + 1);
        std::fflush(stdout);
        std::_Exit(1);
    }).detach();
}

static QAction *actionNamed(QMenu *menu, const QString &shownText) {
    for (QAction *a : menu->actions()) {
        if (a->text() == shownText)
            return a;
        if (a->menu())
            if (QAction *found = actionNamed(a->menu(), shownText))
                return found;
    }
    return nullptr;
}

static Editor *freshTab(MainWindow &mw) {
    const QString text = QCoreApplication::translate("MainWindow", "&New");
    for (QAction *top : mw.menuBar()->actions())
        if (top->menu())
            if (QAction *a = actionNamed(top->menu(), text)) {
                a->trigger();
                break;
            }
    Editor *ed = mw.currentEditor();
    if (!ed) {
        std::printf("  [FAIL] New opened no editor tab; stopping\n");
        std::printf("\n%d passed, %d failed\n", g_pass, g_fail + 1);
        std::exit(1);
    }
    return ed;
}

static void setBytes(Editor *ed, const QByteArray &bytes) {
    ed->SendScintilla(QsciScintillaBase::SCI_SETTEXT, bytes.constData());
    ed->SendScintilla(QsciScintillaBase::SCI_EMPTYUNDOBUFFER);
}

// A screen reader starts or stops, as this platform reports it (np_a11y.h),
// with Qt's accessibility turning on and off alongside, as it does then.
static NpA11y::PlatformAnswer readerAnswer(bool on) {
    NpA11y::PlatformAnswer a = NpA11y::platformAnswer();
    switch (NpA11y::currentPlatform()) {
    case NpA11y::Platform::Linux: a.screenReaderEnabled = on; break;
    case NpA11y::Platform::Windows: a.screenReaderFlag = on; break;
    case NpA11y::Platform::MacOS: a.voiceOver = on; break;
    }
    return a;
}
static void screenReader(bool on) {
    QAccessible::setActive(on);
    NpA11y::setPlatformAnswer(readerAnswer(on));
    settle();
}

// ═══════════════════════════════════════════════════════════════════════
// find_all
// ═══════════════════════════════════════════════════════════════════════

// The spans the dialog searches with (findreplace.cpp searchSpec/dialogSpans).
static QVector<RustCore::Match> spansOf(Editor *e, const QString &needle, bool regex) {
    TextSearch::Query q;
    q.caseSensitive = false;
    q.regex = regex;
    q.pattern = regex ? QStringLiteral("(?mR)") + needle : needle;
    const qint64 len = e->SendScintilla(QsciScintillaBase::SCI_GETLENGTH);
    const char *d = static_cast<const char *>(
        e->SendScintillaPtrResult(QsciScintillaBase::SCI_GETCHARACTERPOINTER));
    return TextSearch::findAll(d ? d : "", d ? len : 0, q);
}

// The line walk Find All used up to v0.1.140, verbatim in what it computes:
// the reference the new mapping must match row for row.
static QVector<QPair<int, QString>> oldLineWalk(Editor *e,
                                                const QVector<RustCore::Match> &positions) {
    QStringList lines = e->text().split('\n');
    QVector<QPair<int, QString>> results;
    for (const auto &match : positions) {
        const size_t pos = match.start;
        int charPos = 0, lineNum = 0;
        for (int i = 0; i < lines.size(); i++) {
            int lineLen = lines[i].toUtf8().size() + 1;
            if (charPos + lineLen > (int)pos) {
                lineNum = i + 1;
                break;
            }
            charPos += lineLen;
        }
        if (lineNum > 0 && lineNum <= lines.size())
            results.append({lineNum, lines[lineNum - 1]});
    }
    return results;
}

struct Row {
    int line;
    QString content; // what the row shows after "Line N:\t"
    bool operator==(const Row &o) const {
        return line == o.line && content == o.content;
    }
};

static QVector<Row> expectedRows(const QVector<QPair<int, QString>> &walk) {
    QVector<Row> rows;
    for (const auto &r : walk)
        rows.append({r.first, r.second.trimmed().left(200)});
    return rows;
}

static QTreeWidget *resultsTree(MainWindow &mw) {
    return mw.searchResults()->findChild<QTreeWidget *>();
}

// The rows of the newest search, per file section.
static QVector<QVector<Row>> newestRows(MainWindow &mw) {
    QVector<QVector<Row>> out;
    QTreeWidget *tree = resultsTree(mw);
    if (!tree || tree->topLevelItemCount() == 0)
        return out;
    QTreeWidgetItem *session = tree->topLevelItem(0);
    for (int f = 0; f < session->childCount(); ++f) {
        QTreeWidgetItem *file = session->child(f);
        QVector<Row> rows;
        for (int i = 0; i < file->childCount(); ++i) {
            QTreeWidgetItem *it = file->child(i);
            const QString text = it->text(0);
            const int tab = text.indexOf(QLatin1Char('\t'));
            rows.append({it->data(0, Qt::UserRole).toInt(), tab >= 0 ? text.mid(tab + 1) : text});
        }
        out.append(rows);
    }
    return out;
}

struct FindDialog {
    FindReplaceDialog *dlg = nullptr;
    QPushButton *allCurrent = nullptr, *allOpened = nullptr;
    QRadioButton *normal = nullptr, *regex = nullptr;
    QCheckBox *matchCase = nullptr, *wholeWord = nullptr;

    void set(const QString &needle, bool isRegex) {
        dlg->findInput()->setEditText(needle);
        (isRegex ? regex : normal)->setChecked(true);
        matchCase->setChecked(false);
        wholeWord->setChecked(false);
    }
};

static FindDialog openFindDialog(MainWindow &mw) {
    FindDialog f;
    f.dlg = new FindReplaceDialog(&mw);
    f.dlg->showFind();
    settle();
    QWidget *findTab = f.dlg->findChild<QTabWidget *>()->widget(0);
    for (QPushButton *b : f.dlg->findChildren<QPushButton *>()) {
        if (b->text() == QCoreApplication::translate("FindReplaceDialog", "Find All in Current"))
            f.allCurrent = b;
        if (b->text() ==
            QCoreApplication::translate("FindReplaceDialog", "Find All in All &Opened"))
            f.allOpened = b;
    }
    for (QRadioButton *r : findTab->findChildren<QRadioButton *>()) {
        if (r->text() == QCoreApplication::translate("FindReplaceDialog", "No&rmal"))
            f.normal = r;
        if (r->text() == QCoreApplication::translate("FindReplaceDialog", "Regular &expression"))
            f.regex = r;
    }
    for (QCheckBox *c : findTab->findChildren<QCheckBox *>()) {
        if (c->text() == QCoreApplication::translate("FindReplaceDialog", "Match &case"))
            f.matchCase = c;
        if (c->text() == QCoreApplication::translate("FindReplaceDialog", "Match &whole word only"))
            f.wholeWord = c;
    }
    return f;
}

static qint64 timedClickMs(QPushButton *b) {
    QElapsedTimer t;
    t.start();
    b->click();
    return t.elapsed();
}

// N lines, every tenth holding "needle" (twice on every hundredth line).
static QByteArray manyLines(int n) {
    QByteArray out;
    out.reserve(n * 40);
    for (int i = 0; i < n; ++i) {
        out += "line ";
        out += QByteArray::number(i);
        if (i % 10 == 0)
            out += i % 100 == 0 ? " a needle and another needle" : " has a needle";
        else
            out += " plain filler text";
        out += '\n';
    }
    return out;
}

static int runFindAll() {
    watchdog(150, "find_all");
    MainWindow mw;
    mw.show();
    settle();
    FindDialog fd = openFindDialog(mw);
    EXPECT("the Find tab's controls are found",
           fd.allCurrent && fd.allOpened && fd.normal && fd.regex && fd.matchCase && fd.wholeWord);
    if (!(fd.allCurrent && fd.allOpened && fd.normal && fd.regex && fd.matchCase && fd.wholeWord))
        return 1;

    std::printf("-- identical rows to the old line walk\n");
    // CRLF and LF lines, empty lines, Hindi, emoji, several hits on a line,
    // a hit at the very start, on the last line without a newline, a line
    // longer than the 200 characters a row shows, surrounding spaces.
    const QByteArray fixtureA = u("ab x ab\n"
                                  "\r\n"
                                  "नमस्ते ab दुनिया\r\n"
                                  "\xF0\x9F\x98\x80"
                                  "ab\xF0\x9F\x98\x80 tail ab\n"
                                  "\n"
                                  "   ab   \n"
                                  "no match here\n")
                                    .toUtf8() +
                                QByteArray(300, 'x') + "ab" + QByteArray(50, ' ') + "ab\n" +
                                u("दुनिया ab").toUtf8();
    const QByteArray fixtureB = u("first\nab second ab\r\n\r\nदुनिया\n\nab\n").toUtf8();
    Editor *a = freshTab(mw);
    setBytes(a, fixtureA);
    struct Case {
        const char *needle;
        bool regex;
    };
    const Case cases[] = {{"ab", false}, {"दुनिया", false}, {"ab$", true},   {"^", true},
                          {"$", true},   {"x+", true},     {"\\s+ab", true}};
    for (const Case &c : cases) {
        const QString needle = u(c.needle);
        const auto spans = spansOf(a, needle, c.regex);
        const QVector<Row> want = expectedRows(oldLineWalk(a, spans));
        fd.set(needle, c.regex);
        fd.allCurrent->click();
        const QVector<QVector<Row>> got = newestRows(mw);
        EXPECT(said("Find All in Current lists the old walk's rows",
                    QStringLiteral("%1, %2 hits").arg(needle).arg(spans.size())),
               !spans.isEmpty() && got.size() == 1 && got.value(0) == want);
    }
    Editor *b = freshTab(mw);
    setBytes(b, fixtureB);
    for (const Case &c : cases) {
        const QString needle = u(c.needle);
        QVector<QVector<Row>> want;
        for (Editor *e : {a, b}) {
            const auto spans = spansOf(e, needle, c.regex);
            if (!spans.isEmpty())
                want.append(expectedRows(oldLineWalk(e, spans)));
        }
        fd.set(needle, c.regex);
        fd.allOpened->click();
        const QVector<QVector<Row>> got = newestRows(mw);
        EXPECT(said("Find All in All Opened lists the old walk's rows, tab by tab", needle),
               !want.isEmpty() && got == want);
    }

    std::printf("-- cost grows with the document, not hits x lines\n");
    const int n = 100000;
    QVector<qint64> best;
    // 4x the lines: linear is 4x the time, the quadratic walk this guards
    // against is 16x, so machine load can't push one across the 8x line.
    for (int size : {n, 4 * n}) {
        Editor *e = freshTab(mw);
        setBytes(e, manyLines(size));
        const int hits = spansOf(e, QStringLiteral("needle"), false).size();
        fd.set(QStringLiteral("needle"), false);
        qint64 fastest = -1;
        for (int run = 0; run < 3; ++run) {
            mw.searchResults()->clear();
            settle();
            const qint64 ms = timedClickMs(fd.allCurrent);
            fastest = fastest < 0 ? ms : qMin(fastest, ms);
            std::printf("     %d lines, %d hits: Find All in Current %lld ms\n", size, hits,
                        static_cast<long long>(ms));
            if (ms > 3000)
                break; // over the ceiling already: no need to wait for more
        }
        const QVector<QVector<Row>> got = newestRows(mw);
        EXPECT(said("every hit is listed", QStringLiteral("%1 hits").arg(hits)),
               got.size() == 1 && got.value(0).size() == hits && hits == size / 10 + size / 100);
        EXPECT(
            said("under the 3 s ceiling", QStringLiteral("%1 lines: %2 ms").arg(size).arg(fastest)),
            fastest < 3000);
        best.append(fastest);
        if (fastest >= 3000)
            break;
        mw.searchResults()->clear();
        settle();
        const qint64 opened = timedClickMs(fd.allOpened);
        EXPECT(said("Find All in All Opened under the 3 s ceiling",
                    QStringLiteral("%1 lines: %2 ms").arg(size).arg(opened)),
               opened < 3000);
        e->SendScintilla(
            QsciScintillaBase::SCI_CLEARALL); // the next size's All Opened searches only its own
    }
    if (best.size() == 2) {
        const double ratio = double(qMax<qint64>(best[1], 1)) / double(qMax<qint64>(best[0], 1));
        EXPECT(
            said("four times the lines and hits cost less than 8x", QStringLiteral("%1 ms / %2 ms = %3")
                                                                   .arg(best[1])
                                                                   .arg(best[0])
                                                                   .arg(ratio, 0, 'f', 2)),
            best[0] < 20 ? best[1] < 160 : ratio < 8.0);
    }
    fd.dlg->close();
    mw.close();
    return 0;
}

// ═══════════════════════════════════════════════════════════════════════
// replace_all
// ═══════════════════════════════════════════════════════════════════════

struct ReplaceDialog {
    FindReplaceDialog *dlg = nullptr;
    QComboBox *find = nullptr, *with = nullptr;
    QPushButton *all = nullptr, *allOpened = nullptr;
    QRadioButton *normal = nullptr, *regex = nullptr;

    void set(const QString &what, const QString &repl, bool isRegex) {
        find->setEditText(what);
        with->setEditText(repl);
        (isRegex ? regex : normal)->setChecked(true);
    }
};

static ReplaceDialog openReplaceDialog(MainWindow &mw) {
    ReplaceDialog r;
    r.dlg = new FindReplaceDialog(&mw);
    r.dlg->showReplace();
    settle();
    QWidget *tab = r.dlg->findChild<QTabWidget *>()->widget(1);
    const QList<QComboBox *> combos = tab->findChildren<QComboBox *>();
    // Find what, then Replace with (layout order).
    for (QComboBox *c : combos) {
        if (!c->isEditable())
            continue;
        if (!r.find)
            r.find = c;
        else if (!r.with)
            r.with = c;
    }
    for (QPushButton *b : tab->findChildren<QPushButton *>()) {
        if (b->text() == QCoreApplication::translate("FindReplaceDialog", "Replace &All"))
            r.all = b;
        if (b->text() ==
            QCoreApplication::translate("FindReplaceDialog", "Replace All in All &Opened"))
            r.allOpened = b;
    }
    for (QRadioButton *b : tab->findChildren<QRadioButton *>()) {
        if (b->text() == QCoreApplication::translate("FindReplaceDialog", "Normal"))
            r.normal = b;
        if (b->text() == QCoreApplication::translate("FindReplaceDialog", "Regex"))
            r.regex = b;
    }
    return r;
}

static QByteArray docOf(Editor *e) {
    const long len = e->SendScintilla(QsciScintillaBase::SCI_GETLENGTH);
    const char *d = static_cast<const char *>(
        e->SendScintillaPtrResult(QsciScintillaBase::SCI_GETCHARACTERPOINTER));
    return d ? QByteArray(d, int(len)) : QByteArray();
}

static void undo(Editor *e) {
    e->SendScintilla(QsciScintillaBase::SCI_UNDO);
}

// Lines of C++ with "value" in every third: a lexer has work to do.
static QByteArray cppLines(int n) {
    QByteArray out;
    out.reserve(n * 48);
    for (int i = 0; i < n; ++i) {
        if (i % 3 == 0)
            out += "    int value" + QByteArray::number(i) + " = compute(value, " +
                   QByteArray::number(i) + ");\n";
        else if (i % 3 == 1)
            out += "    // a comment line about the result " + QByteArray::number(i) + "\n";
        else
            out += "    printf(\"%d\\n\", total + " + QByteArray::number(i) + ");\n";
    }
    return out;
}

static int runReplaceAll() {
    watchdog(200, "replace_all");
    QTemporaryDir dir;
    MainWindow mw;
    mw.resize(1000, 700);
    mw.show();
    settle();
    ReplaceDialog rd = openReplaceDialog(mw);
    EXPECT("the Replace tab's controls are found",
           rd.find && rd.with && rd.all && rd.allOpened && rd.normal && rd.regex);
    if (!(rd.find && rd.with && rd.all && rd.allOpened && rd.normal && rd.regex))
        return 1;

    std::printf("-- the text after Replace All, and after one Undo and Redo\n");
    struct Case {
        const char *doc, *what, *with;
        bool regex;
        const char *want;
    };
    const Case cases[] = {
        {"one ab two ab\r\nthree ab\n", "ab", "XY", false, "one XY two XY\r\nthree XY\n"},
        {"नमस्ते दुनिया\nदुनिया ab\n", "दुनिया", "world", false, "नमस्ते world\nworld ab\n"},
        {"ab start\nend ab", "ab", "\xF0\x9F\x98\x80", false,
         "\xF0\x9F\x98\x80 start\nend \xF0\x9F\x98\x80"},
        {"abab", "ab", "", false, ""},
        {"key=1\nkey=22\n", "(\\w+)=(\\d+)", "$2:$1", true, "1:key\n22:key\n"},
    };
    for (const Case &c : cases) {
        Editor *e = freshTab(mw);
        const QByteArray before = u(c.doc).toUtf8();
        setBytes(e, before);
        e->SendScintilla(QsciScintillaBase::SCI_GOTOPOS, 2L);
        rd.set(u(c.what), u(c.with), c.regex);
        rd.all->click();
        const QByteArray after = docOf(e);
        undo(e);
        const QByteArray undone = docOf(e);
        const bool oneStep = !e->SendScintilla(QsciScintillaBase::SCI_CANUNDO);
        e->SendScintilla(QsciScintillaBase::SCI_REDO);
        const QByteArray redone = docOf(e);
        EXPECT(
            said("Replace All, Undo, Redo", QStringLiteral("%1 -> %2").arg(u(c.what), u(c.with))),
            after == u(c.want).toUtf8() && undone == before && oneStep && redone == after);
    }

    std::printf("-- the caret and the view stay where they were\n");
    const QString path = dir.path() + QStringLiteral("/big.cpp");
    {
        QFile f(path);
        f.open(QIODevice::WriteOnly);
        f.write(cppLines(120000)); // about 5 MB
    }
    mw.openFile(path);
    Editor *big = mw.currentEditor();
    EXPECT("the C++ file opened with a lexer", big && big->filePath() == path && big->lexer());
    if (!big || !big->lexer())
        return 1;
    const QByteArray original = docOf(big);
    const long len = long(original.size());
    big->SendScintilla(QsciScintillaBase::SCI_GOTOLINE, 40L);
    big->SendScintilla(QsciScintillaBase::SCI_SETFIRSTVISIBLELINE, 30UL);
    big->SendScintilla(QsciScintillaBase::SCI_GOTOPOS,
                       big->SendScintilla(QsciScintillaBase::SCI_FINDCOLUMN, 40UL, 7L));
    big->repaint();
    settle();
    rd.set(QStringLiteral("value"), QStringLiteral("amount"), false);
    QElapsedTimer t;
    t.start();
    rd.all->click();
    big->repaint();
    const qint64 msReplace = t.elapsed();
    const long styledAfterReplace = big->SendScintilla(QsciScintillaBase::SCI_GETENDSTYLED);
    const long caret = big->SendScintilla(QsciScintillaBase::SCI_GETCURRENTPOS);
    EXPECT(said("the caret keeps its line and column",
                QStringLiteral("line %1, column %2")
                    .arg(big->SendScintilla(QsciScintillaBase::SCI_LINEFROMPOSITION, caret))
                    .arg(big->SendScintilla(QsciScintillaBase::SCI_GETCOLUMN, caret))),
           big->SendScintilla(QsciScintillaBase::SCI_LINEFROMPOSITION, caret) == 40 &&
               big->SendScintilla(QsciScintillaBase::SCI_GETCOLUMN, caret) == 7);
    EXPECT(said("the view keeps its first line",
                QString::number(big->SendScintilla(QsciScintillaBase::SCI_GETFIRSTVISIBLELINE))),
           big->SendScintilla(QsciScintillaBase::SCI_GETFIRSTVISIBLELINE) == 30);
    std::printf("     Replace All and paint: %lld ms, text styled for it: %ld of %ld bytes\n",
                static_cast<long long>(msReplace), styledAfterReplace, len);
    EXPECT(said("painting the view after Replace All styles only the top of the document",
                QStringLiteral("%1 of %2 bytes").arg(styledAfterReplace).arg(len)),
           styledAfterReplace < len / 10);
    t.restart();
    undo(big);
    big->repaint();
    const qint64 msUndo = t.elapsed();
    const long styledAfterUndo = big->SendScintilla(QsciScintillaBase::SCI_GETENDSTYLED);
    std::printf("     Undo and paint: %lld ms, text styled for it: %ld of %ld bytes\n",
                static_cast<long long>(msUndo), styledAfterUndo, len);
    EXPECT("one Undo brings the text back", docOf(big) == original);
    EXPECT(said("painting the view after Undo styles only the top of the document",
                QStringLiteral("%1 of %2 bytes").arg(styledAfterUndo).arg(len)),
           styledAfterUndo < len / 10);

    std::printf("-- Replace All in All Opened\n");
    Editor *a = freshTab(mw);
    setBytes(a, "x value y\nvalue\n");
    Editor *b = freshTab(mw);
    setBytes(b, u("मूल्य value\nend").toUtf8());
    b->SendScintilla(QsciScintillaBase::SCI_GOTOPOS,
                     b->SendScintilla(QsciScintillaBase::SCI_FINDCOLUMN, 1UL, 2L));
    rd.set(QStringLiteral("value"), QStringLiteral("v"), false);
    rd.allOpened->click();
    EXPECT("each tab holds its replaced text",
           docOf(a) == "x v y\nv\n" && docOf(b) == u("मूल्य v\nend").toUtf8());
    const long bc = b->SendScintilla(QsciScintillaBase::SCI_GETCURRENTPOS);
    EXPECT("the caret keeps its line and column",
           b->SendScintilla(QsciScintillaBase::SCI_LINEFROMPOSITION, bc) == 1 &&
               b->SendScintilla(QsciScintillaBase::SCI_GETCOLUMN, bc) == 2);
    undo(a);
    undo(b);
    EXPECT("one Undo in each tab brings its text back",
           docOf(a) == "x value y\nvalue\n" && docOf(b) == u("मूल्य value\nend").toUtf8() &&
               !a->SendScintilla(QsciScintillaBase::SCI_CANUNDO) &&
               !b->SendScintilla(QsciScintillaBase::SCI_CANUNDO));
    rd.dlg->close();
    mw.close();
    return 0;
}

// ═══════════════════════════════════════════════════════════════════════
// project_columns
// ═══════════════════════════════════════════════════════════════════════

static QVector<ProjectSearchMatch> projectSearch(const QString &folder, const QString &query,
                                                 qint64 *ms) {
    ProjectSearchWorker worker;
    QVector<ProjectSearchMatch> all;
    QEventLoop loop;
    QObject::connect(&worker, &ProjectSearchWorker::matchesFound, &loop,
                     [&all](const QVector<ProjectSearchMatch> &m) { all += m; });
    QObject::connect(
        &worker, &ProjectSearchWorker::finishedSearch, &loop,
        [&loop](int, int, qint64, qint64) { loop.quit(); }, Qt::QueuedConnection);
    ProjectSearchWorker::Params p;
    p.folder = folder;
    p.query = query;
    p.searchNames = false;
    p.caseSensitive = false;
    p.wholeWord = false;
    p.regex = false;
    p.skipBinary = true;
    QElapsedTimer t;
    t.start();
    QMetaObject::invokeMethod(&worker, [&]() { worker.search(p); }, Qt::QueuedConnection);
    QTimer::singleShot(60000, &loop, &QEventLoop::quit);
    loop.exec();
    *ms = t.elapsed();
    std::sort(all.begin(), all.end(), [](const ProjectSearchMatch &x, const ProjectSearchMatch &y) {
        return x.filePath != y.filePath       ? x.filePath < y.filePath
               : x.lineNumber != y.lineNumber ? x.lineNumber < y.lineNumber
                                              : x.matchStart < y.matchStart;
    });
    return all;
}

// What the worker listed up to v0.1.140 for a literal hit at byte `pos`:
// the column decoded from the line's start.
static ProjectSearchMatch oldColumn(const QString &path, const QByteArray &raw, int pos, int len) {
    int lineStart = raw.lastIndexOf('\n', pos - 1) + 1;
    int lineEnd = raw.indexOf('\n', pos);
    if (lineEnd < 0)
        lineEnd = raw.size();
    ProjectSearchMatch m;
    m.filePath = path;
    m.lineNumber = raw.left(lineStart).count('\n') + 1;
    m.lineContent = QString::fromUtf8(raw.mid(lineStart, lineEnd - lineStart));
    m.matchStart = QString::fromUtf8(raw.mid(lineStart, pos - lineStart)).size();
    m.matchLength = QString::fromUtf8(raw.mid(pos, len)).size();
    return m;
}

static int runProjectColumns() {
    watchdog(150, "project_columns");
    QTemporaryDir dir;
    // Exactness: Hindi, emoji and several hits per line.
    {
        QDir(dir.path()).mkpath(QStringLiteral("small"));
        const QByteArray raw =
            u("नमस्ते needle दुनिया needle\n\xF0\x9F\x98\x80needle x needle\nplain\n"
              "needleneedle\n")
                .toUtf8();
        const QString path = dir.path() + QStringLiteral("/small/a.txt");
        QFile f(path);
        f.open(QIODevice::WriteOnly);
        f.write(raw);
        f.close();
        QVector<ProjectSearchMatch> want;
        for (int pos = raw.indexOf("needle"); pos >= 0; pos = raw.indexOf("needle", pos + 6))
            want.append(oldColumn(path, raw, pos, 6));
        qint64 ms = 0;
        const auto got =
            projectSearch(dir.path() + QStringLiteral("/small"), QStringLiteral("needle"), &ms);
        bool same = got.size() == want.size();
        for (int i = 0; same && i < got.size(); ++i)
            same = got[i].lineNumber == want[i].lineNumber &&
                   got[i].lineContent == want[i].lineContent &&
                   got[i].matchStart == want[i].matchStart &&
                   got[i].matchLength == want[i].matchLength;
        EXPECT(said("columns, lengths and lines match the old decode from the line start",
                    QStringLiteral("%1 hits").arg(got.size())),
               same && want.size() == 6);
    }
    // One 6 MB line of mixed Hindi and ASCII: 5 hits, then 500 (the per-file
    // cap) spread along it. Decoding from the line start for every hit made
    // the second search ~100x the first.
    auto longLine = [](int hits) {
        QByteArray chunk = u("abc दुनिया xyz नमस्ते ").toUtf8();
        QByteArray out;
        const int total = 6 * 1024 * 1024;
        out.reserve(total + 64);
        const int every = total / hits;
        int next = every / 2, placed = 0;
        while (out.size() < total) {
            out += chunk;
            if (out.size() >= next && placed < hits) {
                out += "needle ";
                ++placed;
                next += every;
            }
        }
        return out;
    };
    qint64 msFew = 0, msMany = 0;
    for (int hits : {5, 500}) {
        const QString sub = QStringLiteral("long%1").arg(hits);
        QDir(dir.path()).mkpath(sub);
        const QByteArray raw = longLine(hits);
        const QString path = dir.path() + QLatin1Char('/') + sub + QStringLiteral("/line.txt");
        QFile f(path);
        f.open(QIODevice::WriteOnly);
        f.write(raw);
        f.close();
        qint64 best = -1;
        QVector<ProjectSearchMatch> got;
        for (int run = 0; run < 3; ++run) {
            qint64 ms = 0;
            got = projectSearch(dir.path() + QLatin1Char('/') + sub, QStringLiteral("needle"), &ms);
            best = best < 0 ? ms : qMin(best, ms);
        }
        std::printf("     6 MB line, %d hits: %lld ms\n", hits, static_cast<long long>(best));
        // Spot-check columns against the old decode (first, middle, last hit).
        QVector<int> positions;
        for (int pos = raw.indexOf("needle"); pos >= 0; pos = raw.indexOf("needle", pos + 6))
            positions.append(pos);
        bool same = got.size() == positions.size();
        for (int i : {0, int(positions.size()) / 2, int(positions.size()) - 1}) {
            if (!same || i < 0 || i >= got.size())
                continue;
            const ProjectSearchMatch w = oldColumn(path, raw, positions[i], 6);
            same = got[i].matchStart == w.matchStart && got[i].matchLength == w.matchLength &&
                   got[i].lineNumber == 1;
        }
        EXPECT(said("every hit listed with the old column",
                    QStringLiteral("%1 of %2").arg(got.size()).arg(hits)),
               same && got.size() == hits);
        (hits == 5 ? msFew : msMany) = best;
    }
    const double ratio = double(qMax<qint64>(msMany, 1)) / double(qMax<qint64>(msFew, 20));
    EXPECT(said("100x the hits on one long line cost less than 3x",
                QStringLiteral("%1 ms / %2 ms = %3").arg(msMany).arg(msFew).arg(ratio, 0, 'f', 2)),
           ratio < 3.0);
    return 0;
}

// ═══════════════════════════════════════════════════════════════════════
// hindi
// ═══════════════════════════════════════════════════════════════════════

// About `bytes` of Hindi words (a fixed vocabulary per seed), ending in a
// newline, starting with the word कमल.
static QByteArray hindiText(int bytes, quint32 seed, const QString &marker) {
    static const QString cons = u("कखगघचछजझटठडढतथदधनपफबभमयरलवशषसह");
    static const QStringList vowels = {QString(), u("ा"), u("ि"), u("ी"), u("ु"), u("ू"),
                                       u("े"),     u("ै"),  u("ो"), u("ौ"), u("ं")};
    QRandomGenerator rng(seed);
    QStringList vocab;
    for (int i = 0; i < 4000; ++i) {
        QString w;
        const int syl = 2 + int(rng.bounded(3));
        for (int k = 0; k < syl; ++k)
            w +=
                cons.at(int(rng.bounded(cons.size()))) + vowels.at(int(rng.bounded(vowels.size())));
        vocab << w;
    }
    QByteArray out = u("कमल ").toUtf8() + marker.toUtf8() + ' ';
    out.reserve(bytes + 256);
    while (out.size() < bytes) {
        for (int k = 0; k < 10; ++k) {
            out += vocab.at(int(rng.bounded(vocab.size()))).toUtf8();
            out += ' ';
        }
        out += u("।\n").toUtf8();
    }
    return out;
}

static qint64 bytesReadOnGui(const QVector<Editor *> &eds) {
    qint64 n = 0;
    for (Editor *e : eds)
        n += e->completionStats().bytesRead;
    return n;
}

static int runHindi() {
    watchdog(240, "hindi");
    MainWindow mw;
    mw.show();
    settle();
    const int kDoc = 5 * 1024 * 1024;
    QVector<Editor *> others;
    QVector<QByteArray> bodies;
    QStringList markers;
    for (int k = 0; k < 6; ++k) {
        Editor *ed = freshTab(mw);
        markers << u("चिह्नक") + QString(QChar(0x0966 + k)); // a word only this document has
        bodies << hindiText(kDoc, 100 + quint32(k), markers.last());
        setBytes(ed, bodies.last());
        others << ed;
    }
    Editor *typing = freshTab(mw);
    typing->applyConfig();
    setBytes(typing, hindiText(16 * 1024, 7, u("यहाँ")));
    typing->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    typing->setAutoCompletionThreshold(1); // suggestions from the first letter
    QApplication::setActiveWindow(&mw);
    typing->setFocus();
    // Let painting and the like finish before timing the passes.
    for (QElapsedTimer idle; idle.isValid() ? idle.elapsed() < 3000 : (idle.start(), true);) {
        QElapsedTimer pass;
        pass.start();
        QCoreApplication::processEvents(QEventLoop::AllEvents);
        if (pass.elapsed() < 2)
            break;
        QThread::msleep(5);
    }
    QVector<Editor *> all = others;
    all << typing;
    qint64 otherBytes = 0;
    for (const QByteArray &b : bodies)
        otherBytes += b.size();
    std::printf("-- a Hindi keystroke with %.1f MB in six other tabs\n", otherBytes / 1048576.0);
    for (Editor *e : others)
        EXPECT("another tab's words are not counted yet", e->completionWords().isEmpty());

    // The keystrokes alone (Editor counts its own words on the first one).
    for (QChar c : u("नम")) {
        QKeyEvent ev(QEvent::KeyPress, 0, Qt::NoModifier, QString(c));
        QApplication::sendEvent(typing, &ev);
        QKeyEvent up(QEvent::KeyRelease, 0, Qt::NoModifier, QString(c));
        QApplication::sendEvent(typing, &up);
    }
    EXPECT("the keystroke counted only its own document's words",
           !typing->completionWords().isEmpty());
    for (Editor *e : others)
        EXPECT("and none of the other tabs' on the keystroke", e->completionWords().isEmpty());

    // Now the event loop, one pass at a time, until every other tab is counted.
    qint64 maxBytes = 0, maxPassNs = 0;
    int passes = 0;
    QVector<QPair<qint64, qint64>> slowest; // (ns, bytes) of the five longest passes
    QElapsedTimer wall;
    wall.start();
    auto counted = [&]() {
        for (Editor *e : others)
            if (e->completionWords().isEmpty())
                return false;
        return true;
    };
    while (!counted() && wall.elapsed() < 120000) {
        const qint64 before = bytesReadOnGui(all);
        QElapsedTimer pass;
        pass.start();
        QCoreApplication::processEvents(QEventLoop::AllEvents);
        const qint64 ns = pass.nsecsElapsed(), bytes = bytesReadOnGui(all) - before;
        maxPassNs = qMax(maxPassNs, ns);
        maxBytes = qMax(maxBytes, bytes);
        slowest.append({ns, bytes});
        std::sort(slowest.begin(), slowest.end(),
                  [](const QPair<qint64, qint64> &x, const QPair<qint64, qint64> &y) {
                      return x.first > y.first;
                  });
        if (slowest.size() > 5)
            slowest.removeLast();
        ++passes;
        QThread::msleep(1);
    }
    std::printf("     %d passes; the most any pass read: %lld bytes, the longest pass: %.1f ms\n",
                passes, static_cast<long long>(maxBytes), maxPassNs / 1e6);
    for (const auto &sp : slowest)
        std::printf("       a pass of %.1f ms read %lld bytes\n", sp.first / 1e6,
                    static_cast<long long>(sp.second));
    EXPECT("every other tab's words got counted", counted());
    EXPECT(said("no event-loop pass counted more than 1 MB on the GUI thread",
                QStringLiteral("%1 bytes").arg(maxBytes)),
           maxBytes <= 1024 * 1024);

    // Exactly what a count on the GUI thread finds: count copies in place.
    std::printf("-- the same words as counting on the GUI thread\n");
    qint64 syncNs = 0;
    for (int k = 0; k < others.size(); ++k) {
        // A window of its own, gone after the comparison: as a tab it would
        // use up the 32 MB of counted text the next check needs.
        Editor ref;
        setBytes(&ref, bodies[k]);
        ref.SendScintilla(QsciScintillaBase::SCI_GOTOPOS, long(u("कमल").toUtf8().size()));
        QElapsedTimer t;
        t.start();
        ref.autoCompleteFromDocument(); // counts on this thread
        syncNs = qMax(syncNs, t.nsecsElapsed());
        ref.SendScintilla(QsciScintillaBase::SCI_AUTOCCANCEL);
        const QMap<QString, int> want = ref.completionWords();
        const QMap<QString, int> got = others[k]->completionWords();
        EXPECT(said("tab's counted words equal a GUI-thread count",
                    QStringLiteral("tab %1: %2 words").arg(k + 1).arg(got.size())),
               !want.isEmpty() && got == want && got.contains(markers[k]));
    }
    std::printf("     counting one 5 MB tab on the GUI thread takes %.1f ms\n", syncNs / 1e6);
    EXPECT(said("the longest pass is well under one tab's count on the GUI thread",
                QStringLiteral("%1 ms vs %2 ms")
                    .arg(maxPassNs / 1e6, 0, 'f', 1)
                    .arg(syncNs / 1e6, 0, 'f', 1)),
           syncNs >= 30 * 1000 * 1000 ? maxPassNs * 3 < syncNs : true);

    // A tab edited while its copy is counted takes the edit, not the copy.
    std::printf("-- a tab edited while it is counted\n");
    // 1 MB: the six tabs above hold 30 of the 32 MB counted text may take.
    Editor *late = freshTab(mw);
    setBytes(late, hindiText(1024 * 1024, 999, u("पुराना")));
    for (QChar c : u("म")) {
        QKeyEvent ev(QEvent::KeyPress, 0, Qt::NoModifier, QString(c));
        QApplication::sendEvent(typing, &ev);
        QKeyEvent up(QEvent::KeyRelease, 0, Qt::NoModifier, QString(c));
        QApplication::sendEvent(typing, &up);
    }
    QCoreApplication::processEvents(); // the pass that starts counting it
    late->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    late->SendScintilla(QsciScintillaBase::SCI_ADDTEXT, long(u(" नयाशब्द").toUtf8().size()),
                        u(" नयाशब्द").toUtf8().constData());
    QElapsedTimer w2;
    w2.start();
    while (w2.elapsed() < 3000)
        QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
    // Either counted before the edit and kept in step with it, or (counted
    // from a copy) dropped until asked again: never the words without it.
    std::printf("     after the edit its words are %s\n", late->completionWords().isEmpty()
                                                              ? "not counted (the copy was dropped)"
                                                              : "counted");
    EXPECT("its words never miss the edit",
           late->completionWords().isEmpty() || late->completionWords().contains(u("नयाशब्द")));
    // Asked again (the next keystroke), it counts the edited text.
    for (QChar c : u("न")) {
        QKeyEvent ev(QEvent::KeyPress, 0, Qt::NoModifier, QString(c));
        QApplication::sendEvent(typing, &ev);
        QKeyEvent up(QEvent::KeyRelease, 0, Qt::NoModifier, QString(c));
        QApplication::sendEvent(typing, &up);
    }
    w2.restart();
    while (late->completionWords().isEmpty() && w2.elapsed() < 30000)
        QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
    EXPECT("the edited tab's words hold the word typed into it",
           late->completionWords().contains(u("नयाशब्द")) &&
               late->completionWords().contains(u("पुराना")));
    mw.close();
    return 0;
}

// ═══════════════════════════════════════════════════════════════════════
// accessibility
// ═══════════════════════════════════════════════════════════════════════

// Median ms of a three-line scroll step and of a caret step (each painted),
// around `line`.
static QPair<double, double> stepCosts(Editor *e, long line) {
    e->SendScintilla(QsciScintillaBase::SCI_GOTOLINE, line);
    e->repaint();
    settle();
    QVector<double> scroll, caret;
    for (int i = 0; i < 9; ++i) {
        QElapsedTimer t;
        t.start();
        e->SendScintilla(QsciScintillaBase::SCI_LINESCROLL, uintptr_t(0), (i % 2) ? -3L : 3L);
        e->repaint();
        QCoreApplication::processEvents();
        scroll.append(t.nsecsElapsed() / 1e6);
        t.restart();
        e->SendScintilla((i % 2) ? QsciScintillaBase::SCI_LINEUP : QsciScintillaBase::SCI_LINEDOWN);
        e->repaint();
        QCoreApplication::processEvents();
        caret.append(t.nsecsElapsed() / 1e6);
    }
    std::sort(scroll.begin(), scroll.end());
    std::sort(caret.begin(), caret.end());
    return {scroll[4], caret[4]};
}

static int runAccessibility() {
    watchdog(200, "accessibility");
    MainWindow mw;
    mw.resize(1000, 700);
    mw.show();
    settle();
    Editor *big = freshTab(mw);
    QByteArray text;
    text.reserve(21 * 1024 * 1024);
    for (int i = 0; text.size() < 20 * 1024 * 1024; ++i)
        text += "line " + QByteArray::number(i) + " of plain text for scrolling\n";
    setBytes(big, text);
    big->repaint();
    settle();
    std::printf("-- no assistive technology active\n");
    QAccessibleInterface *iface = QAccessible::queryAccessibleInterface(big);
    EXPECT("the editor has an accessible, an editable text",
           iface && iface->role() == QAccessible::EditableText);
    const long lines = big->SendScintilla(QsciScintillaBase::SCI_GETLINECOUNT);
    QPair<double, double> top = stepCosts(big, 10), mid = stepCosts(big, lines / 2);
    top = qMakePair(qMin(top.first, stepCosts(big, 10).first),
                    qMin(top.second, stepCosts(big, 10).second));
    mid = qMakePair(qMin(mid.first, stepCosts(big, lines / 2).first),
                    qMin(mid.second, stepCosts(big, lines / 2).second));
    std::printf("     20 MB: scroll step %.2f ms at the top, %.2f ms in the middle; caret step "
                "%.2f / %.2f ms\n",
                top.first, mid.first, top.second, mid.second);
    EXPECT(said("a scroll step in the middle costs under 3x one at the top",
                QStringLiteral("%1 vs %2 ms").arg(mid.first, 0, 'f', 2).arg(top.first, 0, 'f', 2)),
           mid.first < 3 * qMax(top.first, 2.0));
    EXPECT(
        said("a caret step in the middle costs under 3x one at the top",
             QStringLiteral("%1 vs %2 ms").arg(mid.second, 0, 'f', 2).arg(top.second, 0, 'f', 2)),
        mid.second < 3 * qMax(top.second, 2.0));

    std::printf("-- a screen reader starts\n");
    Editor *smallEd = freshTab(mw);
    setBytes(smallEd, u("नमस्ते ab\ncd \xF0\x9F\x98\x80 ef").toUtf8());
    smallEd->SendScintilla(QsciScintillaBase::SCI_GOTOPOS, long(u("नमस्ते ").toUtf8().size()));
    settle();
    screenReader(true);
    QAccessibleInterface *read = QAccessible::queryAccessibleInterface(smallEd);
    QAccessibleTextInterface *ti = read ? read->textInterface() : nullptr;
    EXPECT("the editor's accessible reads its text", ti != nullptr);
    // QScintilla's accessible learns the caret at the next update.
    smallEd->SendScintilla(QsciScintillaBase::SCI_GOTOPOS, 0L);
    smallEd->repaint();
    smallEd->SendScintilla(QsciScintillaBase::SCI_GOTOPOS, long(u("नमस्ते ").toUtf8().size()));
    smallEd->repaint();
    settle();
    if (ti) {
        const QString all = ti->text(0, ti->characterCount());
        std::printf("     text: %s, caret at %d\n", qPrintable(all), ti->cursorPosition());
        EXPECT("the whole text, and the caret's character offset",
               all == u("नमस्ते ab\ncd \xF0\x9F\x98\x80 ef") &&
                   ti->cursorPosition() == u("नमस्ते ").toUcs4().size());
    }
    QAccessibleInterface *bigRead = QAccessible::queryAccessibleInterface(big);
    EXPECT("an editor shown before it started reads its text too",
           bigRead && bigRead->textInterface());

    std::printf("-- and stops\n");
    screenReader(false);
    if (TabManager *tabs = mw.findChild<TabManager *>())
        tabs->setCurrentWidget(big); // shown, so its caret is reported
    settle();
    const QPair<double, double> after = stepCosts(big, lines / 2);
    std::printf("     20 MB, middle: scroll step %.2f ms, caret step %.2f ms\n", after.first,
                after.second);
    EXPECT(said("a caret step in the middle costs under 3x one at the top again",
                QStringLiteral("%1 vs %2 ms")
                    .arg(after.second, 0, 'f', 2)
                    .arg(top.second, 0, 'f', 2)),
           after.second < 3 * qMax(top.second, 2.0));
    QAccessibleInterface *plainAgain = QAccessible::queryAccessibleInterface(big);
    EXPECT("its accessible is the plain one again (no text)",
           plainAgain && plainAgain->role() == QAccessible::EditableText &&
               !plainAgain->textInterface());
    mw.close();
    return 0;
}

// ═══════════════════════════════════════════════════════════════════════
// fonts
// ═══════════════════════════════════════════════════════════════════════

#if defined(Q_OS_LINUX)
// Every call this binary makes to QFontDatabase::families(), counted: the
// definition here takes the place of Qt's for this executable's own calls
// and forwards to Qt's.
static std::atomic<int> g_familiesAny{0}, g_familiesByScript{0};
QStringList QFontDatabase::families(QFontDatabase::WritingSystem writingSystem) const {
    using Real = QStringList (*)(const QFontDatabase *, QFontDatabase::WritingSystem);
    static const Real real = reinterpret_cast<Real>(
        dlsym(RTLD_NEXT, "_ZNK13QFontDatabase8familiesENS_13WritingSystemE"));
    (writingSystem == QFontDatabase::Any ? g_familiesAny : g_familiesByScript)++;
    return real ? real(this, writingSystem) : QStringList();
}
#endif

static int runFonts() {
    watchdog(150, "fonts");
    QTemporaryDir dir;
    MainWindow mw;
    mw.show();
    settle();
    const char *exts[] = {"cpp", "py", "js", "md", "json", "txt", "rs", "java", "html", "sql"};
    int opened = 0;
    for (int i = 0; i < 40; ++i) {
        const QString path =
            dir.path() + QStringLiteral("/f%1.%2").arg(i).arg(QLatin1String(exts[i % 10]));
        QFile f(path);
        f.open(QIODevice::WriteOnly);
        f.write("x = 1\n");
        f.close();
        mw.openFile(path);
        if (mw.currentEditor() && mw.currentEditor()->filePath() == path)
            ++opened;
    }
    settle();
    std::printf("-- 40 files opened\n");
    EXPECT(said("the files opened", QString::number(opened)), opened == 40);
#if defined(Q_OS_LINUX)
    std::printf("     QFontDatabase::families() calls: %d (any script), %d (one script)\n",
                g_familiesAny.load(), g_familiesByScript.load());
    EXPECT(said("the family list was read at most once in this process",
                QStringLiteral("%1 reads").arg(g_familiesAny.load())),
           g_familiesAny.load() <= 1);
#endif
#ifdef NOTEPATRA_FONT_FAMILY_CACHE
    std::printf("-- a font the app registers itself\n");
    const int before = notepatraFontFamilyCache().reads;
    notepatraFontFamiliesChanged();
    notepatraFamilyInstalled(QStringLiteral("DejaVu Sans"));
    notepatraFamilyInstalled(QStringLiteral("Noto Sans"));
    EXPECT("is picked up: the list is read again, once",
           notepatraFontFamilyCache().reads == before + 1);
    // The font pack registering a downloaded font: any font file will do
    // (it need not be new to the system; the list must be read again).
    QString fontFile;
    for (const QString &dirName :
         {QStringLiteral("/usr/share/fonts"), QStringLiteral("/usr/local/share/fonts")}) {
        QDirIterator it(dirName, {QStringLiteral("*.ttf")}, QDir::Files,
                        QDirIterator::Subdirectories);
        if (it.hasNext()) {
            fontFile = it.next();
            break;
        }
    }
    if (fontFile.isEmpty()) {
        std::printf("     (no font file on this system to register: font pack check skipped)\n");
    } else {
        const QString target =
            QDir(NotepatraFontPack::fontsDir()).absoluteFilePath(QStringLiteral("perf-test.ttf"));
        QFile::copy(fontFile, target);
        notepatraFamilyInstalled(QStringLiteral("DejaVu Sans")); // the list is current
        const int beforePack = notepatraFontFamilyCache().reads;
        const int registered = NotepatraFontPack::loadInstalledFonts();
        notepatraFamilyInstalled(QStringLiteral("DejaVu Sans"));
        notepatraFamilyInstalled(QStringLiteral("Noto Sans"));
        EXPECT(said("a font the font pack registers is picked up: the list is read again, once",
                    QStringLiteral("%1 registered, %2 reads")
                        .arg(registered)
                        .arg(notepatraFontFamilyCache().reads - beforePack)),
               registered > 0 && notepatraFontFamilyCache().reads == beforePack + 1);
    }
    EXPECT("the cached lookup answers like the font database",
           notepatraInstalledFamily(QStringLiteral("no such family 0141")).isEmpty() &&
               (QFontDatabase().families().isEmpty() ||
                notepatraInstalledFamily(QFontDatabase().families().first().toUpper()) ==
                    QFontDatabase().families().first()));
#endif
    mw.close();
    return 0;
}

// ═══════════════════════════════════════════════════════════════════════
// emoji
// ═══════════════════════════════════════════════════════════════════════

static QStringList gridTexts(EmojiPicker *p) {
    QStringList out;
    for (int i = 0; i < p->grid()->count(); ++i)
        out << p->grid()->item(i)->text();
    return out;
}

static int runEmoji() {
    watchdog(120, "emoji");
    MainWindow mw;
    mw.show();
    settle();
    Editor *ed = freshTab(mw);
    auto *p = new EmojiPicker(&mw);
    p->popupFor(ed);
    settle();
    for (const char *q : {"s", "sm", "smi", "smil", "smile"}) {
        QElapsedTimer t;
        t.start();
        p->searchBox()->setText(QLatin1String(q));
        std::printf("     a refill for \"%s\": %.1f ms, %d glyphs\n", q, t.nsecsElapsed() / 1e6,
                    p->grid()->count());
    }
    p->searchBox()->clear();
    // What the grid shows for a query set at once (code, not typing).
    p->searchBox()->setText(QStringLiteral("smile"));
    const QStringList wantSmile = gridTexts(p);
    p->searchBox()->setText(QStringLiteral("fire"));
    const QStringList wantFire = gridTexts(p);
    EXPECT("text set by code shows its matches at once",
           !wantSmile.isEmpty() && !wantFire.isEmpty());
    p->searchBox()->clear();
    settle();

    int refills = 0;
    QObject::connect(p->grid()->model(), &QAbstractItemModel::modelReset, p,
                     [&refills]() { ++refills; });
    std::printf("-- typing \"smile\" letter by letter\n");
    p->searchBox()->setFocus();
    QTest::keyClicks(p->searchBox(), QStringLiteral("smile")); // no event loop between the letters
    std::printf("     grid refills while typing: %d\n", refills);
    EXPECT(
        said("no refill for each letter while typing", QStringLiteral("%1 refills").arg(refills)),
        refills == 0);
    QTest::qWait(600);
    EXPECT(said("one refill once the typing pauses", QStringLiteral("%1 refills").arg(refills)),
           refills == 1);
    EXPECT("and it lists what the query set at once lists", gridTexts(p) == wantSmile);

    std::printf("-- Enter and Down right after typing\n");
    p->searchBox()->clear();
    settle();
    QTest::keyClicks(p->searchBox(), QStringLiteral("fire"));
    QTest::keyClick(p->searchBox(), Qt::Key_Down);
    EXPECT("Down shows the typed query's matches",
           gridTexts(p) == wantFire && p->grid()->hasFocus());
    p->searchBox()->setFocus();
    p->searchBox()->clear();
    settle();
    QTest::keyClicks(p->searchBox(), QStringLiteral("fire"));
    QTest::keyClick(p->searchBox(), Qt::Key_Return);
    settle();
    EXPECT(said("Enter inserts the typed query's first match", ed->text()),
           ed->text() == wantFire.value(0));
    mw.close();
    return 0;
}

// ═══════════════════════════════════════════════════════════════════════
// typing_end
// ═══════════════════════════════════════════════════════════════════════

// Insert and delete notifications that reach the editor. QScintilla sends a
// screen reader its text event from each one (counting the characters before
// it first); without a platform accessibility (offscreen) Qt drops the event
// itself, so the notification is what this test sees of that path.
struct ChangeCounts {
    int notices = 0;  // SC_MOD_INSERTTEXT / DELETETEXT delivered
    int textChanged = 0;
    int linesChanged = 0;
};

// Median ms of one key (press, release, the events after it) at `pos`.
static double keyCost(Editor *e, long pos, int keys, Qt::Key key = Qt::Key_Q) {
    e->SendScintilla(QsciScintillaBase::SCI_GOTOPOS, pos);
    e->SendScintilla(QsciScintillaBase::SCI_SCROLLCARET);
    e->repaint();
    settle();
    QVector<double> ms;
    for (int i = 0; i < keys; ++i) {
        QElapsedTimer t;
        t.start();
        QTest::keyClick(e, key);
        e->repaint();
        QCoreApplication::processEvents();
        ms.append(t.nsecsElapsed() / 1e6);
    }
    std::sort(ms.begin(), ms.end());
    return ms[ms.size() / 2];
}

static int runTypingEnd() {
    watchdog(280, "typing_end");
    QTemporaryDir dir;
    MainWindow mw;
    mw.resize(1000, 700);
    mw.show();
    settle();
    EditJournals *journals = mw.editJournals();
    EXPECT("the window journals its tabs", journals != nullptr);
    if (!journals)
        return 1;
    journals->setQuietMs(600000); // records only, no copy in a pause

    const QString path = dir.path() + QStringLiteral("/big.csv");
    {
        QByteArray text;
        text.reserve(33 * 1024 * 1024);
        for (int i = 0; text.size() < 32 * 1024 * 1024; ++i)
            text += QByteArray::number(i) + ",alpha,\xe0\xa4\xa8\xe0\xa4\xae," +
                    QByteArray::number(i * 7) + ",ok\n";
        QFile f(path);
        f.open(QIODevice::WriteOnly);
        f.write(text);
    }
    mw.openFile(path);
    Editor *e = mw.currentEditor();
    EXPECT("the 32 MB file opened", e && e->filePath() == path);
    if (!e)
        return 1;
    e->setFocus();
    settle();
    ChangeCounts n;
    QObject::connect(e, &QsciScintillaBase::SCN_MODIFIED, e, [&n](int, int type) {
        if (type & (QsciScintillaBase::SC_MOD_INSERTTEXT | QsciScintillaBase::SC_MOD_DELETETEXT))
            ++n.notices;
    });
    QObject::connect(e, &QsciScintilla::textChanged, e, [&n]() { ++n.textChanged; });
    QObject::connect(e, &QsciScintilla::linesChanged, e, [&n]() { ++n.linesChanged; });

    std::printf("-- no assistive technology active\n");
    EXPECT("a 32 MB document's insert and delete notifications are masked", e->changesMasked());
    const long len = long(e->SendScintilla(QsciScintillaBase::SCI_GETLENGTH));
    const double top = keyCost(e, 0, 9), mid = keyCost(e, len / 2, 9),
                 end = keyCost(e, long(e->SendScintilla(QsciScintillaBase::SCI_GETLENGTH)), 9);
    std::printf("     32 MB: a key costs %.2f ms at the top, %.2f ms in the middle, %.2f ms at "
                "the end\n",
                top, mid, end);
    EXPECT(said("a key at the end costs under 3x one at the top",
                QStringLiteral("%1 vs %2 ms").arg(end, 0, 'f', 2).arg(top, 0, 'f', 2)),
           end < 3 * qMax(top, 1.0));
    EXPECT(said("and in the middle",
                QStringLiteral("%1 vs %2 ms").arg(mid, 0, 'f', 2).arg(top, 0, 'f', 2)),
           mid < 3 * qMax(top, 1.0));
    EXPECT(said("27 keys, no insert notification reached QScintilla's accessible path",
                QStringLiteral("%1 notifications").arg(n.notices)),
           n.notices == 0);
    EXPECT(said("every key still told textChanged", QStringLiteral("%1 of 27").arg(n.textChanged)),
           n.textChanged == 27);

    std::printf("-- every change still reaches what an insert or delete feeds\n");
    const QString id = journals->idFor(e);
    const auto journalHasText = [&]() {
        journals->waitForWriter();
        NpJournal::Recovered rec;
        return !id.isEmpty() && NpJournal::recover(journals->directory(), id, &rec) &&
               rec.doc == e->documentBytes();
    };
    EXPECT("the journal replays to the text", journalHasText());
    EXPECT("in step", journals->statsFor(e).mismatches == 0 && !journals->statsFor(e).failed);
    const long endLine = long(e->lines()) - 1;
    EXPECT("change history marks the typed line",
           (e->markersAtLine(int(endLine)) & (1 << 23)) && e->modifiedLineCount() >= 3);
    n = ChangeCounts();
    e->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    QTest::keyClick(e, Qt::Key_Return);
    QTest::keyClick(e, Qt::Key_X);
    QTest::keyClick(e, Qt::Key_Backspace);
    QTest::keyClick(e, Qt::Key_Backspace);
    settle();
    EXPECT(said("Enter, a key, two Backspaces: four textChanged, two linesChanged",
                QStringLiteral("%1, %2").arg(n.textChanged).arg(n.linesChanged)),
           n.textChanged == 4 && n.linesChanged == 2 && n.notices == 0);
    const QByteArray pasted = "first,\xe0\xa4\x95\nsecond\nthird\n";
    e->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    e->SendScintilla(QsciScintillaBase::SCI_REPLACESEL, uintptr_t(0), pasted.constData());
    settle();
    const int lastLine = e->lines() - 1;
    EXPECT("a three-line paste by code: its lines are marked, linesChanged said",
           (e->markersAtLine(lastLine - 1) & (1 << 23)) &&
               (e->markersAtLine(lastLine - 3) & (1 << 23)) && n.linesChanged == 3);
    e->SendScintilla(QsciScintillaBase::SCI_UNDO);
    e->SendScintilla(QsciScintillaBase::SCI_REDO);
    e->SendScintilla(QsciScintillaBase::SCI_UNDO);
    EXPECT("undo, redo, undo: the journal has each", journalHasText());
    // A word the phonetic composer or the emoji picker commits goes in once.
    const QByteArray beforeCommit = e->documentBytes();
    e->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    const NpTextCommit::Path pathTaken = NpTextCommit::commit(e, u("नमस्ते"));
    settle();
    EXPECT(said("a committed Hindi word goes in once, by key events",
                QString::fromUtf8(e->documentBytes().mid(beforeCommit.size()))),
           e->documentBytes() == beforeCommit + u("नमस्ते").toUtf8() &&
               pathTaken == NpTextCommit::Path::KeyEvents);
    e->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    QTest::keyClick(e, Qt::Key_Return);
    settle();
    EXPECT("the journal has all of it, in step",
           journalHasText() && journals->statsFor(e).mismatches == 0);

    std::printf("-- a screen reader starts\n");
    n = ChangeCounts();
    screenReader(true);
    EXPECT("its notifications come back at once", !e->changesMasked());
    e->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    for (int i = 0; i < 3; ++i)
        QTest::keyClick(e, Qt::Key_Z);
    QTest::keyClick(e, Qt::Key_Backspace);
    settle();
    EXPECT(said("3 keys and a Backspace: 4 notifications (each a text event), 4 textChanged",
                QStringLiteral("%1, %2").arg(n.notices).arg(n.textChanged)),
           n.notices == 4 && n.textChanged == 4);
    {
        QAccessibleInterface *ai = QAccessible::queryAccessibleInterface(e);
        QAccessibleTextInterface *ti = ai ? ai->textInterface() : nullptr;
        const int count = ti ? ti->characterCount() : 0;
        EXPECT("it reads the text up to the last key",
               ti && ti->text(count - 3, count) == QStringLiteral("\nzz"));
    }
    EXPECT("the journal has them", journalHasText());

    std::printf("-- and stops\n");
    screenReader(false);
    n = ChangeCounts();
    EXPECT("masked again", e->changesMasked());
    const double endAfter =
        keyCost(e, long(e->SendScintilla(QsciScintillaBase::SCI_GETLENGTH)), 9);
    EXPECT(said("a key at the end is fast again (the reader's accessible went with it)",
                QStringLiteral("%1 vs %2 ms").arg(endAfter, 0, 'f', 2).arg(top, 0, 'f', 2)),
           endAfter < 3 * qMax(top, 1.0));
    EXPECT(said("9 keys: no notification, 9 textChanged",
                QStringLiteral("%1, %2").arg(n.notices).arg(n.textChanged)),
           n.notices == 0 && n.textChanged == 9);
    EXPECT("the journal has them", journalHasText());

    std::printf("-- across the size\n");
    Editor *smallEd = freshTab(mw);
    setBytes(smallEd, QByteArray(1024 * 1024, 'a'));
    settle();
    const bool smallPlain = !smallEd->changesMasked();
    smallEd->SendScintilla(QsciScintillaBase::SCI_DOCUMENTEND);
    const QByteArray more(1536 * 1024, 'b');
    smallEd->SendScintilla(QsciScintillaBase::SCI_REPLACESEL, uintptr_t(0), more.constData());
    settle();
    const bool grownMasked = smallEd->changesMasked();
    smallEd->SendScintilla(QsciScintillaBase::SCI_UNDO);
    settle();
    EXPECT(said("1 MB plain; a paste to 2.5 MB masks; its undo unmasks",
                QStringLiteral("%1 %2 %3")
                    .arg(smallPlain)
                    .arg(grownMasked)
                    .arg(!smallEd->changesMasked())),
           smallPlain && grownMasked && !smallEd->changesMasked());

    mw.close();
    return 0;
}

// ═══════════════════════════════════════════════════════════════════════
// a11y_status
// ═══════════════════════════════════════════════════════════════════════

static bool until(const std::function<bool()> &cond, int ms) {
    QElapsedTimer t;
    t.start();
    while (!cond()) {
        if (t.elapsed() > ms)
            return false;
        QApplication::processEvents(QEventLoop::AllEvents, 20);
        QThread::msleep(2);
    }
    return true;
}

// Plain (no text, the fast path) or QScintilla's (reads the text).
static bool readsText(QWidget *w) {
    QAccessibleInterface *ai = QAccessible::queryAccessibleInterface(w);
    return ai && ai->textInterface();
}

#if defined(Q_OS_LINUX)
// A private session bus (dbus-daemon with a config of its own: no services
// to start, nothing of the desktop's) and on it a stand-in for the AT-SPI bus
// launcher (this binary, section a11y_launcher, in a process of its own like
// the real one), both started before the QApplication: every connection in
// this process, Qt's own AT-SPI bridge's included, is to that bus, and finds
// the launcher already there, as on a desktop.
static pid_t g_busPid = 0, g_launcherPid = 0;
static QString g_busDir;

static void stopPrivateBus() {
    for (pid_t *pid : {&g_launcherPid, &g_busPid})
        if (*pid > 0) {
            kill(*pid, SIGTERM);
            waitpid(*pid, nullptr, 0);
            *pid = 0;
        }
    if (!g_busDir.isEmpty())
        QDir(g_busDir).removeRecursively();
}

// Runs argv with its stdout on a pipe; the first line it prints, within 10 s.
static QByteArray spawnUntilFirstLine(const QList<QByteArray> &argv, pid_t *pidOut) {
    int fds[2];
    if (pipe(fds) != 0)
        return QByteArray();
    const pid_t pid = fork();
    if (pid == 0) {
        prctl(PR_SET_PDEATHSIG, SIGTERM);  // never outlives the test
        close(fds[0]);
        dup2(fds[1], 1);
        close(fds[1]);
        QVector<char *> args;
        for (const QByteArray &a : argv)
            args.append(const_cast<char *>(a.constData()));
        args.append(nullptr);
        execvp(args[0], args.data());
        _exit(127);
    }
    close(fds[1]);
    if (pid < 0) {
        close(fds[0]);
        return QByteArray();
    }
    *pidOut = pid;
    QByteArray line;
    pollfd p{fds[0], POLLIN, 0};
    while (!line.contains('\n') && poll(&p, 1, 10000) > 0) {
        char buf[256];
        const ssize_t n = read(fds[0], buf, sizeof buf);
        if (n <= 0)
            break;
        line.append(buf, int(n));
    }
    close(fds[0]);
    return line.left(line.indexOf('\n')).trimmed();
}

static bool startPrivateBus(const char *self) {
    const QByteArray base = qgetenv("TMPDIR");
    QByteArray dir = (base.isEmpty() ? QByteArray("/tmp") : base) + "/np-a11y-bus-XXXXXX";
    if (dir.size() > 80)
        dir = "/tmp/np-a11y-bus-XXXXXX";  // a socket path has room for about 100 bytes
    if (!mkdtemp(dir.data()))
        return false;
    g_busDir = QString::fromLocal8Bit(dir);
    std::atexit(stopPrivateBus);
    const QString conf = g_busDir + QStringLiteral("/bus.conf");
    {
        QFile f(conf);
        if (!f.open(QIODevice::WriteOnly))
            return false;
        f.write("<!DOCTYPE busconfig PUBLIC \"-//freedesktop//DTD D-BUS Bus Configuration 1.0//EN\"\n"
                " \"http://www.freedesktop.org/standards/dbus/1.0/busconfig.dtd\">\n"
                "<busconfig>\n  <type>session</type>\n  <listen>unix:path=" +
                dir + "/bus</listen>\n  <auth>EXTERNAL</auth>\n"
                "  <policy context=\"default\">\n"
                "    <allow send_destination=\"*\" eavesdrop=\"true\"/>\n"
                "    <allow eavesdrop=\"true\"/>\n    <allow own=\"*\"/>\n"
                "  </policy>\n</busconfig>\n");
    }
    const QByteArray address = spawnUntilFirstLine(
        {"dbus-daemon", "--nofork", "--nosyslog", "--config-file=" + conf.toLocal8Bit(),
         "--print-address=1"},
        &g_busPid);
    if (address.isEmpty())
        return false;
    qputenv("DBUS_SESSION_BUS_ADDRESS", address);
    return spawnUntilFirstLine({self, "a11y_launcher"}, &g_launcherPid) == "ready";
}

// The stand-in launcher: org.a11y.Bus at /org/a11y/bus with org.a11y.Status
// (ScreenReaderEnabled, IsEnabled) and PropertiesChanged, as at-spi-bus-
// launcher has them. The test drives it through org.notepatra.TestLauncher
// /np/test: Set(name, on), Leave() and ComeBack() (org.a11y.Bus released and
// taken again), Reads() (the GetAll calls so far).
class FakeA11yBus : public QDBusVirtualObject {
public:
    explicit FakeA11yBus(const QDBusConnection &c) : m_conn(c) {}
    bool up() {
        return m_conn.registerVirtualObject(QStringLiteral("/org/a11y/bus"), this) &&
               m_conn.registerVirtualObject(QStringLiteral("/np/test"), this) &&
               m_conn.registerService(QStringLiteral("org.notepatra.TestLauncher")) &&
               m_conn.registerService(QStringLiteral("org.a11y.Bus"));
    }
    QString introspect(const QString &) const override { return QString(); }
    bool handleMessage(const QDBusMessage &m, const QDBusConnection &c) override {
        const QVariantList args = m.arguments();
        if (m.path() == QLatin1String("/np/test")) {
            if (m.member() == QLatin1String("Set"))
                set(args.value(0).toString(), args.value(1).toBool());
            else if (m.member() == QLatin1String("Leave"))
                m_conn.unregisterService(QStringLiteral("org.a11y.Bus"));
            else if (m.member() == QLatin1String("ComeBack"))
                m_conn.registerService(QStringLiteral("org.a11y.Bus"));
            c.send(m.member() == QLatin1String("Reads") ? m.createReply(m_reads) : m.createReply());
            return true;
        }
        if (m.interface() != QLatin1String("org.freedesktop.DBus.Properties") ||
            args.value(0).toString() != QLatin1String("org.a11y.Status"))
            return false;
        if (m.member() == QLatin1String("GetAll")) {
            ++m_reads;
            const QVariantMap props{{QStringLiteral("ScreenReaderEnabled"), m_screenReader},
                                    {QStringLiteral("IsEnabled"), m_enabled}};
            c.send(m.createReply(QVariant(props)));
            return true;
        }
        if (m.member() == QLatin1String("Get")) {
            const bool v = args.value(1).toString() == QLatin1String("IsEnabled") ? m_enabled
                                                                                   : m_screenReader;
            c.send(m.createReply(QVariant::fromValue(QDBusVariant(v))));
            return true;
        }
        return false;
    }

private:
    void set(const QString &name, bool on) {
        (name == QLatin1String("IsEnabled") ? m_enabled : m_screenReader) = on;
        QDBusMessage sig = QDBusMessage::createSignal(QStringLiteral("/org/a11y/bus"),
                                                      QStringLiteral("org.freedesktop.DBus.Properties"),
                                                      QStringLiteral("PropertiesChanged"));
        sig << QStringLiteral("org.a11y.Status") << QVariantMap{{name, on}} << QStringList();
        m_conn.send(sig);
    }
    QDBusConnection m_conn;
    bool m_screenReader = false, m_enabled = false;
    int m_reads = 0;
};

static int runA11yLauncher() {
    FakeA11yBus fake(QDBusConnection::sessionBus());
    if (!fake.up())
        return 1;
    std::printf("ready\n");
    return QCoreApplication::exec();
}

// A call to the stand-in launcher's test interface; its int answer, if any.
static int launcher(const char *method, const QVariantList &args = {}) {
    QDBusMessage call = QDBusMessage::createMethodCall(
        QStringLiteral("org.notepatra.TestLauncher"), QStringLiteral("/np/test"),
        QStringLiteral("org.notepatra.TestLauncher"), QString::fromLatin1(method));
    call.setArguments(args);
    const QDBusMessage reply = QDBusConnection::sessionBus().call(call, QDBus::Block, 5000);
    return reply.arguments().value(0).toInt();
}
#endif

// The Preferences dialog through Settings > Preferences..., the choice made,
// OK clicked.
static bool choosePreference(MainWindow &mw, const QString &value) {
    QAction *prefs = nullptr;
    const QString text = QCoreApplication::translate("MainWindow", "&Preferences...");
    for (QAction *top : mw.menuBar()->actions())
        if (top->menu() && !prefs)
            prefs = actionNamed(top->menu(), text);
    if (!prefs)
        return false;
    bool chosen = false;
    QTimer poll;
    poll.setInterval(20);
    QObject::connect(&poll, &QTimer::timeout, &poll, [&]() {
        auto *dlg = qobject_cast<PreferencesDialog *>(QApplication::activeModalWidget());
        if (!dlg)
            return;
        poll.stop();
        auto *combo = dlg->findChild<QComboBox *>(QStringLiteral("screenReaderSupportCombo"));
        const int idx = combo ? combo->findData(value) : -1;
        if (idx >= 0) {
            combo->setCurrentIndex(idx);
            chosen = true;
        }
        auto *box = dlg->findChild<QDialogButtonBox *>();
        if (chosen && box && box->button(QDialogButtonBox::Ok))
            box->button(QDialogButtonBox::Ok)->click();
        else
            dlg->reject();
    });
    poll.start();
    prefs->trigger();
    settle();
    return chosen;
}

static int runA11yEnvChild() {
    // QT_LINUX_ACCESSIBILITY_ALWAYS_ON is set, the bus's flags are false.
    NpA11yWatch::start();
    Editor e;
    e.resize(600, 400);
    e.show();
    setBytes(&e, QByteArray(3 * 1024 * 1024, 'x'));
    settle();
    until([]() { return false; }, 300);  // the bus's answer, if any, is in
    std::printf("wanted %d masked %d reads %d\n", int(NpA11y::fullSupportWanted()),
                int(e.changesMasked()), int(readsText(&e)));
    return 0;
}

static int runA11yStatus() {
    watchdog(280, "a11y_status");
    MainWindow mw;
    mw.resize(1000, 700);
    mw.show();
    settle();
    Editor *e = freshTab(mw);
    {
        QByteArray text;
        text.reserve(25 * 1024 * 1024);
        for (int i = 0; text.size() < 24 * 1024 * 1024; ++i)
            text += QByteArray::number(i) + ",alpha,beta," + QByteArray::number(i * 3) + "\n";
        setBytes(e, text);
    }
    e->setFocus();
    settle();
    int notices = 0;
    QObject::connect(e, &QsciScintillaBase::SCN_MODIFIED, e, [&notices](int, int type) {
        if (type & (QsciScintillaBase::SC_MOD_INSERTTEXT | QsciScintillaBase::SC_MOD_DELETETEXT))
            ++notices;
    });
    const auto endPos = [e]() { return long(e->SendScintilla(QsciScintillaBase::SCI_GETLENGTH)); };
    const double top = keyCost(e, 0, 9);
    // Fast: masked, the plain accessible, no notification reaches
    // QScintilla's accessible, and a key at the end costs about what one at
    // the top does (under 3x, with a 4 ms floor for a busy machine; the
    // standard path costs over 100 ms a key at the end of 24 MB).
    const auto expectFast = [&](const char *what) {
        notices = 0;
        const double end = keyCost(e, endPos(), 9);
        std::printf("     %s: Qt active %d, wanted %d, masked %d, reads text %d; a key %.2f ms "
                    "at the end, %.2f at the top\n",
                    what, int(QAccessible::isActive()), int(NpA11y::fullSupportWanted()),
                    int(e->changesMasked()), int(readsText(e)), end, top);
        EXPECT(said("fast: masked, plain accessible, no notifications, a key at the end about "
                    "what one at the top costs",
                    QStringLiteral("%1 ms, %2 notifications").arg(end, 0, 'f', 2).arg(notices)),
               !NpA11y::fullSupportWanted() && e->changesMasked() && !readsText(e) &&
                   end < 3 * qMax(top, 4.0) && notices == 0);
    };
    // Standard: QScintilla's accessible reads the text, every insert and
    // delete notification flows.
    const auto expectStandard = [&](const char *what) {
        notices = 0;
        const double end = keyCost(e, endPos(), 3, Qt::Key_Z);
        QTest::keyClick(e, Qt::Key_Backspace);
        settle();
        QAccessibleInterface *ai = QAccessible::queryAccessibleInterface(e);
        QAccessibleTextInterface *ti = ai ? ai->textInterface() : nullptr;
        const int count = ti ? ti->characterCount() : 0;
        std::printf("     %s: wanted %d, masked %d; a key %.2f ms at the end (QScintilla's "
                    "accessible path), %d notifications\n",
                    what, int(NpA11y::fullSupportWanted()), int(e->changesMasked()), end, notices);
        EXPECT(said("standard: not masked, 4 notifications for 3 keys and a Backspace, the "
                    "reader reads the text up to the last key",
                    QStringLiteral("%1 notifications").arg(notices)),
               NpA11y::fullSupportWanted() && !e->changesMasked() && notices == 4 && ti &&
                   ti->text(count - 2, count) == QStringLiteral("zz"));
    };

#if defined(Q_OS_LINUX)
    EXPECT("a private session bus, the stand-in launcher on it",
           g_busPid > 0 && g_launcherPid > 0 &&
               QDBusConnection::sessionBus().interface()->isServiceRegistered(
                   QStringLiteral("org.a11y.Bus")));
    const auto setFlag = [](const char *name, bool on) {
        launcher("Set", {QString::fromLatin1(name), on});
    };
    std::printf("-- 1. the AT-SPI bus is there, both flags false, Qt's accessibility on\n");
    NpA11yWatch::start();
    std::printf("     QAccessible::isActive() = %d (the platform's own: 1 under xcb with "
                "AT_SPI_BUS on the root window, 0 offscreen)\n",
                int(QAccessible::isActive()));
    QAccessible::setActive(true);  // what Qt's bridge says when the bus is there
    EXPECT("the watcher read the status", until([]() { return launcher("Reads") >= 1; }, 5000));
    settle();
    expectFast("flags false");

    std::printf("-- 2. ScreenReaderEnabled on (Orca starts), then off\n");
    setFlag("ScreenReaderEnabled", true);
    EXPECT("followed at once (PropertiesChanged)",
           until([]() { return NpA11y::fullSupportWanted(); }, 5000));
    expectStandard("screen reader on");
    setFlag("ScreenReaderEnabled", false);
    EXPECT("followed back", until([]() { return !NpA11y::fullSupportWanted(); }, 5000));
    expectFast("screen reader off");

    std::printf("-- 3. IsEnabled on, then off\n");
    setFlag("IsEnabled", true);
    EXPECT("followed", until([]() { return NpA11y::fullSupportWanted(); }, 5000));
    expectStandard("IsEnabled on");
    setFlag("IsEnabled", false);
    EXPECT("followed back", until([]() { return !NpA11y::fullSupportWanted(); }, 5000));

    std::printf("-- the launcher leaves (no status to read: Qt's own state decides), and comes "
                "back\n");
    launcher("Leave");
    EXPECT("gone: unreachable, Qt active, so full support",
           until([]() { return NpA11y::platformAnswer().statusUnreachable; }, 5000) &&
               until([]() { return NpA11y::fullSupportWanted(); }, 5000));
    QAccessible::setActive(false);
    EXPECT("and Qt inactive: fast",
           until([]() { return !NpA11y::fullSupportWanted(); }, 5000));
    QAccessible::setActive(true);
    until([]() { return NpA11y::fullSupportWanted(); }, 5000);
    const int readsBefore = launcher("Reads");
    launcher("ComeBack");
    EXPECT("back: read again, both flags false, so fast with Qt active",
           until([&]() { return launcher("Reads") > readsBefore; }, 5000) &&
               until([]() { return !NpA11y::platformAnswer().statusUnreachable &&
                                   !NpA11y::fullSupportWanted(); }, 5000));
    expectFast("launcher back");

    std::printf("-- 4. QT_LINUX_ACCESSIBILITY_ALWAYS_ON (a fresh process)\n");
    {
        QProcess child;
        QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
        env.insert(QStringLiteral("QT_LINUX_ACCESSIBILITY_ALWAYS_ON"), QStringLiteral("1"));
        child.setProcessEnvironment(env);
        QEventLoop loop;
        QObject::connect(&child, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
                         &loop, &QEventLoop::quit);
        QTimer::singleShot(60000, &loop, &QEventLoop::quit);
        child.start(QCoreApplication::applicationFilePath(), {QStringLiteral("a11y_env")});
        loop.exec();
        const QByteArray out = child.readAllStandardOutput();
        QByteArray line = out.mid(out.indexOf("wanted "));
        line = line.left(line.indexOf('\n')).trimmed();
        std::printf("     child: %s\n", line.constData());
        EXPECT("wanted with both flags false: not masked, reads the text",
               line == QByteArray("wanted 1 masked 0 reads 1"));
    }
#else
    std::printf("-- the platform's own answer\n");
    NpA11yWatch::start();
    settle();
    const NpA11y::PlatformAnswer real = NpA11y::platformAnswer();
    std::printf("     screen reader flag %d, VoiceOver %d, Switch Control %d\n",
                int(real.screenReaderFlag), int(real.voiceOver), int(real.switchControl));
    if (NpA11y::fullSupportWanted()) {
        std::printf("  [SKIP] a screen reader runs on this machine; the fast checks need none\n");
        mw.close();
        return 0;
    }
    std::printf("-- a screen reader starts (as this platform reports it), then stops\n");
    QAccessible::setActive(true);
    expectFast("Qt's accessibility on, no reader");
    screenReader(true);
    expectStandard("screen reader on");
    screenReader(false);
    QAccessible::setActive(true);
    expectFast("screen reader off");
#endif

    std::printf("-- 5. Preferences > General > Accessibility: Always on, then Automatic\n");
    EXPECT("Always on chosen and OK clicked",
           choosePreference(mw, QStringLiteral("always")));
    EXPECT("saved, and in effect",
           Config::instance().screenReaderSupport == QLatin1String("always") &&
               NpA11y::mode() == NpA11y::Mode::AlwaysOn);
    expectStandard("Always on");
    EXPECT("Automatic chosen and OK clicked",
           choosePreference(mw, QStringLiteral("automatic")));
    EXPECT("saved, and in effect",
           Config::instance().screenReaderSupport == QLatin1String("automatic") &&
               NpA11y::mode() == NpA11y::Mode::Automatic);
    expectFast("Automatic, nothing running");
    QAccessible::setActive(false);
    mw.close();
    return 0;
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
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM"))
        qputenv("QT_QPA_PLATFORM", "offscreen");
    qputenv("NOTEPATRA_NO_UPDATE_CHECK", "1");
    qunsetenv("NOTEPATRA_UI_LANGUAGE");
    setvbuf(stdout, nullptr, _IONBF, 0);
#if defined(Q_OS_LINUX)
    // Never the desktop's session bus. a11y_status brings its own; its
    // children (a11y_launcher, a11y_env) use that one; the others get none.
    const auto isSection = [argc, argv](const char *name) {
        return argc > 1 && qstrcmp(argv[1], name) == 0;
    };
    if (isSection("a11y_launcher")) {
        QCoreApplication app(argc, argv);
        return runA11yLauncher();
    }
    if (!isSection("a11y_status") && !isSection("a11y_env"))
        qputenv("DBUS_SESSION_BUS_ADDRESS", "unix:path=/nonexistent/np-no-bus");
    if (isSection("a11y_status") && !startPrivateBus("/proc/self/exe")) {
        std::printf("  [FAIL] could not start a private dbus-daemon and the stand-in launcher "
                    "(is dbus-daemon installed?)\n");
        return 1;
    }
#endif
    QApplication app(argc, argv);
    Config::instance().aiBaseUrl = QStringLiteral("http://127.0.0.1:9"); // never a real model
    Config::instance().autoComplete = true;

    const QString section = argc > 1 ? QString::fromLocal8Bit(argv[1]) : QString();
    const QMap<QString, std::function<int()>> sections = {
        {QStringLiteral("find_all"), runFindAll},
        {QStringLiteral("project_columns"), runProjectColumns},
        {QStringLiteral("replace_all"), runReplaceAll},
        {QStringLiteral("accessibility"), runAccessibility},
        {QStringLiteral("hindi"), runHindi},
        {QStringLiteral("fonts"), runFonts},
        {QStringLiteral("emoji"), runEmoji},
        {QStringLiteral("typing_end"), runTypingEnd},
        {QStringLiteral("a11y_status"), runA11yStatus},
        {QStringLiteral("a11y_env"), runA11yEnvChild}};
    if (!sections.contains(section)) {
        std::printf("usage: test_perf_v0141 <%s>\n",
                    qPrintable(QStringList(sections.keys()).join('|')));
        return 2;
    }
    std::printf("=== v0.1.141 speed: %s ===\n", qPrintable(section));
    sections.value(section)();
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
