// SPDX-License-Identifier: GPL-3.0-or-later
//
// test_git_tool: the Git tool tab (src/gittool*.cpp) inside a real
// MainWindow, on a temp repository with a `git init --bare` "server".
// Drives the widgets a user would: the guide's identity step, ticking a
// file, Commit, Undo from the activity log, branches, a merge conflict
// resolved from the banner, Add remote, Publish, Delete on server, a squash
// and its Undo, Simple mode's Save a version / Restore, an Excel diff, the
// terminal hook and an MCP action showing up live. No network, no
// QMessageBox: confirmations go through the tool's confirm hook.

#include "mainwindow.h"
#include "editor.h"
#include "fileexplorer.h"
#include "fonts.h"
#include "git_engine.h"
#include "git_engine_registry.h"
#include "git_history_model.h"
#include "gittool.h"
#include "shortcut_hints.h"
#include "statusbar.h"
#include "gittool_dialogs.h"
#include "tabmanager.h"
#include "terminal.h"
#include "ui_retranslate.h"
#include "ui_language.h"

#include <QAction>
#include <QImage>
#include <QAbstractItemView>
#include <QTranslator>
#include <QComboBox>
#include <QHeaderView>
#include <QStyleOption>
#include <QApplication>
#include <QCheckBox>
#include <QDir>
#include <QElapsedTimer>
#include <QFile>
#include <QFileInfo>
#include <QKeyEvent>
#include <QLabel>
#include <QLayout>
#include <QLineEdit>
#include <QListView>
#include <QListWidget>
#include <QMenu>
#include <QMessageBox>
#include <QPaintDevice>
#include <QPaintEngine>
#include <QPlainTextEdit>
#include <QPointer>
#include <QProcess>
#include <QPushButton>
#include <QRadioButton>
#include <QScrollArea>
#include <QStackedWidget>
#include <QStatusBar>
#include <QTest>
#include <QScrollBar>
#include <QSet>
#include <QSettings>
#include <QStandardPaths>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTextBrowser>
#include <QTextBlock>
#include <QTextEdit>
#include <QTimer>
#include <QToolButton>
#include <QTreeView>
#include <QTreeWidget>

#include <cstdio>
#include <cmath>
#include <functional>
#ifdef Q_OS_LINUX
#include <sys/resource.h>
#endif
#include <memory>
#include <utility>
#include "test_env.h"

static int g_pass = 0, g_fail = 0;
static void check(const QString &what, bool ok, const QString &detail = QString()) {
    if (ok) {
        ++g_pass;
        std::printf("  [PASS] %s\n", qPrintable(what));
    } else {
        ++g_fail;
        std::printf("  [FAIL] %s\n", qPrintable(what));
        if (!detail.isEmpty())
            std::printf("         %s\n", qPrintable(detail.left(1500)));
    }
    std::fflush(stdout);
}

static bool waitFor(const std::function<bool()> &cond, int ms = 30000) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms) {
        if (cond())
            return true;
        QApplication::processEvents(QEventLoop::AllEvents, 20);
    }
    return cond();
}

static void pump(int ms = 60) {
    QElapsedTimer t;
    t.start();
    while (t.elapsed() < ms)
        QApplication::processEvents(QEventLoop::AllEvents, 10);
}

struct Sh {
    bool ok = false;
    QString out;
};

static Sh git(const QString &dir, const QStringList &args) {
    QProcess p;
    p.setWorkingDirectory(dir);
    p.start("git", args);
    Sh s;
    if (!p.waitForStarted(10000))
        return s;
    p.closeWriteChannel();
    p.waitForFinished(60000);
    s.out = QString::fromUtf8(p.readAllStandardOutput()).trimmed();
    s.ok = p.exitStatus() == QProcess::NormalExit && p.exitCode() == 0;
    return s;
}

static QString rev(const QString &dir, const QString &r) {
    const Sh s = git(dir, {"rev-parse", "-q", "--verify", r});
    return s.ok ? s.out : QString();
}

static void put(const QString &dir, const QString &rel, const QByteArray &bytes) {
    QFile f(dir + "/" + rel);
    f.open(QIODevice::WriteOnly | QIODevice::Truncate);
    f.write(bytes);
}

static QByteArray get(const QString &dir, const QString &rel) {
    QFile f(dir + "/" + rel);
    return f.open(QIODevice::ReadOnly) ? f.readAll() : QByteArray("<missing>");
}

// ── A tiny stored-zip writer, for an .xlsx fixture ─────────────────────

static quint32 crc32(const QByteArray &d) {
    quint32 c = 0xFFFFFFFFu;
    for (char ch : d) {
        c ^= quint8(ch);
        for (int k = 0; k < 8; ++k)
            c = (c >> 1) ^ (0xEDB88320u & (0u - (c & 1u)));
    }
    return ~c;
}
static void put16(QByteArray &b, quint16 v) {
    b.append(char(v & 0xFF));
    b.append(char(v >> 8));
}
static void put32(QByteArray &b, quint32 v) {
    put16(b, quint16(v & 0xFFFF));
    put16(b, quint16(v >> 16));
}
static QByteArray zipOf(const QVector<std::pair<QString, QByteArray>> &entries) {
    QByteArray out, central;
    for (const auto &e : entries) {
        const QByteArray name = e.first.toUtf8();
        const quint32 crc = crc32(e.second), off = quint32(out.size());
        put32(out, 0x04034b50u);
        put16(out, 20);
        put16(out, 0x0800);
        put16(out, 0);
        put16(out, 0);
        put16(out, 0x21);
        put32(out, crc);
        put32(out, quint32(e.second.size()));
        put32(out, quint32(e.second.size()));
        put16(out, quint16(name.size()));
        put16(out, 0);
        out.append(name);
        out.append(e.second);
        put32(central, 0x02014b50u);
        put16(central, 20);
        put16(central, 20);
        put16(central, 0x0800);
        put16(central, 0);
        put16(central, 0);
        put16(central, 0x21);
        put32(central, crc);
        put32(central, quint32(e.second.size()));
        put32(central, quint32(e.second.size()));
        put16(central, quint16(name.size()));
        for (int i = 0; i < 4; ++i)
            put16(central, 0);
        put32(central, 0);
        put32(central, off);
        central.append(name);
    }
    const quint32 cdOff = quint32(out.size());
    out.append(central);
    put32(out, 0x06054b50u);
    put16(out, 0);
    put16(out, 0);
    put16(out, quint16(entries.size()));
    put16(out, quint16(entries.size()));
    put32(out, quint32(central.size()));
    put32(out, cdOff);
    put16(out, 0);
    return out;
}

// One sheet "Data" whose A1 is the shared string `a1`.
static QByteArray xlsxWith(const QString &a1) {
    const char *rel = "http://schemas.openxmlformats.org/officeDocument/2006/relationships";
    const char *pkg = "http://schemas.openxmlformats.org/package/2006/relationships";
    return zipOf({
        {"_rels/.rels",
         QString("<?xml version=\"1.0\"?><Relationships xmlns=\"%1\"><Relationship Id=\"rId1\" "
                 "Type=\"%2/officeDocument\" Target=\"xl/workbook.xml\"/></Relationships>")
             .arg(pkg, rel)
             .toUtf8()},
        {"xl/workbook.xml",
         QString("<workbook xmlns:r=\"%1\"><sheets><sheet name=\"Data\" sheetId=\"1\" "
                 "r:id=\"rId1\"/></sheets></workbook>")
             .arg(rel)
             .toUtf8()},
        {"xl/_rels/workbook.xml.rels",
         QString("<Relationships xmlns=\"%1\"><Relationship Id=\"rId1\" Type=\"%2/worksheet\" "
                 "Target=\"worksheets/sheet1.xml\"/><Relationship Id=\"rIdS\" "
                 "Type=\"%2/sharedStrings\" Target=\"sharedStrings.xml\"/></Relationships>")
             .arg(pkg, rel)
             .toUtf8()},
        {"xl/worksheets/sheet1.xml",
         QByteArray("<worksheet><sheetData><row r=\"1\"><c r=\"A1\" t=\"s\"><v>0</v></c>"
                    "<c r=\"B1\"><v>7</v></c></row></sheetData></worksheet>")},
        {"xl/sharedStrings.xml", QString("<sst><si><t>%1</t></si></sst>").arg(a1).toUtf8()},
    });
}

// ── Driving the tool ───────────────────────────────────────────────────

static GitToolWidget *g_tool = nullptr;

template <typename T> static T *child(const QString &name) {
    return g_tool->findChild<T *>(name);
}

static void settle() {
    GitEngine *e = g_tool->engine();
    waitFor([e]() { return !e || e->pendingJobs() == 0; }, 60000);
    pump(80);
    waitFor([e]() { return !e || e->pendingJobs() == 0; }, 60000);
    pump(40);
}

// Until `w` stops changing shape (at most `ms`): Qt lays out in posted steps,
// and a slow machine can still be between them after a fixed pause. A user
// sees the window once it stops moving.
static void settleLayout(QWidget *w, int ms = 3000) {
    auto shape = [w]() {
        QVector<QRect> r;
        for (QWidget *c : w->findChildren<QWidget *>())
            if (c->isVisible())
                r << QRect(c->mapTo(w, QPoint(0, 0)), c->size());
        return r;
    };
    QElapsedTimer t;
    t.start();
    QVector<QRect> last = shape();
    int same = 0;
    while (t.elapsed() < ms && same < 3) {
        pump(60);
        const QVector<QRect> now = shape();
        same = now == last ? same + 1 : 0;
        last = now;
    }
}

// History loaded, and still so a moment later: the folder watcher looks again
// 300 ms after git touched the repository.
static bool historyQuiet(GitHistoryModel *model, int ms = 30000) {
    GitEngine *e = g_tool->engine();
    QElapsedTimer t;
    t.start();
    int quiet = 0;
    while (t.elapsed() < ms) {
        pump(200);
        const bool loaded =
            !model->isLoading() && model->rowCount() > 0 && (!e || e->pendingJobs() == 0);
        quiet = loaded ? quiet + 1 : 0;
        if (quiet >= 4)
            return true;
    }
    return false;
}

// Runs `fn`, waits for the tool's own actionCompleted, then for the refresh.
static GitOutcome act(const std::function<void()> &fn, int expected = 1) {
    auto seen = std::make_shared<int>(0);
    auto last = std::make_shared<GitOutcome>();
    QObject ctx;
    QObject::connect(g_tool, &GitToolWidget::actionCompleted, &ctx,
                     [seen, last](const GitOutcome &o) {
                         ++*seen;
                         *last = o;
                     });
    fn();
    waitFor([seen, expected]() { return *seen >= expected; }, 90000);
    settle();
    if (*seen == 0) {
        GitOutcome t;
        t.message = QStringLiteral("TEST TIMEOUT: no actionCompleted");
        return t;
    }
    return *last;
}

// Counts actionCompleted while alive.
struct Completed {
    QObject ctx;
    std::shared_ptr<int> n = std::make_shared<int>(0);
    Completed() {
        auto n2 = n;
        QObject::connect(g_tool, &GitToolWidget::actionCompleted, &ctx,
                         [n2](const GitOutcome &) { ++*n2; });
    }
    int count() const {
        return *n;
    }
};

static QTreeWidgetItem *sidebarItem(const QString &text) {
    auto *tree = child<QTreeWidget>(QStringLiteral("gitSidebar"));
    QTreeWidgetItemIterator it(tree);
    for (; *it; ++it)
        if ((*it)->text(0) == text || (*it)->text(0).startsWith(text + QStringLiteral("  ")))
            return *it;
    return nullptr;
}

// Opens a context menu and triggers the entry whose text starts with `text`.
static bool contextMenu(QWidget *view, const QPoint &pos, const QString &text) {
    auto hit = std::make_shared<bool>(false);
    auto tries = std::make_shared<int>(0);
    auto *timer = new QTimer;
    timer->setInterval(40);
    QObject::connect(timer, &QTimer::timeout, [timer, text, hit, tries]() {
        auto *menu = qobject_cast<QMenu *>(QApplication::activePopupWidget());
        if (!menu) {
            if (++*tries > 100) {
                timer->stop();
                timer->deleteLater();
            }
            return;
        }
        timer->stop();
        timer->deleteLater();
        for (QAction *a : menu->actions())
            if (QString(a->text()).remove('&').startsWith(text)) {
                *hit = true;
                menu->close();
                a->trigger();
                return;
            }
        menu->close();
    });
    timer->start();
    QMetaObject::invokeMethod(view, "customContextMenuRequested", Qt::DirectConnection,
                              Q_ARG(QPoint, pos));
    pump(50);
    return *hit;
}

static QTreeWidgetItem *topActivity() {
    auto *tree = child<QTreeWidget>(QStringLiteral("activityList"));
    return tree && tree->topLevelItemCount() > 0 ? tree->topLevelItem(0) : nullptr;
}

// Every button the user can see explains itself; icon-only ones also have a name.
static QStringList unexplainedButtons(QWidget *root) {
    QStringList out;
    for (QAbstractButton *b : root->findChildren<QAbstractButton *>()) {
        bool skip = !b->isVisibleTo(root);
        for (QWidget *p = b->parentWidget(); p && p != root && !skip; p = p->parentWidget())
            skip = p->inherits("TerminalWidget") || p->inherits("QDialog");
        if (skip || qobject_cast<QCheckBox *>(b) || qobject_cast<QRadioButton *>(b))
            continue;
        const QString id = b->objectName().isEmpty() ? b->text() : b->objectName();
        if (b->toolTip().isEmpty())
            out << id + " (no tooltip)";
        if (b->text().isEmpty() && b->accessibleName().isEmpty())
            out << id + " (no accessible name)";
    }
    return out;
}

static QString head(const QString &repo, const QString &fmt = "%s") {
    return git(repo, {"log", "-1", "--format=" + fmt}).out;
}


// ---- no clipped text: the gate ------------------------------------------
// A text that does not fit is a bug in every language. clippedTexts() walks
// the visible widgets under `root` and reports every label, button, combo
// box, placeholder and header section whose text is cut, elided, or wider
// than the room inside the widget, and every widget lying partly outside
// what its parents show (or squeezed to nothing).
static QString describe(QWidget *w, const QString &text) {
    QString id = QString::fromLatin1(w->metaObject()->className());
    if (!w->objectName().isEmpty())
        id += "#" + w->objectName();
    return QString("%1 \"%2\"").arg(id, text.left(48).simplified());
}

static QString plainOf(const QString &t) {
    QString s = t;
    s.replace("&&", QString(QChar(0x1)));
    s.remove('&');
    s.replace(QChar(0x1), "&");
    return s;
}

static bool insideItemView(QWidget *w) {
    for (QWidget *p = w->parentWidget(); p; p = p->parentWidget())
        if (qobject_cast<QAbstractItemView *>(p))
            return true;
    return false;
}

// What part of `w` its ancestors show (window coordinates). A pane that
// scrolls up and down, with its scroll bar showing, may hold more than it
// shows in height; nothing may stick out sideways, and the guide must show
// all of it.
static QRect shownPart(QWidget *w, QString *cutBy = nullptr) {
    QWidget *win = w->window();
    const QRect r(w->mapTo(win, QPoint(0, 0)), w->size());
    QRect clip = r;
    bool scrolls = false; // inside a pane that scrolls up and down
    for (QWidget *p = w->parentWidget(); p && p != win; p = p->parentWidget()) {
        QRect pr(p->mapTo(win, QPoint(0, 0)), p->size());
        auto *sa = qobject_cast<QAbstractScrollArea *>(p->parentWidget());
        if (sa && p == sa->viewport() && sa->verticalScrollBar()->isVisible() &&
            sa->objectName() != "guideScroll")
            scrolls = true;
        if (scrolls) {
            pr.setTop(qMin(pr.top(), clip.top()));
            pr.setBottom(qMax(pr.bottom(), clip.bottom()));
        }
        if (cutBy && cutBy->isEmpty() && (clip & pr) != clip)
            *cutBy = QString::fromLatin1(p->metaObject()->className()) +
                     (p->objectName().isEmpty() ? QString() : "#" + p->objectName());
        clip &= pr;
    }
    clip &= QRect(QPoint(0, 0), win->size());
    return clip;
}

// The width a column heading needs for its whole text.
static int headingNeeds(QHeaderView *h, int section) {
    QStyleOptionHeader opt;
    opt.initFrom(h);
    opt.section = section;
    opt.text = h->model()->headerData(section, h->orientation()).toString();
    opt.orientation = h->orientation();
    opt.fontMetrics = h->fontMetrics();
    if (h->isSortIndicatorShown() && h->sortIndicatorSection() == section)
        opt.sortIndicator = QStyleOptionHeader::SortDown;
    return h->style()->sizeFromContents(QStyle::CT_HeaderSection, &opt, QSize(), h).width();
}

static int g_textsChecked = 0, g_pseudoTexts = 0;

static QStringList clippedTexts(QWidget *root) {
    QStringList bad;
    QList<QWidget *> all = root->findChildren<QWidget *>();
    all.prepend(root);
    for (QWidget *w : all) {
        if (!w->isVisible() || w->window() != root->window())
            continue;
        QString text;
        int need = -1, room = -1;
        int needH = -1, roomH = -1;
        const QFontMetrics fm = w->fontMetrics();
        if (auto *l = qobject_cast<QLabel *>(w)) {
            if (l->text().isEmpty())
                continue;
            text = l->text();
            if (l->wordWrap()) {
                needH = l->heightForWidth(l->width());
                roomH = l->height();
            } else {
                need = l->sizeHint().width();
                room = l->width();
                needH = l->sizeHint().height();
                roomH = l->height();
            }
            if (text.endsWith(QChar(0x2026)) && l->toolTip().isEmpty())
                bad << describe(w, text) + " is elided without its full text";
        } else if (auto *b = qobject_cast<QPushButton *>(w)) {
            if (b->text().isEmpty())
                continue;
            text = plainOf(b->text());
            QStyleOptionButton opt;
            opt.initFrom(b);
            opt.text = b->text();
            opt.icon = b->icon();
            opt.iconSize = b->iconSize();
            if (b->isFlat())
                opt.features |= QStyleOptionButton::Flat;
            if (b->menu())
                opt.features |= QStyleOptionButton::HasMenu;
            if (b->autoDefault() || b->isDefault())
                opt.features |= QStyleOptionButton::AutoDefaultButton;
            if (b->isDefault())
                opt.features |= QStyleOptionButton::DefaultButton;
            const QRect cr = b->style()->subElementRect(QStyle::SE_PushButtonContents, &opt, b);
            need = fm.horizontalAdvance(text) +
                   (b->icon().isNull() ? 0 : b->iconSize().width() + 4) + (b->menu() ? 12 : 0);
            room = cr.width();
            needH = fm.height();
            roomH = cr.height();
        } else if (auto *tb = qobject_cast<QToolButton *>(w)) {
            if (tb->text().isEmpty() || tb->toolButtonStyle() == Qt::ToolButtonIconOnly)
                continue;
            text = plainOf(tb->text());
            need = tb->sizeHint().width();
            room = tb->width();
        } else if (auto *ab = qobject_cast<QAbstractButton *>(w)) { // check and radio boxes
            if (ab->text().isEmpty())
                continue;
            text = plainOf(ab->text());
            need = ab->sizeHint().width();
            room = ab->width();
            needH = ab->sizeHint().height();
            roomH = ab->height();
        } else if (auto *c = qobject_cast<QComboBox *>(w)) {
            text = c->currentText();
            if (text.isEmpty())
                continue;
            QStyleOptionComboBox opt;
            opt.initFrom(c);
            opt.editable = c->isEditable();
            opt.currentText = text;
            opt.frame = c->hasFrame();
            const QRect f = c->style()->subControlRect(QStyle::CC_ComboBox, &opt,
                                                       QStyle::SC_ComboBoxEditField, c);
            need = fm.horizontalAdvance(text) +
                   (c->itemIcon(c->currentIndex()).isNull() ? 0 : c->iconSize().width() + 4);
            room = f.width();
        } else if (auto *le = qobject_cast<QLineEdit *>(w)) {
            if (!le->text().isEmpty() || le->placeholderText().isEmpty() ||
                qobject_cast<QComboBox *>(le->parentWidget()))
                continue;
            text = le->placeholderText();
            QStyleOptionFrame opt;
            opt.initFrom(le);
            opt.rect = le->rect();
            opt.lineWidth = le->hasFrame()
                                ? le->style()->pixelMetric(QStyle::PM_DefaultFrameWidth, &opt, le)
                                : 0;
            QRect r = le->style()->subElementRect(QStyle::SE_LineEditContents, &opt, le);
            r = r.marginsRemoved(le->textMargins());
            need = fm.horizontalAdvance(text);
            room = r.width() - 4; // QLineEdit keeps 2 px each side
        } else if (auto *te = qobject_cast<QTextEdit *>(w)) {
            // A view that follows its newest line shows its top line whole.
            QScrollBar *sb = te->verticalScrollBar();
            if (!te->isReadOnly() || te->document()->isEmpty() || sb->maximum() == 0 ||
                sb->value() != sb->maximum())
                continue;
            const QTextCursor at = te->cursorForPosition(QPoint(4, 0));
            const QRect top = te->cursorRect(at);
            if (top.top() < -1 && top.bottom() > 1) // across the edge, not wholly above
                bad << QString("%1 shows its top line cut (%2 px above the view)")
                           .arg(describe(w, at.block().text()))
                           .arg(-top.top());
            continue;
        } else if (auto *pe = qobject_cast<QPlainTextEdit *>(w)) {
            if (!pe->toPlainText().isEmpty() || pe->placeholderText().isEmpty())
                continue;
            text = pe->placeholderText();
            const int m = int(pe->document()->documentMargin());
            const QRect vr = pe->viewport()->rect().adjusted(m, m, -m, -m);
            needH = fm.boundingRect(vr, Qt::TextWordWrap, text).height();
            roomH = vr.height();
        } else if (auto *h = qobject_cast<QHeaderView *>(w)) {
            if (h->orientation() != Qt::Horizontal || !h->model())
                continue;
            for (int i = 0; i < h->count(); ++i) {
                if (h->isSectionHidden(i))
                    continue;
                const QString t = h->model()->headerData(i, Qt::Horizontal).toString();
                if (t.isEmpty())
                    continue;
                const int n = headingNeeds(h, i);
                const int pos = h->sectionViewportPosition(i);
                if (n > h->sectionSize(i) + 1 || pos < 0 || pos + h->sectionSize(i) > h->width() + 1)
                    bad << QString("%1 needs %2 px, has %3 (at %4 of %5)")
                               .arg(describe(w, t))
                               .arg(n)
                               .arg(h->sectionSize(i))
                               .arg(pos)
                               .arg(h->width());
            }
            continue;
        } else {
            continue;
        }
        ++g_textsChecked;
        if (text.contains(QChar(0x27E6)))
            ++g_pseudoTexts;
        if (need > room + 1 && room >= 0)
            bad << QString("%1 needs %2 px wide, has %3").arg(describe(w, text)).arg(need).arg(room);
        if (needH > roomH + 1 && roomH >= 0)
            bad << QString("%1 needs %2 px high, has %3").arg(describe(w, text)).arg(needH).arg(roomH);
        if (insideItemView(w))
            continue;
        QString by;
        const QRect shown = shownPart(w, &by);
        if (w->width() <= 1 || w->height() <= 1 || shown.size() != w->size())
            bad << QString("%1 shows %2x%3 of %4x%5 (cut by %6)")
                       .arg(describe(w, text))
                       .arg(shown.width())
                       .arg(shown.height())
                       .arg(w->width())
                       .arg(w->height())
                       .arg(by.isEmpty() ? QStringLiteral("the window") : by);
    }
    return bad;
}

// About 40% longer than English, accented, in ⟦ ⟧: covers German, French
// and Russian lengths until the catalogues carry the Git tool's strings.
// Records the text a widget paints, and where: what a person sees in a
// list cell, after the delegate and the style shortened it.
class TextRecorder : public QPaintDevice {
  public:
    struct Item {
        QPointF at;
        QString text;
    };
    explicit TextRecorder(QSize size, int dpi) : m_size(size), m_dpi(dpi) {}
    QPaintEngine *paintEngine() const override {
        return &m_engine;
    }
    const QVector<Item> &items() const {
        return m_engine.items;
    }

  protected:
    int metric(PaintDeviceMetric m) const override {
        switch (m) {
        case PdmWidth: return m_size.width();
        case PdmHeight: return m_size.height();
        case PdmWidthMM: return m_size.width() * 254 / (m_dpi * 10);
        case PdmHeightMM: return m_size.height() * 254 / (m_dpi * 10);
        case PdmNumColors: return 0x7fffffff;
        case PdmDepth: return 32;
        case PdmDpiX: case PdmDpiY: case PdmPhysicalDpiX: case PdmPhysicalDpiY: return m_dpi;
        case PdmDevicePixelRatio: return 1;
        case PdmDevicePixelRatioScaled: return int(QPaintDevice::devicePixelRatioFScale());
        }
        return 0;
    }

  private:
    struct Engine : QPaintEngine {
        Engine() : QPaintEngine(QPaintEngine::AllFeatures) {}
        QVector<Item> items;
        QTransform xf;
        bool begin(QPaintDevice *) override { return true; }
        bool end() override { return true; }
        void updateState(const QPaintEngineState &st) override {
            if (st.state() & QPaintEngine::DirtyTransform)
                xf = st.transform();
        }
        void drawPixmap(const QRectF &, const QPixmap &, const QRectF &) override {}
        void drawPolygon(const QPointF *, int, PolygonDrawMode) override {}
        void drawPolygon(const QPoint *, int, PolygonDrawMode) override {}
        void drawPath(const QPainterPath &) override {}
        void drawTextItem(const QPointF &p, const QTextItem &ti) override {
            items.append({xf.map(p), ti.text()});
        }
        Type type() const override { return QPaintEngine::User; }
    };
    QSize m_size;
    int m_dpi;
    mutable Engine m_engine;
};

// The Git tool keeps each row's path in this role (gittool.cpp RolePath).
constexpr int kRolePath = Qt::UserRole + 4;
static int g_pathsChecked = 0, g_pathsShortened = 0, g_pathsLosing = 0;

// A path shortened to fit a list cell must still show its file name
// whenever the name alone fits there.
static QStringList pathsLosingNames(QWidget *root) {
    QStringList bad;
    for (QTreeWidget *view : root->findChildren<QTreeWidget *>()) {
        if (!view->isVisible() || view->topLevelItemCount() == 0)
            continue;
        QWidget *vp = view->viewport();
        TextRecorder rec(vp->size(), vp->logicalDpiX());
        vp->render(&rec);
        const int margin = view->style()->pixelMetric(QStyle::PM_FocusFrameHMargin, nullptr, view) + 1;
        for (const TextRecorder::Item &it : rec.items()) {
            const QModelIndex idx = view->indexAt(QPoint(int(it.at.x()) + 1, int(it.at.y()) - 2));
            if (!idx.isValid())
                continue;
            const QString path = idx.sibling(idx.row(), 0).data(kRolePath).toString();
            const QString full = idx.data().toString();
            if (path.isEmpty() || full != QDir::toNativeSeparators(path))
                continue;
            ++g_pathsChecked;
            if (it.text == full)
                continue;
            ++g_pathsShortened;
            const QString name = QFileInfo(path).fileName();
            const QFontMetrics fm(view->font());
            const int room = view->visualRect(idx).right() - int(it.at.x()) - margin;
            if (fm.horizontalAdvance(name) <= room && !it.text.contains(name) && ++g_pathsLosing)
                bad << QString("%1 shows the path \"%2\" as \"%3\": the file name is gone though it "
                               "fits (%4 of %5 px)")
                           .arg(describe(view, view->objectName()), full, it.text)
                           .arg(fm.horizontalAdvance(name))
                           .arg(room);
        }
    }
    return bad;
}

class PseudoLong : public QTranslator {
  public:
    bool isEmpty() const override {
        return false;
    }
    QString translate(const char *, const char *source, const char *, int) const override {
        const QString s = QString::fromUtf8(source);
        if (s.trimmed().isEmpty())
            return QString();
        static const QString from = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
        static const QString to = QString::fromUtf8(
            "àƀçðéƒĝĥîĵķļɱñôþǫŕšţûṽŵẋýžÀƁÇÐÉƑĜĤÎĴĶĻṀÑÔÞǪŔŠŢÛṼŴẊÝŽ");
        QString out;
        int letters = 0;
        for (int i = 0; i < s.size(); ++i) {
            const QChar c = s.at(i);
            if (c == '<') { // tags and entities stay as they are
                const int e = s.indexOf('>', i);
                if (e > i) {
                    out += s.mid(i, e - i + 1);
                    i = e;
                    continue;
                }
            }
            if (c == '%' && i + 1 < s.size() &&
                (s.at(i + 1).isDigit() || s.at(i + 1) == 'n' || s.at(i + 1) == 'L')) {
                int e = i + 1;
                while (e < s.size() && (s.at(e).isDigit() || s.at(e) == 'n' || s.at(e) == 'L'))
                    ++e;
                out += s.mid(i, e - i);
                i = e - 1;
                continue;
            }
            const int k = from.indexOf(c);
            out += k >= 0 ? to.at(k) : c;
            if (c.isLetter())
                ++letters;
        }
        const int lead = s.size() - s.trimmed().size() == 0 ? 0 : s.indexOf(s.trimmed().at(0));
        const QString pad = QString(qMax(1, (letters * 2 + 4) / 5), QChar(0xB7));
        QString core = out.trimmed();
        return out.left(lead) + QChar(0x27E6) + core + " " + pad + QChar(0x27E7) +
               out.mid(lead + core.size());
    }
};

int main(int argc, char **argv) {
    if (GitAskpass::isClientInvocation(argc, argv))
        return GitAskpass::runClient(argc, argv);
    QTemporaryDir tmp;
    if (!tmp.isValid())
        return 2;
    const QString base = QDir(tmp.path()).filePath("git tool ü");
    QDir().mkpath(base + "/home/.config");
    const QString globalCfg = base + "/gitconfig";
    {
        // No identity yet: the guide's first step sets it.
        QFile f(globalCfg);
        f.open(QIODevice::WriteOnly);
        f.write("[init]\n\tdefaultBranch = main\n[advice]\n\tdetachedHead = false\n");
    }
    npSetEnv("HOME", base + "/home");
    npSetEnv("XDG_CONFIG_HOME", base + "/home/.config");
    npSetEnv("XDG_DATA_HOME", base + "/home/.local/share");
#ifdef Q_OS_WIN
    npSetEnv("APPDATA", base + "/home");
    npSetEnv("USERPROFILE", base + "/home");
#endif
    npSetEnv("GIT_CONFIG_GLOBAL", globalCfg);
    qputenv("GIT_CONFIG_NOSYSTEM", "1");
    for (const char *v : {"GIT_DIR", "GIT_WORK_TREE", "GIT_INDEX_FILE", "GIT_ASKPASS",
                          "SSH_ASKPASS", "GIT_EDITOR", "GIT_SEQUENCE_EDITOR", "EMAIL",
                          "GIT_AUTHOR_NAME", "GIT_AUTHOR_EMAIL", "GIT_COMMITTER_NAME",
                          "GIT_COMMITTER_EMAIL"})
        qunsetenv(v);
    qputenv("QT_QPA_PLATFORM", "offscreen");
#ifdef Q_OS_WIN
    // Qt's offscreen plugin on Windows reads fonts only from QT_QPA_FONTDIR
    // (or Qt's lib/fonts, which Qt no longer ships). With none, every glyph
    // is an empty box one em wide, and the size and clipping gates below
    // measure boxes, not text. The system's fonts, as a user has them.
    if (!qEnvironmentVariableIsSet("QT_QPA_FONTDIR")) {
        const QDir fonts(qEnvironmentVariable("WINDIR", QStringLiteral("C:\\Windows")) +
                         QStringLiteral("\\Fonts"));
        if (fonts.exists())
            qputenv("QT_QPA_FONTDIR", fonts.absolutePath().toUtf8());
    }
#endif
    QApplication app(argc, argv);
    app.setFont(notepatraUiFont()); // as main.cpp does: sizes below are the app's
    // The live translator, as main.cpp installs it (a language switch below
    // can only replace texts that went through it).
    UiLanguage::install(app, UiLanguage::startupCode(QString()));
    QCoreApplication::setOrganizationName("NotepatraTest");
    QCoreApplication::setApplicationName("test_git_tool");
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    std::printf("=== test_git_tool ===\n");

    const QString repo = base + "/my project";
    const QString server = base + "/server.git";
    QDir().mkpath(repo);
    git(base, {"init", "-q", "--bare", server});
    git(repo, {"init", "-q"});
    put(repo, "a.txt", "one\n");

    std::printf("== Tools > Git opens the tool ==\n");
    MainWindow mw;
    mw.resize(1400, 900);
    mw.show();
    pump(100);
    QAction *gitAct = mw.findChild<QAction *>(QStringLiteral("actGitTool"));
    check("Tools > Git action exists", gitAct != nullptr);
    if (!gitAct)
        return 1;
    check("it carries the toolbar's \"Git\" feature key",
          gitAct->property("npFeatureAction").toString() == QLatin1String("Git"));
    int keyed = 0;
    for (QAction *a : mw.findChildren<QAction *>())
        keyed += a->property("npFeatureAction").toString() == QLatin1String("Git");
    check("exactly one action has the \"Git\" key (the toolbar button opens the Git tool)",
          keyed == 1, QString::number(keyed));
    check("shortcut is Ctrl+Alt+G", gitAct->shortcut() == QKeySequence("Ctrl+Alt+G"));
    if (auto *fx = mw.findChild<FileExplorer *>())
        fx->setRoot(repo);
    gitAct->trigger();
    pump(100);
    auto *tabs = mw.findChild<TabManager *>();
    g_tool = tabs ? qobject_cast<GitToolWidget *>(tabs->currentWidget()) : nullptr;
    check("a Git tab is current", g_tool != nullptr);
    if (!g_tool)
        return 1;
    QStringList confirmed;
    g_tool->setConfirmHook([&confirmed](const QString &title, const QString &, const QString &,
                                        bool, std::function<void(bool)> done) {
        confirmed << title;
        done(true);
    });
    QList<QUrl> opened;
    g_tool->setOpenUrlHook([&opened](const QUrl &u) { opened << u; });
    check("the tool opens the repository",
          waitFor([]() { return g_tool->engine() != nullptr; }));
    settle();
    gitAct->trigger();
    pump(50);
    int gitTabs = 0;
    for (int i = 0; i < tabs->count(); ++i)
        gitTabs += qobject_cast<GitToolWidget *>(tabs->widget(i)) != nullptr;
    check("triggering again focuses the same tab", gitTabs == 1, QString::number(gitTabs));
    GitEngine *eng = g_tool->engine();
    if (!eng)
        return 1;
    GitEngine *shared = nullptr;
    GitEngineRegistry::instance()->engineFor(repo, [&shared](GitEngine *e, const QString &) {
        shared = e;
    });
    waitFor([&shared]() { return shared != nullptr; });
    check("the tool uses the registry's shared engine", shared == eng);

    std::printf("== the tool is named Tahni; git is the program it runs ==\n");
    {
        // "Git" is a trademark: the tool is Tahni wherever it is named, and
        // "git" stays where the version-control program itself is meant.
        const QString title = tabs->tabText(tabs->indexOf(g_tool));
        check("the tab is \"Tahni · <repo>\"", title == QString("Tahni \u00B7 my project"), title);
        check("Tools > Tahni", gitAct->text() == QLatin1String("Tahni"), gitAct->text());
        check("whoever looks for git finds Tahni (its tips say git)",
              gitAct->statusTip().contains("git", Qt::CaseInsensitive) &&
                  gitAct->toolTip().contains("git", Qt::CaseInsensitive),
              gitAct->statusTip() + " | " + gitAct->toolTip());
        QToolButton *tb = nullptr;
        for (QToolButton *b : mw.findChildren<QToolButton *>(QStringLiteral("featureShortcutButton")))
            if (b->text() == QLatin1String("Tahni") || b->text() == QLatin1String("Git"))
                tb = b;
        check("the icon row's button reads Tahni", tb && tb->text() == QLatin1String("Tahni"),
              tb ? tb->text() : QString("(none)"));
        check("and its tooltip says git", tb && tb->toolTip().contains("git", Qt::CaseInsensitive),
              tb ? tb->toolTip() : QString());
        bool statusNamed = false;
        QStringList shown;
        if (auto *sb = mw.findChild<NppStatusBar *>())
            for (QLabel *l : sb->findChildren<QLabel *>())
                if (l->isVisible()) {
                    shown << l->text().trimmed();
                    statusNamed = statusNamed || l->text().trimmed() == title;
                }
        check("the status bar names the tab", statusNamed, shown.join(" | "));
        QStringList old;
        for (QAction *a : mw.findChildren<QAction *>())
            if (a->text() == QLatin1String("Git") || a->statusTip().startsWith("Opens Git") ||
                a->toolTip().startsWith("Open Git"))
                old << "action: " + a->text();
        for (int i = 0; i < tabs->count(); ++i)
            if (qobject_cast<GitToolWidget *>(tabs->widget(i)) && tabs->tabText(i).startsWith("Git"))
                old << "tab: " + tabs->tabText(i);
        for (QToolButton *b : mw.findChildren<QToolButton *>(QStringLiteral("featureShortcutButton")))
            if (b->text() == QLatin1String("Git") || b->toolTip().startsWith("Open Git"))
                old << "button: " + b->text();
        check("no surface names the tool Git", old.isEmpty(), old.join(", "));
        bool activityKept = false;
        for (QLabel *l : g_tool->findChildren<QLabel *>())
            activityKept = activityKept || l->text() == QLatin1String("Git activity");
        check("\"Git activity\" (the git commands the buttons ran) keeps git", activityKept);
    }

    {
        const QStringList bad = unexplainedButtons(g_tool);
        check("every button has a tooltip and a name", bad.isEmpty(), bad.join(", "));
    }

    std::printf("== guide: identity ==\n");
    check("guide step 1 starts open", !g_tool->guideStepsDone().contains("1"),
          g_tool->guideStepsDone().join(','));
    child<QLineEdit>("identityName")->setText("Guide User");
    child<QLineEdit>("identityEmail")->setText("guide@example.invalid");
    GitOutcome o = act([]() { child<QPushButton>("identitySave")->click(); });
    check("Save sets the identity", o.ok, o.message);
    check("git config --global has the name",
          git(repo, {"config", "--global", "user.name"}).out == "Guide User");
    waitFor([]() { return g_tool->guideStepsDone().contains("1"); }, 5000);
    check("guide step 1 is ticked", g_tool->guideStepsDone().contains("1"));

    std::printf("== stage and commit ==\n");
    auto *changes = child<QTreeWidget>("changesList");
    check("a.txt is listed as a change",
          changes->topLevelItemCount() == 1 && changes->topLevelItem(0)->text(0) == "a.txt");
    o = act([changes]() { changes->topLevelItem(0)->setCheckState(0, Qt::Checked); });
    check("ticking stages the file", o.ok && git(repo, {"diff", "--cached", "--name-only"}).out == "a.txt",
          o.message);
    child<QPlainTextEdit>("commitMessage")->setPlainText("first version");
    o = act([]() { child<QPushButton>("commitBtn")->click(); });
    check("Commit makes a commit", o.ok && head(repo) == "first version", o.message);
    const QString c1 = rev(repo, "HEAD");
    check("the changes list is empty after the commit",
          waitFor([changes]() { return changes->topLevelItemCount() == 0; }, 5000));
    check("guide step 3 is ticked", g_tool->guideStepsDone().contains("3"));

    put(repo, "a.txt", "one\ntwo\n");
    g_tool->refreshAll();
    settle();
    child<QPlainTextEdit>("commitMessage")->setPlainText("second version");
    o = act([]() { child<QPushButton>("commitBtn")->click(); });
    check("Commit with nothing ticked includes every change", o.ok && head(repo) == "second version",
          o.message + " / " + head(repo));

    std::printf("== Undo from the activity log ==\n");
    QTreeWidgetItem *top = topActivity();
    const GitActivityEntry *topEntry =
        top ? eng->activity().find(top->data(0, Qt::UserRole + 8).toString()) : nullptr;
    check("the newest activity row is the commit, with Undo",
          topEntry && topEntry->action == "commit" &&
              top->text(4) == QApplication::translate("GitToolWidget", "Undo"),
          top ? top->text(1) + " | " + top->text(4) : QString("none"));
    auto *activity = child<QTreeWidget>("activityList");
    activity->setCurrentItem(top);
    auto *undoBtn = child<QPushButton>("undoSelected");
    check("Undo is enabled for it", undoBtn->isEnabled());
    o = act([undoBtn]() { undoBtn->click(); });
    check("Undo puts HEAD back on the first commit", o.ok && rev(repo, "HEAD") == c1,
          o.message);
    check("the undone commit's changes stay ticked (staged)",
          git(repo, {"diff", "--cached", "--name-only"}).out == "a.txt");
    QTreeWidgetItem *undone = nullptr;
    for (int i = 0; i < activity->topLevelItemCount(); ++i)
        if (activity->topLevelItem(i)->text(4) == QApplication::translate("GitToolWidget", "undone"))
            undone = activity->topLevelItem(i);
    check("the commit row now reads undone", undone != nullptr);
    child<QPlainTextEdit>("commitMessage")->setPlainText("second version");
    o = act([]() { child<QPushButton>("commitBtn")->click(); });
    check("commit again", o.ok);

    std::printf("== branches ==\n");
    child<QLineEdit>("newBranchName")->setText("feature");
    o = act([]() { child<QPushButton>("createBranch")->click(); });
    check("Create makes and switches to the branch",
          o.ok && git(repo, {"rev-parse", "--abbrev-ref", "HEAD"}).out == "feature", o.message);
    put(repo, "a.txt", "FEATURE\ntwo\n");
    g_tool->refreshAll();
    settle();
    child<QPlainTextEdit>("commitMessage")->setPlainText("feature edit");
    o = act([]() { child<QPushButton>("commitBtn")->click(); });
    check("commit on feature", o.ok);
    QTreeWidgetItem *mainItem = sidebarItem("main");
    check("main is in the sidebar", mainItem != nullptr);
    if (mainItem) {
        auto *sb = child<QTreeWidget>("gitSidebar");
        o = act([sb, mainItem]() { emit sb->itemClicked(mainItem, 0); });
        check("clicking main checks it out",
              o.ok && git(repo, {"rev-parse", "--abbrev-ref", "HEAD"}).out == "main", o.message);
    }
    put(repo, "a.txt", "MAIN\ntwo\n");
    g_tool->refreshAll();
    settle();
    child<QPlainTextEdit>("commitMessage")->setPlainText("main edit");
    o = act([]() { child<QPushButton>("commitBtn")->click(); });
    check("commit on main", o.ok);

    std::printf("== merge with a conflict ==\n");
    g_tool->showMergeDialog();
    pump(50);
    auto *md = g_tool->findChild<GitMergeDialog *>();
    check("Merge... opens the merge dialog", md != nullptr);
    if (md) {
        const auto items = md->list()->findItems("feature", Qt::MatchExactly);
        if (!items.isEmpty())
            md->list()->setCurrentItem(items.first());
        // Before Merge is pressed, the box lists what feature brings in.
        const QString featureTip = git(repo, {"log", "-1", "--format=%s", "feature"}).out.trimmed();
        waitFor([md]() { return md->previewText().contains("brings in") &&
                                !md->previewText().contains("Looking"); },
                10000);
        check("the merge box lists the commits the branch brings in, before Merge",
              md->previewText().contains("This brings in") &&
                  md->previewText().contains(featureTip.toHtmlEscaped()),
              md->previewText().left(300) + " / want " + featureTip);
        o = act([md]() { md->findChild<QPushButton *>("mergeOk")->click(); });
        check("the merge stops on a conflict", !o.ok && o.errorKind == "conflict",
              o.errorKind + ": " + o.message);
    }
    auto *banner = g_tool->findChild<QFrame *>("gitBanner");
    check("the conflict banner shows", banner && banner->isVisible());
    QWidget *row = nullptr;
    for (QWidget *w : g_tool->findChildren<QWidget *>("conflictRow"))
        if (w->property("path").toString() == "a.txt")
            row = w;
    check("a.txt has a conflict row", row != nullptr);
    if (banner) {
        const QStringList bad = unexplainedButtons(banner);
        check("the conflict buttons have tooltips", bad.isEmpty(), bad.join(", "));
    }
    if (row) {
        auto *mine = row->findChild<QPushButton *>("keepMine");
        o = act([mine]() { mine->click(); });
        check("Keep mine resolves it", o.ok && g_tool->status().conflicts().isEmpty(), o.message);
    }
    o = act([]() { child<QPushButton>("continueOperation")->click(); });
    check("Continue finishes the merge",
          o.ok && g_tool->status().state.isEmpty() &&
              git(repo, {"rev-list", "--parents", "-n", "1", "HEAD"}).out.split(' ').size() == 3,
          o.message);
    check("my side was kept", get(repo, "a.txt") == "MAIN\ntwo\n");
    check("the banner is gone", waitFor([banner]() { return !banner->isVisible(); }, 5000));

    // v0.1.142: the SSH key picker (any key name, any folder) and the
    // Unlock SSH key dialog, as the user sees them.
    std::printf("== SSH key picker and passphrase dialog ==\n");
    if (QStandardPaths::findExecutable("ssh-keygen").isEmpty() ||
        !QDir::cleanPath(GitSsh::defaultKeyDir()).startsWith(QDir::cleanPath(base))) {
        // Never write keys into a real ~/.ssh (Windows can ignore $HOME).
        std::printf("  SKIP: no ssh-keygen, or ~/.ssh isn't inside the test folder\n");
    } else {
        const QString sshDir = GitSsh::defaultKeyDir(), elsewhere = base + "/keys elsewhere";
        QDir().mkpath(sshDir);
        QDir().mkpath(elsewhere);
        const auto keygen = [](const QString &path, const QString &pass) {
            QProcess p;
            p.start("ssh-keygen", {"-q", "-t", "ed25519", "-N", pass, "-C", "", "-f", path});
            p.closeWriteChannel();
            return p.waitForFinished(60000) && p.exitStatus() == QProcess::NormalExit &&
                   p.exitCode() == 0;
        };
        const QByteArray secret = "Np-142-picker-pass";
        const QString outside = elsewhere + "/gitlab key";
        check("ssh-keygen made the keys",
              keygen(sshDir + "/id_ed25519", "") && keygen(sshDir + "/work key", secret) &&
                  keygen(outside, secret));
        for (const char *name : {"known_hosts", "config", "authorized_keys"}) {
            QFile f(sshDir + "/" + name);
            f.open(QIODevice::WriteOnly);
            f.write("# not a key, but long enough to look like one at a glance...........\n");
        }

        GitSshKeyPicker picker;
        auto *choice = picker.findChild<QComboBox *>("sshKeyChoice");
        QStringList items;
        for (int i = 0; choice && i < choice->count(); ++i)
            items << choice->itemText(i);
        check("the picker lists every key in ~/.ssh by name, after Let ssh choose",
              items.size() == 3 && choice->itemData(0).toString().isEmpty() &&
                  items.at(1).startsWith("id_ed25519") && items.at(2).startsWith("work key") &&
                  items.at(2).endsWith(QApplication::translate("GitSshKeyPicker", "passphrase")),
              items.join(" | "));
        check("by default ssh chooses, and Copy public key offers id_ed25519.pub",
              picker.keyPath().isEmpty() &&
                  picker.publicLine() == QString::fromUtf8(get(sshDir, "id_ed25519.pub").trimmed()),
              picker.publicLine());
        const QStringList bad = unexplainedButtons(&picker);
        check("the picker's buttons have tooltips", bad.isEmpty(), bad.join(", "));
#ifndef Q_OS_WIN
        QFile::setPermissions(outside, QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                                           QFileDevice::ReadGroup | QFileDevice::ReadOther);
#endif
        picker.setKeyPath(outside);
        check("a key from another folder is chosen and shown with its path",
              picker.keyPath() == outside && choice->count() == 4 &&
                  choice->currentText().startsWith(QDir::toNativeSeparators(outside)),
              choice->currentText());
#ifndef Q_OS_WIN
        auto *fix = picker.findChild<QPushButton *>("sshKeyMakePrivate");
        check("a key file others can read offers Make it private", fix && fix->isVisibleTo(&picker));
        if (fix)
            fix->click();
        check("Make it private leaves it readable by me only",
              QFile::permissions(outside) == (QFileDevice::ReadOwner | QFileDevice::WriteOwner |
                                              QFileDevice::ReadUser | QFileDevice::WriteUser) &&
                  fix && !fix->isVisibleTo(&picker),
              QString::number(int(QFile::permissions(outside)), 16));
#endif

        // The dialog ssh's passphrase prompt opens.
        struct Reply {
            int calls = 0;
            bool ok = false, remember = false;
            QByteArray secret;
        };
        // shared_ptr: a dialog left open by a failed check outlives this block.
        const auto openDialog = [&](const std::shared_ptr<Reply> &r) {
            auto prompt = std::make_shared<GitAskpassPrompt>();
            prompt->request.keyPath = outside;
            prompt->request.purpose = "Fetch from origin";
            prompt->m_reply = [r](bool ok, const QByteArray &s, bool remember) {
                ++r->calls;
                r->ok = ok;
                r->secret = s;
                r->remember = remember;
            };
            auto *d = new GitPassphraseDialog(&mw, prompt);
            d->setAttribute(Qt::WA_DeleteOnClose);
            d->open();
            pump(50);
            return QPointer<GitPassphraseDialog>(d);
        };
        const auto r1 = std::make_shared<Reply>();
        QPointer<GitPassphraseDialog> d = openDialog(r1);
        check("the dialog names the key", d && d->findChild<QLabel *>("passphraseKey")->text().contains(
                                                    QDir::toNativeSeparators(outside)));
        if (d) {
            const QStringList badD = unexplainedButtons(d);
            check("the dialog's buttons have tooltips", badD.isEmpty(), badD.join(", "));
            check("Remember is offered and on", d->findChild<QCheckBox *>("passphraseRemember") &&
                                                    d->findChild<QCheckBox *>("passphraseRemember")
                                                        ->isChecked());
            d->findChild<QLineEdit *>("passphraseValue")->setText("not the passphrase");
            d->findChild<QPushButton *>("passphraseOk")->click();
            pump(50);
            check("a wrong passphrase is caught in the dialog and nothing reaches ssh",
                  d && d->isVisible() && r1->calls == 0 &&
                      !d->findChild<QLabel *>("passphraseError")->text().isEmpty());
        }
        if (d) {
            d->findChild<QLineEdit *>("passphraseValue")->setText(QString::fromUtf8(secret));
            d->findChild<QPushButton *>("passphraseOk")->click();
            pump(50);
        }
        check("the right passphrase goes to ssh once, to remember, and the dialog closes",
              r1->calls == 1 && r1->ok && r1->secret == secret && r1->remember &&
                  (!d || !d->isVisible()),
              QString("calls %1").arg(r1->calls));
        const auto r2 = std::make_shared<Reply>();
        d = openDialog(r2);
        if (d)
            d->findChild<QPushButton *>("passphraseCancel")->click();
        pump(50);
        check("Cancel refuses, so the connection fails at once",
              r2->calls == 1 && !r2->ok && r2->secret.isEmpty());
    }

    std::printf("== HTTPS sign-in dialog (GitHttpAuthDialog) ==\n");
    {
        struct HttpReply {
            int calls = 0;
            bool ok = false, remember = false, keychain = false;
            QString user;
            QByteArray secret;
        };
        const auto openHttp = [&](const std::shared_ptr<HttpReply> &r, const QString &url,
                                  const QString &host) {
            auto prompt = std::make_shared<GitHttpAuthPrompt>();
            prompt->request.url = url;
            prompt->request.host = host;
            prompt->request.purpose = "Clone from GitLab";
            prompt->m_reply = [r](bool ok, const QString &u, const QByteArray &s, bool rem,
                                  bool kc) {
                ++r->calls;
                r->ok = ok;
                r->user = u;
                r->secret = s;
                r->remember = rem;
                r->keychain = kc;
            };
            auto *d = new GitHttpAuthDialog(&mw, prompt);
            d->setAttribute(Qt::WA_DeleteOnClose);
            d->open();
            pump(50);
            return QPointer<GitHttpAuthDialog>(d);
        };
        const auto r1 = std::make_shared<HttpReply>();
        QPointer<GitHttpAuthDialog> hd = openHttp(r1, "https://gitlab.com", "gitlab.com");
        check("GitHttpAuthDialog opens with host title",
              hd && hd->windowTitle().contains("GitLab"), hd ? hd->windowTitle() : QString());
        if (hd) {
            const QStringList badH = unexplainedButtons(hd);
            check("GitHttpAuthDialog buttons all have tooltips", badH.isEmpty(), badH.join(", "));
            auto *tokPage = hd->findChild<QPushButton *>("httpAuthTokenPage");
            check("GitHttpAuthDialog offers GitLab Access Tokens page link",
                  tokPage && tokPage->toolTip().contains("gitlab.com/-/user_settings/personal_access_tokens"));
            hd->findChild<QPushButton *>("httpAuthOk")->click();
            pump(50);
            check("empty token shows an error and does not send",
                  hd && hd->isVisible() && r1->calls == 0 &&
                      !hd->findChild<QLabel *>("httpAuthError")->text().isEmpty());
            hd->findChild<QLineEdit *>("httpAuthUser")->setText("oauth2");
            hd->findChild<QLineEdit *>("httpAuthToken")->setText("nptok-ui-test-4242");
            hd->findChild<QCheckBox *>("httpAuthSaveKeychain")->setChecked(true);
            hd->findChild<QPushButton *>("httpAuthOk")->click();
            pump(50);
        }
        check("Sign in sends user, token, remember and keychain flags and closes",
              r1->calls == 1 && r1->ok && r1->user == "oauth2" &&
                  r1->secret == "nptok-ui-test-4242" && r1->remember && r1->keychain &&
                  (!hd || !hd->isVisible()));
        const auto r2 = std::make_shared<HttpReply>();
        hd = openHttp(r2, "https://github.com", "github.com");
        if (hd) {
            auto *tokPage = hd->findChild<QPushButton *>("httpAuthTokenPage");
            check("GitHttpAuthDialog offers GitHub Access Tokens page link",
                  tokPage && tokPage->toolTip().contains("github.com/settings/tokens"));
            hd->findChild<QPushButton *>("httpAuthCancel")->click();
        }
        pump(50);
        check("Cancel in GitHttpAuthDialog refuses", r2->calls == 1 && !r2->ok && r2->secret.isEmpty());
    }

    std::printf("== end-to-end Clone & Connect dialogs with HTTPS access token ==\n");
    {
        QString python = QStandardPaths::findExecutable("python3");
        if (python.isEmpty())
            python = QStandardPaths::findExecutable("python");
        const QString execPath = git(repo, {"--exec-path"}).out;
        QString backend = execPath + "/git-http-backend";
#ifdef Q_OS_WIN
        backend += ".exe";
#endif
        if (!python.isEmpty() && QFileInfo(backend).isFile()) {
            const QString srvDir = base + "/http_ui_srv";
            QDir().mkpath(srvDir);
            git(base, {"clone", "-q", "--bare", server, srvDir + "/demo.git"});
            const QString token = "NpUiToken-77441199";
            const QString pyPath = base + "/http_ui_srv.py";
            {
                QFile pf(pyPath);
                pf.open(QIODevice::WriteOnly | QIODevice::Truncate);
                pf.write(
                    "import base64, http.server, os, subprocess, sys\n"
                    "root, portfile, user, tok, backend = sys.argv[1:6]\n"
                    "want = 'Basic ' + base64.b64encode((user + ':' + tok).encode()).decode()\n"
                    "class H(http.server.BaseHTTPRequestHandler):\n"
                    "    protocol_version = 'HTTP/1.1'\n"
                    "    def log_message(self, *a): pass\n"
                    "    def body(self):\n"
                    "        if self.headers.get('Transfer-Encoding','').lower()=='chunked':\n"
                    "            out=b''\n"
                    "            while True:\n"
                    "                n=int(self.rfile.readline().strip().split(b';')[0],16)\n"
                    "                if n==0:\n"
                    "                    while self.rfile.readline() not in (b'\\r\\n',b'\\n',b''): pass\n"
                    "                    return out\n"
                    "                out+=self.rfile.read(n); self.rfile.readline()\n"
                    "        n=int(self.headers.get('Content-Length') or 0)\n"
                    "        return self.rfile.read(n) if n else b''\n"
                    "    def reply(self, code, headers=(), data=b''):\n"
                    "        self.send_response(code)\n"
                    "        for k,v in headers: self.send_header(k,v)\n"
                    "        self.send_header('Content-Length', str(len(data)))\n"
                    "        self.end_headers(); self.wfile.write(data)\n"
                    "    def go(self):\n"
                    "        path, _, query = self.path.partition('?')\n"
                    "        data = self.body()\n"
                    "        if not path.startswith('/locked/'): return self.reply(404)\n"
                    "        if self.headers.get('Authorization','') != want:\n"
                    "            return self.reply(401, [('WWW-Authenticate','Basic realm=\"ui\"')])\n"
                    "        path = path[len('/locked'):]\n"
                    "        env = dict(os.environ)\n"
                    "        env.update({'GIT_PROJECT_ROOT':root,'GIT_HTTP_EXPORT_ALL':'1','PATH_INFO':path,\n"
                    "                    'QUERY_STRING':query,'REQUEST_METHOD':self.command,\n"
                    "                    'CONTENT_TYPE':self.headers.get('Content-Type',''),\n"
                    "                    'CONTENT_LENGTH':str(len(data)),'REMOTE_USER':user,'REMOTE_ADDR':'127.0.0.1'})\n"
                    "        p = subprocess.run([backend], input=data, env=env, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)\n"
                    "        out = p.stdout\n"
                    "        sep, skip = out.find(b'\\r\\n\\r\\n'), 4\n"
                    "        if sep < 0: sep, skip = out.find(b'\\n\\n'), 2\n"
                    "        head, rest = out[:sep], out[sep+skip:]\n"
                    "        code, hdrs = 200, []\n"
                    "        for line in head.decode('latin-1').splitlines():\n"
                    "            k, _, v = line.partition(':')\n"
                    "            if k.lower()=='status': code = int(v.strip().split()[0])\n"
                    "            elif k and k.lower()!='content-length': hdrs.append((k, v.strip()))\n"
                    "        self.reply(code, hdrs, rest)\n"
                    "    do_GET = do_POST = go\n"
                    "class S(http.server.ThreadingHTTPServer): daemon_threads = True\n"
                    "s = S(('127.0.0.1', 0), H)\n"
                    "with open(portfile + '.tmp', 'w') as f: f.write(str(s.server_address[1]))\n"
                    "os.replace(portfile + '.tmp', portfile)\n"
                    "s.serve_forever()\n");
            }
            const QString portFile = base + "/http_ui_port";
            QProcess srv;
            srv.start(python, {"-I", pyPath, srvDir, portFile, "oauth2", token, backend});
            const bool up = waitFor([&]() { return QFileInfo::exists(portFile); }, 20000);
            check("UI auth HTTP server starts", up);
            if (up) {
                QFile pf(portFile);
                pf.open(QIODevice::ReadOnly);
                const QString httpUrl = "http://127.0.0.1:" + QString::fromUtf8(pf.readAll()).trimmed() +
                                        "/locked/demo.git";
                GitAskpass::enable(QCoreApplication::applicationFilePath());
                GitHttpAuthDialog::install();
                GitAskpass::forgetAll();

                // 1. Clone dialog: Test connection + Clone with access token.
                const QString cloneDest = base + "/ui_token_clone";
                g_tool->showCloneDialog();
                pump(50);
                auto *cl = g_tool->findChild<GitConnectDialog *>("gitCloneDialog");
                check("Clone dialog opens for HTTPS token test", cl != nullptr);
                if (cl) {
                    cl->findChild<QLineEdit *>("remoteUrl")->setText(httpUrl);
                    cl->setHttpUser("oauth2");
                    cl->setAccessToken(token);
                    cl->findChild<QLineEdit *>("cloneTarget")->setText(cloneDest);
                    cl->findChild<QPushButton *>("testConnection")->click();
                    const bool tested = waitFor(
                        [cl]() {
                            auto *res = cl->findChild<QLabel *>("connectResult");
                            return res && res->isVisible() && res->text().contains("Connected");
                        },
                        15000);
                    check("Clone dialog Test connection succeeds with access token", tested,
                          cl->findChild<QLabel *>("connectResult")->text());
                    GitOutcome co = act([cl]() { cl->findChild<QPushButton *>("connectOk")->click(); });
                    check("Clone dialog clones private HTTP repo with access token",
                          co.ok && QFileInfo::exists(cloneDest + "/.git"), co.message);
                    const QString cfgUrl = git(cloneDest, {"remote", "get-url", "origin"}).out;
                    check("Cloned remote URL never contains the access token",
                          !cfgUrl.contains(token) && cfgUrl.contains("/locked/demo.git"), cfgUrl);
                }
                // Switch Tahni back to the original test repo.
                g_tool->openFolder(repo);
                waitFor([&]() {
                    return g_tool->engine() &&
                           QDir::cleanPath(g_tool->engine()->root()) == QDir::cleanPath(repo);
                }, 10000);
                settle();

                // 2. Connect dialog: Test connection + Add remote with token, then Fetch.
                GitAskpass::forgetAll();
                g_tool->showConnectDialog();
                pump(50);
                auto *cn = g_tool->findChild<GitConnectDialog *>("gitConnectDialog");
                check("Connect dialog opens for HTTPS token test", cn != nullptr);
                if (cn) {
                    cn->findChild<QLineEdit *>("remoteName")->setText("tokremote");
                    cn->findChild<QLineEdit *>("remoteUrl")->setText(httpUrl);
                    cn->setHttpUser("oauth2");
                    cn->setAccessToken(token);
                    cn->findChild<QPushButton *>("testConnection")->click();
                    const bool tested = waitFor(
                        [cn]() {
                            auto *res = cn->findChild<QLabel *>("connectResult");
                            return res && res->isVisible() && res->text().contains("Connected");
                        },
                        15000);
                    check("Connect dialog Test connection succeeds with access token", tested,
                          cn->findChild<QLabel *>("connectResult")->text());
                    GitOutcome ao = act([cn]() { cn->findChild<QPushButton *>("connectOk")->click(); });
                    check("Connect dialog adds remote with clean URL (no token)",
                          ao.ok && !git(repo, {"remote", "get-url", "tokremote"}).out.contains(token),
                          ao.message);
                    // Clean up the extra remote so later test_git_tool sections stay untouched.
                    GitOutcome ro = act([]() { g_tool->engine()->remoteRemove("tokremote", GitSource::Button, [](const GitOutcome &) {}); });
                    Q_UNUSED(ro);
                    waitFor([]() { return git(g_tool->engine()->root(), {"remote"}).out.isEmpty(); }, 5000);
                    settle();
                }
                GitAskpass::forgetAll();
                GitAskpass::disable();
                srv.kill();
                srv.waitForFinished(3000);
            }
        }
    }

    std::printf("== add a remote and publish ==\n");
    g_tool->showConnectDialog();
    pump(50);
    auto *cd = g_tool->findChild<GitConnectDialog *>("gitConnectDialog");
    check("Add remote opens the connect dialog", cd != nullptr);
    if (cd) {
        const QStringList bad = unexplainedButtons(cd);
        check("the connect dialog's buttons have tooltips", bad.isEmpty(), bad.join(", "));
        cd->findChild<QLineEdit *>("remoteUrl")->setText("https://gitlab.com/me/demo.git");
        check("the host is detected live",
              cd->findChild<QLabel *>("hostDetected")->text().contains("GitLab"));
        check("the SSH key page button is for that host",
              cd->findChild<QPushButton *>("openSshKeyPage")->toolTip().contains("gitlab.com"));
        check("the Access Tokens page button is for GitLab",
              cd->findChild<QPushButton *>("openTokenPage") &&
                  cd->findChild<QPushButton *>("openTokenPage")
                      ->toolTip()
                      .contains("gitlab.com/-/user_settings/personal_access_tokens"));
        cd->findChild<QLineEdit *>("remoteUrl")->setText("https://github.com/me/demo.git");
        check("the Access Tokens page button switches to GitHub",
              cd->findChild<QPushButton *>("openTokenPage")
                  ->toolTip()
                  .contains("github.com/settings/tokens"));
        cd->setAccessToken("nptok-should-never-enter-url");
        check("access token never enters effectiveUrl()",
              !cd->effectiveUrl().contains("nptok-should-never-enter-url") &&
                  cd->httpAuth().secret == "nptok-should-never-enter-url");
        cd->setAccessToken(QString());
        cd->findChild<QLineEdit *>("remoteUrl")->setText(server);
        check("a local folder needs no sign-in",
              !cd->findChild<QWidget *>("protoHttps")->isEnabled());
        o = act([cd]() { cd->findChild<QPushButton *>("connectOk")->click(); });
        check("Connect adds the remote",
              o.ok && git(repo, {"remote", "get-url", "origin"}).out == server, o.message);
    }
    check("the remote shows in the sidebar", waitFor([]() { return sidebarItem("origin"); }, 5000));
    auto *pushBtn = child<QPushButton>("pushBtn");
    check("Push reads Publish branch while main has no upstream",
          pushBtn->text() == QApplication::translate("GitToolWidget", "Publish branch"),
          pushBtn->text());
    o = act([pushBtn]() { pushBtn->click(); });
    check("Publish uploads main", o.ok && rev(server, "refs/heads/main") == rev(repo, "HEAD"),
          o.message);
    check("main now has an upstream", g_tool->status().upstream == "origin/main",
          g_tool->status().upstream);
    check("guide steps 2 and 4 are ticked",
          g_tool->guideStepsDone().contains("2") && g_tool->guideStepsDone().contains("4"),
          g_tool->guideStepsDone().join(','));
    {
        // Every step done folds the guide away; the Guide button must still
        // bring it back on the first press.
        auto *guideBtn = child<QPushButton>("guideBtn");
        auto *guideBox = child<QWidget>("gitInfo");
        g_tool->refreshAll();
        settle();
        check("with every step done and no choice saved, the guide folds away",
              !QSettings().contains("GitTool/guideHidden") && !guideBox->isVisible() &&
                  !guideBtn->isChecked(),
              g_tool->guideStepsDone().join(','));
        guideBtn->click();
        pump();
        check("one press on Guide shows the guide", guideBox->isVisible() && guideBtn->isChecked(),
              QString("visible %1, checked %2")
                  .arg(guideBox->isVisible())
                  .arg(guideBtn->isChecked()));
        g_tool->refreshAll();
        settle();
        check("and it stays after a refresh", guideBox->isVisible());
        guideBtn->click();
        pump();
        check("one more press hides it", !guideBox->isVisible() && !guideBtn->isChecked());
    }

    std::printf("== publish and delete a branch on the server ==\n");
    QTreeWidgetItem *feat = sidebarItem("feature");
    auto *sb = child<QTreeWidget>("gitSidebar");
    if (feat) {
        const QPoint p = sb->visualItemRect(feat).center();
        Completed spy;
        const bool hit = contextMenu(sb, p, QApplication::translate("GitToolWidget", "Publish to %1")
                                                .arg("origin"));
        check("feature's menu has Publish", hit);
        waitFor([&spy]() { return spy.count() >= 1; }, 60000);
        settle();
        check("feature is on the server", !rev(server, "refs/heads/feature").isEmpty());
    }
    g_tool->refreshAll();
    settle();
    QTreeWidgetItem *remoteFeat = nullptr;
    if (QTreeWidgetItem *origin = sidebarItem("origin"))
        for (int i = 0; i < origin->childCount(); ++i)
            if (origin->child(i)->text(0) == "feature")
                remoteFeat = origin->child(i);
    check("origin/feature is listed under origin", remoteFeat != nullptr);
    if (remoteFeat) {
        sb->scrollToItem(remoteFeat);
        const QPoint p = sb->visualItemRect(remoteFeat).center();
        Completed spy;
        confirmed.clear();
        const bool hit = contextMenu(sb, p, QApplication::translate("GitToolWidget",
                                                                    "Delete on server..."));
        check("its menu has Delete on server", hit);
        waitFor([&spy]() { return spy.count() >= 1; }, 60000);
        settle();
        check("Delete on server asked first", confirmed.size() == 1, confirmed.join(','));
        check("feature is gone from the server", rev(server, "refs/heads/feature").isEmpty());
    }

    std::printf("== push new commits ==\n");
    put(repo, "p.txt", "p\n");
    g_tool->refreshAll();
    settle();
    {
        // Looking at an older commit while committing: History moves to the new one.
        auto *hv = child<QTreeView>("historyView");
        waitFor([hv]() { return hv->model()->rowCount() >= 2; }, 10000);
        hv->setCurrentIndex(hv->model()->index(1, GitHistoryModel::ColSubject));
        settle();
        check("an older commit is shown (precondition)",
              child<QLabel>("detailsSubject")->text() != "pushed one" &&
                  hv->currentIndex().row() == 1,
              child<QLabel>("detailsSubject")->text());
    }
    child<QPlainTextEdit>("commitMessage")->setPlainText("pushed one");
    act([]() { child<QPushButton>("commitBtn")->click(); });
    {
        auto *hv = child<QTreeView>("historyView");
        waitFor([]() { return child<QLabel>("detailsSubject")->text() == "pushed one"; }, 5000);
        const QModelIndex cur = hv->currentIndex();
        check("after Commit, History selects the new commit and shows it",
              cur.isValid() && cur.row() == 0 &&
                  cur.data(GitHistoryModel::OidRole).toString() == rev(repo, "HEAD") &&
                  child<QLabel>("detailsSubject")->text() == "pushed one",
              QString("row %1, details \"%2\"")
                  .arg(cur.row())
                  .arg(child<QLabel>("detailsSubject")->text()));
    }
    check("Push reads Push (Upload) once main has an upstream",
          pushBtn->text() == QApplication::translate("GitToolWidget", "Push (Upload)"),
          pushBtn->text());
    o = act([pushBtn]() { pushBtn->click(); });
    check("Push uploads the new commit", o.ok && rev(server, "refs/heads/main") == rev(repo, "HEAD"),
          o.message);
    std::printf("== push undo offers a choice ==\n");
    top = topActivity();
    if (top && eng->activity().find(top->data(0, Qt::UserRole + 8).toString())) {
        g_tool->undoEntry(top->data(0, Qt::UserRole + 8).toString());
        pump(50);
        auto *ud = g_tool->findChild<GitUndoDialog *>();
        check("Undo of a push opens the two-option dialog", ud != nullptr);
        if (ud) {
            check("both options are offered",
                  ud->findChild<QRadioButton *>("undoOption_revert") &&
                      ud->findChild<QRadioButton *>("undoOption_force_back"));
            auto *ok = ud->findChild<QPushButton *>("undoOk");
            check("Undo is off until its word is typed", !ok->isEnabled());
            auto *word = ud->findChild<QLineEdit *>("undoType");
            check("the dialog has a box for the word", word != nullptr);
            if (word) {
                word->setText("und");
                check("a part of the word isn't enough", !ok->isEnabled());
                word->setText("  UNDO ");
                check("the word in any case, spaces around it, is", ok->isEnabled());
            }
            ud->typeWord();
            ud->choose("force_back");
            check("moving the server back needs \"I understand\"", !ok->isEnabled());
            ud->setUnderstood(true);
            check("... and then can go ahead", ok->isEnabled());
            ud->setUnderstood(false);
            ud->choose("revert");
            check("the safe option (Revert and push) needs no extra tick", ok->isEnabled());
            ud->reject();
            pump(30);
        }
    }

    std::printf("== a language switch measures the History headings again ==\n");
    {
        // The headings come from the model; the heading row keeps the height
        // it measured until it is told they changed. After Korean, Hindi
        // kept Korean's height and the guide fitted unlike a fresh start
        // (test_i18n_live_switch on macOS). Two-line headings stand in for
        // a taller script: the row must measure what a new one measures.
        class TwoLineHeadings : public QTranslator {
          public:
            bool isEmpty() const override { return false; }
            QString translate(const char *ctx, const char *source, const char *, int) const override {
                if (qstrcmp(ctx, "GitHistoryModel") == 0 && qstrcmp(source, "Message") == 0)
                    return QStringLiteral("Message\nsecond line");
                return QString();
            }
        };
        auto *hv = child<QTreeView>("historyView");
        auto freshHeight = [hv]() { // a new heading row, styled as History's
            auto *fresh = new QHeaderView(Qt::Horizontal, hv);
            fresh->setModel(hv->model());
            fresh->ensurePolished();
            const int h = fresh->sizeHint().height();
            delete fresh;
            return h;
        };
        const int before = hv->header()->sizeHint().height();
        check("History's heading row measures like a new one before the switch",
              before == freshHeight(), QString("%1 vs %2").arg(before).arg(freshHeight()));
        TwoLineHeadings two;
        QCoreApplication::installTranslator(&two);
        pump(60);
        const int tall = freshHeight();
        check("two-line headings are taller (the check below means something)", tall > before,
              QString("%1 vs %2").arg(tall).arg(before));
        check("after a language switch the heading row measures the new headings",
              hv->header()->sizeHint().height() == tall,
              QString("%1, a new row %2").arg(hv->header()->sizeHint().height()).arg(tall));
        QCoreApplication::removeTranslator(&two);
        pump(60);
        check("switched back, the heading row is as tall as before",
              hv->header()->sizeHint().height() == before,
              QString("%1 vs %2").arg(hv->header()->sizeHint().height()).arg(before));
    }

    std::printf("== a button waiting for its word looks off ==\n");
    {
        // Pressing a red Delete that ignores the click reads as broken: until
        // the word is typed it must look like a button that's off.
        auto *cd = new GitConfirmDialog(g_tool, "Delete branch", "Delete the branch x?", "Delete",
                                        true);
        cd->show();
        pump(40);
        auto *ok = cd->findChild<QPushButton *>("confirmOk");
        check("the confirmation has its Delete button", ok != nullptr);
        if (!ok)
            return 1;
        auto fill = [ok]() {
            const QImage im = ok->grab().toImage();
            return QColor(im.pixel(qMin(6, im.width() - 1), im.height() / 2));
        };
        const QColor off = fill();
        cd->typeWord();
        pump(20);
        const QColor on = fill();
        const int apart = qAbs(off.red() - on.red()) + qAbs(off.green() - on.green()) +
                          qAbs(off.blue() - on.blue());
        check("Delete is off until the word is typed, and then on", ok && on.isValid() && ok->isEnabled());
        check("... and looks off: its colour changes when it turns on", apart > 60,
              QString("off %1, on %2").arg(off.name(), on.name()));
        cd->reject();
        cd->deleteLater();
        pump(20);
    }

    std::printf("== Trust this server? ==\n");
    {
        GitSsh::HostScan sc;
        sc.host = "gitlab.com";
        sc.keys.append({"ssh-ed25519", "AAAA", "SHA256:eUXGGm1YGsMAS7vkcx6JOJdOGHPem5gQp4taiCfCLB8"});
        GitSsh::checkPublished(&sc);
        GitTrustHostDialog match(g_tool, sc);
        auto *ok = match.findChild<QPushButton *>("trustOk");
        auto *verdict = match.findChild<QLabel *>("trustVerdict");
        check("a key that matches the published one can be trusted, and the dialog says so",
              ok && ok->isEnabled() && verdict && verdict->text().contains("GitLab.com"),
              verdict ? verdict->text() : QString());
        auto *fp = match.findChild<QLabel *>("trustFingerprint");
        check("the fingerprint is shown and can be selected",
              fp && fp->text().contains("SHA256:eUXGGm1Y") &&
                  (fp->textInteractionFlags() & Qt::TextSelectableByMouse));
        check("every button in it has a tooltip",
              ok && !ok->toolTip().isEmpty() &&
                  !match.findChild<QPushButton *>("trustCancel")->toolTip().isEmpty());
        sc.keys.first().fingerprint = "SHA256:somethingelse";
        GitSsh::checkPublished(&sc);
        GitTrustHostDialog wrong(g_tool, sc);
        check("a key that is not the published one cannot be trusted",
              !wrong.findChild<QPushButton *>("trustOk")->isEnabled() && !wrong.canTrust());
        GitSsh::HostScan priv;
        priv.host = "git.example.internal";
        priv.port = 2222;
        priv.keys.append({"ssh-ed25519", "AAAA", "SHA256:abc"});
        GitSsh::checkPublished(&priv);
        GitTrustHostDialog own(g_tool, priv);
        check("a private server can be trusted after comparing, and its port is named",
              own.canTrust() && own.findChild<QLabel *>("trustIntro")->text().contains("2222"));
        GitSsh::HostScan none;
        none.host = "gone.example";
        none.error = "The server didn't answer with an SSH key.";
        GitTrustHostDialog failed(g_tool, none);
        check("no key read: nothing to trust, and the terminal way is given",
              !failed.canTrust() &&
                  failed.findChild<QLabel *>("trustVerdict")->text().contains("ssh -T"));
    }

    std::printf("== rewrite: squash and its Undo ==\n");
    auto *hist = child<QTreeView>("historyView");
    auto *model = qobject_cast<GitHistoryModel *>(hist->model());
    put(repo, "b.txt", "b1\n");
    g_tool->refreshAll();
    settle();
    child<QPlainTextEdit>("commitMessage")->setPlainText("squash me 1");
    act([]() { child<QPushButton>("commitBtn")->click(); });
    put(repo, "b.txt", "b1\nb2\n");
    g_tool->refreshAll();
    settle();
    child<QPlainTextEdit>("commitMessage")->setPlainText("squash me 2");
    act([]() { child<QPushButton>("commitBtn")->click(); });
    const QString s1 = rev(repo, "HEAD~1"), s2 = rev(repo, "HEAD");
    const QString base1 = rev(repo, "HEAD~2");
    const int countBefore = git(repo, {"rev-list", "--count", "HEAD"}).out.toInt();
    check("the history shows both new commits",
          waitFor([model, s1, s2]() { return model->rowOf(s1) >= 0 && model->rowOf(s2) >= 0; },
                  10000));
    hist->selectionModel()->clearSelection();
    hist->selectionModel()->select(model->index(model->rowOf(s1), 0),
                                   QItemSelectionModel::Select | QItemSelectionModel::Rows);
    hist->selectionModel()->select(model->index(model->rowOf(s2), 0),
                                   QItemSelectionModel::Select | QItemSelectionModel::Rows);
    child<QPushButton>("rewriteSquash")->click();
    pump(50);
    auto *rd = g_tool->findChild<GitRewriteDialog *>();
    check("Squash... opens the rewrite dialog with a preview", rd != nullptr);
    if (rd) {
        const QStringList preview = rd->previewLines();
        check("the preview shows one commit for the two (plus the unchanged base)",
              preview.size() == 2 && preview.first().startsWith("squash me 1"),
              preview.join(" | "));
        o = act([rd]() { rd->findChild<QPushButton *>("rewriteRun")->click(); });
        check("the squash runs", o.ok, o.message);
        check("one commit fewer, same files",
              git(repo, {"rev-list", "--count", "HEAD"}).out.toInt() == countBefore - 1 &&
                  rev(repo, "HEAD~1") == base1 && get(repo, "b.txt") == "b1\nb2\n");
    }
    top = topActivity();
    check("the rewrite is one Undo-able row", top && top->text(4) ==
                                                         QApplication::translate("GitToolWidget",
                                                                                 "Undo"));
    if (top) {
        o = act([top]() { g_tool->undoEntry(top->data(0, Qt::UserRole + 8).toString()); });
        check("Undo brings both commits back", o.ok && rev(repo, "HEAD") == s2, o.message);
    }
    // A pushed commit: the dialog warns and offers Revert instead of running.
    g_tool->refreshAll();
    settle();
    waitFor([model, base1]() { return model->rowOf(base1) >= 0; }, 10000);
    hist->selectionModel()->clearSelection();
    hist->selectionModel()->select(model->index(model->rowOf(base1), 0),
                                   QItemSelectionModel::Select | QItemSelectionModel::Rows);
    child<QPushButton>("rewriteDrop")->click();
    pump(50);
    rd = nullptr;
    for (auto *d : g_tool->findChildren<GitRewriteDialog *>())
        if (d->isVisible())
            rd = d;
    if (rd) {
        o = act([rd]() { rd->findChild<QPushButton *>("rewriteRun")->click(); });
        check("dropping a pushed commit asks first instead of rewriting",
              o.errorKind == "needs_confirm" && rev(repo, "HEAD") == s2, o.errorKind);
        check("... with the warning and the force box",
              rd->findChild<QLabel *>("rewriteWarning")->isVisible() &&
                  rd->findChild<QCheckBox *>("rewriteForce")->isVisible());
        check("... and Revert instead offered",
              rd->findChild<QPushButton *>("rewriteRevert")->isVisible());
        rd->reject();
        pump(30);
    } else {
        check("Drop... opens the rewrite dialog", false, g_tool->lastMessage());
    }

    std::printf("== Word / Excel compare ==\n");
    put(repo, "book.xlsx", xlsxWith("before-value"));
    g_tool->refreshAll();
    settle();
    child<QPlainTextEdit>("commitMessage")->setPlainText("add book");
    act([]() { child<QPushButton>("commitBtn")->click(); });
    put(repo, "book.xlsx", xlsxWith("after-value"));
    g_tool->refreshAll();
    settle();
    child<QPlainTextEdit>("commitMessage")->setPlainText("edit book");
    act([]() { child<QPushButton>("commitBtn")->click(); });
    const QString bookOid = rev(repo, "HEAD");
    waitFor([model, bookOid]() { return model->rowOf(bookOid) >= 0; }, 10000);
    hist->setCurrentIndex(model->index(model->rowOf(bookOid), GitHistoryModel::ColSubject));
    auto *files = child<QTreeWidget>("detailsFiles");
    check("the commit's files are listed",
          waitFor([files]() {
              return files->topLevelItemCount() == 1 &&
                     files->topLevelItem(0)->text(1) == "book.xlsx";
          }, 10000));
    if (files->topLevelItemCount() == 1) {
        QSignalSpy shown(g_tool, &GitToolWidget::officeDiffShown);
        emit files->itemClicked(files->topLevelItem(0), 1);
        waitFor([&shown]() { return shown.count() >= 1; }, 30000);
        const QString text = child<QTextBrowser>("diffView")->toPlainText();
        check("an Office file opens in the tool, not as a text diff",
              tabs->currentWidget() == g_tool);
        check("the .xlsx diff shows cell A1 with the old and new values",
              text.contains("A1") && text.contains("before-value") && text.contains("after-value"),
              text.left(600));
        child<QPushButton>("diffBack")->click();
    }

    std::printf("== terminal and MCP actions show up ==\n");
    git(repo, {"tag", "from-terminal"});
    auto *term = g_tool->findChild<TerminalWidget *>("gitTerminal");
    check("the tool has its own terminal", term != nullptr);
    if (term) {
        QSignalSpy spy(eng, &GitEngine::activityChanged);
        emit term->commandFinished("git tag from-terminal", 0, QString());
        waitFor([&spy]() { return spy.count() >= 1; }, 10000);
        settle();
        top = topActivity();
        check("a terminal git command lands in the activity log",
              top && top->text(2) == QApplication::translate("GitToolWidget", "terminal"),
              top ? top->text(1) + " | " + top->text(2) : QString());
    }
    put(repo, "mcp.txt", "x\n");
    {
        QSignalSpy spy(eng, &GitEngine::activityChanged);
        eng->stageAll(GitSource::Mcp, [](const GitOutcome &) {});
        waitFor([&spy]() { return spy.count() >= 1; }, 10000);
        settle();
        top = topActivity();
        check("an MCP action appears live", top && top->text(2) == "MCP",
              top ? top->text(2) : QString());
    }
    act([]() {
        child<QPlainTextEdit>("commitMessage")->setPlainText("mcp file");
        child<QPushButton>("commitBtn")->click();
    });

    std::printf("== Simple mode: save and restore a version ==\n");
    g_tool->setMode(GitToolWidget::Simple);
    pump(30);
    auto *timeline = child<QListView>("versionsTimeline");
    check("Simple mode shows the versions page", timeline && timeline->isVisible());
    put(repo, "a.txt", "simple v1\n");
    g_tool->refreshAll();
    settle();
    child<QLineEdit>("versionNote")->setText("v1");
    o = act([]() { child<QPushButton>("saveVersion")->click(); });
    check("Save a version commits everything", o.ok && head(repo) == "v1", o.message);
    const QString v1 = rev(repo, "HEAD");
    put(repo, "a.txt", "simple v2\n");
    g_tool->refreshAll();
    settle();
    child<QLineEdit>("versionNote")->setText("v2");
    act([]() { child<QPushButton>("saveVersion")->click(); });
    const QString v2 = rev(repo, "HEAD");
    auto *tmodel = qobject_cast<GitHistoryModel *>(timeline->model());
    check("v1 is on the timeline",
          waitFor([tmodel, v1]() { return tmodel->rowOf(v1) >= 0; }, 10000));
    timeline->setCurrentIndex(tmodel->index(tmodel->rowOf(v1), GitHistoryModel::ColSubject));
    pump(30);
    confirmed.clear();
    o = act([]() { child<QPushButton>("restoreVersion")->click(); });
    check("Restore this version asks first", confirmed.size() == 1);
    check("Restore brings the old files back", o.ok && get(repo, "a.txt") == "simple v1\n",
          o.message + " / " + get(repo, "a.txt"));
    check("... as a new version on top", rev(repo, "HEAD~1") == v2);
    top = topActivity();
    if (top) {
        o = act([top]() { g_tool->undoEntry(top->data(0, Qt::UserRole + 8).toString()); });
        check("Undo of the restore goes back to v2",
              o.ok && rev(repo, "HEAD") == v2 && get(repo, "a.txt") == "simple v2\n", o.message);
    }

    std::printf("== a plain folder: turn on versions ==\n");
    const QString plain = base + "/plain folder";
    QDir().mkpath(plain);
    put(plain, "notes.txt", "hello\n");
    g_tool->openFolder(plain);
    auto *turnOn = child<QPushButton>("turnOnVersions");
    check("a plain folder offers Turn on versions",
          waitFor([turnOn]() { return turnOn->isVisible(); }, 10000));
    o = act([turnOn]() { turnOn->click(); });
    check("it makes a repository", o.ok && QFileInfo::exists(plain + "/.git"), o.message);
    check("and opens it in Simple mode",
          waitFor([]() { return g_tool->engine() != nullptr; }, 10000) &&
              g_tool->mode() == GitToolWidget::Simple);
    settle();

    // ---- section: guide-plain-folder ----
    std::printf("== the guide on a folder without versions ==\n");
    const QString plain2 = base + "/plain two";
    QDir().mkpath(plain2);
    put(plain2, "notes.txt", "hello\n");
    mw.openFile(plain2 + "/notes.txt");
    pump(50);
    gitAct->trigger();
    pump(50);
    auto *g2 = qobject_cast<GitToolWidget *>(tabs->currentWidget());
    check("a second folder gets its own Git tab", g2 && g2 != g_tool);
    if (!g2)
        return 1;
    auto g2Done = std::make_shared<int>(0);
    QObject::connect(g2, &GitToolWidget::actionCompleted, g2,
                     [g2Done](const GitOutcome &) { ++*g2Done; });
    auto *turnOn2 = g2->findChild<QPushButton *>("turnOnVersions");
    check("it offers Turn on versions",
          waitFor([turnOn2]() { return turnOn2->isVisible(); }, 10000));
    g2->setGuideVisible(true);
    check("step 1 shows the identity git already has",
          waitFor([g2]() { return g2->guideStepsDone().contains("1"); }, 8000),
          g2->guideStepsDone().join(','));
    g2->findChild<QLineEdit *>("identityName")->setText("Plain User");
    g2->findChild<QLineEdit *>("identityEmail")->setText("plain@example.invalid");
    g2->findChild<QPushButton *>("identitySave")->click();
    waitFor([g2Done]() { return *g2Done >= 1; }, 15000);
    check("Save on the guide sets the identity there too",
          git(base, {"config", "--global", "user.name"}).out == "Plain User",
          git(base, {"config", "--global", "user.name"}).out + " / " + g2->lastMessage());
    auto *g2Msg = g2->findChild<QLabel *>("messageLabel");
    g2Msg->clear();
    g2->findChild<QPushButton *>("guideGoCommit")->click();
    pump(50);
    check("Go to changes says what to do first", !g2Msg->text().isEmpty());
    g2Msg->clear();
    g2->findChild<QPushButton *>("guidePush")->click();
    pump(50);
    check("Push on the guide says what to do first", !g2Msg->text().isEmpty());
    // ---- end section ----

    // ---- section: open-right-repo ----
    std::printf("== Tools > Git opens the repository of the file ==\n");
    const QString inner = plain2 + "/inner";
    QDir().mkpath(inner);
    git(inner, {"init", "-q"});
    put(inner, "x.txt", "x\n");
    git(inner, {"add", "-A"});
    git(inner, {"commit", "-q", "-m", "inner one"});
    const QString outer = base + "/outer repo";
    const QString nested = outer + "/nested repo";
    QDir().mkpath(nested);
    git(outer, {"init", "-q"});
    put(outer, "o.txt", "o\n");
    git(nested, {"init", "-q"});
    put(nested, "n.txt", "n\n");
    auto gitTabRoot = [tabs]() {
        auto *g = qobject_cast<GitToolWidget *>(tabs->currentWidget());
        if (!g || !waitFor([g]() { return g->engine() != nullptr; }, 10000))
            return QString();
        return QDir::cleanPath(g->engine()->root());
    };
    mw.openFile(inner + "/x.txt");
    pump(50);
    gitAct->trigger();
    pump(50);
    check("a repo inside a folder with a no-versions Git tab opens that repo",
          gitTabRoot() == QDir::cleanPath(inner), gitTabRoot());
    mw.openFile(outer + "/o.txt");
    pump(50);
    gitAct->trigger();
    pump(50);
    check("the outer repo opens", gitTabRoot() == QDir::cleanPath(outer), gitTabRoot());
    mw.openFile(nested + "/n.txt");
    pump(50);
    gitAct->trigger();
    pump(50);
    check("a repo nested in an open one opens the nested repo, not the outer one",
          gitTabRoot() == QDir::cleanPath(nested), gitTabRoot());
    // ---- end section ----

    // ---- section: unreadable-repo ----
    std::printf("== a repository removed from under the tool ==\n");
    g2->openFolder(inner);
    check("the inner repo opens", waitFor([g2]() { return g2->engine() != nullptr; }, 10000));
    waitFor([g2]() { return g2->engine() && g2->engine()->pendingJobs() == 0; }, 30000);
    pump(100);
    put(inner, "y.txt", "new, not open in the editor\n");
    QDir(inner).rename(".git", ".git-gone");
    {
        QSignalSpy refreshed(g2, &GitToolWidget::refreshed);
        g2->refreshAll();
        waitFor([&refreshed]() { return refreshed.count() >= 1; }, 15000);
        pump(100);
    }
    QString changesTitle;
    for (QLabel *l : g2->findChildren<QLabel *>())
        if (l->text().startsWith(QApplication::translate("GitToolWidget", "Changes")))
            changesTitle = l->text();
    check("it is not shown as \"everything is saved\"",
          !changesTitle.contains(QApplication::translate("GitToolWidget",
                                                         "Changes: none, everything is saved")),
          changesTitle);
    check("an error says the repository can't be read",
          g2->findChild<QLabel *>("messageLabel")->property("kind").toString() == "error" &&
              !g2->lastMessage().isEmpty(),
          g2->lastMessage());
    QDir(inner).rename(".git-gone", ".git");
    g2->refreshAll();
    waitFor([g2]() { return g2->engine() && g2->engine()->pendingJobs() == 0; }, 30000);
    pump(100);
    // ---- end section ----

    // ---- section: commit-typing ----
    std::printf("== Commit runs once and keeps what you type meanwhile ==\n");
    tabs->setCurrentWidget(g_tool);
    g_tool->setMode(GitToolWidget::Full);
    pump(30);
    auto *msgEdit = child<QPlainTextEdit>("commitMessage");
    auto *msgLabel = child<QLabel>("messageLabel");
    put(plain, "notes.txt", "double\n");
    g_tool->refreshAll();
    settle();
    const QString beforeDouble = rev(plain, "HEAD");
    msgEdit->setPlainText("one commit");
    {
        Completed done;
        child<QPushButton>("commitBtn")->click();
        child<QPushButton>("commitBtn")->click(); // a double-click
        waitFor([&done]() { return done.count() >= 1; }, 30000);
        settle();
        pump(300);
        settle();
        check("a double-click on Commit makes one commit",
              rev(plain, "HEAD~1") == beforeDouble && head(plain) == "one commit",
              head(plain));
        check("... and no error after it", msgLabel->property("kind").toString() != "error",
              g_tool->lastMessage());
    }
    put(plain, "notes.txt", "typing\n");
    g_tool->refreshAll();
    settle();
    msgEdit->setPlainText("first idea");
    o = act([msgEdit]() {
        child<QPushButton>("commitBtn")->click();
        msgEdit->setPlainText("second idea, half typed"); // typed while it runs
    });
    check("the commit uses the message it was started with", o.ok && head(plain) == "first idea",
          o.message + " / " + head(plain));
    check("text typed while the commit runs is kept",
          msgEdit->toPlainText() == "second idea, half typed", msgEdit->toPlainText());
    msgEdit->clear();
    auto *branchEdit = child<QLineEdit>("newBranchName");
    branchEdit->setText("typed-one");
    o = act([branchEdit]() {
        g_tool->createBranch(branchEdit->text());
        branchEdit->setText("typed-two");
    });
    check("a branch name typed while Create runs is kept", branchEdit->text() == "typed-two",
          branchEdit->text());
    branchEdit->clear();
    g_tool->setMode(GitToolWidget::Simple);
    pump(30);
    auto *noteEdit = child<QLineEdit>("versionNote");
    put(plain, "notes.txt", "note\n");
    g_tool->refreshAll();
    settle();
    noteEdit->setText("note one");
    o = act([noteEdit]() {
        child<QPushButton>("saveVersion")->click();
        noteEdit->setText("note two");
    });
    check("a version note typed while Save runs is kept",
          o.ok && head(plain) == "note one" && noteEdit->text() == "note two",
          head(plain) + " / " + noteEdit->text());
    noteEdit->clear();
    put(plain, "notes.txt", "double save\n");
    g_tool->refreshAll();
    settle();
    {
        const QString before = rev(plain, "HEAD");
        Completed done;
        child<QPushButton>("saveVersion")->click();
        child<QPushButton>("saveVersion")->click();
        waitFor([&done]() { return done.count() >= 1; }, 30000);
        settle();
        pump(300);
        settle();
        check("a double-click on Save a version saves once, with no error",
              rev(plain, "HEAD~1") == before && msgLabel->property("kind").toString() != "error",
              g_tool->lastMessage());
    }
    // ---- end section ----

    // ---- section: changes-place ----
    std::printf("== the changes list keeps your place ==\n");
    g_tool->setMode(GitToolWidget::Full);
    QDir().mkpath(plain + "/many");
    for (int i = 0; i < 60; ++i)
        put(plain, QString("many/f%1.txt").arg(i, 2, 10, QLatin1Char('0')), "x\n");
    g_tool->refreshAll();
    settle();
    auto *changes2 = child<QTreeWidget>("changesList");
    auto findChange = [changes2](const QString &tail) -> QTreeWidgetItem * {
        for (int i = 0; i < changes2->topLevelItemCount(); ++i)
            if (changes2->topLevelItem(i)->text(0).endsWith(tail))
                return changes2->topLevelItem(i);
        return nullptr;
    };
    QTreeWidgetItem *f50 = findChange("f50.txt");
    check("60 new files are listed", changes2->topLevelItemCount() == 60 && f50,
          QString::number(changes2->topLevelItemCount()));
    if (f50) {
        changes2->setCurrentItem(f50);
        const int rowBefore = changes2->indexOfTopLevelItem(f50);
        o = act([f50]() { f50->setCheckState(0, Qt::Checked); });
        QTreeWidgetItem *cur = changes2->currentItem();
        check("the file just ticked is still the current row, in the same place",
              cur && cur->text(0).endsWith("f50.txt") &&
                  changes2->indexOfTopLevelItem(cur) == rowBefore,
              cur ? cur->text(0) + " row " + QString::number(changes2->indexOfTopLevelItem(cur))
                  : QString("no current row"));
        QKeyEvent up(QEvent::KeyPress, Qt::Key_Up, Qt::NoModifier);
        QApplication::sendEvent(changes2, &up);
        pump(30);
        o = act([changes2]() {
            QKeyEvent space(QEvent::KeyPress, Qt::Key_Space, Qt::NoModifier, QStringLiteral(" "));
            QApplication::sendEvent(changes2, &space);
        });
        const QString staged = git(plain, {"diff", "--cached", "--name-only"}).out;
        check("Up then Space ticks the file above, not the one just ticked",
              staged == "many/f49.txt\nmany/f50.txt", staged);
    }
    // ---- end section ----

    // ---- section: dialog-enter ----
    std::printf("== dialogs: Enter runs the main button, a focused Cancel cancels ==\n");
    auto pressEnter = [](QWidget *w) {
        QKeyEvent ev(QEvent::KeyPress, Qt::Key_Return, Qt::NoModifier);
        QApplication::sendEvent(w, &ev);
        pump(30);
    };
    {
        QPointer<GitTagDialog> td = new GitTagDialog(g_tool, "abc1234");
        QSignalSpy spy(td.data(), &GitTagDialog::tagRequested);
        td->show();
        pump(30);
        auto *name = td->findChild<QLineEdit *>("tagName");
        name->setText("enter-tag");
        name->setFocus();
        pressEnter(name);
        check("Enter in the tag name creates the tag", spy.count() == 1);
        if (td)
            td->reject();
    }
    {
        QPointer<GitMergeDialog> md = new GitMergeDialog(g_tool, "main", {"feature"});
        QSignalSpy spy(md.data(), &GitMergeDialog::mergeRequested);
        md->show();
        pump(30);
        auto *list = md->findChild<QListWidget *>("mergeBranches");
        list->setFocus();
        pressEnter(list);
        check("Enter in the merge dialog merges the chosen branch", spy.count() == 1);
        if (md)
            md->reject();
    }
    {
        QPointer<GitTextDialog> xd = new GitTextDialog(g_tool, "Rename", "Name:", "x");
        QSignalSpy accepted(xd.data(), &QDialog::accepted);
        QSignalSpy rejected(xd.data(), &QDialog::rejected);
        xd->show();
        pump(30);
        QPushButton *cancel = nullptr;
        for (QPushButton *b : xd->findChildren<QPushButton *>())
            if (b->objectName() != "textOk")
                cancel = b;
        cancel->setFocus();
        pressEnter(cancel);
        check("Enter on a focused Cancel cancels instead of pressing OK",
              rejected.count() == 1 && accepted.count() == 0);
        if (xd)
            xd->reject();
    }
    {
        QPointer<GitResetDialog> rd2 = new GitResetDialog(g_tool, "abc1234", "main");
        QSignalSpy spy(rd2.data(), &GitResetDialog::resetRequested);
        rd2->show();
        pump(30);
        QPushButton *cancel = nullptr;
        for (QPushButton *b : rd2->findChildren<QPushButton *>())
            if (b->objectName() != "resetOk")
                cancel = b;
        cancel->setFocus();
        pressEnter(cancel);
        check("Enter on Reset's focused Cancel doesn't reset", spy.count() == 0);
        if (rd2)
            rd2->reject();
    }
    // ---- end section ----

    // ---- section: terminal-buttons ----
    std::printf("== the tool's terminal buttons show their whole text ==\n");
    if (term) {
        tabs->setCurrentWidget(g_tool);
        g_tool->setTerminalVisible(true);
        pump(50);
        QStringList clipped;
        for (QPushButton *b : term->findChildren<QPushButton *>())
            if (b->isVisible() && b->width() < b->sizeHint().width())
                clipped << QString("%1 (%2 < %3)")
                               .arg(b->text())
                               .arg(b->width())
                               .arg(b->sizeHint().width());
        check("no terminal button is narrower than its text", clipped.isEmpty(),
              clipped.join(", "));
    }
    // ---- end section ----

    // ---- section: history-paging ----
    // A long history shows its first page at once and loads more only as the
    // user scrolls. It used to fetch page after page with nothing scrolled,
    // so a 50,500-commit repository read all of it (about 20 s of git log
    // runs, re-walking the graph for every page) while the user looked at
    // the first screen. NP_GITUI_BIG_REPO points this at a repository on
    // disk, to measure a real one.
    std::printf("== a long history loads a screenful, and more only as you scroll ==\n");
    {
        QString big = qEnvironmentVariable("NP_GITUI_BIG_REPO");
        const bool measured = !big.isEmpty();
        if (!measured) {
            big = base + "/long history";
            QDir().mkpath(big);
            git(big, {"init", "-q"});
            QByteArray stream;
            const int n = 6000;
            for (int i = 0; i < n; ++i) {
                const QByteArray msg = "commit " + QByteArray::number(i);
                const QByteArray data = "line " + QByteArray::number(i) + "\n";
                stream += "commit refs/heads/main\nmark :" + QByteArray::number(i + 1) +
                          "\ncommitter T <t@example.invalid> " +
                          QByteArray::number(1700000000LL + i * 60) + " +0000\ndata " +
                          QByteArray::number(msg.size()) + "\n" + msg + "\n";
                if (i)
                    stream += "from :" + QByteArray::number(i) + "\n";
                stream += "M 100644 inline f" + QByteArray::number(i % 40) + ".txt\ndata " +
                          QByteArray::number(data.size()) + "\n" + data + "\n";
            }
            QProcess fi;
            fi.setWorkingDirectory(big);
            fi.start("git", {"fast-import", "--quiet"});
            fi.waitForStarted(10000);
            fi.write(stream);
            fi.closeWriteChannel();
            fi.waitForFinished(60000);
            git(big, {"reset", "-q", "--hard", "main"});
        }
        auto rssMb = []() -> double {
#ifdef Q_OS_LINUX
            QFile f("/proc/self/status");
            if (f.open(QIODevice::ReadOnly))
                for (const QByteArray &l : f.readAll().split('\n'))
                    if (l.startsWith("VmRSS:"))
                        return l.mid(6).trimmed().split(' ').value(0).toDouble() / 1024.0;
#endif
            return -1;
        };
        // CPU time of finished child processes (the git runs), in ms.
        auto childCpuMs = []() -> long {
#ifdef Q_OS_LINUX
            rusage ru{};
            if (getrusage(RUSAGE_CHILDREN, &ru) == 0)
                return (ru.ru_utime.tv_sec + ru.ru_stime.tv_sec) * 1000L +
                       (ru.ru_utime.tv_usec + ru.ru_stime.tv_usec) / 1000L;
#endif
            return -1;
        };
        const QString total = git(big, {"rev-list", "--count", "--all"}).out;
        tabs->setCurrentWidget(g_tool);
        g_tool->setMode(GitToolWidget::Full);
        g_tool->showTask(GitToolWidget::TaskHistory); // the list being scrolled
        auto *view = child<QTreeView>("historyView");
        auto *model = view ? qobject_cast<GitHistoryModel *>(view->model()) : nullptr;
        auto *tl = child<QListView>("versionsTimeline");
        auto *tlModel = tl ? qobject_cast<GitHistoryModel *>(tl->model()) : nullptr;
        if (view && model && tlModel) {
            const double rss0 = rssMb();
            const long cpu0 = childCpuMs();
            // The longest the GUI thread was busy in one go.
            QElapsedTimer gap;
            qint64 worst = 0;
            QTimer tick;
            tick.setInterval(4);
            QObject::connect(&tick, &QTimer::timeout, [&gap, &worst]() {
                worst = qMax(worst, gap.restart());
            });
            gap.start();
            tick.start();
            QElapsedTimer t;
            t.start();
            g_tool->openFolder(big);
            waitFor([model]() { return model->rowCount() > 0; }, 60000);
            const qint64 firstMs = t.elapsed();
            const int firstRows = model->rowCount();
            const int visibleRows =
                view->viewport()->height() / qMax(1, view->sizeHintForRow(0)) + 1;
            QString trace;
            const int ticks = measured ? 25 : 12, tickMs = measured ? 1000 : 250;
            for (int i = 0; i < ticks; ++i) {
                pump(tickMs);
                trace += QString(" %1/%2").arg(model->rowCount()).arg(tlModel->rowCount());
            }
            const int idleRows = model->rowCount();
            const int idleTimeline = tlModel->rowCount();
            const double rssIdle = rssMb();
            const qint64 idleWorst = worst;
            const long idleCpu = childCpuMs() - cpu0;
            std::printf("  history of %s commits: first %d rows after %lld ms (%d fit on "
                        "screen); %d s idle: %d rows, versions list %d rows, longest GUI stall "
                        "%lld ms, git CPU %ld ms; RSS %.0f -> %.0f MB\n  rows history/versions "
                        "every %d ms:%s\n",
                        qPrintable(total), firstRows, firstMs, visibleRows,
                        ticks * tickMs / 1000, idleRows, idleTimeline, idleWorst, idleCpu, rss0,
                        rssIdle, tickMs, qPrintable(trace));
            check("the first rows show within 5 s", firstRows > 0 && firstMs < 5000,
                  QString::number(firstMs));
            check("the first page fills the visible rows", firstRows >= qMin(visibleRows, 100),
                  QString("%1 < %2").arg(firstRows).arg(visibleRows));
            check("with nothing scrolled, History stays at its first page or two",
                  idleRows <= 800, QString::number(idleRows));
            check("the hidden versions list (Simple mode) doesn't load page after page either",
                  idleTimeline <= 800, QString::number(idleTimeline));

            // Scroll down like a user, a step per frame; measure the longest
            // the GUI thread was busy, and how often the end was reached
            // with nothing loaded below.
            worst = 0;
            gap.restart();
            QScrollBar *vs = view->verticalScrollBar();
            // A fast flick: 8 rows a frame, about 500 rows a second.
            const int target = qMin(total.toInt(), measured ? 3000 : 1600);
            int stalls = 0;
            QElapsedTimer st;
            st.start();
            while (model->rowCount() < target && st.elapsed() < 60000) {
                const bool atEnd = vs->value() >= vs->maximum();
                view->scrollTo(model->index(
                    qMin(model->rowCount() - 1,
                         view->indexAt(QPoint(1, view->viewport()->height() - 1)).row() + 8),
                    0));
                pump(16);
                if (atEnd && vs->value() >= vs->maximum())
                    ++stalls;
            }
            tick.stop();
            std::printf("  scrolled to %d rows in %lld ms; longest GUI stall %lld ms; frames "
                        "spent waiting at the end %d; RSS %.0f MB\n",
                        model->rowCount(), st.elapsed(), worst, stalls, rssMb());
            check("scrolling down loads more", model->rowCount() >= target,
                  QString::number(model->rowCount()));
            if (!measured)
                check("scrolling stays smooth (no GUI stall over 250 ms)", worst < 250,
                      QString::number(worst));

            // A refresh far down the list: it reloaded the first 400 rows
            // only, and the selection and the view jumped back to the top.
            if (model->rowCount() > 1300) {
                const int r = 1200;
                auto oidAt = [model](int row) {
                    return model->index(row, 0).data(GitHistoryModel::OidRole).toString();
                };
                view->setCurrentIndex(model->index(r, GitHistoryModel::ColSubject));
                view->selectionModel()->select(
                    model->index(r + 2, 0),
                    QItemSelectionModel::Select | QItemSelectionModel::Rows);
                view->scrollTo(model->index(r - 6, 0), QAbstractItemView::PositionAtTop);
                settle();
                pump(100);
                const QString sel = oidAt(r), sel2 = oidAt(r + 2);
                const QModelIndex topAt = view->indexAt(QPoint(1, 1));
                const QString topOid = topAt.data(GitHistoryModel::OidRole).toString();
                const int topY = view->visualRect(topAt).top();
                const QString subjectWas = child<QLabel>("detailsSubject")->text();
                bool reset = false;
                QObject ctx;
                QObject::connect(model, &QAbstractItemModel::modelReset, &ctx,
                                 [&reset]() { reset = true; });
                emit g_tool->engine()->refsChanged();
                waitFor([&reset, model]() { return reset && !model->isLoading(); }, 30000);
                settle();
                pump(300);
                waitFor([model]() { return !model->isLoading(); }, 30000);
                pump(100);
                const QModelIndex cur = view->currentIndex();
                const QModelIndex topNow = view->indexAt(QPoint(1, 1));
                check("a refresh 1,200 rows down keeps the selected commit",
                      reset && cur.data(GitHistoryModel::OidRole).toString() == sel &&
                          child<QLabel>("detailsSubject")->text() == subjectWas,
                      QString("reloaded %1, row %2 of %3, details \"%4\" (was \"%5\")")
                          .arg(reset)
                          .arg(cur.row())
                          .arg(model->rowCount())
                          .arg(child<QLabel>("detailsSubject")->text(), subjectWas));
                const int r2 = model->rowOf(sel2);
                check("and the other selected commit",
                      r2 >= 0 && view->selectionModel()->isRowSelected(r2, QModelIndex()),
                      QString::number(r2));
                check("and the rows in view",
                      topNow.data(GitHistoryModel::OidRole).toString() == topOid &&
                          view->visualRect(topNow).top() == topY,
                      QString("top row %1 at %2 (was row %3 at %4)")
                          .arg(topNow.row())
                          .arg(view->visualRect(topNow).top())
                          .arg(topAt.row())
                          .arg(topY));
                // At the very top, a commit made meanwhile shows up there.
                if (!measured) {
                    view->scrollToTop();
                    settle();
                    git(big, {"commit", "-q", "--allow-empty", "-m", "made in a terminal"});
                    reset = false;
                    // The engine looks at the refs, as on the folder watcher's
                    // signal. (A bare refsChanged left its baseline behind: the
                    // watcher's own look then reloaded History a second time,
                    // and a slow machine checked it empty in between.)
                    g_tool->engine()->refresh();
                    waitFor([&reset, model]() { return reset && !model->isLoading(); }, 30000);
                    historyQuiet(model);
                    const QModelIndex shown = view->indexAt(QPoint(1, 1));
                    check("at the top, a new commit shows up at the top",
                          shown.row() == 0 &&
                              shown.sibling(0, GitHistoryModel::ColSubject).data().toString() ==
                                  "made in a terminal",
                          QString("top row %1: %2 (%3 rows, loading %4, reloaded %5)")
                              .arg(shown.row())
                              .arg(shown.sibling(shown.row(), GitHistoryModel::ColSubject)
                                       .data()
                                       .toString())
                              .arg(model->rowCount())
                              .arg(model->isLoading())
                              .arg(reset));
                }
            } else {
                check("the long history scrolled past 1,300 rows", false,
                      QString::number(model->rowCount()));
            }
        } else {
            check("history view, versions list and models found", false);
        }
        g_tool->openFolder(repo);
        settle();
    }
    // ---- end section ----

    // ---- section: history-switch-repo ----
    // A refresh that keeps the selected commit, then another repository opens
    // before its first page lands: the new repository's commit stays shown.
    // The keep-this-commit hook outlived the dropped page and cleared it.
    std::printf("== opening another repository while History reloads ==\n");
    {
        const QString other = base + "/other repo";
        QDir().mkpath(other);
        git(other, {"init", "-q"});
        put(other, "o.txt", "o\n");
        git(other, {"add", "-A"});
        git(other, {"commit", "-q", "-m", "other one"});
        put(other, "o.txt", "o2\n");
        git(other, {"commit", "-q", "-am", "other two"});
        g_tool->setMode(GitToolWidget::Full);
        auto *hv = child<QTreeView>("historyView");
        auto *subject = child<QLabel>("detailsSubject");
        waitFor([hv]() { return hv->model()->rowCount() >= 2; }, 10000);
        hv->setCurrentIndex(hv->model()->index(1, GitHistoryModel::ColSubject));
        settle();
        const QString was = subject->text();
        emit g_tool->engine()->refsChanged(); // a refresh starts...
        g_tool->openFolder(other);            // ...and another repository opens
        waitFor([subject]() { return subject->text() == "other two"; }, 10000);
        settle();
        pump(300);
        check("the other repository's newest commit is selected and shown",
              hv->currentIndex().row() == 0 && subject->text() == "other two" &&
                  !subject->isHidden(),
              QString("row %1, details \"%2\" (before: \"%3\")")
                  .arg(hv->currentIndex().row())
                  .arg(subject->text(), was));
        // A refresh in the new repository still keeps the commit you picked.
        hv->setCurrentIndex(hv->model()->index(1, GitHistoryModel::ColSubject));
        settle();
        g_tool->refreshAll();
        emit g_tool->engine()->refsChanged();
        settle();
        pump(200);
        check("a refresh keeps the selected commit",
              hv->currentIndex().row() == 1 && subject->text() == "other one",
              QString("row %1, details \"%2\"").arg(hv->currentIndex().row()).arg(subject->text()));
        g_tool->openFolder(repo);
        settle();
    }
    // ---- end section ----

    // ---- section: activity-keeps-place ----
    // Reading an older entry's commands in the activity log: a new action
    // (yours, the terminal's or an agent's) refills the log, and it closed
    // every entry and jumped back to the top.
    std::printf("== the activity log keeps what you opened and where you were ==\n");
    {
        g_tool->setMode(GitToolWidget::Full);
        auto *log = child<QTreeWidget>("activityList");
        log->setMinimumHeight(0);
        g_tool->window()->resize(1400, 900);
        pump(100);
        auto idOf = [](QTreeWidgetItem *it) {
            while (it && it->parent())
                it = it->parent();
            return it ? it->data(0, Qt::UserRole + 8).toString() : QString();
        };
        // An older entry with commands under it, away from the top.
        QTreeWidgetItem *pick = nullptr;
        for (int i = qMin(log->topLevelItemCount() - 1, 12); i >= 3 && !pick; --i)
            if (log->topLevelItem(i)->childCount() > 0)
                pick = log->topLevelItem(i);
        check("the log has an older entry with commands (precondition)", pick != nullptr,
              QString::number(log->topLevelItemCount()));
        if (pick) {
            const QString id = idOf(pick);
            pick->setExpanded(true);
            QTreeWidgetItem *cmd = pick->child(pick->childCount() - 1);
            const QString cmdText = cmd->text(1);
            log->setCurrentItem(cmd);
            log->scrollToItem(pick, QAbstractItemView::PositionAtTop);
            pump(50);
            const QString topWas = idOf(log->itemAt(4, 4));
            const int scrolledTo = log->verticalScrollBar()->value();
            const int before = log->topLevelItemCount();
            put(repo, "act.txt", QByteArray("a\n"));
            g_tool->refreshAll();
            settle();
            auto *changes = child<QTreeWidget>("changesList");
            GitOutcome o2;
            for (int i = 0; changes && i < changes->topLevelItemCount(); ++i)
                if (changes->topLevelItem(i)->data(0, Qt::UserRole + 4).toString() == "act.txt") {
                    QTreeWidgetItem *ci = changes->topLevelItem(i);
                    o2 = act([ci]() { ci->setCheckState(0, Qt::Checked); });
                    break;
                }
            pump(100);
            QTreeWidgetItem *again = nullptr;
            for (int i = 0; i < log->topLevelItemCount(); ++i)
                if (idOf(log->topLevelItem(i)) == id)
                    again = log->topLevelItem(i);
            check("a new action was logged (precondition)",
                  log->topLevelItemCount() > before || !o2.message.isEmpty(),
                  QString("%1 -> %2").arg(before).arg(log->topLevelItemCount()));
            check("the entry you opened stays open", again && again->isExpanded());
            check("the command you picked stays picked",
                  again && log->currentItem() && log->currentItem()->parent() == again &&
                      log->currentItem()->text(1) == cmdText,
                  log->currentItem() ? log->currentItem()->text(1) : QString("(none)"));
            check("the log stays where you scrolled",
                  scrolledTo == 0 || idOf(log->itemAt(4, 4)) == topWas,
                  QString("top was %1, now %2 (scroll %3 -> %4)")
                      .arg(topWas, idOf(log->itemAt(4, 4)))
                      .arg(scrolledTo)
                      .arg(log->verticalScrollBar()->value()));
        }
    }
    // ---- end section ----

    // ---- section: theme-counts ----
    // The +1 / -0 counts of the commit shown stay readable (WCAG AA, 4.5:1
    // on the list) after a theme switch. They kept Light's colours on Dark:
    // #1E7A1E on #232428 is 2.85:1.
    std::printf("== commit details: the line counts follow the theme ==\n");
    {
        auto luminance = [](const QColor &c) {
            auto ch = [](double v) {
                v /= 255.0;
                return v <= 0.04045 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4);
            };
            return 0.2126 * ch(c.red()) + 0.7152 * ch(c.green()) + 0.0722 * ch(c.blue());
        };
        auto contrast = [&luminance](const QColor &a, const QColor &b) {
            double x = luminance(a), y = luminance(b);
            if (x < y)
                std::swap(x, y);
            return (x + 0.05) / (y + 0.05);
        };
        auto themeAction = [&mw](const QString &key) -> QAction * {
            const QString label = key == "Monokai"
                                      ? key
                                      : QApplication::translate("MainWindow", key.toUtf8().constData(),
                                                                "theme");
            for (QAction *a : mw.findChildren<QAction *>())
                if (a->isCheckable() && a->actionGroup() && a->text() == label)
                    return a;
            return nullptr;
        };
        g_tool->setMode(GitToolWidget::Full);
        auto *hv = child<QTreeView>("historyView");
        auto *files = child<QTreeWidget>("detailsFiles");
        waitFor([hv]() { return hv->model()->rowCount() >= 1; }, 10000);
        hv->setCurrentIndex(hv->model()->index(0, GitHistoryModel::ColSubject));
        waitFor([files]() { return files->topLevelItemCount() > 0; }, 10000);
        QStringList worst;
        bool found = files->topLevelItemCount() > 0;
        for (const QString &theme : {QStringLiteral("Light"), QStringLiteral("Dark"),
                                     QStringLiteral("Monokai"), QStringLiteral("Light")}) {
            QAction *a = themeAction(theme);
            found = found && a;
            if (!a)
                continue;
            a->trigger();
            pump(100);
            const QColor card(gitUiPalette().card);
            QTreeWidgetItem *it = files->topLevelItem(0);
            if (!it)
                continue;
            for (int col : {2, 3}) {
                const double r = contrast(it->foreground(col).color(), card);
                if (r < 4.5)
                    worst << QString("%1 col %2: %3 on %4 = %5:1")
                                 .arg(theme)
                                 .arg(col)
                                 .arg(it->foreground(col).color().name(), card.name())
                                 .arg(r, 0, 'f', 2);
            }
        }
        check("the theme actions and a commit with files are there", found);
        check("the + and - counts reach 4.5:1 in Light, Dark and Monokai after switching",
              found && worst.isEmpty(), worst.join("; "));
    }
    // ---- end section ----

    // ---- section: layout-sizes ----
    // History and Changes stay usable from 1024x768 to 4K, guide shown or
    // hidden. At 1500x900 with the guide, History showed about 1.5 rows
    // and Changes half a row.
    std::printf("== History and Changes keep usable room at every window size ==\n");
    {
        tabs->setCurrentWidget(g_tool);
        g_tool->setMode(GitToolWidget::Full);
        settle();
        auto *hist = child<QTreeView>("historyView");
        auto *chg = child<QTreeWidget>("changesList");
        auto *msg = child<QPlainTextEdit>("commitMessage");
        auto *act = child<QTreeWidget>("activityList");
        std::printf("  font %s %.1fpt, height %d\n", qPrintable(g_tool->font().family()),
                    g_tool->font().pointSizeF(), g_tool->fontMetrics().height());
        auto *guideFrame = child<QFrame>("gitInfo");
        // Every step is done in this repository: the guide stays only by
        // the user's own choice.
        QSettings().setValue("GitTool/guideHidden", false);
        const QSize before = mw.size();
        QStringList cramped;
        int guideWrong = 0;
        for (const QSize sz : {QSize(1024, 768), QSize(1280, 800), QSize(1500, 900),
                               QSize(1920, 1080), QSize(2560, 1440), QSize(3840, 2160)}) {
            for (const bool guide : {true, false}) {
                g_tool->setGuideVisible(guide);
                mw.resize(sz);
                pump(120);
                guideWrong += guideFrame && guideFrame->isVisible() != guide;
                // Full mode shows one task at a time: each is measured on
                // its own page.
                int hr = 0, cr = 0, ml = 0, ar = 0;
                g_tool->showTask(GitToolWidget::TaskHistory);
                pump(60);
                const int hRow0 = qMax(1, hist->sizeHintForRow(0));
                hr = hist->viewport()->height() / hRow0;
                g_tool->showTask(GitToolWidget::TaskChanges);
                pump(60);
                cr = chg->viewport()->height() /
                     qMax(1, chg->topLevelItemCount() > 0 ? chg->sizeHintForRow(0)
                                                          : chg->fontMetrics().height() + 6);
                ml = msg->viewport()->height() / qMax(1, msg->fontMetrics().lineSpacing());
                g_tool->showTask(GitToolWidget::TaskActivity);
                pump(60);
                ar = act->isVisible() ? act->viewport()->height() / qMax(1, act->fontMetrics().height() + 6)
                                      : -1;
                g_tool->showTask(GitToolWidget::TaskHistory);
                pump(30);
                const int hRow = qMax(1, hist->sizeHintForRow(0));
                const int cRow = qMax(1, chg->topLevelItemCount() > 0 ? chg->sizeHintForRow(0)
                                                                       : chg->fontMetrics().height() + 6);
                const int aRow = qMax(1, act->fontMetrics().height() + 6);
                Q_UNUSED(cRow);
                Q_UNUSED(aRow);
                std::printf("  %4dx%-4d guide %-3s: history %2d rows, changes %2d rows, message %d "
                            "lines, activity %2d rows (tool %d px high, guide %d, rows %d/%d px)\n",
                            sz.width(), sz.height(), guide ? "on" : "off", hr, cr, ml, ar,
                            g_tool->height(), guideFrame ? guideFrame->parentWidget()->height() : -1,
                            hRow, cRow);
                // Each task has the page to itself: History 5 commits from
                // 1280x800 up (3 below), Changes 3 files and 2 lines of
                // message, Activity 3 rows.
                const bool small = sz.height() < 800;
                const bool logOk = ar >= 3;
                if (hr < (small ? 3 : 5) || cr < 3 || ml < 2 || !logOk)
                    cramped << QString("%1x%2 guide %3: history %4, changes %5, message %6, "
                                       "activity %7")
                                   .arg(sz.width())
                                   .arg(sz.height())
                                   .arg(guide ? "on" : "off")
                                   .arg(hr)
                                   .arg(cr)
                                   .arg(ml)
                                   .arg(ar);
            }
        }
        check("the guide shows and hides as asked (the sizes below are measured with it)",
              guideFrame && guideWrong == 0, QString::number(guideWrong));
        check("each task has room: History 5+ commits (3+ at 1024x768), Changes 3+ files and a "
              "2-line message, Activity 3+ rows, at every size",
              cramped.isEmpty(), cramped.join("; "));
        g_tool->setGuideVisible(true);
        mw.resize(before);
        pump(80);
    }
    // ---- end section ----

    // ---- section: tasks ----
    std::printf("== Full mode: one task at a time, Focus, tooltips ==\n");
    {
        g_tool->setMode(GitToolWidget::Full);
        g_tool->refreshAll();
        settle();
        auto *stack = child<QStackedWidget>("gitTaskStack");
        const char *names[] = {"taskHistory", "taskChanges", "taskBranches",
                               "taskConnect", "taskTerminal", "taskActivity"};
        QStringList wrong;
        for (int i = 0; i < GitToolWidget::TaskCount; ++i) {
            auto *b = child<QPushButton>(names[i]);
            if (!b) {
                wrong << QString("no %1").arg(names[i]);
                continue;
            }
            b->click();
            pump(30);
            int checked = 0;
            for (const char *n : names)
                if (auto *o = child<QPushButton>(n))
                    checked += o->isChecked() ? 1 : 0;
            if (!stack || stack->currentIndex() != i || g_tool->currentTask() != i || checked != 1)
                wrong << QString("%1: page %2, %3 checked")
                             .arg(names[i])
                             .arg(stack ? stack->currentIndex() : -1)
                             .arg(checked);
        }
        check("each task button shows its own page, and only it is lit", wrong.isEmpty(),
              wrong.join("; "));
        auto *actList = child<QTreeWidget>("activityList");
        auto *term = child<QWidget>("gitTerminal");
        g_tool->showTask(GitToolWidget::TaskActivity);
        pump(40);
        check("Activity is a task in Full mode", actList && actList->isVisible());
        g_tool->showTask(GitToolWidget::TaskTerminal);
        pump(40);
        check("and Terminal too", term && term->isVisible() && !actList->isVisible());
        g_tool->setMode(GitToolWidget::Simple);
        pump(60);
        auto *openLog = child<QToolButton>("showActivity");
        check("Simple mode keeps the activity log at the bottom (or its open button, when short)",
              actList && (actList->isVisible() || (openLog && openLog->isVisible())));
        g_tool->setMode(GitToolWidget::Full);
        g_tool->showTask(GitToolWidget::TaskHistory);
        pump(60);
        check("back in Full mode they are tasks again, out of the way",
              actList && !actList->isVisible() && term && !term->isVisible());

        // Focus: the header and the guide go; Esc brings them back.
        auto *header = child<QFrame>("gitHeader");
        auto *guide = child<QScrollArea>("guideScroll");
        g_tool->setGuideVisible(true);
        pump(40);
        child<QPushButton>("focusMode")->click();
        pump(60);
        check("Focus hides the header and the guide",
              g_tool->focusMode() && header && !header->isVisible() && guide &&
                  !guide->isVisible());
        check("... and the History list gets their room", child<QTreeView>("historyView")->isVisible());
        // Shortcuts need the window to be the active one, as on a desktop.
        QApplication::setActiveWindow(&mw);
        child<QTreeView>("historyView")->setFocus();
        pump(20);
        QTest::keyClick(child<QTreeView>("historyView"), Qt::Key_Escape);
        pump(60);
        check("Esc leaves Focus, and the guide comes back as it was",
              !g_tool->focusMode() && header->isVisible() && guide->isVisible(),
              QString("focus %1, header %2, guide %3, active %4")
                  .arg(g_tool->focusMode())
                  .arg(header->isVisible())
                  .arg(guide->isVisible())
                  .arg(QApplication::activeWindow() == &mw));
        // Focus's key is pressed as this platform has it (Cmd+Option+Shift+F
        // on macOS, where Ctrl+Alt+F is Replace). No menu action may share
        // it: Qt runs neither of two shortcuts with one key in a window.
        {
            QStringList clash;
            for (QAction *a : mw.findChildren<QAction *>())
                for (const QKeySequence &k : a->shortcuts())
                    if (k == Shortcuts::gitFocus())
                        clash << a->text();
            check("No menu action shares Focus's key", clash.isEmpty(), clash.join(", "));
        }
        QTest::keySequence(child<QTreeView>("historyView"), Shortcuts::gitFocus());
        pump(60);
        check("Focus's key turns Focus on (from off)", g_tool->focusMode() && !header->isVisible(),
              Shortcuts::nativeText(Shortcuts::gitFocus()));
        check("The Focus button's tooltip names the key as this platform shows it",
              child<QPushButton>("focusMode")->toolTip().contains(
                  Shortcuts::nativeText(Shortcuts::gitFocus())),
              child<QPushButton>("focusMode")->toolTip());
        g_tool->setMode(GitToolWidget::Simple);
        pump(40);
        check("Simple mode never stays in Focus (its header is needed to come back)",
              !g_tool->focusMode() && header->isVisible());
        g_tool->setMode(GitToolWidget::Full);
        pump(40);

        // Every button in the tool says what it does when hovered.
        QStringList noTip;
        for (QAbstractButton *b : g_tool->findChildren<QAbstractButton *>()) {
            if (b->inherits("QCheckBox") || b->inherits("QRadioButton"))
                continue; // the label beside it says it
            if (b->toolTip().trimmed().isEmpty())
                noTip << QString("%1 \"%2\"").arg(b->objectName(), b->text());
        }
        check("every button in Tahni has a tooltip", noTip.isEmpty(), noTip.join(", "));

        // A small laptop with the guide on: selecting a commit leaves its
        // buttons (Checkout, Revert, ...) inside the window. They were
        // pushed off the bottom when the guide took History's room.
        {
            const QSize was = mw.size();
            g_tool->setGuideVisible(true);
            g_tool->showTask(GitToolWidget::TaskHistory);
            auto *hv = child<QTreeView>("historyView");
            hv->clearSelection();
            g_tool->refreshAll();
            settle();
            mw.resize(1146, 719);
            pump(200);
            if (hv->model()->rowCount() > 1)
                hv->setCurrentIndex(hv->model()->index(1, GitHistoryModel::ColSubject));
            pump(200);
            QStringList outside;
            for (const char *n : {"detailsCheckout", "detailsRevert", "detailsCherryPick",
                                  "detailsTag", "detailsReset"}) {
                auto *b = child<QPushButton>(n);
                const QRect r = b ? QRect(b->mapTo(&mw, QPoint(0, 0)), b->size()) : QRect();
                const QRect inside = mw.rect().adjusted(0, 0, 0, -mw.statusBar()->height());
                if (!b || !b->isVisible() || !inside.contains(r))
                    outside << QString("%1 at %2,%3 %4x%5").arg(n).arg(r.x()).arg(r.y()).arg(r.width()).arg(r.height());
            }
            check("at 1146x719 with the guide on, a commit's buttons are inside the window",
                  outside.isEmpty(), outside.join("; "));
            // A 719 px screen can't show a taller window: Tahni must fit in
            // it, not grow the window past the screen's bottom.
            check("the window with Tahni stays 1146x719 (it doesn't need more height)",
                  mw.height() <= 719 && mw.minimumSizeHint().height() <= 719,
                  QString("window %1x%2, needs %3 high")
                      .arg(mw.width())
                      .arg(mw.height())
                      .arg(mw.minimumSizeHint().height()));
            mw.resize(was);
            pump(80);
        }

        // The ⋯ at the end of a row opens the same menu as a right-click.
        {
            g_tool->showTask(GitToolWidget::TaskHistory);
            auto *hv = child<QTreeView>("historyView");
            hv->setCurrentIndex(hv->model()->index(0, GitHistoryModel::ColSubject));
            pump(60);
            auto *rowBtn = child<QToolButton>("historyViewRowMenu");
            check("the selected History row has a ⋯ button with a tooltip",
                  rowBtn && rowBtn->isVisible() && !rowBtn->toolTip().isEmpty());
            int menuItems = -1;
            if (rowBtn) {
                QTimer::singleShot(150, [&menuItems]() {
                    if (auto *m = qobject_cast<QMenu *>(QApplication::activePopupWidget())) {
                        menuItems = m->actions().size();
                        m->close();
                    }
                });
                rowBtn->click();
                pump(250);
            }
            check("... and it opens the commit's menu", menuItems > 3, QString::number(menuItems));
            for (const char *n : {"changesListRowMenu", "gitSidebarRowMenu"})
                check(QString("%1 exists with a tooltip").arg(n),
                      child<QToolButton>(n) && !child<QToolButton>(n)->toolTip().isEmpty());
        }

        // What Commit will do, said before it is pressed.
        auto *will = child<QLabel>("commitWillDo");
        g_tool->showTask(GitToolWidget::TaskChanges);
        pump(40);
        const bool anyChange = g_tool->status().entries.size() > 0;
        check("the Changes task says what Commit will do",
              !anyChange || (will && will->isVisible() && will->text().contains("Commit will save")),
              will ? will->text() : QString());
        auto *taskChg = child<QPushButton>("taskChanges");
        check("the Changes task button counts the changed files",
              taskChg && (anyChange ? taskChg->text().contains(
                                          QString::number(g_tool->status().entries.size()))
                                    : !taskChg->text().contains("(")),
              taskChg ? taskChg->text() : QString());
        g_tool->showTask(GitToolWidget::TaskHistory);
        pump(20);
    }
    // ---- end section ----

    // ---- section: shots ----
    // NOTEPATRA_GIT_SHOTS=<folder>: pictures of every task, in each theme,
    // at a small laptop's size, for a person to look at.
    if (!qEnvironmentVariable("NOTEPATRA_GIT_SHOTS").isEmpty()) {
        const QString dir = qEnvironmentVariable("NOTEPATRA_GIT_SHOTS");
        QDir().mkpath(dir);
        auto themeAct = [&mw](const QString &key) -> QAction * {
            const QString label = key == "Monokai"
                                      ? key
                                      : QApplication::translate("MainWindow",
                                                                key.toUtf8().constData(), "theme");
            for (QAction *a : mw.findChildren<QAction *>())
                if (a->isCheckable() && a->actionGroup() && a->text() == label)
                    return a;
            return nullptr;
        };
        const QSize before = mw.size();
        g_tool->setMode(GitToolWidget::Full);
        settle();
        for (const QString &theme : {QStringLiteral("Light"), QStringLiteral("Dark"),
                                     QStringLiteral("Monokai")}) {
            if (QAction *a = themeAct(theme))
                a->trigger();
            for (const QSize sz : {QSize(1146, 719), QSize(1920, 1080)}) {
                mw.resize(sz);
                pump(150);
                for (int t = 0; t < GitToolWidget::TaskCount; ++t) {
                    g_tool->showTask(t);
                    pump(120);
                    mw.grab().save(QString("%1/%2-%3x%4-task%5.png")
                                       .arg(dir, theme)
                                       .arg(sz.width())
                                       .arg(sz.height())
                                       .arg(t));
                }
                g_tool->showTask(GitToolWidget::TaskHistory);
                g_tool->setFocusMode(true);
                pump(120);
                mw.grab().save(QString("%1/%2-%3x%4-focus.png").arg(dir, theme).arg(sz.width()).arg(sz.height()));
                g_tool->setFocusMode(false);
            }
        }
        if (QAction *a = themeAct("Light"))
            a->trigger();
        mw.resize(before);
        pump(80);
        std::printf("  pictures in %s\n", qPrintable(dir));
    }
    // ---- end section ----

    // ---- section: live-language ----
    // Preferences > Interface language switches while the tool is open: the
    // texts it computes from state follow (History's count, the Simple
    // state line, the guide's step titles). They stayed
    // English: no changeEvent, and "<b>%1</b>" titles the switch can't find.
    // Needs a catalogue with the Git tool's strings: the pseudo-locale en_XA
    // in NOTEPATRA_I18N_DIR or <build>/i18n (the notepatra_pseudo target).
    std::printf("== a live language switch reaches the tool's computed texts ==\n");
    {
        if (qEnvironmentVariable("NOTEPATRA_I18N_DIR").isEmpty())
            qputenv("NOTEPATRA_I18N_DIR",
                    QFile::encodeName(QCoreApplication::applicationDirPath() + "/i18n"));
        const QString start = UiLanguage::inEffect();
        g_tool->setMode(GitToolWidget::Full);
        g_tool->refreshAll();
        settle();
        const QString got = start == "en" ? UiRetranslate::switchTo("en_XA", "native") : QString();
        const bool pseudo = got == "en_XA" && QCoreApplication::translate("GitToolWidget", "Fetch")
                                                  .contains(QChar(0x27e6));
        if (!pseudo) {
            std::printf("  SKIP: no en_XA catalogue with the Git tool's strings (language %s)\n",
                        qPrintable(start));
            if (got == "en_XA")
                UiRetranslate::switchTo(start, "native");
        } else {
            pump(100);
            settle();
            QStringList english;
            auto want = [&english](const QString &what, const QString &text) {
                if (!text.contains(QChar(0x27e6)))
                    english << QString("%1 \"%2\"").arg(what, text.left(60));
            };
            want("History count", child<QLabel>("historyCount")->text());
            want("Simple state", child<QLabel>("versionsState")->text());
            for (int i = 1; i <= 4; ++i)
                want(QString("guide step %1").arg(i),
                     child<QLabel>(QString("guideTitle%1").arg(i))->text());
            check("History's count, the Simple state and the step titles change language "
                  "with the interface",
                  english.isEmpty(), english.join("; "));
            UiRetranslate::switchTo(start, "native");
            pump(100);
            check("and change back",
                  !child<QLabel>("historyCount")->text().contains(QChar(0x27e6)) &&
                      !child<QLabel>("guideTitle1")->text().contains(QChar(0x27e6)),
                  child<QLabel>("historyCount")->text());
        }
    }
    // ---- end section ----

    // ---- section: own-git-reload ----
    // A Git action rewrote a file open in a tab: "modified by another
    // program" came up and the window switched to that file's tab, even when
    // the tab had no edits of its own.
    std::printf("== the Git tool's own changes reload open files quietly ==\n");
    {
        const QString dir = base + "/open files";
        QDir().mkpath(dir);
        git(dir, {"init", "-q"});
        auto text = [](const char *word) {
            QByteArray b;
            for (int i = 0; i < 300; ++i)
                b += word + QByteArray(" ") + QByteArray::number(i) + "\n";
            return b;
        };
        const QByteArray v1 = text("line"), v2 = text("edited"), v3 = text("other");
        put(dir, "open.txt", v1);
        git(dir, {"add", "-A"});
        git(dir, {"commit", "-q", "-m", "v1"});
        const QString home = git(dir, {"symbolic-ref", "--short", "HEAD"}).out;
        git(dir, {"checkout", "-q", "-b", "other"});
        put(dir, "open.txt", v3);
        git(dir, {"commit", "-q", "-am", "v3"});
        git(dir, {"checkout", "-q", home});
        put(dir, "open.txt", v2);  // a change not yet saved as a version
        tabs->setCurrentWidget(g_tool);
        g_tool->openFolder(dir);
        waitFor([dir]() {
            return g_tool->engine() &&
                   QFileInfo(g_tool->engine()->root()).canonicalFilePath() ==
                       QFileInfo(dir).canonicalFilePath();
        });
        settle();
        GitEngine *e2 = g_tool->engine();
        const QString path = QFileInfo(dir + "/open.txt").absoluteFilePath();
        mw.openFile(path);
        pump(200);
        Editor *ed = nullptr;
        for (int i = 0; i < tabs->count(); ++i)
            if (Editor *x = tabs->editorAt(i))
                if (x->filePath() == path)
                    ed = x;
        check("the file opens in a tab", ed != nullptr);
        // Answers every question box: what it said, and the tab shown then.
        struct Box {
            QString text;
            bool gitTabShown = false;
        };
        QVector<Box> boxes;
        int answer = QMessageBox::No;
        QTimer answerer;
        answerer.setInterval(30);
        QObject::connect(&answerer, &QTimer::timeout, [&boxes, &answer, tabs]() {
            auto *box = qobject_cast<QMessageBox *>(QApplication::activeModalWidget());
            if (!box)
                return;
            boxes.append({box->text(), tabs->currentWidget() == g_tool});
            if (QAbstractButton *b = box->button(QMessageBox::StandardButton(answer)))
                b->click();
            else
                box->reject();
        });
        answerer.start();
        auto onDisk = [path]() {
            QFile f(path);
            return f.open(QIODevice::ReadOnly) ? f.readAll() : QByteArray();
        };
        if (ed && e2) {
            ed->setFirstVisibleLine(100);
            ed->setCursorPosition(120, 3);
            ed->markerAdd(110, 0);  // a bookmark
            tabs->setCurrentWidget(g_tool);
            pump(100);
            const int firstWas = ed->firstVisibleLine();
            // 1. No edits in the tab: Discard (a button) puts v1 back.
            bool done = false;
            e2->discard({"open.txt"}, GitSource::Button,
                        [&done](const GitOutcome &) { done = true; });
            waitFor([&done]() { return done; }, 30000);
            // The window reloads once the tool's own refresh is done: a slow
            // machine takes its time.
            waitFor([ed, &v1]() { return ed->text().toUtf8() == v1; }, 20000);
            pump(600);
            int line = -1, col = -1;
            ed->getCursorPosition(&line, &col);
            check("Discard reloads the unedited tab with no question",
                  boxes.isEmpty() && ed->text().toUtf8() == v1 && !ed->isModified(),
                  QString("%1 boxes: %2; tab text matches: %3")
                      .arg(boxes.size())
                      .arg(boxes.isEmpty() ? QString() : boxes.first().text.left(80))
                      .arg(ed->text().toUtf8() == v1));
            check("and the Git tab stays in front", tabs->currentWidget() == g_tool,
                  tabs->tabText(tabs->currentIndex()));
            check("the cursor, the scroll position and the bookmark stay",
                  line == 120 && col == 3 && ed->firstVisibleLine() == firstWas &&
                      (ed->markersAtLine(110) & 1) && !(ed->markersAtLine(0) & 1),
                  QString("cursor %1:%2, top line %3 (was %4), bookmark %5, line 0 %6")
                      .arg(line)
                      .arg(col)
                      .arg(ed->firstVisibleLine())
                      .arg(firstWas)
                      .arg(ed->markersAtLine(110))
                      .arg(ed->markersAtLine(0)));
#ifndef Q_OS_WIN  // a QMessageBox crashes the offscreen platform on Windows
            // 2. Edits in the tab: a checkout asks, in the Git tab.
            boxes.clear();
            ed->insertAt(QStringLiteral("MINE "), 0, 0);
            check("the tab has an edit", ed->isModified());
            done = false;
            e2->checkout(QStringLiteral("other"), false, GitSource::Button,
                         [&done](const GitOutcome &) { done = true; });
            waitFor([&done]() { return done; }, 30000);
            waitFor([&boxes]() { return !boxes.isEmpty(); }, 20000);
            pump(400);
            check("a checkout under an edited tab asks, once, without leaving the Git tab",
                  boxes.size() == 1 && boxes.first().gitTabShown &&
                      tabs->currentWidget() == g_tool && onDisk() == v3,
                  QString("%1 boxes, Git tab shown: %2, now: %3")
                      .arg(boxes.size())
                      .arg(!boxes.isEmpty() && boxes.first().gitTabShown)
                      .arg(tabs->tabText(tabs->currentIndex())));
            check("No keeps the edit",
                  ed->isModified() && ed->text().startsWith(QStringLiteral("MINE line 0")));
            // 3. Another program writes the file: as before, it asks and
            // shows the file's tab.
            ed->setText(QString::fromUtf8(v3));
            ed->setModified(false);
            pump(3500);  // past the last action and the question's 1.5 s pause
            boxes.clear();
            put(dir, "open.txt", "from another program\n");
            waitFor([&boxes]() { return !boxes.isEmpty(); }, 8000);
            pump(200);
            check("a change from another program still asks, and shows the file",
                  boxes.size() == 1 && !boxes.first().gitTabShown &&
                      boxes.first().text.contains(QStringLiteral("another program")) &&
                      tabs->currentWidget() == ed,
                  QString("%1 boxes: %2")
                      .arg(boxes.size())
                      .arg(boxes.isEmpty() ? QString() : boxes.first().text.left(80)));
#endif
            ed->setModified(false);
        }
        answerer.stop();
        tabs->setCurrentWidget(g_tool);
        g_tool->openFolder(repo);
        settle();
    }
    // ---- end section ----

    // ---- section: terminal-merge-banner ----
    // A merge typed in the terminal stopped on a conflict: the banner said
    // "Merging into main", not which branch was coming in.
    std::printf("== a merge started in a terminal names its branch ==\n");
    {
        const QString dir = base + "/terminal merge";
        QDir().mkpath(dir);
        git(dir, {"init", "-q"});
        put(dir, "c.txt", "base\n");
        git(dir, {"add", "-A"});
        git(dir, {"commit", "-q", "-m", "base"});
        const QString home = git(dir, {"symbolic-ref", "--short", "HEAD"}).out;
        git(dir, {"checkout", "-q", "-b", "topic/incoming"});
        put(dir, "c.txt", "theirs\n");
        git(dir, {"commit", "-q", "-am", "theirs"});
        git(dir, {"checkout", "-q", home});
        put(dir, "c.txt", "mine\n");
        git(dir, {"commit", "-q", "-am", "mine"});
        tabs->setCurrentWidget(g_tool);
        g_tool->setMode(GitToolWidget::Full);
        g_tool->openFolder(dir);
        waitFor([dir]() {
            return g_tool->engine() &&
                   QFileInfo(g_tool->engine()->root()).canonicalFilePath() ==
                       QFileInfo(dir).canonicalFilePath();
        });
        settle();
        auto *term = g_tool->findChild<TerminalWidget *>("gitTerminal");
        git(dir, {"merge", "topic/incoming"});  // what the terminal ran
        if (term)
            emit term->commandFinished("git merge topic/incoming", 1, QString());
        g_tool->refreshAll();
        auto *banner = g_tool->findChild<QFrame *>("gitBanner");
        auto *title = child<QLabel>("conflictTitle");
        waitFor([banner]() { return banner && banner->isVisible(); }, 10000);
        settle();
        check("the banner names the branch coming in",
              banner && banner->isVisible() && title &&
                  title->text().contains(QStringLiteral("Merging topic/incoming into ") + home),
              title ? title->text() : QStringLiteral("(no banner title)"));
        // git wrote no message (a merge with --no-commit and a custom
        // message file gone): the branch at MERGE_HEAD names it.
        QFile::remove(g_tool->engine()->gitDir() + "/MERGE_MSG");
        g_tool->refreshAll();
        settle();
        pump(100);
        check("without MERGE_MSG, the branch at MERGE_HEAD names it",
              title && title->text().contains(QStringLiteral("Merging topic/incoming into ")),
              title ? title->text() : QString());
        git(dir, {"merge", "--abort"});
        g_tool->openFolder(repo);
        settle();
    }
    // ---- end section ----

    // ---- section: path-elision ----
    // "d/seed10.txt" showed as "d/se....txt" in a narrow list: the middle
    // went, and with it the part that tells the files apart.
    std::printf("== a shortened path keeps its file name ==\n");
    {
        const QFontMetrics fm(g_tool->font());
        const QString p = QDir::toNativeSeparators("documents/reports/2026/quarterly-summary-final.txt");
        const QString name = "quarterly-summary-final.txt";
        const QString ell(QChar(0x2026));
        const int full = fm.horizontalAdvance(p);
        const QString one = gitElidePath(p, fm, full - 1);
        check("too narrow by a pixel: the first folder goes",
              one == ell + QDir::toNativeSeparators("/reports/2026/") + name, one);
        const QString onlyName = gitElidePath(p, fm, fm.horizontalAdvance(ell + "/" + name));
        check("then the folders, down to \"…/name\"",
              onlyName == ell + QDir::separator() + name, onlyName);
        const QString cut = gitElidePath(p, fm, fm.horizontalAdvance(name) - 10);
        check("a name that does not fit alone loses its middle and keeps its extension",
              cut.endsWith("-final.txt") || (cut.endsWith(".txt") && cut.contains(ell)), cut);
        check("and is no wider than asked", fm.horizontalAdvance(cut) <= fm.horizontalAdvance(name) - 10,
              QString::number(fm.horizontalAdvance(cut)));
        const QString sentence = "Discard changes to " + p;
        const QString s1 = gitElidePathInText(sentence, fm, fm.horizontalAdvance(sentence) - 20);
        check("in a sentence, the path's folders go first",
              s1.startsWith("Discard changes to " + ell) && s1.endsWith(name), s1);
        const QString s2 = gitElidePathInText(sentence, fm, fm.horizontalAdvance(ell + "/" + name) + 40);
        check("then the words before it, keeping the name", s2.endsWith(name), s2);
        check("a path that fits stays whole", gitElidePath(p, fm, full) == p);
    }
    // ---- end section ----

    // ---- section: no-clipped-text ----
    // No text cut off in the Git tab or its dialogs: 1024x768 to 4K, Simple
    // and Full, guide shown and hidden, a conflicted repository's banner, in
    // English, German, Hindi, Japanese and a 40% longer pseudo-translation.
    std::printf("== no text is cut off, at any size, in any language ==\n");
    {
        if (qEnvironmentVariable("NOTEPATRA_I18N_DIR").isEmpty())
            qputenv("NOTEPATRA_I18N_DIR",
                    QFile::encodeName(QCoreApplication::applicationDirPath() + "/i18n"));
        const QString cdir = base + "/gate conflict";
        QDir().mkpath(cdir);
        git(cdir, {"init", "-q", "-b", "main"});
        put(cdir, "c.txt", "base\n");
        git(cdir, {"add", "-A"});
        git(cdir, {"commit", "-q", "-m", "base"});
        git(cdir, {"checkout", "-q", "-b", "feature"});
        put(cdir, "c.txt", "feature side\n");
        git(cdir, {"commit", "-q", "-am", "feature edit"});
        git(cdir, {"checkout", "-q", "main"});
        put(cdir, "c.txt", "main side\n");
        git(cdir, {"commit", "-q", "-am", "main edit"});
        git(cdir, {"merge", "feature"});
        // Paths in folders, some long, in a commit and among the changes:
        // a narrow list must shorten their folders, not their names.
        const QString pdir = base + "/gate paths";
        QDir().mkpath(pdir);
        git(pdir, {"init", "-q", "-b", "main"});
        const QStringList longPaths = {
            "d/seed10.txt", "d/seed11.txt", "documents/reports/2026/quarterly-summary-final.txt",
            "src/components/navigation/SidebarNavigationPanelController.cpp",
            "a-file-name-so-long-that-no-narrow-column-anywhere-could-ever-show-it-whole.md"};
        for (const QString &lp : longPaths) {
            QDir().mkpath(QFileInfo(pdir + "/" + lp).absolutePath());
            put(pdir, lp, "x\n");
        }
        git(pdir, {"add", "-A"});
        git(pdir, {"commit", "-q", "-m", "files in folders"});
        QDir().mkpath(pdir + "/notes/meeting-minutes");
        put(pdir, "notes/meeting-minutes/2026-12-24-planning-session.md", "y\n");
        put(pdir, "d/seed10.txt", "changed\n");

        const QList<QSize> sizes = {{1024, 768}, {1366, 768}, {1920, 1080}, {3840, 2160}};
        const QString start = UiLanguage::inEffect();
        QStringList lines;
        QSet<QString> kinds;
        QStringList skipped;
        auto record = [&](const QString &where, const QStringList &bad) {
            for (const QString &b : bad) {
                QString kind = b;
                for (const char *cut : {" needs ", " shows the path", " shows ", " is elided",
                                        " is taller", " scrolls"})
                    if (kind.contains(QLatin1String(cut)))
                        kind = kind.left(kind.indexOf(QLatin1String(cut)) + int(strlen(cut)));
                if (!kinds.contains(kind))
                    lines << where + ": " + b;
                kinds.insert(kind);
            }
        };
        auto sweep = [&](const QString &lang, const QString &repoDir, bool fullOnly,
                         const QList<QSize> &only = {}) {
            auto *t = new GitToolWidget;
            const int at = tabs->addTab(t, "gate");
            tabs->setCurrentIndex(at);
            t->openFolder(repoDir);
            waitFor([t]() { return t->engine() != nullptr; }, 10000);
            GitEngine *e = t->engine();
            waitFor([e]() { return !e || e->pendingJobs() == 0; }, 30000);
            // Some output in the terminal, so it scrolls to follow it.
            if (auto *term = t->findChild<TerminalWidget *>()) {
                QSignalSpy done(term, &TerminalWidget::commandFinished);
                term->runCommand("git log --oneline -n 30");
                waitFor([&done]() { return done.count() > 0; }, 15000);
            }
            pump(150);
            auto *guide = t->findChild<QPushButton *>("guideBtn");
            for (const QSize &sz : only.isEmpty() ? sizes : only) {
                mw.resize(sz);
                pump(60);
                for (GitToolWidget::Mode m : {GitToolWidget::Simple, GitToolWidget::Full}) {
                    if (fullOnly && m == GitToolWidget::Simple)
                        continue;
                    t->setMode(m);
                    for (bool on : {false, true}) {
                        if (guide->isChecked() != on)
                            guide->click();
                        pump(60);
                        auto *gs = t->findChild<QScrollArea *>("guideScroll");
                        auto look = [&]() {
                            // Where a terminal stands after new output: at the end.
                            for (QTextEdit *te : t->findChildren<QTextEdit *>())
                                if (te->isVisible() && te->isReadOnly())
                                    te->verticalScrollBar()->setValue(
                                        te->verticalScrollBar()->maximum());
                            pump(60);
                            QStringList b = clippedTexts(t) + pathsLosingNames(t);
                            if (on && gs && gs->verticalScrollBar()->isVisible())
                                b << "the guide scrolls: part of it is cut off";
                            return b;
                        };
                        QStringList bad = look();
                        if (!bad.isEmpty()) {
                            // Still laying out (a slow machine): what counts is
                            // the window once it stops moving.
                            settleLayout(t);
                            bad = look();
                        }
                        record(QString("%1 %2x%3 %4 guide %5%6")
                                   .arg(lang)
                                   .arg(sz.width())
                                   .arg(sz.height())
                                   .arg(m == GitToolWidget::Simple ? "Simple" : "Full")
                                   .arg(on ? "on" : "off")
                                   .arg(fullOnly ? " conflict" : ""),
                               bad);
                    }
                }
            }
            tabs->removeTab(tabs->indexOf(t));
            delete t;
            pump(50);
        };
        auto dialogs = [&](const QString &lang) {
            GitSsh::HostScan trustScan;
            trustScan.host = "gitlab.com";
            trustScan.keys.append({"ssh-ed25519", "AAAA",
                                   "SHA256:eUXGGm1YGsMAS7vkcx6JOJdOGHPem5gQp4taiCfCLB8"});
            trustScan.keys.append({"ssh-rsa", "AAAA",
                                   "SHA256:ROQFvPThGrW4RuWLoL9tq9I9zJ42fK4XywyRtbOz/EQ"});
            GitSsh::checkPublished(&trustScan);
            auto httpPrompt = std::make_shared<GitHttpAuthPrompt>();
            httpPrompt->request = {"https://gitlab.com", "gitlab.com", QString(), "Clone"};
            QList<QDialog *> ds;
            ds << new GitTagDialog(g_tool, "abc1234")
               << new GitMergeDialog(g_tool, "main", {"feature", "release/2027-spring"})
               << new GitTextDialog(g_tool, QApplication::translate("GitToolWidget", "Rename branch"),
                                    QApplication::translate("GitToolWidget", "New name:"), "x")
               << new GitResetDialog(g_tool, "abc1234", "main")
               << new GitConfirmDialog(g_tool, QApplication::translate("GitToolWidget", "Are you sure?"),
                                       "Delete the branch feature? Its commits stay in the "
                                       "activity log for a while.",
                                       QApplication::translate("GitToolWidget", "Go ahead"), true)
               << new GitTrustHostDialog(g_tool, trustScan)
               << new GitHttpAuthDialog(g_tool, httpPrompt)
               << new GitConnectDialog(g_tool, GitConnectDialog::Remote, "origin", QString(), base)
               << new GitConnectDialog(g_tool, GitConnectDialog::Clone, QString(), QString(), base);
            auto *local = new GitConnectDialog(g_tool, GitConnectDialog::Clone, QString(), server, base);
            ds << local;
            auto *hm = qobject_cast<GitHistoryModel *>(child<QTreeView>("historyView")->model());
            QVector<GitCommitInfo> commits;
            for (int i = 0; hm && i < qMin(3, hm->rowCount()); ++i)
                commits << hm->commitAt(i);
            if (!commits.isEmpty())
                ds << new GitRewriteDialog(g_tool, commits, {});
            for (const GitActivityEntry &en : g_tool->engine()->activity().entries())
                if (en.action == "push") {
                    ds << new GitUndoDialog(g_tool, en);
                    break;
                }
            auto checkDialog = [&](QDialog *d, const QString &where) {
                QStringList bad = clippedTexts(d);
                // Every button in a dialog says what it does when hovered.
                for (QAbstractButton *b : d->findChildren<QAbstractButton *>())
                    if (!b->inherits("QCheckBox") && !b->inherits("QRadioButton") &&
                        b->isVisible() && b->toolTip().trimmed().isEmpty())
                        bad << QString("%1 has no tooltip").arg(describe(b, b->text()));
                // No gap: a wrapped label is as tall as its lines.
                for (QLabel *l : d->findChildren<QLabel *>())
                    if (l->isVisible() && l->wordWrap() && !l->text().isEmpty() &&
                        l->height() > l->heightForWidth(l->width()) + l->fontMetrics().height())
                        bad << QString("%1 is taller than its text (%2 px for %3)")
                                   .arg(describe(l, l->text()))
                                   .arg(l->height())
                                   .arg(l->heightForWidth(l->width()));
                // Without a list to take the room, a dialog is as tall as
                // what it shows: no empty gap where a part went away.
                bool stretches = false;
                for (QAbstractScrollArea *a : d->findChildren<QAbstractScrollArea *>())
                    stretches = stretches || a->isVisible();
                QLayout *l = d->layout();
                const int want = l->hasHeightForWidth() ? l->totalHeightForWidth(d->width())
                                                        : l->totalSizeHint().height();
                if (!stretches && d->height() > want + 16)
                    bad << QString("%1 is taller than what it shows (%2 px for %3)")
                               .arg(describe(d, d->windowTitle()))
                               .arg(d->height())
                               .arg(want);
                record(where, bad);
            };
            for (QDialog *d : ds) {
                d->show();
                pump(60);
                checkDialog(d, lang + " dialog");
                // Clone: a folder on this computer needs no sign-in, and its
                // box goes away.
                auto *url = d->findChild<QLineEdit *>("remoteUrl");
                if (url && url->text().isEmpty() && d->findChild<QLineEdit *>("cloneTarget")) {
                    url->setText(server);
                    pump(120);
                    checkDialog(d, lang + " dialog, local address typed");
                }
                d->reject();
                delete d;
            }
        };
        QStringList langs = {"en", "de", "hi", "ja", "pseudo"};
        if (!qEnvironmentVariable("NP_GATE_LANGS").isEmpty()) // a quicker local round
            langs = qEnvironmentVariable("NP_GATE_LANGS").split(' ', Qt::SkipEmptyParts);
        for (const QString &lang : qAsConst(langs)) {
            PseudoLong pseudo;
            if (lang == "pseudo") {
                UiRetranslate::switchTo("en", "native");
                QCoreApplication::installTranslator(&pseudo);
            } else if (lang != "en" && UiRetranslate::switchTo(lang, "native") != lang) {
                skipped << lang;
                continue;
            }
            pump(50);
            sweep(lang, repo, false);
            sweep(lang, cdir, true);
            sweep(lang, pdir, false);
            dialogs(lang);
            if (lang == "pseudo")
                QCoreApplication::removeTranslator(&pseudo);
        }
        UiRetranslate::switchTo(start.isEmpty() ? "en" : start, "native");
        // 1024x768 in the dark themes too (theme colours change no sizes,
        // but a theme's style sheet can change paddings and fonts).
        auto themeAction = [&mw](const QString &key) -> QAction * {
            const QString label =
                key == "Monokai" ? key
                                 : QApplication::translate("MainWindow", key.toUtf8().constData(),
                                                           "theme");
            for (QAction *a : mw.findChildren<QAction *>())
                if (a->isCheckable() && a->actionGroup() && a->text() == label)
                    return a;
            return nullptr;
        };
        // Every gate language in each dark theme, at 1024x768.
        QStringList themesSwept;
        for (const QString &theme : {QStringLiteral("Dark"), QStringLiteral("Monokai")}) {
            QAction *a = themeAction(theme);
            if (!a)
                continue;
            a->trigger();
            pump(100);
            for (const QString &lang : qAsConst(langs)) {
                PseudoLong pseudo;
                if (lang == "pseudo") {
                    UiRetranslate::switchTo("en", "native");
                    QCoreApplication::installTranslator(&pseudo);
                } else if (lang != "en" && UiRetranslate::switchTo(lang, "native") != lang) {
                    continue;
                } else if (lang == "en") {
                    UiRetranslate::switchTo("en", "native");
                }
                pump(50);
                themesSwept << lang + " " + theme;
                for (const QString &dirs : {repo, cdir, pdir})
                    sweep(lang + " " + theme, dirs, dirs == cdir, {QSize(1024, 768)});
                dialogs(lang + " " + theme);
                if (lang == "pseudo")
                    QCoreApplication::removeTranslator(&pseudo);
            }
        }
        UiRetranslate::switchTo(start.isEmpty() ? "en" : start, "native");
        if (QAction *a = themeAction("Light"))
            a->trigger();
        check("the gate ran at 1024x768 in Dark and Monokai too, in every language",
              themesSwept.size() == 2 * (langs.size() - skipped.size()), themesSwept.join(", "));
        mw.resize(1400, 900);
        pump(100);
        if (!skipped.isEmpty())
            std::printf("  SKIP languages with no catalogue: %s\n", qPrintable(skipped.join(' ')));
        std::printf("  %d texts checked (%d in the long pseudo-translation), %d distinct clipped\n",
                    g_textsChecked, g_pseudoTexts, int(kinds.size()));
        std::printf("  %d paths in lists checked, %d shortened, %d shortened past their file "
                    "name\n",
                    g_pathsChecked, g_pathsShortened, g_pathsLosing);
        check("the path rule saw long paths shortened (not vacuous)",
              g_pathsChecked > 150 && g_pathsShortened > 20,
              QString("%1 checked, %2 shortened").arg(g_pathsChecked).arg(g_pathsShortened));
        // Not vacuous: the walk saw the tab and dialogs, and the pseudo
        // language really reached them.
        check("the clipping walk saw the Git tab and its dialogs in every language",
              g_textsChecked > 400 * langs.size() &&
                  (langs.contains("pseudo") ? g_pseudoTexts > 200 : true),
              QString("%1 texts, %2 pseudo").arg(g_textsChecked).arg(g_pseudoTexts));
        for (const QString &l : lines.mid(0, 80))
            std::printf("    %s\n", qPrintable(l));
        check(QString("no text is cut off or outside its widget, in the tab or its dialogs (1024x768 "
                      "to 4K, Simple and Full, guide on and off, %1)")
                  .arg(langs.join(' ')),
              kinds.isEmpty(), QString("%1 distinct").arg(kinds.size()));
    }
    // ---- end section ----

    std::printf("\n%d passed, %d failed\n", g_pass, g_fail);
    GitEngineRegistry::instance()->closeAll();
    return g_fail == 0 ? 0 : 1;
}
