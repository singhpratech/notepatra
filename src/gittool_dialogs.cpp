// SPDX-License-Identifier: GPL-3.0-or-later
#include "gittool_dialogs.h"

#include "git_host.h"
#include "rustbridge.h"
#include "theme_detect.h"

#include <QApplication>
#include <QAbstractScrollArea>
#include <QPointer>
#include <QTimer>
#include <QMenu>
#include <QButtonGroup>
#include <QCheckBox>
#include <QClipboard>
#include <QComboBox>
#include <QDesktopServices>
#include <QDialogButtonBox>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPlainTextEdit>
#include <QProgressBar>
#include <QPushButton>
#include <QRadioButton>
#include <QRegularExpression>
#include <QSplitter>
#include <QSet>
#include <QSignalBlocker>
#include <QStyle>
#include <QToolButton>
#include <QTreeWidget>
#include <QVBoxLayout>
#include <QFontDatabase>

// ── Paths that keep their file name ────────────────────────────────────

namespace {
bool isPathSeparator(QChar c) {
    return c == QLatin1Char('/') || c == QLatin1Char('\\');
}
} // namespace

QString gitElidePath(const QString &path, const QFontMetrics &fm, int width) {
    if (fm.horizontalAdvance(path) <= width)
        return path;
    if (width <= 0)
        return QString();
    const QString ell(QChar(0x2026));
    // The folders, from the left: "…/reports/q3.txt", then "…/q3.txt".
    int last = -1;
    for (int i = 0; i < path.size(); ++i) {
        if (!isPathSeparator(path.at(i)))
            continue;
        last = i;
        if (i == 0)
            continue;
        const QString s = ell + path.mid(i);
        if (fm.horizontalAdvance(s) <= width)
            return s;
    }
    const QString name = path.mid(last + 1);
    if (fm.horizontalAdvance(name) <= width)
        return name;
    // The name alone is too wide: its middle goes, the extension stays.
    const int dot = name.lastIndexOf(QLatin1Char('.'));
    const QString ext = dot > 0 && name.size() - dot <= 10 ? name.mid(dot) : QString();
    if (!ext.isEmpty()) {
        const QString stem = fm.elidedText(name.left(dot), Qt::ElideMiddle,
                                           width - fm.horizontalAdvance(ext));
        if (stem.size() > 1)
            return stem + ext;
    }
    return fm.elidedText(name, Qt::ElideMiddle, width);
}

QString gitElidePathInText(const QString &text, const QFontMetrics &fm, int width) {
    if (fm.horizontalAdvance(text) <= width)
        return text;
    // The last word with a folder in it is the path.
    int start = -1, end = -1;
    for (int i = text.size() - 1; i >= 0 && start < 0; --i) {
        if (!isPathSeparator(text.at(i)))
            continue;
        int a = i, b = i;
        while (a > 0 && !text.at(a - 1).isSpace())
            --a;
        while (b < text.size() && !text.at(b).isSpace())
            ++b;
        start = a;
        end = b;
    }
    if (start < 0)
        return fm.elidedText(text, Qt::ElideRight, width);
    const QString before = text.left(start), path = text.mid(start, end - start),
                  after = text.mid(end);
    const int room = width - fm.horizontalAdvance(before) - fm.horizontalAdvance(after);
    const QString shortPath = gitElidePath(path, fm, room);
    if (!shortPath.isEmpty() && room > 0 && fm.horizontalAdvance(shortPath) <= room &&
        (shortPath == path || shortPath.startsWith(QChar(0x2026))))
        return before + shortPath + after;
    // Then the words before it, keeping "…/name".
    QString tail = path;
    const int sep = [&path]() {
        for (int i = path.size() - 1; i > 0; --i)
            if (isPathSeparator(path.at(i)))
                return i;
        return -1;
    }();
    if (sep > 0)
        tail = QString(QChar(0x2026)) + path.mid(sep);
    tail += after;
    const int left = width - fm.horizontalAdvance(tail) - fm.horizontalAdvance(QLatin1Char(' '));
    if (left >= fm.horizontalAdvance(QStringLiteral("\u2026\u2026\u2026")))
        return fm.elidedText(before.trimmed(), Qt::ElideRight, left) + QLatin1Char(' ') + tail;
    return gitElidePath(path, fm, width - fm.horizontalAdvance(after)) + after;
}

GitPathDelegate::GitPathDelegate(int column, bool inText, QObject *parent)
    : QStyledItemDelegate(parent), m_column(column), m_inText(inText) {}

void GitPathDelegate::paint(QPainter *p, const QStyleOptionViewItem &option,
                            const QModelIndex &index) const {
    if (index.column() != m_column) {
        QStyledItemDelegate::paint(p, option, index);
        return;
    }
    QStyleOptionViewItem opt(option);
    initStyleOption(&opt, index);
    const QWidget *w = opt.widget;
    QStyle *st = w ? w->style() : QApplication::style();
    // As the style lays the text out: its rectangle, less a margin each side.
    const int margin = st->pixelMetric(QStyle::PM_FocusFrameHMargin, nullptr, w) + 1;
    const int room = st->subElementRect(QStyle::SE_ItemViewItemText, &opt, w).width() - 2 * margin;
    opt.text = m_inText ? gitElidePathInText(opt.text, opt.fontMetrics, room)
                        : gitElidePath(opt.text, opt.fontMetrics, room);
    st->drawControl(QStyle::CE_ItemViewItem, &opt, p, w);
}

// ── Palette and style ──────────────────────────────────────────────────

GitUiPalette gitUiPalette() {
    GitUiPalette p;
    const QString theme = npResolvedThemeName();
    const bool monokai = theme.compare(QLatin1String("Monokai"), Qt::CaseInsensitive) == 0;
    p.dark = npIsDarkTheme();
    p.primary = npBrandOrange();
    p.primaryHover = QStringLiteral("#D98B71");
    p.primaryText = npBrandOrangeText(monokai ? QStringLiteral("Monokai")
                                              : (p.dark ? QStringLiteral("Dark")
                                                        : QStringLiteral("Light")));
    if (!p.dark) {
        p.bg = QStringLiteral("#FAF9F5");
        p.panel = QStringLiteral("#F5F4EE");
        p.card = QStringLiteral("#FFFFFF");
        p.border = QStringLiteral("#D4D1C4");
        p.text = QStringLiteral("#141413");
        p.muted = QStringLiteral("#6B6964");
        p.input = QStringLiteral("#FFFFFF");
        p.btnBg = QStringLiteral("#FFFFFF");
        p.btnHover = QStringLiteral("#F0EEE6");
        p.btnBorder = QStringLiteral("#CFCBBE");
        p.primaryFg = QStringLiteral("#FFFFFF");
        p.danger = QStringLiteral("#B83A1C");
        p.dangerFg = QStringLiteral("#FFFFFF");
        p.success = QStringLiteral("#1E7A1E");
        p.error = QStringLiteral("#B83A1C");
        p.warning = QStringLiteral("#8E6B1A");
        p.selection = QStringLiteral("#F4E1D8");
        p.selectionFg = QStringLiteral("#141413");
        p.hover = QStringLiteral("#F3F1EA");
        p.infoBg = QStringLiteral("#FDF3EE");
        p.conflictBg = QStringLiteral("#FBE9E2");
        p.addBg = QStringLiteral("#E2F3E5");
        p.addFg = QStringLiteral("#1D6A2C");
        p.delBg = QStringLiteral("#FBE4DF");
        p.delFg = QStringLiteral("#A23A22");
        p.modBg = QStringLiteral("#FBF0D8");
        p.modFg = QStringLiteral("#7A5A10");
        p.head = QStringLiteral("#F0EEE6");
        return p;
    }
    if (monokai) {
        p.bg = QStringLiteral("#272822");
        p.panel = QStringLiteral("#2D2E27");
        p.card = QStringLiteral("#31322B");
        p.border = QStringLiteral("#49483E");
        p.text = QStringLiteral("#F8F8F2");
        p.muted = QStringLiteral("#B3AE96");
        p.input = QStringLiteral("#1F201B");
        p.btnBg = QStringLiteral("#3A3B32");
        p.btnHover = QStringLiteral("#49483E");
        p.btnBorder = QStringLiteral("#5A594E");
        p.selection = QStringLiteral("#4A3D34");
        p.hover = QStringLiteral("#3A3B32");
        p.head = QStringLiteral("#3A3B32");
    } else {
        p.bg = QStringLiteral("#1B1C1F");
        p.panel = QStringLiteral("#202124");
        p.card = QStringLiteral("#232428");
        p.border = QStringLiteral("#3A3C42");
        p.text = QStringLiteral("#E3E5E8");
        p.muted = QStringLiteral("#A3A7AE");
        p.input = QStringLiteral("#17181A");
        p.btnBg = QStringLiteral("#2F3136");
        p.btnHover = QStringLiteral("#3A3C42");
        p.btnBorder = QStringLiteral("#44474E");
        p.selection = QStringLiteral("#3D2C25");
        p.hover = QStringLiteral("#2C2E32");
        p.head = QStringLiteral("#2C2E32");
    }
    p.primaryFg = QStringLiteral("#1B1C1F");
    p.danger = QStringLiteral("#F08A80");
    p.dangerFg = QStringLiteral("#1B1C1F");
    p.success = QStringLiteral("#7CCB98");
    p.error = QStringLiteral("#F08A80");
    p.warning = QStringLiteral("#F5C77E");
    p.selectionFg = p.text;
    p.infoBg = QStringLiteral("#2E2420");
    p.conflictBg = QStringLiteral("#3A2124");
    p.addBg = QStringLiteral("#1D3326");
    p.addFg = QStringLiteral("#7CCB98");
    p.delBg = QStringLiteral("#3A2124");
    p.delFg = QStringLiteral("#F08A80");
    p.modBg = QStringLiteral("#2E2A1F");
    p.modFg = QStringLiteral("#F5C77E");
    return p;
}

QString gitUiStyleSheet(const GitUiPalette &p) {
    QString s = QStringLiteral(R"(
QWidget { color: %TEXT%; }
QDialog, QWidget#gitTool, QWidget#gitPage { background: %BG%; }
QFrame#gitHeader, QFrame#gitBar { background: %PANEL%; border: none; border-bottom: 1px solid %BORDER%; }
QFrame#gitCard { background: %CARD%; border: 1px solid %BORDER%; border-radius: 6px; }
QFrame#gitBanner { background: %CONFLICT%; border: 1px solid %DANGER%; border-radius: 6px; }
QFrame#gitInfo { background: %INFO%; border: 1px solid %BORDER%; border-radius: 6px; }
QLabel { background: transparent; }
QLabel[muted="true"] { color: %MUTED%; }
QLabel[heading="true"] { font-weight: 600; color: %MUTED%; }
QLabel[warn="true"] { color: %DANGER%; }
QLabel#gitChip { background: %CARD%; border: 1px solid %BORDER%; border-radius: 10px; padding: 2px 8px; }
QPushButton, QToolButton { background: %BTN%; color: %TEXT%; border: 1px solid %BTNBORDER%;
    border-radius: 5px; padding: 4px 10px; }
QToolButton { padding: 3px 6px; }
QPushButton:hover, QToolButton:hover { background: %BTNHOVER%; }
QPushButton:pressed, QToolButton:pressed { background: %BORDER%; }
QPushButton:disabled, QToolButton:disabled { color: %MUTED%; }
QPushButton:checked, QToolButton:checked { background: %SELECTION%; border-color: %PRIMARY%; }
QPushButton:focus, QToolButton:focus { border-color: %PRIMARY%; }
QPushButton[role="primary"] { background: %PRIMARY%; color: %PRIMARYFG%; border-color: %PRIMARY%; font-weight: 600; }
QPushButton[role="primary"]:hover { background: %PRIMARYHOVER%; }
QPushButton[role="primary"]:disabled { background: %BTN%; color: %MUTED%; border-color: %BTNBORDER%; }
QPushButton[role="danger"] { color: %DANGER%; border-color: %DANGER%; }
QPushButton[role="dangerSolid"] { background: %DANGER%; color: %DANGERFG%; border-color: %DANGER%; font-weight: 600; }
QPushButton[role="danger"]:disabled { color: %MUTED%; border-color: %BTNBORDER%; }
QPushButton[role="dangerSolid"]:disabled { background: %BTN%; color: %MUTED%; border-color: %BTNBORDER%; }
QPushButton[role="link"] { background: transparent; border: none; color: %PRIMARYTEXT%; padding: 2px 4px; text-align: left; }
QPushButton[role="link"]:hover { text-decoration: underline; }
QLineEdit, QPlainTextEdit, QTextEdit, QTextBrowser, QComboBox { background: %INPUT%; color: %TEXT%;
    border: 1px solid %BORDER%; border-radius: 4px; padding: 3px 5px;
    selection-background-color: %PRIMARY%; selection-color: %PRIMARYFG%; }
QLineEdit:focus, QPlainTextEdit:focus, QComboBox:focus { border-color: %PRIMARY%; }
QComboBox QAbstractItemView { background: %CARD%; color: %TEXT%; selection-background-color: %SELECTION%; }
QTreeView, QListView, QTableView { background: %CARD%; color: %TEXT%; border: 1px solid %BORDER%;
    alternate-background-color: %HOVER%; selection-background-color: %SELECTION%;
    selection-color: %SELECTIONFG%; outline: 0; }
QTreeView::item:hover, QListView::item:hover { background: %HOVER%; }
QTreeView::item:selected, QListView::item:selected { background: %SELECTION%; color: %SELECTIONFG%; }
QHeaderView::section { background: %PANEL%; color: %MUTED%; border: none;
    border-bottom: 1px solid %BORDER%; padding: 4px 6px; }
QTabWidget::pane { border: none; border-top: 1px solid %BORDER%; }
QTabBar::tab { background: transparent; color: %MUTED%; padding: 5px 12px; border: none;
    border-bottom: 2px solid transparent; }
QTabBar::tab:selected { color: %TEXT%; border-bottom: 2px solid %PRIMARY%; }
QTabBar::tab:hover { color: %TEXT%; }
QSplitter::handle { background: %BORDER%; }
QSplitter::handle:horizontal { width: 1px; }
QSplitter::handle:vertical { height: 1px; }
QCheckBox, QRadioButton { background: transparent; color: %TEXT%; spacing: 6px; }
QCheckBox::indicator, QTreeView::indicator, QListView::indicator { width: 13px; height: 13px;
    border: 1px solid %MUTED%; border-radius: 3px; background: %INPUT%; }
QCheckBox::indicator:checked, QTreeView::indicator:checked, QListView::indicator:checked {
    background: %PRIMARY%; border-color: %PRIMARY%; }
QCheckBox::indicator:disabled { border-color: %BORDER%; }
QRadioButton::indicator { width: 12px; height: 12px; border: 1px solid %MUTED%;
    border-radius: 7px; background: %INPUT%; }
QRadioButton::indicator:checked { background: %PRIMARY%; border-color: %PRIMARY%; }
QProgressBar { background: %INPUT%; border: 1px solid %BORDER%; border-radius: 4px; height: 8px; text-align: center; }
QProgressBar::chunk { background: %PRIMARY%; border-radius: 3px; }
QMenu { background: %CARD%; color: %TEXT%; border: 1px solid %BORDER%; padding: 4px; }
QMenu::item { padding: 5px 22px 5px 14px; border-radius: 3px; }
QMenu::item:selected { background: %SELECTION%; color: %SELECTIONFG%; }
QMenu::item:disabled { color: %MUTED%; }
QMenu::separator { height: 1px; background: %BORDER%; margin: 4px 6px; }
QScrollArea { background: transparent; border: none; }
)");
    const QList<QPair<const char *, QString>> vars = {
        {"%TEXT%", p.text},           {"%BG%", p.bg},
        {"%PANEL%", p.panel},         {"%CARD%", p.card},
        {"%BORDER%", p.border},       {"%MUTED%", p.muted},
        {"%INPUT%", p.input},         {"%BTN%", p.btnBg},
        {"%BTNHOVER%", p.btnHover},   {"%BTNBORDER%", p.btnBorder},
        {"%PRIMARYFG%", p.primaryFg}, {"%PRIMARYHOVER%", p.primaryHover},
        {"%PRIMARYTEXT%", p.primaryText},
        {"%PRIMARY%", p.primary},     {"%DANGERFG%", p.dangerFg},
        {"%DANGER%", p.danger},       {"%SELECTIONFG%", p.selectionFg},
        {"%SELECTION%", p.selection}, {"%HOVER%", p.hover},
        {"%INFO%", p.infoBg},         {"%CONFLICT%", p.conflictBg},
    };
    for (const auto &v : vars)
        s.replace(QLatin1String(v.first), v.second);
    return s;
}

QPalette gitUiQPalette(const GitUiPalette &p, const QPalette &base) {
    QPalette pal(base);
    pal.setColor(QPalette::Window, QColor(p.bg));
    pal.setColor(QPalette::WindowText, QColor(p.text));
    pal.setColor(QPalette::Base, QColor(p.card));
    pal.setColor(QPalette::AlternateBase, QColor(p.hover));
    pal.setColor(QPalette::Text, QColor(p.text));
    pal.setColor(QPalette::Button, QColor(p.btnBg));
    pal.setColor(QPalette::ButtonText, QColor(p.text));
    pal.setColor(QPalette::Highlight, QColor(p.selection));
    pal.setColor(QPalette::HighlightedText, QColor(p.selectionFg));
    pal.setColor(QPalette::PlaceholderText, QColor(p.muted));
    pal.setColor(QPalette::ToolTipBase, QColor(p.card));
    pal.setColor(QPalette::ToolTipText, QColor(p.text));
    pal.setColor(QPalette::Disabled, QPalette::Text, QColor(p.muted));
    pal.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(p.muted));
    pal.setColor(QPalette::Disabled, QPalette::WindowText, QColor(p.muted));
    return pal;
}

void gitUiStyle(QWidget *w) {
    const GitUiPalette p = gitUiPalette();
    w->setPalette(gitUiQPalette(p, w->palette()));
    w->setStyleSheet(gitUiStyleSheet(p));
}

// ── Rows and dialogs that keep their texts whole ───────────────────────

GitFlowLayout::GitFlowLayout(QWidget *parent, int hSpacing, int vSpacing)
    : QLayout(parent), m_h(hSpacing), m_v(vSpacing) {
    setContentsMargins(0, 0, 0, 0);
}

GitFlowLayout::~GitFlowLayout() {
    while (QLayoutItem *it = takeAt(0))
        delete it;
}

void GitFlowLayout::addItem(QLayoutItem *item) {
    m_items.append(item);
}

int GitFlowLayout::count() const {
    return m_items.size();
}

QLayoutItem *GitFlowLayout::itemAt(int index) const {
    return m_items.value(index);
}

QLayoutItem *GitFlowLayout::takeAt(int index) {
    return index >= 0 && index < m_items.size() ? m_items.takeAt(index) : nullptr;
}

Qt::Orientations GitFlowLayout::expandingDirections() const {
    return {};
}

bool GitFlowLayout::hasHeightForWidth() const {
    return true;
}

int GitFlowLayout::heightForWidth(int width) const {
    return arrange(QRect(0, 0, width, 0), false);
}

QSize GitFlowLayout::minimumSize() const {
    QSize s;
    for (QLayoutItem *it : m_items)
        if (!it->isEmpty()) // items keep their size hint; lines wrap instead
            s = s.expandedTo(it->sizeHint().expandedTo(it->minimumSize()));
    const QMargins m = contentsMargins();
    return s + QSize(m.left() + m.right(), m.top() + m.bottom());
}

QSize GitFlowLayout::sizeHint() const {
    int w = 0, h = 0;
    for (QLayoutItem *it : m_items) {
        if (it->isEmpty())
            continue;
        w += (w ? m_h : 0) + it->sizeHint().width();
        h = qMax(h, it->sizeHint().height());
    }
    const QMargins m = contentsMargins();
    return QSize(w + m.left() + m.right(), h + m.top() + m.bottom());
}

void GitFlowLayout::setGeometry(const QRect &rect) {
    QLayout::setGeometry(rect);
    arrange(rect, true);
}

int GitFlowLayout::arrange(const QRect &rect, bool apply) const {
    const QRect r = rect.marginsRemoved(contentsMargins());
    QList<QLayoutItem *> shown;
    for (QLayoutItem *it : m_items)
        if (!it->isEmpty())
            shown << it;
    int y = r.y(), i = 0;
    while (i < shown.size()) {
        // One line: as many as fit (at least one).
        int used = shown.at(i)->sizeHint().width(), j = i + 1;
        while (j < shown.size() && used + m_h + shown.at(j)->sizeHint().width() <= r.width())
            used += m_h + shown.at(j++)->sizeHint().width();
        int lineH = 0, grow = 0;
        for (int k = i; k < j; ++k) {
            lineH = qMax(lineH, shown.at(k)->sizeHint().height());
            if (shown.at(k)->expandingDirections() & Qt::Horizontal)
                ++grow;
        }
        if (apply) {
            const int spare = qMax(0, r.width() - used);
            int x = r.x(), given = 0;
            for (int k = i; k < j; ++k) {
                QLayoutItem *it = shown.at(k);
                int w = it->sizeHint().width();
                if (grow && (it->expandingDirections() & Qt::Horizontal)) {
                    const int extra = spare / grow + (given < spare % grow ? 1 : 0);
                    ++given;
                    w += extra;
                }
                w = qMin(w, r.width());
                it->setGeometry(QRect(x, y + (lineH - it->sizeHint().height()) / 2, w,
                                      it->sizeHint().height()));
                x += w + m_h;
            }
        }
        y += lineH + m_v;
        i = j;
    }
    return shown.isEmpty() ? 0 : y - m_v - r.y() + contentsMargins().top() +
                                     contentsMargins().bottom();
}

GitOverflowRow::GitOverflowRow(QWidget *row, QList<QWidget *> optional,
                               QList<QAbstractButton *> fold, QToolButton *more)
    : QObject(row), m_row(row), m_optional(std::move(optional)), m_fold(std::move(fold)),
      m_more(more) {
    if (m_more) {
        m_more->setPopupMode(QToolButton::InstantPopup);
        auto *menu = new QMenu(m_more);
        m_more->setMenu(menu);
        m_more->hide();
        connect(menu, &QMenu::aboutToShow, this, [this, menu]() {
            menu->clear();
            for (QAbstractButton *b : folded()) {
                QAction *a = menu->addAction(b->text());
                a->setToolTip(b->toolTip());
                a->setEnabled(b->isEnabled());
                a->setCheckable(b->isCheckable());
                a->setChecked(b->isChecked());
                QPointer<QAbstractButton> pb(b);
                connect(a, &QAction::triggered, b, [pb]() {
                    if (pb)
                        pb->click();
                });
            }
        });
        menu->setToolTipsVisible(true);
    }
    row->installEventFilter(this);
}

QList<QAbstractButton *> GitOverflowRow::folded() const {
    QList<QAbstractButton *> out;
    for (QAbstractButton *b : m_fold)
        if (m_hidden.contains(b))
            out << b;
    return out;
}

bool GitOverflowRow::eventFilter(QObject *watched, QEvent *event) {
    if (watched == m_row && !m_busy &&
        (event->type() == QEvent::Resize || event->type() == QEvent::LayoutRequest ||
         event->type() == QEvent::Show))
        refit();
    return QObject::eventFilter(watched, event);
}

void GitOverflowRow::refit() {
    auto *l = qobject_cast<QBoxLayout *>(m_row->layout());
    if (!l || m_busy || !m_row->isVisible())
        return;
    m_busy = true;
    const int spacing = qMax(0, l->spacing());
    const QMargins mg = l->contentsMargins();
    const int room = m_row->width() - mg.left() - mg.right();
    QSet<QWidget *> hide;
    bool foldsAny = false;
    // The width the row needs with `hide` hidden. Size hints do not depend
    // on whether a widget is shown.
    auto need = [&]() {
        int w = 0, n = 0;
        for (int i = 0; i < l->count(); ++i) {
            QLayoutItem *it = l->itemAt(i);
            QWidget *wd = it->widget();
            if (!wd) {
                if (it->spacerItem())
                    w += it->spacerItem()->sizeHint().width();
                continue;
            }
            const bool mine = m_optional.contains(wd) ||
                              m_fold.contains(qobject_cast<QAbstractButton *>(wd));
            if (wd == m_more ? !foldsAny : (mine ? hide.contains(wd) : wd->isHidden()))
                continue;
            w += qMax(wd->sizeHint().width(), wd->minimumSizeHint().width());
            ++n;
        }
        return w + spacing * qMax(0, n - 1);
    };
    for (int i = m_fold.size() - 1; i >= 0 && need() > room; --i) {
        hide.insert(m_fold.at(i));
        foldsAny = true;
    }
    for (QWidget *w : qAsConst(m_optional))
        if (need() > room)
            hide.insert(w);
    for (QWidget *w : qAsConst(m_optional))
        w->setVisible(!hide.contains(w));
    m_hidden.clear();
    for (QAbstractButton *b : qAsConst(m_fold)) {
        b->setVisible(!hide.contains(b));
        if (hide.contains(b))
            m_hidden.insert(b);
    }
    if (m_more)
        m_more->setVisible(foldsAny);
    m_busy = false;
}

namespace {

class DialogFitter : public QObject {
  public:
    explicit DialogFitter(QDialog *d) : QObject(d), m_d(d) {
        d->installEventFilter(this);
    }

  protected:
    bool eventFilter(QObject *watched, QEvent *event) override {
        if (watched == m_d && (event->type() == QEvent::LayoutRequest ||
                               event->type() == QEvent::Show || event->type() == QEvent::Resize))
            schedule();
        return QObject::eventFilter(watched, event);
    }

  private:
    void schedule() {
        if (m_queued)
            return;
        m_queued = true;
        QTimer::singleShot(0, this, [this]() {
            m_queued = false;
            fit();
        });
    }
    void fit() {
        QLayout *l = m_d->layout();
        if (!l || !m_d->isVisible())
            return;
        l->activate();
        const int w = m_d->width();
        int want = l->hasHeightForWidth() ? l->totalHeightForWidth(w) : l->totalSizeHint().height();
        want = qMax(want, l->totalMinimumSize().height());
        // A list or text box takes any extra height; only grow then.
        bool stretches = false;
        for (QAbstractScrollArea *a : m_d->findChildren<QAbstractScrollArea *>())
            stretches = stretches || a->isVisible();
        // A minimum above the layout's own is the dialog's choice (a list
        // that wants room); keep it. The layout's own follows the contents.
        if (m_baseMin < 0)
            m_baseMin = m_d->minimumHeight() > l->totalMinimumSize().height() + 1
                            ? m_d->minimumHeight()
                            : 0;
        want = qMax(want, m_baseMin);
        m_d->setMinimumHeight(want);
        if (m_d->height() < want || (!stretches && m_d->height() > want))
            m_d->resize(w, want);
    }
    QDialog *m_d;
    bool m_queued = false;
    int m_baseMin = -1; // the dialog's own minimum height, if it set one
};

} // namespace

void gitKeepFitted(QDialog *d) {
    if (d && !d->findChild<DialogFitter *>(QString(), Qt::FindDirectChildrenOnly))
        new DialogFitter(d);
}

namespace {

// The confirmation word: the one shown (in the interface language), or the
// English one, which every keyboard can type without an input method.
// Spaces don't count: "실행 취소" and "실행취소" are the same word.
bool typedWordMatches(const QString &typed, const QString &word, const QString &english) {
    auto plain = [](const QString &x) {
        QString out = x.normalized(QString::NormalizationForm_C);
        out.remove(QRegularExpression(QStringLiteral("\\s+")));
        return out;
    };
    const QString t = plain(typed);
    return (!word.isEmpty() && t.compare(plain(word), Qt::CaseInsensitive) == 0) ||
           t.compare(english, Qt::CaseInsensitive) == 0;
}

QPushButton *makeButton(const QString &text, const QString &role = QString()) {
    auto *b = new QPushButton(text);
    if (!role.isEmpty())
        b->setProperty("role", role);
    b->setAutoDefault(false);
    return b;
}

// Cancel: every button says what it does when hovered, and Cancel always
// means this.
QPushButton *makeCancel(const QString &text) {
    QPushButton *b = makeButton(text);
    b->setToolTip(QCoreApplication::translate("GitDialogs",
                                               "Close this without changing anything."));
    return b;
}

QLabel *mutedLabel(const QString &text) {
    auto *l = new QLabel(text);
    l->setProperty("muted", true);
    l->setWordWrap(true);
    return l;
}

void prepare(QDialog *d, const QString &title) {
    d->setWindowTitle(title);
    d->setAttribute(Qt::WA_DeleteOnClose);
    d->setWindowModality(Qt::WindowModal);
    gitUiStyle(d);
    gitKeepFitted(d);
}

void repolish(QWidget *w) {
    w->style()->unpolish(w);
    w->style()->polish(w);
}

// Enter presses `primary`; a button that has focus (Cancel too) takes Enter
// itself instead of passing it on to `primary`.
void enterPresses(QDialog *d, QPushButton *primary) {
    for (QPushButton *b : d->findChildren<QPushButton *>())
        b->setAutoDefault(true);
    primary->setDefault(true);
}

} // namespace

// ── Confirm ────────────────────────────────────────────────────────────

GitConfirmDialog::GitConfirmDialog(QWidget *parent, const QString &title, const QString &text,
                                   const QString &okLabel, bool dangerous)
    : QDialog(parent) {
    setObjectName(QStringLiteral("gitConfirmDialog"));
    prepare(this, title);
    auto *lay = new QVBoxLayout(this);
    auto *row = new QHBoxLayout;
    auto *icon = new QLabel;
    icon->setPixmap(style()
                        ->standardIcon(dangerous ? QStyle::SP_MessageBoxWarning
                                                 : QStyle::SP_MessageBoxQuestion)
                        .pixmap(32, 32));
    icon->setAlignment(Qt::AlignTop);
    row->addWidget(icon);
    auto *msg = new QLabel(text);
    msg->setObjectName(QStringLiteral("confirmText"));
    msg->setWordWrap(true);
    msg->setTextInteractionFlags(Qt::TextSelectableByMouse);
    msg->setMinimumWidth(360);
    row->addWidget(msg, 1);
    lay->addLayout(row);
    if (dangerous) {
        // Nothing dangerous happens on a stray click or Enter: the word
        // has to be typed first.
        m_word = tr("delete");
        auto *ask = new QLabel(tr("Type %1 to go ahead:").arg(QStringLiteral("<b>%1</b>").arg(m_word.toHtmlEscaped())));
        ask->setObjectName(QStringLiteral("confirmTypeLabel"));
        ask->setTextFormat(Qt::RichText);
        m_type = new QLineEdit;
        m_type->setObjectName(QStringLiteral("confirmType"));
        m_type->setAccessibleName(tr("Type %1 to go ahead").arg(m_word));
        m_type->setToolTip(tr("This cannot be taken back with one click, so it asks for a "
                              "word first."));
        ask->setBuddy(m_type);
        lay->addWidget(ask);
        lay->addWidget(m_type);
    }
    auto *buttons = new QHBoxLayout;
    buttons->addStretch();
    auto *cancel = makeCancel(tr("Cancel"));
    cancel->setObjectName(QStringLiteral("confirmCancel"));
    auto *ok = makeButton(okLabel, dangerous ? QStringLiteral("dangerSolid")
                                             : QStringLiteral("primary"));
    ok->setObjectName(QStringLiteral("confirmOk"));
    buttons->addWidget(cancel);
    buttons->addWidget(ok);
    lay->addLayout(buttons);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(ok, &QPushButton::clicked, this, &QDialog::accept);
    if (m_type) {
        ok->setEnabled(false);
        ok->setToolTip(tr("Type %1 above first.").arg(m_word));
        connect(m_type, &QLineEdit::textChanged, this, [this, ok](const QString &t) {
            ok->setEnabled(typedWordMatches(t, m_word, QStringLiteral("delete")));
        });
    }
    cancel->setFocus();
    enterPresses(this, dangerous ? cancel : ok);
}

void GitConfirmDialog::typeWord() {
    if (m_type)
        m_type->setText(m_word);
}

// ── Trust this server? ─────────────────────────────────────────────────

GitTrustHostDialog::GitTrustHostDialog(QWidget *parent, const GitSsh::HostScan &scan)
    : QDialog(parent) {
    setObjectName(QStringLiteral("gitTrustHostDialog"));
    prepare(this, tr("Trust this server?"));
    setMinimumWidth(520);
    auto *lay = new QVBoxLayout(this);
    const QString where = scan.port == 22 ? scan.host
                                          : QStringLiteral("%1 (port %2)").arg(scan.host).arg(scan.port);
    auto *intro = new QLabel(
        scan.keys.isEmpty()
            ? tr("This computer hasn't connected to <b>%1</b> before, and its key couldn't "
                 "be read.").arg(where.toHtmlEscaped())
            : tr("This computer hasn't connected to <b>%1</b> before. ssh only signs in to a "
                 "server you have said you trust. The server identifies itself with:")
                  .arg(where.toHtmlEscaped()));
    intro->setObjectName(QStringLiteral("trustIntro"));
    intro->setTextFormat(Qt::RichText);
    intro->setWordWrap(true);
    lay->addWidget(intro);
    QFont mono = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    for (const GitSsh::HostKey &k : scan.keys) {
        QString type = k.type;
        if (type == QLatin1String("ssh-ed25519"))
            type = QStringLiteral("ED25519");
        else if (type == QLatin1String("ssh-rsa"))
            type = QStringLiteral("RSA");
        else if (type.startsWith(QLatin1String("ecdsa-")))
            type = QStringLiteral("ECDSA");
        auto *fp = new QLabel(QStringLiteral("%1  %2").arg(type, k.fingerprint));
        fp->setObjectName(QStringLiteral("trustFingerprint"));
        fp->setFont(mono);
        fp->setTextInteractionFlags(Qt::TextSelectableByMouse);
        fp->setToolTip(tr("The server key's fingerprint. Select it to copy."));
        // Never cut: a fingerprint is compared character by character.
        fp->setMinimumWidth(fp->sizeHint().width());
        lay->addWidget(fp);
    }
    auto *verdict = new QLabel;
    verdict->setObjectName(QStringLiteral("trustVerdict"));
    verdict->setWordWrap(true);
    if (!scan.error.isEmpty()) {
        verdict->setText(scan.error + QLatin1Char(' ') +
                         tr("You can also accept it from a terminal: ssh -T git@%1")
                             .arg(scan.host));
        verdict->setProperty("warn", true);
    } else if (scan.contradictsPublished) {
        verdict->setText(tr("This is NOT the key %1 publishes. Something between you and the "
                            "server may be answering in its place. Don't go on from this "
                            "network.")
                             .arg(scan.host));
        verdict->setProperty("warn", true);
    } else if (!scan.publishedBy.isEmpty()) {
        verdict->setText(tr("This matches the key %1 publishes.").arg(scan.publishedBy));
        verdict->setProperty("ok", true);
        m_canTrust = true;
    } else {
        verdict->setText(tr("Compare it with the fingerprint the server's owner publishes "
                            "(hosts list theirs in their SSH help) before you trust it."));
        verdict->setProperty("muted", true);
        m_canTrust = true;
    }
    lay->addWidget(verdict);
    if (m_canTrust)
        lay->addWidget(mutedLabel(tr("Trusting it adds the server to this computer's list of "
                                     "known servers (known_hosts). Then your key's passphrase "
                                     "is asked for, if it has one.")));
    auto *buttons = new QHBoxLayout;
    buttons->addStretch();
    auto *cancel = makeCancel(tr("Cancel"));
    cancel->setObjectName(QStringLiteral("trustCancel"));
    cancel->setToolTip(tr("Don't connect. Nothing is changed."));
    auto *ok = makeButton(tr("Trust and continue"), QStringLiteral("primary"));
    ok->setObjectName(QStringLiteral("trustOk"));
    ok->setEnabled(m_canTrust);
    ok->setToolTip(m_canTrust ? tr("Remember this server and go on with what you started.")
                              : tr("There is no key that can be trusted."));
    buttons->addWidget(cancel);
    buttons->addWidget(ok);
    lay->addLayout(buttons);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(ok, &QPushButton::clicked, this, &QDialog::accept);
    cancel->setFocus();
    enterPresses(this, cancel);
}

// ── One line of text ───────────────────────────────────────────────────

GitTextDialog::GitTextDialog(QWidget *parent, const QString &title, const QString &label,
                             const QString &initial)
    : QDialog(parent) {
    setObjectName(QStringLiteral("gitTextDialog"));
    prepare(this, title);
    auto *lay = new QVBoxLayout(this);
    auto *l = new QLabel(label);
    lay->addWidget(l);
    m_edit = new QLineEdit(initial);
    m_edit->setObjectName(QStringLiteral("textValue"));
    m_edit->setMinimumWidth(320);
    l->setBuddy(m_edit);
    lay->addWidget(m_edit);
    auto *buttons = new QHBoxLayout;
    buttons->addStretch();
    auto *cancel = makeCancel(tr("Cancel"));
    auto *ok = makeButton(tr("OK"), QStringLiteral("primary"));
    ok->setObjectName(QStringLiteral("textOk"));
    ok->setToolTip(tr("Use what you typed above."));
    ok->setDefault(true);
    buttons->addWidget(cancel);
    buttons->addWidget(ok);
    lay->addLayout(buttons);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(ok, &QPushButton::clicked, this, [this]() {
        if (!value().isEmpty())
            accept();
    });
    m_edit->selectAll();
    enterPresses(this, ok);
}

QString GitTextDialog::value() const {
    return m_edit->text().trimmed();
}

// ── SSH keys ───────────────────────────────────────────────────────────

namespace {
QString keySummary(const GitSsh::KeyInfo &k) {
    QStringList bits;
    if (!k.type.isEmpty())
        bits << k.type;
    if (!k.fingerprint.isEmpty())
        bits << k.fingerprint;
    return bits.join(QStringLiteral(" \u00B7 "));
}
} // namespace

GitSshKeyPicker::GitSshKeyPicker(QWidget *parent) : QWidget(parent) {
    setObjectName(QStringLiteral("sshKeyPicker"));
    auto *col = new QVBoxLayout(this);
    col->setContentsMargins(0, 0, 0, 0);
    auto *row = new QHBoxLayout;
    auto *label = new QLabel(tr("SSH key:"));
    row->addWidget(label);
    m_combo = new QComboBox;
    m_combo->setObjectName(QStringLiteral("sshKeyChoice"));
    m_combo->setAccessibleName(tr("SSH key"));
    m_combo->setToolTip(tr("The private key git signs in with. The list shows every key in "
                           "%1; Browse picks one from anywhere else.")
                            .arg(QDir::toNativeSeparators(GitSsh::defaultKeyDir())));
    m_combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_combo->setMinimumContentsLength(28);
    label->setBuddy(m_combo);
    row->addWidget(m_combo, 1);
    auto *browse = makeButton(tr("Browse..."));
    browse->setObjectName(QStringLiteral("sshKeyBrowse"));
    browse->setToolTip(tr("Choose a private key file from anywhere on this computer."));
    row->addWidget(browse);
    col->addLayout(row);
    m_details = new QLabel;
    m_details->setObjectName(QStringLiteral("sshKeyInUse"));
    m_details->setWordWrap(true);
    m_details->setProperty("muted", true);
    m_details->setTextInteractionFlags(Qt::TextSelectableByMouse);
    col->addWidget(m_details);
    auto *fixRow = new QHBoxLayout;
    m_fixBtn = makeButton(tr("Make it private"));
    m_fixBtn->setObjectName(QStringLiteral("sshKeyMakePrivate"));
    m_fixBtn->setToolTip(tr("Lets only you read the key file (chmod 600). ssh refuses a key "
                            "that other people on this computer can read."));
    m_fixBtn->hide();
    fixRow->addWidget(m_fixBtn);
    fixRow->addStretch();
    col->addLayout(fixRow);
    connect(m_fixBtn, &QPushButton::clicked, this, [this]() {
        const QString path = keyPath();
        if (path.isEmpty())
            return;
        if (!GitSsh::makePrivate(path))
            m_error = tr("This folder doesn't keep file permissions (a USB stick or a shared "
                         "drive?). Copy the key into %1 or another folder of yours, then "
                         "choose it there.")
                          .arg(QDir::toNativeSeparators(GitSsh::defaultKeyDir()));
        updateDetails();
        emit changed();
    });
    connect(browse, &QPushButton::clicked, this, &GitSshKeyPicker::browse);
    connect(m_combo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
        m_error.clear();
        updateDetails();
        emit changed();
    });
    refill(QString());
}

QString GitSshKeyPicker::keyPath() const {
    return m_combo->currentData().toString();
}

void GitSshKeyPicker::setKeyPath(const QString &path) {
    refill(path);
}

void GitSshKeyPicker::refill(const QString &select) {
    const QSignalBlocker block(m_combo);
    m_combo->clear();
    m_combo->addItem(tr("Let ssh choose (ssh-agent, ~/.ssh/config, the usual key files)"),
                     QString());
    QStringList paths;
    for (const GitSsh::KeyInfo &k : GitSsh::keysIn(GitSsh::defaultKeyDir())) {
        QString text = QFileInfo(k.path).fileName();
        if (!k.type.isEmpty())
            text += QStringLiteral(" \u2014 ") + k.type;
        if (k.encrypted)
            text += QStringLiteral(" \u00B7 ") + tr("passphrase");
        m_combo->addItem(text, k.path);
        paths << QFileInfo(k.path).absoluteFilePath();
    }
    int index = 0;
    if (!select.isEmpty()) {
        const QString abs = QFileInfo(select).absoluteFilePath();
        index = paths.indexOf(abs) + 1;
        if (index == 0) {
            const GitSsh::KeyInfo k = GitSsh::inspect(select);
            QString text = QDir::toNativeSeparators(select);
            if (k.encrypted)
                text += QStringLiteral(" \u00B7 ") + tr("passphrase");
            m_combo->addItem(text, select);
            index = m_combo->count() - 1;
        }
    }
    m_combo->setCurrentIndex(index);
    updateDetails();
}

void GitSshKeyPicker::browse() {
    QString file = QFileDialog::getOpenFileName(this, tr("Choose your SSH private key"),
                                                GitSsh::defaultKeyDir());
    if (file.isEmpty())
        return;
    if (file.endsWith(QLatin1String(".pub"))) {
        const QString priv = file.left(file.size() - 4);
        if (!QFileInfo(priv).isFile()) {
            m_error = tr("%1 is the public half. Choose the private key file next to it (the "
                         "same name without .pub).")
                          .arg(QDir::toNativeSeparators(file));
            updateDetails();
            return;
        }
        file = priv;
    }
    if (!GitSsh::inspect(file).isPrivateKey) {
        m_error = tr("%1 isn't an SSH private key.").arg(QDir::toNativeSeparators(file));
        updateDetails();
        return;
    }
    m_error.clear();
    refill(file);
    emit changed();
}

QString GitSshKeyPicker::publicLine() const {
    const QString path = keyPath();
    if (!path.isEmpty())
        return GitSsh::inspect(path).publicLine;
    const QDir dir(GitSsh::defaultKeyDir());
    for (const char *name : {"id_ed25519", "id_ecdsa", "id_rsa"}) {
        const GitSsh::KeyInfo k = GitSsh::inspect(dir.filePath(QLatin1String(name)));
        if (!k.publicLine.isEmpty())
            return k.publicLine;
        QFile pub(dir.filePath(QLatin1String(name) + QStringLiteral(".pub")));
        if (pub.open(QIODevice::ReadOnly))
            return QString::fromUtf8(pub.readAll()).trimmed();
    }
    return QString();
}

void GitSshKeyPicker::updateDetails() {
    const GitUiPalette p = gitUiPalette();
    m_fixBtn->hide();
    if (!m_error.isEmpty()) {
        m_details->setStyleSheet(QStringLiteral("color: %1;").arg(p.error));
        m_details->setText(m_error);
        return;
    }
    m_details->setStyleSheet(QString());
    const QString path = keyPath();
    if (path.isEmpty()) {
        QStringList found;
        const QDir dir(GitSsh::defaultKeyDir());
        for (const QString &name : GitSsh::defaultKeyNames())
            if (QFileInfo(dir.filePath(name)).isFile())
                found << name;
        m_details->setText(
            found.isEmpty()
                ? tr("No usual key file (id_ed25519, id_rsa...) in %1. Choose your key above, "
                     "or create one with Key Gen.")
                      .arg(QDir::toNativeSeparators(GitSsh::defaultKeyDir()))
                : tr("ssh tries the keys in ssh-agent, then %1.").arg(found.join(QStringLiteral(", "))));
        return;
    }
    const GitSsh::KeyInfo k = GitSsh::inspect(path);
    QString text = QDir::toNativeSeparators(path);
    const QString summary = keySummary(k);
    if (!summary.isEmpty())
        text += QStringLiteral("\n") + summary;
    text += QStringLiteral("\n") +
            (k.encrypted ? tr("Locked with a passphrase: Notepatra asks for it when it connects.")
                         : tr("No passphrase."));
    if (k.tooOpen) {
        text += QStringLiteral("\n") + tr("Other people on this computer can read this key "
                                          "file, so ssh won't use it. Make it private first.");
        m_details->setStyleSheet(QStringLiteral("color: %1;").arg(p.warning));
        m_fixBtn->show();
    }
    m_details->setText(text);
}

GitPassphraseDialog::GitPassphraseDialog(QWidget *parent,
                                         std::shared_ptr<GitAskpassPrompt> prompt)
    : QDialog(parent), m_prompt(std::move(prompt)) {
    setObjectName(QStringLiteral("gitPassphraseDialog"));
    prepare(this, tr("Unlock SSH key"));
    const GitAskpassRequest &req = m_prompt->request;
    const GitSsh::KeyInfo key = GitSsh::inspect(req.keyPath);
    m_checkable = key.opensshFormat;
    auto *lay = new QVBoxLayout(this);
    auto *intro = new QLabel(
        req.purpose.isEmpty()
            ? tr("Your SSH key is locked with a passphrase. Type it so git can sign in to the "
                 "server.")
            : tr("Your SSH key is locked with a passphrase. Type it so git can sign in to the "
                 "server (%1).")
                  .arg(req.purpose));
    intro->setTextFormat(Qt::PlainText);
    intro->setWordWrap(true);
    intro->setMinimumWidth(380);
    lay->addWidget(intro);
    QString keyText = QDir::toNativeSeparators(req.keyPath);
    const QString summary = keySummary(key);
    if (!summary.isEmpty())
        keyText += QStringLiteral("\n") + summary;
    auto *keyLabel = mutedLabel(keyText);
    keyLabel->setObjectName(QStringLiteral("passphraseKey"));
    keyLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    lay->addWidget(keyLabel);
    auto *row = new QHBoxLayout;
    auto *passLabel = new QLabel(tr("Passphrase:"));
    row->addWidget(passLabel);
    m_pass = new QLineEdit;
    m_pass->setObjectName(QStringLiteral("passphraseValue"));
    m_pass->setEchoMode(QLineEdit::Password);
    m_pass->setAccessibleName(tr("Passphrase"));
    passLabel->setBuddy(m_pass);
    row->addWidget(m_pass, 1);
    auto *show = new QCheckBox(tr("Show"));
    show->setObjectName(QStringLiteral("passphraseShow"));
    show->setToolTip(tr("Show the passphrase as you type it."));
    row->addWidget(show);
    lay->addLayout(row);
    m_remember = new QCheckBox(tr("Remember it until I quit Notepatra (kept in memory only, "
                                  "never saved)"));
    m_remember->setObjectName(QStringLiteral("passphraseRemember"));
    m_remember->setChecked(m_checkable);
    m_remember->setVisible(m_checkable);
    m_remember->setToolTip(tr("Fetch, Pull and Push won't ask again until you quit. Quitting "
                              "forgets it."));
    lay->addWidget(m_remember);
    if (!m_checkable)
        lay->addWidget(mutedLabel(tr("This key's older file format can't be checked here: if "
                                     "the passphrase is wrong, ssh asks again.")));
    m_error = new QLabel;
    m_error->setObjectName(QStringLiteral("passphraseError"));
    m_error->setWordWrap(true);
    m_error->setStyleSheet(QStringLiteral("color: %1;").arg(gitUiPalette().error));
    m_error->hide();
    lay->addWidget(m_error);
    auto *buttons = new QHBoxLayout;
    buttons->addStretch();
    auto *cancel = makeCancel(tr("Cancel"));
    cancel->setObjectName(QStringLiteral("passphraseCancel"));
    cancel->setToolTip(tr("Don't unlock the key: this connection fails."));
    auto *ok = makeButton(tr("Unlock"), QStringLiteral("primary"));
    ok->setObjectName(QStringLiteral("passphraseOk"));
    ok->setToolTip(tr("Check the passphrase and hand it to ssh for this connection."));
    buttons->addWidget(cancel);
    buttons->addWidget(ok);
    lay->addLayout(buttons);
    connect(show, &QCheckBox::toggled, this, [this](bool on) {
        m_pass->setEchoMode(on ? QLineEdit::Normal : QLineEdit::Password);
    });
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(ok, &QPushButton::clicked, this, &GitPassphraseDialog::unlock);
    connect(this, &QDialog::rejected, this, [this]() { m_prompt->refuse(); });
    QPointer<GitPassphraseDialog> self(this);
    m_prompt->onClosed = [self]() {
        if (self)
            self->reject();
    };
    m_pass->setFocus();
    enterPresses(this, ok);
}

GitPassphraseDialog::~GitPassphraseDialog() {
    m_prompt->onClosed = nullptr;
    m_prompt->refuse();
    if (m_pass)
        m_pass->clear();
}

void GitPassphraseDialog::unlock() {
    QByteArray pass = m_pass->text().toUtf8();
    auto showError = [this](const QString &text) {
        m_error->setText(text);
        m_error->show();
        m_pass->selectAll();
        m_pass->setFocus();
    };
    if (pass.isEmpty()) {
        showError(tr("Type the key's passphrase."));
        return;
    }
    int verdict = -1;
    QFile f(m_prompt->request.keyPath);
    if (m_checkable && f.size() <= 64 * 1024 && f.open(QIODevice::ReadOnly)) {
        QByteArray bytes = f.readAll();
        QApplication::setOverrideCursor(Qt::WaitCursor);
        verdict = RustCore::sshKeyUnlocks(bytes, pass);
        QApplication::restoreOverrideCursor();
        bytes.fill('\0');
    }
    if (verdict == 0) {
        pass.fill('\0');
        showError(tr("That passphrase doesn't unlock this key. Check it (Caps Lock?) and try "
                     "again."));
        return;
    }
    // Remembered even when the check couldn't tell (-1: a key type it can't
    // read): a wrong one only brings this dialog back on ssh's next ask.
    m_prompt->answer(pass, m_checkable && m_remember->isChecked());
    pass.fill('\0');
    m_pass->clear();
    accept();
}

void GitPassphraseDialog::install() {
    GitAskpass::setProvider([](std::shared_ptr<GitAskpassPrompt> prompt) {
        QWidget *parent = QApplication::activeModalWidget();
        if (!parent)
            parent = QApplication::activeWindow();
        if (!parent)
            for (QWidget *w : QApplication::topLevelWidgets())
                if (w->isVisible() && w->inherits("QMainWindow")) {
                    parent = w;
                    break;
                }
        auto *d = new GitPassphraseDialog(parent, std::move(prompt));
        d->open();
        d->raise();
        d->activateWindow();
    });
}

// ── HTTPS sign-in (Personal Access Token / password) ──────────────────

GitHttpAuthDialog::GitHttpAuthDialog(QWidget *parent, std::shared_ptr<GitHttpAuthPrompt> prompt)
    : QDialog(parent), m_prompt(std::move(prompt)) {
    setObjectName(QStringLiteral("gitHttpAuthDialog"));
    const GitHttpAuthRequest &req = m_prompt->request;
    const GitHost::Info hostInfo = GitHost::detect(req.url);
    const QString hostLabel = hostInfo.kind != GitHost::Kind::Server &&
                                      hostInfo.kind != GitHost::Kind::None
                                  ? GitHost::kindName(hostInfo.kind)
                                  : req.host;
    prepare(this, tr("Sign in to %1").arg(hostLabel.isEmpty() ? tr("Git server") : hostLabel));
    auto *lay = new QVBoxLayout(this);
    auto *intro = new QLabel(
        req.purpose.isEmpty()
            ? tr("Enter your user name and personal access token (or password) for %1.")
                  .arg(req.host)
            : tr("Enter your user name and personal access token (or password) for %1 (%2).")
                  .arg(req.host, req.purpose));
    intro->setTextFormat(Qt::PlainText);
    intro->setWordWrap(true);
    intro->setMinimumWidth(420);
    lay->addWidget(intro);

    auto *form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_user = new QLineEdit(req.userHint);
    m_user->setObjectName(QStringLiteral("httpAuthUser"));
    m_user->setAccessibleName(tr("User name"));
    const QString defUser = GitHost::defaultTokenUser(hostInfo);
    m_user->setPlaceholderText(tr("optional (%1)").arg(defUser));
    form->addRow(tr("User name:"), m_user);

    auto *tokRow = new QHBoxLayout;
    m_token = new QLineEdit;
    m_token->setObjectName(QStringLiteral("httpAuthToken"));
    m_token->setEchoMode(QLineEdit::Password);
    m_token->setAccessibleName(tr("Access token or password"));
    m_token->setPlaceholderText(tr("Personal access token or password"));
    tokRow->addWidget(m_token, 1);
    auto *show = new QCheckBox(tr("Show"));
    show->setObjectName(QStringLiteral("httpAuthShow"));
    show->setToolTip(tr("Show the token as you type it."));
    tokRow->addWidget(show);
    form->addRow(tr("Access token:"), tokRow);
    lay->addLayout(form);

    const QUrl tokenPage = GitHost::tokenPage(hostInfo);
    if (tokenPage.isValid()) {
        auto *linkRow = new QHBoxLayout;
        auto *btn = makeButton(
            tr("Open %1's Access Tokens page").arg(GitHost::kindName(hostInfo.kind)));
        btn->setObjectName(QStringLiteral("httpAuthTokenPage"));
        btn->setToolTip(tokenPage.toString());
        connect(btn, &QPushButton::clicked, this, [tokenPage]() {
            QDesktopServices::openUrl(tokenPage);
        });
        linkRow->addWidget(btn);
        linkRow->addStretch();
        lay->addLayout(linkRow);
    }

    m_rememberSession = new QCheckBox(
        tr("Remember it until I quit Notepatra (kept in memory only, never saved)"));
    m_rememberSession->setObjectName(QStringLiteral("httpAuthRemember"));
    m_rememberSession->setChecked(true);
    m_rememberSession->setToolTip(
        tr("Fetch, Pull and Push won't ask again until you quit. Quitting forgets it."));
    lay->addWidget(m_rememberSession);

    m_saveKeychain = new QCheckBox(tr("Save in this computer's keychain (git credential manager)"));
    m_saveKeychain->setObjectName(QStringLiteral("httpAuthSaveKeychain"));
    m_saveKeychain->setChecked(false);
    m_saveKeychain->setToolTip(
        tr("Hands the token to your system's git credential manager after sign-in succeeds. "
           "Notepatra never writes tokens to disk itself."));
    lay->addWidget(m_saveKeychain);

    m_error = new QLabel;
    m_error->setObjectName(QStringLiteral("httpAuthError"));
    m_error->setWordWrap(true);
    m_error->setStyleSheet(QStringLiteral("color: %1;").arg(gitUiPalette().error));
    m_error->hide();
    lay->addWidget(m_error);

    auto *buttons = new QHBoxLayout;
    buttons->addStretch();
    auto *cancel = makeCancel(tr("Cancel"));
    cancel->setObjectName(QStringLiteral("httpAuthCancel"));
    cancel->setToolTip(tr("Don't sign in: this connection fails."));
    auto *ok = makeButton(tr("Sign in"), QStringLiteral("primary"));
    ok->setObjectName(QStringLiteral("httpAuthOk"));
    ok->setToolTip(tr("Hand this user name and token to git for this connection."));
    buttons->addWidget(cancel);
    buttons->addWidget(ok);
    lay->addLayout(buttons);

    connect(show, &QCheckBox::toggled, this, [this](bool on) {
        m_token->setEchoMode(on ? QLineEdit::Normal : QLineEdit::Password);
    });
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(ok, &QPushButton::clicked, this, &GitHttpAuthDialog::signIn);
    connect(this, &QDialog::rejected, this, [this]() { m_prompt->refuse(); });
    QPointer<GitHttpAuthDialog> self(this);
    m_prompt->onClosed = [self]() {
        if (self)
            self->reject();
    };
    if (m_user->text().isEmpty())
        m_user->setFocus();
    else
        m_token->setFocus();
    enterPresses(this, ok);
}

GitHttpAuthDialog::~GitHttpAuthDialog() {
    m_prompt->onClosed = nullptr;
    m_prompt->refuse();
    if (m_token)
        m_token->clear();
}

void GitHttpAuthDialog::signIn() {
    QByteArray secret = m_token->text().toUtf8();
    if (secret.isEmpty()) {
        m_error->setText(tr("Paste your personal access token (or type your password)."));
        m_error->show();
        m_token->setFocus();
        return;
    }
    m_prompt->answer(m_user->text().trimmed(), secret, m_rememberSession->isChecked(),
                     m_saveKeychain->isChecked());
    secret.fill('\0');
    m_token->clear();
    accept();
}

void GitHttpAuthDialog::install() {
    GitAskpass::setHttpProvider([](std::shared_ptr<GitHttpAuthPrompt> prompt) {
        QWidget *parent = QApplication::activeModalWidget();
        if (!parent)
            parent = QApplication::activeWindow();
        if (!parent)
            for (QWidget *w : QApplication::topLevelWidgets())
                if (w->isVisible() && w->inherits("QMainWindow")) {
                    parent = w;
                    break;
                }
        auto *d = new GitHttpAuthDialog(parent, std::move(prompt));
        d->open();
        d->raise();
        d->activateWindow();
    });
}

GitSshKeyDialog::GitSshKeyDialog(QWidget *parent, const QString &current) : QDialog(parent) {
    setObjectName(QStringLiteral("gitSshKeyDialog"));
    prepare(this, tr("SSH key for this repository"));
    auto *lay = new QVBoxLayout(this);
    lay->addWidget(mutedLabel(tr("Fetch, Pull and Push over SSH sign in with this key, here and "
                                 "in your terminal (git's core.sshCommand). You can undo the "
                                 "change in History.")));
    m_picker = new GitSshKeyPicker;
    m_picker->setKeyPath(current);
    m_picker->setMinimumWidth(460);
    lay->addWidget(m_picker);
    auto *buttons = new QHBoxLayout;
    buttons->addStretch();
    auto *cancel = makeCancel(tr("Cancel"));
    cancel->setToolTip(tr("Close without changing anything."));
    auto *ok = makeButton(tr("Use this key"), QStringLiteral("primary"));
    ok->setObjectName(QStringLiteral("sshKeyOk"));
    ok->setToolTip(tr("Save the choice in this repository's git settings."));
    buttons->addWidget(cancel);
    buttons->addWidget(ok);
    lay->addLayout(buttons);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(ok, &QPushButton::clicked, this, &QDialog::accept);
    enterPresses(this, ok);
}

QString GitSshKeyDialog::keyPath() const {
    return m_picker->keyPath();
}

// ── Connect a remote / Clone ───────────────────────────────────────────

GitConnectDialog::GitConnectDialog(QWidget *parent, Mode mode, const QString &suggestedName,
                                   const QString &initialUrl, const QString &cloneParent)
    : QDialog(parent), m_mode(mode) {
    setObjectName(mode == Clone ? QStringLiteral("gitCloneDialog")
                                : QStringLiteral("gitConnectDialog"));
    prepare(this, mode == Clone ? tr("Clone a repository") : tr("Connect to a server"));
    setMinimumWidth(560);
    auto *lay = new QVBoxLayout(this);
    lay->setSpacing(8);
    auto *intro = mutedLabel(
        mode == Clone
            ? tr("Copies a repository from a server, or from another folder, onto this computer "
                 "with its whole history. Paste the address from the host's Code or Clone button.")
            : tr("A remote is the copy of this repository on a server (GitHub, GitLab, your "
                 "company's server). Paste the address from the host's Code or Clone button."));
    lay->addWidget(intro);

    auto *form = new QFormLayout;
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    if (mode == Remote) {
        m_name = new QLineEdit(suggestedName.isEmpty() ? QStringLiteral("origin") : suggestedName);
        m_name->setObjectName(QStringLiteral("remoteName"));
        m_name->setToolTip(tr("A short name for this server. \"origin\" is the usual name for "
                              "the main one."));
        form->addRow(tr("Name:"), m_name);
    }
    m_url = new QLineEdit(initialUrl);
    m_url->setObjectName(QStringLiteral("remoteUrl"));
    m_url->setPlaceholderText(QStringLiteral("https://github.com/you/project.git"));
    m_url->setAccessibleName(tr("Repository address"));
    form->addRow(tr("Address:"), m_url);
    m_detected = new QLabel;
    m_detected->setObjectName(QStringLiteral("hostDetected"));
    m_detected->setProperty("muted", true);
    // Below the form, not in it: a form row keeps a wrapping label's tallest
    // height and leaves a gap around one line.
    m_detected->setWordWrap(true);
    lay->addLayout(form);
    lay->addWidget(m_detected);

    auto *protoRow = new QHBoxLayout;
    protoRow->addWidget(new QLabel(tr("Sign in with:")));
    m_httpsBtn = makeButton(tr("HTTPS (user name + token)"));
    m_httpsBtn->setCheckable(true);
    m_httpsBtn->setObjectName(QStringLiteral("protoHttps"));
    m_httpsBtn->setToolTip(tr("Works everywhere. Git asks for your password or access token "
                              "the first time."));
    m_sshBtn = makeButton(tr("SSH (key)"));
    m_sshBtn->setCheckable(true);
    m_sshBtn->setObjectName(QStringLiteral("protoSsh"));
    m_sshBtn->setToolTip(tr("Uses a key on this computer; no password to type once the key is "
                            "added to your account."));
    protoRow->addWidget(m_httpsBtn);
    protoRow->addWidget(m_sshBtn);
    protoRow->addStretch();
    lay->addLayout(protoRow);

    // HTTPS details
    m_httpsBox = new QFrame;
    m_httpsBox->setObjectName(QStringLiteral("gitCard"));
    auto *hcol = new QVBoxLayout(m_httpsBox);
    auto *hl = new QFormLayout;
    hcol->addLayout(hl);
    m_user = new QLineEdit;
    m_user->setObjectName(QStringLiteral("httpsUser"));
    m_user->setPlaceholderText(tr("optional"));
    m_user->setToolTip(tr("Your account user name, or leave blank when using a personal access "
                          "token (GitLab uses oauth2, GitHub uses x-access-token)."));
    hl->addRow(tr("User name:"), m_user);
    auto *tokRow = new QHBoxLayout;
    m_token = new QLineEdit;
    m_token->setObjectName(QStringLiteral("httpsToken"));
    m_token->setEchoMode(QLineEdit::Password);
    m_token->setAccessibleName(tr("Access token"));
    m_token->setPlaceholderText(tr("optional (access token)"));
    m_token->setToolTip(tr("Personal access token for private GitLab, GitHub or other HTTPS "
                           "repositories. Never written to the remote URL or git config."));
    tokRow->addWidget(m_token, 1);
    auto *showToken = new QCheckBox(tr("Show"));
    showToken->setObjectName(QStringLiteral("httpsTokenShow"));
    showToken->setToolTip(tr("Show the access token as you type it."));
    tokRow->addWidget(showToken);
    connect(showToken, &QCheckBox::toggled, this, [this](bool on) {
        m_token->setEchoMode(on ? QLineEdit::Normal : QLineEdit::Password);
    });
    hl->addRow(tr("Access token:"), tokRow);
    m_remember = new QCheckBox(tr("Remember me on this computer"));
    m_remember->setObjectName(QStringLiteral("rememberMe"));
    m_remember->setToolTip(tr("Saves your sign-in to your system's git credential manager after "
                              "it succeeds. Notepatra never stores tokens on disk itself."));
    hl->addRow(QString(), m_remember);
    auto *tokPageRow = new QHBoxLayout;
    m_tokenPageBtn = makeButton(QString());
    m_tokenPageBtn->setObjectName(QStringLiteral("openTokenPage"));
    connect(m_tokenPageBtn, &QPushButton::clicked, this, [this]() {
        const QUrl page = GitHost::tokenPage(GitHost::detect(m_url->text()));
        if (page.isValid())
            emit openUrlRequested(page);
    });
    tokPageRow->addWidget(m_tokenPageBtn);
    tokPageRow->addStretch();
    hcol->addLayout(tokPageRow);
    // Under the form, not in a row: a form row's wrapped text can be laid
    // out taller than its lines (seen in Japanese).
    hcol->addWidget(mutedLabel(tr("Paste a personal access token above for private repositories, "
                                  "or leave it blank and Notepatra will ask when needed. "
                                  "Tokens are kept in memory only unless Remember me is ticked.")));
    lay->addWidget(m_httpsBox);

    // SSH details
    m_sshBox = new QFrame;
    m_sshBox->setObjectName(QStringLiteral("gitCard"));
    auto *sl = new QVBoxLayout(m_sshBox);
    m_keyPicker = new GitSshKeyPicker;
    sl->addWidget(m_keyPicker);
    auto *keyRow = new QHBoxLayout;
    auto *keyGen = makeButton(tr("Create a key with Key Gen"));
    keyGen->setObjectName(QStringLiteral("openKeyGen"));
    keyGen->setToolTip(tr("Opens Notepatra's Key Gen on its SSH key page."));
    m_copyKeyBtn = makeButton(tr("Copy public key"));
    m_copyKeyBtn->setObjectName(QStringLiteral("copyPublicKey"));
    m_copyKeyBtn->setToolTip(tr("Copies the public half of the key, to paste into your "
                                "host's settings."));
    m_keyPageBtn = makeButton(QString());
    m_keyPageBtn->setObjectName(QStringLiteral("openSshKeyPage"));
    keyRow->addWidget(keyGen);
    keyRow->addWidget(m_copyKeyBtn);
    keyRow->addStretch();
    sl->addLayout(keyRow);
    // Its own row: the host name makes it the longest, more so once translated.
    auto *pageRow = new QHBoxLayout;
    pageRow->addWidget(m_keyPageBtn);
    pageRow->addStretch();
    sl->addLayout(pageRow);
    lay->addWidget(m_sshBox);
    connect(keyGen, &QPushButton::clicked, this, &GitConnectDialog::keyGenRequested);
    connect(m_copyKeyBtn, &QPushButton::clicked, this, [this]() {
        const QString line = m_keyPicker->publicLine();
        if (line.isEmpty())
            return;
        QApplication::clipboard()->setText(line);
        showResult(tr("Public key copied. Paste it into your host's SSH key settings."),
                   QStringLiteral("ok"));
    });
    connect(m_keyPicker, &GitSshKeyPicker::changed, this,
            [this]() { m_copyKeyBtn->setEnabled(!m_keyPicker->publicLine().isEmpty()); });
    connect(m_keyPageBtn, &QPushButton::clicked, this, [this]() {
        const QUrl page = GitHost::sshKeyPage(GitHost::detect(m_url->text()));
        if (page.isValid())
            emit openUrlRequested(page);
    });

    if (mode == Clone) {
        auto *tl = new QHBoxLayout;
        auto *tlabel = new QLabel(tr("Save in:"));
        tl->addWidget(tlabel);
        m_target = new QLineEdit(QDir(cloneParent).filePath(QString()));
        m_target->setObjectName(QStringLiteral("cloneTarget"));
        tlabel->setBuddy(m_target);
        tl->addWidget(m_target, 1);
        auto *browse = makeButton(tr("Browse..."));
        browse->setToolTip(tr("Choose the folder to clone into."));
        tl->addWidget(browse);
        lay->addLayout(tl);
        connect(m_target, &QLineEdit::textEdited, this, [this]() { m_targetEdited = true; });
        connect(browse, &QPushButton::clicked, this, [this, cloneParent]() {
            const QString dir = QFileDialog::getExistingDirectory(this, tr("Clone into"),
                                                                  cloneParent);
            if (dir.isEmpty())
                return;
            m_targetEdited = false;
            m_target->setText(QDir(dir).filePath(GitHost::repoName(m_url->text())));
        });
        m_target->setText(QDir(cloneParent).filePath(GitHost::repoName(initialUrl)));
    }

    m_result = new QLabel;
    m_result->setObjectName(QStringLiteral("connectResult"));
    m_result->setWordWrap(true);
    m_result->setTextInteractionFlags(Qt::TextSelectableByMouse);
    m_result->hide();
    lay->addWidget(m_result);
    m_progress = new QProgressBar;
    m_progress->setRange(0, 100);
    m_progress->setTextVisible(false);
    m_progress->hide();
    lay->addWidget(m_progress);

    auto *buttons = new QHBoxLayout;
    m_testBtn = makeButton(tr("Test connection"));
    m_testBtn->setObjectName(QStringLiteral("testConnection"));
    m_testBtn->setToolTip(tr("Checks that the address works and that you can sign in, "
                             "without changing anything."));
    buttons->addWidget(m_testBtn);
    buttons->addStretch();
    m_cancelBtn = makeCancel(tr("Cancel"));
    m_cancelBtn->setObjectName(QStringLiteral("connectCancel"));
    m_cancelBtn->setToolTip(tr("Close without changing anything."));
    m_okBtn = makeButton(mode == Clone ? tr("Clone") : tr("Connect"), QStringLiteral("primary"));
    m_okBtn->setObjectName(QStringLiteral("connectOk"));
    m_okBtn->setToolTip(mode == Clone ? tr("Copies the repository and opens the folder.")
                                      : tr("Adds the server as a remote of this repository."));
    buttons->addWidget(m_cancelBtn);
    buttons->addWidget(m_okBtn);
    lay->addLayout(buttons);

    connect(m_testBtn, &QPushButton::clicked, this, [this]() {
        if (!effectiveUrl().isEmpty())
            emit testRequested(effectiveUrl());
    });
    connect(m_okBtn, &QPushButton::clicked, this, [this]() {
        if (url().isEmpty()) {
            showResult(tr("Paste the repository's address first."), QStringLiteral("error"));
            return;
        }
        if (m_mode == Remote && remoteName().isEmpty()) {
            showResult(tr("Give the remote a name, for example origin."),
                       QStringLiteral("error"));
            return;
        }
        emit submitted();
    });
    connect(m_cancelBtn, &QPushButton::clicked, this, [this]() {
        if (m_busy)
            emit cancelRequested();
        else
            reject();
    });
    connect(m_url, &QLineEdit::textChanged, this, [this]() {
        updateDetection();
        if (m_target && !m_targetEdited) {
            const QString parentDir = QFileInfo(m_target->text()).path();
            m_target->setText(QDir(parentDir).filePath(GitHost::repoName(m_url->text())));
        }
    });
    connect(m_httpsBtn, &QPushButton::clicked, this, [this]() { setHttps(true); });
    connect(m_sshBtn, &QPushButton::clicked, this, [this]() { setHttps(false); });
    const GitHost::Info info = GitHost::detect(initialUrl);
    m_https = info.protocol != GitHost::Protocol::Ssh;
    updateDetection();
    m_url->setFocus();
    enterPresses(this, m_okBtn);
}

QString GitConnectDialog::remoteName() const {
    return m_name ? m_name->text().trimmed() : QString();
}

GitConnectDialog::~GitConnectDialog() {
    if (m_token)
        m_token->clear();
}

QString GitConnectDialog::url() const {
    return m_url->text().trimmed();
}

QString GitConnectDialog::effectiveUrl() const {
    if (m_https && m_user)
        return GitHost::withUser(url(), m_user->text());
    return url();
}

bool GitConnectDialog::isHttps() const {
    const GitHost::Info i = GitHost::detect(url());
    return i.protocol == GitHost::Protocol::Https || i.protocol == GitHost::Protocol::Http;
}

bool GitConnectDialog::rememberMe() const {
    return isHttps() && m_remember->isChecked();
}

QString GitConnectDialog::httpUser() const {
    return m_user ? m_user->text().trimmed() : QString();
}

QByteArray GitConnectDialog::accessToken() const {
    return m_token ? m_token->text().toUtf8() : QByteArray();
}

GitHttpAuth GitConnectDialog::httpAuth() const {
    GitHttpAuth auth;
    if (!isHttps())
        return auth;
    auth.user = httpUser();
    auth.secret = accessToken();
    auth.rememberSession = true;
    auth.saveKeychain = rememberMe();
    return auth;
}

void GitConnectDialog::setHttpUser(const QString &user) {
    if (m_user)
        m_user->setText(user);
}

void GitConnectDialog::setAccessToken(const QString &token) {
    if (m_token)
        m_token->setText(token);
}

QString GitConnectDialog::cloneTarget() const {
    return m_target ? m_target->text().trimmed() : QString();
}

QString GitConnectDialog::sshKey() const {
    return m_keyPicker->keyPath();
}

void GitConnectDialog::setSshKey(const QString &path) {
    m_keyPicker->setKeyPath(path);
    m_copyKeyBtn->setEnabled(!m_keyPicker->publicLine().isEmpty());
}

void GitConnectDialog::setHttps(bool https) {
    const QString u = url();
    if (!u.isEmpty()) {
        const QString converted = https ? GitHost::toHttps(u) : GitHost::toSsh(u);
        if (converted != u)
            m_url->setText(converted);
    }
    m_https = https;
    updateDetection();
}

void GitConnectDialog::updateDetection() {
    const GitHost::Info i = GitHost::detect(url());
    if (i.protocol == GitHost::Protocol::Ssh)
        m_https = false;
    else if (i.protocol == GitHost::Protocol::Https || i.protocol == GitHost::Protocol::Http)
        m_https = true;
    const bool local = i.kind == GitHost::Kind::Local;
    if (i.kind == GitHost::Kind::None) {
        m_detected->setText(tr("Paste an https:// or git@ address."));
    } else if (local) {
        m_detected->setText(tr("A repository in a folder on this computer: no sign-in needed."));
    } else {
        const QColor c = GitHost::badgeColor(i.kind);
        m_detected->setText(
            tr("Host: %1 \u00B7 Protocol: %2")
                .arg(QStringLiteral("<span style='background:%1; color:#1B1C1F; padding:1px "
                                    "6px; border-radius:3px;'>&nbsp;%2&nbsp;</span>")
                         .arg(c.name(), GitHost::kindName(i.kind).toHtmlEscaped()),
                     GitHost::protocolName(i.protocol)));
    }
    m_detected->setTextFormat(Qt::RichText);
    m_httpsBtn->setChecked(m_https);
    m_sshBtn->setChecked(!m_https);
    m_httpsBtn->setEnabled(!local);
    m_sshBtn->setEnabled(!local);
    m_httpsBox->setVisible(!local && m_https);
    m_sshBox->setVisible(!local && !m_https);
    m_copyKeyBtn->setEnabled(!m_keyPicker->publicLine().isEmpty());
    const QUrl page = GitHost::sshKeyPage(i);
    m_keyPageBtn->setVisible(page.isValid());
    m_keyPageBtn->setText(tr("Open %1's Add SSH key page").arg(GitHost::kindName(i.kind)));
    m_keyPageBtn->setToolTip(page.toString());
    const QUrl tokPage = GitHost::tokenPage(i);
    m_tokenPageBtn->setVisible(tokPage.isValid());
    m_tokenPageBtn->setText(tr("Open %1's Access Tokens page").arg(GitHost::kindName(i.kind)));
    m_tokenPageBtn->setToolTip(tokPage.toString());
    if (m_user) {
        const QString defUser = GitHost::defaultTokenUser(i);
        m_user->setPlaceholderText(i.kind == GitHost::Kind::None || local
                                       ? tr("optional")
                                       : tr("optional (%1)").arg(defUser));
    }
}

void GitConnectDialog::showResult(const QString &text, const QString &kind) {
    const GitUiPalette p = gitUiPalette();
    const QString color = kind == QLatin1String("ok")
                              ? p.success
                              : (kind == QLatin1String("error") ? p.error : p.muted);
    m_result->setStyleSheet(QStringLiteral("color: %1;").arg(color));
    m_result->setText(text);
    m_result->setVisible(!text.isEmpty());
}

void GitConnectDialog::setBusy(bool busy, const QString &text) {
    m_busy = busy;
    m_okBtn->setEnabled(!busy);
    m_testBtn->setEnabled(!busy);
    m_url->setReadOnly(busy);
    m_cancelBtn->setText(busy ? tr("Stop") : tr("Cancel"));
    m_cancelBtn->setToolTip(busy ? tr("Stop the check or the download now.")
                                 : tr("Close without changing anything."));
    m_progress->setVisible(busy);
    if (busy) {
        m_progress->setRange(0, 0);
        showResult(text, QStringLiteral("info"));
    }
}

void GitConnectDialog::setProgress(const QString &text, int percent) {
    if (!m_busy)
        return;
    if (percent >= 0) {
        m_progress->setRange(0, 100);
        m_progress->setValue(percent);
    }
    if (!text.isEmpty())
        showResult(text, QStringLiteral("info"));
}

// ── Merge ──────────────────────────────────────────────────────────────

void GitMergeDialog::setPreview(const QString &branch, const QStringList &subjects, bool more,
                                const QString &error) {
    if (!m_list->currentItem() || m_list->currentItem()->text() != branch)
        return; // an answer for a branch no longer chosen
    if (!error.isEmpty()) {
        m_preview->setText(tr("Couldn't see what %1 brings in: %2")
                               .arg(branch.toHtmlEscaped(), error.toHtmlEscaped()));
        return;
    }
    if (subjects.isEmpty()) {
        m_preview->setText(tr("Nothing to bring in: %1 already has everything in %2.")
                               .arg(QStringLiteral("<b>%1</b>").arg(m_current.toHtmlEscaped()),
                                    branch.toHtmlEscaped()));
        return;
    }
    QString list;
    for (const QString &s : subjects)
        list += QStringLiteral("<li>%1</li>").arg(s.toHtmlEscaped());
    const QString head =
        more ? tr("This brings in more than %n commit(s), the newest first:", nullptr,
                  subjects.size())
             : tr("This brings in %n commit(s):", nullptr, subjects.size());
    m_preview->setText(head + QStringLiteral("<ul style=\"margin: 2px 0 0 0\">") + list +
                       QStringLiteral("</ul>"));
}

QString GitMergeDialog::previewText() const {
    return m_preview ? m_preview->text() : QString();
}

GitMergeDialog::GitMergeDialog(QWidget *parent, const QString &current,
                               const QStringList &branches)
    : QDialog(parent) {
    setObjectName(QStringLiteral("gitMergeDialog"));
    prepare(this, tr("Merge a branch"));
    setMinimumSize(420, 360);
    auto *lay = new QVBoxLayout(this);
    lay->addWidget(new QLabel(tr("Bring changes into <b>%1</b> from:").arg(current.toHtmlEscaped())));
    m_list = new QListWidget;
    m_list->setObjectName(QStringLiteral("mergeBranches"));
    m_list->setAccessibleName(tr("Branch to merge"));
    for (const QString &b : branches)
        m_list->addItem(b);
    if (m_list->count() > 0)
        m_list->setCurrentRow(0);
    lay->addWidget(m_list, 1);
    // What comes in, before Merge is pressed.
    m_current = current;
    m_preview = new QLabel;
    m_preview->setObjectName(QStringLiteral("mergePreview"));
    m_preview->setWordWrap(true);
    m_preview->setTextFormat(Qt::RichText);
    m_preview->setTextInteractionFlags(Qt::TextSelectableByMouse);
    if (m_list->currentItem())
        m_preview->setText(
            tr("Looking at what %1 brings in...").arg(m_list->currentItem()->text().toHtmlEscaped()));
    lay->addWidget(m_preview);
    connect(m_list, &QListWidget::currentTextChanged, this, [this](const QString &b) {
        if (b.isEmpty())
            return;
        m_preview->setText(tr("Looking at what %1 brings in...").arg(b.toHtmlEscaped()));
        emit branchChosen(b);
    });
    lay->addWidget(mutedLabel(tr("Git joins the two lines of work. If both changed the same "
                                 "lines you choose which to keep, and Undo puts things back.")));
    auto *buttons = new QHBoxLayout;
    buttons->addStretch();
    auto *cancel = makeCancel(tr("Cancel"));
    auto *ok = makeButton(tr("Merge"), QStringLiteral("primary"));
    ok->setObjectName(QStringLiteral("mergeOk"));
    ok->setToolTip(tr("Bring the chosen branch's commits into yours. Undo in Activity takes the "
                      "merge back."));
    buttons->addWidget(cancel);
    buttons->addWidget(ok);
    lay->addLayout(buttons);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    auto go = [this]() {
        if (!m_list->currentItem())
            return;
        emit mergeRequested(m_list->currentItem()->text());
        accept();
    };
    connect(ok, &QPushButton::clicked, this, go);
    connect(m_list, &QListWidget::itemDoubleClicked, this, go);
    enterPresses(this, ok);
}

// ── Rewrite history ────────────────────────────────────────────────────

namespace {
QString opName(GitRewriteStep::Op op) {
    switch (op) {
    case GitRewriteStep::Reword:
        return QCoreApplication::translate("GitRewriteDialog", "Reword");
    case GitRewriteStep::Squash:
        return QCoreApplication::translate("GitRewriteDialog", "Squash");
    case GitRewriteStep::Drop:
        return QCoreApplication::translate("GitRewriteDialog", "Drop");
    case GitRewriteStep::Split:
        return QCoreApplication::translate("GitRewriteDialog", "Split");
    case GitRewriteStep::Pick:
        break;
    }
    return QCoreApplication::translate("GitRewriteDialog", "Keep");
}
} // namespace

GitRewriteDialog::GitRewriteDialog(QWidget *parent, const QVector<GitCommitInfo> &commits,
                                   const QHash<QString, GitRewriteStep::Op> &preset)
    : QDialog(parent) {
    setObjectName(QStringLiteral("gitRewriteDialog"));
    prepare(this, tr("Rewrite history"));
    resize(860, 520);
    for (const GitCommitInfo &c : commits) {
        Row r;
        r.commit = c;
        r.op = preset.value(c.oid, GitRewriteStep::Pick);
        m_rows.append(r);
    }
    auto *lay = new QVBoxLayout(this);
    lay->addWidget(mutedLabel(
        tr("Change the most recent commits on this branch. Nothing happens until you press "
           "Rewrite history, and the whole rewrite can be undone from the activity log.")));
    auto *split = new QSplitter(Qt::Horizontal);
    // Left: the commits and what to do with each.
    auto *left = new QWidget;
    auto *ll = new QVBoxLayout(left);
    ll->setContentsMargins(0, 0, 0, 0);
    auto *lh = new QLabel(tr("Commits (newest first)"));
    lh->setProperty("heading", true);
    ll->addWidget(lh);
    m_list = new QTreeWidget;
    m_list->setObjectName(QStringLiteral("rewriteCommits"));
    m_list->setRootIsDecorated(false);
    m_list->setHeaderLabels({tr("Action"), tr("Commit"), tr("Message")});
    m_list->header()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_list->setAccessibleName(tr("Commits to rewrite"));
    ll->addWidget(m_list, 1);
    auto *opRow = new QHBoxLayout;
    struct OpBtn {
        GitRewriteStep::Op op;
        QString text, tip, name;
    };
    const QVector<OpBtn> ops = {
        {GitRewriteStep::Pick, tr("Keep"), tr("Keep the commit as it is."), "opKeep"},
        {GitRewriteStep::Reword, tr("Reword"), tr("Change the commit's message."), "opReword"},
        {GitRewriteStep::Squash, tr("Squash"),
         tr("Join the commit into the older one below it."), "opSquash"},
        {GitRewriteStep::Drop, tr("Drop"), tr("Remove the commit and its changes."), "opDrop"},
        {GitRewriteStep::Split, tr("Split"),
         tr("Stop at this commit with its changes unsaved, so you can save them as several "
            "commits, then press Continue."),
         "opSplit"},
    };
    for (const OpBtn &o : ops) {
        auto *b = makeButton(o.text);
        b->setObjectName(o.name);
        b->setToolTip(o.tip);
        opRow->addWidget(b);
        const GitRewriteStep::Op op = o.op;
        connect(b, &QPushButton::clicked, this, [this, op]() {
            for (QTreeWidgetItem *it : m_list->selectedItems())
                setOp(m_list->indexOfTopLevelItem(it), op);
        });
    }
    opRow->addStretch();
    auto *up = new QToolButton;
    up->setArrowType(Qt::UpArrow);
    up->setToolTip(tr("Move up (newer)"));
    up->setAccessibleName(tr("Move up"));
    up->setObjectName(QStringLiteral("opMoveUp"));
    auto *down = new QToolButton;
    down->setArrowType(Qt::DownArrow);
    down->setToolTip(tr("Move down (older)"));
    down->setAccessibleName(tr("Move down"));
    down->setObjectName(QStringLiteral("opMoveDown"));
    opRow->addWidget(up);
    opRow->addWidget(down);
    connect(up, &QToolButton::clicked, this, [this]() {
        const int r = m_list->indexOfTopLevelItem(m_list->currentItem());
        if (r > 0) {
            moveRow(r, -1);
            m_list->setCurrentItem(m_list->topLevelItem(r - 1));
        }
    });
    connect(down, &QToolButton::clicked, this, [this]() {
        const int r = m_list->indexOfTopLevelItem(m_list->currentItem());
        if (r >= 0 && r + 1 < m_rows.size()) {
            moveRow(r, 1);
            m_list->setCurrentItem(m_list->topLevelItem(r + 1));
        }
    });
    ll->addLayout(opRow);
    m_messageLabel = new QLabel(tr("New message"));
    m_messageLabel->setProperty("heading", true);
    ll->addWidget(m_messageLabel);
    m_message = new QPlainTextEdit;
    m_message->setObjectName(QStringLiteral("rewriteMessage"));
    m_message->setMaximumHeight(90);
    m_message->setAccessibleName(tr("New message"));
    // Tab moves on to Run (a commit message has no use for a tab).
    m_message->setTabChangesFocus(true);
    ll->addWidget(m_message);
    split->addWidget(left);
    // Right: the preview.
    auto *right = new QWidget;
    auto *rl = new QVBoxLayout(right);
    rl->setContentsMargins(0, 0, 0, 0);
    auto *rh = new QLabel(tr("Preview: the new history"));
    rh->setProperty("heading", true);
    rl->addWidget(rh);
    m_preview = new QListWidget;
    m_preview->setObjectName(QStringLiteral("rewritePreview"));
    m_preview->setAccessibleName(tr("Preview of the new history"));
    m_preview->setSelectionMode(QAbstractItemView::NoSelection);
    rl->addWidget(m_preview, 1);
    split->addWidget(right);
    split->setStretchFactor(0, 3);
    split->setStretchFactor(1, 2);
    lay->addWidget(split, 1);

    m_warning = new QLabel;
    m_warning->setObjectName(QStringLiteral("rewriteWarning"));
    m_warning->setWordWrap(true);
    m_warning->setProperty("warn", true);
    m_warning->hide();
    lay->addWidget(m_warning);
    m_force = new QCheckBox(tr("Rewrite anyway. I will force-push, and everyone else must "
                               "fetch again."));
    m_force->setObjectName(QStringLiteral("rewriteForce"));
    m_force->hide();
    lay->addWidget(m_force);

    auto *buttons = new QHBoxLayout;
    m_revert = makeButton(tr("Revert instead (safe)"));
    m_revert->setObjectName(QStringLiteral("rewriteRevert"));
    m_revert->setToolTip(tr("Adds new commits that undo the dropped ones; nothing on the "
                            "server is rewritten."));
    m_revert->hide();
    buttons->addWidget(m_revert);
    buttons->addStretch();
    auto *cancel = makeCancel(tr("Cancel"));
    m_run = makeButton(tr("Rewrite history"), QStringLiteral("primary"));
    m_run->setObjectName(QStringLiteral("rewriteRun"));
    m_run->setToolTip(tr("Rewrite the commits as shown above. Undo in Activity puts the old "
                         "history back."));
    buttons->addWidget(cancel);
    buttons->addWidget(m_run);
    lay->addLayout(buttons);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_run, &QPushButton::clicked, this, [this]() {
        if (m_force->isVisible() && !m_force->isChecked()) {
            showError(tr("These commits are on a server. Tick the box to rewrite anyway, or "
                         "use Revert."));
            return;
        }
        emit rewriteRequested(steps(), m_force->isVisible() && m_force->isChecked());
    });
    connect(m_revert, &QPushButton::clicked, this, [this]() {
        QStringList oids;
        for (const Row &r : m_rows)
            if (r.op == GitRewriteStep::Drop)
                oids << r.commit.oid;
        emit revertRequested(oids);
    });
    connect(m_list, &QTreeWidget::currentItemChanged, this, [this]() { loadMessageEditor(); });
    connect(m_message, &QPlainTextEdit::textChanged, this, [this]() {
        if (m_loadingEditor)
            return;
        const int r = m_list->indexOfTopLevelItem(m_list->currentItem());
        if (r < 0)
            return;
        setMessage(r, m_message->toPlainText());
    });
    rebuildList();
    if (m_list->topLevelItemCount() > 0)
        m_list->setCurrentItem(m_list->topLevelItem(0));
    rebuildPreview();
}

// The commit whose message a squash group uses: the nearest older row that
// is kept (rows are newest first, so "older" is a higher index).
static int squashHead(const QVector<int> &ops, int row) {
    for (int i = row + 1; i < ops.size(); ++i)
        if (ops.at(i) != GitRewriteStep::Squash && ops.at(i) != GitRewriteStep::Drop)
            return i;
    return -1;
}

void GitRewriteDialog::setOp(int row, GitRewriteStep::Op op) {
    if (row < 0 || row >= m_rows.size())
        return;
    if (op == GitRewriteStep::Squash) {
        QVector<int> ops;
        for (const Row &r : m_rows)
            ops << r.op;
        if (squashHead(ops, row) < 0) {
            showError(tr("The oldest commit here has nothing older to join. Select one more "
                         "commit below it in History first."));
            return;
        }
    }
    m_rows[row].op = op;
    if (op == GitRewriteStep::Reword && m_rows[row].message.isEmpty())
        m_rows[row].message = m_rows[row].commit.subject;
    if (op == GitRewriteStep::Squash) {
        QVector<int> ops;
        for (const Row &r : m_rows)
            ops << r.op;
        const int head = squashHead(ops, row);
        // The joined commit's message starts as both subjects, oldest first.
        QStringList parts;
        parts << (m_rows[head].message.isEmpty() ? m_rows[head].commit.subject
                                                  : m_rows[head].message);
        if (!parts.first().contains(m_rows[row].commit.subject))
            parts << m_rows[row].commit.subject;
        m_rows[head].message = parts.join(QLatin1Char('\n'));
    }
    m_warning->hide();
    rebuildList();
    m_list->setCurrentItem(m_list->topLevelItem(row));
    rebuildPreview();
    loadMessageEditor();
}

void GitRewriteDialog::setMessage(int row, const QString &message) {
    if (row < 0 || row >= m_rows.size())
        return;
    QVector<int> ops;
    for (const Row &r : m_rows)
        ops << r.op;
    int target = row;
    if (m_rows[row].op == GitRewriteStep::Squash)
        target = squashHead(ops, row);
    if (target < 0)
        return;
    m_rows[target].message = message;
    if (m_rows[target].op == GitRewriteStep::Pick && row == target &&
        message.trimmed() != m_rows[target].commit.subject) {
        bool hasSquash = false;
        for (int i = 0; i < target; ++i)
            if (m_rows[i].op == GitRewriteStep::Squash && squashHead(ops, i) == target)
                hasSquash = true;
        if (!hasSquash)
            m_rows[target].op = GitRewriteStep::Reword;
    }
    rebuildList();
    rebuildPreview();
}

void GitRewriteDialog::moveRow(int row, int delta) {
    const int to = row + delta;
    if (row < 0 || to < 0 || row >= m_rows.size() || to >= m_rows.size())
        return;
    m_rows.swapItemsAt(row, to);
    rebuildList();
    rebuildPreview();
}

void GitRewriteDialog::rebuildList() {
    const QSignalBlocker block(m_list);
    const int cur = m_list->indexOfTopLevelItem(m_list->currentItem());
    m_list->clear();
    const GitUiPalette p = gitUiPalette();
    for (const Row &r : m_rows) {
        auto *it = new QTreeWidgetItem(
            {opName(r.op), r.commit.oid.left(7),
             r.op == GitRewriteStep::Reword && !r.message.isEmpty()
                 ? r.message.section(QLatin1Char('\n'), 0, 0)
                 : r.commit.subject});
        QColor c(p.text);
        if (r.op == GitRewriteStep::Drop)
            c = QColor(p.error);
        else if (r.op == GitRewriteStep::Squash || r.op == GitRewriteStep::Reword)
            c = QColor(p.warning);
        else if (r.op == GitRewriteStep::Split)
            c = QColor(p.primaryText);
        it->setForeground(0, c);
        if (r.op == GitRewriteStep::Drop) {
            QFont f = it->font(2);
            f.setStrikeOut(true);
            it->setFont(2, f);
        }
        it->setToolTip(2, r.commit.subject);
        m_list->addTopLevelItem(it);
    }
    m_list->resizeColumnToContents(0);
    m_list->resizeColumnToContents(1);
    if (cur >= 0 && cur < m_list->topLevelItemCount())
        m_list->setCurrentItem(m_list->topLevelItem(cur));
}

void GitRewriteDialog::loadMessageEditor() {
    const int r = m_list->indexOfTopLevelItem(m_list->currentItem());
    m_loadingEditor = true;
    if (r < 0) {
        m_message->clear();
        m_message->setEnabled(false);
    } else {
        QVector<int> ops;
        for (const Row &row : m_rows)
            ops << row.op;
        int target = m_rows[r].op == GitRewriteStep::Squash ? squashHead(ops, r) : r;
        m_message->setEnabled(target >= 0 && m_rows[r].op != GitRewriteStep::Drop);
        if (target >= 0) {
            const QString msg = m_rows[target].message.isEmpty() ? m_rows[target].commit.subject
                                                                 : m_rows[target].message;
            m_message->setPlainText(msg);
            m_messageLabel->setText(target == r ? tr("Message")
                                                : tr("Message of the joined commit"));
        }
    }
    m_loadingEditor = false;
}

QVector<GitRewriteStep> GitRewriteDialog::steps() const {
    QVector<GitRewriteStep> out;
    QVector<int> ops;
    for (const Row &r : m_rows)
        ops << r.op;
    // A kept commit with squashes on top carries the joined message.
    QSet<int> heads;
    for (int i = 0; i < m_rows.size(); ++i)
        if (m_rows[i].op == GitRewriteStep::Squash)
            heads.insert(squashHead(ops, i));
    for (int i = m_rows.size() - 1; i >= 0; --i) {
        const Row &r = m_rows[i];
        GitRewriteStep s;
        s.oid = r.commit.oid;
        s.op = r.op;
        if (r.op == GitRewriteStep::Reword || heads.contains(i))
            s.message = r.message.trimmed() == r.commit.subject && !heads.contains(i)
                            ? QString()
                            : r.message;
        if (r.op == GitRewriteStep::Reword && s.message.isEmpty())
            s.op = GitRewriteStep::Pick;
        out.append(s);
    }
    return out;
}

QStringList GitRewriteDialog::previewLines() const {
    QStringList lines;
    for (int i = 0; i < m_preview->count(); ++i)
        lines << m_preview->item(i)->text();
    return lines;
}

void GitRewriteDialog::rebuildPreview() {
    m_preview->clear();
    // Oldest first, folding squashes into the kept commit before them.
    struct Out {
        QString text;
        bool changed = false;
    };
    QVector<Out> out;
    for (int i = m_rows.size() - 1; i >= 0; --i) {
        const Row &r = m_rows[i];
        switch (r.op) {
        case GitRewriteStep::Drop:
            break;
        case GitRewriteStep::Squash:
            if (!out.isEmpty())
                out.last().changed = true;
            break;
        case GitRewriteStep::Split:
            out.append({tr("%1  (split into several commits)").arg(r.commit.subject), true});
            break;
        default: {
            QString subject = r.commit.subject;
            bool changed = r.op == GitRewriteStep::Reword;
            if (!r.message.isEmpty() && r.message.trimmed() != r.commit.subject) {
                subject = r.message.section(QLatin1Char('\n'), 0, 0);
                changed = true;
            }
            out.append({subject, changed});
            break;
        }
        }
    }
    // Messages of squash heads are set before their squashes are folded in,
    // so use the head's message line.
    const GitUiPalette p = gitUiPalette();
    for (int i = out.size() - 1; i >= 0; --i) {
        auto *it = new QListWidgetItem(out[i].text);
        if (out[i].changed)
            it->setForeground(QColor(p.warning));
        m_preview->addItem(it);
    }
    auto *base = new QListWidgetItem(tr("... older history stays as it is"));
    base->setForeground(QColor(p.muted));
    m_preview->addItem(base);
}

void GitRewriteDialog::showPushedWarning(const QString &message) {
    bool anyDrop = false;
    for (const Row &r : m_rows)
        anyDrop = anyDrop || r.op == GitRewriteStep::Drop;
    // Revert only stands in for a drop; for anything else the engine's "use Revert" misleads.
    m_warning->setText(message.isEmpty() || !anyDrop
                           ? tr("Some of these commits are already on a server. Rewriting them "
                                "means a force push, and anyone who has them must fetch again.")
                           : message);
    m_warning->show();
    m_force->show();
    m_revert->setVisible(anyDrop);
    setBusy(false);
}

void GitRewriteDialog::showError(const QString &message) {
    m_warning->setText(message);
    m_warning->show();
}

void GitRewriteDialog::setBusy(bool busy) {
    m_run->setEnabled(!busy);
    m_run->setText(busy ? tr("Rewriting...") : tr("Rewrite history"));
}

// ── Reset ──────────────────────────────────────────────────────────────

GitResetDialog::GitResetDialog(QWidget *parent, const QString &shortOid, const QString &branch)
    : QDialog(parent) {
    setObjectName(QStringLiteral("gitResetDialog"));
    prepare(this, tr("Reset to %1").arg(shortOid));
    auto *lay = new QVBoxLayout(this);
    lay->addWidget(new QLabel(tr("Move <b>%1</b> back to commit %2. Commits after it leave the "
                                 "branch (Undo brings them back).")
                                  .arg(branch.toHtmlEscaped(), shortOid)));
    m_soft = new QRadioButton(tr("Soft: keep the changes, ready to commit again"));
    m_soft->setObjectName(QStringLiteral("resetSoft"));
    m_mixed = new QRadioButton(tr("Mixed: keep the changes as unsaved edits"));
    m_mixed->setObjectName(QStringLiteral("resetMixed"));
    m_hard = new QRadioButton(tr("Hard: throw the changes away"));
    m_hard->setObjectName(QStringLiteral("resetHard"));
    m_mixed->setChecked(true);
    lay->addWidget(m_soft);
    lay->addWidget(m_mixed);
    lay->addWidget(m_hard);
    m_warn = new QLabel(tr("Hard reset also throws away every change you have not committed. "
                           "Those can't be brought back."));
    m_warn->setProperty("warn", true);
    m_warn->setWordWrap(true);
    m_warn->hide();
    lay->addWidget(m_warn);
    auto *buttons = new QHBoxLayout;
    buttons->addStretch();
    auto *cancel = makeCancel(tr("Cancel"));
    auto *ok = makeButton(tr("Reset"), QStringLiteral("primary"));
    ok->setObjectName(QStringLiteral("resetOk"));
    ok->setToolTip(tr("Move your branch to this commit as chosen above. A copy of your files is "
                      "kept, so Undo in Activity brings them back."));
    buttons->addWidget(cancel);
    buttons->addWidget(ok);
    lay->addLayout(buttons);
    auto sync = [this, ok]() {
        m_warn->setVisible(m_hard->isChecked());
        ok->setProperty("role", m_hard->isChecked() ? QStringLiteral("dangerSolid")
                                                    : QStringLiteral("primary"));
        repolish(ok);
    };
    for (QRadioButton *r : {m_soft, m_mixed, m_hard})
        connect(r, &QRadioButton::toggled, this, sync);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(ok, &QPushButton::clicked, this, [this]() {
        emit resetRequested(mode());
        accept();
    });
    enterPresses(this, ok);
}

QString GitResetDialog::mode() const {
    if (m_soft->isChecked())
        return QStringLiteral("soft");
    if (m_hard->isChecked())
        return QStringLiteral("hard");
    return QStringLiteral("mixed");
}

void GitResetDialog::setMode(const QString &mode) {
    if (mode == QLatin1String("soft"))
        m_soft->setChecked(true);
    else if (mode == QLatin1String("hard"))
        m_hard->setChecked(true);
    else
        m_mixed->setChecked(true);
}

// ── Tag ────────────────────────────────────────────────────────────────

GitTagDialog::GitTagDialog(QWidget *parent, const QString &shortOid) : QDialog(parent) {
    setObjectName(QStringLiteral("gitTagDialog"));
    prepare(this, tr("Tag %1").arg(shortOid));
    auto *lay = new QVBoxLayout(this);
    auto *form = new QFormLayout;
    m_name = new QLineEdit;
    m_name->setObjectName(QStringLiteral("tagName"));
    m_name->setPlaceholderText(QStringLiteral("v1.0"));
    form->addRow(tr("Name:"), m_name);
    m_message = new QLineEdit;
    m_message->setObjectName(QStringLiteral("tagMessage"));
    m_message->setPlaceholderText(tr("optional note"));
    form->addRow(tr("Note:"), m_message);
    lay->addLayout(form);
    lay->addWidget(mutedLabel(tr("A tag is a name for this exact version, such as a release "
                                 "number. Push the tag to share it.")));
    auto *buttons = new QHBoxLayout;
    buttons->addStretch();
    auto *cancel = makeCancel(tr("Cancel"));
    auto *ok = makeButton(tr("Create tag"), QStringLiteral("primary"));
    ok->setObjectName(QStringLiteral("tagOk"));
    ok->setToolTip(tr("Name this commit. Push the tag to share it."));
    buttons->addWidget(cancel);
    buttons->addWidget(ok);
    lay->addLayout(buttons);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(ok, &QPushButton::clicked, this, [this]() {
        const QString n = m_name->text().trimmed();
        if (n.isEmpty())
            return;
        emit tagRequested(n, m_message->text().trimmed());
        accept();
    });
    enterPresses(this, ok);
}

// ── Undo with a choice ─────────────────────────────────────────────────

GitUndoDialog::GitUndoDialog(QWidget *parent, const GitActivityEntry &entry)
    : QDialog(parent), m_options(entry.undoOptions) {
    setObjectName(QStringLiteral("gitUndoDialog"));
    prepare(this, tr("Undo: %1").arg(entry.title));
    setMinimumWidth(480);
    auto *lay = new QVBoxLayout(this);
    if (m_options.isEmpty()) {
        // One way to undo: say what it does before it runs.
        auto *what = new QLabel(tr("This puts things back as they were before:"));
        what->setWordWrap(true);
        lay->addWidget(what);
        auto *which = new QLabel(entry.title);
        which->setObjectName(QStringLiteral("undoWhat"));
        which->setWordWrap(true);
        QFont bf = which->font();
        bf.setBold(true);
        which->setFont(bf);
        lay->addWidget(which);
        if (!entry.explanation.isEmpty())
            lay->addWidget(mutedLabel(entry.explanation));
    } else {
        lay->addWidget(new QLabel(tr("How should this be undone?")));
    }
    m_group = new QButtonGroup(this);
    const GitUiPalette p = gitUiPalette();
    for (int i = 0; i < m_options.size(); ++i) {
        const GitUndoOption &o = m_options[i];
        auto *rb = new QRadioButton(o.label);
        rb->setObjectName(QStringLiteral("undoOption_") + o.id);
        if (o.dangerous)
            rb->setStyleSheet(QStringLiteral("color: %1; font-weight: 600;").arg(p.danger));
        m_group->addButton(rb, i);
        lay->addWidget(rb);
        if (!o.detail.isEmpty()) {
            auto *d = mutedLabel(o.detail);
            d->setContentsMargins(24, 0, 0, 6);
            lay->addWidget(d);
        }
    }
    m_warn = new QLabel(tr("This rewrites the branch on the server. Anyone who already fetched "
                           "it will have commits the server no longer has."));
    m_warn->setProperty("warn", true);
    m_warn->setWordWrap(true);
    lay->addWidget(m_warn);
    m_understood = new QCheckBox(tr("I understand, move the server back"));
    m_understood->setObjectName(QStringLiteral("undoUnderstood"));
    lay->addWidget(m_understood);
    m_word = tr("undo");
    auto *ask = new QLabel(tr("Type %1 to go ahead:").arg(QStringLiteral("<b>%1</b>").arg(m_word.toHtmlEscaped())));
    ask->setObjectName(QStringLiteral("undoTypeLabel"));
    ask->setTextFormat(Qt::RichText);
    m_type = new QLineEdit;
    m_type->setObjectName(QStringLiteral("undoType"));
    m_type->setAccessibleName(tr("Type %1 to go ahead").arg(m_word));
    m_type->setToolTip(tr("Undo changes your files or branches, so it asks for a word first."));
    ask->setBuddy(m_type);
    lay->addWidget(ask);
    lay->addWidget(m_type);
    connect(m_type, &QLineEdit::textChanged, this, [this]() { sync(); });
    auto *buttons = new QHBoxLayout;
    buttons->addStretch();
    auto *cancel = makeCancel(tr("Cancel"));
    m_ok = makeButton(tr("Undo"), QStringLiteral("primary"));
    m_ok->setObjectName(QStringLiteral("undoOk"));
    m_ok->setToolTip(tr("Put things back as described above. Type the word first."));
    buttons->addWidget(cancel);
    buttons->addWidget(m_ok);
    lay->addLayout(buttons);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_group, QOverload<QAbstractButton *>::of(&QButtonGroup::buttonClicked), this,
            [this]() { sync(); });
    connect(m_understood, &QCheckBox::toggled, this, [this]() { sync(); });
    connect(m_ok, &QPushButton::clicked, this, [this]() {
        if (m_options.isEmpty()) {
            emit undoRequested(QString(), false);
            accept();
            return;
        }
        const int i = m_group->checkedId();
        if (i < 0 || i >= m_options.size())
            return;
        emit undoRequested(m_options[i].id, m_options[i].requiresConfirm);
        accept();
    });
    // The safe option is chosen first.
    int first = 0;
    for (int i = 0; i < m_options.size(); ++i)
        if (!m_options[i].dangerous) {
            first = i;
            break;
        }
    if (auto *b = m_group->button(first))
        b->setChecked(true);
    sync();
    // Enter never undoes by itself: the word is typed, then Undo is pressed.
    enterPresses(this, cancel);
}

void GitUndoDialog::typeWord() {
    m_type->setText(m_word);
}

void GitUndoDialog::choose(const QString &optionId) {
    for (int i = 0; i < m_options.size(); ++i)
        if (m_options[i].id == optionId)
            if (auto *b = m_group->button(i))
                b->setChecked(true);
    sync();
}

void GitUndoDialog::setUnderstood(bool on) {
    m_understood->setChecked(on);
    sync();
}

void GitUndoDialog::sync() {
    const int i = m_group->checkedId();
    const bool risky = i >= 0 && i < m_options.size() && m_options[i].requiresConfirm;
    const bool dangerous = i >= 0 && i < m_options.size() && m_options[i].dangerous;
    m_warn->setVisible(dangerous);
    m_understood->setVisible(risky);
    const bool typed = m_type && typedWordMatches(m_type->text(), m_word, QStringLiteral("undo"));
    m_ok->setEnabled(typed && (m_options.isEmpty() || (i >= 0 && (!risky || m_understood->isChecked()))));
    m_ok->setToolTip(typed ? tr("Put things back as described above.")
                           : tr("Type %1 above first.").arg(m_word));
    m_ok->setProperty("role", dangerous ? QStringLiteral("dangerSolid") : QStringLiteral("primary"));
    repolish(m_ok);
}
