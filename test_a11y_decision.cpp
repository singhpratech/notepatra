// v0.1.141 — when the text views give assistive technology QScintilla's full
// accessible and every insert and delete (src/np_a11y.h):
//   1. the decision for each platform, from injected answers: Linux
//      (ScreenReaderEnabled, IsEnabled, QT_LINUX_ACCESSIBILITY_ALWAYS_ON; Qt's
//      own state only when there is no status to read),
//      Windows (SPI_GETSCREENREADER), macOS (VoiceOver, Switch Control),
//      each ignoring the other platforms' answers, and "Always on"
//   2. the cached answer and its change signal, once per change
//   3. Qt's own "accessibility active" decides nothing (it turns on for a
//      bare AT-SPI bus, a window tiler, a password manager)
//   4. the environment variable, read at the start (a child process)
//   5. the Preferences value
// The platform readers and the editor's use of it: test_perf_v0141 a11y_status.

#include "np_a11y.h"

#include <QAccessible>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QProcess>
#include <QSignalSpy>

#include <cstdio>

static int g_pass = 0, g_fail = 0;
#define EXPECT(label, cond)                                                                        \
    do {                                                                                           \
        if (cond) {                                                                                \
            ++g_pass;                                                                              \
            std::printf("  [PASS] %s\n", label);                                                   \
        } else {                                                                                   \
            ++g_fail;                                                                              \
            std::printf("  [FAIL] %s\n", label);                                                   \
        }                                                                                          \
    } while (0)

using NpA11y::Mode;
using NpA11y::Platform;
using NpA11y::PlatformAnswer;

static PlatformAnswer linuxAnswer(bool screenReader, bool enabled, bool env = false,
                                  bool qtActive = true, bool unreachable = false) {
    PlatformAnswer a;
    a.screenReaderEnabled = screenReader;
    a.isEnabled = enabled;
    a.alwaysOnEnv = env;
    a.qtActive = qtActive;
    a.statusUnreachable = unreachable;
    return a;
}

static PlatformAnswer everyOtherThan(Platform p) {
    PlatformAnswer a;
    if (p != Platform::Linux)
        a.screenReaderEnabled = a.isEnabled = a.alwaysOnEnv = a.statusUnreachable = a.qtActive =
            true;
    if (p != Platform::Windows) a.screenReaderFlag = true;
    if (p != Platform::MacOS) a.voiceOver = a.switchControl = true;
    return a;
}

// The answer that says "a screen reader runs" on this platform.
static PlatformAnswer readerRunningHere() {
    PlatformAnswer a = NpA11y::platformAnswer();
    switch (NpA11y::currentPlatform()) {
    case Platform::Linux: a.screenReaderEnabled = true; break;
    case Platform::Windows: a.screenReaderFlag = true; break;
    case Platform::MacOS: a.voiceOver = true; break;
    }
    return a;
}

static void decisions() {
    std::printf("-- 1. the decision, from injected answers\n");
    const PlatformAnswer none;
    EXPECT("Linux: an AT-SPI bus with both flags false is not a screen reader, Qt active or not",
           !NpA11y::decide(Platform::Linux, linuxAnswer(false, false), Mode::Automatic) &&
               !NpA11y::decide(Platform::Linux, linuxAnswer(false, false, false, false),
                               Mode::Automatic));
    EXPECT("Linux: ScreenReaderEnabled",
           NpA11y::decide(Platform::Linux, linuxAnswer(true, false), Mode::Automatic));
    EXPECT("Linux: IsEnabled",
           NpA11y::decide(Platform::Linux, linuxAnswer(false, true), Mode::Automatic));
    EXPECT("Linux: QT_LINUX_ACCESSIBILITY_ALWAYS_ON",
           NpA11y::decide(Platform::Linux, linuxAnswer(false, false, true), Mode::Automatic));
    EXPECT("Linux, no status to read (a sandbox, no session bus): Qt's own state decides",
           NpA11y::decide(Platform::Linux, linuxAnswer(false, false, false, true, true),
                          Mode::Automatic) &&
               !NpA11y::decide(Platform::Linux, linuxAnswer(false, false, false, false, true),
                               Mode::Automatic));
    EXPECT("Linux: the other platforms' answers count for nothing",
           !NpA11y::decide(Platform::Linux, everyOtherThan(Platform::Linux), Mode::Automatic));

    PlatformAnswer win;
    win.screenReaderFlag = true;
    EXPECT("Windows: SPI_GETSCREENREADER on",
           NpA11y::decide(Platform::Windows, win, Mode::Automatic));
    EXPECT("Windows: off", !NpA11y::decide(Platform::Windows, none, Mode::Automatic));
    EXPECT("Windows: the other platforms' answers count for nothing",
           !NpA11y::decide(Platform::Windows, everyOtherThan(Platform::Windows), Mode::Automatic));

    PlatformAnswer vo, sc;
    vo.voiceOver = true;
    sc.switchControl = true;
    EXPECT("macOS: VoiceOver", NpA11y::decide(Platform::MacOS, vo, Mode::Automatic));
    EXPECT("macOS: Switch Control", NpA11y::decide(Platform::MacOS, sc, Mode::Automatic));
    EXPECT("macOS: neither", !NpA11y::decide(Platform::MacOS, none, Mode::Automatic));
    EXPECT("macOS: the other platforms' answers count for nothing",
           !NpA11y::decide(Platform::MacOS, everyOtherThan(Platform::MacOS), Mode::Automatic));

    EXPECT("Always on: wanted on every platform with nothing running",
           NpA11y::decide(Platform::Linux, none, Mode::AlwaysOn) &&
               NpA11y::decide(Platform::Windows, none, Mode::AlwaysOn) &&
               NpA11y::decide(Platform::MacOS, none, Mode::AlwaysOn));
}

static void cachedAnswer() {
    std::printf("-- 2. the cached answer and its signal\n");
    QSignalSpy spy(NpA11y::notifier(), &NpA11y::Notifier::changed);
    EXPECT("at the start nothing is wanted", !NpA11y::fullSupportWanted());
    NpA11y::setPlatformAnswer(readerRunningHere());
    EXPECT("a screen reader starts: wanted, said once with true",
           NpA11y::fullSupportWanted() && spy.count() == 1 && spy.at(0).at(0).toBool());
    NpA11y::setPlatformAnswer(readerRunningHere());
    EXPECT("the same answer again says nothing", spy.count() == 1);
    PlatformAnswer more = readerRunningHere();
    more.isEnabled = more.switchControl = true;
    NpA11y::setPlatformAnswer(more);
    EXPECT("another flag on as well: still wanted, nothing said",
           NpA11y::fullSupportWanted() && spy.count() == 1);
    NpA11y::setPlatformAnswer(PlatformAnswer());
    EXPECT("it stops: not wanted, said with false",
           !NpA11y::fullSupportWanted() && spy.count() == 2 && !spy.at(1).at(0).toBool());
    NpA11y::setMode(Mode::AlwaysOn);
    EXPECT("Always on: wanted, said", NpA11y::fullSupportWanted() && spy.count() == 3);
    NpA11y::setPlatformAnswer(readerRunningHere());
    NpA11y::setPlatformAnswer(PlatformAnswer());
    EXPECT("Always on: a reader starting and stopping changes nothing",
           NpA11y::fullSupportWanted() && spy.count() == 3);
    NpA11y::setMode(Mode::Automatic);
    EXPECT("Automatic again: not wanted, said",
           !NpA11y::fullSupportWanted() && spy.count() == 4 && NpA11y::mode() == Mode::Automatic);
}

static void qtActiveDecidesNothing() {
    std::printf("-- 3. Qt's own \"accessibility active\" decides nothing\n");
    QSignalSpy spy(NpA11y::notifier(), &NpA11y::Notifier::changed);
    // What Qt's AT-SPI bridge does when the desktop's bus appears.
    QAccessible::setActive(true);
    QCoreApplication::processEvents();
    std::printf("     QAccessible::isActive() = %d\n", int(QAccessible::isActive()));
    EXPECT("Qt says active, no screen reader: not wanted, nothing said",
           !NpA11y::fullSupportWanted() && spy.isEmpty());
    QAccessible::setActive(false);
    EXPECT("and inactive again: nothing said", !NpA11y::fullSupportWanted() && spy.isEmpty());
}

static void environment() {
    std::printf("-- 4. QT_LINUX_ACCESSIBILITY_ALWAYS_ON, read at the start\n");
    QProcess child;
    QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
    env.insert(QStringLiteral("QT_LINUX_ACCESSIBILITY_ALWAYS_ON"), QStringLiteral("1"));
    child.setProcessEnvironment(env);
    child.start(QCoreApplication::applicationFilePath(), {QStringLiteral("--wanted")});
    const bool ran = child.waitForFinished(60000) && child.exitStatus() == QProcess::NormalExit;
    const QByteArray out = child.readAllStandardOutput().trimmed();
    std::printf("     child says: %s\n", out.constData());
    const bool onLinux = NpA11y::currentPlatform() == Platform::Linux;
    EXPECT(onLinux ? "Linux: set, so wanted from the start"
                   : "not Linux: the variable means nothing",
           ran && out == (onLinux ? QByteArray("wanted 1") : QByteArray("wanted 0")));
    EXPECT("without it, not wanted here", !NpA11y::fullSupportWanted());
}

static void setting() {
    std::printf("-- 5. the Preferences value\n");
    EXPECT("\"always\" is Always on",
           NpA11y::modeFromSetting(QStringLiteral("always")) == Mode::AlwaysOn);
    EXPECT("\"automatic\", empty and anything else are Automatic",
           NpA11y::modeFromSetting(QStringLiteral("automatic")) == Mode::Automatic &&
               NpA11y::modeFromSetting(QString()) == Mode::Automatic &&
               NpA11y::modeFromSetting(QStringLiteral("Always")) == Mode::Automatic);
}

int main(int argc, char *argv[]) {
    setvbuf(stdout, nullptr, _IONBF, 0);
    if (argc > 1 && qstrcmp(argv[1], "--wanted") == 0) {
        QCoreApplication app(argc, argv);
        std::printf("wanted %d\n", int(NpA11y::fullSupportWanted()));
        return 0;
    }
    qunsetenv("QT_LINUX_ACCESSIBILITY_ALWAYS_ON");
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM")) qputenv("QT_QPA_PLATFORM", "offscreen");
    QGuiApplication app(argc, argv);
    std::printf("=== screen-reader support decision ===\n");
    decisions();
    cachedAnswer();
    qtActiveDecidesNothing();
    environment();
    setting();
    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    return g_fail == 0 ? 0 : 1;
}
