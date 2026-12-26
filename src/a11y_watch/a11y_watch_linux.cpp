// Linux (and other desktops on D-Bus): the AT-SPI bus launcher publishes
// org.a11y.Status on the session bus, service org.a11y.Bus, object
// /org/a11y/bus. ScreenReaderEnabled is set while a screen reader runs (Orca
// sets it when it starts); IsEnabled is the desktop's "assistive technologies"
// switch. Both are read with one asynchronous GetAll and followed through
// PropertiesChanged; the launcher coming back means read again.
//
// With no status to read (no session bus, no launcher on it, a sandbox that
// hides it, a call that fails) the answer is "unreachable", and Qt's own
// accessibility state, followed here too, stands in for it.
//
// Nothing here starts the launcher (no auto-start on the calls), and nothing
// waits for it: until the first reply the answer is "off".

#include "a11y_watch.h"
#include "np_a11y.h"

#include <QAccessible>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusPendingCallWatcher>
#include <QDBusPendingReply>
#include <QDBusServiceWatcher>
#include <QGuiApplication>
#include <QMetaObject>
#include <QStringList>
#include <QVariantMap>

namespace {

const char kService[] = "org.a11y.Bus";
const char kPath[] = "/org/a11y/bus";
const char kStatus[] = "org.a11y.Status";
const char kProperties[] = "org.freedesktop.DBus.Properties";

void publish(bool unreachable, bool screenReader, bool enabled) {
    NpA11y::PlatformAnswer a = NpA11y::platformAnswer();
    a.statusUnreachable = unreachable;
    a.screenReaderEnabled = screenReader;
    a.isEnabled = enabled;
    NpA11y::setPlatformAnswer(a);
}

// Qt turns its accessibility on and off from inside its AT-SPI bridge; the
// editors switch after that call returns.
struct QtActiveWatch : QAccessible::ActivationObserver {
    void accessibilityActiveChanged(bool active) override {
        QMetaObject::invokeMethod(
            qApp,
            [active]() {
                NpA11y::PlatformAnswer a = NpA11y::platformAnswer();
                a.qtActive = active;
                NpA11y::setPlatformAnswer(a);
            },
            Qt::QueuedConnection);
    }
};

class StatusWatch : public QObject {
    Q_OBJECT
public:
    explicit StatusWatch(const QDBusConnection &bus) : QObject(qApp), m_bus(bus) {
        m_bus.connect(QLatin1String(kService), QLatin1String(kPath), QLatin1String(kProperties),
                      QStringLiteral("PropertiesChanged"), this,
                      SLOT(propertiesChanged(QString, QVariantMap, QStringList)));
        auto *owner = new QDBusServiceWatcher(QLatin1String(kService), m_bus,
                                              QDBusServiceWatcher::WatchForOwnerChange, this);
        connect(owner, &QDBusServiceWatcher::serviceOwnerChanged, this,
                [this](const QString &, const QString &, const QString &newOwner) {
                    if (newOwner.isEmpty())
                        publish(true, false, false);  // the launcher went away
                    else
                        read();
                });
        read();
    }

private slots:
    void propertiesChanged(const QString &interface, const QVariantMap &changed,
                           const QStringList &invalidated) {
        if (interface != QLatin1String(kStatus)) return;
        const NpA11y::PlatformAnswer now = NpA11y::platformAnswer();
        bool screenReader = now.screenReaderEnabled, enabled = now.isEnabled;
        auto it = changed.constFind(QStringLiteral("ScreenReaderEnabled"));
        if (it != changed.constEnd()) screenReader = it->toBool();
        it = changed.constFind(QStringLiteral("IsEnabled"));
        if (it != changed.constEnd()) enabled = it->toBool();
        publish(false, screenReader, enabled);
        if (invalidated.contains(QStringLiteral("ScreenReaderEnabled")) ||
            invalidated.contains(QStringLiteral("IsEnabled")))
            read();
    }

private:
    void read() {
        QDBusMessage call = QDBusMessage::createMethodCall(
            QLatin1String(kService), QLatin1String(kPath), QLatin1String(kProperties),
            QStringLiteral("GetAll"));
        call << QLatin1String(kStatus);
        call.setAutoStartService(false);  // never start the launcher ourselves
        auto *pending = new QDBusPendingCallWatcher(m_bus.asyncCall(call, 5000), this);
        connect(pending, &QDBusPendingCallWatcher::finished, this,
                [](QDBusPendingCallWatcher *w) {
                    w->deleteLater();
                    QDBusPendingReply<QVariantMap> reply = *w;
                    if (reply.isError()) {
                        // No launcher here, one without the status, one
                        // hidden by a sandbox or not answering.
                        publish(true, false, false);
                        return;
                    }
                    const QVariantMap props = reply.value();
                    publish(false, props.value(QStringLiteral("ScreenReaderEnabled")).toBool(),
                            props.value(QStringLiteral("IsEnabled")).toBool());
                });
    }

    QDBusConnection m_bus;
};

}  // namespace

void NpA11yWatch::start() {
    static bool started = false;
    if (started || !qApp) return;
    started = true;
    static QtActiveWatch qtWatch;
    QAccessible::installActivationObserver(&qtWatch);
    NpA11y::PlatformAnswer a = NpA11y::platformAnswer();
    a.qtActive = QAccessible::isActive();
    NpA11y::setPlatformAnswer(a);
    // The connection Qt's own AT-SPI bridge opens too, when there is a
    // session bus at all.
    const QDBusConnection bus = QDBusConnection::sessionBus();
    if (!bus.isConnected()) {
        publish(true, false, false);
        return;
    }
    new StatusWatch(bus);
}

#include "a11y_watch_linux.moc"
