#include "np_a11y.h"

#include <QString>

namespace NpA11y {

bool decide(Platform platform, const PlatformAnswer &a, Mode mode) {
    if (mode == Mode::AlwaysOn) return true;
    switch (platform) {
    case Platform::Linux:
        // A bare AT-SPI bus with both flags false is a desktop that could
        // run a screen reader, not one that does.
        return a.alwaysOnEnv || a.screenReaderEnabled || a.isEnabled ||
               (a.statusUnreachable && a.qtActive);
    case Platform::Windows:
        return a.screenReaderFlag;
    case Platform::MacOS:
        return a.voiceOver || a.switchControl;
    }
    return false;
}

Platform currentPlatform() {
#if defined(Q_OS_WIN)
    return Platform::Windows;
#elif defined(Q_OS_MACOS)
    return Platform::MacOS;
#else
    return Platform::Linux;
#endif
}

namespace {
struct State {
    PlatformAnswer answer;
    Mode mode = Mode::Automatic;
    bool wanted = false;
    State() {
        answer.alwaysOnEnv = currentPlatform() == Platform::Linux &&
                             qEnvironmentVariableIsSet("QT_LINUX_ACCESSIBILITY_ALWAYS_ON");
        wanted = decide(currentPlatform(), answer, mode);
    }
};

State &state() {
    static State s;
    return s;
}

void recompute() {
    State &s = state();
    const bool wanted = decide(currentPlatform(), s.answer, s.mode);
    if (wanted == s.wanted) return;
    s.wanted = wanted;
    emit notifier()->changed(wanted);
}
}  // namespace

bool fullSupportWanted() { return state().wanted; }

PlatformAnswer platformAnswer() { return state().answer; }

void setPlatformAnswer(const PlatformAnswer &answer) {
    if (state().answer == answer) return;
    state().answer = answer;
    recompute();
}

Mode mode() { return state().mode; }

void setMode(Mode mode) {
    if (state().mode == mode) return;
    state().mode = mode;
    recompute();
}

Mode modeFromSetting(const QString &setting) {
    return setting == QLatin1String("always") ? Mode::AlwaysOn : Mode::Automatic;
}

Notifier *notifier() {
    // Lives as long as the process: editors connect to it from their first
    // construction and the watchers call it until exit.
    static Notifier *n = new Notifier;
    return n;
}

}  // namespace NpA11y
