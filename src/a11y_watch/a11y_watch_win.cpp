// Windows: a screen reader (Narrator, NVDA, JAWS) sets the system-wide
// SPI_SETSCREENREADER flag while it runs. Read at the start, again on each
// WM_SETTINGCHANGE a window of ours gets (the flag's change is broadcast as
// one) and each time the application becomes active, for a reader that set
// the flag without broadcasting.

#include "a11y_watch.h"
#include "np_a11y.h"

#include <QAbstractNativeEventFilter>
#include <QByteArray>
#include <QGuiApplication>
#include <QMetaObject>

#include <windows.h>

namespace {

void readScreenReaderFlag() {
    BOOL on = FALSE;
    if (!SystemParametersInfoW(SPI_GETSCREENREADER, 0, &on, 0)) on = FALSE;
    NpA11y::PlatformAnswer a = NpA11y::platformAnswer();
    a.screenReaderFlag = on != FALSE;
    NpA11y::setPlatformAnswer(a);
}

class SettingChangeFilter : public QAbstractNativeEventFilter {
public:
    bool nativeEventFilter(const QByteArray &eventType, void *message, long *) override {
        if (eventType != "windows_generic_MSG" || !message) return false;
        if (static_cast<const MSG *>(message)->message != WM_SETTINGCHANGE) return false;
        // After the message: switching the views' accessibles from inside a
        // window procedure is not something to do.
        QMetaObject::invokeMethod(
            qApp, []() { readScreenReaderFlag(); }, Qt::QueuedConnection);
        return false;
    }
};

}  // namespace

void NpA11yWatch::start() {
    static bool started = false;
    if (started || !qApp) return;
    started = true;
    readScreenReaderFlag();
    static SettingChangeFilter filter;
    qApp->installNativeEventFilter(&filter);
    QObject::connect(qApp, &QGuiApplication::applicationStateChanged, qApp,
                     [](Qt::ApplicationState s) {
                         if (s == Qt::ApplicationActive) readScreenReaderFlag();
                     });
}
