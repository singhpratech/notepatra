// SPDX-License-Identifier: GPL-3.0-or-later

#include "vkeyboard.h"

#include "config.h"
#include "fonts.h"
#include "numerals.h"
#include "rustbridge.h"
#include "terminal.h"
#include "text_commit.h"
#include "theme_detect.h"
#include "themes.h"
#include "typing_composer.h"

#include <QAbstractButton>
#include <QAbstractScrollArea>
#include <QAbstractSpinBox>
#include <QAction>
#include <QKeySequenceEdit>
#include <QLayout>
#include <QMessageBox>
#include <QStackedWidget>
#include <QWindow>
#include <QApplication>
#include <QComboBox>
#include <QDockWidget>
#include <QEvent>
#include <QGlyphRun>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QHelpEvent>
#include <QInputMethod>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QMainWindow>
#include <QMouseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPlainTextEdit>
#include <QRegion>
#include <QScopedValueRollback>
#include <QScreen>
#include <QSizeGrip>
#include <QSlider>
#include <QStyle>
#include <QTextEdit>
#include <QTextLayout>
#include <QTimer>
#include <QValidator>
#include <QToolButton>
#include <QToolTip>
#include <QVBoxLayout>

#include <Qsci/qsciscintilla.h>

#include <algorithm>
#include <functional>
#include <cmath>

namespace {

struct VkColors {
    QColor panel, bar, border, key, keyBorder, special, text, shiftText, latin, litBg, litBorder,
        accent, accentText, dead, deadOnLit;
};

VkColors &colors() {
    static VkColors c;
    return c;
}

void resolveColors() {
    const QString name = resolveTheme(Config::instance().theme).name;
    VkColors &c = colors();
    c.accent = QColor(npBrandOrange());
    c.accentText = QColor("#FFFFFF");
    if (name == QLatin1String("Dark")) {
        c.panel = QColor("#252526"); c.bar = QColor("#2D2D30"); c.border = QColor("#45454A");
        c.key = QColor("#333337"); c.keyBorder = QColor("#4A4A50"); c.special = QColor("#2B2B2F");
        c.text = QColor("#ECEAE6"); c.shiftText = QColor("#BDBAB5"); c.latin = QColor("#9E9B96");
        c.litBg = QColor("#5A3A2E"); c.litBorder = QColor("#E0906F");
        c.dead = QColor(npBrandOrangeText(name));
        c.deadOnLit = c.text;  // the orange is 3.7:1 on the lit key's brown
    } else if (name == QLatin1String("Monokai")) {
        c.panel = QColor("#1E1F1C"); c.bar = QColor("#272822"); c.border = QColor("#49483E");
        c.key = QColor("#2D2E27"); c.keyBorder = QColor("#55544A"); c.special = QColor("#272822");
        c.text = QColor("#F8F8F2"); c.shiftText = QColor("#CFCFC2"); c.latin = QColor("#A6A69C");
        c.litBg = QColor("#4F4A33"); c.litBorder = QColor("#E6DB74"); c.dead = QColor("#E6DB74");
        c.deadOnLit = c.dead;
    } else {
        c.panel = QColor("#F4F3F0"); c.bar = QColor("#E9E6DF"); c.border = QColor("#BDB8AE");
        c.key = QColor("#FFFFFF"); c.keyBorder = QColor("#CFCAC0"); c.special = QColor("#F9F8F6");
        c.text = QColor("#1F1F1F"); c.shiftText = QColor("#5E5E5E"); c.latin = QColor("#6B6B6B");
        c.litBg = QColor("#F6E9E3"); c.litBorder = QColor(npBrandOrange());
        c.dead = QColor(npBrandOrangeText(name));
        c.deadOnLit = c.dead;
    }
}

// The editable widget `w` is, or is inside (an editor, a text field, the
// field of an editable combo box such as Find, the field of a spin box).
// The terminal takes typed text in its command line, whichever part of it
// has focus (the output, the prompt); a click on one of its buttons types
// nothing, as on the real keyboard.
QWidget *editableTarget(QWidget *w) {
    if (w && !qobject_cast<QAbstractButton *>(w)) {
        for (QWidget *p = w; p; p = p->parentWidget()) {
            if (auto *term = qobject_cast<TerminalWidget *>(p)) return term->inputField();
            if (p->isWindow()) break;
        }
    }
    for (QWidget *p = w; p; p = p->parentWidget()) {
        if (auto *cb = qobject_cast<QComboBox *>(p))
            return cb->isEditable() ? cb->lineEdit() : nullptr;
        if (qobject_cast<QAbstractSpinBox *>(p)) return p->findChild<QLineEdit *>();
        if (qobject_cast<QsciScintilla *>(p) || qobject_cast<QLineEdit *>(p) ||
            qobject_cast<QPlainTextEdit *>(p) || qobject_cast<QTextEdit *>(p))
            return p;
        if (p->isWindow()) break;
    }
    return nullptr;
}

// Password fields and other hidden text: never typed into, remapped or echoed.
bool isSensitive(QWidget *t) {
    if (!t) return false;
    if (auto *l = qobject_cast<QLineEdit *>(t))
        if (l->echoMode() != QLineEdit::Normal) return true;
    return t->inputMethodHints() & (Qt::ImhSensitiveData | Qt::ImhHiddenText);
}

// Fields that take only a number (spin boxes, Go To): physical keys stay digits.
bool isNumericField(QWidget *t) {
    if (!t) return false;
    if (t->inputMethodHints() & (Qt::ImhDigitsOnly | Qt::ImhFormattedNumbersOnly |
                                 Qt::ImhDialableCharactersOnly))
        return true;
    if (auto *l = qobject_cast<QLineEdit *>(t)) {
        if (qobject_cast<const QIntValidator *>(l->validator()) ||
            qobject_cast<const QDoubleValidator *>(l->validator()))
            return true;
        if (qobject_cast<QAbstractSpinBox *>(l->parentWidget())) return true;
    }
    return false;
}

// An event filter that runs a function.
class FnFilter : public QObject {
public:
    FnFilter(std::function<bool(QObject *, QEvent *)> fn, QObject *parent)
        : QObject(parent), m_fn(std::move(fn)) {}

protected:
    bool eventFilter(QObject *obj, QEvent *ev) override { return m_fn(obj, ev); }

private:
    std::function<bool(QObject *, QEvent *)> m_fn;
};

bool isModifierOnly(int key) {
    switch (key) {
    case Qt::Key_Shift: case Qt::Key_Control: case Qt::Key_Alt: case Qt::Key_Meta:
    case Qt::Key_AltGr: case Qt::Key_CapsLock: case Qt::Key_NumLock: case Qt::Key_Super_L:
    case Qt::Key_Super_R:
        return true;
    default:
        return false;
    }
}

bool isReadOnly(QWidget *t) {
    if (!t || !t->isEnabled()) return true;  // e.g. the terminal's line while a command runs
    if (auto *s = qobject_cast<QsciScintilla *>(t)) return s->isReadOnly();
    if (auto *l = qobject_cast<QLineEdit *>(t)) return l->isReadOnly();
    if (auto *p = qobject_cast<QPlainTextEdit *>(t)) return p->isReadOnly();
    if (auto *e = qobject_cast<QTextEdit *>(t)) return e->isReadOnly();
    return true;
}

// The main legend's size on a key `h` high: 44 % of the key, at least 13 px
// once the corner legends are dropped.
constexpr qreal kMinMainPx = 13;
qreal mainLegendPx(qreal h) { return h * 0.44 >= kMinMainPx ? h * 0.44 : qMin(kMinMainPx, h * 0.62); }

QFont legendFont(const QString &script, qreal px, bool bold = false) {
    QFont f = notepatraUiFont();
    QStringList fam{f.family()};
    fam << Vk::scriptFamilies(script);
    f.setFamilies(fam);
    f.setPixelSize(qMax(1, qRound(px)));
    if (bold) f.setWeight(QFont::DemiBold);
    return f;
}

// Shaped text and the box its ink covers, relative to the layout's origin.
struct Ink {
    QRectF rect;
    bool ok = false;
};

Ink measure(QTextLayout &tl) {
    tl.beginLayout();
    QTextLine line = tl.createLine();
    if (line.isValid()) line.setLineWidth(1e6);
    tl.endLayout();
    Ink ink;
    for (const QGlyphRun &g : tl.glyphRuns()) ink.rect |= g.boundingRect();
    ink.ok = !ink.rect.isEmpty();
    return ink;
}

enum class Place { Center, TopLeft, BottomRight };

// Draws `text` (when `p` is set) inside `box` by its ink, shrinking the font
// until the ink fits; returns the ink rect as drawn.
QRectF placeLegend(QPainter *p, const QString &text, QFont font, const QRectF &box, Place where,
                   const QColor &color, qreal minPx = 7) {
    if (text.isEmpty()) return QRectF();
    for (;;) {
        QTextLayout tl(text, font);
        const Ink ink = measure(tl);
        if (!ink.ok) return QRectF();
        const bool fits = ink.rect.width() <= box.width() && ink.rect.height() <= box.height();
        if (fits || font.pixelSize() <= minPx) {
            QPointF at;
            switch (where) {
            case Place::Center:
                at = box.center() - ink.rect.center();
                break;
            case Place::TopLeft:
                at = box.topLeft() - ink.rect.topLeft();
                break;
            case Place::BottomRight:
                at = box.bottomRight() - ink.rect.bottomRight();
                break;
            }
            at = QPointF(std::round(at.x()), std::round(at.y()));
            if (p) {
                p->setPen(color);
                tl.draw(p, at);
            }
            return ink.rect.translated(at);
        }
        font.setPixelSize(font.pixelSize() - 1);
    }
}

QString keyId(const QString &kind, int n = -1) {
    return n < 0 ? kind : kind + QLatin1Char(':') + QString::number(n);
}

}  // namespace

// ── Key area ────────────────────────────────────────────────────────────────

class VkKeyArea : public QWidget {
public:
    explicit VkKeyArea(VirtualKeyboard *kb) : QWidget(kb), m_kb(kb) {
        setFocusPolicy(Qt::NoFocus);
        setMouseTracking(true);
        setAttribute(Qt::WA_OpaquePaintEvent);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        setAccessibleName(VirtualKeyboard::tr("Keys"));
        m_repeat = new QTimer(this);
        connect(m_repeat, &QTimer::timeout, this, [this]() {
            m_repeat->setInterval(50);
            if (!m_down.isEmpty()) m_kb->pressKey(m_down);
        });
    }

    struct Cell {
        QString id;
        QRectF rect;
    };

    QSize sizeHint() const override { return QSize(900, 330); }
    QSize minimumSizeHint() const override { return QSize(440, 120); }

    qreal keyHeight() const {
        const QVector<Cell> c = cells();
        for (const Cell &cell : c)
            if (cell.id == QLatin1String("AD01")) return cell.rect.height();
        return 0;
    }

    QVector<Cell> cells() const {
        QVector<Cell> out;
        const Vk::Layout *l = m_kb->m_engine.layout();
        const Vk::Geometry g = l ? l->geometry : Vk::Geometry::Ansi;
        const QVector<QStringList> rows = Vk::rows(g);
        const bool iso = g == Vk::Geometry::Iso || g == Vk::Geometry::Abnt2;
        const qreal indent[4] = {0, 0.5, 0.75, iso ? 0.25 : 1.25};
        qreal maxW = 0;
        for (int i = 0; i < 4; ++i) maxW = qMax(maxW, indent[i] + rows[i].size());
        const bool quick = l && !l->quick.isEmpty();
        const qreal rowH = 0.92, bottomH = 0.74, quickH = 0.70;
        const qreal hUnits = 4 * rowH + bottomH + (quick ? quickH : 0);
        const qreal u = qMin(width() / maxW, height() / hUnits);
        const qreal gap = u * 0.08;
        const qreal x0 = (width() - maxW * u) / 2;
        qreal y = (height() - hUnits * u) / 2;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < rows[i].size(); ++j)
                out.append({rows[i].at(j), QRectF(x0 + (indent[i] + j) * u + gap / 2, y + gap / 2,
                                                  u - gap, rowH * u - gap)});
            y += rowH * u;
        }
        // Shift, AltGr, Space, Backspace, Enter.
        QVector<QPair<QString, qreal>> bottom = {{keyId("shift"), 2.0}};
        if (l && l->hasAltGr) bottom.append({keyId("altgr"), 1.5});
        qreal used = 0;
        for (const auto &b : bottom) used += b.second;
        bottom.append({keyId("space"), maxW - used - 4.0});
        bottom.append({keyId("backspace"), 2.0});
        bottom.append({keyId("enter"), 2.0});
        qreal x = x0;
        for (const auto &b : bottom) {
            out.append({b.first, QRectF(x + gap / 2, y + gap / 2, b.second * u - gap, bottomH * u - gap)});
            x += b.second * u;
        }
        y += bottomH * u;
        if (quick) {
            const QFont f = legendFont(l->script, (quickH * u - gap) * 0.42);
            const QFontMetricsF fm(f);
            const qreal labelW = QFontMetricsF(legendFont(QString(), u * 0.2))
                                     .horizontalAdvance(VirtualKeyboard::tr("Quick insert:")) +
                                 u * 0.25;
            QVector<qreal> widths;
            qreal total = labelW;
            for (const Vk::KeyOut &o : l->quick) {
                const qreal w = qMax(0.8 * u, fm.horizontalAdvance(m_kb->m_engine.label(o)) + 0.4 * u);
                widths.append(w);
                total += w;
            }
            const qreal scale = total > maxW * u ? (maxW * u - labelW) / (total - labelW) : 1.0;
            qreal qx = x0 + (maxW * u - qMin(total, maxW * u)) / 2;
            out.append({keyId("quicklabel"), QRectF(qx, y + gap / 2, labelW - u * 0.1, quickH * u - gap)});
            qx += labelW;
            for (int i = 0; i < widths.size(); ++i) {
                const qreal w = widths.at(i) * scale;
                out.append({keyId("quick", i), QRectF(qx + gap / 2, y + gap / 2 + u * 0.04, w - gap,
                                                      quickH * u - gap - u * 0.04)});
                qx += w;
            }
        }
        return out;
    }

    QString cellAt(const QPointF &pt) const {
        for (const Cell &c : cells())
            if (c.rect.contains(pt) && c.id != QLatin1String("quicklabel")) return c.id;
        return QString();
    }

    // Draws one key (or only measures when `p` is null); returns the legends'
    // ink rects that fall outside the key.
    QStringList drawCell(QPainter *p, const Cell &c) const {
        QStringList clipped;
        const VkColors &col = colors();
        const Vk::Layout *l = m_kb->m_engine.layout();
        if (!l) return clipped;
        const QRectF r = c.rect;
        const qreal h = r.height();
        const bool isPos = c.id.size() == 4 && c.id.at(0).isUpper() && c.id != QLatin1String("quic");
        const bool shiftOn = m_kb->m_shift || m_kb->m_physShift;
        const bool altOn = m_kb->m_altgr || m_kb->m_physAltGr;
        const bool latched = (c.id == QLatin1String("shift") && shiftOn) ||
                             (c.id == QLatin1String("altgr") && altOn);
        const bool lit = c.id == m_kb->m_lit;
        if (c.id == QLatin1String("quicklabel")) {
            if (p)
                placeLegend(p, VirtualKeyboard::tr("Quick insert:"), legendFont(QString(), h * 0.36),
                            r, Place::Center, col.shiftText);
            return clipped;
        }
        if (p) {
            p->setRenderHint(QPainter::Antialiasing, true);
            QPainterPath path;
            path.addRoundedRect(r, qMin(7.0, h * 0.12), qMin(7.0, h * 0.12));
            p->fillPath(path.translated(0, 1), col.keyBorder);
            QColor bg = isPos || c.id.startsWith(QLatin1String("quick")) ? col.key : col.special;
            if (lit) bg = col.litBg;
            if (latched) bg = col.accent;
            p->fillPath(path, bg);
            p->setPen(QPen(lit ? col.litBorder : (latched ? col.accent : col.keyBorder),
                           lit ? 1.6 : 1.0));
            p->drawPath(path);
        }
        const QRectF inner = r.adjusted(2, 2, -2, -2);
        const auto check = [&](const QRectF &ink, const QString &what) {
            if (!ink.isEmpty() && !r.adjusted(-0.5, -0.5, 0.5, 0.5).contains(ink))
                clipped << c.id + QLatin1Char('/') + what;
        };
        if (isPos) {
            const Vk::KeyOut mainO = l->out(c.id, shiftOn, altOn);
            const Vk::KeyOut cornerO = l->out(c.id, !shiftOn, altOn);
            const QString main = m_kb->m_engine.label(mainO);
            QString corner = m_kb->m_engine.label(cornerO);
            if (corner == main) corner.clear();
            const QColor mainColor = mainO.kind == Vk::KeyOut::Dead || mainO.kind == Vk::KeyOut::Voice
                                         ? (lit ? col.deadOnLit : col.dead) : col.text;
            const qreal pad = h * 0.07;
            // Small keys (docked, high scaling): the main legend alone, kept readable.
            const bool compact = h * 0.44 < kMinMainPx;
            if (compact) corner.clear();
            // Main legend: centred, clear of the corner legends.
            const QRectF mainBox = compact ? inner.adjusted(pad * 0.5, pad * 0.5, -pad * 0.5, -pad * 0.5)
                                           : inner.adjusted(pad, h * 0.17, -pad, -h * 0.17);
            check(placeLegend(p, main, legendFont(l->script, mainLegendPx(h)), mainBox, Place::Center,
                              mainColor, compact ? int(kMinMainPx) - 2 : 8),
                  QStringLiteral("main"));
            const QRectF cornerBox(inner.left() + pad, inner.top() + pad * 0.6, inner.width() * 0.6,
                                   h * 0.30);
            check(placeLegend(p, corner, legendFont(l->script, h * 0.26), cornerBox, Place::TopLeft,
                              col.shiftText, 6),
                  QStringLiteral("shift"));
            const QRectF latinBox(inner.right() - inner.width() * 0.5, inner.bottom() - h * 0.27,
                                  inner.width() * 0.5 - pad * 0.6, h * 0.27 - pad * 0.4);
            QString latin = Vk::usLabel(c.id);
            if (compact || latin == main.toUpper() || latin == corner) latin.clear();
            check(placeLegend(p, latin, legendFont(QString(), h * 0.22), latinBox,
                              Place::BottomRight, col.latin, 6),
                  QStringLiteral("latin"));
            return clipped;
        }
        QString text;
        QFont font = legendFont(QString(), h * 0.34);
        if (c.id == QLatin1String("shift")) text = VirtualKeyboard::tr("Shift");
        else if (c.id == QLatin1String("altgr")) text = VirtualKeyboard::tr("AltGr");
        else if (c.id == QLatin1String("space")) text = VirtualKeyboard::tr("Space");
        else if (c.id == QLatin1String("backspace")) text = VirtualKeyboard::tr("← Backspace");
        else if (c.id == QLatin1String("enter")) text = VirtualKeyboard::tr("Enter");
        else if (c.id.startsWith(QLatin1String("quick:"))) {
            const int i = c.id.mid(6).toInt();
            text = m_kb->m_engine.label(l->quick.value(i));
            font = legendFont(l->script, h * 0.50);
        }
        check(placeLegend(p, text, font, inner.adjusted(h * 0.06, h * 0.08, -h * 0.06, -h * 0.08),
                          Place::Center, latched ? col.accentText : col.text, 7),
              QStringLiteral("label"));
        return clipped;
    }

protected:
    void paintEvent(QPaintEvent *) override {
        QPainter p(this);
        p.fillRect(rect(), colors().panel);
        for (const Cell &c : cells()) drawCell(&p, c);
    }

    void mousePressEvent(QMouseEvent *e) override {
        if (e->button() != Qt::LeftButton) return;
        m_down = cellAt(e->pos());
        if (m_down.isEmpty()) return;
        m_kb->pressKey(m_down);
        if (m_down == QLatin1String("backspace")) {
            m_repeat->setInterval(450);
            m_repeat->start();
        }
        e->accept();
    }

    void mouseReleaseEvent(QMouseEvent *) override {
        m_repeat->stop();
        m_down.clear();
    }

    bool event(QEvent *e) override {
        if (e->type() == QEvent::ToolTip) {
            auto *he = static_cast<QHelpEvent *>(e);
            const QString id = cellAt(he->pos());
            const Vk::Layout *l = m_kb->m_engine.layout();
            if (l && id.size() == 4 && id.at(0).isUpper()) {
                const QString base = m_kb->m_engine.label(l->out(id, false, false));
                const QString sh = m_kb->m_engine.label(l->out(id, true, false));
                QString tip = Vk::usLabel(id) + QStringLiteral(": ") + base;
                if (!sh.isEmpty() && sh != base)
                    tip = VirtualKeyboard::tr("%1 (Shift: %2)").arg(tip, sh);
                QToolTip::showText(he->globalPos(), tip, this);
            } else {
                QToolTip::hideText();
            }
            return true;
        }
        return QWidget::event(e);
    }

private:
    VirtualKeyboard *m_kb;
    QString m_down;
    QTimer *m_repeat;
};

// ── Keyboard ────────────────────────────────────────────────────────────────

VirtualKeyboard::VirtualKeyboard(QMainWindow *mainWindow) : QWidget(nullptr), m_mw(mainWindow) {
    setObjectName(QStringLiteral("onScreenKeyboard"));
    setFocusPolicy(Qt::NoFocus);
    setAttribute(Qt::WA_StyledBackground, true);

    // Floating: a frameless tool window that is never activated, so the
    // editor keeps the caret and keyboard focus while keys are clicked.
    m_shell = new QWidget(mainWindow, Qt::Tool | Qt::FramelessWindowHint |
                                          Qt::WindowDoesNotAcceptFocus);
    m_shell->setObjectName(QStringLiteral("onScreenKeyboardWindow"));
    m_shell->setAttribute(Qt::WA_ShowWithoutActivating, true);
    m_shell->setAttribute(Qt::WA_StyledBackground, true);
    m_shell->setFocusPolicy(Qt::NoFocus);
    m_shell->setWindowTitle(tr("On-Screen Keyboard"));
    auto *shellLay = new QVBoxLayout(m_shell);
    shellLay->setContentsMargins(1, 1, 1, 1);
    auto *grip = new QSizeGrip(m_shell);
    grip->setObjectName(QStringLiteral("onScreenKeyboardGrip"));
    grip->setFixedSize(16, 16);
    m_shell->installEventFilter(this);

    m_dock = new QDockWidget(mainWindow);
    m_dock->setObjectName(QStringLiteral("onScreenKeyboardDock"));
    m_dock->setWindowTitle(tr("On-Screen Keyboard"));
    m_dock->setTitleBarWidget(new QWidget(m_dock));
    m_dock->setFeatures(QDockWidget::NoDockWidgetFeatures);
    m_dock->setAllowedAreas(Qt::BottomDockWidgetArea);
    m_dock->setFocusPolicy(Qt::NoFocus);
    m_dock->installEventFilter(this);
    mainWindow->addDockWidget(Qt::BottomDockWidgetArea, m_dock);
    m_dock->hide();

    m_saveTimer = new QTimer(this);
    m_saveTimer->setSingleShot(true);
    m_saveTimer->setInterval(600);
    connect(m_saveTimer, &QTimer::timeout, this, &VirtualKeyboard::saveState);
    m_unlightTimer = new QTimer(this);
    m_unlightTimer->setSingleShot(true);
    connect(m_unlightTimer, &QTimer::timeout, this, [this]() {
        m_lit.clear();
        m_keys->update();
    });

    buildUi();
    loadState();
    shellLay->addWidget(this);
    connect(qApp, &QApplication::focusChanged, this, [this](QWidget *, QWidget *now) {
        QWidget *t = editableTarget(now);
        if (t && !isSensitive(t) && belongsHere(t) && !isAncestorOf(t)) m_target = t;
        updateImBypass();
    });
    // Another window in use (a dialog opened or closed): the keyboard may
    // have to move onto it or back (rehome); after the change has settled.
    m_rehomeTimer = new QTimer(this);
    m_rehomeTimer->setSingleShot(true);
    m_rehomeTimer->setInterval(0);
    connect(m_rehomeTimer, &QTimer::timeout, this, [this]() { rehome(); });
    connect(qApp, &QGuiApplication::focusWindowChanged, this, [this](QWindow *w) {
        // The keyboard never takes focus; where showing it activated it
        // anyway (it is re-shown on each move), the window in use gets it back.
        if (w && w == m_shell->windowHandle()) {
            if (m_lastFocusWindow && m_lastFocusWindow != w && m_lastFocusWindow->isVisible())
                m_lastFocusWindow->requestActivate();
            return;
        }
        if (w) m_lastFocusWindow = w;
        if (m_open) m_rehomeTimer->start();
    });
    applyTheme();
}

VirtualKeyboard::~VirtualKeyboard() {
    if (m_filterInstalled) qApp->removeEventFilter(this);
    if (m_imTarget) m_imTarget->setAttribute(Qt::WA_InputMethodEnabled, m_imWasEnabled);
    if (m_host) m_host->removeEventFilter(this);
}

void VirtualKeyboard::buildUi() {
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);
    auto *body = new QVBoxLayout;
    body->setContentsMargins(12, 8, 12, 10);
    body->setSpacing(8);

    const auto tool = [this](const QString &text) {
        auto *b = new QToolButton(this);
        b->setText(text);
        b->setFocusPolicy(Qt::NoFocus);
        b->setToolButtonStyle(Qt::ToolButtonTextOnly);
        return b;
    };

    // Top bar: drag handle (floating), dock/float, transparency.
    m_dragBar = new QWidget(this);
    m_dragBar->setObjectName(QStringLiteral("vkbDragBar"));
    m_dragBar->setAttribute(Qt::WA_StyledBackground, true);
    m_dragBar->installEventFilter(this);
    auto *bar = m_barLay = new QHBoxLayout(m_dragBar);
    bar->setContentsMargins(10, 5, 10, 5);
    bar->setSpacing(8);
    m_grip = new QLabel(QStringLiteral("⋮⋮"), m_dragBar);
    m_grip->setObjectName(QStringLiteral("vkbGrip"));
    m_hint = new QLabel(tr("Drag to move · resize from the corner"), m_dragBar);
    m_hint->setObjectName(QStringLiteral("vkbHint"));

    for (QLabel *lab : {m_grip, m_hint}) lab->setAttribute(Qt::WA_TransparentForMouseEvents);
    m_dockBtn = tool(QString());
    m_dockBtn->setObjectName(QStringLiteral("vkbDockButton"));
    connect(m_dockBtn, &QToolButton::clicked, this, [this]() { setDocked(!m_docked); });
    m_transBtn = tool(tr("Transparent"));
    m_transBtn->setObjectName(QStringLiteral("vkbTransparentButton"));
    m_transBtn->setCheckable(true);
    m_transBtn->setToolTip(tr("Let the editor show through the floating keyboard"));
    connect(m_transBtn, &QToolButton::toggled, this, [this](bool on) { setTransparent(on); });
    m_opacitySlider = new QSlider(Qt::Horizontal, m_dragBar);
    m_opacitySlider->setObjectName(QStringLiteral("vkbOpacitySlider"));
    m_opacitySlider->setRange(40, 100);
    m_opacitySlider->setFixedWidth(110);
    m_opacitySlider->setFocusPolicy(Qt::NoFocus);
    m_opacitySlider->setAccessibleName(tr("Opacity"));
    m_opacitySlider->setToolTip(tr("Opacity"));
    connect(m_opacitySlider, &QSlider::valueChanged, this,
            [this](int v) { setOpacityPercent(v); });
    bar->addWidget(m_grip);
    bar->addWidget(m_hint);
    bar->addStretch(1);
    bar->addWidget(m_dockBtn);
    bar->addWidget(m_transBtn);
    bar->addWidget(m_opacitySlider);
    outer->addWidget(m_dragBar);

    // Title row: layout, input mode, last key, close.
    auto *head = m_headLay = new QHBoxLayout;
    head->setSpacing(10);
    m_title = new QLabel(tr("On-Screen Keyboard"), this);
    m_title->setObjectName(QStringLiteral("vkbTitle"));
    QFont tf = m_title->font();
    tf.setWeight(QFont::DemiBold);
    m_title->setFont(tf);
    m_layoutCombo = new QComboBox(this);
    m_layoutCombo->setObjectName(QStringLiteral("vkbLayoutCombo"));
    m_layoutCombo->setFocusPolicy(Qt::NoFocus);
    m_layoutCombo->setAccessibleName(tr("Layout"));
    m_layoutCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_layoutCombo->setMinimumContentsLength(14);
    for (const QString &id : Vk::layoutIds()) {
        const Vk::Layout &l = Vk::layout(id);
        if (!l.isValid()) continue;
        m_layoutCombo->addItem(l.name, id);
        m_layoutCombo->setItemData(m_layoutCombo->count() - 1, l.english, Qt::ToolTipRole);
    }
    connect(m_layoutCombo, QOverload<int>::of(&QComboBox::activated), this,
            [this](int i) { setLayoutId(m_layoutCombo->itemData(i).toString()); });
    m_clickBtn = tool(tr("Click with the mouse"));
    m_clickBtn->setObjectName(QStringLiteral("vkbClickMode"));
    m_physBtn = tool(tr("Type on your keyboard"));
    m_physBtn->setObjectName(QStringLiteral("vkbPhysicalMode"));
    m_physBtn->setToolTip(tr("Each key you press on your own keyboard types the key in the same "
                             "place on this layout. Shortcuts with Ctrl, Alt or Cmd work as usual."));
    for (QToolButton *b : {m_clickBtn, m_physBtn}) b->setCheckable(true);
    connect(m_clickBtn, &QToolButton::clicked, this, [this]() { setMode(ClickMode); });
    connect(m_physBtn, &QToolButton::clicked, this, [this]() { setMode(PhysicalMode); });
    auto *seg = new QHBoxLayout;
    seg->setSpacing(0);
    seg->addWidget(m_clickBtn);
    seg->addWidget(m_physBtn);
    m_pressed = new QLabel(this);
    m_pressed->setObjectName(QStringLiteral("vkbPressed"));
    m_closeBtn = tool(QString());
    m_closeBtn->setObjectName(QStringLiteral("vkbClose"));
    m_closeBtn->setIcon(style()->standardIcon(QStyle::SP_TitleBarCloseButton));
    m_closeBtn->setToolButtonStyle(Qt::ToolButtonIconOnly);
    m_closeBtn->setToolTip(tr("Close the keyboard"));
    m_closeBtn->setAccessibleName(tr("Close the keyboard"));
    connect(m_closeBtn, &QToolButton::clicked, this, &VirtualKeyboard::dismiss);
    for (QLabel *lab : {m_hint, m_title, m_pressed}) lab->setMinimumWidth(1);  // fitHeader hides them
    head->addWidget(m_title);
    head->addWidget(m_layoutCombo);
    head->addLayout(seg);
    head->addStretch(1);
    head->addWidget(m_pressed);
    head->addWidget(m_closeBtn);
    body->addLayout(head);

    m_keys = new VkKeyArea(this);
    body->addWidget(m_keys, 1);
    outer->addLayout(body, 1);
}

void VirtualKeyboard::loadState() {
    const Config &cfg = Config::instance();
    QString id = cfg.vkbLayout;
    if (!Vk::layoutIds().contains(id)) id = Vk::defaultLayoutFor(cfg.uiLanguage);
    m_layoutId.clear();
    setLayoutId(id);
    m_mode = cfg.vkbMode == QLatin1String("physical") ? PhysicalMode : ClickMode;
    m_docked = cfg.vkbDocked;
    m_transparent = cfg.vkbTransparent;
    m_opacity = qBound(40, cfg.vkbOpacity, 100);
    if (cfg.vkbW > 0 && cfg.vkbH > 0) m_floatRect = QRect(cfg.vkbX, cfg.vkbY, cfg.vkbW, cfg.vkbH);
    m_dockHeight = cfg.vkbDockHeight;
    syncHeader();
}

void VirtualKeyboard::saveState() {
    Config &cfg = Config::instance();
    if (m_shell->isVisible()) m_floatRect = m_shell->geometry();
    if (m_docked && m_dock->isVisible()) m_dockHeight = m_dock->height();
    cfg.vkbLayout = m_layoutId;
    cfg.vkbMode = m_mode == PhysicalMode ? QStringLiteral("physical") : QStringLiteral("click");
    cfg.vkbDocked = m_docked;
    cfg.vkbTransparent = m_transparent;
    cfg.vkbOpacity = m_opacity;
    if (m_floatRect.isValid()) {
        cfg.vkbX = m_floatRect.x();
        cfg.vkbY = m_floatRect.y();
        cfg.vkbW = m_floatRect.width();
        cfg.vkbH = m_floatRect.height();
    }
    cfg.vkbDockHeight = m_dockHeight;
    cfg.save();
}

void VirtualKeyboard::scheduleSave() { m_saveTimer->start(); }

QRect VirtualKeyboard::clampToScreens(const QRect &want, const QVector<QRect> &screens,
                                      const QRect &primary) {
    const QRect home = primary.isValid() ? primary
                       : screens.isEmpty() ? QRect(0, 0, 1280, 800)
                                           : screens.first();
    if (want.isValid()) {
        // The top strip holds the drag bar, Dock and Close: all of it on one screen.
        const QRect strip(want.x(), want.y(), want.width(), qMin(want.height(), 96));
        const QRect *best = nullptr;
        int bestArea = 0;
        QRegion all;
        for (const QRect &s : screens) all += s;
        if ((QRegion(strip) - all).isEmpty()) return want;  // across a monitor seam is fine
        for (const QRect &s : screens) {
            const QRect inter = s.intersected(want);
            const int area = inter.isValid() ? inter.width() * inter.height() : 0;
            if (area > bestArea) best = &s, bestArea = area;
        }
        if (best && bestArea >= 100 * 100) {
            const QRect &s = *best;
            const int w = qMin(want.width(), s.width());
            const int h = qMin(want.height(), s.height());
            return QRect(qBound(s.left(), want.x(), s.right() + 1 - w),
                         qBound(s.top(), want.y(), s.bottom() + 1 - h), w, h);
        }
    }
    int w = want.isValid() ? want.width() : 920;
    int h = want.isValid() ? want.height() : 400;
    w = qBound(qMin(440, home.width()), w, home.width() * 9 / 10);
    h = qBound(qMin(220, home.height()), h, home.height() * 9 / 10);
    return QRect(home.x() + (home.width() - w) / 2, home.y() + home.height() - h - home.height() / 20,
                 w, h);
}

void VirtualKeyboard::place() {
    QVector<QRect> screens;
    for (QScreen *s : QGuiApplication::screens()) screens << s->availableGeometry();
    QScreen *prim = QGuiApplication::primaryScreen();
    m_shell->setGeometry(
        clampToScreens(m_floatRect, screens, prim ? prim->availableGeometry() : QRect()));
}

void VirtualKeyboard::open() { openFor(nullptr); }

void VirtualKeyboard::openFor(QWidget *window) {
    m_open = true;
    setHost(wantedHost(window ? window->window() : nullptr));
    showInPlace();
    applyTheme();  // re-polish after the move; a first float kept the default look
    applyOpacity();
    syncHeader();
    updateFilter();
    updateImBypass();
    emit openChanged(true);
}

// Docked at the bottom of the main window, or floating: on the main window,
// or on the window it serves now (host()).
void VirtualKeyboard::showInPlace() {
    QWidget *owner = m_host ? m_host.data() : m_mw;
    if (m_shell->parentWidget() != owner) {
        m_shell->hide();
        m_shell->setParent(owner, m_shell->windowFlags());
    }
    if (!floatsNow()) {
        m_shell->hide();
        m_dock->setWidget(this);
        m_dock->show();
        // At most 40 % of the window, so the editor keeps room; keys scale down.
        const int h = qMin(m_dockHeight > 120 ? m_dockHeight : 330, qMax(170, m_mw->height() * 2 / 5));
        m_mw->resizeDocks({m_dock}, {h}, Qt::Vertical);
    } else {
        m_dock->hide();
        m_shell->layout()->addWidget(this);
        place();
        m_shell->show();
        m_shell->raise();
    }
    show();
}

void VirtualKeyboard::setHost(QWidget *w) {
    if (w == m_host) return;
    if (m_host) m_host->removeEventFilter(this);
    m_host = w;
    if (w) w->installEventFilter(this);  // its Hide: back before it can take the keyboard with it
}

// The window the keyboard must float on to be usable, or null for its own
// place. A modal dialog blocks every other window, so it is the one. A
// docked keyboard serves the window in use (`preferred`, else the active
// one) when that is a separate window of the app; while the app has no
// active window (another app is in front) it stays where it is.
QWidget *VirtualKeyboard::wantedHost(QWidget *preferred) const {
    const auto usable = [this](QWidget *w) {
        if (!w || !w->isWindow() || w == m_mw || w == m_shell || !w->isVisible() ||
            w->testAttribute(Qt::WA_DontShowOnScreen) || !belongsHere(w))
            return false;
        const Qt::WindowType t = w->windowType();
        return t == Qt::Dialog || t == Qt::Window || t == Qt::Sheet;
    };
    if (QWidget *modal = QApplication::activeModalWidget()) return usable(modal) ? modal : nullptr;
    if (!m_docked) return nullptr;
    if (usable(preferred)) return preferred;
    QWidget *active = QApplication::activeWindow();
    if (!active || active == m_shell) return usable(m_host) ? m_host.data() : nullptr;
    return usable(active) ? active : nullptr;
}

void VirtualKeyboard::rehome(QWidget *preferred) {
    if (!m_open) return;
    QWidget *want = wantedHost(preferred);
    if (want == m_host) return;
    setHost(want);
    showInPlace();
    applyOpacity();
    syncHeader();
}

void VirtualKeyboard::dismiss() {
    if (!m_open) return;
    saveState();
    m_open = false;
    stopComposer();
    m_shell->hide();
    m_dock->hide();
    // Never left inside a dialog that may be deleted.
    setHost(nullptr);
    if (m_shell->parentWidget() != m_mw) m_shell->setParent(m_mw, m_shell->windowFlags());
    m_engine.clearDead();
    m_shift = m_altgr = m_physShift = m_physAltGr = false;
    m_physDown.clear();
    updateFilter();
    updateImBypass();
    emit openChanged(false);
}

void VirtualKeyboard::setLayoutId(const QString &id) {
    const Vk::Layout &l = Vk::layout(id);
    if (!l.isValid() || id == m_layoutId) return;
    stopComposer();
    m_layoutId = id;
    m_engine.setLayout(&l);
    m_altgr = false;
    const int i = m_layoutCombo->findData(id);
    if (i >= 0) m_layoutCombo->setCurrentIndex(i);
    m_pressed->clear();
    m_keys->update();
    scheduleSave();
}

void VirtualKeyboard::setMode(Mode m) {
    stopComposer();
    m_engine.clearDead();
    m_mode = m;
    m_shift = m_altgr = m_physShift = m_physAltGr = false;
    m_physDown.clear();
    updateImBypass();
    syncHeader();
    updateFilter();
    m_keys->update();
    scheduleSave();
}

void VirtualKeyboard::setDocked(bool on) {
    if (m_open && on != m_docked && m_shell->isVisible()) m_floatRect = m_shell->geometry();
    if (m_open && m_docked && m_dock->isVisible()) m_dockHeight = m_dock->height();
    m_docked = on;
    if (m_open) open();
    syncHeader();
    scheduleSave();
}

void VirtualKeyboard::setTransparent(bool on) {
    m_transparent = on;
    applyOpacity();
    syncHeader();
    scheduleSave();
}

void VirtualKeyboard::setOpacityPercent(int percent) {
    m_opacity = qBound(40, percent, 100);
    applyOpacity();
    syncHeader();
    scheduleSave();
}

void VirtualKeyboard::applyOpacity() {
    m_shell->setWindowOpacity(m_transparent && floatsNow() ? m_opacity / 100.0 : 1.0);
}

void VirtualKeyboard::syncHeader() {
    const QSignalBlocker b1(m_transBtn), b2(m_opacitySlider);
    m_clickBtn->setChecked(m_mode == ClickMode);
    m_physBtn->setChecked(m_mode == PhysicalMode);
    m_dockBtn->setText(m_docked ? tr("Float") : tr("Dock at bottom"));
    m_dockBtn->setToolTip(m_docked ? tr("Undock into a window you can move")
                                   : tr("Dock the keyboard at the bottom of the window"));
    // Docked: no drag bar; Float sits next to Close. On a dialog it floats
    // whatever the setting, and docking is for the main window only.
    const bool docked = !floatsNow();
    QHBoxLayout *home = docked ? m_headLay : m_barLay;
    if (home->indexOf(m_dockBtn) < 0) {
        m_barLay->removeWidget(m_dockBtn);
        m_headLay->removeWidget(m_dockBtn);
        home->insertWidget(home->indexOf(docked ? static_cast<QWidget *>(m_closeBtn) : m_transBtn),
                           m_dockBtn);
    }
    m_dockBtn->setVisible(!m_host);
    m_dragBar->setVisible(!docked);
    m_transBtn->setVisible(!docked);
    m_transBtn->setChecked(m_transparent);
    m_opacitySlider->setVisible(!docked && m_transparent);
    m_opacitySlider->setValue(m_opacity);
    fitHeader();
}

// Labels that do not fit step aside (last key, hint, title) instead of
// forcing a wide window; the keys scale down with it.
void VirtualKeyboard::fitHeader() {
    const int avail = width() - 24;
    const auto need = [](std::initializer_list<QWidget *> ws) {
        int w = 0;
        for (QWidget *x : ws) w += x->sizeHint().width() + 10;
        return w;
    };
    const int fixed = need({m_layoutCombo, m_clickBtn, m_physBtn, m_closeBtn}) +
                      (!floatsNow() ? need({m_dockBtn}) : 0);
    m_title->setVisible(fixed + need({m_title}) <= avail);
    m_pressed->setVisible(fixed + need({m_title, m_pressed}) <= avail);
    if (floatsNow()) {
        const int bar = need({m_grip, m_dockBtn, m_transBtn}) + (m_transparent ? 120 : 0) + 20;
        m_hint->setVisible(bar + need({m_hint}) <= width());
    }
}

void VirtualKeyboard::resizeEvent(QResizeEvent *ev) {
    QWidget::resizeEvent(ev);
    fitHeader();
}

void VirtualKeyboard::applyTheme() {
    resolveColors();
    const VkColors &c = colors();
    const QString btn = QStringLiteral(
        "QToolButton { background: %1; color: %2; border: 1px solid %3; border-radius: 6px;"
        " padding: 3px 10px; min-height: 22px; }"
        "QToolButton:hover { border-color: %4; }"
        "QToolButton:checked { background: %4; color: %5; border-color: %4; }")
        .arg(c.key.name(), c.text.name(), c.keyBorder.name(), c.accent.name(), c.accentText.name());
    setStyleSheet(QStringLiteral("#onScreenKeyboard { background: %1; }"
                                 "QLabel { color: %2; background: transparent; }"
                                 "QComboBox { background: %3; color: %2; border: 1px solid %4;"
                                 " border-radius: 6px; padding: 3px 10px; }"
                                 "QComboBox QAbstractItemView { background: %3; color: %2;"
                                 " selection-background-color: %5; selection-color: %6; }")
                      .arg(c.panel.name(), c.text.name(), c.key.name(), c.keyBorder.name(),
                           c.accent.name(), c.accentText.name()) +
                  btn +
                  QStringLiteral("#vkbDragBar { background: %1; border-bottom: 1px solid %2; }"
                                 "#vkbHint, #vkbGrip, #vkbPressed { color: %3; }")
                      .arg(c.bar.name(), c.border.name(), c.shiftText.name()));
    m_shell->setStyleSheet(QStringLiteral("#onScreenKeyboardWindow { background: %1;"
                                          " border: 1px solid %2; }")
                               .arg(c.panel.name(), c.border.name()));
    m_dock->setStyleSheet(QStringLiteral("QDockWidget { background: %1; border-top: 1px solid %2; }")
                              .arg(c.panel.name(), c.border.name()));
    m_keys->update();
}

void VirtualKeyboard::updateFilter() {
    const bool want = m_open && m_mode == PhysicalMode;
    if (want == m_filterInstalled) return;
    if (want) qApp->installEventFilter(this);
    else qApp->removeEventFilter(this);
    m_filterInstalled = want;
}

// A window of this main window, or a window of no main window (a dialog or
// panel opened without a parent); not another main window's.
bool VirtualKeyboard::belongsHere(QWidget *w) const {
    for (QWidget *p = w ? w->window() : nullptr; p; p = p->parentWidget() ? p->parentWidget()->window() : nullptr) {
        if (p == m_mw) return true;
        if (p->inherits("MainWindow")) return false;
    }
    return w != nullptr;
}

// The focused field; nothing when focus is on something else (a button, a
// password). Only with no focus at all: the last field, then the editor.
QWidget *VirtualKeyboard::target() const {
    QWidget *fw = QApplication::focusWidget();
    if (fw && !isAncestorOf(fw)) {
        QWidget *t = belongsHere(fw) ? editableTarget(fw) : nullptr;
        return t && !isSensitive(t) ? t : nullptr;
    }
    if (m_target && m_target->isVisible() && !isSensitive(m_target)) return m_target;
    return m_fallback ? m_fallback() : nullptr;
}

bool VirtualKeyboard::sensitiveFocus() const {
    QWidget *fw = QApplication::focusWidget();
    return fw && (isSensitive(fw) || isSensitive(editableTarget(fw)));
}

// Physical mode reads keys by position, so the platform input context (OS
// dead keys, compose) must not eat them first; restored when it ends.
void VirtualKeyboard::updateImBypass() {
    QWidget *want = nullptr;
    if (m_open && m_mode == PhysicalMode) {
        QWidget *fw = QApplication::focusWidget();
        QWidget *t = fw && belongsHere(fw) && !isAncestorOf(fw) ? editableTarget(fw) : nullptr;
        if (t && !isSensitive(t) && !isNumericField(t) && !isReadOnly(t)) want = fw;
    }
    if (want == m_imTarget) return;
    if (m_imTarget) m_imTarget->setAttribute(Qt::WA_InputMethodEnabled, m_imWasEnabled);
    m_imTarget = want;
    if (want) {
        m_imWasEnabled = want->testAttribute(Qt::WA_InputMethodEnabled);
        want->setAttribute(Qt::WA_InputMethodEnabled, false);
    }
    QGuiApplication::inputMethod()->update(Qt::ImEnabled);
}

QWidget *VirtualKeyboard::keyArea() const { return m_keys; }

QRect VirtualKeyboard::keyRect(const QString &id) const {
    for (const VkKeyArea::Cell &c : m_keys->cells())
        if (c.id == id) return c.rect.toAlignedRect();
    return QRect();
}

QStringList VirtualKeyboard::keyIds() const {
    QStringList out;
    for (const VkKeyArea::Cell &c : m_keys->cells())
        if (c.id != QLatin1String("quicklabel")) out << c.id;
    return out;
}

QStringList VirtualKeyboard::clippedKeys() const {
    QStringList out;
    for (const VkKeyArea::Cell &c : m_keys->cells()) out << m_keys->drawCell(nullptr, c);
    return out;
}

int VirtualKeyboard::mainFontPixelSize() const { return qRound(mainLegendPx(m_keys->keyHeight())); }

QString VirtualKeyboard::pressedText() const { return m_pressed->text(); }

void VirtualKeyboard::light(const QString &id, int ms) {
    m_lit = id;
    m_keys->update();
    if (ms > 0) m_unlightTimer->start(ms);
    else m_unlightTimer->stop();
}

void VirtualKeyboard::setPressedLabel(const QString &pos, const QString &out) {
    if (out.isEmpty()) return;
    m_pressed->setText(tr("Key pressed: %1").arg(Vk::usLabel(pos) + QStringLiteral(" → ") + out));
    fitHeader();
}

void VirtualKeyboard::pressKey(const QString &id) {
    if (sensitiveFocus()) return;
    const bool typing = id != QLatin1String("shift") && id != QLatin1String("altgr");
    if (typing && !target()) {
        m_pressed->setText(tr("Click a text field first"));
        fitHeader();
        return;
    }
    m_engine.setAsciiDigits(Config::instance().uiNumerals == npNumeralsLatin());
    const bool compose = m_engine.layout() && !m_engine.layout()->compose.isEmpty();
    if (id == QLatin1String("shift")) {
        m_shift = !m_shift;
    } else if (id == QLatin1String("altgr")) {
        m_altgr = !m_altgr;
    } else if (id == QLatin1String("space")) {
        if (compose) sendKey(Qt::Key_Space, QStringLiteral(" "));
        else run(m_engine.space());
    } else if (id == QLatin1String("backspace")) {
        if (!m_engine.pendingDead().isEmpty()) m_engine.clearDead();
        else sendKey(Qt::Key_Backspace);
    } else if (id == QLatin1String("enter")) {
        m_engine.clearDead();
        if (!compose && qobject_cast<QsciScintilla *>(target())) insertText(QStringLiteral("\n"));
        else sendKey(Qt::Key_Return, QStringLiteral("\r"));
    } else if (id.startsWith(QLatin1String("quick:"))) {
        run(m_engine.quick(id.mid(6).toInt()));
    } else if (Vk::allPositions().contains(id)) {
        handlePosition(id, m_shift, m_altgr);
        m_shift = m_altgr = false;  // one-shot latches
    } else {
        return;
    }
    light(id, 160);
}

void VirtualKeyboard::handlePosition(const QString &pos, bool shift, bool altgr) {
    const Vk::Layout *l = m_engine.layout();
    if (!l) return;
    const Vk::Action a = m_engine.press(pos, shift, altgr);
    const Vk::KeyOut o = l->out(pos, shift, altgr);
    setPressedLabel(pos, m_engine.label(o));
    run(a, o.kind == Vk::KeyOut::Text ? o.text : QString());
}

void VirtualKeyboard::run(const Vk::Action &a, const QString &fallback) {
    const Vk::Layout *l = m_engine.layout();
    switch (a.type) {
    case Vk::Action::None:
        return;
    case Vk::Action::Commit:
        stopComposer();  // a pending syllable goes in first
        insertText(a.text);
        return;
    case Vk::Action::Compose:
        // Where the composer does not compose, the key types its own letter.
        if (!feedComposer(a.text)) {
            stopComposer();
            insertText(fallback.isEmpty() ? a.text : fallback);
        }
        return;
    case Vk::Action::Voice:
        stopComposer();
        joinMark(a.text == QStringLiteral("゛") ? 0x3099 : 0x309A, a.text);
        return;
    case Vk::Action::Tone: {
        if (l && !l->compose.isEmpty() && composer()->isComposing() && feedComposer(a.text)) return;
        static const ushort marks[] = {0x0304, 0x0301, 0x030C, 0x0300};
        const int n = a.text.at(0).unicode() - '1';
        if (n >= 0 && n < 4) joinMark(marks[n], QString(QChar(marks[n])));
        return;
    }
    }
}

void VirtualKeyboard::insertText(const QString &text) {
    QWidget *t = target();
    if (!t || text.isEmpty() || isReadOnly(t)) return;
    if (auto *s = qobject_cast<QsciScintilla *>(t)) {
        NpTextCommit::commit(s, text);
    } else if (auto *le = qobject_cast<QLineEdit *>(t)) {
        le->insert(text);
    } else if (auto *pe = qobject_cast<QPlainTextEdit *>(t)) {
        pe->insertPlainText(text);
    } else if (auto *te = qobject_cast<QTextEdit *>(t)) {
        te->insertPlainText(text);
    }
}

// Joins a combining mark (kana voicing, pinyin tone) to the character before
// the caret when Unicode has the composed letter; else types `spacing`.
void VirtualKeyboard::joinMark(ushort mark, const QString &spacing) {
    QWidget *t = target();
    if (!t || isReadOnly(t)) return;
    const auto composeWith = [mark](const QString &prev) {
        if (prev.isEmpty()) return QString();
        const QString c = (prev + QChar(mark)).normalized(QString::NormalizationForm_C);
        return c.size() == prev.size() && c != prev ? c : QString();
    };
    if (auto *s = qobject_cast<QsciScintilla *>(t)) {
        const long pos = s->SendScintilla(QsciScintillaBase::SCI_GETCURRENTPOS);
        const long anchor = s->SendScintilla(QsciScintillaBase::SCI_GETANCHOR);
        const long prev = s->SendScintilla(QsciScintillaBase::SCI_POSITIONBEFORE, pos);
        const QString joined = pos == anchor && prev < pos ? composeWith(s->text(int(prev), int(pos))) : QString();
        if (!joined.isEmpty()) {
            s->SendScintilla(QsciScintillaBase::SCI_SETSEL, prev, pos);
            NpTextCommit::commit(s, joined);
            return;
        }
    } else if (auto *le = qobject_cast<QLineEdit *>(t)) {
        const int c = le->cursorPosition();
        const QString joined = !le->hasSelectedText() && c > 0 ? composeWith(le->text().mid(c - 1, 1)) : QString();
        if (!joined.isEmpty()) {
            le->setSelection(c - 1, 1);
            le->insert(joined);
            return;
        }
    } else {
        QTextCursor cur;
        if (auto *pe = qobject_cast<QPlainTextEdit *>(t)) cur = pe->textCursor();
        else if (auto *te = qobject_cast<QTextEdit *>(t)) cur = te->textCursor();
        if (!cur.isNull() && !cur.hasSelection() && cur.position() > 0) {
            cur.movePosition(QTextCursor::Left, QTextCursor::KeepAnchor);
            const QString joined = composeWith(cur.selectedText());
            if (!joined.isEmpty()) {
                cur.insertText(joined);
                return;
            }
        }
    }
    insertText(spacing);
}

TypingComposer *VirtualKeyboard::composer() {
    if (!m_composer) {
        m_composer = new TypingComposer(
            [](const QString &scheme, const QString &input, bool nativeDigits) {
                return RustCore::translitConvert(scheme, input, nativeDigits);
            },
            this);
        connect(m_composer, &TypingComposer::wordPicked, this, &VirtualKeyboard::wordPicked);
    }
    return m_composer;
}

// Types US Latin `latin` into the target through the composer (as if typed
// on a US keyboard with phonetic typing on); false when it would not compose.
bool VirtualKeyboard::feedComposer(const QString &latin) {
    const Vk::Layout *l = m_engine.layout();
    QWidget *t = target();
    if (!l || l->compose.isEmpty() || !t || isReadOnly(t) || latin.isEmpty()) return false;
    if (m_composeTarget && m_composeTarget != t) stopComposer();
    TypingComposer *tc = composer();
    const bool composing = tc->isComposing() && tc->target() == t;
    if (!composing) {
        auto *ed = qobject_cast<QsciScintilla *>(t);
        if (ed && !TypingComposer::composeAllowedAt(ed)) return false;
    }
    if (tc->scheme() != l->compose) {
        tc->setScheme(l->compose);
        for (const RustCore::TranslitScheme &sc : RustCore::translitSchemes()) {
            if (sc.id != l->compose) continue;
            tc->setWordChars(sc.wordChars);
            tc->setNativeDigits(sc.nativeDigits &&
                                Config::instance().uiNumerals != npNumeralsLatin());
        }
    }
    tc->setEnabled(true);
    if (m_composeTarget != t) {
        tc->attach(t);
        // First in line on this widget, ahead of the window's own composer.
        t->removeEventFilter(tc);
        t->installEventFilter(tc);
        // Ahead of that: a key from the real keyboard in click mode ends the
        // composition (committed as is) and types as usual.
        m_composeGuard = new FnFilter(
            [this](QObject *, QEvent *e) {
                if ((e->type() == QEvent::KeyPress || e->type() == QEvent::ShortcutOverride) &&
                    !m_sending && m_mode == ClickMode &&
                    !isModifierOnly(static_cast<QKeyEvent *>(e)->key()))
                    stopComposer();
                // An OS input method's text: the pending syllable goes in first.
                if (e->type() == QEvent::InputMethod && !m_sending && !NpTextCommit::inProgress() &&
                    !static_cast<QInputMethodEvent *>(e)->commitString().isEmpty())
                    stopComposer();
                return false;
            },
            this);
        t->installEventFilter(m_composeGuard);
        m_composeTarget = t;
    }
    QString keyText;
    const int key = NpTextCommit::keyFor(latin, &keyText);
    const QScopedValueRollback<bool> guard(m_sending, true);
    QKeyEvent press(QEvent::KeyPress, key, Qt::NoModifier, keyText);
    QCoreApplication::sendEvent(t, &press);
    QKeyEvent release(QEvent::KeyRelease, key, Qt::NoModifier, keyText);
    QCoreApplication::sendEvent(t, &release);
    return true;
}

// Commits what is pending and takes the composer off its widget entirely.
void VirtualKeyboard::stopComposer() {
    if (!m_composer) return;
    TypingComposer *tc = m_composer;
    m_composer = nullptr;
    tc->commitPending();
    tc->setEnabled(false);
    if (QWidget *t = m_composeTarget) {
        t->removeEventFilter(tc);
        if (auto *area = qobject_cast<QAbstractScrollArea *>(t))
            area->viewport()->removeEventFilter(tc);
        if (m_composeGuard) t->removeEventFilter(m_composeGuard);
    }
    if (m_composeGuard) m_composeGuard->deleteLater();
    m_composeGuard = nullptr;
    m_composeTarget = nullptr;
    tc->deleteLater();  // may be inside its own event filter
}

void VirtualKeyboard::sendKey(int key, const QString &text) {
    QWidget *t = target();
    if (!t) return;
    const QScopedValueRollback<bool> guard(m_sending, true);
    QKeyEvent press(QEvent::KeyPress, key, Qt::NoModifier, text);
    QCoreApplication::sendEvent(t, &press);
    QKeyEvent release(QEvent::KeyRelease, key, Qt::NoModifier, text);
    QCoreApplication::sendEvent(t, &release);
}

bool VirtualKeyboard::eventFilter(QObject *obj, QEvent *ev) {
    if (obj == m_shell) {
        if ((ev->type() == QEvent::Resize || ev->type() == QEvent::Move) && m_shell->isVisible()) {
            m_floatRect = m_shell->geometry();
            if (auto *g = m_shell->findChild<QSizeGrip *>())
                g->move(m_shell->width() - g->width() - 2, m_shell->height() - g->height() - 2), g->raise();
            scheduleSave();
        }
        return false;
    }
    if (obj == m_host && obj->isWidgetType()) {
        // The window the keyboard floats on closes: back to its place now,
        // inside this event (a deleted dialog would delete its children).
        if (ev->type() == QEvent::Hide && !static_cast<QWidget *>(obj)->isVisible()) {
            setHost(nullptr);
            if (m_open) {
                rehome();
                if (!m_host) {
                    showInPlace();
                    applyOpacity();
                    syncHeader();
                }
            } else if (m_shell->parentWidget() != m_mw) {
                m_shell->setParent(m_mw, m_shell->windowFlags());
            }
        }
        return false;
    }
    if (obj == m_dock) {
        if (ev->type() == QEvent::Resize && m_docked && m_dock->isVisible()) {
            m_dockHeight = m_dock->height();
            scheduleSave();
        }
        return false;
    }
    if (ev->type() == QEvent::ApplicationStateChange || ev->type() == QEvent::WindowDeactivate) {
        // A Shift or AltGr released in another window never reaches us.
        m_physShift = m_physAltGr = false;
        m_physDown.clear();
    }
    if (obj == m_dragBar && floatsNow()) {
        switch (ev->type()) {
        case QEvent::MouseButtonPress: {
            auto *me = static_cast<QMouseEvent *>(ev);
            if (me->button() == Qt::LeftButton) {
                m_dragging = true;
                m_dragOffset = me->globalPos() - m_shell->frameGeometry().topLeft();
                return true;
            }
            break;
        }
        case QEvent::MouseMove:
            if (m_dragging) {
                m_shell->move(static_cast<QMouseEvent *>(ev)->globalPos() - m_dragOffset);
                return true;
            }
            break;
        case QEvent::MouseButtonRelease:
            if (m_dragging) {
                m_dragging = false;
                scheduleSave();
                return true;
            }
            break;
        default:
            break;
        }
        return false;
    }
    if (ev->type() == QEvent::KeyPress || ev->type() == QEvent::KeyRelease)
        return physicalKey(obj, ev);
    return false;
}

// Physical mode: a character key typed in an editor or text field of this
// window is read by its position and typed through the layout instead.
bool VirtualKeyboard::physicalKey(QObject *obj, QEvent *ev) {
    auto *ke = static_cast<QKeyEvent *>(ev);
    const bool press = ev->type() == QEvent::KeyPress;
    if (ke->key() == Qt::Key_Shift || ke->key() == Qt::Key_AltGr) {
        bool &flag = ke->key() == Qt::Key_Shift ? m_physShift : m_physAltGr;
        if (flag != press) {
            flag = press;
            m_keys->update();
        }
        return false;
    }
    if (m_sending || NpTextCommit::inProgress() || !obj->isWidgetType()) return false;
    QWidget *t = editableTarget(static_cast<QWidget *>(obj));
    if (!t || !belongsHere(t) || isAncestorOf(t)) return false;
    if (isSensitive(t) || isReadOnly(t) || isNumericField(t)) return false;
    Qt::KeyboardModifiers mods = ke->modifiers();
    if (m_physAltGr) mods &= ~(Qt::ControlModifier | Qt::AltModifier);
    if (mods & (Qt::ControlModifier | Qt::AltModifier | Qt::MetaModifier | Qt::KeypadModifier))
        return false;
    const QString pos =
        Vk::positionForKeyEvent(ke->nativeScanCode(), ke->nativeVirtualKey(), ke->key());
    if (pos.isEmpty()) {
        // A pending dead key types its accent on Space.
        if (press && ke->key() == Qt::Key_Space && !m_engine.pendingDead().isEmpty()) {
            m_target = t;
            run(m_engine.space());
            return true;
        }
        return false;
    }
    if (!press) {
        if (!m_physDown.removeOne(pos)) return false;
        if (m_lit == pos) light(QString());
        return true;
    }
    m_target = t;
    if (!m_physDown.contains(pos)) m_physDown << pos;
    m_engine.setAsciiDigits(Config::instance().uiNumerals == npNumeralsLatin());
    bool shift = (mods & Qt::ShiftModifier) || m_shift;
    const bool altgr = m_physAltGr || m_altgr;
    // CapsLock: the OS letter's case disagrees with Shift. Cased layouts follow it.
    const QString os = ke->text();
    if (os.size() == 1 && os.at(0).isUpper() != os.at(0).isLower() &&
        os.at(0).isUpper() != bool(mods & Qt::ShiftModifier) && m_engine.layout()) {
        const QString lo = m_engine.layout()->out(pos, false, altgr).text;
        const QString up = m_engine.layout()->out(pos, true, altgr).text;
        if (lo.size() == 1 && lo != up && lo.toUpper() == up) shift = !shift;
    }
    handlePosition(pos, shift, altgr);
    m_shift = m_altgr = false;
    light(pos);
    return true;
}

// ── The one-click toggle ────────────────────────────────────────────────────

QIcon VirtualKeyboard::toggleIcon(const QColor &color, const QColor &checked) {
    QIcon icon;
    for (const int px : {16, 24, 32}) {
        for (const bool on : {false, true}) {
            QPixmap pm(px, px);
            pm.fill(Qt::transparent);
            QPainter p(&pm);
            p.setRenderHint(QPainter::Antialiasing, true);
            const qreal k = px / 16.0;
            const QColor c = on ? checked : color;
            p.setPen(QPen(c, 1.2 * k));
            p.setBrush(Qt::NoBrush);
            p.drawRoundedRect(QRectF(1.1 * k, 3.6 * k, 13.8 * k, 9.0 * k), 1.6 * k, 1.6 * k);
            p.setPen(Qt::NoPen);
            p.setBrush(c);
            for (int i = 0; i < 5; ++i) p.drawRect(QRectF((3.1 + i * 2.2) * k, 5.5 * k, 1.4 * k, 1.4 * k));
            for (int i = 0; i < 4; ++i) p.drawRect(QRectF((4.2 + i * 2.2) * k, 7.7 * k, 1.4 * k, 1.4 * k));
            p.drawRect(QRectF(4.6 * k, 10.0 * k, 6.8 * k, 1.3 * k));
            p.end();
            icon.addPixmap(pm, QIcon::Normal, on ? QIcon::On : QIcon::Off);
        }
    }
    return icon;
}

QString VirtualKeyboard::toggleToolTip(const QKeySequence &shortcut) {
    //: Tooltip of the keyboard button in the status bar and in dialogs; %1 = its shortcut.
    return tr("On-Screen Keyboard (%1)").arg(shortcut.toString(QKeySequence::NativeText));
}

namespace {

// A toggle in its own strip under a window's content (the window's layout
// gets the room), at the bottom left, so it covers nothing.
class VkWindowToggle : public QToolButton {
public:
    VkWindowToggle(QWidget *window, VkWindowHooks *hooks, const QKeySequence &shortcut)
        : QToolButton(window), m_window(window), m_shortcut(shortcut) {
        setObjectName(QStringLiteral("vkbWindowToggle"));
        setFocusPolicy(Qt::NoFocus);  // the field keeps the caret
        setAutoRaise(true);
        setCheckable(true);
        setIconSize(QSize(16, 16));
        setFixedSize(30, 22);
        retranslate();
        refreshIcon();
        connect(this, &QToolButton::clicked, hooks, [hooks, window]() { hooks->toggleFor(window); });
        const int room = height() + 4;
        if (QLayout *l = window->layout()) {
            QMargins m = l->contentsMargins();
            m.setBottom(m.bottom() + room);
            l->setContentsMargins(m);
            if (l->sizeConstraint() != QLayout::SetFixedSize &&
                window->minimumHeight() == window->maximumHeight())
                window->setFixedHeight(window->height() + room);
        }
        window->installEventFilter(this);
        place();
        show();
    }

protected:
    bool eventFilter(QObject *obj, QEvent *ev) override {
        if (obj == m_window && (ev->type() == QEvent::Resize || ev->type() == QEvent::Show))
            place();
        return false;
    }
    void changeEvent(QEvent *ev) override {
        if (ev->type() == QEvent::PaletteChange || ev->type() == QEvent::StyleChange) refreshIcon();
        if (ev->type() == QEvent::LanguageChange) retranslate();
        QToolButton::changeEvent(ev);
    }

private:
    void place() {
        const int x = m_window->layout() ? qMax(4, m_window->layout()->contentsMargins().left()) : 6;
        move(x, m_window->height() - height() - 3);
        raise();
    }
    void refreshIcon() {
        const QColor c = palette().color(QPalette::ButtonText);
        setIcon(VirtualKeyboard::toggleIcon(c, c));
    }
    void retranslate() {
        setToolTip(VirtualKeyboard::toggleToolTip(m_shortcut));
        setAccessibleName(VirtualKeyboard::tr("On-Screen Keyboard"));
    }
    QWidget *m_window;
    QKeySequence m_shortcut;
};

bool explicitlyHidden(QWidget *w, QWidget *window) {
    for (QWidget *p = w; p && p != window; p = p->parentWidget())
        if (p->isHidden() && p->testAttribute(Qt::WA_WState_ExplicitShowHide) &&
            !qobject_cast<QStackedWidget *>(p->parentWidget()))  // a page not shown yet
            return true;
    return false;
}

}  // namespace

VkWindowHooks::VkWindowHooks(QMainWindow *mainWindow, QAction *toggleAction,
                             std::function<VirtualKeyboard *()> keyboard)
    : QObject(mainWindow), m_mw(mainWindow), m_action(toggleAction), m_keyboard(std::move(keyboard)) {
    qApp->installEventFilter(this);
}

VkWindowHooks::~VkWindowHooks() { qApp->removeEventFilter(this); }

void VkWindowHooks::toggleFor(QWidget *window) {
    VirtualKeyboard *kb = m_keyboard ? m_keyboard() : nullptr;
    if (!kb) return;
    if (kb->isOpen()) kb->dismiss();
    else kb->openFor(window);
}

void VkWindowHooks::syncToggles(bool open) {
    m_open = open;
    for (QWidget *top : QApplication::topLevelWidgets())
        for (QToolButton *b : top->findChildren<QToolButton *>(QStringLiteral("vkbWindowToggle"),
                                                               Qt::FindDirectChildrenOnly))
            b->setChecked(open);
}

void VkWindowHooks::adoptToggle(QToolButton *button) {
    if (!button) return;
    m_adopted = button;
    button->setCheckable(true);
    button->setFocusPolicy(Qt::NoFocus);
    button->setToolTip(VirtualKeyboard::toggleToolTip(m_action ? m_action->shortcut() : QKeySequence()));
    button->setAccessibleName(VirtualKeyboard::tr("On-Screen Keyboard"));
    connect(button, &QToolButton::clicked, this, [this, button]() { toggleFor(button->window()); });
}

bool VkWindowHooks::isTypingField(QWidget *w) {
    if (!w || !w->isEnabled()) return false;
    if (auto *term = qobject_cast<TerminalWidget *>(w)) return term->inputField() != nullptr;
    if (!qobject_cast<QAbstractSpinBox *>(w) && !qobject_cast<QsciScintilla *>(w) &&
        !qobject_cast<QLineEdit *>(w) && !qobject_cast<QPlainTextEdit *>(w) &&
        !qobject_cast<QTextEdit *>(w))
        return false;
    QWidget *t = editableTarget(w);
    return t && !isSensitive(t) && !isReadOnly(t);
}

bool VkWindowHooks::wantsToggle(QWidget *w) {
    if (!w || !w->isWindow() || w->testAttribute(Qt::WA_DontShowOnScreen)) return false;
    const Qt::WindowType type = w->windowType();
    if (type != Qt::Dialog && type != Qt::Window && type != Qt::Sheet) return false;
    // The main window has its own (status bar); a message box has no field.
    if (w->inherits("MainWindow") || qobject_cast<QMessageBox *>(w) ||
        w->objectName() == QLatin1String("onScreenKeyboardWindow"))
        return false;
    for (QWidget *c : w->findChildren<QWidget *>())
        if (c->window() == w && isTypingField(c) && !explicitlyHidden(c, w)) return true;
    return false;
}

void VkWindowHooks::addToggle(QWidget *window) {
    for (QObject *c : window->children())
        if (c->objectName() == QLatin1String("vkbWindowToggle")) return;
    if (!wantsToggle(window)) return;
    // Never on a window of another main window.
    for (QWidget *p = window->parentWidget(); p; p = p->parentWidget())
        if (p->inherits("MainWindow") && p != m_mw) return;
    const QKeySequence seq = m_action ? m_action->shortcut() : QKeySequence();
    auto *b = new VkWindowToggle(window, this, seq);
    b->setChecked(m_open);
}

bool VkWindowHooks::eventFilter(QObject *obj, QEvent *ev) {
    if (ev->type() == QEvent::LanguageChange && obj == m_adopted) {
        m_adopted->setToolTip(VirtualKeyboard::toggleToolTip(m_action ? m_action->shortcut() : QKeySequence()));
        m_adopted->setAccessibleName(VirtualKeyboard::tr("On-Screen Keyboard"));
        return false;
    }
    if (ev->type() == QEvent::Show && obj->isWidgetType()) {
        auto *w = static_cast<QWidget *>(obj);
        if (w->isWindow() && w != m_mw) addToggle(w);
        return false;
    }
    // A field made after the window was shown (a table cell being edited).
    if (ev->type() == QEvent::FocusIn && obj->isWidgetType()) {
        auto *w = static_cast<QWidget *>(obj);
        QWidget *win = w->window();
        if (win != m_mw && editableTarget(w) && isTypingField(editableTarget(w))) addToggle(win);
        return false;
    }
    // The keyboard's shortcut, where the main window's action cannot fire: a
    // modal dialog blocks the main window, and another window is not the
    // action's window. Where it can fire, it takes the key first and the key
    // press never comes here.
    if (ev->type() == QEvent::KeyPress && obj->isWidgetType() && m_action && m_action->isEnabled()) {
        auto *ke = static_cast<QKeyEvent *>(ev);
        if (ke->isAutoRepeat() || isModifierOnly(ke->key())) return false;
        const QKeySequence pressed(int(ke->modifiers() & ~Qt::KeypadModifier) | ke->key());
        bool match = false;
        for (const QKeySequence &s : m_action->shortcuts())
            if (!s.isEmpty() && s.matches(pressed) == QKeySequence::ExactMatch) match = true;
        if (!match) return false;
        auto *w = static_cast<QWidget *>(obj);
        for (QWidget *p = w; p; p = p->parentWidget())
            if (qobject_cast<QKeySequenceEdit *>(p)) return false;  // recording a shortcut
        if (w->window()->objectName() == QLatin1String("onScreenKeyboardWindow")) return false;
        toggleFor(w->window());
        return true;
    }
    return false;
}
