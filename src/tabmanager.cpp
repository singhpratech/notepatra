// SPDX-License-Identifier: GPL-3.0-or-later

#include "tabmanager.h"
#include "editor.h"
#include "tool_colors.h"
#include "config.h"
#include <QStackedWidget>
#include <QEvent>
#include <QMouseEvent>
#include <QSet>
#include <QTabBar>
#include <QMenu>
#include <QAction>
#include <QApplication>
#include <QClipboard>
#include <QDir>
#include <QFileInfo>
#include <QInputDialog>
#include <QColorDialog>
#include <QProcess>
#include <QDesktopServices>
#include <QUrl>
#include <QPainter>
#include <QStylePainter>
#include <QStyleOptionTab>

// ─── AccentTabBar — paints a 3 px tool-color strip on top of each tab.
// Falls back to default QTabBar rendering when no accent is set.
class AccentTabBar : public QTabBar {
public:
    explicit AccentTabBar(TabManager *owner) : QTabBar(owner), m_owner(owner) {}
protected:
    void paintEvent(QPaintEvent *) override {
        // Crash fix: one QPainter only. Reuse the QStylePainter which IS a
        // QPainter under the hood. Opening a second `QPainter(this)` while
        // sp is alive caused SIGSEGV on tab clicks.
        QStylePainter sp(this);
        for (int i = 0; i < count(); ++i) {
            QStyleOptionTab opt;
            initStyleOption(&opt, i);
            sp.drawControl(QStyle::CE_TabBarTab, opt);
        }
        // Second pass over the same painter — draw accent strips on top
        // of the tabs that have a color.
        for (int i = 0; i < count(); ++i) {
            const QColor accent = m_owner ? m_owner->tabAccentColor(i) : QColor();
            if (!accent.isValid()) continue;
            const QRect r = tabRect(i);
            sp.fillRect(r.left(), r.top(), r.width(), 3, accent);
        }
    }
private:
    TabManager *m_owner = nullptr;
};

TabManager::TabManager(QWidget *parent) : QTabWidget(parent) {
    // Install the custom AccentTabBar that paints tool-brand color strips.
    setTabBar(new AccentTabBar(this));
    setTabsClosable(true);
    setMovable(true);
    setDocumentMode(true);
    setUsesScrollButtons(true);
    tabBar()->setExpanding(false);
    tabBar()->installEventFilter(this);
    tabBar()->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(tabBar(), &QWidget::customContextMenuRequested, this, [this](const QPoint &pos) {
        int idx = tabBar()->tabAt(pos);
        if (idx >= 0) showTabContextMenu(idx, tabBar()->mapToGlobal(pos));
    });
    // Apply tool accents on every tab add / remove / rename so the
    // color stays in sync with what each tab actually contains.
    // Only listen to currentChanged — tabBarClicked + currentChanged
    // can recurse via setTabTextColor → update → next-event → click loop.
    connect(this, &QTabWidget::currentChanged, this, [this](int) {
        applyToolAccents();
        updateGeometry(); // another page, another minimum (minimumSizeHint)
    });
}

QSize TabManager::minimumSizeHint() const {
    const QSize all = QTabWidget::minimumSizeHint();
    const auto *stack = findChild<QStackedWidget *>(QStringLiteral("qt_tabwidget_stackedwidget"),
                                                     Qt::FindDirectChildrenOnly);
    const QWidget *page = currentWidget();
    if (!stack || !page || (tabPosition() != North && tabPosition() != South))
        return all;
    // Qt's own figure counts every page; take off what only pages behind
    // the current one need. (A minimum set on the page wins over its hint,
    // as in the layouts.)
    const QSize set = page->minimumSize(), hint = page->minimumSizeHint();
    const QSize stackMin = stack->minimumSizeHint();
    const int pageW = qMin(stackMin.width(), set.width() > 0 ? set.width() : qMax(0, hint.width()));
    const int pageH =
        qMin(stackMin.height(), set.height() > 0 ? set.height() : qMax(0, hint.height()));
    // The tab bar and its corner buttons sit above the page and need their
    // own width.
    int bar = tabBar()->isHidden() ? 0 : tabBar()->minimumSizeHint().width();
    for (Qt::Corner c : {Qt::TopLeftCorner, Qt::TopRightCorner})
        if (const QWidget *w = cornerWidget(c))
            bar += w->minimumSizeHint().width();
    const int lessW = qMax(stackMin.width(), bar) - qMax(pageW, bar);
    const int lessH = stackMin.height() - pageH;
    return QSize(all.width() - qMax(0, lessW), all.height() - qMax(0, lessH));
}

Editor *TabManager::currentEditor() {
    return qobject_cast<Editor *>(currentWidget());
}

Editor *TabManager::editorAt(int index) {
    return qobject_cast<Editor *>(widget(index));
}

bool TabManager::eventFilter(QObject *obj, QEvent *event) {
    if (obj == tabBar()) {
        if (event->type() == QEvent::MouseButtonDblClick) {
            auto *me = static_cast<QMouseEvent *>(event);
            const int idx = tabBar()->tabAt(me->pos());
            if (idx == -1) {
                emit tabContextNew();
                return true;
            }
            if (me->button() == Qt::LeftButton
                && Config::instance().doubleClickToCloseTab) {
                emit tabCloseRequested(idx);
                return true;
            }
        } else if (event->type() == QEvent::MouseButtonRelease) {
            auto *me = static_cast<QMouseEvent *>(event);
            if (me->button() == Qt::MiddleButton) {
                int idx = tabBar()->tabAt(me->pos());
                if (idx >= 0) {
                    emit tabCloseRequested(idx);
                    return true;
                }
            }
        }
    }
    return QTabWidget::eventFilter(obj, event);
}

void TabManager::showTabContextMenu(int index, const QPoint &globalPos) {
    auto *editor = editorAt(index);
    QMenu menu;

    // ── Close options ──
    menu.addAction(tr("Close"), this, [this, index]() { emit tabContextClose(index); });

    auto *closeMenu = menu.addMenu(tr("Close Multiple"));
    closeMenu->addAction(tr("Close All BUT This"), this, [this, index]() { emit tabContextCloseOthers(index); });
    closeMenu->addAction(tr("Close All to the Left"), this, [this, index]() { emit tabContextCloseLeft(index); });
    closeMenu->addAction(tr("Close All to the Right"), this, [this, index]() { emit tabContextCloseRight(index); });
    closeMenu->addAction(tr("Close All"), this, [this]() { emit tabContextCloseAll(); });

    menu.addSeparator();

    // ── Save options ──
    menu.addAction(tr("Save"), this, [this, index]() { emit tabContextSave(index); });
    menu.addAction(tr("Save As..."), this, [this, index]() { emit tabContextSaveAs(index); });

    menu.addSeparator();

    // ── Rename ──
    menu.addAction(tr("Rename..."), this, [this, index]() { emit tabContextRename(index); });

    menu.addSeparator();

    if (editor && !editor->filePath().isEmpty()) {
        // ── Copy to Clipboard — flat, not submenu ──
        menu.addAction(tr("Copy Full Path"), this, [editor]() {
            QApplication::clipboard()->setText(QDir::toNativeSeparators(editor->filePath()));
        });
        menu.addAction(tr("Copy Filename"), this, [editor]() {
            QApplication::clipboard()->setText(QFileInfo(editor->filePath()).fileName());
        });
        menu.addAction(tr("Copy Directory Path"), this, [editor]() {
            QApplication::clipboard()->setText(QDir::toNativeSeparators(QFileInfo(editor->filePath()).path()));
        });

        menu.addSeparator();

        // ── Open Into ──
        menu.addAction(tr("Open Containing Folder"), this, [editor]() {
            QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(editor->filePath()).path()));
        });
        menu.addAction(tr("Open Terminal Here"), this, [editor]() {
            QString dir = QFileInfo(editor->filePath()).path();
#ifdef Q_OS_WIN
            QProcess::startDetached("cmd.exe", {"/k", "cd /d " + dir}, dir);
#elif defined(Q_OS_MAC)
            QProcess::startDetached("open", {"-a", "Terminal", dir});
#else
            QProcess::startDetached("x-terminal-emulator", {}, dir);
#endif
        });
    }

    menu.addSeparator();

    // ── Read-Only ──
    if (editor) {
        auto *readOnly = menu.addAction(tr("Read-Only"));
        readOnly->setCheckable(true);
        readOnly->setChecked(editor->isReadOnly());
        connect(readOnly, &QAction::triggered, this, [editor](bool checked) {
            editor->setReadOnly(checked);
        });
    }

    menu.addSeparator();

    // ── Color Tag ──
    auto *colorMenu = menu.addMenu(tr("Apply Color to Tab"));

    struct ColorEntry { const char *name; const char *hex; };
    ColorEntry colors[] = {
        {QT_TRANSLATE_NOOP("TabManager", "Red"),    "#FF6B6B"},
        {QT_TRANSLATE_NOOP("TabManager", "Orange"), "#FFA94D"},
        {QT_TRANSLATE_NOOP("TabManager", "Yellow"), "#FFD43B"},
        {QT_TRANSLATE_NOOP("TabManager", "Green"),  "#69DB7C"},
        {QT_TRANSLATE_NOOP("TabManager", "Blue"),   "#74C0FC"},
        {QT_TRANSLATE_NOOP("TabManager", "Purple"), "#B197FC"},
        {QT_TRANSLATE_NOOP("TabManager", "Pink"),   "#F783AC"},
    };

    for (auto &c : colors) {
        auto *act = colorMenu->addAction(tr(c.name));
        QPixmap px(16, 16);
        px.fill(QColor(c.hex));
        act->setIcon(QIcon(px));
        connect(act, &QAction::triggered, this, [this, index, c]() {
            setTabColor(index, QColor(c.hex));
        });
    }

    colorMenu->addSeparator();
    colorMenu->addAction(tr("Custom Color..."), this, [this, index]() {
        QColor color = QColorDialog::getColor(Qt::white, this, tr("Pick Tab Color"));
        if (color.isValid()) setTabColor(index, color);
    });
    colorMenu->addAction(tr("Remove Color"), this, [this, index]() {
        setTabColor(index, QColor());
    });

    menu.exec(globalPos);
}

void TabManager::setTabColor(int index, const QColor &color) {
    if (color.isValid()) {
        m_tabColors[widget(index)] = color;
        tabBar()->setTabTextColor(index, color.darker(120));
    } else {
        m_tabColors.remove(widget(index));
        tabBar()->setTabTextColor(index, QColor());
    }
    tabBar()->update();
}

// Prune colors whose page widget is gone — a reused heap address must not
// resurrect a closed tab's color.
void TabManager::tabRemoved(int index) {
    QSet<QWidget *> alive;
    for (int i = 0; i < count(); ++i) alive.insert(widget(i));
    for (auto it = m_tabColors.begin(); it != m_tabColors.end();) {
        if (!alive.contains(it.key())) it = m_tabColors.erase(it);
        else ++it;
    }
    QTabWidget::tabRemoved(index);
}

// ─── Auto tool-accent ─────────────────────────────────────────────────
// Inspect the tab's widget + label to decide which Notepatra tool it
// belongs to, then assign the brand color for that tool. Painted as a
// 3 px strip at the top of the tab by tabBar()'s paintEvent override.
//
// The actual hex → tool mapping lives in src/tool_colors.cpp so the
// feature-toolbar icons and the Welcome cards source from the SAME
// table — the strip, the toolbar button, and the Welcome card for any
// given tool are guaranteed to render the same colour.
static inline QColor toolAccentForText(const QString &label) {
    return notepatraToolAccent(label);
}

void TabManager::applyToolAccents() {
    for (int i = 0; i < count(); ++i) {
        // A tool tab carries a stable key (the "npToolKey" property, set by
        // MainWindow where it creates the tab), so a translated title keeps
        // its accent. Every other tab is still matched by its title.
        const QWidget *w = widget(i);
        const QString key = w ? w->property("npToolKey").toString() : QString();
        const QColor c = toolAccentForText(key.isEmpty() ? tabText(i) : key);
        if (c.isValid()) {
            m_tabColors[widget(i)] = c;
            tabBar()->setTabTextColor(i, c.darker(125));
        }
    }
    tabBar()->update();
}
