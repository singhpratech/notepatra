// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_TYPING_FLUSH_H
#define NOTEPATRA_TYPING_FLUSH_H

#include <functional>

class QObject;

// Code about to save, replace or lock a widget's text calls before(widget) so a
// pending phonetic word lands first (nullptr: any widget). No-op until typing is used.
namespace NpTypingFlush {
inline std::function<void(QObject *)> &hook() {
    static std::function<void(QObject *)> h;
    return h;
}
inline void before(QObject *widget) {
    if (hook()) hook()(widget);
}
// isModified() once a pending word in `e` has landed: use it in front of any reload.
template <typename E> bool modifiedAfterFlush(E *e) {
    if (!e) return false;
    before(e);
    return e->isModified();
}
} // namespace NpTypingFlush

#endif
