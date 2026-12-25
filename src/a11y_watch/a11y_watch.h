#pragma once

// Reads what the platform says about assistive technology and keeps
// NpA11y::setPlatformAnswer() (src/np_a11y.h) up to date as it changes.
// One file per platform, built into the app (and the tests that check it)
// only, so the editor's other test targets need no platform library:
//   a11y_watch_linux.cpp  org.a11y.Status on the D-Bus session bus (QtDBus)
//   a11y_watch_win.cpp    SPI_GETSCREENREADER, WM_SETTINGCHANGE, activation
//   a11y_watch_mac.mm     NSWorkspace VoiceOver / Switch Control, activation
namespace NpA11yWatch {

// Starts watching, once per process; later calls do nothing. Never blocks on
// the platform: on Linux the first answer arrives with the event loop.
// Needs the QGuiApplication.
void start();

}  // namespace NpA11yWatch
