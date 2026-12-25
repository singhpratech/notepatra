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
// events skip the ones sent while inProgress() is true. Text longer than
// kKeyPathClusters with one caret (a paste, a long entry) goes in with a single
// SCI_REPLACESEL (still overtype and macro-recorded): per-key typing is O(n^2).
namespace NpTextCommit {

enum class Path { None, KeyEvents, ReplaceSel, Insert };

constexpr int kKeyPathClusters = 64;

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

// One SCI_REPLACESEL for the whole text: the doc's line endings, overtype up to the line end.
inline void insertWhole(QsciScintilla *ed, QString text) {
    static const char *const eols[] = {"\r\n", "\r", "\n"};
    const long mode = ed->SendScintilla(QsciScintillaBase::SCI_GETEOLMODE);
    text.replace(QLatin1String("\r\n"), QLatin1String("\n")).replace(QLatin1Char('\r'), QLatin1Char('\n'));
    text.replace(QLatin1Char('\n'), QLatin1String(eols[mode >= 0 && mode <= 2 ? mode : 2]));
    const long start = ed->SendScintilla(QsciScintillaBase::SCI_GETSELECTIONSTART);
    long end = ed->SendScintilla(QsciScintillaBase::SCI_GETSELECTIONEND);
    if (start == end && ed->overwriteMode()) {
        const long line = ed->SendScintilla(QsciScintillaBase::SCI_LINEFROMPOSITION, start);
        const long lineEnd = ed->SendScintilla(QsciScintillaBase::SCI_GETLINEENDPOSITION, line);
        const long over = ed->SendScintilla(QsciScintillaBase::SCI_POSITIONRELATIVE, start,
                                            long(text.toUcs4().size()));
        end = over > start ? qMin(over, lineEnd) : lineEnd;
        ed->SendScintilla(QsciScintillaBase::SCI_SETSEL, start, end);
    }
    const QByteArray bytes = text.toUtf8();
    ed->SendScintilla(QsciScintillaBase::SCI_REPLACESEL, static_cast<uintptr_t>(0), bytes.constData());
}

inline Path commit(QsciScintilla *ed, const QString &text) {
    if (!ed || text.isEmpty() || ed->isReadOnly()) return Path::None;
    int clusters = 0;
    for (int i = 0; i < text.size() && clusters <= kKeyPathClusters; i = Grapheme::clusterEnd(text, i)) ++clusters;
    if (clusters > kKeyPathClusters && ed->SendScintilla(QsciScintillaBase::SCI_GETSELECTIONS) == 1) {
        ++Detail::depth();
        ed->beginUndoAction();
        insertWhole(ed, text);
        ed->endUndoAction();
        --Detail::depth();
        return Path::Insert;
    }
    Path path = Path::KeyEvents;
    int inserted = 0;
    const QMetaObject::Connection watch = QObject::connect(
        ed, &QsciScintillaBase::SCN_MODIFIED, ed, [&inserted](int, int type) {
            // The before-insert notice too: a big document's editor masks
            // the insert notification itself (Editor::settleChange()).
            if (type & (QsciScintillaBase::SC_MOD_INSERTTEXT |
                        QsciScintillaBase::SC_MOD_BEFOREINSERT))
                ++inserted;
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
            ed->SendScintilla(QsciScintillaBase::SCI_REPLACESEL, static_cast<uintptr_t>(0),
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
