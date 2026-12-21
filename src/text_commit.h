// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NOTEPATRA_TEXT_COMMIT_H
#define NOTEPATRA_TEXT_COMMIT_H

#include "grapheme.h"

#include <QCoreApplication>
#include <QInputMethodEvent>
#include <QKeyEvent>
#include <QString>

#include <Qsci/qsciscintilla.h>

// Contract: commit(ed, text) types `text` into `ed` exactly as the keyboard
// would (overtype, every caret, auto-indent, macro recording), one event per
// grapheme cluster, all of it one undo step.
//
// A cluster of one code point is a synthetic key press; a longer cluster
// (का, क्ष, 👍🏽) is an input-method commit, the event an OS input method
// sends and the one Editor::keyPressEvent turns such key text into (plain
// QScintilla aborts on multi-code-point key text). A cluster the widget
// ignores is inserted with SCI_REPLACESEL instead. Callers that filter key
// events skip the ones sent while inProgress() is true.
namespace NpTextCommit {

enum class Path { None, KeyEvents, ReplaceSel };

namespace Detail {
inline int &depth() {
    static int d = 0;
    return d;
}
}  // namespace Detail

inline bool inProgress() { return Detail::depth() > 0; }

// The key code a keyboard reports for a one-character ASCII cluster.
inline int keyFor(const QString &cluster, QString *text) {
    *text = cluster;
    if (cluster == QLatin1String("\n") || cluster == QLatin1String("\r\n") ||
        cluster == QLatin1String("\r")) {
        *text = QStringLiteral("\r");
        return Qt::Key_Return;
    }
    if (cluster == QLatin1String("\t")) return Qt::Key_Tab;
    if (cluster.size() == 1 && cluster.at(0).unicode() > 0x20 && cluster.at(0).unicode() < 0x7F)
        return cluster.at(0).toUpper().unicode();
    if (cluster == QLatin1String(" ")) return Qt::Key_Space;
    return 0;
}

inline Path commit(QsciScintilla *ed, const QString &text) {
    if (!ed || text.isEmpty() || ed->isReadOnly()) return Path::None;
    Path path = Path::KeyEvents;
    int inserted = 0;
    const QMetaObject::Connection watch = QObject::connect(
        ed, &QsciScintillaBase::SCN_MODIFIED, ed, [&inserted](int, int type) {
            if (type & (QsciScintillaBase::SC_MOD_INSERTTEXT)) ++inserted;
        });
    ++Detail::depth();
    ed->beginUndoAction();
    for (int i = 0; i < text.size();) {
        const int end = Grapheme::clusterEnd(text, i);
        const QString cluster = text.mid(i, end - i);
        i = end;
        const int before = inserted;
        int units = 0;
        Grapheme::codePointAt(cluster, 0, &units);
        if (units == cluster.size() || cluster == QLatin1String("\r\n")) {
            QString keyText;
            const int key = keyFor(cluster, &keyText);
            QKeyEvent press(QEvent::KeyPress, key, Qt::NoModifier, keyText);
            QCoreApplication::sendEvent(ed, &press);
            QKeyEvent release(QEvent::KeyRelease, key, Qt::NoModifier, keyText);
            QCoreApplication::sendEvent(ed, &release);
        } else {
            QInputMethodEvent ime;
            ime.setCommitString(cluster);
            QCoreApplication::sendEvent(ed, &ime);
        }
        if (inserted == before) {
            const QByteArray bytes = cluster.toUtf8();
            ed->SendScintilla(QsciScintillaBase::SCI_REPLACESEL, static_cast<unsigned long>(0),
                              bytes.constData());
            path = Path::ReplaceSel;
        }
    }
    ed->endUndoAction();
    --Detail::depth();
    QObject::disconnect(watch);
    return path;
}

}  // namespace NpTextCommit

#endif
