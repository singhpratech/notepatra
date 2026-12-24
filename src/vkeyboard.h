// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_VKEYBOARD_H
#define NOTEPATRA_VKEYBOARD_H

#include "vkeyboard_layout.h"

#include <QIcon>
#include <QKeySequence>
#include <QPointer>
#include <QRect>
#include <QVector>
#include <QWidget>

#include <functional>

class QAction;
class QComboBox;
class QHBoxLayout;
class QDockWidget;
class QLabel;
class QMainWindow;
class QSlider;
class QTimer;
class QToolButton;
class QWindow;
class TypingComposer;
class VkKeyArea;

// Tools > On-Screen Keyboard. A keyboard for every supported language that
// types into the editor (or the text field) that had focus, without ever
// taking focus itself. Floats in a frameless tool window (moved by its top
// bar, resized from the corner, optionally see-through) or docks at the
// bottom of the main window. Two ways to type: click the keys, or type on the
// physical keyboard, each key read by its position (scan code) and mapped
// through the chosen layout while the keyboard is open.
class VirtualKeyboard : public QWidget {
    Q_OBJECT
public:
    enum Mode { ClickMode, PhysicalMode };
    // The widget to type into when no editable widget has had focus yet.
    using TargetFallback = std::function<QWidget *()>;

    explicit VirtualKeyboard(QMainWindow *mainWindow);
    ~VirtualKeyboard() override;

    void open();  // floating or docked, as last time
    void dismiss();
    bool isOpen() const { return m_open; }
    QWidget *floatingWindow() const { return m_shell; }
    QDockWidget *dock() const { return m_dock; }

    void setLayoutId(const QString &id);
    QString layoutId() const { return m_layoutId; }
    // The default layout of an interface language: a new interface language
    // replaces any layout picked before (MainWindow, on a live switch).
    void setLayoutForLanguage(const QString &uiLanguage) { setLayoutId(Vk::defaultLayoutFor(uiLanguage)); }
    void setMode(Mode m);
    Mode mode() const { return m_mode; }
    void setDocked(bool on);
    bool isDocked() const { return m_docked; }
    void setTransparent(bool on);
    bool isTransparent() const { return m_transparent; }
    void setOpacityPercent(int percent);  // 40..100
    int opacityPercent() const { return m_opacity; }
    // The phonetic composer the Korean, Japanese romaji, Chinese pinyin and
    // Hindi phonetic layouts type through (its own instance, so the window's
    // Phonetic Typing switch is left alone); created on first use.
    TypingComposer *composer();
    void setTargetFallback(TargetFallback f) { m_fallback = std::move(f); }
    QWidget *target() const;

    // Opens the keyboard for `window` (a dialog or a panel in its own
    // window): it floats on that window while it is in use.
    void openFor(QWidget *window);
    // The separate window the keyboard floats on right now, else null. A
    // modal dialog blocks the main window (and the dock with it), so while
    // one is open the keyboard moves onto it, and while a docked keyboard's
    // user types in another window it floats there; it goes back to its
    // place when that window closes or the main window is used again.
    QWidget *host() const { return m_host; }
    // The one-click toggle (status bar, each dialog): a keyboard drawn in
    // `color` (`checked` while the keyboard is open), and its tooltip
    // naming the shortcut.
    static QIcon toggleIcon(const QColor &color, const QColor &checked);
    static QString toggleToolTip(const QKeySequence &shortcut);

    // The keys, as a click presses them. Ids: positions ("AD01"), "shift",
    // "altgr", "space", "backspace", "enter", "quick:<n>".
    void pressKey(const QString &id);
    bool shiftLatched() const { return m_shift; }
    bool altGrLatched() const { return m_altgr; }
    QString litKey() const { return m_lit; }
    QString pendingDead() const { return m_engine.pendingDead(); }
    QWidget *keyArea() const;
    QRect keyRect(const QString &id) const;  // in keyArea() coordinates
    QStringList keyIds() const;
    // Legends whose ink does not fit inside their key (should be none).
    QStringList clippedKeys() const;
    int mainFontPixelSize() const;
    QString pressedText() const;

    // A saved window rect made visible: kept when at least 100x100 px of it
    // is on one screen, else centred low on the primary screen.
    static QRect clampToScreens(const QRect &want, const QVector<QRect> &screens,
                                const QRect &primary);
    void saveState();

public slots:
    void applyTheme();

signals:
    void openChanged(bool open);
    // The composer's TypingComposer::wordPicked (Enter or a click on a word).
    void wordPicked(QWidget *target, const QString &word, const QString &typed);

protected:
    bool eventFilter(QObject *obj, QEvent *ev) override;
    void resizeEvent(QResizeEvent *ev) override;

private:
    friend class VkKeyArea;
    void buildUi();
    void loadState();
    void place();
    void applyOpacity();
    void syncHeader();
    void fitHeader();
    void updateFilter();
    void handlePosition(const QString &pos, bool shift, bool altgr);
    void run(const Vk::Action &a, const QString &fallback = QString());
    void insertText(const QString &text);
    void joinMark(ushort mark, const QString &spacing);
    void sendKey(int key, const QString &text = QString());
    bool feedComposer(const QString &latin);
    void stopComposer();
    void light(const QString &id, int ms = 0);
    void setPressedLabel(const QString &pos, const QString &out);
    bool belongsHere(QWidget *w) const;
    bool physicalKey(QObject *obj, QEvent *ev);
    void scheduleSave();
    void updateImBypass();
    bool sensitiveFocus() const;
    QWidget *wantedHost(QWidget *preferred = nullptr) const;
    void rehome(QWidget *preferred = nullptr);
    void showInPlace();
    void setHost(QWidget *w);
    bool floatsNow() const { return !m_docked || m_host; }

    QMainWindow *m_mw = nullptr;
    QWidget *m_shell = nullptr;  // floating tool window
    QDockWidget *m_dock = nullptr;
    VkKeyArea *m_keys = nullptr;
    QWidget *m_dragBar = nullptr;
    QHBoxLayout *m_barLay = nullptr;
    QHBoxLayout *m_headLay = nullptr;
    QLabel *m_grip = nullptr;
    QLabel *m_hint = nullptr;
    QLabel *m_title = nullptr;
    QLabel *m_pressed = nullptr;
    QComboBox *m_layoutCombo = nullptr;
    QToolButton *m_clickBtn = nullptr;
    QToolButton *m_physBtn = nullptr;
    QToolButton *m_dockBtn = nullptr;
    QToolButton *m_transBtn = nullptr;
    QSlider *m_opacitySlider = nullptr;
    QToolButton *m_closeBtn = nullptr;
    QTimer *m_saveTimer = nullptr;
    QTimer *m_unlightTimer = nullptr;

    Vk::Engine m_engine;
    QString m_layoutId;
    Mode m_mode = ClickMode;
    bool m_open = false;
    bool m_docked = false;
    bool m_transparent = false;
    int m_opacity = 75;
    bool m_shift = false;
    bool m_altgr = false;
    bool m_physShift = false;
    bool m_physAltGr = false;
    bool m_filterInstalled = false;
    bool m_sending = false;  // our own synthetic key events
    QString m_lit;
    QStringList m_physDown;
    QPoint m_dragOffset;
    bool m_dragging = false;
    QRect m_floatRect;
    int m_dockHeight = 0;
    QPointer<QWidget> m_target;
    TypingComposer *m_composer = nullptr;
    QPointer<QWidget> m_composeTarget;  // the one widget the composer is on
    QObject *m_composeGuard = nullptr;
    QPointer<QWidget> m_imTarget;  // input method bypassed in physical mode
    bool m_imWasEnabled = false;
    TargetFallback m_fallback;
    QPointer<QWidget> m_host;
    QPointer<QWindow> m_lastFocusWindow;
    QTimer *m_rehomeTimer = nullptr;
};

// The app-wide parts of the keyboard, there before it is first opened:
// - its shortcut where the main window's own action cannot fire: in a modal
//   dialog (it blocks the main window) or any other window of the app;
// - a one-click toggle at the bottom of every window the user types in
//   (a dialog or a panel in its own window with a text field that is not a
//   password), added when that window is shown. Native file dialogs are not
//   Qt widgets (another process draws them), so nothing can be added there.
class VkWindowHooks : public QObject {
    Q_OBJECT
public:
    // `keyboard` returns the keyboard, creating it on first use.
    VkWindowHooks(QMainWindow *mainWindow, QAction *toggleAction,
                  std::function<VirtualKeyboard *()> keyboard);
    ~VkWindowHooks() override;
    // Opens the keyboard for `window`, or closes it when it is open.
    void toggleFor(QWidget *window);
    // Checked state of every window's toggle: the keyboard is open.
    void syncToggles(bool open);
    // A toggle placed by its owner (the status bar's): tooltip and name
    // (kept in the UI language), click toggles the keyboard for its window.
    void adoptToggle(QToolButton *button);
    // The window gets a toggle: a dialog or panel window of the app with a
    // field the keyboard types into.
    static bool wantsToggle(QWidget *window);
    // A text field the keyboard serves (an editor, a text field, a spin box,
    // the terminal), not read-only and not a password.
    static bool isTypingField(QWidget *w);

protected:
    bool eventFilter(QObject *obj, QEvent *ev) override;

private:
    void addToggle(QWidget *window);
    QMainWindow *m_mw;
    QPointer<QAction> m_action;
    std::function<VirtualKeyboard *()> m_keyboard;
    bool m_open = false;
    QPointer<QToolButton> m_adopted;
};

#endif
