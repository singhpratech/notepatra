// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef UI_RETRANSLATE_H
#define UI_RETRANSLATE_H

#include <QList>
#include <QObject>
#include <QPointer>
#include <QString>

#include <algorithm>
#include <functional>

// Switching the interface language while Notepatra runs (Preferences >
// General > Interface language, OK or Apply).
//
// Most UI text is set once with tr() when a widget is built. UiLanguage
// (ui_language.h) answers every tr() with one shared string per message, so
// any text still showing that string is known to be that message, and is
// replaced with the same message in the new language: widget titles, tool
// tips, labels, buttons, group boxes, placeholders, menus and actions, tab
// bars, combo box and list/tree/table items, headers. A text built from a
// template (tr("Tab Width: %1").arg(4)) is matched against the templates of
// its own classes. Nothing else is touched: typed text, documents, file
// names and paths never share a translated string's data.
//
// What a widget computes from state (the status bar, window titles, counts,
// the Welcome page) is rebuilt by the widget itself on QEvent::LanguageChange
// (changeEvent), which switchTo() delivers before the walk.
namespace UiRetranslate {

// Installs `code` (UiLanguage::install) and the digits that go with it and
// with `numerals` (Config::uiNumerals, numerals.h), delivers
// QEvent::LanguageChange to every widget at once, then re-translates every
// widget, action and item in the application. Returns the code in effect.
// Also the way to apply a new Numbers choice alone (the same code again).
QString switchTo(const QString &code, const QString &numerals);

// The walk alone, over every widget of the application. Returns how many
// texts it changed.
int all();

namespace Detail {
struct Refresher {
    QPointer<QObject> owner;
    std::function<void()> fn;
};
inline QList<Refresher> &refreshers() {
    static QList<Refresher> list;
    return list;
}
inline QList<Refresher> &afterWalk() {
    static QList<Refresher> list;
    return list;
}
inline void add(QList<Refresher> &list, QObject *owner, std::function<void()> refresh) {
    if (!owner || !refresh) return;
    list.erase(std::remove_if(list.begin(), list.end(),
                              [](const Refresher &r) { return r.owner.isNull(); }),
               list.end());
    list.append({owner, std::move(refresh)});
}
}  // namespace Detail

// For a text put together in code that no rule above can trace (a key
// shortcut appended to a menu entry, a count): `refresh` sets it again, in
// the language now in effect, on every switch while `owner` lives. Inline,
// so a test target compiling a single panel links without this header's .cpp.
inline void onSwitch(QObject *owner, std::function<void()> refresh) {
    Detail::add(Detail::refreshers(), owner, std::move(refresh));
}

// Like onSwitch, but run once the walk is done: for a text copied from one
// the walk re-translates (a tab's name shown in the status bar).
inline void afterSwitch(QObject *owner, std::function<void()> refresh) {
    Detail::add(Detail::afterWalk(), owner, std::move(refresh));
}

// The walk over one object only (a widget, with its own actions, tab bar
// and item model; an action), not its children.
int object(QObject *o);

}  // namespace UiRetranslate

#endif
