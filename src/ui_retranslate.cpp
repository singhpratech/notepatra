// SPDX-License-Identifier: GPL-3.0-or-later

#include "ui_retranslate.h"

#include "numerals.h"
#include "ui_language.h"

#include <QAbstractButton>
#include <QAbstractItemView>
#include <QAction>
#include <QApplication>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QEvent>
#include <QGroupBox>
#include <QHash>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMetaObject>
#include <QPlainTextEdit>
#include <QPointer>
#include <QProgressBar>
#include <QSet>
#include <QSpinBox>
#include <QStandardItemModel>
#include <QStringListModel>
#include <QTabBar>
#include <QTableWidget>
#include <QTextEdit>
#include <QToolBox>
#include <QTreeWidget>
#include <QWidget>

#include <algorithm>
#include <functional>

namespace {

// tr() contexts that may have built an object's texts: the classes of the
// object and of its parents, innermost first (a QLabel in the Preferences
// dialog: QLabel, ..., PreferencesDialog, QDialog, ...).
class Walk {
public:
    int changed = 0;

    // One text: exact when it is a string tr() returned, else (when allowed)
    // a template of the object's own classes with its arguments kept.
    void text(QObject *o, const QString &shown, bool templates,
              const std::function<void(const QString &)> &set) {
        if (shown.isEmpty()) return;
        QString now;
        if (!UiLanguage::retranslated(shown, &now) &&
            !(templates && (UiLanguage::retranslatedTemplate(shown, contexts(o), &now) ||
                            UiLanguage::retranslatedKeys(shown, &now))))
            return;
        if (now == shown) return;
        set(now);
        ++changed;
    }

    void object(QObject *o) {
        if (auto *a = qobject_cast<QAction *>(o)) {
            action(a);
            return;
        }
        auto *w = qobject_cast<QWidget *>(o);
        if (!w) return;
        widget(w);
    }

private:
    QHash<QObject *, QStringList> m_contexts;

    QStringList contexts(QObject *o) {
        const auto it = m_contexts.constFind(o);
        if (it != m_contexts.cend()) return *it;
        QStringList out;
        for (const QMetaObject *m = o->metaObject(); m; m = m->superClass()) {
            const QString name = QString::fromLatin1(m->className());
            if (!out.contains(name)) out << name;
        }
        if (QObject *p = o->parent()) {
            for (const QString &name : contexts(p))
                if (!out.contains(name)) out << name;
        } else {
            // Shared helpers that translate under a name of their own.
            out << QStringLiteral("Shortcuts");
        }
        m_contexts.insert(o, out);
        return out;
    }

    // QAction::toolTip() and iconText() fall back to the text without '&'
    // and "..." when not set: such a value follows the text by itself.
    static QString stripped(QString s) {
        s.remove(QStringLiteral("..."));
        for (int i = 0; i < s.size(); ++i)
            if (s.at(i) == QLatin1Char('&')) s.remove(i, 1);
        return s.trimmed();
    }

    void action(QAction *a) {
        const bool tipFollows = a->toolTip() == stripped(a->text());
        const bool iconFollows = a->iconText() == stripped(a->text());
        text(a, a->text(), true, [a](const QString &s) { a->setText(s); });
        if (!tipFollows) text(a, a->toolTip(), true, [a](const QString &s) { a->setToolTip(s); });
        if (!iconFollows) text(a, a->iconText(), false, [a](const QString &s) { a->setIconText(s); });
        text(a, a->statusTip(), true, [a](const QString &s) { a->setStatusTip(s); });
        text(a, a->whatsThis(), false, [a](const QString &s) { a->setWhatsThis(s); });
        if (a->data().userType() == QMetaType::QString)
            text(a, a->data().toString(), false, [a](const QString &s) { a->setData(s); });
        dynamicProperties(a);
    }

    void dynamicProperties(QObject *o) {
        for (const QByteArray &name : o->dynamicPropertyNames()) {
            if (name.startsWith("_q_")) continue;
            const QVariant v = o->property(name.constData());
            if (v.userType() != QMetaType::QString) continue;
            text(o, v.toString(), false, [o, name](const QString &s) { o->setProperty(name.constData(), s); });
        }
    }

    void widget(QWidget *w) {
        text(w, w->windowTitle(), true, [w](const QString &s) { w->setWindowTitle(s); });
        text(w, w->toolTip(), true, [w](const QString &s) { w->setToolTip(s); });
        text(w, w->statusTip(), true, [w](const QString &s) { w->setStatusTip(s); });
        text(w, w->whatsThis(), false, [w](const QString &s) { w->setWhatsThis(s); });
#ifndef QT_NO_ACCESSIBILITY
        text(w, w->accessibleName(), true, [w](const QString &s) { w->setAccessibleName(s); });
        text(w, w->accessibleDescription(), true, [w](const QString &s) { w->setAccessibleDescription(s); });
#endif
        dynamicProperties(w);

        if (auto *l = qobject_cast<QLabel *>(w)) {
            text(l, l->text(), true, [l](const QString &s) { l->setText(s); });
        } else if (auto *b = qobject_cast<QAbstractButton *>(w)) {
            // A tool button showing its default action's text follows the action.
            text(b, b->text(), true, [b](const QString &s) { b->setText(s); });
        } else if (auto *g = qobject_cast<QGroupBox *>(w)) {
            text(g, g->title(), true, [g](const QString &s) { g->setTitle(s); });
        } else if (auto *e = qobject_cast<QLineEdit *>(w)) {
            text(e, e->placeholderText(), true, [e](const QString &s) { e->setPlaceholderText(s); });
        } else if (auto *e = qobject_cast<QTextEdit *>(w)) {
            text(e, e->placeholderText(), true, [e](const QString &s) { e->setPlaceholderText(s); });
        } else if (auto *e = qobject_cast<QPlainTextEdit *>(w)) {
            text(e, e->placeholderText(), true, [e](const QString &s) { e->setPlaceholderText(s); });
        } else if (auto *c = qobject_cast<QComboBox *>(w)) {
#if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
            text(c, c->placeholderText(), true, [c](const QString &s) { c->setPlaceholderText(s); });
#endif
            if (c->model() && c->model()->parent() == c) model(c->model());
        } else if (auto *t = qobject_cast<QTabBar *>(w)) {
            for (int i = 0; i < t->count(); ++i) {
                text(t, t->tabText(i), false, [t, i](const QString &s) { t->setTabText(i, s); });
                text(t, t->tabToolTip(i), false, [t, i](const QString &s) { t->setTabToolTip(i, s); });
                text(t, t->tabWhatsThis(i), false, [t, i](const QString &s) { t->setTabWhatsThis(i, s); });
            }
        } else if (auto *t = qobject_cast<QToolBox *>(w)) {
            for (int i = 0; i < t->count(); ++i) {
                text(t, t->itemText(i), false, [t, i](const QString &s) { t->setItemText(i, s); });
                text(t, t->itemToolTip(i), false, [t, i](const QString &s) { t->setItemToolTip(i, s); });
            }
        } else if (auto *s = qobject_cast<QSpinBox *>(w)) {
            text(s, s->prefix(), false, [s](const QString &v) { s->setPrefix(v); });
            text(s, s->suffix(), false, [s](const QString &v) { s->setSuffix(v); });
            text(s, s->specialValueText(), false, [s](const QString &v) { s->setSpecialValueText(v); });
        } else if (auto *s = qobject_cast<QDoubleSpinBox *>(w)) {
            text(s, s->prefix(), false, [s](const QString &v) { s->setPrefix(v); });
            text(s, s->suffix(), false, [s](const QString &v) { s->setSuffix(v); });
            text(s, s->specialValueText(), false, [s](const QString &v) { s->setSpecialValueText(v); });
        } else if (auto *p = qobject_cast<QProgressBar *>(w)) {
            text(p, p->format(), false, [p](const QString &s) { p->setFormat(s); });
        }

        if (auto *t = qobject_cast<QTreeWidget *>(w)) {
            treeItem(t, t->headerItem());
            for (int i = 0; i < t->topLevelItemCount(); ++i) treeItem(t, t->topLevelItem(i));
        } else if (auto *l = qobject_cast<QListWidget *>(w)) {
            for (int i = 0; i < l->count(); ++i) {
                QListWidgetItem *it = l->item(i);
                for (int role : kItemRoles)
                    text(l, it->data(role).toString(), false, [it, role](const QString &s) { it->setData(role, s); });
            }
        } else if (auto *t = qobject_cast<QTableWidget *>(w)) {
            auto cell = [this, t](QTableWidgetItem *it) {
                if (!it) return;
                for (int role : kItemRoles)
                    text(t, it->data(role).toString(), false, [it, role](const QString &s) { it->setData(role, s); });
            };
            for (int c = 0; c < t->columnCount(); ++c) cell(t->horizontalHeaderItem(c));
            for (int r = 0; r < t->rowCount(); ++r) cell(t->verticalHeaderItem(r));
            for (int r = 0; r < t->rowCount(); ++r)
                for (int c = 0; c < t->columnCount(); ++c) cell(t->item(r, c));
        } else if (auto *v = qobject_cast<QAbstractItemView *>(w)) {
            if (v->model()) model(v->model());
        }
    }

    static constexpr int kItemRoles[] = {Qt::DisplayRole, Qt::ToolTipRole, Qt::StatusTipRole,
                                         Qt::WhatsThisRole, Qt::AccessibleTextRole,
                                         Qt::AccessibleDescriptionRole};

    void treeItem(QTreeWidget *t, QTreeWidgetItem *it) {
        if (!it) return;
        for (int c = 0; c < it->columnCount(); ++c)
            for (int role : kItemRoles)
                text(t, it->data(c, role).toString(), false,
                     [it, c, role](const QString &s) { it->setData(c, role, s); });
        for (int i = 0; i < it->childCount(); ++i) treeItem(t, it->child(i));
    }

    // Only the models Notepatra fills with its own items: setData on another
    // model can mean anything (QFileSystemModel renames the file).
    QSet<QAbstractItemModel *> m_models;
    void model(QAbstractItemModel *m) {
        if (m_models.contains(m)) return;
        m_models.insert(m);
        if (auto *sm = qobject_cast<QStandardItemModel *>(m)) {
            auto item = [this, sm](QStandardItem *it) {
                if (!it) return;
                for (int role : kItemRoles)
                    text(sm, it->data(role).toString(), false, [it, role](const QString &s) { it->setData(s, role); });
            };
            for (int c = 0; c < sm->columnCount(); ++c) item(sm->horizontalHeaderItem(c));
            for (int r = 0; r < sm->rowCount(); ++r) item(sm->verticalHeaderItem(r));
            std::function<void(QStandardItem *)> rows = [&](QStandardItem *parent) {
                for (int r = 0; r < parent->rowCount(); ++r)
                    for (int c = 0; c < parent->columnCount(); ++c) {
                        QStandardItem *child = parent->child(r, c);
                        if (!child) continue;
                        item(child);
                        rows(child);
                    }
            };
            rows(sm->invisibleRootItem());
        } else if (auto *lm = qobject_cast<QStringListModel *>(m)) {
            for (int r = 0; r < lm->rowCount(); ++r) {
                const QModelIndex i = lm->index(r, 0);
                text(lm, i.data().toString(), false, [lm, i](const QString &s) { lm->setData(i, s); });
            }
        }
    }
};

constexpr int Walk::kItemRoles[];

}  // namespace

namespace UiRetranslate {

int object(QObject *o) {
    if (!o) return 0;
    Walk walk;
    walk.object(o);
    if (auto *w = qobject_cast<QWidget *>(o))
        for (QAction *a : w->actions()) walk.object(a);
    return walk.changed;
}

int all() {
    Walk walk;
    QSet<QObject *> seen;
    const QWidgetList widgets = QApplication::allWidgets();
    QList<QPointer<QObject>> actions;
    for (QWidget *w : widgets) {
        for (QAction *a : w->actions()) actions << a;
        for (QAction *a : w->findChildren<QAction *>(QString(), Qt::FindDirectChildrenOnly)) actions << a;
    }
    // Actions under a non-widget parent (an action group of a window).
    for (QWidget *w : QApplication::topLevelWidgets())
        for (QAction *a : w->findChildren<QAction *>()) actions << a;
    for (QAction *a : qApp->findChildren<QAction *>()) actions << a;
    for (const QPointer<QObject> &a : actions) {
        if (!a || seen.contains(a)) continue;
        seen.insert(a);
        walk.object(a);
    }
    for (QWidget *w : widgets) walk.object(w);
    return walk.changed;
}

QString switchTo(const QString &code, const QString &numerals) {
    auto *app = QCoreApplication::instance();
    if (!app) return UiLanguage::englishCode();
    const QString got = UiLanguage::install(*app, code);
    // The digits follow the language actually installed, as at startup.
    npSetNativeDigits(npNativeDigitsWanted(got, numerals));
    // Qt posts LanguageChange to the windows (QGuiApplication) and to the
    // top-level widgets without one (QApplication); the windows pass it on to
    // their widgets. Delivered now, every changeEvent rebuilds its computed
    // texts before the walk, and the switch is complete when this returns.
    for (int pass = 0; pass < 3; ++pass)
        QCoreApplication::sendPostedEvents(nullptr, QEvent::LanguageChange);
    const QList<Detail::Refresher> list = Detail::refreshers();
    for (const Detail::Refresher &r : list)
        if (r.owner) r.fn();
    all();
    const QList<Detail::Refresher> after = Detail::afterWalk();
    for (const Detail::Refresher &r : after)
        if (r.owner) r.fn();
    return got;
}

}  // namespace UiRetranslate
