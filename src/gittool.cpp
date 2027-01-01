// SPDX-License-Identifier: GPL-3.0-or-later
#include "gittool.h"

#include "git_engine_registry.h"
#include "git_history_model.h"
#include "git_host.h"
#include "git_office_diff.h"
#include "gittool_dialogs.h"
#include "rustbridge.h"
#include "shortcut_hints.h"
#include "terminal.h"
#include "ui_retranslate.h"
#include "unicode_text.h"

#include <QApplication>
#include <QButtonGroup>
#include <QClipboard>
#include <QComboBox>
#include <QDateTime>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFileSystemWatcher>
#include <QHideEvent>
#include <QShortcut>
#include <QTextCodec>
#include <QFontDatabase>
#include <QFutureWatcher>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QListView>
#include <QLocale>
#include <QTime>
#include <QMenu>
#include <QPainter>
#include <QPainterPath>
#include <QPlainTextEdit>
#include <QProcess>
#include <QProgressBar>
#include <QPushButton>
#include <QRegularExpression>
#include <QResizeEvent>
#include <QScrollArea>
#include <QListWidget>
#include <QScrollBar>
#include <QSet>
#include <QSettings>
#include <QShowEvent>
#include <QSignalBlocker>
#include <QSplitter>
#include <QStackedWidget>
#include <QStandardPaths>
#include <QStyle>
#include <QStyleOption>
#include <QStyledItemDelegate>
#include <QTabWidget>
#include <QTextBrowser>
#include <QTimer>
#include <QToolButton>
#include <QTreeView>
#include <QTreeWidget>
#include <QTreeWidgetItemIterator>
#include <QVBoxLayout>

#include <memory>
#include <QtConcurrent/QtConcurrentRun>

#include <algorithm>

namespace {

enum Page { PageNotRepo = 0, PageFull = 1, PageSimple = 2, PageDiff = 3 };
enum SidebarKind {
    KindSection = 1,
    KindBranch,
    KindRemote,
    KindRemoteUrl,
    KindRemoteBranch,
    KindTag,
    KindStash
};
constexpr int RoleKind = Qt::UserRole + 1;
constexpr int RoleName = Qt::UserRole + 2;
constexpr int RoleExtra = Qt::UserRole + 3;
constexpr int RolePath = Qt::UserRole + 4;
constexpr int RoleStatus = Qt::UserRole + 5;
constexpr int RoleOrig = Qt::UserRole + 6;
constexpr int RoleUntracked = Qt::UserRole + 7;
constexpr int RoleEntryId = Qt::UserRole + 8;

// The keyboard twin of a list's mouse: Enter on a row does what a click on
// it does, and Shift+F10 opens the list's menu at the row, as the Menu key
// does (keyboards without one have Shift+F10).
class GitRowKeys : public QObject {
public:
    GitRowKeys(QAbstractItemView *view, std::function<void()> enter)
        : QObject(view), m_view(view), m_enter(std::move(enter)) {
        view->installEventFilter(this);
    }

protected:
    bool eventFilter(QObject *o, QEvent *ev) override {
        if (o != m_view || ev->type() != QEvent::KeyPress)
            return false;
        auto *k = static_cast<QKeyEvent *>(ev);
        const Qt::KeyboardModifiers mods = k->modifiers() & ~Qt::KeypadModifier;
        const QModelIndex cur = m_view->currentIndex();
        if ((k->key() == Qt::Key_Return || k->key() == Qt::Key_Enter) && mods == Qt::NoModifier &&
            m_enter && cur.isValid()) {
            m_enter();
            return true;
        }
        if (k->key() == Qt::Key_F10 && mods == Qt::ShiftModifier &&
            m_view->contextMenuPolicy() == Qt::CustomContextMenu) {
            const QRect r = m_view->visualRect(cur);
            emit m_view->customContextMenuRequested(r.isValid() ? r.center() : QPoint(8, 8));
            return true;
        }
        return false;
    }

private:
    QAbstractItemView *m_view;
    std::function<void()> m_enter;
};

// A "⋯" button at the right end of the row under the mouse (or, with the
// mouse elsewhere, the selected row): the same menu as a right-click, for
// people who never right-click. One button per list, moved to the row.
class GitRowMenuButton : public QObject {
public:
    explicit GitRowMenuButton(QAbstractItemView *view) : QObject(view), m_view(view) {
        m_btn = new QToolButton(view->viewport());
        m_btn->setObjectName(view->objectName() + QStringLiteral("RowMenu"));
        m_btn->setText(QString(QChar(0x22EF)));
        m_btn->setToolTip(QCoreApplication::translate(
            "GitToolWidget", "What you can do with this row (the same menu as a right-click)"));
        m_btn->setAccessibleName(QCoreApplication::translate("GitToolWidget", "Row menu"));
        m_btn->setAutoRaise(true);
        m_btn->setFocusPolicy(Qt::NoFocus); // keyboards have Shift+F10 and the Menu key
        m_btn->hide();
        view->viewport()->setMouseTracking(true);
        view->viewport()->installEventFilter(this);
        QObject::connect(view->verticalScrollBar(), &QScrollBar::valueChanged, this,
                         [this]() { place(); });
        if (view->selectionModel())
            QObject::connect(view->selectionModel(), &QItemSelectionModel::currentChanged, this,
                             [this]() { place(); });
        QObject::connect(m_btn, &QToolButton::clicked, this, [this]() {
            const QModelIndex row = shownRow();
            if (!row.isValid())
                return;
            m_view->setCurrentIndex(row);
            const QRect r = rowRect(row);
            // A point on the row, at the button: the menu opens there.
            emit m_view->customContextMenuRequested(QPoint(m_btn->x(), r.center().y()));
        });
    }

protected:
    bool eventFilter(QObject *, QEvent *ev) override {
        switch (ev->type()) {
        case QEvent::MouseMove: {
            const QPoint p = static_cast<QMouseEvent *>(ev)->pos();
            if (!m_btn->isVisible() || !m_btn->geometry().contains(p))
                m_hover = QPersistentModelIndex(m_view->indexAt(p));
            place();
            break;
        }
        case QEvent::Leave:
            if (!m_btn->underMouse())
                m_hover = QPersistentModelIndex();
            place();
            break;
        case QEvent::Resize:
        case QEvent::Show:
            place();
            break;
        default:
            break;
        }
        return false;
    }

private:
    QModelIndex shownRow() const {
        const QModelIndex i = m_hover.isValid() ? QModelIndex(m_hover) : m_view->currentIndex();
        return i.isValid() ? i.sibling(i.row(), 0) : QModelIndex();
    }
    QRect rowRect(const QModelIndex &row) const {
        QRect r = m_view->visualRect(row);
        r.setLeft(0);
        r.setRight(m_view->viewport()->width() - 1);
        return r;
    }
    void place() {
        const QModelIndex row = shownRow();
        const QRect r = row.isValid() ? rowRect(row) : QRect();
        if (!r.isValid() || !m_view->viewport()->rect().intersects(r)) {
            m_btn->hide();
            return;
        }
        const int h = qMax(16, qMin(r.height() - 2, m_btn->sizeHint().height()));
        const int w = qMax(h, m_btn->sizeHint().width());
        m_btn->setGeometry(r.right() - w - 2, r.top() + (r.height() - h) / 2, w, h);
        m_btn->show();
        m_btn->raise();
    }
    QAbstractItemView *m_view;
    QToolButton *m_btn = nullptr;
    QPersistentModelIndex m_hover;
};

QPushButton *button(const QString &text, const QString &tip, const QString &name,
                    const QString &role = QString()) {
    auto *b = new QPushButton(text);
    b->setToolTip(tip);
    b->setObjectName(name);
    b->setAutoDefault(false);
    if (!role.isEmpty())
        b->setProperty("role", role);
    return b;
}

QLabel *muted(const QString &text) {
    auto *l = new QLabel(text);
    l->setProperty("muted", true);
    l->setWordWrap(true);
    return l;
}

QLabel *heading(const QString &text) {
    auto *l = new QLabel(text);
    l->setProperty("heading", true);
    return l;
}

QString shortOid(const QString &oid) {
    return oid.left(7);
}

// What a merge in progress brings in, read from what git wrote for it (a
// merge typed in a terminal has no Git tool entry to name it): the names in
// MERGE_MSG ("Merge branch 'x'", "Merge remote-tracking branch 'origin/x'",
// "Merge tag 'v1'", "Merge branches 'a' and 'b'"), else the branch at
// MERGE_HEAD, else its short id. Empty when git wrote neither.
QString mergeSourceOnDisk(const QString &gitDir, const QVector<GitBranchInfo> &branches) {
    if (gitDir.isEmpty())
        return QString();
    const QDir g(gitDir);
    QFile msg(g.filePath(QStringLiteral("MERGE_MSG")));
    if (msg.open(QIODevice::ReadOnly)) {
        const QString first = QString::fromUtf8(msg.readLine(4096)).trimmed();
        static const QRegularExpression head(QStringLiteral(
            "^Merge (?:remote-tracking )?(?:branch|branches|tag|tags|commit|commits) '"));
        if (head.match(first).hasMatch()) {
            QString names = first;
            const int into = names.lastIndexOf(QLatin1String("' into "));
            if (into > 0)
                names.truncate(into + 1);
            static const QRegularExpression quoted(QStringLiteral("'([^']+)'"));
            QStringList found;
            auto it = quoted.globalMatch(names);
            while (it.hasNext())
                found << it.next().captured(1);
            if (!found.isEmpty())
                return found.join(QStringLiteral(", "));
        }
    }
    QFile mh(g.filePath(QStringLiteral("MERGE_HEAD")));
    if (!mh.open(QIODevice::ReadOnly))
        return QString();
    const QString oid = QString::fromLatin1(mh.readLine(256)).trimmed();
    if (oid.isEmpty())
        return QString();
    QString remote;
    for (const GitBranchInfo &b : branches) {
        if (b.oid != oid || b.isHead)
            continue;
        if (!b.isRemote)
            return b.name;
        if (remote.isEmpty())
            remote = b.name;
    }
    return remote.isEmpty() ? shortOid(oid) : remote;
}

// What a column heading needs to show its whole text (padding, sort arrow).
int headingWidth(QHeaderView *h, int section) {
    if (!h->model())
        return 0;
    const QString t = h->model()->headerData(section, h->orientation()).toString();
    if (t.isEmpty())
        return 0;
    QStyleOptionHeader opt;
    opt.initFrom(h);
    opt.section = section;
    opt.text = t;
    opt.orientation = h->orientation();
    opt.fontMetrics = h->fontMetrics();
    if (h->isSortIndicatorShown() && h->sortIndicatorSection() == section)
        opt.sortIndicator = h->sortIndicatorOrder() == Qt::AscendingOrder
                                ? QStyleOptionHeader::SortDown
                                : QStyleOptionHeader::SortUp;
    return h->style()->sizeFromContents(QStyle::CT_HeaderSection, &opt, QSize(), h).width();
}

// Columns of a set width are never narrower than their heading.
void fitHeadings(QTreeView *v) {
    QHeaderView *h = v->header();
    if (!h || v->isHeaderHidden() || !v->model())
        return;
    for (int i = 0; i < h->count(); ++i) {
        if (h->isSectionHidden(i) || h->sectionResizeMode(i) != QHeaderView::Interactive)
            continue;
        const int need = headingWidth(h, i);
        if (h->sectionSize(i) < need)
            h->resizeSection(i, need);
    }
}

// A box is never narrower than its hint (the grey text shown while empty).
void keepHintWhole(QLineEdit *e) {
    const QString hint = e->placeholderText();
    QStyleOptionFrame opt;
    opt.initFrom(e);
    opt.rect = QRect(0, 0, 400, qMax(e->height(), e->sizeHint().height()));
    opt.lineWidth = e->hasFrame() ? e->style()->pixelMetric(QStyle::PM_DefaultFrameWidth, &opt, e)
                                  : 0;
    const QRect inner = e->style()->subElementRect(QStyle::SE_LineEditContents, &opt, e);
    const int chrome = 400 - inner.width() + 4 + e->textMargins().left() + e->textMargins().right();
    e->setMinimumWidth(hint.isEmpty() ? 0 : e->fontMetrics().horizontalAdvance(hint) + chrome + 2);
}

QString relativeTime(const QDateTime &t) {
    const qint64 s = t.secsTo(QDateTime::currentDateTime());
    if (s < 60)
        return GitToolWidget::tr("just now");
    if (s < 3600)
        return GitToolWidget::tr("%n minute(s) ago", nullptr, int(s / 60));
    if (s < 86400)
        return GitToolWidget::tr("%n hour(s) ago", nullptr, int(s / 3600));
    if (s < 7 * 86400)
        return GitToolWidget::tr("%n day(s) ago", nullptr, int(s / 86400));
    return QLocale().toString(t.toLocalTime().date(), QLocale::ShortFormat);
}

QString sourceName(GitSource s) {
    switch (s) {
    case GitSource::Terminal:
        return GitToolWidget::tr("terminal");
    case GitSource::Mcp:
        return GitToolWidget::tr("MCP");
    case GitSource::Button:
        break;
    }
    return GitToolWidget::tr("button");
}

QString stripAnsi(QString s) {
    static const QRegularExpression csi(QStringLiteral("\x1B\\[[0-9;?]*[ -/]*[@-~]"));
    static const QRegularExpression osc(QStringLiteral("\x1B\\][^\x07\x1B]*(\x07|\x1B\\\\)"));
    s.remove(osc);
    s.remove(csi);
    s.remove(QLatin1Char('\r'));
    return s;
}

bool looksBinary(const QByteArray &b) {
    // UTF-16 and UTF-32 text has NUL bytes too: a BOM says it is text.
    if (QTextCodec::codecForUtfText(b, nullptr))
        return false;
    return b.left(8000).contains('\0');
}

QString statusWord(QChar st, bool untracked, bool conflicted) {
    if (conflicted)
        return GitToolWidget::tr("Conflict");
    if (untracked)
        return GitToolWidget::tr("New");
    switch (st.toLatin1()) {
    case 'A':
        return GitToolWidget::tr("Added");
    case 'D':
        return GitToolWidget::tr("Deleted");
    case 'R':
        return GitToolWidget::tr("Renamed");
    case 'C':
        return GitToolWidget::tr("Copied");
    case 'T':
        return GitToolWidget::tr("Type changed");
    default:
        return GitToolWidget::tr("Changed");
    }
}

// A small round step marker: done (filled, with a tick) or open (ring).
QPixmap stepPixmap(bool done, int number, const GitUiPalette &p) {
    const qreal dpr = qApp->devicePixelRatio();
    QPixmap pm(QSize(22, 22) * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter g(&pm);
    g.setRenderHint(QPainter::Antialiasing);
    const QRectF r(2, 2, 18, 18);
    if (done) {
        g.setPen(Qt::NoPen);
        g.setBrush(QColor(p.success));
        g.drawEllipse(r);
        QPen pen(QColor(p.dark ? QStringLiteral("#1B1C1F") : QStringLiteral("#FFFFFF")), 2.2);
        pen.setCapStyle(Qt::RoundCap);
        pen.setJoinStyle(Qt::RoundJoin);
        g.setPen(pen);
        QPainterPath tick;
        tick.moveTo(6.5, 11.2);
        tick.lineTo(9.6, 14.2);
        tick.lineTo(15.5, 7.8);
        g.drawPath(tick);
    } else {
        g.setPen(QPen(QColor(p.muted), 1.4));
        g.setBrush(Qt::NoBrush);
        g.drawEllipse(r);
        g.setPen(QColor(p.text));
        QFont f = qApp->font();
        f.setPointSizeF(8);
        f.setBold(true);
        g.setFont(f);
        g.drawText(r, Qt::AlignCenter, QString::number(number));
    }
    return pm;
}

// A rounded host badge ("GitHub") for a remote row.
QIcon hostBadge(GitHost::Kind kind) {
    const QString text = GitHost::kindName(kind);
    QFont f = qApp->font();
    f.setPointSizeF(qMax(6.5, f.pointSizeF() - 1.5));
    f.setBold(true);
    const QFontMetrics fm(f);
    const int w = fm.horizontalAdvance(text) + 10;
    const int h = fm.height() + 2;
    const qreal dpr = qApp->devicePixelRatio();
    QPixmap pm(QSize(w, h) * dpr);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter g(&pm);
    g.setRenderHint(QPainter::Antialiasing);
    g.setPen(Qt::NoPen);
    g.setBrush(GitHost::badgeColor(kind));
    g.drawRoundedRect(QRectF(0, 0, w, h), 4, 4);
    g.setPen(QColor(QStringLiteral("#1B1C1F")));
    g.setFont(f);
    g.drawText(QRectF(0, 0, w, h), Qt::AlignCenter, text);
    return QIcon(pm);
}

// Simple mode's timeline: a dot on a line, the message, when and who.
class VersionDelegate : public QStyledItemDelegate {
  public:
    using QStyledItemDelegate::QStyledItemDelegate;
    GitUiPalette pal;
    QSize sizeHint(const QStyleOptionViewItem &opt, const QModelIndex &) const override {
        return QSize(200, opt.fontMetrics.height() * 2 + 18);
    }
    void paint(QPainter *p, const QStyleOptionViewItem &opt, const QModelIndex &idx) const override {
        p->save();
        p->setRenderHint(QPainter::Antialiasing);
        const QRect r = opt.rect;
        const bool sel = opt.state & QStyle::State_Selected;
        if (sel)
            p->fillRect(r, QColor(pal.selection));
        else if (opt.state & QStyle::State_MouseOver)
            p->fillRect(r, QColor(pal.hover));
        const int x = r.left() + 18;
        p->setPen(QPen(QColor(pal.border), 2));
        if (idx.row() > 0)
            p->drawLine(x, r.top(), x, r.center().y());
        if (idx.row() + 1 < idx.model()->rowCount())
            p->drawLine(x, r.center().y(), x, r.bottom() + 1);
        p->setPen(Qt::NoPen);
        p->setBrush(QColor(idx.row() == 0 ? pal.primary : pal.muted));
        p->drawEllipse(QPointF(x, r.center().y()), 5, 5);
        const QString subject = idx.sibling(idx.row(), GitHistoryModel::ColSubject).data().toString();
        const QDateTime when = idx.data(GitHistoryModel::FullDateRole).toDateTime();
        const QString who = idx.sibling(idx.row(), GitHistoryModel::ColAuthor).data().toString();
        QFont bold = opt.font;
        bold.setBold(true);
        const QFontMetrics bfm(bold);
        const int tx = x + 18;
        const int tw = r.right() - tx - 8;
        p->setFont(bold);
        p->setPen(QColor(pal.text));
        p->drawText(QRect(tx, r.top() + 6, tw, bfm.height()), Qt::AlignLeft | Qt::AlignVCenter,
                    bfm.elidedText(subject, Qt::ElideRight, tw));
        p->setFont(opt.font);
        p->setPen(QColor(pal.muted));
        const QString meta =
            GitToolWidget::tr("%1 by %2 \u00B7 %3")
                .arg(relativeTime(when), who,
                     shortOid(idx.data(GitHistoryModel::OidRole).toString()));
        p->drawText(QRect(tx, r.top() + 8 + bfm.height(), tw, opt.fontMetrics.height()),
                    Qt::AlignLeft | Qt::AlignVCenter,
                    opt.fontMetrics.elidedText(meta, Qt::ElideRight, tw));
        p->restore();
    }
};

} // namespace

// ── Construction ───────────────────────────────────────────────────────

GitToolWidget::GitToolWidget(QWidget *parent) : QWidget(parent) {
    setObjectName(QStringLiteral("gitTool"));
    setAttribute(Qt::WA_StyledBackground, true);
    QSettings s;
    m_mode = s.value(QStringLiteral("GitTool/mode")).toString() == QLatin1String("simple") ? Simple
                                                                                          : Full;
    m_gitWatch = new QFileSystemWatcher(this);
    m_gitWatchTimer = new QTimer(this);
    m_gitWatchTimer->setSingleShot(true);
    connect(m_gitWatch, &QFileSystemWatcher::directoryChanged, this,
            &GitToolWidget::onGitDirChanged);
    connect(m_gitWatch, &QFileSystemWatcher::fileChanged, this, &GitToolWidget::onGitDirChanged);
    connect(m_gitWatchTimer, &QTimer::timeout, this, &GitToolWidget::onGitWatchTimeout);
    buildUi();
    applyTheme();
    setMode(m_mode);
    setGuideVisible(!s.value(QStringLiteral("GitTool/guideHidden"), false).toBool());
    m_activity->viewport()->installEventFilter(this);
    m_bottomSplit->installEventFilter(this);
    updateActivityButtons(); // Undo says what it needs, from the start
    fitTexts();
}

GitToolWidget::~GitToolWidget() {
    detach();
    if (m_helperEngine)
        delete m_helperEngine.data();
}

void GitToolWidget::buildUi() {
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);
    m_header = buildHeader();
    root->addWidget(m_header);

    // Busy strip: what is running, progress, Cancel.
    m_busyBar = new QFrame;
    m_busyBar->setObjectName(QStringLiteral("gitBar"));
    auto *bl = new QHBoxLayout(m_busyBar);
    bl->setContentsMargins(12, 4, 12, 4);
    m_busyLabel = new QLabel;
    m_busyLabel->setObjectName(QStringLiteral("busyLabel"));
    m_busyProgress = new QProgressBar;
    m_busyProgress->setMaximumWidth(220);
    m_busyProgress->setMaximumHeight(10);
    m_busyProgress->setTextVisible(false);
    m_cancelBtn = button(tr("Cancel"), tr("Stop the git command that is running now."),
                         QStringLiteral("cancelRunning"));
    bl->addWidget(m_busyLabel, 1);
    bl->addWidget(m_busyProgress);
    bl->addWidget(m_cancelBtn);
    m_busyBar->hide();
    connect(m_cancelBtn, &QPushButton::clicked, this, [this]() {
        if (m_engine)
            m_engine->cancelRunning();
        if (m_helperEngine)
            m_helperEngine->cancelRunning();
    });
    root->addWidget(m_busyBar);

    // Message strip: the last result, in plain words.
    m_msgBar = new QFrame;
    m_msgBar->setObjectName(QStringLiteral("gitBar"));
    auto *ml = new QHBoxLayout(m_msgBar);
    ml->setContentsMargins(12, 4, 6, 4);
    m_msgLabel = new QLabel;
    m_msgLabel->setObjectName(QStringLiteral("messageLabel"));
    m_msgLabel->setWordWrap(true);
    m_msgLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    auto *close = new QToolButton;
    close->setIcon(style()->standardIcon(QStyle::SP_TitleBarCloseButton));
    close->setAutoRaise(true);
    close->setToolTip(tr("Hide this message"));
    close->setAccessibleName(tr("Hide message"));
    ml->addWidget(m_msgLabel, 1);
    // The action just done can be undone from here, without going to
    // Activity (Undo still asks for its word).
    m_msgUndo = button(tr("Undo"),
                       tr("Put things back as they were before this. You type the word undo "
                          "to confirm."),
                       QStringLiteral("messageUndo"));
    m_msgUndo->hide();
    connect(m_msgUndo, &QPushButton::clicked, this, [this]() {
        if (!m_msgUndoId.isEmpty())
            undoEntry(m_msgUndoId);
    });
    ml->addWidget(m_msgUndo);
    ml->addWidget(close);
    m_msgBar->hide();
    connect(close, &QToolButton::clicked, m_msgBar, &QWidget::hide);
    root->addWidget(m_msgBar);

    // The guide scrolls when the window is short (fitPanes caps it), so
    // History and Changes keep their room.
    m_guideScroll = new QScrollArea;
    m_guideScroll->setObjectName(QStringLiteral("guideScroll"));
    m_guideScroll->setFrameShape(QFrame::NoFrame);
    m_guideScroll->setWidgetResizable(true);
    m_guideScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_guideScroll->setWidget(buildGuide());
    root->addWidget(m_guideScroll);
    root->addWidget(buildConflictBanner());

    m_vsplit = new QSplitter(Qt::Vertical);
    m_vsplit->setChildrenCollapsible(false);
    m_stack = new QStackedWidget;
    m_notRepoPage = buildNotRepoPage();
    m_fullPage = buildFullPage();
    m_simplePage = buildSimplePage();
    m_diffPage = buildDiffPage();
    m_stack->insertWidget(PageNotRepo, m_notRepoPage);
    m_stack->insertWidget(PageFull, m_fullPage);
    m_stack->insertWidget(PageSimple, m_simplePage);
    m_stack->insertWidget(PageDiff, m_diffPage);
    m_vsplit->addWidget(m_stack);
    m_vsplit->addWidget(buildBottom());
    m_vsplit->setStretchFactor(0, 3);
    m_vsplit->setStretchFactor(1, 1);
    m_vsplit->setSizes({560, 220});
    root->addWidget(m_vsplit, 1);
    // A message, the busy strip or the conflict banner came or went.
    m_vsplit->installEventFilter(this);
    connect(m_vsplit, &QSplitter::splitterMoved, this, [this]() {
        m_vsplitMoved = true;
        // Dragged up from the headings: open the log and terminal again.
        if (m_bottomRolled && m_bottomSplit->height() >= m_bottomFullMin)
            setBottomRolledUp(false);
    });
    connect(m_centerSplit, &QSplitter::splitterMoved, this, [this]() { m_centerMoved = true; });
    connect(m_bottomSplit, &QSplitter::splitterMoved, this, [this]() { m_bottomMoved = true; });
    m_stack->setCurrentIndex(PageNotRepo);
    // Full mode's repository page has Activity and Terminal as tasks; the
    // other pages (no repository yet, a diff, Simple) keep them below.
    connect(m_stack, &QStackedWidget::currentChanged, this, [this](int page) {
        placeLogAndTerminal(page == PageFull);
        scheduleFit();
    });
    // Focus: Ctrl+Alt+F in the tab (Cmd+Option+Shift+F on macOS), Esc leaves.
    auto *focusKey = new QShortcut(Shortcuts::gitFocus(), this);
    focusKey->setObjectName(QStringLiteral("focusKey"));
    focusKey->setContext(Qt::WidgetWithChildrenShortcut);
    connect(focusKey, &QShortcut::activated, this, [this]() {
        if (m_stack->currentIndex() == PageFull)
            setFocusMode(!m_focus);
    });
    m_focusEsc = new QShortcut(QKeySequence(Qt::Key_Escape), this);
    m_focusEsc->setContext(Qt::WidgetWithChildrenShortcut);
    m_focusEsc->setEnabled(false);
    connect(m_focusEsc, &QShortcut::activated, this, [this]() { setFocusMode(false); });
    // The task chosen last time.
    const QString was = QSettings().value(QStringLiteral("GitTool/task")).toString();
    int start = TaskHistory;
    for (int i = 0; i < m_taskBtns.size(); ++i)
        if (was == m_taskBtns.at(i)->objectName())
            start = i;
    showTask(start);
}

QWidget *GitToolWidget::buildHeader() {
    auto *h = new QFrame;
    h->setObjectName(QStringLiteral("gitHeader"));
    auto *l = new QHBoxLayout(h);
    l->setContentsMargins(10, 6, 10, 6);
    l->setSpacing(6);
    m_folderBtn = new QToolButton;
    m_folderBtn->setObjectName(QStringLiteral("changeFolder"));
    m_folderBtn->setIcon(style()->standardIcon(QStyle::SP_DirOpenIcon));
    m_folderBtn->setToolTip(tr("Open another folder or repository"));
    m_folderBtn->setAccessibleName(tr("Open another folder"));
    m_folderBtn->setAutoRaise(true);
    l->addWidget(m_folderBtn);
    m_repoName = new QLabel(tr("Tahni"));
    m_repoName->setObjectName(QStringLiteral("repoName"));
    QFont f = m_repoName->font();
    f.setBold(true);
    f.setPointSizeF(f.pointSizeF() + 1);
    m_repoName->setFont(f);
    l->addWidget(m_repoName);
    m_branchChip = new QLabel;
    m_branchChip->setObjectName(QStringLiteral("gitChip"));
    m_branchChip->setToolTip(tr("The branch you're on. \u2191 commits not uploaded yet, "
                                "\u2193 commits on the server you don't have yet."));
    l->addWidget(m_branchChip);
    l->addStretch(1);
    m_fetchBtn = button(tr("Fetch"),
                        tr("Check the server for new commits without changing your files "
                           "(git fetch)."),
                        QStringLiteral("fetchBtn"));
    m_pullBtn = button(tr("Pull (Get latest)"),
                       tr("Download the server's new commits and merge them into this branch "
                          "(git pull)."),
                       QStringLiteral("pullBtn"));
    m_pushBtn = button(tr("Push (Upload)"),
                       tr("Upload your saved versions (commits) to the server (git push)."),
                       QStringLiteral("pushBtn"));
    m_mergeBtn = button(tr("Merge..."),
                        tr("Bring another branch's changes into this one (git merge)."),
                        QStringLiteral("mergeBtn"));
    m_cloneBtn = button(tr("Clone..."),
                        tr("Copy a repository from a server onto this computer (git clone)."),
                        QStringLiteral("cloneBtn"));
    for (QPushButton *b : {m_fetchBtn, m_pullBtn, m_pushBtn, m_mergeBtn, m_cloneBtn})
        l->addWidget(b);
    l->addSpacing(8);
    m_simpleBtn = button(tr("Simple"), tr("Simple: save versions and bring old ones back."),
                         QStringLiteral("modeSimple"));
    m_fullBtn = button(tr("Full"), tr("Full: branches, history, remotes, tags and more."),
                       QStringLiteral("modeFull"));
    auto *modes = new QButtonGroup(h);
    modes->setExclusive(true);
    for (QPushButton *b : {m_simpleBtn, m_fullBtn}) {
        b->setCheckable(true);
        modes->addButton(b);
        l->addWidget(b);
    }
    m_guideBtn = button(tr("Guide"),
                        tr("Step by step: your name, a host, the first commit and the first push."),
                        QStringLiteral("guideBtn"));
    m_guideBtn->setCheckable(true);
    m_termBtn = button(tr("Terminal"),
                       tr("Show or hide your own terminal, open in this repository."),
                       QStringLiteral("terminalBtn"));
    m_termBtn->setCheckable(true);
    m_termBtn->setChecked(true);
    l->addWidget(m_guideBtn);
    l->addWidget(m_termBtn);
    // A narrow window: the buttons that do not fit go into More, the least
    // used first; no text is ever cut.
    auto *more = new QToolButton;
    more->setObjectName(QStringLiteral("headerMore"));
    more->setText(tr("More"));
    more->setToolTip(tr("The buttons that do not fit in this window"));
    more->setToolButtonStyle(Qt::ToolButtonTextOnly);
    l->addWidget(more);
    m_refreshBtn = new QToolButton;
    m_refreshBtn->setObjectName(QStringLiteral("refreshBtn"));
    m_refreshBtn->setIcon(style()->standardIcon(QStyle::SP_BrowserReload));
    m_refreshBtn->setToolTip(tr("Read the repository again"));
    m_refreshBtn->setAccessibleName(tr("Refresh"));
    m_refreshBtn->setAutoRaise(true);
    l->addWidget(m_refreshBtn);
    m_rows << new GitOverflowRow(h, {},
                                 {m_pullBtn, m_pushBtn, m_fetchBtn, m_guideBtn, m_termBtn,
                                  m_mergeBtn, m_cloneBtn},
                                 more);

    connect(m_fetchBtn, &QPushButton::clicked, this, &GitToolWidget::fetch);
    connect(m_pullBtn, &QPushButton::clicked, this, &GitToolWidget::pull);
    connect(m_pushBtn, &QPushButton::clicked, this, &GitToolWidget::push);
    connect(m_mergeBtn, &QPushButton::clicked, this, &GitToolWidget::showMergeDialog);
    connect(m_cloneBtn, &QPushButton::clicked, this, &GitToolWidget::showCloneDialog);
    connect(m_simpleBtn, &QPushButton::clicked, this, [this]() { setMode(Simple); });
    connect(m_fullBtn, &QPushButton::clicked, this, [this]() { setMode(Full); });
    connect(m_guideBtn, &QPushButton::toggled, this, [this](bool on) {
        // The choice first: showing it re-checks the steps, which fold the
        // guide away when they are all done and the user has not chosen.
        QSettings().setValue(QStringLiteral("GitTool/guideHidden"), !on);
        setGuideVisible(on);
    });
    connect(m_termBtn, &QPushButton::toggled, this, &GitToolWidget::setTerminalVisible);
    connect(m_refreshBtn, &QToolButton::clicked, this, &GitToolWidget::refreshAll);
    connect(m_folderBtn, &QToolButton::clicked, this, [this]() {
        const QString dir = QFileDialog::getExistingDirectory(
            this, tr("Open a folder"), m_dir.isEmpty() ? QDir::homePath() : m_dir);
        if (!dir.isEmpty())
            openFolder(dir);
    });
    return h;
}

QWidget *GitToolWidget::buildGuide() {
    m_guide = new QFrame;
    m_guide->setObjectName(QStringLiteral("gitInfo"));
    auto *outer = new QVBoxLayout(m_guide);
    outer->setContentsMargins(14, 10, 14, 10);
    outer->setSpacing(6);
    auto *wrap = new QWidget;
    auto *grid = new QHBoxLayout(wrap);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setSpacing(14);
    auto step = [this, grid](int i, const QString &title, const QString &desc) {
        auto *box = new QWidget;
        auto *v = new QVBoxLayout(box);
        v->setContentsMargins(0, 0, 0, 0);
        v->setSpacing(4);
        auto *top = new QHBoxLayout;
        m_stepIcon[i] = new QLabel;
        m_stepIcon[i]->setObjectName(QStringLiteral("guideStep%1").arg(i + 1));
        top->addWidget(m_stepIcon[i]);
        // Plain text in a bold font, not "<b>%1</b>": a live language switch
        // finds and replaces the text tr() gave.
        auto *t = new QLabel(title);
        t->setObjectName(QStringLiteral("guideTitle%1").arg(i + 1));
        t->setTextFormat(Qt::PlainText);
        t->setWordWrap(true); // a long title takes two lines, not more room
        QFont bold = t->font();
        bold.setBold(true);
        t->setFont(bold);
        top->addWidget(t, 1);
        v->addLayout(top);
        QLabel *d = muted(desc);
        v->addWidget(d);
        m_guideTitles << t;
        m_guideNotes << d;
        grid->addWidget(box, 1);
        return v;
    };
    // 1. Identity
    QVBoxLayout *s1 = step(0, tr("Tell git who you are"),
                           tr("Your name and email go on every commit you make."));
    m_idName = new QLineEdit;
    m_idName->setObjectName(QStringLiteral("identityName"));
    m_idName->setPlaceholderText(tr("Your name"));
    m_idName->setAccessibleName(tr("Your name"));
    m_idEmail = new QLineEdit;
    m_idEmail->setObjectName(QStringLiteral("identityEmail"));
    m_idEmail->setPlaceholderText(tr("you@example.com"));
    m_idEmail->setAccessibleName(tr("Your email"));
    m_idSave = button(tr("Save"), tr("Saves your name and email for all your repositories "
                                     "(git config --global)."),
                      QStringLiteral("identitySave"));
    s1->addWidget(m_idName);
    // Save goes below the email when the step is too narrow for both.
    auto *erw = new QWidget;
    auto *er = new GitFlowLayout(erw);
    er->addWidget(m_idEmail);
    er->addWidget(m_idSave);
    s1->addWidget(erw);
    m_guideBodies << m_idName << erw;
    s1->addStretch();
    connect(m_idSave, &QPushButton::clicked, this, [this]() {
        // The name and email are global: a folder without versions can set them too.
        QPointer<GitEngine> e = m_engine ? m_engine.data() : helperEngine();
        const QString n = m_idName->text().trimmed(), em = m_idEmail->text().trimmed();
        run([e, n, em](bool, GitEngine::Done d) {
            if (e)
                e->setIdentity(n, em, true, GitSource::Button, d);
        },
            [this](const GitOutcome &o) {
                // With a repository open, refreshRefs reads the identity back.
                if (o.ok && !m_engine) {
                    m_hasIdentity = true;
                    updateGuide();
                }
            });
    });
    // 2. Connect a host
    QVBoxLayout *s2 = step(1, tr("Connect a host"),
                           tr("Make an empty repository on your host, then paste its address."));
    m_hostCombo = new QComboBox;
    m_hostCombo->setObjectName(QStringLiteral("guideHost"));
    m_hostCombo->setAccessibleName(tr("Host"));
    const QVector<GitHost::Kind> hosts = {GitHost::Kind::GitHub, GitHost::Kind::GitLab,
                                          GitHost::Kind::Bitbucket, GitHost::Kind::Gitea,
                                          GitHost::Kind::Azure};
    for (GitHost::Kind k : hosts)
        m_hostCombo->addItem(k == GitHost::Kind::Gitea ? QStringLiteral("Codeberg (Forgejo)")
                                                       : GitHost::kindName(k),
                             int(k));
    s2->addWidget(m_hostCombo);
    auto *hrw = new QWidget;
    auto *hr = new GitFlowLayout(hrw);
    auto *newRepo = button(tr("Create repository"),
                           tr("Opens the host's \"new repository\" page in your browser."),
                           QStringLiteral("guideNewRepo"));
    auto *connectBtn = button(tr("Connect..."), tr("Paste the new repository's address."),
                              QStringLiteral("guideConnect"));
    hr->addWidget(newRepo);
    hr->addWidget(connectBtn);
    s2->addWidget(hrw);
    m_guideBodies << m_hostCombo << hrw;
    s2->addStretch();
    connect(newRepo, &QPushButton::clicked, this, [this]() {
        const auto k = GitHost::Kind(m_hostCombo->currentData().toInt());
        openUrl(GitHost::newRepoPage(k));
    });
    connect(connectBtn, &QPushButton::clicked, this, [this]() { showConnectDialog(); });
    // 3. First commit
    QVBoxLayout *s3 = step(2, tr("Save your first version"),
                           tr("Tick the files, write what you did, press Commit."));
    auto *goCommit = button(tr("Go to changes"), tr("Shows the files you changed."),
                            QStringLiteral("guideGoCommit"));
    s3->addWidget(goCommit);
    s3->addStretch();
    m_guideBodies << goCommit;
    connect(goCommit, &QPushButton::clicked, this, [this]() {
        if (!m_engine) {
            setMessage(tr("Turn on versions for this folder first."), QStringLiteral("warn"));
            return;
        }
        setMode(Full);
        showTask(TaskChanges);
        m_commitMsg->setFocus();
    });
    // 4. First push
    QVBoxLayout *s4 = step(3, tr("Upload it (push)"),
                           tr("Sends your commits to the host so they're safe and shareable."));
    auto *goPush = button(tr("Push (Upload)"), tr("Upload your commits to the server (git push)."),
                          QStringLiteral("guidePush"));
    s4->addWidget(goPush);
    s4->addStretch();
    m_guideBodies << goPush;
    connect(goPush, &QPushButton::clicked, this, &GitToolWidget::push);
    outer->addWidget(wrap);
    m_guideNotes << muted(
        tr("Words you will see: a commit is a saved version \u00B7 push uploads your versions "
           "\u00B7 pull downloads other people's \u00B7 a branch is a separate line of work you "
           "can merge back. Hover any button to see what it does."));
    outer->addWidget(m_guideNotes.last());
    return m_guide;
}

QWidget *GitToolWidget::buildConflictBanner() {
    m_banner = new QFrame;
    m_banner->setObjectName(QStringLiteral("gitBanner"));
    auto *v = new QVBoxLayout(m_banner);
    v->setContentsMargins(14, 8, 14, 8);
    m_bannerTitle = new QLabel;
    m_bannerTitle->setObjectName(QStringLiteral("conflictTitle"));
    m_bannerTitle->setWordWrap(true);
    v->addWidget(m_bannerTitle);
    m_bannerRows = new QVBoxLayout;
    m_bannerRows->setSpacing(2);
    v->addLayout(m_bannerRows);
    auto *btns = new QHBoxLayout;
    btns->addStretch();
    m_abortBtn = button(tr("Abort"), tr("Stop and put everything back as it was before."),
                        QStringLiteral("abortOperation"));
    m_continueBtn = button(tr("Continue"), tr("Finish once every conflict is resolved."),
                           QStringLiteral("continueOperation"), QStringLiteral("primary"));
    btns->addWidget(m_abortBtn);
    btns->addWidget(m_continueBtn);
    v->addLayout(btns);
    connect(m_continueBtn, &QPushButton::clicked, this, [this]() {
        if (!m_engine)
            return;
        const int left = m_status.conflicts().size();
        if (left > 0) {
            setMessage(tr("%n file(s) still have conflicts. Keep mine, keep theirs, or edit the "
                          "file and press Mark resolved.",
                          nullptr, left),
                       QStringLiteral("error"));
            return;
        }
        QPointer<GitEngine> e = m_engine;
        run([e](bool, GitEngine::Done d) {
            if (e)
                e->continueOperation(GitSource::Button, d);
        });
    });
    connect(m_abortBtn, &QPushButton::clicked, this, [this]() {
        if (!m_engine)
            return;
        QPointer<GitEngine> e = m_engine;
        confirm(tr("Abort"),
                tr("Stop and put the files back as they were before it started? The merge "
                   "or rebase can't be picked up again afterwards."),
                tr("Abort"), true, [this, e](bool ok) {
                    if (ok && e)
                        run([e](bool, GitEngine::Done d) {
                            e->abortOperation(GitSource::Button, d);
                        });
                });
    });
    m_banner->hide();
    return m_banner;
}

// ── Full mode ──────────────────────────────────────────────────────────

// One task at a time, chosen in the row at the top: each gets the whole
// width (a small screen had five panes at once, each too small to read).
QWidget *GitToolWidget::buildFullPage() {
    auto *page = new QWidget;
    page->setObjectName(QStringLiteral("gitFullPage"));
    auto *v = new QVBoxLayout(page);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(0);
    m_taskRow = new QFrame;
    m_taskRow->setObjectName(QStringLiteral("gitTaskRow"));
    auto *tl = new QHBoxLayout(m_taskRow);
    tl->setContentsMargins(8, 4, 8, 4);
    tl->setSpacing(4);
    struct TaskDef {
        const char *name;
        QString text, tip;
    };
    const TaskDef tasks[TaskCount] = {
        {"taskHistory", tr("History"),
         tr("Every version saved, newest first, with its branches. Select one to see what it "
            "changed.")},
        {"taskChanges", tr("Changes"),
         tr("The files you changed since the last version: tick them, say what you did, "
            "Commit.")},
        {"taskBranches", tr("Branches"),
         tr("Branches, servers, tags and stashes. Right-click one for what you can do with "
            "it.")},
        {"taskConnect", tr("Connect"),
         tr("Where this repository syncs: the server's address, your SSH key, cloning.")},
        {"taskTerminal", tr("Terminal"), tr("Your own terminal, open in this repository.")},
        {"taskActivity", tr("Activity"),
         tr("What every button ran and what it did, with Undo for each.")},
    };
    for (int i = 0; i < TaskCount; ++i) {
        auto *b = button(tasks[i].text, tasks[i].tip, QLatin1String(tasks[i].name),
                         QStringLiteral("task"));
        b->setCheckable(true);
        connect(b, &QPushButton::clicked, this, [this, i]() { showTask(i); });
        tl->addWidget(b);
        m_taskBtns << b;
    }
    tl->addStretch();
    m_focusBtn = button(tr("Focus"),
                        //: %1 is the Focus shortcut, e.g. Ctrl+Alt+F.
                        tr("Give this task the whole tab: the bar above and the guide go "
                           "(%1; Esc brings them back).")
                            .arg(Shortcuts::nativeText(Shortcuts::gitFocus())),
                        QStringLiteral("focusMode"));
    m_focusBtn->setCheckable(true);
    connect(m_focusBtn, &QPushButton::clicked, this, [this](bool on) { setFocusMode(on); });
    tl->addWidget(m_focusBtn);
    v->addWidget(m_taskRow);

    m_taskStack = new QStackedWidget;
    m_taskStack->setObjectName(QStringLiteral("gitTaskStack"));
    // History, with the selected version's details beside it.
    QWidget *center = buildCenter();
    m_centerSplit->addWidget(buildDetails());
    m_centerSplit->setStretchFactor(0, 3);
    m_centerSplit->setStretchFactor(1, 1);
    m_centerSplit->setSizes({640, 320});
    m_taskStack->insertWidget(TaskHistory, center);
    m_taskStack->insertWidget(TaskChanges, m_changesPane);
    m_taskStack->insertWidget(TaskBranches, buildSidebar());
    m_taskStack->insertWidget(TaskConnect, buildConnectPage());
    auto holder = [](const char *name) {
        auto *w = new QWidget;
        w->setObjectName(QLatin1String(name));
        auto *l = new QVBoxLayout(w);
        l->setContentsMargins(0, 0, 0, 0);
        return w;
    };
    m_taskTerminal = holder("taskTerminalPage");
    m_taskActivity = holder("taskActivityPage");
    m_taskStack->insertWidget(TaskTerminal, m_taskTerminal);
    m_taskStack->insertWidget(TaskActivity, m_taskActivity);
    v->addWidget(m_taskStack, 1);
    return page;
}

void GitToolWidget::showTask(int task) {
    if (!m_taskStack)
        return;
    task = qBound(0, task, TaskCount - 1);
    m_taskStack->setCurrentIndex(task);
    for (int i = 0; i < m_taskBtns.size(); ++i)
        m_taskBtns.at(i)->setChecked(i == task);
    QSettings().setValue(QStringLiteral("GitTool/task"), m_taskBtns.at(task)->objectName());
    if (task == TaskConnect)
        fillConnectPage();
    if (m_logInTasks && m_termBtn && m_termBtn->isChecked() != (task == TaskTerminal)) {
        const QSignalBlocker b(m_termBtn);
        m_termBtn->setChecked(task == TaskTerminal);
    }
    scheduleFit();
}

int GitToolWidget::currentTask() const {
    return m_taskStack ? m_taskStack->currentIndex() : int(TaskHistory);
}

void GitToolWidget::setFocusMode(bool on) {
    if (on && m_stack->currentIndex() != PageFull)
        on = false;
    m_focus = on;
    m_header->setVisible(!on);
    if (on)
        m_guideScroll->hide();
    else
        m_guideScroll->setVisible(!m_guide->isHidden());
    m_focusBtn->setChecked(on);
    m_focusBtn->setText(on ? tr("Leave focus") : tr("Focus"));
    m_focusEsc->setEnabled(on);
    scheduleFit();
    scheduleTextFit();
}

void GitToolWidget::placeLogAndTerminal(bool inTasks) {
    if (!m_actBox || !m_taskActivity || inTasks == m_logInTasks)
        return;
    m_logInTasks = inTasks;
    if (inTasks) {
        setBottomRolledUp(false);
        m_taskActivity->layout()->addWidget(m_actBox);
        m_taskTerminal->layout()->addWidget(m_termBox);
        m_actBox->show();
        m_termBox->show();
        m_bottomSplit->hide();
        const QSignalBlocker b(m_termBtn);
        m_termBtn->setChecked(currentTask() == TaskTerminal);
    } else {
        if (m_focus)
            setFocusMode(false);
        m_bottomSplit->insertWidget(0, m_actBox);
        m_bottomSplit->insertWidget(1, m_termBox);
        m_actBox->show();
        m_termBox->setVisible(m_termWanted);
        m_bottomSplit->show();
        m_bottomSplit->setSizes({620, 420});
        const QSignalBlocker b(m_termBtn);
        m_termBtn->setChecked(m_termWanted);
    }
}

QWidget *GitToolWidget::buildConnectPage() {
    auto *w = new QWidget;
    w->setObjectName(QStringLiteral("gitPage"));
    auto *v = new QVBoxLayout(w);
    v->setContentsMargins(12, 10, 12, 10);
    v->setSpacing(8);
    v->addWidget(heading(tr("Where this repository syncs")));
    m_connectRemotes = new QLabel;
    m_connectRemotes->setObjectName(QStringLiteral("connectRemotes"));
    m_connectRemotes->setWordWrap(true);
    m_connectRemotes->setTextFormat(Qt::RichText);
    m_connectRemotes->setTextInteractionFlags(Qt::TextSelectableByMouse);
    v->addWidget(m_connectRemotes);
    auto *row = new QHBoxLayout;
    auto *add = button(tr("Connect..."),
                       tr("Add a server, or change one, and test that you can sign in."),
                       QStringLiteral("connectAdd"), QStringLiteral("primary"));
    auto *key = button(tr("SSH key..."),
                       tr("Choose the SSH key this repository signs in with: any key file, in "
                          "any folder."),
                       QStringLiteral("connectSshKey"));
    auto *clone = button(tr("Clone a repository..."),
                         tr("Copy a repository from a server to a folder you choose."),
                         QStringLiteral("connectClone"));
    row->addWidget(add);
    row->addWidget(key);
    row->addWidget(clone);
    row->addStretch();
    v->addLayout(row);
    auto *more = new QLabel(tr("More for each server (change its address, rename, remove, open "
                               "it in the browser) is in Branches: right-click the server."));
    more->setProperty("muted", true);
    more->setWordWrap(true);
    v->addWidget(more);
    v->addStretch();
    connect(add, &QPushButton::clicked, this, [this]() { showConnectDialog(QString()); });
    connect(key, &QPushButton::clicked, this, &GitToolWidget::chooseSshKey);
    connect(clone, &QPushButton::clicked, this, &GitToolWidget::showCloneDialog);
    return w;
}

void GitToolWidget::fillConnectPage() {
    if (!m_connectRemotes)
        return;
    if (m_remotes.isEmpty()) {
        m_connectRemotes->setText(
            tr("Not connected to a server yet. Connect... adds one, so you can upload (push) "
               "and get the latest (pull)."));
        return;
    }
    QString html;
    for (const GitRemoteInfo &r : m_remotes) {
        const QString url = r.pushUrl.isEmpty() || r.pushUrl == r.fetchUrl
                                ? r.fetchUrl
                                : tr("%1 to get, %2 to upload").arg(r.fetchUrl, r.pushUrl);
        html += QStringLiteral("<b>%1</b>&nbsp;&nbsp;%2<br>")
                    .arg(r.name.toHtmlEscaped(), url.toHtmlEscaped());
    }
    m_connectRemotes->setText(html);
}

void GitToolWidget::chooseSshKey() {
    QPointer<GitEngine> e = m_engine;
    if (!e) {
        setMessage(tr("Turn on versions for this folder first."), QStringLiteral("warn"));
        return;
    }
    QPointer<GitToolWidget> self(this);
    e->sshKey([self, e](const QString &current, const QString &) {
        if (!self)
            return;
        auto *dlg = new GitSshKeyDialog(self, current);
        connect(dlg, &QDialog::accepted, self, [self, e, dlg, current]() {
            const QString key = dlg->keyPath();
            if (key == current || !self)
                return;
            self->run([e, key](bool, GitEngine::Done d) {
                if (e)
                    e->setSshKey(key, GitSource::Button, d);
            });
        });
        dlg->open();
    });
}

QWidget *GitToolWidget::buildSidebar() {
    auto *w = new QWidget;
    w->setObjectName(QStringLiteral("gitPage"));
    auto *v = new QVBoxLayout(w);
    v->setContentsMargins(8, 8, 4, 8);
    v->setSpacing(6);
    m_sidebar = new QTreeWidget;
    m_sidebar->setObjectName(QStringLiteral("gitSidebar"));
    // 190 px for the page at least, and more when a row below needs it (a
    // long "New branch name" hint): a minimum set on the page itself would
    // win over its layout's, and the splitter would cut those rows.
    m_sidebar->setMinimumWidth(190 - 8 - 4);
    m_sidebar->setHeaderHidden(true);
    m_sidebar->setAccessibleName(tr("Branches, remotes, tags and stashes"));
    m_sidebar->setContextMenuPolicy(Qt::CustomContextMenu);
    m_sidebar->setIconSize(QSize(96, 16));
    m_sidebar->setExpandsOnDoubleClick(false);
    v->addWidget(m_sidebar, 1);
    connect(m_sidebar, &QTreeWidget::itemClicked, this, &GitToolWidget::onSidebarClicked);
    connect(m_sidebar, &QTreeWidget::customContextMenuRequested, this,
            &GitToolWidget::onSidebarContextMenu);
    auto track = [this](QTreeWidgetItem *it) {
        if (!it || !m_engine || it->data(0, RoleKind).toInt() != KindRemoteBranch)
            return;
        QPointer<GitEngine> e = m_engine;
        const QString rb = it->data(0, RoleName).toString();
        run([e, rb](bool, GitEngine::Done d) {
            if (e)
                e->trackRemoteBranch(rb, QString(), true, GitSource::Button, d);
        });
    };
    connect(m_sidebar, &QTreeWidget::itemDoubleClicked, this, track);
    // Enter: a branch is checked out (a click), a server branch tracked (a
    // double-click), a stash, tag or remote opens its menu.
    new GitRowKeys(m_sidebar, [this, track]() {
        QTreeWidgetItem *it = m_sidebar->currentItem();
        if (!it)
            return;
        const int kind = it->data(0, RoleKind).toInt();
        if (kind == KindBranch || kind == KindSection)
            onSidebarClicked(it, 0);
        else if (kind == KindRemoteBranch)
            track(it);
        else
            onSidebarContextMenu(m_sidebar->visualItemRect(it).center());
    });
    new GitRowMenuButton(m_sidebar);

    auto *nbw = new QWidget;
    auto *nb = new GitFlowLayout(nbw);
    m_newBranch = new QLineEdit;
    m_newBranch->setObjectName(QStringLiteral("newBranchName"));
    m_newBranch->setPlaceholderText(tr("New branch name"));
    m_newBranch->setAccessibleName(tr("New branch name"));
    auto *create = button(tr("Create"),
                          tr("Make a new branch from where you are now and switch to it."),
                          QStringLiteral("createBranch"));
    nb->addWidget(m_newBranch);
    nb->addWidget(create);
    v->addWidget(nbw);
    connect(create, &QPushButton::clicked, this, [this]() { createBranch(m_newBranch->text()); });
    connect(m_newBranch, &QLineEdit::returnPressed, this,
            [this]() { createBranch(m_newBranch->text()); });

    auto *addRemote = button(tr("+ Add remote"),
                             tr("Connect this repository to a server (GitHub, GitLab, ...)."),
                             QStringLiteral("addRemote"));
    v->addWidget(addRemote);
    connect(addRemote, &QPushButton::clicked, this, [this]() { showConnectDialog(); });

    auto *srw = new QWidget;
    auto *sr = new GitFlowLayout(srw);
    m_stashNote = new QLineEdit;
    m_stashNote->setObjectName(QStringLiteral("stashNote"));
    m_stashNote->setPlaceholderText(tr("Stash note"));
    m_stashNote->setAccessibleName(tr("Stash note"));
    auto *stash = button(tr("Stash"),
                         tr("Put your uncommitted changes aside so the files are clean; Pop "
                            "brings them back (git stash)."),
                         QStringLiteral("stashPush"));
    sr->addWidget(m_stashNote);
    sr->addWidget(stash);
    v->addWidget(srw);
    connect(stash, &QPushButton::clicked, this, [this]() {
        if (!m_engine)
            return;
        QPointer<GitEngine> e = m_engine;
        const QString note = m_stashNote->text().trimmed();
        run([e, note](bool, GitEngine::Done d) {
            if (e)
                e->stashPush(note, true, GitSource::Button, d);
        },
            [this, note](const GitOutcome &o) {
                if (o.ok && m_stashNote->text().trimmed() == note)
                    m_stashNote->clear();
            });
    });
    return w;
}

QWidget *GitToolWidget::buildCenter() {
    auto *split = new QSplitter(Qt::Horizontal);
    split->setObjectName(QStringLiteral("gitCenterSplit"));
    split->setChildrenCollapsible(false);
    m_centerSplit = split;
    // History
    auto *hist = new QWidget;
    m_historyPane = hist;
    hist->setObjectName(QStringLiteral("gitPage"));
    auto *hv = new QVBoxLayout(hist);
    hv->setContentsMargins(4, 8, 4, 4);
    hv->setSpacing(4);
    auto *histHead = new QWidget;
    auto *hh = new QHBoxLayout(histHead);
    hh->setContentsMargins(0, 0, 0, 0);
    hh->addWidget(heading(tr("History")));
    m_historyInfo = new QLabel;
    m_historyInfo->setObjectName(QStringLiteral("historyCount"));
    m_historyInfo->setProperty("muted", true);
    hh->addWidget(m_historyInfo);
    hh->addStretch();
    struct RewriteBtn {
        QString text, tip, name;
        int op;
    };
    const QVector<RewriteBtn> rb = {
        {tr("Reword..."), tr("Change the message of the selected commits."),
         QStringLiteral("rewriteReword"), GitRewriteStep::Reword},
        {tr("Squash..."), tr("Join the selected commits into one."),
         QStringLiteral("rewriteSquash"), GitRewriteStep::Squash},
        {tr("Drop..."), tr("Remove the selected commits from this branch."),
         QStringLiteral("rewriteDrop"), GitRewriteStep::Drop},
        {tr("Reorder or split..."),
         tr("Move commits up or down, or split one into several. Shows the new history "
            "before anything changes."),
         QStringLiteral("rewriteReorder"), GitRewriteStep::Pick},
    };
    QList<QAbstractButton *> rewrite;
    for (const RewriteBtn &r : rb) {
        auto *b = button(r.text, r.tip, r.name);
        const int op = r.op;
        connect(b, &QPushButton::clicked, this, [this, op]() { openRewrite(op); });
        hh->addWidget(b);
        rewrite << b;
    }
    auto *histMore = new QToolButton;
    histMore->setObjectName(QStringLiteral("historyMore"));
    histMore->setText(tr("More"));
    histMore->setToolTip(tr("The buttons that do not fit in this window"));
    histMore->setToolButtonStyle(Qt::ToolButtonTextOnly);
    hh->addWidget(histMore);
    m_rows << new GitOverflowRow(histHead, {m_historyInfo}, rewrite, histMore);
    hv->addWidget(histHead);
    m_history = new QTreeView;
    m_history->setObjectName(QStringLiteral("historyView"));
    m_history->setAccessibleName(tr("History"));
    m_history->setRootIsDecorated(false);
    m_history->setUniformRowHeights(true);
    m_history->setAllColumnsShowFocus(true);
    m_history->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_history->setContextMenuPolicy(Qt::CustomContextMenu);
    m_historyModel = new GitHistoryModel(this);
    m_historyDelegate = new GitHistoryDelegate(this);
    m_history->setModel(m_historyModel);
    m_history->setItemDelegate(m_historyDelegate);
    m_historyModel->followView(m_history);
    m_history->header()->setStretchLastSection(false);
    m_history->header()->setSectionResizeMode(GitHistoryModel::ColSubject, QHeaderView::Stretch);
    m_history->setColumnWidth(GitHistoryModel::ColGraph, 60);
    m_history->setColumnWidth(GitHistoryModel::ColAuthor, 120);
    m_history->setColumnWidth(GitHistoryModel::ColDate, 130);
    m_history->setColumnWidth(GitHistoryModel::ColHash, 70);
    hv->addWidget(m_history, 1);
    connect(m_historyModel, &GitHistoryModel::pageLoaded, this, [this](int total) {
        m_history->setColumnWidth(GitHistoryModel::ColGraph, m_historyModel->graphWidth());
        updateHistoryCount();
        if (m_keepArmed) {
            // The rows loaded before the reload are back: select the commit
            // shown before (or the one just made), if it is still there, and
            // show the same rows as before.
            if (m_historyModel->isRefilling())
                return;
            m_keepArmed = false;
            const QString keep = m_keepOid;
            m_keepOid.clear();
            const int row = m_historyModel->rowOf(keep);
            if (row >= 0) {
                m_history->setCurrentIndex(
                    m_historyModel->index(row, GitHistoryModel::ColSubject));
                QItemSelection sel;
                for (const QString &oid : qAsConst(m_keepSelected)) {
                    const int r = m_historyModel->rowOf(oid);
                    if (r >= 0 && r != row)
                        sel.select(m_historyModel->index(r, 0),
                                   m_historyModel->index(r, GitHistoryModel::ColCount - 1));
                }
                if (!sel.isEmpty())
                    m_history->selectionModel()->select(sel, QItemSelectionModel::Select);
                const int top = m_historyModel->rowOf(m_keepTopOid);
                if (m_keepAtTop) {
                    m_history->scrollToTop();
                } else if (top >= 0) {
                    const QModelIndex at = m_historyModel->index(top, GitHistoryModel::ColSubject);
                    m_history->scrollTo(at, QAbstractItemView::PositionAtTop);
                    if (m_history->verticalScrollMode() == QAbstractItemView::ScrollPerPixel) {
                        QScrollBar *vs = m_history->verticalScrollBar();
                        vs->setValue(vs->value() + m_history->visualRect(at).top() -
                                     m_keepTopDy);
                    }
                }
                m_keepSelected.clear();
                m_keepTopOid.clear();
                m_keepAtTop = false;
                return;
            }
            m_keepSelected.clear();
            m_keepTopOid.clear();
            m_keepAtTop = false;
            if (!keep.isEmpty() && keep == m_detailsOid)
                showCommitDetails(QString());
        }
        if (m_detailsOid.isEmpty() && total > 0 && !m_history->currentIndex().isValid())
            m_history->setCurrentIndex(m_historyModel->index(0, GitHistoryModel::ColSubject));
    });
    connect(m_historyModel, &GitHistoryModel::loadFailed, this,
            [this](const QString &err) { setMessage(err, QStringLiteral("error")); });
    connect(m_history->selectionModel(), &QItemSelectionModel::currentRowChanged, this,
            [this](const QModelIndex &cur) {
                if (cur.isValid())
                    showCommitDetails(cur.data(GitHistoryModel::OidRole).toString());
            });
    connect(m_history, &QTreeView::customContextMenuRequested, this,
            &GitToolWidget::onHistoryContextMenu);
    new GitRowKeys(m_history, {}); // Shift+F10: the commit's menu
    new GitRowMenuButton(m_history);
    split->addWidget(hist);

    // Working changes + commit
    auto *wc = new QWidget;
    m_changesPane = wc;
    wc->setObjectName(QStringLiteral("gitPage"));
    auto *wv = new QVBoxLayout(wc);
    wv->setContentsMargins(4, 6, 4, 6);
    wv->setSpacing(4);
    auto *wh = new QHBoxLayout;
    m_changesTitle = heading(tr("Changes"));
    wh->addWidget(m_changesTitle);
    wh->addStretch();
    auto *stageAll = button(tr("Tick all"), tr("Include every changed file in the next commit "
                                               "(git add -A)."),
                            QStringLiteral("stageAll"));
    auto *unstageAll = button(tr("Untick all"), tr("Include nothing yet (git reset)."),
                              QStringLiteral("unstageAll"));
    auto *discardAll = button(tr("Discard all..."),
                              tr("Throw away every uncommitted change. Notepatra keeps a copy "
                                 "first, so Undo brings them back."),
                              QStringLiteral("discardAll"), QStringLiteral("danger"));
    wh->addWidget(stageAll);
    wh->addWidget(unstageAll);
    wh->addWidget(discardAll);
    wv->addLayout(wh);
    connect(stageAll, &QPushButton::clicked, this, [this]() {
        QPointer<GitEngine> e = m_engine;
        if (e)
            run([e](bool, GitEngine::Done d) { e->stageAll(GitSource::Button, d); });
    });
    connect(unstageAll, &QPushButton::clicked, this, [this]() {
        QPointer<GitEngine> e = m_engine;
        if (e)
            run([e](bool, GitEngine::Done d) { e->unstageAll(GitSource::Button, d); });
    });
    connect(discardAll, &QPushButton::clicked, this, [this]() {
        QPointer<GitEngine> e = m_engine;
        if (!e)
            return;
        confirm(tr("Discard all changes"),
                tr("Throw away every change you have not committed, new files included? "
                   "Notepatra keeps a copy for at least 14 days, so Undo in Activity brings "
                   "them back."),
                tr("Discard"), true, [this, e](bool ok) {
                    if (ok && e)
                        run([e](bool, GitEngine::Done d) {
                            e->discardAll(true, GitSource::Button, d);
                        });
                });
    });
    m_changes = new QTreeWidget;
    // A narrow list drops a path's folders first; the tooltip has it all.
    m_changes->setItemDelegate(new GitPathDelegate(0, false, m_changes));
    m_changes->setObjectName(QStringLiteral("changesList"));
    m_changes->setAccessibleName(tr("Changed files"));
    m_changes->setRootIsDecorated(false);
    m_changes->setHeaderLabels({tr("File"), tr("Status")});
    // "New", "Changed" ... explain themselves; the room goes to the files.
    m_changes->setHeaderHidden(true);
    m_changes->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_changes->header()->setStretchLastSection(false);
    m_changes->setContextMenuPolicy(Qt::CustomContextMenu);
    m_changes->setToolTip(tr("Ticked files go into the next commit. Click a file to see what "
                             "changed."));
    wv->addWidget(m_changes, 1);
    connect(m_changes, &QTreeWidget::itemChanged, this, [this](QTreeWidgetItem *it, int col) {
        if (m_fillingChanges || col != 0 || !m_engine)
            return;
        const QString path = it->data(0, RolePath).toString();
        const bool on = it->checkState(0) == Qt::Checked;
        QPointer<GitEngine> e = m_engine;
        run([e, path, on](bool, GitEngine::Done d) {
            if (!e)
                return;
            if (on)
                e->stage({path}, GitSource::Button, d);
            else
                e->unstage({path}, GitSource::Button, d);
        });
    });
    connect(m_changes, &QTreeWidget::itemClicked, this, [this](QTreeWidgetItem *it, int col) {
        if (!it || col != 0)
            return;
        // A click on the check box only (un)ticks.
        const QRect r = m_changes->visualItemRect(it);
        const QPoint pos = m_changes->viewport()->mapFromGlobal(QCursor::pos());
        if (r.contains(pos) && pos.x() - r.left() < 24)
            return;
        openWorkingFileDiff(it->data(0, RolePath).toString(),
                            it->data(0, RoleStatus).toChar(),
                            it->data(0, RoleUntracked).toBool());
    });
    connect(m_changes, &QTreeWidget::customContextMenuRequested, this,
            &GitToolWidget::onChangesContextMenu);
    // Enter on a file shows what changed (Space ticks it).
    new GitRowKeys(m_changes, [this]() {
        if (QTreeWidgetItem *it = m_changes->currentItem())
            openWorkingFileDiff(it->data(0, RolePath).toString(), it->data(0, RoleStatus).toChar(),
                                it->data(0, RoleUntracked).toBool());
    });
    new GitRowMenuButton(m_changes);
    m_commitMsg = new QPlainTextEdit;
    m_commitMsg->setObjectName(QStringLiteral("commitMessage"));
    m_commitMsg->setPlaceholderText(tr("Describe what you changed"));
    m_commitMsg->setAccessibleName(tr("Commit message"));
    m_commitMsg->setMaximumHeight(70);
    // Two lines at least; the buttons sit beside it, not below.
    m_commitMsg->setMinimumHeight(m_commitMsg->fontMetrics().lineSpacing() * 2 +
                                  2 * m_commitMsg->frameWidth() + 10);
    m_commitMsg->setTabChangesFocus(true);
    // Ctrl+Enter in the message commits, as Commit does.
    for (const QKeySequence &k : {QKeySequence(Qt::CTRL | Qt::Key_Return),
                                  QKeySequence(Qt::CTRL | Qt::Key_Enter)}) {
        auto *sc = new QShortcut(k, m_commitMsg, nullptr, nullptr, Qt::WidgetShortcut);
        connect(sc, &QShortcut::activated, this, [this]() {
            if (m_commitBtn && m_commitBtn->isEnabled() && m_commitBtn->isVisible())
                m_commitBtn->click();
        });
    }
    // What Commit will do, in words, before it is pressed.
    m_willDo = new QLabel;
    m_willDo->setObjectName(QStringLiteral("commitWillDo"));
    m_willDo->setProperty("muted", true);
    m_willDo->setWordWrap(true);
    wv->addWidget(m_willDo);
    auto *mr = new QHBoxLayout;
    mr->setSpacing(6);
    mr->addWidget(m_commitMsg, 1);
    auto *cr = new QVBoxLayout;
    cr->setSpacing(4);
    m_commitPushBtn = button(tr("Commit && Push"),
                             tr("Save a version and upload it to the server in one go."),
                             QStringLiteral("commitPushBtn"));
    // The key's name is in the language in effect: set again after a switch.
    const auto commitTip = []() {
        return tr("Save the ticked files as a new version with your message (git commit). "
                  "Nothing ticked: every change goes in. %1 in the message does the same.")
            .arg(QKeySequence(Qt::CTRL | Qt::Key_Return).toString(QKeySequence::NativeText));
    };
    m_commitBtn = button(tr("Commit (Save version)"), commitTip(), QStringLiteral("commitBtn"),
                         QStringLiteral("primary"));
    UiRetranslate::afterSwitch(m_commitBtn, [btn = m_commitBtn, commitTip]() {
        btn->setToolTip(commitTip());
    });
    cr->addWidget(m_commitBtn);
    cr->addWidget(m_commitPushBtn);
    cr->addStretch();
    mr->addLayout(cr);
    wv->addLayout(mr);
    connect(m_commitBtn, &QPushButton::clicked, this, [this]() { commitNow(false); });
    connect(m_commitPushBtn, &QPushButton::clicked, this, [this]() { commitNow(true); });
    return split; // Changes (wc) is a task of its own
}

QWidget *GitToolWidget::buildDetails() {
    auto *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setMinimumWidth(240);
    auto *w = new QWidget;
    w->setObjectName(QStringLiteral("gitPage"));
    auto *v = new QVBoxLayout(w);
    v->setContentsMargins(8, 8, 8, 8);
    v->setSpacing(6);
    v->addWidget(heading(tr("Commit")));
    m_detEmpty = muted(tr("Select a commit in History to see who changed what."));
    v->addWidget(m_detEmpty);
    m_detSubject = new QLabel;
    m_detSubject->setObjectName(QStringLiteral("detailsSubject"));
    m_detSubject->setWordWrap(true);
    QFont f = m_detSubject->font();
    f.setBold(true);
    m_detSubject->setFont(f);
    m_detSubject->setTextInteractionFlags(Qt::TextSelectableByMouse);
    v->addWidget(m_detSubject);
    m_detMeta = muted(QString());
    m_detMeta->setObjectName(QStringLiteral("detailsMeta"));
    m_detMeta->setWordWrap(true);
    m_detMeta->setTextInteractionFlags(Qt::TextSelectableByMouse);
    v->addWidget(m_detMeta);
    m_detBody = new QLabel;
    m_detBody->setWordWrap(true);
    m_detBody->setTextInteractionFlags(Qt::TextSelectableByMouse);
    v->addWidget(m_detBody);
    m_detFiles = new QTreeWidget;
    m_detFiles->setObjectName(QStringLiteral("detailsFiles"));
    m_detFiles->setAccessibleName(tr("Files in this commit"));
    m_detFiles->setRootIsDecorated(false);
    m_detFiles->setItemDelegate(new GitPathDelegate(1, false, m_detFiles));
    m_detFiles->setHeaderLabels({QString(), tr("File"), QStringLiteral("+"),
                                 QStringLiteral("\u2212")});
    // The letter and the counts as wide as they are; the rest to the paths.
    m_detFiles->header()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_detFiles->header()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_detFiles->header()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_detFiles->header()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_detFiles->header()->setStretchLastSection(false);
    m_detFiles->setToolTip(tr("Click a file to compare it with the version before."));
    // Three files at least; a short pane keeps room for the buttons below.
    m_detFiles->setMinimumHeight(m_detFiles->header()->sizeHint().height() +
                                 3 * (m_detFiles->fontMetrics().height() + 2) + 4);
    v->addWidget(m_detFiles, 1);
    connect(m_detFiles, &QTreeWidget::itemClicked, this, [this](QTreeWidgetItem *it) {
        if (!it)
            return;
        openCommitFileDiff(m_detailsOid, it->data(0, RoleExtra).toString(),
                           it->data(0, RolePath).toString(), it->data(0, RoleOrig).toString(),
                           it->data(0, RoleStatus).toChar());
    });
    new GitRowKeys(m_detFiles, [this]() { emit m_detFiles->itemClicked(m_detFiles->currentItem(), 0); });
    m_detButtons = new QWidget;
    // As many buttons on a line as fit, never wider than the pane.
    auto *g = new GitFlowLayout(m_detButtons);
    auto *checkout = button(tr("Checkout"),
                            tr("Look at the files exactly as they were in this commit."),
                            QStringLiteral("detailsCheckout"));
    auto *revert = button(tr("Revert"),
                          tr("Add a new commit that undoes this one. Safe for commits already "
                             "on a server."),
                          QStringLiteral("detailsRevert"));
    auto *pick = button(tr("Cherry-pick"), tr("Copy this commit's changes onto your branch."),
                        QStringLiteral("detailsCherryPick"));
    auto *tag = button(tr("Tag..."), tr("Give this commit a name, such as v1.0."),
                       QStringLiteral("detailsTag"));
    auto *reset = button(tr("Reset here..."),
                         tr("Move your branch back to this commit (soft, mixed or hard)."),
                         QStringLiteral("detailsReset"));
    for (QPushButton *b : {checkout, revert, pick, tag, reset})
        g->addWidget(b);
    // Below the scrolling part: on a short screen the list scrolls, the
    // buttons stay in sight.
    m_detButtons->setContentsMargins(8, 4, 8, 8);
    connect(checkout, &QPushButton::clicked, this, [this]() {
        QPointer<GitEngine> e = m_engine;
        const QString oid = m_detailsOid;
        if (!e || oid.isEmpty())
            return;
        confirm(tr("Check out %1").arg(shortOid(oid)),
                tr("Your files will show this old version, outside any branch. Switch back to "
                   "a branch to keep working, or create a branch here."),
                tr("Check out"), false, [this, e, oid](bool ok) {
                    if (ok && e)
                        run([e, oid](bool force, GitEngine::Done d) {
                            e->checkout(oid, force, GitSource::Button, d);
                        });
                });
    });
    connect(revert, &QPushButton::clicked, this, [this]() {
        QPointer<GitEngine> e = m_engine;
        const QString oid = m_detailsOid;
        if (e && !oid.isEmpty())
            run([e, oid](bool, GitEngine::Done d) { e->revert(oid, GitSource::Button, d); });
    });
    connect(pick, &QPushButton::clicked, this, [this]() {
        QPointer<GitEngine> e = m_engine;
        const QString oid = m_detailsOid;
        if (e && !oid.isEmpty())
            run([e, oid](bool, GitEngine::Done d) { e->cherryPick(oid, GitSource::Button, d); });
    });
    connect(tag, &QPushButton::clicked, this, [this]() {
        QPointer<GitEngine> e = m_engine;
        const QString oid = m_detailsOid;
        if (!e || oid.isEmpty())
            return;
        auto *dlg = new GitTagDialog(this, shortOid(oid));
        connect(dlg, &GitTagDialog::tagRequested, this,
                [this, e, oid](const QString &name, const QString &msg) {
                    run([e, oid, name, msg](bool, GitEngine::Done d) {
                        if (e)
                            e->tagCreate(name, oid, msg, GitSource::Button, d);
                    });
                });
        dlg->open();
    });
    connect(reset, &QPushButton::clicked, this, [this]() {
        QPointer<GitEngine> e = m_engine;
        const QString oid = m_detailsOid;
        if (!e || oid.isEmpty())
            return;
        auto *dlg = new GitResetDialog(this, shortOid(oid),
                                       m_status.branch.isEmpty() ? tr("HEAD") : m_status.branch);
        connect(dlg, &GitResetDialog::resetRequested, this, [this, e, oid](const QString &mode) {
            run([e, oid, mode](bool, GitEngine::Done d) {
                if (e)
                    e->resetTo(oid, mode, GitSource::Button, d);
            });
        });
        dlg->open();
    });
    m_detSubject->hide();
    m_detMeta->hide();
    m_detBody->hide();
    m_detFiles->hide();
    m_detButtons->hide();
    scroll->setWidget(w);
    auto *box = new QWidget;
    box->setObjectName(QStringLiteral("gitPage"));
    box->setMinimumWidth(240);
    auto *bv = new QVBoxLayout(box);
    bv->setContentsMargins(0, 0, 0, 0);
    bv->setSpacing(0);
    bv->addWidget(scroll, 1);
    bv->addWidget(m_detButtons);
    return box;
}

// ── Simple mode ────────────────────────────────────────────────────────

QWidget *GitToolWidget::buildSimplePage() {
    auto *w = new QWidget;
    w->setObjectName(QStringLiteral("gitPage"));
    auto *outer = new QHBoxLayout(w);
    outer->setContentsMargins(16, 12, 16, 8);
    outer->setSpacing(16);
    auto *left = new QVBoxLayout;
    left->setSpacing(8);
    m_simpleTitle = new QLabel;
    m_simpleTitle->setObjectName(QStringLiteral("versionsTitle"));
    QFont f = m_simpleTitle->font();
    f.setBold(true);
    f.setPointSizeF(f.pointSizeF() + 2);
    m_simpleTitle->setFont(f);
    left->addWidget(m_simpleTitle);
    left->addWidget(muted(tr("Save a version whenever you like. Compare any two, or bring an old "
                             "one back. Word and Excel files show what changed inside them.")));
    auto *row = new QHBoxLayout;
    m_versionNote = new QLineEdit;
    m_versionNote->setObjectName(QStringLiteral("versionNote"));
    m_versionNote->setPlaceholderText(tr("What did you change? (optional)"));
    m_versionNote->setAccessibleName(tr("Version note"));
    m_saveVersionBtn = button(tr("Save a version"),
                              tr("Saves every file in this folder as a new version."),
                              QStringLiteral("saveVersion"), QStringLiteral("primary"));
    row->addWidget(m_versionNote, 1);
    row->addWidget(m_saveVersionBtn);
    left->addLayout(row);
    m_simpleState = muted(QString());
    m_simpleState->setObjectName(QStringLiteral("versionsState"));
    left->addWidget(m_simpleState);
    connect(m_saveVersionBtn, &QPushButton::clicked, this, &GitToolWidget::saveVersion);
    connect(m_versionNote, &QLineEdit::returnPressed, this, &GitToolWidget::saveVersion);

    m_timeline = new QListView;
    m_timeline->setObjectName(QStringLiteral("versionsTimeline"));
    m_timeline->setAccessibleName(tr("Saved versions"));
    m_timeline->setUniformItemSizes(true);
    m_timeline->setMouseTracking(true);
    m_timelineModel = new GitHistoryModel(this);
    m_timelineModel->setAllRefs(false);
    m_timeline->setModel(m_timelineModel);
    m_timelineModel->followView(m_timeline);
    m_timeline->setModelColumn(GitHistoryModel::ColSubject);
    m_timeline->setItemDelegate(new VersionDelegate(m_timeline));
    left->addWidget(m_timeline, 1);
    auto *act = new QHBoxLayout;
    m_seeChangesBtn = button(tr("See changes"), tr("Show what changed in this version."),
                             QStringLiteral("seeChanges"));
    m_restoreBtn = button(tr("Restore this version"),
                          tr("Bring every file back to this version. Your current state is "
                             "saved as a version first, so nothing is lost."),
                          QStringLiteral("restoreVersion"));
    act->addWidget(m_seeChangesBtn);
    act->addWidget(m_restoreBtn);
    act->addStretch();
    left->addLayout(act);
    outer->addLayout(left, 3);
    connect(m_timeline->selectionModel(), &QItemSelectionModel::currentRowChanged, this,
            [this](const QModelIndex &cur) {
                showSimpleVersion(cur.isValid() ? cur.data(GitHistoryModel::OidRole).toString()
                                                : QString());
            });
    connect(m_seeChangesBtn, &QPushButton::clicked, this, [this]() {
        if (m_simpleFiles->topLevelItemCount() == 1)
            emit m_simpleFiles->itemClicked(m_simpleFiles->topLevelItem(0), 0);
        else
            m_simpleFiles->setFocus();
    });
    connect(m_restoreBtn, &QPushButton::clicked, this,
            [this]() { restoreVersionAt(m_simpleOid); });
    connect(m_timeline, &QListView::doubleClicked, this, [this]() { m_seeChangesBtn->click(); });
    // Start on the newest version, so its files show at once.
    connect(m_timelineModel, &GitHistoryModel::pageLoaded, this, [this]() {
        if (!m_timeline->currentIndex().isValid() && m_timelineModel->rowCount() > 0)
            m_timeline->setCurrentIndex(m_timelineModel->index(0, GitHistoryModel::ColSubject));
    });

    auto *right = new QVBoxLayout;
    m_simpleFilesTitle = heading(tr("Files in this version"));
    right->addWidget(m_simpleFilesTitle);
    m_simpleFiles = new QTreeWidget;
    m_simpleFiles->setItemDelegate(new GitPathDelegate(0, false, m_simpleFiles));
    m_simpleFiles->setObjectName(QStringLiteral("versionFiles"));
    m_simpleFiles->setAccessibleName(tr("Files in this version"));
    m_simpleFiles->setRootIsDecorated(false);
    m_simpleFiles->setHeaderLabels({tr("File"), tr("Change")});
    m_simpleFiles->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_simpleFiles->header()->setStretchLastSection(false);
    m_simpleFiles->setToolTip(tr("Click a file to see what changed."));
    right->addWidget(m_simpleFiles, 1);
    connect(m_simpleFiles, &QTreeWidget::itemClicked, this, [this](QTreeWidgetItem *it) {
        if (!it)
            return;
        openCommitFileDiff(m_simpleOid, it->data(0, RoleExtra).toString(),
                           it->data(0, RolePath).toString(), it->data(0, RoleOrig).toString(),
                           it->data(0, RoleStatus).toChar());
    });
    new GitRowKeys(m_simpleFiles,
                   [this]() { emit m_simpleFiles->itemClicked(m_simpleFiles->currentItem(), 0); });
    outer->addLayout(right, 2);
    return w;
}

QWidget *GitToolWidget::buildNotRepoPage() {
    auto *w = new QWidget;
    w->setObjectName(QStringLiteral("gitPage"));
    auto *v = new QVBoxLayout(w);
    v->setContentsMargins(40, 30, 40, 30);
    v->setSpacing(10);
    v->addStretch();
    auto *title = new QLabel(tr("Keep versions of your work"));
    QFont f = title->font();
    f.setBold(true);
    f.setPointSizeF(f.pointSizeF() + 3);
    title->setFont(f);
    title->setAlignment(Qt::AlignCenter);
    v->addWidget(title);
    m_notRepoText = muted(QString());
    m_notRepoText->setObjectName(QStringLiteral("notRepoText"));
    m_notRepoText->setAlignment(Qt::AlignCenter);
    v->addWidget(m_notRepoText);
    auto *row = new QHBoxLayout;
    row->addStretch();
    m_turnOnBtn = button(tr("Turn on versions for this folder"),
                         tr("Starts keeping versions of this folder (git init). Nothing is "
                            "uploaded anywhere."),
                         QStringLiteral("turnOnVersions"), QStringLiteral("primary"));
    auto *clone = button(tr("Clone a repository..."),
                         tr("Copy a repository from a server onto this computer (git clone)."),
                         QStringLiteral("notRepoClone"));
    auto *other = button(tr("Open another folder..."), tr("Pick a different folder."),
                         QStringLiteral("notRepoOpen"));
    row->addWidget(m_turnOnBtn);
    row->addWidget(clone);
    row->addWidget(other);
    row->addStretch();
    v->addLayout(row);
    v->addStretch();
    connect(m_turnOnBtn, &QPushButton::clicked, this, &GitToolWidget::turnOnVersions);
    connect(clone, &QPushButton::clicked, this, &GitToolWidget::showCloneDialog);
    connect(other, &QPushButton::clicked, m_folderBtn, &QToolButton::click);
    return w;
}

QWidget *GitToolWidget::buildDiffPage() {
    auto *w = new QWidget;
    w->setObjectName(QStringLiteral("gitPage"));
    auto *v = new QVBoxLayout(w);
    v->setContentsMargins(12, 8, 12, 8);
    auto *h = new QHBoxLayout;
    auto *back = button(tr("Back"), tr("Back to the list"), QStringLiteral("diffBack"));
    back->setIcon(style()->standardIcon(QStyle::SP_ArrowBack));
    h->addWidget(back);
    m_diffTitle = new QLabel;
    m_diffTitle->setObjectName(QStringLiteral("diffTitle"));
    QFont f = m_diffTitle->font();
    f.setBold(true);
    m_diffTitle->setFont(f);
    h->addWidget(m_diffTitle, 1);
    v->addLayout(h);
    m_diffView = new QTextBrowser;
    m_diffView->setObjectName(QStringLiteral("diffView"));
    m_diffView->setAccessibleName(tr("What changed"));
    m_diffView->setOpenLinks(false);
    v->addWidget(m_diffView, 1);
    connect(back, &QPushButton::clicked, this, [this]() {
        ++m_officeGen;
        m_stack->setCurrentIndex(m_pageBeforeDiff);
    });
    return w;
}

QWidget *GitToolWidget::buildBottom() {
    m_bottomSplit = new QSplitter(Qt::Horizontal);
    m_bottomSplit->setChildrenCollapsible(false);
    // Activity: what the buttons (and terminal and MCP) ran, and Undo.
    auto *act = new QWidget;
    m_actBox = act;
    act->setObjectName(QStringLiteral("gitPage"));
    auto *av = new QVBoxLayout(act);
    av->setContentsMargins(6, 6, 4, 4);
    av->setSpacing(4);
    m_actHead = new QWidget;
    auto *ah = new QHBoxLayout(m_actHead);
    ah->setContentsMargins(0, 0, 0, 0);
    auto *actTitle = heading(tr("Git activity"));
    actTitle->setToolTip(tr("what the buttons ran, and what it did"));
    ah->addWidget(actTitle);
    auto *sub = new QLabel(tr("what the buttons ran, and what it did"));
    sub->setProperty("muted", true);
    ah->addWidget(sub);
    ah->addStretch();
    m_undoWhy = new QLabel;
    m_undoWhy->setObjectName(QStringLiteral("undoWhy"));
    m_undoWhy->setProperty("muted", true);
    ah->addWidget(m_undoWhy);
    m_undoBtn = button(tr("Undo"), tr("Put things back as they were before the selected action."),
                       QStringLiteral("undoSelected"));
    m_undoBtn->setEnabled(false);
    ah->addWidget(m_undoBtn);
    // Shown when a short window folded the log and the terminal away.
    m_bottomShowBtn = new QToolButton;
    m_bottomShowBtn->setObjectName(QStringLiteral("showActivity"));
    m_bottomShowBtn->setIcon(style()->standardIcon(QStyle::SP_ArrowUp));
    m_bottomShowBtn->setToolTip(tr("Show the activity log and the terminal"));
    m_bottomShowBtn->setAccessibleName(m_bottomShowBtn->toolTip());
    m_bottomShowBtn->setAutoRaise(true);
    m_bottomShowBtn->hide();
    ah->addWidget(m_bottomShowBtn);
    connect(m_bottomShowBtn, &QToolButton::clicked, this, [this]() {
        m_vsplitMoved = true; // the user's choice from here on
        setBottomRolledUp(false);
        const int total = m_vsplit->sizes().value(0) + m_vsplit->sizes().value(1);
        const int bottom = qMax(m_bottomFullMin, total / 4);
        m_vsplit->setSizes({total - bottom, bottom});
    });
    // Narrow: the subtitle and the reason go (Undo's tooltip has the reason).
    m_rows << new GitOverflowRow(m_actHead, {sub, m_undoWhy}, {}, nullptr);
    av->addWidget(m_actHead);
    auto *as = new QSplitter(Qt::Horizontal);
    as->setChildrenCollapsible(false);
    m_activity = new QTreeWidget;
    m_activity->setObjectName(QStringLiteral("activityList"));
    // "Discard changes to docs/a/b.txt": the folders go before the name.
    m_activity->setItemDelegate(new GitPathDelegate(1, true, m_activity));
    m_activity->setAccessibleName(tr("Git activity"));
    m_activity->setHeaderLabels({tr("Time"), tr("What"), tr("From"), tr("Result"), tr("Undo")});
    m_activity->header()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_activity->header()->setStretchLastSection(false);
    m_activity->setColumnWidth(
        0, m_activity->fontMetrics().horizontalAdvance(QLocale().toString(
               QTime(23, 59), QLocale::ShortFormat)) + 36);
    m_activity->setColumnWidth(2, 70);
    m_activity->setColumnWidth(3, 60);
    m_activity->setColumnWidth(4, 60);
    m_activity->setUniformRowHeights(true);
    // A short window shrinks the log to a row or two, not History.
    m_activity->setMinimumHeight(m_activity->header()->sizeHint().height() +
                                 m_activity->fontMetrics().height() + 12);
    as->addWidget(m_activity);
    m_activityDetail = new QPlainTextEdit;
    m_activityDetail->setObjectName(QStringLiteral("activityDetail"));
    m_activityDetail->setAccessibleName(tr("Commands and output"));
    m_activityDetail->setReadOnly(true);
    m_activityDetail->setPlaceholderText(tr("Select an action to see the exact commands, their "
                                            "output, and what it did."));
    QFont mono = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    m_activityDetail->setFont(mono);
    m_activityDetail->setMinimumHeight(m_activity->minimumHeight());
    as->addWidget(m_activityDetail);
    as->setSizes({460, 320});
    av->addWidget(as, 1);
    m_activityBody = as;
    connect(m_activity, &QTreeWidget::itemClicked, this, &GitToolWidget::onActivityClicked);
    connect(m_activity, &QTreeWidget::currentItemChanged, this,
            [this]() { updateActivityButtons(); });
    connect(m_undoBtn, &QPushButton::clicked, this, [this]() {
        QTreeWidgetItem *it = m_activity->currentItem();
        while (it && it->parent())
            it = it->parent();
        if (it)
            undoEntry(it->data(0, RoleEntryId).toString());
    });
    m_bottomSplit->addWidget(act);

    // The user's own terminal, in the repository folder.
    m_termBox = new QWidget;
    m_termBox->setObjectName(QStringLiteral("gitPage"));
    auto *tv = new QVBoxLayout(m_termBox);
    tv->setContentsMargins(4, 6, 6, 4);
    tv->setSpacing(4);
    m_termHead = new QWidget;
    auto *th = new QHBoxLayout(m_termHead);
    th->setContentsMargins(0, 0, 0, 0);
    auto *termTitle = heading(tr("Your terminal"));
    termTitle->setToolTip(tr("type any command; the panels above follow along"));
    th->addWidget(termTitle);
    auto *tsub = new QLabel(tr("type any command; the panels above follow along"));
    tsub->setProperty("muted", true);
    th->addWidget(tsub);
    th->addStretch();
    m_rows << new GitOverflowRow(m_termHead, {tsub}, {}, nullptr);
    tv->addWidget(m_termHead);
    m_terminal = new TerminalWidget;
    m_terminal->setObjectName(QStringLiteral("gitTerminal"));
    // "Your terminal" above says it; the room goes to the output.
    m_terminal->setHeaderVisible(false);
    tv->addWidget(m_terminal, 1);
    connect(m_terminal, &TerminalWidget::commandFinished, this, &GitToolWidget::onTerminalCommand);
    m_bottomSplit->addWidget(m_termBox);
    m_bottomSplit->setSizes({620, 420});
    return m_bottomSplit;
}

// ── Opening a repository ───────────────────────────────────────────────

void GitToolWidget::openFolder(const QString &dirIn) {
    const QString dir = dirIn.isEmpty() ? QString() : QDir::cleanPath(QDir(dirIn).absolutePath());
    detach();
    m_dir = dir;
    m_status = GitStatus();
    m_branches.clear();
    m_remotes.clear();
    m_tags.clear();
    m_stashes.clear();
    m_statusFailed = false;
    m_detailsOid.clear();
    m_keepOid.clear(); // nothing of the last repository to select here
    m_keepArmed = false;
    m_keepSelected.clear();
    m_keepTopOid.clear();
    m_keepAtTop = false;
    m_simpleOid.clear();
    if (dir.isEmpty()) {
        showNotRepo(QString());
        return;
    }
    m_repoName->setText(QFileInfo(dir).fileName());
    m_branchChip->setText(tr("opening..."));
    m_terminal->setWorkingDirectory(dir);
    QPointer<GitToolWidget> self(this);
    GitEngineRegistry::instance()->engineFor(dir, [self, dir](GitEngine *e, const QString &err) {
        if (!self || self->m_dir != dir)
            return;
        if (!e) {
            self->showNotRepo(err);
            // The guide's first step still applies: read the global name and email.
            self->helperEngine()->identity([self, dir](const GitIdentity &id, const QString &) {
                if (self && self->m_dir == dir && !self->m_engine)
                    self->applyIdentity(id);
            });
            return;
        }
        self->attach(e);
    });
}

void GitToolWidget::showNotRepo(const QString &error) {
    m_engine = nullptr;
    m_stack->setCurrentIndex(PageNotRepo);
    m_banner->hide();
    const bool gitMissing = QStandardPaths::findExecutable(QStringLiteral("git")).isEmpty();
    const bool home = !m_dir.isEmpty() && QDir(m_dir) == QDir(QDir::homePath());
    if (gitMissing) {
        m_notRepoText->setText(tr("Git is not installed on this computer. Install it from "
                                  "git-scm.com, then open this tab again."));
    } else if (m_dir.isEmpty()) {
        m_notRepoText->setText(tr("Open a file from a project, or choose a folder."));
    } else if (home) {
        m_notRepoText->setText(tr("%1 is your home folder. Choose a project folder inside it to "
                                  "keep versions of.")
                                   .arg(QDir::toNativeSeparators(m_dir)));
    } else {
        m_notRepoText->setText(
            tr("%1 doesn't keep versions yet. Turn them on to save versions of your files "
               "and bring old ones back; nothing is uploaded unless you connect a server.")
                .arg(QDir::toNativeSeparators(m_dir)));
    }
    if (!error.isEmpty() && !gitMissing)
        m_notRepoText->setToolTip(error);
    m_turnOnBtn->setVisible(!gitMissing && !m_dir.isEmpty() && !home);
    m_repoName->setText(m_dir.isEmpty() ? tr("Tahni") : QFileInfo(m_dir).fileName());
    m_branchChip->setText(tr("no versions yet"));
    for (QPushButton *b : {m_fetchBtn, m_pullBtn, m_pushBtn, m_mergeBtn})
        b->setEnabled(false);
    emit titleChanged(tr("Tahni"));
    updateGuide();
}

void GitToolWidget::attach(GitEngine *e) {
    detach();
    m_engine = e;
    m_dir = e->root();
    m_terminal->setWorkingDirectory(e->root());
    m_repoName->setText(QFileInfo(e->root()).fileName());
    m_repoName->setToolTip(QDir::toNativeSeparators(e->root()));
    emit titleChanged(tr("Tahni \u00B7 %1").arg(QFileInfo(e->root()).fileName()));
    m_engineConns << connect(e, &GitEngine::actionStarted, this, [this](const QString &title) {
        ++m_running;
        setBusyUi(true, title);
    });
    m_engineConns << connect(e, &GitEngine::progress, this, [this](const QString &t, int pct) {
        if (!m_busy)
            return;
        if (!t.isEmpty())
            m_busyLabel->setText(t);
        if (pct >= 0) {
            m_busyProgress->setRange(0, 100);
            m_busyProgress->setValue(pct);
        }
    });
    m_engineConns << connect(e, &GitEngine::actionFinished, this, [this](const GitOutcome &o) {
        m_running = qMax(0, m_running - 1);
        m_quietUntil = QDateTime::currentMSecsSinceEpoch() + 600;
        if (m_running == 0)
            setBusyUi(false, QString());
        // Actions from MCP (or anything else) refresh the panels too.
        if (o.entry.source != GitSource::Button) {
            refreshStatus();
            refreshRefs();
        }
    });
    m_engineConns << connect(e, &GitEngine::refsChanged, this, [this]() {
        reloadHistory();
        refreshRefs();
    });
    m_engineConns << connect(e, &GitEngine::activityChanged, this, &GitToolWidget::reloadActivity);
    m_engineConns << connect(e, &QObject::destroyed, this, [this]() {
        m_engineConns.clear();
        showNotRepo(QString());
    });
    for (QPushButton *b : {m_fetchBtn, m_pullBtn, m_pushBtn, m_mergeBtn})
        b->setEnabled(true);
    m_stack->setCurrentIndex(m_mode == Simple ? PageSimple : PageFull);
    m_historyModel->setEngine(e);
    m_timelineModel->setEngine(e);
    reloadActivity();
    refreshAll();
    stopWatching();
    resolveCommonDir();
    startWatching();
    emit repositoryOpened(e->root());
}

void GitToolWidget::detach() {
    for (const QMetaObject::Connection &c : m_engineConns)
        disconnect(c);
    m_engineConns.clear();
    stopWatching();
    m_commonDir.clear();
    ++m_watchGen;
    m_running = 0;
    m_saving = false;
    m_engine = nullptr;
    if (m_historyModel)
        m_historyModel->setEngine(nullptr);
    if (m_timelineModel)
        m_timelineModel->setEngine(nullptr);
    if (m_activity)
        m_activity->clear();
    setBusyUi(false, QString());
}

void GitToolWidget::updateHistoryCount() {
    const int total = m_historyModel->rowCount();
    m_historyInfo->setText(m_historyModel->hasMore()
                               ? tr("%n commit(s) loaded, more as you scroll", nullptr, total)
                               : tr("%n commit(s)", nullptr, total));
}

// A live language switch (Preferences): UiRetranslate replaces every text
// tr() gave; what is computed from state (counts, the repository's state,
// the conflict banner, the Undo tip) is computed again here, before it walks.
void GitToolWidget::changeEvent(QEvent *e) {
    QWidget::changeEvent(e);
    if ((e->type() == QEvent::FontChange || e->type() == QEvent::StyleChange) && m_historyModel)
        scheduleTextFit();
    if (e->type() != QEvent::LanguageChange || !m_historyModel)
        return;
    // The History headings come from the model: tell the heading row, or
    // it keeps the height it measured in the language before (Korean's in
    // Hindi, and the guide then fitted unlike a fresh start).
    emit m_historyModel->headerDataChanged(Qt::Horizontal, 0, m_historyModel->columnCount() - 1);
    // After the texts are swapped (the language switch walks the widgets
    // once this event is handled).
    scheduleTextFit();
    if (m_engine) { // no repository: no history to count (as at a fresh start)
        updateHistoryCount();
        applyStatus();
    }
    updateActivityButtons();
}

void GitToolWidget::resizeEvent(QResizeEvent *e) {
    QWidget::resizeEvent(e);
    scheduleFit();
}

bool GitToolWidget::eventFilter(QObject *watched, QEvent *event) {
    if (watched == m_vsplit && event->type() == QEvent::Resize)
        scheduleFit();
    // The log or terminal needs another height (the terminal put its
    // buttons on a second row): share the room out again.
    if (watched == m_bottomSplit && event->type() == QEvent::LayoutRequest && !m_logInTasks &&
        !m_bottomRolled && m_bottomSplit->minimumSizeHint().height() != m_bottomFullMin)
        scheduleFit();
    if (m_activity && watched == m_activity->viewport() && event->type() == QEvent::Resize)
        fitActivityColumns();
    return QWidget::eventFilter(watched, event);
}

void GitToolWidget::scheduleTextFit() {
    if (m_textFitQueued)
        return;
    m_textFitQueued = true;
    QTimer::singleShot(0, this, &GitToolWidget::fitTexts);
}

// No text cut off: hints, column headings and the narrow rows follow the
// language, the font and the theme's padding.
void GitToolWidget::fitTexts() {
    m_textFitQueued = false;
    for (QLineEdit *e : findChildren<QLineEdit *>()) {
        if (qobject_cast<QComboBox *>(e->parentWidget()) ||
            (m_terminal && e == m_terminal->inputField())) // the terminal fits its own
            continue;
        keepHintWhole(e);
    }
    for (QTreeView *v : findChildren<QTreeView *>()) {
        if (QHeaderView *h = v->header())
            h->updateGeometry();
        fitHeadings(v);
    }
    for (QWidget *box :
         {m_historyPane, m_changesPane, static_cast<QWidget *>(m_taskRow), m_actHead, m_termHead}) {
        if (!box)
            continue;
        if (QLayout *l = box->layout())
            l->invalidate();
        box->updateGeometry();
    }
    fitActivityColumns();
    for (GitOverflowRow *r : qAsConst(m_rows))
        r->refit();
    scheduleFit();
}

// A narrow log drops From, then Undo, then Result, then Time (the detail
// beside it has them all); What keeps room for a few words.
void GitToolWidget::fitActivityColumns() {
    if (!m_activity)
        return;
    QHeaderView *h = m_activity->header();
    const int room = m_activity->viewport()->width();
    if (room <= 0 || h->count() < 5)
        return;
    for (int c : {0, 2, 3, 4})
        if (!h->isSectionHidden(c))
            m_actColW[c] = h->sectionSize(c);
    const int whatMin = qMax(headingWidth(h, 1),
                             m_activity->fontMetrics().horizontalAdvance(QLatin1Char('x')) * 14);
    int need = whatMin;
    for (int c : {0, 2, 3, 4})
        need += m_actColW[c];
    QSet<int> drop;
    for (int c : {2, 4, 3, 0}) {
        if (need <= room)
            break;
        drop.insert(c);
        need -= m_actColW[c];
    }
    for (int c : {0, 2, 3, 4}) {
        const bool hide = drop.contains(c);
        if (m_activity->isColumnHidden(c) == hide)
            continue;
        m_activity->setColumnHidden(c, hide);
        if (!hide && m_actColW[c] > 0)
            h->resizeSection(c, m_actColW[c]);
    }
}

void GitToolWidget::scheduleFit() {
    if (m_fitQueued)
        return;
    m_fitQueued = true;
    // After the layouts have placed the bars above (message, conflict).
    QTimer::singleShot(0, this, &GitToolWidget::fitPanes);
}

void GitToolWidget::fitPanes() {
    m_fitQueued = false;
    if (!m_vsplit || !isVisible())
        return;
    // What History and Changes need: 5 commits and 3 files on screen.
    const int histRow = m_historyModel->rowCount() > 0
                            ? m_history->sizeHintForRow(0)
                            : m_history->fontMetrics().height() + 10;
    const int fileRow = m_changes->topLevelItemCount() > 0
                            ? m_changes->sizeHintForRow(0)
                            : m_changes->fontMetrics().height() + 8;
    auto chrome = [](QWidget *pane, QTreeView *list) {
        return pane->minimumSizeHint().height() - list->minimumSizeHint().height() +
               (list->isHeaderHidden() ? 0 : list->header()->sizeHint().height()) +
               2 * list->frameWidth();
    };
    // Never below what the panes need anyway (the splitter would take it
    // from the other one).
    const int histMin = m_historyPane->minimumSizeHint().height();
    const int histWant = qMax(histMin, chrome(m_historyPane, m_history) + 5 * histRow);
    const int histMust = qMax(histMin, histWant - 2 * histRow); // 3 commits
    const int filesWant = qMax(m_changesPane->minimumSizeHint().height(),
                               chrome(m_changesPane, m_changes) + 3 * fileRow);
    // Full mode shows one task: the taller of History and Changes, under
    // the task row, and nothing below it (Activity and Terminal are tasks).
    const int handle = m_centerSplit->handleWidth();
    const int rowH = m_logInTasks && !m_taskRow->isHidden() ? m_taskRow->sizeHint().height() : 0;
    // The task shown needs at least its own minimum (History's details
    // keep their buttons below the list): the guide gets only what is left.
    QWidget *taskPage = m_logInTasks ? m_taskStack->currentWidget() : nullptr;
    const int pageMin = taskPage ? taskPage->minimumSizeHint().height() : 0;
    const int stackWant = m_logInTasks ? rowH + qMax(pageMin, qMax(histWant, filesWant))
                                       : histWant + handle + filesWant;
    const int stackMust = m_logInTasks ? rowH + qMax(pageMin, qMax(histMust, filesWant))
                                       : histMust + handle + filesWant;
    if (!m_bottomRolled && !m_logInTasks)
        m_bottomFullMin = m_bottomSplit->minimumSizeHint().height();
    const int bottomMin = m_logInTasks ? 0 : m_bottomFullMin;

    // The guide and the splitter share what the bars above leave.
    const bool guide = !m_guideScroll->isHidden();
    const int avail = m_vsplit->height() + (guide ? m_guideScroll->height() : 0);
    int guideH = 0;
    if (guide) {
        QWidget *g = m_guideScroll->widget();
        // Use the scroll area's inner width rather than viewport()->width(): a
        // transient vertical scrollbar left over from a previous language or
        // initial height narrows the viewport by ~15 px and can wrap the guide
        // into slim mode on one start but not another.
        const int innerW = m_guideScroll->width() - 2 * m_guideScroll->frameWidth();
        const int w = innerW > 0 ? innerW : m_guideScroll->viewport()->width();
        auto natural = [g, w]() {
            // Fresh: the notes were just shown or hidden, and the layouts
            // keep their children's sizes until told.
            for (QWidget *c : g->findChildren<QWidget *>()) {
                c->updateGeometry();
                if (c->layout())
                    c->layout()->invalidate();
            }
            g->layout()->invalidate();
            return g->hasHeightForWidth() ? g->heightForWidth(w) : g->sizeHint().height();
        };
        const int room = avail - stackWant - m_vsplit->handleWidth() - bottomMin;
        // The log and terminal fold to their headings, and History gives up
        // two rows, before the guide is cut: its steps and buttons stay whole.
        const int bottomFold =
            10 + qMax(m_actHead->sizeHint().height(), m_termHead->sizeHint().height());
        const int roomFolded = avail - stackMust - m_vsplit->handleWidth() - bottomFold;
        // Short of room: the explanations move to tooltips, the steps and
        // their buttons stay.
        bool notes = true;
        for (QLabel *l : qAsConst(m_guideNotes))
            l->setVisible(true);
        m_guide->layout()->setContentsMargins(14, 10, 14, 10);
        for (QWidget *b : qAsConst(m_guideBodies))
            b->setVisible(true);
        int full = natural();
        if (full > room) {
            notes = false;
            for (QLabel *l : qAsConst(m_guideNotes))
                l->setVisible(false);
            m_guide->layout()->setContentsMargins(14, 6, 14, 6); // tighter too
            full = natural();
        }
        // Shorter still (a conflict banner on a small screen): only the step
        // names stay, in one row; a taller window brings their buttons back.
        bool slim = false;
        if (full > qMax(room, roomFolded)) {
            slim = true;
            for (QWidget *b : qAsConst(m_guideBodies))
                b->setVisible(false);
            full = natural();
        }
        for (int i = 0; i < m_guideTitles.size() && i < m_guideNotes.size(); ++i) {
            QString tip = notes ? QString() : m_guideNotes.at(i)->text();
            if (slim)
                tip += QStringLiteral("\n") + tr("Make the window taller to see this step's "
                                                  "buttons.");
            m_guideTitles.at(i)->setToolTip(tip);
        }
        // At least the step titles and their first button, scrolling for the
        // rest, when even that is too tall.
        const int guideFloor =
            qMin(full, fontMetrics().height() * 2 + m_idSave->sizeHint().height() + 24);
        guideH = qBound(guideFloor, qMax(room, roomFolded), full);
        if (m_guideScroll->height() != guideH)
            m_guideScroll->setFixedHeight(guideH);
    }
    const int vh = avail - guideH - m_vsplit->handleWidth();
    if (m_logInTasks) {
        m_vsplit->setSizes({vh + m_vsplit->handleWidth(), 0});
        return;
    }
    if (!m_vsplitMoved) {
        // Too short for 3 commits and 3 files above the log: fold the log
        // and terminal to their headings (the button beside Undo opens them).
        // With the guide shown, its room above counted on the log folding
        // first (roomFolded): fold as soon as History would show fewer than
        // 5 commits with the log open. (It kept the log open with 3 commits
        // at 1280x800, where 1024x768 folded it and showed 5.)
        setBottomRolledUp(vh - bottomMin < (guide ? stackWant : stackMust));
        const int bottomFloor =
            m_bottomRolled ? m_bottomSplit->minimumSizeHint().height() : bottomMin;
        // Folded, the headings get only their own height (no gap below them);
        // otherwise the log gets a quarter, more than its minimum only when
        // History and Changes have what they need.
        const int bottom =
            m_bottomRolled ? bottomFloor : qMax(bottomFloor, qMin(vh - stackWant, vh / 4));
        m_vsplit->setSizes({vh - bottom, bottom});
    }
    // As at a fresh start, whatever languages came before.
    if (!m_bottomMoved)
        m_bottomSplit->setSizes({620, 420});
}

void GitToolWidget::setBottomRolledUp(bool up) {
    if (m_bottomRolled == up)
        return;
    m_bottomRolled = up;
    m_activityBody->setVisible(!up);
    m_terminal->setVisible(!up);
    m_bottomShowBtn->setVisible(up);
}

void GitToolWidget::showEvent(QShowEvent *e) {
    QWidget::showEvent(e);
    scheduleFit();
    // Files may have changed in the editor or outside while hidden.
    if (m_engine && !e->spontaneous())
        refreshAll();
    startWatching();
}

void GitToolWidget::hideEvent(QHideEvent *e) {
    QWidget::hideEvent(e);
    // Another tab in front: nothing to keep current. (A minimised window
    // keeps watching; it shows again without a refresh.)
    if (!e->spontaneous())
        stopWatching();
}

// ── A git run outside ──────────────────────────────────────────────────
// While the tab shows, the git folder is watched: HEAD, the index, packed-refs
// and the merge / rebase markers live there (a change shows on the folder),
// the branches, tags and server branches under refs/. A burst of changes
// (a rebase) refreshes once, 300 ms after it settles or at most 1.5 s after
// it began. The refresh is the usual one: its git status takes no lock.

void GitToolWidget::resolveCommonDir() {
    m_commonDir.clear();
    if (!m_engine)
        return;
    // A linked worktree has its own git folder (HEAD, index) and shares the
    // refs with the main one: git rev-parse --git-common-dir names it.
    const int gen = ++m_watchGen;
    const QString root = m_engine->root();
    auto *p = new QProcess(this);
    p->setWorkingDirectory(root);
    connect(p, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished), this,
            [this, p, gen, root](int code, QProcess::ExitStatus st) {
                p->deleteLater();
                if (gen != m_watchGen || !m_engine)
                    return;
                const QString out = QString::fromUtf8(p->readAllStandardOutput()).trimmed();
                if (st == QProcess::NormalExit && code == 0 && !out.isEmpty())
                    m_commonDir = QDir::cleanPath(QDir(root).absoluteFilePath(out));
                if (m_gitWatch && !m_gitWatch->directories().isEmpty())
                    watchGitDirs();
            });
    connect(p, &QProcess::errorOccurred, p, [p](QProcess::ProcessError) { p->deleteLater(); });
    p->start(QStringLiteral("git"), {QStringLiteral("rev-parse"), QStringLiteral("--git-common-dir")});
}

void GitToolWidget::startWatching() {
    if (!m_engine || !isVisible() || m_engine->gitDir().isEmpty())
        return;
    watchGitDirs();
}

void GitToolWidget::stopWatching() {
    if (!m_gitWatch)
        return;
    const QStringList dirs = m_gitWatch->directories();
    if (!dirs.isEmpty())
        m_gitWatch->removePaths(dirs);
    const QStringList files = m_gitWatch->files();
    if (!files.isEmpty())
        m_gitWatch->removePaths(files);
    m_gitWatchTimer->stop();
    m_burstStart = 0;
}

void GitToolWidget::watchGitDirs() {
    if (!m_engine)
        return;
    const QString gitDir = QDir::cleanPath(m_engine->gitDir());
    const QString common = m_commonDir.isEmpty() ? gitDir : m_commonDir;
    QStringList want = {gitDir};
    if (common != gitDir)
        want << common;
    // refs and every folder under it (feature/x keeps its file in refs/heads/feature).
    QStringList todo = {common + QStringLiteral("/refs")};
    while (!todo.isEmpty() && want.size() < 256) {
        const QString d = todo.takeFirst();
        if (!QFileInfo(d).isDir())
            continue;
        want << d;
        for (const QString &sub : QDir(d).entryList(QDir::Dirs | QDir::NoDotAndDotDot))
            todo << d + QLatin1Char('/') + sub;
    }
    QStringList add;
    const QStringList have = m_gitWatch->directories();
    for (const QString &d : qAsConst(want))
        if (!have.contains(d))
            add << d;
    if (!add.isEmpty())
        m_gitWatch->addPaths(add);
}

void GitToolWidget::onGitDirChanged() {
    if (!m_engine || !isVisible())
        return;
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    if (!m_gitWatchTimer->isActive())
        m_burstStart = now;
    // Settles for 300 ms, or 1.5 s into a long burst.
    if (now - m_burstStart < 1200 || !m_gitWatchTimer->isActive())
        m_gitWatchTimer->start(300);
}

void GitToolWidget::onGitWatchTimeout() {
    m_burstStart = 0;
    if (!m_engine || !isVisible())
        return;
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    // Our own action changed it: the engine refreshes after it anyway.
    if (m_running > 0 || now < m_quietUntil)
        return;
    // A query of ours is still out: look again once it is back.
    if (m_engine->pendingJobs() > 0) {
        m_gitWatchTimer->start(300);
        return;
    }
    watchGitDirs(); // a new branch folder under refs/
    refreshAll();
}

void GitToolWidget::refreshAll() {
    if (!m_engine) {
        if (!m_dir.isEmpty() && m_stack->currentIndex() == PageNotRepo)
            openFolder(m_dir);
        return;
    }
    m_engine->refresh();
    refreshStatus();
    refreshRefs();
}

void GitToolWidget::refreshStatus() {
    if (!m_engine)
        return;
    const int gen = ++m_refreshGen;
    ++m_refreshPending;
    QPointer<GitToolWidget> self(this);
    m_engine->status([self, gen](const GitStatus &st) {
        if (!self)
            return;
        --self->m_refreshPending;
        if (gen == self->m_refreshGen) {
            self->m_status = st;
            self->m_statusFailed = !st.ok;
            self->applyStatus();
        }
        if (self->m_refreshPending == 0)
            emit self->refreshed();
    });
}

void GitToolWidget::refreshRefs() {
    if (!m_engine)
        return;
    QPointer<GitToolWidget> self(this);
    m_refreshPending += 5;
    auto doneOne = [self]() {
        if (!self)
            return false;
        --self->m_refreshPending;
        return true;
    };
    auto maybeDone = [self]() {
        if (self && self->m_refreshPending == 0)
            emit self->refreshed();
    };
    m_engine->branches([self, doneOne, maybeDone](const QVector<GitBranchInfo> &b, const QString &) {
        if (!doneOne())
            return;
        self->m_branches = b;
        self->fillSidebar();
        self->updateHeader();
        maybeDone();
    });
    m_engine->remotes([self, doneOne, maybeDone](const QVector<GitRemoteInfo> &r, const QString &) {
        if (!doneOne())
            return;
        self->m_remotes = r;
        self->fillSidebar();
        self->updateHeader();
        self->updateGuide();
        maybeDone();
    });
    m_engine->tags([self, doneOne, maybeDone](const QVector<GitTagInfo> &t, const QString &) {
        if (!doneOne())
            return;
        self->m_tags = t;
        self->fillSidebar();
        maybeDone();
    });
    m_engine->stashes([self, doneOne, maybeDone](const QVector<GitStashInfo> &s, const QString &) {
        if (!doneOne())
            return;
        self->m_stashes = s;
        self->fillSidebar();
        maybeDone();
    });
    m_engine->identity([self, doneOne, maybeDone](const GitIdentity &id, const QString &) {
        if (!doneOne())
            return;
        self->applyIdentity(id);
        maybeDone();
    });
}

void GitToolWidget::applyIdentity(const GitIdentity &id) {
    m_identity = id;
    m_hasIdentity = !id.name.isEmpty() && !id.email.isEmpty();
    if (!m_idName->hasFocus() && m_idName->text().isEmpty())
        m_idName->setText(id.name);
    if (!m_idEmail->hasFocus() && m_idEmail->text().isEmpty())
        m_idEmail->setText(id.email);
    updateGuide();
}

GitEngine *GitToolWidget::helperEngine() {
    if (!m_helperEngine)
        m_helperEngine = new GitEngine(m_dir.isEmpty() ? QDir::homePath() : m_dir, this);
    return m_helperEngine;
}

void GitToolWidget::reloadHistory() {
    if (!m_engine)
        return;
    // Keep showing the selected commit if it is still there (a commit just
    // made, waiting to be selected, goes first).
    const bool samePlace = m_keepOid.isEmpty() || m_keepOid == m_detailsOid;
    if (m_keepOid.isEmpty())
        m_keepOid = m_detailsOid;
    // A reload armed earlier and not landed yet already holds the place.
    if (!m_keepArmed) {
        m_keepSelected.clear();
        m_keepTopOid.clear();
        m_keepTopDy = 0;
        m_keepAtTop = false;
        if (samePlace) {
            for (const QModelIndex &i : m_history->selectionModel()->selectedRows())
                m_keepSelected << i.data(GitHistoryModel::OidRole).toString();
            // At the very top, stay there: a new commit shows up above.
            m_keepAtTop = m_history->verticalScrollBar()->value() == 0;
            const QModelIndex top =
                m_keepAtTop ? QModelIndex() : m_history->indexAt(QPoint(1, 1));
            if (top.isValid()) {
                m_keepTopOid = top.data(GitHistoryModel::OidRole).toString();
                m_keepTopDy = m_history->visualRect(top).top();
            }
        }
    }
    m_keepArmed = true;
    // As many rows as are loaded now, so a commit far down is found again.
    m_historyModel->reload(qMax(m_historyModel->rowCount(), m_historyModel->rowOf(m_keepOid) + 1));
    m_timelineModel->reload();
}

void GitToolWidget::selectCommitWhenLoaded(const QString &oid) {
    if (oid.isEmpty())
        return;
    const int row = m_historyModel->rowOf(oid);
    if (row >= 0 && !m_keepArmed) {
        m_history->setCurrentIndex(m_historyModel->index(row, GitHistoryModel::ColSubject));
        return;
    }
    // Not loaded yet: the reload that the new commit brings selects it.
    m_keepOid = oid;
}

void GitToolWidget::applyStatus() {
    updateHeader();
    fillChanges();
    fillConflicts();
    updateGuide();
    const int n = m_status.entries.size();
    if (m_statusFailed) {
        // Moved, deleted or broken: say so instead of "nothing changed".
        const QString why = m_status.error.trimmed().section(QLatin1Char('\n'), 0, 0);
        const QString text =
            why.isEmpty()
                ? tr("Git couldn't read this repository. Was the folder moved or deleted?")
                : tr("Git couldn't read this repository: %1").arg(why);
        setMessage(text, QStringLiteral("error"));
        m_simpleState->setText(text);
    } else if (m_status.unborn)
        m_simpleState->setText(tr("No versions saved yet. Press Save a version to keep the "
                                  "first one."));
    else if (n == 0)
        m_simpleState->setText(tr("Nothing changed since the last version."));
    else
        m_simpleState->setText(tr("%n file(s) changed since the last version.", nullptr, n));
    m_saveVersionBtn->setEnabled(!m_statusFailed && !m_saving && (n > 0 || m_status.unborn));
    const QString root = m_engine ? m_engine->root() : m_dir;
    m_simpleTitle->setText(tr("Versions of %1").arg(QFileInfo(root).fileName()));
    m_simpleTitle->setToolTip(QDir::toNativeSeparators(root));
}

void GitToolWidget::updateHeader() {
    if (!m_engine)
        return;
    QString chip;
    if (m_status.detached)
        chip = tr("no branch (%1)").arg(shortOid(m_status.headOid));
    else
        chip = m_status.branch;
    if (!m_status.upstream.isEmpty())
        chip += QStringLiteral("  \u2191%1 \u2193%2").arg(m_status.ahead).arg(m_status.behind);
    else if (!m_status.branch.isEmpty() && !m_status.unborn)
        chip += QStringLiteral("  ") + tr("(not on a server yet)");
    m_branchChip->setText(chip);
    const bool hasRemote = !m_remotes.isEmpty();
    const bool publish = hasRemote && m_status.upstream.isEmpty() && !m_status.branch.isEmpty();
    m_pushBtn->setText(publish ? tr("Publish branch") : tr("Push (Upload)"));
    m_pushBtn->setToolTip(publish ? tr("Upload this branch to the server for the first time "
                                       "(git push -u).")
                                  : tr("Upload your saved versions (commits) to the server "
                                       "(git push)."));
    m_pullBtn->setEnabled(!m_busy && !m_status.upstream.isEmpty());
    m_pullBtn->setToolTip(m_status.upstream.isEmpty()
                              ? tr("This branch isn't connected to a server branch yet. Publish "
                                   "it first.")
                              : tr("Download the server's new commits and merge them into this "
                                   "branch (git pull)."));
    m_fetchBtn->setEnabled(!m_busy && hasRemote);
}

void GitToolWidget::fillSidebar() {
    fillConnectPage(); // the same servers, listed on Connect
    // Remember which sections were collapsed.
    QHash<int, bool> collapsed;
    for (int i = 0; i < m_sidebar->topLevelItemCount(); ++i) {
        QTreeWidgetItem *s = m_sidebar->topLevelItem(i);
        collapsed.insert(s->data(0, RoleExtra).toInt(), !s->isExpanded());
    }
    // Keep the user's place, as fillChanges does: every refresh (an action,
    // or a change seen on disk, which macOS reports late) rebuilds the list,
    // and Enter or the Menu key would then find no current row.
    const auto rowKey = [](const QTreeWidgetItem *it) {
        const int kind = it->data(0, RoleKind).toInt();
        return QString::number(kind) + QLatin1Char('\n') +
               it->data(0, kind == KindSection ? RoleExtra : RoleName).toString();
    };
    const QTreeWidgetItem *was = m_sidebar->currentItem();
    const QString wasKey = was ? rowKey(was) : QString();
    const bool wasSelected = was && was->isSelected();
    const int scroll = m_sidebar->verticalScrollBar()->value();
    m_sidebar->clear();
    const GitUiPalette p = gitUiPalette();
    auto section = [&](int id, const QString &title) {
        auto *s = new QTreeWidgetItem(m_sidebar, {title});
        s->setData(0, RoleKind, KindSection);
        s->setData(0, RoleExtra, id);
        QFont f = s->font(0);
        f.setBold(true);
        s->setFont(0, f);
        s->setForeground(0, QColor(p.muted));
        s->setFlags(Qt::ItemIsEnabled);
        s->setExpanded(!collapsed.value(id, false));
        return s;
    };
    QTreeWidgetItem *lb = section(0, tr("Local branches"));
    for (const GitBranchInfo &b : m_branches) {
        if (b.isRemote)
            continue;
        QString text = b.name;
        if (!b.upstream.isEmpty() && (b.ahead || b.behind))
            text += QStringLiteral("  \u2191%1 \u2193%2").arg(b.ahead).arg(b.behind);
        if (b.upstream.isEmpty())
            text += QStringLiteral("  \u00B7 ") + tr("local only");
        auto *it = new QTreeWidgetItem(lb, {text});
        it->setData(0, RoleKind, KindBranch);
        it->setData(0, RoleName, b.name);
        it->setToolTip(0, b.upstream.isEmpty()
                              ? tr("%1 is only on this computer. Right-click > Publish to upload "
                                   "it.")
                                    .arg(b.name)
                              : tr("%1 follows %2. Click to switch to it.").arg(b.name, b.upstream));
        if (b.isHead) {
            QFont f = it->font(0);
            f.setBold(true);
            it->setFont(0, f);
            it->setForeground(0, QColor(p.primaryText));
            it->setToolTip(0, tr("You're on %1.").arg(b.name));
        }
    }
    QTreeWidgetItem *rs = section(1, tr("Remotes"));
    for (const GitRemoteInfo &r : m_remotes) {
        const GitHost::Info info = GitHost::detect(r.fetchUrl);
        auto *it = new QTreeWidgetItem(rs, {r.name});
        it->setData(0, RoleKind, KindRemote);
        it->setData(0, RoleName, r.name);
        it->setIcon(0, hostBadge(info.kind));
        it->setToolTip(0, r.fetchUrl);
        auto *url = new QTreeWidgetItem(it, {r.fetchUrl});
        url->setData(0, RoleKind, KindRemoteUrl);
        url->setData(0, RoleName, r.name);
        url->setForeground(0, QColor(p.muted));
        url->setToolTip(0, r.fetchUrl);
        for (const GitBranchInfo &b : m_branches) {
            if (!b.isRemote || b.remote != r.name || b.name.endsWith(QLatin1String("/HEAD")))
                continue;
            auto *rb = new QTreeWidgetItem(it, {b.name.mid(r.name.size() + 1)});
            rb->setData(0, RoleKind, KindRemoteBranch);
            rb->setData(0, RoleName, b.name);
            rb->setToolTip(0, tr("%1 on the server. Double-click to work on it here.").arg(b.name));
        }
        it->setExpanded(true);
    }
    if (m_remotes.isEmpty()) {
        auto *none = new QTreeWidgetItem(rs, {tr("No server yet")});
        none->setForeground(0, QColor(p.muted));
        none->setFlags(Qt::ItemIsEnabled);
    }
    QTreeWidgetItem *ts = section(2, tr("Tags"));
    for (const GitTagInfo &t : m_tags) {
        auto *it = new QTreeWidgetItem(ts, {t.name});
        it->setData(0, RoleKind, KindTag);
        it->setData(0, RoleName, t.name);
        it->setData(0, RoleExtra, t.target);
        it->setToolTip(0, t.subject);
    }
    QTreeWidgetItem *ss = section(3, tr("Stashes"));
    for (const GitStashInfo &s : m_stashes) {
        auto *it = new QTreeWidgetItem(ss, {s.message});
        it->setData(0, RoleKind, KindStash);
        it->setData(0, RoleName, s.index);
        it->setToolTip(0, tr("Right-click it, or press Enter, to Pop (bring back) or Drop (throw "
                               "away)."));
    }
    if (!wasKey.isEmpty())
        for (QTreeWidgetItemIterator i(m_sidebar); *i; ++i)
            if (rowKey(*i) == wasKey) {
                m_sidebar->setCurrentItem(*i, 0,
                                          wasSelected ? QItemSelectionModel::ClearAndSelect
                                                      : QItemSelectionModel::NoUpdate);
                break;
            }
    m_sidebar->verticalScrollBar()->setValue(scroll);
}

void GitToolWidget::fillChanges() {
    // Keep the user's place: the current file and the scroll position.
    const QTreeWidgetItem *was = m_changes->currentItem();
    const QString currentPath = was ? was->data(0, RolePath).toString() : QString();
    const int scroll = m_changes->verticalScrollBar()->value();
    m_fillingChanges = true;
    m_changes->clear();
    const GitUiPalette p = gitUiPalette();
    // By path, so a file doesn't jump when it is ticked (git lists staged first).
    QVector<const GitStatusEntry *> sorted;
    for (const GitStatusEntry &e : m_status.entries)
        if (!e.ignored)
            sorted << &e;
    std::stable_sort(sorted.begin(), sorted.end(), [](const GitStatusEntry *a,
                                                      const GitStatusEntry *b) {
        return a->path < b->path;
    });
    QTreeWidgetItem *current = nullptr;
    for (const GitStatusEntry *ep : sorted) {
        const GitStatusEntry &e = *ep;
        const QChar st = e.conflicted ? QLatin1Char('U')
                                      : (e.x != QLatin1Char('.') && e.x != QLatin1Char('?') ? e.x
                                                                                            : e.y);
        auto *it = new QTreeWidgetItem(m_changes,
                                       {QDir::toNativeSeparators(e.path),
                                        statusWord(st, e.untracked, e.conflicted)});
        it->setData(0, RolePath, e.path);
        it->setData(0, RoleStatus, st);
        it->setData(0, RoleUntracked, e.untracked);
        it->setFlags(it->flags() | Qt::ItemIsUserCheckable);
        const bool staged = e.staged(), unstaged = e.unstaged() || e.untracked;
        it->setCheckState(0, staged && unstaged ? Qt::PartiallyChecked
                                                : (staged ? Qt::Checked : Qt::Unchecked));
        QColor c(p.text);
        if (e.conflicted || st == QLatin1Char('D'))
            c = QColor(p.error);
        else if (e.untracked || st == QLatin1Char('A'))
            c = QColor(p.success);
        else
            c = QColor(p.warning);
        it->setForeground(1, c);
        // A narrow list drops the folders first; the tooltip has the whole path.
        it->setToolTip(0, e.origPath.isEmpty()
                              ? QDir::toNativeSeparators(e.path)
                              : QDir::toNativeSeparators(e.path) + QLatin1Char('\n') +
                                    tr("Renamed from %1").arg(e.origPath));
        if (!currentPath.isEmpty() && e.path == currentPath)
            current = it;
    }
    if (current)
        m_changes->setCurrentItem(current);
    m_changes->verticalScrollBar()->setValue(scroll);
    const int n = m_changes->topLevelItemCount();
    m_changesTitle->setText(m_statusFailed ? tr("Changes: couldn't be read")
                            : n == 0       ? tr("Changes: none, everything is saved")
                                           : tr("Changes (%1)").arg(n));
    if (m_taskBtns.size() > TaskChanges)
        m_taskBtns.at(TaskChanges)->setText(n > 0 ? tr("Changes (%1)").arg(n) : tr("Changes"));
    int ticked = 0;
    for (const GitStatusEntry &s : m_status.entries)
        ticked += s.staged() ? 1 : 0;
    const QString onBranch =
        m_status.branch.isEmpty() ? tr("this version (no branch is checked out)")
                                  : m_status.branch;
    QString will;
    if (n > 0 && !m_statusFailed) {
        if (ticked == 0 || ticked == n)
            will = tr("Commit will save %n changed file(s) as a new version on %1.", nullptr, n)
                       .arg(onBranch);
        else
            will = tr("Commit will save %n ticked file(s) as a new version on %1; the other "
                      "changes stay as they are.",
                      nullptr, ticked)
                       .arg(onBranch);
        const QString remote = currentRemote();
        if (!remote.isEmpty())
            will += QLatin1Char(' ') +
                    tr("Commit and Push also uploads it to %1. Nothing is lost: Undo takes a "
                       "commit back.")
                        .arg(remote);
    }
    m_willDo->setText(will);
    m_willDo->setVisible(!will.isEmpty());
    m_fillingChanges = false;
    m_commitBtn->setEnabled(n > 0 && m_status.state.isEmpty() && !m_saving);
    m_commitPushBtn->setEnabled(n > 0 && m_status.state.isEmpty() && !m_saving);
}

void GitToolWidget::fillConflicts() {
    while (QLayoutItem *li = m_bannerRows->takeAt(0)) {
        if (QWidget *w = li->widget())
            w->deleteLater();
        delete li;
    }
    const QString state = m_status.state;
    if (state.isEmpty() || !m_engine) {
        m_banner->hide();
        // The guide stepped aside for the conflict; bring it back.
        if (m_guideYielded) {
            m_guideYielded = false;
            setGuideVisible(true);
        }
        return;
    }
    if (m_banner->isHidden() && !m_guide->isHidden()) {
        // A conflict needs the room more than the first steps do.
        m_guideYielded = true;
        setGuideVisible(false);
    }
    const QVector<GitStatusEntry> conflicts = m_status.conflicts();
    QString what;
    if (state == QLatin1String("merging")) {
        const GitActivityEntry *e = m_engine->activity().lastInProgress();
        QString from;
        if (e && e->action == QLatin1String("merge"))
            for (const GitCommandRecord &c : e->commands)
                if (c.args.value(0) == QLatin1String("merge") && !c.args.isEmpty())
                    from = c.args.last();
        if (from.isEmpty())  // started elsewhere: a terminal, another program
            from = mergeSourceOnDisk(m_engine->gitDir(), m_branches);
        what = from.isEmpty()
                   ? tr("Merging into %1").arg(m_status.branch)
                   : tr("Merging %1 into %2").arg(from, m_status.branch);
        m_continueBtn->setText(tr("Continue merge"));
        m_abortBtn->setText(tr("Abort merge"));
    } else if (state == QLatin1String("rebasing")) {
        what = conflicts.isEmpty()
                   ? tr("History rewrite paused, so you can split a commit: save the pieces as "
                        "commits, then Continue")
                   : tr("Rewriting history");
        m_continueBtn->setText(tr("Continue"));
        m_abortBtn->setText(tr("Abort rewrite"));
    } else if (state == QLatin1String("cherry-picking")) {
        what = tr("Copying a commit (cherry-pick)");
        m_continueBtn->setText(tr("Continue"));
        m_abortBtn->setText(tr("Abort"));
    } else {
        what = tr("Reverting a commit");
        m_continueBtn->setText(tr("Continue"));
        m_abortBtn->setText(tr("Abort"));
    }
    m_bannerTitle->setText(
        conflicts.isEmpty()
            ? QStringLiteral("<b>%1</b>").arg(what.toHtmlEscaped())
            : tr("<b>%1</b> \u2014 resolve the conflicts, then continue").arg(what.toHtmlEscaped()));
    const int shown = qMin(conflicts.size(), 40);
    for (int i = 0; i < shown; ++i) {
        const GitStatusEntry c = conflicts.at(i);
        auto *row = new QWidget;
        row->setObjectName(QStringLiteral("conflictRow"));
        row->setProperty("path", c.path);
        auto *h = new QHBoxLayout(row);
        h->setContentsMargins(0, 0, 0, 0);
        auto *name = new QLabel(QStringLiteral("<b>%1</b>").arg(c.path.toHtmlEscaped()));
        h->addWidget(name);
        auto *kind = new QLabel(c.conflictKind());
        kind->setProperty("muted", true);
        h->addWidget(kind);
        h->addStretch();
        auto *mine = button(tr("Keep mine"), tr("Use your version of %1.").arg(c.path),
                            QStringLiteral("keepMine"));
        auto *theirs = button(tr("Keep theirs"),
                              tr("Use the incoming version of %1.").arg(c.path),
                              QStringLiteral("keepTheirs"));
        auto *edit = button(tr("Open in editor"),
                            tr("Choose line by line in the editor, then press Mark resolved."),
                            QStringLiteral("openConflict"));
        auto *mark = button(tr("Mark resolved"),
                            tr("You fixed %1 by hand: use it as it is now.").arg(c.path),
                            QStringLiteral("markResolved"));
        for (QPushButton *b : {mine, theirs, edit, mark})
            h->addWidget(b);
        QPointer<GitEngine> e = m_engine;
        const QString path = c.path;
        connect(mine, &QPushButton::clicked, this, [this, e, path]() {
            run([e, path](bool, GitEngine::Done d) {
                if (e)
                    e->resolveConflict(path, QStringLiteral("ours"), GitSource::Button, d);
            });
        });
        connect(theirs, &QPushButton::clicked, this, [this, e, path]() {
            run([e, path](bool, GitEngine::Done d) {
                if (e)
                    e->resolveConflict(path, QStringLiteral("theirs"), GitSource::Button, d);
            });
        });
        connect(edit, &QPushButton::clicked, this, [this, path]() {
            emit resolveInEditorRequested(QDir(m_engine ? m_engine->root() : m_dir).filePath(path));
        });
        connect(mark, &QPushButton::clicked, this, [this, e, path]() {
            if (!e)
                return;
            QPointer<GitToolWidget> self(this);
            e->fileAt(QString(), path, [self, e, path](const QByteArray &bytes, const QString &) {
                if (!self || !e)
                    return;
                static const QRegularExpression marker(QStringLiteral("^(<{7}|>{7})( |$)"),
                                                       QRegularExpression::MultilineOption);
                if (marker.match(QString::fromUtf8(bytes)).hasMatch()) {
                    self->setMessage(tr("%1 still has conflict markers (<<<<<<< or >>>>>>>). "
                                        "Choose a side, or edit them out first.")
                                         .arg(path),
                                     QStringLiteral("error"));
                    return;
                }
                self->run([e, path](bool, GitEngine::Done d) {
                    if (e)
                        e->markResolved({path}, GitSource::Button, d);
                });
            });
        });
        m_bannerRows->addWidget(row);
    }
    if (conflicts.size() > shown)
        m_bannerRows->addWidget(muted(tr("and %n more file(s)", nullptr,
                                         conflicts.size() - shown)));
    m_continueBtn->setEnabled(true);
    m_continueBtn->setToolTip(conflicts.isEmpty()
                                  ? tr("Finish.")
                                  : tr("Resolve every file first."));
    m_banner->show();
}

void GitToolWidget::updateGuide() {
    const GitUiPalette p = gitUiPalette();
    const bool done[4] = {m_hasIdentity, !m_remotes.isEmpty(),
                          m_engine && !m_status.unborn && !m_status.headOid.isEmpty(),
                          m_engine && !m_status.upstream.isEmpty()};
    for (int i = 0; i < 4; ++i) {
        m_stepIcon[i]->setPixmap(stepPixmap(done[i], i + 1, p));
        m_stepIcon[i]->setProperty("done", done[i]);
        m_stepIcon[i]->setAccessibleName(done[i] ? tr("Step %1 done").arg(i + 1)
                                                 : tr("Step %1 to do").arg(i + 1));
    }
    // Every step done: fold the guide away, unless the user has chosen for themselves.
    if (done[0] && done[1] && done[2] && done[3] && !m_guide->isHidden() &&
        !QSettings().contains(QStringLiteral("GitTool/guideHidden")))
        setGuideVisible(false);
}

QStringList GitToolWidget::guideStepsDone() const {
    QStringList out;
    for (int i = 0; i < 4; ++i)
        if (m_stepIcon[i]->property("done").toBool())
            out << QString::number(i + 1);
    return out;
}

// ── Commit details and diffs ───────────────────────────────────────────

// The +added / -removed columns of a commit's file list.
static void colourCounts(QTreeWidget *list, const GitUiPalette &p) {
    for (int i = 0; i < list->topLevelItemCount(); ++i) {
        QTreeWidgetItem *it = list->topLevelItem(i);
        it->setForeground(2, QColor(p.success));
        it->setForeground(3, QColor(p.error));
    }
}

static void fillFileList(QTreeWidget *list, const GitCommitDetails &d, bool simple,
                         const GitUiPalette &p) {
    list->clear();
    const QString parent = d.parents.value(0);
    for (const GitFileChange &f : d.files) {
        QTreeWidgetItem *it;
        const QString word = statusWord(f.status, false, false);
        if (simple) {
            it = new QTreeWidgetItem(list, {QDir::toNativeSeparators(f.path), word});
        } else {
            it = new QTreeWidgetItem(
                list, {QString(f.status), QDir::toNativeSeparators(f.path),
                       f.binary ? QStringLiteral("-") : QStringLiteral("+%1").arg(f.added),
                       f.binary ? QStringLiteral("-") : QStringLiteral("\u2212%1").arg(f.removed)});
            it->setToolTip(0, word);
        }
        it->setData(0, RolePath, f.path);
        it->setData(0, RoleOrig, f.origPath);
        it->setData(0, RoleStatus, f.status);
        it->setData(0, RoleExtra, parent);
        // A narrow list drops the folders first; the tooltip has the whole path.
        it->setToolTip(simple ? 0 : 1,
                       f.origPath.isEmpty()
                           ? QDir::toNativeSeparators(f.path)
                           : QDir::toNativeSeparators(f.path) + QLatin1Char('\n') +
                                 GitToolWidget::tr("Renamed from %1").arg(f.origPath));
    }
    if (!simple)
        colourCounts(list, p);
}

void GitToolWidget::showCommitDetails(const QString &oid) {
    m_detailsOid = oid;
    const bool has = !oid.isEmpty() && m_engine;
    m_detEmpty->setVisible(!has);
    for (QWidget *w : {static_cast<QWidget *>(m_detSubject), static_cast<QWidget *>(m_detMeta),
                       static_cast<QWidget *>(m_detBody), static_cast<QWidget *>(m_detFiles),
                       m_detButtons})
        w->setVisible(has);
    // The buttons below the details came or went: History's minimum height
    // changed, so the guide's share is worked out again.
    if (m_detButtons->isVisibleTo(this) != m_detButtonsFitted) {
        m_detButtonsFitted = m_detButtons->isVisibleTo(this);
        scheduleFit();
    }
    // Clear at once, so a click can't open a file of the commit shown before.
    m_detFiles->clear();
    if (!has)
        return;
    QPointer<GitToolWidget> self(this);
    m_engine->commitDetails(oid, [self, oid](const GitCommitDetails &d) {
        if (!self || self->m_detailsOid != oid)
            return;
        if (!d.error.isEmpty()) {
            self->m_detSubject->setText(d.error);
            return;
        }
        const QString subject = d.message.section(QLatin1Char('\n'), 0, 0);
        const QString body = d.message.section(QLatin1Char('\n'), 1).trimmed();
        self->m_detSubject->setText(subject);
        self->m_detMeta->setText(
            tr("%1 <%2>\n%3 \u00B7 %4")
                .arg(d.authorName, d.authorEmail,
                     QLocale().toString(d.authorTime.toLocalTime(), QLocale::ShortFormat),
                     shortOid(d.oid)));
        self->m_detBody->setText(body);
        self->m_detBody->setVisible(!body.isEmpty());
        fillFileList(self->m_detFiles, d, false, gitUiPalette());
    });
}

void GitToolWidget::showSimpleVersion(const QString &oid) {
    m_simpleOid = oid;
    m_simpleFiles->clear();
    m_seeChangesBtn->setEnabled(!oid.isEmpty());
    m_restoreBtn->setEnabled(!oid.isEmpty());
    if (oid.isEmpty() || !m_engine)
        return;
    QPointer<GitToolWidget> self(this);
    m_engine->commitDetails(oid, [self, oid](const GitCommitDetails &d) {
        if (!self || self->m_simpleOid != oid)
            return;
        fillFileList(self->m_simpleFiles, d, true, gitUiPalette());
        self->m_simpleFilesTitle->setText(
            tr("%n file(s) in this version", nullptr, d.files.size()));
    });
}

void GitToolWidget::openCommitFileDiff(const QString &oid, const QString &parent,
                                       const QString &path, const QString &origPath,
                                       QChar status) {
    if (!m_engine || oid.isEmpty() || path.isEmpty())
        return;
    QPointer<GitToolWidget> self(this);
    QPointer<GitEngine> e = m_engine;
    const QString oldPath = origPath.isEmpty() ? path : origPath;
    const bool added = status == QLatin1Char('A') || parent.isEmpty();
    const bool deleted = status == QLatin1Char('D');
    const QString title = tr("%1 in %2").arg(QFileInfo(path).fileName(), shortOid(oid));
    auto withNew = [self, e, oid, path, deleted, title, parent](const QByteArray &oldBytes) {
        if (!self || !e)
            return;
        auto show = [self, oldBytes, path, title, parent, oid](const QByteArray &newBytes) {
            if (self)
                self->showBytesDiff(oldBytes, newBytes, path, title,
                                    parent.isEmpty() ? tr("(nothing)") : shortOid(parent),
                                    shortOid(oid), false);
        };
        if (deleted)
            show(QByteArray());
        else
            e->fileAt(oid, path, [show](const QByteArray &b, const QString &) { show(b); });
    };
    if (added)
        withNew(QByteArray());
    else
        e->fileAt(parent, oldPath, [withNew](const QByteArray &b, const QString &) { withNew(b); });
}

void GitToolWidget::openWorkingFileDiff(const QString &path, QChar status, bool untracked) {
    if (!m_engine || path.isEmpty())
        return;
    QPointer<GitToolWidget> self(this);
    QPointer<GitEngine> e = m_engine;
    const bool noOld = untracked || status == QLatin1Char('A') || m_status.unborn;
    const bool noNew = status == QLatin1Char('D');
    const QString title = tr("%1: your changes").arg(QFileInfo(path).fileName());
    auto withOld = [self, e, path, noNew, title](const QByteArray &oldBytes) {
        if (!self || !e)
            return;
        auto show = [self, oldBytes, path, title](const QByteArray &newBytes) {
            if (self)
                self->showBytesDiff(oldBytes, newBytes, path, title, tr("Last commit"),
                                    tr("Working copy"), true);
        };
        if (noNew)
            show(QByteArray());
        else
            e->fileAt(QString(), path, [show](const QByteArray &b, const QString &) { show(b); });
    };
    if (noOld)
        withOld(QByteArray());
    else
        e->fileAt(QStringLiteral("HEAD"), path,
                  [withOld](const QByteArray &b, const QString &) { withOld(b); });
}

void GitToolWidget::showBytesDiff(const QByteArray &oldBytes, const QByteArray &newBytes,
                                  const QString &path, const QString &title,
                                  const QString &leftLabel, const QString &rightLabel,
                                  bool gitContext) {
    if (GitOfficeDiff::isOfficePath(path) || looksBinary(oldBytes) || looksBinary(newBytes)) {
        showOfficeDiff(oldBytes, newBytes, path, title);
        return;
    }
    // As the editor and Compare read files: a BOM picks UTF-8/16/32, else
    // UTF-8, else the system code page; line ends shown as \n.
    // The tab's title for MCP, in English as every wire title is.
    const QString name = QFileInfo(path).fileName();
    const QString wire = gitContext ? QStringLiteral("%1: your changes").arg(name)
                                    : QStringLiteral("%1 in %2").arg(name, rightLabel);
    emit textDiffRequested(title, NpText::decodeTextFile(oldBytes), leftLabel,
                           NpText::decodeTextFile(newBytes), rightLabel,
                           gitContext && m_engine ? m_engine->root() : QString(),
                           gitContext ? path : QString(), wire);
}

void GitToolWidget::showDiffPage(const QString &title, const QString &html) {
    if (m_stack->currentIndex() != PageDiff)
        m_pageBeforeDiff = m_stack->currentIndex();
    m_diffTitle->setText(title);
    m_diffView->setHtml(html);
    m_stack->setCurrentIndex(PageDiff);
}

QString GitToolWidget::diffPageHtml() const {
    return m_diffView->toHtml();
}

void GitToolWidget::showOfficeDiff(const QByteArray &oldBytes, const QByteArray &newBytes,
                                   const QString &path, const QString &title) {
    const GitUiPalette p = gitUiPalette();
    const qint64 oldSize = oldBytes.isEmpty() ? -1 : oldBytes.size();
    const qint64 newSize = newBytes.isEmpty() ? -1 : newBytes.size();
    const QString summary =
        QStringLiteral("<p style='color:%1;'>%2</p>")
            .arg(p.muted, GitOfficeDiff::binarySummary(oldSize, newSize).toHtmlEscaped());
    if (!GitOfficeDiff::isOfficePath(path)) {
        showDiffPage(title, summary);
        emit officeDiffShown();
        return;
    }
    showDiffPage(title, QStringLiteral("<p style='color:%1;'>%2</p>")
                            .arg(p.muted, tr("Comparing...").toHtmlEscaped()));
    const int gen = ++m_officeGen;
    GitOfficeDiff::Colors c;
    c.text = p.text;
    c.muted = p.muted;
    c.border = p.border;
    c.card = p.card;
    c.head = p.head;
    c.addBg = p.addBg;
    c.addFg = p.addFg;
    c.delBg = p.delBg;
    c.delFg = p.delFg;
    c.modBg = p.modBg;
    c.modFg = p.modFg;
    // Parsing and the HTML both run on the worker; only setHtml (whose cost
    // GitOfficeDiff caps) is left for the GUI thread.
    auto *watcher = new QFutureWatcher<QString>(this);
    QPointer<GitToolWidget> self(this);
    connect(watcher, &QFutureWatcher<QString>::finished, this, [self, watcher, gen, title]() {
        watcher->deleteLater();
        if (!self || gen != self->m_officeGen)
            return;
        self->showDiffPage(title, watcher->result());
        emit self->officeDiffShown();
    });
    watcher->setFuture(QtConcurrent::run([oldBytes, newBytes, c, summary]() {
        const QJsonObject r = RustCore::officeDiff(oldBytes, newBytes);
        const QString html = GitOfficeDiff::toHtml(r, c);
        if (!html.isEmpty())
            return html;
        return QStringLiteral("<p>%1</p>%2")
            .arg(GitOfficeDiff::errorMessage(r).toHtmlEscaped(), summary);
    }));
}

// ── Running actions ────────────────────────────────────────────────────

void GitToolWidget::run(const Action &action, std::function<void(const GitOutcome &)> after,
                        const QString &confirmTitle, const QString &confirmOk) {
    QPointer<GitToolWidget> self(this);
    auto finish = [self, after](const GitOutcome &o) {
        if (!self)
            return;
        self->handleOutcome(o);
        if (after)
            after(o);
        // Remotes, identity and stashes are not refs: read everything again.
        self->refreshStatus();
        self->refreshRefs();
        emit self->actionCompleted(o);
    };
    auto handle = std::make_shared<std::function<void(const GitOutcome &, bool)>>();
    std::weak_ptr<std::function<void(const GitOutcome &, bool)>> weak = handle;
    *handle = [self, action, finish, confirmTitle, confirmOk, weak](const GitOutcome &o,
                                                                     bool mayTrust) {
        if (!self)
            return;
        // A server this computer hasn't met: ask once, then run it again.
        if (mayTrust) {
            auto again = weak.lock();
            if (again && self->offerHostTrust(
                             o, self->urlOfOutcome(o), self.data(),
                             [action, again]() {
                                 action(false, [again](const GitOutcome &o2) { (*again)(o2, false); });
                             },
                             [finish, o]() { finish(o); }))
                return;
        }
        if (o.errorKind != QLatin1String(GitErrorKind::NeedsConfirm)) {
            finish(o);
            return;
        }
        self->confirm(confirmTitle.isEmpty() ? tr("Are you sure?") : confirmTitle, o.message,
                      confirmOk.isEmpty() ? tr("Go ahead") : confirmOk, true,
                      [self, action, finish, o](bool ok) {
                          if (!self)
                              return;
                          if (ok)
                              action(true, finish);
                          else
                              finish(o);
                      });
    };
    action(false, [handle](const GitOutcome &o) { (*handle)(o, true); });
}

QString GitToolWidget::urlOfOutcome(const GitOutcome &o) const {
    auto urlOf = [this](const QString &name) {
        for (const GitRemoteInfo &r : m_remotes)
            if (r.name == name)
                return r.pushUrl.isEmpty() ? r.fetchUrl : r.pushUrl;
        return QString();
    };
    for (const GitCommandRecord &c : o.entry.commands)
        for (const QString &a : c.args) {
            if (GitSsh::sshTarget(a, nullptr, nullptr))
                return a;
            const QString u = urlOf(a);
            if (!u.isEmpty())
                return u;
        }
    return urlOf(currentRemote());
}

bool GitToolWidget::offerHostTrust(const GitOutcome &o, const QString &url, QWidget *over,
                                   std::function<void()> retry, std::function<void()> giveUp) {
    if (o.ok || o.data.value(QStringLiteral("host_key")).toString() != QLatin1String("unknown"))
        return false;
    if (!GitSsh::sshTarget(url, nullptr, nullptr))
        return false;
    QPointer<GitToolWidget> self(this);
    QPointer<QWidget> parent(over ? over : this);
    setBusyUi(true, tr("Reading the server's key..."));
    GitSsh::scanHost(url, this, [self, parent, retry, giveUp](const GitSsh::HostScan &scan) {
        if (!self)
            return;
        self->setBusyUi(false, QString());
        auto answer = [self, scan, retry, giveUp](bool yes) {
            if (!self)
                return;
            QString why;
            if (yes && GitSsh::trustHost(scan, &why)) {
                retry();
                return;
            }
            if (yes && !why.isEmpty())
                self->setMessage(why, QStringLiteral("error"));
            giveUp();
        };
        if (self->m_trustHook) {
            self->m_trustHook(scan, answer);
            return;
        }
        auto *dlg = new GitTrustHostDialog(parent ? parent.data() : self.data(), scan);
        connect(dlg, &QDialog::finished, self.data(),
                [answer](int result) { answer(result == QDialog::Accepted); });
        dlg->open();
    });
    return true;
}

void GitToolWidget::handleOutcome(const GitOutcome &o) {
    if (o.ok) {
        QString text = o.entry.explanation.isEmpty() ? o.message : o.entry.explanation;
        if (text.isEmpty())
            text = o.entry.title.isEmpty() ? tr("Done.") : tr("%1: done.").arg(o.entry.title);
        setMessage(text, QStringLiteral("ok"));
        if (o.entry.canUndo() && !o.entryId.isEmpty()) {
            m_msgUndoId = o.entryId;
            m_msgUndo->show();
        }
        return;
    }
    if (o.errorKind == QLatin1String(GitErrorKind::NeedsConfirm))
        return;
    QString text = o.message.isEmpty() ? tr("That didn't work.") : o.message;
    if (o.errorKind == QLatin1String(GitErrorKind::NeedsSignIn))
        text += QStringLiteral(" ") + tr("Use Add remote > Test connection to check the address "
                                         "and sign-in.");
    setMessage(text, o.errorKind == QLatin1String(GitErrorKind::Conflict) ? QStringLiteral("warn")
                                                                          : QStringLiteral("error"));
}

void GitToolWidget::confirm(const QString &title, const QString &text, const QString &ok,
                            bool dangerous, std::function<void(bool)> done) {
    if (m_confirm) {
        m_confirm(title, text, ok, dangerous, std::move(done));
        return;
    }
    auto *dlg = new GitConfirmDialog(this, title, text, ok, dangerous);
    connect(dlg, &QDialog::finished, this,
            [done](int result) { done(result == QDialog::Accepted); });
    dlg->open();
}

void GitToolWidget::openUrl(const QUrl &url) {
    if (!url.isValid())
        return;
    if (m_openUrl)
        m_openUrl(url);
    else
        QDesktopServices::openUrl(url);
}

void GitToolWidget::setMessage(const QString &text, const QString &kind) {
    m_lastMessage = text;
    const GitUiPalette p = gitUiPalette();
    const QString color = kind == QLatin1String("error")
                              ? p.error
                              : (kind == QLatin1String("warn") ? p.warning
                                                               : (kind == QLatin1String("ok")
                                                                      ? p.success
                                                                      : p.text));
    m_msgLabel->setStyleSheet(QStringLiteral("color: %1;").arg(color));
    m_msgLabel->setText(text);
    m_msgLabel->setProperty("kind", kind);
    m_msgBar->setVisible(!text.isEmpty());
    m_msgUndo->hide(); // handleOutcome shows it for an action that can be undone
    m_msgUndoId.clear();
}

void GitToolWidget::setBusyUi(bool busy, const QString &title) {
    m_busy = busy;
    if (busy) {
        m_busyLabel->setText(title + QStringLiteral("..."));
        m_busyProgress->setRange(0, 0);
    }
    m_busyBar->setVisible(busy);
    for (QPushButton *b : {m_fetchBtn, m_pullBtn, m_pushBtn, m_cloneBtn})
        if (b)
            b->setEnabled(!busy && (m_engine || b == m_cloneBtn));
    if (!busy && m_engine)
        updateHeader();
}

// ── Header actions ─────────────────────────────────────────────────────

QString GitToolWidget::currentRemote() const {
    for (const GitBranchInfo &b : m_branches)
        if (b.isHead && !b.upstream.isEmpty())
            return b.upstream.section(QLatin1Char('/'), 0, 0);
    for (const GitRemoteInfo &r : m_remotes)
        if (r.name == QLatin1String("origin"))
            return r.name;
    return m_remotes.isEmpty() ? QString() : m_remotes.first().name;
}

void GitToolWidget::fetch() {
    QPointer<GitEngine> e = m_engine;
    if (e)
        run([e](bool, GitEngine::Done d) { e->fetchAll(GitSource::Button, d); });
}

void GitToolWidget::pull() {
    QPointer<GitEngine> e = m_engine;
    if (e)
        run([e](bool, GitEngine::Done d) { e->pull(QString(), QString(), GitSource::Button, d); });
}

void GitToolWidget::push() {
    QPointer<GitEngine> e = m_engine;
    if (!e) {
        setMessage(tr("Turn on versions for this folder first."), QStringLiteral("warn"));
        return;
    }
    if (m_remotes.isEmpty()) {
        setMessage(tr("Connect a server first: Add remote, then Push."), QStringLiteral("warn"));
        showConnectDialog();
        return;
    }
    const bool publish = m_status.upstream.isEmpty();
    const QString remote = publish ? currentRemote() : QString();
    run([e, remote, publish](bool, GitEngine::Done d) {
        if (e)
            e->push(remote, QString(), publish, GitSource::Button, d);
    });
}

void GitToolWidget::showMergeDialog() {
    if (!m_engine)
        return;
    QStringList names;
    for (const GitBranchInfo &b : m_branches)
        if (!b.isHead && !b.name.endsWith(QLatin1String("/HEAD")))
            names << b.name;
    if (names.isEmpty()) {
        setMessage(tr("There is no other branch to merge yet."), QStringLiteral("warn"));
        return;
    }
    auto *dlg = new GitMergeDialog(this, m_status.branch, names);
    connect(dlg, &GitMergeDialog::mergeRequested, this, &GitToolWidget::mergeBranch);
    // The preview: the chosen branch's commits that yours doesn't have.
    QPointer<GitMergeDialog> dp(dlg);
    QPointer<GitEngine> e = m_engine;
    auto preview = [dp, e](const QString &branch) {
        if (!e || !dp)
            return;
        GitLogQuery q;
        q.allRefs = false;
        q.ref = QStringLiteral("HEAD..") + branch; // branch names can't hold ".."
        q.limit = 8;
        e->log(q, [dp, branch](const GitLogPage &page) {
            if (!dp)
                return;
            QStringList subjects;
            for (const GitCommitInfo &c : page.commits)
                subjects << c.subject;
            dp->setPreview(branch, subjects, page.hasMore, page.error);
        });
    };
    connect(dlg, &GitMergeDialog::branchChosen, this, preview);
    if (QListWidgetItem *it = dlg->list()->currentItem())
        preview(it->text());
    dlg->open();
}

void GitToolWidget::mergeBranch(const QString &ref) {
    QPointer<GitEngine> e = m_engine;
    if (e)
        run([e, ref](bool, GitEngine::Done d) { e->merge(ref, false, GitSource::Button, d); });
}

void GitToolWidget::createBranch(const QString &nameIn) {
    const QString name = nameIn.trimmed();
    QPointer<GitEngine> e = m_engine;
    if (!e || name.isEmpty())
        return;
    run([e, name](bool, GitEngine::Done d) {
        if (e)
            e->createBranch(name, QString(), true, GitSource::Button, d);
    },
        [this, name](const GitOutcome &o) {
            if (o.ok && m_newBranch->text().trimmed() == name)
                m_newBranch->clear();
        });
}

void GitToolWidget::showConnectDialog(const QString &url) {
    if (!m_engine) {
        setMessage(tr("Turn on versions for this folder first."), QStringLiteral("warn"));
        return;
    }
    QString name = QStringLiteral("origin");
    for (const GitRemoteInfo &r : m_remotes)
        if (r.name == name)
            name = QStringLiteral("upstream");
    auto *dlg = new GitConnectDialog(this, GitConnectDialog::Remote, name, url, QString());
    QPointer<GitEngine> e = m_engine;
    QPointer<GitConnectDialog> dp(dlg);
    connect(dlg, &GitConnectDialog::openUrlRequested, this, &GitToolWidget::openUrl);
    connect(dlg, &GitConnectDialog::keyGenRequested, this, &GitToolWidget::keyGenRequested);
    connect(dlg, &GitConnectDialog::cancelRequested, this, [e]() {
        if (e)
            e->cancelRunning();
    });
    // The repository's own key, preselected: Connect keeps it unless changed.
    auto keyBefore = std::make_shared<QString>();
    if (e)
        e->sshKey([dp, keyBefore](const QString &key, const QString &) {
            *keyBefore = key;
            if (dp && !key.isEmpty())
                dp->setSshKey(key);
        });
    connect(dlg, &GitConnectDialog::testRequested, this, [this, e, dp](const QString &u) {
        if (!e || !dp)
            return;
        dp->setBusy(true, tr("Checking %1...").arg(u));
        const bool https = dp->isHttps();
        GitHttpAuth auth = https ? dp->httpAuth() : GitHttpAuth();
        e->testRemote(u, [this, dp, https, u](const GitOutcome &o) {
            if (!dp)
                return;
            dp->setBusy(false);
            if (offerHostTrust(o, u, dp.data(), [dp, u]() {
                    if (dp)
                        emit dp->testRequested(u);
                }, [dp, o]() {
                    if (dp)
                        dp->showResult(o.message, QStringLiteral("error"));
                }))
                return;
            QString text = o.message;
            if (o.ok && text.isEmpty())
                text = tr("Connected. The repository is there and you can read it.");
            else if (o.errorKind == QLatin1String(GitErrorKind::NeedsSignIn) && https)
                text = tr("The server wants you to sign in. Paste an access token above and "
                          "try again, or switch to SSH and add your public key.");
            else if (o.errorKind == QLatin1String(GitErrorKind::NotFound))
                text = tr("Nothing found at that address. Check it, and that the repository "
                          "exists and you have access.");
            else if (o.errorKind == QLatin1String(GitErrorKind::Network))
                text = tr("Couldn't reach the server. Check your internet connection and the "
                          "address.");
            dp->showResult(text, o.ok ? QStringLiteral("ok") : QStringLiteral("error"));
        }, https ? QString() : dp->sshKey(), false, auth);
        auth.secret.fill('\0');
    });
    connect(dlg, &GitConnectDialog::submitted, this, [this, e, dp, keyBefore]() {
        if (!e || !dp)
            return;
        const QString name = dp->remoteName(), u = dp->effectiveUrl();
        const bool https = dp->isHttps();
        const bool remember = dp->rememberMe();
        GitHttpAuth auth = https ? dp->httpAuth() : GitHttpAuth();
        const bool newKey = !https && dp->sshKey() != *keyBefore;
        const QString key = dp->sshKey();
        dp->setBusy(true, tr("Adding %1...").arg(name));
        run([e, name, u](bool, GitEngine::Done d) {
            if (e)
                e->remoteAdd(name, u, GitSource::Button, d);
        },
            [this, e, dp, u, https, remember, auth, newKey, key](const GitOutcome &o) mutable {
                if (!dp) {
                    auth.secret.fill('\0');
                    return;
                }
                dp->setBusy(false);
                if (!o.ok) {
                    auth.secret.fill('\0');
                    dp->showResult(o.message, QStringLiteral("error"));
                    return;
                }
                if (https && !auth.secret.isEmpty()) {
                    const QString usr = auth.user.isEmpty()
                                            ? GitHost::defaultTokenUser(GitHost::detect(u))
                                            : auth.user;
                    GitAskpass::rememberHttp(u, usr, auth.secret);
                    if (remember && e) {
                        const QByteArray sec = auth.secret;
                        run([e, u, usr, sec](bool, GitEngine::Done d) {
                            if (e)
                                e->saveHttpCredential(u, usr, sec, GitSource::Button, d);
                        });
                    }
                } else if (remember && e) {
                    run([e](bool, GitEngine::Done d) {
                        if (e)
                            e->setupCredentialHelper(GitSource::Button, d);
                    });
                }
                auth.secret.fill('\0');
                if (newKey && e)
                    run([e, key](bool, GitEngine::Done d) {
                        if (e)
                            e->setSshKey(key, GitSource::Button, d);
                    });
                dp->accept();
            });
        auth.secret.fill('\0');
    });
    dlg->open();
}

void GitToolWidget::showCloneDialog() {
    const QString parentDir = m_engine ? QFileInfo(m_engine->root()).path()
                                       : (m_dir.isEmpty() ? QDir::homePath() : m_dir);
    auto *dlg = new GitConnectDialog(this, GitConnectDialog::Clone, QString(), QString(), parentDir);
    QPointer<GitConnectDialog> dp(dlg);
    QPointer<GitToolWidget> self(this);
    connect(dlg, &GitConnectDialog::openUrlRequested, this, &GitToolWidget::openUrl);
    connect(dlg, &GitConnectDialog::keyGenRequested, this, &GitToolWidget::keyGenRequested);
    auto helper = [self](const QString &dir) -> GitEngine * {
        if (!self)
            return nullptr;
        if (self->m_helperEngine)
            delete self->m_helperEngine.data();
        self->m_helperEngine = new GitEngine(dir, self.data());
        connect(self->m_helperEngine.data(), &GitEngine::progress, self.data(), [self](const QString &t, int pct) {
            if (!self)
                return;
            for (auto *d : self->findChildren<GitConnectDialog *>())
                d->setProgress(t, pct);
        });
        return self->m_helperEngine;
    };
    connect(dlg, &GitConnectDialog::cancelRequested, this, [self]() {
        if (self && self->m_helperEngine)
            self->m_helperEngine->cancelRunning();
    });
    connect(dlg, &GitConnectDialog::testRequested, this, [self, helper, dp, parentDir](const QString &u) {
        GitEngine *e = helper(parentDir);
        if (!e || !dp)
            return;
        dp->setBusy(true, tr("Checking %1...").arg(u));
        const bool https = dp->isHttps();
        GitHttpAuth auth = https ? dp->httpAuth() : GitHttpAuth();
        e->testRemote(u, [self, dp, u](const GitOutcome &o) {
            if (!dp)
                return;
            dp->setBusy(false);
            if (self && self->offerHostTrust(o, u, dp.data(), [dp, u]() {
                    if (dp)
                        emit dp->testRequested(u);
                }, [dp, o]() {
                    if (dp)
                        dp->showResult(o.message, QStringLiteral("error"));
                }))
                return;
            dp->showResult(o.ok ? tr("Connected. The repository is there and you can read it.")
                                : o.message,
                           o.ok ? QStringLiteral("ok") : QStringLiteral("error"));
        }, https ? QString() : dp->sshKey(), true, auth);
        auth.secret.fill('\0');
    });
    connect(dlg, &GitConnectDialog::submitted, this, [self, helper, dp]() {
        if (!dp || !self)
            return;
        const QString target = dp->cloneTarget();
        if (target.isEmpty() || QFileInfo::exists(target)) {
            dp->showResult(tr("Choose a folder that doesn't exist yet; the copy goes there."),
                           QStringLiteral("error"));
            return;
        }
        GitEngine *e = helper(QFileInfo(target).path());
        if (!e)
            return;
        dp->setBusy(true, tr("Cloning..."));
        self->setBusyUi(true, tr("Clone"));
        const bool https = dp->isHttps();
        const QString key = https ? QString() : dp->sshKey();
        GitHttpAuth auth = https ? dp->httpAuth() : GitHttpAuth();
        e->clone(dp->effectiveUrl(), target, GitSource::Button, [self, dp, target](const GitOutcome &o) {
            if (!self)
                return;
            self->setBusyUi(false, QString());
            if (dp)
                dp->setBusy(false);
            if (!o.ok) {
                const QString u = dp ? dp->effectiveUrl() : QString();
                if (dp && self->offerHostTrust(o, u, dp.data(), [dp]() {
                        if (dp)
                            emit dp->submitted();
                    }, [self, dp, o]() {
                        if (dp)
                            dp->showResult(o.message, QStringLiteral("error"));
                        if (self)
                            self->handleOutcome(o);
                    }))
                    return;
                if (dp)
                    dp->showResult(o.message, QStringLiteral("error"));
                self->handleOutcome(o);
                return;
            }
            if (dp)
                dp->accept();
            self->handleOutcome(o);
            self->openFolder(target);
            emit self->actionCompleted(o);
        }, key, auth);
        auth.secret.fill('\0');
    });
    dlg->open();
}

void GitToolWidget::turnOnVersions() {
    if (m_dir.isEmpty() || m_engine)
        return;
    if (m_helperEngine)
        delete m_helperEngine.data();
    m_helperEngine = new GitEngine(m_dir, this);
    QPointer<GitToolWidget> self(this);
    const QString dir = m_dir;
    setBusyUi(true, tr("Turning on versions"));
    m_helperEngine->init(dir, GitSource::Button, [self, dir](const GitOutcome &o) {
        if (!self)
            return;
        self->setBusyUi(false, QString());
        self->handleOutcome(o);
        if (o.ok) {
            self->setMode(Simple);
            self->openFolder(dir);
        }
        emit self->actionCompleted(o);
    });
}

// ── Working changes / Simple mode ──────────────────────────────────────

void GitToolWidget::commitNow(bool andPush) {
    QPointer<GitEngine> e = m_engine;
    if (!e || m_saving) // a double-click commits once
        return;
    const QString msg = m_commitMsg->toPlainText().trimmed();
    if (msg.isEmpty()) {
        setMessage(tr("Write a short message saying what you changed."), QStringLiteral("warn"));
        m_commitMsg->setFocus();
        return;
    }
    bool anyStaged = false;
    for (const GitStatusEntry &s : m_status.entries)
        anyStaged = anyStaged || s.staged();
    setSaving(true);
    QPointer<GitToolWidget> self(this);
    run([e, msg, anyStaged](bool, GitEngine::Done d) {
        if (!e)
            return;
        if (anyStaged) {
            e->commit(msg, false, GitSource::Button, d);
            return;
        }
        e->stageAll(GitSource::Button, [e, msg, d](const GitOutcome &o) {
            if (!o.ok || !e) {
                d(o);
                return;
            }
            e->commit(msg, false, GitSource::Button, d);
        });
    },
        [self, andPush, msg](const GitOutcome &o) {
            if (!self)
                return;
            self->setSaving(false);
            if (!o.ok)
                return;
            // Keep a next message typed while the commit ran.
            if (self->m_commitMsg->toPlainText().trimmed() == msg)
                self->m_commitMsg->clear();
            // History shows what was just saved.
            self->selectCommitWhenLoaded(o.data.value(QStringLiteral("oid")).toString());
            if (andPush)
                self->push();
        });
}

void GitToolWidget::saveVersion() {
    QPointer<GitEngine> e = m_engine;
    // Enter in the note goes here too: not while saving, nor with nothing to save.
    if (!e || m_saving || !m_saveVersionBtn->isEnabled())
        return;
    const QString typed = m_versionNote->text().trimmed();
    QString note = typed;
    if (note.isEmpty())
        note = tr("Version of %1").arg(QLocale().toString(QDateTime::currentDateTime(),
                                                          QLocale::ShortFormat));
    setSaving(true);
    QPointer<GitToolWidget> self(this);
    run([e, note](bool, GitEngine::Done d) {
        if (!e)
            return;
        e->stageAll(GitSource::Button, [e, note, d](const GitOutcome &o) {
            if (!o.ok || !e) {
                d(o);
                return;
            }
            e->commit(note, false, GitSource::Button, d);
        });
    },
        [self, typed](const GitOutcome &o) {
            if (!self)
                return;
            self->setSaving(false);
            if (o.ok && self->m_versionNote->text().trimmed() == typed)
                self->m_versionNote->clear();
        });
}

void GitToolWidget::setSaving(bool on) {
    m_saving = on;
    if (on) {
        for (QPushButton *b : {m_commitBtn, m_commitPushBtn, m_saveVersionBtn})
            b->setEnabled(false);
    }
    // Off: the refresh after the action sets them from the new status.
}

void GitToolWidget::restoreVersionAt(const QString &oid) {
    QPointer<GitEngine> e = m_engine;
    if (!e || oid.isEmpty())
        return;
    QString when;
    const int row = m_timelineModel->rowOf(oid);
    if (row >= 0)
        when = QLocale().toString(m_timelineModel->commitAt(row).authorTime.toLocalTime(),
                                  QLocale::ShortFormat);
    confirm(tr("Restore this version"),
            tr("Bring every file back to the version from %1? Your current files are saved as "
               "a version first, so you can come back to them.")
                .arg(when.isEmpty() ? shortOid(oid) : when),
            tr("Restore"), false, [this, e, oid](bool ok) {
                if (ok && e)
                    run([e, oid](bool, GitEngine::Done d) {
                        if (e)
                            e->restoreVersion(oid, QString(), GitSource::Button, d);
                    });
            });
}

// ── History rewrite ────────────────────────────────────────────────────

QStringList GitToolWidget::selectedOids() const {
    QStringList out;
    if (!m_history->selectionModel())
        return out;
    for (const QModelIndex &i : m_history->selectionModel()->selectedRows(GitHistoryModel::ColSubject))
        out << i.data(GitHistoryModel::OidRole).toString();
    return out;
}

QVector<GitCommitInfo> GitToolWidget::rewriteRange(QString *error) const {
    QVector<GitCommitInfo> out;
    QStringList sel = selectedOids();
    if (sel.isEmpty() && m_history->currentIndex().isValid())
        sel << m_history->currentIndex().data(GitHistoryModel::OidRole).toString();
    if (sel.isEmpty()) {
        *error = tr("Select one or more commits in History first.");
        return out;
    }
    if (m_status.detached || m_status.branch.isEmpty()) {
        *error = tr("Switch to a branch first; history is rewritten on a branch.");
        return out;
    }
    QSet<QString> want(sel.begin(), sel.end());
    // Walk from HEAD along first parents until every selected commit is seen.
    QString oid = m_status.headOid;
    QString merge;
    while (!want.isEmpty()) {
        const int row = m_historyModel->rowOf(oid);
        if (oid.isEmpty() || row < 0) {
            *error = tr("Only commits of the current branch, counted from the newest, can be "
                        "rewritten. Pick commits on %1.")
                         .arg(m_status.branch);
            return {};
        }
        const GitCommitInfo &c = m_historyModel->commitAt(row);
        if (c.parents.size() > 1 && merge.isEmpty())
            merge = c.oid;
        out.append(c);
        want.remove(c.oid);
        oid = c.parents.value(0);
    }
    if (!merge.isEmpty()) {
        *error = tr("The range includes a merge commit (%1); merges can't be rewritten here.")
                     .arg(shortOid(merge));
        return {};
    }
    return out;
}

void GitToolWidget::openRewrite(int presetOp) {
    QPointer<GitEngine> e = m_engine;
    if (!e)
        return;
    QString err;
    const QVector<GitCommitInfo> range = rewriteRange(&err);
    if (range.isEmpty()) {
        setMessage(err, QStringLiteral("warn"));
        return;
    }
    const QStringList sel = selectedOids();
    QHash<QString, GitRewriteStep::Op> preset;
    if (presetOp == GitRewriteStep::Squash) {
        // Every selected commit but the oldest joins the one below it.
        QString oldest;
        for (const GitCommitInfo &c : range)
            if (sel.contains(c.oid))
                oldest = c.oid;
        for (const QString &o : sel)
            if (o != oldest)
                preset.insert(o, GitRewriteStep::Squash);
    } else if (presetOp != GitRewriteStep::Pick) {
        for (const QString &o : sel)
            preset.insert(o, GitRewriteStep::Op(presetOp));
    }
    auto *dlg = new GitRewriteDialog(this, range, QHash<QString, GitRewriteStep::Op>());
    // Through setOp, so squash messages are filled in as a user would get them.
    for (int i = range.size() - 1; i >= 0; --i)
        if (preset.contains(range[i].oid))
            dlg->setOp(i, preset.value(range[i].oid));
    QPointer<GitRewriteDialog> dp(dlg);
    QPointer<GitToolWidget> self(this);
    connect(dlg, &GitRewriteDialog::rewriteRequested, this,
            [self, e, dp](const QVector<GitRewriteStep> &steps, bool allowPushed) {
                if (!self || !e || !dp)
                    return;
                dp->setBusy(true);
                e->rewrite(steps, allowPushed, GitSource::Button, [self, dp](const GitOutcome &o) {
                    if (!self)
                        return;
                    if (o.errorKind == QLatin1String(GitErrorKind::NeedsConfirm)) {
                        if (dp)
                            dp->showPushedWarning(o.message);
                        emit self->actionCompleted(o);
                        return;
                    }
                    if (dp) {
                        dp->setBusy(false);
                        if (o.ok || !o.entry.leftState.isEmpty())
                            dp->accept();
                        else
                            dp->showError(o.message);
                    }
                    self->handleOutcome(o);
                    self->refreshStatus();
                    emit self->actionCompleted(o);
                });
            });
    connect(dlg, &GitRewriteDialog::revertRequested, this, [self, e, dp](const QStringList &oids) {
        if (!self || !e)
            return;
        if (dp)
            dp->accept();
        // One revert at a time, newest first.
        auto next = std::make_shared<std::function<void(int)>>();
        *next = [self, e, oids, next](int i) {
            if (!self || !e || i >= oids.size())
                return;
            self->run([e, oid = oids.at(i)](bool, GitEngine::Done d) {
                if (e)
                    e->revert(oid, GitSource::Button, d);
            },
                      [next, i](const GitOutcome &o) {
                          if (o.ok)
                              (*next)(i + 1);
                      });
        };
        (*next)(0);
    });
    dlg->open();
}

// ── Activity log and Undo ──────────────────────────────────────────────

void GitToolWidget::reloadActivity() {
    if (!m_engine)
        return;
    // Keep what the user opened, picked and scrolled to: the log refills on
    // every action, the terminal's and an agent's included.
    struct Spot {
        QString id;
        int child = -1;
    };
    auto spotOf = [](QTreeWidgetItem *it) {
        Spot s;
        if (!it)
            return s;
        if (QTreeWidgetItem *up = it->parent()) {
            s.child = up->indexOfChild(it);
            it = up;
        }
        s.id = it->data(0, RoleEntryId).toString();
        return s;
    };
    const Spot keepSpot = spotOf(m_activity->currentItem());
    const bool atTop = m_activity->verticalScrollBar()->value() == 0;
    const Spot topSpot = atTop ? Spot() : spotOf(m_activity->itemAt(QPoint(1, 1)));
    QSet<QString> opened;
    for (int i = 0; i < m_activity->topLevelItemCount(); ++i)
        if (m_activity->topLevelItem(i)->isExpanded())
            opened.insert(m_activity->topLevelItem(i)->data(0, RoleEntryId).toString());
    const QString keepId = keepSpot.id;
    const GitUiPalette p = gitUiPalette();
    m_activity->clear();
    const QVector<GitActivityEntry> &entries = m_engine->activity().entries();
    const int first = qMax(0, entries.size() - 300);
    QTreeWidgetItem *keep = nullptr;
    for (int i = entries.size() - 1; i >= first; --i) {
        const GitActivityEntry &e = entries.at(i);
        const QString result = e.ok ? tr("done")
                                    : (e.leftState.isEmpty() ? tr("failed") : tr("paused"));
        QString undo;
        if (e.undone)
            undo = tr("undone");
        else if (e.canUndo())
            undo = tr("Undo");
        else
            undo = QStringLiteral("\u2013");
        auto *it = new QTreeWidgetItem(
            m_activity, {QLocale().toString(e.time.toLocalTime().time(), QLocale::ShortFormat),
                         e.title, sourceName(e.source), result, undo});
        it->setData(0, RoleEntryId, e.id);
        it->setToolTip(0, QLocale().toString(e.time.toLocalTime(), QLocale::LongFormat));
        it->setToolTip(1, e.explanation.isEmpty() ? e.title : e.explanation);
        it->setForeground(3, QColor(e.ok ? p.success : (e.leftState.isEmpty() ? p.error
                                                                               : p.warning)));
        if (!e.ok)
            it->setToolTip(3, e.error);
        if (e.canUndo()) {
            it->setForeground(4, QColor(p.primaryText));
            QFont f = it->font(4);
            f.setUnderline(true);
            it->setFont(4, f);
            it->setToolTip(4, m_engine->describeUndo(e.id));
        } else {
            it->setForeground(4, QColor(p.muted));
            it->setToolTip(4, e.undone ? tr("Already undone.")
                                       : (e.undoUnavailable.isEmpty()
                                              ? tr("Nothing to undo.")
                                              : e.undoUnavailable));
        }
        if (e.source == GitSource::Mcp)
            it->setForeground(2, QColor(p.primaryText));
        if (!e.explanation.isEmpty()) {
            auto *ex = new QTreeWidgetItem(it, {QString(), tr("What this did: %1").arg(e.explanation)});
            ex->setForeground(1, QColor(p.muted));
            ex->setToolTip(1, e.explanation);
        }
        for (const GitCommandRecord &c : e.commands) {
            auto *ci = new QTreeWidgetItem(
                it, {QString(), QStringLiteral("$ git ") + c.args.join(QLatin1Char(' ')), QString(),
                     c.exitCode == 0 ? tr("exit 0") : tr("exit %1").arg(c.exitCode)});
            ci->setFont(1, QFontDatabase::systemFont(QFontDatabase::FixedFont));
            ci->setToolTip(1, c.output.left(2000));
        }
        if (e.id == keepId)
            keep = it;
        if (opened.contains(e.id))
            it->setExpanded(true);
    }
    auto itemOf = [this](const Spot &s) -> QTreeWidgetItem * {
        if (s.id.isEmpty())
            return nullptr;
        for (int i = 0; i < m_activity->topLevelItemCount(); ++i) {
            QTreeWidgetItem *it = m_activity->topLevelItem(i);
            if (it->data(0, RoleEntryId).toString() == s.id)
                return s.child >= 0 && s.child < it->childCount() ? it->child(s.child) : it;
        }
        return nullptr;
    };
    if (keep)
        m_activity->setCurrentItem(itemOf(keepSpot));
    if (QTreeWidgetItem *top = itemOf(topSpot))
        m_activity->scrollToItem(top, QAbstractItemView::PositionAtTop);
    else if (atTop)
        m_activity->scrollToTop();
    updateActivityButtons();
}

void GitToolWidget::updateActivityButtons() {
    QTreeWidgetItem *it = m_activity->currentItem();
    QTreeWidgetItem *top = it;
    while (top && top->parent())
        top = top->parent();
    const GitActivityEntry *e =
        top && m_engine ? m_engine->activity().find(top->data(0, RoleEntryId).toString()) : nullptr;
    if (!e) {
        m_undoBtn->setEnabled(false);
        m_undoBtn->setToolTip(tr("Select an action in the list to undo it."));
        m_undoWhy->clear();
        m_activityDetail->clear();
        return;
    }
    m_undoBtn->setEnabled(e->canUndo());
    m_undoBtn->setToolTip(e->canUndo() ? m_engine->describeUndo(e->id)
                                       : (e->undone ? tr("Already undone.")
                                                    : e->undoUnavailable));
    m_undoWhy->setText(e->canUndo() ? QString()
                                    : (e->undone ? tr("Already undone.")
                                                 : (e->undoUnavailable.isEmpty()
                                                        ? tr("Nothing to undo.")
                                                        : e->undoUnavailable)));
    m_undoWhy->setToolTip(m_undoWhy->text());
    // The full report: what it did, every command and its output.
    QString t = QStringLiteral("%1\n%2 \u00B7 %3\n")
                    .arg(e->title, QLocale().toString(e->time.toLocalTime(), QLocale::LongFormat),
                         tr("from the %1").arg(sourceName(e->source)));
    if (!e->explanation.isEmpty())
        t += tr("What this did: %1").arg(e->explanation) + QLatin1Char('\n');
    if (!e->ok && !e->error.isEmpty())
        t += tr("Problem: %1").arg(e->error) + QLatin1Char('\n');
    for (const GitCommandRecord &c : e->commands) {
        t += QStringLiteral("\n$ git %1   [%2, %3 ms]\n")
                 .arg(c.args.join(QLatin1Char(' ')),
                      c.exitCode == 0 ? tr("ok") : tr("exit %1").arg(c.exitCode))
                 .arg(c.ms);
        if (!c.output.trimmed().isEmpty())
            t += c.output.trimmed() + QLatin1Char('\n');
    }
    m_activityDetail->setPlainText(t);
}

void GitToolWidget::onActivityClicked(QTreeWidgetItem *item, int column) {
    if (!item || item->parent() || column != 4)
        return;
    const QString id = item->data(0, RoleEntryId).toString();
    const GitActivityEntry *e = m_engine ? m_engine->activity().find(id) : nullptr;
    if (e && e->canUndo())
        undoEntry(id);
}

void GitToolWidget::undoEntry(const QString &entryId) {
    QPointer<GitEngine> e = m_engine;
    if (!e)
        return;
    const GitActivityEntry *entry = e->activity().find(entryId);
    if (!entry || !entry->canUndo()) {
        setMessage(entry ? (entry->undone ? tr("That action is already undone.")
                                          : entry->undoUnavailable)
                         : tr("That action is no longer in the log."),
                   QStringLiteral("warn"));
        return;
    }
    if (!entry->undoOptions.isEmpty()) {
        auto *dlg = new GitUndoDialog(this, *entry);
        connect(dlg, &GitUndoDialog::undoRequested, this,
                [this, e, entryId](const QString &option, bool confirmIt) {
                    run([e, entryId, option, confirmIt](bool c, GitEngine::Done d) {
                        if (e)
                            e->undo(entryId, option, confirmIt || c, GitSource::Button, d);
                    },
                        {}, tr("Undo"), tr("Undo anyway"));
                });
        dlg->open();
        return;
    }
    // One way to undo: the dialog still says what it puts back and asks
    // for the word, so Undo never runs on a stray click. (With a confirm
    // hook, the hook answers.)
    auto go = [this, e, entryId]() {
        run([e, entryId](bool c, GitEngine::Done d) {
            if (e)
                e->undo(entryId, QString(), c, GitSource::Button, d);
        },
            {}, tr("Undo"), tr("Undo anyway"));
    };
    if (m_confirm) {
        m_confirm(tr("Undo: %1").arg(entry->title),
                  tr("This puts things back as they were before: %1").arg(entry->title),
                  tr("Undo"), false, [go](bool yes) {
                      if (yes)
                          go();
                  });
        return;
    }
    auto *dlg = new GitUndoDialog(this, *entry);
    connect(dlg, &GitUndoDialog::undoRequested, this, [go](const QString &, bool) { go(); });
    dlg->open();
}

// ── Terminal ───────────────────────────────────────────────────────────

void GitToolWidget::onTerminalCommand(const QString &cmd, int exitCode, const QString &output) {
    if (!m_engine) {
        // `git init` / `git clone` typed in a plain folder: look again.
        if (cmd.contains(QLatin1String("git")) && !m_dir.isEmpty())
            openFolder(m_dir);
        return;
    }
    QPointer<GitToolWidget> self(this);
    m_engine->noteExternalCommand(cmd, exitCode, stripAnsi(output), GitSource::Terminal,
                                  [self](const QString &) {
                                      if (self)
                                          self->refreshStatus();
                                  });
}

// ── Context menus ──────────────────────────────────────────────────────

void GitToolWidget::onSidebarClicked(QTreeWidgetItem *item, int) {
    if (!item || !m_engine)
        return;
    const int kind = item->data(0, RoleKind).toInt();
    if (kind == KindSection) {
        item->setExpanded(!item->isExpanded());
        return;
    }
    if (kind != KindBranch)
        return;
    const QString name = item->data(0, RoleName).toString();
    if (name == m_status.branch)
        return;
    QPointer<GitEngine> e = m_engine;
    const bool dirty = !m_status.isClean();
    QPointer<GitToolWidget> self(this);
    run([e, name](bool, GitEngine::Done d) {
        if (e)
            e->checkout(name, false, GitSource::Button, d);
    },
        [self, e, name, dirty](const GitOutcome &o) {
            if (!self || o.ok || !dirty || !e)
                return;
            // Unsaved edits are in the way: offer to switch anyway (kept for Undo).
            self->confirm(tr("Switch to %1").arg(name),
                          tr("%1\n\nSwitch anyway? Notepatra keeps a copy of your edits first, so "
                             "Undo brings them back.")
                              .arg(o.message),
                          tr("Switch anyway"), true, [self, e, name](bool ok) {
                              if (ok && self && e)
                                  self->run([e, name](bool, GitEngine::Done d) {
                                      if (e)
                                          e->checkout(name, true, GitSource::Button, d);
                                  });
                          });
        });
}

void GitToolWidget::onSidebarContextMenu(const QPoint &pos) {
    QTreeWidgetItem *item = m_sidebar->itemAt(pos);
    QPointer<GitEngine> e = m_engine;
    if (!item || !e)
        return;
    const int kind = item->data(0, RoleKind).toInt();
    const QString name = item->data(0, RoleName).toString();
    QMenu menu(this);
    const QString cur = m_status.branch;
    if (kind == KindBranch) {
        GitBranchInfo info;
        for (const GitBranchInfo &b : m_branches)
            if (!b.isRemote && b.name == name)
                info = b;
        if (name != cur)
            menu.addAction(tr("Check out"), this, [this, item]() { onSidebarClicked(item, 0); });
        if (info.upstream.isEmpty() && !m_remotes.isEmpty())
            menu.addAction(tr("Publish to %1").arg(currentRemote()), this, [this, e, name]() {
                const QString remote = currentRemote();
                run([e, remote, name](bool, GitEngine::Done d) {
                    if (e)
                        e->push(remote, name, true, GitSource::Button, d);
                });
            });
        if (name != cur && !cur.isEmpty())
            menu.addAction(tr("Merge into %1").arg(cur), this, [this, name]() { mergeBranch(name); });
        menu.addSeparator();
        menu.addAction(tr("Rename..."), this, [this, e, name]() {
            auto *dlg = new GitTextDialog(this, tr("Rename branch"), tr("New name for %1:").arg(name),
                                          name);
            connect(dlg, &QDialog::accepted, this, [this, e, name, dlg]() {
                const QString to = dlg->value();
                run([e, name, to](bool, GitEngine::Done d) {
                    if (e)
                        e->renameBranch(name, to, GitSource::Button, d);
                });
            });
            dlg->open();
        });
        QAction *del = menu.addAction(tr("Delete..."), this, [this, e, name]() {
            confirm(tr("Delete branch"),
                    tr("Delete the branch %1 on this computer? Undo brings it back.").arg(name),
                    tr("Delete"), true, [this, e, name](bool ok) {
                        if (ok)
                            run([e, name](bool force, GitEngine::Done d) {
                                if (e)
                                    e->deleteBranch(name, force, GitSource::Button, d);
                            },
                                {}, tr("Delete branch"), tr("Delete anyway"));
                    });
        });
        del->setEnabled(name != cur);
    } else if (kind == KindRemote || kind == KindRemoteUrl) {
        GitRemoteInfo info;
        for (const GitRemoteInfo &r : m_remotes)
            if (r.name == name)
                info = r;
        if (!cur.isEmpty())
            menu.addAction(tr("Push %1 here").arg(cur), this, [this, e, name, cur]() {
                const bool setUp = m_status.upstream.isEmpty();
                run([e, name, cur, setUp](bool, GitEngine::Done d) {
                    if (e)
                        e->push(name, cur, setUp, GitSource::Button, d);
                });
            });
        menu.addAction(tr("Fetch"), this, &GitToolWidget::fetch);
        menu.addAction(tr("Copy address"), this,
                       [info]() { QApplication::clipboard()->setText(info.fetchUrl); });
        const GitHost::Info hi = GitHost::detect(info.fetchUrl);
        if (hi.protocol == GitHost::Protocol::Https || hi.protocol == GitHost::Protocol::Ssh) {
            const QString web = GitHost::toHttps(info.fetchUrl);
            if (web.startsWith(QLatin1String("https://")))
                menu.addAction(tr("Open on %1").arg(GitHost::kindName(hi.kind)), this,
                               [this, web]() {
                                   QString u = web;
                                   if (u.endsWith(QLatin1String(".git")))
                                       u.chop(4);
                                   openUrl(QUrl(u));
                               });
        }
        if (hi.protocol == GitHost::Protocol::Ssh)
            menu.addAction(tr("SSH key..."), this, &GitToolWidget::chooseSshKey);
        menu.addSeparator();
        menu.addAction(tr("Change address..."), this, [this, e, info]() {
            auto *dlg = new GitTextDialog(this, tr("Change address"),
                                          tr("New address for %1:").arg(info.name), info.fetchUrl);
            connect(dlg, &QDialog::accepted, this, [this, e, info, dlg]() {
                const QString u = dlg->value();
                run([e, info, u](bool, GitEngine::Done d) {
                    if (e)
                        e->remoteSetUrl(info.name, u, GitSource::Button, d);
                });
            });
            dlg->open();
        });
        menu.addAction(tr("Rename..."), this, [this, e, name]() {
            auto *dlg = new GitTextDialog(this, tr("Rename remote"), tr("New name for %1:").arg(name),
                                          name);
            connect(dlg, &QDialog::accepted, this, [this, e, name, dlg]() {
                const QString to = dlg->value();
                run([e, name, to](bool, GitEngine::Done d) {
                    if (e)
                        e->remoteRename(name, to, GitSource::Button, d);
                });
            });
            dlg->open();
        });
        menu.addAction(tr("Remove..."), this, [this, e, name]() {
            confirm(tr("Remove remote"),
                    tr("Forget the server %1? Nothing on the server is deleted.").arg(name),
                    tr("Remove"), true, [this, e, name](bool ok) {
                        if (ok)
                            run([e, name](bool, GitEngine::Done d) {
                                if (e)
                                    e->remoteRemove(name, GitSource::Button, d);
                            });
                    });
        });
    } else if (kind == KindRemoteBranch) {
        const QString remote = name.section(QLatin1Char('/'), 0, 0);
        const QString branch = name.section(QLatin1Char('/'), 1);
        menu.addAction(tr("Work on it here (track)"), this, [this, e, name]() {
            run([e, name](bool, GitEngine::Done d) {
                if (e)
                    e->trackRemoteBranch(name, QString(), true, GitSource::Button, d);
            });
        });
        if (!cur.isEmpty())
            menu.addAction(tr("Merge into %1").arg(cur), this, [this, name]() { mergeBranch(name); });
        if (!cur.isEmpty())
            menu.addAction(tr("Push %1 here").arg(cur), this, [this, e, remote, cur, branch]() {
                run([e, remote, cur](bool, GitEngine::Done d) {
                    if (e)
                        e->push(remote, cur, false, GitSource::Button, d);
                });
            });
        menu.addSeparator();
        QAction *del = menu.addAction(tr("Delete on server..."), this, [this, e, remote, branch]() {
            confirm(tr("Delete on server"),
                    tr("Delete the branch %1 from the server %2? Other people lose it too. Undo "
                       "can put it back.")
                        .arg(branch, remote),
                    tr("Delete on server"), true, [this, e, remote, branch](bool ok) {
                        if (ok)
                            run([e, remote, branch](bool, GitEngine::Done d) {
                                if (e)
                                    e->deleteRemoteBranch(remote, branch, GitSource::Button, d);
                            });
                    });
        });
        del->setObjectName(QStringLiteral("deleteOnServer"));
    } else if (kind == KindTag) {
        const QString target = item->data(0, RoleExtra).toString();
        menu.addAction(tr("Check out"), this, [this, e, name]() {
            run([e, name](bool force, GitEngine::Done d) {
                if (e)
                    e->checkout(name, force, GitSource::Button, d);
            });
        });
        if (!m_remotes.isEmpty())
            menu.addAction(tr("Push tag to %1").arg(currentRemote()), this, [this, e, name]() {
                const QString remote = currentRemote();
                run([e, remote, name](bool, GitEngine::Done d) {
                    if (e)
                        e->tagPush(remote, name, GitSource::Button, d);
                });
            });
        menu.addAction(tr("Delete tag..."), this, [this, e, name]() {
            confirm(tr("Delete tag"),
                    tr("Delete the tag %1 on this computer? Undo brings it back.").arg(name),
                    tr("Delete"), true, [this, e, name](bool ok) {
                        if (ok)
                            run([e, name](bool, GitEngine::Done d) {
                                if (e)
                                    e->tagDelete(name, GitSource::Button, d);
                            });
                    });
        });
        Q_UNUSED(target)
    } else if (kind == KindStash) {
        const int index = item->data(0, RoleName).toInt();
        menu.addAction(tr("Pop (bring back)"), this, [this, e, index]() {
            run([e, index](bool, GitEngine::Done d) {
                if (e)
                    e->stashPop(index, GitSource::Button, d);
            });
        });
        menu.addAction(tr("Apply (keep it in the list)"), this, [this, e, index]() {
            run([e, index](bool, GitEngine::Done d) {
                if (e)
                    e->stashApply(index, GitSource::Button, d);
            });
        });
        menu.addAction(tr("Drop (throw away)..."), this, [this, e, index]() {
            confirm(tr("Drop stash"), tr("Throw away these put-aside changes? Undo brings them back."),
                    tr("Drop"), true, [this, e, index](bool ok) {
                        if (ok)
                            run([e, index](bool, GitEngine::Done d) {
                                if (e)
                                    e->stashDrop(index, GitSource::Button, d);
                            });
                    });
        });
    }
    if (!menu.isEmpty())
        menu.exec(m_sidebar->viewport()->mapToGlobal(pos));
}

void GitToolWidget::onHistoryContextMenu(const QPoint &pos) {
    const QModelIndex idx = m_history->indexAt(pos);
    QPointer<GitEngine> e = m_engine;
    if (!idx.isValid() || !e)
        return;
    const QString oid = idx.data(GitHistoryModel::OidRole).toString();
    QMenu menu(this);
    menu.addAction(tr("Create branch here..."), this, [this, e, oid]() {
        auto *dlg = new GitTextDialog(this, tr("New branch"),
                                      tr("Name of the new branch at %1:").arg(shortOid(oid)),
                                      QString());
        connect(dlg, &QDialog::accepted, this, [this, e, oid, dlg]() {
            const QString name = dlg->value();
            run([e, oid, name](bool, GitEngine::Done d) {
                if (e)
                    e->createBranch(name, oid, true, GitSource::Button, d);
            });
        });
        dlg->open();
    });
    menu.addAction(tr("Revert"), this, [this, e, oid]() {
        run([e, oid](bool, GitEngine::Done d) {
            if (e)
                e->revert(oid, GitSource::Button, d);
        });
    });
    menu.addAction(tr("Cherry-pick"), this, [this, e, oid]() {
        run([e, oid](bool, GitEngine::Done d) {
            if (e)
                e->cherryPick(oid, GitSource::Button, d);
        });
    });
    menu.addSeparator();
    menu.addAction(tr("Reword..."), this, [this]() { openRewrite(GitRewriteStep::Reword); });
    menu.addAction(tr("Squash..."), this, [this]() { openRewrite(GitRewriteStep::Squash); });
    menu.addAction(tr("Drop..."), this, [this]() { openRewrite(GitRewriteStep::Drop); });
    menu.addSeparator();
    menu.addAction(tr("Copy commit id"), this,
                   [oid]() { QApplication::clipboard()->setText(oid); });
    menu.exec(m_history->viewport()->mapToGlobal(pos));
}

void GitToolWidget::onChangesContextMenu(const QPoint &pos) {
    QTreeWidgetItem *it = m_changes->itemAt(pos);
    QPointer<GitEngine> e = m_engine;
    if (!it || !e)
        return;
    const QString path = it->data(0, RolePath).toString();
    const QChar st = it->data(0, RoleStatus).toChar();
    const bool untracked = it->data(0, RoleUntracked).toBool();
    QMenu menu(this);
    menu.addAction(tr("Show changes"), this,
                   [this, path, st, untracked]() { openWorkingFileDiff(path, st, untracked); });
    if (st != QLatin1Char('D'))
        menu.addAction(tr("Open file"), this, [this, e, path]() {
            if (e)
                emit openFileRequested(QDir(e->root()).filePath(path));
        });
    menu.addSeparator();
    menu.addAction(tr("Discard changes..."), this, [this, e, path]() {
        confirm(tr("Discard changes"),
                tr("Throw away your changes to %1? Notepatra keeps a copy for at least 14 days, "
                   "so Undo in Activity brings them back.")
                    .arg(path),
                tr("Discard"), true, [this, e, path](bool ok) {
                    if (ok)
                        run([e, path](bool, GitEngine::Done d) {
                            if (e)
                                e->discard({path}, GitSource::Button, d);
                        });
                });
    });
    menu.exec(m_changes->viewport()->mapToGlobal(pos));
}

// ── Mode, panels, theme ────────────────────────────────────────────────

void GitToolWidget::setMode(Mode mode) {
    m_mode = mode;
    m_simpleBtn->setChecked(mode == Simple);
    m_fullBtn->setChecked(mode == Full);
    QSettings().setValue(QStringLiteral("GitTool/mode"),
                         mode == Simple ? QStringLiteral("simple") : QStringLiteral("full"));
    // Branch tools make little sense in Simple mode.
    for (QPushButton *b : {m_mergeBtn})
        b->setVisible(mode == Full);
    if (m_engine && m_stack->currentIndex() != PageNotRepo)
        m_stack->setCurrentIndex(mode == Simple ? PageSimple : PageFull);
    if (mode == Simple && m_focus)
        setFocusMode(false);
}

void GitToolWidget::setGuideVisible(bool on) {
    m_guide->setVisible(on);
    m_guideScroll->setVisible(on);
    scheduleFit();
    if (m_guideBtn->isChecked() != on) {
        const QSignalBlocker b(m_guideBtn);
        m_guideBtn->setChecked(on);
    }
    if (on)
        updateGuide();
}

void GitToolWidget::setTerminalVisible(bool on) {
    if (m_logInTasks) {
        // Full mode: Terminal is a task.
        if (on)
            showTask(TaskTerminal);
        else if (currentTask() == TaskTerminal)
            showTask(TaskHistory);
        return;
    }
    m_termWanted = on;
    m_termBox->setVisible(on);
    if (m_termBtn->isChecked() != on) {
        const QSignalBlocker b(m_termBtn);
        m_termBtn->setChecked(on);
    }
}

void GitToolWidget::applyTheme() {
    const GitUiPalette p = gitUiPalette();
    gitUiStyle(this);
    m_historyDelegate->setColors(QColor(p.text), QColor(p.muted), QColor(p.card), p.dark);
    if (auto *vd = dynamic_cast<VersionDelegate *>(m_timeline->itemDelegate()))
        vd->pal = p;
    m_diffView->document()->setDefaultStyleSheet(
        QStringLiteral("body { color: %1; } table { border-collapse: collapse; }").arg(p.text));
}

void GitToolWidget::onThemeChanged() {
    applyTheme();
    scheduleTextFit(); // the new style sheet's padding
    if (m_terminal)
        m_terminal->onThemeChanged();
    fillSidebar();
    fillChanges();
    updateGuide();
    reloadActivity();
    // Colours set from the palette when they were filled.
    colourCounts(m_detFiles, gitUiPalette());
    if (!m_msgBar->isHidden())
        setMessage(m_msgLabel->text(), m_msgLabel->property("kind").toString());
    if (m_history)
        m_history->viewport()->update();
}
