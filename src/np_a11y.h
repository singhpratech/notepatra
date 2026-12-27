#pragma once

#include <QObject>

// Whether the text views give assistive technology (a screen reader, a switch
// device) QScintilla's full accessible, and every insert and delete with it.
//
// That costs in a big document: QScintilla turns each change and each caret
// move into a character offset by counting every character before it, about
// 5 ms a key per MB above the caret. So while nobody needs it, the text views
// get a plain accessible (role, name and state) and a document over
// NpLargeDoc::kQuietChangesBytes stops sending QScintilla its insert and
// delete notifications (Editor::applyChangeMask).
//
// Qt's own "accessibility is active" is no guide to that. On Linux it turns
// on whenever the desktop's AT-SPI bus exists (most X11 GNOME and Cinnamon
// desktops start one with no screen reader running); on Windows and macOS any
// program that walks the window tree (a password manager, a window tiler)
// turns it on. So the answer here comes from what the platform says about
// assistive technology itself:
//   Linux    org.a11y.Status ScreenReaderEnabled or IsEnabled on the session
//            bus, or QT_LINUX_ACCESSIBILITY_ALWAYS_ON in the environment (and
//            Qt's own state only when there is no org.a11y.Status to ask)
//   Windows  SPI_GETSCREENREADER
//   macOS    VoiceOver or Switch Control on
// or from Preferences > General > Accessibility, "Always on".
//
// src/a11y_watch/ reads the platform's answer and follows its changes; this
// file holds the answer, the decision and its change signal, and nothing that
// needs a platform library, so every target that builds the editor has it.
namespace NpA11y {

enum class Platform { Linux, Windows, MacOS };
enum class Mode { Automatic, AlwaysOn };

// What the platform last said. Each platform's watcher fills its own fields;
// the others stay false and the decision ignores them.
struct PlatformAnswer {
    // Linux (any desktop with a D-Bus session bus)
    bool screenReaderEnabled = false;  // org.a11y.Status.ScreenReaderEnabled
    bool isEnabled = false;            // org.a11y.Status.IsEnabled
    bool alwaysOnEnv = false;          // QT_LINUX_ACCESSIBILITY_ALWAYS_ON set
    // No org.a11y.Status to ask: no session bus, no launcher on it, or a
    // sandbox (Flatpak) that hides it. Then, and only then, Qt's own
    // "accessibility active" decides: better slow than silent for someone
    // whose screen reader this build cannot see.
    bool statusUnreachable = false;
    bool qtActive = false;             // QAccessible::isActive(), as Qt reports it
    // Windows
    bool screenReaderFlag = false;     // SystemParametersInfo(SPI_GETSCREENREADER)
    // macOS
    bool voiceOver = false;            // NSWorkspace.voiceOverEnabled
    bool switchControl = false;        // NSWorkspace.switchControlEnabled

    bool operator==(const PlatformAnswer &o) const {
        return screenReaderEnabled == o.screenReaderEnabled && isEnabled == o.isEnabled &&
               alwaysOnEnv == o.alwaysOnEnv && statusUnreachable == o.statusUnreachable &&
               qtActive == o.qtActive && screenReaderFlag == o.screenReaderFlag &&
               voiceOver == o.voiceOver && switchControl == o.switchControl;
    }
    bool operator!=(const PlatformAnswer &o) const { return !(*this == o); }
};

// The decision itself, with nothing cached: true when full support is wanted.
bool decide(Platform platform, const PlatformAnswer &answer, Mode mode);

// The platform this build runs on.
Platform currentPlatform();

// decide() for this platform, the last answer and the mode. Cached: cheap
// enough for every change notice.
bool fullSupportWanted();

PlatformAnswer platformAnswer();
// The watchers call this. Before the first call the answer is "nothing on"
// (on Linux the environment variable is read once at the start).
void setPlatformAnswer(const PlatformAnswer &answer);

Mode mode();
void setMode(Mode mode);
// The Preferences value ("automatic" or "always") as a Mode.
Mode modeFromSetting(const QString &setting);

// Says changed(wanted) after fullSupportWanted() changed, once per change.
class Notifier : public QObject {
    Q_OBJECT
public:
    using QObject::QObject;
signals:
    void changed(bool wanted);
};
Notifier *notifier();

}  // namespace NpA11y
