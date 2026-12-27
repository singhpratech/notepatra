// SPDX-License-Identifier: GPL-3.0-or-later
#include "git_history_model.h"

#include <QAbstractItemView>
#include <QApplication>
#include <QEvent>
#include <QLocale>
#include <QPainter>
#include <QPainterPath>
#include <QScrollBar>
#include <QTimer>

// ── Lanes ──────────────────────────────────────────────────────────────

int GitGraphRow::width() const {
    int w = lane + 1;
    for (const GitGraphLine &l : up)
        w = qMax(w, qMax<int>(l.from, l.to) + 1);
    for (const GitGraphLine &l : down)
        w = qMax(w, qMax<int>(l.from, l.to) + 1);
    return w;
}

void GitLaneBuilder::reset() {
    m_lanes.clear();
    m_colors.clear();
    m_nextColor = 0;
    m_max = 1;
}

int GitLaneBuilder::freeSlot() {
    for (int i = 0; i < m_lanes.size(); ++i)
        if (m_lanes.at(i).isEmpty())
            return i;
    m_lanes.append(QString());
    m_colors.append(0);
    return m_lanes.size() - 1;
}

GitGraphRow GitLaneBuilder::add(const QString &oid, const QStringList &parents) {
    GitGraphRow row;
    const QVector<QString> before = m_lanes;
    const QVector<qint16> beforeColors = m_colors;
    int col = m_lanes.indexOf(oid);
    if (col < 0) {
        col = freeSlot();
        m_lanes[col] = oid;
        m_colors[col] = m_nextColor++ % 8;
    }
    row.lane = qint16(col);
    row.color = m_colors.at(col);
    for (int i = 0; i < before.size(); ++i) {
        if (before.at(i).isEmpty())
            continue;
        row.up.append(GitGraphLine{qint16(i), qint16(before.at(i) == oid ? col : i),
                                   beforeColors.at(i)});
    }
    // Other lanes that waited for this commit end here.
    for (int i = 0; i < m_lanes.size(); ++i)
        if (i != col && m_lanes.at(i) == oid)
            m_lanes[i].clear();
    QVector<int> extra;
    if (parents.isEmpty()) {
        m_lanes[col].clear();
    } else {
        m_lanes[col] = parents.first();
        for (int k = 1; k < parents.size(); ++k) {
            int j = m_lanes.indexOf(parents.at(k));
            if (j < 0) {
                j = freeSlot();
                m_lanes[j] = parents.at(k);
                m_colors[j] = m_nextColor++ % 8;
            }
            extra.append(j);
        }
    }
    for (int i = 0; i < m_lanes.size(); ++i) {
        if (m_lanes.at(i).isEmpty())
            continue;
        if (i == col) {
            row.down.append(GitGraphLine{qint16(col), qint16(col), m_colors.at(col)});
            continue;
        }
        const bool passing = i < before.size() && !before.at(i).isEmpty() && before.at(i) != oid;
        if (extra.contains(i))
            row.down.append(GitGraphLine{qint16(col), qint16(i), m_colors.at(i)});
        if (passing || !extra.contains(i))
            row.down.append(GitGraphLine{qint16(i), qint16(i), m_colors.at(i)});
    }
    while (!m_lanes.isEmpty() && m_lanes.last().isEmpty()) {
        m_lanes.removeLast();
        m_colors.removeLast();
    }
    m_max = qMax(m_max, row.width());
    return row;
}

// ── Model ──────────────────────────────────────────────────────────────

GitHistoryModel::GitHistoryModel(QObject *parent) : QAbstractTableModel(parent) {}

void GitHistoryModel::setEngine(GitEngine *engine) {
    m_engine = engine;
    m_refillTo = 0;
    reload();
}

void GitHistoryModel::setAllRefs(bool all) {
    m_allRefs = all;
}

void GitHistoryModel::setPageSize(int n) {
    m_pageSize = qMax(20, n);
}

void GitHistoryModel::reload(int atLeast) {
    // A reload during a reload still brings back what the first one was after.
    m_refillTo = qMax(atLeast, isRefilling() ? m_refillTo : 0);
    beginResetModel();
    ++m_generation;
    m_commits.clear();
    m_graph.clear();
    m_rowOf.clear();
    m_lanes.reset();
    m_loading = false;
    m_hasMore = m_engine != nullptr;
    endResetModel();
    if (m_hasMore)
        loadPage();
}

void GitHistoryModel::followView(QAbstractItemView *view) {
    if (!view)
        return;
    m_views.append(view);
    QScrollBar *bar = view->verticalScrollBar();
    connect(bar, &QScrollBar::valueChanged, this, &GitHistoryModel::scheduleTopUp);
    connect(bar, &QScrollBar::rangeChanged, this, &GitHistoryModel::scheduleTopUp);
    // Shown (its tab or page came up) or resized taller: fill the screen.
    view->viewport()->installEventFilter(this);
}

bool GitHistoryModel::eventFilter(QObject *watched, QEvent *event) {
    if (event->type() == QEvent::Show || event->type() == QEvent::Resize)
        scheduleTopUp();
    return QAbstractTableModel::eventFilter(watched, event);
}

void GitHistoryModel::scheduleTopUp() {
    if (m_topUpQueued || !m_hasMore || m_loading)
        return;
    m_topUpQueued = true;
    // After the view has laid out the rows it was just given.
    QTimer::singleShot(0, this, [this]() {
        m_topUpQueued = false;
        topUp();
    });
}

void GitHistoryModel::topUp() {
    if (!m_hasMore || m_loading)
        return;
    for (const QPointer<QAbstractItemView> &v : qAsConst(m_views)) {
        if (!v || !v->isVisible() || v->model() != this)
            continue;
        QWidget *vp = v->viewport();
        const int rowH = m_commits.isEmpty() ? 0 : v->sizeHintForRow(0);
        const int screen = vp->height() / qMax(1, rowH > 0 ? rowH : vp->fontMetrics().height()) + 1;
        const QModelIndex bottom = v->indexAt(QPoint(1, vp->height() - 1));
        const int lastShown = bottom.isValid() ? bottom.row() : m_commits.size() - 1;
        if (m_commits.size() - 1 - lastShown <= screen) {
            loadPage();
            return;
        }
    }
}

void GitHistoryModel::loadPage() {
    if (!m_engine || m_loading)
        return;
    m_loading = true;
    GitLogQuery q;
    q.skip = m_commits.size();
    q.limit = isRefilling() ? qBound(m_pageSize, m_refillTo - m_commits.size(), kRefillPage)
                            : m_pageSize;
    q.allRefs = m_allRefs;
    const int gen = m_generation;
    QPointer<GitHistoryModel> self(this);
    m_engine->log(q, [self, gen](const GitLogPage &page) {
        if (!self || self->m_generation != gen)
            return;
        QVector<GitCommitInfo> fresh;
        for (const GitCommitInfo &c : page.commits)
            if (!self->m_rowOf.contains(c.oid))
                fresh.append(c);
        if (!fresh.isEmpty()) {
            const int first = self->m_commits.size();
            self->beginInsertRows(QModelIndex(), first, first + fresh.size() - 1);
            for (const GitCommitInfo &c : fresh) {
                self->m_rowOf.insert(c.oid, self->m_commits.size());
                self->m_commits.append(c);
                self->m_graph.append(self->m_lanes.add(c.oid, c.parents));
            }
            self->endInsertRows();
        }
        self->m_hasMore = page.hasMore && page.error.isEmpty();
        self->m_loading = false;
        if (!self->isRefilling())
            self->m_refillTo = 0;
        if (!page.error.isEmpty())
            emit self->loadFailed(page.error);
        emit self->pageLoaded(self->m_commits.size());
        if (self && self->isRefilling() && !self->m_loading)
            self->loadPage();  // the rows shown before the reload, without waiting for a scroll
        else if (self)
            self->scheduleTopUp();
    });
}

int GitHistoryModel::rowCount(const QModelIndex &parent) const {
    return parent.isValid() ? 0 : m_commits.size();
}

int GitHistoryModel::columnCount(const QModelIndex &parent) const {
    return parent.isValid() ? 0 : ColCount;
}

int GitHistoryModel::graphWidth() const {
    return qMin(m_lanes.maxLanes(), 16) * GitHistoryDelegate::kLaneW + 12;
}

static bool isHeadRefs(const QStringList &refs) {
    for (const QString &r : refs)
        if (r == QLatin1String("HEAD") || r.startsWith(QLatin1String("HEAD -> ")))
            return true;
    return false;
}

QVariant GitHistoryModel::data(const QModelIndex &index, int role) const {
    if (!index.isValid() || index.row() >= m_commits.size())
        return QVariant();
    const GitCommitInfo &c = m_commits.at(index.row());
    switch (role) {
    case Qt::DisplayRole:
        switch (index.column()) {
        case ColSubject:
            return c.subject;
        case ColAuthor:
            return c.authorName;
        case ColDate:
            return QLocale().toString(c.authorTime.toLocalTime(), QLocale::ShortFormat);
        case ColHash:
            return c.oid.left(7);
        default:
            return QVariant();
        }
    case Qt::ToolTipRole:
        if (index.column() == ColSubject)
            return c.refs.isEmpty() ? c.subject : c.subject + QStringLiteral("\n") +
                                                      c.refs.join(QStringLiteral(", "));
        if (index.column() == ColDate)
            return QLocale().toString(c.authorTime.toLocalTime(), QLocale::LongFormat);
        if (index.column() == ColAuthor)
            return c.authorEmail;
        if (index.column() == ColHash)
            return c.oid;
        return QVariant();
    case Qt::AccessibleTextRole:
        return QStringLiteral("%1, %2, %3").arg(c.subject, c.authorName, c.oid.left(7));
    case OidRole:
        return c.oid;
    case RefsRole:
        return c.refs;
    case HeadRole:
        return isHeadRefs(c.refs);
    case FullDateRole:
        return c.authorTime;
    default:
        return QVariant();
    }
}

QVariant GitHistoryModel::headerData(int section, Qt::Orientation o, int role) const {
    if (o != Qt::Horizontal || role != Qt::DisplayRole)
        return QVariant();
    switch (section) {
    case ColGraph:
        return QString();
    case ColSubject:
        return tr("Message");
    case ColAuthor:
        return tr("Author");
    case ColDate:
        return tr("Date");
    case ColHash:
        return tr("Commit");
    default:
        return QVariant();
    }
}

// ── Delegate ───────────────────────────────────────────────────────────

GitHistoryDelegate::GitHistoryDelegate(QObject *parent) : QStyledItemDelegate(parent) {}

void GitHistoryDelegate::setColors(const QColor &text, const QColor &muted, const QColor &bg,
                                   bool dark) {
    m_text = text;
    m_muted = muted;
    m_bg = bg;
    m_dark = dark;
}

QColor GitHistoryDelegate::laneColor(int i) {
    static const char *const kColors[] = {"#D9825F", "#5B9BD5", "#4CAF7A", "#D4A23C",
                                          "#A678C8", "#3FB5A5", "#E0675C", "#8A9BB0"};
    return QColor(QLatin1String(kColors[qAbs(i) % 8]));
}

QSize GitHistoryDelegate::sizeHint(const QStyleOptionViewItem &opt, const QModelIndex &idx) const {
    QSize s = QStyledItemDelegate::sizeHint(opt, idx);
    s.setHeight(qMax(s.height(), opt.fontMetrics.height() + 10));
    return s;
}

namespace {
struct Badge {
    QString text;
    QColor bg;
    bool current = false;
};

QVector<Badge> badgesFor(const QStringList &refs) {
    QVector<Badge> out;
    for (const QString &r : refs) {
        if (r.endsWith(QLatin1String("/HEAD")))
            continue;
        if (r.startsWith(QLatin1String("HEAD -> ")))
            out.append(Badge{r.mid(8), QColor(QStringLiteral("#E49A7E")), true});
        else if (r == QLatin1String("HEAD"))
            out.append(Badge{r, QColor(QStringLiteral("#E49A7E")), true});
        else if (r.startsWith(QLatin1String("tag: ")))
            out.append(Badge{r.mid(5), QColor(QStringLiteral("#F5C77E")), false});
        else if (r.contains(QLatin1Char('/')))
            out.append(Badge{r, QColor(QStringLiteral("#8FB8E0")), false});
        else
            out.append(Badge{r, QColor(QStringLiteral("#E49A7E")), false});
    }
    return out;
}
} // namespace

void GitHistoryDelegate::paint(QPainter *p, const QStyleOptionViewItem &option,
                               const QModelIndex &idx) const {
    QStyleOptionViewItem opt(option);
    initStyleOption(&opt, idx);
    const bool selected = opt.state & QStyle::State_Selected;
    const QColor fg = selected ? opt.palette.color(QPalette::HighlightedText) : m_text;
    const int col = idx.column();
    if (col == GitHistoryModel::ColAuthor || col == GitHistoryModel::ColDate ||
        col == GitHistoryModel::ColHash) {
        opt.palette.setColor(QPalette::Text, selected ? fg : m_muted);
        QStyledItemDelegate::paint(p, opt, idx);
        return;
    }
    const QString text = opt.text;
    opt.text.clear();
    const QWidget *w = opt.widget;
    QStyle *style = w ? w->style() : QApplication::style();
    style->drawControl(QStyle::CE_ItemViewItem, &opt, p, w);

    p->save();
    p->setRenderHint(QPainter::Antialiasing);
    const QRect r = opt.rect;
    if (col == GitHistoryModel::ColGraph) {
        const auto *model = qobject_cast<const GitHistoryModel *>(idx.model());
        if (!model || idx.row() >= model->rowCount()) {
            p->restore();
            return;
        }
        const GitGraphRow &g = model->graphAt(idx.row());
        const int cy = r.center().y();
        auto x = [&](int lane) { return r.left() + 8 + lane * kLaneW; };
        const int maxLane = qMax(1, (r.width() - 8) / kLaneW);
        for (const GitGraphLine &l : g.up) {
            if (l.from >= maxLane || l.to >= maxLane)
                continue;
            p->setPen(QPen(laneColor(l.color), 1.6));
            if (l.from == l.to) {
                p->drawLine(QPointF(x(l.from), r.top()), QPointF(x(l.to), cy));
            } else {
                QPainterPath path(QPointF(x(l.from), r.top()));
                path.cubicTo(QPointF(x(l.from), cy), QPointF(x(l.to), r.top()),
                             QPointF(x(l.to), cy));
                p->drawPath(path);
            }
        }
        for (const GitGraphLine &l : g.down) {
            if (l.from >= maxLane || l.to >= maxLane)
                continue;
            p->setPen(QPen(laneColor(l.color), 1.6));
            if (l.from == l.to) {
                p->drawLine(QPointF(x(l.from), cy), QPointF(x(l.to), r.bottom() + 1));
            } else {
                QPainterPath path(QPointF(x(l.from), cy));
                path.cubicTo(QPointF(x(l.from), r.bottom()), QPointF(x(l.to), cy),
                             QPointF(x(l.to), r.bottom() + 1));
                p->drawPath(path);
            }
        }
        if (g.lane < maxLane) {
            const bool head = idx.data(GitHistoryModel::HeadRole).toBool();
            const QColor c = laneColor(g.color);
            p->setPen(QPen(head ? fg : c.darker(130), head ? 2.0 : 1.0));
            p->setBrush(c);
            p->drawEllipse(QPointF(x(g.lane), cy), head ? 5.0 : 4.0, head ? 5.0 : 4.0);
        }
        p->restore();
        return;
    }
    // Subject: ref badges, then the elided text.
    int left = r.left() + 4;
    const QFontMetrics fm(opt.font);
    QFont bf = opt.font;
    bf.setPointSizeF(qMax(6.0, bf.pointSizeF() - 1));
    bf.setBold(true);
    const QFontMetrics bfm(bf);
    p->setFont(bf);
    for (const Badge &b : badgesFor(idx.data(GitHistoryModel::RefsRole).toStringList())) {
        const int bw = bfm.horizontalAdvance(b.text) + 10;
        if (left + bw > r.right() - 40)
            break;
        const QRectF br(left, r.center().y() - bfm.height() / 2.0 - 1, bw, bfm.height() + 2);
        p->setPen(b.current ? QPen(fg, 1.2) : Qt::NoPen);
        p->setBrush(b.bg);
        p->drawRoundedRect(br, 4, 4);
        p->setPen(QColor(QStringLiteral("#1B1C1F")));
        p->drawText(br, Qt::AlignCenter, b.text);
        left += bw + 5;
    }
    p->setFont(opt.font);
    p->setPen(fg);
    const QRect textRect(left, r.top(), r.right() - left - 4, r.height());
    p->drawText(textRect, Qt::AlignVCenter | Qt::AlignLeft,
                fm.elidedText(text, Qt::ElideRight, textRect.width()));
    p->restore();
}
