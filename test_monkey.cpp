// SPDX-License-Identifier: GPL-3.0-or-later
// Seeded random input into a real MainWindow: no crash, no wedge, still answering.
// Env: NOTEPATRA_MONKEY_SEED, NOTEPATRA_MONKEY_SECS (30), NOTEPATRA_MONKEY_WEDGE (60), NOTEPATRA_MONKEY_VERBOSE.

#include "config.h"
#include "editor.h"
#include "fileexplorer.h"
#include "fonts.h"
#include "gittool.h"
#include "mainwindow.h"
#include "tabmanager.h"
#include "ui_language.h"

#include <QAbstractButton>
#include <QAction>
#include <QApplication>
#include <QDesktopServices>
#include <QDialog>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileDialog>
#include <QHash>
#include <QKeyEvent>
#include <QMenu>
#include <QMenuBar>
#include <QPointer>
#include <QProcess>
#include <QRegularExpression>
#include <QSet>
#include <QTemporaryDir>
#include <QTest>
#include <QTimer>
#include <QUrl>

#include <atomic>
#include <chrono>
#include <csignal>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iterator>
#include <random>
#include <thread>
#include <unistd.h>

#if defined(__SANITIZE_ADDRESS__)
#define NP_UNDER_ASAN 1
#elif defined(__has_feature)
#if __has_feature(address_sanitizer)
#define NP_UNDER_ASAN 1
#endif
#endif

namespace {

using Clock = std::chrono::steady_clock;

std::atomic<long long> g_beatMs{0};
std::atomic<bool> g_done{false};
const Clock::time_point g_t0 = Clock::now();
// Last event and the seed, preformatted for the crash handler and watchdog.
char g_last[512] = "start";
char g_seedLine[96] = "";
bool g_verbose = false;

long long nowMs() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(Clock::now() - g_t0).count();
}

void note(const char *fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    std::vsnprintf(g_last, sizeof g_last, fmt, ap);
    va_end(ap);
    if (g_verbose) std::printf("  [%lld] %s\n", nowMs(), g_last);
}

void writeAll(const char *s) {
    size_t n = std::strlen(s);
    while (n > 0) {
        const ssize_t w = ::write(2, s, n);
        if (w <= 0) return;
        s += w;
        n -= size_t(w);
    }
}

extern "C" void onCrash(int sig) {
    writeAll("\nMONKEY CRASH ");
    writeAll(g_seedLine);
    writeAll(" last event: ");
    writeAll(g_last);
    writeAll("\n");
    std::signal(sig, SIG_DFL);
    std::raise(sig);
}

class UrlCatcher : public QObject {
    Q_OBJECT
public:
    int count = 0;
public slots:
    void open(const QUrl &u) {
        ++count;
        note("caught URL %s", qPrintable(u.toString().left(120)));
    }
};

QString plain(QString t) {
    t.remove(QLatin1Char('&'));
    return t.trimmed();
}

// English text (with its menu path) of what must not run unattended.
bool unsafe(const QString &path) {
    static const QRegularExpression re(
        QStringLiteral("open|save|import|export|load|print|quit|exit|restart|update|website|"
                       "documentation|manual|report|donate|sponsor|github|browser|terminal|"
                       "explorer|folder|launch|execute|new window|mcp|ollama|model|plugin|"
                       "download|install|upload|send|share|e-?mail|url|http|remote|ssh|sftp|"
                       "connect|database|\\bquery\\b|\\brun\\b|\\bai\\b|\\bask\\b|chat|assistant|"
                       "agent|compose|clone|push|pull|fetch|sync|feedback|crash|log out|sign"),
        QRegularExpression::CaseInsensitiveOption);
    return re.match(path).hasMatch();
}

// A tip that says the action reaches out (the text may not: Manage Fonts).
bool reachesOut(const QString &tip) {
    static const QRegularExpression re(
        QStringLiteral("download|upload|internet|online|https?:|website|web page|network|"
                       "server|cloud|remote|update|sync"),
        QRegularExpression::CaseInsensitiveOption);
    return re.match(tip).hasMatch();
}

void collectActions(QMenu *menu, const QString &path, QList<QPointer<QAction>> *out,
                    QStringList *skipped) {
    for (QAction *a : menu->actions()) {
        if (a->isSeparator()) continue;
        const QString p = path + QStringLiteral(" > ") + plain(a->text());
        if (QMenu *sub = a->menu()) {
            collectActions(sub, p, out, skipped);
            continue;
        }
        if (unsafe(p) || reachesOut(a->statusTip()) || reachesOut(a->toolTip()) ||
            a->objectName() == QLatin1String("actGitTool"))
            *skipped << p;
        else
            out->append(a);
    }
}

void putFile(const QString &path, const QByteArray &data) {
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile f(path);
    if (f.open(QIODevice::WriteOnly)) f.write(data);
}

int git(const QString &dir, const QStringList &args) {
    QProcess p;
    p.setWorkingDirectory(dir);
    p.start(QStringLiteral("git"), args);
    if (!p.waitForFinished(30000)) return -1;
    return p.exitCode();
}

// By hand: the press may delete the widget (Escape on a dialog) before the release.
void keyClick(QWidget *w, int key, Qt::KeyboardModifiers mods) {
    QPointer<QWidget> g(w);
    QTest::keyPress(w, Qt::Key(key), mods);
    if (g) QTest::keyRelease(g, Qt::Key(key), mods);
}

// Several characters in one key event, as remote-input tools send them.
void sendText(QWidget *w, const QString &t) {
    QPointer<QWidget> g(w);
    QKeyEvent press(QEvent::KeyPress, Qt::Key_unknown, Qt::NoModifier, t);
    QApplication::sendEvent(w, &press);
    if (!g) return;
    QKeyEvent release(QEvent::KeyRelease, Qt::Key_unknown, Qt::NoModifier, t);
    QApplication::sendEvent(g, &release);
}

void mouseClick(QWidget *w, Qt::MouseButton b, Qt::KeyboardModifiers mods, QPoint at, bool dbl) {
    QPointer<QWidget> g(w);
    QTest::mousePress(w, b, mods, at);
    if (g) QTest::mouseRelease(g, b, mods, at);
    if (dbl && g) QTest::mouseDClick(g, b, mods, at);
}

struct Shortcut {
    int key;
    Qt::KeyboardModifiers mods;
};

const Shortcut kShortcuts[] = {
    {Qt::Key_Z, Qt::ControlModifier}, {Qt::Key_Y, Qt::ControlModifier},
    {Qt::Key_Z, Qt::ControlModifier | Qt::ShiftModifier}, {Qt::Key_A, Qt::ControlModifier},
    {Qt::Key_C, Qt::ControlModifier}, {Qt::Key_X, Qt::ControlModifier},
    {Qt::Key_V, Qt::ControlModifier}, {Qt::Key_D, Qt::ControlModifier},
    {Qt::Key_L, Qt::ControlModifier}, {Qt::Key_F, Qt::ControlModifier},
    {Qt::Key_H, Qt::ControlModifier}, {Qt::Key_G, Qt::ControlModifier},
    {Qt::Key_F3, Qt::NoModifier}, {Qt::Key_F3, Qt::ShiftModifier},
    {Qt::Key_Tab, Qt::ControlModifier}, {Qt::Key_Tab, Qt::ControlModifier | Qt::ShiftModifier},
    {Qt::Key_N, Qt::ControlModifier}, {Qt::Key_W, Qt::ControlModifier},
    {Qt::Key_Up, Qt::ControlModifier | Qt::ShiftModifier},
    {Qt::Key_Down, Qt::ControlModifier | Qt::ShiftModifier}, {Qt::Key_Up, Qt::AltModifier},
    {Qt::Key_Down, Qt::AltModifier}, {Qt::Key_Home, Qt::ControlModifier},
    {Qt::Key_End, Qt::ControlModifier}, {Qt::Key_Home, Qt::NoModifier},
    {Qt::Key_End, Qt::NoModifier}, {Qt::Key_PageUp, Qt::NoModifier},
    {Qt::Key_PageDown, Qt::NoModifier}, {Qt::Key_Left, Qt::ShiftModifier},
    {Qt::Key_Right, Qt::ShiftModifier}, {Qt::Key_Up, Qt::NoModifier},
    {Qt::Key_Down, Qt::NoModifier}, {Qt::Key_Left, Qt::NoModifier},
    {Qt::Key_Right, Qt::NoModifier}, {Qt::Key_Backspace, Qt::NoModifier},
    {Qt::Key_Delete, Qt::NoModifier}, {Qt::Key_Return, Qt::NoModifier},
    {Qt::Key_Tab, Qt::NoModifier}, {Qt::Key_Tab, Qt::ShiftModifier},
    {Qt::Key_Escape, Qt::NoModifier}, {Qt::Key_Space, Qt::ControlModifier},
    {Qt::Key_Slash, Qt::ControlModifier}, {Qt::Key_B, Qt::ControlModifier},
    {Qt::Key_U, Qt::ControlModifier}, {Qt::Key_U, Qt::ControlModifier | Qt::ShiftModifier},
    {Qt::Key_J, Qt::ControlModifier}, {Qt::Key_Plus, Qt::ControlModifier},
    {Qt::Key_Minus, Qt::ControlModifier}, {Qt::Key_0, Qt::ControlModifier},
    {Qt::Key_F11, Qt::NoModifier}, {Qt::Key_Down, Qt::AltModifier | Qt::ShiftModifier},
    {Qt::Key_Right, Qt::AltModifier | Qt::ShiftModifier},
    {Qt::Key_Insert, Qt::NoModifier},
};

const char *const kText[] = {
    "a", "Z", "q", "0", "7", " ", " ", "_", "-", "+", "=", "(", ")", "{", "}", "[", "]",
    "<", ">", "\"", "'", "`", "/", "\\", "*", ";", ":", ",", ".", "#", "$", "%", "@", "!",
    "?", "~", "|", "&", "é", "ü", "ß", "क", "्", "ष", "न", "ं", "中", "文", "日", "한",
    "я", "ж", "😀", "👍🏽", "\u200d", "\u00a0", "\t",
};

class Monkey : public QObject {
public:
    Monkey(MainWindow *mw, quint64 seed, const QStringList &files, const QString &repo)
        : m_mw(mw), m_rng(seed), m_files(files), m_repo(repo) {
        m_tabs = mw->findChild<TabManager *>();
        m_git = mw->findChild<QAction *>(QStringLiteral("actGitTool"));
        for (QAction *a : mw->menuBar()->actions())
            if (QMenu *m = a->menu())
                collectActions(m, plain(a->text()), &m_actions, &m_skipped);
        for (const char *t : {"themeLight", "themeDark", "themeMonokai", "themeSystem"})
            if (QAction *a = mw->findChild<QAction *>(QString::fromLatin1(t))) m_themes << a;
        m_langs << UiLanguage::englishCode();
        for (const UiLanguage::Language &l : UiLanguage::availableLanguages()) m_langs << l.code;
    }

    int actions() const { return m_actions.size(); }
    const QStringList &skipped() const { return m_skipped; }
    int themes() const { return m_themes.size(); }
    int languages() const { return m_langs.size(); }

    // The pump never blocks; steps and modal touches are queued calls, so nested dialogs get closed.
    void start(int secs, int wedgeSecs) {
        m_end = nowMs() + secs * 1000LL;
        m_wedgeMs = wedgeSecs * 1000LL;
        m_nextTheme = nowMs() + 3000;
        m_nextLang = nowMs() + 5000;
        connect(&m_pump, &QTimer::timeout, this, [this]() { pump(); });
        m_pump.start(2);
    }
    bool finished() const { return nowMs() >= m_end; }
    // Every step has returned and the time is up.
    bool done() const { return finished() && m_stepSince < 0; }
    void stop() { m_pump.stop(); }

    QHash<QString, int> counts;
    int events = 0;

    // Close every modal and popup, from the inside out.
    static void closeModals() {
        for (int i = 0; i < 50; ++i) {
            QWidget *p = QApplication::activePopupWidget();
            QWidget *m = QApplication::activeModalWidget();
            if (!p && !m) return;
            if (p) p->close();
            if (m) {
                if (auto *d = qobject_cast<QDialog *>(m)) d->reject();
                else m->close();
            }
            QApplication::processEvents();
        }
    }

private:
    int pick(int n) { return n <= 0 ? 0 : int(m_rng() % quint64(n)); }
    bool chance(int pct) { return pick(100) < pct; }

    QWidget *target() {
        QWidget *w = QApplication::focusWidget();
        if (w && w->isVisible() && w->window()->isVisible() &&
            !qobject_cast<QFileDialog *>(w->window()))
            return w;
        if (Editor *e = m_mw->currentEditor()) return e;
        return m_mw;
    }

    void typeInto(QWidget *w) {
        const QString t = QString::fromUtf8(kText[pick(int(std::size(kText)))]);
        note("type %s into %s", qPrintable(t), w->metaObject()->className());
        if (t == QLatin1String("\t")) keyClick(w, Qt::Key_Tab, Qt::NoModifier);
        else sendText(w, t);
        ++counts[QStringLiteral("type")];
    }

    void shortcut(QWidget *w) {
        const Shortcut &s = kShortcuts[pick(int(std::size(kShortcuts)))];
        note("key %s into %s", qPrintable(QKeySequence(int(s.mods) | s.key).toString()),
             w->metaObject()->className());
        keyClick(w, s.key, s.mods);
        ++counts[QStringLiteral("shortcut")];
    }

    void triggerAction() {
        if (m_actions.isEmpty()) return;
        QPointer<QAction> a = m_actions[pick(m_actions.size())];
        if (!a || !a->isEnabled()) return;
        note("action %s (%s)", qPrintable(plain(a->text())), qPrintable(a->objectName()));
        if (a->isCheckable() && chance(50)) a->toggle();
        else a->trigger();
        ++counts[QStringLiteral("action")];
    }

    void clickEditor() {
        Editor *e = m_mw->currentEditor();
        if (!e || !e->isVisible()) return;
        QWidget *vp = e->viewport();
        const QPoint at(pick(qMax(1, vp->width())), pick(qMax(1, vp->height())));
        const Qt::MouseButton b = chance(85) ? Qt::LeftButton : Qt::RightButton;
        const Qt::KeyboardModifiers mods = chance(20) ? Qt::ShiftModifier
                                         : chance(10) ? Qt::AltModifier : Qt::NoModifier;
        note("click %d,%d button %d", at.x(), at.y(), int(b));
        mouseClick(vp, b, mods, at, chance(15));
        ++counts[QStringLiteral("click")];
    }

    void tahniClick() {
        auto *g = m_tabs ? qobject_cast<GitToolWidget *>(m_tabs->currentWidget()) : nullptr;
        if (!g) return;
        QList<QAbstractButton *> buttons;
        for (QAbstractButton *b : g->findChildren<QAbstractButton *>())
            if (b->isVisible() && b->isEnabled() && !unsafe(plain(b->text())) &&
                !unsafe(b->toolTip()) && !reachesOut(b->toolTip()) && !unsafe(b->objectName()))
                buttons << b;
        if (buttons.isEmpty()) return;
        QAbstractButton *b = buttons[pick(buttons.size())];
        note("tahni button %s (%s)", qPrintable(plain(b->text())), qPrintable(b->objectName()));
        b->click();
        ++counts[QStringLiteral("tahni-click")];
    }

    void step() {
        if (finished()) return;
        ++events;
        g_beatMs = nowMs();
        if (nowMs() >= m_nextTheme && !m_themes.isEmpty()) {
            m_nextTheme = nowMs() + 2000 + pick(4000);
            QPointer<QAction> t = m_themes[pick(m_themes.size())];
            if (!t) return;
            note("theme %s", qPrintable(t->objectName()));
            t->trigger();
            ++counts[QStringLiteral("theme")];
            return;
        }
        if (nowMs() >= m_nextLang && !m_langs.isEmpty()) {
            m_nextLang = nowMs() + 4000 + pick(6000);
            const QString code = m_langs[pick(m_langs.size())];
            note("language %s", qPrintable(code));
            m_mw->applyUiLanguage(code);
            ++counts[QStringLiteral("language")];
            return;
        }
        const int r = pick(1000);
        if (r < 420) typeInto(target());
        else if (r < 620) shortcut(target());
        else if (r < 740) triggerAction();
        else if (r < 820) clickEditor();
        else if (r < 860) tahniClick();
        else if (r < 900) {
            if (m_tabs && m_tabs->count() > 0) {
                const int i = pick(m_tabs->count());
                note("switch to tab %d of %d", i, m_tabs->count());
                m_tabs->setCurrentIndex(i);
                ++counts[QStringLiteral("switch-tab")];
            }
        } else if (r < 925) {
            if (m_tabs && m_tabs->count() > 0) {
                const int i = pick(m_tabs->count());
                note("close tab %d of %d", i, m_tabs->count());
                m_tabs->tabContextClose(i);
                ++counts[QStringLiteral("close-tab")];
            }
        } else if (r < 955) {
            if (!m_files.isEmpty()) {
                const QString f = m_files[pick(m_files.size())];
                note("open %s", qPrintable(QFileInfo(f).fileName()));
                m_mw->openFile(f);
                ++counts[QStringLiteral("open-file")];
            }
        } else if (r < 975) {
            note("new tab");
            if (m_tabs) m_tabs->tabContextNew();
            ++counts[QStringLiteral("new-tab")];
        } else if (r < 985) {
            if (m_git) {
                if (auto *fx = m_mw->findChild<FileExplorer *>()) fx->setRoot(m_repo);
                note("open Tahni");
                m_git->trigger();
                ++counts[QStringLiteral("tahni")];
            }
        } else {
            // A burst of typing, as a paste or a fast typist would.
            QWidget *w = target();
            QString burst;
            for (int i = 0, n = 5 + pick(60); i < n; ++i)
                burst += QString::fromUtf8(kText[pick(int(std::size(kText)))]);
            note("burst of %d chars into %s", int(burst.size()), w->metaObject()->className());
            sendText(w, burst);
            ++counts[QStringLiteral("burst")];
        }
    }

    void pump() {
        g_beatMs = nowMs();
        if (QWidget *p = QApplication::activePopupWidget()) {
            note("close popup %s", p->metaObject()->className());
            p->close();
            ++counts[QStringLiteral("popup")];
            return;
        }
        if (QWidget *m = QApplication::activeModalWidget()) {
            if (m_touching.contains(m)) return;
            m_touching.insert(m);
            QPointer<QWidget> guard(m);
            QTimer::singleShot(0, this, [this, guard, m]() {
                if (guard) touchModal(guard);
                m_touching.remove(m);
            });
            return;
        }
        if (m_stepSince >= 0) {
            // Not in a dialog and not returning: an endless nested loop.
            if (nowMs() - m_stepSince > m_wedgeMs) {
                std::fprintf(stderr, "\nMONKEY WEDGED: a step has not returned for %lld ms. %s last event: %s\n",
                             nowMs() - m_stepSince, g_seedLine, g_last);
                std::_Exit(3);
            }
            return;
        }
        if (finished()) return;
        m_stepSince = nowMs();
        QTimer::singleShot(0, this, [this]() {
            step();
            m_stepSince = -1;
        });
    }

    void touchModal(QWidget *m) {
        if (m != m_modalSeen) {
            m_modalSeen = m;
            m_modalTicks = 0;
            ++counts[QStringLiteral("modal")];
        }
        ++m_modalTicks;
        const bool fileDialog = qobject_cast<QFileDialog *>(m) != nullptr;
        if (!fileDialog && !finished() && m_modalTicks < 12 && chance(60)) {
            QWidget *w = QApplication::focusWidget();
            if (!w || w->window() != m) w = m;
            if (chance(70)) {
                const QString t = QString::fromUtf8(kText[pick(int(std::size(kText)))]);
                note("type %s into modal %s", qPrintable(t), m->metaObject()->className());
                sendText(w, t);
            } else {
                const int keys[] = {Qt::Key_Tab, Qt::Key_Down, Qt::Key_Up, Qt::Key_Space,
                                    Qt::Key_Backspace, Qt::Key_Return};
                const int k = keys[pick(int(std::size(keys)))];
                note("key %d into modal %s", k, m->metaObject()->className());
                keyClick(w, k, Qt::NoModifier);
            }
            return;
        }
        note("close modal %s", m->metaObject()->className());
        if (auto *d = qobject_cast<QDialog *>(m)) d->reject();
        else m->close();
    }

    MainWindow *m_mw;
    std::mt19937_64 m_rng;
    QStringList m_files;
    QString m_repo;
    TabManager *m_tabs = nullptr;
    QPointer<QAction> m_git;
    QList<QPointer<QAction>> m_actions;
    QStringList m_skipped;
    QList<QPointer<QAction>> m_themes;
    QStringList m_langs;
    QTimer m_pump;
    long long m_end = 0, m_wedgeMs = 60000, m_nextTheme = 0, m_nextLang = 0;
    long long m_stepSince = -1;
    QSet<QWidget *> m_touching;
    QPointer<QWidget> m_modalSeen;
    int m_modalTicks = 0;
};

quint64 envSeed() {
    bool ok = false;
    const quint64 s = qEnvironmentVariable("NOTEPATRA_MONKEY_SEED").toULongLong(&ok);
    return ok ? s : 20261226ULL;
}

int envInt(const char *name, int dflt) {
    bool ok = false;
    const int v = qEnvironmentVariableIntValue(name, &ok);
    return ok && v > 0 ? v : dflt;
}

}  // namespace

int main(int argc, char *argv[]) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    const quint64 seed = envSeed();
    const int secs = envInt("NOTEPATRA_MONKEY_SECS", 30);
    const int wedgeSecs = envInt("NOTEPATRA_MONKEY_WEDGE", 60);
    g_verbose = qEnvironmentVariableIntValue("NOTEPATRA_MONKEY_VERBOSE") > 0;
    std::snprintf(g_seedLine, sizeof g_seedLine, "NOTEPATRA_MONKEY_SEED=%llu",
                  static_cast<unsigned long long>(seed));
    std::printf("=== test_monkey: %s NOTEPATRA_MONKEY_SECS=%d ===\n", g_seedLine, secs);
#ifndef NP_UNDER_ASAN
    for (int sig : {SIGSEGV, SIGABRT, SIGBUS, SIGFPE, SIGILL}) std::signal(sig, onCrash);
#endif

    QTemporaryDir tmp;
    if (!tmp.isValid()) return 2;
    const QString base = tmp.path();
    const QString home = base + QStringLiteral("/home");
    QDir().mkpath(home + QStringLiteral("/.config"));
    qputenv("HOME", home.toUtf8());
    qputenv("XDG_CONFIG_HOME", (home + QStringLiteral("/.config")).toUtf8());
    qputenv("XDG_DATA_HOME", (home + QStringLiteral("/.local/share")).toUtf8());
    qputenv("XDG_CACHE_HOME", (home + QStringLiteral("/.cache")).toUtf8());
    qputenv("NOTEPATRA_NO_UPDATE_CHECK", "1");
    qputenv("QT_QPA_PLATFORM", "offscreen");
    qunsetenv("NOTEPATRA_UI_LANGUAGE");
    const QString gitCfg = base + QStringLiteral("/gitconfig");
    putFile(gitCfg, "[user]\n\tname = Monkey\n\temail = monkey@example.invalid\n"
                    "[init]\n\tdefaultBranch = main\n");
    qputenv("GIT_CONFIG_GLOBAL", gitCfg.toUtf8());
    qputenv("GIT_CONFIG_NOSYSTEM", "1");
    qputenv("GIT_TERMINAL_PROMPT", "0");  // translated buttons slip past the skip list
    qputenv("GIT_SSH_COMMAND", "ssh -o BatchMode=yes -o ConnectTimeout=5");
    for (const char *v : {"GIT_DIR", "GIT_WORK_TREE", "GIT_INDEX_FILE", "GIT_ASKPASS", "SSH_ASKPASS"})
        qunsetenv(v);
    QDir::setCurrent(base);

    // Watchdog thread: the event loop must keep turning, and the run must end.
    const long long limitMs = (secs + 240) * 1000LL;
    std::thread([limitMs, wedgeSecs]() {
        while (!g_done) {
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            const long long now = nowMs();
            const long long stall = now - g_beatMs.load();
            if (g_beatMs > 0 && stall > wedgeSecs * 1000LL) {
                std::fprintf(stderr, "\nMONKEY WEDGED: event loop stalled %lld ms. %s last event: %s\n",
                             stall, g_seedLine, g_last);
                std::_Exit(3);
            }
            if (now > limitMs) {
                std::fprintf(stderr, "\nMONKEY WATCHDOG: run passed %lld ms. %s last event: %s\n",
                             limitMs, g_seedLine, g_last);
                std::_Exit(3);
            }
        }
    }).detach();

    QApplication app(argc, argv);
    app.setFont(notepatraUiFont());
    UiLanguage::install(app, UiLanguage::englishCode());
    UrlCatcher urls;
    for (const char *scheme : {"http", "https", "file", "mailto", "ftp", "notepatra"})
        QDesktopServices::setUrlHandler(QString::fromLatin1(scheme), &urls, "open");

    // Files of many kinds, and a repository for Tahni.
    const QString work = base + QStringLiteral("/work");
    QStringList files;
    auto add = [&](const QString &name, const QByteArray &data) {
        putFile(work + QLatin1Char('/') + name, data);
        files << work + QLatin1Char('/') + name;
    };
    add(QStringLiteral("main.cpp"), "#include <cstdio>\nint main() {\n    // hi\n    return 0;\n}\n");
    add(QStringLiteral("script.py"), "def f(x):\n    return [x, {'a': (1, 2)}]\n");
    add(QStringLiteral("data.json"), "{\"a\": [1, 2, {\"b\": null}], \"c\": \"é\"}\n");
    add(QStringLiteral("query.sql"), "SELECT a, b FROM t WHERE x = 1 ORDER BY a;\n");
    add(QStringLiteral("page.html"), "<!DOCTYPE html><html><body><p>x</p></body></html>\n");
    add(QStringLiteral("notes.md"), "# Title\n\n- item\n- **bold**\n\n```cpp\nint x;\n```\n");
    add(QStringLiteral("table.csv"), "id,name,value\n1,a,2.5\n2,b,\n3,\"c,d\",7\n");
    add(QStringLiteral("hindi.txt"), "नमस्ते दुनिया\n中文 日本語 한국어\nemoji 😀👍🏽\n");
    {
        QByteArray u16("\xFF\xFE", 2);
        const QString s = QStringLiteral("utf-16 text\r\nline two\r\n");
        u16.append(reinterpret_cast<const char *>(s.utf16()), s.size() * 2);
        add(QStringLiteral("utf16.txt"), u16);
    }
    {
        QByteArray big;
        for (int i = 0; i < 20000; ++i) big += "line " + QByteArray::number(i) + " of a longer file\n";
        add(QStringLiteral("big.log"), big);
    }
    add(QStringLiteral("blob.bin"), QByteArray("\x00\x01\x02\xff\xfe binary\x00\x00\x00", 16));
    const QString repo = base + QStringLiteral("/repo");
    QDir().mkpath(repo);
    bool gitOk = git(repo, {QStringLiteral("init"), QStringLiteral("-q")}) == 0;
    if (gitOk) {
        putFile(repo + QStringLiteral("/a.txt"), "one\ntwo\n");
        putFile(repo + QStringLiteral("/b.cpp"), "int b() { return 1; }\n");
        git(repo, {QStringLiteral("add"), QStringLiteral(".")});
        git(repo, {QStringLiteral("commit"), QStringLiteral("-qm"), QStringLiteral("first")});
        putFile(repo + QStringLiteral("/a.txt"), "one\nthree\n");
        putFile(repo + QStringLiteral("/new.txt"), "untracked\n");
        files << repo + QStringLiteral("/a.txt");
    }
    std::printf("  git repository for Tahni: %s\n", gitOk ? "yes" : "no (git missing)");

    int rc = 0;
    {
        MainWindow mw;
        mw.resize(1300, 850);
        mw.show();
        mw.runStartupNow();
        for (int i = 0; i < 20; ++i) QApplication::processEvents();
        for (const QString &f : files.mid(0, 4)) mw.openFile(f);

        Monkey monkey(&mw, seed, files, repo);
        std::printf("  %d menu actions driven, %d skipped, %d themes, %d languages\n",
                    monkey.actions(), int(monkey.skipped().size()), monkey.themes(),
                    monkey.languages());
        if (g_verbose)
            for (const QString &s : monkey.skipped()) std::printf("  skip: %s\n", qPrintable(s));

        QTimer beat;
        QObject::connect(&beat, &QTimer::timeout, []() { g_beatMs = nowMs(); });
        beat.start(100);
        g_beatMs = nowMs();
        monkey.start(secs, wedgeSecs);
        QElapsedTimer ran;
        ran.start();
        while (!monkey.done()) {
            QApplication::processEvents(QEventLoop::AllEvents, 50);
        }
        monkey.stop();
        note("stopping");
        Monkey::closeModals();

        // Still answering: a timer fires, and typed text lands in a new tab.
        bool fired = false;
        QTimer::singleShot(0, [&fired]() { fired = true; });
        QElapsedTimer wait;
        wait.start();
        while (!fired && wait.elapsed() < 10000) QApplication::processEvents(QEventLoop::AllEvents, 50);
        if (auto *tabs = mw.findChild<TabManager *>()) tabs->tabContextNew();
        QApplication::processEvents();
        Monkey::closeModals();
        Editor *e = mw.currentEditor();
        bool typed = false;
        if (e) {
            e->setFocus();
            sendText(e, QStringLiteral("monkey ok"));
            typed = e->text().contains(QStringLiteral("monkey ok"));
        }
        std::printf("  %d events in %.1f s:", monkey.events, ran.elapsed() / 1000.0);
        QStringList kinds = monkey.counts.keys();
        kinds.sort();
        for (const QString &k : kinds) std::printf(" %s=%d", qPrintable(k), monkey.counts[k]);
        std::printf(" urls-caught=%d\n", urls.count);
        if (!fired) {
            std::printf("  FAIL the event loop did not run a 0 ms timer within 10 s\n");
            rc = 1;
        }
        if (!typed) {
            std::printf("  FAIL typing into a new tab after the run did not land (editor %s)\n",
                        e ? "present" : "missing");
            rc = 1;
        }
        if (monkey.events < 100) {
            std::printf("  FAIL only %d events were driven\n", monkey.events);
            rc = 1;
        }
        note("closing the window");
        Monkey::closeModals();
        // No save prompts on the way out; any other prompt is dismissed.
        if (auto *tabs = mw.findChild<TabManager *>())
            for (int i = 0; i < tabs->count(); ++i)
                if (Editor *ed = tabs->editorAt(i)) ed->setModified(false);
        QTimer closer;
        QObject::connect(&closer, &QTimer::timeout, []() {
            if (QWidget *p = QApplication::activePopupWidget()) p->close();
            if (auto *d = qobject_cast<QDialog *>(QApplication::activeModalWidget())) d->reject();
        });
        closer.start(50);
        mw.close();
        for (int i = 0; i < 20; ++i) QApplication::processEvents();
        closer.stop();
    }
    g_done = true;
    for (const char *scheme : {"http", "https", "file", "mailto", "ftp", "notepatra"})
        QDesktopServices::unsetUrlHandler(QString::fromLatin1(scheme));
    std::printf("%s %s\n", rc == 0 ? "PASS" : "FAIL", g_seedLine);
    return rc;
}

#include "test_monkey.moc"
